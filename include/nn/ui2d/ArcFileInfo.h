/**
 * @file ArcFileInfo.h
 * @brief Location of a file inside a ui2d archive.
 */

#pragma once

#include <nn/types.h>

namespace nn::ui2d {

/// Location of a file inside a ui2d archive.
struct ArcFileInfo {
    s32 mOffset;  // 0x00  offset of the file data from the start of the archive
    s32 mSize;    // 0x04  size of the file data
};

}  // namespace nn::ui2d
