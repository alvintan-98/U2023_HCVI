#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// 
// NamedBuffer::CpiDmaReadContext- Provides a stack context object to register the CpiRegBus for dma access.
//
#include "data_buffer/BufferManager.h"

namespace LTXC {
    namespace Phoenix { class CpiRegBus; }  // Forward declaration.

    namespace NamedBuffer { 

        class CpiDmaReadContext : public RuntimeManager::BufferWriter { // adds this to list of buffers we query the kernel driver for DMA progress.
            Phoenix::CpiRegBus &_regBus;
            const ulong64       _bytesToXfer; // Full size of dma sequence, could be broken into sections.
            ulong64             _offsBytes; // offset to current section.
            ulong64             _currBytes; // includes offset
            ulong64             _lastDma;   // Size from last setDmaCurrBytes.
        public:
            class EnableUpdate {
                CpiDmaReadContext &_parent;
                ulong64 _sectionEnd; // Offset+dmaSize.
            public:
                EnableUpdate(CpiDmaReadContext&, ulong64 dmaSize, ulong64 offs=0);
                ~EnableUpdate();
            };
                
            CpiDmaReadContext(const RuntimeManager::TestGroup&, const DataBuffer::BufferHandle, Phoenix::CpiRegBus&, ulong64 bytesXfer);
            virtual ~CpiDmaReadContext(); // Upon destruction, deregisters self from list and marks buffer complete.
            Phoenix::CpiRegBus      &regBus() const { return _regBus; }
            ulong64             bytesToXfer() const { return _bytesToXfer; }
            bool setDmaCurrBytes(ulong64, bool isSim=false);
            CpiDmaReadContext(const CpiDmaReadContext&) = delete;
            CpiDmaReadContext &operator=(const CpiDmaReadContext&) = delete;
        };
    }
}
