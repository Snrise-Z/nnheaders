/**
 * @file DataStorePermission.h
 * @brief Permission that selects the principals that may access an object.
 */

#pragma once

#include <nn/nex/_DDL_DataStorePermission.h>
#include <nn/types.h>

namespace nn {
namespace nex {
/// Permission that selects the principals that may access an object.
///
/// The class adds nothing to the data holder that the DDL description generates.
class DataStorePermission : public _DDL_DataStorePermission {};
}  // namespace nex
}  // namespace nn
