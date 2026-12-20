/**
 * @file ForcedCriticalSection.h
 * @brief Critical section that ignores the global switch that disables locking.
 */

#pragma once

#include <nn/nex/CriticalSection.h>

namespace nn {
namespace nex {
/// Critical section whose operations ignore the global switch that turns the regular critical
/// sections into no-ops.
///
/// TryEnter is inherited from CriticalSection; only Enter and Leave are overridden so that they
/// always touch the underlying mutex. The original vtable carries two further virtuals after Leave
/// that return a constant bool; what they ask about is not known yet and they are not modelled.
class ForcedCriticalSection : public CriticalSection {
public:
    using CriticalSection::CriticalSection;

    ~ForcedCriticalSection() override;

    /// Acquires the section, even when the global switch has disabled the regular critical
    /// sections.
    void Enter() override;
    /// Releases the section, even when the global switch has disabled the regular critical
    /// sections.
    void Leave() override;
};
}  // namespace nex
}  // namespace nn
