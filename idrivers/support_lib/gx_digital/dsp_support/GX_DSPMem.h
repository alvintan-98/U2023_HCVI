#pragma once
#include <vector>
#include <map>
#include <stdint.h>

namespace GX_DSPSEND {
// NAMESPACE ///////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class RspMemChunk
{
public:
    uint32_t mChunkAddr;
    uint32_t mChunkSize;
    public:
    RspMemChunk(uint32_t chunkAddr = 0, uint32_t chunkSize = 0);

};

class RspMemChunks: public std::vector<RspMemChunk>
{
public:
    iterator findByAddr(uint32_t addr);
    iterator findBySize(uint32_t size);
};

class RspMem: public RspMemChunks
{
public:
    std::map<uint32_t, uint32_t> mAllocated;
    uint32_t mAvail;
    uint32_t mBase;
    uint32_t mUnitSize;

public:

    RspMem(uint32_t base = 0, uint32_t unitSize = 32, uint32_t memSize = 1024);

    uint32_t alloc(uint32_t size);
    void collect();
    void free(uint32_t memAddr);
    void add(uint32_t addr, uint32_t size);
    void dump();
};

////////////////////////////////////////////////////////////////////////////////
}// NAMESPACE //////////////////////////////////////////////////////////////////

