#ifndef WSFILE_INTERFACES_HXX
#define WSFILE_INTERFACES_HXX
    

/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

   Module:
      WSFileInterfaces.hxx

   Created:
      6/14/93

   Purpose:

 	This file contains the classes used to interface the work space data
	to a flex file.

   History:
      4/6/93     GLT   Created.

 ***************************************************************************/

#include <stdio.h>
#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#endif

#if !defined(SAC_PGID_HXX)
#endif

#else
// The object is to be build for use in shared memory


#ifndef PRIMITIVES_H
#endif

#ifndef TR_TYPEDEFS
#endif

#endif // defined(STAND_ALONE)


#ifndef WSVECTOR_DATA_STORAGE_HXX
#endif

#ifndef WSVECTOR_DATA_OBJECTS_HXX
#endif

#ifndef WSVECTOR_DATA_CONTAINERS_HXX
#include <WSVectorDataContainers.hxx>
#if 0
#endif
#endif

#ifndef PATTERNLV_LABELS_HXX
#endif

#ifndef EV_FLEXFILE_HXX
#endif


// Do not move to 1 - skip and move to 2 when changing to avoid messing up 
// loads of files compiled with version = 1 which was used for FLAG_CPU, briefly.
#define INDIRECT_DATA_CURRENT_VERSION 2


#if !defined(PATTERN_READER)

/*************************************************************************
            WSFileVdsSetupData
    Class to read and write a block of data to setup the VectorDataStorage
 *************************************************************************/
class WSFileVdsSetupData : public EVf_Section {
  private:
    VectorOffsetArray     *vector_offsets;
    int             num_blocks;
    char            version[VERSION_LEN];
    int             VectorsPerBlock;

    WSFileVdsSetupData(const WSFileVdsSetupData &obj);
    WSFileVdsSetupData &operator=(const WSFileVdsSetupData &obj);

  public:
    WSFileVdsSetupData(int number_blocks, VectorOffsetArray *sizes, const char *ver);
    WSFileVdsSetupData(VectorOffsetArray *sizes, int vector_per_block);
    virtual ~WSFileVdsSetupData ();
    int GetNumBlocks() const { return num_blocks; }
    const char *GetVersion() const { return version; }
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};

/*************************************************************************
            WSFileScanBlockData
    Class to read and write the scan information for each block of the
    pattern. This information includes the scan offsets and the scan block
    size.
 *************************************************************************/
class WSFileScanBlockData : public EVf_Section {
  private:
    int                num_blocks;
    VectorOffsetArray *vector_offsets;
    bool               ContainsScanOffsets;

    WSFileScanBlockData(const WSFileScanBlockData &obj);
    WSFileScanBlockData &operator=(const WSFileScanBlockData &obj);

  public:
    WSFileScanBlockData(int number_blocks, VectorOffsetArray *sizes, bool containsScanOffsets);
    WSFileScanBlockData(VectorOffsetArray *sizes, bool containsScanOffsets);
    virtual ~WSFileScanBlockData ();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


/*************************************************************************
            WSFileLabelsBlock
	Class to read and write a block of Labels pin data via the flex file
 *************************************************************************/
class WSFileLabelsBlock : public EVf_Section {
  private:
    int num_vectors;
    WSLabelsDataArray *vda;
    TSLabelData* label_table;
    int num_labels_in_block;

    WSFileLabelsBlock(const WSFileLabelsBlock &obj);
    WSFileLabelsBlock &operator=(const WSFileLabelsBlock &obj);

  public:
    WSFileLabelsBlock(int number_vectors, WSLabelsDataArray *array_data, const TSLabelData* labels);
    WSFileLabelsBlock (WSLabelsDataArray *array_data);
    virtual ~WSFileLabelsBlock () {}
    int GetNumLabelsInBlock()  { return num_labels_in_block; }
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


#else



/*************************************************************************
            WSFileVdsSetupData
    Class to read and write a block of data to setup the VectorDataStorage
 *************************************************************************/
class WSFileVdsSetupData : public EVf_Section {
  private:
    std::vector<int>* blockSizes;

  public:
    WSFileVdsSetupData(std::vector<int>* block_sizes);
    virtual ~WSFileVdsSetupData () {}
    int FlexRead();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}
};


/*************************************************************************
            WSFileLabelsBlock
	Class to read and write a block of Labels pin data via the flex file
 *************************************************************************/
class WSFileLabelsBlock : public EVf_Section {
  private:
    int* objCksum;

  public:
    WSFileLabelsBlock(int* obj_cksum);
    virtual ~WSFileLabelsBlock () {}
    int FlexRead();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const {}
};



#endif


#if !defined(PATTERN_READER)


/*************************************************************************
     WSFileLevelsPinBlock  (DNT testers )
     Class to read and write a block of Cellids for a pin to the flex file
     or the .epf file.
 *************************************************************************/
class WSFileNTLevelsPinBlock : public EVf_Section {
  private:
    int num_vectors;
    WSLevelsPinContainer& vector_data;
    const IntArray* lcellid_to_cellid;

    WSFileNTLevelsPinBlock(const WSFileNTLevelsPinBlock &obj);
    WSFileNTLevelsPinBlock &operator=(const WSFileNTLevelsPinBlock &obj);

  public:

    //-------------------------------------------------------------------------------------------
    // Constructor for writing the DNT (Vx250) levels data to the .epf or flex file from envsion.
    //-------------------------------------------------------------------------------------------
    WSFileNTLevelsPinBlock(EVf_Section_ID id, EVf_WriteMode wrmode, int number_vectors, WSLevelsPinContainer& vec_data,
			   const IntArray* lcelltocell);

    //-------------------------------------------------------------------------------------------
    // Constructor for reading the DNT (Vx250) levels data from the .flex file or .epf file
    // If lcelltocell is NULL, the method will read from the .flex file (cellids in the workspace
    // are pattern group cell ids). If the lcelltocell is not null, it will contain the lookup
    // to convert between local cells (cellsid relative to the pattern) and pattern group cellids.
    // The .epf files contain local cellids, the work space will contain pattern group cellids.
    //-------------------------------------------------------------------------------------------
    WSFileNTLevelsPinBlock (EVf_Section_ID id, EVf_WriteMode wrmode, WSLevelsPinContainer& vec_data, const IntArray* lcelltocell = NULL);


    virtual ~WSFileNTLevelsPinBlock ();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE* file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


/*************************************************************************
            WSFileCommentBlock
    Class to read and write a block of Comment pin data via the flex file
 *************************************************************************/
class WSFileCommentBlock : public EVf_Section {
  private:
    int num_vectors;
    WSCommentDataArray *vda;
    int total_comment_size;

    WSFileCommentBlock(const WSFileCommentBlock &obj);
    WSFileCommentBlock &operator=(const WSFileCommentBlock &obj);

  public:
    WSFileCommentBlock(int number_vectors, WSCommentDataArray *array_data);
    WSFileCommentBlock (WSCommentDataArray *array_data);
    virtual ~WSFileCommentBlock ();
    int GetTotalCommentSize() { return total_comment_size; }
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


/*************************************************************************
            WSFileMicroInstBlock
    Class to read and write a block of MicroInst pin data via the flex file
 *************************************************************************/
class WSFileMicroInstBlock : public EVf_Section {
  private:
    int num_vectors;
    VectorDataArray *vda;

    WSFileMicroInstBlock(const WSFileMicroInstBlock &obj);
    WSFileMicroInstBlock &operator=(const WSFileMicroInstBlock &obj);

  public:
    WSFileMicroInstBlock(int number_vectors, VectorDataArray *array_data);
    WSFileMicroInstBlock (VectorDataArray *array_data);
    virtual ~WSFileMicroInstBlock ();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};

/*************************************************************************
            WSFileWidNumBlock
    Class to read and write a block of WidNum pin data via the flex file
 *************************************************************************/
class WSFileWidNumBlock : public EVf_Section {
private:
    int num_vectors;
    VectorDataArray *vda;
    const IntArray* lvectorid_to_gvectorid;
    PatternLV* patternlv;
    EVP_PatternGroup* pattern_group;
    static int debug;

    WSFileWidNumBlock(const WSFileWidNumBlock &obj);
    WSFileWidNumBlock &operator=(const WSFileWidNumBlock &obj);

public:

  // ------------------------------------------------------------------------
  // Constructor to write the Id numbers (vectorids) to the  .epf file.
  // The patlv be NULL when writing to the  .efp file from the StandAlone Compiler. 
  // If the patlv parameter is not null, the it will be used to convert between
  // global vectorids and local vectorids. The file contains local vectorids and 
  // the workspace contains global vectorids.
  // ------------------------------------------------------------------------
    WSFileWidNumBlock(int number_vectors, const VectorDataArray *array_data);

  // ------------------------------------------------------------------------
  // Constructor to read the Id numbers (vectorids) from the .flex or .epf file.
  // The lvectorid_to_vectorid will be NULL when reading to the .flex file
  // or a .efp file from the StandAlone Compiler. If the lvectorid_to_vectorid
  // is not null it will contain a local to global lookup for the vector ids.
  // The file contains local vectorids and the workspace contains global 
  // vectorids.
  // ------------------------------------------------------------------------
    WSFileWidNumBlock (VectorDataArray *array_data, 
		       const IntArray* lvectorid_to_vectorid);
    virtual ~WSFileWidNumBlock ();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};

/*************************************************************************
            WSFileDirBlock
    Class to read and write a block of Dir pin data via the flex file
 *************************************************************************/
class WSFileDirBlock : public EVf_Section {
public:
    // ------------------------------------------------------------------------
    // Constructor to read the Id numbers (direction ids) from the .upf file.
    // ------------------------------------------------------------------------
    WSFileDirBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data);

    // ------------------------------------------------------------------------
    // Constructor to write the Id numbers (direction ids) to the .upf file.
    // ------------------------------------------------------------------------
    WSFileDirBlock(const WSVectorDataStorage* parent, int nvectors, VectorDataArray *array_data);

    virtual ~WSFileDirBlock();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *fp = stdout, unsigned int indent = 0) const;
    const char *Id() const;

private:
    int num_vectors;
    VectorDataArray *vda;
    const WSVectorDataStorage* Parent;
    static int debug;

    WSFileDirBlock(const WSFileDirBlock &);
    WSFileDirBlock &operator = (const WSFileDirBlock &);
};


/*************************************************************************
            WSFileScanLookupData
    Class to read and write the scan information for each block of the
    pattern. This information includes the scan offsets and the scan block
    size.
 *************************************************************************/
class WSFileScanLookupData : public EVf_Section {
  private:
    IntArray* scan_lookups;
    int*       num_lookups;

    WSFileScanLookupData(const WSFileScanLookupData &obj);
    WSFileScanLookupData &operator=(const WSFileScanLookupData &obj);

  public:
    WSFileScanLookupData(IntArray *slookup, int *nlookup);
    virtual ~WSFileScanLookupData ();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};


/*************************************************************************
            WSFileIndirectVectorDataBlock
    Class to read and write a block of IndirectVectorData via the flex file
 *************************************************************************/
class WSFileIndirectVectorDataBlock : public EVf_Section {
  private:
    int num_vectors;
    VectorDataArray *vda;

    WSFileIndirectVectorDataBlock(const WSFileIndirectVectorDataBlock &obj);
    WSFileIndirectVectorDataBlock &operator=(const WSFileIndirectVectorDataBlock &obj);

  public:
    WSFileIndirectVectorDataBlock(int number_vectors, VectorDataArray *array_data);
    WSFileIndirectVectorDataBlock (VectorDataArray *array_data);
    virtual ~WSFileIndirectVectorDataBlock ();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};

/*************************************************************************
            WSFileVx250IdBlock
    Class to read and write a Vx250 Id block via the flex file
 *************************************************************************/
class WSFileVx250IdBlock : public EVf_Section {
  private:
    int num_vectors;
    VectorDataArray *vda;
    const IntArray* lvectorid_to_gvectorid;
    PatternLV* patternlv;
    EVP_PatternGroup* pattern_group;

    WSFileVx250IdBlock(const WSFileVx250IdBlock &obj);
    WSFileVx250IdBlock &operator=(const WSFileVx250IdBlock &obj);

  public:



  // ------------------------------------------------------------------------
  // Constructor to write the Id numbers (vectorids) to the .flex file.
  // The pattern group object is used to convert between global vectorids and
  // local vectorids. The file contains local vectorids and the workspace 
  // contains global  vectorids.
  // ------------------------------------------------------------------------
    WSFileVx250IdBlock(int number_vectors, VectorDataArray *array_data,
		       EVP_PatternGroup* pg); 


  // ------------------------------------------------------------------------
  // Constructor to write the Id numbers (vectorids) to the  .epf file.
  // The patlv be NULL when writing to the  .efp file from the StandAlone Compiler. 
  // If the patlv parameter is not null, the it will be used to convert between
  // global vectorids and local vectorids. The file contains local vectorids and 
  // the workspace contains global vectorids.
  // ------------------------------------------------------------------------
    WSFileVx250IdBlock(int number_vectors, VectorDataArray *array_data,
		       PatternLV* patlv); 


  // ------------------------------------------------------------------------
  // Constructor to read the Id numbers (vectorids) from the .flex or .epf file.
  // The lvectorid_to_vectorid will be NULL when reading to the .flex file
  // or a .efp file from the StandAlone Compiler. If the lvectorid_to_vectorid
  // is not null it will contain a local to global lookup for the vector ids.
  // The file contains local vectorids and the workspace contains global 
  // vectorids.
  // ------------------------------------------------------------------------
    WSFileVx250IdBlock (VectorDataArray *array_data, 
			const IntArray* lvectorid_to_vectorid);



    WSFileVx250IdBlock(int number_vectors, VectorDataArray *array_data);
    WSFileVx250IdBlock (VectorDataArray *array_data);
    virtual ~WSFileVx250IdBlock ();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};



// ---------------------------------------------------------------------------
// Class   : WSFileGlobalInstumentData
// Purpose : To read and write global instrument data created by the instrument pattern.
// ---------------------------------------------------------------------------
class WSFileGlobalInstumentData : public EVf_Section {
private:
    IntArray*    global_instr_data_array_size_ptr; // size of instrument GlobalInstrumentDataArray entries in bytes
    IntArray*    global_instr_data_array_mode_ptr; // compression mode of instrument GlobalInstrumentDataArray entries
    static int debug;

    WSFileGlobalInstumentData(); // Default constructor (not supported)
    WSFileGlobalInstumentData(const WSFileGlobalInstumentData& obj); // Copy constructor (not supported)
    WSFileGlobalInstumentData& operator=(const WSFileGlobalInstumentData& obj); // Assignment operator (not supported)

public:

    //-------------------------------------------------------------------------------------------
    // Constructor for writing the Global Instrument Data to the pattern binary file.
    //-------------------------------------------------------------------------------------------
    WSFileGlobalInstumentData(EVf_Section_ID id, const IntArray* GlobalInstrumentDataArraySizePtr, const IntArray* GlobalInstrumentDataArrayModePtr);

    //-------------------------------------------------------------------------------------------
    // Constructor for reading the Global Instrument Data from the pattern binary file.
    //-------------------------------------------------------------------------------------------
    WSFileGlobalInstumentData(EVf_Section_ID id, IntArray* GlobalInstrumentDataArraySizePtr, IntArray* GlobalInstrumentDataArrayModePtr);

    virtual ~WSFileGlobalInstumentData();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE* file=stderr, unsigned int indent=0) const;
    const char* Id() const;
}; // class WSFileGlobalInstumentData


// ---------------------------------------------------------------------------
// Class   : WSFileGlobalInstumentDataBlob
// Purpose : To read and write global instrument data blob created by the instrument pattern.
// ---------------------------------------------------------------------------
class WSFileGlobalInstumentDataBlob : public EVf_Section {
private:
    shmptr* global_instr_data_blob_ptr;      // store global data blob used for instrument pattern translation
    int blob_data_size;                      // size of global data blob
    static int debug;

    WSFileGlobalInstumentDataBlob(); // Default constructor (not supported)
    WSFileGlobalInstumentDataBlob(const WSFileGlobalInstumentDataBlob& obj); // Copy constructor (not supported)
    WSFileGlobalInstumentDataBlob& operator=(const WSFileGlobalInstumentDataBlob& obj); // Assignment operator (not supported)

public:

    //-------------------------------------------------------------------------------------------
    // Constructor for writing the Global Instrument Data Blob to the pattern binary file.
    //-------------------------------------------------------------------------------------------
    WSFileGlobalInstumentDataBlob(EVf_Section_ID id, EVf_WriteMode wrmode, const shmptr* GlobalInstrumentDataBlobPtr, int BlobSize);

    //-------------------------------------------------------------------------------------------
    // Constructor for reading the Global Instrument Data Blob from the pattern binary file.
    //-------------------------------------------------------------------------------------------
    WSFileGlobalInstumentDataBlob(EVf_Section_ID id, EVf_WriteMode wrmode, shmptr* GlobalInstrumentDataBlobPtr, int BlobSize);

    virtual ~WSFileGlobalInstumentDataBlob();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE* file=stderr, unsigned int indent=0) const;
    const char* Id() const;
}; // class WSFileGlobalInstumentDataBlob


// ---------------------------------------------------------------------------
// Class   : WSFileBlockInstumentData
// Purpose : To read and write block instrument data created by the instrument pattern.
// ---------------------------------------------------------------------------
class WSFileBlockInstrumentData : public EVf_Section {
private:
    WSBlockInstrumentDataArray* block_instr_data_array_ptr;      // store block data used for instrument pattern translation
    int TotalBlockSize;
    static int debug;

    WSFileBlockInstrumentData(); // Default constructor (not supported)
    WSFileBlockInstrumentData(const WSFileBlockInstrumentData& obj); // Copy constructor (not supported)
    WSFileBlockInstrumentData& operator=(const WSFileBlockInstrumentData& obj); // Assignment operator (not supported)

public:

    //-------------------------------------------------------------------------------------------
    // Constructor for writing the Block Instrument Data to the pattern binary file.
    //-------------------------------------------------------------------------------------------
    WSFileBlockInstrumentData(EVf_Section_ID id, const WSBlockInstrumentDataArray* BlockInstrumentDataArrayPtr);

    //-------------------------------------------------------------------------------------------
    // Constructor for reading the Block Instrument Data from the pattern binary file.
    //-------------------------------------------------------------------------------------------
    WSFileBlockInstrumentData(EVf_Section_ID id, WSBlockInstrumentDataArray* BlockInstrumentDataArrayPtr);

    virtual ~WSFileBlockInstrumentData();
    int FlexRead();
    int FlexWrite();
    int GetTotalBlockSize();
    void DebugDump(FILE* file=stderr, unsigned int indent=0) const;
    const char* Id() const;
}; // class WSFileBlockInstrumentData


// ---------------------------------------------------------------------------
// Class   : WSFileBlockInstrumentDataBlob
// Purpose : To read and write block instrument data blob created by the instrument pattern.
// ---------------------------------------------------------------------------
class WSFileBlockInstrumentDataBlob : public EVf_Section {
private:
    WSBlockInstrumentDataArray* block_instr_data_array_ptr;      // store block data used for instrument pattern translation
    int blob_index;
    static int debug;

    WSFileBlockInstrumentDataBlob(); // Default constructor (not supported)
    WSFileBlockInstrumentDataBlob(const WSFileBlockInstrumentDataBlob& obj); // Copy constructor (not supported)
    WSFileBlockInstrumentDataBlob& operator=(const WSFileBlockInstrumentDataBlob& obj); // Assignment operator (not supported)

public:

    //-------------------------------------------------------------------------------------------
    // Constructor for writing the Block Instrument Data to the pattern binary file.
    //-------------------------------------------------------------------------------------------
    WSFileBlockInstrumentDataBlob(EVf_Section_ID id, EVf_WriteMode wrmode, const WSBlockInstrumentDataArray* BlockInstrumentDataArrayPtr, int index);

    //-------------------------------------------------------------------------------------------
    // Constructor for reading the Block Instrument Data from the pattern binary file.
    //-------------------------------------------------------------------------------------------
    WSFileBlockInstrumentDataBlob(EVf_Section_ID id, EVf_WriteMode wrmode, WSBlockInstrumentDataArray* BlockInstrumentDataArrayPtr, int index);

    virtual ~WSFileBlockInstrumentDataBlob();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE* file=stderr, unsigned int indent=0) const;
    const char* Id() const;
}; // class WSFileBlockInstrumentDataBlob

/*************************************************************************
            WSFileGwidBlock
    Class to read and write a block of GWID data via the flex file
 *************************************************************************/
class WSFileGwidBlock : public EVf_Section {
private:
    int num_vectors;
    VectorDataArray *vda;
    const WSVectorDataStorage* Parent;
    static int debug;

    WSFileGwidBlock(const WSFileGwidBlock& obj);
    WSFileGwidBlock& operator=(const WSFileGwidBlock& obj);

public:

    // ------------------------------------------------------------------------
    // Constructor to write the GWID numbers to the .flex file.
    // The pattern group object is used to convert between global GWIDs and
    // local GWIDs. The file contains local GWIDs and the workspace
    // contains local GWIDs.
    // ------------------------------------------------------------------------
    WSFileGwidBlock(const WSVectorDataStorage* parent, int number_vectors, VectorDataArray *array_data);

    // ------------------------------------------------------------------------
    // Constructor to read the GWID numbers from the .flex or .epf file.
    // The file contains local GWIDs and the workspace contains local
    // GWIDs.
    // ------------------------------------------------------------------------
    WSFileGwidBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data);

    virtual ~WSFileGwidBlock();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};

/*************************************************************************
            WSFilePSelBlock
    Class to read and write a block of PSEl pin data via the flex file
 *************************************************************************/
class WSFilePSelBlock : public EVf_Section {
private:
    int num_vectors;
    VectorDataArray *vda;
    const WSVectorDataStorage* Parent;
    static int debug;

    WSFilePSelBlock(const WSFilePSelBlock &obj);
    WSFilePSelBlock &operator=(const WSFilePSelBlock &obj);

public:

    // ------------------------------------------------------------------------
    // Constructor to write the PSELId numbers to the .flex file.
    // The pattern group object is used to convert between global PSELIds and
    // local PSELIds. The file contains local PSELIds and the workspace
    // contains local PSELIds.
    // ------------------------------------------------------------------------
    WSFilePSelBlock(const WSVectorDataStorage* parent, int number_vectors, VectorDataArray *array_data);

    // ------------------------------------------------------------------------
    // Constructor to read the PSELIds numbers from the .flex or .epf file.
    // The lpselid_to_pselid will be NULL when reading to the .flex file
    // or a .efp file from the StandAlone Compiler. If the lpselid_to_pselid
    // is not null it will contain a local to global lookup for the PSEL ids.
    // The file contains local PSELIds and the workspace contains local
    // PSELIds.
    // ------------------------------------------------------------------------
    WSFilePSelBlock (const WSVectorDataStorage* parent, VectorDataArray *array_data);

    virtual ~WSFilePSelBlock ();
    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char* Id() const;
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class WSFileDomainGwidBlock
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
class WSFileDomainGwidBlock : public EVf_Section {
public:
    // ------------------------------------------------------------------------
    // Constructor to read the Id numbers (domain gwid) from the .upf file.
    // ------------------------------------------------------------------------
    WSFileDomainGwidBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data);

    // ------------------------------------------------------------------------
    // Constructor to write the Id numbers (domain gwid) to the .upf file.
    // ------------------------------------------------------------------------
    WSFileDomainGwidBlock(const WSVectorDataStorage* parent, int nvectors, VectorDataArray *array_data);

    virtual ~WSFileDomainGwidBlock();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char *Id() const;

private:
    int num_vectors;
    VectorDataArray *vda;
    const WSVectorDataStorage* Parent;
    static int debug;

    WSFileDomainGwidBlock(const WSFileDomainGwidBlock &); // Not implemented
    WSFileDomainGwidBlock &operator = (const WSFileDomainGwidBlock &); // Not implemented
}; // class WSFileDomainGwidBlock

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class WSFileDomainPSelIdBlock
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
class WSFileDomainPSelIdBlock : public EVf_Section {
public:
    // ------------------------------------------------------------------------
    // Constructor to read the Id numbers (domain pattern select ids) from the .upf file.
    // ------------------------------------------------------------------------
    WSFileDomainPSelIdBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data);

    // ------------------------------------------------------------------------
    // Constructor to write the Id numbers (domain pattern select ids) to the .upf file.
    // ------------------------------------------------------------------------
    WSFileDomainPSelIdBlock(const WSVectorDataStorage* parent, int nvectors, VectorDataArray *array_data);

    virtual ~WSFileDomainPSelIdBlock();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char *Id() const;

private:
    int num_vectors;
    VectorDataArray *vda;
    const WSVectorDataStorage* Parent;
    static int debug;

    WSFileDomainPSelIdBlock(const WSFileDomainPSelIdBlock &); // Not implemented
    WSFileDomainPSelIdBlock &operator = (const WSFileDomainPSelIdBlock &); // Not implemented
}; // class WSFileDomainPSelIdBlock

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// class WSFileDomainDirIdBlock
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
class WSFileDomainDirIdBlock : public EVf_Section {
public:
    // ------------------------------------------------------------------------
    // Constructor to read the Id numbers (domain direction ids) from the .upf file.
    // ------------------------------------------------------------------------
    WSFileDomainDirIdBlock(const WSVectorDataStorage* parent, VectorDataArray *array_data);

    // ------------------------------------------------------------------------
    // Constructor to write the Id numbers (domain direction ids) to the .upf file.
    // ------------------------------------------------------------------------
    WSFileDomainDirIdBlock(const WSVectorDataStorage* parent, int nvectors, VectorDataArray *array_data);

    virtual ~WSFileDomainDirIdBlock();

    int FlexRead();
    int FlexWrite();
    void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
    const char *Id() const;

private:
    int num_vectors;
    VectorDataArray *vda;
    const WSVectorDataStorage* Parent;
    static int debug;

    WSFileDomainDirIdBlock(const WSFileDomainDirIdBlock &); // Not implemented
    WSFileDomainDirIdBlock &operator = (const WSFileDomainDirIdBlock &); // Not implemented
}; // class WSFileDomainDirIdBlock

#endif

#endif // !defined(PATTERN_READER)
