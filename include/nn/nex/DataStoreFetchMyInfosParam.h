/**
 * @file DataStoreFetchMyInfosParam.h
 * @brief Parameters that select the objects whose meta info the caller fetches.
 */

#pragma once

#include <nn/nex/_DDL_DataStoreFetchMyInfosParam.h>
#include <nn/types.h>

namespace nn {
namespace nex {
/// Parameters that select the objects whose meta info the caller fetches from a data store.
///
/// The class adds nothing to the data holder that the DDL description generates; it only has its
/// own destructor.
class DataStoreFetchMyInfosParam : public _DDL_DataStoreFetchMyInfosParam {
public:
    ~DataStoreFetchMyInfosParam() override;
};
}  // namespace nex
}  // namespace nn
