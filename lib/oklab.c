#include "common.h"

#include <math.h>

// Oklab to linear sRGB conversion
// Matrix coefficients from the Oklab specification
// Source: https://bottosson.github.io/posts/oklab/
static void oklab_to_linear_srgb(double L, double a, double b, double *r_out, double *g_out, double *b_out) {
    // These coefficients are from the official Oklab conversion matrices
    // See: https://bottosson.github.io/posts/oklab/#converting-from-oklab-to-linear-srgb
    double l = L + 0.3963377774 * a + 0.2158037573 * b;
    double m = L - 0.1055613458 * a - 0.0638541728 * b;
    double s = L - 0.0894841775 * a - 1.2914855480 * b;

    // Undo the nonlinearity (cube each channel)
    l = l * l * l;
    m = m * m * m;
    s = s * s * s;

    // Convert to linear sRGB
    *r_out = +4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s;
    *g_out = -1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s;
    *b_out = -0.0041960863 * l - 0.7034186147 * m + 1.7076147010 * s;
}

static void oklab_to_rgb(double L, double a, double b, int *r_out, int *g_out, int *b_out) {
    double r_lin = 0;
    double g_lin = 0;
    double b_lin = 0;

    oklab_to_linear_srgb(L, a, b, &r_lin, &g_lin, &b_lin);

    // Clamp to [0, 1] before gamma correction
    r_lin = fmax(0, fmin(1, r_lin));
    g_lin = fmax(0, fmin(1, g_lin));
    b_lin = fmax(0, fmin(1, b_lin));

    // Scale to [0,255] for 8-bit RGB
    *r_out = (int)(gamma_correct(r_lin) * 255);
    *g_out = (int)(gamma_correct(g_lin) * 255);
    *b_out = (int)(gamma_correct(b_lin) * 255);
}

void do_print_oklab_range(int samples, double L, double radius, double lightness, do_print_func fn_print) {
    for (int i = 0; i < samples; i++) {
        // pow(lightness, 0.55): gamma correction to match perceived brightness to CIELAB
        // Source: https://bottosson.github.io/posts/oklab/#lightness-mapping
        // L *  lightness is better for pure oklab
        // lightness if you just care about ... lightness
        double current_L = 0;
        {
            // current_L = pow(lightness, 0.55);
            current_L = L * lightness;
        }
        // 2 * M_PI: full circle in radians (360 degrees)
        double angle = (i / (double)samples) * 2 * M_PI;
        double a = radius * cos(angle);
        double b = radius * sin(angle);

        int r_out, g_out, b_out;
        oklab_to_rgb(current_L, a, b, &r_out, &g_out, &b_out);
        fn_print(r_out, g_out, b_out);
    }
}