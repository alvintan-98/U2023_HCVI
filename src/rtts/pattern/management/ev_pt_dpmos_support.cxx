/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File: FX1_ev_pt_dpmo.cxx

    Created:  Jim Panopulos,  Date 04-29-2005

    Purpose: DPM Only Scan Pattern Support.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

   ***************************************************************************** */

#include <pattern_load.h>
//#include <dev/VirtArray.h>


const int evP_DpmosPidArray::NUM_CHAN_WORDS = 512/32;  // channels by 32 bits
const unsigned16 evP_DpmosPidArray::MAX_DPM_REPEATS = 2047;

/* ***************************************************************************** */
evP_DpmosPidArray::
evP_DpmosPidArray () :
DPMOSAddrPidArray (BASE_SHMINFO, DEFAULT_DPMOS_PTR, 128, 128),
DPMOSChanPidArray (BASE_SHMINFO, DEFAULT_DPMOS_PTR, 128, 128),
DPMOSSeqTablePidArray (BASE_SHMINFO, DEFAULT_DPMOS_ADDR, 128, 128),
DPMOSPSeqPatternStartCntArray (BASE_SHMINFO, DEFAULT_DPMOS_PTR, 128, 128),
DPMOSPSeqPatternPidArray (BASE_SHMINFO, DEFAULT_DPMOS_PTR, 128, 128),
DPMOSScanChainStartCntPidArray (BASE_SHMINFO, DEFAULT_DPMOS_PTR, 128, 128),
DPMOSScanChainAddrPidArray (BASE_SHMINFO, DEFAULT_DPMOS_PTR, 128, 128),
RptLookup (NULL),
DpmCyclesForPatSeq (0),
SeqTableId (-1)
{
    
}

/* ***************************************************************************** */
evP_DpmosPidArray::
~evP_DpmosPidArray ()
{
    RemoveAddrPidArrays ();
    RemoveChanPidArrays ();
    RemoveScanChainAddrPidArray ();
    RemoveScanChainCntPidArray ();
    RemoveRptLookup ();
}


/* ***************************************************************************** */
void evP_DpmosPidArray::
RemoveAddrPidArrays ()
{
    int num_arrays = DPMOSAddrPidArray.LargestDefined() + 1;
    for (int ii = 0; ii < num_arrays; ii++) {
	if (DPMOSAddrPidArray[ii] != DEFAULT_DPMOS_PTR) {
	    VIntArray *temp = (VIntArray *)DPMOSAddrPidArray[ii];
	    delete temp;  // delete the memory
	    DPMOSAddrPidArray.Zap (ii); // reset to default value;
	}
    }
}


/* ***************************************************************************** */
void evP_DpmosPidArray::
RemoveChanPidArrays ()
{
    int num_arrays = DPMOSChanPidArray.LargestDefined() + 1;
    for (int ii = 0; ii < num_arrays; ii++) {
	if (DPMOSChanPidArray[ii] != DEFAULT_DPMOS_PTR) {
	    VIntArray *temp = (VIntArray *)DPMOSChanPidArray[ii];
	    delete temp;  // delete the memory
	    DPMOSChanPidArray.Zap (ii); // reset to default value;
	}
    }
}


/* ***************************************************************************** */
void evP_DpmosPidArray::
RemoveScanChainCntPidArray ()
{
    int num_arrays = DPMOSScanChainStartCntPidArray.LargestDefined() + 1;
    for (int ii = 0; ii < num_arrays; ii++) {
	if (DPMOSScanChainStartCntPidArray[ii] != DEFAULT_DPMOS_PTR) {
	    VIntArray *temp = (VIntArray *)DPMOSScanChainStartCntPidArray[ii];
	    delete temp;  // delete the memory
	    DPMOSScanChainStartCntPidArray.Zap (ii); // reset to default value;
	}
    }
}


/* ***************************************************************************** */
void evP_DpmosPidArray::
RemoveScanChainAddrPidArray ()
{
    int num_arrays = DPMOSScanChainAddrPidArray.LargestDefined() + 1;
    for (int ii = 0; ii < num_arrays; ii++) {
	if (DPMOSScanChainAddrPidArray[ii] != DEFAULT_DPMOS_PTR) {
	    VIntArray *temp = (VIntArray *)DPMOSScanChainAddrPidArray[ii];
	    delete temp;  // delete the memory
	    DPMOSScanChainAddrPidArray.Zap (ii); // reset to default value;
	}
    }
}


/* ***************************************************************************** */
void evP_DpmosPidArray::
RemoveRptLookup ()
{
    delete []RptLookup;
    RptLookup = NULL;
}


/* ***************************************************************************** */
VIntArray *evP_DpmosPidArray::
GetAddrArray (int32 pid, boolean create_array)
{
    if ((pid < 0) || (pid == TR_NO_INT))
	return NULL;

    VIntArray *arr = (VIntArray *)DPMOSAddrPidArray[pid];
    if ((arr == DEFAULT_DPMOS_PTR) && (create_array == TRUE)) {
	// need to create an array at this location.
	arr = new VIntArray (BASE_SHMINFO, DEFAULT_DPMOS_ADDR, 128, 128);
	DPMOSAddrPidArray[pid] = reinterpret_cast<uintptr_t>(arr); // 32_to_64_porting
    }
    return arr;
}




/* ***************************************************************************** */
VIntArray *evP_DpmosPidArray::
GetScanChainAddrArray (int32 pid, boolean create_array)
{
    if ((pid < 0) || (pid == TR_NO_INT))
	return NULL;
    
    VIntArray *arr = (VIntArray *)DPMOSScanChainAddrPidArray[pid];
    if ((arr == DEFAULT_DPMOS_PTR) && (create_array == TRUE)) {
	// need to create an array at this location.
	arr = new VIntArray (BASE_SHMINFO, DEFAULT_DPMOS_ADDR, 128, 128);
	DPMOSScanChainAddrPidArray[pid] = reinterpret_cast<uintptr_t>(arr);  // 32_to_64_porting - There is a sustaining problem here: operator '[]' 
                                                                         // of VIntPtrArray returns int64_t which is signed, but reinterpret_cast<uintptr_t>(arr)
                                                                         // is unsigned (pointer)
    }
    return arr;
}


/* ***************************************************************************** */
VIntArray *evP_DpmosPidArray::
GetScanChainCntArray (int32 pid, boolean create_array)
{
    if ((pid < 0) || (pid == TR_NO_INT))
	return NULL;
    
    VIntArray *arr = (VIntArray *)DPMOSScanChainStartCntPidArray[pid];
    if ((arr == DEFAULT_DPMOS_PTR) && (create_array == TRUE)) {
	// need to create an array at this location.
	arr = new VIntArray (BASE_SHMINFO, DEFAULT_DPMOS_ADDR, 128, 128);
	DPMOSScanChainStartCntPidArray[pid] = reinterpret_cast<uintptr_t>(arr); // 32_to_64_porting - There is a sustaining problem here: operator '[]' 
                                                                            // of VIntPtrArray returns int64_t which is signed, but reinterpret_cast<uintptr_t>(arr)
                                                                            // is unsigned (pointer)
    }
    return arr;
}


/* ***************************************************************************** */
// Stuff the address of the background vector into the correct array based on pid
void evP_DpmosPidArray::
StuffBkgndVectorAddress (int32 pid, int32 addr)
{
    if ((pid < 0) || (pid == TR_NO_INT) || (addr < 0))
	return;

    // Get the array of addresses for this pid.
    // Add the address in the correct position in the array
    // so the addresses are sequential with the smallest address in loacation 0
    VIntArray &temp = *GetAddrArray (pid, TRUE);
    int num_elements = temp.LargestDefined () + 1;
    if (num_elements <= 0) {
	// First entry in array
	temp[0] = addr;
    }
    else if (addr > temp[num_elements - 1]) {
	temp[num_elements] = addr;
    }
    else {
	// addr goes somewhere in the middle of the array
	// search for the index where to insert the address
	int index = search_array (temp.GetArray (), addr, 0, num_elements - 1);
	if (temp[index] == addr)
	    return;  // already have this address in the array
	temp.Skootch (index);
	temp[index] = addr;
   }
}


/* ***************************************************************************** */
// Remove Background addresses for this block.
void evP_DpmosPidArray::
RemoveBkgndVectorAddress (int32 pid, int32 start_addr, int32 end_addr)
{
       if ((pid < 0) || (pid == TR_NO_INT) || (start_addr < 0) || (end_addr < 0))
	   return;
    
    VIntArray *temp = GetAddrArray(pid);  // don't create array, just check if it exists
    if (temp == DEFAULT_DPMOS_PTR)
	return;
    
    // Remove all addresses between start_addr and end_addr
    VIntArray &arr = *temp;
    int num_elements = arr.LargestDefined () + 1;
    if (num_elements <= 0)
	return;
    if (start_addr > arr[num_elements - 1])
	return;
    int start_index = search_array (arr.GetArray (), start_addr, 0, num_elements - 1);
    int end_index = search_array (arr.GetArray (), end_addr, 0, num_elements - 1);
    if (end_addr < arr[end_index])
	end_index--;
    for (int ii = start_index; ii <= end_index; ii++) {
	arr.Zap (ii);  // reset the index location
    }
    if (end_index < num_elements - 1) {  // need to squeeze the empty cells out
	for (int ii = start_index; ii <= end_index; ii++) {
	    arr.Squeeze (start_index); 
	}
    } 
}




/* ***************************************************************************** */
// Returns the index of the value greater than or equal to val..
// Subtract 1 from index to get the correct background vector.
/* Here's an example of the search
Array[0]=1 Array[1]=3 Array[2]=7 Array[3]=12 Array[4]=15 Array[5]=21 
val=0,  index=0, Array[0]=1
val=1,  index=0, Array[0]=1
val=2,  index=1, Array[1]=3
val=3,  index=1, Array[1]=3
val=4,  index=2, Array[2]=7
val=5,  index=2, Array[2]=7
val=6,  index=2, Array[2]=7
val=7,  index=2, Array[2]=7
val=8,  index=3, Array[3]=12
val=9,  index=3, Array[3]=12
val=10, index=3, Array[3]=12
val=11, index=3, Array[3]=12
val=12, index=3, Array[3]=12
val=13, index=4, Array[4]=15
val=14, index=4, Array[4]=15
val=15, index=4, Array[4]=15
val=16, index=5, Array[5]=21
val=17, index=5, Array[5]=21
val=18, index=5, Array[5]=21
val=19, index=5, Array[5]=21
val=20, index=5, Array[5]=21
val=21, index=5, Array[5]=21
val=22, index=5, Array[5]=21
val=23, index=5, Array[5]=21
val=24, index=5, Array[5]=21
*/
int evP_DpmosPidArray::
search_array (int Array[], int32 val, int32 start_index, int32 end_index)
{
    int middle = ((end_index - start_index) / 2) + start_index; 
    int lo_index = (middle - 1) < start_index ? start_index : middle - 1;
    int hi_index = (middle + 1) > end_index ? end_index : middle + 1;

    int ck_val = Array[middle];
    int lo_val = Array[lo_index];
    int hi_val = Array[hi_index];

    if (ck_val == val)
	return middle;
    else if (lo_val == val)
	return lo_index;
    else if (hi_val == val) 
	return hi_index;
    else if ((lo_val < val) && (ck_val > val))
	return middle;
    else if ((val < lo_val) && (lo_index == start_index))
	     return lo_index;
    else if ((ck_val < val) && (hi_val > val))
	return hi_index;
    else if ((val > hi_val) && (hi_index == end_index))
	return hi_index;
    else if (ck_val > val)
	return search_array (Array, val, start_index, middle);
    else 
	return search_array (Array, val, middle, end_index);
}











/* ***************************************************************************** */
// Stuff the scan chain cycle count into the correct array given by pid
void evP_DpmosPidArray::
StuffScanChainData (int32 pid, int32 addr, int32 start_cnt)
{
    if ((pid < 0) || (pid == TR_NO_INT) || (start_cnt < 0) || (addr < 0))
	return;

    // Get the array of addresses for this pid.
    // Add the address in the correct position in the array
    // so the addresses are sequential with the smallest address in loacation 0
    VIntArray &addr_arr = *GetScanChainAddrArray (pid, TRUE);
    VIntArray &cnt_arr = *GetScanChainCntArray (pid, TRUE);
    int num_elements = cnt_arr.LargestDefined () + 1;
    if (num_elements <= 0) {
	// First entry in array
	cnt_arr[0] = start_cnt;
	addr_arr[0] = addr;
    }
    else if (start_cnt > cnt_arr[num_elements - 1]) {
	cnt_arr[num_elements] = start_cnt;
	addr_arr[num_elements] = addr;
    }
    else {
	// addr goes somewhere in the middle of the array
	// search for the index where to insert the address
	int index = search_array (cnt_arr.GetArray (), start_cnt, 0, num_elements - 1);
	if (cnt_arr[index] == start_cnt)
	    return;  // already have this count in the array
	cnt_arr.Skootch (index);
	cnt_arr[index] = start_cnt;
	addr_arr.Skootch (index);
	addr_arr[index] = addr;
   }
}


/* ***************************************************************************** */
// Remove scan chain cnt and addr for this block.
// The last address of the previous block is also stored in the array
void evP_DpmosPidArray::
RemoveScanChainData (int32 pid, int32 start_addr, int32 end_addr)
{
    if ((pid < 0) || (start_addr < 0) || (end_addr < 0))
	return;
    
    VIntArray *addr_temp = GetScanChainAddrArray(pid);  // don't create array, just check if it exists
    VIntArray *cnt_temp = GetScanChainCntArray(pid);  // don't create array, just check if it exists
    if ((addr_temp == DEFAULT_DPMOS_PTR) || (cnt_temp == DEFAULT_DPMOS_PTR))
	return;
    
    // Remove all addresses between start_addr and end_addr    
    VIntArray &addr_arr = *addr_temp;
    VIntArray &cnt_arr = *cnt_temp;
    int num_elements = addr_arr.LargestDefined () + 1;
    if (num_elements <= 0)
	return;
    if (start_addr > addr_arr[num_elements - 1])
	return;
    int start_index = search_array (addr_arr.GetArray (), start_addr, 0, num_elements - 1);
    int end_index = search_array (addr_arr.GetArray (), end_addr, 0, num_elements - 1);
    if (end_addr < addr_arr[end_index])
	end_index--;
    for (int ii = start_index; ii <= end_index; ii++) {
	addr_arr.Zap (ii);  // reset the index location
	cnt_arr.Zap (ii);  // reset the index location
    }
    if (end_index < num_elements - 1) {  // need to squeeze the empty cells out
	for (int ii = start_index; ii <= end_index; ii++) {
	    addr_arr.Squeeze (start_index);
	    cnt_arr.Squeeze (start_index);
	}
    } 
}


/* ***************************************************************************** */
// Removes the last entry in the array if it has the specified addr. This is used
// to remove the entry for the last vector of the group (used for getting the count
// for the start of the next block. after the count has been determined the entry
// is removed.
void evP_DpmosPidArray::
RemoveLastScanChainData (int32 pid, int addr)
{
    if ((pid < 0) || (addr < 0) )
	return;
    
    VIntArray *addr_temp = GetScanChainAddrArray(pid);  // don't create array, just check if it exists
    VIntArray *cnt_temp = GetScanChainCntArray(pid);  // don't create array, just check if it exists
    VIntArray &cnt_arr = *cnt_temp;
    VIntArray &addr_arr = *addr_temp;
    int num_elements = addr_arr.LargestDefined () + 1;
    if (addr_arr[num_elements-1] == addr)
      {
	addr_arr.Zap (num_elements-1);  // reset the index location
	cnt_arr.Zap (num_elements-1);  // reset the index location
      }
    else
      RemoveScanChainData(pid, addr, addr);
}




/* ***************************************************************************** */
// Generate DPM Repeat Lookup Table
void evP_DpmosPidArray::
GenerateDpmRepeats ()
{
    // The algorithm is as follows:
    // 1) XNOR bit 0 and bit 2.  
    // 2) Left Shift 11 bit word
    // 3) Place the XNOR value in bit 10 of new word.
  
    if (RptLookup == NULL) {
	RptLookup = new struct DPMOS_RepeatLookupT[MAX_DPM_REPEATS];
    	unsigned counter = 0;
	RptLookup[0].RandomValue = 0;
	RptLookup[0].ActualRepeat = 0;
	for (int ii = (MAX_DPM_REPEATS - 1); ii > 0; ii--) {
	 
	    // only want to shift 11 bits of the counter.
	    unsigned bit0 = counter & BIT_0;
	    unsigned bit2 = (counter & BIT_2) >> 2;
	    unsigned bit10 = ((~(bit0 ^ bit2)) << 10) & BIT_10;
	    counter >>= 1; // left shift the counter
	    counter = ((counter & 0x3FF) | bit10) & 0x7FF; // OR pieces to create new counter
	    
	    RptLookup[ii].RandomValue = counter;
	    RptLookup[counter].ActualRepeat = ii;
 	}
    }
}


/* ***************************************************************************** */
// Return the user repeat count given the scrambled count
unsigned16 evP_DpmosPidArray::
GetUsrRepeatCount (unsigned16 random_repeat)
{
    if (random_repeat < MAX_DPM_REPEATS) {
	GenerateDpmRepeats ();
	return  RptLookup[random_repeat].ActualRepeat;
    }
    return 0;
}


/* ***************************************************************************** */
// Return the cycle count from the end of the previous block
int32 evP_DpmosPidArray::
GetScanBlockStartCount (int32 pid, int32 start_addr)
{
    int cycle_cnt = 0;

    if ((pid < 0) || (pid == TR_NO_INT) || (start_addr < 0))
	return cycle_cnt;

    VIntArray *addr_temp = GetScanChainAddrArray(pid);  // don't create array, just check if it exists
    VIntArray *cnt_temp = GetScanChainCntArray(pid);  // don't create array, just check if it exists
    if ((addr_temp == DEFAULT_DPMOS_PTR) || (cnt_temp == DEFAULT_DPMOS_PTR))
   	return cycle_cnt;

    VIntArray &addr_arr = *addr_temp;
    VIntArray &cnt_arr = *cnt_temp;
    int num_elements = addr_arr.LargestDefined () + 1;
    if (num_elements <= 0)
	return cycle_cnt;

    // Want the address of the end of the previous block.
    int32 end_addr = start_addr - 1;
    if (end_addr >  addr_arr[num_elements - 1])
	return cycle_cnt;
    if (end_addr < addr_arr[0])
	return cycle_cnt;

    if (end_addr ==  addr_arr[num_elements - 1])
	return cnt_arr[num_elements - 1];

    int end_index = search_array (addr_arr.GetArray (), end_addr, 0, num_elements - 1);
    cycle_cnt = cnt_arr[end_index];  // index is the index of the given address.

    return cycle_cnt;
}












