/*
 * Symbian video scale presets for mGBA.
 * Keeps the emulated framebuffer dimensions unchanged and calculates
 * the requested presentation size for the native Symbian frontend.
 */
#ifndef SYMBIAN_VIDEO_SCALE_H
#define SYMBIAN_VIDEO_SCALE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum mSymbianVideoScale {
    M_SYMBIAN_SCALE_1X = 0,
    M_SYMBIAN_SCALE_1_3X,
    M_SYMBIAN_SCALE_2X,
    M_SYMBIAN_SCALE_2_5X,
    M_SYMBIAN_SCALE_3X,
    M_SYMBIAN_SCALE_COUNT
} mSymbianVideoScale;

typedef struct mSymbianVideoSize {
    unsigned width;
    unsigned height;
} mSymbianVideoSize;

static int mSymbianVideoScaleDimensions(unsigned baseWidth,
                                        unsigned baseHeight,
                                        mSymbianVideoScale scale,
                                        mSymbianVideoSize* output) {
    static const unsigned numerator[M_SYMBIAN_SCALE_COUNT] = {
        1, 13, 2, 5, 3
    };
    static const unsigned denominator[M_SYMBIAN_SCALE_COUNT] = {
        1, 10, 1, 2, 1
    };

    if (!output || !baseWidth || !baseHeight ||
        scale < M_SYMBIAN_SCALE_1X || scale >= M_SYMBIAN_SCALE_COUNT) {
        return 0;
    }

    output->width = (baseWidth * numerator[scale] +
                     denominator[scale] / 2) / denominator[scale];
    output->height = (baseHeight * numerator[scale] +
                      denominator[scale] / 2) / denominator[scale];
    return 1;
}

#ifdef __cplusplus
}
#endif

#endif /* SYMBIAN_VIDEO_SCALE_H */
