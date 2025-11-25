//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: NewPatternMap.hxx
// Created: Apr 18, 2003
//
// Description: This file defines the PatternMap object. This object contains
//              a list of pattern objects, and the evo/epf files that are 
//              bound to these patterns. The pattern map allows the user to
//              dynamically bind pattern binarys (epfs) to a pattern name
//              and pattern group. The pattern map can inherit the contents
//              of other pattern maps. Each pattern map row can contains one
//              uno/upf file to be mapped to the pattern object for the row.
//

#ifndef NEWPATTERNMAP_HXX
#define NEWPATTERNMAP_HXX

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#ifndef EXPR_HXX
#include <expr.hxx>
#endif

#ifndef SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

#ifndef FLATARRAY_HXX
#include <FlatArray.hxx>
#endif

#ifndef MTP_ENDIAN
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>
#endif

#include <pointer_typedefs.hxx>
#include <array_typedefs.hxx>
#include <Cpgid.hxx>

const char DEFAULT_PATTERN_MAP_NAME[] = "DefaultPatternMap";

// Maximum allowable length for an error message processed via the 
// DisplayError method. This corresponds to the maximum length allowed by
// tr_error_handler, defined in /vobs/src/primitives/tr_error_handler.cxx,
// line 135 as: #define BODY_TXT_SIZE 0x2000.
const int MAX_ERR_LEN = 0x2000;


// These flags are used for the PatternMap object and the PatternMapRow
// objects. They are used to provide information to make the dirty system
// be as efficient as possible.
enum PatternMapFlags {
  EVP_PMapFlagsClear = 0,       // the pattern map is update to date and does not contain expressions
  EVP_PMapContainsExprs = 0x1,  // PatternMap/PatternMapRow contains expressions
  EVP_PMapRowDirty = 0x2,       // PatternMapRow is dirty because of a user change from the tool
  EVP_PMapRowExprDirty = 0x4,   // PatternMapRow is dirty because of an expression change.
  EVP_PMapObjDirty = 0x10,      // PatternMap object is dirty
  EVP_PMapRemoveRow = 0x20,     // If Set Row will not be loaded to HW
  EVP_PMapBadDspRef = 0x40,     // PatternMapRow indicates problems with pattern due to DSP Conflicts
};

enum EVP_PMSegEntryType {
  EVP_PMFileName = 0,
  EVP_PMEvoPath  = 1,
  EVP_PMEpfPath  = 2,
  EVP_PMEntrysPerRow
};


union PMExprId {
  int32 all;
  struct {
    BITFIELD2(
      unsigned32 contains_expr:1,
      signed int data:31
    )
  } parts;
};


// Dirty bits for PatternMapRows
enum EVP_PMRowDirtyFlags {
    EVP_PMRowDirty = 0x1,
    EVP_PMRowFileNameDirty = 0x2,
    EVP_PMRowSrcPathDirty  = 0x4,
    EVP_PMRowBinaryPathDirty  = 0x8,
    EVP_PMRowDirtyMask = (EVP_PMRowFileNameDirty | EVP_PMRowSrcPathDirty | EVP_PMRowBinaryPathDirty),
    EVP_PMRowBindDirtyMask = (EVP_PMRowFileNameDirty | EVP_PMRowSrcPathDirty | EVP_PMRowBinaryPathDirty),
    EVP_PMRowExpr = 0x10,
    EVP_PMRowFileNameExpr  = 0x20,
    EVP_PMRowSrcPathExpr   = 0x40,
    EVP_PMRowBinaryPathExpr   = 0x80,
    EVP_PMRowEntryExpr  = (EVP_PMRowFileNameExpr | EVP_PMRowSrcPathExpr | EVP_PMRowBinaryPathExpr),
    EVP_PMRowCheckFileErr  = 0x100,
    EVP_PMRowDislayedErr   = 0x200,
    EVP_PMRowSaveRequest   = 0x400,
    EVP_PMRowDislayedBindErr  = 0x800,
    EVP_PMRowDislayedCorruptFileErr = 0x1000,
    EVP_PMRowHide  = 0x2000,
    EVP_PMRowTemporary = 0x4000,
    EVP_PMRowDSPConflict = 0x8000
};


enum EVP_PMMapDirtyFlags {
  EVP_PMMapDefSrcPathDirty = 0x1,
  EVP_PMMapDefBinaryPathDirty = 0x2,
  EVP_PMMapDefPathsDirty = (EVP_PMMapDefSrcPathDirty | EVP_PMMapDefBinaryPathDirty),
  EVP_PMMapDefaultsDirty = (EVP_PMMapDefPathsDirty),
  EVP_PMMapRowsDirty = 0x4,
  EVP_PMMapDirty = (EVP_PMMapRowsDirty | EVP_PMMapDefaultsDirty),
  EVP_PMMapRowsExpr =0x8
};

enum pmFields {
    PM_NAME,
    PM_FILE_NAME,
    PM_SOURCE_PATH,
    PM_CACHE_PATH
};


class EVO_PatternMap;

//=============================================================================
// This class contains a String/Expr that is used as an entry in the PatternMap 
// object.  The PMExprId is a unique id for the pattern map that is
// used to create the named expression, by using this id, the pattern map can
// create/recreate the expression to get the changes that occured.
//=============================================================================
class PMExpr {

public:

  //------------------------------------------------------------
  // Default Contructor, id contains SHMNULL.
  //------------------------------------------------------------
  PMExpr();

  //------------------------------------------------------------
  // creates an PMExprString object which contains a string.
  //------------------------------------------------------------
  PMExpr(const char*);

  //------------------------------------------------------------
  // creates an PMExprString object which contains a exprid.
  //------------------------------------------------------------
  PMExpr(int exprid);

  //------------------------------------------------------------
  // Removes the shared memory allocated by this method.
  //------------------------------------------------------------
  ~PMExpr();

  //------------------------------------------------------------
  // Returns the ExprId contained in the object. This method will
  // return -1 if the object contains a String instead of an exprid.
  //------------------------------------------------------------
  int GetExprId() const;

  //------------------------------------------------------------
  // Return the string contained in the object. This will return
  // NULL if the string contains and ExprId.
  //------------------------------------------------------------
  const char* GetString() const;

  //------------------------------------------------------------
  // Modify the contents of the string contain in the object.
  //------------------------------------------------------------
  void ChangeString(const char* string);

  //------------------------------------------------------------
  // Sets the ExprId for the PMExprString object. This sets the
  // first char to Expr type, then the next 4 bytes to the specified
  // epxrid.
  //------------------------------------------------------------
  void SetExprId(int exprid);

//------------------------------------------------------------
  // Returns last value of resolved expression
  //------------------------------------------------------------
  const char* GetLastExprValue() const; 

  //------------------------------------------------------------
  // Sets last value of resolved expressio
  //------------------------------------------------------------
  void SetLastExprValue(const char* string);

private:
  sm_chrptr string;
  PMExprId  exprid;
};




//=============================================================================
// This object contains the FileName, Source and Binary Path for alternate
// versions of the pattern. This is used for PatternCompile when expressions
// are used in the PatternMap entries. The sub rows are used to get the list
// of all the pattern that need to be compiled.
//=============================================================================
class PatternMapSubRow {
public:
  //------------------------------------------------------------
  //------------------------------------------------------------
  PatternMapSubRow();

  //------------------------------------------------------------
  //------------------------------------------------------------
  ~PatternMapSubRow();


  //------------------------------------------------------------
  // Returns a string for the specified entry type. Valid entries
  // are EVP_PMFileName, EVP_PMEvoPath and EVP_PMEpfPath, other
  // entry types will cause NULL to be returned.
  //------------------------------------------------------------
  const char* GetEntryString(EVP_PMSegEntryType entry_type) const;

  //------------------------------------------------------------
  // Change the FileName, EvoPath or EpfPath entries to the
  // specified string. This method modifys the string and
  // sets the ContainsExpr and Dirty flags appropriately.
  //------------------------------------------------------------
  void ChangeEntryString(EVP_PMSegEntryType entry_type, const char* entry_string);

private:
      sm_chrptr FileName;
      sm_chrptr SrcPath;
      sm_chrptr BinaryPath;

};











//=============================================================================
// This object contains all the data needed to create one TIPattern object.
// It also contains some data members used for the dirty system.
//=============================================================================
class PatternMapRow : public BaseSharedObject {
public:
private:
  //------------------------------------------------------------
  // Create a new PatternMapRow object. Sets the PatternName.
  //------------------------------------------------------------
  PatternMapRow(EVO_PatternMap* parent,
		const char* patname, 
		const EVO_PatSetup* pat_setup);

  //------------------------------------------------------------
  // Copy Constructor (clone a PatternMap row object);
  //------------------------------------------------------------
  PatternMapRow(EVO_PatternMap* parent, int row_index, const PatternMapRow& source_obj);

  //------------------------------------------------------------
  // Destructor - Deallocates shared memory used by this object.
  //------------------------------------------------------------
  ~PatternMapRow();

  //**************************************************************************
  // PatternMapRow Access methods
  //**************************************************************************

  //------------------------------------------------------------
  // Return a pointer to the parent pattern map object
  //------------------------------------------------------------
  EVO_PatternMap* GetParentPatternMap() const;

  // Return the pattern setup object associated with this row
  const EVO_PatSetup* GetPatSetup() const;
  //------------------------------------------------------------
  // Returns the PatternName for this row.
  //------------------------------------------------------------
  const char* GetPatternName() const { return PatternName.GetString(); }

  //------------------------------------------------------------
  // Modify the name of the PatternObject for this row.
  //------------------------------------------------------------
  void ChangePatternName(const char* patname) { PatternName.SetString(patname, BASE_SHMINFO); }

  //------------------------------------------------------------
  // Sets the specified flags
  //------------------------------------------------------------
  void SetFlags(int16 flags) { RowFlags |= flags; }
  
  //------------------------------------------------------------
  // Resets the specified flags
  //------------------------------------------------------------
  void ResetFlags (int16 flags) { RowFlags &= (~flags); }
  
  //------------------------------------------------------------
  // Returns TRUE if any of the specified flags are set.
  //------------------------------------------------------------
  boolean FlagSet (int16 flags) const { return ((RowFlags & flags) != 0); }

  //------------------------------------------------------------
  // Returns TRUE if the row is hidden
  //------------------------------------------------------------
  int RowHidden() const { return Hide; }

  //------------------------------------------------------------
  // Hides the row from the pattern map display
  //------------------------------------------------------------
  void HideRow() { Hide = true; }

  //------------------------------------------------------------
  // Clears the Hide flag for this row.
  //------------------------------------------------------------
  void UnhideRow() { Hide = false; }

  //------------------------------------------------------------
  // Get the specified row entry. If the entry is a string the 
  // return value will be NULL and the string will be returned via
  // the string data member, otherwise a pointer to the expression
  // is returned.
  //------------------------------------------------------------
  Expr* GetEntry(EVP_PMSegEntryType entry_type, 
		 const char*& string) const;


  //------------------------------------------------------------
  // Change the FileName, EvoPath or EpfPath entries to the
  // specified string. This method modifys the string and
  // sets the ContainsExpr and Dirty flags appropriately.
  //------------------------------------------------------------
  void ChangeEntryString(EVP_PMSegEntryType entry_type, const char* entry_string);

  //------------------------------------------------------------
  // Set/Change the row entry to the entry_string. The
  // entry string can contain a string or and expression. The
  // Row object is modified and the appropriate dirty/contains
  // expr flags are set.
  //------------------------------------------------------------
  void ChangeEntry(EVP_PMSegEntryType entry_type, 
		   const char* entry_string, 
		   int row_index);


  //-------------------------------------------------------------
  // Returns true if any of the entry expression have an actual
  // expression, and not just a simple string
  //-------------------------------------------------------------
  bool EntryContainsExpr();


  //**************************************************************************
  // PatternMapRow Edit methods
  //**************************************************************************


  //------------------------------------------------------------
  // Returns a pointer for the resolved pattern of this row.
  //------------------------------------------------------------
  EVO_TIPattern* GetResolvedPattern() const;

  //------------------------------------------------------------
  // Set the pointer for the resolved pattern for this row.
  //------------------------------------------------------------
    void SetResolvedPattern(EVO_TIPattern* resolvedpat, bool add_anc);

  //------------------------------------------------------------
  // Set/clear the dirty flag for the specified entry.
  // Used to set a dirty/clear after an expression changes
  //------------------------------------------------------------
  void UpdateRowDirtyFlags(int entry_type, boolean set_flag,
			   int clearing_all);


  //------------------------------------------------------------
  // Returns TRUE if the string contains and Expression. Checks
  // to see if the string contains a '(' or ' , if it does the
  // string will be stored as an expression.
  //------------------------------------------------------------
  static boolean StrContainsExpr(const char* strexpr);

  //-------------------------------------------------------------------------------------------------
  // Print out debug information about the PatternMapRow class
  //-------------------------------------------------------------------------------------------------
  void DebugDumpL(FILE *file = stderr, 
		 unsigned int indent =0) const; 


  
  const UNO_AliasMap *GetPinAliasMap (EV_Pgid pin) const;


  //**************************************************************************
  // PatternMap SubRow methods
  //**************************************************************************

  //------------------------------------------------------------
  // Returns a pointer to the specified SubRow
  //------------------------------------------------------------
  PatternMapSubRow* GetSubRow(int sub_row_index) const;
    
  //------------------------------------------------------------
  // Add an Empty SubRow at the specified index. If the index
  // is -1, the SubRow will be apended to the end of the list.
  // The return value is the index where the SubRow was created.
  //------------------------------------------------------------
  int InsertSubRow(int sub_row_index);

  //------------------------------------------------------------
  // Remove the specified SubRow form the row.
  //------------------------------------------------------------
  void DeleteSubRow(int sub_row_index);


  //------------------------------------------------------------
  // Returns the number of SubRows in this row.
  //------------------------------------------------------------
    int GetNumSubRows() const { return SubRows.LargestDefined() +1;}

  //------------------------------------------------------------
  // Get the specified SubRow entry. 
  //------------------------------------------------------------
  const char* GetSubRowEntry(EVP_PMSegEntryType entry_type, 
			     int sub_row_index) const;

  //------------------------------------------------------------
  // Set/Change the SubRow entry to the entry_string. 
  //------------------------------------------------------------
  void ChangeSubRowEntry(EVP_PMSegEntryType entry_type, 
			 const char* entry_string, 
			 int sub_row_index);

 //------------------------------------------------------------
  // Checks for a change in the resolved expression in the segments. 
  // Needed to resolve during EXPR_PROC_EXEC mode of the Expression Processor. 
  // This routine will get the value of each expression and compare it to its previous
  // value and will return true if it does not resolve to the same string.
  //------------------------------------------------------------
  bool CheckForExprValueChange();

private:
  EVO_PatternMapPtr Parent;        // Pointer to the Parent PatternMap object
  SharedString      PatternName;   // Name of the Pattern object contained in this row.
  EVO_PatSetupPtr   PatSetup;      // PatternSetup including this pattern
  EVO_TIPatternPtr  ResolvedPat;   // Pointer to the resolved patternlv object used to check for changes
  PMExpr            FileName;      // File name of epf/evo files
  PMExpr            EvoPath;       // Path to the evo file
  PMExpr            EpfPath;       // Path to the epf file.

  int16             RowFlags;      // Remove Flag, Dirty Flags and Content type.
  bool              Hide;          // true -> hide row
  FlatArray         SubRows;       // Array of pattern paths for alternate vesions of the pattern to compile.


friend class EVA_PatternMap;
friend class EVO_PatternMap;
friend class EV_PatternListRow;

  const EVO_TIPattern *GetPatternObject () const;
  //------------------------------------------------------------
  // Set/Change a  entry to the string specified.
  // Used by ObjectProcessor to create PatternMap.
  //------------------------------------------------------------
  void SetEntryString(EVP_PMSegEntryType entry_type,
			const char* entry_string);

  //------------------------------------------------------------
  // Create the expression object for the specified entry_type
  // and exprid.
  //------------------------------------------------------------
  Expr* CreateExpr(int exprid) const;

  //------------------------------------------------------------
  // Returns the ExprId for the specified entry type. This ExprId 
  // is used by the PatternMap object to create a named Expr so 
  // PatternMap can check for changes or return the value to the 
  // calling program.
  //------------------------------------------------------------
  int GetEntryExprId(EVP_PMSegEntryType entry_type) const;

  //------------------------------------------------------------
  // Change the FileName, EvoPath, or EpfPath entries 
  // ExprId for the specified entry type. The exprid is used
  // to create a named expression.
  //------------------------------------------------------------
  void ChangeEntryExprId(EVP_PMSegEntryType entry_type, int exprid);

};
   









































//------------------------------------------------------------
// This object dynamically maps pattern objects to one or
// more pattern files using the specified pattern group.
//------------------------------------------------------------
class EVO_PatternMap : public BaseSymbol {
public:

  //------------------------------------------------------------
  // Returns the row index for the specified pattern name. If
  // the pattern does not exist in the PatternMap -1 is returned.
  //------------------------------------------------------------
  int FindPattern(const char* patname) const;

  //
  // Get the pattern setup object associated with the row
  const EVO_PatSetup* GetPatSetup(int row) const;

  //------------------------------------------------------------
  // Sets the specified flags
  //------------------------------------------------------------
  void SetFlags(int8 flags) { PatternMapFlags |= flags; }

  //------------------------------------------------------------
  // Resets the specified flags
  //------------------------------------------------------------
  void ResetFlags (int8 flags) { PatternMapFlags &= (~flags); }

  //------------------------------------------------------------
  // Returns TRUE if any of the specified flags are set.
  //------------------------------------------------------------
  boolean FlagSet (int8 flags) { return ((PatternMapFlags & flags) != 0); }

private:
  //------------------------------------------------------------
  // Constructor to create a Named Pattern Map object.
  //------------------------------------------------------------
  EVO_PatternMap(const char* name=NULL);

  //------------------------------------------------------------
  // Copy Constructor,  Clone another pattern map
  //------------------------------------------------------------
  EVO_PatternMap(const char* new_name, const EVO_PatternMap& source_map);

  //------------------------------------------------------------
  // Destructor.
  //------------------------------------------------------------
  ~EVO_PatternMap();



  //**************************************************************************
  // PatternMap Access methods
  //**************************************************************************

  //------------------------------------------------------------
  // Returns the default PatternGroup name for the object.
  //------------------------------------------------------------
  const char* GetDefaultPatternGroup() const;

  //------------------------------------------------------------
  // Returns the number of rows in the PatternMap object. This
  // includes local and inherited rows. Each row can be queried
  // to see if the row is local or inherited.
  //------------------------------------------------------------
  int GetNumRows() const;

  //***************************************************************************
  // PatternMap row access methods
  //***************************************************************************

  //------------------------------------------------------------
  // Returns the PatternName for the specified row.
  //------------------------------------------------------------
  const char* GetPatternName(int row_index) const;


  //**************************************************************************
  // PatternMapRow Access methods
  //**************************************************************************

  //------------------------------------------------------------
  // Get the specified SubRow entry string. 
  //------------------------------------------------------------
  void GetSubRowEntry(EVP_PMSegEntryType entry_type, 
		       const char*& string, 
		       int sub_row_index) const;


  //------------------------------------------------------------
  // Set/Change the SubRow entry to the entry_string. 
  //------------------------------------------------------------
  void ChangeSubRowEntry(EVP_PMSegEntryType entry_type, 
			 const char* entry_string, 
			 int row_index,
			 int sub_row_index);

  //------------------------------------------------------------
  // Returns the number of SubRows contains in the specified row.
  //------------------------------------------------------------
  int GetNumSubRows(int row);

  //------------------------------------------------------------
  // Get the specified row entry. If the entry is a string the 
  // return value will be NULL and the string will be returned via
  // the string data member, otherwise a pointer to the expression
  // is returned.
  //------------------------------------------------------------
  Expr* GetRowEntry(int row_index,
		    EVP_PMSegEntryType entry_type, 
		    const char*& string,
		    int sub_row_index = -1) const;
    
  bool RowEntryContainsExpr (int row_index) const;

  //------------------------------------------------------------
  // Set/Change the row entry to the entry_string. The
  // entry string can contain a string or and expression. The
  // Row object is modified and the appropriate dirty/contains
  // expr flags are set. The return value is the status, 
  // status == 0 is OK, status non zero is an error (row_index does
  //  not point to an existing row). This call can only be used to 
  // modify the contents of an existing row (if creating a new 
  // PatternMap call InsertRow to create the row).
  //------------------------------------------------------------
  int ChangeRowEntry(int row_index,
		     EVP_PMSegEntryType entry_type, 
		     const char* entry_string);



    
  
  //------------------------------------------------------------
  // This method removes the ResolvedPattern at the specified row
  // It also sets the dirty system to force a rebind of this pattern
  //  the next execution. This method is called by the TIPattern destructor.
  //------------------------------------------------------------
    void UnBindPatternObj(int row_index);
  
  
  //***************************************************************************
  // PatternMap Edit methods
  //**************************************************************************

  //------------------------------------------------------------
  // Insert a row at the specified row index the PatternMap object.
  // If row_index == -1, the row will be added to the end of the Object.
  // The row will contain the patern name, and the pattern group initially.
  // The FileName, EvoPath, EpfPath are defaulted to NULL, these fields
  // only need to be set if the default are not setup. Use the 
  // ChangeRowEntry Method to modify the fields of  this row. The 
  // return value of this method  is the row_index for the row that was created.
  //------------------------------------------------------------
  int InsertRow(int row_index, 
		const char* patname, 
		const EVO_PatSetup* pat_setup
		);

  //------------------------------------------------------------
  // Removes the specified row from the PatternMap object.
  //------------------------------------------------------------
  void DeleteRow(int row_index);

  //**************************************************************************
  // PatternMap Runtime methods
  //**************************************************************************

  //------------------------------------------------------------
  // Check the PatternMap object to see if any rows are
  // dirty and need to be rebound. If dirty calls BindPatterns
  // to bind all the dirty PatternMap rows. The final_bind
  // parameter will set a flag that causes error conditions to
  // be rechecked the next execution of BindPatterns. Returns
  // the number of patterns that had errors.
  //------------------------------------------------------------
  int CheckAndBindPatterns(int final_bind);
  int CheckAndBindPatterns(int final_bind, std::string &msg);

  //------------------------------------------------------------
  // Dynamically binds the pattern names to the specifed pattern
  // files / pattern groups. This method creates the TIPattern
  // Object for the each row of the pattern map. The final_bind
  // parameter will set a flag that causes error conditions to
  // be rechecked the next execution, and to bind patterns map
  // entries which contain expressions. Returns the number of 
  // patterns that had errors.
  //------------------------------------------------------------
  int BindPatterns(int final_bind, std::string &msg);

  //------------------------------------------------------------
  // Set EpxrIdToLocation array for the exprid specified, based
  // on the row and entry type for the expression.
  //------------------------------------------------------------
  void SetExprInfo( int exprid, 
		   Expr* expr,
		   int row, 
		   int entry_type);


  //------------------------------------------------------------
  // Return the pointer to the expression, given the exprid.
  //------------------------------------------------------------
  Expr* GetExpr(int exprid) const { return ExprIdToExprPtr[exprid].dref(); }

  //------------------------------------------------------------
  // Return UniqueId used to create named expressions.
  //------------------------------------------------------------
  int GetUniqueExprId() { return UniqueExprId++; }

  //------------------------------------------------------------
  // Call back from the expression when it changes. Used to mark
  // the expression in the PatternMapRow dirty.
  //------------------------------------------------------------
  virtual void SetExprChange__vtl(const EVO_Status &, const Expr *expr=NULL);

  //-------------------------------------------------------------------------------------------------
  // Print out debug information about the PatternMap class
  //-------------------------------------------------------------------------------------------------
  void DebugDumpL(FILE *file = stderr, unsigned int indent =0, const char* selector = NULL) const;
  void DebugDump__vtl(FILE *file = stderr, unsigned int indent =0, const char* selector = NULL) const;

  //------------------------------------------------------------
  // Display error message to the user
  //------------------------------------------------------------
  static int DisplayError(enum Severity severity, 
			  const char *file, 
			  int line, 
			  const char *message, ...);

  //------------------------------------------------------------
  // Save contents of the object to the specified file
  //------------------------------------------------------------
  void Save__vtl(FILE*, int) {};

  //**************************************************************************
  // PatternMap pattern management methods
  //**************************************************************************

  //------------------------------------------------------------
  // Set the dirty flag for the specified entry, row.
  // This will force the pattern at the specified row to 
  // be rebound the next time CheckAndBindPatterns is called.
  //------------------------------------------------------------
  void RequestRemap(int row);

  //------------------------------------------------------------
  // reset the dirty flag for the specified entry, row.
  // This make the pattern map object not do a rebind of the pattern, it
  // will clear all dirty bits for the specified row.
  //------------------------------------------------------------
  void ClearRemapFlag(int row);

  //------------------------------------------------------------
  // clears the dirty flag for all the patterns in the pattern map.
  // After this call no patterns will be rebound the next call
  // the CheckAndBindPatterns.
  //------------------------------------------------------------
  void ClearAllPatternsRemapFlags();

  //------------------------------------------------------------
  // Returns TRUE if a remapping has been requested for this pattern
  // object.
  //------------------------------------------------------------
  boolean RemapRequested(int row) const;

  //------------------------------------------------------------
  // Set dirty if has a newer .upf file
  //------------------------------------------------------------
  void UpdateRemapFlagForTimeStamp(int row);

  const UNO_AliasMap *GetPinAliasMap(EV_Pgid pin) const;
  bool SetPinAliasMap(EV_Pgid pin, UNO_AliasMap *aliasMap);
  std::string GetNamespace();
  EV_Cpgid GetCpgid () const { return Cpgid; }
  bool CheckPatternAliasMap (const EVO_TIPattern* tipat);
  bool RebuildAliasMapsFromPatterns();

  //------------------------------------------------------------
  // Maintain Pattern Burst List
  //------------------------------------------------------------
  void RegisterPatternBurst(const EV_PatternBurst *burst);
  void UnregisterPatternBurst(const EV_PatternBurst *burst);
  EV_PatternBurst* GetPatternBurstByName (const char *burst_name) const;
  int GetNumPatternBursts() const;
  const EV_PatternBurst* GetPatternBurst (int pattern_burst_idx) const;
  const char* GetPatternBurstName(int pattern_burst_idx) const;


//**************************************************************************
// PatternMapSubRow Access methods
//**************************************************************************

  //------------------------------------------------------------
  // Returns the number of SubRows in this row.
  //------------------------------------------------------------
  int GetNumSubRows(int sub_row_index) const;

  //------------------------------------------------------------
  // Add an Empty SubRow at the specified index. If the index
  // is -1, the SubRow will be apended to the end of the list.
  // The return value is the index where the SubRow was created.
  //------------------------------------------------------------
  int InsertSubRow(int row_index, int sub_row_index);

  //------------------------------------------------------------
  // Remove the specified SubRow form the row.
  //------------------------------------------------------------
  void DeleteSubRow(int row_index, int sub_row_index);

 //------------------------------------------------------------
  // Set/Change the SubRow entry to the entry_string.
  // The return value is the status, status == 0 is OK, status 
  // non zero is an error (row_index does  not point to an existing row). 
  // This call can only be used to  modify the contents of an existing row 
  // (if creating a new  PatternMap call InsertRow to create the row).
  //------------------------------------------------------------
  int ChangeSubRowEntry(int row_index,
			EVP_PMSegEntryType entry_type, 
			const char* entry_string, 
			int sub_row_index);


//**************************************************************************
//**************************************************************************
    
protected:

#if !defined(STAND_ALONE)
    virtual void SetAncChange__vtl (BaseStatusObj* descendent, const EVO_Status& des_status, EVO_StatusData* des_data);
#endif // !defined(STAND_ALONE)

//------------------------------

private:
  sm_chrptr  DefaultEvoPath;         
  sm_chrptr  DefaultEpfPath;
  sm_chrptr  CompileTesterType;
  
  EV_Cpgid                    Cpgid;               // id of the PatternGroup object used for this PatternMap
  PatternMapRowArray  Rows;              // Array of shmptrs to PatternMapRow objects
  ExprShallowArray    ExprIdToExprPtr;   // convert exprid to an ExprPtr for that object.
  
  EVO_PatternMapArray BasePatternMaps;      // list of BasePatternMaps this pattern map inherits from
  EVO_PatternMapArray DerivedPatternMaps;   // list of DerivedPatternMaps that are inheried from this map
  int                 UniqueExprId;         // UniqueId used to create named expressions.
  int                 PatternMapFlags;      // Dirty Flags and Content type
  UNO_AliasMapArray   m_aliasMaps;          // Array of AliasMaps indexed by Pgid
  EV_PatternBurstArray PatternBursts;         // Array of pattern bursts
  friend class EVA_PatternMap;
  friend class PatternMapRow;
  friend class PatternMapSubRow;
  friend class EVO_PatSetup;
  friend class EV_PatternList;
  friend class EV_PatternListRow;
  friend class EVO_TIPattern; // PAR UDIG TBD - remove
  friend class ObjectProcess; // PAR UDIG TBD - remove
  friend class BaseSymbol;
  friend class EV_PatternBurst;
  friend class EVP_TestTransObj;
  friend boolean NullSymbolLookupWarning( void );

  //------------------------------------------------------------
  // Presize the number of rows in the PatternMap object.
  //------------------------------------------------------------
  void PreSizeRows(int num_rows) { (void)Rows[num_rows-1]; }

  //------------------------------------------------------------
  // Set the dirty flag for the specified entry, row.
  // This will force the pattern at the specified row to 
  // be rebound the next time CheckAndBindPatterns is called.
  //------------------------------------------------------------
  void SetRowDirty(int entry_type, int row);

  //------------------------------------------------------------
  // Clear the dirty flag for the specified entry, row.
  //------------------------------------------------------------
  void ResetRowDirty(int entry_type, int row, 
		     int clearing_all_rows=FALSE);

  //------------------------------------------------------------
  // Returns a pointer to the PatternMapRow for the specifed index.
  // If the row does not exist NULL is returned.
  //------------------------------------------------------------
  PatternMapRow* GetRow(int row_index) const;

  //------------------------------------------------------------
  // Calculate a value that represents the Expressions location
  //------------------------------------------------------------
  int CalculateExprLoc (int row, int entry_type)
  { return row*EVP_PMEntrysPerRow + entry_type; }

  //------------------------------------------------------------
  // return the index of the row pointed to by the specified
  // shmptr. If the row is not found -1 will be returned.
  //------------------------------------------------------------
  int FindRow (const BaseSharedShmP<PatternMapRow>& rowptr);
  
  //------------------------------------------------------------
  // Returns the row index for the specified pattern name. If
  // the pattern does not exist in the PatternMap -1 is returned.
  //------------------------------------------------------------
  int FindPattern(int start_index, const char* patname) const;

  //------------------------------------------------------------
  // Checks the pattern at the specified row to see if there is
  // a local duplicate error, if found an error message will be
  // displayed and a status of -1 will be returned. If this 
  // entry is an inherited duplicate of a previous row, the row
  // is marked to be hidden and 0 is returned. If this row is a 
  // local row and duplicates exist the duplicates will marked
  // to be hidden, and unresolved, the return value will be 1
  // which will cause the pattern to be remapped. If the 
  // mark_dups_dirty flag is TRUE, inheritted duplicates will be
  // marked dirty (this is used by DeleteRow when a local row
  // is deleted).
  //------------------------------------------------------------
  int ProcessDuplicatePattern(int row_index, int mark_dups_dirty = FALSE);

  //------------------------------------------------------------
  // return the index of the first row which contains the specified
  // parent. If the row is not found -1 will be returned.
  //------------------------------------------------------------
  int FindRow (EVO_PatternMap* parent);

  //------------------------------------------------------------
  // Update the contents of the BasePatternMaps array if the
  // specified base_pmap is not used in this PatternMap any more.
  // This is called when a row is deleted, or rows are made
  // local.
  //------------------------------------------------------------
  void UpdateBasePatternMaps(EVO_PatternMap* base_pmap);

  //------------------------------------------------------------
  // Remove the entry for the specified base_map from the 
  // BasePatternMap array for this object (this map no longer
  // contains any inherited rows from the base_map).
  //------------------------------------------------------------
  void RemoveBaseMapEntry(EVO_PatternMap* base_pmap);

  //------------------------------------------------------------
  // Returns The resolved path to the specified path / file. The
  // path can be a relative path and can have environement variables.
  // If the file does not exist NULL will be returned.
  //------------------------------------------------------------
    const char* GetResolvedPath(const char* aio_load_from_file_path,
				const char* filename, 
				const char* ext,
				const char* path,
				int         dir_only);

  //-------------------------------------------------------------------
  // Check for pattern file errors in the specified PatternMapRow.
  // The return status is 0 is there is no error, status 1 is a warning
  // status -1 is an error.
  //-------------------------------------------------------------------
  int CheckPattern(int called_from_bind,
		   int recheck,
		   PatternMapRow* pmrow,
		   int row_index,
		   const char*& filename,
		   const char*& evopath,
		   const char*& epfpath,
		   const char*& pgname);


  //------------------------------------------------------------
  // Create the MixedSignal PatternLVs that are needed for the specified
  // TIPattern. 
  //------------------------------------------------------------
  bool CreateMixedSignalPatterns (EVO_TIPattern*, 
				  EV_PatternType& pattern_type,
                                  bool& displayedErrorMsg);
  
  //------------------------------------------------------------
  // Binds the Pattern for the specified row. This method first
  // Checks the segment files for validity (if not already done), 
  // then checks to see if a rebind is needed. The return status
  // will be 0 on success, and non zero if the pattern cannot be
  // bound.
  //------------------------------------------------------------
  int BindPattern(PatternMapRow* pmrow, 
		  int row_index,
		  int recheck_error,
		  EVO_TIPattern*& tipat);

  //------------------------------------------------------------
  // Returns the complete resolved path to the Evo File. This
  // combines the DefaultPath with the specified file name /path
  // to get the resolved file.
  //------------------------------------------------------------
  const char* GetEvoFilePath(const char* aio_load_from_file_path, const char* filename, const char*& evo_path, int dir_only);
  
  //------------------------------------------------------------
  // Returns the complete resolved path to the Epf File. This
  // combines the DefaultPath with the specified file name /path
  // to get the resolved file.
  //------------------------------------------------------------
  const char* GetEpfFilePath(const char* aio_load_from_file_path, const char* filename, const char*& epf_path, int dir_only);
};   

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

