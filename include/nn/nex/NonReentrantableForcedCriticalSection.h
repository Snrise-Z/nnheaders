/**
 * @file NonReentrantableForcedCriticalSection.h
 * @brief Forced critical section that cannot be re-entered.
 */

#pragma once

#include <nn/nex/ForcedCriticalSection.h>

namespace nn {
namespace nex {
/// Forced critical section that cannot be re-entered.
///
/// The class adds nothing to ForcedCriticalSection; the original vtable only overrides the second
/// of the two trailing virtuals that CriticalSection carries after Leave (the one that is not
/// modelled yet) to report that the section cannot be re-entered.
class NonReentrantableForcedCriticalSection : public ForcedCriticalSection {
public:
    using ForcedCriticalSection::ForcedCriticalSection;

    ~NonReentrantableForcedCriticalSection() override;
};
}  // namespace nex
}  // namespace nn
