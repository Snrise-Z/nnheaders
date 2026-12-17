/**
 * @file InstantiationContext.h
 * @brief The instances of one thread context.
 */

#pragma once

#include <nn/nex/SystemError.h>
#include <nn/types.h>

namespace nn {
namespace nex {
class InstanceControl;

/// The instances of one thread context, one slot per instance type.
class InstantiationContext {
public:
    /// Number of instance types that fit in one context.
    static constexpr u32 kNumInstanceTypes = 15;

    virtual ~InstantiationContext();

    /// Returns the slot of `type`, or nullptr when `type` is not a valid instance type.
    InstanceControl** getInstanceControlSlot(u32 type) {
        if (type >= kNumInstanceTypes) {
            SystemError::SignalError(
                "C:/home/ws/wup-alz/Pack/7923402a/OnlineCore/src/Core/InstantiationContext.cpp", 62,
                0xe0000003, 0);
            return nullptr;
        }
        return &mInstances[type];
    }

protected:
    InstanceControl* mInstances[kNumInstanceTypes];  // 0x08
};
}  // namespace nex
}  // namespace nn
