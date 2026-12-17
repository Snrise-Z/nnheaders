/**
 * @file InstanceTable.h
 * @brief Table of the instances that the online core registered.
 */

#pragma once

#include <nn/nex/InstanceControl.h>
#include <nn/nex/InstantiationContext.h>
#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn {
namespace nex {
template <typename T>
class ThreadVariable;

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

    /// The table that the online core registers its instances in.
    static InstanceTable s_Instance;  // 0x71025ff4e8

private:
    bool _88;   // 0x88: only set by the constructor of the original
    void* _90;  // 0x90: the instantiation contexts of the other threads
};
}  // namespace nex
}  // namespace nn
