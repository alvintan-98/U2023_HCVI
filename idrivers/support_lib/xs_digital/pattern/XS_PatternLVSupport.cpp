//============================================================================================================
//
//  Copyright (C) LTX-Credence 2012
//                ALL RIGHTS RESERVED
//
//  Authors:  Gary Tellgren & Jim Mosley
//
//  Module:  XS_PatternLVSupport.cpp
//
//  Created: Nov 6, 2012
//
//  Description:
//
//  This file contains the class methods for the X-Series instrument Load Variant Pattern Xref classes.
//  These classes are used to cross reference and translate addresses for patterns loaded on X-Series
//  instruments.
//
//============================================================================================================

#define TPA 1
#include "RegHandler.hxx"
#include <XS_PatternLVSupport.h>
#include <iostream>
using namespace TSPatternSupportUtils;
using namespace std;

//============================================================================================================
//
//  XSGenericToCpmDpmXref
//
//
//  The XSGenericToCpmDpmXref class is used as a cross reference between a generic pattern and
//  the resultant CPM and DPM patterns. The class contains an entry for each location a
//  switch to DPM occurs. The entry contains the GernicPattern address, the DPM End address,
//  and the CPM End address. 
//
//  a simple pattern example for splitting a Generic pattern follows.
//
//    ExpSource  ---------->  CPM                          DPM               
//
//     0  S00                  0 S00  LDA dpm0             dpm0 0 S02             
//     1  S00 rpt 29           1 S00  rpt 29                    1 S03 rpt 100000  
//     2  S01 rpt 44           2 S01  rpt 44                    2 S04 rpt 100     
//     3  S02                  3 DDD  rpt 101502, sdp           3 S05 rpt 400     
//     4  S03 rpt 100000       4 S08  LC1 100                   4 S06             
//     5  S04 rpt 100          5 S09  rpt 25, sdp               5 S07 rpt 1000    
//     6  S05 rpt 400          6 S10  COND                      6 S09 rpt 25      
//     7  S06                  $loop                       dpm1 7 S12 rpt 20      
//     8  S07 rpt 1000         7 S11  LDA dpm1                  8 S13 rpt 50      
//     9  S08 LC1 100          8 S11  rpt 99                    9 S14             
//    10  S09 rpt 25           9 DDD  rpt 102571, sdp          10 S15 rpt 100000  
//    11  S10 COND            10 S18  endl loop                11 S16 rpt 2000    
//    $loop                   11 DDD  rpt 103500, sdp          12 S17 rpt 500     
//    12  S11                                                  13 S19 rpt 100000  
//    13  S11 rpt 99                                           14 S20 rpt 2000    
//    14  S12 rpt 20                                           15 S21 rpt 500     
//    15  S13 rpt 50                                           16 S22 rpt 500     
//    16  S14                                                  17 S23 rpt 500     
//    17  S15 rpt 100000                                                                 .
//    18  S16 rpt 2000             SourceToCpmDpmXref                                                      .
//    19  S17 rpt 500                                                                  
//    20  S18 endl1 loop           (Addr) (Orig) (New)                                                                     
//    21  S19 rpt 100000           Source  Dpm    Cpm                                                      
//    22  S20 rpt 2000           *    3     0      3                                                       
//    23  S21 rpt 500            *   10     6      5                                                       
//    24  S22 rpt 500            *   14     7      9                                                       
//    25  S23 rpt 500            *   21    13     11                                                       
//
//   The following describes how this object uses the Xref data to convert from
//   Generic address to CPM/DPM and how to convert from CPM/DPM to Generic.
//
//   Source -> CPM/DPM
//
//   1. Given the source addr, find the entry in the SourceAddrs that is less than
//      or equal to that address. If there are no entries less than or equal to
//      it the address is CPM and the value is equal to the source address.
//
//   2. If an match is found, get the offsets from the SourceAddr[match_index]. 
//      if (match is last_entry) 
//        num_dpm_vectors = DPMSize - DpmEnd[match_index];
//      else
//	  num_dpm_vectors = DpmEnd[match_index+1] -  DpmEnd[match_index];
//    
//      next_cpm_orig_vec = SourceAddr[match_index] + num_dpm_vectors;
//      if (source addr >= next_cpm_orig_vec)
//        source addr is CPM; CpmAddr =  CpmEnd[match_index] + (source_addr - next_cpm_orig_vec) +1;
//      else
//        source addr is DPM; DpmAddr = (source_addr - SourceAddr[match_index]) + DpmEnd[match_index];
//
//     CPM -> Source
//
//     1. Given the CPM addr, find the entry in the CpmEnd that is less than
//        or equal to that address. If there are no entries less than or equal to
//        it the address is equal to the source address.
//
//     2.   If (match not found) Source = CpmAddr;
//          else
//          {
//            if (match is last_entry) 
//	         num_dpm_vectors = DPMSize - DpmEnd[match_index];
//            else
//	         num_dpm_vectors = DpmEnd[match_index+1] -  DpmEnd[match_index];
//
//            next_cpm_orig_vec = SourceAddr[match_index] + num_dpm_vectors;
//            offset  = CPMAddr - CpmEnd[match_index];
//            source_end_addr = next_cpm_orig_vec + offset - 1;
//            if (CPMAddr ==  CpmEnd[match_index])
//              // this is the vector with a rpt that expands to mutiple dpm locations.
//              source_start_addr = SourceAddr[match_index];
//            else
//              source_start_addr = source_end_addr;
//            }
//
//
//     DPM -> Source
//
//     if (dpm_addr >= DPMSize) dpm_addr = -1; // not vector in the source pattern.
//     dpm_addr = GetSourceAddr(DpmSource,...)
//     return dpm_addr;
//
//============================================================================================================

//-----------------------------------------------------------------------------
//
//  XSGenericToCpmDpmXref::XSGenericToCpmDpmXref
//  
//  Description:
//
//  Class constructor
//
//-----------------------------------------------------------------------------

XSGenericToCpmDpmXref::XSGenericToCpmDpmXref() :
  TSPatternAddrXref(true),
  NumDpmVectors(-1)  
{
}

//-----------------------------------------------------------------------------
//
//  XSGenericToCpmDpmXref::XSGenericToCpmDpmXref(const XSGenericToCpmDpmXref&)
//
//  Description:
//
//  Class copy constructor
//
//-----------------------------------------------------------------------------

XSGenericToCpmDpmXref::XSGenericToCpmDpmXref(const XSGenericToCpmDpmXref& cpmDpmXref) :
  TSPatternAddrXref(cpmDpmXref),
  NumDpmVectors(cpmDpmXref.NumDpmVectors)
{
}

//-----------------------------------------------------------------------------
//
//  XSGenericToCpmDpmXref::~XSGenericToCpmDpmXref
// 
//  Description:
//
//  Class destructor
//
//-----------------------------------------------------------------------------

XSGenericToCpmDpmXref::~XSGenericToCpmDpmXref()
{
}
 


//-----------------------------------------------------------------------------
//
//  XSGenericToCpmDpmXref::AddGenericEntry
//
//  Description:
//  
//  Adds an entry into the Xref used to convert between Generic and DPM/CPM locations.
//
//-----------------------------------------------------------------------------

void XSGenericToCpmDpmXref::AddGenericEntry (int generic_addr, int dpm_end, int cpm_end)
{
  AddEntry(generic_addr, dpm_end, cpm_end);
}

//-----------------------------------------------------------------------------
//
//  XSGenericToCpmDpmXref::GetDestAddr
//
//  Description:
//
//  Returns the location of the generic address. If the destination address is
//  CPM, the return value cpm_address will be true, if the destination address is
//  in DPM the cpm_address parameter will be false). The dest_start and dest_addr
//  are the start and end address of the vector . The return value will be true
//  if dest_start and dest_end are the same, and false if they are different.
//
//-----------------------------------------------------------------------------

int XSGenericToCpmDpmXref::GetDestAddr (int generic_addr, bool& cpm_address, int& dest_start, int& dest_end)
{
  // if there are no entries in the xref the pattern contains only CPM vectors
  cpm_address = true;
  dest_start = generic_addr;
  dest_end = generic_addr;

  if (num_elements == 0)
    {
      return true;
    }
    
    int match_index = -1;
    int* search_addrs =  Addrs.GetArray();
    int  search_addrs_size = num_elements;

    int* dpm_end = OrigEnd.GetArray();
    int  dpm_end_size = num_elements;

    int* cpm_end = NewEnd.GetArray();
    int  cpm_end_size = num_elements;
    
    int match_value = 0;
    int offset = 0;

    // find the EndAddr element that matches the addr passed in
    match_index = FindMatch(search_addrs, search_addrs_size, generic_addr);
    if (match_index >= 0) 
    {

      // Now determine whether the vector is in CPM or DPM 
      int num_dpm_vectors = 0;
      int next_cpm_vector = 0;
					       
      // get the generic location where the last swith to DPM occured.
      match_value = search_addrs[match_index];
      offset = generic_addr - match_value;           // get the offset from the matched address

      // get the number of dpm vectors that were added starting at this generic vector address
      if (match_index == num_elements-1)
	num_dpm_vectors  = NumDpmVectors - dpm_end[match_index];
      else 
	num_dpm_vectors = dpm_end[match_index+1] - dpm_end[match_index];

      // find the location in the generic pattern where the next CPM vector occurs
      next_cpm_vector = search_addrs[match_index] + num_dpm_vectors;
      if (generic_addr >= next_cpm_vector)
	{
	  // the vector is a CPM vector
	  cpm_address = true;
	  dest_start = cpm_end[match_index] + (generic_addr - next_cpm_vector) + 1;
	  dest_end = dest_start;
	}
      else
	{
	  // the vector is a DPM vector
	  cpm_address = false;
	  dest_start = dpm_end[match_index] + offset;
	  dest_end = dest_start;
	}
    }
    
    return true;
}

//-----------------------------------------------------------------------------
// 
//  XSGenericToCpmDpmXref::GetOrigAddr
//
//  Description:
//
//  Get the original vector location in the generic pattern source for the specified
//  location. The cpm_address parameter is used to specify the address is a CPM
//  address (true) or a DPM address (false).  Returns true if the  generic addr
//  references only one vector.
//
//-----------------------------------------------------------------------------

int XSGenericToCpmDpmXref::GetOrigAddr (int addr, bool cpm_address, int& generic_start_addr, int& generic_end_addr) const
{ 
  generic_start_addr = addr;
  generic_end_addr = addr;
  if (num_elements == 0)
    {
      return true;
    }
  
  int match_index = -1;
  int* generic_addrs = Addrs.GetArray();
  int  generic_addrs_size = num_elements;
  
  int* dpm_end = OrigEnd.GetArray();
  int  dpm_end_size = num_elements;
  
  int* cpm_end = NewEnd.GetArray();
  int  cpm_end_size = num_elements;
  
  int offset = 0;
  
  if (cpm_address)
    {
      // find the cpm_addr element that matches the addr passed in
      match_index = FindMatch(cpm_end, cpm_end_size, addr);
      if (match_index >= 0)
	{
	  int num_dpm_vectors = 0;
	  int next_cpm_vector = 0;
	  // get the number of dpm vectors that were added starting at the generic_addrs[match_index]
	  if (match_index == cpm_end_size -1)
	    // entry is the last entry in the lookup use NumDpmVectors to get number of dpm vectors
	    num_dpm_vectors = NumDpmVectors - dpm_end[match_index];
	  else
	    num_dpm_vectors = dpm_end[match_index+1] - dpm_end[match_index];
	  
	  // find the location of the next cpm vector
	  next_cpm_vector = generic_addrs[match_index] + num_dpm_vectors;
	  generic_end_addr = next_cpm_vector + (addr - cpm_end[match_index]) -1;
	  if (addr == cpm_end[match_index])
	    generic_start_addr = generic_addrs[match_index];
	  else
	    generic_start_addr = generic_end_addr;
	}
    }
  else
    {
      generic_end_addr = generic_start_addr = -1;
      if (addr < NumDpmVectors)
	{
	  match_index = FindMatch(dpm_end, dpm_end_size, addr);
	  if (match_index >= 0) 
	    {
	      offset = addr - dpm_end[match_index];
	      generic_end_addr = generic_start_addr = generic_addrs[match_index] + offset;
	    }
	}
    }
    
    
    return (generic_start_addr == generic_end_addr);
}


//-----------------------------------------------------------------------------
//
//  XSGenericToCpmDpmXref::Serialize
//
//  Description:
//
//  Save the XSGenericToCpmDpmXref data to persistent storage for later use.
//
//-----------------------------------------------------------------------------

void XSGenericToCpmDpmXref::Serialize(IntVector& data) const
{
    unsigned int size = GetSerializedSize();
    data.reserve(data.size() + size);                                       // Reserve space to store objects data members
    data.push_back(static_cast<int>(XREF_TYPE_XS_GENERIC_TO_CPM_DPM_XREF)); // Save header type
    data.push_back(static_cast<int>(size));                                 // Save header size
    data.push_back(static_cast<int>(use_compression));                      // Save use_compression member as int
    data.push_back(static_cast<int>(invalid));                              // Save invalid member.
    data.push_back(static_cast<int>(num_elements));                         // Save num_elements member.
    SerializeArray(Addrs, data);                                            // Save the Addr member
    SerializeArray(OrigEnd, data);                                          // Save the OrigEnd member
    SerializeArray(NewEnd, data);                                           // Save the NewEnd member
    data.push_back(NumDpmVectors);                                          // Save the NumDpmVectors member.
}


//-----------------------------------------------------------------------------
//
//  XSGenericToCpmDpmXref::Deserialize
//
//  Description:
//
//  Read the data for a XSGenericToCpmDpmXref object back from persistent storage.
//
//-----------------------------------------------------------------------------

unsigned int XSGenericToCpmDpmXref::Deserialize(const IntVector& data, const unsigned int& startIdx)
{
    unsigned int idx = startIdx;
    XrefTypes type = static_cast<XrefTypes>(data[idx++]);        // Read header type
    unsigned int size = static_cast<unsigned int>(data[idx++]);  // Read header size

    if (type != XREF_TYPE_XS_GENERIC_TO_CPM_DPM_XREF)
        return 0;                                                // Type Mismatch Error

    use_compression = static_cast<bool>(data[idx++]);            // Read the use_compression member from buffer
    invalid = static_cast<bool>(data[idx++]);                    // Read the invalid member from buffer
    num_elements = data[idx++];                                  // Read the num_elements member from buffer

    idx = DeserializeArray(Addrs, data, idx);                    // Read the Addr member from buffer
    idx = DeserializeArray(OrigEnd, data, idx);                  // Read the OrigEnd member from buffer
    idx = DeserializeArray(NewEnd, data, idx);                   // Read the the NewEnd member from buffer
    NumDpmVectors = data[idx++];

    if (size != (idx - startIdx))
        return 0;                                                // Size Mismatch Error

    return idx;
}


//-----------------------------------------------------------------------------
//
//  XSGenericToCpmDpmXref::GetSerializedSize
//
//  Description:
//
//  Calculate the size (in ints) of the buffer needed to store the serialized this object.
//
//-----------------------------------------------------------------------------
unsigned int XSGenericToCpmDpmXref::GetSerializedSize(void) const
{
    // Size needed to store header type, header size, use_compression, invalid, num_elements, Addr, OrigEnd, and NewEnd,
    // and NumDpmVectors data members.

    return (6 + (3 + (Addrs.LargestDefined() + OrigEnd.LargestDefined() + NewEnd.LargestDefined() + 3)));
}


//======================================================================================================
//
//  XSGenericPatXref
//
//  Description:
//
//  Lookup for Generic Patterns. This lookup is used to convert between Generic pattern
//  locations and Cpm/Dpm locations, or for Cpm -> Generic/ Dpm -> Generic locations. When a
//  Generic pattern is split, it is done in three phases, each of these phases has their own
//  xref. This object combines all these Xrefs into a single interface. The split process first
//  expands rpts (if required) to make room for the LDA instruction. Next the pattern is split
//  between CPM and DPM, and then VirtualRepeats are processed. Each of these operations has
//  its own XRef which are contained in this object.
//
//======================================================================================================

//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::XSGenericPatXref
//
//  Description:
//
//  Class constructor.
//
//-----------------------------------------------------------------------------

XSGenericPatXref::XSGenericPatXref(int group_size):
  GenericToCpmDpm(),
  GenericExp(false),
  CpmVrpt(false),
  DpmVrpt(false),
  GroupSize(group_size)
{
}

//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::XSGenericPatXref
//
//  Description:
//
//  Class constructor.
//
//-----------------------------------------------------------------------------

XSGenericPatXref::XSGenericPatXref(const XSGenericPatXref& genericPatXref):
  GenericToCpmDpm(genericPatXref.GenericToCpmDpm),
  GenericExp(genericPatXref.GenericExp),
  CpmVrpt(genericPatXref.CpmVrpt),
  DpmVrpt(genericPatXref.DpmVrpt),
  GroupSize(genericPatXref.GroupSize)
{
}


//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::~XSGenericPatXref
//
//  Description:
//
//  Class destructor.
//
//-----------------------------------------------------------------------------

XSGenericPatXref::~XSGenericPatXref()
{
}

//-----------------------------------------------------------------------------
// Total number of xref elements (add together num elements for all xrefs).
//-----------------------------------------------------------------------------
int XSGenericPatXref::
GetNumElements() const 
{
    int totalElements = 0;
    totalElements += GenericExp.GetNumElements();
    totalElements += GenericToCpmDpm.GetNumElements();
    totalElements += CpmVrpt.GetNumElements();
    totalElements += DpmVrpt.GetNumElements();
    return totalElements;
}

//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::AddGenericExpEntry
//
//  Description:
//
//  Add an entry to the GenericExp Xref
//
//-----------------------------------------------------------------------------

void XSGenericPatXref::AddGenericExpEntry (int generic_addr, int new_end)
{
  GenericExp.AddEntry(generic_addr, 0, new_end);
}


//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::AddGenericCpmDpmEntry
//
//  Description:
//
//  Adds an entry into the CpmDpmXref used to convert between Generic and DPM/CPM locations.
//
//-----------------------------------------------------------------------------

void XSGenericPatXref::AddGenericCpmDpmEntry (int generic_addr, int dpm_end, int cpm_end)
{
  GenericToCpmDpm.AddGenericEntry(generic_addr, dpm_end, cpm_end);
}


//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::AddCpmVRptEntry
//
//  Description:
//
//  Add an entry to the CpmVrptXref
//
//-----------------------------------------------------------------------------
void XSGenericPatXref::AddCpmVRptEntry (int cpm_addr, int new_end)
{
  CpmVrpt.AddEntry(cpm_addr, 0, new_end);
}


//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::AddDpmVRptEntry
//
//  Description:
//
//  Add an entry to the DpmVrptXref
//
//-----------------------------------------------------------------------------

void XSGenericPatXref::AddDpmVRptEntry (int dpm_addr, int new_end)
{
  DpmVrpt.AddEntry(dpm_addr, 0, new_end);
}


//-----------------------------------------------------------------------------
//
// XSGenericPatXref::GetDestAddr
//
// Description:
//
// Returns the location of the generic address in the destination pattern. If 
// the destination address is CPM, the return value cpm_address will be true,
// if the destination address is in DPM the cpm_address parameter will be false).
// The dest_start and dest_addr are the start and end address of the vector. 
// The return value will be true if dest_start and dest_end are the same, 
// and false if they are different.
//
//-----------------------------------------------------------------------------

int XSGenericPatXref::GetDestAddr (int generic_addr, bool& cpm_address, int& start_addr, int& end_addr)
{
  int cpm_exp_start = 0;
  int cpm_exp_end = 0;
  int single_loc = 0;
  int generic_exp_single_loc = 0;

  int offset = generic_addr % GroupSize;
  generic_addr /= GroupSize;

  // get the location in the generic expanded pattern

  generic_exp_single_loc = GenericExp.GetDestAddr(generic_addr, cpm_exp_start, cpm_exp_end);

  // convert the generic expanded pattern location to Cpm/Dpm
  int generic_dest_start = 0;
  int generic_dest_end = 0;
  single_loc = GenericToCpmDpm.GetDestAddr(cpm_exp_start, cpm_address, generic_dest_start, generic_dest_end);

  // process VirtualRepeats, take into account the rpt expanssion due to virtual repeats.

  if (cpm_address)
    single_loc = CpmVrpt.GetDestAddr(generic_dest_start, start_addr, end_addr);
  else
    single_loc = DpmVrpt.GetDestAddr(generic_dest_start, start_addr, end_addr);

  // check to see if the generic source at this address was expanded to more than one vector.
  // this will happen when a rpt is converted to a LDA + rpt.

  if (generic_exp_single_loc == false)
  {
      // get the location for the cpm_exp_end in the Cpm/Dpm pattern, this will always be a single vector
      single_loc = GenericToCpmDpm.GetDestAddr(cpm_exp_end, cpm_address, generic_dest_start, generic_dest_end);

      // process VirtualRepeats, take into account the rpt expansion due to virtual repeats.
      // start_addr has already been determined, the following will find the end_addr only thus
      // we use the temp_start_addr and ignore its value.
      int temp_start_addr = 0;
      if (cpm_address)
	single_loc = CpmVrpt.GetDestAddr(generic_dest_end, temp_start_addr, end_addr);
      else
	single_loc = DpmVrpt.GetDestAddr(generic_dest_end, temp_start_addr, end_addr);

      // the original vector was expanded to multiple vectors.
      single_loc = false;
  }

  start_addr = start_addr*GroupSize + offset;
  end_addr = end_addr*GroupSize + offset;

  return single_loc;
}


//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::GetOrigAddr
//  
//  Description:
//
//  Get the original vector location in the generic pattern source for the specified
//  location. The cpm_address parameter is used to specify the address is a CPM
//  address (true) or a DPM address (false).  Returns true if the  generic addr
//  references only one vector.
//
//-----------------------------------------------------------------------------

int XSGenericPatXref::GetOrigAddr (int address, bool cpm_address, int& orig_start_addr, int& orig_end_addr)
{
  int dest_start = 0;
  int dest_end = 0;
  int single_loc = 0;

  int offset = address % GroupSize;
  address /= GroupSize;

  // process virtual repeats, note: translating between Dpm/Cpm with VirtRpt to without VirtRpt
  // will always translated to a single location, thus single_loc is not used after this conversion.
  if (cpm_address)
      single_loc = CpmVrpt.GetOrigAddr(address, dest_start, dest_end);
  else
      single_loc = DpmVrpt.GetOrigAddr(address, dest_start, dest_end);

  // convert between CPM/DPM and Generic Expanded pattern
  int generic_exp_start = 0;
  int generic_exp_end = 0;
  int generic_single_loc = false;
  generic_single_loc = GenericToCpmDpm.GetOrigAddr(dest_start, cpm_address, generic_exp_start, generic_exp_end);

  // convert the Expand Generic start address back to one or more generic locations. Translating
  // between the GenericExpanded pattern and the Generic will always be a single location.
  single_loc = GenericExp.GetOrigAddr(generic_exp_start, orig_start_addr, orig_end_addr);

  if (generic_single_loc == false)
    {
      // convert the Expand Generic end address back to one or more generic locations
      // start_addr has already been determined, the following will find the end_addr only thus
      // we use the temp_start_addr and ignore its value.
      int temp_start_addr = 0;
      // get the start location in the generic pattern
      single_loc = GenericExp.GetOrigAddr(generic_exp_end, temp_start_addr, orig_end_addr);
      single_loc = false;
   }

  orig_start_addr = orig_start_addr*GroupSize + offset;
  orig_end_addr = orig_end_addr*GroupSize + offset;
  
  return single_loc;
}


//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::Serialize
//
//  Description:
//
//  Save the XSGenericPatXref data to persistent storage for later use.
//
//-----------------------------------------------------------------------------

void XSGenericPatXref::Serialize(IntVector& data) const
{
    unsigned int size = GetSerializedSize();
    data.reserve(data.size() + size);                                 // Reserve space to store objects data members
    data.push_back(static_cast<int>(XREF_TYPE_XS_GENERIC_PAT_XREF)); // Save header type
    data.push_back(static_cast<int>(size));                           // Save header size
    GenericToCpmDpm.Serialize(data);                                  // Save GenericToCpmDmp member to buffer
    GenericExp.Serialize(data);                                       // Save GenericExp member to buffer
    CpmVrpt.Serialize(data);                                          // Save CpmVrpt member to buffer
    DpmVrpt.Serialize(data);                                          // Save DpmVrpt member to buffer
    data.push_back(GroupSize);                                        // Save GroupSize member to buffer
}


//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::Deserialize
//
//  Description:
//
//  Read back the data for the XSGenericPatXref file from persistent storage.
//
//-----------------------------------------------------------------------------

unsigned int XSGenericPatXref::Deserialize(const IntVector& data, const unsigned int& startIdx)
{
    unsigned int idx = startIdx;
    XrefTypes type = static_cast<XrefTypes>(data[idx++]);        // Read header type
    unsigned int size = static_cast<unsigned int>(data[idx++]);  // Read header size

    if (type != XREF_TYPE_XS_GENERIC_PAT_XREF)
        return 0;                                                // Data type or size mismatch

    if (!(idx = GenericToCpmDpm.Deserialize(data, idx)) ||       // Read GenericToCpmDpm member from buffer
        !(idx = GenericExp.Deserialize(data, idx)) ||            // Read GenericExp member from buffer
        !(idx = CpmVrpt.Deserialize(data, idx)) ||               // Read CpmVrpt member from buffer
        !(idx = DpmVrpt.Deserialize(data, idx)))                 // Read DpmVrpt member from buffer
        return 0;                                                // Data type or size mismatch

    GroupSize = data[idx++];

    if (size != (idx - startIdx))
        return 0;                                                // Size Mismatch Error

    return idx;
}


//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::GetSerializedSize
//
//  Description:
//
//  Calculate the size (in ints) of the buffer needed to store the serialized this object.
//
//-----------------------------------------------------------------------------
unsigned int XSGenericPatXref::GetSerializedSize(void) const
{
    // Size required to store header type, header size, GenericToCpmDpm, GenericExp, CpmVrpt, DpmVrpt, and GroupSize members
    return (3 + GenericToCpmDpm.GetSerializedSize() + GenericExp.GetSerializedSize() + CpmVrpt.GetSerializedSize() + DpmVrpt.GetSerializedSize());
}
//-----------------------------------------------------------------------------
//
//  XSGenericPatXref::DebugDump
// 
//  Description:
//
//  Display the contents of the XSGenericPatXref object.
//
//-----------------------------------------------------------------------------

void XSGenericPatXref::DebugDump(FILE *file, int indent) const
{
    fprintf (file, "%sDebugDump of XSGenericPatXref \n", EV_NS(Indent(indent)));
    fprintf (file, "%sDump of GenericExp Xref \n", EV_NS(Indent(indent+1)));
    GenericExp.DebugDump(file, indent+1,"");
    fprintf (file, "\n");

    fprintf (file, "%sDump of GenericToCpmDpm Xref \n", EV_NS(Indent(indent+1)));
    GenericToCpmDpm.DebugDump(file, indent+1,"");
    int num_dpm_vectors = (const_cast<XSGenericPatXref*>(this))->GetNumDpmVectors();
    fprintf (file, "%sNumDpmVectors = %d", EV_NS(Indent(indent+2)), num_dpm_vectors);
    fprintf (file, "\n");

    fprintf (file, "%sDump of CpmVrpt Xref \n", EV_NS(Indent(indent+1)));
    CpmVrpt.DebugDump(file, indent+1,"");
    fprintf (file, "\n");

    fprintf (file, "%sDump of DpmVrpt Xref \n", EV_NS(Indent(indent+1)));
    DpmVrpt.DebugDump(file, indent+1,"");
    fprintf (file, "\n");
}

#if !defined(STAND_ALONE)

//
// This is a helper class for XS memories associated with CPM and DPM. They get
// written 4 (or sometimes 8) vectors at a time, and since we want to be efficient
// we need to do one write every 4 vectors. We also need to do read-modify-write
// in cases where only some of the vectors in a particular location are being written.
//
// Here's an example, the FADPM memory.
// 
// EV_PIN_PEC_MODE_4CH
//+-----+-----------------+-----+-----------------+-----+-----------------+-----+-----------------+
//|/////|     DPDAT0      |/////|     DPDAT1      |/////|     DPDAT2      |/////|     DPDAT3      |
//+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
// 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
//
// EV_PIN_PEC_MODE_FX2_8CH
//+--+--------+--+--------+--+--------+--+--------+--+--------+--+--------+--+--------+--+--------+
//|//| DPDAT0 |//| DPDAT1 |//| DPDAT2 |//| DPDAT3 |//| DPDAT4 |//| DPDAT5 |//| DPDAT6 |//| DPDAT7 |
//+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
// 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0
XSMemoryWriteHelper::XSMemoryWriteHelper(int tchan, int loadAddress, reg_names dataReg, reg_names ptrReg, int vectorsPerWord, uint32_t registerWriteMask) : 
    m_lastAddress(-2), m_loadAddress(loadAddress), m_vectorsPerWord(vectorsPerWord), m_ptrReg(ptrReg), m_dataReg(dataReg), m_tchan(tchan), m_registerWriteMask(registerWriteMask)
{
    m_vectorSize = 32 / m_vectorsPerWord;
    m_vectorMask = (0x1 << m_vectorSize) - 1;
    Init();
    evReg.Write(CBALL, m_tchan, 0xC);   // execute bit on
}

XSMemoryWriteHelper::~XSMemoryWriteHelper()
{
    FlushBuffer();
    evReg.Write(CBALL, m_tchan, 0x8);   // execute bit off
}

void XSMemoryWriteHelper::Init()
{
    m_vectorData = 0;
    m_writeMask = 0;
    m_currentAddress = -1;
}

void XSMemoryWriteHelper::Write(int address, int data)
{
    //
    // This address belongs to a different memory location, we need to write out any previous data.
    int modAddress = address - address % m_vectorsPerWord;
    if (modAddress != m_currentAddress)
    {
        FlushBuffer();
        m_currentAddress = modAddress;
    }
    int byte_offset = (m_vectorsPerWord - 1) - (address % m_vectorsPerWord); // the vectors in the DPM word are backwards
    m_vectorData |= (data & m_vectorMask) << (byte_offset * m_vectorSize);
    m_writeMask |= m_vectorMask << (byte_offset * m_vectorSize);
}

void XSMemoryWriteHelper::FlushBuffer()
{
    if (m_writeMask != 0) // if we have any data to write
    {
        int writeAddress = m_loadAddress + m_currentAddress;
        // if the address isn't a simple increment from the last write, we need to set the DPM
        // write pointer.

        uint32_t writeMask = m_writeMask & m_registerWriteMask;

        // if we are writing the whole register (all vectors), just write it out.
        if (writeMask == 0xffffffff)
        {
            if (m_currentAddress != (m_lastAddress + m_vectorsPerWord))
                evReg.Write(m_ptrReg, m_tchan, writeAddress);
            evReg.Write(m_dataReg, m_tchan, (int32)m_vectorData);
        }
        else // if we are writing only some vectors in the register, do a read-modify-write
        {
            evReg.Write(CBALL, m_tchan, 0x8);   // execute bit off
            // PAR UDIG - I don't understand why this write is needed unconditionally, but the read doesn't
            // work correctly without it
            evReg.Write(m_ptrReg, m_tchan, writeAddress);
            int32 oldValue = evReg.Read(m_dataReg, m_tchan);
            int32 newValue = (m_vectorData & writeMask) | (oldValue & ~writeMask);
            evReg.Write(CBALL, m_tchan, 0xC);   // execute bit on
            evReg.Write(m_dataReg, m_tchan, newValue);
        }
        m_lastAddress = m_currentAddress;
    }
    // Initialize data structure for the next register
    Init();
}


XSMemoryReadHelper::XSMemoryReadHelper(int tchan, int loadAddress, reg_names dataReg, reg_names ptrReg, int vectorsPerWord, uint32_t registerReadMask) : 
    m_loadAddress(loadAddress), m_vectorsPerWord(vectorsPerWord), m_ptrReg(ptrReg), m_dataReg(dataReg), m_tchan(tchan), m_registerReadMask(registerReadMask)
{
    m_vectorSize = 32 / m_vectorsPerWord;
    m_vectorMask = (0x1 << m_vectorSize) - 1;
    Init();
}

XSMemoryReadHelper::~XSMemoryReadHelper()
{
}

void XSMemoryReadHelper::Init()
{
    m_vectorData = 0;
    m_currentAddress = -1;
}

int XSMemoryReadHelper::Read(int address)
{
    //
    // This address belongs to a different memory location, we need to write out any previous data.
    int modAddress = address - address % m_vectorsPerWord;
    if (modAddress != m_currentAddress)
    {
        m_currentAddress = modAddress;
        ReadBuffer();
    }
    int byte_offset = (m_vectorsPerWord - 1) - (address % m_vectorsPerWord); // the vectors in the DPM word are backwards
//    cout << __PRETTY_FUNCTION__ << " " << ((m_vectorData >> (byte_offset * m_vectorSize)) & m_vectorMask) << endl;
    return ((m_vectorData >> (byte_offset * m_vectorSize)) & m_vectorMask);
}

void XSMemoryReadHelper::ReadBuffer()
{
    int readAddress = m_loadAddress + m_currentAddress;
    evReg.Write(m_ptrReg, m_tchan, readAddress);
    m_vectorData = evReg.Read(m_dataReg, m_tchan);
//    cout << __PRETTY_FUNCTION__ << " " << m_vectorData << endl;
}

#endif
