/**
 * @file _DDL_DataStorePersistenceInitParam.h
 * @brief Data holder generated from the DataStorePersistenceInitParam DDL description.
 */

#pragma once

#include <nn/nex/RootObject.h>
#include <nn/types.h>

// clang-format off
// Kept on one line: the game tree still carries a definition of this class, and only this form lets the
// duplicate-definition gate tell the two apart.
namespace nn { namespace nex {
// clang-format on
/// Data holder generated from the DataStorePersistenceInitParam DDL description.
class _DDL_DataStorePersistenceInitParam : public RootObject {
public:
    _DDL_DataStorePersistenceInitParam& operator=(const _DDL_DataStorePersistenceInitParam& other);

    bool mPersistenceFlag = false;           // 0x08
    u16 mDeleteLastObjectInterval = 0xffff;  // 0x0a
    bool mDeleteLastObject = true;           // 0x0c
};
}  // namespace nex
}  // namespace nn
