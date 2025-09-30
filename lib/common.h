#pragma once

#include <math.h>
#include <stdint.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*do_print_func)(int r, int g, int b);

// sRGB gamma correction
// 0.0031308, 12.92, 1.055, and 2.4 are sRGB standard constants
// Source: https://en.wikipedia.org/wiki/SRGB#The_sRGB_transfer_function_(%22gamma%22)
static inline double gamma_correct(double u) {
    if (u <= 0.0031308) {
        return 12.92 * u;
    } else {
        return 1.055 * pow(u, 1 / 2.4) - 0.055;
    }
}

void do_print_rgb_range(int samples, double lightness, do_print_func fn_print);
void do_print_hsl_range(int samples, double lightness, do_print_func fn_print);
void do_print_cielab_range(int samples, double lightness, do_print_func fn_print);
void do_print_oklab_range(int samples, double L, double radius, double lightness, do_print_func fn_print);

#ifdef __cplusplus
}
#endif