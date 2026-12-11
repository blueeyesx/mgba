#include <e32base.h>
#include <e32std.h>
#include <VideoScale.h>

// Compile and execute the shared Symbian video-scale helper in the native
// FP1/FP2 smoke test. This validates scale arithmetic, not mGBA emulation.
static TBool TestVideoScale()
{
    static const unsigned expectedWidth[M_SYMBIAN_SCALE_COUNT] = {
        240,  312, 480, 600, 720
    };
    static const unsigned expectedHeight[M_SYMBIAN_SCALE_COUNT] = {
        160, 208, 320, 400, 480
    };

    for (int scale = 0; scale < M_SYMBIAN_SCALE_COUNT; ++scale) {
        mSymbianVideoSize size;
        if (!mSymbianVideoScaleDimensions(240, 160,
                (mSymbianVideoScale) scale, &size)) {
            return EFalse;
        }
        if (size.width != expectedWidth[scale] ||
                size.height != expectedHeight[scale]) {
            return EFalse;
        }
    }

    mSymbianVideoSize invalidSize;
    if (mSymbianVideoScaleDimensions(240, 160,
            (mSymbianVideoScale) M_SYMBIAN_SCALE_COUNT, &invalidSize)) {
        return EFalse;
    }
    if (mSymbianVideoScaleDimensions(0, 160,
            M_SYMBIAN_SCALE_1X, &invalidSize)) {
        return EFalse;
    }
    if (mSymbianVideoScaleDimensions(240, 160,
            M_SYMBIAN_SCALE_1X, 0)) {
        return EFalse;
    }
    return ETrue;
}

// Minimal native Symbian executable used to verify the FP1/FP2 GCCE + SDK
// build chain and the shared video-scale helper. Not an mGBA frontend.
GLDEF_C TInt E32Main()
{
    return TestVideoScale() ? KErrNone : KErrGeneral;
}
