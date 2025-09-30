#include "common.h"

// Print a smooth RGB gradient, scaled by lightness
void do_print_rgb_range(int samples, double lightness, do_print_func fn_print) {
    for (int i = 0; i < samples; i++) {
        double frac = (double)i / (samples - 1); // Normalized position in gradient [0,1]
        int r = 0, g = 0, b = 0;

        // 1.0/3.0 and 2.0/3.0 split the gradient into three equal segments
        // Source: https://en.wikipedia.org/wiki/RGB_color_model
        if (frac < 1.0 / 3.0) {
            // Red to Green
            double f = frac * 3.0;      // Scale to [0,1] within this segment
            r = (int)(255 * (1.0 - f)); // 255: max value for 8-bit color
            g = (int)(255 * f);
            b = 0;
        } else if (frac < 2.0 / 3.0) {
            // Green to Blue
            double f = (frac - 1.0 / 3.0) * 3.0; // Scale to [0,1] within this segment
            r = 0;
            g = (int)(255 * (1.0 - f));
            b = (int)(255 * f);
        } else {
            // Blue to Red
            double f = (frac - 2.0 / 3.0) * 3.0; // Scale to [0,1] within this segment
            r = (int)(255 * f);
            g = 0;
            b = (int)(255 * (1.0 - f));
        }

        // Apply lightness scaling (multiply each channel by lightness in [0,1])
        r = (int)(r * lightness);
        g = (int)(g * lightness);
        b = (int)(b * lightness);

        fn_print(r, g, b);
    }
}