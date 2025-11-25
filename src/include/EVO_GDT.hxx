////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Val  Greene (val)
// Module:      EVO_GDT.hxx
// Created:     Thursday March 30, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/30/06       Initial implementation, val_PMOS_107227
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/GDT/EVO_GDT.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(EVO_GDT_HXX)
#define EVO_GDT_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

#ifndef _STDIO_H
#include <stdio.h>
#endif

#ifndef _MEMORY_H
#include <memory.h>
#endif

#ifndef _STRING_H
#include <string.h>
#endif

#ifndef _CTYPE_H
#include <ctype.h>
#endif

// IMPORT -- LOCAL LIBRARIES ***************************************************

#ifndef PRIMITIVES_H 
#include <primitives.h>
#endif

#ifndef ARRAY_TYPEDEFS_HXX
#include <array_typedefs.hxx>
#endif

#ifndef CHRPTR_1D_ARRAY_HXX
#include <Chrptr1dArray.hxx>
#endif

#ifndef SHMPTR_2D_ARRAY_HXX
#include <shmptr_2d_array.hxx>
#endif

#ifndef VIRTARRAY_HXX
#include <dev/VirtArray.h>
#endif

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef GDT_INSTRUMENT_HXX
#include <GDT_Instrument.hxx>
#endif


// CONSTANT DECLARATION ********************************************************

#define GDT_NULL_HANDLE    -1
#define TX_SWAT_APPLIES     0
#define TX_FORWARD_APPLIES  1
#define TX_SITE_OVERLAY     2
#define GDT_ANY_SITE       -1
#define GDT_ANY_CORE       -1
#define GDT_ANY_ROW        -1
#define GDT_INSTRUMENT_SITE 0  // for site-less instruments
#define GDT_INSTRUMENT_PGID -1  // for site-less instruments
#define GDT_ALL_PINS        0
#define GDT_VIEW_PINS       1
#define INVALID_GUID        0 // real giuds are > 0 
#define GDT_INSTRUMENT_RESOURCE -7
#define GDT_PIN_RESOURCE        -8
#define GDT_GROUP_RESOURCE      -9
#define SITES_NO            0
#define SITES_YES           1


enum GDT_EXEC_COMMAND
{
  GDT_EXEC_NONE,
  GDT_EXEC_PROPERTY_TO_APPLY,
  GDT_EXEC_APPLY_TO_PROPERTY,
  GDT_EXEC_PROPERTY_TO_STORED,
  GDT_EXEC_STORED_TO_PROPERTY,
  GDT_EXEC_DO_OPERATION,
  GDT_EXEC_DO_LINK,
  GDT_EXEC_CHECK_PROPERTY,
  GDT_EXEC_INITIALIZE,
  GDT_EXEC_DISCOVERY,
  GDT_EXEC_PRE,
  GDT_EXEC_POST,
  GDT_EXEC_VERIFY_PINS,  // 123169 add pgid validate action, to counter loadboard changes 
  GDT_EXEC_SPECIAL_GetGdtType,
  GDT_EXEC_SPECIAL_IsSysGdt,
  GDT_EXEC_SPECIAL_GetSysGdts,
  GDT_EXEC_SPECIAL_LoadGdtRow,
  GDT_EXEC_SPECIAL_AddPinGrp
};

enum GDT_SITE_STATUS
{
  GDT_SITE_XCARE,       /// site information is not relevant
  GDT_SITE_GOOD,        /// site may be used
  GDT_SITE_DESELECTED,  /// site has been deselected, do not use
  GDT_SITE_DEACTIVATED, /// site has been deactivated, do not use
  GDT_SITE_UNLOADED,    /// site has been unloaded, do not use
  GDT_SITE_OTHER        /// site references alien instrument, or other 
                        ///   non-handled situation, do not use
};
 
// stop reoccuring core-gdt initialization
enum GDT_INITIALIZE_STATUS
{
  GDT_INIT_CTOR,       /// core constructed
  GDT_INIT_PASS,       /// core is able to communicate with gdt
  GDT_INIT_FAIL        /// core can not find gdt
};


const char* GdtExecCommandName ( GDT_EXEC_COMMAND );

class EVO_GDT;
class EV_GDTCore;
class GDTPropertyRef;
class GDTResourceId;
class GDTPropertyData;
class GDTOperationRef;
class GDTLinkRef;
class GDTEnumRef;
class GDTPinId;
class GDTErrorRouter;

typedef unsigned int guid; 

#if defined(PHASE_EXEC_LIB)
// global array of EVD_GDTInstrument indexed by EVD_GDT_TYPE 
typedef void (*EXTM_READ_WRITE) (char *);
typedef void (*EXTM_FUNC) (EXTM_READ_WRITE func); // 111930 add error routing to gdt 

extern gui_error_router *error_router;
extern void* oemlib_handle; // if x series, a handle to oemlib_g
extern EXTM_FUNC x_error_router;  // function pointer to extract from oemlib

class GDTErrorRouter : public gui_error_router
{
 private :
  EVO_GDT *objptr;
 public :
  GDTErrorRouter( EVO_GDT * );
  virtual ~GDTErrorRouter();
  virtual int can_route (enum Severity, const char *, enum err_type, int );
  virtual void push_error ( const char * );
  virtual int active();
};
#endif // PHASE_EXEC_LIB

// CLASS DECLARATION ***********************************************************

/**
 * EVO_GDT is the enVision class that can contain a GDT. It 
 * handles the standard enVision services like creation, message
 * notification, and pin/group evaluation.
 */
class EVO_GDT : public BaseSymbol
{
private:
  EV_GDTCoreArray m_instruments; ///< array of gdts indexed by EVD_GDT_TYPE 
  GDT_EXEC_COMMAND m_exec_command; ///< what to do in execute
  int m_exec_arg1; ///< which operation or link to execute
  int m_exec_arg2;      ///< which gdt to execute
  sm_chrptr m_string_arg;   ///< string argument to transfer calls.
  boolean m_doneflag;  ///< Internal, used to determine if the exec call is done
  int m_diagram_core;  ///< which core contains the pin to display the block diagram 
  int m_diagram_pin;   ///< which pin is the "one" to display the block diagram 
  EVO_PinGroupExprPtr m_pingroup; ///< for programming the set of pins
  Chrptr1dArray m_pingroupTypes;  ///< types for pingroup rows
  Chrptr1dArray m_pingroupRows;   ///< pingroups belonging to this GDT
  sm_chrptr m_instrument_names;   ///< for programming non-pin related gdts
  Chrptr1dArray m_string_errors;  ///< cache of errors collected from execution
  int m_error_service_status; ///< flag for errors present
  int m_site_overlay_mode;    ///< 111933 site overlay view control
  int m_master_site;          ///< 111933 
  int m_exec_site;            ///< 111933 site execution control
  sm_chrptr m_adapterboard_name; ///< 123169 name of context adapterboard
  int m_freeze;                  ///< 123169 indicator that we are in limbo-time
  int m_control_number;          ///< 127039 formatting control for floats,doubles.

  virtual boolean Execute__vtl ();

#if PHASE_EXEC_LIB
	// Runtime callback routines.
	void rtAddPinGroup(int corenum, int position, const std::string&); /// 114358 API to add more pins
	void rtLoadGdtRow(int gdtype, const std::string&); // aio load support
	EV_GDTCore *rtObtainGDT(int); ///< returns existing GDT, or creates, appends and returns one.
#endif // PHASE_EXEC_LIB

protected:
  
  ~EVO_GDT( void );
  virtual boolean ParseAndLoad__vtl( void );
  virtual void    SetAncChange__vtl( BaseStatusObj*    the_obj,
				     const EVO_Status& the_status,
				     EVO_StatusData*   the_data );
  virtual void    DebugDump__vtl( FILE*        the_file   = stderr,
				  unsigned int the_indent = 0,
				  const char*  the_select = NULL ) const;   

  ///< exec sync helper methods
  boolean IsDone(void) const;  
  void ClearDoneFlag();
  void SetDoneFlag();
  void set_execute_site ( int );
 
public:

  EVO_GDT(); ///< ctor
  EVO_GDT( const char* the_name );  ///< ctor

  // user pin group selection
  boolean ChangePinGroup(const char *str);
  const char *GetPinGroupStr() const;
  EVO_PinGroupExpr *GetPinGroupExprPtr();

	// Object processor can be run as a remote process or internal (test-case only).
	//Generic methods to the runtime process. 
	// GetGdtType and LoadGdtRow used by objectProcessor.
	int GetGdtType(const std::string&); // Returns GDT Id for given GDT name.
    void LoadGdtRow (const std::string &gtype_str, const std::string &pingroup_str ); // aio load support
	void LoadGdtRow ( int gtype, const std::string&); // aio load support
	// AddPinGroup used by objectProcessor and graphicalDebugTool.
	void AddPinGroup (int core, int position, const std::string&); /// 114358 API to add more pins

  const char *GetInstrumentNames() const;
  void SetSiteOverlay ( int );  ///< 111933 handle site overlay
  int GetSiteOverlay() const;
  void SetSiteMaster ( int );  ///< 111933 handle site overlay
  int GetSiteMaster() const;

  ///< gdt (core) access 
  int NumGdt() const; ///< returns the number of instruments;
  EV_GDTCore *GetGDT ( int ); ///< returns editable GDT
  const EV_GDTCore *GetGDT ( int ) const; ///< returns read-only instrument
  int WhichGDT ( EV_GDTCore * ) const; ///< reports which index this gdt is at in the list 
  int RemoveGDT (int); ///< remove gdt and squeeze

  // execution 
  void set_execute_command( GDT_EXEC_COMMAND, int, int, const std::string &s=""); ///< set exec command & argument
  GDT_EXEC_COMMAND get_execute_command() const;
  int get_execute_arg1() const;
  int get_execute_arg2() const;
  std::string get_string_arg() const;
  int get_execute_site() const;

  ///< core initilization
  void DecomposePins(); ///< take the pingroup expr, and sort, collate, discover.

  ///< ui access methods
  void set_diagram_row(int core, int pin );  ///< which row displays the block diagram
  int get_diagram_core() const;
  int get_diagram_pin() const;
 
  void AppendErrorString ( const char * );
  int NumErrorStrings();
  const char* GetErrorString ( int );
  void ClearErrorStrings();

  void CheckSiteCapabilities(); // evaluate site selected/activated and report to core pinids

  void SetAdapterboard ( const char *); ///< sets context adapterboard name
  void Freeze();  ///< call made when an Adapterboard change is made
  int Unfreeze(); ///< request to unfreeze the GDT if the adapterboard is resolved
  int GetFreeze() const;  ///< return the freeze state
  void SetFreeze(int);  ///< set the freeze state
  void SetControlNumber ( int ); // 127039 add units control string
  int GetControlNumber () const;

  void ResolveGDT(); // Add pin groups to the GDT if needed.
  static void ResolveAllGDTs(); // invote ResolveGDT on all GDTs

private: // Disallow copies of any kind.
  EVO_GDT(const EVO_GDT &);
  EVO_GDT &operator=(const EVO_GDT&);
}; ///< EVO_GDT */



/**
 *  EV_GDTCore is container for all the properties that an
 * instrument can conceptually hold. It is an abstract class
 * so it will have to be derived to make a viable GDT.
 * See the GDT SDK for details on how to create a new GDT.
 */
class EV_GDTCore : public BaseSharedObject 
{
private:
  BaseSymbolPtr m_parent;   ///< parent EVO_GDT
  EVD_GDT_TYPE m_type;      ///< type id
  sm_chrptr m_type_name;    ///< type name
  unsigned m_status;        ///< internal status ???
  sm_chrptr m_error_string; ///< error string 
  sm_chrptr m_diagram_name; ///< current block diagram name
  int m_uses_sites;         ///< does this gdt use sites? "instruments" do not. 
  int m_init_fail;          ///< did the gdt fail to initialize?
  int m_bad_pins;           ///< did pins not verify because of ab change
  void DebugDump (FILE * = stderr, int = 0) const 
    { EV_ASSERT0(FALSE,"EV_GDTCore:: DebugDump() Method not defined"); }

protected:
  
  GDTPinIdArray m_pindatabase;       ///< array of unique group,pin,PRS
  IntArray m_guidmap;                ///< index in pin_database to guid handles
  IntArray m_rows;                   ///< the rows in the core 
  GDTPropertyRefArray m_properties;  ///< properties
  GDTOperationRefArray m_operations; ///< operations
  GDTLinkRefArray m_links;           ///< links
  GDTGTagRefArray m_gtags;           ///< graphic tags
  virtual void DebugDump__vtl (FILE *file=stderr, unsigned int indent=0, const char *selector="") const;

  ///< protect the direct index methods
  const GDTPinId *GetPin( int ) const; ///< lookup by direct index in property database
  GDTPinId *GetPin( int );  ///< lookup by direct index in property database
  void SetInitFailed( int );  /// did the gdt initialize fail for some reason 115466

#if defined(PHASE_EXEC_LIB)
	friend class EVO_GDT;
	boolean rtExecute();
	int rtGenerateHeirarchy ( GDTPinId * ); ///< fill out the guid heirarchy for the pin
	void rtSetRow ( int, GDTPinId * ); ///< used if the row pingroup( or pin ) is edited, rebuilds heirarchy
	void rtAppendRow ( GDTPinId  * ); ///< just appends a row at the end of the list of rows.
#endif // defined(PHASE_EXEC_LIB)

public:

  EV_GDTCore(BaseSymbol &obj, EVD_GDT_TYPE gdt_type, const std::string &gdt_name);
  ~EV_GDTCore();

  boolean Site0_Done; //SPR 158393
  mutable int CORE_ListSearch_LastState; //SPR 158393
  
  EVD_GDT_TYPE GetType() const;
  const char* GetTypeName() const;
  unsigned GetStatus() const;
  BaseSymbol *GetParent() const;
  void DebugDump (FILE *file, unsigned int indent, const char *selector) const;
  void SetErrorString ( const char *);

  /// row operations
  int NumRows () const;   ///< returns number of rows in the core
  void DeleteRow ( int ); ///< deletes the row at the target location
  GDTPinId *GetRow( int ); ///< retrieve row contents
  const GDTPinId *GetRow( int )const; ///< retrieve row contents
  guid GetRowGuid (int) const;  //  return native row information
  
  // property database activation
  int AllocPin ( guid, GDTPinId * ); ///< allocates a "slot" and pinid in the property database
  void RemovePin ( GDTPinId * ); ///< removes a pin that is not in config. 113822 
  void CheckSiteCapabilities( int site, int act, int sel, int lod ); // propagate selected/activated to pinids
 
  // active pin usage
  const GDTPinId *GuidToPin( guid ) const; ///< lookup by guid
  GDTPinId *GuidToPin( guid );  ///< lookup by guid
  guid PinToGuid( const GDTPinId* );  ///< handles for access to apply database
  const char* GuidToString( guid ) const; ///< create string from guid
  boolean IsGuidPin(guid) const;
  
 
  // deligate extraction since PinIds only know guid heirarchy
  int GetAllGuids( guid targetpin, VIntArray &handles ) const; ///< return all guids
  int GetEditableGuids( guid targetpin, VIntArray &handles ) const; // return all editable guids 
  int GetSiteGuids( guid targetpin, VIntArray &handles, int site ) const; ///< return editable guids for a site
  int GetAllGuids( const GDTPinId*, VIntArray &handles ) const; ///< return all guids
  int GetEditableGuids( const GDTPinId*, VIntArray &handles ) const; // return all editable guids 
  int GetSiteGuids( const GDTPinId*, VIntArray &handles, int site ) const; ///< return editable guids for a site

  int GetActiveGuids( guid targetpin, VIntArray &handles ) const; ///< return active site guids 116394
  int GetShownGuids( guid targetpin, VIntArray &handles ) const; ///< return shown site guids 116394
  int GetActiveGuids( const GDTPinId*, VIntArray &handles ) const; ///< return active site guids 116394
  int GetShownGuids( const GDTPinId*, VIntArray &handles ) const; ///< return shown site guids 116394
  int SiteDataUniform ( guid targetpin, int property_index );

   // property access 
  int NumProperties() const;
  const char* GetPropertyName (int index );
  int GetPropertyIndex (const char* property);
  GDTPropertyRef* GetProperty (unsigned index);
  GDTPropertyRef* ObtainProperty (unsigned index);

  int GetOperationIndex (const char* operation);

  // link access
  int NumLinks () const;
  int GetLinkIndex ( const char* ) const;
  const char* GetLinkName( int ) const;
  const char* GetLinkDisplay(int ) const;
  const char* GetLinkTab(int ) const; // 115248 add tab labeling
  int GetLinkHwtype(int) const; // 126603

  // gtag access 111565
  int NumGtags () const;
  GDTGTagRef* GetGtag (unsigned );
  GDTGTagRef* ObtainGtag (unsigned );

#if PHASE_EXEC_LIB
  ///< move data around  between Shared (core) and Virtual Memory (gdt)
  EVD_GDTInstrument *ExecInitializeInstrument();
  void ExecLearnInstrument ( EVD_GDTInstrument * ); /// deliver resources, fetch properties 
  void ExecPropertyToApply( EVD_GDTInstrument * ); /// Property(0) goes into edit in evtc
  void ExecPropertyToStored ( EVD_GDTInstrument * ); /// Property goes into stored in evtc
  void ExecApplyToProperty( EVD_GDTInstrument * ); /// Apply goes onto hardware in evtc
  void ExecStoredToProperty ( EVD_GDTInstrument * ); /// Stored goes into hardware in evtc
  void ExecDoOperation (EVD_GDTInstrument *, int ); /// call method in GDT
  void ExecDoLink (EVD_GDTInstrument *, int );
  void GdtToGlobal (EVD_GDTInstrument * ); ///< moves non-property data
  void ExecCheckToProperty( EVD_GDTInstrument * ); /// Check goes onto gdt in evtc
  void GdtToGtags(EVD_GDTInstrument *); /// gtag support 111565
  void PreExecute (EVD_GDTInstrument *);  /// do pre (site) execution setup
  void PostExecute (EVD_GDTInstrument *); /// do post (site) execution status, cleanup
  void ExecVerifyPins (EVD_GDTInstrument *);  /// add pgid validate action, to counter loadboard changes
  void UpdateActivePins();  /// Check which pins are active in the concurrent test section
#endif // PHASE_EXEC_LIB

  void SetUsesSites( int );  /// does this core have instruments that uses sites
  int UsesSites() const;
  int IsInitFailed() const; /// did the gdt initialize fail. 115466  
  void clear_verify_count();   ///< did pins not verify because of ab change
  void set_verify_count ( int );

private: // Disallow copies of any kind.
	EV_GDTCore(const EV_GDTCore&);
	EV_GDTCore &operator=(const EV_GDTCore&);
	//EV_GDTCore(BaseSymbol &obj, const EV_GDTCore &);
};

 
/**
   GDTResourceId is an abstract resource identifier
   PSR stands for Pgid, site and resource, the key to uniquely identify a pin.
*/
class GDTPinId : public BaseSharedObject 
{
 private:
  sm_chrptr m_name;     ///< name 
  int m_pgid;           ///< PSR: pgid | GDT_INSTRUMENT_PGID
  int m_site;           ///< PSR: site 
  int m_resource;	///< PSR: resource | GDT_INSTRUMENT_RESOURCE | GDT_PIN_RESOURCE | GDT_GROUP_RESOURCE  
  int m_hwtype;         ///< PSR: hardware type, from UTL_ResourceManager
  sm_chrptr m_resname;  ///< PSR: resource name 
  guid m_handle;        ///< unique handle to reference slot index in a property
  GDT_SITE_STATUS m_sitestatus; ///< what is the site status for this thing
  boolean m_alien;      ///< flag to indicate instrument is not of the core type.
  boolean m_duplicate;  ///< flag to mark duplicate PSR references.
  IntArray m_pins;      ///< array of guids this pinid contains in a tree like structure.
  bool m_active;        ///< pin is active in the current conccurrent test section

 protected:
  guid get_signature(); 

 public:
  GDTPinId ( const char*, int, int, int, const char* );
  GDTPinId (const GDTPinId & );
  GDTPinId ();
  ~GDTPinId ();
  GDTPinId& operator = (const GDTPinId &);
  
  boolean operator == (const GDTPinId &); ///< equal operator
  
  mutable int PID_ListSearch_LastState[2]; //SPR 158393
  
  /// PRS values 
  guid set_ids(const char*, int, int, int, const char*, const char *optional = NULL );  /// change contents
  int get_pgid() const;     ///< returns pgid | ROW_INST | ROW_PIN | ROW_GROUP
  int get_site() const;     ///< returns site or GDT_INSTRUMENT_SITE
  int get_resource() const; ///< returns resource number (adapterboard resource)
  int get_hwtype() const;   ///< returns hardware type (UTL hardware type)
  const char *get_name() const;    ///< returns pin or pingroup name
  const char *get_resname() const; ///< returns resource name
  guid get_guid() const;  ///< returns handle for property index
  void set_guid ( guid ); ///< sets guid handle 
  
  const char *to_string() const; ///< returns wel formed string for gui
  void DumpPrint() const;        ///< returns debugdump type string

  /// pin attributes
  void SetAlien ( boolean );      ///< instrument is not of the type of this core.
  boolean IsAlien() const { return m_alien; }
  boolean IsDuplicate() const { return m_duplicate; }
  void SetSiteStatus( GDT_SITE_STATUS );  ///< the site usability status
  GDT_SITE_STATUS GetSiteStatus() const;
  void SetActive ();
  bool IsActive () const { return m_active; }
  
  /// pingroup, pin container api
  int NumPins() const;     ///< number of contained pins
  guid GetGuid(int) const; ///< returned contained guid
  int MergePin ( guid );   ///< adds guids to the array, if already there, ignores
  int DeletePin ( guid );  ///< removes guid to the pin array

  /// guid extraction
  int GetAllGuid( VIntArray &handles ) const; ///< return all guids
  int GetEditableGuid( VIntArray &handles ) const; // return all editable guids 
  int GetSiteGuid( VIntArray &handles, int site ) const; ///< return editable guids for a site

  /// pinid generalizations
  boolean IsPSR() const;
  boolean IsPin() const;
  boolean IsGroup() const;
  boolean IsInstrument() const;
  
};

/**
 * GDTPropertyRef is the interface object that the GDT gui  
 * uses to extract information from the instrument in order 
 * to build the spreadsheet and block diagram views. It also
 * is the way that the gui is able to change settings for
 * the instrument.
 */
class GDTPropertyRef : public BaseSharedObject
{
private:
  sm_chrptr m_name;             ///< property name 
  GDT_PROPERTY_TYPE m_type;     ///< declared data type
  boolean m_checked;            ///< is the valued should be checked by gdt
  boolean m_editable;           ///< property is editable or read only
  GDTEnumRefArray m_enum_array;  ///< if it is an enum type, fill this object. 111929 convert to array
  sm_chrptr m_unit_string;      ///< units string
  sm_chrptr m_tip_string;       ///< units string
  GDTPropertyDataArray m_apply_array;  ///< apply data per pinid
  GDTPropertyDataArray m_stored_array; ///< stored state data per pinid
  IntArray m_hwtype;   ///< 126603 what hardware type  
  IntArray m_exists;   ///< 126603 what does this property exist on that hardware
  int m_control_number; // 127039 add units control string

public:

  GDTPropertyRef ();
  GDTPropertyRef ( const char *name );
  GDTPropertyRef ( const GDTPropertyRef&);
  GDTPropertyRef& operator = (const GDTPropertyRef&);
  ~GDTPropertyRef ();
	
  mutable int PR_ListSearch_LastState; //SPR 158393
  
  // Values
  void SetName (const char*);
  const char* GetName (void);
  void SetUnitString (const char*);
  const char* GetUnitString ();
  void SetToolTip(const char*);
  const char* GetToolTip();
  GDT_PROPERTY_TYPE GetType();
  void SetType( GDT_PROPERTY_TYPE );
  unsigned numResources();

  //api change for site overlay 111933, writes values for a one or more pin handles  
  void change_property_boolean ( VIntArray &pinhandles, char value, int arrayindex=0, int wr_mode=0 );
  void change_property_char ( VIntArray & pinhandles, char value, int arrayindex=0, int wr_mode=0 );
  void change_property_uchar ( VIntArray &pinhandles, unsigned char value, int arrayindex=0, int wr_mode=0 );
  void change_property_short ( VIntArray &pinhandles, short value, int arrayindex=0, int wr_mode=0 );
  void change_property_ushort ( VIntArray &pinhandles, unsigned short value, int arrayindex=0, int wr_mode=0 );
  void change_property_int ( VIntArray &pinhandles, int value, int arrayindex=0, int wr_mode=0 );
  void change_property_uint ( VIntArray &pinhandles, unsigned int value, int arrayindex=0, int wr_mode=0 );
  void change_property_float ( VIntArray &pinhandles, float value, int arrayindex=0, int wr_mode=0 );
  void change_property_double ( VIntArray &pinhandles, double value, int arrayindex=0, int wr_mode=0 );
  void change_property_string ( VIntArray &pinhandles, const char* value, int arrayindex=0, int wr_mode=0 );
  void change_property_enum ( VIntArray &pinhandles, const char* value, int arrayindex=0, int wr_mode=0 );  
  void change_property_table ( VIntArray &pinhandles, const char* value, int row=0, int col=0, int wr_mode=0 );
  int change_property_check ( guid pinhandle ); // sets the check status flag

  char get_property_boolean ( guid pinhandle, int arrayindex=0 );
  char get_property_char ( guid pinhandle, int arrayindex=0 );
  unsigned char get_property_uchar ( guid pinhandle, int arrayindex=0 );
  short get_property_short ( guid pinhandle, int arrayindex=0 );
  unsigned short get_property_ushort ( guid pinhandle, int arrayindex=0 );
  int get_property_int ( guid pinhandle, int arrayindex=0 );
  unsigned int get_property_uint ( guid pinhandle, int arrayindex=0 );
  float get_property_float ( guid pinhandle, int arrayindex=0 );
  double get_property_double ( guid pinhandle, int arrayindex=0 );
  const char* get_property_string ( guid pinhandle, int arrayindex=0 );
  const char* get_property_enum ( guid pinhandle, int arrayindex=0 );
  const char* get_property_table ( guid pinhandle, int row=0, int col=0 );
  int get_property_tableattr ( guid pinhandle, int row=0, int col=0 );
  int get_property_applied ( guid pinhandle ); // 111931
  int get_table_rows( guid pinhandle ) const;  
  int get_table_cols( guid pinhandle ) const; 

  int get_property_dirty( guid pinhandle ); // returns dirty state for slot
  int get_property_valid( guid pinhandle ); // returns valid state for slot
  // for ui to get a string out of any data type, plus conversion and units. 
  const char* get_any_string ( guid pinhandle, int arrayindex=0, int colindex=0 );

  const char* get_any_strings ( VIntArray &pinhandles, int arrayindex, int *nump ); // does the range thing
  const char* get_table_strings ( VIntArray &pinhandles, int row, int col, int *nump ); // does the table range thing
  int get_table_attrs ( VIntArray &pinhandles, int row, int col, int *nump ); // merged table attrs
  int get_any_applies ( VIntArray &pinhandles, int *nump ); // does the range thing

  int get_pin_enumeration ( guid pinhandle ) const;  // 111929 GDT enumerations

  void zapEnum (int nn=0);
  void setEnum ( const char *, int nn=0 );
  int getNumEnum(int nn=0);
  const char *getEnumElement(int en,int nn=0 );
  void setEnumElement (int, const char *, int nn=0 );

  int numEnumerations(); // 111929 GDT enumerations
  GDTEnumRef *getEnumeration(int); // 111929 GDT enumerations

  void setEditable ( boolean );
  void setChecked ( boolean );
  boolean getEditable(); 
  boolean getChecked ();

  int getApplied ( VIntArray& handles, int doall=false);

  int getDirty ( VIntArray &handles, int doall=false );
  boolean getDirty ();
 
  // State comparision   
  boolean IsEditable (void);
  boolean IsChecked (void);

  int SystemToGdt ( VIntArray &, EVD_GDTProperty *, int, int, int ); // move system data to gdt
  int GdtToSystem ( VIntArray &, EVD_GDTProperty *, GDT_BUFFER_TYPE, int, int, int ); // move gdt data to system

  void Dump( EVD_GDTProperty * ); // dump state of the property
  
  int GuidToIndex( guid ) const; // lookup the right things...
  guid IndexToGuid( int ) const;

  void SetPropertyExists ( int hwtype, int state ); // 126603 set for a hwtype
  int GetPropertyExists ( int hwtype ); // 126603 retrieve exists state 
  int NumPropertyExists (); // 126603 how many
  int GetExistsHwtype ( int indx ); // 126603 retrieve exists hwtype 
  int GetExistsState ( int indx ); // 126603 retrieve exists state 
  void SetControlNumber( int ); // 127039 add units control string
};


/**
 * GDTPropertyInfo is container for a single element of information  
 * that the GDT can manipulate. It will carry all required information. 
 *
 * 117084 table property changes, replaced Chrptr1dArray with a EV_ShmString2DArray,
 * and the IntArray with a Int2dArray. In single value and array modes, only the
 * first rows will be used for data storage. In a table property, the 2d string array 
 * will be used for string storage, and the 2d int array will be used for the 
 * attribute storage.
 */
class GDTPropertyData : public BaseSharedObject 
{
private:
  GDT_PROPERTY_TYPE m_type;     // declared data type
  guid m_handle;                // its guid handle common lookup between pins and slots
  int m_enum_index;             // have per pin enumeration properties
  char m_dirty;                 // its a dirty job.
  char m_apply_data;            // 111931
  char m_editable_data;    
  char m_valid_data;            // 111933
  char m_spare;

  FloatArray m_double_data;
  Int2dArray m_int_data;              // 117084 table property attrs, and regular int, intarray
  EV_ShmString2DArray m_string_data;  // 117084 table property strings, and regular string, string array
  
public:
  GDTPropertyData();
  ~GDTPropertyData();	
  GDT_PROPERTY_TYPE GetType();
  void SetType( GDT_PROPERTY_TYPE );
  void setDirty ( int );
  int getDirty() const; 
  int Num() const;

  void change_enumeration_index ( int ); // api for 111929 GDT enumerations
  int get_enumeration_index () const; // api for 111929 GDT enumerations
  
  void change_boolean ( char value, int arrayindex=0, int forward_applied=0 );
  void change_char ( char value, int arrayindex=0, int forward_applied=0 );
  void change_uchar ( unsigned char value, int arrayindex=0, int forward_applied=0 );
  void change_short ( short value, int arrayindex=0, int forward_applied=0 );
  void change_ushort ( unsigned short value, int arrayindex=0, int forward_applied=0 );
  void change_int ( int value, int arrayindex=0, int forward_applied=0 );
  void change_uint ( unsigned int value, int arrayindex=0, int forward_applied=0 );
  void change_float ( float value, int arrayindex=0, int forward_applied=0 );
  void change_double ( double value, int arrayindex=0, int forward_applied=0 );
  void change_string ( const char* value, int arrayindex=0, int forward_applied=0 );
  void change_table ( const char* value,       // table cell string  117084 
		      int row=0, int col=0,    // cell coords
		      int forward_applied=0 ); // forward apply
  void change_tableattr ( int value,       // table cell string  117084 
			   int row=0, int col=0 );   // cell coords
  void change_enum ( const char* value, int arrayindex=0, int forward_applied=0 );
  void change_applied ( int );  // 111931
  void change_editable ( int );
  void change_valid ( int );  // 111933
  void set_guid (guid); 
  
  char get_boolean ( int arrayindex=0 ) const;
  char get_char ( int arrayindex=0 ) const;
  unsigned char get_uchar ( int arrayindex=0 ) const;
  short get_short ( int arrayindex=0 ) const;
  unsigned short get_ushort ( int arrayindex=0 ) const;
  int get_int ( int arrayindex=0 ) const;
  unsigned int get_uint ( int arrayindex=0 ) const;
  float get_float ( int arrayindex=0 ) const;
  double get_double ( int arrayindex=0 ) const;
  const char* get_string ( int arrayindex=0 ) const; 
  const char* get_table_string ( int row=0, int col=0 ) const;  // 117084 table property
  int get_table_attr ( int row=0, int col=0 ) const;  // 117084 table property
  int num_table_rows () const; // 117084 table property
  int num_table_cols () const; // 117084 table property
  const char* get_enum ( int arrayindex=0 ) const;
  int get_applied () const; // 111931
  int get_editable () const;
  int get_valid () const; // 111933
  guid get_guid() const;
 };


/**
 * GDTEnumRef is a shared memory copy of the
 * instrument's programmer defined enumeration
 */
class GDTEnumRef : public BaseSharedObject 
{
private:
  sm_chrptr m_name;
  Chrptr1dArray m_elements;
  int m_dirty;
public:
  GDTEnumRef();
  GDTEnumRef( const char* );
  ~GDTEnumRef();
  void set_element(int , const char * );
  const char* get_name();
  const char* get_element( int );
  unsigned num_elements();
  void Zap(); 
};


/**
 * GDTOperationRef is a shared memory copy of the
 * instrument's programmer defined operation, 
 * and data transfer buffer
 */
class GDTOperationRef : public BaseSharedObject 
{
private:
  sm_chrptr m_name;

public:
  GDTOperationRef();
  GDTOperationRef( const char * );
  ~GDTOperationRef();  
  void set_name( const char*  );
  const char* get_name();
};


/**
 * GDTLinkRef is a shared memory copy of the
 * instrument's programmer defined link
 */
class GDTLinkRef : public BaseSharedObject 
{
private:
  sm_chrptr m_name;
  sm_chrptr m_link;
  sm_chrptr m_tab; // 115248 tab label 
  int m_hwtype; // 126603
public:
  GDTLinkRef();
  GDTLinkRef(const char*,const char*, const char *tab = NULL, int hwtype =-1 );
  ~GDTLinkRef();
  void set_name( const char* );
  const char* get_name();
  void set_link( const char* );
  const char* get_link();
  void set_tab( const char* );
  const char* get_tab();
  void set_hwtype(int );
  int get_hwtype();
};

/**
 * GDTGTagRef is a shared memory copy of the
 * instrument's programmer defined link
 */
class GDTGTagRef : public BaseSharedObject 
{
private:
  sm_chrptr m_name;
  int m_visible;
  int m_color;
public:
  GDTGTagRef();
  GDTGTagRef(const char*,int,int );
  ~GDTGTagRef();
  void set_name( const char* );
  const char* get_name();
  void set_visible( int value ) { m_visible = value; }
  void set_color( int value ) { m_color = value; }
  int get_visible() { return m_visible; }
  int get_color() { return m_color; }
};


// FUNCTION & PROCEUDRE DECLARATION ********************************************




// INLINE DEFINITIONS **********************************************************



//------------------------------------------------------------------------------

#endif // EVO_GDT_HXX
