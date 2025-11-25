//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: EVP_IdLookup.hxx
// Created: Aug 08, 1997
// Description:  
//
//   This file contains classes used to create a unique id for an array of
//   bytes. The EVP_BaseID class (and its inherited objects) are objects that contain
//   an integer representing the data, and methods to get to the data which is stored 
//   in the EVP_IDData class.
//
//   The EVP_IDLookupTable object generates the ID by using a hash loopup to see if
//   the data already exists in the table. This class has two interfaces for generating
//   unique ids. The first interface accepts two integers as the input. This is used
//   To provide a very fast lookup for the special case of the data being only two
//   integers. The second interface accepts an array on bytes, and a length (number
//   of items in the array. This method creates a hash code based on the data and uses
//   a hash table to lookup the data.  These classes are used by the Delta NT pattern
//   software in the PatternGroup and DNT_PatternLV objects.
//
//   8/8/97  GLT - created the classes.

#ifndef EVP_IDLOOKUP_HXX
#define EVP_IDLOOKUP_HXX


#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#else
// The object is to be build for use in shared memory

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

class EV_WFTNameId;
class EV_HeaderId;

#endif // defined(STAND_ALONE)


#ifndef EV_FLEXFILE_HXX
#include <EV_FlexFile.h>
#endif

#if ! (defined (EV_ATTR_HXX))
#include <EV_Attr.hxx>
#endif

#ifndef MTP_ENDIAN
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>
#endif

#include <array_typedefs.hxx>

// Forward declaration (defined in UTLCommonDigitalSupport.h)
class UTLDigitalSlice;

#define EVP_ID_TableXSize 16
#define EVP_ID_TableYSize 16
#define EVP_ID_TableSize (EVP_ID_TableXSize * EVP_ID_TableYSize)
#define EVP_ID_Invalid -1

// Uncoment the #defines to enable inlining of potential inline methods.
// #define EVP_DO_EVP_BaseID_INLINES
// #define EVP_DO_EVP_GCellID_INLINES
// #define EVP_DO_EVP_AliasGroupID_INLINES
#define EVP_DO_EVP_IDLookupData_INLINES 
#define EVP_DO_EVP_IDLookupTable_INLINES
// #define EVP_DO_EVP_IdGWID_INLINES

enum EVP_ID_Type {
  EVP_ID_FirstID = 0,
  EVP_ID_VectorID,
  EVP_ID_PatRefReqID,
  EVP_ID_GCellID,
  EVP_ID_Spare1ID,
  EVP_ID_IdGroupIDWFTRef,
#if defined (STAND_ALONE)
  EVP_ID_X2VectorID,
#endif //defined (STAND_ALONE)
  EVP_ID_GlbalTriggerRef,
  EVP_ID_Spare2ID,
  EVP_ID_GWID,
  EVP_ID_AliasGroupID,
  EVP_ID_PSelID,
  EVP_ID_PDIR,
  EVP_ID_DOMAIN_GWID,
  EVP_ID_DOMAIN_PSELID,
  EVP_ID_DOMAIN_DIRID,
  EVP_ID_DOMAIN_ID,
  EVP_ID_LastIDType
};

enum EVP_MSComponentType {
  EVP_MS_CellID,
  EVP_MS_WFTRefID
};

class EVP_IDLookupTable;  // forward declaration of class
class EVP_IDLookupTest;   // forward declaration of testing class
class EVP_IdGWID;         // forward declaration of class
class EV_Cpgid;
class EVP_DomainGWID;
class EVP_DomainPSelId;
class EVP_DomainDirId;
class EVP_PerSliceIdSupport;  // forward declaration of class

#define EVP_ID_ValueMask 0x00FFFFFF

//==============================================================================
//  This is the base class for a unique integer id which represents an array of byte
//  Data (or two integers). A number of methods are provided to access data that 
//  is represented by this id.  The object can be used in two modes: in data array 
//  mode, the  Id represents an array of bytes; in two integer mode, the object 
//  represents two integers. The modes can not be mixed within the same 
//  EVP_IDLookupTable, that is a EVP_LookupTable can contain arrays of bytes or
//  two integers, not both. (The base class is the only class that contains data
//  the derived classes just provide a different interfaces to the data in the
//  base class, thus there are no virtual functions in this class).
//==============================================================================
class EVP_BaseID {
public:

  // ---------------------------------------------------------------------------
  // Default EVP_BaseID constructor (create invalid EVP_ID)
  // ---------------------------------------------------------------------------
  EVP_BaseID();

  // ---------------------------------------------------------------------------
  // Default EVP_BaseID constructor (create a id based on the 32 bit id)
  // ---------------------------------------------------------------------------
  EVP_BaseID(int new_id);

  // ---------------------------------------------------------------------------
  // Default EVP_BaseID constructor (create a id based on the index, and type)
  // ---------------------------------------------------------------------------
  EVP_BaseID(int id_index, EVP_ID_Type id_type);

  // ---------------------------------------------------------------------------
  // Destructs the EVP_BaseID object (just removes the memory used by the ID, does
  // not affect the contents of the EVP_IDLookupData, or the EVP_IDLookupTable.
  // ---------------------------------------------------------------------------
  ~EVP_BaseID();

  // ---------------------------------------------------------------------------
  // Copy constructor, create a EVP_ID from another one.
  // ---------------------------------------------------------------------------
  EVP_BaseID(const EVP_BaseID& obj);

  // ---------------------------------------------------------------------------
  // copy the EVP_ID to this one.
  // ---------------------------------------------------------------------------
  EVP_BaseID& operator=(const EVP_BaseID& obj);

  // ---------------------------------------------------------------------------
  // Return the Type of this BaseID
  // ---------------------------------------------------------------------------
  EVP_ID_Type GetType() const;

  // ---------------------------------------------------------------------------
  // Return TRUE if this BaseID is valid, FALSE if not valid.
  // ---------------------------------------------------------------------------
  boolean Valid() const;

  // ---------------------------------------------------------------------------
  // Check to see if the specified EVP_ID is equal to this one.
  // ---------------------------------------------------------------------------
  int operator==(const EVP_BaseID &other)	const;

  // ---------------------------------------------------------------------------
  // Check to see if the specified EVP_ID is not equal to this one
  // ---------------------------------------------------------------------------
  int operator!=(const EVP_BaseID &other)	const;

  // ---------------------------------------------------------------------------
  // Returns the index portion of the ID, this is the 18 bit integer part of
  // the EVP_BaseID.
  // ---------------------------------------------------------------------------
  int GetIdIndex() const;
  
  // ---------------------------------------------------------------------------
  // Returns the 32 bit ID.
  // ---------------------------------------------------------------------------
  int GetID() const;

  //----------------------------------------------------------------------------
  // Cast the type into a 32 bit int (type is in upper 4 bits)
  //----------------------------------------------------------------------------
  operator int() const;

  struct _parts_ {
      BITFIELD2 (
        unsigned32 id_type     : 8,
        unsigned32 id_index    : 24
      )
    };

protected:

  friend class EVP_IDLookupTable;
  friend class EVP_IDLookupTest;



  union {
    int ID;   // integer representation of the id (includes type and index)
    
    _parts_ parts;

  };
};


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Inline definitions for EVP_BaseID
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#ifdef EVP_DO_EVP_BaseID_INLINES
inline EVP_BaseID::EVP_BaseID(): ID(EVP_ID_Invalid) {}
inline EVP_BaseID::EVP_BaseID(int new_id): ID(new_id) {}
inline EVP_BaseID::EVP_BaseID(int id_index, EVP_ID_Type id_type)
{
   ID = 0;
   parts.id_type = id_type;
   parts.id_index = id_index;
}
inline EVP_BaseID::EVP_BaseID(const EVP_BaseID& obj): ID(obj.ID) {}
inline EVP_BaseID& EVP_BaseID::operator=(const EVP_BaseID& obj) {  ID = obj.ID;  return *this; }
inline EVP_ID_Type EVP_BaseID::GetType() const {  return (EVP_ID_Type)  parts.id_type; }
inline boolean EVP_BaseID::Valid() const {  return boolean(ID != EVP_ID_Invalid);}
inline int EVP_BaseID::operator==(const EVP_BaseID &other) const {  return boolean(ID == other.ID);}
inline int EVP_BaseID::operator!=(const EVP_BaseID &other)	const {  return  boolean (ID != other.ID); }
inline int EVP_BaseID::GetIdIndex() const { return parts.id_index; }
inline int EVP_BaseID::GetID() const { return ID; }
inline EVP_BaseID::operator int() const {  return GetID(); }
inline void EVP_BaseID::SetType(EVP_ID_Type id_type) {parts.id_type = id_type;}
#endif


#define EVP_GCELL_TYPE_SIZE 4
#define EVP_GCELL_SCAN  0x80000000
#define EVP_GCELL_TYPE_MASK 0xFF000000
#define EVP_GCELL_CELL_MASK 0x00FFFFFF

//==============================================================================
// The EVP_IdContentType enumeration lists the different id types. EVP_IdInvalid
// is used only by methods which return the id type, it is used to show an error
// has occured in the method.  Note: do not change the order of this enumeration, 
// the scan element must be element 2. The EVP_GCellType contains the content type
// and KeepAlive flags. This information is stored in the type in bits 31..28. 
// When the old gcells were written to the file, bit 31 was used as a scan flag for
// the cell. To maintain binary comatibility bit 31 must still be used for the
// scan flag, thus EVP_ScanId must be 2 (0x10).
//==============================================================================

enum EVP_IdContentType {
  EVP_NormalId = 0,
  EVP_ScanId = 2,   // most significant bit of the word
  EVP_IdInvalid
};







//==============================================================================
// definition of EVP_CellIdType class
//==============================================================================

class EVP_GCellType {
public:

  //----------------------------------------------------------------------------
  // Default constructor, creates normal type 
  //----------------------------------------------------------------------------
  EVP_GCellType ();

  //----------------------------------------------------------------------------
  // Construct GCellType based on the int value of the type (upper 4 bits)
  //----------------------------------------------------------------------------
  EVP_GCellType (int id_type);


  //----------------------------------------------------------------------------
  // Construct GCellType based on content type, and KeepAlive flags
  //----------------------------------------------------------------------------
  EVP_GCellType (EVP_IdContentType content_type, 
		 boolean KeepAliveCell, 
		 boolean FirstVector);

  //----------------------------------------------------------------------------
  // Destructor
  //----------------------------------------------------------------------------
  ~EVP_GCellType ();

  //----------------------------------------------------------------------------
  // Cast the type into a 32 bit int (type is in upper 4 bits)
  //----------------------------------------------------------------------------
  operator int() const;

  //----------------------------------------------------------------------------
  // Cast the type into a unsigned32 bit int (type is in lower 4 bits)
  //----------------------------------------------------------------------------
  operator unsigned32() const;

  //----------------------------------------------------------------------------
  // Return True if KeepAlive GCell
  //----------------------------------------------------------------------------
  boolean IsKeepAlive();

  //----------------------------------------------------------------------------
  // Return True if FirstVector GCell
  //----------------------------------------------------------------------------
  boolean IsFirstVector();

  //----------------------------------------------------------------------------
  // Returns the Type content enum (Normal, Group)
  //----------------------------------------------------------------------------
  EVP_IdContentType GetTypeContent();

  //----------------------------------------------------------------------------
  // Sets the Type content enum (Normal, Group)
  //----------------------------------------------------------------------------
  void SetTypeContent(EVP_IdContentType id_type);

  //----------------------------------------------------------------------------
  // Sets the 32bit int which represents the type (all bits 0, except for
  // bits 28..31(contains content type and KeepAlive flags)
  //----------------------------------------------------------------------------
  void SetType(unsigned32 gcell_type);

  //----------------------------------------------------------------------------
  // Return the 32 bit int which represents the type (all bits 0, except
  // bits 28..31 (contains content type and KeepAlive flags).
  //----------------------------------------------------------------------------
  unsigned32 GetType();

  struct _parts_{
      BITFIELD4(
        unsigned32 content_type : 2,
        unsigned32 keep_alive   : 1,
        unsigned32 first_vector : 1,
        unsigned32 not_used     : 28
      )
    };

private:

  union {
    unsigned32 ID;   // integer representation of the id (includes type and index)
    
    _parts_ parts;
  };
};

inline EVP_GCellType::EVP_GCellType () { ID = 0; }
inline EVP_GCellType::EVP_GCellType (int id_type) { ID = id_type; }
inline EVP_GCellType::EVP_GCellType (EVP_IdContentType id_sub_type, boolean KeepAliveCell, boolean FirstVector)
{
  ID = 0; 
  parts.keep_alive = KeepAliveCell;
  parts.first_vector = FirstVector;
  parts.content_type = id_sub_type;
}

inline EVP_GCellType::~EVP_GCellType () {}
inline EVP_GCellType::operator int() const {  return ID;}
inline boolean EVP_GCellType::IsKeepAlive() { return parts.keep_alive; }
inline boolean EVP_GCellType::IsFirstVector() { return parts.first_vector; }
inline EVP_IdContentType EVP_GCellType::GetTypeContent() { return (EVP_IdContentType)parts.content_type; }
inline void EVP_GCellType::SetTypeContent(EVP_IdContentType id_type) { parts.content_type = id_type; }
inline void EVP_GCellType::SetType(unsigned32 gcell_type) { ID = gcell_type; }
inline unsigned32 EVP_GCellType::GetType() { return ID; }


//==============================================================================
//==============================================================================



//==============================================================================
//  This class contains a unique integer id which represents an gcell. This 
//  id can be used to create a gcell object. The id also has methods to get the
//  data out. The values of the ids will be coded, so the id knows how to get
//  the data out. 
//==============================================================================
class EVP_GCellID : public EVP_BaseID {
public:

  //=============================================================================
  // Normal Mode GCell Constructors
  //=============================================================================

  // ---------------------------------------------------------------------------
  // Default EVP_GCell_ID constructor (create invalid EVP_GCellID)
  // ---------------------------------------------------------------------------
  EVP_GCellID();

  // ---------------------------------------------------------------------------
  // Create a GCellID based on the ID value that represents that GCellID.
  // The gcellid_value is what is returned by the operator int() method.
  // ---------------------------------------------------------------------------
  EVP_GCellID(int gcellid_value);




#if !defined(STAND_ALONE)

  // ---------------------------------------------------------------------------
  // Creates a GCellid for the specified cellid and cpgid. This method will 
  // check to see if this combination already exist in the GCell table, if it
  // does it will return the id, if not the data will be submited to the table
  // and a new id will be created. The gcell_type is a 32 bit integer which
  // represents the desired EVP_GCellType object.
  // ---------------------------------------------------------------------------
  EVP_GCellID(int cellid, int cpgid, unsigned32 gcell_type = 0);

  // ---------------------------------------------------------------------------
  EVP_GCellID(int cellid, int cpgid, EVP_GCellType &gcell_type);

  // ---------------------------------------------------------------------------
  // Create a GCellid based on the aliasid and wftnameid for the specified pin.
  // This method first checks to see if a cellid exists for the alias_id/wftref
  // in the PatternGroup object. If a cellid already exists in the PatternGroup
  // it is returned and a GCellid is made from the cellid and cpgid. If the cellid
  // does not exist, a new cellid will be added to the PatternGroup and the 
  // GCellID will be created from it and the cpgid. This method is currently 
  // used by the DMSD WFCompiler, but it can be used in the VLSI system also.
  // ---------------------------------------------------------------------------
  EVP_GCellID(int pin, int alias_id, EV_WFTNameId wfnameid);

#endif

  // ---------------------------------------------------------------------------
  // Destructs the EVP_GCellID object (just removes the memory used by the ID, does
  // not affet the contents of the EVP_IDLookupData, or the EVP_IDLookupTable.
  // ---------------------------------------------------------------------------
  ~EVP_GCellID();

  // ---------------------------------------------------------------------------
  // Copy constructor, create a EVP_GCellID from another one.
  // ---------------------------------------------------------------------------
  EVP_GCellID(const EVP_GCellID& obj);

  // ---------------------------------------------------------------------------
  // Create and EVP_GCellID from and EVP_BaseID
  // ---------------------------------------------------------------------------
  EVP_GCellID (const EVP_BaseID&);


#if !defined(STAND_ALONE)


  //=============================================================================
  // General Access methods
  //=============================================================================

  // ---------------------------------------------------------------------------
  // Returns the GCellIDType of this GCell.
  // ---------------------------------------------------------------------------
  EVP_GCellType GetGCellType();

  // ---------------------------------------------------------------------------
  //  Display the contents of the GCellID
  // ---------------------------------------------------------------------------
  void DebugDump(FILE* file, int indent, int pin = -1) const;

  // ---------------------------------------------------------------------------
  // Dump the contents for the Cellid specified. (used by DebugDump)
  // ---------------------------------------------------------------------------
  void DumpCellContents(FILE* file, int indent, int pin, int cellid, 
			const EV_Cpgid& cpgid, EVP_GCellType& gcell_type, int one_cell) const;

  // ---------------------------------------------------------------------------
  // Returns the contents of the data that was stored in this gcellid.
  // ---------------------------------------------------------------------------
  void GetData (int& cellid, EV_Cpgid& cpgid, EVP_GCellType& gcell_type) const;

  //=============================================================================
  // Normal Mode Access methods
  //=============================================================================

  // ---------------------------------------------------------------------------
  // Returns the Alias character that is represented by this gcellid. 
  // ---------------------------------------------------------------------------
  char GetAlias(int pin) const;

  // ---------------------------------------------------------------------------
  // Returns the AliasId that is represented by this gcellid for the specified
  // pin.
  // ---------------------------------------------------------------------------
  int GetAliasId(int pin) const;

  // ---------------------------------------------------------------------------
  // Returns the Waveform Reference Name that is represented by this gcellid.
  // ---------------------------------------------------------------------------
  const char* GetWFTRef(int pin) const;

  // ---------------------------------------------------------------------------
  // returns the wftnameid that is represented by this gcell. 
  // ---------------------------------------------------------------------------
  EV_WFTNameId GetWFTNameId(int pin) const;



#else

#endif // !defined(STAND_ALONE)


#if !defined(STAND_ALONE)

  //===================================================================================
  // The following methods are used to access cached data for the lookup table.
  // This caching is being done to speed up pattern compile time (it is only enabled 
  // when patterns are being compiled.
  //===================================================================================

  //----------------------------------------------------------------------------
  // EnableCache (enable caching the LookupTable pointer
  //----------------------------------------------------------------------------
  static void EnableCache();

  //----------------------------------------------------------------------------
  // DisableCache (disable caching the LookupTable pointer
  //----------------------------------------------------------------------------
  static void DisableCache();

  //----------------------------------------------------------------------------
  // Clears cache data structres, does not delete just sets them to NULL. This
  // is used by the signal handler for Ev_exec and patternTool, to make sure
  // a secondary crash does not occure.
  //----------------------------------------------------------------------------
  static void ClearCache();

  //----------------------------------------------------------------------------
  // Returns a pointer to the current (normal mode) lookup table by reading
  // it from the test prog object.
  //----------------------------------------------------------------------------
  static EVP_IDLookupTable* GetGCellTableTestProg();

  //----------------------------------------------------------------------------
  // Returns a pointer to the current (normal mode) lookup table. This pointer
  // is returned from the cached copy, if caching is enabled, if not is is
  // returned by reading it from the test prog object.
  //----------------------------------------------------------------------------
  static EVP_IDLookupTable* GetGCellTable();


#endif // !defined(STAND_ALONE)

  // ---------------------------------------------------------------------------
  // Returns a list of cell ids that are contained in the MultiState/MuxMode id
  // that was supplied, which had the specified idtype. Note: the caller of 
  // this method is responsible for deleting the memory (the list) when they are 
  // done. If the msmux_id is an id pair, it will contain a cellid (group), and
  // a wftnameid (group). This method will returns requested component_type.
  // ---------------------------------------------------------------------------
  static int* GetExpandedIds (int msmux_id, EVP_IdContentType idtype, int& num_ids);

private:

  friend class EVP_IDLookupTable;
  friend class EVP_IDLookupTest;

  //===================================================================================
  // The following data members are used to cache time critical data of the
  // LookupTable in virutal memory. This caching is being done to speed up pattern
  // compile time (it is only enabled when patterns are being compiled.
  //===================================================================================

  static int              cache_enabled;
  static EVP_IDLookupTable* lookup_table;


public:
  // ---------------------------------------------------------------------------
  // DO NOT USE, this is only used by internal code Pattern/WaveformCompiler
  //
  // Create an EVP_GCellID from a integer that represents the index in the 
  // EVP_IDLookupTable.
  // ---------------------------------------------------------------------------
  EVP_GCellID(int index,  EVP_ID_Type id_type);


};

#if !defined(STAND_ALONE)
inline void EVP_GCellID::ClearCache()
{ DisableCache(); }
#endif

#ifdef EVP_DO_EVP_GCellID_INLINES
inline EVP_GCellID::EVP_GCellID(): EVP_BaseID() {}
inline EVP_GCellID::EVP_GCellID(int gcellid_value) : EVP_BaseID(gcellid_value) {}
inline EVP_GCellID::EVP_GCellID(int index,  EVP_ID_Type id_type) : EVP_BaseID(index, id_type) {}
inline EVP_GCellID::EVP_GCellID(const EVP_GCellID& obj): EVP_BaseID(obj) {}
inline EVP_GCellID::EVP_GCellID(const EVP_BaseID& base_obj): EVP_BaseID(base_obj) {}


#if !defined(STAND_ALONE)
inline EVP_IDLookupTable* EVP_GCellID::GetGCellTable()
{  return (cache_enabled) ? EVP_GCellID::lookup_table : GetGCellTableTestProg(); }



#endif // defined(STAND_ALONE)

#endif


// This union is used by the code that reads/writes the EVP_VectorID
// class data.
union EVP_VectorID_Data {
  unsigned32 data[2];

  struct {
    BITFIELD4(
      unsigned32  dummy         : 24,
      unsigned32  odd_wftnameid : 8,
      unsigned32  wftnameid     : 16,
      unsigned32  shid          : 16
    )
  } component_data;
};


//==============================================================================
//  This class contains a unique integer id which represents an VectorID. 
//  The id also has methods to get the data out. The values of the ids will be
//  coded, so the id knows how to get the data out. 
//==============================================================================
class EVP_VectorID : public EVP_BaseID {
public:

  // ---------------------------------------------------------------------------
  // Default EVP_Vector_ID constructor (create invalid EVP_VectorID)
  // ---------------------------------------------------------------------------
  EVP_VectorID();

  // ---------------------------------------------------------------------------
  // Create a VectorID based on the ID value that represents that VectorID.
  // ---------------------------------------------------------------------------
  EVP_VectorID(int vectorid_value);

  // ---------------------------------------------------------------------------
  // Creates a Vectorid for the specified nameid and headerid. This method will 
  // check to see if this combination already exist in the VectorID table, if it
  // does it will return the id, if not the data will be submited to the table
  // and a new id will be created.
  // ---------------------------------------------------------------------------
  EVP_VectorID(const EV_WFTNameId& nameid, 
	       const EV_HeaderId& headerid, 
               int domain_gwid = 0);


  // ---------------------------------------------------------------------------
  // Destructs the EVP_VectorID object (just removes the memory used by the ID, does
  // not affect the contents of the EVP_IDLookupData, or the EVP_IDLookupTable.
  // ---------------------------------------------------------------------------
  ~EVP_VectorID();

  // ---------------------------------------------------------------------------
  // Copy constructor, create a EVP_VectorID from another one.
  // ---------------------------------------------------------------------------

  EVP_VectorID(const EVP_VectorID& obj);

  // ---------------------------------------------------------------------------
  // Create and EVP_VectorID from and EVP_BaseID
  // ---------------------------------------------------------------------------
  EVP_VectorID (const EVP_BaseID&);

  // ---------------------------------------------------------------------------
  // Returns the SignalHeaderID for this VectorID. 
  // ---------------------------------------------------------------------------
  EV_HeaderId GetHeaderID() const;

  // ---------------------------------------------------------------------------
  // Returns the GWID information for this VectorID. 
  // ---------------------------------------------------------------------------
  EVP_IdGWID GetIdGWID() const;

  // ---------------------------------------------------------------------------
  // Returns the EVP_DomainGWID information for this VectorID. 
  // ---------------------------------------------------------------------------
  EVP_DomainGWID GetDomainGWID() const;

#if !defined(STAND_ALONE)
  // ---------------------------------------------------------------------------
  // Returns the contents of the data that was stored in this VectorID. 
  // ---------------------------------------------------------------------------
  void GetData (EV_WFTNameId& nameid, EV_HeaderId& shid) const;
#endif // !defined(STAND_ALONE)

  // ---------------------------------------------------------------------------
  // Returns the contents of the data that was stored in this VectorID. 
  // ---------------------------------------------------------------------------
  void GetData (EV_WFTNameId& nameid, EV_HeaderId& shid, EVP_DomainGWID& domain_gwid) const;



  // ---------------------------------------------------------------------------
  // Returns the WFTName that represents this VectorID.  For Normal mode patterns
  // the WFTName returned will be the WFTRef Name programed for that pin. For
  // MuxMode/MultiState patterns the name will be the last name in the group/pair.
  // This name is used to create the WFTid.
  // ---------------------------------------------------------------------------
  const char* GetWFTName() const;


#if defined(STAND_ALONE)
   static void SetVectorIDLookupTable( EVP_IDLookupTable* vectorids);
#endif

  // ---------------------------------------------------------------------------
  // Returns the WFTNameId for this VectorID. 
  // ---------------------------------------------------------------------------
  EV_WFTNameId GetWFTNameId() const;

  // ---------------------------------------------------------------------------
  // Returns the WFTNameId for this VectorID. The value returned is that of
  // (int)EV_WFTNameId.
  // ---------------------------------------------------------------------------
  int GetWFTNameIdValue() const;


#if !defined(STAND_ALONE)

  // ---------------------------------------------------------------------------
  //  Display the contents of the VectorID
  // ---------------------------------------------------------------------------
  void DebugDump(FILE* file, int indent, int pin = -1) const;

#endif // !defined(STAND_ALONE)



  // ---------------------------------------------------------------------------
  // DO NOT USE, this is only used by internal code Pattern/WaveformCompiler
  //
  // Create an EVP_VectorID from a integer that represents the index in the 
  // EVP_IDLookupTable.
  // ---------------------------------------------------------------------------
  EVP_VectorID(int index,  EVP_ID_Type id_type);


  //===================================================================================
  // The following methods are used to access cached data for the lookup table.
  // This caching is being done to speed up pattern compile time (it is only enabled 
  // when patterns are being compiled.
  //===================================================================================


#if !defined(STAND_ALONE)
  //----------------------------------------------------------------------------
  // EnableCache (enable caching the LookupTable pointer
  //----------------------------------------------------------------------------
  static void EnableCache();

  //----------------------------------------------------------------------------
  // Clears cache data structres, does not delete just sets them to NULL. This
  // is used by the signal handler for Ev_exec and patternTool, to make sure
  // a secondary crash does not occure.
  //----------------------------------------------------------------------------
  static void ClearCache();

  //----------------------------------------------------------------------------
  // DisableCache (disable caching the LookupTable pointer
  //----------------------------------------------------------------------------
  static void DisableCache();

  //----------------------------------------------------------------------------
  // Returns a pointer to the current (normal mode) lookup table by reading
  // it from the test prog object.
  //----------------------------------------------------------------------------
  static EVP_IDLookupTable* GetVectorIdTableTestProg();

  //----------------------------------------------------------------------------
  // Returns a pointer to the current (normal mode) lookup table. This pointer
  // is returned from the cached copy, if caching is enabled, if not is is
  // returned by reading it from the test prog object.
  //----------------------------------------------------------------------------
  static EVP_IDLookupTable* GetVectorIdTable();


#else
  //----------------------------------------------------------------------------
  // Returns a pointer to the lookup table
  //----------------------------------------------------------------------------
  static EVP_IDLookupTable* GetVectorIdTable();

#endif // !defined(STAND_ALONE)


private:

  friend class EVP_IDLookupTable;
  friend class EVP_IDLookupTest;
  friend class VectorIDData;


  // ---------------------------------------------------------------------------
  // return the vectorid table based on the mode.
  // ---------------------------------------------------------------------------
  EVP_IDLookupTable* GetVIdTable() const;

  //===================================================================================
  // The following data members are used to cache time critical data of the
  // LookupTable in virutal memory. This caching is being done to speed up pattern
  // compile time (it is only enabled when patterns are being compiled.
  //===================================================================================

#if !defined(STAND_ALONE)
  static int              cache_enabled;
  static EVP_IDLookupTable* lookup_table;
#endif

};

#if !defined(STAND_ALONE)
inline void EVP_VectorID::ClearCache()
{ DisableCache(); }
#endif

#ifdef EVP_DO_EVP_VectorID_INLINES

#if !defined(STAND_ALONE)
inline EVP_IDLookupTable* EVP_VectorID::GetVectorIdTable()
{  return (cache_enabled) ? EVP_VectorID::lookup_table : GetVectorIdTableTestProg(); }


#else
inline EVP_IDLookupTable* EVP_VectorID::GetVectorIdTable()
{  return  SAC_TestProg::GetVectorIdTable(); }

#endif // !defined(STAND_ALONE)

#endif








//==============================================================================
//  This class contains an array of bytes, or two integers, the hash code for 
//  those bytes and the number of bytes.  This class should only be used with 
//  the EVP_IDLookupTable and EVP_ID classes.
//==============================================================================
class EVP_IDLookupData : public BaseSharedObject {
public:


  // ---------------------------------------------------------------------------
  // Construct the data object from the array of data, and generate its hash
  // code signature.
  // ---------------------------------------------------------------------------
  EVP_IDLookupData(int size, const void* data, int usage = 1);

  // ---------------------------------------------------------------------------
  // Constructs the data object from the two integers. No hash code is computed
  // in this mode, the two integers are stored in the object.
  // ---------------------------------------------------------------------------
  EVP_IDLookupData(unsigned32 data1, unsigned32 data2, int usage = 1);


  // ---------------------------------------------------------------------------
  // Destruct the contents of the Array if the object is being used in data
  // array mode.
  // ---------------------------------------------------------------------------
  ~EVP_IDLookupData();

  // ---------------------------------------------------------------------------
  // Returns pointer to the data, and the size of the data in bytes.
  // ---------------------------------------------------------------------------
  const void* GetData(int& data_size) const;

  // ---------------------------------------------------------------------------
  // Returns the two integers contained in this object. If the object is not
  // in two integer mode, the return status will be non zero.
  // ---------------------------------------------------------------------------
  int GetData(unsigned32& data1, unsigned32& data2) const;

  // ---------------------------------------------------------------------------
  // Returns the Hash code value for the data (only valid for byte array mode,
  // in two integer mode, this value will always be 0.
  // ---------------------------------------------------------------------------
  unsigned32 GetSignature() const;

  //-------------------------------------------------------------------------
  // Generate Hash code, creates the hash code for an array of bytes.
  //-------------------------------------------------------------------------
  static unsigned32 CreateSignature(const void* data, int size);

  // ---------------------------------------------------------------------------
  // Returns the ID for this data
  // ---------------------------------------------------------------------------
  const EVP_BaseID& GetID() const;

  // ---------------------------------------------------------------------------
  // Returns the Usage count for this object
  // ---------------------------------------------------------------------------
  int GetUsageCount() const;

  // ---------------------------------------------------------------------------
  // Check to see if the data in the object is equal to data1, data2. This
  // method is only valid if the object is in two integer mode.
  // ---------------------------------------------------------------------------
  int Equal(unsigned32 data1, unsigned32 data2) const;

  // ---------------------------------------------------------------------------
  // Check to see if the data in the object is the same as the data parameter.
  // This method is only valid if the object is in Byte Array mode.
  // ---------------------------------------------------------------------------
  int Equal (const void* data, int size) const;

  // ---------------------------------------------------------------------------
  // Returns the size of the user data. In two integer mode this will return -1.
  // Otherwise the actual data size will be returned.
  // ---------------------------------------------------------------------------
  int GetDataSize() const;

  // ---------------------------------------------------------------------------
  // Returns TRUE if object is in ByteArray mode
  // ---------------------------------------------------------------------------
  int ByteArrayMode();
  
  // ---------------------------------------------------------------------------
  // Returns TRUE if object is in TwoInteger mode
  // ---------------------------------------------------------------------------
  int TwoIntegerMode();

  // ---------------------------------------------------------------------------
  // Increments the Usage count for this object
  // ---------------------------------------------------------------------------
  void IncUsage(int inc = 1);

  // ---------------------------------------------------------------------------
  // Decrements the Usage count for this object
  // ---------------------------------------------------------------------------
  int DecUsage(int inc = 1);

private:
  // ---------------------------------------------------------------------------
  // Disable default constructor
  // ---------------------------------------------------------------------------
  EVP_IDLookupData();

  // ---------------------------------------------------------------------------
  // Disable the copy constructor
  // ---------------------------------------------------------------------------
  EVP_IDLookupData(const EVP_IDLookupData& obj);

  // ---------------------------------------------------------------------------
  // Disable the operator=
  // ---------------------------------------------------------------------------
  EVP_IDLookupData& operator= (const EVP_IDLookupData& obj);

  // ---------------------------------------------------------------------------
  // returns a pointer to the data object, if the object is in ByteArray mode.
  // Otherwise NULL is returned.
  // ---------------------------------------------------------------------------
  const void* GetByteArrayData() const;

  // ---------------------------------------------------------------------------
  // Set the ID for this object
  // ---------------------------------------------------------------------------
  void SetID(const EVP_BaseID& new_id);

  // ---------------------------------------------------------------------------
  // Sets the Location for this data in the HashTable.
  // ---------------------------------------------------------------------------
  void SetHashLocation(int index, int sub_index);

  // ---------------------------------------------------------------------------
  // Returns the main index to the Hash Table
  // ---------------------------------------------------------------------------
  int GetHashIndex();

  // ---------------------------------------------------------------------------
  // Returns the sub index to the Hash Table
  // ---------------------------------------------------------------------------
  int GetHashSubIndex();

  friend class EVP_IDLookupTable;
  friend class EVP_IDLookupTest;
  
  EVP_BaseID        Id;         // id of this data element
  unsigned32        Signature;  // the hash code signature for this block of data
  int               Usage;      // the number of times this data (EVP_BaseID) is used
  int               DataSize;   // the size of the data elements in bytes.
  unsigned32        Data1;      // the data value for the first data int  (in two int mode)
  unsigned32        Data2;      // the data value for the second data int (in two int mode)
  int               HashIndex;  // location in the HashTable where this is located
  int               SubIndex;   // sub-index in the HashTable where this item is located.
  ByteArray         ByteData;   // pointer to shared memory that contains the data (in byte array mode)

};


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Inline definitions for EVP_LookupData
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifdef EVP_DO_EVP_IDLookupData_INLINES
inline unsigned32 EVP_IDLookupData::GetSignature() const {  return Signature;}
inline const EVP_BaseID& EVP_IDLookupData::GetID() const { return Id; }
inline int EVP_IDLookupData::GetUsageCount() const { return Usage; }
//EVP_IDLookupData::GetData(unsigned32&, unsigned32&) moved to EVP_IdLookup.cxx
inline int EVP_IDLookupData::Equal(unsigned32 data1, unsigned32 data2) const {  return (data1 == Data1 && data2 == Data2);}
inline int EVP_IDLookupData::GetDataSize() const { return DataSize; }
inline int EVP_IDLookupData::ByteArrayMode() { return (DataSize > 0); }
inline int EVP_IDLookupData::TwoIntegerMode() { return (DataSize == -1); }
inline const void* EVP_IDLookupData:: GetByteArrayData() const { if (DataSize > 0) return ByteData.GetArray(); else return NULL; }
inline void EVP_IDLookupData::IncUsage(int inc) { Usage += inc; }
inline int EVP_IDLookupData::DecUsage(int inc) { Usage -= inc; return Usage; }
inline void EVP_IDLookupData::SetID(const EVP_BaseID& new_id) { Id = new_id; }
inline void EVP_IDLookupData::SetHashLocation(int index, int sub_index) { HashIndex = index; SubIndex = sub_index; }
inline int EVP_IDLookupData::GetHashIndex() { return HashIndex; }
inline int EVP_IDLookupData::GetHashSubIndex() { return SubIndex; }

#endif

// DLS, LTXun07844, 1/2000:
// This wrapper allows us to have a fixed size array of ShmptrSArray in the
// EVP_IDLookupTable class below. Doing this means that the ShmptrSArray and all the
// shared memory associated with it will only be able to trace itself back to this
// header file. If that ever turns out to be a problem, another solution will have to
// be found at that point.
// DLS, 7/2002, changed to derive from typed array instead of ShmptrSArray
class EVP_ID_HashTableEntry
  : public EVP_IDLookupDataArray
{
public:
  EVP_ID_HashTableEntry() : EVP_IDLookupDataArray(BASE_SHMINFO) {}
  
  ~EVP_ID_HashTableEntry() {}
};

//==============================================================================
// This class is used to generate a unique id from the user supplied array of
// bytes It will also generate a unique id for two integers. A EVP_IDLookupTable
// must contain the same type of data for all elements (i.e., all elements in
// the table must be two integers, or all elements must be arrays of bytes.
//==============================================================================
class EVP_IDLookupTable :public BaseSharedObject {
public:


  // ---------------------------------------------------------------------------
  // Default Constructor (used to initalize arrays of EVP_IDLookupTable objects).
  // ---------------------------------------------------------------------------
  EVP_IDLookupTable();


  // ---------------------------------------------------------------------------
  // Constructor 
  // ---------------------------------------------------------------------------
  EVP_IDLookupTable(EVP_ID_Type id_type);


  // ---------------------------------------------------------------------------
  // Destructor, removes all data elements from the table and destructs
  // the contents of the data also.
  // ---------------------------------------------------------------------------
  ~EVP_IDLookupTable();


  //-------------------------------------------------------------------------
  // Returns a unique id (integer) that represents the two input parameters.
  //-------------------------------------------------------------------------
  const EVP_BaseID& Submit (unsigned32 data1, unsigned32 data2, int usage =1, int replace = FALSE);

  //-------------------------------------------------------------------------
  // Returns a unique id (integer) that represents the pointer to bytes
  //-------------------------------------------------------------------------
  const EVP_BaseID& Submit (const void* data1, int data_size, int usage = 1, int replace = FALSE);

  //-------------------------------------------------------------------------
  // Free the ID used by the specified data values so it can be reused. Returns
  // the new usage count on success, and -1 if the unsumbit did not work.
  //-------------------------------------------------------------------------
  int UnSubmit (unsigned32 data1, unsigned32 data2, int usage = 1);

  //-------------------------------------------------------------------------
  // Free the specified ID for reuse with other new data. Returns
  // the new usage count on success, and -1 if the unsumbit did not work
  //-------------------------------------------------------------------------
  int UnSubmit (const EVP_BaseID& id, int usage =1);


  //-------------------------------------------------------------------------
  // returns the data represented by the index; The size of the data array
  // is also returned. The byte array is returned as a void* which then 
  // should be casted to a pointer the to user data object.
  //-------------------------------------------------------------------------
  const void* GetData(const EVP_BaseID& id, int& data_size) const;

  //-------------------------------------------------------------------------
  // returns the data represented by the index; This is for the special case
  // of creating an ID from two integers. This method returns the two integers
  // in the data1 and data2 parameters. The return value is the status of the
  // method. Return value of 0 means the method was successfull, a non 0 return
  // value means the data is invalid (this could happen if the index supplied
  // is for data that contains more than two integers.
  //-------------------------------------------------------------------------
  int   GetData(const EVP_BaseID& id, unsigned32& data1, unsigned32& data2) const;

  //-------------------------------------------------------------------------
  // Returns the number of IDS used.
  //-------------------------------------------------------------------------
  int GetNumberOfIds() const;

  //-------------------------------------------------------------------------
  // Returns the number of the Maximum ID
  //-------------------------------------------------------------------------
  int GetMaxIds() const;

  //-------------------------------------------------------------------------
  // Decrements the Usage count in the global lookup table but does not
  // delete the item if it goes to zero.
  //-------------------------------------------------------------------------
  int  DecUsage(const EVP_BaseID& id, int usage = 1);

  //-------------------------------------------------------------------------
  // Displays the contents of this object
  //-------------------------------------------------------------------------
  void  DebugDump(FILE* fout = stderr, int indent = 1) const;


  //===================================================================================
  // The following methods are used to access the HashTable and IdToData data members.
  // If Cache is TRUE, the data will be read from the virtual memory cache. 
  // This caching is being done to speed up pattern compile time (it is only enabled 
  // when patterns are being compiled.
  //===================================================================================
   

  // ---------------------------------------------------------------------------
  // Enable Caching of the HashTable and IdToData lookup array. This method
  // sets Cache to TRUE and creates the virtual memory arrays based on the
  // contents of the HashTable and IdToData data members.
  // ---------------------------------------------------------------------------
  void EnableCache();

  // ---------------------------------------------------------------------------
  // Disables the virtual memory cache for the HashTable and IdTodata arrays.
  // This method sets Cache to FALSE and deletes all the virtual memory cache
  // data arrays.
  // ---------------------------------------------------------------------------
  void DisableCache();


  //----------------------------------------------------------------------------
  // Return TRUE is caching is currently enabled. This flag is used by the
  // debug dump for WFTIDS to determine whether or not to try to dump the 
  // GCell contents.
  //----------------------------------------------------------------------------
  int CacheEnabled() { return Cache;}
  
private:

  friend class EVP_IDLookupTest;
  friend class IDLookupTableData;
  friend class EVP_PatternGroup;
  friend class EV_TestProg_Stage2;
  friend class VectorIDData;
  friend class PatRefReqListData;

  //-------------------------------------------------------------------------
  // disable the operator = function
  //-------------------------------------------------------------------------
  EVP_IDLookupTable& operator= (const EVP_IDLookupTable& other);

  //-------------------------------------------------------------------------
  // disable the copy contstructor
  //-------------------------------------------------------------------------
  EVP_IDLookupTable (const EVP_IDLookupTable& other);

  //-------------------------------------------------------------------------
  // Returns a unique id (integer) that represents the pointer to bytes
  //-------------------------------------------------------------------------
  const EVP_BaseID& GetID (const void* data1, int data_size, int& hash_index, int& sub_index, int inc_usage = FALSE);
  
  //-------------------------------------------------------------------------
  // Returns a unique id (integer) that represents the two input parameters.
  //-------------------------------------------------------------------------
  const EVP_BaseID& GetID (unsigned32 data1, unsigned32 data2, int& hash_index, int& sub_index, int inc_usage = FALSE);

  //-------------------------------------------------------------------------
  // UnSubmit the ID used by the specified data values so it can be reused.Returns
  // the new usage count on success, and -1 if the unsumbit did not work
  //-------------------------------------------------------------------------
  int UnSubmit (const EVP_BaseID& id, int hash_index, int sub_index, int usage =1, int replace = FALSE);

  //-------------------------------------------------------------------------
  // Returns the first available location for a new ID. If replace is TRUE
  // the method will find the location set to the shmptr Replace. If replace
  // is FALSE the method will find the first id that is not SHMNULL in the
  // IdTodData array.
  //-------------------------------------------------------------------------
  int GetNextIdLocation(int replace = FALSE);


  // ---------------------------------------------------------------------------
  // Return the Type of this IDLookupTable
  // ---------------------------------------------------------------------------
  EVP_ID_Type GetType();

  // ---------------------------------------------------------------------------
  // Set the type of this IDLookupTable. This is only used to set the type
  // for arrays of IDLookupTable objects.
  // ---------------------------------------------------------------------------
  void SetType(EVP_ID_Type type) {IdType = type; }

  // ---------------------------------------------------------------------------
  // Initialize the size of the IdToData array. This is used by the IDLookupTableData
  // class which is used to read and write the table.
  // ---------------------------------------------------------------------------
  void PreSize(int);

  // ---------------------------------------------------------------------------
  // This causes the next Sumbit(with replace TRUE) to return an ID with the value 
  // that is specified in the id_value parameter. This call is by the IDLookupTableData 
  // when reading data from the file. This is done so the same IDs can be maintained 
  // (including having holes of ids that were not used). Do not use !!!
  // ---------------------------------------------------------------------------
  void SetNextID (int id_value);



  //===================================================================================
  // The following methods are used to access the HashTable and IdToData data members.
  // If Cache is TRUE, the data will be read from the virtual memory cache. 
  // This caching is being done to speed up pattern compile time (it is only enabled 
  // when patterns are being compiled.
  //===================================================================================
   

  // ---------------------------------------------------------------------------
  // Update the contents of the virtual memory cache for the specified hash
  // index.
  // ---------------------------------------------------------------------------
  void UpdateHashTableCache(int hash_index);

  // ---------------------------------------------------------------------------
  // Returns the size of the hash bucket for the specified hash index.
  // If Cache is TRUE, the value will be read from the virtual memory cache, 
  // otherwise it will be read from the shared memory object.
  // ---------------------------------------------------------------------------
  int GetSizeOfHashTableBucket(int hash_index) const;

  // ---------------------------------------------------------------------------
  // Returns largest used index that is contained in the hash bucket at the
  // specified hash index. If Cache is TRUE, the value will be read from the
  // virtual memory cache, otherwise it will be read from the shared memory
  // object.
  // ---------------------------------------------------------------------------
  int GetMaxItemInHashTableBucket(int hash_index) const;

  // ---------------------------------------------------------------------------
  // Returns a pointer to the LookupData for the specified hash_index and
  // bucket index. Each Hash location can contain one or more objects that
  // had the same hash code, the bucket index points to one unique object.
  // This method gets the data from shared memory and updates the contents
  // of the cache.
  // ---------------------------------------------------------------------------
  EVP_IDLookupData* GetSMHashTableData(int hash_index, int bucket_index) const;


  // ---------------------------------------------------------------------------
  // Returns a pointer to the LookupData for the specified hash_index and
  // bucket index. Each Hash location can contain one or more objects that
  // had the same hash code, the bucket index points to one unique object.
  // If Cache is TRUE and bucket_index < NumHashItems, the virtual memory 
  // cache will be used, other wise the shared memory cache will be used and
  // the virtual memory cache will be updated to reflect the change.
  // ---------------------------------------------------------------------------
  EVP_IDLookupData* GetHashTableData(int hash_index, int bucket_index) const;


  // ---------------------------------------------------------------------------
  // Sets the contents of the HashTable with the specified LookupData object.
  // The data is stored at the locations specified by hash_index, bucket_index.
  //  This method Sets the data in shared memory and updates the contents
  // of the cache.
  // ---------------------------------------------------------------------------
  void SetSMHashTableData (int hash_index, int bucket_index, EVP_IDLookupData* data);


  // ---------------------------------------------------------------------------
  // Sets the contents of the HashTable with the specified LookupData object.
  // The data is stored at the locations specified by hash_index, bucket_index.
  // If Cache is TRUE and bucket_index < NumHashItems, the virtual memory 
  // cache will be used, other wise the shared memory cache will be used and
  // the virtual memory cache will be updated to reflect the change.
  // ---------------------------------------------------------------------------
  void SetHashTableData (int hash_index, int bucket_index, EVP_IDLookupData* data);

  // ---------------------------------------------------------------------------
  // Update the contents of the CacheIdToData virtual memory array based on 
  // the contents of the IdToData object.
  // ---------------------------------------------------------------------------
  void UpdateIdToDataCache();

  // ---------------------------------------------------------------------------
  // Sets the IdToData array for the specified data_id to point to the specified
  // data object. If Cache is TRUE and data_id < NumDataIds the data will be set
  // using the cached array, otherwise the shared memory array will be used and
  // the contents of the cached array will be updated.
  // ---------------------------------------------------------------------------
  void SetIdToData(int data_id, EVP_IDLookupData* data);

  
  // ---------------------------------------------------------------------------
  // Returns a pointer to the LookupData that corresponds to the specified data_id.
  // This data is obtained from the shared memory IdToData object, and then the
  // cache updated.
  // ---------------------------------------------------------------------------
  EVP_IDLookupData* GetSMIdToDataContents(int data_id) const;

  // ---------------------------------------------------------------------------
  // Returns a pointer to the LookupData that corresponds to the specified data_id.
  // If Cache is TRUE and data_id < NumDataIds the data will be set
  // using the cached array, otherwise the shared memory array will be used and
  // the contents of the cached array will be updated.
  // ---------------------------------------------------------------------------
  EVP_IDLookupData* GetIdToDataContents(int data_id) const;


  
  EVP_ID_Type   IdType;                           // type of ids contained in this table.
  EVP_ID_HashTableEntry  HashTable[EVP_ID_TableSize];  // hash_table contains a ShmptrArray per hash code entry. This array 
                                                  // contains pointers for each data object that hashed to the same code.

  EVP_IDLookupDataArray  IdToData;                         // IdToData contains a pointer to the data for each id
  int           MaxId;                            // Maximum id used
  int           NumIds;                           // Number of ids used

  EVP_IDLookupDataPtr    Replace;                          // points to empty EVP_IDLookupData object. The value of this pointer
                                                  // is used to represent IDs whose contents is being changed. This is
                                                  // used int ChangeDataX methods to make sure the ID remainds the same.


  //===================================================================================
  // The following data members are used to cache time time critical data of the
  // LookupTable in virutal memory. This caching is being done to speed up pattern
  // compile time (it is only enabled when patterns are being compiled.
  //===================================================================================

  int                 Cache;                        // True -> if caching HashTable (during pattern compile)
  EVP_IDLookupData*** CachedHashTable;              // virtual memory cache of the hash table.
  int*                CachedBucketMaxItem;          // array of max_items (LargestDefined) in each location of the HashTable
  int*                CachedBucketSize;             // array of size of each bucket.
  int                 NumDataIds;                   // current size of the IdToData array.
  EVP_IDLookupData**  CachedIdToData;               // array of virtual memory pointers to EVP_IDLookupData objects 

  
};

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Inline definitions for EVP_LookupTable
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifdef EVP_DO_EVP_IDLookupTable_INLINES
inline int EVP_IDLookupTable::GetNumberOfIds() const {  return NumIds;}
inline int EVP_IDLookupTable::GetMaxIds() const {  return MaxId;}
inline EVP_ID_Type EVP_IDLookupTable:: GetType() { return IdType; }

// The following are inlines for STAND_ALONE compile only, Caching is always 
// enabled for stand alone compile, thus we don't have to check to see if
// it is enabled to access the cache data.  This is being done to make the 
// STAND_ALONE compiler be as fast as possible.

#if defined(STAND_ALONE)
inline EVP_IDLookupData* EVP_IDLookupTable::GetHashTableData(int hash_index, int bucket_index) const
{  return (bucket_index < CachedBucketSize[hash_index]) ? CachedHashTable[hash_index][bucket_index] : GetSMHashTableData(hash_index, bucket_index);}

inline int EVP_IDLookupTable::GetSizeOfHashTableBucket(int hash_index) const
{  return CachedBucketSize[hash_index];}

inline int EVP_IDLookupTable::GetMaxItemInHashTableBucket(int hash_index) const
{  return CachedBucketMaxItem[hash_index];}

inline EVP_IDLookupData* EVP_IDLookupTable::GetIdToDataContents(int data_id) const
{  return (data_id < NumDataIds) ? CachedIdToData[data_id] : GetSMIdToDataContents(data_id);}
#else

inline EVP_IDLookupData* EVP_IDLookupTable::GetHashTableData(int hash_index, int bucket_index) const
{  return (Cache && bucket_index < CachedBucketSize[hash_index]) ? CachedHashTable[hash_index][bucket_index] : GetSMHashTableData(hash_index, bucket_index);}

inline int EVP_IDLookupTable::GetSizeOfHashTableBucket(int hash_index) const
{  if (Cache) return CachedBucketSize[hash_index]; else return HashTable[hash_index].GetSize();}

inline int EVP_IDLookupTable::GetMaxItemInHashTableBucket(int hash_index) const
{  if (Cache) return CachedBucketMaxItem[hash_index]; else return HashTable[hash_index].LargestDefined();}

inline EVP_IDLookupData* EVP_IDLookupTable::GetIdToDataContents(int data_id) const
{  return (Cache && data_id < NumDataIds) ? CachedIdToData[data_id] : GetSMIdToDataContents(data_id);}
#endif // defined(STAND_ALONE)

#endif



//==========================================================================
// This class is used to read and write the EVP_IDLookupTable to the 
// .cpg file  It is only used for the DNT tester.  
//==========================================================================
class IDLookupTableData : public EVf_Section {

public:

  //------------------------------------------------------------------------
  // Constructor for writing the table
  //------------------------------------------------------------------------
  IDLookupTableData(const EVP_IDLookupTable* table); 

  //------------------------------------------------------------------------
  // Constructor for reading the table
  //------------------------------------------------------------------------
  IDLookupTableData(EVP_IDLookupTable *table); 


  //------------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------------
  ~IDLookupTableData (); 

  //------------------------------------------------------------------------
  // Reads the data from the .cpg file into the wftlookup object (passed in
  // via the constructor).  Returns number of bytes read (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexRead(); 

  //------------------------------------------------------------------------
  // Writes the data in the wftlookup object (passed in via the constructor)
  // to the .cpg file. Returns the number of bytes that were written.
  // (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexWrite(); 


  //------------------------------------------------------------------------
  // Displays the contents of the wftlookup object.
  //------------------------------------------------------------------------
  void DebugDump(FILE *file=stderr, unsigned32 indent=0) const; 

  //------------------------------------------------------------------------
  // Returns a string which contains the name of the object.
  //------------------------------------------------------------------------
  const char* Id() const; 
  
private:

  EVP_IDLookupTable* LookupTable;
  
  //------------------------------------------------------------------------
  // Disable the copy constructor
  //------------------------------------------------------------------------
  IDLookupTableData(const IDLookupTableData &obj);
  
  //------------------------------------------------------------------------
  // Disable the operator= function
  //------------------------------------------------------------------------
  IDLookupTableData &operator=(const IDLookupTableData &obj);
  
};


extern EVP_BaseID EVP_NullBaseID;

/* 
 *  GlobalID is a generalized class for handling Gwids and GCells
 */

class EVP_GlobalID {

  public:
    enum IDType {
	Invalid,
	Gwid,                                 	      // type "Gwid" used by DSTE
	GCell_Vx125,                          	      // type "GCell" used by Fusion (Vx125 mode)
	GCell_Vx250                           	      // type "GCell" used by Fusion (Vx250 mode)
    };	      
	
  private:	  
    IDType       Type;                        	      // type of identifier
    int          GlobalID;                    	      // ID value
    EVP_GlobalID (const EVP_GlobalID &gid);   	      // ensure that the copy constructor can not be used
    EVP_GlobalID& operator=(const EVP_GlobalID &obj); // ensure that the operator= cann not be used

  public:
    EVP_GlobalID ()                     : Type (Invalid), GlobalID (EVP_ID_Invalid) { };
    EVP_GlobalID (IDType t, int gid)    : Type (t),       GlobalID (gid)            { };
    ~EVP_GlobalID () { };

    void    SetID (IDType t, int gid)  { Type = t; GlobalID = gid; };
    IDType  GetType ()                 { return Type; };
    int     GetID ()                   { return GlobalID; };
    boolean ValidID ()                 { return (((Type == Invalid) || (GlobalID == EVP_ID_Invalid)) ? FALSE : TRUE); };

};


//==============================================================================
// The EVP_WGID Class contains the data for WFTID and AliasGroup
//
//==============================================================================
class EVP_IdGWID : public EVP_BaseID {
public:

  //----------------------------------------------------------------------------
  // Create an Empty EVP_IdGWID
  //----------------------------------------------------------------------------
  EVP_IdGWID();

  //----------------------------------------------------------------------------
  // Create an EVP_GWID with the specified list of values. 
  //----------------------------------------------------------------------------
  EVP_IdGWID(int wft_id, int* alias_groups,int alias_group_count );

  //----------------------------------------------------------------------------
  // Constructor with the content. The last entry contains wft_id.
  //----------------------------------------------------------------------------
  EVP_IdGWID(const std::vector<int>& alias_groups);

  //----------------------------------------------------------------------------
  // Create an EVP_GWID with the specified list of values and sets the scan 
  // vector flag. 
  //----------------------------------------------------------------------------
  EVP_IdGWID(int wft_id, int* alias_groups,int alias_group_count,int scan_vector );

  //----------------------------------------------------------------------------
  // Create an EVP_IdGWID the idgwid_value which is returned by the 
  // operator int() method.  Makes a new IdGWID based on an ID.
  //----------------------------------------------------------------------------
  EVP_IdGWID(int idgwid_value);

  //----------------------------------------------------------------------------
  // Create an EVP_IdGWID the idgwid_value which is returned by the 
  // operator int() method.  Makes a new IdGWID based on an ID and sets the scan
  // vector flag..
  //----------------------------------------------------------------------------
  EVP_IdGWID(int idgwid_value, int scan_vector);

  // ---------------------------------------------------------------------------
  // Create an EVP_IdGWID from an integer that represents the index and
  // type data for the IdGWID. 
  // ---------------------------------------------------------------------------
  EVP_IdGWID(int index,  EVP_ID_Type id_type);

  // ---------------------------------------------------------------------------
  // Create an EVP_IdGWID from an integer that represents the index and
  // type data for the IdGWID and sets the scan vector flag. 
  // ---------------------------------------------------------------------------
  EVP_IdGWID(int index,  EVP_ID_Type id_type, int scan_vector);

  //----------------------------------------------------------------------------
  // Copy Constructor to make an EVP_IdGWID from another one.
  //----------------------------------------------------------------------------
  EVP_IdGWID(const EVP_IdGWID& obj);

  //----------------------------------------------------------------------------
  // Create an EVP_IdGWID from a EVP_BaseID
  //----------------------------------------------------------------------------
  EVP_IdGWID(const EVP_BaseID& base_obj);

  //----------------------------------------------------------------------------
  // Create an EVP_IdGWID from a EVP_BaseID and sets the scan vector flag.
  //----------------------------------------------------------------------------
  EVP_IdGWID(const EVP_BaseID& base_obj, int scan_vector);

  //----------------------------------------------------------------------------
  // Destructor
  //----------------------------------------------------------------------------
  ~EVP_IdGWID();


  //----------------------------------------------------------------------------
  // Returns the waveform table id value for this GWID
  //----------------------------------------------------------------------------
  void GetData(int& wft_id) const;

  //----------------------------------------------------------------------------
  // Returns the alias_group_id for a given pin.
  //----------------------------------------------------------------------------
  void GetData(int pin, int& alias_group_id) const;

  //----------------------------------------------------------------------------
  // Returns the alias_group_id data array. The last entry contains wft_id.
  //----------------------------------------------------------------------------
  std::vector<int> GetData() const;

  //----------------------------------------------------------------------------
  // Returns the attached_to_scan_vector value for this GWID.
  //----------------------------------------------------------------------------
  void GetScanFlag(int& scan_vector) const;
  
  //----------------------------------------------------------------------------
  // Decrement usage count but don't delete the object.  Return new usage value.
  //----------------------------------------------------------------------------
  int  DecUsage(int usage = 1);

#if !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode

  //----------------------------------------------------------------------------
  // DisableCache (disable caching the LookupTable pointer
  //----------------------------------------------------------------------------
  static void DisableCache();

  //----------------------------------------------------------------------------
  // Clears cache data structres, does not delete just sets them to NULL. This
  // is used by the signal handler for Ev_exec and patternTool, to make sure
  // a secondary crash does not occure.
  //----------------------------------------------------------------------------
  static void ClearCache();

  // ---------------------------------------------------------------------------
  // Unsubmits the data for this ID from the IDLookupTable (this removes one
  // usage of this id). Returns the new usage count
  // ---------------------------------------------------------------------------
  int UnSubmit();


  //----------------------------------------------------------------------------
  // Returns a pointer to the IdGroup lookup table by reading
  // it from the test prog object.
  //----------------------------------------------------------------------------
  static EVP_IDLookupTable* GetIdGWIDTableTestProg();


  //=============================================================================
  // General Access methods
  //=============================================================================

  // ---------------------------------------------------------------------------
  //  Display the contents of the IdGWID
  // ---------------------------------------------------------------------------
  void DebugDump(FILE* file, int indent) const;


#endif // !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode

  //----------------------------------------------------------------------------
  // Returns a pointer to the lookup table. This pointer is returned from 
  // the cached copy, if caching is enabled, if not is is returned by reading 
  // it from the test prog object.
  //----------------------------------------------------------------------------
  static EVP_IDLookupTable* GetIdGWIDTable();


#if defined(STAND_ALONE)
   static void SetIdGWIDTable( EVP_IDLookupTable* id_gwids);
#endif // defined(STAND_ALONE) 
private:

  friend class EVP_IDLookupTable;
  friend class EVP_IDLookupTest;

  //===================================================================================
  // The following data members are used to cache time critical data of the
  // LookupTable in virtual memory. This caching is being done to speed up pattern
  // compile time (it is only enabled when patterns are being compiled.
  //===================================================================================


  static int              cache_enabled;
  static EVP_IDLookupTable* gwid_lookup_table;

  //===================================================================================
  // This data member is used by the compiler to see if the GWID 
  // is attached to a scan vector.
  //===================================================================================
  static int                attached_to_scan_vector;  

};


#ifdef EVP_DO_EVP_IdGWID_INLINES

inline EVP_IdGWID::EVP_IdGWID(): EVP_BaseID() {}
inline EVP_IdGWID::EVP_IdGWID(int idgwid_value) : EVP_BaseID(idgwid_value) {}
inline EVP_IdGWID::EVP_IdGWID(int index,  EVP_ID_Type id_type) : EVP_BaseID(index, id_type) {
//TODO: implement copy constructor
inline EVP_IdGWID::EVP_IdGWID(const EVP_IdGWID& obj): EVP_BaseID(obj) {}
inline EVP_IdGWID::EVP_IdGWID(const EVP_BaseID& base_obj): EVP_BaseID(base_obj) {}


#if defined(STAND_ALONE)
inline EVP_IDLookupTable* EVP_IdGWID::GetIdGWIDTable()
{  
  
  return EVP_IdGWID::gwid_lookup_table; 
  
}

inline void EVP_IdGWID::SetIdGWIDTable(EVP_IDLookupTable* idgwids) 
{ 
     EVP_IdGWID::gwid_lookup_table = idgwids;
}
#else
inline EVP_IDLookupTable* EVP_IdGWID::GetIdGWIDTable()
{  
  if (cache_enabled)
    {
	  return EVP_IdGWID::gwid_lookup_table;
    }
  else
    return GetIdGWIDTableTestProg(); 
}

#endif // defined(STAND_ALONE)

#endif //EVP_DO_EVP_IdGWID_INLINES



//==============================================================================
// 
//==============================================================================
class EVP_AliasGroupID : public EVP_BaseID {
public:

  //=============================================================================
  // Normal Mode AliasGroupID Constructors
  //=============================================================================

  // ---------------------------------------------------------------------------
  // Default EVP_AliasGroup_ID constructor (create invalid EVP_AliasGroupID)
  // ---------------------------------------------------------------------------
  EVP_AliasGroupID();

  // ---------------------------------------------------------------------------
  // Create an AliasGroupID based on the ID value that represents that 
  // AliasGroupID. 
  // ---------------------------------------------------------------------------
  EVP_AliasGroupID(int aliasgrpid_value);

  // ---------------------------------------------------------------------------
  // Creates a AliasGroupId for the specified string representing a waveform
  // alias group. This method checks to see if this string already exist in 
  // the AliastGroup table, if it does it will return the id, if not the data 
  // will be submited to the table and a new id will be created. 
  // ---------------------------------------------------------------------------
  EVP_AliasGroupID(const char *alias_group);

  // ---------------------------------------------------------------------------
  // Copy constructor, create a EVP_AliasGroupID from another one.
  // ---------------------------------------------------------------------------
  EVP_AliasGroupID(const EVP_AliasGroupID& obj);

  // ---------------------------------------------------------------------------
  // Create and EVP_AliasGroupID from an EVP_BaseID
  // ---------------------------------------------------------------------------
  EVP_AliasGroupID(const EVP_BaseID& base_obj);

  // ---------------------------------------------------------------------------
  // Destructs the EVP_AliasGroupID object (just removes the memory used by the ID,
  // does not affect the contents of the EVP_IDLookupData, or the EVP_IDLookupTable.
  // ---------------------------------------------------------------------------
  ~EVP_AliasGroupID();

  // ---------------------------------------------------------------------------
  // Returns the contents of the data that was stored in this aliasgrpid..
  // ---------------------------------------------------------------------------
  const char * GetData (int &data_size) const;

  //----------------------------------------------------------------------------
  // Decrement usage count but don't delete the object.  Return new usage value.
  //----------------------------------------------------------------------------
  int  DecUsage(int usage = 1);

  //=============================================================================
  // Normal Mode Access methods
  //=============================================================================

  // ---------------------------------------------------------------------------
  // Returns the Alias group string that is represented by this aliasgrpid.
  // ---------------------------------------------------------------------------
  const char* GetAliasGroup() const;

  //===================================================================================
  // The following methods are used to access cached data for the lookup table.
  // This caching is being done to speed up pattern compile time (it is only enabled 
  // when patterns are being compiled.
  //===================================================================================

#if !defined(STAND_ALONE)

  //----------------------------------------------------------------------------
  // DisableCache (disable caching the LookupTable pointer
  //----------------------------------------------------------------------------
  static void DisableCache();

  //----------------------------------------------------------------------------
  // Clears cache data structres, does not delete just sets them to NULL. This
  // is used by the signal handler for Ev_exec and patternTool, to make sure
  // a secondary crash does not occure.
  //----------------------------------------------------------------------------
  static void ClearCache();

  //----------------------------------------------------------------------------
  // Returns a pointer to the current (normal mode) lookup table by reading
  // it from the test prog object.
  //----------------------------------------------------------------------------
  static EVP_IDLookupTable* GetAliasGroupIDTableTestProg();

  //=============================================================================
  // General Access methods
  //=============================================================================

  // ---------------------------------------------------------------------------
  //  Display the contents of the AliasGroupID
  // ---------------------------------------------------------------------------
  void DebugDump(FILE* file, int indent) const;

#endif  // !defined(STAND_ALONE)

  //----------------------------------------------------------------------------
  // Returns a pointer to the current (normal mode) lookup table. This pointer
  // is returned from the cached copy, if caching is enabled, if not is is
  // returned by reading it from the test prog object.
  //----------------------------------------------------------------------------
  static EVP_IDLookupTable* GetAliasGroupIDTable();

#if defined(STAND_ALONE)
   static void SetAliasGroupIdTable( EVP_IDLookupTable* aliasgrpids);
#endif // defined(STAND_ALONE) 

private:

  friend class EVP_IDLookupTable;
  friend class EVP_IDLookupTest;

  //===================================================================================
  // The following data members are used to cache time critical data of the
  // LookupTable in virutal memory. This caching is being done to speed up pattern
  // compile time (it is only enabled when patterns are being compiled.
  //===================================================================================

  static int              cache_enabled;
  static EVP_IDLookupTable* lookup_table;


public:
  // ---------------------------------------------------------------------------
  // DO NOT USE, this is only used by internal code Pattern/WaveformCompiler
  //
  // Create an EVP_AliasGroupID from a integer that represents the index in the 
  // EVP_IDLookupTable.
  // ---------------------------------------------------------------------------
  EVP_AliasGroupID(int index,  EVP_ID_Type id_type);

};


#if !defined(STAND_ALONE)
inline void EVP_AliasGroupID::ClearCache()
{ DisableCache(); }
#endif

//==============================================================================
// 
//==============================================================================
class EVP_PSELId : public EVP_BaseID {
public:
    // Default constructor
    EVP_PSELId();
    // Constructor with the content
    EVP_PSELId(const int *selects, int num_selects);
    // Constructor with the content
    EVP_PSELId(const std::vector<int>& selects);
    // Constructor base of the full ID (index and type encoded)
    EVP_PSELId(int id_value);
    // Construct based of the index and type
    EVP_PSELId(int index, EVP_ID_Type type);
    // Destructor
    ~EVP_PSELId();

    // Get the data based of specified pin
    UTL::PatSelField GetData(int pin) const;
    std::vector<int> GetData() const;

#if !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode

    // cache control
    static bool isCacheEnabled() { return m_cacheEnabled; }

    void DebugDump(FILE *fp, int indent) const;
#endif // !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode

    //----------------------------------------------------------------------------
    // Returns a pointer to the lookup table. This pointer is returned from
    // the cached copy, if caching is enabled, if not is is returned by reading
    // it from the test prog object.
    //----------------------------------------------------------------------------
    static EVP_IDLookupTable* GetPSelTable();

    friend class EVP_IDLookupTable;

#if defined(STAND_ALONE)
    static void SetPSelIdTable(EVP_IDLookupTable* id_psels);
#endif // defined(STAND_ALONE)

private:
    static bool m_cacheEnabled;
    static EVP_IDLookupTable* m_patSelLookupTable;
};


#ifdef EVP_DO_EVP_AliasGroupID_INLINES
inline EVP_AliasGroupID::EVP_AliasGroupID(): EVP_BaseID() {}
inline EVP_AliasGroupID::EVP_AliasGroupID(int aliasgrpid_value) : EVP_BaseID(aliasgrpid_value) {}
inline EVP_AliasGroupID::EVP_AliasGroupID(int index,  EVP_ID_Type id_type) : EVP_BaseID(index, id_type) {}
inline EVP_AliasGroupID::EVP_AliasGroupID(const EVP_AliasGroupID& obj): EVP_BaseID(obj) {}
inline EVP_AliasGroupID::EVP_AliasGroupID(const EVP_BaseID& base_obj): EVP_BaseID(base_obj) {}


#if defined(STAND_ALONE)
inline EVP_IDLookupTable* EVP_AliasGroupID::GetAliasGroupIDTable()
{  return EVP_AliasGroupID::lookup_table ; }


inline void EVP_AliasGroupID::SetAliasGroupIdTable(EVP_IDLookupTable* aliasgrpids) 
{ 
     EVP_AliasGroupID::lookup_table = aliasgrpids;
}

#else

inline EVP_IDLookupTable* EVP_AliasGroupID::GetAliasGroupIDTable()
{  return (cache_enabled) ? EVP_AliasGroupID::lookup_table : GetAliasGroupIDTableTestProg(); }

#endif // defined(STAND_ALONE)
#endif // EVP_DO_EVP_AliasGroupID_INLINES

//==============================================================================
// 
//==============================================================================
class EVP_IdDir : public EVP_BaseID {
public:
    // Default constructor
    EVP_IdDir();
    // Construct with the content
    EVP_IdDir(int keepAlive, int *ids, int num_ids);
    // Constructor with the content (keepAlive flag is the last entry in selects)
    EVP_IdDir(const std::vector<int>& selects);
    // Construct with the contents and type
    //EVP_IdDir(EVP_ID_Type id_Type, const int *ids, int num_ids);
    // Construct based off the full ID (index and type encoded)
    EVP_IdDir(int id_value);
    // Construct based of the index and type
    EVP_IdDir(int index, EVP_ID_Type type);
    // Destructor
    ~EVP_IdDir();


    // Get the data based off specified pin
    int GetData(int pin) const;
    // Returns an vector of integers for the current DirId.
    // NOTE: The last element in this array is set for keep alive.
    std::vector<int> GetData() const;

#if !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode
    static bool isCacheEnabled() { return cache_enabled; }

    void DebugDump(FILE *fp, int indent) const;
#endif // !defined(STAND_ALONE)

    //----------------------------------------------------------------------------
    // Returns a pointer to the current (normal mode) lookup table. This pointer
    // is returned from the cached copy, if caching is enabled, if not is is
    // returned by reading it from the test prog object.
    //----------------------------------------------------------------------------
    static EVP_IDLookupTable* GetIdDirTable();

#if defined(STAND_ALONE)
    static void SetIdDirTable( EVP_IDLookupTable* IdDirs);
#endif // defined(STAND_ALONE) 
private:
    static bool              cache_enabled;
    static EVP_IDLookupTable* IdDir_lookup_table;

    // Copy constructor
    EVP_IdDir(const EVP_IdDir& obj);

    // equal operator
    EVP_IdDir& operator=(const EVP_IdDir& obj);
};

#if defined(EVP_DO_EVP_IdDir_INLINES)

inline EVP_IdDir::EVP_IdDir(): EVP_BaseID() {}
inline EVP_IdDir::EVP_IdDir(EVP_ID_Type id_type, int idgroup_value) : EVP_BaseID(idgroup_value, id_type) {}
inline EVP_IdDir::EVP_IdDir(const EVP_IdDir& obj): EVP_BaseID(obj) {}

#endif // defined(EVP_DO_EVP_IdDir_INLINES)

//==============================================================================
// class EVP_DomainGWID - Domain Global Waveform Identifier
//==============================================================================
class EVP_DomainGWID : public EVP_BaseID {
public:
    // Default constructor
    EVP_DomainGWID();
    // Constructor with the content
    EVP_DomainGWID(const int *ids, int num_ids);
    // Constructor with the content
    EVP_DomainGWID(const std::vector<unsigned int>& data);
    // Constructor base of the full ID (index and type encoded)
    EVP_DomainGWID(int id_value);
    // Construct based of the index and type
    EVP_DomainGWID(int index, EVP_ID_Type type);
    // Destructor
    ~EVP_DomainGWID();

    // Get the data based of specified digital slice.
    // The return vector contains data ratio number of Gwids for the given slice.
    // Returns an empty vector, if failed to find the slice or domain id is invalid.
    std::vector<unsigned int> GetGwids(const UTLDigitalSlice& slice) const;
    // Get all the data across all slices
    std::vector<unsigned int> GetData() const;

    // APIs to convert between local and global id for data save/load
    static bool ConvertGlobalIdToLocalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIdToDomainIndex);
    static bool ConvertLocalIdToGlobalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIndexToDomainId);

#if !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode

    // cache control
    static void DisableCache();

#endif // !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode

    void DebugDump(FILE *fp, int indent) const;

    //----------------------------------------------------------------------------
    // Returns a pointer to the lookup table. This pointer is returned from
    // the cached copy, if caching is enabled, if not is is returned by reading
    // it from the test prog object.
    //----------------------------------------------------------------------------
    static EVP_IDLookupTable* GetIdLookupTable();

#if defined(STAND_ALONE)
    static void SetIdLookupTable(EVP_IDLookupTable* id_table);
#endif // defined(STAND_ALONE)

private:
    static bool m_CacheEnabled;
    static EVP_IDLookupTable* m_IdLookupTable;
}; // class EVP_DomainGWID


//==============================================================================
// class EVP_DomainPSelId - Domain Pattern Select Identifier
//==============================================================================
class EVP_DomainPSelId : public EVP_BaseID {
public:
    // Default constructor
    EVP_DomainPSelId();
    // Constructor with the content
    EVP_DomainPSelId(const int *ids, int num_ids);
    // Constructor with the content
    EVP_DomainPSelId(const std::vector<unsigned int>& data);
    // Constructor base of the full ID (index and type encoded)
    EVP_DomainPSelId(int id_value);
    // Construct based of the index and type
    EVP_DomainPSelId(int index, EVP_ID_Type type);
    // Destructor
    ~EVP_DomainPSelId();

    // Get the data based of specified digital slice.
    // The return vector contains data ratio number of Gwids for the given slice.
    // Returns an empty vector, if failed to find the slice or domain id is invalid.
    std::vector<unsigned int> GetPSelIds(const UTLDigitalSlice& slice) const;
    // Get all the data across all slices
    std::vector<unsigned int> GetData() const;

    // APIs to convert between local and global id for data save/load
    static bool ConvertGlobalIdToLocalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIdToDomainIndex);
    static bool ConvertLocalIdToGlobalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIndexToDomainId);

#if !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode


#endif // !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode

    void DebugDump(FILE *fp, int indent) const;

    //----------------------------------------------------------------------------
    // Returns a pointer to the lookup table. This pointer is returned from
    // the cached copy, if caching is enabled, if not is is returned by reading
    // it from the test prog object.
    //----------------------------------------------------------------------------
    static EVP_IDLookupTable* GetIdLookupTable();

#if defined(STAND_ALONE)
    static void SetIdLookupTable(EVP_IDLookupTable* id_table);
#endif // defined(STAND_ALONE)

private:
    static bool m_CacheEnabled;
    static EVP_IDLookupTable* m_IdLookupTable;
}; // class EVP_DomainPSelId

//==============================================================================
// class EVP_DomainDirId - Domain Direction Identifier
//==============================================================================
class EVP_DomainDirId : public EVP_BaseID {
public:
    // Default constructor
    EVP_DomainDirId();
    // Constructor with the content
    EVP_DomainDirId(const int *ids, int num_ids);
    // Constructor with the content
    EVP_DomainDirId(const std::vector<unsigned int>& data);
    // Constructor base of the full ID (index and type encoded)
    EVP_DomainDirId(int id_value);
    // Construct based of the index and type
    EVP_DomainDirId(int index, EVP_ID_Type type);
    // Destructor
    ~EVP_DomainDirId();

    // Get the data based of specified digital slice.
    // The return vector contains data ratio number of Gwids for the given slice.
    // Returns an empty vector, if failed to find the slice or domain id is invalid.
    std::vector<unsigned int> GetDirIds(const UTLDigitalSlice& slice) const;
    // Get all the data across all slices
    std::vector<unsigned int> GetData() const;

    // APIs to convert between local and global id for data save/load
    static bool ConvertGlobalIdToLocalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIdToDomainIndex);
    static bool ConvertLocalIdToGlobalId(std::vector<unsigned int>& data, const EVP_PerSliceIdSupport* base_id_support, const std::vector<int>& domainIndexToDomainId);

    void DebugDump(FILE *fp, int indent) const;

    //----------------------------------------------------------------------------
    // Returns a pointer to the lookup table. This pointer is returned from
    // the cached copy, if caching is enabled, if not is is returned by reading
    // it from the test prog object.
    //----------------------------------------------------------------------------
    static EVP_IDLookupTable* GetIdLookupTable();

#if defined(STAND_ALONE)
    static void SetIdLookupTable(EVP_IDLookupTable* id_table);
#endif // defined(STAND_ALONE)

private:
    static bool m_CacheEnabled;
    static EVP_IDLookupTable* m_IdLookupTable;
}; // class EVP_DomainDirId


#if !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode


//==============================================================================
// class EVP_DomainId - DomainId
//==============================================================================
class EVP_DomainId : public EVP_BaseID {
public:
    // Default constructor
    EVP_DomainId();
    // Constructor base of the full ID (index and type encoded)
    EVP_DomainId(int id_value);
    // Construct based of the index and type
    EVP_DomainId(int index, EVP_ID_Type type);
    // Destructor
    ~EVP_DomainId();

    // Constructor with the content
    EVP_DomainId(int domain_name_id, int cpgid);

    // special Constructor with the content and lookup table used
    // when domainid is being created during constrution of TestProg_Stage2
    EVP_DomainId(int domain_name_id, int cpgid, EVP_IDLookupTable* domainid_lookup_table);

    // ---------------------------------------------------------------------------
    // Returns the contents of the data that was stored in this DomainId (the domain_name_id,
    // and the cpgid.
    // ---------------------------------------------------------------------------
    void GetData (int& domain_name_id, EV_Cpgid& cpgid) const;


    // ---------------------------------------------------------------------------
    // Returns the DomainName that this Id represents.
    // ---------------------------------------------------------------------------
    const char* GetDomainName() const;


    void DebugDump(FILE *fp, int indent) const;

    //----------------------------------------------------------------------------
    // Returns a pointer to the lookup table. 
    //----------------------------------------------------------------------------
    static EVP_IDLookupTable* GetIdLookupTable();

};

#endif // !defined(STAND_ALONE)  // caching is always enabled for STAND_ALONE mode

#endif // #ifndef EVP_IDLOOKUP_HXX









