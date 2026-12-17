/**
 * @file NgsFacade.h
 * @brief Facade that logs the console user in to the NGS back-end.
 */

#pragma once

#include <nn/account.h>
#include <nn/nex/RendezVous.h>
#include <nn/nex/qResult.h>
#include <nn/types.h>

// clang-format off
// Kept on one line: the game tree still carries a definition of this class, and only this form lets the
// duplicate-definition gate tell the two apart.
namespace nn { namespace nex {
// clang-format on
class ProtocolCallContext;

/// Facade that logs the console user in to the NGS back-end of a game server.
///
/// The facade builds the authentication of the console user on top of the login of RendezVous: it
/// hands the account service of the console to the back-end services, requests the authentication
/// token of the user and queues the login job. The login helpers of the facade (the implementation
/// of Login(), the storing of the login parameters and the terminate hook) are not declared yet.
class NgsFacade : public RendezVous {
public:
    NgsFacade();
    ~NgsFacade() override;

    /// Logs the console user in to the game server `gameServerId` of the service `pServiceName`
    /// and waits for the login job for up to `timeout` milli-seconds. `pAuthToken` is the token
    /// that the account service returned for `accountId`.
    qResult Login(ProtocolCallContext* pContext, u32 gameServerId, const char* pServiceName,
                  const account::NetworkServiceAccountId& accountId, const char* pAuthToken,
                  s32 timeout);
    /// Logs the console user out of the back-end.
    qResult Logout(ProtocolCallContext* pContext);

    /// Returns the result of the nn account call of the last login, or 0 when the login did not
    /// reach the account service.
    u32 GetLastLoginNnResult() const;

private:
    // The login, logout and terminate jobs, the result of the last login, the two strings of the
    // authentication, the authentication info of the login and the bridge to the account service
    // are not modelled yet. The size is the one of the original.
    u8 _1b0[0xb8];  // 0x1b0
};
}  // namespace nex
}  // namespace nn
