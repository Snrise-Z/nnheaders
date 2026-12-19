/**
 * @file _DDL_DataStorePreparePostParam.h
 * @brief Data holder generated from the DataStorePreparePostParam DDL description.
 */

#pragma once

#include <nn/nex/RootObject.h>
#include <nn/nex/String.h>
#include <nn/nex/_DDL_DataStorePermission.h>
#include <nn/nex/_DDL_DataStorePersistenceInitParam.h>
#include <nn/nex/qBuffer.h>
#include <nn/nex/qVector.h>
#include <nn/types.h>

// clang-format off
// Kept on one line: the game tree still carries a definition of this class, and only this form lets the
// duplicate-definition gate tell the two apart.
namespace nn { namespace nex {
// clang-format on
class _DDL_DataStoreRatingInfoWithSlot;

/// Data holder generated from the DataStorePreparePostParam DDL description.
///
/// It carries the fields that accompany an object posted to a data store: its type and identifier,
/// the content type, the meta binary, the two permissions, the data size, option and flag, the
/// tags, the rating infos and the persistence parameters.
class _DDL_DataStorePreparePostParam : public RootObject {
public:
    ~_DDL_DataStorePreparePostParam() override;

    bool mIsDataIdSet = false;                                 // 0x08
    u32 mDataType;                                             // 0x0c
    String mDataId;                                            // 0x10
    u16 mContentType;                                          // 0x38
    qBuffer mMetaBinary;                                       // 0x40
    _DDL_DataStorePermission mPermission;                      // 0x78
    _DDL_DataStorePermission mRecipientPermission;             // 0xa0
    u32 mDataSize;                                             // 0xc8
    u16 mOption;                                               // 0xcc
    u32 mFlag;                                                 // 0xd0
    qVector<String> mTags;                                     // 0xd8
    qVector<_DDL_DataStoreRatingInfoWithSlot> mRatings;        // 0xf0
    _DDL_DataStorePersistenceInitParam mPersistenceInitParam;  // 0x108
    qVector<String> mNotificationTags;                         // 0x118
};

static_assert(sizeof(_DDL_DataStorePreparePostParam) == 0x130,
              "_DDL_DataStorePreparePostParam size");
}  // namespace nex
}  // namespace nn
