/**
 * @file Handle.h
 * @brief Handle to a VFX emitter set.
 */

#pragma once

#include <nn/types.h>

namespace nn {
namespace vfx {

class EmitterSet;

/// A handle that a system creates for one of its emitter sets.  The emitter set pointer is valid
/// as long as the id matches the emitter set's id.
class Handle {
private:
    friend class System;

    EmitterSet* mEmitterSet;  // 0x00
    s32 mId;                  // 0x08
};

}  // namespace vfx
}  // namespace nn
