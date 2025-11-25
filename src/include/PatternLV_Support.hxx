//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: PatternLV_Support.hxx
// Created: Oct 27, 2000
// Description:  
//
//   This file contains support objects that are used by the PatternLV object for
//   compiling and translating patterns.
//

#pragma once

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

#include <SAPatCompile/SAC_Pgid.hxx>

#if !defined(PATTERNGROUPSUPPORT_HXX)
#include <PatternGroupSupport.hxx>
#endif



#else
// The object is to be build for use in shared memoryw

#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#include <string.h>
#include <stdio.h>

#include <PrimitiveArrays.hxx>

#include <PackInt2dArray.hxx>

#ifndef EV_SEGMENT_HXX
#include <Segments.hxx>
#endif

#ifndef DSP_SEND_PATTERNDATA_HXX
#include <DSP_Send_PatternData.hxx>
#endif

#include <PinVars.h>
#include <dev/UTLPatternSupport.h>
#include "include/dev/UTL_BaseWrapper.h"

#endif // defined(STAND_ALONE)

#ifndef	_STRINGS_H
#include <strings.h>
#endif

#ifndef SIGNAL_HEADER_HXX
#include <SignalHeader.hxx>
#endif


#if !defined(WSVECTOR_DATA_OBJECTS_HXX)
#include <WSVectorDataObjects.hxx>
#endif

#ifndef DNT_CELLTRANSITION_HXX
#include <DNT_CellTransition.hxx>
#endif

#ifndef MICRO_INST_PARSER_HXX
#include <MicroInstParser.hxx>
#endif

#ifndef UTL_COMMON_PAT_TYPES_h
#include <dev/UTLCommonPatTypes.h>
#endif

#ifndef PERPIN_ALIASMAP_H
#include <PerPinAliasMap.h>
#endif

// ---------------------------------------------------------------------------
// Class VM_PatDataPerDataRatio declaration
// ---------------------------------------------------------------------------
typedef std::vector<int>            Vector1dInt;
typedef Vector1dInt::iterator       Vector1dIntIter;
typedef Vector1dInt::const_iterator Vector1dIntConstIter;
typedef std::vector<Vector1dInt>    Vector2dInt;
typedef Vector2dInt::iterator       Vector2dIntIter;
typedef Vector2dInt::const_iterator Vector2dIntConstIter;
typedef std::vector<Vector2dInt>    Vector3dInt;
typedef Vector3dInt::iterator       Vector3dIntIter;
typedef Vector3dInt::const_iterator Vector3dIntConstIter;

class VM_PatDataPerDataRatio {
private:
    Vector3dInt m_PatDataPerDataRatio;  // 3-dimentional int array to store data

public:
    VM_PatDataPerDataRatio();
    VM_PatDataPerDataRatio(EVP_BaseID id);
    VM_PatDataPerDataRatio(const VM_PatDataPerDataRatio& other);
    VM_PatDataPerDataRatio& operator=(const VM_PatDataPerDataRatio& other);
    ~VM_PatDataPerDataRatio();

    // Presizes the data container to have exactly num_rows with num_columns each.
    // Preset the data to -1.
    void PreSize(const std::vector<unsigned int>& data_ratios, int num_columns);
    // Clears all the memory allocated by the DataContainer
    void Clear();
    int GetMaxDataRatios() const;
    const Vector2dInt& GetPatDataRatioVector(int data_ratio) const;
    const Vector1dInt& GetPatDataVector(int data_ratio, int phase) const;
    bool SetPatData(int data_ratio, int phase, int pin, int value);
    int GetPatData(int data_ratio, int phase, int pin) const;
    // Debug information of the DataContainer
    void DebugDump(FILE* fp, int indent, const char* name) const;
}; // class VM_PatDataPerDataRatio

enum EVP_ScanHardwareMode {
  EVP_NoLoadReq,
  EVP_LegacyScanMode,
  EVP_SeaOfScanMode
};


/****************************************************************************
              VM_IntArray - virtual memory int array
    ****************************************************************************/
class VM_IntArray {
public:
  VM_IntArray (int def_value = 0, int step = 1, int start_size = 0);
  ~VM_IntArray ();

  int  &operator[] (int index);
  const int &operator[] (int index) const;

  int GetSize () const;
  int *GetArray () const;
  int GetDefault () const;
  void Recreate ();
  void PreSize (int size);
  void Clear();
    
private:
  int *List;
  int Size;
  int Step;
  int DefValue;

  void Resize (int size);
};
inline int VM_IntArray::GetSize () const	{ return Size; };
inline int *VM_IntArray::GetArray () const	{ return List; };
inline void VM_IntArray::PreSize (int size) 	{ Resize (size); };
inline void VM_IntArray::Clear ()        	{ if (List) delete[] List; List = NULL; };

    /****************************************************************************
              VM_Int16Array - virtual memory int16 array
    ****************************************************************************/
class VM_Int16Array {
public:
  VM_Int16Array (int16 def_value = 0, int step = 1, int start_size = 0);
  ~VM_Int16Array ();

  int16  &operator[] (int index);
  const int16 &operator[] (int index) const;
  int operator== (const VM_Int16Array& obj);
  VM_Int16Array& operator= (const VM_Int16Array& obj);
  int GetSize () const;
  int16 *GetArray () const;
  int16 GetDefault () const;

  void SetArray (int num_elements, int16* values);
  void Recreate ();
  void PreSize (int size);
  void Zap();
  void Clear();
  void Clean();
  void ExchangeContents(VM_Int16Array& obj);
    
private:
  int16 *List;
  int Size;
  int Step;
  int16 DefValue;

  void Resize (int size);
};
inline int VM_Int16Array::GetSize () const	{ return Size; };
inline int16 *VM_Int16Array::GetArray () const	{ return List; };
inline void VM_Int16Array::PreSize (int size) 	{ Resize (size); };
inline void VM_Int16Array::Clear ()        	{ if (List) delete[] List; List = NULL; };




/****************************************************************************
              VM_HeaderIdArray - virtual memory HeaderId array
    ****************************************************************************/
class VM_HeaderIdArray: public VM_IntArray {
public:
  VM_HeaderIdArray (int step = 2, int start_size = 0): VM_IntArray(EVP_NULL_HEADER_ID, step, start_size) {}
  EV_HeaderId  &operator[] (int index)                  { return (EV_HeaderId&) VM_IntArray::operator[](index); };
  const EV_HeaderId &operator[] (int index) const       { return (EV_HeaderId&) VM_IntArray::operator[](index); };
};

/****************************************************************************
              VM_PinDataArray - virtual memory array used to store pin data
    ****************************************************************************/
typedef VM_Int16Array VM_PinDataArray;



/****************************************************************************
    PatternAddrXref - this class contains information that is used to
    obtain the original vector(s), given the translated vector location. A pointer
    to an object of this type is contained in PatternLV.
    ****************************************************************************/
#define MAX_XREF_ENTRIES (0x100000 - 32)  // Maximum entries to prevent SHMEM problem

class PatternAddrXref : public BaseSharedObject {
public:
  PatternAddrXref(int compress);
  ~PatternAddrXref();
  void DebugDump(FILE *file = stderr, unsigned int indent =0, const char* selector = NULL) const;

  //Add this function to avoid hiding-base-function warning for workshop 6.0
  void DebugDump(FILE *file = stderr, int indent = 0) const;

  int GetInvalid() { return invalid; }

  int GetNumElements() const { return num_elements; }
  friend class PatternAddrXrefData;
    
protected:
  
  int use_compression;
  int num_elements;
  int invalid;
  IntArray Addrs;
  IntArray OrigEnd;
  IntArray NewEnd;
};


/****************************************************************************
    PatternEvoXref - this class contains inforamation that is used to
    obtain the evo line number(s), given the translated vector offset. A pointer
    to an object of this type is contained in PatternLV. This class overwrites
    few of the the methods of PatternAddrXref and contains no additional members.
    It uses the PatternAddrXref's members and Read/Write services.
    Note : Although we are overwriting methods AddEntry, GetOrigAddr, GetDestAddr
           FindMatch there methods are not defined virtual, since the usage of
	   these methods is done on pointer to current class and not with pointer
	   to PatternAddrXref.
    ****************************************************************************/
class PatternEvoXref : public PatternAddrXref {
public:
  PatternEvoXref(int compress = FALSE);
  ~PatternEvoXref();
  // Add Xref entry, if not compressing, orig_end will be ignored
  void AddEntry (int evo_line_number, int vector_addr);

  // Get the evo line number for the vector specified.
  int GetEvoLineNumber(int vector, int& evo_line_number) const;

  // static variable to store increment for current phase of Read/Write
  // Defaulted to 1.
  static int Incrementer;

private:
  // returns the index of the record that matches the addr specified, If
  // no match exists, returns the index of the largest address that is still
  // less than the specified addr, if there is no such entry  -1 is returned.
  int FindMatch(int *vector_array, int *line_array, int size, int &incrementer, int vector) const;
  void AddEntry (int addr, int orig_end, int new_end);		// Not implemented
  int FindMatch(int* addr_array, int size, int addr) const;	// Not implemented
  int GetOrigAddr (int addr, int& orig_start_addr, int& orig_end_addr) const;	// Not implemented
  int GetDestAddr (int addr, int& dest_start_addr, int& dest_end_addr) const;	// Not implemented
};


union EVP_AliasDataUnion{
  int16 all;
  struct {
    BITFIELD2(
    char alias,
    int8 patsel
    )
  } parts;
};





//====================================================================================
//  EVP_DefaultVectorData - This class contains a virtual memory array of default
//  vector data. There is one entry for each WFTRefid that is used by the pattern.
//  When the a pattern is compiled that uses the DefaultVector, the pattern object 
//  will create a compiled version of the default vector for each WFTRef that is used
//  by the pattern. This will be reused by subsequent vectors that use the same WFTRef.
//  When the compile is complete the object will be Cleared  out (all the memory that
//  it uses will be freed).
//
//====================================================================================
class EVP_DefaultVectorData {
public:
  
  //-------------------------------------------------------------------------------------------------------
  // Constructor for the class, initialize to 0 default vectors, num_pins = 0;
  //-------------------------------------------------------------------------------------------------------
  EVP_DefaultVectorData();

  //-------------------------------------------------------------------------------------------------------
  // Destruct the object, free any memory allocated by this object.
  //-------------------------------------------------------------------------------------------------------
  ~EVP_DefaultVectorData();

  //-------------------------------------------------------------------------------------------------------
  // Sets the NumPins data member which is used when DefaultVectorData is allocated 
  // for each new wftrefid that is encountered during the compile.
  //-------------------------------------------------------------------------------------------------------
  void SetNumPins (int num_pins);

  //-------------------------------------------------------------------------------------------------------
  // Returns the NumPins data member which is used when DefaultVectorData is allocated 
  // for each new wftrefid that is encountered during the compile.
  //-------------------------------------------------------------------------------------------------------
  int GetNumPins () const;

  //-------------------------------------------------------------------------------------------------------
  // Returns the size of the array of default vector pointers. This is the 
  // number of possible wftrefids that have default vectors compiled (not all
  // of the entries in the list will be used, a pattern could use wftrefid 1 and 4
  // only and this list will contain the following entrys.
  //
  //  DefaultVector[0] = NULL
  //  DefaultVector[1] = default vector for wftrefid 1
  //  DefaultVector[2] = NULL
  //  DefaultVector[3] = NULL
  //  DefaultVector[4] = default vector for wftrefid 4
  //-------------------------------------------------------------------------------------------------------
  int GetNumWftrefids() const;

  //-------------------------------------------------------------------------------------------------------
  // Returns a pointer to the data for the default vector that uses the specified wftrefid.
  // If a default vector has not been compiled yet for this wftrefid NULL will be returned.
  //-------------------------------------------------------------------------------------------------------
  int16* GetDefaultVectorData(int wftrefid);

  //-------------------------------------------------------------------------------------------------------
  // Removes any memory created by this object.
  //-------------------------------------------------------------------------------------------------------
  void Clear();    


  //-------------------------------------------------------------------------------------------------------
  // Allocates memory for a default vector that is compiled with the specified wftref id.
  //-------------------------------------------------------------------------------------------------------
  int16* AllocateVectorData (int wftrefid);

  const VM_PatDataPerDataRatio& GetAliasGroupIdContainer() const;
  const VM_PatDataPerDataRatio& GetPSelIdContainer() const;
  const VM_PatDataPerDataRatio& GetDirIdContainer() const;
  
  void SetAliasGroupIdContainer(const VM_PatDataPerDataRatio& data);
  void SetPSelIdContainer(const VM_PatDataPerDataRatio& data);
  void SetDirIdContainer(const VM_PatDataPerDataRatio& data);
  
private:

  //-------------------------------------------------------------------------------------------------------
  // Adds more elements to the list of DefaultVectors. This just changes the size of the list
  // of pointers. To create space for default vector data for a specified wftrefid use the 
  // AllocateVectorData method.
  //-------------------------------------------------------------------------------------------------------
  void Resize (int num_elements);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  EVP_DefaultVectorData(const EVP_DefaultVectorData& obj);

  //-------------------------------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------------------------------
  EVP_DefaultVectorData& operator= (const EVP_DefaultVectorData& obj);

  int NumPins;
  int NumDefaultVectors;
  VM_PinDataArray** DefaultVectors;
  VM_PatDataPerDataRatio sm_AliasGroupIdContainer;
  VM_PatDataPerDataRatio sm_PSelIdContainer;
  VM_PatDataPerDataRatio sm_DirIdContainer;

};



//====================================================================================
//  EVP_ScanSupportData - This class contains a virtual memory array of default
//  vector data. There is one entry for each Background Vector. The first value is the
//  DefaultBackground vector which may or may not exist.
//
//====================================================================================

#define DEFAULT_BACKGROUND_ID "__Default__"

class EVP_ScanSupportData : public BaseSharedObject {
public:
  
  //------------------------------------------------------------------------------
  // Constructor for the class, initialize to 0 background vectors, num_pins = 0;
  //------------------------------------------------------------------------------
  EVP_ScanSupportData(PatternLV* parent);

  //------------------------------------------------------------------------------
  // Destruct the object, free any memory allocated by this object.
  //------------------------------------------------------------------------------
  ~EVP_ScanSupportData();

  // -----------------------------------------------------------------------------
  // Initialize the data arrays and values for the BackgroundVector object
  // -----------------------------------------------------------------------------
  void Initialize (int num_pins, int num_vectors, int max_pgid, int num_strings = 1);

  //------------------------------------------------------------------------------
  // Returns the NumPins data member which is used when BackgroundVector is
  // allocated for each new background vector.
  //------------------------------------------------------------------------------
  int GetNumPins () const;

  //------------------------------------------------------------------------------
  // Returns the MaxPgid data member which is used when BackgroundVector is
  // allocated for each new background vector.
  //------------------------------------------------------------------------------
  int GetMaxPgid () const;

  //------------------------------------------------------------------------------
  // Returns the number of background vectors defined.  This is the combination
  // of background strings and wfrefs.
  //------------------------------------------------------------------------------
  int GetNumBackgroundVectors() const;

  //------------------------------------------------------------------------------
  // Returns the number of background vector strings.
  //------------------------------------------------------------------------------
  int GetNumBackgroundStrings() const;

  //------------------------------------------------------------------------------
  // Returns a pointer to the data for the background vector that uses the
  // specified index.
  //------------------------------------------------------------------------------
  int16* GetBackgroundVectorData(int index);

  //------------------------------------------------------------------------------
  // Get the array of background vector ids.
  //------------------------------------------------------------------------------
  int* GetVectorIdsData();

  //------------------------------------------------------------------------------
  // Get the background vector id at the specified index.
  //------------------------------------------------------------------------------
  int* GetVectorId (int index);

  //------------------------------------------------------------------------------
  // Returns the array of BackgroundStringIndex values.
  //------------------------------------------------------------------------------
  int16* GetBackgroundStrIndexArray();

  //------------------------------------------------------------------------------
  // Returns an index to the BackgroundVecStr array given the index to the
  // BackgroundVecData.
  //------------------------------------------------------------------------------
  int GetBackgroundStrIndex(int index) const;

  //------------------------------------------------------------------------------
  // Returns an index to the BackgroundVecStr array given the background id string.
  //------------------------------------------------------------------------------
  int GetBackgroundStrIndex(const char* background_id);

  //------------------------------------------------------------------------------
  // Returns a pointer to the background string given the index.
  //------------------------------------------------------------------------------
  const char* GetBackgroundString(int background_str_index) const;

  //------------------------------------------------------------------------------
  // Returns a pointer to the background string given the background_id.
  //------------------------------------------------------------------------------
  const char* GetBackgroundString(const char* background_id) const;

  //------------------------------------------------------------------------------
  // Returns a pointer to the background string after storing the string.
  //------------------------------------------------------------------------------
  int SetBackgroundString(const char* background_string, const char* background_id);

  bool SetBackgroundId(int background_str_index, const char* new_background_id);

  //------------------------------------------------------------------------------
  // Returns a pointer to the background_id string given the background string index.
  //------------------------------------------------------------------------------
  const char* GetBackgroundId(int background_str_index) const;

  //------------------------------------------------------------------------------
  // Get the flag indicating the definition of the default background vector
  //------------------------------------------------------------------------------
  int GetDefaultDefined ();


  //------------------------------------------------------------------------------
  // Get the index for an existing or new background index
  //------------------------------------------------------------------------------
  int GetBackgroundIndex (const char* background_id, int vector_id, int& new_flag);

  //------------------------------------------------------------------------------
  // Sets the number of background vectors that are loaded into the tester
  // memory for DpmOnlyScan. This number is maintained by the SetBackgroundIndex
  // method in the WSVectorDataStorage class.
  //------------------------------------------------------------------------------
  void SetNumLoadBackground(int num_vectors = 0) { NumLoadBackground = num_vectors; }

  void IncNumLoadBackground() { NumLoadBackground++; }

  void DecNumLoadBackground() { if (NumLoadBackground > 0) NumLoadBackground--; }

  int GetNumLoadBackground() { return NumLoadBackground; }

//   //------------------------------------------------------------------------------
//   // Get the array of background vector domain gwid ids.
//   //------------------------------------------------------------------------------
//   int* GetDomainGwidIdsArray();

  //------------------------------------------------------------------------------
  // Get the domain gwid at the specified background vector index.
  //------------------------------------------------------------------------------
  int GetDomainGwidId(int index) const;

  //------------------------------------------------------------------------------
  // Set the domain gwid at the specified background vector index.
  //------------------------------------------------------------------------------
  void SetDomainGwidId(int index, int value);

//   //------------------------------------------------------------------------------
//   // Get the array of background vector domain psel ids.
//   //------------------------------------------------------------------------------
//   int* GetDomain PSelIdsArray();

  //------------------------------------------------------------------------------
  // Get the domain psel at the specified background vector index.
  //------------------------------------------------------------------------------
  int GetDomainPSelId(int index) const;

  //------------------------------------------------------------------------------
  // Set the domain psel at the specified background vector index.
  //------------------------------------------------------------------------------
  void SetDomainPSelId(int index, int value);

//   //------------------------------------------------------------------------------
//   // Get the array of background vector domain direction ids.
//   //------------------------------------------------------------------------------
//   int* GetDomainDirIdsArray();

  //------------------------------------------------------------------------------
  // Get the domain direction id at the specified background direction index.
  //------------------------------------------------------------------------------
  int GetDomainDirId(int index) const;

  //------------------------------------------------------------------------------
  // Set the domain direction id at the specified background direction index.
  //------------------------------------------------------------------------------
  void SetDomainDirId(int index, int value);

  //------------------------------------------------------------------------------
  // Returns the number of ScanSubsetRecords are defined.
  //------------------------------------------------------------------------------
  int GetNumScanSubsetRecords() const;

  //------------------------------------------------------------------------------
  // Return the ScanSubsetRecord name for the given rec_index.
  //------------------------------------------------------------------------------
  const char* GetScanSubsetRecordName(int rec_index) const;

  //------------------------------------------------------------------------------
  // Set the ScanSubsetRecord name for the given rec_index.
  //------------------------------------------------------------------------------
  bool SetScanSubsetRecordName(int rec_index, const char* name);

  //------------------------------------------------------------------------------
  // Returns true if deleting the scan subset record is valid. You cannot
  // delete a scan subset record if it is used in the pattern.
  //------------------------------------------------------------------------------
    bool ScanSubsetRemovable(int rec_index) const;

  //------------------------------------------------------------------------------
  // Delete the ScanSubsetRecord at the given rec_index.
  //------------------------------------------------------------------------------
  bool DeleteScanSubsetRecord(int rec_index);

  //------------------------------------------------------------------------------
  // Returns the number of pin records defined in ScanSubsetRecord.
  //------------------------------------------------------------------------------
  int GetNumScanSubsetPinRecords(int rec_index) const;

  //------------------------------------------------------------------------------
  // Return the index pins of the ScanSubsetRecord for the given rec_index.
  //------------------------------------------------------------------------------
  const char* GetScanSubsetPinRecordPins(int rec_index, int index) const;

  //------------------------------------------------------------------------------
  // Set the index pins of the ScanSubsetRecord for the given rec_index.
  //------------------------------------------------------------------------------
  bool SetScanSubsetPinRecordPins(int rec_index, int index, const char* pin_list);

  //------------------------------------------------------------------------------
  // Return the index scan chain length of the ScanSubsetRecord for the given rec_index.
  // Returns -1, if scan chain length is not defined or either rec_index or index is invalid.
  //------------------------------------------------------------------------------
  int GetScanSubsetPinRecordLength(int rec_index, int index) const;

  //------------------------------------------------------------------------------
  // Set the index scan chain length of the ScanSubsetRecord for the given rec_index.
  //------------------------------------------------------------------------------
  bool SetScanSubsetPinRecordLength(int rec_index, int index, int scan_chain_length);

  //------------------------------------------------------------------------------
  // Return the index fill mode of the ScanSubsetRecord for the given rec_index.
  // Returns -1, if fill mode is not defined or either rec_index or index is invalid.
  //------------------------------------------------------------------------------
  SignalHeaderScanFillMode GetScanSubsetPinRecordFillMode(int rec_index, int index) const;

  //------------------------------------------------------------------------------
  // Set the index fill mode of the ScanSubsetRecord for the given rec_index.
  //------------------------------------------------------------------------------
  bool SetScanSubsetPinRecordFillMode(int rec_index, int index, SignalHeaderScanFillMode fill_mode);

  //------------------------------------------------------------------------------
  // Return the index fill alias of the ScanSubsetRecord for the given rec_index.
  // Returns NULL, if fill alias is not defined or either rec_index or index is invalid.
  //------------------------------------------------------------------------------
  const char* GetScanSubsetPinRecordFillAlias(int rec_index, int index) const;

  //------------------------------------------------------------------------------
  // Set the index fill alias of the ScanSubsetRecord for the given rec_index.
  //------------------------------------------------------------------------------
  bool SetScanSubsetPinRecordFillAlias(int rec_index, int index, const char* fill_alias);

  //------------------------------------------------------------------------------
  // Returns the HeaderId of the SignalHeader associated with the ScanSubsetPinRecord at the given rec_index.
  // Returns and invalid HeaderId, if there has been no SignalHeader assigned rec_index..
  //------------------------------------------------------------------------------
  EV_HeaderId GetScanSubsetPinRecordSignalHeaderId(int rec_index) const;

  //------------------------------------------------------------------------------
  // Sets the HeaderId of the SignalHeader associated with the ScanSubsetPinRecord at the given rec_index.
  // Returns false if the set fails.
  //------------------------------------------------------------------------------
  bool SetScanSubsetPinRecordSignalHeaderId(int rec_index, EV_HeaderId headerId);

  //-----------------------------------------------------------------------------
  //  Get the number of ScanSubsetPinRecordSignalHeaders
  //-----------------------------------------------------------------------------
  int GetNumScanSubsetSignalHeaders() const;


#if defined(STAND_ALONE)
    EV_Pgid     GetScanSubsetPinPgid(int rec_index, int index) const;
    bool        SetScanSubsetPinPgid(int rec_index, int index, EV_Pgid pins);
    int         GetScanSubsetPinLineNumber(int index) const;
    bool        SetScanSubsetPinLineNumber(int index, int lineNumber);
#endif


  //-----------------------------------------------------------------------------
  //-----------------------------------------------------------------------------
  bool ResyncScanSignalHeaders(int domain_index);

#if !defined(STAND_ALONE)

  //------------------------------------------------------------------------------
  // Delete the index pins of the ScanSubsetRecord for the given rec_index.
  //------------------------------------------------------------------------------
  bool DeleteScanSubsetPinsRecord(int rec_index, int index);

#endif // !defined(STAND_ALONE)

  UNAM_DIR GetPatDir(int pgid, char aliasChar, bool is_scan) const;
  void GetNumAliasesPerPin(std::vector<int> &aliases); //check all pins for alias limit
  //------------------------------------------------------------------------------
  // Object dumper
  //------------------------------------------------------------------------------
  void DebugDump(FILE *file = stderr, int indent = 0) const;


  WSVectorDataStorage*   GetScanWSPtr()       { return ScanWorkSpacePtr.dref(); }
  void                   SetScanWSPtr( WSVectorDataStorage* scan_ws_ptr) { ScanWorkSpacePtr = scan_ws_ptr; }
  WSVectorDataStorage*   GetCachedScanWSPtr() { return cache_scan_ws_ptr; }
  void SetCachedScanWSPtr(WSVectorDataStorage* scan_ws_ptr) { cache_scan_ws_ptr = scan_ws_ptr; }
  EVf_FlexToc* GetScanWSToc() { return cache_scan_ws_toc; }
  void SetScanWSToc(EVf_FlexToc* scan_ws_toc) { cache_scan_ws_toc = scan_ws_toc; }
  Word2dArray& GetScanidToCellidLookup() { return ScanIdToCellId; }


private:
  PatternLV* GetParent() const { return ParentPtr.dref(); }

  EVP_ScanSupportData(const EVP_ScanSupportData& obj);  // Not implemented
  EVP_ScanSupportData& operator= (const EVP_ScanSupportData& obj);  // Not implemented

  // Data members used for managing the Scan Background vectors (including Default Scan Background vector, which is reserved index 0)
    // Pointer back to parent pattern variation
  PatternLVPtr   ParentPtr;
  int NumPins;                                // Number of pins
  int MaxPgid;                                // Largest pin pgid value of PatternLV default signal header
  int NumBackgroundVectors;                   // Number of unique background vectors compiled compiled for unique combination of (BackgroundStr, VectorId)
  int DefaultDefined;                         // Flag indicating whether Default Background is defined or not. (0 = Not Defined, Non-0 = Defined)
  int NumLoadBackground;                      // Number of background vectors that need to be loaded to the tester
  Word2dArray      BackgroundVecData;         // Contained complied backgound vectors. Indexed by [0 to NumBackgroundVectors].
  IntArray         VectorIds;                 // 
  WordArray        BackgroundStrIndex;        // Contains index of corresponding BackgroundString stored in BackgroundVecStr. Indexed by [0 to NumBackgroundVectors].
  int NumBackgroundStrings;                   // Number of unique background names
  Byte2dArray      BackgroundVecStr;          // User defined background vector strings
  ShmptrNamePool   BackgroundIds;             // User defined background names
  IntArray         DomainGwidIds;             // Contains compiled DomainGwidId. Indexed by [0 to NumBackgroundVectors].
  IntArray         DomainPSelIds;             // Contains compiled DomainPSelId. Indexed by [0 to NumBackgroundVectors].
  IntArray         DomainDirIds;              // Contains compiled DomainDirId.  Indexed by [0 to NumBackgroundVectors].

  // Data members used for managing the Scan SubsetPins
  ShmStringArray      ScanSubsetNames;        // [rec_index], contains Scan Subset Name
  EV_ShmString2DArray ScanSubsetPinNames;     // [rec_index][index], contains PinList
  Int2dArray          ScanSubsetPinLengths;   // [rec_index][index], contains ScanChainLength
  Int2dArray          ScanSubsetPinFillMode;  // [rec_index][index], contains ScanFillMode
  EV_ShmString2DArray ScanSubsetPinFillAlias; // [rec_index][index], contains ScanFillAlias
  Int2dArray          ScanSubsetPinPgids;     // [rec_index][index], contains Pgids for each scan record.

  IntArray            ScanSubsetPinLineNumbers;
  IntArray            ScanSubsetDirties;
  IntArray            ScanSubsetPinSignalHeaderIds; // [rec_index], contains Scan Subset Pin SignalHeader Ids.
    
  WSVectorDataStoragePtr ScanWorkSpacePtr;    // pointer to scan work space object
  WSVectorDataStorage*  cache_scan_ws_ptr;    // virtual pointer to scan pattern work space, only use if valid
  EVf_FlexToc*          cache_scan_ws_toc;    // virtual pointer to scan pattern work space toc, only use if valid
  Word2dArray            ScanIdToCellId;        // per pin lookup (only scan pgids are valid) between scanid and Cellids.

};



// PatternMode, defines how the pattern will be compiled
enum EVP_PatternModes {
  EVP_NormalPatMode,
  EVP_MuxMode,
  EVP_MultiState,
  EVP_Mux_MultiState
};


//====================================================================================
//====================================================================================
class EVP_ScanData: public BaseSharedObject {

public:
  EVP_ScanData();
  ~EVP_ScanData();

  EV_HeaderIdArray&     GetScanHeaderIds() { return ScanHeaderIds; }
  int&                  GetNumScanPins() { return NumScanPins; }
  IntArray&             GetNumScanVectors() { return NumScanVectors; }
    


private:



  EV_HeaderIdArray     ScanHeaderIds;         // SignalHeader header IDs used for scan vectors in this pattern.
  int                  NumScanPins;           // Contains the number of scan pins that are used in this pattern.
                                              // This value is set right before pattern load occurs (it is only
                                              // valid for use in pattern load)
  
  IntArray             NumScanVectors;        // Number of scan vectors contained in the pattern for each scan header id  // Scan Only

};


//====================================================================================
//====================================================================================
class EVP_IncrementalEditSupport : public BaseSharedObject {
public:
  EVP_IncrementalEditSupport();
  ~EVP_IncrementalEditSupport();

  int&             GetLVFileTransactionCount() { return LVFileTransactionCount; }
  IntArray&        GetPinDirtyBits() { return PinDirtyBits; }
  IntArray&        GetPeriodLTSADirtyBits() { return PeriodLTSADirtyBits; }
  int&             GetWSDataSize() { return WSDataSize; }
  unsigned32&      GetWSTransactionCount() { return WSTransactionCount; }

private:
  int             LVFileTransactionCount;  // Constains LV File Transaction Count used to validate
                                           // against count stored in PatternGroup.

  IntArray        PinDirtyBits;            // Contains dirty bit per pin, used for the PatternLoader.
  IntArray        PeriodLTSADirtyBits;     // Contains dirty bit for wftnameid used by this pattern
  
  int             WSDataSize;              // Contains the size of the ReadOnly work space data
  unsigned32      WSTransactionCount;      // Constains Count used to determine which ReadOnly pattern is least recently used
  
};



//====================================================================================
//====================================================================================
class EVP_TriggerRefData : public BaseSharedObject {
public:
  EVP_TriggerRefData();
  ~EVP_TriggerRefData();

    // trigger ref data
  IntArray&                 GetTriggerRefIds() { return TriggerRefIds; }
  Int2dArray&               GetSyncRefUsages() { return SyncRefUsages; }
#if !defined(STAND_ALONE)
  ev_TriggerReferenceSet&   GetTriggerRefSet() { return TriggerRefSet; }
#endif
private:
  
    // trigger ref data
  IntArray                 TriggerRefIds;        // list of trigger refids used by this patternlv.
  Int2dArray               SyncRefUsages;        // the map of syncref usages used by this patternlv.
#if !defined(STAND_ALONE)

  ev_TriggerReferenceSet   TriggerRefSet;
#endif

};


//====================================================================================
//====================================================================================

class EVP_DspSupportData : public BaseSharedObject {
public:
  EVP_DspSupportData();
  ~EVP_DspSupportData();

  IntArray&   GetPinReferenceIds() { return PinReferenceIds; }
  IntArray&   GetPinReferenceIdTypes() { return PinReferenceIdTypes; }
  IntArray&   GetPinReferencePins() { return PinReferencePins; }
  ShmStringArray& GetPinReferencePinsString() { return PinReferencePinsString; }
  IntArray&   GetPinReferenceConflicts() { return PinReferenceConflicts; }
  bool        GetDspConflictFlag() { return DspConflictFlag; }
  void        SetDspConflictFlag(bool value) { DspConflictFlag = value; }
  void        DebugDump(FILE *file = stderr, int indent = 0) const;

#if !defined(STAND_ALONE)
  EV_Pgid     GetDspSendPins() { return DspSendPins; }
  void        SetDspSendPins(EV_Pgid dspSendPins);
#endif

private:
   
  IntArray                 PinReferenceIds;     // used for both individual pattern and global info
  IntArray                 PinReferenceIdTypes; // used for both individual pattern and global info
  IntArray                 PinReferencePins;       // used for both individual pattern and global info
  ShmStringArray           PinReferencePinsString; // used for both individual pattern and global info
  IntArray                 PinReferenceConflicts;  // used for individual pattern info to flag global reference conflicts
  bool                     DspConflictFlag;      // flags a reference conflict for single pattern so PatternTool can use

#if !defined(STAND_ALONE)
  EV_Pgid                     DspSendPins;
  
#endif
};

//====================================================================================
//====================================================================================
class EVP_PatternLoadData : public BaseSharedObject {
public:
  EVP_PatternLoadData();
  ~EVP_PatternLoadData();

  int32&          GetLocation() { return Location; }
  int32&          GetLoaderStatus() { return LoaderStatus; }
  int32&          Getcheck_skip_loading() { return check_skip_loading; }
  int32&          Getforce_pattern_reload() { return force_pattern_reload; }
  int32&          GetPhysicalAddr() { return PhysicalAddr; }


private:

  // The following data members are used in support of the pattern exec and pattern
  // loader modules as requested by M. Deome.

  int32         Location;              // PID for the Pattern object.
  int32         LoaderStatus;
  int32         check_skip_loading;    // Contains bits for respective Pattern loader skip flags.
  int32         force_pattern_reload;  // Contains bits for respective ForcePatternReload flags.
  int32         PhysicalAddr;          // Physical memory address in tester hw

};


//====================================================================================
// Class   : EVP_PinAliasMapSupportData
// Purpose : To support PinAliasMap definitions.
//====================================================================================
class EVP_PinAliasMapSupportData : public BaseSharedObject {
public:
    EVP_PinAliasMapSupportData(PatternLV* parent_ptr);
    ~EVP_PinAliasMapSupportData();

    bool        SetDefaultAliasMapName(const char* alias_map_name);
    const char* GetDefaultAliasMapName() const;
    
    int         GetNumPinAliasMapRecords() const;
    const char* GetPinAliasMapName(int index) const;
    bool        SetPinAliasMapName(int index, const char* pin_alias_map_name);
    const char* GetPinAliasMapPins(int index) const;
    bool        SetPinAliasMapPins(int index, const char* pin_list);
#if defined(STAND_ALONE)
    bool        SetPinAliasMapPgids(int index, EV_Pgid pgid);
#else
    bool        InsertPinAliasMapRec(int index);
    bool        DeletePinAliasMapRec(int index);
#endif
    void        DebugDump(FILE *file = stderr, int indent = 0) const;
 
    bool            ResyncPerPinAliasMaps();
    PerPinAliasMap& GetPerPinAliasMap() { return PerPinAliasMapObj; }

private:
    // Private data members
    // Pointer back to parent pattern variation
    PatternLVPtr   ParentPtr;
    ShmStringArray PinAliasMapNames;
    ShmStringArray PinAliasMapPins;
#if defined(STAND_ALONE)
    IntArray PinAliasMapPgids;
#endif
    sm_chrptr      DefaultAliasMap;

    PerPinAliasMap PerPinAliasMapObj;

    EVP_PinAliasMapSupportData(const EVP_PinAliasMapSupportData& ot);            // Not implemented
    EVP_PinAliasMapSupportData& operator=(const EVP_PinAliasMapSupportData& ot); // Not implemented
    PatternLV* GetParent() const;

};

//====================================================================================
// Class   : EVP_PinSupportData
// Purpose : To support PinList, Subset Pins, PinUsage, Bus and Data Ratio related definitions.
//====================================================================================
class EVP_PinSupportData : public BaseSharedObject {
public:
    EVP_PinSupportData(PatternLV* parent_ptr);
    ~EVP_PinSupportData();

    // Methods to support object name
    const char* GetFileName() const;
    void        SetFileName(const char* name);

    // Methods to support PinList data
    const char* GetDefaultPinList() const;
    void        SetDefaultPinList(const char* pin_list);
#if defined(STAND_ALONE)
    EV_Pgid     GetDefaultPinListPgid() const;
    void        SetDefaultPinListPgid(EV_Pgid pins);
    int         GetDefaultPinListLineNumber() const;
    void        SetDefaultPinListLineNumber(int lineNumber);
#endif //defined(STAND_ALONE)
    bool        GetDefaultPinListDirty() const;
    void        SetDefaultPinListDirty(bool isDirty);
    EV_HeaderId GetDefaultPinListSignalHeaderId() const;
    void        SetDefaultPinListSignalHeaderId(EV_HeaderId headerId);

    // Methods to support PinUsage data
    int         GetNumPinUsages() const;
    int         GetPinUsageDigitalTypeId(int index) const;
    const char* GetPinUsageDigitalType(int index) const;
    bool        SetPinUsageDigitalType(int index, const char* digital_type);
    const char* GetPinUsagePins(int index) const;
    bool        SetPinUsagePins(int index, const char* pin_list);
#if defined(STAND_ALONE)
    bool        SetPinUsagePgid(int index, EV_Pgid pins);
    int         GetPinUsageLineNumber(int index) const;
    void        SetPinUsageLineNumber(int index, int lineNumber);
#else
    bool        DeletePinUsage(int index);
#endif // defined(STAND_ALONE)

    // Methods to support SubsetPins data
    int         GetNumSubsetPins() const;
    const char* GetSubsetPinName(int index) const;
    bool        SetSubsetPinName(int index, const char* name);
    const char* GetSubsetPinPins(int index) const;
    bool        SetSubsetPinPins(int index, const char* pin_list);
#if defined(STAND_ALONE)
    EV_Pgid     GetSubsetPinPgid(int index) const;
    bool        SetSubsetPinPgid(int index, EV_Pgid pins);
    int         GetSubsetPinLineNumber(int index) const;
    bool        SetSubsetPinLineNumber(int index, int lineNumber);
#else
    bool        InsertSubsetPin(int index);
    bool        DeleteSubsetPin(int index);
#endif // defined(STAND_ALONE)
    EV_HeaderId GetSubsetPinSignalHeaderId(int index) const;
    bool        SetSubsetPinSignalHeaderId(int index, EV_HeaderId headerId);
    int         GetNumSubsetPinSignalHeaders() const;
    bool        GetSubsetPinDirty(int index) const;
    bool        SetSubsetPinDirty(int index, bool isDirty);

    // Methods to support Bus data
    int         GetNumBuses() const;
    const char* GetBusName(int index) const;
    bool        SetBusName(int index, const char* bus_name);
    bool        SetBusNameIncremental(int index, const char* bus_name);
    const char* GetBusPins(int index) const;
    bool        SetBusPins(int index, const char* bus_pin_list);
    bool        SetBusPinsIncremental(int index, const char* bus_pin_list);
    int         GetBusRadix(int index) const;
    bool        SetBusRadix(int index, int radix);
    bool        SetBusRadixIncremental(int index, int radix);
#if defined(STAND_ALONE)
    EV_Pgid     GetBusPgid(int index) const;
    bool        SetBusPgid(int index, EV_Pgid pins);
    int         GetBusLineNumber(int index) const;
#else
    bool        InsertBus(int index);
    bool        DeleteBus(int index);
#endif // defined(STAND_ALONE)
    bool        GetBusDirty(int index) const;
    bool        SetBusDirty(int index, bool isDirty);

    // Methods to support Ratio data
    int         GetNumDataRatios() const;
    int         GetDataRatioValue(int index) const;
    bool        SetDataRatioValue(int index, int data_ratio);
    const char* GetDataRatioPins(int index) const;

    bool        SetDataRatioPins(int index, const char* pin_list);
#if defined(STAND_ALONE)
    bool        SetDataRatioPgid(int index, EV_Pgid pins);
#else
    bool        InsertDataRatio(int index);
    bool        DeleteDataRatio(int index);
#endif // defined(STAND_ALONE)

    bool        ResyncPerPinData();
    bool        ResyncPinListData(int domain_index);
#if defined(STAND_ALONE)
    bool        ValidateBus(int bus_idx) const;
#endif // defined(STAND_ALONE)
    bool        ValidatePinListAndBuses() const;

    int*        GetPerPinDataRatios(int& max_pgid) const;
    int         GetPinDataRatio(int pgid) const;

    int*        GetPerPinDigitalTypeUsage(int& max_pgid) const;
    // Miscellaneous method
    void        DebugDump(FILE *file = stderr, int indent = 0) const;

    Byte2dArray* GetHeaderSeparators() { return &HeaderSeparators; }
    void UpdateSeparators(EVO_SignalHeader* header);


private:
    EV_HeaderId ResyncDefaultSignalHeader(bool isDirty, int domain_index);
    EV_HeaderId ResyncSubsetPinSignalHeader(int index, bool isDirty, int domain_index);

private:
    // Private data members
    // Pointer back to parent pattern variation
    PatternLVPtr   ParentPtr;

    // Name of the object
    sm_chrptr      FileName;

    // Data members for storing PinList data
    sm_chrptr      PinList;    // contains the PinList string pattern definition.
    int            PinListSignalHeaderId;
    int            PinListDirty;

    // Data members for storing PinUsage data
    ShmStringArray PinUsagePins;
    ShmStringArray PinUsageDigitalTypes;

    // Data members for storing SubsetPin data
    ShmStringArray SubsetPinNames;
    ShmStringArray SubsetPinPins;
    IntArray       SubsetPinSignalHeaderIds;
    IntArray       SubsetPinDirties;


    // Data members for storing Bus data
    ShmStringArray BusNames;
    ShmStringArray BusPins;
    IntArray       BusRadixes;
    IntArray       BusDirties;
    // Data members for storing Ratio data
    IntArray       DataRatios;
    ShmStringArray DataRatioPins;

    IntArray       PerPinDataRatios;
    IntArray       PerPinDigitalTypeUsages;
    Byte2dArray     HeaderSeparators;    // Separators bool per Local SignalHeader HeaderSeperators[lshid][rec_index] = bool
    


#if defined(STAND_ALONE)
    int            PinListPgid;
    int            PinListLineNumber;
    IntArray       PinUsagePgids;
    IntArray       SubsetPinPgids;
    IntArray       SubsetPinLineNumbers;
    IntArray       BusPgids;
    IntArray       BusLineNumbers;
    IntArray       DataRatioPgids;

#endif // defined(STAND_ALON)E

    // Private methods
    EVP_PinSupportData(const EVP_PinSupportData& ot);            // Not implemented
    EVP_PinSupportData& operator=(const EVP_PinSupportData& ot); // Not implemented

    PatternLV* GetParent() const;
};



//====================================================================================
// Class   : EVP_DataRatioData
// Purpose : class to store the Resolved DataRatio information. This includes
//           the number of data ratios, the data ratio values and the pins which
//           use the data ratio.  This infomration is obtained using the per pin data ratio.
//====================================================================================
class EVP_DataRatioResolvedData {
public:

    EVP_DataRatioResolvedData();
    EVP_DataRatioResolvedData(int num_pins, int* data_ratio);
    bool ReSync(int num_pins, int* data_ratio, bool pinAttr = false);		// will return true when information changes

    ~EVP_DataRatioResolvedData();
    int GetNumDataRatios() const;
    int GetDataRatio(int index) const;
    std::vector<int> GetPins(int index) const;
    std::vector<unsigned int> GetUniqueDataRatios() const;
#if !defined(STAND_ALONE)
    UTL::PinML GetPinML(int data_ratio) const;
#endif // !defined(STAND_ALONE)

private:
    std::vector<int> per_pin_data_ratios;
    std::vector<unsigned int> unique_data_ratios;
    std::map<int, std::vector<int> > data_ratio_to_pins;
#if !defined(STAND_ALONE)
    std::map<int, UTL::PinML>  data_ratio_to_pinml;
    std::map<int, utl_HWAttr>  data_ratio_to_hwattr;
#endif // !defined(STAND_ALONE)
    int min_data_ratio;
    int max_data_ratio;
};


//====================================================================================
//====================================================================================

class UTLPatternMicroInstrData; // Forward reference (declared in UTLPatternSupport.h)

class EVP_MicroInstTable {
  public:

    EVP_MicroInstTable();
    ~EVP_MicroInstTable();
    int GetNumMicroInstrs() const;
    const UTLPatternMicroInstrData* GetMicroInstData(int microid) const;
    int AddMicroInst(const UTLPatternMicroInstrData& micro_instr, int microid);
    void DebugDump() const;

  private:
     std::map<UTLPatternMicroInstrData, int> MicoInstrsLookup;
     std::vector<UTLPatternMicroInstrData*> MicroIdData;
};


class EVP_MicroInstDataManager{
   public:
        ~EVP_MicroInstDataManager();

        // returns singleton instance
        static EVP_MicroInstDataManager * Instance(); 

        // get PatternExec instance for pId, or create one if necessary
        EVP_MicroInstTable* GetMicroInstTable(int patlvid);
        void RemoveMicroInstTable(int patlvid);

   private:
        EVP_MicroInstDataManager();

        static EVP_MicroInstDataManager * m_instance;
        std::map<int, EVP_MicroInstTable*>  MicroInstTables;
};

// ---------------------------------------------------------------------------

class EVP_PerSliceIdSupport : public BaseSharedObject {
private:
    Int2dArray m_PerSliceIdSet;   // Unique list of Ids per DataRatio.
    IntArray   m_IdUsageCount;    // Same index as m_LIdToGIdLookup
    IntArray   m_LIdToGIdLookup;  // Same index as m_IdUsageCount

    EVP_PerSliceIdSupport(const EVP_PerSliceIdSupport& other);  // Not implemented
    EVP_PerSliceIdSupport& operator=(const EVP_PerSliceIdSupport& other);  // Not implemented

public:
    EVP_PerSliceIdSupport();
    virtual ~EVP_PerSliceIdSupport();

    void SetDataSliceIdSet(int data_ratio, const std::vector<int>& slice_ids);
    const IntArray& GetDataSliceIdSet(int data_ratio) const;

    void SetIdUsageCount(const std::vector<int>& id_usage);
    const IntArray& GetIdUsageCount() const;

    void SetLocalToGlobalIdLookup(const std::vector<int>& l2g_id_lookup);
    const IntArray& GetLocalToGlobalIdLookup() const;

    std::vector<unsigned int> GetDataRatiosUsage() const;
    bool HasDataRatioUsage(int data_ratio) const;
    int GetLocalId(int global_id) const;
    int GetGlobalId(int local_id) const;
    int GetGlobalIdUsage(int global_id) const;

    // ---------------------------------------------------------------------------
    // Adds the global_id for the given data_ratio and returns local_id.
    // Returns -1, if unable to add the global_id (e.g., data_ratio not valid).
    // ---------------------------------------------------------------------------
    int AddDataRatioId(int data_ratio, int global_id, int usage);

    // ---------------------------------------------------------------------------
    // Remvoes the global_id for the given data_ratio and returns local_id.
    // Returns -1, if unable to remove the global_id (e.g., data_ratio not valid).
    // ---------------------------------------------------------------------------
    int RemoveDataRatioId(int data_ratio, int global_id, int usage);

    // ---------------------------------------------------------------------------
    // Changes the old_local_id with new_global_id for the given data_ratio.
    // Returns -1, if unable to remove the old_local_id, or fails to add new_global_id (e.g., data_ratio not valid).
    // Returns new_local_id, on success.
    // ---------------------------------------------------------------------------
    int ChangeDataRatioId(int data_ratio, int old_local_id, int new_global_id);
    void DebugDump(FILE* fp = stdout, int indent = 0) const;
};

// ---------------------------------------------------------------------------
