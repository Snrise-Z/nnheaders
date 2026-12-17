/**
 * @file RendezVous.h
 * @brief Facade of the RendezVous service that logs a user in to a NEX back-end.
 */

#pragma once

#include <nn/nex/BackEndServices.h>
#include <nn/types.h>

namespace nn {
namespace nex {
class CallContext;
class Credentials;
class Data;
class String;

template <typename T, typename U>
class AnyObjectHolder;

/// Facade of the RendezVous service, the login service of a NEX back-end.
///
/// On top of BackEndServices it adds the login and logout operations of the service. The facades
/// of the services that build on RendezVous (NgsFacade) derive from it.
class RendezVous : public BackEndServices {
public:
    RendezVous();
    ~RendezVous() override;

    /// Logs the user in to the service and stores the credentials of the connection it opened in
    /// `ppCredentials`. `uiPort` is the port of the game server that the connection is made to.
    bool Login(CallContext* pContext, const char* pUserName, const char* pPassword,
               const char* pAuthToken, u16 uiPort,
               const AnyObjectHolder<Data, String>& authenticationInfo, Credentials** ppCredentials,
               String* pStr);
    /// Logs the user in to the service on the default port of the game server.
    bool Login(CallContext* pContext, const char* pUserName, const char* pPassword,
               const char* pAuthToken, const AnyObjectHolder<Data, String>& authenticationInfo,
               Credentials** ppCredentials, String* pStr);

    /// Logs the user out of the service and invalidates `pCredentials`.
    bool Logout(CallContext* pContext, Credentials* pCredentials);
};
}  // namespace nex
}  // namespace nn
