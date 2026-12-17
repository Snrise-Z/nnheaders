/**
 * @file BackEndServices.h
 * @brief Connection to the NEX back-end services.
 */

#pragma once

#include <nn/nex/RootObject.h>
#include <nn/nex/qResult.h>
#include <nn/types.h>

// clang-format off
// Kept on one line: the game tree still carries a definition of this class, and only this form lets the
// duplicate-definition gate tell the two apart.
namespace nn { namespace nex {
// clang-format on
class CallContext;
class Credentials;
class Data;
class NotificationEventHandler;
class SecureConnectionClient;
class String;
class UserContext;

template <typename T, typename U>
class AnyObjectHolder;

/// Handles the connection to the NEX back-end.
///
/// The services hold the state of the connection: the call context of the login and logout jobs,
/// the credentials of the user that is logged in, the notification event handlers and the URL of
/// the secure connection. The facades that add the login of a user on top of them derive from
/// this class.
class BackEndServices : public RootObject {
public:
    BackEndServices();
    ~BackEndServices() override;

    /// Returns a success result when the connection to the back-end is still up.
    qResult IsConnected() const;

    /// Returns the client of the secure connection that the authenticated calls go through.
    SecureConnectionClient* GetSecureConnectionClient() const;

    /// Returns the credentials of the user that is logged in, or nullptr when no user is.
    Credentials* getCredentials() const { return mCredentials; }

    /// Whether a logout job is still running.
    bool LogoutJobIsInProgress() const;

    /// Stops the services. When a pre-terminate callback was registered, the callback is given
    /// the chance to stop them itself; otherwise TerminateImpl() does it.
    bool Terminate(CallContext* pContext);

    /// Registers the callback that stops the services when they are terminated. `userContext` is
    /// handed to the callback together with the call context.
    void RegisterPreTerminateCallback(void (*pCallback)(CallContext*, const UserContext*),
                                      const UserContext& userContext);

    /// Registers `pHandler` for the notification events that the back-end sends.
    void RegisterNotificationEventHandler(NotificationEventHandler* pHandler);
    /// Unregisters `pHandler` from the notification events that the back-end sends.
    void UnregisterNotificationEventHandler(NotificationEventHandler* pHandler);

    /// Runs the cleanup after a logout, once the credentials are no longer valid.
    virtual void PostLogoutCleanup();
    /// Registers the protocols of the back-end in the protocol registry.
    virtual void RegisterServerProtocols();
    /// Unregisters the protocols of the back-end from the protocol registry.
    virtual void UnregisterServerProtocols();

protected:
    /// Marks the login of the user as started.
    void OnLoginStart(CallContext& context);
    /// Marks the logout of the user as started.
    void OnLogoutStart(CallContext& context);

    /// Runs the login job: authenticates the user and stores the credentials of the connection
    /// that the job opened in `ppCredentials`.
    bool LoginImpl(CallContext* pContext, qResult* pResult, const char* pUserName,
                   const char* pPassword, const char* pAuthToken, u16 uiPort,
                   const char* pGameServerId, Credentials** ppCredentials, String* pStr,
                   AnyObjectHolder<Data, String>* pAuthenticationInfo);
    /// Runs the logout job of the connection that `pCredentials` belongs to.
    bool LogoutImpl(CallContext* pContext, Credentials* pCredentials);
    /// Queues the logout job of the connection that `pCredentials` belongs to.
    bool Logout_(CallContext* pContext, Credentials* pCredentials);

    /// Stops the services without running the pre-terminate callback.
    void TerminateImpl();

private:
    // The pre-terminate callback with its user context and the call context of the terminate
    // job, then the notification event managers, the protocol registry of the connection and the
    // station URL of the secure connection, are not modelled yet.
    u8 _08[0xb8];               // 0x08
    Credentials* mCredentials;  // 0xc0
    u8 _c8[0xe8];               // 0xc8
};
}  // namespace nex
}  // namespace nn
