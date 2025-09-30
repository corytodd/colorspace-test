#include "common.h"

#include <math.h>

// XYZ reference values for D65 illuminant, standard daylight white point
// Source: https://en.wikipedia.org/wiki/Standard_illuminant#Illuminant_D65
static const double X_REF = 0.95047;
static const double Y_REF = 1.00000;
static const double Z_REF = 1.08883;

// Helper for CIELAB to XYZ conversion
// 0.206893, 16/116, and 7.787 are constants from the CIELAB formula
// Source: https://en.wikipedia.org/wiki/CIELAB_color_space#CIELAB_to_CIEXYZ
static double lab_to_xyz_helper(double t) {
    if (t > 0.206893) {
        return t * t * t;
    } else {
        return (t - 16.0 / 116.0) / 7.787;
    }
}

static void lab_to_xyz(double l, double a, double b, double *x_out, double *y_out, double *z_out) {
    double fy = (l + 16.0) / 116.0; // 16 and 116 are CIELAB constants
    double fx = a / 500.0 + fy;     // 500 and 200 are CIELAB constants
    double fz = fy - b / 200.0;

    *y_out = lab_to_xyz_helper(fy) * Y_REF;
    *x_out = lab_to_xyz_helper(fx) * X_REF;
    *z_out = lab_to_xyz_helper(fz) * Z_REF;
}

// XYZ to linear RGB conversion matrix
// Source: https://www.color.org/chardata/rgb/srgb.xalter
static void xyz_to_rgb(double x, double y, double z, int *r_out, int *g_out, int *b_out) {
    double r_lin = 3.2404542 * x - 1.5371385 * y - 0.4985314 * z;
    double g_lin = -0.9692660 * x + 1.8760108 * y + 0.0415560 * z;
    double b_lin = 0.0556434 * x - 0.2040259 * y + 1.0572252 * z;

    // Clamp to [0, 1] before gamma correction
    r_lin = fmax(0, fmin(1, r_lin));
    g_lin = fmax(0, fmin(1, g_lin));
    b_lin = fmax(0, fmin(1, b_lin));

    // Scale to [0,255] for 8-bit RGB
    *r_out = (int)(gamma_correct(r_lin) * 255);
    *g_out = (int)(gamma_correct(g_lin) * 255);
    *b_out = (int)(gamma_correct(b_lin) * 255);
}

static void lab_to_rgb(double l, double a, double b, int *r_out, int *g_out, int *b_out) {
    double x = 0;
    double y = 0;
    double z = 0;

    lab_to_xyz(l, a, b, &x, &y, &z);
    xyz_to_rgb(x, y, z, r_out, g_out, b_out);
}

void do_print_cielab_range(int samples, double lightness, do_print_func fn_print) {
    double L = 100.0 * lightness;     // CIELAB L* range is [0, 100]
    double max_radius = 128.0;        // Typical chroma max for CIELAB (approximate)
    double radius = max_radius * 0.6; // 0.6 is an arbitrary scaling to keep colors in gamut

    for (int i = 0; i < samples; i++) {
        double angle = (i / (double)samples) * 2 * M_PI; // 2*PI radians = 360 degrees
        double a = radius * cos(angle);
        double b = radius * sin(angle);

        int r, g, b_rgb;
        lab_to_rgb(L, a, b, &r, &g, &b_rgb);
        fn_print(r, g, b_rgb);
    }
}