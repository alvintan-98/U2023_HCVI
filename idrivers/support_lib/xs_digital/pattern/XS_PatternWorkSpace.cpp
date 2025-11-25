//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_PatternWorkSpace.cpp
// Created: Sept 10, 2012
// Description:
//


#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#include <algorithm>

const char* ev_Indent (int indent);

using namespace XSPatWS;

/*
//====================================================================================================
//  TEMP code to test out the object initially
//====================================================================================================

XSTestPatBlock::
XSTestPatBlock()
{
    BlockData.resize(32);
}

XSTestPatBlock::
~XSTestPatBlock()
{
}

void* XSTestPatBlock::
AllocBlockData(int data_index, int size)
{
    int num_elements = size/4;
    int current_size = BlockData.size();
    if (data_index >= current_size)
	BlockData.resize(data_index+1);
    vector<int>& data = BlockData[data_index];
    data.resize(num_elements);
    data.assign(num_elements, data_index);

    return (void*)&(data[0]);
}

void* XSTestPatBlock::
GetBlockData(int data_index, int& size)
{
    vector<int>& data = BlockData[data_index];
    size = data.size() *4;
    return &(data[0]);
}



XSTestPat::
XSTestPat()
{
    TSBlockData.resize(3);
    TSObjData.resize(2);
}

XSTestPat::
~XSTestPat()
{
}

void* XSTestPat::
AllocTSData(int tsDataIndex, int size, InstrmentControlFlag controlFlag)
{
    int current_size = TSObjData.size();
    if (tsDataIndex >= current_size)
	TSObjData.resize(tsDataIndex+1);
    vector<int>& data = TSObjData[tsDataIndex];
    data.resize(size/4);
    return (void*)&(data[0]);
}
 
void* XSTestPat::
GetTSData(int tsDataIndex, InstrmentControlFlag& controlFlag, int& size, int& status) const
{
    XSTestPat* ptr = (XSTestPat*)this;
    vector<int>& data = ptr->TSObjData[tsDataIndex];
    size = data.size() * 4;
    status = 0;
    return &(data[0]);
    
}

void* XSTestPat::
AllocTSBlockData(int blockNum, int tsDataIndex, int size, InstrmentControlFlag controlFlag)
{
    int numblocks = TSBlockData.size();
    if (blockNum >= numblocks)
	TSBlockData.resize(blockNum+1);
    XSTestPatBlock& block_data = TSBlockData[blockNum];
    return block_data.AllocBlockData(tsDataIndex, size);
}
 
void* XSTestPat::
GetTSBlockData(int blockNum, int tsDataIndex, InstrmentControlFlag& ControlFlag, int& size, int& status) const
{
    XSTestPat* ptr = (XSTestPat*)this;
    XSTestPatBlock& block_data = ptr->TSBlockData[blockNum];
    status = 0;
    return block_data.GetBlockData(tsDataIndex, size);
}

*/


//====================================================================================================




// returns the ith element, if index is invalid, returns error_value
template <class T>
T& VRefArray<T>::
operator[](int index)
{
    if (index < 0 || index >= Length) return ErrorValue;
    return Array[index];
}

template <class T>
T& VRefArray<T>::
operator[](int index) const   
    
{
    VRefArray<T>* ptr = ( VRefArray<T>*)(this);
    if (index < 0 || index >= Length) return ptr->ErrorValue;
    return Array[index];
}


// returns the highest index whole value is not equal to the default value
template <class T>
int VRefArray<T>::
LargestDefined() const 
    
{
    int largest = Length -1;
    while (Array[largest] != DefaultValue && largest >= 0)
	largest--;
    return largest;
}


// sets all data to DefaultValue does not clear Array pointer 
template <class T>
void VRefArray<T>::
Zap()	
    
{
    for (int index = 0; index < Length; index++)
	Array[index] = DefaultValue;
}

// sets the Array pointer and Length data members, this will overwrite any existing
// values. It does not create or remove memory.
template <class T>
void VRefArray<T>::
Init(T* array, int size)
    
{
    Array = array;
    Length = size;
}
    
// Create memory for num_elements, and initialize to default value
template <class T>
void VRefArray<T>::
PreSize(int num_elements)
{
    if (num_elements > Length) {
	T* old_array = Array;
	Array = new T[num_elements];
    if (old_array)
	   memcpy(Array, old_array, sizeof(T)*Length);
	for (int index = Length; index <  num_elements; index++)
	    Array[index] = DefaultValue;
	delete[]  old_array;
	Length = num_elements;
    }
}


CellIdRefArray::
CellIdRefArray(int num_pins, int16 default_value, int16 error_value):
    List(0, 1, 0),
    DefaultValue(default_value),
    ErrorValue(error_value)
    
{
    PreSize(num_pins);
}
CellIdRefArray::
~CellIdRefArray()
    
{
    Zap();
}

VInt16RefArray& CellIdRefArray::
operator[] (int index)
    
{
    VInt16RefArray *ptr = (VInt16RefArray *) (List[index]);
    if (ptr == NULL) {
	ptr = new VInt16RefArray (DefaultValue, ErrorValue);
    // 32_to_64_porting
	List[index] =  reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
}

const VInt16RefArray& CellIdRefArray::
operator[] (int index) const
    
{
    VInt16RefArray *ptr = (VInt16RefArray *) (List[index]);
    if (ptr == NULL) {
	ptr = new VInt16RefArray (DefaultValue, ErrorValue);
    // 32_to_64_porting
	((CellIdRefArray *) this) -> List[index] = reinterpret_cast<intptr_t>(ptr);
    }
    return *ptr;
}


void CellIdRefArray::
PreSize(int num_pins)
    
{
    for (int index = 0; index < num_pins; index++)
	(void) (*this)[index];
}

void CellIdRefArray::
Zap()			/* Wipe out all contents and free all memory. */
    
{
    int size = List.GetSize();
    for (int ii = size - 1; ii >= 0; ii--) {
	VInt16RefArray *ptr = (VInt16RefArray *) List[ii];
	if (ptr != NULL) {
	    delete ptr;
	    List[ii] = 0;
	}
    }
}










//==================================================================================================


XSBlockData::
XSBlockData(int max_pin, const vector<int>& pins, bool contains_cellids):
    NumPins((contains_cellids) ? max_pin : 0),
    ContainsCellIds(contains_cellids),
    VectorIds(XS_WS_DefaultVecid, XS_VectorIdErr),
    MicroInstrs(XS_WS_DefaultMicroid, XS_MicroIdErr),
    IndirectData(-1, XS_IndirectVecErr),
    CellIds(max_pin, -1, XS_CellIdErr),
    BlockDirty(XS_WSCleanBlock)
{
}

XSBlockData::
~XSBlockData()
{
}

//--------------------------------------------------------------------
// Returns the vectorid for the specified offset with-in the block. If
// the offset is not valid (<0 or > block_size) -1 is returned.
//--------------------------------------------------------------------
int XSBlockData::
GetVectorId(int offset) const
{
    return VectorIds[offset];
}

//--------------------------------------------------------------------
// Returns the micro-instruction id for the specified offset with-in the 
// block.  If the offset is not valid (<0 or > block_size) -1 is returned.
//--------------------------------------------------------------------
int XSBlockData::
GetMicroInstId(int offset) const
{
    return MicroInstrs[offset];
}

//--------------------------------------------------------------------
// Returns the Cellid for the specified pgid and the specified offset 
// with-in the block. If the pgid is not valid or the offset is not
// valid -1 is returend.
//--------------------------------------------------------------------
int16 XSBlockData::
GetCellId(int offset, int pin_pgid) const
{
    int16 cellid = -1;
    if (pin_pgid >= 0 && pin_pgid < CellIds.GetSize()) {
	const VInt16RefArray & pin_vec = CellIds[pin_pgid];
	cellid = pin_vec[offset];
    }
    return cellid;
}

//--------------------------------------------------------------------
// Returns a pointer to the cellid for the specified pin. the block
// size is also returned
//--------------------------------------------------------------------
int16* XSBlockData::
GetCellIds(int pin_pgid, int& block_size) const
{
    int16* cellids = NULL;
    block_size = 0;
    if (pin_pgid >= 0 && pin_pgid < CellIds.GetSize()) {
	const VInt16RefArray & pin_vec = CellIds[pin_pgid];
	cellids = pin_vec.GetArray();
	block_size = pin_vec.GetSize();
    }
    return cellids;
}

//--------------------------------------------------------------------
// Returns a pointer to the vectorids for the block. The size of the
// block is also returned.
//--------------------------------------------------------------------
int* XSBlockData::
GetVectorIds(int& block_size) const
{
    block_size = VectorIds.GetSize();
    return VectorIds.GetArray();
}

//--------------------------------------------------------------------
// Returns a pointer to the micro-instr idsfor the block. The size of the
// block is also returned.
//--------------------------------------------------------------------
int* XSBlockData::
GetMicroInstIds(int& block_size) const
{
    block_size = MicroInstrs.GetSize();
    return MicroInstrs.GetArray();
}


//--------------------------------------------------------------------
// Sets the vectorid at the specified offset. The return status will
// be true upon success and false if the offset is not valid.
//--------------------------------------------------------------------
bool XSBlockData::
SetVectorId(int offset, int vectorid)
{
    bool status = false;
    if (offset >=0 && offset < VectorIds.GetSize()) {
	VectorIds[offset] = vectorid;
	SetDirtyFlags(XS_WSVectorIdDirty);
	status = true;
    }
    return status;
}

//--------------------------------------------------------------------
// Sets the micro-instrid at the specified offset. The return status will
// be true upon success and false if the offset is not valid.
//--------------------------------------------------------------------
bool XSBlockData::
SetMicroInstrId(int offset, int micro_instid)
{
    bool status = false;
    if (offset >=0 && offset < MicroInstrs.GetSize())	{
	MicroInstrs[offset] = micro_instid;
	SetDirtyFlags(XS_WSMicroIdDirty);
	BlockDirty = true;
	status = true;
    }
    return status;
}


//--------------------------------------------------------------------
// Sets the vectorid at the specified offset. The return status will
// be true upon success and false if the offset is not valid or the 
// pin_pgid is not valid.
//--------------------------------------------------------------------
bool XSBlockData::
SetCellId(int offset, int pin_pgid, int16 cellid)
{
    bool status = false;
    if (pin_pgid >= 0 && pin_pgid < CellIds.GetSize()) {
	VInt16RefArray & pin_vec = CellIds[pin_pgid];
	if  (offset >=0 && offset < pin_vec.GetSize()) {
	    pin_vec[offset] = cellid;
	    SetDirtyFlags(XS_WSCellsDirty);
	    status = true;
	}
    }
    return status;
}

bool XSBlockData::
InitCellIds(int pin_pgid, int num_vecs)
{
    bool status = false;
    if (pin_pgid >= 0 && pin_pgid < CellIds.GetSize()) {
	VInt16RefArray & pin_vec = CellIds[pin_pgid];
	status = true;
	pin_vec.PreSize(num_vecs);
    }
    return status;
}

bool XSBlockData::
InitMicroIds(int num_vecs)
{
    MicroInstrs.PreSize(num_vecs);
    return true;

}

bool XSBlockData::
InitVectorIds(int num_vecs)
{
    VectorIds.PreSize(num_vecs);
    return true;
}



//==================================================================================================


//--------------------------------------------------------------------
//--------------------------------------------------------------------
XS_PatternWorkSpace::
XS_PatternWorkSpace(XS_PatternWorkSpaceMode mode, 
		    const vector<int>& pins, 
		    bool contains_cellids, 
		    UTLInstrPatVarSupport* parent):
    Mode(mode),
    NumPins(),
    CurrentBlock(0),
    Pins(pins),
    ContainsCellIds(contains_cellids),
    Parent(parent)
    
    
{
    bool status = Initialize();
}


bool XS_PatternWorkSpace::
Initialize()
{
    bool status = false;
    vector<int>::iterator vec_it;
    if (Pins.empty())
        return true;
    vec_it = max_element(Pins.begin(), Pins.end());
    int max_pgid = *vec_it +1;
    NumPins = max_pgid;
    DirtyPins.resize(NumPins);
    DirtyPins.assign(NumPins, false);
    
    if (Mode == XS_WS_SEQ) {
	// create the block data to be used for sequential mode, this BlockData object will be
	// reused for each block of the pattern in sequential mode.
	XSBlockData* block_data = new XSBlockData(NumPins, Pins, ContainsCellIds);

	if (block_data != NULL) {
	    block_data->InitVectorIds(VectorsPerBlock);
	    
            // allocate space the TesterSpecific workspace downstairs for the micro-instructions
            block_data->InitMicroIds(VectorsPerBlock);
            if (ContainsCellIds)
            {
                vector<int>::iterator pin_it;
                int pin_index = 0;
                for (pin_it = Pins.begin(); pin_it != Pins.end(); pin_it++)
                {
                    int pin_pgid = *pin_it;
                    // allocate space in the TesterSpecific workspace downstairs for the vector data of the pin
                    block_data->InitCellIds(pin_pgid, VectorsPerBlock);
                    pin_index++;
                }
            }
	}
        Blocks.resize(1);
        XSBlock& block = Blocks[0];
        block.SetBlockData(block_data);
    }
    else {
	// we are in random mode, read the block information from the Parent WorkSpace upstairs.
	UTLInstrPatVarSupport::InstrmentControlFlag controlFlag = UTLInstrPatVarSupport::UTL_INST_PAT_GZIP;
	int num_bytes = 0;
	int read_status = 0;
	int num_elements = 0;
	int* block_info = &num_elements;
	status = Parent->GetTSData(XS_BLOCK_DATA_SIZE, (void*&)block_info, sizeof(int), false);
	if (status == false) return status;

	std::vector<int> block_data;
	block_data.resize(num_elements);
	block_info = &block_data[0];
	status = Parent->GetTSData(XS_BLOCK_DATA, (void*&)block_info, num_elements*sizeof(int), false);
	if (status == false) return status;

	status = InitBlockSetupData(num_elements, block_info);
    }
    return status;
}


//--------------------------------------------------------------------
//--------------------------------------------------------------------
XS_PatternWorkSpace::
~XS_PatternWorkSpace()
    
{
    vector<XSBlock>::iterator block_it;
    for(block_it = Blocks.begin(); block_it != Blocks.end(); block_it++) {
	XSBlockData* block_data = block_it->GetBlockData();
	delete block_data;
    }
	
}


//--------------------------------------------------------------------
// Returns the Number of blocks in the workspace.
//--------------------------------------------------------------------
int XS_PatternWorkSpace::
GetNumBlocks() const
{
    int numBlocks = Blocks.size();
    if (numBlocks > 0 && GetBlockSize(numBlocks-1) == 0)
        numBlocks--;
    return numBlocks;
}

//--------------------------------------------------------------------
// Returns the offset of the first vector in the block
//--------------------------------------------------------------------
int XS_PatternWorkSpace::
GetBlockOffset(int block_num) const
{
    int offset =0;
    XS_PatternWorkSpace* ptr =(XS_PatternWorkSpace*)this;
    int num_blocks = Blocks.size();
    if (block_num < num_blocks) {
	XSBlock&  block = ptr->Blocks[block_num];
	offset = block.GetBlockOffset();
    }
    return offset;
}

//--------------------------------------------------------------------
// Returns the number of vector in the block
//--------------------------------------------------------------------
int XS_PatternWorkSpace::
GetBlockSize(int block_num) const
{
    int size =0;
    XS_PatternWorkSpace* ptr =(XS_PatternWorkSpace*)this;
    int num_blocks = Blocks.size();
    if (block_num < num_blocks) {
	XSBlock&  block = ptr->Blocks[block_num];
	size = block.GetBlockSize();
    }
    return size;
}


//--------------------------------------------------------------------
// Returns dirty flags for the specified block
//--------------------------------------------------------------------
int XS_PatternWorkSpace::
GetBlockDirtyFlags(int block_num) const
{
    int flags =0;
    XS_PatternWorkSpace* ptr =(XS_PatternWorkSpace*)this;
    int num_blocks = Blocks.size();
    if (block_num < num_blocks) {
	XSBlock&  block = ptr->Blocks[block_num];
	flags = block.GetBlockDirtyFlags();
    }
    return flags;
}

//--------------------------------------------------------------------
// Returns dirty flags for the specified block
//--------------------------------------------------------------------
void XS_PatternWorkSpace::
ResetBlockDirtyFlags(int block_num, int flag)
{
    int flags =0;
    XS_PatternWorkSpace* ptr =(XS_PatternWorkSpace*)this;
    int num_blocks = Blocks.size();
    if (block_num < num_blocks) {
	XSBlock&  block = ptr->Blocks[block_num];
	block.ResetBlockDirtyFlags(flag);
    }
}



//--------------------------------------------------------------------
// Returns the block data for the specified vector. This will read the 
// data from the parent if it has not already be read. Also returns the
// offset into the block for the specified vector.
//--------------------------------------------------------------------
XSBlockData* XS_PatternWorkSpace::
GetBlockData(int vec, int& offset)
{
    offset = 0;
    XSBlockData* block_data = NULL;
    int block_num = GetBlockNum(vec);
    if (Mode == XS_WS_RND) {
	if (block_num >= Blocks.size())
	    Blocks.resize(block_num+1);
	if (block_num > 0) {
	    XSBlock& prev_block = Blocks[block_num-1];
	    int start_offset = prev_block.GetBlockOffset() + prev_block.GetBlockSize();
	    XSBlock& block = Blocks[block_num];
	    block.SetBlockOffset(start_offset);
	}
    }
    if (block_num < Blocks.size()) {
	XSBlock& block = Blocks[block_num];
	int block_size = block.GetBlockSize();
	offset = vec-block.GetBlockOffset();
	if (offset>= block_size)
	    block.SetBlockSize(offset+1);
	block_data = block.GetBlockData();
	if (block_data == NULL) {
	    // block data has not be paged in yet read the block data
	    ReadBlockData(block_num);
	    block_data = block.GetBlockData();
	}
    }
    return block_data;
}

//--------------------------------------------------------------------
// Returns the block data for the specified block. This will read the 
// data from the parent if it has not already be read. 
//--------------------------------------------------------------------
XSBlockData* XS_PatternWorkSpace::
GetBlockDataB(int block_num, int& block_size)
{
    XSBlock& block = Blocks[block_num];
    block_size = block.GetBlockSize();
    XSBlockData* block_data = block.GetBlockData();
    if (block_data == NULL) {
	// block data has not be paged in yet read the block data
	ReadBlockData(block_num);
	block_data = block.GetBlockData();
    }
    return block_data;
}

    //--------------------------------------------------------------------
    // Sets the vectorid at the specified vector. The return status will
    // be true upon success and false if the vector is not valid.
    //--------------------------------------------------------------------
bool XS_PatternWorkSpace::
SetVectorId(int vec, int vectorid)

{
    bool status = false;
    int offset = 0;
    XSBlockData* block_data = GetBlockData(vec, offset);
    if (block_data != NULL) {
	block_data->SetVectorId(offset, vectorid);
	status = true;
    }
    return status;
}

    //--------------------------------------------------------------------
    // Sets the micro_instid at the specified vector. The return status will
    // be true upon success and false if the vector is not valid.
    //--------------------------------------------------------------------
bool XS_PatternWorkSpace::
SetMicroInstrId(int vec, int micro_instid)
    
{
    bool status = false;
    int offset = 0;
    XSBlockData* block_data = GetBlockData(vec, offset);
    if (block_data != NULL) {
	block_data->SetMicroInstrId(offset, micro_instid);
	status = true;
    }
    return status;
}

    //--------------------------------------------------------------------
    // Sets the cellid at the specified vector and pin. The return status will
    // be true upon success and false if the vector or pin is not valid.
    //--------------------------------------------------------------------
bool XS_PatternWorkSpace::
SetCellId(int vec, int pin_pgid, int16 cellid)
    
{
    bool status = false;
    int offset = 0;
    XSBlockData* block_data = GetBlockData(vec, offset);
    if (block_data != NULL && find(Pins.begin(), Pins.end(), pin_pgid) != Pins.end()) {
	block_data->SetCellId(offset, pin_pgid, cellid);

	status = true;
	if (Mode == XS_WS_RND) {
	    DirtyPins[pin_pgid] = true;
	}

    }
    return status;
}

    //--------------------------------------------------------------------
    // Returns the vectorid for the specified vector. If the vec is not
    // valid -1 will be returned.
    //--------------------------------------------------------------------
int XS_PatternWorkSpace::
GetVectorId(int vec) const
    
{
    int vecid = XS_VectorIdErr;
    int offset = 0;
    XS_PatternWorkSpace* ptr = (XS_PatternWorkSpace*)this;
    const XSBlockData* block_data = ptr->GetBlockData(vec, offset);
    if (block_data != NULL) {
	vecid = block_data->GetVectorId(offset);
    }
    return vecid;
}

    //--------------------------------------------------------------------
    // Returns the microinstid for the specified vector. If the vec is not
    // valid -1 will be returned.
    //--------------------------------------------------------------------
int XS_PatternWorkSpace::
GetMicroInstId(int vec) const
    
{
    int microid = XS_MicroIdErr;
    int offset = 0;
    XS_PatternWorkSpace* ptr = (XS_PatternWorkSpace*)this;
    const XSBlockData* block_data = ptr->GetBlockData(vec, offset);
    if (block_data != NULL) {
	microid = block_data->GetMicroInstId(offset);
    }
    return microid;
}

    //--------------------------------------------------------------------
    // Returns the cellid for the specified vector and pin. If the vector
    // or pin is not valid -1 will be returned.
    //--------------------------------------------------------------------
int16 XS_PatternWorkSpace::
GetCellId(int vec, int pin_pgid) const
    
{
    int16 cellid = XS_CellIdErr;
    if (ContainsCellIds == false) return cellid;

    int offset = 0;
    XS_PatternWorkSpace* ptr = (XS_PatternWorkSpace*)this;
    const XSBlockData* block_data = ptr->GetBlockData(vec, offset);
    if (block_data != NULL) {
	cellid = block_data->GetCellId(offset, pin_pgid);
    }
    return cellid;
}

//--------------------------------------------------------------------
// Flush the data for the specified block to the file. This is only used
// in sequential mode. This will cause UpdateFile to be called on the
// TS PatternWorkspace upstairs which contains the data.
//--------------------------------------------------------------------
bool XS_PatternWorkSpace::
WriteBlockData(bool flush_data)
    
{



    bool status = false;
    XS_PatternLV* xs_dest_lv = XS_PatternLVManager::Instance()->GetPatternLV(Parent->GetID());
    if (xs_dest_lv == NULL) return false;


    // Allocate Memory in the WorkSpace upstairs and fill the pointers in for the XSBlockData
    status = Parent->AllocTSBlockData(CurrentBlock, (int)XS_WS_VECID, VectorsPerBlock*sizeof(int), 
                                        UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
    if (status == false) return status;

    //  allocate space in the pattern workspace upstairs for the micro-instructions.
    status = Parent->AllocTSBlockData(CurrentBlock, (int)XS_WS_MICROID, VectorsPerBlock * sizeof(int), 
                                      UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
    if (status == false) return status;

    if (ContainsCellIds)
    {
        // allocate space in the pattern workspace upstairs for the vector data of the pin
        vector<int>::iterator pin_it;
        int pin_index;
        for (pin_it = Pins.begin(), pin_index = 0; pin_it != Pins.end() && status; pin_it++, pin_index++)
            status =  Parent->AllocTSBlockData(CurrentBlock, (int)XS_WS_PIN_DATA + pin_index,
                                               VectorsPerBlock * sizeof(int16),
                                               UTLInstrPatVarSupport::UTL_INST_PAT_LTXZIP);
    }
    // copy the data from the down stairs workpsace to the upstairs workspace.
    int  num_elements = 0;
    int* vector_ids = GetVectorIds(CurrentBlock, num_elements);
    if (num_elements  > 0 && vector_ids !=  NULL) {
	status = Parent->SetTSBlockData(CurrentBlock, (int)XS_WS_VECID, vector_ids, num_elements*sizeof(int));
        if (status == true)
            xs_dest_lv->AddBlockSectionUsed(XS_WS_VECID);
    }
    if (status == false) return status;

    int* microids = GetMicroInstIds(CurrentBlock, num_elements);
    if (num_elements > 0 &&  microids !=  NULL) {
	status = Parent->SetTSBlockData(CurrentBlock, (int)XS_WS_MICROID, microids, num_elements*sizeof(int));
        if (status == true)
            xs_dest_lv->AddBlockSectionUsed(XS_WS_MICROID);
    }
    if (status == false) return status;
	    
    if (ContainsCellIds) {
	vector<int>::iterator pin_it;
	int pin_index = 0;
	for (pin_it = Pins.begin(); pin_it != Pins.end(); pin_it++) {
	    int pin_pgid = *pin_it;
	    int16* cellids = GetCellIds(CurrentBlock, pin_pgid, num_elements);
	    if (num_elements > 0 && cellids != NULL) {
		status = Parent->SetTSBlockData (CurrentBlock, (int)XS_WS_PIN_DATA+pin_index, cellids, num_elements*sizeof(int16));
                if (status == true)
                    xs_dest_lv->AddBlockSectionUsed(XS_WS_PIN_DATA);
		pin_index++;
	    }
	    if (status  ==  false) {
		break;
	    }
	}
    }
    if (status == true && flush_data)
	// flush the data in the workspace to the file.
	Parent->WriteVectorBlock();

    return status;
}

//--------------------------------------------------------------------
// Write the last blcoks data to the Parent, and write the block information
// to the Parent. This is only used in sequential mode, and will cause
// the TS PatternWorkspace upstairs to write the data to the file.
//--------------------------------------------------------------------
bool XS_PatternWorkSpace::
SessionComplete()
{
    bool status = true;
    XS_PatternLV* xs_dest_lv = XS_PatternLVManager::Instance()->GetPatternLV(Parent->GetID());
    if (xs_dest_lv == NULL) return false;

     if (Mode == XS_WS_RND) {
     }
     else {

	 // write the block setup data to the parent
	 int num_elements;
	 int* block_data = GetBlockSetupData(num_elements);
	 status = Parent->AllocTSData((int)XS_BLOCK_DATA_SIZE, sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	 if (status  == false) return false;
	 status = Parent->SetTSData((int)XS_BLOCK_DATA_SIZE, &num_elements, sizeof(int));
	 if (status  == false) return false;
         xs_dest_lv->AddSectionUsed(XS_BLOCK_DATA_SIZE);
	 

	 status = Parent->AllocTSData((int)XS_BLOCK_DATA, num_elements*sizeof(int), UTLInstrPatVarSupport::UTL_INST_PAT_GZIP);
	 if (status  == false) return false;
	 status = Parent->SetTSData((int)XS_BLOCK_DATA, block_data, num_elements*sizeof(int));
	 if (status  == false) return false;
         xs_dest_lv->AddSectionUsed(XS_BLOCK_DATA);
	 
	 // write the last block data
	 WriteBlockData();
     }
    return status;
}

//--------------------------------------------------------------------
// Returns a pointer to the VectorIds for the specified block
//--------------------------------------------------------------------
int* XS_PatternWorkSpace::
GetVectorIds(int block, int& block_size) const
    
{
    int* vecids = NULL;
    block_size = 0;
    int block_alloc_size =0;
    int block_vec_size = 0;
    XS_PatternWorkSpace* ptr = (XS_PatternWorkSpace*)this;
    XSBlockData* block_data = ptr->GetBlockDataB(block, block_vec_size);
    if (block_data != NULL) {
	vecids = block_data->GetVectorIds(block_alloc_size);
    }
    block_size = (block_vec_size < block_alloc_size) ? block_vec_size : block_alloc_size;
    return vecids;
}

//--------------------------------------------------------------------
// Returns a pointer to the MicroInstIds for the specified block;
//--------------------------------------------------------------------
int* XS_PatternWorkSpace::
GetMicroInstIds(int block, int& block_size) const
{
    int* microids = NULL;
    block_size = 0;
    int block_alloc_size =0;
    int block_vec_size = 0;
    XS_PatternWorkSpace* ptr = (XS_PatternWorkSpace*)this;
    XSBlockData* block_data = ptr->GetBlockDataB(block, block_vec_size);
    if (block_data != NULL) {
	microids = block_data->GetMicroInstIds(block_alloc_size);
    }
    block_size = (block_vec_size < block_alloc_size) ? block_vec_size : block_alloc_size;
    return microids;
}

//--------------------------------------------------------------------
// Returns a pointer to the Cellids for the specified pin and block
//--------------------------------------------------------------------
int16* XS_PatternWorkSpace::
GetCellIds(int block, int pin_pgid, int& block_size) const
    
{

    int16* cellids = NULL;
    if (ContainsCellIds == false) return cellids;

    block_size = 0;
    int block_alloc_size =0;
    int block_vec_size = 0;
    XS_PatternWorkSpace* ptr = (XS_PatternWorkSpace*)this;
    XSBlockData* block_data = ptr->GetBlockDataB(block, block_vec_size);
    if (block_data != NULL) {
	cellids = block_data->GetCellIds(pin_pgid, block_alloc_size);
    }
    block_size = (block_vec_size < block_alloc_size) ? block_vec_size : block_alloc_size;
    return cellids;
}

//--------------------------------------------------------------------
// Returns the block number that the specified vec is contained in.
//--------------------------------------------------------------------
int XS_PatternWorkSpace::
GetBlockNum(int vec)
    
{
    int block_num = CurrentBlock;
    if (Mode == XS_WS_RND) 
	block_num = vec / VectorsPerBlock;
    return block_num;
}

//--------------------------------------------------------------------
// Returns true if the block has data in it. This will happen when the
// block data was requested so it could be modified.
//--------------------------------------------------------------------
bool XS_PatternWorkSpace::
BlockPagedIn(int block_num)
{
    bool block_paged_in = false;
    if (Mode == XS_WS_RND) {
	XSBlock& block = Blocks[block_num];
	if (block.GetBlockData() != NULL) 
	    block_paged_in = true;
    }
    return block_paged_in;
}


//--------------------------------------------------------------------
// Read the data from the PatternLV workspace upstairs into the specified
// block if it has not already been read.
//--------------------------------------------------------------------
bool XS_PatternWorkSpace::
ReadBlockData(int block_num)
    
{
    bool status = false;
    // Read the memory from the WorkSpace upstairs and fill the pointers in for the XSBlockData
    int read_status = 0;
    XSBlock& block = Blocks[block_num];
    if (block.GetBlockData() != NULL) return true;
    
    // need to create the block data object for this block by reading the data from the
    // Parent workpsace object upstairs.

    XSBlockData* block_data = new XSBlockData(NumPins, Pins, ContainsCellIds);
    UTLInstrPatVarSupport::InstrmentControlFlag flag = UTLInstrPatVarSupport::UTL_INST_PAT_GZIP;
    int bytes_read = 0;
    int num_elements  = 0;
    int* vectorids =  NULL;
    bool complete_load = true;
    if (block_data != NULL) {
	//  create space in tester specific workspace for the data
	status = block_data->InitVectorIds(VectorsPerBlock);
	// get the pointer to the buffsr to write into 
	int* vectorids  = block_data->GetVectorIds(num_elements);
	if (num_elements > 0 && vectorids !=  NULL)
	    // read the VectorId block data from the workspace upstairs
	    bytes_read = Parent->GetTSBlockData(block_num, (int)XS_WS_VECID, (void*&)vectorids, num_elements*sizeof(int), false, complete_load);
	if (bytes_read != block.GetBlockSize()*sizeof(int)) return false;
	
	//  create space in tester specific workspace for the data
	status = block_data->InitMicroIds(VectorsPerBlock);
	// get the buffsr to write into 
	int* microids  = block_data->GetMicroInstIds(num_elements);
	if (num_elements > 0 && vectorids !=  NULL)
	    bytes_read = Parent->GetTSBlockData(block_num, (int)XS_WS_MICROID, (void*&)microids, num_elements*sizeof(int), false, complete_load);
	if (bytes_read != block.GetBlockSize()*sizeof(int)) return false;
	
	if (ContainsCellIds) {
#if !defined(STAND_ALONE)
         UTL::PinML parentPins = Parent->GetPins();
#endif
	    int pin_index = 0; // in standalone mode, pin_index increments
	    for (vector<int>::iterator pin_it = Pins.begin(); pin_it != Pins.end(); pin_it++, pin_index++) {
		int pin_pgid = *pin_it;

#if !defined(STAND_ALONE)
                // in non-standalone mode, pin_index is relative to the parent's pinlist
                pin_index = parentPins.Find(UTL_GetPinMFromPgid(pin_pgid));
                if (pin_index == -1) continue;
#endif		
		//  create space in tester specific workspace for the data
		status = block_data->InitCellIds(pin_pgid, VectorsPerBlock);
		// get the buffsr to write into 
		int16* cellids  = block_data->GetCellIds(pin_pgid, num_elements);
		if (num_elements > 0 && cellids !=  NULL) {
		    bytes_read = Parent->GetTSBlockData(block_num, (int)XS_WS_PIN_DATA+pin_index, (void*&)cellids, num_elements*sizeof(int16), false, complete_load);
		}
                if (bytes_read != block.GetBlockSize()*sizeof(int16)) return false;
		
	    }
	}
    }
    
    block.SetBlockData(block_data);

    return status;
}

//--------------------------------------------------------------------
// Get the serialized block setup data (num blocks, block offset, block size
// from the TS_PatternWorkSpace object.
//--------------------------------------------------------------------
int* XS_PatternWorkSpace::
GetBlockSetupData(int& num_elements)
    
{
    static vector<int> serialized_blocks;
    
    serialized_blocks.clear();
    serialized_blocks.push_back (Blocks.size());
    vector<XSBlock>::iterator block_it;
    for (block_it = Blocks.begin(); block_it != Blocks.end(); block_it++) {
	int offset = block_it->GetBlockOffset();
	int size = block_it->GetBlockSize();
	serialized_blocks.push_back(offset);
	serialized_blocks.push_back(size);
    }
    num_elements = serialized_blocks.size();
    int* data = &serialized_blocks[0];
    return data;
}

//--------------------------------------------------------------------
// Create the Block Setup data from the serialized data which was read
// from the PatternWorkSpace upstairs.
//--------------------------------------------------------------------
bool XS_PatternWorkSpace::
InitBlockSetupData(int num_elements, int* setup_data)
    
{
    bool status = true;
    if (num_elements == 0) return status;

    int index = 0;
    int num_blocks = setup_data[index++];
    for (int blockIt = 0; blockIt < num_blocks; blockIt++) {
	XSBlock block;
	int block_offset = setup_data[index++];
	int block_size = setup_data[index++];
	block.SetBlockOffset(block_offset);
	block.SetBlockSize(block_size);
	Blocks.push_back(block);
    }
    return status;
}


//--------------------------------------------------------------------
// Causes the current block to be completed, creates a new block and
// moves the BlockData to it, then clears the block data to prepare
// for translating the next block.
//--------------------------------------------------------------------
void XS_PatternWorkSpace::
AddBlock()
{
    if (Mode != XS_WS_SEQ) return;
    XSBlock& old_block = Blocks[CurrentBlock];
    old_block.SetBlockSize(VectorsPerBlock);
    int old_block_offset = old_block.GetBlockOffset();
    XSBlockData* block_data = old_block.GetBlockData();
    if(block_data != NULL) {
	block_data->ClearVectorIds();
	block_data->ClearMicroIds();
    }
    
    CurrentBlock++;
    int num_blocks = Blocks.size();
    if (CurrentBlock >= num_blocks)
	Blocks.resize(CurrentBlock+1);
    XSBlock& new_block = Blocks[CurrentBlock];
    new_block.SetBlockOffset(old_block_offset+VectorsPerBlock);
    new_block.SetBlockData(block_data);
    XSBlock& old_block2 = Blocks[CurrentBlock-1];
    old_block2.SetBlockData(NULL);
}

void XS_PatternWorkSpace::
DebugDump(FILE *fout, int indent) const
{
#if !defined(STAND_ALONE)

    fprintf(fout, "%sDebugDump of XS_PatternWorkSpace \n",
            EV_NS(ev_Indent(indent)));

    for (vector<int>::const_iterator pin_it = Pins.begin(); pin_it != Pins.end(); pin_it++)
    {
        int pin_pgid = *pin_it;
        fprintf(fout, "%s lcellids for pin %d\n", EV_NS(ev_Indent(indent)), pin_pgid);

        int num_blocks = Blocks.size();
        for (int block_index = 0; block_index < num_blocks; block_index++)
        {
            fprintf(fout, "%s Block %d: ", EV_NS(ev_Indent(indent)), block_index);
            int block_size = -1;
            int16* cellids = GetCellIds(block_index, pin_pgid, block_size);
                for (int cell_index = 0; cell_index < block_size; cell_index++)
                    fprintf(fout, "%x ", cellids[cell_index]);
            fprintf(fout, "\n");
        }
    }
#endif
}










