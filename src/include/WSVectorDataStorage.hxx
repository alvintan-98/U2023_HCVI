
#ifndef WSVECTOR_DATA_STORAGE_HXX
#define WSVECTOR_DATA_STORAGE_HXX
/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

   Module:
      WSVectorDataStorage.hxx

   Created:
      3/11/93

   Purpose:
        Definition of the VectorDataStorage object of the work space.  This 
        class contains the methods to access the data block which conatins the
        requested vector inforamation.

   History:
      3/31/93     GLT   Created 

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#if !defined(VFLATARRAY_HXX)
#include <VFlatArray.hxx>
#endif

#else
// The object is to be build for use in shared memory

#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif

#if !defined(FLATARRAY_HXX)
#include <FlatArray.hxx>
#endif

#endif // defined(STAND_ALONE)

struct UTL_ScanLoadSupportData;

#ifndef WSVECTOR_DATA_OBJECTS_HXX
#include <WSVectorDataObjects.hxx>
#endif

#ifndef PATTERNLV_LABELS_HXX
#include <PatternLV_Labels.hxx>
#endif

#ifndef EV_FLEXFILEAPPS_HXX
#include <EV_FlexFileApps.h>
#endif


#ifndef EV_FLEXFILE_HXX
#include <EV_FlexFile.h>
#endif

#ifndef EV_FLEXTOC_HXX
#include <EV_FlexToc.h>
#endif

#ifndef WSVECTOR_DATA_GLOBALS
#include <WSVectorDataGlobals.hxx>
#endif

#include <array_typedefs.hxx>
#include <vector>

#ifndef UTL_COMMON_PAT_TYPES_h
#include <dev/UTLCommonPatTypes.h>
#endif


typedef std::vector<std::vector<int16> > EVP_PerPinVecData;
typedef std::vector<std::vector<int> > EVP_PerPinPatSelData;
typedef std::vector<std::vector<int> > EVP_PerPinDirData;

enum EV_WS_MODE {
  EV_WS_SEQUENTIAL,
  EV_WS_RANDOM
};

//the block_dirty member data in VectorOffsetData class is bit sliced into
//groups of two bits (based on the number of enums below), and can 
//potentially support up to 16 different components; method set_component
//has to be modified accordingly if more enums are added
enum EV_WSDirtyBits {
    EV_WS_DIRTY_CLEAR = 0,
    EV_WS_FILE_DIRTY = 1,
    EV_WS_TESTER_DIRTY = 2,
    EV_WS_FILE_AND_TESTER_DIRTY = 3
};


enum WSVectorComponent {
    EV_START_VECTOR_COMPONENTS = -1,
    EV_VECTOR_LABELS,
    EV_VECTOR_LEVELS,
    EV_VECTOR_MICROINST,
    EV_VECTOR_WIDNUM,
    EV_VECTOR_COMMENTS,
    EV_INSTRUMENT_DATA,
    EV_VECTOR_GWID,
    EV_VECTOR_PSEL_ID,
    EV_VECTOR_DIRECTION_ID,
    EV_VECTOR_DOMAIN_GWID,
    EV_VECTOR_DOMAIN_PSEL_ID,
    EV_VECTOR_DOMAIN_DIRECTION_ID,
    EV_END_VECTOR_COMPONENTS
};


enum WSPinType {
  EV_WS_PIN_NOT_USED = 0,
  EV_WS_NORMAL_PIN,
  EV_WS_SCAN_PIN
};

enum WSDataType {
    EV_WS_NORMAL_VEC,
    EV_WS_SCAN_VEC,
    EV_WS_INSTRUMENT_DATA
};

#define EV_NUM_SCAN_DATA_CELLS      4
#define EV_SCANIDS_PER_VEC           4


const int EV_NUM_VECTOR_BLOCKS = 20;    // allow 256 1k blocks of vector data to be stored in memory
const int EV_WS_BLOCK_NOT_USED = -1;    // 
const int EV_WS_MAX_UNMODIFIED_BLOCKS = 5; // Maximum number of unmodified blocks to allow in a Random Mode Workspace.


const int WS_INITIAL_LOCATOR_INDEX = -1;

class WSLevelsPinDataArray;
class WSLabelsDataArray;
class WSCommentDataArray;
class WSMicroInstDataArray;
class WSWidNumDataArray;
class WSDirNumDataArray;

#define VERSION_LEN 40 //len of the version string, this number is used in the WSFileVdsSetupData class declaraion 

// These constants are used to mark the ScanOffsets so the pattern loader can determine
// which vectors are scan vectors and which vector are normal vectors for scan patterns.


#define WS_VEC_TYPE_SCAN     0x0800000000000000LL
#define WS_BACKGROUND_CHANGE 0x0400000000000000LL 
#define WS_BACKGROUND_MASK   0x000000FFFFF00000LL
#define WS_SCAN_OFFSET_MASK  0x00000000000FFFFFLL
#define WS_BACKGROUND_SHIFT  20


//-----------------------------------------------------------------------------------------------
// When the workspace is used for normal pattern data and the pattern is scan pattern
// each block with contain an array of WSScanDefinition records. There will be one
// of these records for each ScanChain contained in the block (8192 user vectors per block).
// The WSScanDefinition contains the length of the scan chain, the block number in the
// ScanWorkspace that contains the beginning of  this scan chain, and the ScanEntryRecIndex
// which contains the information about the start of the scan chain. This Information is
// used to edit and translate/load scan vector data.  The WSScanDefinition  is only valid
// when the workspace is used to store normal pattern data (DataType == EV_WS_NORMAL_VEC).
//-----------------------------------------------------------------------------------------------
struct WSScanDefinition {
    int ScanChainLength;        // length of the scan chain (number of elements in it)
    int ScanBlock;              // ScanBlock number in the ScanWorkspace where this scan chains data is stored.
    int ScanBlockEntryIndex;    // Index in the ScanBlock which contains the start of the scan chain record.
};

//-----------------------------------------------------------------------------------------------
//  When the workspace is used for  storing scan data, each scan chain is stored in
//  one or more scan blocks. Depending on the scan chain size, each scan block could 
//  contain one or more  complete chains, or partial chains.  The ScanBlockEntry recs 
//  contain, the Number of scan elements contained in the block for the scan chain , the 
//  offset from the beginning of the block where the data starts, and the number
//  of elements remaining in the scan chain.  This information is used by the 
//  edit and load methods.  The ScanBlockEntryRecs are only valid when the workspace
//  is used to store scan chain data ( DataType  == EV_WS_SCAN_VEC)
//-----------------------------------------------------------------------------------------------
struct WSScanBlockEntry {
    int NumScanElements;         // number of scan elements contained in this block
    int ScanBlockOffset;         // Offset in the block where the scan chain data starts
    int ScanElementsRemaining;   // true, if there are more elements for this scan chain in another scan block
};



/****************************************************************************************************/
/*                      Class VectorDataArray                                                       */
/****************************************************************************************************/
class WSVectorDataStorage;
class VectorDataArray : public IntArray {
  private:
    // this is the copy constructor
    // VectorDataArray(const VectorDataArray &, const ev_ShmDebugInfo &)
    // so need to make sure the standard version can't be used.
    VectorDataArray(const VectorDataArray &);

  public:

    VectorDataArray(const ev_ShmDebugInfo &debugInfo, int default_data=-1, int step_size=0, int start_size=GetVectorBlockSize()) : IntArray(debugInfo, default_data, step_size, start_size), cache_ptr(NULL) {}
    VectorDataArray(const VectorDataArray &obj, const ev_ShmDebugInfo &debugInfo) : IntArray(obj,debugInfo) {}

    ~VectorDataArray() {}

    VectorDataArray &operator=( const VectorDataArray &obj); //inline
    int* GetArray();  // inline
    void EnableCache(); // inline
    void DisableCache(); // inline

    //Solve of hiding the base class method with the new compiler workshop 6
    const int &operator[](int i) const {
          return IntArray::operator[](i); }
    int *GetArray() const   { 
          return IntArray::GetArray() ;}
    
  protected:
    int* cache_ptr;     // virtual pointer to int array only used if cahing pointers
   

};

inline VectorDataArray &VectorDataArray::operator=(const VectorDataArray &obj) 
{ IntArray::operator=(obj); return *this; }

inline void VectorDataArray::EnableCache()
{ cache_ptr = IntArray::GetArray(); }

inline void VectorDataArray::DisableCache()
{ cache_ptr = NULL; }

inline int* VectorDataArray::GetArray()
{ if (cache_ptr != NULL) return cache_ptr; else return IntArray::GetArray(); }

/****************************************************************************************************/
/*                      Class VectorOffsetData                                                      */
/****************************************************************************************************/

enum WSBlockFileChangeType {
    WSFileBlockNoChange = 0,
    WSFileBlockInserted = 1,
    WSFileBlockRemoved = 2,
    WSFileBlockDataMod = 3,
    WSFileBlockDataAndAddressMod = 4,
    WSFileBlockAddressMod = 5
};

enum WSBlockTesterChangeType {
    WSTesterBlockNoChange = 0,      // no change has been made to this block
    WSTesterBlockReload = 1,        // this block is modified and needs to be loaded from WS memory
    WSTesterBlockRemoved = 2,       // this block has been removed
    WSTesterBlockAddressChanged = 3,    // the address of this block has changed, load from file at new locations
    WSTesterBlockDataChanged = 4        // Some data has been modified in this block, load changes from WS memory
};


class VectorOffsetData: public BaseSharedObject {
  private:
    int offset;
    int size;
    int file_offset;

    WSBlockFileChangeType   file_change;
    WSBlockTesterChangeType tester_change;

    int block_dirty;
        
    ShmptrArray       vector_data;
    void**            cache_vda;
    int               VectorsPerBlock;
    Int64Array        scan_data_offsets;  // contains location within the block that contains the vector data
                                          // for the specified vecotr(index of array). Used for locating data
                                          // for patterns that have scan pins.

    FlatArray         ScanBlockData;      // Contains Data for either ScanDefinions or ScanBlockEntry records
                                          // used to map scan blocks to parallel blocks.
    

    int64*            cache_scan_offsets; 

    VectorOffsetData();                                      // Default constructor (not supported)
    VectorOffsetData(const VectorOffsetData& ot);            // Copy constructor (not supported)
    VectorOffsetData& operator=(const VectorOffsetData& ot); // Assignment operator (not supported)

 public:
    int get_vo_offset() const; //inline
    int get_vo_size()  const; //inline
    void set_vo_offset (int value); //inline
    void set_vo_size (int value); //inline
    void inc_vo_size (int inc_value); // inline
    void set_vo_file_offset (int offset); //inline
    int get_vo_file_offset() const; //inline

    void set_vo_file_change (WSBlockFileChangeType mod_type);
    WSBlockFileChangeType  get_vo_file_change (); //inline
    void set_vo_tester_change (WSBlockTesterChangeType mod_type);
    WSBlockTesterChangeType  get_vo_tester_change (); //inline
    int block_file_dirty(WSVectorComponent ws_component) const;
    void set_block_dirty(WSVectorComponent ws_component, EV_WSDirtyBits dirty); 
    void reset_block_dirty(WSVectorComponent ws_component, EV_WSDirtyBits dirty);
    void reset_block_file_dirty(WSVectorComponent ws_component); 
    unsigned set_component(WSVectorComponent ws_component, EV_WSDirtyBits bits) const;
    void RemoveVectorComponent(WSVectorComponent type);
    void RemoveAllVectorComponents();
    int BlockPagedIn(WSVectorComponent type) const; 
    void *InitBlockData(WSVectorComponent type, int num_pins, int& strorage_size, int decompileAllVectors, WSLevelsPinDataArray *decompilePinData);
    void *GetVectorDataArray(WSVectorComponent type); //inline
    void EnableCache();
    void DisableCache();
    void SetCacheVDA(void** vda); //inline
    void** GetCacheVDA(); // inline
    ShmptrArray &GetVectorData(); //inline

    VectorOffsetData(int vectors_per_block, int vector_offset = EV_WS_BLOCK_NOT_USED, int vector_size = 0, 
             WSBlockFileChangeType file_change_type = WSFileBlockNoChange, 
             WSBlockTesterChangeType tester_change_type = WSTesterBlockNoChange);

    ~VectorOffsetData();

    void DebugDump (FILE *file=stderr, int indent=0) const;

#if !defined(STAND_ALONE)   
    /* Entering a negative number will delete that amount of vectors */
    void ChangeScanOffsets (int vec, int num_vecs, int orig_size);
#endif // !defined(STAND_ALONE)   

    int64* GetScanOffsets() const; // inline

    // Allocate memory for the scan offsets.
    void AllocateScanOffsets();
  
    FlatArray& GetScanBlockData() { return ScanBlockData; }

    // return TRUE if this block is a scan block.
    int IsScanBlock() const;

    // Sets the VectorDataArray for the specified type. This is used
    // by the AddPin method because it resizes the VDA and that causes
    // it to move to different address. This udates the vector_data
    // array with the new location.
    void SetVDA(void* vda, WSVectorComponent t);

    // -------------------------------------------------------------------------
    // Allocate size bytes of memory for the index InstrumentData.
    // It also defines the compression mode (EVf_WriteMode) to use for the BlockInstrumentData.
    // If the memory was allocated for the index, it gets resized to the new size.
    // Returns the change in size allocated (in case memory got reallocated).
    // Note: Use GetInstrumentData(index) to get the data blob.
    //       Use GetInstrumentDataSize(index) to get the size of data blob.
    //       Use GetInstrumentDataMode(index) to get the compression mode of data blob.
    // -------------------------------------------------------------------------
    int AllocateInstrumentData(int index, int size, int mode);

    // -------------------------------------------------------------------------
    // This method return BlockInstrumentData blob for the given data index.
    // Caller is responsible for providing large enought buffer to store the block data blob information.
    // The compressData flag identifies whether the blob data should be returned in LTXC proprietary zip format or uncompressed.
    // Returns the number of data (bytes) returned in the buffer.
    // Returns -1 (as error), for invalid block number or data index or buffer_size.
    // Note: Normally called after AllocateInstrumentData(index, size, mode).
    // -------------------------------------------------------------------------
    int GetInstrumentData(int index, void* buffer, int buffer_size, bool compressData) const;

    // -------------------------------------------------------------------------
    // This method copies the data in the buffer into the specified BlockInstrumentData.
    // The BlockInstrumentData has to be allocated and be big enough to contain the
    // specified buffer. The return status will be true on success and false if there
    // is an error.
    // -------------------------------------------------------------------------
    bool SetInstrumentData(int index, void* buffer, int buffer_size);

    // -------------------------------------------------------------------------
    // Returns the number of scan chains used in this parallel vector block.
    // This is valid when the DataType for the workspace is EV_WS_NORMAL_VEC.
    // -------------------------------------------------------------------------
    int GetNumScanDefintions() const;

    // -------------------------------------------------------------------------
    // Returns the WSScanDefintion record which contains the ScanLength, ScanBlock
    // where that scan chain is, and the ScanBlockEntryRecIndex for the begining
    // of the scan chain.  This is valid when the DataType for the workspace is 
    // EV_WS_SCAN_VEC.
    // -------------------------------------------------------------------------
    WSScanDefinition& GetScanDefintion(int scan_def_index);

    // -------------------------------------------------------------------------
    //  Returns the number of ScanBlockEntries. 
    //  Th is method is only valid when the DataType for the workspace is
    //  EV_WS_SCAN_VEC.
    // -------------------------------------------------------------------------
    int GetNumScanBlockEntries() const;

    // -------------------------------------------------------------------------
    //  Resizes the ScanBlockEntry array to the specified number of records. 
    //  This is valid when the DataType for the workspace is EV_WS_SCAN_VEC.
    // -------------------------------------------------------------------------
    void ResizeScanBlockEntries(int num_entry_recs);

    // -------------------------------------------------------------------------
    // Returns the ScanBlockEntry record for the specified index.
    // -------------------------------------------------------------------------
    WSScanBlockEntry& GetScanBlockEntry(int scan_entry_index);


};

inline int VectorOffsetData::get_vo_offset() const 
{ return offset; }
inline int VectorOffsetData::get_vo_size()  const
{ return size; }

inline void VectorOffsetData::set_vo_offset (int value) 
{ offset = value; }
inline void VectorOffsetData::set_vo_size (int value) 
{ size = value; }
inline void VectorOffsetData::inc_vo_size (int inc_value)
{ size += inc_value; }

inline void VectorOffsetData::set_vo_file_offset (int new_offset) 
{ file_offset = new_offset; }
inline int VectorOffsetData::get_vo_file_offset() const 
{ return file_offset; }
inline WSBlockFileChangeType  VectorOffsetData::get_vo_file_change () 
{ return file_change; }
inline WSBlockTesterChangeType  VectorOffsetData::get_vo_tester_change ()
{ return tester_change; }


inline void *VectorOffsetData::GetVectorDataArray(WSVectorComponent t)
{ void** c = cache_vda; return(c==0||c[t]==0)?vector_data[t].dref():c[t];}


inline ShmptrArray &VectorOffsetData::GetVectorData()
{ return vector_data; }
inline void VectorOffsetData::SetCacheVDA(void** vda)
{ cache_vda = vda; }
inline void** VectorOffsetData::GetCacheVDA()
{ return cache_vda; }
inline int64* VectorOffsetData::GetScanOffsets() const 
{ return scan_data_offsets.GetArray(); }
inline void VectorOffsetData::AllocateScanOffsets() 
{ scan_data_offsets.PreSize(VectorsPerBlock); }

inline int VectorOffsetData::IsScanBlock() const
{ return  (GetNumScanDefintions() > 0); }

inline void VectorOffsetData::SetVDA(void* vda, WSVectorComponent t)
{  vector_data[(int)t] = vda; }

// ---------------------------------------------------------------------------

// Class to scope the selection of given component within its context.
// Unon destructor of this class, it would restore the selection of component to at the time of its construction.
class ScopeWSCxt {
public:
    ScopeWSCxt(WSVectorDataStorage* wsPtr, bool partial, WSVectorComponent type1);
    ScopeWSCxt(WSVectorDataStorage* wsPtr, bool partial, std::vector<WSVectorComponent> types);
    ~ScopeWSCxt();

private:
    WSVectorDataStorage* WSPtr;
    int SaveSelect;
};

/****************************************************************************************************/
/*                        Class VectorOffsetArray                                                        */
/****************************************************************************************************/
class VectorOffsetArray : public VectorOffsetDataArray {
  public:
    VectorOffsetArray(const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = EV_NUM_VECTOR_BLOCKS);
    ~VectorOffsetArray() {}
    VectorOffsetDataPtr &operator[](int index);
    const VectorOffsetDataPtr &operator[](int index) const;

    int VectorComponentSelected(WSVectorComponent type) const; //inline
    void SelectVectorComponent(WSVectorComponent type); //inline
    void DeselectVectorComponent(WSVectorComponent type); //inline
    void SetVectorsPerBlock(int vectors_per_block);       // inline
  
  private:
    short    vector_data_selected[EV_END_VECTOR_COMPONENTS];
    int VectorsPerBlock;
};

inline int VectorOffsetArray::VectorComponentSelected(WSVectorComponent type) const
{ return (int)vector_data_selected[(int)type]; }
inline void VectorOffsetArray::SelectVectorComponent(WSVectorComponent type)
{ vector_data_selected[(int)type] = 1; }
inline void VectorOffsetArray::DeselectVectorComponent(WSVectorComponent type)
{ vector_data_selected[(int)type] = 0; }
inline void VectorOffsetArray::SetVectorsPerBlock(int vectors_per_block) 
{ VectorsPerBlock = vectors_per_block; }

/****************************************************************************************************/
/*                        Class VectorDataStorage                                                        */
/****************************************************************************************************/

enum WSGlobalFileDirtyBits {
    WS_GlobalBitsClear = 0,
    WS_SetupDataDirty = 1
};

class WSVectorDataStorage : public BaseSharedObject {

friend class VectorOffsetData;
private:
  int               Num_blocks;
  int               Num_pins;
  VectorOffsetArray vector_offsets;
  sm_chrptr         Path_name;
  sm_chrptr         File_name;
  EVf_OpenMode      file_open_mode;
  int               work_space_mode;
  int               FileDirtyBits;
  static const char *Version;    
  IntArray          WSPins;                // Vector of Pins supported by current workspace
  PatternLVPtr      pattern_lv;
  int               UsageCount;
  int               WorkSpaceRemovable;
  int               VectorBlockSize;
  EV_PatternType    PatternType;
  int               DataType;
  bool              ContainsTSDataObjs;
  bool              BlockAllocated;
  int               VectorsPerBlock;
  int               CurrentBlockNum;           // only valid in sequential mode
  int               ScanDefinitionIndex;       // only valid in sequential mode in normal workspace
  int               CurrentVector;             // used to set the block size.

  int               DecompileCacheEnabled; // TRUE if we are decompiling patterns. This flag will enable
                                           // some caching functions to speed up pattern decompile.

  int               LastVectorInBlock;      // used for speeding up GetLocatorIndex method.

  int               PatternSize;           // Number of vectors in the pattern. This is used to speed up
                                           // pattern decompile if DecompileCacheEnabled is TRUE;
  
  VectorOffsetData* CurrentVectorBlock;    // pointer to the current vector block that contains this vector
                                           // this is only valid if DecompileCacheEnabled is TRUE.

  ShmptrArray       GlobalInstrumentDataArray;     // store global data used for instrument pattern
  IntArray          GlobalInstrumentDataArraySize; // size of instrument GlobalInstrumentDataArray entries in bytes
  IntArray          GlobalInstrumentDataArrayMode; // compression mode of instrument GlobalInstrumentDataArray entries
  int               BinaryRevision;
  int               DataRatio;                     // DataRatio of the current workspace

  int                   DecompileAllVectors;        // Flag to tell the Workspace to cache the pin data also.

  WSLevelsPinDataArray *DecompilePinData;           // This is used only when decompiling the entire pattern (i.e.,
                                                    // To write it out to a file. It will contain a block of pin data
                                                    // that is reused for every block that is read in from the file.

  WSVectorDataStorage();                                          // Default constructor (not supported)
  WSVectorDataStorage(const WSVectorDataStorage& ot);             // Copy constructor (not supported)
  WSVectorDataStorage& operator=(const WSVectorDataStorage& ot);  // Assignment operator (not supported)

#if !defined (STAND_ALONE)
    // This method controls the update and removal of removable workspaces.
    // First the TransactionCount is updated (this is used to determine which
    // Removable workspace is the least recently used). The the size of the
    // current work space is updated. Next the Global Removable Workspace
    // buffer (in the test program object) is checked to see if it is full, 
    // if it is full, the least recently used Removable Workspace is closed,
    // until there is enough space available.
    // -------------------------------------------------------------------------
    int UpdateRemovableWSMemoryData(); 


#endif // !defined (STAND_ALONE)

    // -------------------------------------------------------------------------
    // Reads the Levels data into the VectorLevelsData containter (levels_data),
    // given the VectorDataArray (WSLevelsPinDataArray for the current block)
    // and the index in the block (array_index) where the vector is at.
    // Returns status, 0->ok, non zero-> error.
    // -------------------------------------------------------------------------
    int GetLevelsData(int array_index, WSLevelsPinDataArray *vda, 
		      VectorLevelsData &levels_data, short * /* parameter_not_used */);

    // -------------------------------------------------------------------------
    // Modifies the Levels data in the VectorDataArray, at the specified index
    // (array_index), with the data contained in the VectorLevelsData container
    // (levels_data).
    // -------------------------------------------------------------------------
    void SetLevelsData (int array_index, const VectorLevelsData &levels_data, 
			WSLevelsPinDataArray *vda, short * /* parameter_not_used */);


    // -------------------------------------------------------------------------
    // Reads the Labels data into the VectorLabelsData containter (labels_data),
    // given the VectorDataArray (WSLabelsDataArray for the current block)
    // and the index in the block (array_index) where the vector is at.
    // Returns status, 0->ok, non zero-> error.
    // -------------------------------------------------------------------------
    int GetLabelsData(int array_index, WSLabelsDataArray *vda, VectorLabelsData &labels_data);

    // -------------------------------------------------------------------------
    // Modifies the LabelsData in the WSLabelsDataArray (the labels data object
    // for a block in the workspace) at the specified index with the contents 
    // of the VectorLabelsData container(labels_data)
    // -------------------------------------------------------------------------
    void SetLabelsData (int array_index, const VectorLabelsData &labels_data, 
            WSLabelsDataArray *vda);

    // -------------------------------------------------------------------------
    // Removes the labels from the WSLabelsDataArray object at the specified
    // index. (this removes all the labels that are at this index)
    // -------------------------------------------------------------------------
    void RemoveLabelsData (int array_index, WSLabelsDataArray* vda);

    // -------------------------------------------------------------------------
    // Reads the Comment data into the VectorCommentData containter (comment_data),
    // given the VectorDataArray (WSCommentDataArray for the current block)
    // and the index in the block (array_index) where the vector is at.
    // Returns status, 0->ok, non zero-> error.
    // -------------------------------------------------------------------------
    int GetCommentData(int array_index, WSCommentDataArray *vda, VectorCommentData &comment_data);

    // -------------------------------------------------------------------------
    // Modifies the WSCommentDataArray object at the specified index (array_index)
    // to add the comments that are contained in the VectorCommentData container
    // (comment_data).
    // -------------------------------------------------------------------------
    void SetCommentData (int array_index, const VectorCommentData &comment_data,
             WSCommentDataArray *vda);

    // -------------------------------------------------------------------------
    // Removes the Comments from the WSCommentDataArray object at the specified
    // index. (this removes all the comments that are at this index)
    // -------------------------------------------------------------------------
    void RemoveCommentData (int array_index, WSCommentDataArray* vda);


    // -------------------------------------------------------------------------
    // Scans each block in the workspace and updates the vector_offset (block
    // start location) in each block. This is called after vectors have been
    // inserted of removed from a block.
    // -------------------------------------------------------------------------
    void UpdateVectorOffsets ();

#if !defined(STAND_ALONE)  
    // -------------------------------------------------------------------------
    // Dumps the contents of the workspace in the user view (labels, vectors, comments,
    // micro-instructions. (this is the default method to dump the work space)
    // -------------------------------------------------------------------------

    void UserDebugDump (FILE *file=stderr, int indent=0) const;

    // -------------------------------------------------------------------------
    // Dumps the contents of the workspace in the system view (in terms of
    // vector_offsets, vector_data_arrays, etc (This method will only be called
    // if bit 31 of the PATTERN_WS shmem bits is turned on).
    // -------------------------------------------------------------------------
    void SystemDebugDump (FILE *file=stderr, int indent=0) const;

#endif // !defined(STAND_ALONE)  

    // -------------------------------------------------------------------------
    // Writes a block of data to the flex file. The vtoc object is used to
    // submit the section to the file, the data_type argument specifies the
    // kind of block data that is pointed to by vda argument. The block_size
    // contains the number of vector in the block, the address is the address
    // used by the vtoc->SubmitSection(address, obj), and label_table is
    // a pointer to the TSLabelData used when writing labels data.
    // The return value is the status, 0 ->ok, non-zero->errror.
    // -------------------------------------------------------------------------
    int WriteBlockData (EVf_FlexVToc *vtoc, 
			WSVectorComponent data_type, 
			int block_index,
			VectorDataArray *vda, 
			ShmptrArray* svda,
			int block_size, int address,
			const TSLabelData* label_table);

    // -------------------------------------------------------------------------
    // Sets all the component_types dirty
    // -------------------------------------------------------------------------
    void SetAllComponentsDirty(VectorOffsetData* vo);

    // -------------------------------------------------------------------------
    // Returns the number of blocks in the workspace that have not been modifed.
    // This method should only be called in Random mode.
    // -------------------------------------------------------------------------
    int GetNumUnmodifiedBlocks();

    // -------------------------------------------------------------------------
    // Returns the maximum number of blocks in the workspace that have not been
    // modified. Value is based on the size of block in removable workspace.
    // This method should only be called in Random mode.
    // -------------------------------------------------------------------------
    int GetMaxUnmodifiedBlocks();

    // -------------------------------------------------------------------------
    // Removes the unmodified blocks in that are currently in the workspace with
    // the exception of the current_block (it is letf as is).frees up the memory 
    // used by these blocks. This method should only be called in Random mode.
    // -------------------------------------------------------------------------
    void RemoveUnmodifiedBlocks(int current_block);

   //----------------------------------------------------------------------------------
   // GetLocatorArrayIndex - returns the index (block number in the workspace) which 
   //                        contains the specified vector.
   //----------------------------------------------------------------------------------
    int GetLocatorIndex (int vector_number) const;

  public:

    const IntArray&   GetWSPins() const { return WSPins; }               // Vector of Pins supported by current workspace

  //----------------------------------------------------------------------------------
  // GetLocatorArrayIndex - returns the index (block number in the workspace) which 
  //                        contains the specified vector (if in sequential mode returns
  //                        CurentBlockNum, otherwise calls GetLocatorIndex private
  //                        method.
  //----------------------------------------------------------------------------------
  int GetLocatorArrayIndex (int vector_number) const; // inline


  //----------------------------------------------------------------------------------
  // BlockPadedIn - returns TRUE if the specified component already paged into the 
  //                workspace. The locator index is the block number that is being
  //                checked.
  //----------------------------------------------------------------------------------
    int BlockPagedIn(WSVectorComponent component_type, int locator_index) const; //inline


    // -------------------------------------------------------------------------
    // Returns a pointer to the VectorOffsetArray object (this object if an
    // array of shared memory pointers that point to the VectorOffsetData
    // for each block in the workspace. The VectorOffset Data containers
    // pointers for each section type to VectorDataArray objects. The returned
    // pointer is const, and thus cannot be modified.
    // -------------------------------------------------------------------------
    const VectorOffsetArray *GetOffsetArray() const; //inline

    // -------------------------------------------------------------------------
    // Returns a pointer to the VectorOffsetArray object (this object if an
    // array of shared memory pointers that point to the VectorOffsetData
    // for each block in the workspace. The VectorOffset Data containers
    // pointers for each section type to VectorDataArray objects.
    // -------------------------------------------------------------------------
    VectorOffsetArray *GetOffsetArray(); //inline

    // -------------------------------------------------------------------------
    // Returns TRUE if the specified component type is used by this workspace.
    // -------------------------------------------------------------------------
    int ComponentUsed(WSVectorComponent component_type) const; //inline

    // -------------------------------------------------------------------------
    // Constructor for thw WorkSpace object.
    // -------------------------------------------------------------------------
    WSVectorDataStorage(EVf_FlexToc *toc, 
                        const char* path_name, 
                        const char* file_name, 
                        EVf_OpenMode file_mode, 
                        int ws_mode, 
                        short* /* parameter_not_used */, 
                        int num_pins, 
                        const EV_Pgid /* parameter_not_used */,
                        PatternLV* lvptr, 
                        int removable, 
                        int disable_cache_pointers,
                        int data_type = EV_WS_NORMAL_VEC,
                        int data_ratio = 0,
                        const std::vector<int> pinsVector = std::vector<int>());

    // -------------------------------------------------------------------------
    // Destructor for the WorkSpace object.
    // -------------------------------------------------------------------------
    ~WSVectorDataStorage();

    // -------------------------------------------------------------------------
    // Increments the usage count for this workspace (if the workspace is opened
    // by more than one process, this is used to determine when it can be closed.
    // -------------------------------------------------------------------------
    void IncrementUsageCount(); // inline

    // -------------------------------------------------------------------------
    // Decrements the usage count for this workspace. This is done wheneven
    // a PatternLV object calls the CloseSession method.
    // -------------------------------------------------------------------------
    void DecrementUsageCount(); // inline

    // -------------------------------------------------------------------------
    // Returns the current usage count for this workspace.
    // -------------------------------------------------------------------------
    int  GetUsageCount() const;    // inline

    // -------------------------------------------------------------------------
    // Returns the number of pins that are contained in this workspace (this is
    // actually the largest pin number that is used, there can be gaps in the
    // pin usage).
    // -------------------------------------------------------------------------
    int GetNumPins () const; //inline

    // -------------------------------------------------------------------------
    //. return true if the workspace is being used to store instrument specific
    //  data.
    // -------------------------------------------------------------------------
    bool ContainsTSData() { return ContainsTSDataObjs; }

    // -------------------------------------------------------------------------
    // Returns the number of blocks of vector data that are contained by this
    // workspace (Each block can have upto 1024 vectors, there may be less, if
    // the block is the last block, or if the block has been split because of
    // inserting vectors).
    // -------------------------------------------------------------------------
    int GetNumBlocks () const; //inline

    // -------------------------------------------------------------------------
    //  Updates the value for Num_blocks based on the largest defined vector_offset.
    //  This method should only be used for patterns that are created on-line. It
    //  is called by SetUpWorkSpaceOrFile when some part of the pattern is being
    //  loaded and the epf file does not yet exist.
    // -------------------------------------------------------------------------
    void UpdateNumBlocks(); //inline

    // -------------------------------------------------------------------------
    // Returns the mode that this workspace is in (Sequential -> used for compiling
    // and translating patterns) and Random -> used for editing patterns).
    // -------------------------------------------------------------------------
    int GetWorkSpaceMode() const; //inline

    // -------------------------------------------------------------------------
    // Get the open mode for the flex file that this workpsace is associated with.
    // -------------------------------------------------------------------------
    EVf_OpenMode GetFileOpenMode(); // inline

    // -------------------------------------------------------------------------
    // Set the open mode for the flex file that this workpsace is associated with.
    // The modes are Create, ReadOnly and Update as defined by EVf_OpenMode.
    // -------------------------------------------------------------------------
    void SetFileOpenMode(EVf_OpenMode file_mode); // inline

    // -------------------------------------------------------------------------
    // Sets the file name for the flex file that is associated with this workspace.
    // -------------------------------------------------------------------------
    void SetFileName(const char* file_name); // inline

    // -------------------------------------------------------------------------
    // Sets the Path for the flex file that is associated with this workspace.
    // -------------------------------------------------------------------------
    void SetFilePath( const char* path);          // inline

    // -------------------------------------------------------------------------
    // Returns the number of vectors contained in this workspace.
    // This just returns the number of vectors if this is used durring
    // pattern decompile.
    // -------------------------------------------------------------------------
    int GetNumVectors() const; //inline

    // -------------------------------------------------------------------------
    // Caculates and returns the number of vectors contained in this workspace.
    // -------------------------------------------------------------------------
    int GetNumVectorsI() const;

    // -------------------------------------------------------------------------
    // Returns number of last vector written to. This is used in Sequential mode
    // to determine the number of vectors in the pattern.
    // -------------------------------------------------------------------------
    int GetCurrentVector() const { return CurrentVector; }

    // -------------------------------------------------------------------------
    // Select the specified component type to be part of this workspace. This
    // is done before calling any of the read methods (if the component has
    // not been selected it will not be read into the workspace).
    // -------------------------------------------------------------------------
    void SelectVectorComponent (WSVectorComponent component_type);

    // -------------------------------------------------------------------------
    // Deselect the specified component type so it will not be read into
    // the workspace (this does not affect the data that is already in the
    // workspace.
    // -------------------------------------------------------------------------
    void DeselectVectorComponent (WSVectorComponent component_type);
    // -------------------------------------------------------------------------
    // Deselects all the components for this work space 
    // -------------------------------------------------------------------------
    void DeselectAllVectorComponents ();

    // -------------------------------------------------------------------------
    // Returns the specified level data for the specified vector and pin. Also
    // scan_cell is return TRUE if this cell is a scan cellid. If scan_element_num
    // and this is a scan vector, the cell returned will be the scan_element_num
    // bit of the scan chain.
    // -------------------------------------------------------------------------
    int GetLevelData (int vector_number, 
              int pin, 
              int *scan_cell, 
              int scan_element_num = -1,
              WSVectorComponent data = EV_VECTOR_LEVELS);

    // -------------------------------------------------------------------------
    // Returns the levels data (cellid per pin is returned for
    // Fusion tester) for all pins on the specified vector in the 
    // VectorLevelsData container object (levels_data). The return value is
    // the status; 0-> ok, non-zero->error.
    // -------------------------------------------------------------------------
    int GetLevelsData(int vector_number, VectorLevelsData &levels_data, bool user_vector = true);

    // -------------------------------------------------------------------------
    // Returns an array of cellids for a given pin and workspace block
    // The offset and size of vectors is also returned in the offset and size
    // arguments.
    // -------------------------------------------------------------------------

    int16* GetPinVectorBlock(int block_num, int pin, int &offset, int &size);


    // -------------------------------------------------------------------------
    // Change the levels data(cellids per pin for Fusion) in 
    // the workspace for the specified vector to the contents of the the 
    // VectorLevelsData container object (levels_data).The return value is 
    // the status; 0-> ok, non-zero->error.
    // -------------------------------------------------------------------------
    int SetLevelsData (int vector_number, const VectorLevelsData &levels_data, bool user_vector = true);

    // -------------------------------------------------------------------------
    // Return the cellid of the scan vector at the speicified scan block and
    // scan_entry_index, and scanBit. Returns the 2 bit value for the specified
    // scan cellid. Returns -1 if there was an error.
    // -------------------------------------------------------------------------
    int GetScanCellId(int pin,
		      int scan_block,
		      int scan_entry_index,
		      int scanBit);


    // -------------------------------------------------------------------------
    // Return the contents of the scan chain for the specified scan_block and
    // scan_entry_index. The data will be written into the scan_data parameter.
    // Returns true if there are no errors, and false if an error occured.
    // -------------------------------------------------------------------------
    bool GetScanData(int scan_block,
		    int scan_entry_index,
		    EVP_PerPinVecData& scan_data);

    // -------------------------------------------------------------------------
    // Returns the scan offsets array for the specifed block number.
    // -------------------------------------------------------------------------
    int64* GetScanOffsetsBlock(int block_num, int &offset, int &num_vectors);

    // -------------------------------------------------------------------------
    // Returns the scan offsets array for the specifed block number.
    // -------------------------------------------------------------------------
    int GetBlockStartOffset(int block_num);



  //==========================================================================================
  //==========================================================================================

    // -------------------------------------------------------------------------
    // Returns the offset of the last vector in the block. (inline)
    // -------------------------------------------------------------------------
    int GetLastVectorInBlock(int block_num);


    // -------------------------------------------------------------------------
    // Modify the data for the speicified scan chain in the Workspace. This writes
    // the entire scan chain, for all scan pins into one or more workspace blocks.
    // This method is only valid if the DataType == EV_WS_SCAN_VEC.
    // -------------------------------------------------------------------------
    bool SetScanData (EV_Pgid scan_pins, 
		      EVP_PerPinVecData& scan_data, 
		      int scan_chain_len, 
		      int& scan_block, 
		      int& entry_index);


    // -------------------------------------------------------------------------
    // Set the ScanOffset information for at scan vector.
    // -------------------------------------------------------------------------
    void SetScanOffsetData (int vector_number,  int64 scanOffsetData);

    // -------------------------------------------------------------------------
    // Set the Background Index bits for the vector in the scan offset block
    // -------------------------------------------------------------------------
    int SetBackgroundIndex (int vector_number, int background_index);

    // -------------------------------------------------------------------------
    // Returns the labels information for the specified vector in the 
    // VectorLabelsData container object (labels_data).The return value is 
    // the status; 0-> ok, non-zero->error.
    // -------------------------------------------------------------------------
    int GetLabelsData (int vector_number, VectorLabelsData &labels_data) ;

    // -------------------------------------------------------------------------
    // Modified the labels for the specified vector. The return value is the 
    // status; 0-> ok, non-zero->error.
    // -------------------------------------------------------------------------
    int SetLabelsData (int vector_number, const VectorLabelsData &labels_info);

    // -------------------------------------------------------------------------
    // Remove the labels at the specified vector.
    // -------------------------------------------------------------------------
    void RemoveLabelsData (int vector_number);
        
    // -------------------------------------------------------------------------
    // Returns the comments at the specified vector in the VectorCommentData
    // container object. The return value is the status; 0-> ok, non-zero->error
    // -------------------------------------------------------------------------
    int GetCommentData(int vector_number, VectorCommentData &comment_data) ;

    // -------------------------------------------------------------------------
    // Modify the comment data for the specified vector. The return value is the 
    // status; 0-> ok, non-zero->error
    // -------------------------------------------------------------------------
    int SetCommentData (int vector_number, const VectorCommentData &comment);

    // -------------------------------------------------------------------------
    // Remove the comments at the specified vector.
    // -------------------------------------------------------------------------
    void RemoveCommentData (int vector_number);

    // -------------------------------------------------------------------------
    // Returns the micro-instruction id for the specified vector.
    // -------------------------------------------------------------------------
    int GetMicroInstId (int vector_number) ;

    // -------------------------------------------------------------------------
    // Set the micro-instruction id for the specified vector. The return value 
    // is the status; 0-> ok, non-zero->error
    // -------------------------------------------------------------------------
    int SetMicroInstId (int vector_number, int micro_inst_id);

    // -------------------------------------------------------------------------
    // Remove the micro-instruction id for the specified vector (nop the vector)
    // -------------------------------------------------------------------------
    void RemoveMicroInstId (int vector_number);

    // -------------------------------------------------------------------------
    //  Retrieve an array of micro instructions for the block.
    // -------------------------------------------------------------------------
    int* GetMicroInstBlockData (int block_num, int &offset, int& num_vecs);

    // -------------------------------------------------------------------------
    //  Retrieve an array of ID Numbers from for the block.
    // -------------------------------------------------------------------------
    int* GetIdNumberBlockData (int block_num, int &offset, int& num_vecs);

    // -------------------------------------------------------------------------
    // Get the Id number of the specified vector. The ID number is a general
    // purpose handle for the vector in the Fusion tester this number is the vector id).
    // ------------------------------------------------------------------------
    int GetIdNumber (int vector_number, boolean DoPartial = FALSE);

    // -------------------------------------------------------------------------
    // Set the id number for the specified vector. The return value is the 
    // status; 0-> ok, non-zero->error
    // -------------------------------------------------------------------------
    int SetIdNumber (int vector_number, int id_number);

    // get the Direction Id for this vector.
    int GetDirId(int vector_number, std::vector<int>& dir_ids) const;

    // get the array of pattern direction data for this vector
    int GetDirIdArray(int block_num, std::vector<unsigned int> &data_array) const;

    // store the the EVP_IdDir object for this vector
    int SetDirId(int vector_number, const std::vector<int>& dir_ids);

    WSBlockFileChangeType  GetFileChangeFlag(int block_number);

    WSBlockTesterChangeType  GetTesterChangeFlag(int block_number);


    //============================================================================================
    // The following methods are used only when the work space is in SEQUENTIAL mode
    //============================================================================================

    // -------------------------------------------------------------------------
    // Returns TRUE if the workpace needs the be written to the file. This occurs
    // when the block_size specified is >= VectorsPerBlock. This method 
    // is used only when the  work space is in SEQUENTIAL mode.
    // -------------------------------------------------------------------------
    int FlushBlock (int block_size);
    

    // -------------------------------------------------------------------------
    // Cleans the data for the current block (removes labels, comments, reinitializes
    // micro-instructions to prepare for the next block. This method is used only 
    // when the work space is in  SEQUENTIAL mode.
    // -------------------------------------------------------------------------
    void CleanBlock (int locator_index);

    // -------------------------------------------------------------------------
    // Moves the internal pointers in the workspace that point to the workpace
    // data to prepare to work on the next block of the workspace (even though
    // we are reusing the same memory).This method is used only when the work space is in 
    // SEQUENTIAL mode.
    // -------------------------------------------------------------------------
    void MoveBlock (int from_index, int to_index);

    // -------------------------------------------------------------------------
    // Modified the vector_offsets data structure to make it think a new block 
    // has been inserted. This method is used only when the work space is in 
    // SEQUENTIAL mode.
    // -------------------------------------------------------------------------
    boolean AllocateBlock (int block_index);    

    // -------------------------------------------------------------------------
    // Calls AllocateBlock and MoveBlock to prepare the workspace to write data
    // into a new block. This method is used only when the work space is in 
    // SEQUENTIAL mode.
    // -------------------------------------------------------------------------
    void AllocateBlockData();

    // -------------------------------------------------------------------------
    // Write the workspace block to the ws_toc passed in. This is used by
    // WriteWSBlock and WriteScanBlock to flush the data to the file and to
    // prepare for the next block (CurrentBlock is incremented, and BlockAllocated
    // is set to false).
    // -------------------------------------------------------------------------
    bool WriteBlock();


    //-------------------------------------------------------------------------------------------------------
    // Returns TRUE if this block is allocated.
    //-------------------------------------------------------------------------------------------------------
    bool IsBlockAllocated() const { return BlockAllocated; }
  


    // -------------------------------------------------------------------------
    // Write the current normal workspace block data to the file, and updates 
    // the block data to prepare for the next block
    // -------------------------------------------------------------------------
    bool WriteWSBlock();

    // -------------------------------------------------------------------------
    // Write the current ScanBlock to the file, and updates the block data to
    // prepare for the scan block.
    // -------------------------------------------------------------------------
    bool WriteScanBlock();

    //============================================================================================
    // End of Sequential mode only methods
    //============================================================================================
  
    // -------------------------------------------------------------------------
    // Creates vectors (num_vectors) using the specified default_wid (D50). This
    // Is only called by the pattern tool to create a pattern.
    // -------------------------------------------------------------------------
    int CreateVector(int default_wid, int num_vectors = 1);

    // -------------------------------------------------------------------------
    // Inserts the specified number of vectors starting at vector number.
    // The return value is the status; 0-> ok, non-zero ->error.
    // -------------------------------------------------------------------------
    int InsertVector(int vector_number, int num_vectors = 1);

    // -------------------------------------------------------------------------
    // Removes the specified number of vectors starting at vector number.
    // The return value is the status; 0-> ok, non-zero ->error.
    // -------------------------------------------------------------------------
    int DeleteVector(int vector_number, int num_vectors, int& invalid_vecs_removed);

    // -------------------------------------------------------------------------
    // Disable Caching the data for Sequential mode. This should not be used
    // unless you really know what you are doing.
    // -------------------------------------------------------------------------
    void DisableCache();

#if !defined(STAND_ALONE)  
    // -------------------------------------------------------------------------
    // Displays the debug dump of the pattern workspace object.
    // -------------------------------------------------------------------------
    void DebugDump (FILE *file=stderr, int indent=0) const;

    // -------------------------------------------------------------------------
    // Set the flag that tells PatternLV this workspace is not removable.
    // -------------------------------------------------------------------------
    void MakeRemovableWSPermanent() { WorkSpaceRemovable = FALSE; }


#if defined(PHASE_EXEC_LIB)
    //-------------------------------------------------------------------------------------------------------
    // Return an array of Scan vector info, containing source location, chain size and offset in the vector data.
    //-------------------------------------------------------------------------------------------------------
    std::vector<UTL_ScanLoadSupportData> GetScanBlockInfo(int block_index);
#endif // defined(PHASE_EXEC_LIB)


#endif // !defined(STAND_ALONE)  

    // -------------------------------------------------------------------------
    // Reads a block of vector data into the workspace from the flex file (only 
    // the components selected by the workspace will be read in). The return
    // status will be 0 on success, and non zero if there was an error.
    // -------------------------------------------------------------------------
    int ReadVectorBlock (int block_index, VectorOffsetData *vector_block);
    // -------------------------------------------------------------------------
    // Returns TRUE if the workspace has been modified since the last time
    // it was written to the file.
    // -------------------------------------------------------------------------
    int FileUpdateRequired();

    // -------------------------------------------------------------------------
    // Writes the contents of the workspace to the flex file. The return value 
    // is the status; 0-> ok, non-zero ->error.
    // -------------------------------------------------------------------------
    int UpdateFile(EVf_FlexToc *vds_toc, const TSLabelData* label_table, 
           int update_setup_data = TRUE);
    
    // -------------------------------------------------------------------------
    // Returns TRUE if this workspace is a removable workspace. A removable 
    // Workspace is one that is created by system software that uses the pattern
    // services to access pattern components (for the DNT the WaveformCompiler
    // needs the VectorId information for the pattern, this causes a Workspace
    // to be created that only contains the VectorId data, This workspace will be
    // removed when more space is needed (the test program object keeps track
    // of the removable workspaces).
    // -------------------------------------------------------------------------
    int WSRemovable() const;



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
  int GetTransitionLocation (int block, int pin, int from_cell, int to_cell, int16& cellid);

  //-------------------------------------------------------------------------------------------------------
  // Returns the vector number of the first vector in the block (inline)
  //-------------------------------------------------------------------------------------------------------
  int GetBlockStartLocation (int block);

  // -------------------------------------------------------------------------
  // -------------------------------------------------------------------------
  // Returns True if the PatternType is UTL_SCAN_PAT
  // -------------------------------------------------------------------------
  bool IsScanPattern() const;

  // -------------------------------------------------------------------------
  // Enable caching data for pattern decompile speedup.
  // -------------------------------------------------------------------------
  void EnablePatternDecompileCache(int start_vector, int all_vectors = FALSE);

  // -------------------------------------------------------------------------
  // Disables caching data for pattern decompile speedup.
  // -------------------------------------------------------------------------
  void DisablePatternDecompileCache();

  // -------------------------------------------------------------------------
  // Initialize decompile process for a vector (caches locator index and
  // block pointer), if DecompileCache is enabled).
  // -------------------------------------------------------------------------
  void InitVectorDecompile(int vector_number);


  // -------------------------------------------------------------------------
  // Allocate size bytes of memory for the index GlobalInstrumentData.
  // It also defines the compression mode (EVf_WriteMode) to use for instrument data.
  // If the memory was allocated for the index, it gets resized to the new size.
  // Note: Use GetGlobalInstrumentData(index) to get the data blob.
  //       Use GetGlobalInstrumentDataSize(index) to get the size of data blob.
  //       Use GetGlobalInstrumentDataMode(index) to get the compression mode of data blob.
  // Returns false, for invalid data index or size.
  // -------------------------------------------------------------------------
  bool AllocateGlobalInstrumentData(int index, int size, int mode);

  // -------------------------------------------------------------------------
  // Return instrument specific global data blob for the given data index.
  // Caller is responsible for providing large enought buffer to store the global data blob information.
  // Note: Normally called after AllocateGlobalInstrumentData(index, size, mode).
  // -------------------------------------------------------------------------
  int GetGlobalInstrumentData(int tsDataIndex, void* buffer, int buffer_size, bool compressData) const;

  // -------------------------------------------------------------------------
  // This method copies the data in the buffer into the specified GlobalInstrumentData.
  // The GlobalInstrumentData has to be allocated and be big enough to contain the
  // specified buffer. The return status will be true on success and false if there
  // is an error.
  // -------------------------------------------------------------------------
  bool SetGlobalInstrumentData(int tsDataIndex, void* buffer, int buffer_size);
  // -------------------------------------------------------------------------
  // Allocate size bytes of memory for the index BlockInstrumentData for a block.
  // It also defines the compression mode (EVf_WriteMode) to use for the BlockInstrumentData.
  // If the memory was allocated for the index, it gets resized to the new size.
  // Note: Use GetBlockInstrumentData(block, index) to get the data blob.
  //       Use GetBlockInstrumentDataSize(block, index) to get the size of data blob.
  //       Use GetBlockInstrumentDataMode(block, index) to get the compression mode of data blob.
  // Returns false, for invalid block number or data index or size.
  // -------------------------------------------------------------------------
  bool AllocateBlockInstrumentData(int block, int index, int size, int mode);

  // -------------------------------------------------------------------------
  // This method return BlockInstrumentData blob for the given block number and data index.
  // Caller is responsible for providing large enought buffer to store the block data blob information.
  // The compressData flag identifies whether the blob data should be returned in LTXC proprietary zip format or uncompressed.
  // Returns the number of data (bytes) returned in the buffer.
  // Returns -1 (as error), for invalid block number or data index or buffer_size.
  // Note: Normally called after AllocateBlockInstrumentData(block, index, size, mode).
  // -------------------------------------------------------------------------
  int GetBlockInstrumentData(int block, int index, void* buffer, int buffer_size, bool compressData) const;


  // -------------------------------------------------------------------------
  // This method copies the data in the buffer into the specified BlockInstrumentData.
  // The BlockInstrumentData has to be allocated and be big enough to contain the
  // specified buffer. The return status will be true on success and false if there
  // is an error.
  // -------------------------------------------------------------------------
  bool SetBlockInstrumentData(int block, int index, void* buffer, int buffer_size);

  // access to read the EVP_IdGWID values
  int GetGWID(int vector_number, std::vector<int>& gwids) const;
  int GetGWIDArray(int block_num, std::vector<unsigned int> &data_array) const;
  // access to write the EVP_IdGWID values
  int SetGWID(int vector_number, const std::vector<int>& gwids);

  // access to read the EVP_PSELId values
  int GetPSelNumber(int vector_number, std::vector<unsigned int>& psel_ids) const;
  int GetPSelIdArray(int block_num, std::vector<unsigned int> &data_array) const;
  // access to write the EVP_PSELId values
  int SetPSelNumber(int vector_number, const std::vector<unsigned int>& psel_ids);


  // -------------------------------------------------------------------------
  // Returns the WSScanDefintion record which contains the ScanLength, ScanBlock
  // where that scan chain is, and the ScanBlockEntryRecIndex for the begining
  // of the scan chain.  This is valid when the DataType for the workspace is 
  // EV_WS_SCAN_VEC. In SequentialMode the scan_def_index be set to -1 (default)
  // this will cause the method to get the scan_def_index from the ScanDefinitionIndex 
  // data member, and it will increment ScanDefinitionIndex after it is used to 
  // prepare for the next scan definition.
  // -------------------------------------------------------------------------
  WSScanDefinition& GetScanDefintion(int block_num, int scan_def_index = -1);

  // -------------------------------------------------------------------------
  // returns the ScanDefinitionIndex for the scan vector at the specified 
  // vector_offset.  If the vector is not a scan vector -1 will be returned.
  // -------------------------------------------------------------------------
  int GetScanDefinitionIndex(int vector_offset);

  // -------------------------------------------------------------------------
  // returns the current ScanDefinitionIndex value, this is used in sequential
  // mode when compiling/translating the pattern.
  // -------------------------------------------------------------------------
    int GetScanDefinitionIndex() const { return ScanDefinitionIndex; }


  // -------------------------------------------------------------------------
  //  Returns the number of ScanBlockEntries. 
  //  Th is method is only valid when the DataType for the workspace is
  //  EV_WS_SCAN_VEC.
  // -------------------------------------------------------------------------
  int GetNumScanBlockEntries(int block_num) const;
  // -------------------------------------------------------------------------
  // Returns the ScanBlockEntry record for the specified index.
  // -------------------------------------------------------------------------
  WSScanBlockEntry& GetScanBlockEntry(int block_num, int scan_entry_index);

  // -------------------------------------------------------------------------
  // Returns the DataRatio for the current workspace
  // -------------------------------------------------------------------------
  int GetDataRatio() const;

  // -------------------------------------------------------------------------
  // Modify the DataRatio vector data for the specified pins in the Workspace.
  // -------------------------------------------------------------------------
  bool SetDataRatioVectorData (int vector_number, const EVP_PerPinVecData& vec_data);

  // -------------------------------------------------------------------------
  // Return the DataRatio vector data for the specified pins from the Workspace.
  // -------------------------------------------------------------------------
  bool GetDataRatioVectorData (int vector_number, EVP_PerPinVecData& vec_data);

  // Get/Set APIs for Domain GWID data
  int SetDomainGWID(int vector_number, int data_id);
  int GetDomainGWID(int vector_number) const;
  int GetDomainGWIDArray(int block_num, std::vector<unsigned int> &data_array) const;

  // Get/Set APIs for Domain Pattern Select data
  int SetDomainPSelId(int vector_number, int data_id);
  int GetDomainPSelId(int vector_number) const;
  int GetDomainPSelArray(int block_num, std::vector<unsigned int> &data_array) const;

  // Get/Set APIs for Domain Direction Id data
  int SetDomainDirId(int vector_number, int data_id);
  int GetDomainDirId(int vector_number) const;
  int GetDomainDirIdArray(int block_num, std::vector<unsigned int> &data_array) const;
};



inline VectorOffsetArray *WSVectorDataStorage::GetOffsetArray() 
{ return &vector_offsets; } 
inline const VectorOffsetArray *WSVectorDataStorage::GetOffsetArray() const 
{ return &vector_offsets; } 
inline void WSVectorDataStorage::IncrementUsageCount()
{ UsageCount++; }
inline void WSVectorDataStorage::DecrementUsageCount()
{ UsageCount--; }
inline int WSVectorDataStorage::GetUsageCount () const 
{ return UsageCount; }
inline int WSVectorDataStorage::GetNumPins () const 
{ return Num_pins; }
inline int WSVectorDataStorage::GetNumBlocks () const 
{ return Num_blocks; }
inline void WSVectorDataStorage::UpdateNumBlocks () 
{ Num_blocks = vector_offsets.LargestDefined() +1; }
inline int WSVectorDataStorage::ComponentUsed (WSVectorComponent type) const
{ return (vector_offsets.VectorComponentSelected(type)); }
inline int WSVectorDataStorage::BlockPagedIn (WSVectorComponent type, int locator_index) const
{ return vector_offsets[locator_index]->BlockPagedIn(type); }
inline EVf_OpenMode WSVectorDataStorage::GetFileOpenMode() 
{ return file_open_mode; } 
inline void WSVectorDataStorage::SetFileOpenMode(EVf_OpenMode file_mode) 
{ file_open_mode = file_mode; } 
inline void WSVectorDataStorage::SetFilePath(const char* path) 
{ Path_name.strcpy(path, BASE_SHMINFO); }
inline void WSVectorDataStorage::SetFileName(const char* filename) 
{ File_name.strcpy(filename, BASE_SHMINFO); }
inline int WSVectorDataStorage::WSRemovable() const
{ return WorkSpaceRemovable; }
inline int WSVectorDataStorage::GetBlockStartLocation(int block)
{ return vector_offsets[block]->get_vo_offset(); }
inline int WSVectorDataStorage::GetLocatorArrayIndex (int vector_number) const
{  return  (work_space_mode == EV_WS_SEQUENTIAL || DecompileCacheEnabled) ? CurrentBlockNum : GetLocatorIndex(vector_number); }
inline int WSVectorDataStorage::GetNumVectors() const
{ return  (DecompileCacheEnabled) ? PatternSize : GetNumVectorsI(); }

inline int WSVectorDataStorage::GetLastVectorInBlock(int block_num)
{ int offset, num_vectors;
GetScanOffsetsBlock(block_num, offset, num_vectors);
return offset+ num_vectors -1;
}


#endif /* WSVectorDataStorage.hxx */





