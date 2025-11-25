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
//  This file contains the class methods for the DPin96 instrument Load Variant Pattern Xref classes.
//  These classes are used to cross reference and translate addresses for patterns loaded on DPin96
//  instruments.
//
//============================================================================================================

#include <DMD_Translator.h>

using namespace TSPatternSupportUtils;

//============================================================================================================
//
// DMDMainAddrXref
//
//============================================================================================================

//-----------------------------------------------------------------------------
//
//  DMDMainAddrXref::DMDMainAddrXref()
//  
//  Description:
//
//  Class constructor
//
//-----------------------------------------------------------------------------

DMDMainAddrXref::DMDMainAddrXref() :
    TSPatternAddrXref(false),
    RecurseType(-1),
    NumVecs(-1),
    NumLoops(-1),
    TableIndex(-1)
{
}

//-----------------------------------------------------------------------------
//
//  DMDMainAddrXref::DMDMainAddrXref()
//
//  Description:
//
//  Class copy constructor
//
//-----------------------------------------------------------------------------

DMDMainAddrXref::DMDMainAddrXref(const DMDMainAddrXref& mainAddrXref) :
    TSPatternAddrXref(mainAddrXref),
    RecurseType(mainAddrXref.RecurseType),
    NumVecs(mainAddrXref.NumVecs),
    NumLoops(mainAddrXref.NumLoops),
    TableIndex(mainAddrXref.TableIndex)
{
}

//-----------------------------------------------------------------------------
//
//  DMDMainAddrXref::~DMDMainAddrXref()
//  
//  Description:
//
//  Class destructor
//
//-----------------------------------------------------------------------------

DMDMainAddrXref::~DMDMainAddrXref()
{
}

//-----------------------------------------------------------------------------
//
//  DMDMainAddrXref::AddMainEntry (DO NOT USE)
//  
//  Description:
//
//  Add a main address cross reference entry.
//
//-----------------------------------------------------------------------------
void DMDMainAddrXref::AddMainEntry (int source_addr, int entry_type, int num_vecs, int new_end, int table_index)
{
    NumVecs[num_elements] = num_vecs;
    RecurseType[num_elements] = entry_type;
    TableIndex[num_elements] = table_index;

    // This bumps num_elements so call it last.
    AddEntry(source_addr, 0, new_end);
}

// NOT SUPPORTED
// Supposed to do a lookup for source address in MainXref table and computes the
// destination address it resolves to.  If an address expands to a block
// of destination addresses the dest_end_addr gives the end of the block
// address.  No attempt is made to identify past the last vector, i.e.
// subroutines are not supported at the moment.
//
// TODO: FIX ME

int DMDMainAddrXref::FindOrigEntry(int address, int& dest_begin_addr, int& dest_end_addr, int& table_index) const
{

  int* addrs = Addrs.GetArray();
  int match_index = FindMatch(addrs, num_elements, address);
  int recurse_type = -1;
  if (match_index >= 0) {
  recurse_type = RecurseType[match_index];
  table_index = TableIndex[match_index];
  }
  if (match_index == -1) {
     dest_begin_addr = address;
     dest_end_addr = address;
  }
  else if (match_index == 0) {
     if (address == addrs[0]) {
        dest_begin_addr  = address;
        dest_end_addr = NewEnd[0];
     }
     else {
        int offset = address - addrs[0];
        dest_begin_addr  = NewEnd[0] + offset;
        dest_end_addr = dest_begin_addr ;
     };

  }
  else if (match_index <= (num_elements - 1)) {
     table_index = TableIndex[match_index];
     // Sentinel entry may have subr construct.
     // Typically this is the MainRecurse type sentinel entry which is for the whole pattern.
     if (match_index == (num_elements - 1)) {   // 
        if ( address > addrs[match_index] )  // request is past end of vectors.
           dest_end_addr = dest_begin_addr = -1;
        else {  // last entry in main table
           int offset = address - addrs[match_index];
           dest_begin_addr  = NewEnd[match_index] + offset;
           dest_end_addr = dest_begin_addr ;
        }
     }
     // Grab perfect match answer out of the table.
     else if (address == addrs[match_index]) {
        dest_begin_addr  = NewEnd[match_index] - NumVecs[match_index] + 1;
        dest_end_addr = NewEnd[match_index];
     }
     // No perfect match found so compute the answer
     else {  // not the first nor the last entry in the table
        int offset = address - addrs[match_index];
        dest_begin_addr  = NewEnd[match_index] + offset;
        dest_end_addr = dest_begin_addr ;
     }
  }
  else {
     dest_begin_addr  = dest_end_addr = -1;
  }

  return(recurse_type);
}


//-----------------------------------------------------------------------------
//
//  DMDMainAddrXref::FindEntry
//  
//  Description:
//
//  Does a lookup for a destination tester address and returns an original
//  source start address.
//
//
//-----------------------------------------------------------------------------

int DMDMainAddrXref::FindEntry (int destAddr, int& orig_start_addr, int& table_index) const
{
   int* new_end = NewEnd.GetArray();
   int* num_vecs = NumVecs.GetArray();
   int* entry_type = RecurseType.GetArray();
   int* tbl_index = TableIndex.GetArray();
   int* addrs = Addrs.GetArray();

   int recurse_type = Main_Recurse;
   int  new_end_size = num_elements;
   orig_start_addr = -1;

   if (new_end_size == 0) return recurse_type;

   // FindMatch returns the last entry found that is LESS THAN the value we 
   // are looking to match.  We really want the index of the first entry that is 
   // GREATER THAN the address we are trying to match so to get the match index 
   // we need to look at the next one in the table.  (Since there is a sentinel 
   // entry in the table this is safe to do.)  Except where the algorithm 
   // finds an exact match.  Then we need to hang onto that index.
   int match_index = FindMatch(new_end, new_end_size, destAddr);

   // FindMatch returns -1 
   //      destAddr < new_end[0];
   if (match_index == -1) {
      match_index = 0;  
   }
   // FindMatch returns 0 
   //      addr == new_end[0] or new_end_size == 1
   else if (match_index == 0) { 
      if (new_end_size == 1) {
          match_index = 0;  // leave it alone
      }
   }
   // FindMatch returns index of 
   //      addr == new_end[match_index] 
   // and we want this index.
   // Otherwise we need to get the next index.
   if (destAddr > new_end[match_index]) {
      match_index++;
   }

   // Somewhere between the last expansion construct and the end of pattern
   // May be the only entry in the MainXref table also.
   if (entry_type[match_index] == Main_Recurse) {
      int offset = new_end[match_index] - destAddr;
      orig_start_addr = addrs[match_index] - offset;
   }
   else if (destAddr > (new_end[match_index] - num_vecs[match_index])) { 
      // inside expanded construct
      recurse_type = entry_type[match_index];
      table_index = tbl_index[match_index];

      switch (recurse_type) {
          case Match_Recurse:
              orig_start_addr = addrs[match_index];
              break;
          case Loop_Recurse:
              orig_start_addr = addrs[match_index] + (destAddr - (new_end[match_index] - num_vecs[match_index] + 1));
              break;
      }
   }
   else { // not inside construct so calculate location from beginning of match
      int range_begin = (new_end[match_index] - num_vecs[match_index]);
      int offset = range_begin - destAddr + 1;  // +1 due to zero offset
      orig_start_addr = addrs[match_index] - offset;
   }

   return(recurse_type);
}


//-----------------------------------------------------------------------------
//
//  DMDMainAddrXref::Serialize
//
//  Description:
//
//  Save the DMDMainAddrXref data to persistent storage for later use.
//
//-----------------------------------------------------------------------------

void DMDMainAddrXref::Serialize(IntVector& data) const
{
    unsigned int size = GetSerializedSize();
    data.reserve(data.size() + size);                                       // Reserve space to store objects data members
    data.push_back(static_cast<int>(XREF_TYPE_DMD_MAIN_ADDR_XREF));      // Save header type
    data.push_back(static_cast<int>(size));                                 // Save header size
    data.push_back(static_cast<int>(use_compression));                      // Save use_compression member as int
    data.push_back(static_cast<int>(invalid));                              // Save invalid member as int
    data.push_back(num_elements);                                           // Save num_elements member.
    SerializeArray(Addrs, data);                                            // Save the Addr member
    SerializeArray(OrigEnd, data);                                          // Save the OrigEnd member
    SerializeArray(NewEnd, data);                                           // Save the NewEnd member
    SerializeArray(NumVecs, data);                                          // Save NumVecs member
    SerializeArray(RecurseType, data);                                      // Save RecurseType member
    SerializeArray(NumLoops, data);                                         // Save NumLoops member
    SerializeArray(TableIndex, data);                                       // Save TableIndex member
}


//-----------------------------------------------------------------------------
//
//  DMDMainAddrXref::Deserialize
//
//  Description:
//
//  Read back the data for the DMDMainAddrXref file from persistent storage.
//
//-----------------------------------------------------------------------------

unsigned int DMDMainAddrXref::Deserialize(const IntVector& data, const unsigned int& startIdx)
{
    unsigned int idx = startIdx;
    XrefTypes type = static_cast<XrefTypes>(data[idx++]);        // Read header type
    unsigned int size = static_cast<unsigned int>(data[idx++]);  // Read header size

    if (type != XREF_TYPE_DMD_MAIN_ADDR_XREF)
        return 0;                                                // Data Mismatch Error

    use_compression = static_cast<bool>(data[idx++]);            // Read the use_compression member from buffer
    invalid = static_cast<bool>(data[idx++]);                    // Read the invalid member from buffer
    num_elements = data[idx++];                                  // Read the num_elements member from buffer
    idx = DeserializeArray(Addrs, data, idx);                    // Read the Addr member from buffer
    idx = DeserializeArray(OrigEnd, data, idx);                  // Read the OrigEnd member from buffer
    idx = DeserializeArray(NewEnd, data, idx);                   // Read the the NewEnd member from buffer
    idx = DeserializeArray(NumVecs, data, idx);                  // Read the NumVecs member from buffer
    idx = DeserializeArray(RecurseType, data, idx);              // Read the RecurseType member from buffer
    idx = DeserializeArray(NumLoops, data, idx);                 // Read the NumLoops member from buffer
    idx = DeserializeArray(TableIndex, data, idx);               // Read the TableIndex member from buffer

    if (size != (idx - startIdx))
        return 0;                                                // Size Mismatch Error

    return idx;
}


//-----------------------------------------------------------------------------
//
//  DMDMainAddrXref::GetSerializedSize
//
//  Description:
//
//  Calculate the size (in ints) of the buffer needed to store the serialized this object.
//
//-----------------------------------------------------------------------------
unsigned int DMDMainAddrXref::GetSerializedSize(void) const
{
    // Size needed to store header type, header size, use_compression, invalid, num_elements, Addr, OrigEnd, and NewEnd,
    // NumVecs, RecurseType, NumLoops, and TableIndex data members.

    return (5 + (7 + (Addrs.LargestDefined() + OrigEnd.LargestDefined() + NewEnd.LargestDefined() +
                       NumVecs.LargestDefined() + RecurseType.LargestDefined() + NumLoops.LargestDefined() +
                       TableIndex.LargestDefined() + 7)));
}


//-----------------------------------------------------------------------------
//
//  DMDMainAddrXref::DebugDump
//  
//  Description:
//
//  Dumps the contents of the DMDMainAddrXref class.
//
//-----------------------------------------------------------------------------

void DMDMainAddrXref::DebugDump (FILE *file, unsigned int indent) const
{
    fprintf (file, "\n");
    DMDMainAddrXref * const non_const_ptr = const_cast<DMDMainAddrXref* const>(this);

    fprintf (file, "%sDebugDump of DMDMainAddrXref\n", EV_NS(Indent(indent)));
    fprintf (file, "%sNumber of Entries = %d \n", EV_NS(Indent(indent+1)), num_elements );
    fprintf (file, "%sUse Compression = %d \n", EV_NS(Indent(indent+1)), use_compression);
    fprintf (file, "%sRec[n] = (entry_type, addr, num_vecs, new_end, table_index) \n", EV_NS(Indent(indent+1)));
    
    int* entry_type = RecurseType.GetArray();
    int* addrs = Addrs.GetArray();
    int* num_vecs = NumVecs.GetArray();
    int* new_end = NewEnd.GetArray();
    int* table_index = TableIndex.GetArray();

    if (num_elements == 0) fprintf(file, "%sDMDMainAddrXref is empty\n", EV_NS(Indent(indent)));

    for (int index = 0; index < num_elements; index++)
    {
        fprintf (file, "%sDMDMainAddrXref[%d] = (%d, %d, %d, %d, %d)\n", EV_NS(Indent(indent+2)), index,
                      entry_type[index], addrs[index], num_vecs[index], new_end[index], table_index[index]);
    }

    fprintf (file, "%sEnd DMDMainAddrXref DebugDump \n", EV_NS(Indent(indent)));
}




//======================================================================================================
//
// Class: DMDGenericPatXref:
//
// Description:
//
// Lookup for UOD Patterns. This lookup is used to convert between Generic pattern
// locations and UOD translated locations.
// This object combines all these Xrefs into a single interface. The translate process first
// expands nested loops (if required).  Next the subroutines are expanded.
// Each of these operations has its own XRef which are contained in this object.
//
//======================================================================================================


//-----------------------------------------------------------------------------
//
//  DMDGenericPatXref::DMDGenericPatXref
//  
//  Description:
//
//  Class constructor
//
//-----------------------------------------------------------------------------

DMDGenericPatXref::DMDGenericPatXref(int group_size):
  MainXref(),
  GroupSize(group_size)
{
}

//-----------------------------------------------------------------------------
//
//  DMDGenericPatXref::DMDGenericPatXref(const DMDGenericPatXref&)
//
//  Description:
//
//  Class copy constructor
//
//-----------------------------------------------------------------------------

DMDGenericPatXref::DMDGenericPatXref(const DMDGenericPatXref& genericPatXref):
  MainXref(genericPatXref.MainXref),
  GroupSize(genericPatXref.GroupSize)
{
}


//-----------------------------------------------------------------------------
//
//  DMDGenericPatXref::~DMDGenericPatXref
//  
//  Description:
//
//  Class destructor
//
//-----------------------------------------------------------------------------

DMDGenericPatXref::~DMDGenericPatXref()
{
}

//-----------------------------------------------------------------------------
//
//  DMDGenericPatXref::AddMainEntry
//  
//  Description:
//
//  Add a cross reference entry for a Main Address.
//
//-----------------------------------------------------------------------------

void DMDGenericPatXref::AddMainEntry(int source_addr, int entry_type, int num_vecs, int new_end, int table_index)
{
  MainXref.AddMainEntry(source_addr, entry_type, num_vecs, new_end, table_index);
}


//-----------------------------------------------------------------------------
//
//  DMDGenericPatXref::GetDestAddr
//  
//  Description:
//
//  Returns the location of the generic address in the destination pattern.
//
//  FIX ME
//
//-----------------------------------------------------------------------------

void DMDGenericPatXref::GetDestAddr (int address, int& dest_begin_addr, int& dest_end_addr)
{
   int match_index = -1;
   int table_index = 0;
   int recurse_type = MainXref.FindOrigEntry(address, dest_begin_addr, dest_end_addr, table_index);
}


//-----------------------------------------------------------------------------
//
//  DMDGenericPatXref::GetOrigAddr
//  
//  Description:
//
//  Get the original vector location in the generic pattern source for the specified
//  location.  Backward traceability is resolved here.
//
//-----------------------------------------------------------------------------

void DMDGenericPatXref::GetOrigAddr (int address,  int& orig_start_addr)
{
   int match_index = -1;
   int table_index = 0; 
   int recurse_type = MainXref.FindEntry(address, orig_start_addr, table_index);
}


//-----------------------------------------------------------------------------
//
//  DMDGenericPatXref::Serialize
//
//  Description:
//
//  Save the DMDGenericPatXref data to persistent storage for later use.
//
//-----------------------------------------------------------------------------

void DMDGenericPatXref::Serialize(IntVector& data) const
{
    unsigned int size = GetSerializedSize();
    data.reserve(data.size() + size);                                 // Reserve space to store objects data members
    data.push_back(static_cast<int>(XREF_TYPE_DMD_GENERIC_PAT_XREF)); // Save header type
    data.push_back(static_cast<int>(size));                           // Save header size
    MainXref.Serialize(data);                                         // Save MainXref member to buffer
    data.push_back(GroupSize);                                        // Save GroupSize member to buffer
}


//-----------------------------------------------------------------------------
//
//  DMDGenericPatXref::Deserialize
//
//  Description:
//
//  Read back the data for the DMDGenericPatXref file from persistent storage.
//
//-----------------------------------------------------------------------------

unsigned int DMDGenericPatXref::Deserialize(const IntVector& data, const unsigned int& startIdx)
{
    unsigned int idx = startIdx;
    XrefTypes type = static_cast<XrefTypes>(data[idx++]); // Read header type
    unsigned int size = static_cast<unsigned int>(data[idx++]);  // Read header size

    if (type != XREF_TYPE_DMD_GENERIC_PAT_XREF)
        return 0;                                                // Data type or size mismatch

    if (!(idx = MainXref.Deserialize(data, idx)))                // Read MainXref member from buffer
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
//  Calculate the size of the buffer needed to store the serialized this object.
//
//-----------------------------------------------------------------------------
unsigned int DMDGenericPatXref::GetSerializedSize(void) const
{
    // Size required to store header type, header data, MainXref, and GroupSize members
    return (3 + MainXref.GetSerializedSize());
}


//-----------------------------------------------------------------------------
//
//  DMDGenericPatXref::DebugDump
//
//  Description:
//
//  Display the contents of the DMDGenericPatXref object.
//
//-----------------------------------------------------------------------------

void DMDGenericPatXref::DebugDump(FILE *file, unsigned int indent) const
{
    fprintf (file, "\n");
    fprintf (file, "%s******DebugDump of DMDGenericPatXref******\n", EV_NS(Indent(indent)));

    fprintf (file, "%sMainXref table \n", EV_NS(Indent(indent+1)));
    MainXref.DebugDump(file, indent+1);
    fprintf (file, "\n");

    fprintf (file, "\n");
}

