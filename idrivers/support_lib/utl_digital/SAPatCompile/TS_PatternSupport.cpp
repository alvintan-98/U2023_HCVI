//============================================================================================================
//
//  Copyright (C) LTX-Credence 2012
//                ALL RIGHTS RESERVED
//
//  Authors:  Gary Tellgren & Jim Mosley
//
//  Module:  TS_PatternSupport.cpp
//
//  Created: Nov 6, 2012
//
//  Description:  
//
//  This file contains the TSPatternAddrXref class methods. This class is used as a
//  base or concrete class for all XS and DMD classes for cross referencing pattern
//  addresses.
//
//============================================================================================================

#include <UTL_BaseWrapper.h>
#include <TS_PatternSupport.h>
#include <vector>
#include <map>

#if !defined(STAND_ALONE)
#include <mtplib/evx_typedefs.hxx> 
#endif //  !defined(STAND_ALONE)

using namespace TSPatternSupportUtils;

//****************************************************************************
//   TSPatternSupportUtils
//
//   Description:
//
//   This namespace defines enums and functions useful for the XRef classes
//
//****************************************************************************
namespace TSPatternSupportUtils
{
    //-----------------------------------------------------------------------------
    //  TSPatternSupportUtils::Indent
    //
    //  Description:
    //
    //  Indent for dumps
    //
    //-----------------------------------------------------------------------------
    const char* Indent(int indent)
    {
        switch (indent)
        {
        case  0: return "";
        case  1: return "  ";
        case  2: return "    ";
        case  3: return "      ";
        case  4: return "        ";
        case  5: return "          ";
        case  6: return "            ";
        case  7: return "              ";
        case  8: return "                ";
        case  9: return "                  ";
        case 10: return "                    ";
        case 11: return "                      ";
        case 12: return "                        ";
        case 13: return "                          ";
        case 14: return "                            ";
        case 15: return "                              ";
        default: return "    ";
        } // switch (indent)
    }

    //-----------------------------------------------------------------------------
    //
    //  TSPatternSupportUtils::SerializeArray
    //
    //  Description:
    //
    //  Save member data of type VIntArray to persistent memory
    //
    //-----------------------------------------------------------------------------
    void SerializeArray(const VIntArray& array, IntVector& data)
    {
        data.push_back(array.LargestDefined());  // Save LargestDefined of VIntArray to buffer

        // Only save the space that is actually being used in the array.

        for (int ii = 0; ii <= array.LargestDefined(); ii++)
        {
            data.push_back(array[ii]);           // Save contents of Int Array to buffer
        }
    }

    //-----------------------------------------------------------------------------
    //
    //  TSPatternSupportUtils::DeserializeArray
    //
    //  Description:
    //
    //  Read member data of type VIntArray from persistent memory
    //
    //-----------------------------------------------------------------------------
    unsigned int DeserializeArray(VIntArray& array, const IntVector& data, const unsigned int& startIdx)
    {
        unsigned int idx  = startIdx;
        int largestDefined = data[idx++];  // Read LargestDefined from the buffer

        array.Zap();

        if (largestDefined > 0)
            array.PreSize(largestDefined);

        // Only save the space that is actually being used in the array.

        for (int ii = 0; ii <= largestDefined; ii++)
        {
            array[ii] = data[idx++];       // Read back content of Int Array from buffer.
        }

        return idx;
    }


#if !defined(STAND_ALONE)

    //------------------------------------------------------------------------------------------------
    // Returns true if the origMapping was modified. Checks entries in origMapping for an values that
    // are >=0 and compares those entries to the newMapping array.
    //-----------------------------------------------------------------------------
    template <typename T>
    bool MappingModified(const std::map<int, T>& origMapping, const std::vector<T>& newMapping)
    {
        bool mappingModified = false;
        typename std::map <int, T>::const_iterator mapIter;
        for (mapIter = origMapping.begin(); mapIter != origMapping.end() && mappingModified == false; mapIter++) {
            if (mapIter->first >= newMapping.size() || newMapping[mapIter->first] != mapIter->second)
                mappingModified = true;
        }
        return mappingModified;
    }

    template bool MappingModified<int>(const std::map<int, int>&, const std::vector<int>&);
    template bool MappingModified<unsigned8>(const std::map<int, unsigned8>&, const std::vector<unsigned8>&);

#endif // !defined(STAND_ALONE)

}



//**************************************************************************************************
//
//  Class: PatternAddrXref 
//
//  The TSPatternAddrXref class is used as a cross reference between the orignal pattern and the
//  translated pattern. This class contains an entry for each vector (or set of vectors) that
//  is translated to a different number of vectors the the translated pattern. For EFM patterns
//  an entry is made for each vector that has a rpt micro instruction on it ( this rpt could
//  be on the vector from the original pattern or by compressing vectors in the original pattern).
//
//  The address information contained is obtained by a two step processing of the vector data.
//  The first step is to compress all duplicate vectors into repeat vectors. The OrigEnd
//  element in this table repsents the original end address of the compressed vectors. The Addrs element
//  contains the address of the new compressed vector. The second step of the process is to expand the
//  repeat vectors because of the translation needs. The NewEnd element is the address that is the last
//  vector of the expanded rpt. If compression is not used, the Addrs element is the address of the
//
//  a simple pattern example for creating an EFM pattern follows.
//
//  original pattern             compressed pattern          expanded EFM pattern
//
//   0  x                         0 x                         0  x
//   1  y                         1 y                         1  y 
//   2  x                         2 x rpt 3                   2  x 
//   3  x                         3 y rpt 5                   3  x
//   4  x                         4 x rpt 5                   4  x
//   5  y                         5 z                         5  y
//   6  y rpt 3                   6 y                         6  y rpt 2 // repeat 6/7 2 times
//   7  y                                                     7  y
//   8  x rpt 5                                               8  x rpt 2  // repeat 8/9 2 times
//   9  z                                                     9  x 
//   10 y                                                    10  x
//                                                           11  z
//                                                           12  y
//
//  PatternAddrXref
//      Index Addr OrigEnd NewEnd						     
//	   0    2      4      4       // entry for x rpt 3 created by compression
//         1    3      7      7       // entry for y rpt 5 from orig rpt 3 + compression
//	   2    4      8     10       // entry for x rpt 5 from orig pattern
//
//   From this information it is possible to calculate the original address of a vector given its new
//   address. This s done by the following steps.
//
//   1. Search through the table and find the index of the entry that has the largest NewEnd that
//      is less than or equal to the the new_address.
//
//   2. Calcluate the offest between the NewEnd[match_index] and the new_address. This is the number
//      of vectors that the requested vector is after the previous repeat exansions end.
//
//   3. Using this offset, calculate the address of the vector in the compressed pattern. This is
//      done by adding the offset to Addr[match_index]. If this number is greater than Addr[match_index+1]
//      then the compressed address is set to Addr[match_index+1].
//
//   4. If not using compression, the orig_start = orig_end = compressed address (return the result)
//
//   5. if using compress, calculate the orig_start and orig_end addresses. This is done by searching for
//      the compressed address in the Addr element. calculating the offset from the new matched index, if
//      the offset = 0, this means that this vector was compressed, the end_addr is the OrgEnd[new_match_index]
//      + offsets. The start addr = OrigEnd[new_match_index -1] + (Addr[new_match_index] - Addr[new_match_index -1]);
//      if the offset is != 0, the start_addr = end_addr.
//
// ******************************************************************************************************************

//-----------------------------------------------------------------------------
//
//  TSPatternAddrXref::TSPatternAddrXref
//
//  Description:
//
//  Class Constructor.
//
//-----------------------------------------------------------------------------

TSPatternAddrXref::TSPatternAddrXref(bool compress):
  use_compression(compress),
  invalid(false),
  num_elements(0),
  Addrs(-1, 128, 0),
  OrigEnd(-1, 128, 0),
  NewEnd(-1, 128, 0)
{
}

//-----------------------------------------------------------------------------
//
//  TSPatternAddrXref::TSPatternAddrXref(const XSPatternAddrXref&)
//
//  Description:
//
//  Class Copy Constructor.
//
//-----------------------------------------------------------------------------

TSPatternAddrXref::TSPatternAddrXref(const TSPatternAddrXref& patAddrXref):
  use_compression(patAddrXref.use_compression),
  invalid(patAddrXref.invalid),
  num_elements(patAddrXref.num_elements),
  Addrs(patAddrXref.Addrs),
  OrigEnd(patAddrXref.OrigEnd),
  NewEnd(patAddrXref.NewEnd)
{
}

//-----------------------------------------------------------------------------
//
//  TSPatternAddrXref::~TSPatternAddrXref
//
//  Description:
//
//  Class Destructor.
//
//-----------------------------------------------------------------------------

TSPatternAddrXref::~TSPatternAddrXref()

{
}

void TSPatternAddrXref::clear()
{
    use_compression = false;
    invalid = false;
    num_elements = 0;
    Addrs.Zap();
    OrigEnd.Zap();
    NewEnd.Zap();

}

//-----------------------------------------------------------------------------
//
//  TSPatternAddrXref::AddEntry
//
//  Description:
//
//  Get the original vector location for the translated addr specified.
//  Returns TRUE if the  translated addr references only one vector.
//
//-----------------------------------------------------------------------------

void TSPatternAddrXref::AddEntry (int addr, int orig_start, int new_end)

{
    Addrs[num_elements] = addr;
    if (use_compression)
	OrigEnd[num_elements] = orig_start;
    NewEnd[num_elements] = new_end;
    num_elements++;
}

//------------------------------------------------------------------------------------------------------
//
//  TSPatternAddrXref::FindMatch
//
//  Description:
//
//  This method the locations in the addr_array for the largest address that is
//  not greater than addr, and returns the index in the array corresponding to that value.
//  if addr is less than the first element in the array -1 is returned. The addr_array is
//  a sorted array of addresses.
//
//------------------------------------------------------------------------------------------------------

int TSPatternAddrXref::FindMatch(int *addr_array, int size, int addr) const
{
    if (size == 0) return -1;
    if (addr < addr_array[0])                             // check to see if no match
	return -1;
    
    if (size == 1)
	return 0;
    else
    {
	if (addr == addr_array[0]) return 0;            // check begining of array
	if (addr >= addr_array[size -1]) return size -1;   // check end of array
	    
        // do a binary search to find the index whose value is the largest value that is
        // less than or equal to the search addr.
	
	int dist	     = INT_MAX;
	int tindex	     = 0;
	int bindex	     = size;
	int cindex	     = 0;
	int target_index = -1;
	int tmp_dist=0;
	while (bindex >= tindex)
        {
	    cindex = (bindex + tindex) / 2;
	    
	    tmp_dist = addr - addr_array[cindex];
	    if (tmp_dist > 0 && tmp_dist < dist)
            {
		dist = tmp_dist;
		target_index = cindex;
            }
	    
	    if (tmp_dist == 0) return cindex;
	    if (tmp_dist < 0)
		bindex = cindex - 1;
	    else
		tindex = cindex + 1;
        }
	
	return target_index;
    }    
}


//------------------------------------------------------------------------------------------------------
//
//  TSPatternAddrXref::GetOrigAddr
//
//  Description:
//
//  This method calculates the original address of a vector given the address in the destination PatternLV.
//  This is done by using the TSPatternAddrXref data and doing the following steps.
//	 
//  1. Search through the table and find the index of the entry that has the largest NewEnd that
//     is less than or equal to the the new_address.
//
//  2. Calcluate the offest between the NewEnd[match_index] and the new_address. This is the number
//     of vectors that the requested vector is after the previous repeat exansions end.
//
//  3. Using this offset, calculate the address of the vector in the compressed pattern. This is
//     done by adding the offset to Addr[match_index]. If this number is greater than Addr[match_index+1]
//     then the compressed address is set to Addr[match_index+1].
//
//  4. If not using compression, the orig_start = orig_end = compressed address (return the result)
//
//  5. if using compress, calculate the orig_start and orig_end addresses. This is done by searching for
//     the compressed address in the Addr element. calculating the offset from the new matched index, if
//     the offset = 0, this means that this vector was compressed, the end_addr is the OrgEnd[new_match_index]
//     + offsets. The start addr = OrigEnd[new_match_index -1] + (Addr[new_match_index] - Addr[new_match_index -1]);
//     if the offset is != 0, the start_addr = end_addr.
//
//-------------------------------------------------------------------------------------------------------

int TSPatternAddrXref::GetOrigAddr(int addr, int& orig_start_addr, int& orig_end_addr) const
{
    if (num_elements == 0)
    {
	orig_start_addr = addr;
	orig_end_addr = addr;
	return true;
    }
    
    int match_index = -1;
    int* addrs = Addrs.GetArray();
    int* new_end = NewEnd.GetArray();
    int  new_end_size = num_elements;
    
    int compressed_addr = 0;
    int match_value = 0;
    int offset = 0;

    // find the EndAddr element that matches the addr passed in

    match_index = FindMatch(new_end, new_end_size, addr);

    if (match_index == -1)  // this means the addr we are looking for is before the end of the first rpt or the array size is 0
    {
        // if the address we are looking for is before the end of the first rpt it is either a vector before the
        // repeat expansion or it is one of the vectors used for the repeat expansion. if the address is less than
        // the compressed addr (addr[0]) then it is a vector before any repeat expansion and thus the compressed address is
        // just the addr passed in, otherwise it is a vector that is part of the expansion and its compressed address
        // is addr[0].
	if (addr >= addrs[0])
	    compressed_addr = addrs[0];
	else
	    compressed_addr = addr;
    }
    else
    {
	match_value = new_end[match_index];            // get the addr of the previous rpt expansion.
	offset = addr - match_value;                   // get the offset from the matched address
	compressed_addr = addrs[match_index] + offset; // get the compressed address by adding the offset to the addr.
	
        // now check to make sure that the calculated compressed addresss is not greater than the
        // next compressed address in the table. This situation will happen if the new address
        // is an a vector in  the expansion of a repeat.
            
	if (match_index != num_elements -1 && compressed_addr >= addrs[match_index+1])
	    compressed_addr = addrs[++match_index];    
    }

    // if we are not doing compression the orig_start_addr and orig_end_addr are the same and are
    // equal to the value in the var compressed_addr.

    if (!use_compression)
    {
	orig_start_addr = compressed_addr;
	orig_end_addr = compressed_addr;
	return true;                          // original addr is a specific vector
    }

    // now figure out the original start address and original end address of the vector. These address will
    // only be different if compression is used. for example, if the orignal pattern had 8 matching vectors
    // starting at address 30. Those vectors would be compressed into one rpt 8.
    
    int* orig_end = OrigEnd.GetArray();

    // if the compressed_addr cannot be matched, the vector is one that is before any vectors that
    // have been compressed, thus the orig_start_addr and orig_end_addr are the same, and the same
    // as the destination patterns address (addr).

    if (match_index == -1)
    {
	orig_end_addr = compressed_addr;
	orig_start_addr = compressed_addr;
    }
    else
    {
	match_value = addrs[match_index];
	offset = compressed_addr - match_value;
	orig_end_addr  = orig_end[match_index] + offset;

        // if offset is 0, the source vectors were possibly compressed, calculate the
        // org_start_addr,
	if (offset == 0)   
        {
	    if (match_index == 0)
		orig_start_addr = addrs[0];
	    else
		orig_start_addr = orig_end[match_index -1] + (addrs[match_index] - addrs[match_index -1]);
        }
	else
	    orig_start_addr = orig_end_addr;  // vectors not compressed, thus orig_start = orig_end
    }
       
    return (orig_start_addr == orig_end_addr);	
}


//-------------------------------------------------------------------------------------------------------------------
//
//  TSPatternAddrXref::GetDestAddr
//
//  Description:
//
//  This method calculates the  address of a the vector in the destination pattern given the address
//  of the address of the vector in the source pattern.  This is done by using the TSPatternAddrXref
//  data and doing the following steps.
//	 
//  1. Search through the table and find the index of the entry that has the largest OrigEnd that
//     is less than or equal to the the addr.
//
//  2. Calcluate the offest between the OrigEnd[match_index] and the new_address. This is the number
//     of vectors that the requested vector is after the previous repeat exansions end.
//
//  3. Using this offset, calculate the address of the vector in the compressed pattern. This is
//     done by adding the offset to Addr[match_index]. If this number is greater than Addr[match_index+1]
//     then the compressed address is set to Addr[match_index+1].
//  4. If not using compression, the orig_start = orig_end = compressed address (return the result)
//
//  5. if using compress, calculate the orig_start and orig_end addresses. This is done by searching for
//     the compressed address in the Addr element. calculating the offset from the new matched index, if
//     the offset = 0, this means that this vector was compressed, the end_addr is the OrgEnd[new_match_index]
//     + offsets. The start addr = OrigEnd[new_match_index -1] + (Addr[new_match_index] - Addr[new_match_index -1])//
//     if the offset is != 0, the start_addr = end_addr.
//
//-------------------------------------------------------------------------------------------------------------------

int TSPatternAddrXref::GetDestAddr(int addr, int& dest_start_addr, int& dest_end_addr) const	    
{
    if (num_elements == 0)
    {
	dest_start_addr = addr;
	dest_end_addr = addr;
	return true;
    }
    
    int match_index = -1;
    int* addrs = Addrs.GetArray();
    int  addrs_size = num_elements;
    int* search_addrs = NULL;
    int  search_addrs_size = 0;
    int* orig_end = OrigEnd.GetArray();
    int  orig_end_size = num_elements;

    if (use_compression)
    {
	search_addrs = orig_end;
	search_addrs_size = orig_end_size;
    }
    else
    {
	search_addrs = addrs;
	search_addrs_size = addrs_size;
    }    
    
    int compressed_addr = 0;
    int match_value = 0;
    int offset = 0;

    // find the EndAddr element that matches the addr passed in

    match_index = FindMatch(search_addrs, search_addrs_size, addr);

    if (match_index >= 0) // we found a match
    {
	match_value = search_addrs[match_index];       // get the addr of the previous rpt expansion.
	offset = addr - match_value;                   // get the offset from the matched address
        if (use_compression)
        {
	    compressed_addr = addrs[match_index] + offset; // get the compressed address by adding the offset to the addr.
	
            // now check to make sure that the calculated compressed addresss is not greater than the
            // next compressed address in the table. This situation will happen if the new address
            // is an a vector in  the expansion of a repeat.
            
	    if (match_index != num_elements -1 && compressed_addr >= addrs[match_index+1])
		compressed_addr = addrs[++match_index];
        }
    }


    int* new_end = NewEnd.GetArray();
    
    // if we are not doing compression the orig_start_addr and orig_end_addr are the same and are
    // equal to the value in the var compressed_addr.
    
    if (!use_compression)
    {
	if (match_index == -1)                    // the addr was before the first expansion
        {
	    dest_start_addr = addr;
	    dest_end_addr = addr;
        }
	else
        {
	    dest_end_addr = new_end[match_index] + offset;
	    if (offset != 0)
		dest_start_addr = dest_end_addr;            // not a vector with a repeat on it
	    else
            {
		if (match_index == 0)
		    dest_start_addr = search_addrs[0];
		else
		    dest_start_addr = new_end[match_index -1] + (search_addrs[match_index] - search_addrs[match_index -1]);
            }
        }
	
	return (dest_start_addr == dest_end_addr);
    }

    // now figure out the start address and  end address of the vector in the destination pattern. These
    // addresses will be differnet for any vector that had a repeat on it orignally.
    
    
    // if match_index == -1 addr is before the original end of the first repeated vector in the 
    // compressed pattern. This repeated vector could have been created by compressing two or more
    // vectors. To check to see if this is the case, compare the addr with the address of the first
    // repeat in the compressed pattern. If addr is less than this, the address is before any compression
    // and the dest_start_addr and dest_end_addr are the same as the source addr.

    if (match_index == -1)
    {
	if (addr >= addrs[0])     
        {
	    dest_end_addr = new_end[0];   // the specifed source addr is a vector that was compressed.
	    dest_start_addr = addrs[0];
        }
	else
        {
	    dest_end_addr = addr;         // the specified source addr is the same in the destination pattern
	    dest_start_addr = addr;
        }
    }
    else
    {
	match_value = addrs[match_index];
	offset = compressed_addr - match_value;
	dest_end_addr  = new_end[match_index] + offset;
	
        // if offset is 0, the source vectors were expanded, calculate the dest_start_addr
	if (offset == 0)   
        {
	    if (match_index == 0)
		dest_start_addr = addrs[0];
	    else
		dest_start_addr = new_end[match_index -1] + (addrs[match_index] - addrs[match_index -1]);
        }
	else
	    dest_start_addr = dest_end_addr;  // vectors not compressed, thus dest_start = dest_end
    }  
    
    return (dest_start_addr == dest_end_addr);
	
}




//-----------------------------------------------------------------------------
//
//  TSPatternAddrXref::Serialize
//
//  Description:
//
//  Save the TSPatternAddrXref data to persistent storage for later use.
//
//-----------------------------------------------------------------------------

void TSPatternAddrXref::Serialize(IntVector& data) const
{
    unsigned int size = GetSerializedSize();
    data.reserve(data.size() + size);                                 // Reserve space to store objects data members
    data.push_back(static_cast<int>(XREF_TYPE_TS_PATTERN_ADDR_XREF)); // Save header type
    data.push_back(static_cast<int>(size));                           // Save header size
    data.push_back(static_cast<int>(use_compression));                // Save use_compression member as int
    data.push_back(static_cast<int>(invalid));                        // Save invalid member as int
    data.push_back(num_elements);                                     // Save num_elements member.
    SerializeArray(Addrs, data);                                      // Save the Addr member
    SerializeArray(OrigEnd, data);                                    // Save the OrigEnd member
    SerializeArray(NewEnd, data);                                     // Save the NewEnd member
}


//-----------------------------------------------------------------------------
//
//  TSPatternAddrXref::Deserialize
//
//  Description:
//
//  Read back the TSPatternAddrXref data from persistent storage.
//
//-----------------------------------------------------------------------------

unsigned int TSPatternAddrXref::Deserialize(const IntVector& data, const unsigned int& startIdx)
{
    unsigned int idx = startIdx;

    XrefTypes type = static_cast<XrefTypes>(data[idx++]);        // Read header type
    unsigned int size = static_cast<unsigned int>(data[idx++]);  // Read header size

    if (type != XREF_TYPE_TS_PATTERN_ADDR_XREF)
        return 0;                                                // Data Mismatch Error

    use_compression = static_cast<bool>(data[idx++]);            // Read the use_compression member from buffer
    invalid = static_cast<bool>(data[idx++]);                    // Read the invalid member from buffer
    num_elements = data[idx++];                                  // Read the num_elements member from buffer
    idx = DeserializeArray(Addrs, data, idx);                    // Read the Addr VIntArray from buffer
    idx = DeserializeArray(OrigEnd, data, idx);                  // Read the OrigEnd VIntArray from buffer
    idx = DeserializeArray(NewEnd, data, idx);                   // Read the the NewEnd VIntArray from buffer

    if (size != (idx - startIdx))
        return 0;                                                // Size Mismatch Error

    return idx;
}


//-----------------------------------------------------------------------------
//
//  TSPatternAddrXref::GetSerializedSize
//
//  Description:
//
//  Calculate the size (in ints) of the buffer needed to store the serialized this object.
//
//-----------------------------------------------------------------------------
unsigned int TSPatternAddrXref::GetSerializedSize(void) const
{
    // Size needed to store header type, header size, use_compression, invalid, num_elements, Addr, OrigEnd, and NewEnd data members.
    return (5 + (3 + (Addrs.LargestDefined() + OrigEnd.LargestDefined() + NewEnd.LargestDefined() + 3)));
}


//-----------------------------------------------------------------------------
//
//  TSPatternAddrXref::DebugDump
//
//  Description:
//
//  Dump the contents of the class for debug purposes.
//
//-----------------------------------------------------------------------------

void TSPatternAddrXref::DebugDump (FILE *file, unsigned int indent, const char* selector) const

{
    fprintf (file, "\n");
    fprintf (file, "%sDebugDump of TSPatternAddrXref, selector = %s \n", EV_NS(Indent(indent)), EV_NS(selector));
    fprintf (file, "%sSize = %d \n", EV_NS(Indent(indent+1)), num_elements );
    fprintf (file, "%sUse Compression = %d \n", EV_NS(Indent(indent+1)), use_compression);
    fprintf (file, "\n");
    fprintf (file, "%sRec[n] = (addr, orig_end, new_end) \n", EV_NS(Indent(indent+2)));

    int* addrs = Addrs.GetArray();
    int* orig_end = OrigEnd.GetArray();
    int* new_end = NewEnd.GetArray();

    for (int index = 0; index < num_elements; index++)
	if (use_compression)
	    fprintf (file, "%sAddrXref[%d] = (%d, %d, %d)\n", EV_NS(Indent(indent+2)), index, addrs[index],
		     orig_end[index], new_end[index]);
	else
	    fprintf (file, "%sAddrXref[%d] = (%d, %d, %d)\n", EV_NS(Indent(indent+2)), index, addrs[index],
		     -1, new_end[index]);
    fprintf (file, "%sEnd TSPatternAddrXref DebugDump \n", EV_NS(Indent(indent)));
}


//=============================================================================================================================================

TSRevNumber::
TSRevNumber():
    releasePatRevision(0),
    filePatRevision(0),
    releaseBlockSectionRevs(),
    releaseSectionRevs(),
    fileBlockSectionRevs(),
    fileSectionRevs(),
    revChangeDefs(),
    sectionUsed(),
    blockSectionUsed(),
    fileSectionData()
{
}

TSRevNumber::
~TSRevNumber()
    
{
}

void TSRevNumber::
InitializeSectionRevisions(int numGlobalIds, int numBlockIds)
{
    releaseBlockSectionRevs.resize(numBlockIds, 0);
    releaseSectionRevs.resize(numGlobalIds, 0);
}

void TSRevNumber::
InitializeRevisionChangeData()
{
}

void  TSRevNumber::
UpdateFileRevisions()
{
    fileSectionRevs = releaseSectionRevs;
    fileBlockSectionRevs = releaseBlockSectionRevs;
}

void TSRevNumber::
UpdateReleaseSectionRevisions()
{
    std::vector<TSRevChangeData>::iterator revChangeIter;
    for (revChangeIter = revChangeDefs.begin(); revChangeIter != revChangeDefs.end(); revChangeIter++) {
        TSRevChangeData changeData = *revChangeIter;
        int Rev = changeData.GetRevision();
        if (Rev > releasePatRevision)
            releasePatRevision = Rev;
        std::vector<TSsectChangeData> secChanges = changeData.GetSectionChanges();
        std::vector<TSsectChangeData>::iterator secChangeIter;
        for (secChangeIter = secChanges.begin(); secChangeIter != secChanges.end(); secChangeIter++) {
            TSsectChangeData secData = *secChangeIter;
            int sectid = secData.GetSectionId();
            if (secData.GetSectionType() == TSGlobalSection) {
                if (sectid >= releaseSectionRevs.size())
                    releaseSectionRevs.resize(sectid+1, 0);
                // update the sectionRev based on the contents of the revChangeData;
                releaseSectionRevs[secData.GetSectionId()] = secData.GetSectionRev();
            }
            else {
                if (sectid >= releaseBlockSectionRevs.size())
                    releaseBlockSectionRevs.resize(sectid+1, 0);
                releaseBlockSectionRevs[secData.GetSectionId()] = secData.GetSectionRev();
            }
        }
    }
}


void TSRevNumber::
ModifyRevDefitionData(const std::vector<TSRevChangeData>& revDefs,
                      const std::set<int>& blockSecUsed,
                      const std::set<int>& secUsed)
{
    revChangeDefs = revDefs;
    sectionUsed = secUsed;
    blockSectionUsed = blockSecUsed;
    UpdateReleaseSectionRevisions();

}


void TSRevNumber::
Serialize(std::vector<unsigned int>& outData)
    
{
    int fileSecSize = fileSectionData.size();
    // rev 0 file no data to write
    if (fileSecSize == 0) return;
    
    outData.push_back(filePatRevision);
    outData.push_back(fileSecSize);

    std::map <int, std::vector<TSsectChangeData>>::iterator revIter;
    for (revIter = fileSectionData.begin(); revIter != fileSectionData.end(); revIter++) {
        int Rev = revIter->first;
        outData.push_back(Rev);

        std::vector<TSsectChangeData> revSecData = revIter->second;
        std::vector<TSsectChangeData>::iterator secIter;
        int numSections = revSecData.size();
        outData.push_back(numSections);
        for (secIter = revSecData.begin(); secIter != revSecData.end(); secIter++) {
            outData.push_back(secIter->GetSectData());
        }
    }
}

void TSRevNumber::
Deserialize(std::vector<unsigned int>& serializedData)
{
    fileSectionData.clear();
    int numMinorRevs = 0;
    int dataIndex = 0;
    filePatRevision = serializedData[dataIndex++];
    int fileSecSize = serializedData[dataIndex++];
    for (int mapIndex = 0; mapIndex < fileSecSize; mapIndex++) {
        int RevNumber = serializedData[dataIndex++];
        int numSectionRecs = serializedData[dataIndex++];
        std::vector<TSsectChangeData> secDataArray;
        for (int secRecIndex = 0; secRecIndex < numSectionRecs; secRecIndex++) {
            int sectionId = 0;
            int sectionRev = 0;
            int sectionData = serializedData[dataIndex++];
            TSsectChangeData secData(sectionData);
            secDataArray.push_back(secData);
        }
        fileSectionData[RevNumber] = secDataArray;
    }
}


bool  TSRevNumber::
CheckRevision()
{
    bool incompatibleRev = false;
    std::map <int, std::vector<TSsectChangeData>>::iterator revIter;
    int numRecs = fileSectionData.size();
    if (numRecs > 0 || filePatRevision > 0) {
        for (revIter = fileSectionData.begin(); revIter != fileSectionData.end(); revIter++) {
            int Rev = revIter->first;
            std::vector<TSsectChangeData> revSecData = revIter->second;
            std::vector<TSsectChangeData>::iterator secIter;
            for (secIter = revSecData.begin(); secIter != revSecData.end(); secIter++) {
                if (secIter->GetSectionType() == TSGlobalSection && (secIter->GetSectionId() < fileSectionRevs.size())) {
                    if (fileSectionRevs[secIter->GetSectionId()] != secIter->GetSectionRev()) {
                        fileSectionRevs[secIter->GetSectionId()] = secIter->GetSectionRev();
                        incompatibleRev = true;
                    }
                }
                else if (secIter->GetSectionType() == TSBlockSection && (secIter->GetSectionId() < fileBlockSectionRevs.size())) {
                    if (fileBlockSectionRevs[secIter->GetSectionId()] != secIter->GetSectionRev()) {
                        fileBlockSectionRevs[secIter->GetSectionId()] = secIter->GetSectionRev();
                        incompatibleRev = true;
                    }
                }
            }
        }
    }

    bool status = true;
    if ((filePatRevision > releasePatRevision) && incompatibleRev)
        status = false;
    return status;

}


void  TSRevNumber::
SetRevNumberFromContents()
{
    // create a lookup from TSRevChangeData to revision number
    std::map<std::vector<TSsectChangeData>, int> sectionChangeDataToRevMap;
    std::vector<TSRevChangeData>::iterator revChangeIter;
    for (revChangeIter = revChangeDefs.begin(); revChangeIter != revChangeDefs.end(); revChangeIter++) {
        TSRevChangeData changeData = *revChangeIter;
        int Rev = changeData.GetRevision();
        std::vector<TSsectChangeData> secChanges = changeData.GetSectionChanges();
        sectionChangeDataToRevMap[secChanges] = Rev;
    }

    fileSectionData.clear();
    int revision = 0;
    std::map<std::vector<TSsectChangeData>, int> ::iterator revIter;
    for (revIter = sectionChangeDataToRevMap.begin(); revIter != sectionChangeDataToRevMap.end(); revIter++) {
        std::vector<TSsectChangeData>  secChanges = revIter->first;
        std::vector<TSsectChangeData>::iterator secChangeIter;
        bool sectionsUsed = true;
        // check the all the sections that make up this revision are used, if any are not used this the file
        // is not this revision.
        for (secChangeIter = secChanges.begin(); secChangeIter != secChanges.end() && sectionsUsed == true; secChangeIter++) {
            if ((secChangeIter->GetSectionType() == TSGlobalSection && sectionUsed.find(secChangeIter->GetSectionId()) == sectionUsed.end()) ||
                (secChangeIter->GetSectionType() == TSBlockSection  && blockSectionUsed.find(secChangeIter->GetSectionId()) == blockSectionUsed.end())) {
                sectionsUsed = false;
            }
        }

        if (sectionsUsed) {
            // all the sections for this revision are used, now add a entry to the UPFRevNumLookup if it is the last definition
            // in minorRevChangeData object that contains these sections. (for exmaple if minor rev 1 is (sec1, rev1 and sec2 rev2)
            // and rev 4 is (sec1, rev2 and sec2 rev3), we only want to add the (sec1, rev2, sec2 rev3) entry to the list. To verify
            // this is the last entry, create objects using the releaseSectionRevs array to get the rev, if will contains the last
            // section rev found in the minorRevChangeData.
            std::vector<TSsectChangeData> lastReleasesecChanges;
            for (secChangeIter = secChanges.begin(); secChangeIter != secChanges.end(); secChangeIter++) {
                
                TSsectChangeData revSecData(secChangeIter->GetSectionId(), secChangeIter->GetSectionType(), (secChangeIter->GetSectionType() == TSGlobalSection) ? releaseSectionRevs[secChangeIter->GetSectionId()] : releaseBlockSectionRevs[secChangeIter->GetSectionId()] );
                lastReleasesecChanges.push_back(revSecData);
            }

            if (lastReleasesecChanges == secChanges) {
                // add the sections to the UPFRevNumLookup
                fileSectionData[revIter->second] = lastReleasesecChanges;
                if (revision < revIter->second)			 
                    revision = revIter->second;			
            }
        }
    }
    
    filePatRevision = revision;
}

void  TSRevNumber::
AddSectionUsed(int sectid) 
{
    sectionUsed.insert(sectid);
}

void  TSRevNumber::
AddBlockSectionUsed(int sectid) 
{
    blockSectionUsed.insert(sectid);
}


void TSRevNumber::
DebugDump(FILE* file, int indent)
{
}



int   TSRevNumber::
GetFilePatRevsion() const
{
    return filePatRevision;
}


int  TSRevNumber::
GetFileBlockSectionRevision(int sectid) const
{
    return (sectid < fileBlockSectionRevs.size()) ? fileBlockSectionRevs[sectid] : 0;
}

int  TSRevNumber::
GetFileSectionRevision(int sectid) const
{
    return (sectid < fileSectionRevs.size()) ? fileSectionRevs[sectid] : 0;
}




