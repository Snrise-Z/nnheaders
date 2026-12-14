/**
 * @file SoundSystem.h
 * @brief Sound system.
 */

#pragma once

#include <nn/types.h>

namespace nn {
namespace atk {
class SoundSystem {
public:
    static s32 GetRendererChannelCountMax();
    static s32 GetRendererSampleCount();

    /// Size of the circular buffer that the audio renderer writes its output to.
    static u64 GetCircularBufferSinkBufferSize();
};
}  // namespace atk
}  // namespace nn
