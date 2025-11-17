#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

/* Simple (x, y) coordinate */
typedef struct {
    int x;
    int y;
} Point;

/**
 * Compute Pratt's Figure of Merit between two edge maps.
 *
 * ideal    : pointer to ideal edge image (uint8_t, width * height)
 * detected : pointer to detected edge image (uint8_t, width * height)
 * width    : image width
 * height   : image height
 * edge_threshold : pixels >= this value are treated as edges
 * alpha    : Pratt's alpha (commonly 1.0/9.0)
 *
 * Returns value in [0, 1], where 1 is perfect.
 */
double pratt_fom(const uint8_t *ideal,
                 const uint8_t *detected,
                 int width,
                 int height,
                 uint8_t edge_threshold,
                 double alpha)
{
    if (!ideal || !detected || width <= 0 || height <= 0) {
        return 0.0;
    }

    int total_pixels = width * height;

    Point *ideal_pts   = (Point *)malloc((size_t)total_pixels * sizeof(Point));
    Point *detected_pts = (Point *)malloc((size_t)total_pixels * sizeof(Point));

    if (!ideal_pts || !detected_pts) {
        free(ideal_pts);
        free(detected_pts);
        return 0.0;
    }

    int NI = 0; // number of ideal edge points
    int NA = 0; // number of detected edge points

    // Collect coordinates of edge pixels in each image
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int idx = y * width + x;
            if (ideal[idx] >= edge_threshold) {
                ideal_pts[NI].x = x;
                ideal_pts[NI].y = y;
                NI++;
            }
            if (detected[idx] >= edge_threshold) {
                detected_pts[NA].x = x;
                detected_pts[NA].y = y;
                NA++;
            }
        }
    }

    // If there are no edges in either image, FOM is not well-defined.
    if (NI == 0 || NA == 0) {
        free(ideal_pts);
        free(detected_pts);
        return 0.0;
    }

    double sum = 0.0;
    double denom = (NI > NA) ? (double)NI : (double)NA;

    // For each detected edge pixel, find the distance to the nearest ideal edge pixel
    for (int k = 0; k < NA; ++k) {
        int xk = detected_pts[k].x;
        int yk = detected_pts[k].y;

        int min_d2 = 2147483647; // max int

        for (int j = 0; j < NI; ++j) {
            int dx = xk - ideal_pts[j].x;
            int dy = yk - ideal_pts[j].y;
            int d2 = dx*dx + dy*dy;
            if (d2 < min_d2) {
                min_d2 = d2;
                if (min_d2 == 0) break; // can't do better than 0
            }
        }

        sum += 1.0 / (1.0 + alpha * (double)min_d2);
    }

    free(ideal_pts);
    free(detected_pts);

    return sum / denom;
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s ideal.png detected.png\n", argv[0]);
        return 1;
    }

    int w1, h1, bpp1;
    int w2, h2, bpp2;

    uint8_t *ideal = stbi_load(argv[1], &w1, &h1, &bpp1, 1);
    uint8_t *det   = stbi_load(argv[2], &w2, &h2, &bpp2, 1);

    if (!ideal || !det) {
        fprintf(stderr, "Error loading images.\n");
        return 1;
    }

    if (w1 != w2 || h1 != h2) {
        fprintf(stderr, "Images must be the same size.\n");
        stbi_image_free(ideal);
        stbi_image_free(det);
        return 1;
    }

    double fom = pratt_fom(ideal, det, w1, h1,
                           128,        // edge_threshold (for 0/255 maps, 128 is fine)
                           1.0/9.0);   // alpha

    printf("Pratt FOM: %.6f\n", fom);

    stbi_image_free(ideal);
    stbi_image_free(det);

    return 0;
}