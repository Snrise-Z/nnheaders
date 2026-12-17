/**
 * @file InstanceTable.h
 * @brief Table of the instances that the online core registered.
 */

#pragma once

#include <nn/nex/InstanceControl.h>
#include <nn/nex/InstantiationContext.h>
#include <nn/nex/RootObject.h>
#include <nn/nex/SystemError.h>
#include <nn/nex/ThreadVariable.h>
#include <nn/nex/qVector.h>
#include <nn/types.h>

namespace nn {
namespace nex {
/// Whether the instance registry keeps a separate entry per thread context.
extern bool s_UseThreadInstances;  // 0x71025ff5a0

/// The slot of the registry entry that belongs to the calling thread.
extern ThreadVariable<u32>* s_ThreadInstances;  // 0x71025ff598

/// Table of the instances that the online core registered, per thread context and instance type.
///
/// The table itself is the instantiation context of the default thread; the contexts of the other
/// threads are kept in a list.
class InstanceTable : public RootObject, public InstantiationContext {
public:
    ~InstanceTable() override;

    /// Registers `instance` as the instance of `type` in the context of thread `contextIndex`.
    /// Returns false when the type or the thread context is not valid or the slot is taken.
    bool AddInstance(InstanceControl* instance, u32 type, u32 contextIndex);

    /// Returns the instance of `type` that is registered for the calling thread, or nullptr when
    /// the slot or its holder does not have an instance.
    template <typename T>
    T* GetInstance(u32 type) {
        InstanceControl** slot = getInstanceControlSlot(type);
        if (s_UseThreadInstances) {
            const u32 contextIndex = s_ThreadInstances->GetRef();
            if (contextIndex != 0) {
                if (contextIndex >= mThreadContexts->size()) {
                    SystemError::SignalError("D:/home/Cafe/U-King/trunk/Game/Lib/NintendoSDK-NEX/"
                                             "Include\\OnlineCore/src/Core/InstanceTable.h",
                                             71, 0xe0000003, 0);
                    return nullptr;
                }
                slot = (*mThreadContexts)[contextIndex]->getInstanceControlSlot(type);
            }
        }

        InstanceControl* control = *slot;
        if (!control)
            return nullptr;

        InstanceHolder* holder = control->getHolder();
        if (!holder)
            return nullptr;

        return static_cast<T*>(holder->getInstance());
    }

    /// The table that the online core registers its instances in.
    static InstanceTable s_Instance;  // 0x71025ff4e8

private:
    bool _88;                                         // 0x88: only set by the constructor
    qVector<InstantiationContext*>* mThreadContexts;  // 0x90
};
}  // namespace nex
}  // namespace nn
