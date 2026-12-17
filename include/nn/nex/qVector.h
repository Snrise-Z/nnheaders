/**
 * @file qVector.h
 * @brief Contiguous container used by the NEX library.
 */

#pragma once

#include <nn/types.h>

namespace nn {
namespace nex {
/// Contiguous container used by the NEX library.
///
/// Only the operations that the decompiled code needs so far are declared. The storage is kept as
/// a begin/end/capacity triple, matching the layout of the original.
template <typename T>
class qVector {
public:
    /// Returns the number of elements in the vector.
    size_t size() const { return mEnd - mBegin; }

    T& operator[](size_t index) { return mBegin[index]; }
    const T& operator[](size_t index) const { return mBegin[index]; }

private:
    T* mBegin;     // 0x00
    T* mEnd;       // 0x08
    T* mCapacity;  // 0x10
};
}  // namespace nex
}  // namespace nn
