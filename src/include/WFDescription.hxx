#ifndef WFDESCRIPTION_HXX
#define WFDESCRIPTION_HXX
/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

        Module: WFDescription.hxx - WaveForm Descriptor definition

        Created: Don Organ, December 16, 1990
		4 - 14 -92	.MED.	Moved from Waco.hxx and TranslationTypes.hxx

 ***************************************************************************/
#include <stdio.h>

#ifndef STATE_MACHINE_HXX
#include <EVD_StateMachine.hxx>
#endif

#ifndef WAVEFORM_ARRAY_HXX
#include <WaveformArray.hxx>
#endif

#ifndef TS_ATTR_HXX
#include <TS_Attr.hxx>
#endif

#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#ifndef STAGE_DEPENDENCIES
#include <stage_dependencies.h>
#endif

#ifndef CHRPTR_1D_ARRAY_HXX
#include <Chrptr1dArray.hxx>
#endif

#include <register_names.h>

#include <sm_chrptr.hxx>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

#include <dev/UTLWaveformSupport.h>

/* ***************************************************************************** */

typedef unsigned32 TransMajorId;
typedef int16 TransMinorId;

typedef char EV_MarkerMask;


#define EVT_NullMajor		TransMajorId(0xFFFFFFFF)
#define EVT_NullMinor		TransMinorId(-1)
#define EVT_MaxTransitions      16

#define EVT_NullMkMask		EV_MarkerMask(0)
#define	EVT_FullMkMask		EV_MarkerMask(0xFF)
#define EVT_NullMarker		-1
#define EVT_MaxNumMarkers	4
#define EVT_MaxLowSpeedBits	4

#define EVT_TSMinorEntry		UTL_DriveTS		// these are defined in dev/UTLWaveformSupport.h
#define EVT_TIMinorEntry		UTL_EnterUnknown
#define EVT_TIEntryBiggestSize		UTL_NumDriveEnters	/* insure that this is greater to or equal UTL_NumCompareEnters */

/***************************************************************************
                        UTL_StateType
 ***************************************************************************/
 /* The UTL_StateType enum was moved to dev/UTLWaveformSupport.h */

 /* These identify the different states a DUT pin can be in. */

 /* NOTE: All StateTypes marked with #WFC# are being used by the
		Waveform Capture utility also.  */

 /* NOTE: When changing this enumeration, it is required to update the UTL_StateName()
	and UTL_DataState() functions in 4gl/class/TranslationTable/WFDescription.cxx.
	Also update array EVT_DataEdgesX2 defined in 4gl/class/TranslationTable/DNT_TranslationTable.cxx. */		
// May17,04 When increasing elements in enum please update corresponding bit-fields as well.
		
// 20090122 - Lmullen : static struct EVt_EntryEnums[] moved
// to /vobs/src/4gl/class/TranslationTable/TranslationTable.cxx

struct EVT_SimulateValuesT {
    UTL_StateType FGState;			/* forground state */
    UTL_StateType BGState;			/* backgroud state */
    boolean IsON;				/* IO state */
    boolean IsDrive;				/* Drive .vrs. Compare */
};
boolean EVT_SimulateTransition (UTL_StateType, EVT_SimulateValuesT &Rec);

 /* The EVW_InsertionRule enum was moved here from /vobs/objects/include/dev/UTLWaveformSupport.h */

enum EVW_InsertionRule {
    EVW_NormalRule,		/* insert all waveforms created */
    EVW_NoRedundant,		/* do not insert redundant waveforms */
    EVO_MaxInsertionRule
};



enum EV_MarkerBits {
    EV_No_Mkrs =			0x0,
    EV_T1_Mkrs = 			0x1,
    EV_T2_Mkrs = 			0x2,
    EV_T1_T2_Mkrs = 			0x3,
    EV_T3_Mkrs = 			0x4,
    EV_T1_T3_Mkrs = 			0x5,
    EV_T2_T3_Mkrs = 			0x6,
    EV_T1_T2_T3_Mkrs = 			0x7,
    EV_T4_Mkrs = 			0x8,
    EV_T1_T4_Mkrs = 			0x9,
    EV_T2_T4_Mkrs = 			0xA,
    EV_T1_T2_T4_Mkrs = 			0xB,
    EV_T3_T4_Mkrs = 			0xC,
    EV_T1_T3_T4_Mkrs = 			0xD,
    EV_T2_T3_T4_Mkrs = 			0xE,
    EV_T1_T2_T3_T4_Mkrs = 		0xF,
    EV_DPer_Mkrs =			0x10,
    EV_CPer_Mkrs =			0x20
};

typedef union EV_MarkerWord {
	EV_MarkerMask 	arr[EVT_MaxNumMarkers];
	unsigned32	word;

	EV_MarkerWord ()			{ word = 0; };
	EV_MarkerWord (EV_MarkerMask mk1, EV_MarkerMask mk2,
			EV_MarkerMask mk3 = EVT_NullMkMask, EV_MarkerMask mk4 = EVT_NullMkMask);
	EV_MarkerWord (unsigned32 new_word)	{ word = new_word; };

	EV_MarkerMask 	GetCell (int cell)	{ return arr[cell]; };
	void		SetCell (int cell, EV_MarkerMask val)		{ arr[cell] = val; };

} EV_MarkerWord;

/* ***************************************************************************** */
// Transition string items which will be stored in a sorted array and
// searched using a binary search method.
//
class EVT_TILookupItem : public BaseSharedObject
{
public:
	EVT_TILookupItem();
	EVT_TILookupItem(const char *trans, TransMajorId major);
	~EVT_TILookupItem();

	// Comparison operators (used for sorting)
	int operator == (EVT_TILookupItem& other);
	int operator < (EVT_TILookupItem& other);
	int operator > (EVT_TILookupItem& other);
	
	void SetTransitions(char *trans) { Transitions.strcpy( trans, BASE_SHMINFO ); }
	char *GetTransitions() const;
	
	void SetMajor(TransMajorId major) { ti_major = major; }
	TransMajorId GetMajor() { return ti_major; }
	void DebugDump(FILE *fout, int indent)const;



private:
	sm_chrptr Transitions;	// Transition list as a NULL terminated string
	TransMajorId ti_major;		// The associated major used to index the TI_entries array
};

//
// This class implements a simple lookup system for TI waveforms.  Given a TI transition
// list, the associated TI major can be found an used to index into the TI_entries array
// which holds the list of minors.
//
class EVT_TILookup : public BaseSharedObject
{
public:
	EVT_TILookup();
	~EVT_TILookup();

	/* Insert a new transition list, used during xlate table construction */
	TransMajorId Insert(const char *trans);
	
	/* Search for transition list and return the ti_major */
	boolean Find(const char *trans, TransMajorId& major);
	
	/* Add a transition string (used when reconstructing from a flex file */
        void Add(EVT_TILookupItem *item);
	void Sort();
	int GetCount() { return ti_lookup_size; }
	void PreSize (int index) { TILookup.PreSize(index); }
	void SetSorted() { IsSorted = TRUE; }	// Need when lookup is restored from disk

	EVT_TILookupItemArray& GetTILookup() { return TILookup; }	// For testing only!
	void DebugDump(FILE *fout, int indent)const;


	
private:

	// Compare is used by qsort to compare two items
	// Brune 9/2005 -made this a static function in TILookup.cxx to appease the Studio10 compiler
	//static int Compare(const void *item1, const void *item2);

        void TransferBufferToTILookup ();   // transfers the content of TIBuffer to TILookup
	
	EVT_TILookupItemArray TILookup;		// Array of transition list items
	EVT_TILookupItemArray Buffer;            // Temp array, used to construct the TILookup array
        int ti_lookup_size;             // size of TILookup
        int buffer_size;                // size of Buffer
        boolean IsSorted;               // flag indicating that the TILookup array is sorted
};


/* *****************************************************************************
	
   ***************************************************************************** */

/*  The struct EV_WFLocator has been interchangeably used as unsigned32 in many places,
    because of which it is difficult to grow this structure without modifying the
    code at many other places. So, I have changed the int16 major to 20 bits
    and int16 minor to 12 bits. This is in sync with the Attribute class in which, the size of
    TransMajorId is increased to int32 (of which only 20 bits are used) and TransMinorId
    is int16 (of which only 12 bits are used).
 */
	struct _locator_{
		    BITFIELD2(
			unsigned int major:20,
			unsigned int minor:12
		    )
		} ;

struct EV_WFLocator {
        union {
		int32 word;
		_locator_ locator;
        };
	EV_WFLocator (TransMajorId maj, TransMinorId min) { locator.major = maj & 0xFFFFF; locator.minor = min & 0xFFF;}
	EV_WFLocator (int32 Word) { word = Word;}
	~EV_WFLocator () {}

      // diana - I added these for the updates to EVW_WFSequentialArray
	EV_WFLocator () { word = 0; }
	EV_WFLocator& operator=(const EV_WFLocator& other) { word = other.word;	return *this;}

};


/* Entry data bits */
struct entry_bits {
	unsigned8 table_type     	: 3;		/* Drive, Compare or Combined */
	unsigned8 tester_specific	: 1;		/* Is entry for TS or TI? */
   	unsigned8 marker_usage  	: 4;		/* this is for quick indexing into the MarkerEnumStruct */
	unsigned8 processed       	: 1;		/* Has this entry been processed? Checked during translation table generation. */
	unsigned8 exec_mode     	: 5;		/* Execution mode, HFM, FDM, EWM etc */
	unsigned8 hfm           	: 2;		/* Indicator if the entry supports hfm formats (DMM/TMM/QMM) */
};

class TSEntryFileData;
class TIEntryFileData;

/* *****************************************************************************
		TranslationTable
   ***************************************************************************** */
/*
 * A translation table is no longer used. The class is not removed completely because
 * of issues with MakeObject.
 */
class TSEntryFileData;
class TIEntryFileData;
class TILookupFileData;

class TranslationTable : public BaseSharedObject {

	public:
        enum TTableType { Drive, Compare, Combined };

	TranslationTable(TTableType type, EVP_ExecutionMode mode, int symbol_lookup_size = UCHAR_MAX);
	~TranslationTable();

	static int FilterEdgeMark (char *ret, char *in, int num_tr);
        static UTL_StateType EVt_GetEnterType (int etype, TTableType type);
};



/* *****************************************************************************
		EV_WaveformDescriptor()
   ***************************************************************************** */
class TranslationTable;
class EV_WFDescriptor : public BaseSharedObject {
    private:
   	unsigned short number_of_transitions;
	TS_Attr Attr;
	/*
	 * These are lists of transitions, indexed by various entry states. Each byte of the EVW_ResizeableByte
	 * represents a waveform transition which will be casted to a UTL_StateType. The first row is the 
	 * TS waveform. The next 5 rows are for supporting various entry states via TI.
	 */
	EVW_ResizeableByte Transitions[EVT_TIEntryBiggestSize];	
	/*
	 * Tells which marker will be used for which transition. As many markers as the number of bytes (or states)
 	 * in the EVW_ResizeableByte array above. Will be casted to reg_names enum.
	 */
    	EVW_ResizeableShort Markers;
	/*
	 * The first row is the TS minor id corresponding if the waveform descriptor is used on the TS side. The
	 * rest of the rows comes from the TI side of the translation table.
	 */
	TransMinorId Minors[EVT_TIEntryBiggestSize];			
	EVW_ResizeableByte LSSignature;					/* low speed used by this waveform */
	unsigned short TrLevel;						/* Translation importance level */
 	unsigned short NumSCEdges;					/* Number of Sync repeats */
	
    public:
	EV_WFDescriptor ();
	~EV_WFDescriptor ()	{ };

	int		NumTransitions () const;

	const TS_Attr  &GetAttr () const;
	TransMinorId    GetMinor (int enter_type = 0) const;
        void	        SetMinor (TransMinorId, int enter_type = 0);

	char *		GetTransitionArray (int enter_type = 0) const;
	short  		GetMarker (int which) const;

	static int	GenUserDriveWaveform(int which, const char *in, char *out, int len);
	static int	GenUserCompareWaveform(int which, const char *in, char *out, int len);

	int *		GetLSSignature () const;
	void 		SetLSSignature (EVW_ResizeableByte &sig);
	void 		SetLSSignature (int *sign, int size);

	int		GetTransLevel () const;
	void		SetTransLevel (int level);
	int		GetNumSyncReps () const;
	void		SetNumSyncReps (int reps);

	void 		DebugDump (FILE *fout=stderr, int indent=0) const;

};
inline int EV_WFDescriptor::NumTransitions() const				{ return number_of_transitions; };
inline const TS_Attr &EV_WFDescriptor::GetAttr() const 				{ return Attr; };
inline TransMinorId EV_WFDescriptor::GetMinor (int enter_type) const 		{ return Minors[enter_type]; };
inline void EV_WFDescriptor::SetMinor (TransMinorId ts_minor, int enter_type)	{ Minors[enter_type] = ts_minor; };
inline char *EV_WFDescriptor::GetTransitionArray (int enter_type) const		{ return (char *)Transitions[enter_type].GetArray (); }; 
inline int *EV_WFDescriptor::GetLSSignature () const				{ return (int *) LSSignature.GetArray (); };
inline void EV_WFDescriptor::SetTransLevel (int level)		                { TrLevel = static_cast<unsigned short>((level > 1) ? level : 0); };
inline void EV_WFDescriptor::SetNumSyncReps (int reps)				{ NumSCEdges = static_cast<unsigned short>((reps > 1) ? reps : 0); };
inline void EV_WFDescriptor::SetLSSignature (EVW_ResizeableByte &sig) 		{ LSSignature.Assign(sig, BASE_SHARED_SHMINFO); };
inline void EV_WFDescriptor::SetLSSignature (int *sig, int size) 
{
    LSSignature.PreSize ((size * (int)sizeof (int)) - 1, BASE_SHARED_SHMINFO);
    (void) memcpy (LSSignature.GetArray (), sig, size * sizeof (int));
}
inline short EV_WFDescriptor::GetMarker (int which) const			
{ 
    short *markers = (short *)Markers.GetArray ();
    return markers[which]; 
}

extern char * EVt_FormatName (const TS_Attr & attr);

// ***************************************************************************** 
// EV_WaveformValidate object.
// This object is used by the WaveformTable classes to validate waveform usage.
// The events are stored as characters even though they contain UTL_StateType values.

class EV_WaveformValidate : public BaseSharedObject {
    public:
	enum WFV_TableType { Drive, Compare };

	EV_WaveformValidate(WFV_TableType type = EV_WaveformValidate::Drive);
	~EV_WaveformValidate();

				// Submit waveform usage in terms of TI lookup (array of events). For each hardware type the
				// reverse lookup information is submitted which will be passed back as part of waveform resolve.
				// Will return -1 upon any error on input. Will return wf_index upon success. It expects event
				// string is terminated with a zero (UTL_FIRST_STATE).
	int AddWaveform(int hw_index, const char *events, int hwtype_data);
				// Get the validate type back out.
	EV_WaveformValidate::WFV_TableType GetWaveformType() const;
				// Get the total number of hardware types submitted
	int GetNumHardwareTypes() const;
				// Get the hardare type at specified location (between 0 and value from GetNumHardwareTypes() inclusive).
	int GetHardwareType(int hw_index) const;
				// Get user name based off hw_index
	const char *GetUserName(int hw_index) const;
				// Get hardware index based off specified hardware type and user name. If user_name is not
				// specified the index of the first user name for the hardware type will be returned.
	int GetHardwareIndex(int hwtype, const char *user_name = NULL) const;

				// Get the total number of unique waveforms submitted
	int GetNumWaveforms() const;
				// Get the list of events for the specified location (between 0 and value from GetNumWaveforms() inclusive).
				// If invalid index the method will return NULL.
	const char *GetWaveformEvents(int wf_index) const;
				// Check validity of waveform based off specified waveform index and optional hardware type and user name.
	bool ValidWaveform(int wf_index, int hw_type = -1, const char *user_name = NULL) const;
				// Get a string of user names for the specified waveform index. This is used for use model presentation. All
				// user strings that are valid on this waveform will be returned, delimted by commas. If the waveform index
				// is not valid this will return an empty string. The string has limited persistance and should be copied.
	const char *GetUserNameString(int wf_index) const;
				// Get hardware type based data based off specified waveform index and hardware index, returns -1 upon invalid input
	int GetHWTypeData(int wf_index, int hw_index) const;
				// Find a waveform index based off specified events and return the index. Will return -1 if waveform is not found.
	int FindWaveform(const char *events) const;

	void PreSize(int index);
				// Will allocate a user_name for this hw_type if not already done. Will return the hw_index allocated or -1 upon error.
	int ReportUserName(int hw_type, const char *user_name);

	void DebugDump (FILE *fout=stderr, int indent=0) const;
    private:
	EVT_TILookup Lookup;			// Lookup table
	WFV_TableType TableType;		// Drive or Compare
	IntArray HWType2Index;			// Indexed by hwtype, contains hwtype index
	IntArray Index2HWType;			// Indexed by hwtype index, contains hwtype 
	int NumWFs;				// total number of unique waveforms
	Chrptr1dArray Events;			// Array of events, one per waveform index
	IntArray ValidFlags;			// Array of valid flags, one bit per hwtype index, 32 maximum which is a limitation
	Int2dArray HWTypeData;			// Array of hwtype user data indexed by wf_index and hwtype index
	Chrptr1dArray UserNames;		// Array of user names indexed by hw_index
	IntArray HWTypeLinkList;		// Array of hw_indexes index by hw_index. Used to find all hw_indexes related to a specific hwtype

	int  FindTail(int hw_index) const;	// administration method
	void Zap();				// administration method
	EV_WaveformValidate(const EV_WaveformValidate &);			// make it unavailable
	EV_WaveformValidate &operator = (const EV_WaveformValidate &);		// make it unavailable
};

#endif
