//                                                                  
// Author: Gerald Chan                                                 
// Module: EVe_TestRedundancy.hxx                                        
// Created: August 1998       
// Description: 
//

#include <etic/BaseEtic.hxx>
#include <Profiler/Region_Timer.hxx>

#ifndef MEMORY_BITMAP_HXX
#include <MemoryBitMap.hxx>
#endif

#ifndef MEMORY_DESCRIPTOR_HXX
#include <MemoryDescriptor.hxx>
#endif

#define EVs_COMM_BUFF_SIZE              256

/**********************************************************************
			EVe_TestRedundancy
 *********************************************************************/
class EVe_TestRedundancy : public EVe_BaseEtic {
    public:
	enum ReturnStatus {                     // Status of the DUT on a per Data Bit basis.
		ERROR = -1, 
		NO_FAILS_FOUND = 0,             // Memory is passing.
		FAILS_FOUND = 1,                // Both sparse and row/col fails found.
		ONE_SPARSE_FAIL,                // Only a single sparse fail is found.
		MULTI_SPARSE_FAILS              // Multiple sparse fails are found. No row/col fails found.
	};
	EVe_TestRedundancy (
#if !defined(TPA)
				BaseSymbol *mem_descr, 
				BaseSymbol *bitmap, 
#else
				void *mem_descr, 
				void *bitmap, 
#endif
				int32 xstart,
				int32 xstop,
				int32 ystart,
				int32 ystop,
				const ev_MinorId& minor_id = ev_MinorId::NIL,
				const char *source_file = __FILE__, unsigned32 line_num = __LINE__);
#if defined(TPA)
	void SetupAddressingRange (int32 flm_width);
#endif
	virtual void TriggerAfterHook() const;
	virtual void DataLog(FILE *, int mode) const;

    private:
#if !defined(TPA)
	EV_MemoryDescriptor *	MemoryDescriptor;
	EV_BitMapContainer *	MemoryBitMapHolder;
	EV_MemoryBitMap *	MemoryBitMap;
#else
	void *			MemoryDescriptor;
	void *			MemoryBitMapHolder;
	void *			MemoryBitMap;
#endif
	int32			DataBits;
	int32			XBits;
	int32			YBits;
	volatile int		WritePtr;			// Communication stuff
	volatile int		ReadPtr;
	volatile int		LastWritePtr;
	volatile EV_FlmyInfo	DataBuff[EVs_COMM_BUFF_SIZE];
	char			BitsToLog[EVMD_MAX_OUTPUT_BIT];
	int			BitsTranslation[EVMD_MAX_OUTPUT_BIT];
	int32			XStart;
	int32			XStop;
	int32			YStart;
	int32			YStop;

	ETIC_DECLARATIONS (EVe_TestRedundancy);
};

#if !TPA

boolean
ev_test_redundancy (BaseSymbol *mem_descr, 
			BaseSymbol *bitmap, 
			int32 xstart,
			int32 xstop,
			int32 ystart,
			int32 ystop,
			const ev_MinorId& minor_id = ev_MinorId::NIL,
			const char *source_file            = __FILE__,
			unsigned32 line_num          = __LINE__);
            
#endif
