/**
 * @file Scheduler.h
 * @brief Dispatches the jobs that are queued on a NEX worker thread.
 */

#pragma once

#include <nn/nex/CriticalSection.h>
#include <nn/nex/InstanceTable.h>
#include <nn/nex/RootObject.h>
#include <nn/types.h>

// clang-format off
// Kept on one line: the game tree still carries a definition of this class, and only this form lets the
// duplicate-definition gate tell the two apart.
namespace nn { namespace nex {
// clang-format on

/// Dispatches the jobs that are queued on a NEX worker thread.
class Scheduler : public RootObject {
public:
    ~Scheduler() override;

    /// Returns the scheduler that the online core registered, or nullptr when it has none.
    static Scheduler* getInstance() { return InstanceTable::s_Instance.GetInstance<Scheduler>(3); }

    /// Dispatches the jobs that are ready, waiting for the dispatched jobs for up to `timeout`
    /// milli-seconds unless it is -1. `flags` is a bit mask that selects how the call waits.
    bool Dispatch(u32 timeout, u32 flags);

private:
    // The condition that the worker thread waits on and the two locks that guard the job queue and
    // the job chains are not modelled yet; only the lock that protects the dispatching of jobs is.
    u8 _08[0x70];  // 0x08

public:
    /// The lock that protects the dispatching of jobs. It is public because the decompiled callers
    /// acquire and release it directly.
    CriticalSection mCS;  // 0x78

private:
    u8 _c0[0x1d0 - 0xc0];  // 0xc0
};

static_assert(sizeof(Scheduler) == 0x1d0, "Scheduler size");
}  // namespace nex
}  // namespace nn
