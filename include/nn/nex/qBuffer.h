/**
 * @file qBuffer.h
 * @brief Byte buffer whose content is kept in one contiguous allocation.
 */

#pragma once

#include <nn/nex/RefCountedObject.h>
#include <nn/types.h>

// clang-format off
// Kept on one line: the game tree still carries a definition of this class, and only this form lets the
// duplicate-definition gate tell the two apart.
namespace nn { namespace nex {
// clang-format on
/// Byte buffer whose content is kept in a reference counted allocation.
///
/// The allocation starts at `mBuffer` and ends at `mEnd`. The bytes that were pushed into the
/// buffer are the range from `mRead` to `mWrite`; `mOffset` bytes in front of that range are left
/// free for a header that the user of the buffer fills in itself, so the read and write positions
/// start `mOffset` bytes into the allocation.
class qBuffer : public RefCountedObject {
public:
    /// Creates an empty buffer with room for `size` bytes. The allocation is at least 10 bytes
    /// long, so that pushing a few bytes does not have to grow it right away.
    qBuffer(size_t size = 0, size_t offset = 0);
    /// Creates a buffer with the content of `other` in an allocation of the same size.
    qBuffer(const qBuffer& other);
    ~qBuffer() override;

    qBuffer& operator=(const qBuffer& other);

    /// Appends a copy of the `size` bytes at `data`, growing the allocation when they no longer
    /// fit into it.
    void push_back(const u8* data, size_t size);

    /// Removes the content: the read and write positions go back in front of the data.
    void clear();

private:
    u8* mBuffer;     // 0x10
    u8* mRead;       // 0x18
    u8* mWrite;      // 0x20
    u8* mEnd;        // 0x28
    size_t mOffset;  // 0x30
};
}  // namespace nex
}  // namespace nn
