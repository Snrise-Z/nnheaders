/**
 * @file ArcExtractor.h
 * @brief Extracts the files of a ui2d archive.
 */

#pragma once

#include <nn/types.h>
#include <nn/ui2d/ArcFileInfo.h>

namespace nn::ui2d {

/// Reads the files that are stored in a relocated ui2d archive.
class ArcExtractor {
public:
    ArcExtractor(const void* archiveData);
    ~ArcExtractor();

    /// Data the archive was created with.
    const void* GetArchiveData() const { return mArchiveData; }

    /// Number of files the archive contains.
    s32 GetFileCount() const;

    /// Id of the file with the given path, or -1 if the archive has no such file.
    s32 ConvertPathToEntryId(const char* path) const;

    /// Fills in info and returns the data of the file with the given id, or null if the id is out
    /// of range.
    void* GetFileFast(ArcFileInfo* info, s32 entryId);

    /// Relocates the archive back so that the memory it occupies can be freed.
    static void Unrelocate(const void* archiveData);

private:
    void PrepareArchive(const void* archiveData);

    const void* mArchiveData;  // 0x00
    const void* mSfat;         // 0x08  file allocation table header
    const void* mSfnt;         // 0x10  file name table data
    const void* mFileNodes;    // 0x18  file allocation table entries
    s32 mFileCount;            // 0x20
    const void* mFileData;     // 0x28  start of the file data
    u32 mIsLittleEndian;       // 0x30  entries need to be byte-swapped when this is zero
};

static_assert(sizeof(ArcExtractor) == 0x38, "ArcExtractor size");

}  // namespace nn::ui2d
