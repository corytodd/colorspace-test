#include "common.h"

#include <math.h>

// HSL to RGB conversion
// Source: https://en.wikipedia.org/wiki/HSL_and_HSV#HSL_to_RGB
static void hsl_to_rgb(double h, double s, double l, int *r, int *g, int *b) {
    // c: chroma, the difference between the max and min RGB values
    // 1, 2, and 0.5 are constants from the HSL formula
    double c = (1 - fabs(2 * l - 1)) * s;
    // 60.0: hue sector size in degrees (360/6)
    // fmod(h / 60.0, 2): position within the sector
    double x = c * (1 - fabs(fmod(h / 60.0, 2) - 1));
    // m: match value to shift RGB into [0,1]
    double m = l - c / 2;
    double r_temp, g_temp, b_temp;

    // The following ranges (0, 60, 120, etc.) split the hue circle into 6 sectors
    // Source: https://en.wikipedia.org/wiki/HSL_and_HSV#HSL_to_RGB
    if (h >= 0 && h < 60) {
        r_temp = c;
        g_temp = x;
        b_temp = 0;
    } else if (h >= 60 && h < 120) {
        r_temp = x;
        g_temp = c;
        b_temp = 0;
    } else if (h >= 120 && h < 180) {
        r_temp = 0;
        g_temp = c;
        b_temp = x;
    } else if (h >= 180 && h < 240) {
        r_temp = 0;
        g_temp = x;
        b_temp = c;
    } else if (h >= 240 && h < 300) {
        r_temp = x;
        g_temp = 0;
        b_temp = c;
    } else {
        r_temp = c;
        g_temp = 0;
        b_temp = x;
    }

    // Scale to [0,255] for 8-bit RGB
    *r = (int)((r_temp + m) * 255);
    *g = (int)((g_temp + m) * 255);
    *b = (int)((b_temp + m) * 255);
}

void do_print_hsl_range(int samples, double lightness, do_print_func fn_print) {
    for (int i = 0; i < samples; i++) {
        // 360.0: full hue circle in degrees
        double h = i * (360.0 / samples); // Evenly sample hue around the wheel
        int r, g, b;
        hsl_to_rgb(h, 1.0, lightness, &r, &g, &b);
        fn_print(r, g, b);
    }
}