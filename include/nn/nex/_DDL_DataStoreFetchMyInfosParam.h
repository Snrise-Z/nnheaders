/**
 * @file _DDL_DataStoreFetchMyInfosParam.h
 * @brief Data holder generated from the DataStoreFetchMyInfosParam DDL description.
 */

#pragma once

#include <nn/nex/RootObject.h>
#include <nn/nex/qVector.h>
#include <nn/types.h>

namespace nn {
namespace nex {
/// Data holder generated from the DataStoreFetchMyInfosParam DDL description.
///
/// It carries the identifiers of the objects whose meta info is fetched. The DDL description
/// starts with two single byte options that the constructor fills with 0 and 3; what they select
/// is not known yet, so the two fields still carry their offset instead of a name.
class _DDL_DataStoreFetchMyInfosParam : public RootObject {
public:
    ~_DDL_DataStoreFetchMyInfosParam() override;

    u8 _08 = 0;             // 0x08
    u8 _09 = 3;             // 0x09
    qVector<u64> mDataIds;  // 0x10
};
}  // namespace nex
}  // namespace nn
