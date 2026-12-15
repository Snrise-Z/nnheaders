/**
 * @file image.h
 * @brief JPEG decoding library.
 */

#pragma once

#include <nn/types.h>

namespace nn {
namespace image {
// there's probably more
enum JpegStatus {
    OK = 0,
    INVALID_FORMAT = -32,
    UNSUPPORTED_FORMAT = -33,
    OUT_OF_MEMORY = -64,
};

enum PixelFormat { RGBA32, RGB24 };

enum ProcessStage { UNREGISTERED = 0, REGISTERED = 1, ANALYZED = 2 };

struct Dimension {
    // Integer pixel counts; the original code passes these straight to int APIs.
    s32 width;
    s32 height;
};

class JpegDecoder {
public:
    JpegDecoder();
    virtual ~JpegDecoder();

    void SetImageData(void const* source, u64 size);
    void SetResolutionDenominator(s32 denominator);
    nn::image::JpegStatus Analyze();
    nn::image::Dimension GetAnalyzedDimension() const;
    s64 GetAnalyzedWorkBufferSize() const;
    JpegStatus Decode(void* out, u64, s32 alignment, void*, u64);

    nn::image::ProcessStage mProcessStage;  // 0x08
    void* mData;                            // 0x10
    s64 mSize;                              // 0x18
    s32 mResolutionDenominator;             // 0x20
    nn::image::PixelFormat mFormat;         // 0x24
    Dimension mImgDimensions;               // 0x28
    s64 mWorkBufferSize;                    // 0x30
    // EXIF information extracted from the image while analyzing it.
    void* mExifData;       // 0x38
    u64 mExifSize;         // 0x40
    s32 mExifOrientation;  // 0x48
};

static_assert(sizeof(JpegDecoder) == 0x50, "JpegDecoder size");
}  // namespace image
}  // namespace nn
