#ifndef _CORE_TESTERBUS_DMADATALAYOUT_H_
#define _CORE_TESTERBUS_DMADATALAYOUT_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    


#ifdef __cplusplus  // Support inclusion in C type kernel drivers.

namespace LTXC
{
	namespace Core {
#endif
		//------------------------------------------------------------------------

		typedef union { // Order defined for proper structure on x86 family CPUs.
			struct {
				unsigned int data; // Layout matches HW layout.
				unsigned int addr; // Bits 31-24 used for internal controls.
			} hw; // Type0 layout.
			struct { // Reverse order.
				unsigned int addr; // Bits 31-24 used for internal controls.
				unsigned int data; // Layout matches HW layout.
			} rev; // Type1 layout.
#ifdef _WINDOWS
			unsigned __int64 whole;
#else
			unsigned long long whole;
#endif
		} DmaScatterData;

		//------------------------------------------------------------------------

		enum BufferedAccessElemTypes { // BufferedAccessData.sData.hw.Addr type coding.
			AccessTypeRegWr=0x00000000,
			AccessTypeRegRd=0x10000000, // readArray[hw.data] = readResult;
			AccessTypeDmaWr=0x20000000, // Dma block pointers in next word. 
			AccessTypeDmaSc=0x30000000,
			AccessTypeDmaRd=0x40000000, 
			AccessTypeIndRd=0x50000000, // Indirect read to given address.
			AccessTypeXfrRt=0x60000000, // Estimated DMA transfer rate
			AccessTypeSqITm=0x70000000, // DataSeq init timer
			AccessTypeSqWTm=0x80000000, // DataSeq wait for timer
			AccessTypeSqWTg=0x90000000, // DataSeq wait for non-timer tag
			AccessTypeMemWr=0xA0000000, // Memblock access, Wr/Rd, pointer in next word
			AccessTypeMemRd=0xB0000000, // +Mem address increments for each word read.
			AccessTypeMfifoRd=0xC0000000, // Measure FIFO read
			AccessTypeFMask=0xF0000000 
		};

		//------------------------------------------------------------------------
#if defined(__KERNEL__) || !defined(__LP64__)
		typedef union {
			DmaScatterData sData; // hw.addr bits 31-24 Coded with BufferedAccessElemTypes.
#ifdef __KERNEL__      // For kernel compatibility with 32 bit apps
			unsigned int         wDma; // Type2:   Prior word indicates type & Func
			unsigned int         sDma; // Type3:   Prior word indicated type
			unsigned int         rDma; // Type4/5: Prior word indicates type & Func
			unsigned int         pTag; // Type9:   Prior word indicates type. Tag managed by DataSequencerBuffer 
#else                  // For application compilation
			const int            *wDma; // Type2:   Prior word indicates type & Func
			const DmaScatterData *sDma; // Type3:   Prior word indicated type
			int                  *rDma; // Type4/5: Prior word indicates type & Func
			void                 *pTag; // Type9:   Prior word indicates type. Tag managed by DataSequencerBuffer 
#endif
		} BufferedAccessData;
#endif

#ifdef __LP64__
		typedef union {
			DmaScatterData sData; // hw.addr bits 31-24 Coded with BufferedAccessElemTypes.
			const int            *wDma; // Type2:   Prior word indicates type & Func
			const DmaScatterData *sDma; // Type3:   Prior word indicated type
			int                  *rDma; // Type4/5: Prior word indicates type & Func
			void                 *pTag; // Type9:   Prior word indicates type. Tag managed by DataSequencerBuffer 
		} BufferedAccessData64;
#ifndef __KERNEL__
typedef BufferedAccessData64 BufferedAccessData;
#endif
#endif

		//------------------------------------------------------------------------
#ifdef __cplusplus
	}
}
#endif
#endif //_CORE_TESTERBUS_DMADATALAYOUT_H_
