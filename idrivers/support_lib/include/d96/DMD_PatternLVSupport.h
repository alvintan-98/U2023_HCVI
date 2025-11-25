//============================================================================================================
//
//  Copyright (C) LTX-Credence 2012
//                ALL RIGHTS RESERVED
//
//  Authors:  Gary Tellgren & Jim Mosley
//
//  Module:  DMD_PatternLVSupport.h
//
//  Created: Nov 6, 2012
//
//  Description:
//
//  This file contains the classes that support cross referencing pattern addresses
//  specifically for an DPin96 instrument load variant.
//
//============================================================================================================

#pragma once

#include <TS_PatternSupport.h>


//********************************************************************************
//
//  DMDMainAddrXref
//
//  Description:
//
//  This class contains information that is used to
//  obtain the original vector(s), as seen from the top level prior to flattening.
//
//  It uses the PatternAddrXref's members and Read/Write services.
//
//  Note : Although we are overwriting methods AddEntry, GetOrigAddr, GetDestAddr
//         these methods are not defined virtual, since the usage of
//	   these methods is done on pointer to current class and not with pointer
//	   to PatternAddrXref.
//
//********************************************************************************

class DMDMainAddrXref: public TSPatternAddrXref
{
public:

  //-----------------------------------------------------------------------------
  // Class constructor
  //-----------------------------------------------------------------------------
  DMDMainAddrXref();

  //-----------------------------------------------------------------------------
  // Class copy constructor
  //-----------------------------------------------------------------------------
  DMDMainAddrXref(const DMDMainAddrXref& mainAddrXref);

  //-----------------------------------------------------------------------------
  // Class destructor
  //-----------------------------------------------------------------------------
  ~DMDMainAddrXref();

  //-----------------------------------------------------------------------------
  // Adds an entry into the Xref
  //-----------------------------------------------------------------------------
  void AddMainEntry (int source_addr, int entry_type, int num_vecs, int new_end, int table_index);

  //-----------------------------------------------------------------------------
  // Does a lookup for source address in MainXref table and computes the 
  // destination laddress it resolves to.  If an address expands to a block 
  // of destination addresses the dest_end_addr gives the end of the block 
  // address.  No attempt is made to identify past the last vector, i.e. 
  // subroutines are not supported at the moment.
  //-----------------------------------------------------------------------------
  int FindOrigEntry(int address, int& dest_begin_addr, int& dest_end_addr, int& table_index) const;

  //-----------------------------------------------------------------------------
  //  Does a lookup for a destination tester address and returns an original
  //  source start address.
  //-----------------------------------------------------------------------------
  int  FindEntry(int destAddr, int& orig_start_addr, int& table_index) const;

  //-----------------------------------------------------------------------------
  //  Save the DMDMainAddrXref data to persistent storage for later use.
  //-----------------------------------------------------------------------------
  virtual void Serialize(IntVector& data) const;

  //-----------------------------------------------------------------------------
  //  Read back the data for the DMDMainAddrXref file from persistent storage.
  //-----------------------------------------------------------------------------
  virtual unsigned int Deserialize(const IntVector& data, const unsigned int& startIdx = 0);

  //-----------------------------------------------------------------------------
  //  Calculate the size (in ints) of the buffer needed to store the serialized this object.
  //-----------------------------------------------------------------------------
  virtual unsigned int GetSerializedSize(void) const;

  //-----------------------------------------------------------------------------
  // Display the contents of the DMDMainAddrXref object.
  //-----------------------------------------------------------------------------
  void DebugDump(FILE *file = stderr, unsigned int indent = 0) const;

protected:

  VIntArray NumVecs;
  VIntArray RecurseType;
  VIntArray NumLoops;
  VIntArray TableIndex;

private:

  int GetOrigAddr (int addr, int& orig_start_addr, int& orig_end_addr) const;	// Not implemented
  int GetDestAddr (int addr, int& dest_start_addr, int& dest_end_addr) const;	// Not implemented
};



//======================================================================================================
//
//  DMDGenericPatXref
//
//  Description:
//
//  Lookup for DMD Instrument Patterns. This lookup is used to convert between Generic pattern
//  locations and UOD translated locations. When a Generic pattern is translated, it is done in three phases, 
//  each of these phases has their own xref. This object combines all these Xrefs into a single interface. 
//  The translation process first expands loops. Next the pattern flattens subroutines.  Each of these
//  operations has its own XRef contained in this object.
//
//======================================================================================================

class DMDGenericPatXref
{
 public:

  //-----------------------------------------------------------------------------
  // Constructor.
  //-----------------------------------------------------------------------------
  DMDGenericPatXref(int group_size = 1);

  //-----------------------------------------------------------------------------
  // Copy Constructor.
  //-----------------------------------------------------------------------------
  DMDGenericPatXref(const DMDGenericPatXref& genericPatXref);

  //-----------------------------------------------------------------------------
  // Destructor.
  //-----------------------------------------------------------------------------
  ~DMDGenericPatXref();

  //-----------------------------------------------------------------------------
  // Add a Main entry 
  //-----------------------------------------------------------------------------
  void AddMainEntry (int source_addr, int entry_type, int num_vecs, int new_end, int table_index);

  //-----------------------------------------------------------------------------
  // Add a Loop entry 
  //-----------------------------------------------------------------------------
  void AddLoopEntry (int source_addr, int entry_type, int num_vecs, int new_end, int loop_count, int level, int& table_index);

  //-----------------------------------------------------------------------------
  // DO NOT USE: Returns the location of the generic address in the destination pattern - STUBBED
  //-----------------------------------------------------------------------------
  void GetDestAddr (int address, int& dest_begin_addr, int& dest_end_addr);

  //-----------------------------------------------------------------------------
  // NOT SUPPORTED
  // Get the original vector location in the generic pattern source for the specified
  // location. 
  //-----------------------------------------------------------------------------
  void GetOrigAddr (int address,  int& orig_start_addr);

  //-----------------------------------------------------------------------------
  //  Save the DMDGenericPatXref data to persistent storage for later use.
  //-----------------------------------------------------------------------------
  void Serialize(IntVector& data) const;

  //-----------------------------------------------------------------------------
  //  Read back the data for the DMDGenericPatXref file from persistent storage.
  //-----------------------------------------------------------------------------
  unsigned int Deserialize(const IntVector& dataVector, const unsigned int& startIdx = 0);
  
  //-----------------------------------------------------------------------------
  //  Calculate the size (in ints) of the buffer needed to store the serialized this object.
  //-----------------------------------------------------------------------------
  unsigned int GetSerializedSize(void) const;

  //-----------------------------------------------------------------------------
  // Display the contents of the DMDGenericPatXref object.
  //-----------------------------------------------------------------------------
  void DebugDump(FILE *file = stderr, unsigned int indent = 0) const;
  
 private:

  int GetOrigAddr (int addr, int& orig_start_addr, int& orig_end_addr) const;	// Not implemented
  int GetDestAddr (int addr, int& dest_start_addr, int& dest_end_addr) const;	// Not implemented

  DMDMainAddrXref        MainXref;
  int                    GroupSize;
};

