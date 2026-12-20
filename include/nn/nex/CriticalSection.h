/**
 * @file CriticalSection.h
 * @brief Mutex that the online core uses to protect its shared state.
 */

#pragma once

#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn {
namespace nex {
/// Mutex that the online core uses to protect its shared state.
///
/// The section owns a mutex primitive and a lock checker, so the virtual operations are the ones
/// that decide whether the mutex is actually touched. The original vtable carries two further
/// virtuals after Leave that return a constant bool; what they ask about is not known yet.
class CriticalSection : public RootObject {
public:
    /// Creates the section. `lockCheckerId` identifies the section to the lock checker and
    /// `recursive` selects whether its owner may re-enter it.
    CriticalSection(u32 lockCheckerId, bool recursive);
    CriticalSection(const CriticalSection& other);
    ~CriticalSection() override;

    CriticalSection& operator=(const CriticalSection& other);

    /// Acquires the section, blocking until it is free.
    virtual void Enter();
    /// Acquires the section if it is free and returns whether it was acquired.
    virtual bool TryEnter();
    /// Releases the section.
    virtual void Leave();

    /// Acquires the section on construction and releases it on destruction.
    class ScopedLock {
    public:
        explicit ScopedLock(CriticalSection& section) : mSection(section) { mSection.Enter(); }
        ~ScopedLock() { mSection.Leave(); }

    private:
        CriticalSection& mSection;
    };

private:
    // The section holds a nn::nex::MutexPrimitive (0x08, a vtable pointer followed by the
    // nn::os::MutexType at 0x10) and a nn::nex::LockChecker (0x30). Neither of them is modelled
    // yet, so they are kept as one opaque region; the size is the one of the original.
    u8 _08[0x40];  // 0x08
};
}  // namespace nex
}  // namespace nn
