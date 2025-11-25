/*************************************************************************

        Copyright:      (C) LTX 1989-1992. All rights Reserved

        Filename:       WSVectorDataStorage.cxx

        Purpose:
                Implements a class which is used to maintain the WorkSpace
                Vector Data memory. This class

                Debug Bits
                        VectorDataStorage       - PATTERN_WS bit_1 - bit_6
                        VectorOffsetData        - PATTERN_WS bit_7
                        VectorPtrData           - PATTERN_WS bit_8
                        VectorLoctorData        - PATTERN_WS bit_9
                        GetBlockFromWorkSpace   - PATTERN_WS bit_21
                        UpdateFile              - PATTERN_WS bit_22

***************************************************************************/
#include <algorithm>
#include <stdlib.h>
#include <memory.h>
#include <alloca.h>
#include <WSFileInterfaces.hxx>
#include <TIPattern.hxx>
#include <tr_error_handler.h>
#include <PatternGroup.hxx>
#include <ltxzip_obj.hxx>

const char *WSVectorDataStorage::Version = "WorkSpace Version 2.0";


#ifdef DO_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif

int GetVectorBlockSize()
{
    return (EV_VECTOR_BLOCK_SIZE*EPF_BLOCK_MULT);
}

const char *
WSVectorComponentToString(WSVectorComponent component)
{
    switch (component) {
        case EV_VECTOR_LABELS:
            return "Labels ";
        case EV_VECTOR_LEVELS:
            return "Pin Levels ";
        case EV_VECTOR_MICROINST:
            return "Micro Instruction ";
        case EV_VECTOR_WIDNUM:
            return "Wid Number ";
        case EV_VECTOR_COMMENTS:
            return "Comment ";
        case EV_INSTRUMENT_DATA:
            return "Instrument Data ";
        case EV_VECTOR_GWID:
            return "GWID Data ";
        case EV_VECTOR_PSEL_ID:
            return "Pattern Select Data ";
        case EV_VECTOR_DIRECTION_ID:
            return "Dir Data ";
        case EV_VECTOR_DOMAIN_GWID:
            return "Domain GWID Data ";
        case EV_VECTOR_DOMAIN_PSEL_ID:
            return "Domain Pattern Select Data ";
        case EV_VECTOR_DOMAIN_DIRECTION_ID:
            return "Domain Dir Data ";

        case EV_START_VECTOR_COMPONENTS:
        case EV_END_VECTOR_COMPONENTS:
        default:
            return "";
    }
}

/* ------------------------------------- VectorOffsetData Class functions --------------------------------- */

/****************************************************************************/
/*  VectorOffsetData : constructor                                          */
/****************************************************************************/
VectorOffsetData::VectorOffsetData(int vectors_per_block,
                                   int vector_offset,
                                   int vector_size,
                                   WSBlockFileChangeType file_change_type,
                                   WSBlockTesterChangeType tester_change_type) :
                                   BaseSharedObject(),
                                   offset(vector_offset),
                                   size(vector_size),
                                   file_offset(0),    // when this offset is added to the vector_offset the result is the Address
                                                      // that this section was stored as in the VTOC.
                                   file_change(file_change_type),
                                   tester_change(tester_change_type),
                                   block_dirty(0),
                                   vector_data(BASE_SHARED_SHMINFO, 1,  (int)EV_END_VECTOR_COMPONENTS),
                                   cache_vda(NULL),
                                   VectorsPerBlock(vectors_per_block),
                                   scan_data_offsets(BASE_SHARED_SHMINFO, 0, 1, 0),
                                   cache_scan_offsets(NULL),
                                   ScanBlockData(BASE_SHARED_SHMINFO, sizeof(int)*3)
{
    for (int ii = 0; ii < (int)EV_END_VECTOR_COMPONENTS; ii++) {
        if ((ii == EV_VECTOR_LEVELS) || (ii == EV_VECTOR_MICROINST) || (ii == EV_VECTOR_WIDNUM) ||
            (ii == EV_INSTRUMENT_DATA) ||
            (ii == EV_VECTOR_GWID) || (ii == EV_VECTOR_PSEL_ID) || (ii == EV_VECTOR_DIRECTION_ID) ||
            (ii == EV_VECTOR_DOMAIN_GWID) || (ii == EV_VECTOR_DOMAIN_PSEL_ID) || (ii == EV_VECTOR_DOMAIN_DIRECTION_ID))
            set_block_dirty((WSVectorComponent)ii, EV_WS_FILE_AND_TESTER_DIRTY);
        vector_data[ii].SetNull();
    }
}

/****************************************************************************/
/*  ~VectorOffsetData : destructor                                          */
/****************************************************************************/
VectorOffsetData::~VectorOffsetData()
{
    DisableCache();
    RemoveAllVectorComponents();
}

/****************************************************************************/
/*  set_vo_change_type : Describe the type of change to the file            */
/****************************************************************************/
void VectorOffsetData::
set_vo_file_change(WSBlockFileChangeType mod_type)
{
    if (mod_type == WSFileBlockNoChange)
        file_change = mod_type;
    else {
        // check the previous type of changes that were made to the block
        // to determine the cumulative change.

        switch (file_change) {
            case WSFileBlockNoChange:
                file_change = mod_type;
                break;
            case WSFileBlockInserted:
                if (mod_type == WSFileBlockRemoved) {
                    // this block did not exist in the file originally it can be removed
                }
                break;
            case WSFileBlockRemoved:
                if (mod_type == WSFileBlockInserted)
                    file_change = WSFileBlockDataAndAddressMod;
                break;
            case WSFileBlockDataMod:
                if (mod_type == WSFileBlockRemoved)
                    file_change = mod_type;
                else if (mod_type == WSFileBlockDataAndAddressMod || mod_type == WSFileBlockAddressMod)
                    file_change = WSFileBlockDataAndAddressMod;
                break;
            case WSFileBlockDataAndAddressMod:
                if (mod_type == WSFileBlockRemoved)
                    file_change = mod_type;
                break;
            case WSFileBlockAddressMod:
                if (mod_type == WSFileBlockRemoved)
                    file_change = mod_type;
                else if (mod_type == WSFileBlockDataAndAddressMod || mod_type == WSFileBlockDataMod)
                    file_change = WSFileBlockDataAndAddressMod;
                break;
        }
    }
}

/****************************************************************************/
/*  set_vo_tester_change: Describe the type of change to the tester.        */
/****************************************************************************/

void VectorOffsetData::
set_vo_tester_change(WSBlockTesterChangeType mod_type)
{
    if (mod_type == WSTesterBlockNoChange)
        tester_change = mod_type;
    else {
        if (tester_change != WSTesterBlockReload)  // once a block needs to be reloaded this will always be true
            tester_change = mod_type;
    }
}


#if !defined(STAND_ALONE)
void VectorOffsetData::
ChangeScanOffsets (int vec, int nvecs, int bsize)
{
  int ii = 0;
  int abs_nvecs = (nvecs < 0) ? -nvecs : nvecs;
  int nbsize = bsize + nvecs;
  if (nbsize > bsize) 	/* called by InsertVector */
    {
      if (vec < bsize)
	{
	  scan_data_offsets.PreSize (nbsize - 1);
	  int64 *ScanOffsets = scan_data_offsets.GetArray ();
	  int vecoff = vec + nvecs;
	  for (ii = nbsize - 1; ii >= vecoff; ii--)
	    ScanOffsets[ii] = ScanOffsets[ii - nvecs];
	  for (ii = 0; ii < nvecs; ii++)
	    ScanOffsets[vec + ii] = 0;
	}
      else if (vec == bsize) 
	{
	  // inserting vectors at the end of the pattern.
	  int64 *ScanOffsets = scan_data_offsets.GetArray ();
	  for (ii = 0; ii < nvecs; ii++)
	    ScanOffsets[vec + ii] = 0;
	}
    }
  else if ((nvecs < 0) && (vec < bsize))	/* called by DeleteVector */
    {
      int64 *ScanOffsets = scan_data_offsets.GetArray ();
      if ((vec + abs_nvecs) < (bsize - 1))
        {
	  					/* calculate the amount of cycles deleted */
          int endvec = vec + abs_nvecs;
          for (ii = endvec; ii < bsize; ii++)
            ScanOffsets[ii - abs_nvecs] = ScanOffsets[ii];
						/* clear out the end */
          for (ii = nbsize; ii < bsize; ii++)
            ScanOffsets[ii] = 0;
        }
      else
        for (ii = vec; ii < bsize; ii++)	/* clear out the vectors */
          ScanOffsets[ii] = 0;
    }
}
#endif



/****************************************************************************/
/*  BlockPagedIn :                                                          */
/****************************************************************************/
int VectorOffsetData::
BlockPagedIn(WSVectorComponent type) const
{
    return (!vector_data[(int)type].IsNull());
}

/****************************************************************************/
/*  block_file_dirty :                                                      */
/****************************************************************************/
int VectorOffsetData::
block_file_dirty(WSVectorComponent type) const
{
    int component_dirty = set_component(type, EV_WS_FILE_DIRTY);
    return (block_dirty & component_dirty);
}

/****************************************************************************/
/*  set_block_dirty :                                                       */
/****************************************************************************/
void VectorOffsetData::
set_block_dirty(WSVectorComponent type, EV_WSDirtyBits dirty)
{
    int component_dirty = set_component(type, dirty);
    block_dirty |= component_dirty;
}


/****************************************************************************/
/*  reset_block_file_dirty :                                                */
/****************************************************************************/
void VectorOffsetData::
reset_block_file_dirty(WSVectorComponent type)
{
    int component_dirty = set_component(type, EV_WS_FILE_DIRTY);
    block_dirty &= ~component_dirty;
}

/****************************************************************************/
/*  set_component :                                                         */
/****************************************************************************/
unsigned VectorOffsetData::
set_component(WSVectorComponent type, EV_WSDirtyBits bits) const
{
    unsigned dirty_bits = (unsigned)bits << ((int)type * 2);
    return dirty_bits;
}

/****************************************************************************/
/*  RemoveVectorComponent :                                                 */
/****************************************************************************/
void VectorOffsetData::
RemoveVectorComponent(WSVectorComponent type)
{
    void *vda = NULL;

    if (type <= EV_START_VECTOR_COMPONENTS || type >= EV_END_VECTOR_COMPONENTS)
        return;

    if ((vda = vector_data[(int)type].dref()) != NULL) {
        switch (type) {
            case EV_VECTOR_LEVELS: {
                WSLevelsPinDataArray *levels_vda = (WSLevelsPinDataArray*)vda;
                levels_vda->ClearContainers();
                delete levels_vda;
            }
                break;
            case EV_VECTOR_LABELS: {
                WSLabelsDataArray *labels_vda = (WSLabelsDataArray*)vda;
                labels_vda->ClearContainers();
                delete labels_vda;
            }
                break;
            case EV_VECTOR_COMMENTS: {
                WSCommentDataArray *comment_vda = (WSCommentDataArray*)vda;
                comment_vda->ClearContainers();
                delete comment_vda;
            }
                break;
            case EV_INSTRUMENT_DATA: {
                WSBlockInstrumentDataArray *instrument_vda = (WSBlockInstrumentDataArray*)vda;
                instrument_vda->ClearContainers();
                delete instrument_vda;
            }
                break;
            case EV_VECTOR_MICROINST:
            case EV_VECTOR_WIDNUM:
            case EV_VECTOR_GWID:
            case EV_VECTOR_PSEL_ID:
            case EV_VECTOR_DIRECTION_ID:
            case EV_VECTOR_DOMAIN_GWID:
            case EV_VECTOR_DOMAIN_PSEL_ID:
            case EV_VECTOR_DOMAIN_DIRECTION_ID:
            case EV_START_VECTOR_COMPONENTS:
	case EV_END_VECTOR_COMPONENTS: {
		VectorDataArray* ivda = (VectorDataArray*)vda;
		delete ivda;
	         }
                break;
        }
        vector_data[(int)type].SetNull();
    }
}

/****************************************************************************/
/*  RemoveAllVectorComponent - cleans out vector data for a block           */
/****************************************************************************/
void VectorOffsetData::
RemoveAllVectorComponents()
{
    for (int ii = 0; ii < (int)EV_END_VECTOR_COMPONENTS; ii++)
        RemoveVectorComponent((WSVectorComponent)ii);
}

/****************************************************************************/
/*  EnableCache : enables caching of vector data array pointers             */
/****************************************************************************/
void VectorOffsetData::
EnableCache()
{
    if (cache_vda) delete[] cache_vda;
    cache_vda = new void*[EV_END_VECTOR_COMPONENTS];
    for (int count = 0; count < EV_END_VECTOR_COMPONENTS; count++) {
        cache_vda[count] = vector_data[count].dref();

        // check to see if tehe component is used or not
        if (cache_vda[count] == NULL)
            continue;

	switch(count) {
	case EV_VECTOR_LEVELS: 
	    {
		// make sure the correct version of EnableCache is called. EnableCache for
		// levels data creates an array of int16* that point to the levels data,
		// Enable cache for other data just caches a pointer to an int.
		// Enable cache should be virtual eventually.
		WSLevelsPinDataArray* lvda = (WSLevelsPinDataArray*)cache_vda[count];
		
		lvda->EnableCache();                // create the cache pointers for levels data
	    }
	    break;
	case EV_VECTOR_LABELS:
	case EV_VECTOR_COMMENTS:
	case EV_INSTRUMENT_DATA:
	    break;
	default: 
	    {
		VectorDataArray* vda = (VectorDataArray*)cache_vda[count];
		vda->EnableCache();
	    }
	}
    }
}

/****************************************************************************/
/*  DisableCache : disables caching of vector data array pointers           */
/****************************************************************************/
void VectorOffsetData::
DisableCache()
{
    if (cache_vda) {
        for (int count = 0; count < EV_END_VECTOR_COMPONENTS; count++) {
            if (cache_vda[count] == NULL)
                continue;

	    switch(count) {
	    case EV_VECTOR_LEVELS: 
		{
		    // make sure the correct version of EnableCache is called. EnableCache for
		    // levels data creates an array of int16* that point to the levels data,
		    // Enable cache for other data just caches a pointer to an int.
		    // Enable cache should be virtual eventually.
		    WSLevelsPinDataArray* lvda = (WSLevelsPinDataArray*)cache_vda[count];
		    
		    lvda->DisableCache();                // create the cache pointers for levels data
		}
		break;
	    case EV_VECTOR_LABELS:
	    case EV_VECTOR_COMMENTS:
	    case EV_INSTRUMENT_DATA:
		break;
	    default: 
		{
		    VectorDataArray* vda = (VectorDataArray*)cache_vda[count];
		    vda->DisableCache();
		}
	    }
        }
        delete[] cache_vda;
        cache_vda = NULL;
    }
}

/****************************************************************************/
/*  InitBlockData :                                                         */
/****************************************************************************/
void *VectorOffsetData::
InitBlockData(WSVectorComponent type, int num_pins, int &storage_size, int decompileAllVectors, WSLevelsPinDataArray *decompilePinData)
{
    void *vda = NULL;

    storage_size = 0;
    if (!BlockPagedIn(type)) {
        switch (type) {
            case EV_VECTOR_LEVELS:
                if (decompileAllVectors == FALSE) {
#if !defined(STAND_ALONE)
                    vda = new(BASE_SHARED_SHMINFO) WSLevelsPinDataArray(BASE_SHARED_SHMINFO, 1, num_pins);
#else
                    vda = new WSLevelsPinDataArray(BASE_SHARED_SHMINFO, 1, num_pins);
#endif // !defined(STAND_ALONE)
                    storage_size =  num_pins *4;                   // PinDataArray size
                }
                else
                    vda = decompilePinData;
                break;
            case EV_VECTOR_LABELS:
#if !defined(STAND_ALONE)
                vda = new(BASE_SHARED_SHMINFO)  WSLabelsDataArray(BASE_SHARED_SHMINFO, 0, VectorsPerBlock);
#else
                vda = new WSLabelsDataArray(BASE_SHARED_SHMINFO, 0, VectorsPerBlock);
#endif // !defined(STAND_ALONE)
                storage_size = 4 * VectorsPerBlock;
		break;
            case EV_VECTOR_COMMENTS:
#if !defined(STAND_ALONE)
                vda = new(BASE_SHARED_SHMINFO)  WSCommentDataArray(BASE_SHARED_SHMINFO, 0, VectorsPerBlock);
#else
                vda = new WSCommentDataArray(BASE_SHARED_SHMINFO, 0, VectorsPerBlock);
#endif // !defined(STAND_ALONE)
                storage_size = 4 * VectorsPerBlock;
                break;
            case EV_VECTOR_MICROINST:
            case EV_VECTOR_WIDNUM:
            case EV_VECTOR_GWID:
            case EV_VECTOR_PSEL_ID:
            case EV_VECTOR_DIRECTION_ID:
            case EV_VECTOR_DOMAIN_GWID:
            case EV_VECTOR_DOMAIN_PSEL_ID:
            case EV_VECTOR_DOMAIN_DIRECTION_ID:
#if !defined(STAND_ALONE)
                vda = new(BASE_SHARED_SHMINFO)  VectorDataArray(BASE_SHARED_SHMINFO, -1, 1, VectorsPerBlock);
#else
                vda = new VectorDataArray(BASE_SHARED_SHMINFO, -1, 1, VectorsPerBlock);
#endif // !defined(STAND_ALONE)
                storage_size = 4 * VectorsPerBlock;
                break;
            case EV_INSTRUMENT_DATA:
#if !defined(STAND_ALONE)
                vda = new(BASE_SHARED_SHMINFO) WSBlockInstrumentDataArray(BASE_SHARED_SHMINFO);
#else
                vda = new WSBlockInstrumentDataArray(BASE_SHARED_SHMINFO);
#endif // !defined(STAND_ALONE)
                storage_size = 4;                 // InstrumentDataArray size
                break;
            case EV_START_VECTOR_COMPONENTS:
            case EV_END_VECTOR_COMPONENTS:
                return NULL;
            default:
                EV_ASSERT0 (FALSE, "unknown component type");
                return NULL;
        }

        vector_data[(int)type] = vda;
        if (decompileAllVectors) {
            if (cache_vda == NULL) {
                cache_vda = (void**) new VectorDataArray*[EV_END_VECTOR_COMPONENTS];
                memset(&cache_vda[0], 0, sizeof(int)*EV_END_VECTOR_COMPONENTS);
            }
            cache_vda[(int)type] = vda;
        }
    }
    else
        vda = GetVectorDataArray(type);

    return vda;
}

// -------------------------------------------------------------------------
// Allocate size bytes of memory for the index InstrumentData.
// It also defines the compression mode (EVf_WriteMode) to use for the BlockInstrumentData.
// If the memory was allocated for the index, it gets resized to the new size.
// Returns the change in size allocated (in case memory got reallocated).
// Note: Use GetInstrumentData(index) to get the data blob.
//       Use GetInstrumentDataSize(index) to get the size of data blob.
//       Use GetInstrumentDataMode(index) to get the compression mode of data blob.
// -------------------------------------------------------------------------
int VectorOffsetData::
AllocateInstrumentData(int index, int size, int mode)
{
    int changeInSize = 0;
    if ((index >= 0) && (size > 0)) {
        WSBlockInstrumentDataArray *instrument_vda = (WSBlockInstrumentDataArray*)(vector_data[(int)EV_INSTRUMENT_DATA].dref());
        if (instrument_vda != NULL) {
            changeInSize = instrument_vda->AllocateInstrumentData(index, size, mode);
            size = changeInSize;  // set the block size so we can find out the number of blocks, the size just has to be > 0
        }
    }
    return (changeInSize);
}

// -------------------------------------------------------------------------
// This method return BlockInstrumentData blob for the given data index.
// Caller is responsible for providing large enought buffer to store the block data blob information.
// The compressData flag identifies whether the blob data should be returned in LTXC proprietary zip format or uncompressed.
// Returns the number of data (bytes) returned in the buffer.
// Returns -1 (as error), for invalid block number or data index or buffer_size.
// Note: Normally called after AllocateInstrumentData(index, size, mode).
// -------------------------------------------------------------------------
int VectorOffsetData::
GetInstrumentData(int index, void* buffer, int buffer_size, bool compressData) const
{
    int tsDataSize = 0;
    WSBlockInstrumentDataArray *instrument_vda = (WSBlockInstrumentDataArray*)(vector_data[(int)EV_INSTRUMENT_DATA].dref());
    if (instrument_vda != NULL) {
        tsDataSize = instrument_vda->GetInstrumentData(index, buffer, buffer_size, compressData);
    }
    return (tsDataSize);
}

bool VectorOffsetData::
SetInstrumentData(int index, void* buffer, int buffer_size)
{
    bool status = false;
    WSBlockInstrumentDataArray *instrument_vda = (WSBlockInstrumentDataArray*)(vector_data[(int)EV_INSTRUMENT_DATA].dref());
    if (instrument_vda != NULL) {
        status = instrument_vda->SetInstrumentData(index, buffer, buffer_size);
    }
    return status;
}

// -------------------------------------------------------------------------


// -------------------------------------------------------------------------
// Returns the number of scan chains used in this parallel vector block.
// This is valid when the DataType for the workspace is EV_WS_NORMAL_VEC.
// -------------------------------------------------------------------------
int  VectorOffsetData::
GetNumScanDefintions() const
{
    int num_scan_defs = ScanBlockData.LargestDefined() +1;
    return num_scan_defs;
}

// -------------------------------------------------------------------------
// Returns the WSScanDefintion record which contains the ScanLength, ScanBlock
// where that scan chain is, and the ScanBlockEntryRecIndex for the begining
// of the scan chain.  This is valid when the DataType for the workspace is
// EV_WS_SCAN_VEC.
// -------------------------------------------------------------------------
WSScanDefinition&  VectorOffsetData::
GetScanDefintion(int scan_def_index)
{
    return (WSScanDefinition&)ScanBlockData[scan_def_index];
}

// -------------------------------------------------------------------------
//  Returns the number of ScanBlockEntries.
//  Th is method is only valid when the DataType for the workspace is
//  EV_WS_SCAN_VEC.
// -------------------------------------------------------------------------
int  VectorOffsetData::
GetNumScanBlockEntries() const
{
    int num_block_entry_recs = ScanBlockData.LargestDefined() +1;
    return num_block_entry_recs;
}

// -------------------------------------------------------------------------
//  Resizes the ScanBlockEntry array to the specified number of records.
//  This is valid when the DataType for the workspace is EV_WS_SCAN_VEC.
// -------------------------------------------------------------------------
void  VectorOffsetData::
ResizeScanBlockEntries(int num_entry_recs)
{
    ScanBlockData.PreSize(num_entry_recs-1);
}

// -------------------------------------------------------------------------
// Returns the ScanBlockEntry record for the specified index.
// -------------------------------------------------------------------------
WSScanBlockEntry&  VectorOffsetData::
GetScanBlockEntry(int scan_entry_index)
{
    return (WSScanBlockEntry&)ScanBlockData[scan_entry_index];
}


// -------------------------------------------------------------------------
// Returns True if the PatternType is UTL_SCAN_PAT
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
IsScanPattern() const
{

  PatternLV* patlv =  pattern_lv.dref();
  return (patlv != NULL) ? patlv->GetPatternType().GetPatternContent() == UTL_SCAN_PAT : false;
}


/****************************************************************************/
/*  DebugDump : display object information                                  */
/****************************************************************************/

void VectorOffsetData::
DebugDump(FILE *file, int indent) const
{
    fprintf (file, "%sOffset = %d\n", EV_NS(Indent(indent+1)), offset);
    fprintf (file, "%sSize = %d\n", EV_NS(Indent(indent+1)), size);
    fprintf (file, "%sFile Change Type = %d\n", EV_NS(Indent(indent+1)), file_change);
    fprintf (file, "%sTester Change Type = %d\n", EV_NS(Indent(indent+1)), tester_change);
    fprintf (file, "%sFile offset  = %d\n\n", EV_NS(Indent(indent+1)), file_offset);
}

/* ------------------------------------- VectorOffsetArray Class functions --------------------------------- */

/****************************************************************************/
/*  VectorOffsetArray : constructor                                         */
/****************************************************************************/
VectorOffsetArray::
VectorOffsetArray(const ev_ShmDebugInfo &debugInfo, int step_size, int start_size): VectorOffsetDataArray(debugInfo, step_size, start_size)
{
    // initially enable all the component types
    for (int ii = 0; ii < (int)EV_END_VECTOR_COMPONENTS; ii++)
        vector_data_selected[ii] = TRUE;
}

/****************************************************************************/
/*  operator[] : expand the array (if needed), return VectorLocatorDataPtr  */
/****************************************************************************/
VectorOffsetDataPtr &VectorOffsetArray::
operator[](int index)
{
    int size = GetSize();
    VectorOffsetDataPtr &ptr = VectorOffsetDataArray::operator[](index); // expand the array
    return ptr;
}

/****************************************************************************/
/*  operator[] : does not expand the array,  return VectorLocatorDataPtr    */
/****************************************************************************/
const VectorOffsetDataPtr &VectorOffsetArray::
operator[](int index) const
{
    int size = GetSize();
    const VectorOffsetDataPtr &ptr = VectorOffsetDataArray::operator[](index);
    return ptr;
}

/* ------------------------------------- VectorDataStorage Class functions --------------------------------- */

/****************************************************************************/
/*  WSVectorDataStorage   : default constructor                             */
/****************************************************************************/

WSVectorDataStorage::
WSVectorDataStorage (EVf_FlexToc *ws_toc,
                     const char* path_name,
                     const char* file_name,
                     EVf_OpenMode file_mode,
                     int ws_mode,
                     short* /* parameter_not_used */,
                     int /* parameter_not_used */,
                     const EV_Pgid /* parameter_not_used */,
                     PatternLV* lvptr,
                     int removable,
                     int disable_cache,
                     int data_type,
                     int data_ratio,
                     const std::vector<int> pinsVector) :
    BaseSharedObject(),
    Num_blocks(EV_NUM_VECTOR_BLOCKS),
    Num_pins(0),
    vector_offsets(BASE_SHARED_SHMINFO, 8, EV_NUM_VECTOR_BLOCKS),
    Path_name(path_name, BASE_SHARED_SHMINFO),
    File_name(file_name, BASE_SHARED_SHMINFO),
    file_open_mode(file_mode),
    work_space_mode (ws_mode),
    FileDirtyBits(WS_GlobalBitsClear),
    WSPins(BASE_SHARED_SHMINFO, (const int*)(pinsVector.data()), pinsVector.size(), -1, 1),
    pattern_lv(lvptr),
    UsageCount(0),
    WorkSpaceRemovable(removable),
    VectorBlockSize(2 * GetVectorBlockSize()),
    PatternType(lvptr->GetPatternType()),
    DataType(data_type),
    ContainsTSDataObjs(false),
    BlockAllocated(true),
    VectorsPerBlock(GetVectorBlockSize()),
    CurrentBlockNum (0),
    ScanDefinitionIndex(0),
    CurrentVector(-1),
    DecompileCacheEnabled(FALSE),
    LastVectorInBlock(0),
    PatternSize(0),
    CurrentVectorBlock(NULL),
    GlobalInstrumentDataArray(BASE_SHARED_SHMINFO),
    GlobalInstrumentDataArraySize(BASE_SHARED_SHMINFO, 0),
    GlobalInstrumentDataArrayMode(BASE_SHARED_SHMINFO, EVf_DefaultWriteMode),
    BinaryRevision((ws_toc != NULL) ? ws_toc->GetValue1() : 0), // Get the binary revision from the main TOC.
    DataRatio(data_ratio),
    DecompileAllVectors(FALSE),            // Flag to tell the Workspace to cache the pin data also.
    DecompilePinData (NULL)                // This is used only when decompiling the entire pattern (i.e.,

{
#if !defined(STAND_ALONE)
    extern int ev_i_am_object_mgr;
#endif
    if (DataRatio > 1) {
        // Update the VectorsPerBlock to exactly fit DataRatio vectors (e.g., DataRatio=3, (8192/3)*3 = 8190)
        VectorsPerBlock = (VectorsPerBlock / DataRatio) * DataRatio;
    }

    int max_pin_index = WSPins.Max(0, WSPins.LargestDefined());
    Num_pins = ((max_pin_index >= 0) ? WSPins[max_pin_index] : -1) + 1;
    int status;
    // Vx250 mode on the DNT does not use the levels component of the workspace
    // it uses the indirect vector data componenet instead.
    switch (DataType) {
        case EV_WS_INSTRUMENT_DATA:
            DeselectAllVectorComponents();
            vector_offsets.SelectVectorComponent(EV_INSTRUMENT_DATA);
            ContainsTSDataObjs = true;
            break;
        case EV_WS_NORMAL_VEC:
            if (DataRatio != 1) {
                DeselectAllVectorComponents();
                if (pattern_lv->GetGwidFlag()) vector_offsets.SelectVectorComponent(EV_VECTOR_GWID);
                if (pattern_lv->GetPSelIdFlag()) vector_offsets.SelectVectorComponent(EV_VECTOR_PSEL_ID);
                if (pattern_lv->IsDirEnabled()) vector_offsets.SelectVectorComponent(EV_VECTOR_DIRECTION_ID);
                vector_offsets.SelectVectorComponent(EV_VECTOR_LEVELS);
            }
            else {
                vector_offsets.DeselectVectorComponent(EV_INSTRUMENT_DATA);
                if (pattern_lv->GetGwidFlag() == false) {
                    vector_offsets.DeselectVectorComponent(EV_VECTOR_GWID);
                    vector_offsets.DeselectVectorComponent(EV_VECTOR_DOMAIN_GWID);
                }
                if (pattern_lv->GetPSelIdFlag() == false) {
                    vector_offsets.DeselectVectorComponent(EV_VECTOR_PSEL_ID);
                    vector_offsets.DeselectVectorComponent(EV_VECTOR_DOMAIN_PSEL_ID);
                }
                if (pattern_lv->IsDirEnabled() == false) {
                    vector_offsets.DeselectVectorComponent(EV_VECTOR_DIRECTION_ID);
                    vector_offsets.DeselectVectorComponent(EV_VECTOR_DOMAIN_DIRECTION_ID);
                }
                // If the current workspace is not the user data ratio workspace, its created to store only domain related common components
                // Hence deselect data ratio specific components like: EV_VECTOR_GWID, EV_VECTOR_PSEL_ID, EV_VECTOR_DIRECTION_ID
                EVP_PatternGroup* pg_ptr = pattern_lv->GetPGDomainPinsPtr();
                std::vector<unsigned int> UniqueSortedDataRatios = pg_ptr->GetDataRatios(pg_ptr->GetDomainIndex(pattern_lv->GetDomainId()));
                std::vector<unsigned int>::const_iterator find_iter = std::find(UniqueSortedDataRatios.begin(), UniqueSortedDataRatios.end(), DataRatio);
                if (find_iter == UniqueSortedDataRatios.end()) {
                    vector_offsets.DeselectVectorComponent(EV_VECTOR_GWID);
                    vector_offsets.DeselectVectorComponent(EV_VECTOR_PSEL_ID);
                    vector_offsets.DeselectVectorComponent(EV_VECTOR_DIRECTION_ID);
                }
            }
            break;
        case EV_WS_SCAN_VEC:
            DeselectAllVectorComponents();
            vector_offsets.SelectVectorComponent(EV_VECTOR_LEVELS);
            break;
    }

    // tell vector offsets how many vectors per block
    vector_offsets.SetVectorsPerBlock(VectorsPerBlock);

    // process the file data depending on the file_mode
    switch (file_mode) {
        case EVf_NotOpened:
        case EVf_Create:
            break;
        case EVf_Update:
        case EVf_ReadOnly: {
            if (DataType == EV_WS_INSTRUMENT_DATA) {
                WSFileGlobalInstumentData *global_instrument_data = new WSFileGlobalInstumentData(EVf_IdGlobalInstrData_ID, &GlobalInstrumentDataArraySize, &GlobalInstrumentDataArrayMode);
                status = ws_toc->RetrieveSection(global_instrument_data);                               // read global translation data.
                delete global_instrument_data;
                int num_global_instrument_data_blobs = GlobalInstrumentDataArraySize.LargestDefined() + 1;
                for (int global_blob_index = 0; global_blob_index < num_global_instrument_data_blobs; ++global_blob_index) {
                    if (GlobalInstrumentDataArraySize[global_blob_index] > 0) {
                        EVf_WriteMode blob_write_mode = (EVf_WriteMode)(GlobalInstrumentDataArrayMode[global_blob_index]);
                        WSFileGlobalInstumentDataBlob *global_instrument_data_blob = new WSFileGlobalInstumentDataBlob(EVf_IdGlobalInstrDataBlob_ID, blob_write_mode, &GlobalInstrumentDataArray[global_blob_index], GlobalInstrumentDataArraySize[global_blob_index]);
                        status = ws_toc->RetrieveSection(global_instrument_data_blob, global_blob_index);       // read global_blob_index'th global translation data blob.
                        delete global_instrument_data_blob;
                    }
                }
            }

            WSFileVdsSetupData *vds_setup_data = new WSFileVdsSetupData(&vector_offsets, VectorsPerBlock);
            status = ws_toc->RetrieveSection(vds_setup_data);                                   // read setup data for vds
            if (0 > status) {
                // File was corrupt
                pattern_lv->DisplayCorruptFileError(EVP_CorruptFileKill);
#if !defined(STAND_ALONE)
                if (ev_i_am_object_mgr) {
                    // abort the load
                    tr_sp->KillEnvif(__FILE__, __LINE__);
                    return;
                }
#endif
                // If all else fails...assert  (STAND_ALONE)
                tr_assert(strcmp(vds_setup_data->GetVersion(), Version) == 0);
            }
            Num_blocks = vds_setup_data->GetNumBlocks();                                // read the number of blocks used
            delete vds_setup_data;

            // Update the workspace VectorOffsetArray with the block sizes for
            // the scan pins in the pattern.
            if (IsScanPattern()) {
                WSFileScanBlockData *scan_block_data = new WSFileScanBlockData(&vector_offsets, DataType == EV_WS_NORMAL_VEC);
                ws_toc->RetrieveSection(scan_block_data);                                       // read setup data for vds
                delete scan_block_data;
            }
        }
        break;
    }

    // Create a block of data for Sequential mode operations and
    // enable caching of the information to speed up compile times.
    if (work_space_mode == EV_WS_SEQUENTIAL) {
        if (file_mode == EVf_Create) {
            CreateVector(0, VectorsPerBlock);         // create space to write data into
            if (disable_cache == FALSE) {
                vector_offsets[0]->EnableCache();
            }
        }
    }
}


/****************************************************************************/
/*  ~WSVectorDataStorage   : destructor                                     */
/****************************************************************************/
WSVectorDataStorage::
~WSVectorDataStorage ()
{
    // Delete the objects that are contained in vector_offsets
    int offset_size = vector_offsets.GetSize();
    for (int index = 0; index < offset_size; index++) {
        VectorOffsetData* vod = vector_offsets[index].dref();
        if (vod) {
            delete vod;
            vector_offsets[index].SetNull();
        }
    }
    //  vector_offsets.Zap();           // free space for the array
    Path_name.free();
    File_name.free();
    // Free memory allocated under GlobalInstrumentDataArray
    int numInstrumentData = GlobalInstrumentDataArray.LargestDefined() + 1;
    for (int index = 0; index < numInstrumentData; index++) {
        GlobalInstrumentDataArray[index].free();
        GlobalInstrumentDataArraySize[index] = 0;
        GlobalInstrumentDataArrayMode[index] = (int)EVf_DefaultWriteMode;
    }
    GlobalInstrumentDataArray.Zap();
    GlobalInstrumentDataArraySize.Zap();
    GlobalInstrumentDataArrayMode.Zap();
}

// -------------------------------------------------------------------------
// Enable caching data for pattern decompile speedup.
// -------------------------------------------------------------------------
void WSVectorDataStorage::
EnablePatternDecompileCache(int start_vector, int all_vectors)
{
    DecompileCacheEnabled = TRUE;
    DecompileAllVectors = all_vectors;

    // decompiling from the pattern tool. Disable decomile caching.
    // This was a problem because patternTool acesses the HeaderId information
    // many times for the same and previous vector and when caching was enabled
    // the locator index was being returned based on the sequential access mode.
    // This new mode will allow the decompile to file to work the same as it does
    // now, but patternTool will not work in sequential acess mode for headerids.
    if (all_vectors == FALSE)
        DecompileCacheEnabled = FALSE;

    PatternSize = GetNumVectorsI();

    // Get the locatorIndex for the first vector to be decompiled.
    // This will be the initial locator index.
    CurrentBlockNum = GetLocatorIndex(start_vector);
    CurrentVectorBlock = vector_offsets[CurrentBlockNum].dref();
    LastVectorInBlock = CurrentVectorBlock->get_vo_offset() +  CurrentVectorBlock->get_vo_size();

    // if decompiling all vectors enable special caching and reuse of the
    // pin block data. Create the block data to reuse.
    if (DecompileAllVectors) {
#if !defined(STAND_ALONE)
        DecompilePinData = new(BASE_SHARED_SHMINFO) WSLevelsPinDataArray(BASE_SHARED_SHMINFO, 1, Num_pins);
#else
        DecompilePinData = new WSLevelsPinDataArray(BASE_SHARED_SHMINFO, 1, Num_pins);
#endif // !defined(STAND_ALONE)

        // create the vertical array of int16s to store the levels data in
        int num_ws_pins = WSPins.LargestDefined() + 1;
        for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
            int pin = WSPins[pin_index];
            (*DecompilePinData)[pin] = WSLevelsPinContainer(VectorBlockSize,BASE_SHARED_SHMINFO);
        }

        // enable caching the shmptrs in this array.
        DecompilePinData->EnableCache();
    }
}

// -------------------------------------------------------------------------
// Disables caching data for pattern decompile speedup.
// -------------------------------------------------------------------------
void WSVectorDataStorage::
DisablePatternDecompileCache()
{
    CurrentVectorBlock = NULL;
    DecompileCacheEnabled = FALSE;
    if (DecompileAllVectors) {
        VectorOffsetData* vector_block = vector_offsets[CurrentBlockNum].dref();

        // cleanup the vda info in the last block
        VectorDataArray** cachevda = (VectorDataArray**)vector_block->GetCacheVDA();
        // make sure this is a block read from the file (blocks that are already
        // in the workspace will have cachevda == NULL.
        if (cachevda != NULL) {
            // set the Levels data componet for the block to shmnull, because this
            // is being reused for speeding up the decompile. This block will be
            // destructed in the destructor of the WSVectorDataStorage via the
            // DecompilePinData data member.
            ShmptrArray& vecdata = vector_block->GetVectorData();
            vecdata[EV_VECTOR_LEVELS].SetNull();

            // mark the cache vda NULL so it will not try and cleanup the
            // cached data. This will be done only for the levels data (the only
            // thing cached) in the destructor via the DecompilePinData member
            for (int count = 0; count < EV_END_VECTOR_COMPONENTS; count++)
                cachevda[count] = NULL;

            delete [] cachevda;
            vector_block->SetCacheVDA(NULL);
        }

        DecompilePinData->ClearContainers();
        delete  DecompilePinData;
        DecompilePinData = NULL;
        DecompileAllVectors = FALSE;
    }
}

void WSVectorDataStorage::
InitVectorDecompile(int vector_number)
{
    vector_number = vector_number * DataRatio;
    if (vector_number >= LastVectorInBlock) {
        // if we are decompiling all the vectors, make sure the VectorOffsetData
        // that is being reused is not deleted by each block. When we are done
        // with the block, cleanup the vector_data for the levels component and
        // the vda_cache.
        if (DecompileAllVectors) {
            VectorOffsetData* vector_block = vector_offsets[CurrentBlockNum].dref();
            VectorDataArray** cachevda = (VectorDataArray**)vector_block->GetCacheVDA();
            // make sure this is a block read from the file (blocks that are already
            // in the workspace will have cachevda == NULL.
            if (cachevda != NULL) {
                // set the Levels data componet for the block to shmnull, because this
                // is being reused for speeding up the decompile. This block will be
                // destructed in the destructor of the WSVectorDataStorage via the
                // DecompilePinData data member.
                ShmptrArray& vecdata = vector_block->GetVectorData();
                vecdata[EV_VECTOR_LEVELS].SetNull();

                // mark the cache vda NULL so it will not try and cleanup the
                // cached data. This will be done only for the levels data (the only
                // thing cached) in the destructor via the DecompilePinData member
                for (int count = 0; count < EV_END_VECTOR_COMPONENTS; count++)
                    cachevda[count] = NULL;
                
                delete[] cachevda;
                vector_block->SetCacheVDA(NULL);
            }
        }
        CurrentBlockNum++;
        CurrentVectorBlock = vector_offsets[CurrentBlockNum].dref();
        LastVectorInBlock = CurrentVectorBlock->get_vo_offset() +  CurrentVectorBlock->get_vo_size();
    }
}


/****************************************************************************/
/*  WSVectorDataStorage   : SelectVectorComponent                           */
/****************************************************************************/
void WSVectorDataStorage::
SelectVectorComponent (WSVectorComponent type)
{
    if (DataType == EV_WS_INSTRUMENT_DATA) {
        if (type == EV_VECTOR_LEVELS)
            return;
    }

    vector_offsets.SelectVectorComponent(type);
}


/****************************************************************************/
/*  WSVectorDataStorage   : DeselectVectorComponent                         */
/****************************************************************************/

void WSVectorDataStorage::
DeselectVectorComponent (WSVectorComponent type)
{
    if (!vector_offsets.VectorComponentSelected(type))
        return;
    vector_offsets.DeselectVectorComponent(type);
}
/****************************************************************************/
/*  WSVectorDataStorage   : DeselectAllVectorComponents                     */
/****************************************************************************/
void WSVectorDataStorage::
DeselectAllVectorComponents ()
{
    for (int index = 0; index < (int)EV_END_VECTOR_COMPONENTS; index++)
        DeselectVectorComponent((WSVectorComponent)index);
}


/****************************************************************************/
/*  WSVectorDataStorage   : GetLocatorIndex                                 */
/****************************************************************************/
int WSVectorDataStorage::
GetLocatorIndex (int vector_number) const
{
    // get the index of the block this vector is contained in, assuming
    // each block contains EV_VECTOR_BLOCK_SIZE vectors. This is the starting
    // point of the search for this vector.
    int start_index = vector_number / VectorsPerBlock;
    int num_blocks = vector_offsets.LargestDefined() +1;
    int pattern_size = GetNumVectors();

    // check to see if the vector  number passed in is less than or
    // equal to the pattern size. In Sequential mode this check is
    // not required (since the vector number is the pattern size.
    if (work_space_mode != EV_WS_SEQUENTIAL) {
        if (pattern_size == 0) return 0;

        EV_ASSERT1 (vector_number <= pattern_size,"Attempting to access vector beyond end of pattern (%d) ", vector_number);
    }

    int index=0;
    int locator_index = 0;
    int found = FALSE;

    // Search through all the vector blocks starting with the one at start index
    // to find the block that contains the target vector number
    if (vector_number < vector_offsets[start_index]->get_vo_offset()) {
        // The target vector is in a block previous to the one pointed to by
        // start index. Search the previous blocks for the target vector.
        for (index = start_index; index >= 0 && !found; index--) {
            const VectorOffsetData* vo = vector_offsets[index].dref();
            found = (vector_number >= vo->get_vo_offset() &&
                     vector_number < vo->get_vo_offset() +
                     vo->get_vo_size());
        }
        locator_index = index + 1;  // +1 since for loop would have done additional index-- before checking the found.
    }
    else {
        // check to see if the target vector is in the block pointed to by start_index
        if (vector_number >=  vector_offsets[start_index]->get_vo_offset() +  vector_offsets[start_index]->get_vo_size()) {
            // the target vector in a block after the one pointed to by start_index
            for (index = start_index; index < num_blocks && !found; index++) {
                const VectorOffsetData* vo = vector_offsets[index].dref();
                int offset = vo->get_vo_offset();
                int size = vo->get_vo_size();
                int lastVecInBlock = offset + size - 1;
                found = ((vector_number >= offset) && ((vector_number <= lastVecInBlock) || (vector_number == pattern_size && vector_number-1 == lastVecInBlock)));
            }
            locator_index = index - 1;  // -1 since for loop would have done additional index++ before checking the found.
        }
        else
            locator_index = start_index;
    }
    return locator_index;
}


/****************************************************************************/
/*  WSVectorDataStorage   : SetLevelsData                                   */
/****************************************************************************/
void WSVectorDataStorage::
SetLevelsData (int array_index, const VectorLevelsData &levels_data, WSLevelsPinDataArray *vda, short * /* parameter_not_used */)
{
    //   ########### need to modify VectorLevelsData and this procedure for variable data rates
    WSLevelsDataBits lpd;
    int num_ws_pins = WSPins.LargestDefined() + 1;
    for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
        int pin = WSPins[pin_index];
        // use the WSLevelsDataBits object to modify the data in the vector
        lpd.SetDataPtr(vda->GetPinData(pin));
        // Set the data in the VectorDataArray for this pin
        lpd.SetData(array_index, levels_data.GetPinData(pin));  // 16 bits of data per vector
    }
}


/****************************************************************************/
/*  WSVectorDataStorage   : SetBackgroundIndex                              */
/****************************************************************************/
int WSVectorDataStorage::
SetBackgroundIndex (int vector_number, int background_index)
{
    if (DataRatio != 1) return -1;
    // if no background vectors are defined, there is no need to store index
    if (pattern_lv->GetNumBackgroundVectors() == 0)
        return 0;

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;

    vector_block = vector_offsets[locator_index].dref();

    // calculate the vector location within this block
    int array_index = vector_number - vector_block->get_vo_offset();

    int64* scan_offsets = vector_block->GetScanOffsets();
    int64 base_offset = scan_offsets[array_index] & ~WS_BACKGROUND_MASK;
    int64 background_index_int64 = background_index;
    scan_offsets[array_index] = base_offset | (background_index_int64 << WS_BACKGROUND_SHIFT);

    FileDirtyBits = FileDirtyBits | WS_SetupDataDirty;

    return 0;
}


// -------------------------------------------------------------------------
// Set the ScanOffset information for at scan vector.
// -------------------------------------------------------------------------
void WSVectorDataStorage::
SetScanOffsetData (int vector_number,  int64 scanOffsetData)
{
    if (DataRatio != 1) return;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    // calculate the vector location within this block
    int array_index = vector_number - vector_block->get_vo_offset();

    int64* scan_offsets = vector_block->GetScanOffsets();
    if (scan_offsets == NULL) {
	vector_block->AllocateScanOffsets();
	scan_offsets = vector_block->GetScanOffsets();
    }

    scan_offsets[array_index] = scanOffsetData;
}



// -------------------------------------------------------------------------
// Write the current Block to the file, and updates the block data to
// prepare for the next block.
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
WriteBlock()
{

    if (file_open_mode == EVf_ReadOnly) return false;

    // write the workspace data to the file
    PatternLV* patlv = pattern_lv.dref();
    if (patlv == NULL) return false;

    int status = 0;
    if (file_open_mode == EVf_Create) {
        // create the flex file and intialize TOC structure
        status = patlv->InitPatternFlexFile();
        if (status !=  0)  return false;
    }
	
    EVf_FlexToc* ws_toc = NULL;
    if (DataType == EV_WS_SCAN_VEC)
	ws_toc = patlv->GetScanWSToc();
    else
	ws_toc =  patlv->GetCacheWSToc(DataRatio);
    
    // write out the dirty blocks from the WorkSpace
    status = UpdateFile(ws_toc, NULL, FALSE);

    if (status != 0)   {
        PatternErrorObject* error_ptr = patlv->GetErrorPtr();
        if (error_ptr != NULL)
            error_ptr->SetErrorType(EVP_Error_InternalWSAddBlock);
        return false;
    }
    CurrentBlockNum++;
    BlockAllocated = false;
    return true;
}

// -------------------------------------------------------------------------
// Write the current normal workspace block data to the file, and updates 
// the block data to prepare for the next block
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
WriteWSBlock()
{
    bool status = WriteBlock();
    ScanDefinitionIndex = 0;   // starting new block 
    return status;
}


// -------------------------------------------------------------------------
// Write the current ScanBlock to the file, and updates the block data to
// prepare for the scan block.
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
WriteScanBlock()
{

    bool status = WriteBlock();
    return status;
}

// -------------------------------------------------------------------------
// Calls AllocateBlock and MoveBlock to prepare the workspace to write data
// into a new block. This method is used only when the work space is in 
// SEQUENTIAL mode.
// -------------------------------------------------------------------------
void  WSVectorDataStorage::
AllocateBlockData()
{
    if (work_space_mode != EV_WS_SEQUENTIAL) return;

    int old_block_num = CurrentBlockNum -1;
    int new_block_num = CurrentBlockNum;

    // The first block is allocated by the constructor.
    if (CurrentBlockNum > 0) {
        boolean block_allocated = AllocateBlock(new_block_num);
        if (block_allocated)
            BlockAllocated = true;
    }

    // update the workspace to prepare for the next block of data
    MoveBlock(old_block_num, new_block_num);
    if (DataType == EV_WS_NORMAL_VEC)
	CleanBlock(new_block_num);
}


// -------------------------------------------------------------------------
// Modify the data for the speicified scan chain in the Workspace. This writes
// the entire scan chain, for all scan pins into one or more scan workspace blocks.
// This method is only valid if the DataType == EV_WS_SCAN_VEC.
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
SetScanData (EV_Pgid scan_pins, EVP_PerPinVecData& scan_data, int scan_chain_len, int& scan_block, int& entry_index)
{
    if (DataType != EV_WS_SCAN_VEC) return false;

    WSLevelsPinDataArray* vda = NULL;

    // check to make sure the specified vector is in the pattern.
    // In SequentialMode this check is not necessary because the vector
    // number is always the last vector in the pattern.

    if (work_space_mode == EV_WS_SEQUENTIAL) {
        scan_block = CurrentBlockNum;
    }

    VectorOffsetData* vector_block = NULL;
    bool block_allocated = false;
    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL) {
        AllocateBlockData();
	block_allocated = true;
    }

    vector_block = vector_offsets[scan_block].dref();
    if (vector_block == NULL) return false;
    if (block_allocated) {
	// modify the dirty bits to reflect the change to the vector
	vector_block->set_block_dirty(EV_VECTOR_LEVELS, EV_WS_FILE_AND_TESTER_DIRTY);
	vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
	vector_block->set_vo_file_change(WSFileBlockDataMod);          // update file change type
    }
	

    // read the block containing the specified vector into the work space
    // if it is not already there.
    if (!BlockPagedIn(EV_VECTOR_LEVELS, scan_block)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_LEVELS);
        if (ReadVectorBlock(scan_block, vector_block) != 0) return false;
    }

    int scan_chain_offset = 0;
    int num_scan_block_entries = vector_block->GetNumScanBlockEntries();
    if (work_space_mode == EV_WS_SEQUENTIAL)
        entry_index = num_scan_block_entries;

    if (entry_index > 0 && num_scan_block_entries > 0 && entry_index <= num_scan_block_entries) {
        // get the scan_chain_offset for this new scan chain.
        WSScanBlockEntry& scan_block_entry = vector_block->GetScanBlockEntry(entry_index-1);
        scan_chain_offset = scan_block_entry.ScanBlockOffset + scan_block_entry.NumScanElements;
    }

    int num_scan_pins = 0;
    int* scan_pgids  = scan_pins.GetPinList(num_scan_pins);
    int num_scan_pins_data = scan_data.size();
    if (num_scan_pins_data < num_scan_pins) return false;

    // Get the VectorDataArray which is an array of pointers (per pin) that point
    // to the vector data.
    vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);
    int ScanIdsPerBlock = VectorsPerBlock*EV_SCANIDS_PER_VEC;

    bool status = true;
    int num_scan_blocks_needed = (scan_chain_offset + scan_chain_len -1) / ScanIdsPerBlock +1;
    int ws_scan_entry_index = entry_index;
    int ws_scan_block = scan_block;
    int scan_chain_len_remaining = scan_chain_len;
    int input_start_index = 0;

    for (int block = 0; block < num_scan_blocks_needed && status == true; block++) {

	block_allocated = false;
        if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL) {
            AllocateBlockData();
	    block_allocated = true;
        }

	vector_block = vector_offsets[ws_scan_block].dref();
	if (vector_block == NULL) return false;
	if (block_allocated || work_space_mode == EV_WS_RANDOM) {
	    // modify the dirty bits to reflect the change to the vector
	    vector_block->set_block_dirty(EV_VECTOR_LEVELS, EV_WS_FILE_AND_TESTER_DIRTY);
	    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
	    vector_block->set_vo_file_change(WSFileBlockDataMod);          // update file change type
	}


	vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);

        // copy the data from the scan_data for each pin into the pin data for that pin
        // first get the number to copy into this scan block

        int num_scan_elements = (scan_chain_offset + scan_chain_len_remaining < ScanIdsPerBlock) ? scan_chain_len_remaining : ScanIdsPerBlock - scan_chain_offset;

        for (int scan_pin_index = 0; scan_pin_index < num_scan_pins; scan_pin_index++) {
            int scan_pgid = scan_pgids[scan_pin_index];
            int16* pin_scan_data = &(scan_data[scan_pgid][0]);
            int16* ws_pin_data = vda->GetPinData(scan_pgid);
            if (pin_scan_data != NULL && ws_pin_data != NULL) {
                if (scan_chain_offset % 4 == 0 && input_start_index % 4 == 0) {
                    int output_index = scan_chain_offset/4;
                    int16* ws_scan_pin_data = &ws_pin_data[output_index];
		    int input_index = input_start_index /4;
		    if (input_index > 0)
			pin_scan_data = &(scan_data[scan_pgid][input_index]);

                    int num_words = (num_scan_elements-1)/4 +1;
                    // check to see if we need to a do a read/modify write on the last word
                    bool do_read_modify_write = false;
                    int last_word_mod = ((scan_chain_offset + num_scan_elements) % 4);
                    if (last_word_mod != 0)  {
                        num_words -= 1;
                        do_read_modify_write = true;
                    }
                    memcpy(ws_scan_pin_data, pin_scan_data, num_words*sizeof(int16));
                    if (do_read_modify_write) {
                        // do read/modify write on the last word;
                        int16 data_mask = 0x3;
                        for (int shift_index = 0; shift_index < last_word_mod-1; shift_index++)
                            data_mask = (data_mask << 2) | 0x3;
                        int16 input_word  = pin_scan_data[num_words] & data_mask;
                        if (work_space_mode == EV_WS_SEQUENTIAL)
                            ws_scan_pin_data[num_words] = input_word;
                        else {
                            int16 output_word  = (ws_scan_pin_data[num_words] & ~data_mask) | input_word;
                            ws_scan_pin_data[num_words] = output_word;
                        }
                    }
                }
                else {
                    for (int scan_element_num = 0; scan_element_num < num_scan_elements; scan_element_num++) {
                        int output_word_index = (scan_chain_offset + scan_element_num)/4;
                        int output_word_shift = ((scan_chain_offset + scan_element_num) % 4)*2;
                        int input_word_index = (scan_element_num+input_start_index) / 4;
                        int input_word_shift = ((scan_element_num + input_start_index)% 4)*2;
                        int16 data_mask = 0x3 << input_word_shift;
                        int16 input_data = (pin_scan_data[input_word_index] & data_mask);
                        int16 shifted_input_data  = (output_word_shift > input_word_shift) ? input_data << (output_word_shift - input_word_shift) : input_data >> (input_word_shift - output_word_shift);
                        if (work_space_mode == EV_WS_SEQUENTIAL) {
                            if (output_word_shift == 0)
                                ws_pin_data[output_word_index] = shifted_input_data;
                            else
                                ws_pin_data[output_word_index] |= shifted_input_data;
                        }
                        else {
                            int16 output_mask = 0x3 << output_word_shift;
                            int16 output_data = ws_pin_data[output_word_index] & ~output_mask;
                            ws_pin_data[output_word_index] = output_data | shifted_input_data;
                        }
                    }
                }
            }
        }

        if (work_space_mode == EV_WS_SEQUENTIAL)  {
            // update the scan_block_entry record for this scan block
            scan_chain_len_remaining -= num_scan_elements;
            vector_block->ResizeScanBlockEntries(ws_scan_entry_index+1);
            WSScanBlockEntry& scan_block_entry = vector_block->GetScanBlockEntry(ws_scan_entry_index);
            scan_block_entry.ScanBlockOffset = scan_chain_offset;
            scan_block_entry.NumScanElements = num_scan_elements;
            scan_block_entry.ScanElementsRemaining = scan_chain_len_remaining;
            if (scan_chain_offset + num_scan_elements < ScanIdsPerBlock) {
                scan_chain_offset += num_scan_elements;
                ws_scan_entry_index++;
            }
            else {
                // filled the block and need the write the remainder of the chain to the next block
                // flush the block to the disk
		input_start_index += num_scan_elements;
                scan_chain_offset = 0;
                status = WriteScanBlock();
                ws_scan_entry_index = 0;
                ws_scan_block++;
            }
        }
    }


    return 0;
}


/****************************************************************************/
/*  WSVectorDataStorage   : SetLevelsData                                   */
/****************************************************************************/
int WSVectorDataStorage::
SetLevelsData (int vector_number, const VectorLevelsData &levels, bool user_vector)
{
    vector_number = vector_number * ((user_vector == true) ? DataRatio : 1);
    if (DataType != EV_WS_NORMAL_VEC) return -1;

    WSLevelsPinDataArray* vda = NULL;

    // check to make sure the specified vector is in the pattern.
    // In SequentialMode this check is not necessary because the vector
    // number is always the last vector in the pattern.
    if (work_space_mode != EV_WS_SEQUENTIAL) {
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                               "Error, unable to SetLevelsData",
                               "Attempting to set a vector beyond the end of the pattern",
                               "Use InsertVector to increase the pattern size");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    CurrentVector = vector_number;

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    if (IsScanPattern())
        vector_block->AllocateScanOffsets();

    // read the block containing the specified vector into the work space
    // if it is not already there.
    if (!BlockPagedIn(EV_VECTOR_LEVELS, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_LEVELS);
        int status = ReadVectorBlock(locator_index, vector_block);
        if (status != 0) return status;
    }

    // Get the VectorDataArray which is an array of pointers (per pin) that point
    // to the vector data.
    vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);

    // calculate the vector location within this block
    int array_index = vector_number - vector_block->get_vo_offset();
    SetLevelsData(array_index, levels, vda, NULL);

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_LEVELS, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);           // update file change type

    if (work_space_mode == EV_WS_SEQUENTIAL) 
	vector_block->inc_vo_size(1);

    if (FlushBlock(vector_block->get_vo_size()))
	WriteWSBlock();
    

    return 0;
}

// -------------------------------------------------------------------------
// returns the ScanDefinitionIndex for the scan vector at the specified
// vector_offset.  If the vector is not a scan vector -1 will be returned.
// -------------------------------------------------------------------------
int WSVectorDataStorage::
GetScanDefinitionIndex(int vector_offset)
{
    int scan_def_index = -1;

    int locator_index = GetLocatorArrayIndex(vector_offset);
    VectorOffsetData* vector_block = NULL;
    if (DecompileCacheEnabled)
        vector_block = CurrentVectorBlock;
    else
        vector_block = vector_offsets[locator_index].dref();
    if (vector_block != NULL) {
        int array_index = vector_offset - vector_block->get_vo_offset();
        int64* scan_offsets = vector_block->GetScanOffsets();
        if ((scan_offsets[array_index] & WS_VEC_TYPE_SCAN) == WS_VEC_TYPE_SCAN)
        scan_def_index = (scan_offsets[array_index] & WS_SCAN_OFFSET_MASK);
    }

    return scan_def_index;
}


// -------------------------------------------------------------------------
// Return the contents of the scan chain for the specified scan_block and
// scan_entry_index. The data will be written into the scan_data parameter.
// Returns true if there are no errors, and false if an error occured.
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
GetScanData(int scan_block, int scan_entry_index, EVP_PerPinVecData& scan_data)
{
    if (DataType != EV_WS_SCAN_VEC) return false;

    int ws_scan_block = scan_block;
    int ws_entry_index = scan_entry_index;

    int scan_elements_remaining = -1;
    int num_pins = WSPins.LargestDefined() + 1;
    int* pin_list = WSPins.GetArray();
    int start_output_offset = 0;

    while (scan_elements_remaining != 0) {

        VectorOffsetData* vector_block = NULL;
        vector_block = vector_offsets[ws_scan_block].dref();
        if (vector_block == NULL) return false;

        // read the block containing the specified vector into the work space
        // if it is not already there.
        if (!BlockPagedIn(EV_VECTOR_LEVELS, ws_scan_block)) {
            ScopeWSCxt VOSelect(this, true, EV_VECTOR_LEVELS);
            int istatus = ReadVectorBlock(ws_scan_block, vector_block);
            if (istatus != 0) return false;
        }

        int num_scan_block_entries = vector_block->GetNumScanBlockEntries();
        if (ws_entry_index >= num_scan_block_entries) return false;

        WSScanBlockEntry& scan_block_entry = vector_block->GetScanBlockEntry(ws_entry_index);
        int start_input_offset = scan_block_entry.ScanBlockOffset;
        int num_scan_elements = scan_block_entry.NumScanElements;
        scan_elements_remaining  =  scan_block_entry.ScanElementsRemaining;
        WSLevelsPinDataArray* vda = NULL;

        vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);

        for (int pin_index = 0; pin_index < num_pins; pin_index++) {
            int pin = pin_list[pin_index];
            int16* ws_pin_data = vda->GetPinDataDref(pin);
            int16* pin_scan_data = (int16*)&scan_data[pin][0];

            int input_offset = start_input_offset;
            int output_offset = start_output_offset;

            if (input_offset % 4 == 0 && output_offset % 4 == 0) {
                int input_index = input_offset/4;
                int16* ws_scan_pin_data = &ws_pin_data[input_index];
		int output_index = output_offset/4;
		int16* pin_scan_data = (int16*)&scan_data[pin][output_index];
                int num_words = (num_scan_elements-1)/4 +1;
                memcpy(pin_scan_data, ws_scan_pin_data, num_words*sizeof(int16));
            }
            else {
                for (int scan_element_num = 0; scan_element_num < num_scan_elements; scan_element_num++) {
                    int output_word_index = (output_offset + scan_element_num)/4;
                    int output_word_shift = ((output_offset + scan_element_num) % 4)*2;
                    int input_word_index = (input_offset + scan_element_num) / 4;
                    int input_word_shift = ((input_offset + scan_element_num) % 4)*2;
                    int16 data_mask = 0x3 << input_word_shift;
                    int16 input_data = (ws_pin_data[input_word_index] & data_mask);
                    int16 shifted_input_data  = (output_word_shift > input_word_shift) ? input_data << (output_word_shift - input_word_shift) : input_data >> (input_word_shift - output_word_shift);
                    int16 output_mask = 0x3 << output_word_shift;
                    int16 output_data = pin_scan_data[output_word_index] & ~output_mask;
                    pin_scan_data[output_word_index] = (output_data | shifted_input_data);
                }
            }
        }

        ws_scan_block++;
        ws_entry_index = 0;
        start_output_offset += num_scan_elements;
    }
    return true;
}

// -------------------------------------------------------------------------
// Return the cellid of the scan vector at the speicified scan block and
// scan_entry_index, and scanBit. Returns the 2 bit value for the specified
// scan cellid. Returns -1 if there was an error.
// -------------------------------------------------------------------------
int WSVectorDataStorage::
GetScanCellId(int pin,
	      int scan_block,
	      int scan_entry_index,
	      int scanBit)

{
    int scanCellId = -1;
    if (DataType != EV_WS_SCAN_VEC) return -1;

    int ws_scan_block = scan_block;
    int ws_entry_index = scan_entry_index;

    int start_scan_bit = 0;
    int scan_elements_remaining = -1;
    int num_pins = WSPins.LargestDefined() + 1;
    int* pin_list = WSPins.GetArray();
    int start_output_offset = 0;

    bool scan_bit_found = false;
    while (scan_bit_found == false &&  scan_elements_remaining != 0) {
	
        VectorOffsetData* vector_block = NULL;
        vector_block = vector_offsets[ws_scan_block].dref();
        if (vector_block == NULL) return false;
	
        // read the block containing the specified vector into the work space
        // if it is not already there.
        if (!BlockPagedIn(EV_VECTOR_LEVELS, ws_scan_block)) {
            ScopeWSCxt VOSelect(this, true, EV_VECTOR_LEVELS);
            int istatus = ReadVectorBlock(ws_scan_block, vector_block);
            if (istatus != 0) return false;
        }

        int num_scan_block_entries = vector_block->GetNumScanBlockEntries();
        if (ws_entry_index >= num_scan_block_entries) return -1;
	
        WSScanBlockEntry& scan_block_entry = vector_block->GetScanBlockEntry(ws_entry_index);
        int input_offset = scan_block_entry.ScanBlockOffset;
        int num_scan_elements = scan_block_entry.NumScanElements;
        scan_elements_remaining  =  scan_block_entry.ScanElementsRemaining;
        WSLevelsPinDataArray* vda = NULL;
	
        vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);
	int16* ws_pin_data = vda->GetPinDataDref(pin);
	
	if (scanBit >= start_scan_bit && scanBit < start_scan_bit+num_scan_elements) {
	    int bitOffset = scanBit - start_scan_bit;
	    int input_word_index = (input_offset + bitOffset) / 4;
	    int input_word_shift = ((input_offset + bitOffset) % 4)*2;
	    int16 data_mask = 0x3 << input_word_shift;
	    scanCellId = (ws_pin_data[input_word_index] & data_mask) >> input_word_shift;
	    scan_bit_found = true;
	}
	else {
	    ws_scan_block++;
	    ws_entry_index = 0;
	    start_scan_bit += num_scan_elements;
	}
    }

    return scanCellId;
}




/****************************************************************************/
/*  WSVectorDataStorage   : GetLevelsData                                   */
/****************************************************************************/
int WSVectorDataStorage::
GetLevelsData (int array_index, WSLevelsPinDataArray *vda, VectorLevelsData &levels_data, short * /* parameter_not_used */)
{
    //   ########### need to modify VectorLevelsData and this procedure for variable data rates
    int16* pin_data=NULL;
    int num_ws_pins = WSPins.LargestDefined() + 1;
    for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
        int pin = WSPins[pin_index];
        pin_data = vda->GetPinDataDref(pin);
        levels_data.ChangePinData(pin, pin_data[array_index]);
    }
    return 0;
}


/****************************************************************************/
/*  WSVectorDataStorage   : GetBlockStartOffset
 ****************************************************************************/
int WSVectorDataStorage::
GetBlockStartOffset(int block_num)
{
    VectorOffsetData* vector_block = NULL;

    vector_block = vector_offsets[block_num].dref();
    tr_assert (vector_block != NULL);

    // find offset of this vector block
    int offset = vector_block->get_vo_offset();
    return offset;
}


/****************************************************************************/
/*  WSVectorDataStorage   : GetScanOffsetsBlock                             */
/****************************************************************************/
int64* WSVectorDataStorage::
GetScanOffsetsBlock (int block_num, int &offset, int &num_vectors)
{
    VectorOffsetData* vector_block = NULL;
    offset = 0;
    num_vectors = 0;

    vector_block = vector_offsets[block_num].dref();
    if (vector_block == NULL) return NULL;

    // find offset of this vector block
    offset = vector_block->get_vo_offset();
    num_vectors = vector_block->get_vo_size();
    int64* scan_offsets = vector_block->GetScanOffsets();

    return scan_offsets;
}



/****************************************************************************/
/*  WSVectorDataStorage   : GetLevelData                                    */
/****************************************************************************/
int WSVectorDataStorage::
GetLevelData (int vector_number, int pin, int *scan_cell, int scan_element_num, WSVectorComponent data_bit)
{
    if (DataRatio < 1) return -1;
    //to avoid a NULL reference to scan_cell
    int scan_cell_ptr = FALSE;
    if(scan_cell == NULL) {
        scan_cell = &scan_cell_ptr;
    }

    // check to make sure the specified vector is in the pattern.
    // In SequentialMode this check is not necessary because the vector
    // number is always the last vector in the pattern.
    if (work_space_mode != EV_WS_SEQUENTIAL) {
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Error, unable to GetLevelData",
                               "Attempting to read a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    WSLevelsPinDataArray* vda = NULL;
    VectorOffsetData* vector_block = NULL;

    int locator_index = GetLocatorArrayIndex(vector_number);
    if (DecompileCacheEnabled)
        vector_block = CurrentVectorBlock;
    else
        vector_block = vector_offsets[locator_index].dref();

    // calculate the vector location within this block
    int array_index =  vector_number - vector_block->get_vo_offset();

    // read the block containing the specified vector into the work space
    // if it is not already there.
    if (!BlockPagedIn(data_bit, locator_index)) {
        ScopeWSCxt VOSelect(this, true, data_bit);
        int status = ReadVectorBlock(locator_index, vector_block);      // page the block into memory
        if (status != 0) return status;
    }

    // Get the VectorDataArray which is an array of pointers (per pin) that point
    // to the vector data.
    vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(data_bit);
    *scan_cell = FALSE;
    int16 cell = -1;

    // data is stored sequentially thus location in the array is equal to the array_index.
    int16 *temp = vda->GetPinData(pin);
    if(temp != NULL)
        cell = temp[array_index];
    else {
        char err_str[80];
        sprintf(err_str,"%s pin does not exist in the current pattern",((EV_Pgid)pin).GetName());
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, err_str);
    }
    return cell; // 16 bits of data per vector (each element is an int16)
}

/****************************************************************************/
/*  WSVectorDataStorage   : GetLevelsData                                   */
/****************************************************************************/
int WSVectorDataStorage::
GetLevelsData (int vector_number, VectorLevelsData &levels_data, bool user_vector)
{
    vector_number = vector_number * ((user_vector == true) ? DataRatio : 1);

    // check to make sure the specified vector is in the pattern.
    // In SequentialMode this check is not necessary because the vector
    // number is always the last vector in the pattern.
    if (work_space_mode != EV_WS_SEQUENTIAL) {
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Error, unable to GetLevelsData",
                               "Attempting to read a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    WSLevelsPinDataArray* vda = NULL;
    VectorOffsetData* vector_block = NULL;

    int locator_index = GetLocatorArrayIndex(vector_number);
    if (DecompileCacheEnabled)
        vector_block = CurrentVectorBlock;
    else
        vector_block = vector_offsets[locator_index].dref();
    int array_index =  vector_number - vector_block->get_vo_offset();

    // page the block into memory if it is not already there
    if (!BlockPagedIn(EV_VECTOR_LEVELS, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_LEVELS);
        int status = ReadVectorBlock(locator_index, vector_block);
        if (status != 0) return status;
    }

    vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);

    return GetLevelsData(array_index, vda, levels_data, NULL);
}


/****************************************************************************/
/*  WSVectorDataStorage   : GetPinVectorBlock                               */
/****************************************************************************/
int16* WSVectorDataStorage::
GetPinVectorBlock (int block_num, int pin, int& offset, int& size)
{
    if (block_num < 0) return NULL;

    if (block_num >= GetNumBlocks()) {
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR",0, __FILE__, __LINE__,
                           "Error, unable to GetPinVectorBlock",
                           "Attempting to read a block beyond the end of the workspace");
        return NULL;
    }

    VectorOffsetData* vector_block = (DecompileCacheEnabled) ? CurrentVectorBlock : vector_offsets[block_num].dref();

    // calculate the vector location within this block
    offset = vector_block->get_vo_offset();
    size = vector_block->get_vo_size();

    // read the block containing the specified vector into the work space
    // if it is not already there.
    if (!BlockPagedIn(EV_VECTOR_LEVELS, block_num)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_LEVELS);
        int status = ReadVectorBlock(block_num, vector_block);  // page the block into memory
        if (status != 0) return NULL;
    }

    // Get the VectorDataArray which is an array of pointers (per pin) that point
    // to the vector data.
    WSLevelsPinDataArray* vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);
    int16* pin_data = (int16*) ((*vda)[pin]).dref();

    return pin_data; // 16 bits of data per vector (each element is an int16)
}

/****************************************************************************/
/*  WSVectorDataStorage   : SetLabelsData                                   */
/****************************************************************************/
void WSVectorDataStorage::
SetLabelsData (int array_index, const VectorLabelsData &labels_data, WSLabelsDataArray *vda)
{
    WSLabelsContainer *lp = (WSLabelsContainer*) ((*vda)[array_index]).dref();
    if (lp == NULL) {
        // create a new labels data object in the array
#if !defined(STAND_ALONE)
        (*vda)[array_index] = new(BASE_SHARED_SHMINFO) WSLabelsContainer(labels_data, BASE_SHARED_SHMINFO);
#else
        (*vda)[array_index] = new WSLabelsContainer(labels_data, BASE_SHARED_SHMINFO);
#endif // !defined(STAND_ALONE)
    }
    else
        lp->SetLabelsData (labels_data);
}

/****************************************************************************/
/*  WSVectorDataStorage   : SetLabelsData                                   */
/****************************************************************************/
int WSVectorDataStorage::
SetLabelsData (int vector_number, const VectorLabelsData &labels)
{
    if (DataRatio != 1) return -1;

    // check to make sure the specified vector is in the pattern.
    // In SequentialMode this check is not necessary because the vector
    // number is always the last vector in the pattern.
    if (work_space_mode != EV_WS_SEQUENTIAL) {
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                               "Error, unable to SetLabelsData",
                               "Attempting to set a vector beyond the end of the pattern",
                               "Use InsertVector to increase the pattern size");
            return -1;
        }
    }


    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    WSLabelsDataArray *vda = NULL;
    VectorOffsetData* vector_block = NULL;
    int locator_index = GetLocatorArrayIndex(vector_number);
    vector_block = vector_offsets[locator_index].dref();

    if (!BlockPagedIn(EV_VECTOR_LABELS, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_LABELS);
        int status = ReadVectorBlock(locator_index, vector_block);                                      // page the block into memory
        if (status != 0) return status;
    }

    vda = (WSLabelsDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LABELS);
    int array_index = vector_number - vector_block->get_vo_offset();
    SetLabelsData(array_index, labels, vda);

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_LABELS, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);                       // update file change type

    return 0;
}

/****************************************************************************/
/*  WSVectorDataStorage   : GetLabelsData                                   */
/****************************************************************************/
int WSVectorDataStorage::
GetLabelsData (int array_index, WSLabelsDataArray *vda, VectorLabelsData &labels_data)
{
    WSLabelsContainer *lp = (WSLabelsContainer*) (*vda)[array_index].dref();
    if (lp != NULL)
        return lp->GetLabelsData(labels_data);
    return -1;
}

/****************************************************************************/
/*  WSVectorDataStorage   : GetLabelsData                                   */
/****************************************************************************/
int WSVectorDataStorage::
GetLabelsData (int vector_number, VectorLabelsData &labels_data)
{
    if (DataRatio != 1) return -1;
    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Error, unable to GetLabelsData",
                               "Attempting to read a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    WSLabelsDataArray *vda = NULL;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    if (DecompileCacheEnabled)
        vector_block = CurrentVectorBlock;
    else
        vector_block = vector_offsets[locator_index].dref();

    if (!BlockPagedIn(EV_VECTOR_LABELS, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_LABELS);
        int status = ReadVectorBlock(locator_index, vector_block);      // page the block into memory
        if (status != 0) return status;
    }

    vda = (WSLabelsDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LABELS);
    int array_index =  vector_number - vector_block->get_vo_offset();
    return GetLabelsData(array_index, vda, labels_data);
}


/****************************************************************************/
/*  WSVectorDataStorage   : RemoveLabelsData                                */
/****************************************************************************/
void WSVectorDataStorage::
RemoveLabelsData (int array_index, WSLabelsDataArray *vda)
{
    WSLabelsContainer *lp = (WSLabelsContainer*) (*vda)[array_index].dref();
    if (lp != NULL)
        delete(lp);
    (*vda)[array_index].SetNull();
}

/****************************************************************************/
/*  WSVectorDataStorage   : RemoveLabelsData                                */
/****************************************************************************/
void WSVectorDataStorage::
RemoveLabelsData (int vector_number)
{
    if (DataRatio != 1) return;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Error, unable to RemoveLabelsData",
                               "Attempting to remove labels for a vector beyond the end of the pattern");
            return;
        }
    }

    WSLabelsDataArray *vda = NULL;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    if (!BlockPagedIn(EV_VECTOR_LABELS, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_LABELS);
        int status = ReadVectorBlock(locator_index, vector_block);      // page the block into memory
        if (status != 0) return;
    }

    vda = (WSLabelsDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LABELS);
    int array_index = vector_number - vector_block->get_vo_offset();

    RemoveLabelsData(array_index, vda);

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_LABELS, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);                // update file change type
}


/****************************************************************************/
/*  WSVectorDataStorage   : SetCommentData                                  */
/****************************************************************************/
void WSVectorDataStorage::
SetCommentData (int array_index, const VectorCommentData &comment_data, WSCommentDataArray *vda)
{
    WSCommentContainer *cp = (WSCommentContainer*)&((*vda)[array_index]);
    cp->SetCommentData(comment_data, BASE_SHARED_SHMINFO);
}

/****************************************************************************/
/*  WSVectorDataStorage   : SetCommentData                                  */
/****************************************************************************/
int WSVectorDataStorage::
SetCommentData (int vector_number, const VectorCommentData &comment_data)
{
    if (DataRatio != 1) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors())
        {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                               "Error, unable to SetCommentData",
                               "Attempting to set a vector beyond the end of the pattern",
                               "Use InsertVector to increase the pattern size");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();


    WSCommentDataArray *vda;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    if (!BlockPagedIn(EV_VECTOR_COMMENTS, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_COMMENTS);
        int status = ReadVectorBlock(locator_index, vector_block);      // page the block into memory
        if (status != 0) return status;
    }

    vda = (WSCommentDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_COMMENTS);
    int array_index = vector_number - vector_block->get_vo_offset();
    SetCommentData(array_index, comment_data, vda);

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_COMMENTS, EV_WS_FILE_DIRTY);
    vector_block->set_vo_file_change(WSFileBlockDataMod);                       // update file change type
    return 0;
}

/****************************************************************************/
/*  WSVectorDataStorage   : GetCommentData                                  */
/****************************************************************************/
int WSVectorDataStorage::
GetCommentData (int array_index, WSCommentDataArray *vda, VectorCommentData &comment_data)
{
    WSCommentContainer *cp = (WSCommentContainer*)&((*vda)[array_index]);
    return cp->GetCommentData(comment_data);
}

/****************************************************************************/
/*  WSVectorDataStorage   : GetCommentData                                  */
/****************************************************************************/
int WSVectorDataStorage::
GetCommentData (int vector_number, VectorCommentData &comment_data)
{
    if (DataRatio != 1) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors())
        {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Error, unable to GetCommentData",
                               "Attempting to read a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    WSCommentDataArray *vda;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    if (DecompileCacheEnabled)
        vector_block = CurrentVectorBlock;
    else {
        vector_block = vector_offsets[locator_index].dref();
	if (work_space_mode != EV_WS_SEQUENTIAL)
	    CurrentBlockNum = GetLocatorIndex(vector_number);
    }

    if (!BlockPagedIn(EV_VECTOR_COMMENTS, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_COMMENTS);
        int status = ReadVectorBlock(locator_index, vector_block);                                      // page the block into memory
        if (status != 0) return status;
    }

    vda = (WSCommentDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_COMMENTS);
    int array_index =  vector_number - vector_block->get_vo_offset();
    return GetCommentData(array_index, vda, comment_data);
} 

/****************************************************************************/
/*  WSVectorDataStorage   : RemoveCommentData                               */
/****************************************************************************/
void WSVectorDataStorage::
RemoveCommentData (int array_index, WSCommentDataArray *vda)
{
    WSCommentContainer cp = *(WSCommentContainer*)&((*vda)[array_index]);
    if  (!cp.IsNull())
        cp.free();
    (*vda)[array_index].SetNull();
}

/****************************************************************************/
/*  WSVectorDataStorage   : RemoveCommentData                               */
/****************************************************************************/
void WSVectorDataStorage::
RemoveCommentData (int vector_number)
{
    if (DataRatio != 1) return;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors())
        {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Error, unable to RemoveCommentData",
                               "Attempting to remove comment for a vector beyond the end of the pattern");
            return;
        }
    }

    WSCommentDataArray *vda;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    if (!BlockPagedIn(EV_VECTOR_COMMENTS, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_COMMENTS);
        int status = ReadVectorBlock(locator_index, vector_block);              // page the block into memory
        if (status != 0) return;
    }

    vda = (WSCommentDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_COMMENTS);
    int array_index = vector_number - vector_block->get_vo_offset();

    WSCommentContainer cp = *(WSCommentContainer*)&((*vda)[array_index]);
    if  (!cp.IsNull()) {
        cp.free();
        (*vda)[array_index].SetNull();

        // modify the dirty bits to reflect the change to the vector
        vector_block->set_block_dirty(EV_VECTOR_COMMENTS, EV_WS_FILE_DIRTY);
        vector_block->set_vo_file_change(WSFileBlockDataMod);                   // update file change type
    }
}

/****************************************************************************/
/*  WSVectorDataStorage   : SetMicroInstId                                  */
/****************************************************************************/
int WSVectorDataStorage::
SetMicroInstId (int vector_number, int microinst_id)
{
    if (DataRatio != 1) return -1;
    //TR_DEBUG0(PATTERN_WS,BIT_1,0,"ENTER SetMicroInstId ()");

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors())
        {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                               "Error, unable to SetMicroInstId",
                               "Attempting to set a vector beyond the end of the pattern",
                               "Use InsertVector to increase the pattern size");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    WSMicroInstDataArray *vda;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    if (!BlockPagedIn(EV_VECTOR_MICROINST, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_MICROINST);
        int status = ReadVectorBlock(locator_index, vector_block);      // page the block into memory
        if (status != 0) return status;
    }

    vda = (WSMicroInstDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_MICROINST);
    int array_index = vector_number - vector_block->get_vo_offset();
    (*vda)[array_index] = microinst_id;

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_MICROINST, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);                       // update file change type

    return 0;
}

/****************************************************************************/
/*  WSVectorDataStorage   : GetMicroInstId                                  */
/****************************************************************************/
int WSVectorDataStorage::
GetMicroInstId (int vector_number)
{
    if (DataRatio != 1) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors())
        {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Error, unable to GetMicroInstId",
                               "Attempting to read a vector beyond the end of the pattern");
            return -1;
        }
    }
    if (vector_number < 0) {
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                           "Error, unable to GetMicroInstId",
                           "Attempting to read a vector before the beginning of the pattern");
        return -1;
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    WSMicroInstDataArray *vda;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    if (DecompileCacheEnabled)
        vector_block = CurrentVectorBlock;
    else
        vector_block = vector_offsets[locator_index].dref();

    if (!BlockPagedIn(EV_VECTOR_MICROINST, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_MICROINST);
        int status = ReadVectorBlock(locator_index, vector_block);      // page the block into memory
        if (status != 0) return status;
    }

    vda = (WSMicroInstDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_MICROINST);
    int array_index =  vector_number - vector_block->get_vo_offset();
    return (*vda)[array_index];
}

/****************************************************************************/
/*  WSVectorDataStorage   : RemoveMicroInstData                             */
/****************************************************************************/
void WSVectorDataStorage::
RemoveMicroInstId (int vector_number)
{
    if (DataRatio != 1) return;
    //TR_DEBUG0(PATTERN_WS,BIT_1,0,"ENTER GetMicroInstId ()");

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors())
        {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Error, unable to RemoveMicroInstData",
                               "Attempting to read a vector beyond the end of the pattern");
            return;
        }
    }

    WSMicroInstDataArray *vda = NULL;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    if (!BlockPagedIn(EV_VECTOR_MICROINST, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_MICROINST);
        int status = ReadVectorBlock(locator_index, vector_block);              // page the block into memory
        if (status != 0) return;
    }

    vda = (WSMicroInstDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_MICROINST);
    int array_index =  vector_number - vector_block->get_vo_offset();

    // remove the micro-instruction id (-1 is not used)
    (*vda)[array_index] = -1;

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_MICROINST, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);                       // update file change type
}


/****************************************************************************/
/*  WSVectorDataStorage   : GetMicroInstBlockData                           */
/****************************************************************************/
int* WSVectorDataStorage::
GetMicroInstBlockData (int block_num, int &offset, int& num_vecs)
{
    if (block_num >= GetNumBlocks()) {
        tr_error_handler ( ERR_ADVISORY, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                           "Unable to get micro instruction block data",
                           "Attempting to read a block beyond the end of the pattern");
        return NULL;
    }

    int status = 0;
    VectorOffsetData* vector_block = NULL;
    if (DecompileCacheEnabled)
        vector_block = CurrentVectorBlock;
    else
        vector_block = vector_offsets[block_num].dref();

    if (!BlockPagedIn(EV_VECTOR_MICROINST, block_num)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_MICROINST);
        status = ReadVectorBlock(block_num, vector_block); // page the block into memory
        if (status != 0) return NULL;
    }

    offset = vector_block->get_vo_offset();
    num_vecs = vector_block->get_vo_size();
    VectorDataArray* vda = (VectorDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_MICROINST);
    
    return (vda) ? vda->GetArray() : NULL;
}


/****************************************************************************/
/*  WSVectorDataStorage   : SetWidNumber                                    */
/****************************************************************************/
int WSVectorDataStorage::
SetIdNumber (int vector_number, int wid_number)
{
    if (DataRatio != 1) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors())
        {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                               "Error, unable to IdNumber",
                               "Attempting to set a vector beyond the end of the pattern",
                               "Use InsertVector to increase the pattern size");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    WSWidNumDataArray* vda = NULL;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    if (!BlockPagedIn(EV_VECTOR_WIDNUM, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_WIDNUM);
        int status = ReadVectorBlock(locator_index, vector_block);              // page the block into memory
        if (status != 0) return status;
    }

    vda = (WSWidNumDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_WIDNUM);
    int array_index =  vector_number - vector_block->get_vo_offset();

    // set the wid number
    (*vda)[array_index] = wid_number;

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_WIDNUM, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);                       // update file change type

    return 0;
}

/****************************************************************************/
/*  WSVectorDataStorage   : GetWidNumber                                    */
/****************************************************************************/
int WSVectorDataStorage::
GetIdNumber (int vector_number, boolean /* DoPartial */)
{
    if (DataRatio != 1) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( ERR_ADVISORY, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Unable to get waveform ID number",
                               "Attempting to read a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (vector_number < 0) return -1;

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    int status = 0;
    WSWidNumDataArray* vda = NULL;
    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = NULL;
    if (DecompileCacheEnabled)
        vector_block = CurrentVectorBlock;
    else
        vector_block = vector_offsets[locator_index].dref();

    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_WIDNUM, locator_index)) {
	
	std::vector <WSVectorComponent> types(1, EV_VECTOR_WIDNUM);
	if (pattern_lv->GetGwidFlag() == true) {
	    types.push_back(EV_VECTOR_GWID);
	    types.push_back(EV_VECTOR_DOMAIN_GWID);
	}
	if (pattern_lv->GetPSelIdFlag() == true) {
	    types.push_back(EV_VECTOR_PSEL_ID);
	    types.push_back(EV_VECTOR_DOMAIN_PSEL_ID);
	}
	if (pattern_lv->IsDirEnabled() == true) {
	    types.push_back(EV_VECTOR_DIRECTION_ID);
	    types.push_back(EV_VECTOR_DOMAIN_DIRECTION_ID);
	}

        ScopeWSCxt VOSelect(this, true /* DoPartial */, types);
        status = ReadVectorBlock(locator_index, vector_block);  // page the block into memory
        if (status != 0) return status;
    }

    vda = (WSWidNumDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_WIDNUM);
    if (vda == NULL) return -1;

    int array_index =  vector_number - vector_block->get_vo_offset();
    return (*vda)[array_index];
}

/****************************************************************************/
/*  WSVectorDataStorage   : GetDirId                                        */
/****************************************************************************/
int WSVectorDataStorage::
GetDirId(int vector_number, std::vector<int>& dir_ids) const
{
    if (vector_number < 0) return -1;
    vector_number = vector_number * DataRatio;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( ERR_ADVISORY, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Unable to get Direction ID number",
                               "Attempting to read a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        ((WSVectorDataStorage*)this)->AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = (DecompileCacheEnabled) ? CurrentVectorBlock : vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DIRECTION_ID, locator_index)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_DIRECTION_ID);
        if (non_const_this->ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSDirNumDataArray* vda = (WSDirNumDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DIRECTION_ID);
    if (vda == NULL) return -1;

    // get the id number
    int array_index = vector_number - vector_block->get_vo_offset();
    dir_ids.resize(DataRatio);
    for (int drPhase = 0; drPhase < DataRatio; ++drPhase) {
        dir_ids[drPhase] = (*vda)[array_index + drPhase];  // get the direction id number
    }
    return 0;
}

// This is only called from the Loader and the expectation is that it is
// called when we start loading a block so that the array data
// returned starts with the local vector 0.
int WSVectorDataStorage::
GetDirIdArray(int block_num, std::vector<unsigned int> &data_array) const
{
    if (block_num < 0) return -1;

    int num_blocks = vector_offsets.LargestDefined() + 1;
    if (block_num > num_blocks) {
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR",0, __FILE__, __LINE__,
                           "Error, unable to get Direction Identifier",
                           "Attempting to read a block beyond the end of the workspace");
        return -1;
    }

    VectorOffsetData* vector_block = vector_offsets[block_num].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DIRECTION_ID, block_num)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_DIRECTION_ID);
        if (non_const_this->ReadVectorBlock(block_num, vector_block) != 0) return -1;
    }

    WSDirNumDataArray* vda = (WSDirNumDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DIRECTION_ID);
    if (vda == NULL) return -1;

    int num_entries = vector_block->get_vo_size();
    data_array.resize(num_entries);

    int *data_array_ptr = (int*)(data_array.data());
    int *ws_array_ptr = vda->GetArray();
    if ((data_array_ptr != NULL) && (ws_array_ptr != NULL)) {
        memcpy(data_array_ptr, ws_array_ptr, num_entries*sizeof(int));
    }

    return 0;
}

/****************************************************************************/
/*  WSVectorDataStorage   : SetDirId                                        */
/****************************************************************************/
int WSVectorDataStorage::
SetDirId(int vector_number, const std::vector<int>& dir_ids)
{
    if (vector_number < 0) return -1;
    vector_number = vector_number * DataRatio;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                               "Error, unable to set the Direction Id",
                               "Attempting to set an Id on a vector beyond the end of the pattern",
                               "Use InsertVector to increase the pattern size");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DIRECTION_ID, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_DIRECTION_ID);
        if (ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSDirNumDataArray* vda = (WSDirNumDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DIRECTION_ID);
    int array_index =  vector_number - vector_block->get_vo_offset();

    // set the id number
    if (dir_ids.size() < DataRatio) return -1;
    for (int drPhase = 0; drPhase < DataRatio; ++drPhase) {
        (*vda)[array_index + drPhase] = dir_ids[drPhase];  // set the direction id number
    }

    vector_block->set_block_dirty(EV_VECTOR_DIRECTION_ID, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);   // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);   // update file change type

    return 0;
}


WSBlockFileChangeType  WSVectorDataStorage::GetFileChangeFlag(int block_number)
{
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[block_number].dref();
    if (vector_block)
    {
        return vector_block->get_vo_file_change();
    }
    return WSFileBlockNoChange;
}


WSBlockTesterChangeType  WSVectorDataStorage::GetTesterChangeFlag(int block_number)
{
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[block_number].dref();
    if (vector_block)
    {
        return vector_block->get_vo_tester_change();
    }
    return WSTesterBlockNoChange;

}

// -------------------------------------------------------------------------
// Returns the WSScanDefintion record which contains the ScanLength, ScanBlock
// where that scan chain is, and the ScanBlockEntryRecIndex for the begining
// of the scan chain.  This is valid when the DataType for the workspace is
// EV_WS_SCAN_VEC.
// -------------------------------------------------------------------------
WSScanDefinition& WSVectorDataStorage::
GetScanDefintion(int block_num, int scan_def_index)
{
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[block_num].dref();
    if (scan_def_index == -1) {
	scan_def_index = ScanDefinitionIndex;
	ScanDefinitionIndex++;
    }
    
    return vector_block->GetScanDefintion(scan_def_index);
}

// -------------------------------------------------------------------------
//  Returns the number of ScanBlockEntries.
//  Th is method is only valid when the DataType for the workspace is
//  EV_WS_SCAN_VEC.
// -------------------------------------------------------------------------
int WSVectorDataStorage::
GetNumScanBlockEntries(int block_num) const
{
    int num_block_entry_recs = 0;
    if (DataType == EV_WS_SCAN_VEC) {
        VectorOffsetData* vector_block = NULL;
        vector_block = vector_offsets[block_num].dref();
        num_block_entry_recs = vector_block->GetNumScanBlockEntries();
    }
    return num_block_entry_recs;
}
// -------------------------------------------------------------------------
// Returns the ScanBlockEntry record for the specified index.
// -------------------------------------------------------------------------
WSScanBlockEntry& WSVectorDataStorage::
GetScanBlockEntry(int block_num, int scan_entry_index)
{
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[block_num].dref();
    return vector_block->GetScanBlockEntry(scan_entry_index);
}


// -------------------------------------------------------------------------
// Allocate size bytes of memory for the index GlobalInstrumentData.
// It also defines the compression mode (EVf_WriteMode) to use for instrument data.
// If the memory was allocated for the index, it gets resized to the new size.
// Note: Use GetGlobalInstrumentData(index) to get the data blob.
//       Use GetGlobalInstrumentDataSize(index) to get the size of data blob.
//       Use GetGlobalInstrumentDataMode(index) to get the compression mode of data blob.
// Returns false, for invalid data index or size.
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
AllocateGlobalInstrumentData(int index, int size, int mode)
{
    if ((index >= 0) && (size > 0)) {
        int globalInstDataSize = GlobalInstrumentDataArraySize[index];
        if (globalInstDataSize == 0) {
            // Allocate the memory
            GlobalInstrumentDataArray[index].malloc(size, BASE_SHMINFO);
            GlobalInstrumentDataArraySize[index] = size;
        }
        else if (globalInstDataSize != size) {
            // Presize the memory
            GlobalInstrumentDataArray[index].realloc(size, BASE_SHMINFO);
            GlobalInstrumentDataArraySize[index] = size;
        }
        // Save the compression mode for the instrument data
        GlobalInstrumentDataArrayMode[index] = mode;
        return (true);
    }
    return (false);
}

// -------------------------------------------------------------------------
// Return instrument specific global data blob for the given data index.
// Caller is responsible for providing large enought buffer to store the global data blob information.
// Note: Normally called after AllocateGlobalInstrumentData(index, size, mode).
// -------------------------------------------------------------------------
int WSVectorDataStorage::
GetGlobalInstrumentData(int index, void* buffer, int buffer_size, bool compressData) const
{
    int tsDataSize = 0;
    if ((index >= 0) && (index < GlobalInstrumentDataArray.GetSize())) {
        void *globalInstDataPtr = GlobalInstrumentDataArray[index].dref();
        int globalInstDataSize = GlobalInstrumentDataArraySize[index];
        if (globalInstDataPtr != NULL) {
            if (compressData == true) {
                static ltxzip ltx_zip;
                int compressed_size = 0;
                ltx_byte *compressed_data = NULL;
                // compress the data
                ltx_zip.make_packet (buffer_size, (ltx_char *)globalInstDataPtr, compressed_size, compressed_data);
                if (compressed_size > buffer_size) {
                    // Error: Input buffer not large enougth to return compressed data
                    return (-1);
                }
                tsDataSize = compressed_size;
                memcpy(buffer, compressed_data, compressed_size);
            }
            else {
                if (globalInstDataSize > buffer_size) {
                    // Error: Input buffer not large enougth to return uncompressed data
                    return (-1);
                }
                tsDataSize = globalInstDataSize;
                memcpy(buffer, globalInstDataPtr, globalInstDataSize);
            }
        }
    }
    return (tsDataSize);
}

// -------------------------------------------------------------------------
// This method copies the data in the buffer into the specified GlobalInstrumentData.
// The GlobalInstrumentData has to be allocated and be big enough to contain the
// specified buffer. The return status will be true on success and false if there
// is an error.
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
SetGlobalInstrumentData(int index, void* buffer, int buffer_size)
{
    bool status = false;
    if ((index >= 0) && (index < GlobalInstrumentDataArray.GetSize())) {
        void *globalInstDataPtr = GlobalInstrumentDataArray[index].dref();
        int globalInstDataSize = GlobalInstrumentDataArraySize[index];
        if (globalInstDataPtr != NULL && buffer_size <= globalInstDataSize) {
            memcpy(globalInstDataPtr, buffer, buffer_size);
            status = true;
        }
    }

    return status;
}

// -------------------------------------------------------------------------
// Allocate size bytes of memory for the index BlockInstrumentData for a block.
// It also defines the compression mode (EVf_WriteMode) to use for the BlockInstrumentData.
// If the memory was allocated for the index, it gets resized to the new size.
// Note: Use GetBlockInstrumentData(block, index) to get the data blob.
//       Use GetBlockInstrumentDataSize(block, index) to get the size of data blob.
//       Use GetBlockInstrumentDataMode(block, index) to get the compression mode of data blob.
// Returns false, for invalid block number or data index or size.
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
AllocateBlockInstrumentData(int block, int index, int size, int mode)
{
    VectorOffsetData* vector_block = vector_offsets[block].dref();
    if (vector_block != NULL) {
        if (!BlockPagedIn(EV_INSTRUMENT_DATA, block)) {
            ScopeWSCxt VOSelect(this, true, EV_INSTRUMENT_DATA);
            // page the block into memory
            if (ReadVectorBlock(block, vector_block) != 0) return (-1);
        }
        int changeInSize = vector_block->AllocateInstrumentData(index, size, mode);
        vector_block->set_vo_file_change(WSFileBlockDataMod);  // we re-use the same block over and over again.
#if !defined(STAND_ALONE)
        PatternLV* patlv = pattern_lv.dref();
        // update the pattern workspace size;
        if (patlv != NULL) {
            patlv->IncWSDataSize(changeInSize);  // update pattern with new size
        }
#endif // !defined(STAND_ALONE)
        return (true);
    }
    return (false);
}

// -------------------------------------------------------------------------
// This method return BlockInstrumentData blob for the given block number and data index.
// Caller is responsible for providing large enought buffer to store the block data blob information.
// The compressData flag identifies whether the blob data should be returned in LTXC proprietary zip format or uncompressed.
// Returns the number of data (bytes) returned in the buffer.
// Returns -1 (as error), for invalid block number or data index or buffer_size.
// Note: Normally called after AllocateBlockInstrumentData(block, index, size, mode).
// -------------------------------------------------------------------------
int WSVectorDataStorage::
GetBlockInstrumentData(int block_number, int index, void* buffer, int buffer_size, bool compressData) const
{
    int tsDataSize = 0;
    if ((block_number >= 0) && (block_number < vector_offsets.GetSize())) {
        VectorOffsetData* vector_block = vector_offsets[block_number].dref();
        if (vector_block != NULL) {
            if (!BlockPagedIn(EV_INSTRUMENT_DATA, block_number)) {
                WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
                ScopeWSCxt VOSelect(non_const_this, true, EV_INSTRUMENT_DATA);
                // page the block into memory
                if (non_const_this->ReadVectorBlock(block_number, vector_block) != 0) return (-1);
            }
            return (vector_block->GetInstrumentData(index, buffer, buffer_size, compressData));
        }
    }
    return (tsDataSize);
}

// -------------------------------------------------------------------------
// This method copies the data in the buffer into the specified BlockInstrumentData.
// The BlockInstrumentData has to be allocated and be big enough to contain the
// specified buffer. The return status will be true on success and false if there
// is an error.
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
SetBlockInstrumentData(int block, int index, void* buffer, int buffer_size)
{
    bool status = false;
    if ((block >= 0) && (block < vector_offsets.GetSize())) {
        VectorOffsetData* vector_block = vector_offsets[block].dref();
        if (vector_block != NULL) {
            status = (vector_block->SetInstrumentData(index, buffer, buffer_size));
        }
    }
    return status;
}
// -------------------------------------------------------------------------

/****************************************************************************/
/*  Retrieve an array of ID Numbers from for the block.                     */
/****************************************************************************/
int* WSVectorDataStorage::
GetIdNumberBlockData (int block_num, int &offset, int& num_vecs)
{
    if (block_num >= GetNumBlocks()) {
        tr_error_handler ( ERR_ADVISORY, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                           "Unable to get micro instruction block data",
                           "Attempting to read a block beyond the end of the pattern");
        return NULL;
    }

    int status = 0;
    VectorOffsetData* vector_block = NULL;
    if (DecompileCacheEnabled)
        vector_block = CurrentVectorBlock;
    else
        vector_block = vector_offsets[block_num].dref();

    if (!BlockPagedIn(EV_VECTOR_WIDNUM, block_num)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_WIDNUM);
        status = ReadVectorBlock(block_num, vector_block); // page the block into memory
        if (status != 0) return NULL;
    }

    offset = vector_block->get_vo_offset();
    num_vecs = vector_block->get_vo_size();
    VectorDataArray* vda = (VectorDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_WIDNUM);
    return (vda) ? vda->GetArray() : NULL;
}



/****************************************************************************/
/*  FlushBlock     Returns TRUE if the work space is in SEQUENTIAL mode and */
/*                 the vector is the last vector of the block. Otherwise it */
/*                 will return FALSE.                                       */
/****************************************************************************/
int WSVectorDataStorage::
FlushBlock(int block_size)
{
    if (work_space_mode == EV_WS_SEQUENTIAL && (block_size >= VectorsPerBlock))
        return TRUE;
    else
        return FALSE;
}

/****************************************************************************/
/*  CleanBlock     This method cleans up the vector block so the memory can */
/*                 be reused by the next locator array location when the    */
/*                 work space is in SEQUENTIAL mode.                        */
/****************************************************************************/
void WSVectorDataStorage::
CleanBlock (int locator_index)
{
    // NOTE: Only few of the components are to be cleared. These are the components which
    //       are sparsely populated and used only when defined. They needs to be initiallized/cleared
    //       to their unused value.
    //       e.g., Comment, Label, MicroInstruction
    //       Other components gets overwritten on each vector unconfitionally, hence they
    //       do not need to be cleared here for performance reason.
    //       e.g., WID, LEVEL, PSEL, DIR, DomainGWID, DomainPSEL, DomainDIR

    WSLabelsDataArray* labels_vda = NULL;
    WSCommentDataArray* comment_vda = NULL;
    WSMicroInstDataArray* microinst_id_vda = NULL;

    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    if (ComponentUsed(EV_VECTOR_COMMENTS))
        comment_vda = (WSCommentDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_COMMENTS);
    if (ComponentUsed(EV_VECTOR_LABELS))
        labels_vda = (WSLabelsDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LABELS);
    if (ComponentUsed(EV_VECTOR_MICROINST))
        microinst_id_vda = (WSMicroInstDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_MICROINST);

    for (int count = 0; count < VectorsPerBlock; count++) {
        if (labels_vda != NULL)
            RemoveLabelsData (count, labels_vda);
        if (comment_vda != NULL)
            RemoveCommentData (count, comment_vda);
        if (microinst_id_vda != NULL)
            (*microinst_id_vda)[count] = -1;
    }
} 

/****************************************************************************/
/*  MoveBlock      This method moves the locator array pointers so the      */
/*                 to index pointer points to the clean block and the       */
/*                 from index pointer is set to MAPMNULL. This method is    */
/*                 used only when the work space is in  SEQUENTIAL mode.    */
/****************************************************************************/
void WSVectorDataStorage::
MoveBlock( int from_index, int to_index)
{
    VectorOffsetData* from_vector_block = vector_offsets[from_index].dref();
    VectorOffsetData* to_vector_block = vector_offsets[to_index].dref();
    shmptr *from_vda = from_vector_block->GetVectorData().GetArray();
    shmptr *to_vda = to_vector_block->GetVectorData().GetArray();

    to_vector_block->SetCacheVDA(from_vector_block->GetCacheVDA());
    from_vector_block->SetCacheVDA(NULL);

    for (int ci = 0; ci < EV_END_VECTOR_COMPONENTS; ci++) {
        if (ComponentUsed((WSVectorComponent)ci)) {
            to_vda[ci] = from_vda[ci];
            from_vda[ci].SetNull();
        }
    }
}


/****************************************************************************/
/*  AllocateBlock  This method modifies the vector offsets data structure to*/
/*                 make it think a new block has been inserted. This method */
/*                 is used only when the work space is in SEQUENTIAL mode.  */
/****************************************************************************/
boolean WSVectorDataStorage::
AllocateBlock(int block_index)
{
   boolean status = TRUE;  // assume we are allocating a block

    int blk_size = VectorsPerBlock;
    // instrument blocks need to have some size, the value is not really important, this is used by the 
    // GetNumBlocks method called by LoadSlice, normal vector and scan vector need to start with size of 0
    // size is incremented as compile is done in sequential mode
    if (DataType == EV_WS_SCAN_VEC || (work_space_mode == EV_WS_SEQUENTIAL && DataType != EV_WS_INSTRUMENT_DATA))
	blk_size = 0;

   if (vector_offsets[block_index].IsNull())
#if !defined(STAND_ALONE)
    vector_offsets[block_index] =
      new(BASE_SHARED_SHMINFO) VectorOffsetData(VectorsPerBlock, 0, blk_size, WSFileBlockNoChange, WSTesterBlockReload);
#else
    vector_offsets[block_index] =
      new VectorOffsetData(VectorsPerBlock, 0, blk_size, WSFileBlockNoChange, WSTesterBlockReload);
#endif // !defined(STAND_ALONE)
  else
    { // no allocation
      vector_offsets[block_index]->set_vo_size(blk_size);
      vector_offsets[block_index]->set_vo_file_offset(WSFileBlockNoChange);
      vector_offsets[block_index]->set_vo_tester_change(WSTesterBlockReload);
    }
  UpdateVectorOffsets();
  return status;
}

void WSVectorDataStorage::
UpdateVectorOffsets()

{
  // updates the vector_offsets in each of the blocks based on the
  // each blocks size.

  int offset = vector_offsets[0]->get_vo_offset();
  int num_elements = vector_offsets.LargestDefined() +1;
  for (int index = 1; index < num_elements; index++)
    {
      offset = offset + vector_offsets[index-1]->get_vo_size();
      vector_offsets[index]->set_vo_offset(offset);
    }
  FileDirtyBits = FileDirtyBits | WS_SetupDataDirty;
}

/****************************************************************************/
/* CreateVector -                                                           */
/****************************************************************************/
int WSVectorDataStorage::
CreateVector(int default_wid, int num_vectors)
{
    EV_ASSERT1 (num_vectors > 0, "Invalid number of vectors to create (%d) ", num_vectors);

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        int pat_size = GetNumVectors();
        if (pat_size > 0) return -1;
    }

    int status = 0;
    int blocks_to_add = ((num_vectors-1) / VectorsPerBlock) +1;                                 // get number blocks to add
    int blk_size = VectorsPerBlock;
    int remaining_vecs = num_vectors;
    int blk_offset = 0;
    VectorOffsetData* new_vector_block=NULL;
    for (int blk_index = 0; blk_index < blocks_to_add; blk_index++) {
        if (remaining_vecs < VectorsPerBlock)
            blk_size = remaining_vecs;
	// instrument blocks need to have some size, the value is not really important, this is used by the 
	// GetNumBlocks method called by LoadSlice, normal vector and scan vector need to start with size of 0
	// size is incremented as compile is done in sequential mode
        if (DataType == EV_WS_SCAN_VEC || (work_space_mode == EV_WS_SEQUENTIAL && DataType != EV_WS_INSTRUMENT_DATA))
            blk_size = 0;
#if !defined(STAND_ALONE)
        new_vector_block = new(BASE_SHARED_SHMINFO) VectorOffsetData(VectorsPerBlock, blk_offset, blk_size, WSFileBlockInserted, WSTesterBlockReload);
#else
        new_vector_block = new VectorOffsetData(VectorsPerBlock, blk_offset, blk_size, WSFileBlockInserted, WSTesterBlockReload);
#endif //!defined(STAND_ALONE)

        // Create space for the new vectors,  in EVf_Create mode ReadVectorBlock does not attempt to read
        // from the file, it simply creates the necessary data structures

        status = ReadVectorBlock(blk_index, new_vector_block);
        if (status != 0) return status;

        vector_offsets[blk_index] = new_vector_block;
        blk_offset += blk_size;
        remaining_vecs -= blk_size;

        if (ComponentUsed(EV_VECTOR_WIDNUM)) {
            WSWidNumDataArray* vda = (WSWidNumDataArray*)new_vector_block->GetVectorDataArray(EV_VECTOR_WIDNUM);
            tr_assert(vda != NULL);
            for (int ary_idx = 0; ary_idx < blk_size; ary_idx++)
                (*vda)[ary_idx] = default_wid;
        }
    }
    Num_blocks = vector_offsets.LargestDefined() +1;
    FileDirtyBits = FileDirtyBits | WS_SetupDataDirty;

    return 0;
}

/****************************************************************************/
/*                                                                          */
/****************************************************************************/
void WSVectorDataStorage::
SetAllComponentsDirty(VectorOffsetData* vo)
{
    if (DataType == EV_WS_SCAN_VEC) {
        vo->set_block_dirty(EV_VECTOR_LEVELS, EV_WS_FILE_AND_TESTER_DIRTY);
        return;
    }

    if (DataType == EV_WS_INSTRUMENT_DATA) {
        vo->set_block_dirty(EV_INSTRUMENT_DATA, EV_WS_FILE_AND_TESTER_DIRTY);
        return;
    }

    vo->set_block_dirty(EV_VECTOR_LEVELS, EV_WS_FILE_AND_TESTER_DIRTY);
    vo->set_block_dirty(EV_VECTOR_WIDNUM, EV_WS_FILE_AND_TESTER_DIRTY);

    if (vo->BlockPagedIn(EV_VECTOR_LABELS)) {

        // check to see if there are any labels in this pattern for this block
        // if not, do not mark the labels dirty.
        WSLabelsDataArray* vda = (WSLabelsDataArray*)vo->GetVectorDataArray(EV_VECTOR_LABELS);
        int vda_size = vda->LargestDefined();

        shmptr *local_vda = vda->GetArray();
        int label_vectors = 0;
        for (int count = 0; count < vda_size +1; count++) {
            if( !local_vda[count].IsNull() )
                label_vectors++;
        }

        if (label_vectors > 0)
            vo->set_block_dirty(EV_VECTOR_LABELS, EV_WS_FILE_AND_TESTER_DIRTY);
    }

    if (vo->BlockPagedIn(EV_VECTOR_COMMENTS)) {
        // check to see if there are any comments in this pattern for this block
        // if not, do not mark the comments dirty.
        WSCommentDataArray* vda = (WSCommentDataArray*)vo->GetVectorDataArray(EV_VECTOR_COMMENTS);
        int vda_size = vda->LargestDefined();

        shmptr *local_vda = vda->GetArray();
        int comment_vectors = 0;
        for (int count = 0; count < vda_size +1; count++) {
            if( !local_vda[count].IsNull() )
                comment_vectors++;
        }

        if (comment_vectors > 0)
            vo->set_block_dirty(EV_VECTOR_COMMENTS, EV_WS_FILE_AND_TESTER_DIRTY);
    }

    vo->set_block_dirty(EV_VECTOR_MICROINST, EV_WS_FILE_AND_TESTER_DIRTY);
    vo->set_block_dirty(EV_VECTOR_GWID, EV_WS_FILE_AND_TESTER_DIRTY);
    vo->set_block_dirty(EV_VECTOR_PSEL_ID, EV_WS_FILE_AND_TESTER_DIRTY);
    vo->set_block_dirty(EV_VECTOR_DIRECTION_ID, EV_WS_FILE_AND_TESTER_DIRTY);
    if (DataRatio == 1) {
        vo->set_block_dirty(EV_VECTOR_DOMAIN_GWID, EV_WS_FILE_AND_TESTER_DIRTY);
        vo->set_block_dirty(EV_VECTOR_DOMAIN_PSEL_ID, EV_WS_FILE_AND_TESTER_DIRTY);
        vo->set_block_dirty(EV_VECTOR_DOMAIN_DIRECTION_ID, EV_WS_FILE_AND_TESTER_DIRTY);
    }

}

/****************************************************************************/
/*  InsertVector - Allocates space for a vector in the work space following */
/*                 the specified vector. All following vectors will be moved*/
/*                 down in the work space. Offset tables are updated and    */
/*                 a new data section will be created if there is no room   */
/*                 for expansion in the current data section.               */
/****************************************************************************/
int WSVectorDataStorage::
InsertVector(int vector_number, int num_vectors)
{
    vector_number = vector_number * DataRatio;
    num_vectors = num_vectors * DataRatio;

    EV_ASSERT1 (num_vectors > 0, "Invalid number of vectors to insert (%d) ", num_vectors);

    int pat_size = GetNumVectors();
    if (pat_size == 0) return -1; //InsertVector is only good if there are already vectors in the workspace. GC

    if (vector_number > pat_size) {     // check to make sure vectors are being inserted within the pattern space
        tr_error_handler (EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                          "Error, unable to InsertVector",
                          "Attempting to insert a vector beyond the end of the pattern");
        return -1;
    }

    int status = 0;
    int locator_index = GetLocatorArrayIndex(vector_number);                            // get index to block that contains vector
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    status = ReadVectorBlock(locator_index, vector_block);                                          // page the block into memory
    if (status != 0) return status;

    int ins_index = vector_number - vector_block->get_vo_offset(); // get offset in block
    int old_block_size = vector_block->get_vo_size();           // get size of block before insert

    int default_wid = 0;
    if (DataRatio == 1) { // Wid is only supported on DataRatio of 1
      VectorOffsetData* pre_vector_blk=NULL;
      pre_vector_blk = vector_offsets[0].dref();
      if (!BlockPagedIn(EV_VECTOR_WIDNUM, 0))
	status = ReadVectorBlock(0, pre_vector_blk);                                          // page the block into memory
      if (status != 0) return status;
      VectorDataArray *vda = (VectorDataArray *)pre_vector_blk->GetVectorDataArray(EV_VECTOR_WIDNUM);
      tr_assert(vda != NULL);
      int *wid_vda = vda->GetArray();
      tr_assert(wid_vda != NULL);
      
      default_wid = wid_vda[0];
    }

    int total_vectors = vector_block->get_vo_size() + num_vectors; // get block size after insert
    int num_blocks_to_add = total_vectors / (VectorsPerBlock);   // get number blocks to add

    if (IsScanPattern() && (num_blocks_to_add > 0)) {           /* This isn't supported right now! */
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                           "Error, unable to InsertVector specified vectors.",
                           "Edit to scan pattern cannot be handled incrementally.");
        return -1;
    }

    //int add_data_blocks = FALSE;                                                                                                        // initialize (no added blocks)

    // check to see if the new vectors will fit in the current block, if not prepare to add new blocks
    // The first step in adding more vectors is to update the vector_offsets with the new number of vectors
    // for each of the blocks. Then using the vector offsets, move the vectors to make room for the new
    // vectors.

    if (num_blocks_to_add > 0) {                                  // update vector_offsets for the new blocks
        //add_data_blocks = TRUE;                                   // adding data blocks for inserted vector(s)
        int split_size = total_vectors / (num_blocks_to_add +1);  // number of vectors per block
	split_size = (split_size / DataRatio) * DataRatio;        // make sure split_size is modulo DataRatio
        int remaining_vectors = total_vectors;

        // check to see if the vectors can be split among the blocks (with room to grow)
        VectorOffsetData* new_vector_block=NULL;
        if (total_vectors - (num_blocks_to_add+1)*split_size + split_size < VectorsPerBlock) {  // split the vectors between the blocks
            for (int scount = 0; scount < num_blocks_to_add; scount++) {
                vector_offsets.Skootch(locator_index +1);       // make room for new offset data for added blocks
#if !defined(STAND_ALONE)
                new_vector_block = new(BASE_SHARED_SHMINFO) VectorOffsetData(VectorsPerBlock, 0, split_size, WSFileBlockInserted, WSTesterBlockReload);
#else
                new_vector_block = new VectorOffsetData(VectorsPerBlock, 0, split_size, WSFileBlockInserted, WSTesterBlockReload);
#endif // !defined(STAND_ALONE)
                for (int ct = 0; ct < (int)EV_END_VECTOR_COMPONENTS; ct++) {
                    int storage_size=0;
                    if (ComponentUsed((WSVectorComponent)ct)) {
			
			if (!BlockPagedIn((WSVectorComponent)ct, locator_index))
			    status = ReadVectorBlock(locator_index, vector_block);                                          // page the block into memory
			if (status != 0) return -1;

                        new_vector_block->InitBlockData((WSVectorComponent)ct, Num_pins, storage_size, DecompileAllVectors, DecompilePinData);
#if !defined(STAND_ALONE)
                        pattern_lv->IncWSDataSize(storage_size);  // update pattern with new size
                        if (WorkSpaceRemovable) {
                            status = UpdateRemovableWSMemoryData();  // update the memory management info for Removable patterns
                            tr_assert(status == 0);
                        }
#endif // !defined(STAND_ALONE)
                        if (ct == EV_VECTOR_LEVELS) {
                            WSLevelsPinDataArray *level_vda = (WSLevelsPinDataArray*)new_vector_block->GetVectorDataArray((WSVectorComponent)ct);
                            int num_ws_pins = WSPins.LargestDefined() + 1;
                            for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
                                int pin = WSPins[pin_index];
                                if ((*level_vda)[pin].IsNull())
                                    (*level_vda)[pin] = WSLevelsPinContainer(VectorBlockSize, BASE_SHARED_SHMINFO);
                            }
                        }
                    }
                }
                vector_offsets[locator_index +1] = new_vector_block;
                remaining_vectors -= split_size;                        // calculate remaining vectors
            }
            vector_block->set_vo_size(remaining_vectors); // set number of vectors in block
        } else {                        // fill all blocks execpt the last block with consecutive vectors
            int block_size=0;
            for (int count = 0; count < num_blocks_to_add; count++) {
                vector_offsets.Skootch(locator_index +1);       // make room for new offset data for added blocks
                block_size = ((remaining_vectors - VectorsPerBlock) > VectorsPerBlock) ? VectorsPerBlock : (remaining_vectors - VectorsPerBlock);
#if !defined(STAND_ALONE)
                new_vector_block = new(BASE_SHARED_SHMINFO) VectorOffsetData(VectorsPerBlock, 0, block_size, WSFileBlockInserted, WSTesterBlockReload);
#else
                new_vector_block = new VectorOffsetData(VectorsPerBlock, 0, block_size, WSFileBlockInserted, WSTesterBlockReload);
#endif // !defined(STAND_ALONE)
                for (int ct = 0; ct < (int)EV_END_VECTOR_COMPONENTS; ct++) {
                    int storage_size = 0;
                    if (ComponentUsed((WSVectorComponent)ct)) {

			if (!BlockPagedIn((WSVectorComponent)ct, locator_index))
			    status = ReadVectorBlock(locator_index, vector_block);                                          // page the block into memory
			if (status != 0) return -1;

                        new_vector_block->InitBlockData((WSVectorComponent)ct, Num_pins, storage_size, DecompileAllVectors, DecompilePinData);
#if !defined(STAND_ALONE)
                        pattern_lv->IncWSDataSize(storage_size);  // update pattern with new size
                        if (WorkSpaceRemovable) {
                            status = UpdateRemovableWSMemoryData();  // update the memory management info for Removable patterns
                            tr_assert(status == 0);
                        }
#endif // !defined(STAND_ALONE)
                        if (ct == EV_VECTOR_LEVELS) {
                            WSLevelsPinDataArray *level_vda = (WSLevelsPinDataArray*)new_vector_block->GetVectorDataArray((WSVectorComponent)ct);
                            int num_ws_pins = WSPins.LargestDefined() + 1;
                            for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
                                int pin = WSPins[pin_index];
                                if ((*level_vda)[pin].IsNull())
                                    (*level_vda)[pin] = WSLevelsPinContainer(VectorBlockSize, BASE_SHARED_SHMINFO);
                            }
                        }
                    }
                }
                vector_offsets[locator_index +1] = new_vector_block;
                remaining_vectors -= block_size;                        // calculate remaining vectors
            }
            vector_block->set_vo_size(VectorsPerBlock); // set number of vectors in block
        }
    } else {
        vector_block->set_vo_size(total_vectors); // update block size to account for new vector(s)
    }

    vector_block->set_vo_file_change(WSFileBlockDataAndAddressMod);
    vector_block->set_vo_tester_change(WSTesterBlockReload);
    SetAllComponentsDirty(vector_block);
    UpdateVectorOffsets();      // update the locator offsets for the new vector(s)


    // move vectors to make room for the inserted vectors and create the
    // new vectors.

#if !defined(STAND_ALONE)
    /* if pattern is scan, we need to handle the vector data more
       intelligently so first we'll process the vector data and
       then we'll do everything else. */
    if (IsScanPattern()) {
	vector_block->ChangeScanOffsets (ins_index, num_vectors, old_block_size);
    }

#endif // !defined(STAND_ALONE)

    int from_index = 0;
    for (int component_index = 0; component_index < (int)EV_END_VECTOR_COMPONENTS; component_index++) {
        if (ComponentUsed((WSVectorComponent)component_index)) {
	    
	    if (!BlockPagedIn((WSVectorComponent)component_index, locator_index))
		status = ReadVectorBlock(locator_index, vector_block);                                          // page the block into memory
	    if (status != 0) return -1;

            void *from_vda = vector_block->GetVectorDataArray((WSVectorComponent)component_index);

            int to_locator_index = locator_index + num_blocks_to_add;
            VectorOffsetData* to_vector_block = vector_offsets[to_locator_index].dref();
            int to_index = to_vector_block->get_vo_size() -1;
            void *to_vda = to_vector_block->GetVectorDataArray((WSVectorComponent)component_index);

	    // only used for components that store ints
	    int *from_int_vda = ((VectorDataArray*)from_vda)->GetArray();
	    int *to_int_vda = ((VectorDataArray*)to_vda)->GetArray();

            // move the pointers to make room for the inserted vectors
            for (from_index = old_block_size -1; from_index >= ins_index; from_index--) {
                switch (component_index) {
                case EV_VECTOR_LEVELS: // copy the from levels vector to the to vector
                    {
                        int num_ws_pins = WSPins.LargestDefined() + 1;
                        for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
                            int pin = WSPins[pin_index];
			    WSLevelsPinContainer *from_ld = (WSLevelsPinContainer*)&((*(WSLevelsPinDataArray*)from_vda)[pin]);
			    WSLevelsPinContainer *to_ld = (WSLevelsPinContainer*)&((*(WSLevelsPinDataArray*)to_vda)[pin]);
                            to_ld->SetVectorData(to_index, from_ld->GetVectorData(from_index));
                        }
                    }
                    break;
                case EV_VECTOR_LABELS:
                case EV_VECTOR_COMMENTS:
                    (*((ShmptrArray*)to_vda))[to_index] = (*((ShmptrArray*)from_vda))[from_index];
                    (*((ShmptrArray*)from_vda))[from_index].SetNull();  // clear out pointer
                    break;
                case EV_VECTOR_MICROINST:
                case EV_VECTOR_WIDNUM:
                case EV_VECTOR_GWID:
                case EV_VECTOR_PSEL_ID:
                case EV_VECTOR_DIRECTION_ID:
                case EV_VECTOR_DOMAIN_GWID:
                case EV_VECTOR_DOMAIN_PSEL_ID:
                case EV_VECTOR_DOMAIN_DIRECTION_ID:
		    {
			
			to_int_vda[to_index] = from_int_vda[from_index];
			from_int_vda[from_index] = -1;                                  // clear out pointer
		    }
                    break;
                default:
                    EV_ASSERT0(FALSE, "Unknown vector component.\n");
                    break;
                }
                if (to_index == 0) {
                    to_locator_index--;
                    to_vector_block = vector_offsets[to_locator_index].dref();
                    to_vda = to_vector_block->GetVectorDataArray((WSVectorComponent)component_index);
		    to_int_vda = ((VectorDataArray*)to_vda)->GetArray();
                    to_index = to_vector_block->get_vo_size() -1;
                } else
                    to_index--;
            }

            VectorLevelsData vec_data(Num_pins, -1);

            for (int new_vector_count = 0; new_vector_count < num_vectors; new_vector_count++) {
                switch (component_index) {      // initialize new location(s)
                case EV_VECTOR_LEVELS:
		    this->SetLevelsData((vector_number + new_vector_count), vec_data, false);
                    break;
                case EV_VECTOR_LABELS:
                case EV_VECTOR_COMMENTS:
                    (*((ShmptrArray*)to_vda))[to_index].SetNull();
                    break;
                case EV_VECTOR_WIDNUM:
                    to_int_vda[to_index] = default_wid; // use lwid of previous vector as default. GC
                    break;
                case EV_VECTOR_MICROINST:
                case EV_VECTOR_GWID:
                case EV_VECTOR_PSEL_ID:
                case EV_VECTOR_DIRECTION_ID:
                case EV_VECTOR_DOMAIN_GWID:
                case EV_VECTOR_DOMAIN_PSEL_ID:
                case EV_VECTOR_DOMAIN_DIRECTION_ID:
                    to_int_vda[to_index] = -1;
                    break;
                }
                if (to_index ==0) {
                    if ((to_locator_index > 0) && ((new_vector_count + 1) < num_vectors)) {
                        to_locator_index--;
                        to_vector_block = vector_offsets[to_locator_index].dref();
                        to_vda = to_vector_block->GetVectorDataArray((WSVectorComponent)component_index);
			to_int_vda = ((VectorDataArray*)to_vda)->GetArray();
                        to_index = to_vector_block->get_vo_size() -1;
                    }
                } else
                    to_index--;
            }
            // copy remaining locations in the array, and clear old from vectors

            if (to_locator_index > locator_index) {             // if equal don't need to copy data
                switch (component_index) {
                case EV_VECTOR_LEVELS: // copy the from levels vector to the to vector
                    for (from_index = ins_index -1; to_index >= 0; from_index--) {
                        int num_ws_pins = WSPins.LargestDefined() + 1;
                        for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
                            int pin = WSPins[pin_index];

			    WSLevelsPinContainer *from_ld = (WSLevelsPinContainer*)&((*(WSLevelsPinDataArray*)from_vda)[pin]);
			    WSLevelsPinContainer *to_ld = (WSLevelsPinContainer*)&((*(WSLevelsPinDataArray*)to_vda)[pin]);

                            to_ld->SetVectorData(to_index, from_ld->GetVectorData(from_index));
                        }
                        to_index--;
                    }
                    break;
                    // move the pointers to the all other components except levels vectors
                case EV_VECTOR_LABELS:
                case EV_VECTOR_COMMENTS:
                    for (from_index = ins_index -1; to_index >= 0; from_index--) {
			(*((ShmptrArray*)to_vda))[to_index] = (*((ShmptrArray*)from_vda))[from_index];
			(*((ShmptrArray*)from_vda))[from_index].SetNull();  // clear out pointer
                        to_index--;
                    }
                    break;
                case EV_VECTOR_MICROINST:
                case EV_VECTOR_WIDNUM:
                case EV_VECTOR_GWID:
                case EV_VECTOR_PSEL_ID:
                case EV_VECTOR_DIRECTION_ID:
                case EV_VECTOR_DOMAIN_GWID:
                case EV_VECTOR_DOMAIN_PSEL_ID:
                case EV_VECTOR_DOMAIN_DIRECTION_ID:
                    for (from_index = ins_index -1; to_index >= 0; from_index--) {
                        to_int_vda[to_index] = from_int_vda[from_index];
                        from_int_vda[from_index] = -1;  // clear out ids
                        to_index--;
                    }
                    break;
                default:
                    EV_ASSERT0(FALSE, "Unknown vector component.\n");
                    break;
                }
            }
        }
    }

    // update the change types and file offset
    Num_blocks = vector_offsets.LargestDefined() +1;
    for (int li = locator_index + num_blocks_to_add + 1; li < Num_blocks; li++) {
        VectorOffsetData* following_vector_block=NULL;
        following_vector_block = vector_offsets[li].dref();
        if (following_vector_block->get_vo_size() > 0) {
            following_vector_block->set_vo_file_change(WSFileBlockAddressMod);
            following_vector_block->set_vo_tester_change(WSTesterBlockAddressChanged);
            SetAllComponentsDirty(following_vector_block);
        }
        following_vector_block->set_vo_file_offset(following_vector_block->get_vo_file_offset() - num_vectors);
    }

    return 0;
}


int WSVectorDataStorage::
DeleteVector(int vector_number, int num_vectors, int& invalid_vecs_removed)
{
    invalid_vecs_removed = 0;
    vector_number = vector_number * DataRatio;
    EV_ASSERT1 (num_vectors > 0, "Invalid number of vectors to delete (%d) ", num_vectors);
    num_vectors = num_vectors * DataRatio;

    if (vector_number >= GetNumVectors()) {
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                           "Error, unable to DeleteVector",
                           "Attempting to delete a vector beyond the end of the pattern");
        return -1;
    }

    int status = 0;
    int from_locator_index = 0;
    int locator_index = GetLocatorArrayIndex(vector_number);                            // get index to block that contains vector
    VectorOffsetData* vector_block = NULL;
    vector_block = vector_offsets[locator_index].dref();

    status = ReadVectorBlock(locator_index, vector_block);                                          // page the block into memory
    if (status != 0) return status;

    int del_index = vector_number - vector_block->get_vo_offset(); // get offset in block
    int old_block_size = vector_block->get_vo_size();           // get size of block before delete

    // check to make sure there are at least num_vectors remaining after vector number

    int total_vectors = vector_offsets[vector_offsets.LargestDefined()]->get_vo_size() +
        vector_offsets[vector_offsets.LargestDefined()]->get_vo_offset();

    EV_ASSERT0 (num_vectors <= total_vectors - vector_number,"Attempting to Delete more vectors than the pattern has");
    int num_vectors_to_move = 0; // number of vectors that need to be moved into the space vacated by the deletes

    VectorOffsetData* to_vector_block = NULL;
    VectorOffsetData* from_vector_block = NULL;
    for (int component_index = 0; component_index < EV_END_VECTOR_COMPONENTS; component_index++) {
        if (ComponentUsed((WSVectorComponent)component_index)) {

	    if (!BlockPagedIn((WSVectorComponent)component_index, locator_index))
		status = ReadVectorBlock(locator_index, vector_block);                                          // page the block into memory
	    if (status != 0) return -1;

            void *to_vda = vector_block->GetVectorDataArray((WSVectorComponent)component_index);
            int to_locator_index = locator_index;
            to_vector_block = vector_offsets[to_locator_index].dref();
            int to_index = del_index;
            int from_index = to_index;
            from_locator_index = to_locator_index;
            from_vector_block = vector_offsets[from_locator_index].dref();
            void* from_vda = to_vda;

	    // only used for components that store ints
	    int *from_int_vda = ((VectorDataArray*)from_vda)->GetArray();
	    int *to_int_vda = ((VectorDataArray*)to_vda)->GetArray();

            // remove the vectors that are to be deleted. Check to see if the whole block can be removed, if
            // it can be, remove the whole block (if block is already paged in, destruct individual elements).
            // If partial block, delete num vectors or until end of the current block.

            int vectors_remaining = num_vectors;                // number of vectors remaining to be deleted
            int block_size = 0;
            int delete_count = 0;
            while (vectors_remaining > 0)
            {
                block_size = from_vector_block->get_vo_size();
                delete_count = 0;
                if (from_index == 0 && vectors_remaining >= block_size &&
                    !BlockPagedIn((WSVectorComponent)component_index, from_locator_index)) {
                    // remove entire block by modifying the vectors offsets array

                    vectors_remaining -= block_size;
                    from_index  = block_size;
                }
                else {
                    // destruct the num_vector elements in the block or until the end of the block is reached

                    if (!BlockPagedIn((WSVectorComponent)component_index, from_locator_index)) {
                        status = ReadVectorBlock(from_locator_index, from_vector_block);
                        if (status != 0) return status;
                        from_vda = from_vector_block->GetVectorDataArray((WSVectorComponent)component_index);
			from_int_vda = ((VectorDataArray*)from_vda)->GetArray();
                    }

                    IntArray lwids(BASE_SHARED_SHMINFO, -1, 8, 8);
                    int *lwids_removed = NULL;

                    if (component_index == EV_VECTOR_WIDNUM) {
                        lwids.PreSize(block_size-from_index);
                        lwids_removed = lwids.GetArray();
                    }

                    int idx = 0;


                    // clear data in the vectors to be removed to the end of the block or the number vectors to delete
                    // which ever happens first
                    for (delete_count = 0; delete_count < vectors_remaining && from_index < block_size; delete_count++) {
                        switch (component_index) {
                        case EV_VECTOR_LEVELS: 
			    {

				int numWsPins = WSPins.LargestDefined() +1;
				if (numWsPins > 0) {

				    // get the vector data to see if the vector data was blank, if it was incerment
				    // invalid_vecs_removed.

				    WSLevelsPinContainer *from_ld = (WSLevelsPinContainer*)&((*(WSLevelsPinDataArray*)from_vda)[WSPins[0]]);
				    int16 old_lcellid = from_ld->GetVectorData(from_index);
				    if (old_lcellid == -1)
					invalid_vecs_removed++;
				}
			    }
                            break;
                        case EV_VECTOR_LABELS:
                            {
                                WSLabelsContainer *lc = (WSLabelsContainer*)((*((WSLabelsDataArray*)from_vda))[from_index].dref());
                                if (lc != NULL)
                                    delete (lc);
				(*((ShmptrArray*)from_vda))[from_index].SetNull();  // clear out pointer
                            }
                            break;
                        case EV_VECTOR_COMMENTS:
                            {
                                WSCommentContainer cc = *(WSCommentContainer*)&((*((WSCommentDataArray*)from_vda))[from_index]);
                                if (!cc.IsNull())
                                    cc.free();
				(*((ShmptrArray*)from_vda))[from_index].SetNull();  // clear out pointer
                            }
                            break;
                        case EV_VECTOR_MICROINST:
                        case EV_VECTOR_GWID:
                        case EV_VECTOR_PSEL_ID:
                        case EV_VECTOR_DIRECTION_ID:
                        case EV_VECTOR_DOMAIN_GWID:
                        case EV_VECTOR_DOMAIN_PSEL_ID:
                        case EV_VECTOR_DOMAIN_DIRECTION_ID:
                            from_int_vda[from_index] = -1;
                            break;
                        case EV_VECTOR_WIDNUM:
                            lwids_removed[idx++] = from_int_vda[from_index];
                            from_int_vda[from_index] = -1;
                            break;
                        }
                        from_index++;
                    }

                    vectors_remaining -= delete_count;
                }

                if (vectors_remaining > 0) {
                    from_index = 0;
                    from_locator_index++;
                    from_vector_block = vector_offsets[from_locator_index].dref();
                    while (from_vector_block->get_vo_size() == 0)
                    {
                        from_locator_index++;
                        from_vector_block = vector_offsets[from_locator_index].dref();
                    }
                    status = ReadVectorBlock(from_locator_index, from_vector_block);
                    if (status != 0) return status;
                    from_vda = from_vector_block->GetVectorDataArray((WSVectorComponent)component_index);
		    from_int_vda = ((VectorDataArray*)from_vda)->GetArray();
                }
            }  // while vectors_remaining > 0

            // now move the remaining vectors in this block into the space created by the deletes
            num_vectors_to_move = block_size - from_index;

            for (int num_vectors_moved = 0; num_vectors_moved < num_vectors_to_move; num_vectors_moved++) {
                switch (component_index) {
                case EV_VECTOR_LEVELS: // copy the from levels vector to the to vector
                    {
                        int num_ws_pins = WSPins.LargestDefined() + 1;
                        for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
                            int pin = WSPins[pin_index];

			    WSLevelsPinContainer *from_ld = (WSLevelsPinContainer*)&((*(WSLevelsPinDataArray*)from_vda)[pin]);
			    WSLevelsPinContainer *to_ld = (WSLevelsPinContainer*)&((*(WSLevelsPinDataArray*)to_vda)[pin]);

                            // get the vector data
                            to_ld->SetVectorData(to_index, from_ld->GetVectorData(from_index));
                            from_ld->SetVectorData(from_index, 0);   // clear new vector with 0's

                        }
                    }
                    break;
                case EV_VECTOR_LABELS:
                case EV_VECTOR_COMMENTS:
                    (*((ShmptrArray*)to_vda))[to_index] = (*((ShmptrArray*)from_vda))[from_index];
		    (*((ShmptrArray*)from_vda))[from_index].SetNull();  // clear out pointer
                    break;
                case EV_VECTOR_MICROINST:
                case EV_VECTOR_WIDNUM:
                case EV_VECTOR_GWID:
                case EV_VECTOR_PSEL_ID:
                case EV_VECTOR_DIRECTION_ID:
                case EV_VECTOR_DOMAIN_GWID:
                case EV_VECTOR_DOMAIN_PSEL_ID:
                case EV_VECTOR_DOMAIN_DIRECTION_ID:
                    {
                        to_int_vda[to_index] = from_int_vda[from_index];
                        from_int_vda[from_index] = -1;
                    }
                    break;
                }

                if (to_index == VectorsPerBlock -1) {
                    to_locator_index++;
                    to_vector_block = vector_offsets[to_locator_index].dref();

                    // create Data block in locator array if it does not already exist. This condition will
                    // occur when the more than one block is deleted and the blocks are not already paged
                    // into memory and the delete extends beyond one block.

                    int storage_size=0;
                    to_vda = to_vector_block->InitBlockData((WSVectorComponent)component_index, Num_pins, storage_size, DecompileAllVectors, DecompilePinData);
#if !defined(STAND_ALONE)
                    pattern_lv->IncWSDataSize(storage_size);  // update pattern with new size
                    if (WorkSpaceRemovable) {
                        status = UpdateRemovableWSMemoryData();  // update the memory management info for Removable patterns
                        tr_assert(status == 0);
                    }
#endif // !defined(STAND_ALONE)
                    if (component_index == EV_VECTOR_LEVELS) {
                        WSLevelsPinDataArray *level_vda = (WSLevelsPinDataArray*)to_vector_block->GetVectorDataArray((WSVectorComponent)component_index);
                        int num_ws_pins = WSPins.LargestDefined() + 1;
                        for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
                            int pin = WSPins[pin_index];
                            if ((*level_vda)[pin].IsNull())
                                (*level_vda)[pin] = WSLevelsPinContainer(VectorBlockSize,BASE_SHARED_SHMINFO);
                        }
                    }
		    to_int_vda = ((VectorDataArray*)to_vda)->GetArray();
                    to_index = 0;
                }
                else
                    to_index++;
                from_index++;
            }
        }
    }

    // now update the offset sizes and remove any blank blocks. When vectors are deleted, the space created by
    // the deleted vectors will be filled in with the vectors that occur after the block that was deleted. For
    // example, if each block contains 100 vectors and 180 vectors are deleted starting at vector 80, the vectors
    // that are remaining from 260 (80+180) to the end of that block (300) will be moved into the space vacated
    // at vector 80 to 100. Because there is not enough room to fit all the vectors in the original block, the
    // remaining 20 vectors will be moved to the next block (200-220). The block that was starting at 300 is now
    // empty and will be removed, the block address will also be updated. The following code updates the vector
    // offsets class to show the new block sizes after the delete operation has occured.

    int bsize = VectorsPerBlock;                                // size of the block where vectors were deleted (after the delete
    int remaining_vectors = 0;                                  // num vectors moved that extend beyond the delete block
    if (del_index + num_vectors_to_move < VectorsPerBlock) {
        bsize = del_index + num_vectors_to_move; // size of the block where vectors were deleted (after the delete
        remaining_vectors = 0;                   // all the moved vectors fit in the original block
    }
    else
        remaining_vectors = num_vectors_to_move - (VectorsPerBlock - del_index);        // # vectors that cannot fit

    int vectors_deleted = vector_block->get_vo_size() - bsize;   // change in block size after delete
    vector_block->set_vo_size(bsize); // update vector offset for orginal block
    if (bsize == 0) {  // all the vectors in the original block were deleted
        vector_block->set_vo_file_change(WSFileBlockRemoved);                   // remove the block from file
        SetAllComponentsDirty(vector_block);
        vector_block->set_vo_tester_change(WSTesterBlockRemoved);               // Update Tester
    }
    else {
        vector_block->set_vo_file_change(WSFileBlockDataAndAddressMod); // data and address changed
        SetAllComponentsDirty(vector_block);
        vector_block->set_vo_tester_change(WSTesterBlockReload);                        // reload block
    }

    // Update vector offset inforamation in remaining blocks, the next vector_offset element contains
    // remaining vectors, all elements after that one, unitl the last block that has deleted vectors in it
    // will contain 0 vectors. vectors_deleted is used to update the file offset member of vector offsets
    // which is used to determine the orignal addresses of the blocks in the file.

    int block_index = 0;
    for (block_index = locator_index +1; block_index < from_locator_index +1; block_index++) {
        VectorOffsetData* following_vector_block=NULL;
        following_vector_block = vector_offsets[block_index].dref();
        if (following_vector_block->get_vo_size() == 0) continue;
        following_vector_block->set_vo_file_offset(following_vector_block->get_vo_file_offset() +
                                                   vectors_deleted);    // modify file offset, to keep track of the original addresses in the file

        vectors_deleted += (following_vector_block->get_vo_size() - remaining_vectors);
        following_vector_block->set_vo_size(remaining_vectors); // update vector block sizes
        if (remaining_vectors > 0) {
            following_vector_block->set_vo_file_change(WSFileBlockDataAndAddressMod);
            SetAllComponentsDirty(following_vector_block);
            following_vector_block->set_vo_tester_change(WSTesterBlockReload);
        }
        else {
            following_vector_block->set_vo_file_change(WSFileBlockRemoved);
            SetAllComponentsDirty(following_vector_block);
            following_vector_block->set_vo_tester_change(WSTesterBlockRemoved);
        }
        remaining_vectors = 0;
    }

    // update the remainder of the blocks vector_offsets to signal that the addresses of the blocks
    // have changed. and update the file_offsets so the orignal address of the block can be calculated.

    Num_blocks = vector_offsets.LargestDefined() +1;
    for (int li = block_index; li < Num_blocks; li++) {
        VectorOffsetData* following_vector_block=NULL;
        following_vector_block = vector_offsets[li].dref();
        if (following_vector_block->get_vo_size() > 0) {
            following_vector_block->set_vo_file_change(WSFileBlockAddressMod);
            SetAllComponentsDirty(following_vector_block);
            following_vector_block->set_vo_tester_change(WSTesterBlockAddressChanged);
        }
        following_vector_block->set_vo_file_offset(following_vector_block->get_vo_file_offset() + vectors_deleted);
    }

#if !defined(STAND_ALONE)
    if (IsScanPattern()) {	
	vector_block->ChangeScanOffsets (del_index, -num_vectors, old_block_size);
    }
#endif // !defined(STAND_ALONE)

    UpdateVectorOffsets();      // update the locator offsets for the new vector(s)
    return 0;
}

/****************************************************************************/
/*  GetNumVectors : Returns the number of vectors that are in the workspace */
/****************************************************************************/

int WSVectorDataStorage::
GetNumVectorsI () const
{
    int num_vectors = 0;
    int num_elements = vector_offsets.LargestDefined();
    if (num_elements >= 0) {
        while (num_vectors <= 0 && num_elements >= 0) {
            const VectorOffsetData* vector_block = vector_offsets[num_elements].dref();
            num_vectors = vector_block->get_vo_offset() + vector_block->get_vo_size();
            if (num_vectors ==0)
                num_elements--;
        }
    }
    return num_vectors;
}

void WSVectorDataStorage::
DisableCache()
{
    int num_blocks = vector_offsets.LargestDefined() +1;
    for (int count = 0; count < num_blocks; count++) {
        VectorOffsetData* vector_block = vector_offsets[count].dref();
        if (vector_block)
            vector_block->DisableCache();
    }
}

// -------------------------------------------------------------------------
// Returns the number of blocks in the workspace that have not been modifed.
// This method should only be called in Random mode.
// -------------------------------------------------------------------------
int WSVectorDataStorage::
GetNumUnmodifiedBlocks()
{
    if (work_space_mode == EV_WS_SEQUENTIAL) return 0;

    int num_unmodified_blocks = 0;
    int num_blocks = vector_offsets.LargestDefined() +1;
    for (int count = 0; count < num_blocks; count++) {
        VectorOffsetData* vector_block = vector_offsets[count].dref();
        if (vector_block) {
            // make sure that at least on component of this block is paged in.
            ShmptrArray& vector_data = vector_block->GetVectorData();
            if (vector_data.LargestDefined() +1 > 0) {
                if (vector_block->get_vo_file_change() == WSFileBlockNoChange &&
                    vector_block->get_vo_tester_change() == WSTesterBlockNoChange)
                    num_unmodified_blocks++;
            }
        }
    }

    return num_unmodified_blocks;
}

// -------------------------------------------------------------------------
// Returns the maximum number of blocks in the workspace that have not been
// modified. Value is based on the size of block in removable workspace.
// This method should only be called in Random mode.
// -------------------------------------------------------------------------
int WSVectorDataStorage::
GetMaxUnmodifiedBlocks()
{
#if !defined (STAND_ALONE)
    if (work_space_mode != EV_WS_SEQUENTIAL) {
        PatternLV *lv = pattern_lv.dref();
        // only allow two blocks to be loaded at a time when the blocks are very large
        if (lv && (lv->GetWSDataSize() > MAX_REMOVABLE_WS_BUFFER_SIZE))
            return 2;
    }
#endif // !defined (STAND_ALONE)
    return EV_WS_MAX_UNMODIFIED_BLOCKS;
}

// -------------------------------------------------------------------------
// Removes the unmodified blocks in that are currently in the workspace.
// (frees up the memory used by these blocks). This method should only be
// called in Random mode.
// -------------------------------------------------------------------------
void WSVectorDataStorage::
RemoveUnmodifiedBlocks(int current_block)
{
    if (work_space_mode == EV_WS_SEQUENTIAL) return;

    int num_blocks = vector_offsets.LargestDefined() +1;
    PatternLV* patlv = pattern_lv.dref();
#if !defined (STAND_ALONE)
    boolean none_edited = TRUE;
#endif
    for (int count = 0; count < num_blocks; count++) {
        VectorOffsetData* vector_block = vector_offsets[count].dref();
        if (vector_block && count != current_block) {
            // make sure that at least on component of this block is paged in.
            ShmptrArray& vector_data = vector_block->GetVectorData();
            if (vector_data.LargestDefined() +1 > 0) {
                if (vector_block->get_vo_file_change() == WSFileBlockNoChange &&
                    vector_block->get_vo_tester_change() == WSTesterBlockNoChange) {
#if !defined (STAND_ALONE)
                    if (vector_block->BlockPagedIn(EV_VECTOR_LEVELS)) {
                        // remove approximately the correct workspace size when the
                        // block is removed.  Levels data is easily the largest component.
                        int num_pins = patlv->NumPins();
                        int num_vecs = (VectorBlockSize)/sizeof(int16);
                        int size_removed =  (num_pins * (num_vecs + 2))*sizeof(int16);
                        patlv->IncWSDataSize(-size_removed);
                    }
#endif // !defined (STAND_ALONE)
                    // remove the vector data (labels, comments, micro, wid, vector_data, etc
                    // for this block from memory.
                    vector_block->RemoveAllVectorComponents();
                }
#if !defined (STAND_ALONE)
                else
                    none_edited = FALSE;
#endif
            }
        }
    }
#if !defined (STAND_ALONE)
    if (none_edited) {
        // if all blocks are being removed (none edited), the WSDataSize is reset
        // to zero so that the size will not increase with additional usage.
        int size_removed = patlv->GetWSDataSize();
        patlv->IncWSDataSize(-size_removed);
    }
#endif // !defined (STAND_ALONE)
}


/****************************************************************************/
/*  ReadVectorBlock : temporary function to fill a vector block             */
/****************************************************************************/
int WSVectorDataStorage::
ReadVectorBlock (int block_index, VectorOffsetData* vector_block)
{
    //TR_DEBUG0(PATTERN_WS,BIT_1,0,"ENTER ReadVectorBlock ()");

    int status = 0;
    if (file_open_mode == EVf_NotOpened) return status; // cannot read from file

    // check to see if there are too many unmodified blocks if the work space is in random mode.
    // If there are to many, flush the unmodified blocks out of the workspace.
    if (work_space_mode == EV_WS_RANDOM && GetNumUnmodifiedBlocks() >= GetMaxUnmodifiedBlocks())
        RemoveUnmodifiedBlocks(block_index);

    VectorDataArray *vda = NULL;
    int *wid_vda = NULL;
    int *indirect_vda = NULL;
    WSLevelsPinDataArray *level_vda = NULL;
    WSLabelsDataArray *label_vda = NULL;
    WSCommentDataArray *comment_vda = NULL;
    PatternLV* patlv =  pattern_lv.dref();

    int vector_index = 0;
    int start_vector = 0;
    int block_size = 0;

    EVO_TIPattern* tipat = patlv->GetParentObj();
    int segmentid = pattern_lv->GetSegmentId();
    int segment_index = tipat->GetSegmentIndex(segmentid);
    bool empty_pat = (DataType == EV_WS_NORMAL_VEC && (pattern_lv->GetPatternSize() == 0));

    EVf_FlexVToc *vtoc = NULL;
    EVf_FlexFile* fileptr = NULL;

    if ((file_open_mode == EVf_Update || file_open_mode == EVf_ReadOnly) && empty_pat == false) {
        EVf_FlexToc* toc = NULL;
        const char* path = Path_name.dref();

        // open the flex file at the location sepecified by path, TRUE-> report errors opening the file
        // The flex file should normally be read from the location specified by the AIOPathEvc data member,
        // this data member is part of the TIPattern object and thus will affect the location for all
        // the load variations.  Opening the pattern from the AIOPathEvc is the default behavior of the
        // OpenFlexFile method.

        // The only time the Flex file should be opened from a directory other than
        // the one specified by AIOPathEvc is when we are opening the Normal Mode pattern, after the pattern
        // has been retranslated. When the retranslation occurs the pattern is put into overlay mode, this
        // cause the AIOPathEvc data member to be set to /tmp and then the ExecuteX2 pattern is created in
        // the /tmp/ExecuteX2 directory. If we try use OpenFlexFile to open the normal pattern it will try
        // and read it from /tmp, this will not work. The following code will make sure the file is read
        // from the original path for this case.

        fileptr = patlv->OpenFlexFile(file_open_mode, patlv->GetExtS(), toc, segment_index, TRUE);
        if (toc == NULL) {
#if !defined (STAND_ALONE)
            patlv->DisplayCorruptFileError();
#endif // !defined (STAND_ALONE)
            return -1;
        }

        int instance = 0;
        EVf_FlexToc* data_ratio_toc = patlv->GetDataRatioToc(segment_index, tipat, toc, instance /* , true, 1 */);

        EVf_FlexToc *lv_toc = data_ratio_toc->RetrieveSubToc(instance); // get pointer to load variation entry toc
        if (lv_toc == NULL) {
#if !defined (STAND_ALONE)
            patlv->DisplayCorruptFileError();
#endif // !defined (STAND_ALONE)
            return -1;
        }

        EVf_FlexToc *ws_toc = NULL;
        if (DataType == EV_WS_SCAN_VEC)
            ws_toc = lv_toc->RetrieveSubToc(EVP_SEC_SCAN_WS);
        else
            ws_toc = lv_toc->RetrieveSubToc(GetDataRatio());            // get pointer to PatternWS entry toc
        if (ws_toc == NULL) {
#if !defined (STAND_ALONE)
            patlv->DisplayCorruptFileError();
#endif // !defined (STAND_ALONE)
            return -1;
        }
        tr_assert(ws_toc != NULL);

        vtoc = ws_toc->RetrieveVToc();                          // get the vtoc for the block data
        if (vtoc == NULL) {
#if !defined (STAND_ALONE)
            patlv->DisplayCorruptFileError();
#endif // !defined (STAND_ALONE)
            return -1;
        }
    }

    for (int component_index = 0; component_index < (int)EV_END_VECTOR_COMPONENTS; component_index++) {
        int storage_size = 0;

        if (ComponentUsed((WSVectorComponent)component_index) &&
            !vector_block->BlockPagedIn((WSVectorComponent)component_index)) {
            // modify the dirty bits to reflect the change to the vector
            switch (component_index) {
            case EV_START_VECTOR_COMPONENTS:
                break;
            case EV_VECTOR_LEVELS:
                {
                    level_vda = (WSLevelsPinDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index,
                                                                                   Num_pins, storage_size, DecompileAllVectors, DecompilePinData);

                    start_vector = vector_block->get_vo_offset();
                    block_size = vector_block->get_vo_size();

                    // create the vertical array of int16s to store the levels data in
                    int num_ws_pins = WSPins.LargestDefined() + 1;
		    if (num_ws_pins == 0) break;

                    for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
                        int pin = WSPins[pin_index];
                        if ((*level_vda)[pin].IsNull()) {
                            (*level_vda)[pin] = WSLevelsPinContainer(VectorBlockSize,BASE_SHARED_SHMINFO);
#if defined(STAND_ALONE)
                            level_vda->SetDataSize(pin, VectorBlockSize);
#endif // defined(STAND_ALONE)
                            storage_size  += (VectorBlockSize);
                        }
                    }

                    if (file_open_mode == EVf_Create || empty_pat) break;

                    switch (component_index) {
                    case EV_START_VECTOR_COMPONENTS:
                        break;
                    case EV_VECTOR_LEVELS:
                        EVf_FlexToc* pin_toc = vtoc->RetrieveSubToc(start_vector + vector_block->get_vo_file_offset());
                        if (pin_toc == NULL) {
#if !defined (STAND_ALONE)
                            patlv->DisplayCorruptFileError();
#endif // !defined (STAND_ALONE)
                            return -1;
                        }

                        int num_signal_pins = WSPins.LargestDefined() + 1;
                        int* pin_list = WSPins.GetArray();

                        // Get the number of pins and number of vectors from the pin TOC
                        int num_pin_recs = pin_toc->GetValue1();
                        tr_assert(num_signal_pins == num_pin_recs);

                        EVf_FlexFile *flexfile = vtoc -> GetFlexFile ();

                        WSFileNTLevelsPinBlock *dnt_pin_block = NULL;
                        for (int pin_index = 0; pin_index < num_signal_pins; pin_index++) {
                            int ws_index = pin_list[pin_index];
                            tr_assert (ws_index < Num_pins);
                            tr_assert(!(*level_vda)[ws_index].IsNull());
                            WSLevelsPinContainer& pin_data = (WSLevelsPinContainer&)(*level_vda)[ws_index];

                            // if this is being read from a .epf file and we are not
                            // stand alone, we need to convert the local cellids in the
                            // file to pattern group cellids (the workspace contains pattern
                            // group cellids).
                            const IntArray* lcelltocell = NULL;

#if !defined (STAND_ALONE)
                            {
                                const Int2dArray* lcell_lookup = patlv->GetLtoGCellIds();
                                lcelltocell = &(*lcell_lookup)[ws_index];
                                // for multistate patterns and MixedSignal patterns the data in the workspace
                                // is the same as the data in the file (all MSAliasids or DMSD Cellids are relative
                                // to the pattern object).
                                lcelltocell = NULL;

                            }
#endif // !defined (STAND_ALONE)

                            // write scan blocks using ltxzip compression
                            EVf_WriteMode write_mode = EVf_ltxzipCompressed;

                            dnt_pin_block = new WSFileNTLevelsPinBlock(EVf_VecNTSignalData_ID, write_mode, pin_data, lcelltocell);
                            pin_toc->RetrieveSection(dnt_pin_block, pin_index);
			    int arraySize = dnt_pin_block->GetValue2();
			    if (arraySize > VectorBlockSize/2) {
			        storage_size += (arraySize - VectorBlockSize/2) *2;
			    }
                            delete dnt_pin_block;

                            // if decompiling the pattern and all vectors, enable the cache for the pin
                            if (DecompileAllVectors) {
                                // re-enable the cache for this pin. (the size of the WSLevelsPinContainer
                                // could have been changed by the read, an thus it will be pointing to
                                // different memory. Thus call enable cache on the WSLevelsPinDataArray
                                level_vda->EnableCache();
                            }
                        }
                    }
                }
#if !defined(STAND_ALONE)
                patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)
                break;

            case EV_VECTOR_MICROINST:
                {
                    vda = (VectorDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index, Num_pins, storage_size, DecompileAllVectors, NULL);
#if !defined(STAND_ALONE)
                    patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)

                    if (file_open_mode == EVf_Create || empty_pat) break;

                    start_vector = vector_block->get_vo_offset();
                    block_size = vector_block->get_vo_size();

                    WSFileMicroInstBlock *microinst_block = new WSFileMicroInstBlock(vda);
                    vtoc->RetrieveSection (microinst_block, start_vector + vector_block->get_vo_file_offset());
                    delete microinst_block;

                }
                break;

            case EV_VECTOR_GWID: {
                WSGwidDataArray *gwid_vda = (WSGwidDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index, Num_pins, storage_size, DecompileAllVectors, NULL);
#if !defined(STAND_ALONE)
                patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)
                start_vector = vector_block->get_vo_offset();
                block_size = vector_block->get_vo_size();
                if (file_open_mode == EVf_Create || empty_pat) {
                    if (block_size > 0)
                        vector_block->set_block_dirty(EV_VECTOR_GWID, EV_WS_FILE_AND_TESTER_DIRTY);
                    int *gwid_vda_array = gwid_vda->GetArray();
                    memset(gwid_vda_array, -1, block_size * sizeof(int));
                    break;
                }
                WSFileGwidBlock *gwid_block = new WSFileGwidBlock(this, gwid_vda);
                vtoc->RetrieveSection (gwid_block, start_vector + vector_block->get_vo_file_offset());
                delete gwid_block;
            }
            break;

            case EV_VECTOR_PSEL_ID: {
                vda = (VectorDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index, Num_pins, storage_size, DecompileAllVectors, NULL);
#if !defined(STAND_ALONE)
                patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)
                start_vector = vector_block->get_vo_offset();
                block_size = vector_block->get_vo_size();
                if (file_open_mode == EVf_Create || empty_pat) {
                    if ( block_size > 0 )
                        vector_block->set_block_dirty(EV_VECTOR_PSEL_ID, EV_WS_FILE_AND_TESTER_DIRTY);
                    wid_vda = vda->GetArray();
                    memset(wid_vda, -1, block_size * sizeof(int));
                    break;
                }

                WSFilePSelBlock *pselid_block = new WSFilePSelBlock(this, vda);
                vtoc->RetrieveSection(pselid_block, start_vector + vector_block->get_vo_file_offset());
                delete pselid_block;
            }
            break;

            case EV_VECTOR_LABELS:
                {
                    label_vda = (WSLabelsDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index,
                                                                                Num_pins, storage_size, DecompileAllVectors, NULL);
#if !defined(STAND_ALONE)
                    patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)

                    if (file_open_mode == EVf_Create || empty_pat) break;

                    start_vector = vector_block->get_vo_offset();
                    block_size = vector_block->get_vo_size();

                    WSFileLabelsBlock *labels_block = new WSFileLabelsBlock(label_vda);
                    vtoc->RetrieveSection (labels_block, start_vector + vector_block->get_vo_file_offset());
                    int label_size = labels_block->GetNumLabelsInBlock() * sizeof(int);
#if !defined(STAND_ALONE)
                    patlv->IncWSDataSize(label_size);
#endif // !defined(STAND_ALONE)
                    delete labels_block;
                }
                break;
            case EV_VECTOR_COMMENTS:
                {
                    comment_vda = (WSCommentDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index,
                                                                                   Num_pins, storage_size, DecompileAllVectors, NULL);
#if !defined(STAND_ALONE)
                    patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)
                    if (file_open_mode == EVf_Create || empty_pat) break;

                    start_vector = vector_block->get_vo_offset();
                    block_size = vector_block->get_vo_size();

                    WSFileCommentBlock *comment_block = new WSFileCommentBlock(comment_vda);
                    vtoc->RetrieveSection (comment_block, start_vector + vector_block->get_vo_file_offset());
                    int comment_size = comment_block->GetTotalCommentSize();
#if !defined(STAND_ALONE)
                    patlv->IncWSDataSize(comment_size);   // update patternLV with new WS size info
#endif // !defined(STAND_ALONE)
                    delete comment_block;
                }
                break;
            case EV_VECTOR_WIDNUM:
                {
                    vda = (VectorDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index, Num_pins, storage_size, DecompileAllVectors, NULL);
#if !defined(STAND_ALONE)
                    patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)
                    start_vector = vector_block->get_vo_offset();
                    block_size = vector_block->get_vo_size();
                    if (file_open_mode == EVf_Create || empty_pat) {
                        wid_vda = vda->GetArray();
                        if (block_size > 0)
                            vector_block->set_block_dirty(EV_VECTOR_WIDNUM, EV_WS_FILE_AND_TESTER_DIRTY);
                        for (int array_index = 0; array_index < block_size; array_index++) {
                            wid_vda[array_index] = -1;
                        }
                        break;
                    }

                    const IntArray* lvectorid_to_gvectorid = NULL;
#if !defined (STAND_ALONE)
                    // Get the normal mode vectorid information
                    lvectorid_to_gvectorid = patlv->GetLtoGVectorIds();
#endif // !defined (STAND_ALONE)
                    WSFileWidNumBlock *wid_block = new WSFileWidNumBlock(vda, lvectorid_to_gvectorid);
                    vtoc->RetrieveSection (wid_block, start_vector + vector_block->get_vo_file_offset());
                    delete wid_block;
                }
                break;


            case EV_INSTRUMENT_DATA: {
                WSBlockInstrumentDataArray *instrument_vda = (WSBlockInstrumentDataArray*)(vector_block->InitBlockData((WSVectorComponent)component_index, Num_pins, storage_size, DecompileAllVectors, NULL));
                start_vector = vector_block->get_vo_offset();
#if !defined(STAND_ALONE)
                patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)
                if (file_open_mode == EVf_Create || empty_pat) break;
                // check to see if the TOC for this address already exists (updating and existing section)
                int file_address = start_vector + vector_block->get_vo_file_offset();
                EVf_FlexToc* block_blob_toc = vtoc->RetrieveSubToc(file_address);
                if (block_blob_toc == NULL) {
                    // TOC does not exist yet, give error
#if !defined (STAND_ALONE)
                    patlv->DisplayCorruptFileError();
#endif // !defined (STAND_ALONE)
                    return -1;
                }
                WSFileBlockInstrumentData* block_instrument_data = new WSFileBlockInstrumentData(EVf_IdBlockInstrData_ID, instrument_vda);
                vtoc->RetrieveSection(block_instrument_data, start_vector + vector_block->get_vo_file_offset());
#if !defined(STAND_ALONE)
                patlv->IncWSDataSize(block_instrument_data->GetTotalBlockSize());  // update pattern with new size
#endif // !defined(STAND_ALONE)
                delete block_instrument_data;
                int num_data_blobs = instrument_vda->GetNumSizeElements();
                for (int block_blob_index = 0; block_blob_index < num_data_blobs; ++block_blob_index) {
                    if (instrument_vda->GetDataSize(block_blob_index) > 0) {
                        EVf_WriteMode blob_write_mode = (EVf_WriteMode)(instrument_vda->GetDataMode(block_blob_index));
                        WSFileBlockInstrumentDataBlob *block_instrument_data_blob = new WSFileBlockInstrumentDataBlob(EVf_IdBlockInstrDataBlob_ID, blob_write_mode, instrument_vda, block_blob_index);
                        block_blob_toc->RetrieveSection(block_instrument_data_blob, block_blob_index);  // Read block_blob_index'th block translation data blob.
                        delete block_instrument_data_blob;
                        block_instrument_data_blob = NULL;
#if !defined(STAND_ALONE)
                        patlv->IncWSDataSize(instrument_vda->GetDataSize(block_blob_index));  // update pattern with new size
#endif // !defined(STAND_ALONE)
                    }
                }
            }
            break;

            case EV_VECTOR_DIRECTION_ID: {
                WSDirNumDataArray *direction_vda = (WSDirNumDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index, Num_pins, storage_size, DecompileAllVectors, NULL);
#if !defined(STAND_ALONE)
                patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)
                start_vector = vector_block->get_vo_offset();
                block_size = vector_block->get_vo_size();
                if (file_open_mode == EVf_Create || empty_pat) {
                    if (block_size > 0)
                        vector_block->set_block_dirty(EV_VECTOR_DIRECTION_ID, EV_WS_FILE_AND_TESTER_DIRTY);
                    int *dir_vda = direction_vda->GetArray();
                    memset(dir_vda, 0, block_size * sizeof(int));
                    break;
                }
                WSFileDirBlock *dir_block = new WSFileDirBlock(this, direction_vda);
                vtoc->RetrieveSection (dir_block, start_vector + vector_block->get_vo_file_offset());
                delete dir_block;
            }
            break;

            case EV_VECTOR_DOMAIN_GWID: {
                WSDomainGwidDataArray* domain_gwid_vda = (WSDomainGwidDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index, Num_pins, storage_size, DecompileAllVectors, NULL);
#if !defined(STAND_ALONE)
                patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)

                start_vector = vector_block->get_vo_offset();
                block_size = vector_block->get_vo_size();
                if (file_open_mode == EVf_Create || empty_pat) {
                    if (block_size > 0) {
                        vector_block->set_block_dirty(EV_VECTOR_DOMAIN_GWID, EV_WS_FILE_AND_TESTER_DIRTY);
                    }
                    int* domain_gwid_array = domain_gwid_vda->GetArray();
                    memset(domain_gwid_array, -1, block_size * sizeof(int));
                    break;
                }
                WSFileDomainGwidBlock *domain_gwid_block = new WSFileDomainGwidBlock(this, domain_gwid_vda);
                vtoc->RetrieveSection (domain_gwid_block, start_vector + vector_block->get_vo_file_offset());
                delete domain_gwid_block;
            }
            break;

            case EV_VECTOR_DOMAIN_PSEL_ID: {
                WSDomainPSelIdDataArray* domain_pselid_vda = (WSDomainPSelIdDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index, Num_pins, storage_size, DecompileAllVectors, NULL);
#if !defined(STAND_ALONE)
                patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)

                start_vector = vector_block->get_vo_offset();
                block_size = vector_block->get_vo_size();
                if (file_open_mode == EVf_Create || empty_pat) {
                    if (block_size > 0) {
                        vector_block->set_block_dirty(EV_VECTOR_DOMAIN_PSEL_ID, EV_WS_FILE_AND_TESTER_DIRTY);
                    }
                    int* domain_pselid_array = domain_pselid_vda->GetArray();
                    memset(domain_pselid_array, 0, block_size * sizeof(int));
                    break;
                }
                WSFileDomainPSelIdBlock *domain_pselid_block = new WSFileDomainPSelIdBlock(this, domain_pselid_vda);
                vtoc->RetrieveSection (domain_pselid_block, start_vector + vector_block->get_vo_file_offset());
                delete domain_pselid_block;
            }
            break;

            case EV_VECTOR_DOMAIN_DIRECTION_ID: {
                WSDomainDirIdDataArray* domain_dirid_vda = (WSDomainDirIdDataArray*)vector_block->InitBlockData((WSVectorComponent)component_index, Num_pins, storage_size, DecompileAllVectors, NULL);
#if !defined(STAND_ALONE)
                patlv->IncWSDataSize(storage_size);  // update pattern with new size
#endif // !defined(STAND_ALONE)

                start_vector = vector_block->get_vo_offset();
                block_size = vector_block->get_vo_size();
                if (file_open_mode == EVf_Create || empty_pat) {
                    if (block_size > 0) {
                        vector_block->set_block_dirty(EV_VECTOR_DOMAIN_DIRECTION_ID, EV_WS_FILE_AND_TESTER_DIRTY);
                    }
                    int* domain_dirid_array = domain_dirid_vda->GetArray();
                    memset(domain_dirid_array, 0, block_size * sizeof(int));
                    break;
                }
                WSFileDomainDirIdBlock *domain_dirid_block = new WSFileDomainDirIdBlock(this, domain_dirid_vda);
                vtoc->RetrieveSection (domain_dirid_block, start_vector + vector_block->get_vo_file_offset());
                delete domain_dirid_block;
            }
            break;

            case EV_END_VECTOR_COMPONENTS:
                break;
            }

        }
    }

    if (fileptr != NULL && tipat->FlexFileShared() == FALSE) {
        fileptr->CloseFile();
        delete fileptr;
    }
    TR_DEBUG0(PATTERN_WS,BIT_1,0,"EXIT ReadVectorBlock ()");

#if !defined(STAND_ALONE)
    if (WorkSpaceRemovable) {
        int ok = UpdateRemovableWSMemoryData();  // update the memory management info for Removable patterns
        if (status == 0) status = ok;
        tr_assert(ok == 0);
    }
#endif // !defined(STAND_ALONE)
    return status;
}
/****************************************************************************/
/*                                                                          */
/****************************************************************************/
int WSVectorDataStorage::
WriteBlockData (EVf_FlexVToc *vtoc,
                WSVectorComponent data_type,
                int block_index,
                VectorDataArray *vda,
		ShmptrArray* svda,
                int block_size,
                int file_address,
                const TSLabelData* label_table)
{
    PatternLV* patlv =  pattern_lv.dref();

    switch (data_type) {
    case EV_VECTOR_LEVELS: {
        WSLevelsPinDataArray* lvda = (WSLevelsPinDataArray*)svda;

        // check to see if the TOC for this address already exists (updating and
        // existing section)
        EVf_FlexToc* pin_toc = vtoc->RetrieveSubToc(file_address);
        if (pin_toc == NULL) {
            // TOC does not exist yet, create it
            pin_toc = vtoc->CreateSubToc(file_address);
            tr_assert(pin_toc != NULL);
        }

        int num_signal_pins = WSPins.LargestDefined() + 1;
        int* pin_list = WSPins.GetArray();

        // save the number of pins and block size
        pin_toc->SetValue1(num_signal_pins);
        pin_toc->SetValue2(block_size);

        EVf_FlexFile *flexfile = vtoc -> GetFlexFile ();
        WSFileNTLevelsPinBlock *dnt_pin_block = NULL;

        int num_elements = block_size;

        if (DataType == EV_WS_SCAN_VEC) {
            VectorOffsetData* vector_block = vector_offsets[block_index].dref();
            int num_scan_block_entries = vector_block->GetNumScanBlockEntries();
            if (num_scan_block_entries == 0) return 0;
            WSScanBlockEntry& scan_block_entry = vector_block->GetScanBlockEntry(num_scan_block_entries-1);
            int num_scan_elements = scan_block_entry.ScanBlockOffset + scan_block_entry.NumScanElements;
            vector_block->set_vo_size(num_scan_elements);
            num_elements = (num_scan_elements-1)/4 +1;
        }


        // write a seperate block for each pin.
        for (int pin_index = 0; pin_index < num_signal_pins; pin_index++) {
            int ws_index = pin_list[pin_index];
            tr_assert (ws_index < Num_pins);
            tr_assert(!(*lvda)[ws_index].IsNull());

            // if this is being written to the .epf file and we are not
            // stand alone, we need to convert the cellids to local cell ids
            const IntArray* lcelltocell = NULL;

            EVf_WriteMode write_mode = EVf_ltxzipCompressed;
            WSLevelsPinContainer& pin_data = (WSLevelsPinContainer&)(*lvda)[ws_index];
            dnt_pin_block = new WSFileNTLevelsPinBlock(EVf_VecNTSignalData_ID, write_mode, num_elements, pin_data, lcelltocell);
            pin_toc->SubmitSection(dnt_pin_block, pin_index);
            delete dnt_pin_block;
        }
    }
    break;

    case EV_VECTOR_MICROINST: {
        VectorOffsetData* vector_block = vector_offsets[block_index].dref();
        WSFileMicroInstBlock *microinst_block = new WSFileMicroInstBlock(block_size, vda);
        vtoc->SubmitSection(microinst_block, file_address);
        delete microinst_block;
    }
    break;

    case EV_VECTOR_GWID: {
        WSFileGwidBlock *gwid_block = new WSFileGwidBlock(this, block_size, vda);
        vtoc->SubmitSection(gwid_block, file_address);
        delete gwid_block;
    }
    break;

    case EV_VECTOR_PSEL_ID: {
        WSFilePSelBlock *psel_block = new WSFilePSelBlock(this, block_size, vda);
        vtoc->SubmitSection(psel_block, file_address);
        delete psel_block;
    }
    break;

    case EV_VECTOR_LABELS: {
        WSFileLabelsBlock *labels_block = new WSFileLabelsBlock(block_size, (WSLabelsDataArray*)svda, label_table);
        vtoc->SubmitSection(labels_block, file_address);
        delete labels_block;
    }
    break;

    case EV_VECTOR_COMMENTS: {
        WSFileCommentBlock *comment_block = new WSFileCommentBlock(block_size, (WSCommentDataArray*)svda);
        vtoc->SubmitSection(comment_block, file_address);
        delete comment_block;
    }
    break;

    case EV_VECTOR_WIDNUM: {
        WSFileWidNumBlock *widnum_block = new WSFileWidNumBlock(block_size, vda);
        vtoc->SubmitSection(widnum_block, file_address);
        delete widnum_block;
    }
    break;

    case EV_VECTOR_DIRECTION_ID: {
        WSFileDirBlock *dir_block = new WSFileDirBlock(this, block_size, vda);
        vtoc->SubmitSection(dir_block, file_address);
        delete dir_block;
    }
    break;

    case EV_VECTOR_DOMAIN_GWID: {
        WSFileDomainGwidBlock *domain_gwid_block = new WSFileDomainGwidBlock(this, block_size, vda);
        vtoc->SubmitSection(domain_gwid_block, file_address);
        delete domain_gwid_block;
    }
    break;

    case EV_VECTOR_DOMAIN_PSEL_ID: {
        WSFileDomainPSelIdBlock *domain_pselid_block = new WSFileDomainPSelIdBlock(this, block_size, vda);
        vtoc->SubmitSection(domain_pselid_block, file_address);
        delete domain_pselid_block;
    }
    break;

    case EV_VECTOR_DOMAIN_DIRECTION_ID: {
        WSFileDomainDirIdBlock *domain_dirid_block = new WSFileDomainDirIdBlock(this, block_size, vda);
        vtoc->SubmitSection(domain_dirid_block, file_address);
        delete domain_dirid_block;
    }
    break;


    case EV_INSTRUMENT_DATA: {
        // check to see if the TOC for this address already exists (updating and existing section)
        EVf_FlexToc* block_blob_toc = vtoc->RetrieveSubToc(file_address);
        if (block_blob_toc == NULL) {
            // TOC does not exist yet, create it
            block_blob_toc = vtoc->CreateSubToc(file_address);
            tr_assert(block_blob_toc != NULL);
        }
        WSBlockInstrumentDataArray* instrument_vda = (WSBlockInstrumentDataArray*)svda;
        WSFileBlockInstrumentData* block_instrument_data = new WSFileBlockInstrumentData(EVf_IdBlockInstrData_ID, instrument_vda);
        vtoc->SubmitSection(block_instrument_data, file_address);
        delete block_instrument_data;
        int num_data_blobs = instrument_vda->LargestDefined() + 1;
        for (int block_blob_index = 0; block_blob_index < num_data_blobs; ++block_blob_index) {
            if (instrument_vda->GetDataSize(block_blob_index) > 0) {
                EVf_WriteMode blob_write_mode = (EVf_WriteMode)(instrument_vda->GetDataMode(block_blob_index));
                WSFileBlockInstrumentDataBlob *block_instrument_data_blob = new WSFileBlockInstrumentDataBlob(EVf_IdBlockInstrDataBlob_ID, blob_write_mode, instrument_vda, block_blob_index);
                block_blob_toc->SubmitSection(block_instrument_data_blob, block_blob_index);    // write block_blob_index'th block translation data blob.
                delete block_instrument_data_blob;
                block_instrument_data_blob = NULL;
            }
        }
    }
    break;

    case EV_START_VECTOR_COMPONENTS:
    case EV_END_VECTOR_COMPONENTS:
        break;
    }
    return 0;
}


/****************************************************************************/
/*  FileUpdateRequired  - returns true is the work space is dirty (file     */
/*                        needs to be updated.                              */
/****************************************************************************/
int WSVectorDataStorage::
FileUpdateRequired()
{
    int update_file = FALSE;
    int num_blocks = vector_offsets.LargestDefined() +1;
    for (int index = 0; index < num_blocks && !update_file; index++) {
        VectorOffsetData* vector_block = vector_offsets[index].dref();
        if (vector_block->get_vo_file_change() != WSFileBlockNoChange)
            update_file = TRUE;
    }
    return update_file;
}

/****************************************************************************/
/*  UpdateFile : updates the file with the changes from the                 */
/*               Workspace. Dirty bits are also updated.                    */
/****************************************************************************/
int WSVectorDataStorage::
UpdateFile(EVf_FlexToc *ws_toc, const TSLabelData* label_table, int update_setup_data)
{
    int num_blocks = vector_offsets.LargestDefined() +1;

    EVf_FlexVToc *vtoc = NULL;
    WSFileVdsSetupData *vds_setup_data = NULL;
    int ret = FALSE;
    int status = 0;
    // update the global data if needed.

    switch (file_open_mode) {
    case EVf_Create:
        FileDirtyBits = FileDirtyBits | WS_SetupDataDirty;
        vtoc = ws_toc->CreateVToc();                    // create a vtoc for the work space block data
        tr_assert(vtoc);
        break;
    case EVf_Update:
        vtoc = ws_toc->RetrieveVToc();                          // get the vtoc for the block data
        tr_assert(vtoc);
        break;
    case EVf_NotOpened:
    case EVf_ReadOnly:
        ret = TRUE;
        break;
    }

    // Save the binary revision as part of main TOC.
    ws_toc->SetValue1(BinaryRevision);

    if (ret) return status;

#if !defined(STAND_ALONE)
    if (TR_DEBUG(PATTERN_WS,BIT_22,0)) {
        printf ("************ Updating the Flex File *********** \n");
        printf ("\n");
    }
#endif // !defined(STAND_ALONE)

    int ci = 0;
    VectorDataArray *vda = NULL;

    for (int index = 0; index < num_blocks; index++) {
        VectorOffsetData* vector_block = vector_offsets[index].dref();
        int update_block_addresses = FALSE;
        int ws_address = vector_block->get_vo_offset();
        int file_address = vector_block->get_vo_offset() + vector_block->get_vo_file_offset();
        int block_size = vector_block->get_vo_size();

        switch (vector_block->get_vo_file_change()) {
        case WSFileBlockNoChange:
#if !defined(STAND_ALONE)
            if (TR_DEBUG(PATTERN_WS,BIT_22,0))
                printf ("No changes made to block %d \n", index);
#endif // !defined(STAND_ALONE)
            break;
        case WSFileBlockRemoved: {
#if !defined(STAND_ALONE)
            if (TR_DEBUG(PATTERN_WS,BIT_22,0)) {
                printf ("Removing block %d from the flex file \n", index);
                printf ("       Original Address in file = %d\n", file_address);
            }
#endif // !defined(STAND_ALONE)
            int num_entries = vtoc->GetNumTypes();
            for (int count = 0; count < num_entries; count++)
                vtoc->SetSectionToEmpty(count, file_address);   // remove this block from the file

        }
            break;
        case WSFileBlockDataAndAddressMod:              // data and addresses have been changed, size is the same
        case WSFileBlockDataMod:                                // only data was modified, size and addresses the same
        case WSFileBlockInserted: {
            WSBlockFileChangeType change_type = vector_block->get_vo_file_change();
            int address = 0;
            if (change_type == WSFileBlockInserted) {
                address = ws_address;
                vtoc->InsertAddress(ws_address);
            }
            else
                address = file_address;

#if !defined(STAND_ALONE)
            if (TR_DEBUG(PATTERN_WS,BIT_22,0)) {
                if (change_type == WSFileBlockInserted) {
                    printf ("Submitting block %d, to flex file (new block) \n", index);
                    printf ("   Block offset = %d \n", ws_address);
                    printf ("   Block size = %d \n", block_size);
                }
                else {
                    printf ("Replacing block %d in the file \n", index);
                    printf ("   Block offset = %d \n", ws_address);
                    printf ("   Block size = %d \n", block_size);
                    printf ("   Original block address = %d \n", file_address);
                }
            }
#endif // !defined(STAND_ALONE)

            for (ci = 0; ci < EV_END_VECTOR_COMPONENTS; ci++) {  // find which components of the vector are dirty
                if (!ComponentUsed((WSVectorComponent)ci)) continue;
                if (!BlockPagedIn((WSVectorComponent)ci,index)) continue;

                if (vector_block->block_file_dirty((WSVectorComponent)ci)) {
#if !defined(STAND_ALONE)
                    if (TR_DEBUG(PATTERN_WS,BIT_22,0)) {
                        if (change_type == WSFileBlockInserted)
                            printf ("   Component %d is being added in the Flex file \n", ci);
                        else
                            printf ("   Component %d is being replaced in the Flex file \n", ci);
                    }
#endif // !defined(STAND_ALONE)

                    vda = (VectorDataArray*)vector_block->GetVectorDataArray((WSVectorComponent)ci);
		    ShmptrArray* svda = (ShmptrArray* )vector_block->GetVectorData()[ci].dref(); 
                    WriteBlockData(vtoc, (WSVectorComponent)ci, index, vda, svda, block_size, address, label_table);  // write block data to the file

#if !defined(STAND_ALONE)
                    if (TR_DEBUG(PATTERN_WS,BIT_22, 1)) {
                        switch (ci) {
                        case EV_VECTOR_LEVELS: {
                            for (int vi = 0; vi < vector_offsets[index]->get_vo_size(); vi++) {
                                int offset = vector_block->get_vo_offset();
                                VectorLevelsData *vld = new VectorLevelsData(Num_pins);
                                if (GetLevelsData(vi + offset, *vld) == 0)
                                    fprintf (stderr, "[%d] %s \n", vi+offset, EV_NS(vld->GetObjectDumpText()));
                                delete vld;
                            }
                        }
                            break;
                        case EV_VECTOR_COMMENTS:
                            ((WSCommentDataArray*)vda)->DebugDump(index, stderr, 3);
                            break;
                        case EV_VECTOR_LABELS:
                            ((WSLabelsDataArray*)vda)->DebugDump(index, stderr, 3);
                            break;
                        case EV_VECTOR_WIDNUM:
                            ((WSWidNumDataArray*)vda)->DebugDump(index, stderr, 3);
                            break;
                        case EV_VECTOR_MICROINST:
                            ((WSMicroInstDataArray*)vda)->DebugDump(index, stderr, 3);
                            break;
                        case EV_VECTOR_GWID:
                            ((WSGwidDataArray*)vda)->DebugDump(index, stderr, 3);
                            break;
                        case EV_VECTOR_PSEL_ID:
                            ((WSPatSelDataArray*)vda)->DebugDump(index, stderr, 3);
                            break;
                        case EV_VECTOR_DIRECTION_ID:
                            ((WSDirNumDataArray*)vda)->DebugDump(index, stderr, 3);
                            break;
                        case EV_VECTOR_DOMAIN_GWID:
                            ((WSDomainGwidDataArray*)vda)->DebugDump(index, stderr, 3);
                            break;
                        case EV_VECTOR_DOMAIN_PSEL_ID:
                            ((WSDomainPSelIdDataArray*)vda)->DebugDump(index, stderr, 3);
                            break;
                        case EV_VECTOR_DOMAIN_DIRECTION_ID:
                            ((WSDomainDirIdDataArray*)vda)->DebugDump(index, stderr, 3);
                            break;
                        }
                    }  // TR_DEBUG
#endif // !defined(STAND_ALONE)
                }
            }  // end for component type
            if (vector_block->get_vo_file_change() == WSFileBlockDataAndAddressMod)
                update_block_addresses = TRUE;
        }
            break;
        case WSFileBlockAddressMod:
#if !defined(STAND_ALONE)
            if (TR_DEBUG(PATTERN_WS,BIT_22, 1)) {
                printf ("Updating block addresses for block %d \n", index);
                printf ("       Original block address = %d \n", file_address);
                printf ("       New Address  = %d \n", ws_address);
            }
#endif // !defined(STAND_ALONE)
            update_block_addresses = TRUE;
            break;
        } // end switch

        for (ci = 0; ci < EV_END_VECTOR_COMPONENTS; ci++) {  // clear locator array dirty bits
            if (!ComponentUsed((WSVectorComponent)ci)) continue;
            if (!BlockPagedIn((WSVectorComponent)ci,index)) continue;
            vector_block->reset_block_file_dirty((WSVectorComponent)ci);
        }

        vector_block->set_vo_file_offset(0);                                            // reset file offset
        if (update_block_addresses) {
#if !defined(STAND_ALONE)
            if (TR_DEBUG(PATTERN_WS,BIT_22, 1))
                printf ("Updating Block address in the Flex file \n");
#endif // !defined(STAND_ALONE)
            vtoc->ResetSectionAddress(file_address, ws_address);                        // modify the address of this block
        }
    }

    // update the global data if needed.
    switch (file_open_mode) {
    case EVf_Create:
        FileDirtyBits = FileDirtyBits | WS_SetupDataDirty;
        // in sequential mode, this data will be written out when the
        // session is closed, by the EVf_Update case below.
        if (!update_setup_data) break;
        // NOTE: Intentionally falling to the Update case construct, since it does the same as what Create needs.
        // break;
    case EVf_Update:
        if ((FileDirtyBits & WS_SetupDataDirty) && update_setup_data) {
            if (DataType == EV_WS_INSTRUMENT_DATA) {
                // This workspace is being used for translated pattern data only save the user data.
                WSFileGlobalInstumentData *global_instrument_data = new WSFileGlobalInstumentData(EVf_IdGlobalInstrData_ID, &GlobalInstrumentDataArraySize, &GlobalInstrumentDataArrayMode);
                ws_toc->SubmitSection(global_instrument_data);  // write global instrument data to the file
                delete global_instrument_data;
                global_instrument_data = NULL;
                int num_global_instrument_data_blobs = GlobalInstrumentDataArraySize.LargestDefined() + 1;
                for (int global_blob_index = 0; global_blob_index < num_global_instrument_data_blobs; ++global_blob_index) {
                    if (GlobalInstrumentDataArraySize[global_blob_index] > 0) {
                        EVf_WriteMode blob_write_mode = (EVf_WriteMode)(GlobalInstrumentDataArrayMode[global_blob_index]);
                        WSFileGlobalInstumentDataBlob *global_instrument_data_blob = new WSFileGlobalInstumentDataBlob(EVf_IdGlobalInstrDataBlob_ID, blob_write_mode, &GlobalInstrumentDataArray[global_blob_index], GlobalInstrumentDataArraySize[global_blob_index]);
                        ws_toc->SubmitSection(global_instrument_data_blob, global_blob_index);  // write global_blob_index'th global translation data blob.
                        delete global_instrument_data_blob;
                        global_instrument_data_blob = NULL;
                    }
                }
            }

            vds_setup_data = new WSFileVdsSetupData(num_blocks, &vector_offsets, Version);
            ws_toc->SubmitSection(vds_setup_data);      // write setup data for vds to file
            delete vds_setup_data;
            FileDirtyBits = FileDirtyBits & (!WS_SetupDataDirty);

            if (IsScanPattern() && DataRatio == 1) {
                WSFileScanBlockData* scan_block_data = new WSFileScanBlockData(num_blocks, &vector_offsets, DataType == EV_WS_NORMAL_VEC);
                ws_toc->SubmitSection(scan_block_data); // write scan block sizes for vds to file
                delete scan_block_data;
            }
        }
        break;
    case EVf_NotOpened:
    case EVf_ReadOnly:
        ret = TRUE;
        break;
    }

    // clear remaining dirty bits for the tester

    int li = 0;
    while  (li < vector_offsets.LargestDefined() + 1) {
        if (vector_offsets[li]->get_vo_file_change() == WSFileBlockRemoved) {
            delete vector_offsets[li].dref();   // remove this vector offset from the list
            vector_offsets.Zap(li);                     // clear the array location
            vector_offsets.Squeeze(li);                 // delete element from the array
        }
        else {
            vector_offsets[li]->set_vo_file_change(WSFileBlockNoChange);        // reset file change
            li++;
        }
    }

#if !defined(STAND_ALONE)
    if (TR_DEBUG(PATTERN_WS,BIT_22, 1)) {
        printf ("************ Flex File Updated *********** \n");
        printf ("\n");
    }
#endif // !defined(STAND_ALONE)

    if (file_open_mode == EVf_Create)
        file_open_mode = EVf_Update;    // file has been created, now switch to update mode for subsiquent changes

    return 0;
}

//-------------------------------------------------------------------------------------------------------
//  GetTransitionLocation
//
//  Searchs the pin, in the specified block for the fist transition of from_gcell->to_gcell.
//  The cellid (I/O) parameter will contain the last cellid from the previous block, if there
//  is one (or -1 if this is the first block), this is used to for transitions between blocks.
//  After the method is complete the cellid will be set to the last cellid in the block (if the
//  transition was not found).  The return value will be -1, if the transition was not found
//  and the location of the transition if it was found.
//-------------------------------------------------------------------------------------------------------
int WSVectorDataStorage::
GetTransitionLocation (int block, int pin, int from_cell, int to_cell, int16& cellid)
{
    int transition_location = -1;
    cellid = -1;

    WSLevelsPinDataArray* vda = NULL;
    VectorOffsetData* vector_block = NULL;

    // get the vector_block for the specified block
    vector_block = vector_offsets[block].dref();
    if (vector_block == NULL) return -1;

    int block_start_loc = vector_block->get_vo_offset();
    int num_vectors_in_block = vector_block->get_vo_size();

    if (!BlockPagedIn(EV_VECTOR_LEVELS, block)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_LEVELS);
        if (ReadVectorBlock(block, vector_block) != 0) return -1;
    }

    // Get the VectorDataArray which is an array of pointers (per pin) that point
    // to the vector data.
    vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);
    int16* pin_data =  vda->GetPinDataDref(pin);
    if (pin_data == NULL)
        return transition_location;

    // check for the transition occuring between blocks.
    if (cellid != -1 && cellid == from_cell && pin_data[0] == to_cell) {
        transition_location = block_start_loc -1;
        return transition_location;
    }

    // now search for the specified transition.
    int transition_found = FALSE;

    // search through the vector data for the specified transtion
    for (int vec_index = 0; vec_index < num_vectors_in_block -1 && transition_found == FALSE; vec_index++) {
        if (pin_data[vec_index] == from_cell && pin_data[vec_index +1] == to_cell) {
            transition_found = TRUE;
            transition_location = block_start_loc + vec_index;
        }
    }

    // if the transition was not found return the last cell in the block
    if (transition_found == FALSE)
        cellid = pin_data[num_vectors_in_block -1];

    return transition_location;
}

//*****************************************************************************
// Return the GWID for specified vector
//*****************************************************************************
int WSVectorDataStorage::GetGWID(int vector_number, std::vector<int>& gwids) const
{
    if (vector_number < 0) return -1;
    vector_number = vector_number * DataRatio;

    if (work_space_mode != EV_WS_SEQUENTIAL) {        // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler(ERR_ADVISORY, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                             "Unable to get Global Waveform ID number",
                             "Attempting to read a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        ((WSVectorDataStorage*)this)->AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = (DecompileCacheEnabled) ? CurrentVectorBlock : vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_GWID, locator_index)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_GWID);
        if (non_const_this->ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSGwidDataArray* vda = (WSGwidDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_GWID);
    if (vda == NULL) return -1;

    // get the id number
    int array_index = vector_number - vector_block->get_vo_offset();
    gwids.resize(DataRatio);
    for (int drPhase = 0; drPhase < DataRatio; ++drPhase) {
        gwids[drPhase] = (*vda)[array_index + drPhase];  // get the pattern select id number
    }
    return 0;
} // WSVectorDataStorage::GetGWID()

//*****************************************************************************
// Get an array of GWIDs for specified vector. The result is stored
// in <data_array> variable. The function returns number of GWIDs if successful
// otherwise return -1 to indicate an error.
//*****************************************************************************
int WSVectorDataStorage::GetGWIDArray(int block_num, std::vector<unsigned int> &data_array) const
{
    if (block_num < 0) return -1;

    int num_blocks = vector_offsets.LargestDefined() + 1;
    if (block_num > num_blocks) {
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR",0, __FILE__, __LINE__,
                           "Error, unable to get Global Waveform ID",
                           "Attempting to read a block beyond the end of the workspace");
        return -1;
    }

    VectorOffsetData* vector_block = vector_offsets[block_num].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_GWID, block_num)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_GWID);
        if (non_const_this->ReadVectorBlock(block_num, vector_block) != 0) return -1;
    }

    WSGwidDataArray* vda = (WSGwidDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_GWID);
    if (vda == NULL) return -1;

    int num_entries = vector_block->get_vo_size();
    data_array.resize(num_entries);

    int *data_array_ptr = (int*)(data_array.data());
    int *ws_array_ptr = vda->GetArray();
    if ((data_array_ptr != NULL) && (ws_array_ptr != NULL)) {
        memcpy(data_array_ptr, ws_array_ptr, num_entries*sizeof(int));
    }
    return 0;
} // WSVectorDataStorage::GetGWIDArray()

//*****************************************************************************
// Set GWIDs value for specified vector.
// Returns -1 to indicate an error.
//*****************************************************************************
int WSVectorDataStorage::SetGWID(int vector_number, const std::vector<int>& gwids)
{
    if (vector_number < 0) return -1;
    vector_number = vector_number * DataRatio;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler(EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                             "Error, unable to set Global Waveform ID",
                             "Attempting to set a vector beyond the end of the pattern",
                             "Use InsertVector to increase the pattern size");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_GWID, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_GWID);
        if (ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSGwidDataArray* vda = (WSGwidDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_GWID);
    if (vda == NULL) return -1;

    int array_index = vector_number - vector_block->get_vo_offset();

    // set the id number
    if (gwids.size() < DataRatio) return -1;
    for (int drPhase = 0; drPhase < DataRatio; ++drPhase) {
        (*vda)[array_index + drPhase] = gwids[drPhase];  // set the gwid
    }

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_GWID, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);          // update file change type

    return 0;
} // WSVectorDataStorage::SetGWID()

//*****************************************************************************
// Return the PSELId for specified vector
//*****************************************************************************
int WSVectorDataStorage::GetPSelNumber(int vector_number, std::vector<unsigned int>& psel_ids) const
{
    if (vector_number < 0) return -1;
    vector_number = vector_number * DataRatio;

    if (work_space_mode != EV_WS_SEQUENTIAL) {        // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler(ERR_ADVISORY, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                             "Unable to get Pattern Select Id number",
                             "Attempting to read a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        ((WSVectorDataStorage*)this)->AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = (DecompileCacheEnabled) ? CurrentVectorBlock : vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_PSEL_ID, locator_index)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_PSEL_ID);
        if (non_const_this->ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSPatSelDataArray* vda = (WSPatSelDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_PSEL_ID);
    if (vda == NULL) return -1;

    // get the id number
    int array_index = vector_number - vector_block->get_vo_offset();
    psel_ids.resize(DataRatio);
    for (int drPhase = 0; drPhase < DataRatio; ++drPhase) {
        psel_ids[drPhase] = (*vda)[array_index + drPhase];  // get the pattern select id number
    }
    return 0;
} // GetPSelNumber()

//*****************************************************************************
// Get an array of PSELIds for specified vector. The result is stored
// in <data_array> variable. The function returns number of PSELIds if successful
// otherwise return -1 to indicate an error.
//*****************************************************************************
int WSVectorDataStorage::GetPSelIdArray(int block_num, std::vector<unsigned int> &data_array) const
{
    if (block_num < 0) return -1;

    int num_blocks = vector_offsets.LargestDefined() + 1;
    if (block_num > num_blocks) {
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR",0, __FILE__, __LINE__,
                           "Error, unable to get Pattern Select Identifier",
                           "Attempting to read a block beyond the end of the workspace");
        return -1;
    }

    VectorOffsetData* vector_block = vector_offsets[block_num].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_PSEL_ID, block_num)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_PSEL_ID);
        if (non_const_this->ReadVectorBlock(block_num, vector_block) != 0) return -1;
    }

    WSPatSelDataArray* vda = (WSPatSelDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_PSEL_ID);
    if (vda == NULL) return -1;

    int num_entries = vector_block->get_vo_size();
    data_array.resize(num_entries);

    int *data_array_ptr = (int*)(data_array.data());
    int *ws_array_ptr = vda->GetArray();
    if ((data_array_ptr != NULL) && (ws_array_ptr != NULL)) {
        memcpy(data_array_ptr, ws_array_ptr, num_entries*sizeof(int));
    }
    return 0;
} // GetPSelArray()

//*****************************************************************************
// Set a UTL::PatSelField value for specified vector.
// Returns -1 to indicate an error.
//*****************************************************************************
int WSVectorDataStorage::SetPSelNumber(int vector_number, const std::vector<unsigned int>& psel_ids)
{
    if (vector_number < 0) return -1;
    vector_number = vector_number * DataRatio;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler(EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                             "Error, unable to set PatSelectId",
                             "Attempting to set a vector beyond the end of the pattern",
                             "Use InsertVector to increase the pattern size");
            return -1;
        }
    }
    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_PSEL_ID, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_PSEL_ID);
        if (ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSPatSelDataArray* vda = (WSPatSelDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_PSEL_ID);
    if (vda == NULL) return -1;

    int array_index = vector_number - vector_block->get_vo_offset();

    // set the id number
    if (psel_ids.size() < DataRatio) return -1;
    for (int drPhase = 0; drPhase < DataRatio; ++drPhase) {
        (*vda)[array_index + drPhase] = psel_ids[drPhase];  // set the pattern select id number
    }

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_PSEL_ID, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);                       // update file change type

    return 0;
}

// -------------------------------------------------------------------------
// Returns the DataRatio for the current workspace
// -------------------------------------------------------------------------
int WSVectorDataStorage::
GetDataRatio() const
{
    return (DataRatio);
}

// -------------------------------------------------------------------------
// Modify the vector data for the data ratio pins in the current Workspace.
// -------------------------------------------------------------------------
bool WSVectorDataStorage::
SetDataRatioVectorData (int vector_number, const EVP_PerPinVecData& vec_data)
{
    // This API is only supported by workspaces which have DataRatio >= 1
    if (DataRatio < 1) return false;
    vector_number = vector_number * DataRatio;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler(EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                             "Error, unable set Data Ratio Vector Data",
                             "Attempting to set a vector beyond the end of the pattern",
                             "Use InsertVector to increase the pattern size");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    // Ensure the input vec_data contains information for all WSPins
    int num_data_ratio_pins_data = vec_data.size();
    if (num_data_ratio_pins_data < Num_pins) return false;

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = vector_offsets[locator_index].dref();
    if (vector_block == NULL) return false;

    // read the block containing the specified vector into the work space
    if (!BlockPagedIn(EV_VECTOR_LEVELS, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_LEVELS);
        int istatus = ReadVectorBlock(locator_index, vector_block);
        if (istatus != 0) return false;
    }

    // Get the VectorDataArray which is an array of pointers (per pin) that point to the vector data.
    WSLevelsPinDataArray* vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);
    if (vda == NULL) return false;

    int block_offset = vector_block->get_vo_offset();
    int ws_vector_offset = vector_number - block_offset;

    // Copy data from MultiAlias for each WSPins of current workspace
    int num_ws_pins = WSPins.LargestDefined() + 1;
    for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
        int pin = WSPins[pin_index];
        const std::vector<int16>& pin_data_vector = vec_data[pin];
        if (pin_data_vector.size() < DataRatio) return false;
        const int16* pin_vec_data = pin_data_vector.data();
        int16* ws_pin_data = vda->GetPinData(pin);
        if ((pin_vec_data != NULL) && (ws_pin_data != NULL)) {
            int16* ws_vec_pin_data = ws_pin_data + ws_vector_offset;
            memcpy(ws_vec_pin_data, pin_vec_data, DataRatio*sizeof(int16));
        }
#if defined(DEBUG_WS)
        if (TR_DEBUG(PATTERN_WS, BIT_24, 1)) {
            std::cout << "vn: " << vector_number << "(" << (vector_number / 2) << ")" << ", cbn: " << locator_index << ", bo: " << block_offset << ", vo: " << ws_vector_offset << ", pi: " << pin_index << ", pin: " << pin << ", data: ";
            for (int dr_index = 0; dr_index < DataRatio; ++dr_index) {
                std::cout << pin_vec_data[dr_index];
            }
            std::cout << std::endl;
        }
#endif
    } // for (int pin_index = 0; ...)

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_LEVELS, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);          // update file change type

    if (work_space_mode == EV_WS_SEQUENTIAL) 
	vector_block->inc_vo_size(DataRatio);

    if (FlushBlock(vector_block->get_vo_size()))
	WriteWSBlock();


    return true;
}

bool WSVectorDataStorage::
GetDataRatioVectorData (int vector_number, EVP_PerPinVecData& vec_data)
{
    // This API is only supported by workspaces which have DataRatio >= 1
    if (DataRatio < 1) return false;
    vector_number = vector_number * DataRatio;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler(EVERROR, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                             "Error, unable get Data Ratio Vector Data",
                             "Attempting to get a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    // Ensure the input vec_data contains information for all WSPins
    int num_data_ratio_pins_data = vec_data.size();
    if (num_data_ratio_pins_data < Num_pins) {
        vec_data.resize(Num_pins);
    }

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = (DecompileCacheEnabled) ? CurrentVectorBlock : vector_offsets[locator_index].dref();
    if (vector_block == NULL) return false;

    // read the block containing the specified vector into the work space
    if (!BlockPagedIn(EV_VECTOR_LEVELS, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_LEVELS);
        int istatus = ReadVectorBlock(locator_index, vector_block);
        if (istatus != 0) return false;
    }

    // Get the VectorDataArray which is an array of pointers (per pin) that point to the vector data.
    WSLevelsPinDataArray* vda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);
    if (vda == NULL) return false;

    int block_offset = vector_block->get_vo_offset();
    int ws_vector_offset = vector_number - block_offset;

    // Copy data from MultiAlias for each WSPins of current workspace
    int num_ws_pins = WSPins.LargestDefined() + 1;
    for (int pin_index = 0; pin_index < num_ws_pins; ++pin_index) {
        int pin = WSPins[pin_index];
        std::vector<int16>& pin_data_vector = vec_data[pin];
        pin_data_vector.resize(DataRatio);
        int16* pin_vec_data = pin_data_vector.data();
        const int16* ws_pin_data = vda->GetPinDataDref(pin);
        if ((pin_vec_data != NULL) && (ws_pin_data != NULL)) {
            const int16* ws_vec_pin_data = ws_pin_data + ws_vector_offset;
            memcpy(pin_vec_data, ws_vec_pin_data, DataRatio*sizeof(int16));
        }
#if defined(DEBUG_WS)
        if (TR_DEBUG(PATTERN_WS, BIT_24, 1)) {
            std::cout << "vn: " << vector_number << "(" << (vector_number / 2) << ")" << ", cbn: " << locator_index << ", bo: " << block_offset << ", vo: " << ws_vector_offset << ", pi: " << pin_index << ", pin: " << pin << ", data: ";
            for (int dr_index = 0; dr_index < DataRatio; ++dr_index) {
                std::cout << pin_vec_data[dr_index];
            }
            std::cout << std::endl;
        }
#endif
    } // for (int pin_index = 0; ...)

    return true;
}

// ---------------------------------------------------------------------------

int WSVectorDataStorage::
SetDomainGWID(int vector_number, int data_id)
{
    if (DataRatio != 1) return -1;
    if (vector_number < 0) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler(EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                             "Error, unable set Domain GWID",
                             "Attempting to set a vector beyond the end of the pattern",
                             "Use InsertVector to increase the pattern size");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DOMAIN_GWID, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_DOMAIN_GWID);
        if (ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSDomainGwidDataArray *vda = (WSDomainGwidDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_GWID);
    if (vda == NULL) return -1;

    int array_index = vector_number - vector_block->get_vo_offset();
    (*vda)[array_index] = data_id; // set the domain gwid

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_DOMAIN_GWID, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);          // update file change type

    return 0;
} // SetDomainGWID()

// ---------------------------------------------------------------------------

int WSVectorDataStorage::
GetDomainGWID(int vector_number) const
{
    if (DataRatio != 1) return -1;
    if (vector_number < 0) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( ERR_ADVISORY, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Unable to get Domain GWID",
                               "Attempting to get a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        ((WSVectorDataStorage*)this)->AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = (DecompileCacheEnabled) ? CurrentVectorBlock : vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DOMAIN_GWID, locator_index)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_DOMAIN_GWID);
        if (non_const_this->ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSDomainGwidDataArray* vda = (WSDomainGwidDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_GWID);
    if (vda == NULL) return -1;

    int array_index = vector_number - vector_block->get_vo_offset();
    return (*vda)[array_index];
} // GetDomainGWID()

// ---------------------------------------------------------------------------

int WSVectorDataStorage::
GetDomainGWIDArray(int block_num, std::vector<unsigned int> &data_array) const
{
    if (DataRatio != 1) return -1;
    if (block_num < 0) return -1;

    int num_blocks = vector_offsets.LargestDefined() + 1;
    if (block_num > num_blocks) {
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR",0, __FILE__, __LINE__,
                           "Error, unable to get Domain Global Waveform Identifier",
                           "Attempting to read a block beyond the end of the workspace");
        return -1;
    }

    VectorOffsetData* vector_block = vector_offsets[block_num].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DOMAIN_GWID, block_num)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_DOMAIN_GWID);
        if (non_const_this->ReadVectorBlock(block_num, vector_block) != 0) return -1;
    }

    WSDomainGwidDataArray* vda = (WSDomainGwidDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_GWID);
    if (vda == NULL) return -1;

    int num_entries = vector_block->get_vo_size();
    data_array.resize(num_entries);

    int *data_array_ptr = (int*)(data_array.data());
    int *ws_array_ptr = vda->GetArray();
    if ((data_array_ptr != NULL) && (ws_array_ptr != NULL)) {
        memcpy(data_array_ptr, ws_array_ptr, num_entries*sizeof(int));
    }
    return 0;
}

// ---------------------------------------------------------------------------

int WSVectorDataStorage::
SetDomainPSelId(int vector_number, int data_id)
{
    if (DataRatio != 1) return -1;
    if (vector_number < 0) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler(EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                             "Error, unable set Domain Pattern Select",
                             "Attempting to set a vector beyond the end of the pattern",
                             "Use InsertVector to increase the pattern size");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DOMAIN_PSEL_ID, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_DOMAIN_PSEL_ID);
        if (ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSDomainPSelIdDataArray *vda = (WSDomainPSelIdDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_PSEL_ID);
    if (vda == NULL) return -1;

    int array_index = vector_number - vector_block->get_vo_offset();
    (*vda)[array_index] = data_id; // set the domain pattern select

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_DOMAIN_PSEL_ID, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);          // update file change type

    return 0;
}

int WSVectorDataStorage::
GetDomainPSelId(int vector_number) const
{
    if (DataRatio != 1) return -1;
    if (vector_number < 0) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( ERR_ADVISORY, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Unable to get Domain Pattern Select",
                               "Attempting to get a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        ((WSVectorDataStorage*)this)->AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = (DecompileCacheEnabled) ? CurrentVectorBlock : vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DOMAIN_PSEL_ID, locator_index)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_DOMAIN_PSEL_ID);
        if (non_const_this->ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSDomainPSelIdDataArray* vda = (WSDomainPSelIdDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_PSEL_ID);
    if (vda == NULL) return -1;

    int array_index = vector_number - vector_block->get_vo_offset();
    return (*vda)[array_index];
}

int WSVectorDataStorage::
GetDomainPSelArray(int block_num, std::vector<unsigned int> &data_array) const
{
    if (DataRatio != 1) return -1;
    if (block_num < 0) return -1;

    int num_blocks = vector_offsets.LargestDefined() + 1;
    if (block_num > num_blocks) {
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR",0, __FILE__, __LINE__,
                           "Error, unable to get Domain Pattern Select Identifier",
                           "Attempting to read a block beyond the end of the workspace");
        return -1;
    }

    VectorOffsetData* vector_block = vector_offsets[block_num].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DOMAIN_PSEL_ID, block_num)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_DOMAIN_PSEL_ID);
        if (non_const_this->ReadVectorBlock(block_num, vector_block) != 0) return -1;
    }

    WSDomainPSelIdDataArray* vda = (WSDomainPSelIdDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_PSEL_ID);
    if (vda == NULL) return -1;

    int num_entries = vector_block->get_vo_size();
    data_array.resize(num_entries);

    int *data_array_ptr = (int*)(data_array.data());
    int *ws_array_ptr = vda->GetArray();
    if ((data_array_ptr != NULL) && (ws_array_ptr != NULL)) {
        memcpy(data_array_ptr, ws_array_ptr, num_entries*sizeof(int));
    }
    return 0;
}

int WSVectorDataStorage::
SetDomainDirId(int vector_number, int data_id)
{
    if (DataRatio != 1) return -1;
    if (vector_number < 0) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler(EVERROR, PATTERN_WS, TR, "ERROR_3_STR", 0, __FILE__, __LINE__,
                             "Error, unable set Domain Direction Id",
                             "Attempting to set a vector beyond the end of the pattern",
                             "Use InsertVector to increase the pattern size");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DOMAIN_DIRECTION_ID, locator_index)) {
        ScopeWSCxt VOSelect(this, true, EV_VECTOR_DOMAIN_DIRECTION_ID);
        if (ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSDomainDirIdDataArray *vda = (WSDomainDirIdDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_DIRECTION_ID);
    if (vda == NULL) return -1;

    int array_index = vector_number - vector_block->get_vo_offset();
    (*vda)[array_index] = data_id; // set the domain direction id

    // modify the dirty bits to reflect the change to the vector
    vector_block->set_block_dirty(EV_VECTOR_DOMAIN_DIRECTION_ID, EV_WS_FILE_AND_TESTER_DIRTY);
    vector_block->set_vo_tester_change(WSTesterBlockDataChanged);  // update tester change type
    vector_block->set_vo_file_change(WSFileBlockDataMod);          // update file change type

    return 0;
}

int WSVectorDataStorage::
GetDomainDirId(int vector_number) const
{
    if (DataRatio != 1) return -1;
    if (vector_number < 0) return -1;

    if (work_space_mode != EV_WS_SEQUENTIAL) {  // pattern size will always be big enough in sequential mode
        if (vector_number >= GetNumVectors()) {
            tr_error_handler ( ERR_ADVISORY, PATTERN_WS, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                               "Unable to get Domain Direction Id",
                               "Attempting to get a vector beyond the end of the pattern");
            return -1;
        }
    }

    if (BlockAllocated == false && work_space_mode == EV_WS_SEQUENTIAL)
        ((WSVectorDataStorage*)this)->AllocateBlockData();

    int locator_index = GetLocatorArrayIndex(vector_number);
    VectorOffsetData* vector_block = (DecompileCacheEnabled) ? CurrentVectorBlock : vector_offsets[locator_index].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DOMAIN_DIRECTION_ID, locator_index)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_DOMAIN_DIRECTION_ID);
        if (non_const_this->ReadVectorBlock(locator_index, vector_block) != 0) return -1;
    }

    WSDomainDirIdDataArray* vda = (WSDomainDirIdDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_DIRECTION_ID);
    if (vda == NULL) return -1;

    int array_index = vector_number - vector_block->get_vo_offset();
    return (*vda)[array_index];
}

int WSVectorDataStorage::
GetDomainDirIdArray(int block_num, std::vector<unsigned int> &data_array) const
{
    if (DataRatio != 1) return -1;
    if (block_num < 0) return -1;

    int num_blocks = vector_offsets.LargestDefined() + 1;
    if (block_num > num_blocks) {
        tr_error_handler ( EVERROR, PATTERN_WS, TR, "ERROR_2_STR",0, __FILE__, __LINE__,
                           "Error, unable to get Domain Direction Identifier",
                           "Attempting to read a block beyond the end of the workspace");
        return -1;
    }

    VectorOffsetData* vector_block = vector_offsets[block_num].dref();
    if (vector_block == NULL) return -1;

    if (!BlockPagedIn(EV_VECTOR_DOMAIN_DIRECTION_ID, block_num)) {
        WSVectorDataStorage* non_const_this = (WSVectorDataStorage*)this;
        ScopeWSCxt VOSelect(non_const_this, true, EV_VECTOR_DOMAIN_DIRECTION_ID);
        if (non_const_this->ReadVectorBlock(block_num, vector_block) != 0) return -1;
    }

    WSDomainDirIdDataArray* vda = (WSDomainDirIdDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_DIRECTION_ID);
    if (vda == NULL) return -1;

    int num_entries = vector_block->get_vo_size();
    data_array.resize(num_entries);

    int *data_array_ptr = (int*)(data_array.data());
    int *ws_array_ptr = vda->GetArray();
    if ((data_array_ptr != NULL) && (ws_array_ptr != NULL)) {
        memcpy(data_array_ptr, ws_array_ptr, num_entries*sizeof(int));
    }
    return 0;
}

// ---------------------------------------------------------------------------

#if !defined(STAND_ALONE)

/****************************************************************************/
/*  SystemDebugDump : display object information from a system point of view*/
/****************************************************************************/
void WSVectorDataStorage::
SystemDebugDump(FILE *file, int indent) const
{
    fprintf (file, "%sDump of VectorDataStorage \n\n", EV_NS(Indent(indent)));
    for (int vo_index = 0; vo_index < vector_offsets.LargestDefined() +1; vo_index++) {
        VectorOffsetData* vector_block = (VectorOffsetData*)vector_offsets[vo_index].dref();
        fprintf (file, "%sDumping vector_offset[%d] \n", EV_NS(Indent(indent +1)), vo_index);
        vector_block->DebugDump(file, indent +1);
        for (int index = 0; index < EV_END_VECTOR_COMPONENTS; index++) {
            if (ComponentUsed((WSVectorComponent)index)) {
                fprintf (file, "%sDumping %s vector data array\n", EV_NS(Indent(indent +1)), EV_NS(WSVectorComponentToString((WSVectorComponent)index)));
                switch (index) {
                case EV_VECTOR_LEVELS:
                    ((WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS))->DebugDump(vo_index, file, indent +1);
                    break;
                case EV_VECTOR_LABELS:
                    ((WSLabelsDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LABELS))->DebugDump(vo_index, file, indent +1);
                    break;
                case EV_VECTOR_COMMENTS:
                    ((WSCommentDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_COMMENTS))->DebugDump(vo_index, file, indent +1);
                    break;
                case EV_VECTOR_WIDNUM:
                    ((WSWidNumDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_WIDNUM))->DebugDump(vo_index, file, indent +1);
                    break;
                case EV_VECTOR_MICROINST:
                    ((WSMicroInstDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_MICROINST))->DebugDump(vo_index, file, indent +1);
                    break;
                case EV_VECTOR_GWID:
                    ((WSGwidDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_GWID))->DebugDump(vo_index, file, indent +1);
                    break;
                case EV_VECTOR_PSEL_ID:
                    ((WSPatSelDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_PSEL_ID))->DebugDump(vo_index, file, indent +1);
                    break;
                }
            }
            else
                fprintf (file, "%s %s vector data array is not currently selected \n", EV_NS(Indent(indent+1)), EV_NS(WSVectorComponentToString((WSVectorComponent)index)));
        }
        fprintf (file, "%sDump of Vector_offset arrays \n", EV_NS(Indent(indent)));
    }
    fprintf (file, "\n");
}

/****************************************************************************/
/*  UserDebugDump : display object information from a users point of view   */
/****************************************************************************/
void WSVectorDataStorage::
UserDebugDump(FILE *file, int indent) const
{
    fprintf (file, "%sDump of Pattern Work Space \n", EV_NS(Indent(indent)));
    WSVectorDataStorage* non_const_ptr = (WSVectorDataStorage*) this;
    PatternLV* patlv =  non_const_ptr->pattern_lv.dref();
    if (patlv == NULL) return;

    EVP_PatternGroup* pg_ptr = patlv->GetPGPtr();

    VectorCommentData *vcdp = new VectorCommentData();
    VectorLevelsData *vlvdp = new VectorLevelsData(Num_pins);
    VectorLabelsData *vlbdp = new VectorLabelsData();
    int vec_offset = 0;

    for (int index = 0; index < vector_offsets.LargestDefined() +1; index++) {
        VectorOffsetData* vector_block = (VectorOffsetData*)vector_offsets[index].dref();
        int offset = vector_block->get_vo_offset() / ((DataRatio != 0) ? DataRatio : 1);
        WSCommentDataArray *vcda = NULL;
        WSLevelsPinDataArray *vlvda = NULL;
        WSLabelsDataArray *vlbda = NULL;
        WSMicroInstDataArray *vmda = NULL;
        WSGwidDataArray *gwidvda = NULL;
        WSPatSelDataArray *vpsda = NULL;
        WSWidNumDataArray* vwda = NULL;
        WSDirNumDataArray *vioda = NULL;
        WSDomainGwidDataArray *dgwidvda = NULL;
        WSDomainPSelIdDataArray *dpsidvda = NULL;
        WSDomainDirIdDataArray *ddidvda = NULL;

        if (ComponentUsed(EV_VECTOR_COMMENTS))
            if (BlockPagedIn(EV_VECTOR_COMMENTS,index))
                vcda = (WSCommentDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_COMMENTS);

        if (ComponentUsed(EV_VECTOR_LEVELS))
            if (BlockPagedIn(EV_VECTOR_LEVELS,index))
                vlvda = (WSLevelsPinDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LEVELS);

        if (ComponentUsed(EV_VECTOR_LABELS))
            if (BlockPagedIn(EV_VECTOR_LABELS,index))
                vlbda =  (WSLabelsDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_LABELS);

        if (ComponentUsed(EV_VECTOR_MICROINST))
            if (BlockPagedIn(EV_VECTOR_MICROINST,index))
                vmda =  (WSMicroInstDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_MICROINST);

        if (ComponentUsed(EV_VECTOR_GWID))
            if (BlockPagedIn(EV_VECTOR_GWID,index))
                gwidvda =  (WSGwidDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_GWID);

        if (ComponentUsed(EV_VECTOR_PSEL_ID))
            if (BlockPagedIn(EV_VECTOR_PSEL_ID,index))
                vpsda =  (WSPatSelDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_PSEL_ID);

        if (ComponentUsed(EV_VECTOR_WIDNUM))
            if (BlockPagedIn(EV_VECTOR_WIDNUM,index))
                vwda = (WSWidNumDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_WIDNUM);

        if (ComponentUsed(EV_VECTOR_DIRECTION_ID))
            if (BlockPagedIn(EV_VECTOR_DIRECTION_ID,index))
                vioda = (WSDirNumDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DIRECTION_ID);

        if (ComponentUsed(EV_VECTOR_DOMAIN_GWID))
            if (BlockPagedIn(EV_VECTOR_DOMAIN_GWID, index))
                dgwidvda = (WSDomainGwidDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_GWID);

        if (ComponentUsed(EV_VECTOR_DOMAIN_PSEL_ID))
            if (BlockPagedIn(EV_VECTOR_DOMAIN_PSEL_ID, index))
                dpsidvda = (WSDomainPSelIdDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_PSEL_ID);

        if (ComponentUsed(EV_VECTOR_DOMAIN_DIRECTION_ID))
            if (BlockPagedIn(EV_VECTOR_DOMAIN_DIRECTION_ID, index))
                ddidvda = (WSDomainDirIdDataArray*)vector_block->GetVectorDataArray(EV_VECTOR_DOMAIN_DIRECTION_ID);

        if (vcda || vlbda || vlvda || vmda || vwda || gwidvda || vpsda || vioda || dgwidvda || dpsidvda || ddidvda) {
            int num_loc = vector_block->get_vo_size() / ((DataRatio != 0) ? DataRatio : 1);
            for (int loc = 0; loc < num_loc; loc++, vec_offset++) {
                int number_displayed = FALSE;
                int comment_used = FALSE;
                EV_VectorCommentType comment_type;
                int return_output = FALSE;

                if (vcda) if (non_const_ptr->GetCommentData(loc, vcda, *vcdp) == 0 && vcdp->GetNumComments() > 0) {
                    if (!number_displayed) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)), offset+ loc); number_displayed = TRUE; }
                    comment_used = TRUE;
                    comment_type = vcdp->GetCommentType();
                    if (comment_type == EV_COMMENT_BEFORE_VECTOR)
                        vcdp->OutputCommentText(file);
                }
                if (vlbda) {
                    if (non_const_ptr->GetLabelsData(loc, vlbda, *vlbdp) == 0) {
                        if (!number_displayed) {
                            fprintf (file, "%s[%d] ", EV_NS(Indent(indent)),offset+ loc); number_displayed = TRUE;
                        }
                        fprintf (file, "Label Ids =  %s\n", EV_NS(vlbdp->GetObjectDumpText()));
                        fprintf (file, "%s[%d] ", EV_NS(Indent(indent)),offset+ loc);
                    }
                }
                if (vlvda) {
                    if (non_const_ptr->GetLevelsData(loc, vlvda, *vlvdp, NULL) == EV_WS_PIN_NOT_USED)
                    {
                        if (!number_displayed) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)), offset+ loc); number_displayed = TRUE; }
                        if (DataType == EV_WS_SCAN_VEC) {
                            // This is the scan workspace dump cellid values per pin (4 scanids per int16)
                            fprintf (file, " * %s * ", EV_NS(vlvdp->GetObjectDumpText()));
                        }
                        else {
                            std::string vectorString;
                            if (patlv->GetVectorAliases(vec_offset, vectorString))
                                fprintf (file, "* %s *", EV_NS(vectorString.c_str()));
                        }
                    }
                }

                if (vwda) {
                    int wid_num = (*vwda)[loc]; // get the wid number
                    if (wid_num != -1) {
                        if (!number_displayed) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)), offset+ loc); number_displayed = TRUE; }
                        EVP_VectorID vecid = patlv->GetVectorID(vec_offset);
                        EV_WFTNameId nameid;
                        EV_HeaderId shid;
                        EVP_DomainGWID dgwid;
                        vecid.GetData (nameid, shid, dgwid);
                        const char* wftref = nameid.GetName();
                        EVO_SignalHeader* sh = shid.GetHeader();
                        const char* shname = NULL;
                        if (sh != NULL)
                            shname = sh->GetName();

                        fprintf (file, " wid: %d (wft = %s, sh = %s, dgwid = %d [%08x]) ", wid_num, EV_NS(wftref),EV_NS(shname), dgwid.GetIdIndex(), dgwid.GetID());
                    }
                }
                if (gwidvda) {
                    int gwid_num = (*gwidvda)[loc]; // get the gwid number
                    if ( gwid_num != -1 ) {
                        if ( !number_displayed ) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)), offset+ loc); number_displayed = TRUE;}
                        fprintf (file, " gwid: %d ", gwid_num);
                    }
                }
                if (vpsda) {
                    int psel_num = (*vpsda)[loc]; // get the pselid number
                    if ( psel_num != -1 ) {
                        if ( !number_displayed ) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)), offset+ loc); number_displayed = TRUE;}
                        fprintf (file, " pselid: %d ", psel_num);
                    }
                }
                if (vmda) {
                    int microinst_id = (*vmda)[loc]; // get the micro instruction id
                    if (microinst_id != -1)
                    {
                        if (!number_displayed) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)),offset+ loc); number_displayed = TRUE; }
                        fprintf (file, " uInstId: %x ", microinst_id);
                    }
                }
                if (vioda) {
                    int dir_num = (*vioda)[loc]; // get the direction id
                    if (dir_num != -1) {
                        if (!number_displayed) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)), offset+ loc); number_displayed = TRUE; }
                        fprintf (file, " dirId: %d ", dir_num);
                    }
                }
                if (dgwidvda) {
                    int dgwid = (*dgwidvda)[loc]; // get the domain gwid
                    if (dgwid != -1) {
                        if (!number_displayed) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)), offset+ loc); number_displayed = TRUE; }
                        fprintf (file, " dgwid: %d ", dgwid);
                    }
                }
                if (dpsidvda) {
                    int dpselid = (*dpsidvda)[loc]; // get the domain patsel id
                    if (dpselid != -1) {
                        if (!number_displayed) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)), offset+ loc); number_displayed = TRUE; }
                        fprintf (file, " dpselid: %d ", dpselid);
                    }
                }
                if (ddidvda) {
                    int ddid = (*ddidvda)[loc]; // get the domain direction id
                    if (ddid != -1) {
                        if (!number_displayed) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)), offset+ loc); number_displayed = TRUE; }
                        fprintf (file, " ddirid: %d ", ddid);
                    }
                }
                if (comment_used) {
                    if (!number_displayed) {fprintf (file, "%s[%d] ",EV_NS(Indent(indent)), offset+ loc); number_displayed = TRUE; }
                    if (comment_type == EV_COMMENT_AT_VECTOR)
                        fprintf (file, " /* %s */", EV_NS(vcdp->GetCommentText(0)));
                    else {
                        if (comment_type == EV_COMMENT_AFTER_VECTOR) {
                            fprintf (file, "\n");
                            vcdp->OutputCommentText(file);
                            return_output = TRUE;
                        }
                    }
                }
                if (!return_output && number_displayed)
                    fprintf (file, "\n");
            }
            fprintf (file, "\n");
            fprintf (file, "\n");
        }
    }
    delete vcdp;
    delete vlvdp;
    delete vlbdp;
    fprintf (file, "\n");
}

/****************************************************************************/
/*  DebugDump : display object information                                  */
/****************************************************************************/
void WSVectorDataStorage::
DebugDump(FILE *file, int indent) const
{
    fprintf (file, "\n");
    fprintf (file, "%sStart of WSVectorDataStorage DebugDump:\n", EV_NS(Indent(indent)));
    fprintf (file, "%sUsageCount = %d, DataRatio = %d\n", EV_NS(Indent(indent+1)), UsageCount, DataRatio);
    fprintf (file, "%sWorkSpaceRemovable = %d\n", EV_NS(Indent(indent +1)), WorkSpaceRemovable);
    if (TR_DEBUG(PATTERN_WS,BIT_31,0))
        SystemDebugDump(file, indent+1);
    else
        UserDebugDump(file, indent+1);
    fprintf (file, "\n");
    fprintf (file, "%sEnd of WSVectorDataStorage DebugDump\n", EV_NS(Indent(indent)));
}

#endif // !defined(STAND_ALONE)

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

ScopeWSCxt::
ScopeWSCxt(WSVectorDataStorage* wsPtr, bool partial, WSVectorComponent type1) :
    WSPtr(wsPtr),
    SaveSelect(0)
{
    if ((WSPtr != NULL) && (partial == true)) {
        for (int zz = 0; zz < EV_END_VECTOR_COMPONENTS; ++zz) {
            if (WSPtr->ComponentUsed(WSVectorComponent(zz))) {
                SaveSelect |= (1 << zz);
            } // if (VOARef.ComponentUsed(WSVectorComponent(zz)))
        } // for (int zz = 0; ...)
        WSPtr->DeselectAllVectorComponents();
        WSPtr->SelectVectorComponent(type1);
    }
}

// ---------------------------------------------------------------------------

ScopeWSCxt::
ScopeWSCxt(WSVectorDataStorage* wsPtr, bool partial, std::vector<WSVectorComponent> types) :
    WSPtr(wsPtr),
    SaveSelect(0)
{
    if ((WSPtr != NULL) && (partial == true)) {
        for (int zz = 0; zz < EV_END_VECTOR_COMPONENTS; ++zz) {
            if (WSPtr->ComponentUsed(WSVectorComponent(zz))) {
                SaveSelect |= (1 << zz);
            } // if (WSPtr->ComponentUsed(WSVectorComponent(zz)))
        } // for (int zz = 0; ...)
	
	WSPtr->DeselectAllVectorComponents();
	std::vector<WSVectorComponent>::iterator type_iter;
	for (type_iter = types.begin(); type_iter != types.end(); type_iter++) {
	    WSPtr->SelectVectorComponent(*type_iter);
	}
    }
}

// ---------------------------------------------------------------------------

ScopeWSCxt::
~ScopeWSCxt()
{
    // restore the previous selection
    if ((WSPtr != NULL) && (SaveSelect > 0)) {
        WSPtr->DeselectAllVectorComponents();
        for (int zz = 0; zz < EV_END_VECTOR_COMPONENTS; zz++) {
            if (SaveSelect & (1 << zz)) {
                WSPtr->SelectVectorComponent(WSVectorComponent(zz));
            }
        }
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
