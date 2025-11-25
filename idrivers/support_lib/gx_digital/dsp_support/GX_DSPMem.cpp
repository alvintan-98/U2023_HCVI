#include "GX_DSPMem.h"
#include "GX_DSPCommon.h"

using namespace std;

namespace GX_DSPSEND {
// NAMESPACE //////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

RspMemChunk::RspMemChunk(uint32_t chunkAddr, uint32_t chunkSize)
{
    mChunkAddr = chunkAddr;
    mChunkSize = chunkSize;
}

////////////////////////////////////////////////////////////////////////////////
RspMemChunks::iterator RspMemChunks::findByAddr(uint32_t addr)
{
    iterator it = begin();

    while (it != end())
    {
        RspMemChunk& chunk = *it;

        if (chunk.mChunkAddr > addr)
        {
            break;
        }

        it++;
    }
    return it;
}

////////////////////////////////////////////////////////////////////////////////
RspMemChunks::iterator RspMemChunks::findBySize(uint32_t size)
{
    iterator it = begin();

    while (it != end())
    {
        RspMemChunk& chunk = *it;

        if (chunk.mChunkSize >= size)
        {
            break;
        }

        it++;
    }
    return it;
}

////////////////////////////////////////////////////////////////////////////////
RspMem::RspMem(uint32_t base, uint32_t unitSize, uint32_t memSize)
{
    mBase = base;
    mUnitSize = unitSize;
    mAvail = 0;
    add(0, memSize);
}

////////////////////////////////////////////////////////////////////////////////
uint32_t RspMem::alloc(uint32_t size)
{
    uint32_t addr = -1;

    size = CEILM(size, mUnitSize);

    iterator it = findBySize(size);

    if (it == end())
    {
        collect();
        it = findBySize(size);
    }

    if (it != end())
    {
        RspMemChunk& chunk = *it;

        addr = chunk.mChunkAddr;
        chunk.mChunkAddr += size;
        chunk.mChunkSize -= size;

        mAllocated.insert(make_pair(addr, size));

        if (chunk.mChunkSize == 0)
        {
            erase(it);
        }

        mAvail -= size;
    }

    return addr;
}

////////////////////////////////////////////////////////////////////////////////
void RspMem::collect()
{
    iterator prev = begin();

    while (prev != end())
    {
        iterator next = prev + 1;

        if (next != end())
        {
            RspMemChunk& chunkPrev = *prev;
            RspMemChunk& chunkNext = *next;

            if (chunkPrev.mChunkAddr + chunkPrev.mChunkSize == chunkNext.mChunkAddr)
            {
                chunkPrev.mChunkSize += chunkNext.mChunkSize;
                erase(next);
                prev = begin();
            }
            else prev++;
        }
        else prev++;
    }
}

////////////////////////////////////////////////////////////////////////////////
void RspMem::free(uint32_t memAddr)
{
    uint32_t memSize = mAllocated[memAddr];

    mAllocated.erase(memAddr);

    if (memSize)
    {
        RspMemChunks::iterator it = findByAddr(memAddr);
        RspMemChunks::insert(it, RspMemChunk(memAddr, memSize));
    }
}

////////////////////////////////////////////////////////////////////////////////
void RspMem::add(uint32_t addr, uint32_t size)
{
    if (size)
    {
        mAvail += size;
        uint32_t memAddr = addr + mBase;
        RspMemChunks::iterator it = findByAddr(memAddr);
        RspMemChunks::insert(it, RspMemChunk(memAddr, size));
    }
}

////////////////////////////////////////////////////////////////////////////////
}// NAMESPACE //////////////////////////////////////////////////////////////////



