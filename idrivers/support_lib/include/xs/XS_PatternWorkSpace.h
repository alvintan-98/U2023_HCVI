//
// Copyright (C) LTX-Credence 2012
//               ALL RIGHTS RESERVED
//
// Module: XS_PatternWorkSpace.h
// Created: Sept 10, 2012
// Description:  This file contains the definition of the XS pattern workspace object
//               which is used for pattern translation.
//


#pragma once

#include <tr_typedefs.h>
#include <vector>
#include <UTLPatternSupport.h>
#include <VirtArray.h>

using namespace std;


namespace XSPatWS {

enum XS_WSDirtyFlags {
    XS_WSCleanBlock =    0x0,
    XS_WSCellsDirty =    0x1,
    XS_WSVectorIdDirty = 0x2,
    XS_WSMicroIdDirty =  0x4,
    XS_WSIndiretDirty =  0x8
};


class XSTestPatBlock {
public:
    XSTestPatBlock();
    ~XSTestPatBlock();

    void* AllocBlockData(int data_index, int size);
    void* GetBlockData(int data_index, int& size);

    void* GetData(int index, int& size) { size = (BlockData[index]).size(); return &((BlockData[index])[0]); }
    int GetNumData() { return BlockData.size(); }

private:
    vector< vector<int> >  BlockData;
};

/*

class XSTestPat {
public:
    XSTestPat();
    ~XSTestPat();

    void* AllocTSData(int tsDataIndex, int size, UTLInstrPatVarSupport::InstrmentControlFlag controlFlag);
    void* GetTSData(int tsDataIndex, UTLInstrPatVarSupport::InstrmentControlFlag& controlFlag, int& size, int& status) const;

    void* AllocTSBlockData(int blockNum, int tsDataIndex, int size, UTLInstrPatVarSupport::InstrmentControlFlag controlFlag);
    void* GetTSBlockData(int blockNum, int tsDataIndex, InstrmentControlFlag& ControlFlag, int& size, int& status) const;
    bool WriteVectorBlock() {return true;}

    int GetNumBlocks() { return TSBlockData.size(); }
    XSTestPatBlock& GetBlockData(int block) { return TSBlockData[block]; }

    int GetNumObjData() { return TSObjData.size(); }
    void* GetObjData(int index, int& size) { size = (TSObjData[index]).size(); return &((TSObjData[index])[0]); }

private:
    vector< vector<int> >  TSObjData;
    vector<XSTestPatBlock> TSBlockData;
};

*/

//----------------------------------------------------------------------------------------
//  virtual memory, fix size array, which points to memory created else where. This object
//  does not create memory or remove any memory it simply contains a pointer to an array
//  which was created by some other object.
//----------------------------------------------------------------------------------------

template <class T> class VRefArray {
 public:

    // constructor
    VRefArray( T default_value, T error_value) : 
	Array(NULL), Length(0), DefaultValue(default_value), ErrorValue(error_value) {}

    // destrcutor, Sets Array to NULL does not remove the memory it was not
    // created in this object.
	//    ~VRefArray()             { Array = NULL; Length = 0; }
	~VRefArray()             { delete [] Array; Array = NULL; Length = 0; }
    
    T  GetDefault()const	{ return DefaultValue; };
    T  GetSize() const	        { return Length; }
    T* GetArray() const	        { return Array; }
    void Zap(int index)	        { (*this)[index] = DefaultValue; };
    
    // returns the ith element, if i is invalid, returns error_value
    T& operator[](int i);
    T& operator[](int i) const;   
    

    // returns the highest index whole value is not equal to the default value
    int LargestDefined() const; 

    
    // sets all data to DefaultValue does not clear Array pointer 
    void Zap();	

    // Create memory for num_elements, and initialize to default value
    void PreSize(int num_elements);

    // sets the Array pointer and Length data members, this will overwrite any existing
    // values. It does not create or remove memory.
    void Init(T* array, int size);
    
 private:
    T *Array;	      // pointer to the data in memory 
    int Length;	      // the length of the array 
    T DefaultValue; 
    T ErrorValue;   // value to return when the index is invalid
    
    VRefArray& operator=(const VRefArray &);     // not implemented
    int operator==(const VRefArray &) const;	// not implemented
    int operator!=(const VRefArray &) const;     // not implemented

};


typedef VRefArray<int> VIntRefArray;
typedef VRefArray<int16> VInt16RefArray;

class CellIdRefArray {

    public:

    CellIdRefArray(int num_pins, int16 default_value, int16 error_value);
    ~CellIdRefArray();

    VInt16RefArray& operator[] (int index);
    const VInt16RefArray& operator[] (int index) const;

    int GetSize() const { return List.GetSize(); };

    // ------------------------------------------------------------------------
    // Returns array of pointers to VInt16Arrays
    // ------------------------------------------------------------------------
    VInt16RefArray** GetArray() const    { return (VInt16RefArray**) List.GetArray(); }
 
    void PreSize(int);

    void Zap();			/* Wipe out all contents and free all memory. */


    /* The following methods are for compatibility with PackWord2dArray */
    int GetSize (int index) const		{ return (*this)[index].GetSize (); }
    int16 *GetArray (int index) const	{ return (*this)[index].GetArray (); }
    int LargestDefined(int index) const	{ return (*this)[index].LargestDefined (); }


 private:
    // 32_to_64_porting
    VIntPtrArray List;
    int16 DefaultValue;
    int16 ErrorValue;
};




enum XS_PatternWorkSpaceMode {
    XS_WS_SEQ,
    XS_WS_RND
};
 
 enum XS_WSComponetType {
     XS_WS_VECID,
     XS_WS_MICROID,
     XS_WS_UNUSED1,
     XS_WS_PIN_DATA,
     XS_LAST_BLOCK_SECTION
 };


const int VectorsPerBlock = 8192;
const int XS_VectorIdErr = -1;
const int XS_MicroIdErr = -1;
const int16 XS_CellIdErr = -1;
const int XS_IndirectVecErr = -1;
const int XS_WS_DefaultVecid = -1;
 const int XS_WS_DefaultMicroid = -1;




class XSBlockData {
 public:
    XSBlockData(int max_pin, const vector<int>& pins, bool contains_cellids);
    ~XSBlockData();

    //--------------------------------------------------------------------
    // Returns the vectorid for the specified offset with-in the block. If
    // the offset is not valid (<0 or > block_size) -1 is returned.
    //--------------------------------------------------------------------
    int GetVectorId(int offset) const;

    //--------------------------------------------------------------------
    // Returns the micro-instruction id for the specified offset with-in the 
    // block.  If the offset is not valid (<0 or > block_size) -1 is returned.
    //--------------------------------------------------------------------
    int GetMicroInstId(int offset) const;

    //--------------------------------------------------------------------
    // Returns the Indirect vector data for the specified offset with-in the 
    // block.  If the offset is not valid (<0 or > block_size) -1 is returned.
    //--------------------------------------------------------------------
    int GetIndirectVec(int offset) const;

    //--------------------------------------------------------------------
    // Returns the Cellid for the specified pgid and the specified offset 
    // with-in the block. If the pgid is not valid or the offset is not
    // valid -1 is returend.
    //--------------------------------------------------------------------
    int16 GetCellId(int offset, int pin_pgid) const;

    //--------------------------------------------------------------------
    // Returns a pointer to the cellid for the specified pin. the block
    // size is also returned
    //--------------------------------------------------------------------
    int16* GetCellIds(int pin_pgid, int& block_size) const;

    //--------------------------------------------------------------------
    // Returns a pointer to the vectorids for the block. The size of the
    // block is also returned.
    //--------------------------------------------------------------------
    int* GetVectorIds(int& block_size) const;

    //--------------------------------------------------------------------
    // Returns a pointer to the micro-instr idsfor the block. The size of the
    // block is also returned.
    //--------------------------------------------------------------------
    int* GetMicroInstIds(int& block_size) const;

    //--------------------------------------------------------------------
    // Returns a pointer to the indirect vecs for the block. The size of the
    // block is also returned.
    //--------------------------------------------------------------------
    int* GetIndirectVecs(int& block_size) const;


    //--------------------------------------------------------------------
    // Sets the vectorid at the specified offset. The return status will
    // be true upon success and false if the offset is not valid.
    //--------------------------------------------------------------------
    bool SetVectorId(int offset, int vectorid);

    //--------------------------------------------------------------------
    // Sets the micro-instrid at the specified offset. The return status will
    // be true upon success and false if the offset is not valid.
    //--------------------------------------------------------------------
    bool SetMicroInstrId(int offset, int micro_instid);

    //--------------------------------------------------------------------
    // Sets the indirect vector at the specified offset. The return status will
    // be true upon success and false if the offset is not valid.
    //--------------------------------------------------------------------
    bool SetIndirectVec(int offset, int srcvec);

    //--------------------------------------------------------------------
    // Sets the vectorid at the specified offset. The return status will
    // be true upon success and false if the offset is not valid or the 
    // pin_pgid is not valid.
    //--------------------------------------------------------------------
    bool SetCellId(int offset, int pin_pgid, int16 cellid);

    //--------------------------------------------------------------------
    // Initialize the contents of the Cellids with the array passed
    // in for the specified pin.  Note: this does not do a copy of the data 
    // it initializes the VIntArray with the data pointed at by cellids.
    //--------------------------------------------------------------------
    bool InitCellIds(int pin_pgid, int num_vecs);


    //--------------------------------------------------------------------
    // Create space and intialize the microids to 0.
    //--------------------------------------------------------------------
    bool InitMicroIds(int num_vecs);

    //--------------------------------------------------------------------
    // Initialize the contents of the VectorIds with the array passed
    // in.  Note: this does not do a copy of the data it initializes the 
    // VIntArray with the data pointed at by cellids.
    //--------------------------------------------------------------------
    bool InitVectorIds(int num_vecs);

    //--------------------------------------------------------------------
    // Initialize the contents of the IndirectVecs with the array passed
    // in.  Note: this does not do a copy of the data it initializes the 
    // VIntArray with the data pointed at by cellids.
    //--------------------------------------------------------------------
    bool InitIndirectVecs(int num_vecs, int* indirect_vecs);

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    bool InitIndirectVecs(int num_vecs);
    

    void ClearVectorIds() { VectorIds.Zap(); }
    void ClearMicroIds() { MicroInstrs.Zap(); }

    int GetDirtyFlags() const { return BlockDirty; }
    void SetDirtyFlags(int dirty) { BlockDirty |= dirty; }
    void ResetDirtyFlags(int dirty) { BlockDirty &= ~dirty; }

 private:
    int             NumPins;
    bool            ContainsCellIds;
    VIntRefArray    VectorIds;
    VIntRefArray    MicroInstrs;
    VIntRefArray    IndirectData;
    CellIdRefArray  CellIds;
    int             BlockDirty;
   
};

class XSBlock {
 public:

    XSBlock(): BlockOffset(0), BlockSize(0), BlockData(NULL) {}
    ~XSBlock() {}

    //--------------------------------------------------------------------
    // Returns the offset of the first vector in the block
    //--------------------------------------------------------------------
    int GetBlockOffset() const { return BlockOffset; }

    //--------------------------------------------------------------------
    // Returns the number of vectors in the block
    //--------------------------------------------------------------------
    int GetBlockSize() const { return BlockSize; }

    //--------------------------------------------------------------------
    // Sets the BlockSize data member
    //--------------------------------------------------------------------
    void SetBlockSize(int size) { BlockSize = size; }

    //--------------------------------------------------------------------
    // Sets the BlockOffset data member
    //--------------------------------------------------------------------
    void SetBlockOffset(int offset) { BlockOffset = offset; }

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    XSBlockData* GetBlockData() { return BlockData; }

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    void SetBlockData(XSBlockData* blockdata) {BlockData = blockdata; }

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    void SetBlockDirtyFlags(int dirty) { if (BlockData) BlockData->SetDirtyFlags(dirty); }
    void ResetBlockDirtyFlags(int dirty) { if (BlockData) BlockData->ResetDirtyFlags(dirty); }
    int GetBlockDirtyFlags() const { return (BlockData) ? BlockData->GetDirtyFlags() : 0; }

    
 private:
    int           BlockOffset;
    int           BlockSize;
    XSBlockData*  BlockData;
};

class XS_PatternWorkSpace {
 public:
    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    XS_PatternWorkSpace(XS_PatternWorkSpaceMode mode, 
			const vector<int>& pins, 
			bool contains_cellids, 
			UTLInstrPatVarSupport* parent);

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    ~XS_PatternWorkSpace();

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    bool Initialize();

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    XS_PatternWorkSpaceMode GetMode() const { return Mode; }

    //--------------------------------------------------------------------
    // Sets the vectorid at the specified vector. The return status will
    // be true upon success and false if the vector is not valid.
    //--------------------------------------------------------------------
    bool SetVectorId(int vec, int vectorid);

    //--------------------------------------------------------------------
    // Sets the micro_instid at the specified vector. The return status will
    // be true upon success and false if the vector is not valid.
    //--------------------------------------------------------------------
    bool SetMicroInstrId(int vec, int micro_instid);

    //--------------------------------------------------------------------
    // Sets the indirect vector at the specified vector. The return status will
    // be true upon success and false if the vector is not valid.
    //--------------------------------------------------------------------
    bool SetIndirectVec(int vec, int srcvec);

    //--------------------------------------------------------------------
    // Sets the cellid at the specified vector and pin. The return status will
    // be true upon success and false if the vector or pin is not valid.
    //--------------------------------------------------------------------
    bool SetCellId(int vec, int pin_pgid, int16 cellid);

    //--------------------------------------------------------------------
    // Returns the vectorid for the specified vector. If the vec is not
    // valid -1 will be returned.
    //--------------------------------------------------------------------
    int GetVectorId(int vec) const;

    //--------------------------------------------------------------------
    // Returns the microinstid for the specified vector. If the vec is not
    // valid -1 will be returned.
    //--------------------------------------------------------------------
    int GetMicroInstId(int vec) const;

    //--------------------------------------------------------------------
    // Returns the indirect vector for the specified vector. If the vec is not
    // valid -1 will be returned.
    //--------------------------------------------------------------------
    int GetIndirectVec(int vec) const;

    //--------------------------------------------------------------------
    // Returns the cellid for the specified vector and pin. If the vector
    // or pin is not valid -1 will be returned.
    //--------------------------------------------------------------------
    int16 GetCellId(int vec, int pin_pgid) const;

    //--------------------------------------------------------------------
    // Flush the data for the specified block to the Parent. This is only used
    // in sequential mode. This will cause UpdateFile to be called on the
    // TS PatternWorkspace upstairs which contains the data.
    //--------------------------------------------------------------------
    bool WriteBlockData(bool flush_data = false);

    //--------------------------------------------------------------------
    // Returns the Number of blocks in the workspace.
    //--------------------------------------------------------------------
    int GetNumBlocks() const;

    //--------------------------------------------------------------------
    // Returns the offset of the first vector in the block
    //--------------------------------------------------------------------
    int GetBlockOffset(int block_num) const;

    //--------------------------------------------------------------------
    // Returns the number of vector in the block
    //--------------------------------------------------------------------
    int GetBlockSize(int block_num) const;

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    int GetBlockDirtyFlags(int block_num) const;

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    void ResetBlockDirtyFlags(int block_num, int flag);

    //--------------------------------------------------------------------
    // Returns true when the block is full (vec is the last of a  VectorsPerBlock
    // size block)
    //--------------------------------------------------------------------
    bool FlushBlock(int vec) { return (((vec+1) % VectorsPerBlock) == 0); }

    //--------------------------------------------------------------------
    // Causes the current block to be completed, creates a new block and
    // moves the BlockData to it, then clears the block data to prepare
    // for translating the next block.
    //--------------------------------------------------------------------
    void AddBlock();

    //--------------------------------------------------------------------
    // Write the last blcoks data to the Parent, and write the block information
    // to the Parent. This is only used in sequential mode, and will cause
    // the TS PatternWorkspace upstairs to write the data to the file.
    //--------------------------------------------------------------------
    bool SessionComplete();

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    bool PinDirty(int pin) { return DirtyPins[pin];}

    void SetDirtyPin(int pin, bool flag) { DirtyPins[pin] = flag; }

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    void ClearDirtyPins() {DirtyPins.assign(DirtyPins.size(), false); }

    //--------------------------------------------------------------------
    //--------------------------------------------------------------------
    vector<bool>& GetDirtyPins() { return DirtyPins;}


    // temp these methods should be private and XS_PatternLV/etc. should be frieds
    // private:

    //--------------------------------------------------------------------
    // Returns a pointer to the VectorIds for the specified block;
    //--------------------------------------------------------------------
    int* GetVectorIds(int block, int& block_size) const;

    //--------------------------------------------------------------------
    // Returns a pointer to the MicroInstIds for the specified block;
    //--------------------------------------------------------------------
    int* GetMicroInstIds(int block, int& block_size) const;

    //--------------------------------------------------------------------
    // Returns a pointer to the InitIndirectVecs for the specified block;
    //--------------------------------------------------------------------
    int* GetIndirectVecs(int block, int& block_size) const;

    //--------------------------------------------------------------------
    // Returns a pointer to the Cellids for the specified pin and block;
    //--------------------------------------------------------------------
    int16* GetCellIds(int block, int pin_pgid, int& block_size) const;

    //--------------------------------------------------------------------
    // Returns the block number that the specified vec is contained in.
    //--------------------------------------------------------------------
    int GetBlockNum(int vec);

    //--------------------------------------------------------------------
    // Returns true if the block has data in it. This will happen when the
    // block data was requested so it could be modified.
    //--------------------------------------------------------------------
    bool BlockPagedIn(int block);

    //--------------------------------------------------------------------
    // Read the data from the PatternLV workspace upstairs into the specified
    // block if it has not already been read.
    //--------------------------------------------------------------------
    bool ReadBlockData(int block);

    //--------------------------------------------------------------------
    // Get the serialized block setup data (num blocks, block offset, block size
    // from the TS_PatternWorkSpace object.
    //--------------------------------------------------------------------
    int* GetBlockSetupData(int& num_elements);

    //--------------------------------------------------------------------
    // Create the Block Setup data from the serialized data which was read
    // from the PatternWorkSpace upstairs.
    //--------------------------------------------------------------------
    bool InitBlockSetupData(int num_elements, int* setup_data);

    //--------------------------------------------------------------------
    // Returns the block data for the specified vector. The will read the 
    // data from the parent if it has not already be read. Also returns the
    // offset into the block for the specified vector.
    //--------------------------------------------------------------------
    XSBlockData* GetBlockData(int vec, int& offset);

    //--------------------------------------------------------------------
    // Returns the block data for the specified block. This will read the 
    // data from the parent if it has not already be read. The block_size
    // is also returned.
    //--------------------------------------------------------------------
    XSBlockData* GetBlockDataB(int block, int& block_size);

    void DebugDump(FILE* fout, int indent) const;

private:

    XS_PatternWorkSpaceMode Mode;
    int                     NumPins;
    int                     CurrentBlock;

    vector<int>             Pins;
    bool                    ContainsCellIds;
    vector<XSBlock>         Blocks;
    vector<bool>            DirtyPins;

    UTLInstrPatVarSupport*  Parent;

    // not implemented.
    XS_PatternWorkSpace(const XS_PatternWorkSpace& other);

};


}













