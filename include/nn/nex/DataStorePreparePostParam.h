/**
 * @file DataStorePreparePostParam.h
 * @brief Parameters that describe the object to post to a data store.
 */

#pragma once

#include <nn/nex/_DDL_DataStorePreparePostParam.h>
#include <nn/types.h>

// clang-format off
// Kept on one line: the game tree still carries a definition of this class, and only this form lets the
// duplicate-definition gate tell the two apart.
namespace nn { namespace nex {
// clang-format on
/// Parameters that describe the object to post to a data store.
///
/// The class adds nothing to the data holder that the DDL description generates; it only has its
/// own destructor and the reset operation that puts all fields back to their default values.
class DataStorePreparePostParam : public _DDL_DataStorePreparePostParam {
public:
    /// Creates the parameters with every field at its default value.
    DataStorePreparePostParam() { Reset(); }

    ~DataStorePreparePostParam() override;

    /// Resets the parameters to their default values.
    void Reset();
};
}  // namespace nex
}  // namespace nn
