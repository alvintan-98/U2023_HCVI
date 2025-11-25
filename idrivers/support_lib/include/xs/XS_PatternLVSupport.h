//============================================================================================================
//
//  Copyright (C) LTX-Credence 2012
//                ALL RIGHTS RESERVED
//
//  Authors:  Gary Tellgren & Jim Mosley
//
//  Module:  XS_PatternLVSupport.h
//
//  Created: Nov 6, 2012
//
//  Description:
//
//  This file contains the classes that support cross referencing pattern addresses
//  specifically for an X Series instrument load variant.
//
//============================================================================================================

#pragma once

#include <TS_PatternSupport.h>
#include "register_names.h"


//****************************************************************************
//
//  XSGenericToCpmDpmXref
//
//  Description:
//
//  This class contains information that is used to
//  obtain the original vector(s), given the translated Cpm/Dpm vector 
//  locations or to convert the generic address into the corresponding CPM or
//  DPM address. 
//
//  It uses the PatternAddrXref's members and Read/Write services.
//  Note : Although we are overwriting methods AddEntry, GetOrigAddr, GetDestAddr
//         these methods are not defined virtual, since the usage of
//	   these methods is done on pointer to current class and not with pointer
//	   to PatternAddrXref.
//
//****************************************************************************/

class XSGenericToCpmDpmXref : public TSPatternAddrXref
{
public:

  //-----------------------------------------------------------------------------
  // Class constructor
  //-----------------------------------------------------------------------------
  XSGenericToCpmDpmXref(); 

  //-----------------------------------------------------------------------------
  // Class copy constructor.
  //-----------------------------------------------------------------------------
  XSGenericToCpmDpmXref(const XSGenericToCpmDpmXref& cpmDpmXref);

  //-----------------------------------------------------------------------------
  // Class destructor
  //-----------------------------------------------------------------------------
  ~XSGenericToCpmDpmXref();


  //-----------------------------------------------------------------------------
  // Adds an entry into the Xref used to convert between Generic and DPM/CPM locations.
  //-----------------------------------------------------------------------------
  void AddGenericEntry (int generic_addr, int dpm_end, int cpm_end);

  //-----------------------------------------------------------------------------
  // Returns the location of the generic address. If the destination address is
  // CPM, the return value cpm_address will be TRUE, if the destination address is
  // in DPM the cpm_address parameter will be FALSE). The dest_start and dest_addr
  // are the start and end address of the vector. The return value will be true
  // if dest_start and dest_end are the same, and False if they are different.
  //-----------------------------------------------------------------------------
  int GetDestAddr (int generic_addr, bool& cpm_address, int& dest_start, int& dest_end);

  //-----------------------------------------------------------------------------
  // Get the original vector location in the generic pattern source for the specified
  // location. The cpm_address parameter is used to specify the address is a CPM
  // address (TRUE) or a DPM address (FALSE).  Returns TRUE if the  generic addr 
  // references only one vector.
  //-----------------------------------------------------------------------------
  int GetOrigAddr (int addr, bool cpm_address, int& orig_start_addr, int& orig_end_addr) const;

  //-----------------------------------------------------------------------------
  // Set the location of the last DPM vector, this is used by the xref when 
  // determining the translated location.
  //-----------------------------------------------------------------------------
  void SetNumDpmVectors(int num_dpm_vectors) { NumDpmVectors = num_dpm_vectors; }

  //-----------------------------------------------------------------------------
  // Returns the number of Dpm vectors in the generic cpm/dpm xref
  //-----------------------------------------------------------------------------
  int GetNumDpmVectors() { return NumDpmVectors; }

  //-----------------------------------------------------------------------------
  //  Save the XSGenericToCpmDpmXref data to persistent storage for later use.
  //-----------------------------------------------------------------------------
  virtual void Serialize(IntVector& data) const;

  //-----------------------------------------------------------------------------
  //  Read the data for a XSGenericToCpmDpmXref object back from persistent storage.
  //-----------------------------------------------------------------------------
  virtual unsigned int Deserialize(const IntVector& data, const unsigned int& startIdx = 0);

  //-----------------------------------------------------------------------------
  // Calculate the size (in ints) of the buffer needed to store the serialized this object.
  //-----------------------------------------------------------------------------
  virtual unsigned int GetSerializedSize(void) const;


private:

  int GetOrigAddr (int addr, int& orig_start_addr, int& orig_end_addr) const;	// Not implemented
  int GetDestAddr (int addr, int& dest_start_addr, int& dest_end_addr) const;	// Not implemented
						
  int NumDpmVectors; 
};



//=============================================================================================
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
//=============================================================================================

class XSGenericPatXref
{
public:

  //-----------------------------------------------------------------------------
  // Class constructor
  //-----------------------------------------------------------------------------
  XSGenericPatXref(int group_size = 1);

  //-----------------------------------------------------------------------------
  // Class copy constructor
  //-----------------------------------------------------------------------------
  XSGenericPatXref(const XSGenericPatXref& genericPatXref);

  //-----------------------------------------------------------------------------
  // Class destructor
  //-----------------------------------------------------------------------------
  ~XSGenericPatXref();

  //-----------------------------------------------------------------------------
  // Total number of xref elements (add together num elements for all xrefs).
  //-----------------------------------------------------------------------------
  int GetNumElements() const;

  //-----------------------------------------------------------------------------
  // Add an entry to the GenericExp Xref
  //-----------------------------------------------------------------------------
  void AddGenericExpEntry (int generic_addr, int new_end);

  //-----------------------------------------------------------------------------
  // Adds an entry into the CpmDpmXref used to convert between Generic and DPM/CPM locations.
  //-----------------------------------------------------------------------------
  void AddGenericCpmDpmEntry (int generic_addr, int dpm_end, int cpm_end);

  //-----------------------------------------------------------------------------
  // Add an entry to the CpmVrptXref
  //-----------------------------------------------------------------------------
  void AddCpmVRptEntry (int cpm_addr, int new_end);

  //-----------------------------------------------------------------------------
  // Add an entry to the DpmVrptXref
  //-----------------------------------------------------------------------------
  void AddDpmVRptEntry (int dpm_addr, int new_end);

  //-----------------------------------------------------------------------------
  // Returns the location of the generic address in the destination pattern. If 
  // the destination address is CPM, the return value cpm_address will be TRUE, 
  // if the destination address is in DPM the cpm_address parameter will be FALSE). 
  // The dest_start and dest_addr are the start and end address of the vector. 
  // The return value will be true if dest_start and dest_end are the same, 
  // and False if they are different.
  //-----------------------------------------------------------------------------
  int GetDestAddr (int generic_addr, bool& cpm_address, int& start_addr, int& end_addr);

  //-----------------------------------------------------------------------------
  // Get the original vector location in the generic pattern source for the specified
  // location. The cpm_address parameter is used to specify the address is a CPM
  // address (TRUE) or a DPM address (FALSE).  Returns TRUE if the  generic addr 
  // references only one vector.
  //-----------------------------------------------------------------------------
  int GetOrigAddr (int address, bool cpm_address, int& orig_start_addr, int& orig_end_addr);

  //-----------------------------------------------------------------------------
  // Set the location of the last DPM vector, this is used by the xref when 
  // determining the translated location.
  //-----------------------------------------------------------------------------
  void SetNumDpmVectors(int num_dpm_vector_groups) { GenericToCpmDpm.SetNumDpmVectors(num_dpm_vector_groups); }

  //-----------------------------------------------------------------------------
  // Returns the number of Dpm vectors in the generic cpm/dpm xref
  //-----------------------------------------------------------------------------
  int GetNumDpmVectors() { return GenericToCpmDpm.GetNumDpmVectors(); }

  //-----------------------------------------------------------------------------
  //  Save the XSGenericPatXref data to persistent storage for later use.
  //-----------------------------------------------------------------------------
  void Serialize(IntVector& data) const;

  //-----------------------------------------------------------------------------
  //  Read back the data for the XSGenericPatXref file from persistent storage.
  //-----------------------------------------------------------------------------
  unsigned int Deserialize(const IntVector& data, const unsigned int& startIdx = 0);
  
  //-----------------------------------------------------------------------------
  //  Calculate the size (in ints) of the buffer needed to store the serialized this object.
  //-----------------------------------------------------------------------------
  unsigned int GetSerializedSize(void) const;

  //-----------------------------------------------------------------------------
  // Display the contents of the XSGenericPatXref object.
  //-----------------------------------------------------------------------------
  void DebugDump(FILE *file = stderr, int indent = 0) const;
  
 private:

  XSGenericToCpmDpmXref GenericToCpmDpm;
  TSPatternAddrXref     GenericExp;
  TSPatternAddrXref     CpmVrpt;
  TSPatternAddrXref     DpmVrpt;
  int                   GroupSize;
};




//
// This is a helper class for XS memories associated with CPM and DPM. They get
// written 4 (or sometimes 8) vectors at a time, and since we want to be efficient
// we need to do one write every 4 vectors. We also need to do read-modify-write
// in cases where only some of the vectors in a particular location are being written.
class XSMemoryWriteHelper
{
    reg_names m_ptrReg;    // pointer register for the memory to be written
    reg_names m_dataReg;   // register to write the data to
    int m_loadAddress;
    uint32_t m_vectorData; // cached data to be written
    uint32_t m_writeMask;  // mask of the valid data in this register
    uint32_t m_registerWriteMask;  // mask of the valid data in this register
    int32 m_lastAddress;   // the last mod4 address that was written
    int32 m_currentAddress;// which mod4 address this data will go to
    int m_tchan;           // the channel we are writing
    int m_vectorsPerWord;  // number of vectors in each register write (4 or 8)
    int m_vectorMask;      // a mask of one vector's worth of data (0xf or 0xff)
    int m_vectorSize;      // number of bits devoted to each vector (8 or 4), includes unused bits

    void Init();           // initialize for next write

public:
    XSMemoryWriteHelper(int tchan, int loadAddress, reg_names dataReg, reg_names ptrReg, int vectorsPerWord, uint32_t registerWriteMask = 0xffffffff);
    ~XSMemoryWriteHelper();
    void Write (int address, int data); // write data to address
    void FlushBuffer ();                // write any unwritten data left over
};

class XSMemoryReadHelper
{
    reg_names m_ptrReg;    // pointer register for the memory to be written
    reg_names m_dataReg;   // register to write the data to
    int m_loadAddress;
    uint32_t m_vectorData; // cached data to be written
    uint32_t m_registerReadMask;  // mask of the valid data in this register
    int32 m_currentAddress;// which mod4 address this data will go to
    int m_tchan;           // the channel we are writing
    int m_vectorsPerWord;  // number of vectors in each register write (4 or 8)
    int m_vectorMask;      // a mask of one vector's worth of data (0xf or 0xff)
    int m_vectorSize;      // number of bits devoted to each vector (8 or 4), includes unused bits

    void Init();           // initialize for next read

public:
    XSMemoryReadHelper(int tchan, int loadAddress, reg_names dataReg, reg_names ptrReg, int vectorsPerWord, uint32_t registerReadMask = 0xffffffff);
    ~XSMemoryReadHelper();
    int Read(int address);
    void ReadBuffer();
};
