/**
 * @file DataStoreClientTemplate.h
 * @brief Data store client for one data store protocol.
 */

#pragma once

#include <nn/nex/DataStoreClient.h>
#include <nn/nex/Scheduler.h>
#include <nn/types.h>

namespace nn {
namespace nex {
class DataStoreLogicServerClient;
class ProtocolCallContext;
class DataStorePreparePostParam;

/// Data store client for one data store protocol, on top of the common data store client.
template <typename T>
class DataStoreClientTemplate : public DataStoreClient {
public:
    DataStoreClientTemplate();
    ~DataStoreClientTemplate() override;

    /// Posts the object described by `param`, uploading the data in `pBuffer`. When `isPrefer` is
    /// set the object is posted even when it already exists. On success the identifier of the
    /// posted object is written to `pDataId`.
    virtual bool PostObject(ProtocolCallContext* pContext, const DataStorePreparePostParam& param,
                            unsigned long* pDataId, const void* pBuffer, bool isPrefer);

    /// Sets the number of transfer buffers that the post object job uses.
    void SetNumBuffers(u32 numBuffers) {
        const CriticalSection::ScopedLock lock(Scheduler::getInstance()->getCriticalSection());
        mNumBuffers = numBuffers;
    }

    /// Sets the size of the download buffer that the post object job uses.
    void SetDownloadBufferSize(u64 size) {
        const CriticalSection::ScopedLock lock(Scheduler::getInstance()->getCriticalSection());
        mDownloadBufferSize = size;
    }

    /// Sets the size of the upload buffer that the post object job uses.
    void SetUploadBufferSize(u64 size) {
        const CriticalSection::ScopedLock lock(Scheduler::getInstance()->getCriticalSection());
        mUploadBufferSize = size;
    }

    /// Sets the size of the send buffer that the post object job uses.
    void SetSendBufferSize(u64 size) {
        const CriticalSection::ScopedLock lock(Scheduler::getInstance()->getCriticalSection());
        mSendBufferSize = size;
    }

    /// Sets the size of the receive buffer that the post object job uses.
    void SetReceiveBufferSize(u64 size) {
        const CriticalSection::ScopedLock lock(Scheduler::getInstance()->getCriticalSection());
        mReceiveBufferSize = size;
    }

protected:
    // The protocol specific members (the notification handler and the server URLs) are not
    // modelled yet. The size is the one of the original
    // DataStoreClientTemplate<DataStoreLogicServerClient>.
    u8 _18[0xa8];  // 0x18

private:
    // The meaning of the counts and the four sizes is inferred from the values the original
    // constructor assigns; they configure the transfer buffers of the post object job, and the
    // application sets them on the client before it posts objects.
    u32 mNumBuffers;           // 0xc0
    bool mDoubleBuffered;      // 0xc4
    u32 mMaxNumObjects;        // 0xc8
    u32 mTimeoutMilliSeconds;  // 0xcc
    u64 mDownloadBufferSize;   // 0xd0
    u64 mUploadBufferSize;     // 0xd8
    u64 mReceiveBufferSize;    // 0xe0
    u64 mSendBufferSize;       // 0xe8
};
}  // namespace nex
}  // namespace nn
