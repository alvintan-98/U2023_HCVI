/*  
   Author:       Gerald Chan
   Module:       EVe_TestRedundancy.cxx
   Created:      August 1998
   Description:  
  
   History:
     05-14-99  vas  Added missing calls to datalog methods (SPR LTXun03101)
*/

#include <etic/EVe_TestRedundancy.hxx>
#include <MemoryDescriptor.hxx>
#include <tpa.h>
#include <math.h>
#if !defined(TPA)
#include <RunTimeData.hxx>
#include <ev_datalog.hxx>
#endif

/*
 * On the STE system, APSET is the board that collect FLM information. 
 * 
 * Fails are collected on a bit by bit basis starting with bit 0.
 * The algorithm is to first scan in the Y direction for bit line fails.
 * Then scan in the X direction for the word line fails. Afterward, only
 * the rows with bit line or word line fails are cleared. By so doing, we
 * should be left only with random fails which we can catch by searching
 * in either the Y or the X direction only and not both.
 * 
 * Example: 
 *     ------> Y
 *     +-+-+-+-+-+-+-+-+
 *  |  |F| | | |F| | | |
 *  |  +-+-+-+-+-+-+-+-+
 *  |  |F| | | | | |F| |
 *  |  +-+-+-+-+-+-+-+-+
 *  |  |F| |F|F|F| | | |
 * \|/ +-+-+-+-+-+-+-+-+
 *  V  |F| | | | | | | |
 *     +-+-+-+-+-+-+-+-+
 *  X  |F|F|F|F|F|F|F|F|
 *     +-+-+-+-+-+-+-+-+
 *     |F| | | |F| | | |
 *     +-+-+-+-+-+-+-+-+
 *     |F| | | |F| | | |
 *     +-+-+-+-+-+-+-+-+
 *     |F| | | |F| | | |
 *     +-+-+-+-+-+-+-+-+
 * 1) Scan X (bit line):
 *    Y = 0: Bit line fail found. Captured.
 *    Y = 1: One random fail is found, ignored.
 *    Y = 2: Two random fails are found, ignored.
 *    Y = 3: Two random fails are found, ignored.
 *    Y = 4: One bit line fail and two random fails are found.  The fail at location
 *           Y = 4, X = 0 is processed. The fail at location Y = 4, X = 2 is ignored
 *           since this fail can be collected as part of a word line fail. Finally,
 *           the lone bit line fail is captured.
 *           Note: All random fails that are on the same column or row of a bit/word line
 *           fails are captured as they are found. By so doing, we can clear the entire
 *           row or column that have bit/word line fail.
 *    Y = 5: One random fail is found, ignored.
 *    Y = 6: Two random fails are found, ignored.
 *    Y = 7: One random fail is found, ignored.
 * 2) Scan the Y (word line):
 *    X = 0: Two random fails are found, ignored.
 *    X = 1: Two random fails are found, ignored.
 *    X = 2: One word line fail and one random fail are found. The random fail is ignored
 *           since it is part of a bit line fail. The word line fail is captured.
 *    X = 3: One random fail is found, ignored.
 *    X = 4: Word line fail found. Captured.
 *    X = 5: Two random fails are found, ignored.
 *    X = 6: Two random fails are found, ignored.
 *    X = 7: Two random fails are found, ignored.
 * 3) Clear all columns and rows containing bit and word line fails and any random fails
 *    happen to be on the same row/column. 
 *     ------> Y
 *     +-+-+-+-+-+-+-+-+
 *  |  | | | | | | | | |
 *  |  +-+-+-+-+-+-+-+-+
 *  |  | | | | | | |F| |
 *  |  +-+-+-+-+-+-+-+-+
 *  |  | | | | | | | | |
 * \|/ +-+-+-+-+-+-+-+-+
 *  V  | | | | | | | | |
 *     +-+-+-+-+-+-+-+-+
 *  X  | | | | | | | | |
 *     +-+-+-+-+-+-+-+-+
 *     | | | | | | | | |
 *     +-+-+-+-+-+-+-+-+
 *     | | | | | | | | |
 *     +-+-+-+-+-+-+-+-+
 *     | | | | | | | | |
 *     +-+-+-+-+-+-+-+-+
 * 4) Process remaining fails.
 *    Only need to scan the Y to catch all remaining random fails.
 *
 */
ETIC_DEFINITIONS (EVe_TestRedundancy);

/*################################################################*/

#if !defined(TPA)

/*################################################################
  ##### ETIC constructor
  ################################################################*/
EVe_TestRedundancy::
EVe_TestRedundancy (
#if !defined(TPA)
		BaseSymbol *mem_descr, 
		BaseSymbol *bitmap_holder, 
#else
		void *mem_descr, 
		void *bitmap_holder, 
#endif
		int32 xstart,
		int32 xstop,
		int32 ystart,
		int32 ystop,
		const ev_MinorId& minor_id, 
		const char *source_file, 
		unsigned32 line_num) : 
		EVe_BaseEtic (TPA_EticId, LocalEticName, source_file, line_num, minor_id),
		WritePtr (0),
		ReadPtr (0),
		LastWritePtr (0x7FFFFFFF),
		XStart (xstart),
		XStop (xstop),
		YStart (ystart),
		YStop (ystop)
{
	EV_ASSERT0 (mem_descr -> GetType () == EV_MEMORY_DESCRIPTOR, "Memory Descriptor object expected.");
	MemoryDescriptor = (EV_MemoryDescriptor *)mem_descr;
	EV_ASSERT0 (bitmap_holder -> GetType () == EV_MEMORY_BITMAP, "Memory BitMap object expected.");
	MemoryBitMapHolder = (EV_BitMapContainer *) bitmap_holder;
	MemoryBitMap = (*MemoryBitMapHolder)[0];
	MemoryBitMap -> Reset ();
	MemoryBitMap -> MemoryDescriptor (MemoryDescriptor);
	DataBits = MemoryDescriptor -> DataSize ();
	const EVMD_BusDescriptor *x_bus = MemoryDescriptor -> BusDescriptor (EVMD_ADDRESS_FIELD_ATTR);
	XBits = (x_bus != NULL) ? x_bus -> BusSize () : 0;
	const EVMD_BusDescriptor *y_bus = MemoryDescriptor -> BusDescriptor (EVMD_SADDRESS_FIELD_ATTR);
	YBits = (y_bus != NULL) ? y_bus -> BusSize () : 0;
	memset (BitsToLog, (char)FALSE, sizeof (char) * EVMD_MAX_OUTPUT_BIT);
}

void EVe_TestRedundancy::
DataLog (FILE *, int) const
{
    EV_RedundancyDlog *dlog = new EV_RedundancyDlog;
    dlog->SetFile(__FILE__);
    dlog->SetLine(__LINE__);
    dlog -> SetBitMapPtr ((void*) MemoryBitMapHolder);
    dlog -> DlogImmediateFormats();
}

/*################################################################
  ##### Handshake routine with TPA.  Data is transfered back and
  ##### forth, as needed.
  ################################################################*/
void EVe_TestRedundancy::
TriggerAfterHook () const
{
	const int VIRT_BUFF_SIZE = 10240;
	EVe_TestRedundancy* Ptr = (EVe_TestRedundancy*) this;
	EV_FlmyInfo LocalData;
	EV_MemoryBitMapHeader header (0, 0, 0, 0, (1 << XBits) - 1, (1 << YBits) - 1, DataBits); 
	MemoryBitMap -> Header (header);
	EV_FlmyInfo sparse[VIRT_BUFF_SIZE];
	int32 num_sparse = 0;
	EV_FlmyInfo rowcol[VIRT_BUFF_SIZE];
	int32 num_rowcol = 0;
	while ((LastWritePtr > ReadPtr) && (tr_sp->reset_flag == EVs_RUN_MODE)) {
		if (ReadPtr < WritePtr) {
			LocalData =((EV_FlmyInfo*) DataBuff)[ReadPtr % EVs_COMM_BUFF_SIZE];
			switch (LocalData.SparseFail.GetHeader()) {
				case EV_Sparse:
					if (num_sparse >= VIRT_BUFF_SIZE) {
						MemoryBitMap -> AddSparseFailRecord (sparse, num_sparse);
						num_sparse = 0;
					}
					sparse[num_sparse++] = LocalData;
					break;
				case EV_RowCol:
					if (num_rowcol >= VIRT_BUFF_SIZE) {
						MemoryBitMap -> AddRowColFailRecord (rowcol, num_rowcol);
						num_rowcol = 0;
					}
					rowcol[num_rowcol++] = LocalData;
					break;
			}
			Ptr -> ReadPtr++;
#if defined(APG_DEBUG)
		} else {
			TR_DEBUG3 (APG_SELECT, BIT_30, 0, 
				"Blocked by TPA. ReadPtr = %d, WritePtr = %d, LastWritePtr = %d",
				ReadPtr, WritePtr, LastWritePtr);
#endif
		}
        }
	if (num_sparse > 0) {
		MemoryBitMap -> AddSparseFailRecord (sparse, num_sparse);
	}
	if (num_rowcol > 0) {
		MemoryBitMap -> AddRowColFailRecord (rowcol, num_rowcol);
	}
} 
#endif

/* ******************************************************************************/
#if defined(TPA)
#include <tpa_context.h>
#include <standard_cal.h>
#include <tpa.h>

void EVe_TestRedundancy::
Execute()
{
}

#endif  

// *****************************************************************************
#if !defined(TPA)
boolean
EV_Test_Redundancy (BaseSymbol *, BaseSymbol *, int32, int32, int32, int32, const ev_MinorId&, char *, unsigned32)
{
	return FALSE;
}

boolean
ev_test_redundancy (BaseSymbol *mem_descr, 
            BaseSymbol *bitmap, 
            int32 xstart,
            int32 xstop,
            int32 ystart,
            int32 ystop,
            const ev_MinorId& minor_id,
            char *source_file,
            unsigned32 line_num )
{
   Region_Timer rt( "ev_test_redundancy", __FILE__, __LINE__, 0 );
    return EV_Test_Redundancy (mem_descr, bitmap, xstart, xstop, ystart, ystop, minor_id, source_file, line_num);
}
#endif//#if !defined(TPA)

