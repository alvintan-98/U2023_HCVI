
#ifndef WID_MANAGER_COMMON_HXX
#define WID_MANAGER_COMMON_HXX

#include <PrimitiveArrays.hxx>

class GenDataBlock;

#define EVZ_HASH_TABLE_SIZE 0x400          /* Must be a power of 2 */
#define EVZ_NO_SIGNATURE -1


typedef IntArray evz_GenDataIdArray;
typedef Int2dArray evz_GenDataId2dArray;

typedef int ev_WFCompilerIndex; /* I would prefer to make this a separate type (or class)
                                        so the compiler would detect mismatches. But
                                        I'll settle this for now. (DVO 9/24/91).
                                        This is an index into the WFCompilerList in the
                                         WidManager.  -1 indicates invalid value. */

typedef int ev_GenDataId;       /* An index into a table that points to data. 0 means unused.
                                This is used as a general mechanism to handle data
                                for Mem1 and for Global Drive and Global Compare Timeset
                                maps. */

enum evW_GenDataType {
    EVw_RawData,                        /* normal raw data */
    EVw_CompositeDataId,                /* site composite data id list */
    EVw_NoDataType
};
const char *evW_GenDataTypeName (evW_GenDataType d_type);

enum evW_WidOptimizeRule {
   EVw_OptWFMemory,                     /* normal waveform memory optimization */
   EVw_OptAllPossible,                  /* maximum compression needed */
   EVw_NoOptNeeded
};
 
enum evW_VectorAttributes {
    EVw_NormalVec,                      /* Normal, times one vector */
    EVw_TimesTwoA,                      /* Times two (FDM, EFM, etc.), A vector */
    EVw_TimesTwoB,                      /* Times two (FDM, EFM, etc.), B vector */
    EVw_NotOwnedVec                     /* This vector is not owned by this WidManager */
};

enum evW_WidStatusT {
    EVw_FirstResolve		= 0x00000000,
    EVw_MemSelAccessed		= 0x00000001,
    EVw_ForceReload		= 0x00000002,
    EVw_CGwidDirty		= 0x00000004,
    EVw_HasCGwids		= 0x00000008,
    EVw_DeleteLoader		= 0x00000010,
    EVw_MarkerNeedsResolve	= 0x00000020,
    EVw_PeriodNeedsResolve	= 0x00000040,
    EVw_ExcessivePeriodTS	= 0x00000100,
    EVw_ExcessiveMarkerTS	= 0x00000200,
    EVw_PeriodNeedsNotify       = 0x00000400,
    EVw_MarkerNeedsNotify       = 0x00000800,
    EVw_HWMMarkerNeedsNotify    = 0x00001000,
    EVw_HDMMarkerNeedsNotify    = 0x00002000,
    EVw_HFMMarkerNeedsNotify    = 0x00004000,
    EVw_ActiveSeqType		= 0x00030000       /* two bits with ev_AttrType put in them */
};

/****************************************************************************************
 ****************************************************************************************
 **************************                              ********************************
 **************************     The General Data Tables  ********************************
 **************************                              ********************************
 ****************************************************************************************
 ****************************************************************************************/

/*---------------------------------------------------------------------------------------
				GenDataBlock
 ---------------------------------------------------------------------------------------*/

class GenDataBlock : public BaseSharedObject {
	private:
		int32		signature;
		ev_GenDataId	data_id;
		int		usage_count;	

		IntArray	Data;
		int		NumDataElements;
		IntArray	Mask;
		int		NumValidElements;
		evW_GenDataType DType;
	public:
		GenDataBlock();
		GenDataBlock(const int *new_data, int num_words, ev_GenDataId new_data_id, int32 new_signature, 
				evW_GenDataType d_type = EVw_RawData);
		~GenDataBlock();


	int32		Signature()			{ return signature; };
	int		Hash()				{ return signature & (EVZ_HASH_TABLE_SIZE-1); };
	ev_GenDataId	DataId()			{ return data_id; };
	int		UsageCount()			{ return usage_count; };
	int32		*GetData()			{ return Data.GetArray(); };
	int		NumDataWords()			{ return NumDataElements; };

	int		IncUsageCount()			{ return ++usage_count; };
	int		DecUsageCount()			{ return --usage_count; };

        int             *GetMask (int &NumWords, int &NumValid, char *InvalidData, int byte_size);      
							/* Will generate Mask if needed */
 
        evW_GenDataType GetDataType () const            { return DType; };
 
        void            DebugDump (FILE *fout = stderr, int indent = 0);

        //Solve of hiding the base class method with the new compiler workshop 6
        void DebugDump(FILE *fout, int indent) const {
          BaseSharedObject::DebugDump( fout, indent); };

        const   char*   Id () const;
 
};                      /* class GenDataBlock */

#endif
