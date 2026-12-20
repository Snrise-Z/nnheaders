/**
 * @file Scheduler.h
 * @brief Dispatches the jobs that are queued on a NEX worker thread.
 */

#pragma once

#include <nn/nex/CriticalSection.h>
#include <nn/nex/InstanceTable.h>
#include <nn/nex/NonReentrantableForcedCriticalSection.h>
#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn {
namespace nex {

/// Dispatches the jobs that are queued on a NEX worker thread.
class Scheduler : public RootObject {
public:
    ~Scheduler() override;

    /// Returns the scheduler that the online core registered, or nullptr when it has none.
    static Scheduler* getInstance() { return InstanceTable::s_Instance.GetInstance<Scheduler>(3); }

    /// Returns the lock that protects the dispatching of jobs.
    CriticalSection& getCriticalSection() { return mCS; }

    /// Dispatches the jobs that are ready, waiting for the dispatched jobs for up to `timeout`
    /// milli-seconds unless it is -1. `flags` is a bit mask that selects how the call waits.
    bool Dispatch(u32 timeout, u32 flags);

private:
    // The condition that the worker thread waits on and the remaining locks that guard the job
    // chains are not modelled yet; only the forced lock of the job queue and the lock that protects
    // the dispatching of jobs are.
    u8 _08[0x28];  // 0x08

    /// The forced lock that guards the job queue.
    NonReentrantableForcedCriticalSection mQueueCS;  // 0x30

    /// The lock that protects the dispatching of jobs.
    CriticalSection mCS;  // 0x78

    u8 _c0[0x1d0 - 0xc0];  // 0xc0
};

static_assert(sizeof(Scheduler) == 0x1d0, "Scheduler size");
}  // namespace nex
}  // namespace nn
