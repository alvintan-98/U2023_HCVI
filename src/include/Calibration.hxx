//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jerry Yeung
// Module: Calibration.hxx
// Created: Aug 16, 1995
// Description:
//

#ifndef CALIBRATION_HXX
#define CALIBRATION_HXX

#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>
#endif

#if !defined(SYMTAB_HXX)
#include <symtab.hxx>
#endif

#if !defined(TS_ATTR_HXX)
#include <TS_Attr.hxx>
#endif

#if !defined(VIRTARRAY_HXX)
#include <dev/VirtArray.h>
#endif

#if !defined(EV_BUFF_HXX)
#include <EV_Buf.hxx>
#endif


#if !defined(FLATARRAY_HXX)
#include <FlatArray.hxx>
#endif

#if !defined(PTRKPRTYPEDEFS_HXX)
#include <ptrKprTypeDefs.hxx>
#include "EV_String.hxx"
#endif

#include <PrimitiveArrays.hxx>

#include <array_typedefs.hxx>

class EVO_Calibration; // forward declaration
class EVO_FlowNode; // forward declaration.


class EVO_Calibration
  : public BaseSymbol
{
  public:
    enum
    {
        StandardCalID = 0
    };

    enum CalibrationMethod
    {
        STANDARD,
        FOCUS,
        NUM_CAL_TYPES
    };

    enum CalibrationMode
    {
        EXECUTE_CALIBRATION,
        LOAD_FROM_FILE,
        NUM_CAL_MODES
    };
    
    
    EVO_Calibration(const char *name=NULL);
    EVO_Calibration(const EVO_Calibration&);

    Expr* GetCalIDExpr();
    // Returns the expression that should end up on the master cell list for any
    // flownode that references this object.
    void SetLocalCalID(int value);
    // Sets up the value of the LocalCalID expression by jamming value. Note
    // that this should only be used by the calibration software.
    int GetCalID();
    // Returns the calculated cal id which depends on a global switch as to
    // whether focus cal should be done, or only standard cal.
    int GetLocalCalID() const;
    // Returns the value of the focus cal id for this object.
    int GetReservedID() const;
    // Returns the calid reserved for this object

    boolean GetCalObjStatus() const;
    void SetCalObjStatus(boolean status);    

    const char* GetStatusErrMsg() const;
    // If GetCalObjStatus is false, then this returns the appropriate error message
    // for what is wrong. Returns NULL if GetCalObjStatus is true.

    int AllocLocalCalIDMaybe();
    // Allocate a new cal id if needed and return the local cal id.
    void DeallocLocalCalID();
    // Dealloc the local cal id and revert it to the standard cal id.

    const char* GetFileName() const;
    const Expr& GetFileExpr() const { return FileName; }
    // If the FileName expression has not been changed by the user then return
    // the name of the object as a default cal file name. Otherwise evaluate the
    // expression and return the results as a string.
    void SetFileName(const char*);
    // Change the FileName expression. Note that if NULL is passed in it resets
    // the expression to its default state.

    const EVO_FlowNode* GetFlowNodeContext() const;
    // Returns the flownode that represents the context that this object was
    // calibrated to.
    
    static void InitializeEnum();
    // introduces the CalibrationMethod enumeration into the expression system.

    static const char* GetCalMethodName(CalibrationMethod);
    static const char* GetCalModeName(CalibrationMode);
    
    static const char* const StandardCalObjectName;
    // This string is initialized to the name of the calibration object that
    // holds the standard cal id.
    static const char* const CalIDExprName;
    static const char* const LocalCalIDExprName;
    static const char* const CalFileExprName;
    // Use the above 3 to name the calibration expressions internal in this
    // object.
    static const char* const CalMethodTypeName;
    static const char* const CalModeTypeName;
    
    static EVO_Calibration* GetStandardCalObject();
    // Note that the above static fields are defined in $ms/rtm/globals.cxx

    bool IsaStandardCal(bool checkID = true) const;
    // Returns true if this is the StandardCalObject
    // if checkID is true, also return true if it is loaded and has the standard cal id


    unsigned int GetLookupID() const		{ return LookupID; }

    
    //
    // The functions below all pertain to calibration objects which are composites
    // of other calibration objects.
    // 
    bool IsaComposite() const { return IsComposite; }
    void SetIsaComposite(bool isComp);

    // returns true if this calibration object is allowed to be converted to 
    // composite calibration
    bool AllowedToBeComposite(bool issueErrMsg) const;

    // returns true if the given calibration object is allowed to be added to 
    // this composite calibration, returns false if that is not allowed or if this
    // calibration object is not a composite
    bool AllowedToBeInComposite(EVO_Calibration *calObj, bool issueErrMsg) const;
  
    int FindCompCalObject(EVO_Calibration*) const;
    int GetNumCompCalObjects() const 
    { return CompositeCalObjects.LargestDefined() + 1; }

    EVO_Calibration* GetCompCalObject(int which) const;
    void RemoveCompCalObject(int which);
    void AppendCompCalObject(EVO_Calibration*);
    void InsertCompCalObject(EVO_Calibration*, int beforeIndex);

#if defined(PHASE_EXEC_LIB)
  
    // this is called from RunCalibration in /vobs/src/4gl/class/NewFlow/NewFlowWalk.cxx
    // after the UsrCalFlow is executed
    static void UpdateCompositeCalTables();

#endif
  
   private:
    Expr LocalCalID;
    // This holds the calibration id for this object.
    Expr CalID;
    // This is an internally formatted expression that switches between
    // different calibration ids depending on some global information.
    Expr FileName;
    // This is a string expression that resolves to a simple file name for the
    // calibration information. It is an expression so that it can dynamically
    // change the actual file being loaded depending on other information.

    BaseSymbolPtr ActiveFlowNode;
    // This stores the flownode that holds the setup that this calibration
    // object was calibrated to. This is used later for integrity checks on the
    // calibration. This field goes out of date when the transaction count
    // (below) is out of date.
    //
    // Note that this is a BaseSymbolPtr to avoid a chicken and egg problem with the
    // NewFlow.hxx and Calibration.hxx header files.

    TransCounter64 TransactionCount;
    // Used to gate temporary data. The temporary data is out of date whenever
    // this transaction count is less than the global transaction count (which
      // is in tr_sp).

    //This keeps the status of Calibration object loaded/not-loaded
    boolean CalLoaded;    

    // This contains the appropriate error message whenever CalLoaded is false
    sm_chrptr CalLoadedErrMsg;

    FloatArray CachedRTDOffsets;
    FloatArray UserLB_Lengths;
    IntArray CachedRTDTransCnt;

    bool IsComposite;
    bool CompCalNeedsDealloc;
    EVO_CalibrationArray CompositeCalObjects;

    unsigned int LookupID;
    // IsComposite is true if this cal object is a composition of other cal objects.
    // Only in that case does the array above have anything in it.

    int ReservedID;			// Unique ID belonging to this Calibration object

    void SetCompCalLoaded(bool loaded);
    void SetCompCalNeedsDealloc();
  
#if defined(PHASE_EXEC_LIB)
    // If this cal object is a composite, then this will create its cal table
    //   1) it will dealloc its table if the CompCalNeedsDealloc flag is set
    //   2) it will create its cal table if it does not exist or if it is out of date
    //   3) it will do both as needed
    // Returns true if update succeeded or was not needed, false if its needed but
    // could not be done due to invalid components
    bool UpdateCompositeCalTable();
#endif
  
    static EVO_Calibration* StandardCalObject;
    
    const EVO_Calibration& operator=(const EVO_Calibration&);
    virtual void DebugDump__vtl(FILE *file = stderr,
                                unsigned int indent = 0,
                                const char* selector = NULL) const;
    virtual void AddAncestor__vtl(const BaseStatusObj*);
    // Check to see if the ancestor being added is an EV_TEST and if so, warn
    // the user if there is already an EV_TEST ancestor in the list. Otherwise,
    // just call the BaseStatusObj::AddAncestor__vtl.

    virtual void SetAncChange__vtl(BaseStatusObj* obj,
                                   const EVO_Status& status,
                                   EVO_StatusData* statData);

        // defined this here from Calibration.cxx for gcc port -Brune 4/2004
	const SharedString*
	GetSharedString(const char* string);

    const char* GetDefaultNotLoadedMsg() const;
  
  protected:

    virtual ~EVO_Calibration();
};

// Because of ExprEnumType, the methodTool uses the name below.
typedef EVO_Calibration::CalibrationMethod CalMethod;
typedef EVO_Calibration::CalibrationMode   CalMode;

/* ***************************************************************************** */

#define EVc_CR		0x1	/* Identifies that a carraige return should be added after token */
#define EVc_STOK	0x2	/* Identifies that the value should be preceeded by the token */

enum evC_CalDataType {
    EVc_Decimal,		/* decimal representation of integer */
    EVc_Hex,			/* hexidecimal representation of integer with preceeding 0x */
    EVc_Float,			/* scientific notation floating point */
    EVc_Voltage,		/* engineering notation for voltage V */
    EVc_Current,		/* engineering notation for currant A */
    EVc_Resistor,		/* engineering notation for resistance Ohm */
    EVc_Time,			/* engineering notation for time in S */
    EVc_LastCalDataType
};

union evC_CalDataUnion {
    int IVal;
    double FVal;

    evC_CalDataUnion (int xx = 0)			{ IVal = xx; };
    evC_CalDataUnion (float xx)				{ FVal = xx; }
    evC_CalDataUnion (double xx)			{ FVal = xx; }
    evC_CalDataUnion &operator = (int xx)		{ IVal = xx; return *this; };
    evC_CalDataUnion &operator = (float xx)		{ FVal = xx; return *this; };
    evC_CalDataUnion &operator = (double xx)		{ FVal = xx; return *this; };
    int operator == (const evC_CalDataUnion &other)	{ return (IVal == other.IVal); };
    int operator != (const evC_CalDataUnion &other)	{ return (IVal != other.IVal); };
    operator int () const				{ return IVal; };
    operator float () const				{ return float (FVal); };
    operator double () const				{ return FVal; };

    const char *Print (evC_CalDataType);
};

struct evC_CalData {
    evC_CalDataUnion Data;	/* Actual data information */
    int Sort;			/* Enum or index that relates to consumer */
};

struct evC_CalFileDef {
    evC_CalDataType DataType;	/* Tells how to save the information, not read it */
    int Sort;			/* Enum or index that relates to consumer */
    int16 Flags;		/* Control flags */
    int16 UserIndex;		/* Used by Load to reorganize the file data in the order of the Sync data */
    const char *Token;		/* Name that is used to identify data */

    void Init ();		/* Sets Token to NULL, DataType to EVc_Decimal, Flags and Sort to 0 */
};

/* The evC_ASCIICalFile class is used to define an ASCII cal file interface that is
   token based. The consumer defines a list of data groups to define it's knowledge
   of the file. Each group is composed of a group name and a list of data descriptions
   that are used as the template for the data. The template is stored in the header of
   the file. The consumer can then broker with the object to save or load the file.
   The object keeps track of the active group identifier and has a syntax for changing
   groups inline. This is good for linear files with lots of redundant information such
   as values per pin. 
   All non recognized tokens on load are ignored and fall into a bit bucket. This is intentional
   and should NOT be changed. There is a requirement to allow cal files to move from
   one revision to another without incompatibility, both directions. Please use caution
   to not break this feature. */

class evC_ASCIICalFile {
    public:
	evC_ASCIICalFile (const char *Description = NULL, const char *Revision = NULL );
	~evC_ASCIICalFile ();

		/* Add another group template and return the group index number. */
	int AddGroup (const char *GroupName, const evC_CalFileDef *GroupDef, int NumDef); 
		/* Get back the information you put in, if you need it */
	const evC_CalFileDef *GetGroupInfo (int GroupNum, int &NumData) const;
		/* Sync to the Groups parsed from the file before loading the data. Will return
		   the number of recognized data keywords. The Sort fields as passed in through
		   the GroupDef field will be used to report the meaning of each data as returned
		   from the LoadData method. */
	int SyncToFile (const char *GroupName, const evC_CalFileDef *GroupDef, int NumDef);
		/* Given the group name, give back the group number */
	int GetGroupNum (const char *GroupName) const;
		/* Give the group number and a data token name, return it's index or -1 if it's not found */
	int GetGroupDefIndex (int GroupNum, const char *DefName) const;
		/* Get GroupName */
	const char *GetGroupName (int GroupNum) const;
		/* Get the current file description string, will be checked against the file on load. */
	const char *GetDescription () const;
		/* Set the file description string, will be copied local so a temparary can be passed in. */
	void SetRevision (const char *rev);
		/* Set the file revision string, will be copied local so a temparary can be passed in. */
	void SetBuildID (const char *buildID);
		/* Set the file build ID string, will be copied local so a temporary can be passed in. */
	void SetDescription (const char *desc);
		/* Open the file for save, create file or clear file, save out revision and group
		   templates, and return TRUE if successful. */
	boolean OpenForWrite (const char *File, const char *Path);
		/* Open the file for load, parse group templates, and return TRUE if successful. */
	boolean OpenForRead (const char *File, const char *Path);
		/* Save a group of data to the file */
	void SaveData (const char *GroupName, const evC_CalData *Data, int NumData, boolean ForceHeader = FALSE);
		/* Get the next group of data from the file during load, returns the active
		   group index or -1 at EOF. */ 
	int LoadData (evC_CalData *Data, int &NumData);
		/* Close off file to finish job. */
	void CloseFile ();
    private:
	VIntArray Cache;		/* Storage for array of data */
 	StringKeeper* GroupNames;/* Array of char * that is the name of each group block */
	VInt2dArray Setup;		/* group index by user setup */
	FILE *FPtr;			/* Stream pointer */
	char *Desc;			/* File description */
	char *Rev;			/* File revision */
	char *BldID;			/* Build ID */
	int ActiveGroup;
	EV_StrBuff SBuff;		/* Cache for strings */
	int LineNo;			/* Line number during parse of file */

	void GenGroup (int GroupNum, boolean DoTemplate = FALSE);
	boolean GenHeader ();
	boolean ParseHeader ();
	int ParseLine (char *buff, char **Strs, int MaxStrs);
	int GetNextLine (FILE *fp, char *buff, int buff_size);
};

/* ***************************************************************************** */
/* ***************************************************************************** */

struct EVk_levels_cal_t;		/* forward declaration */

class evC_LevelsCalFile {
    public:
	evC_LevelsCalFile (int test_head = 1);
	~evC_LevelsCalFile ();

		/* Open the file for save, create file or clear file, save out all header
		   information, and return TRUE if successful. */
	boolean OpenForWrite (const char *File, const char *Path);
		/* Save an array of data to the file */
	void SaveData (const EVk_levels_cal_t *cal_table, int num_elements);
		/* Open the file for load, parse group templates, and return TRUE if successful. */
	boolean OpenForRead (const char *File, const char *Path);
		/* load contents of file into supplied array, return the number of elements. */
	int LoadData (EVk_levels_cal_t *cal_table, int max_elements);
		/* Close off file to finish job. */
	void CloseFile ();
    private:
	evC_ASCIICalFile AF;
	int Head;
	boolean FileOpen;

	void GenHeader ();
};

/* ***************************************************************************** */
/* ***************************************************************************** */

struct EVk_levels_cal_m;		/* forward declaration */

class evC_LevelsCalFileMP {
    public:
	evC_LevelsCalFileMP (int test_head = 1);
	~evC_LevelsCalFileMP ();

		/* Open the file for save, create file or clear file, save out all header
		   information, and return TRUE if successful. */
	boolean OpenForWrite (const char *File, const char *Path);
		/* Save an array of data to the file */
	void SaveData (const EVk_levels_cal_m *cal_table, int num_elements);
		/* Open the file for load, parse group templates, and return TRUE if successful. */
	boolean OpenForRead (const char *File, const char *Path);
		/* load contents of file into supplied array, return the number of elements. */
	int LoadData (EVk_levels_cal_m *cal_table, int max_elements);
		/* Close off file to finish job. */
	void CloseFile ();
    private:
	evC_ASCIICalFile AF;
	int Head;
	boolean FileOpen;

	void GenHeader ();
};

/* ***************************************************************************** */

#define AUTOCAL_PREFIX "ev_AutoCal_"
#define CAL_PRECISION  1e-15

const int NUM_CAL_LEVELS = 6;

class PinCalRec {
private:
    TS_Attr ts_attr;			// TS Attribute information (8 bytes long)
    float levels[NUM_CAL_LEVELS];	// 6 levels values (each float values)
    // Other Calibration Search result data
    PinCalRec (PinCalRec& other);	// Copy constructor not implemented
public:
    PinCalRec (TS_Attr &attr, float levels_data[NUM_CAL_LEVELS]);
    ~PinCalRec ();
    float GetLevelsValue (int which) const;
    PinCalRec &operator= (PinCalRec& other);
    boolean operator== (PinCalRec &other) const;
    boolean operator!= (PinCalRec &other) const;
    void DebugDump (FILE * fout, int indent);
    // Get/Set method for other calibration data
};

class PinCalRecArray : public FlatArray {
private:
    PinCalRecArray (PinCalRecArray &other);		// Copy constructor not implemented
    PinCalRecArray &operator= (PinCalRecArray &other);	// Assignement operator not implemented
public:
    PinCalRecArray (const ev_ShmDebugInfo &debugInfo);
    ~PinCalRecArray ();
    PinCalRec& operator[] (int index);
    PinCalRec& operator[] (int index) const;
    PinCalRec* GetArray () const;

    //Solve of hiding the base class method with the new compiler workshop 6
    void *GetArray (int &NumBytes) const {
      return FlatArray::GetArray(NumBytes); };
      
};

class PinCalibrationInfo : public BaseSharedObject {
private:
    short tester_channel;
    // Any other header information
    PinCalRecArray levels_info;
    PinCalibrationInfo (PinCalibrationInfo &other);		// Copy constrcutor not implemented
    PinCalibrationInfo &operator= (PinCalibrationInfo &other);	// Assignement operator not implemented
public:
    PinCalibrationInfo (short tch);
    ~PinCalibrationInfo ();
    PinCalRec *GetLevelsCal (int which) const;
    int NumPinCalRecs () const;
    void DebugDump (FILE * fout, int indent) const;
};

class FlowNodeRecord {
private:
    short TesterChannel;
    short RecordIndex;
    int Pgid;
    FlowNodeRecord (FlowNodeRecord& other);	// Copy constructor not implemented
public:
    FlowNodeRecord (short TCh, short rec_index, int pgid);
    ~FlowNodeRecord ();
    short GetRecordIndex () const;
    FlowNodeRecord &operator= (FlowNodeRecord &other);
    boolean operator== (FlowNodeRecord &other) const;
    boolean operator!= (FlowNodeRecord &other) const;
    void DebugDump (FILE * fout, int indent) const;
};

class FlowNodeRecordArray : public FlatArray {
private:
    FlowNodeRecordArray(FlowNodeRecordArray &other);		// Copy constructor not implemented
    FlowNodeRecordArray &operator=(FlowNodeRecordArray &other);	// Assignement operator not implemented
public:
    FlowNodeRecordArray (const ev_ShmDebugInfo &debugInfo);
    ~FlowNodeRecordArray ();
    FlowNodeRecord& operator[] (int index);
    FlowNodeRecord& operator[] (int index) const;
    FlowNodeRecord* GetArray () const;

   //Solve of hiding the base class method with the new compiler workshop 6
    void *GetArray (int &NumBytes) const {
      return FlatArray::GetArray(NumBytes); };

};

class FlowNodeCalibrationInfo : public BaseSharedObject {
private:
    EVO_FlowNode *flow_node;
    FlowNodeRecordArray flow_node_info;
    FlowNodeCalibrationInfo *master_info;
    EVO_Calibration *cal_object;
    FlowNodeCalibrationInfo (FlowNodeCalibrationInfo &other);			// Copy constrcutor not implemented
    FlowNodeCalibrationInfo &operator= (FlowNodeCalibrationInfo &other);	// Assignment operator not implemented
public:
    FlowNodeCalibrationInfo (EVO_FlowNode *fn, int num_records);
    ~FlowNodeCalibrationInfo ();
    FlowNodeRecord *GetEntry (int which) const;
    int NumEntry () const;
    void DebugDump (FILE * fout, int indent) const;
};


#endif
