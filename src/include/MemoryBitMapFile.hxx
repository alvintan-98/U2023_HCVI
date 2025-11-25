#ifndef MEMORY_BITMAP_FILE_HXX
#define MEMORY_BITMAP_FILE_HXX

#include "Multisite.hxx"

#include <stdio.h>
#include <EV_FlexFile.h>

class EV_MemoryBitMap;

class EV_MemoryBitMapFileData : public EVf_Section {
private:
	EV_MemoryBitMap *bitmap;

public:
        EV_MemoryBitMapFileData(EV_MemoryBitMap* bm);
        ~EV_MemoryBitMapFileData ();

        int FlexRead();
        int FlexWrite();

        void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
        const char* Id() const;
};

class EV_MemoryBitMapContainerFileData : public EVf_Section {
public:
	struct MultipleBitMapInfo {
		int MaxSite;
		int Sites[ev_MaxSite];
	};
private:
	MultipleBitMapInfo *bitmap_info;

public:
        EV_MemoryBitMapContainerFileData(MultipleBitMapInfo* s);
        ~EV_MemoryBitMapContainerFileData ();

        int FlexRead();
        int FlexWrite();

        void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
        const char* Id() const;
};

#endif
