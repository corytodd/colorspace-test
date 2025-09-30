#include "common.h"

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ANSI_COLOR_RESET        "\x1b[0m"
#define ANSI_COLOR_RGB(r, g, b) "\x1b[38;2;" #r ";" #g ";" #b "m"
#define GLYPH                   "█"
#define SAMPLES                 80
#define LIGHTNESS_START         0.1
#define LIGHTNESS_STEP          0.05
#define LIGHTNESS_STOP          1.0

// Convert RGB [0-255] to 24-bit color escape sequence
static void print_rgb_color(int r, int g, int b) {
    printf("\x1b[38;2;%d;%d;%dm%s%s", r, g, b, GLYPH, ANSI_COLOR_RESET);
}

int main() {
    printf("Terminal Colorspace Demo\n\n");

    printf("RGB Color Space:\n");
    for (double lightness = LIGHTNESS_START; lightness <= LIGHTNESS_STOP; lightness += LIGHTNESS_STEP) {
        printf(" %.1f: ", lightness);
        do_print_rgb_range(SAMPLES, lightness, print_rgb_color);
        printf("\n");
    }
    printf("\n");

    // HSL Color Wheel
    printf("HSL Color Space:\n");
    for (double lightness = LIGHTNESS_START; lightness <= LIGHTNESS_STOP; lightness += LIGHTNESS_STEP) {
        printf(" %.2f: ", lightness);
        do_print_hsl_range(SAMPLES, lightness, print_rgb_color);
        printf("\n");
    }
    printf("\n");

    // Oklab Color Space
    printf("Oklab Color Space:\n");
    for (double lightness = LIGHTNESS_START; lightness <= LIGHTNESS_STOP; lightness += LIGHTNESS_STEP) {
        printf(" %.2f: ", lightness);
        do_print_oklab_range(SAMPLES, 0.75 /*L*/, 0.15 /*radius*/, lightness, print_rgb_color);
        printf("\n");
    }
    printf("\n");

    // CIELAB Color Space
    printf("CIELAB Color Space:\n");
    for (double lightness = LIGHTNESS_START; lightness <= LIGHTNESS_STOP; lightness += LIGHTNESS_STEP) {
        printf(" %.2f: ", lightness);
        do_print_cielab_range(SAMPLES, lightness, print_rgb_color);
        printf("\n");
    }
    printf("\n");

    return 0;
}
