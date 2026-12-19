/**
 * @file String.h
 * @brief NUL-terminated string used by the NEX online core.
 */

#pragma once

#include <nn/nex/RootObject.h>
#include <nn/types.h>

// clang-format off
// Kept on one line: the game tree still carries a definition of this class, and only this form lets the
// duplicate-definition gate tell the two apart.
namespace nn { namespace nex {
// clang-format on
/// NUL-terminated string that keeps short contents in an inline buffer.
///
/// The content starts in `mInlineBuffer`; as soon as it no longer fits, it is moved to the heap
/// buffer `mBuffer`, whose size is `mBufferSize`.
class String : public RootObject {
public:
    /// Creates an empty string: the content starts in the inline buffer and no heap buffer is
    /// allocated yet.
    String() : mBuffer(mInlineBuffer), mBufferSize(sizeof(mInlineBuffer)) { mInlineBuffer[0] = 0; }
    ~String() override { DeleteContent(); }

    /// Replaces the content with a copy of the content of `other`.
    String& operator=(const String& other);

    /// Replaces the content with the text formatted from the printf-style arguments.
    void Format(const char* format, ...);
    /// Releases the heap buffer once the content no longer fits in the inline buffer.
    void DeleteContent();

private:
    char mInlineBuffer[0x10];  // 0x08
    char* mBuffer;             // 0x18
    size_t mBufferSize;        // 0x20
};
}  // namespace nex
}  // namespace nn
