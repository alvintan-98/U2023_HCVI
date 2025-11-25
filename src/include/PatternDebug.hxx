///////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Brian D.Paulson (brianp)
// Module:      PatternDebug.hxx
// Created:     4 23, 2003
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              04/23/03       Initial implementation by brianp
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/pat_support/PatternDebug.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef PATTERNDEBUG_HXX
#define PATTERNDEBUG_HXX

#include <EVO_Msd.hxx>
#include <TIPattern.hxx>
//class ostream;
#include <VirtNamePool.hxx>
#include <string.h>
#include <byteswap.h>
#include <WFCapture.hxx>

enum evpd_error {
     EVPD_InvalidSegId = -1,
     EVPD_NoError = 0,
     EVPD_ErrMissingThread,
     EVPD_ErrNoSegments,
     EVPD_ErrPgidReusedOrGroup,
     EVPD_ErrNoPins,
     EVPD_ErrStartOutOfTimeRange,
     EVPD_ErrEndBeforeStart,
     EVPD_ErrNoCycles,
     EVPD_ErrNoVectorMap,
     EVPD_ErrMissingPatternLV,
     EVPD_ErrBadCpmPattern,
     EVPD_ErrInvalidPatternName,
     EVPD_ErrInvalidPgid,
     EVPD_ErrPatternIndexMismatch,
     EVPD_ErrMissingLookup,
     EVPD_ErrNoWorkspace,
     EVPD_ErrInvalidCycleNum,
     EVPD_ErrBadHWWaveforms,
     EVPD_ErrCpmDpmLookupProblem,
     EVPD_ErrCpmBadExternalJump,
     EVPD_ErrCpmStackFull,
     EVPD_ErrCpmIndirectJump,
     EVPD_ErrCpmConditionalJump,
     EVPD_ErrUserReset,
     EVPD_ErrInfiniteJump,
     EVPD_ErrInfiniteCondJump,
     EVPD_ErrInternalObjErr
};



enum EVD_Command {
    EVD_ExecPattern,			/* re-execute the pattern and collect fails */
    EVD_CollectFails,			/* collect fails from previous execution */
    EVD_ObjectUpdate,			/* update all objects to hardware */
    EVD_HWWaveforms,			/* collect hardware waveforms - response & scope */
    EVD_ApplyFlags,                     /* Apply user changes to pattern flags */
    EVD_QueryFlag,                      /* Read pattern flag from hardware */
    EVD_SimTimingData,                  /* Get the simulate mode timing inforation */
    EVD_MaxCommand
};

		/* The following status enums will be passed back in the 2nd parameter
		   of the Notify method which will pass them onto WindowNotify to the
		   tools. The tool must register with the object to receive these commands.
	 	   The 3rd and 4th parameters are used as parameters for these notifications. */
enum EVD_NotifyStatus {
    EVD_StatusMessage,			/* Use 4th param to ask GetMessageStr for the string. */
    EVD_ExecPatStatus,			/* NFails in 3rd param, use GetMessageStr with 4th param. */
    EVD_ColFailsStatus,			/* NFails in 3rd param, use GetMessageStr with 4th param. */
    EVD_ObjUpdateStatus,		/* boolean in 3rd param, use GetMessageStr with 4th param. */
    EVD_FlagApplyStatus,		/* boolean in 3rd param, use GetMessageStr with 4th param. */
    EVD_FlagReadStatus,		        /* boolean in 3rd param, use GetMessageStr with 4th param. */
    EVD_ErrorMessage,			/* Use 4th param to ask GetMessageStr for the string. */
    EVD_WaveformReadComplete            /* Use the 3rd param to return the status of retrieving the waveform data */
};

union EVD_PinFailInfo {
    unsigned32 Word;
    struct {
	BITFIELD2(
	    unsigned32 Pin          : 12,
	    unsigned32 Fail         : 20
	)
    } Bits;
};

class EVD_SegInfo;
class EVD_SegVMap;
class EVD_StreamEngine;
class EVO_PatternDebug;
class EVD_PatDebugDataSet;
class EVD_SetupDef;
class EVD_StreamPtrArray;
class EVD_HWWaveformData;
class EVD_SimTimingInfo;

//
// class EVD_HeaderStream
//
// Class stores basic period, time, cycle, and pattern data in an array
// of structures which map the referenced cycles.  The structure contains a
// name pool to store the pattern names referenced by this group of data.
// The class is used for members of the EVD_SegInfo class
//

struct EVD_HeaderStruct {
    int64 Period;
    int64 Time;
    unsigned32 Cycle;
    int16 PatNameIds;
    unsigned32 PatOffsets;
    unsigned32 EvoLine;
    int32 ScanBit;
    unsigned Spare	:	29;
    unsigned EditFlag   :       2;
    boolean PassFail	:	1;
};

#define EVD_WORDS_PER_HEADER_STRUCT	(sizeof(EVD_HeaderStruct)/sizeof(int32))

class EVD_HeaderStream {
    public:
	EVD_HeaderStream ();
	EVD_HeaderStream (const EVD_HeaderStream &);
	~EVD_HeaderStream ();
	
	EVD_HeaderStream &operator = (const EVD_HeaderStream &);

	void Zap ();				/* Clean it up */
	void PreSize (int loc);
	EVD_HeaderStruct *GetArray ();

	int16 AllocPatName (const char *name);
	int16 FindPatName (const char *name) const;
        const char *GetPatName (int16 id) const;

	EVD_HeaderStruct &operator[] (int num);
	const EVD_HeaderStruct &operator[] (int num) const;
    private:
	VIntArray Data;
	VNamePool Names;

};  // end EVD_HeaderStream


//
// class EVD_GeneralStream
//
// Class stores a list of strings associated with referenced cycles. The list
// may contain alot of duplicates or be sparsely populated so a name pool is
// is used to store the strings.
// The class is used for members of the EVD_SegInfo class
//

class EVD_GeneralStream {
    public:
	EVD_GeneralStream ();
	EVD_GeneralStream (const EVD_GeneralStream &);
	~EVD_GeneralStream ();
	
	EVD_GeneralStream &operator = (const EVD_GeneralStream &);

	void Zap ();				/* Clean it up */
	void PreSize (int loc);
	int *GetArray ();

        void SetLoaded();
        boolean IsLoaded();
	int16 AllocString (const char *name);
	int16 FindString (const char *name) const;
        const char *GetString (int16 id) const;

	int &operator[] (int num);
	const int &operator[] (int num) const;
    private:
        int DataLoaded;
	VIntArray Data;
	VNamePool Names;

}; // end EVD_GeneralStream

inline boolean EVD_GeneralStream::IsLoaded() {return ((DataLoaded) ? TRUE : FALSE); }
inline void    EVD_GeneralStream::SetLoaded() {DataLoaded = 1; }


//
// class EVD_PinDataStream
//
// Class stores a array of basic pin information in an array of structures for
// referenced pins. The pin names are stored in a name pool.
// The class is used for members of the EVD_SegInfo class.
//

struct EVD_PinDataStruct {
    int16    PinName;
    unsigned TesterChannel   : 12;
    unsigned Mux             : 2;
    unsigned Dir             : 2;
};

#define EVD_WORDS_PER_PINDATA_STRUCT	(sizeof(EVD_PinDataStruct)/sizeof(int32))


class EVD_PinDataStream {
    public:
	EVD_PinDataStream ();
	EVD_PinDataStream (const EVD_PinDataStream &);
	~EVD_PinDataStream ();
	
	EVD_PinDataStream &operator = (const EVD_PinDataStream &);

	void Zap ();				/* Clean it up */
	void PreSize (int loc);
    int Largest();
    // GEO
    int GetDataSize();

	int16 AllocPinName (const char *name);

	EVD_PinDataStruct &operator[] (int num);
	const EVD_PinDataStruct &operator[] (int num) const;
    private:
	VIntArray Data;
	VNamePool Names;

};  // end EVD_PinDataStream

inline int EVD_PinDataStream::Largest() {return (Data.LargestDefined()/EVD_WORDS_PER_PINDATA_STRUCT); }

class EVD_DriveStream;
struct EVD_DriveStruct;
class EVD_CompareStream;
struct EVD_CompareStruct;
class EVD_ResponseStream;
struct EVD_ResponseStruct;
class EVD_ScopeStream;
struct EVD_ScopeStruct;

typedef int EVD_StreamHandle;
extern const int64 EVD_DEFAULT_EVENT_TIME;
extern const EVD_StreamHandle EVD_NullStreamHandle;
extern const int32 EVD_DefaultStreamGroup;

// EVD_StreamType defines the type of the stream, Drive, Compare, etc.

enum EVD_StreamType {
    EVD_DriveStreamType,
    EVD_CompareStreamType,
    EVD_ResponseStreamType,
    EVD_ScopeStreamType,
    EVD_MaxStreamType
};

const char *EVD_StreamTypeString (EVD_StreamType type);

// EVD_BaseStream is the base class for all stream types contained in 
// EVD_VWFDataLog so the streams can be stored as an array of pointers
// to streams.  EVD_BaseStream contains everything required for a generic
// stream including the event data array, stream type, and handle.
// That said a EVD_BaseStream object in itself is useless at this time
// because there is no struct associated with the data.  The data is just
// as array of int's. The derived objects should be created not the base
// object. There is a method for each derived stream type to cast the
// stream to the specific stream pointer.

class EVD_BaseStream {
    public:

	EVD_BaseStream (EVD_StreamType type, EVD_StreamHandle handle, int32 pin_index, int32 group);
	EVD_BaseStream (const EVD_BaseStream &other);
	virtual ~EVD_BaseStream ();

	EVD_BaseStream &operator= (const EVD_BaseStream &other);

	void PreSize (int num_events);

		// Get the stream type.  Type cannot be changed, so only a Get method is required.
	EVD_StreamType GetType () const;


		// Get and Set the stream PinIndex.
	int32 GetPinIndex () const;

		// Get and Set the stream group.
	int32 GetGroup () const;

		// Get and Set the stream done flag.
	void SetDone (boolean done);
	boolean GetDone () const;

	// WARNING: If you change the number of events in a stream you must
	// call SetNumEvents when done.  The number of events is cached for
	// performance reasons.

		// Methods that require the object be a certain type.
		// All methods will return NULL if the Type doesn't match the method.
	virtual const EVD_DriveStream *GetDriveStreamPtr () const;
	virtual EVD_DriveStream       *GetDriveStreamPtr ();
	virtual const EVD_DriveStruct *GetDriveArray () const;
	virtual EVD_DriveStruct       *GetDriveArray ();

	virtual const EVD_CompareStream *GetCompareStreamPtr () const;
	virtual EVD_CompareStream       *GetCompareStreamPtr ();
	virtual const EVD_CompareStruct *GetCompareArray () const;
	virtual EVD_CompareStruct       *GetCompareArray ();

	virtual const EVD_ResponseStream *GetResponseStreamPtr () const;
	virtual EVD_ResponseStream       *GetResponseStreamPtr ();
	virtual const EVD_ResponseStruct *GetResponseArray () const;
	virtual EVD_ResponseStruct       *GetResponseArray ();

	virtual const EVD_ScopeStream *GetScopeStreamPtr () const;
	virtual EVD_ScopeStream       *GetScopeStreamPtr ();
	virtual const EVD_ScopeStruct *GetScopeArray () const;
	virtual EVD_ScopeStruct       *GetScopeArray ();

		// SetStreamFailed and GetStreamFailed are only valid for Compare streams.
	virtual void    SetStreamFailed (boolean failed);	// FALSE = Passed / TRUE = Failed
	virtual boolean GetStreamFailed () const;		// FALSE = Passed / TRUE = Failed

		// The following functions are only valid for Scope streams.
	virtual void   SetStreamResolution (double resolution);
	virtual double GetStreamResolution () const;
	virtual void   SetStreamLow (double low);
	virtual double GetStreamLow () const;
	virtual void   SetStreamHigh (double high);
	virtual double GetStreamHigh () const;

	virtual int     GetEventSize () const;
	virtual int     GetNumEvents () const;
	virtual int     GetNumEventsCalc () const;    // Call LargestDefined () on array.  Do not use NumEvents member.
	virtual void    SetNumEvents ();              // Set the NumEvents member when stream is filled
	virtual boolean ValidEvent (int event) const; // Default behavior should be fine
	virtual boolean DeleteEvent (int event);
	virtual boolean AddEvent (int index, int64 time, int32 ievent);

		// Returns the Time struct member of the requested event, EVD_DEFAULT_EVENT_TIME on error.
	virtual int64 GetEventTime (int event) const;

		// Returns the event index of the event closest to the specified time.  If and event does not fall
		// exactly on the specified time then the closest event in the specified search direction is returned.
		// Returns -1 on error.
	virtual int FindEvent (int64 time, EVW_WFSearchDir direction=EVW_WF_FORWARD) const;

	void Save (FILE *fileptr) const;
	void Load (FILE *fileptr);

	static boolean CollectDataFromFile (FILE *fileptr, boolean resetfile, EVD_StreamType &type,
		EVD_StreamHandle &handle, int &pinindex, int &group);

	virtual void DebugDump (FILE *file, int indent) const;
	virtual void DebugDump_dbg () const;

		// Conversion to and from double to int64
	static double TicksToTime(int64 val);
	static int64 TimeToTicks(double val);

    private:

	EVD_BaseStream ();	// Default constructor is not valid

	VIntArray        Data;         // Actual stream data
	EVD_StreamType   Type;         // Stream type
	EVD_StreamHandle Handle;       // Index in EVD_VWFDataLog::StreamArray
	int32            PinIndex;     // Index into EVD_SegInfo::PinInfoArray, the pin this stream belongs to
	int32            Group;        // Stream group this stream belongs to on the specified pin
	int32            NumEvents;    // Cached number of events in Data
	boolean          Done;         // Is the stream complete and the data ready to read

    friend class EVD_DriveStream;
    friend class EVD_CompareStream;
    friend class EVD_ResponseStream;
    friend class EVD_ScopeStream;
};

enum EVD_LowSpeedSettings {
    EVD_LS_NO_LOW_SPEED =  0,
    EVD_LS_D_LOW =       0x1,
    EVD_LS_D_HIGH =      0x2,
    EVD_LS_D_OFF =       0x3,
    EVD_LS_D_ON =        0x4,
    EVD_LS_DRV_MASK =    0x7,
    EVD_LS_C_ACTIVE =   0x10,
    EVD_LS_C_FLOAT =    0x20,
    EVD_LS_C_MASK =     0x30,
    EVD_LS_CMP_MASK =   0x30,
    EVD_LS_DIR_IN =    0x100,
    EVD_LS_DIR_OUT =   0x200,
    EVD_LS_DIR_MASK =  0x300,
    EVD_LS_DR_MUX =    0x400,
    EVD_LS_CMP_MUX   = 0x500,
    EVD_LS_DR_DIFF =  0x1000,
    EVD_LS_CMP_DIFF = 0x2000
};

//
// class EVD_DriveStream
//
// Class stores drive events and the time offsets for each event
//

enum EVD_DriveEvent {
    EVD_D_NO_ACTION,
    EVD_D_LOW,
    EVD_D_HIGH,
    EVD_D_OFF,
    EVD_D_PREV,
    EVD_D_PERIOD_MARK,
    EVD_D_ERROR,
    EVD_D_UNKNOWN,
    EVD_D_MAX_DRIVE
};

const char *EVD_DriveEventString (EVD_DriveEvent event);

struct EVD_DriveStruct {
    int64           Time;
    EVD_DriveEvent  Event;
    int32           Spare;
};

class EVD_DriveStream : public EVD_BaseStream {
    public:

	EVD_DriveStream (EVD_StreamHandle handle, int32 pin_index, int32 group);
	EVD_DriveStream (const EVD_DriveStream &other);
	virtual ~EVD_DriveStream ();

	EVD_DriveStream &operator= (const EVD_DriveStream &other);

	const EVD_DriveStruct &operator[] (int event) const;
	EVD_DriveStruct       &operator[] (int event);

	// WARNING: If you change the number of events in a stream you must
	// call SetNumEvents when done.  The number of events is cached for
	// performance reasons.

	virtual const EVD_DriveStream *GetDriveStreamPtr () const;
	virtual EVD_DriveStream       *GetDriveStreamPtr ();
	virtual const EVD_DriveStruct *GetDriveArray () const;
	virtual EVD_DriveStruct       *GetDriveArray ();

	virtual int   GetEventSize () const;
	virtual int   GetNumEventsCalc () const;

		// Returns the Time struct member of the requested event, EVD_DEFAULT_EVENT_TIME on error.
	virtual int64 GetEventTime (int event) const;

	virtual boolean AddEvent (int index, int64 time, int32 ievent);

	virtual void DebugDump (FILE *file, int indent) const;
	virtual void DebugDump_dbg () const;

	static boolean         IsDriveEvent (UTL_StateType state);
	static EVD_DriveEvent  GetEvent (UTL_StateType state);
        static EVD_DriveEvent  AdjustEventForLowSpeed (EVD_LowSpeedSettings low_speed_settings, EVD_DriveEvent event);
        static void            FilterEvents (EVD_DriveStruct *event_array, int num_events, EVD_LowSpeedSettings low_speed_settings = EVD_LS_NO_LOW_SPEED);

    private:

	EVD_DriveStream ();	// Default Constructor is not valid
};

//
// class EVD_CompareStream
//
// Class stores compare events and the time offsets for each event
//

enum EVD_CompareEvent {
    EVD_C_NO_STATE,
    EVD_C_HIGH,
    EVD_C_LOW,
    EVD_C_FLOAT,
    EVD_C_VALID,
    EVD_C_WIN_HIGH,
    EVD_C_WIN_LOW,
    EVD_C_WIN_FLOAT,
    EVD_C_WIN_VALID,
    EVD_C_WIN_CONT_HIGH,
    EVD_C_WIN_CONT_LOW,
    EVD_C_WIN_CONT_FLOAT,
    EVD_C_WIN_CONT_VALID,
    EVD_C_WIN_CLOSE,
    EVD_C_PERIOD_MARK,
    EVD_C_ERROR,
    EVD_C_MAX_COMPARE
};

const char *EVD_CompareEventString (EVD_CompareEvent event);

struct EVD_CompareStruct {
    int64             Time;
    EVD_CompareEvent  Event;
    int32             Failed;
};

class EVD_CompareStream : public EVD_BaseStream {
    public:

	EVD_CompareStream (EVD_StreamHandle handle, int32 pin_index, int32 group);
	EVD_CompareStream (const EVD_CompareStream &other);
	virtual ~EVD_CompareStream ();

	EVD_CompareStream &operator = (const EVD_CompareStream &other);

	const EVD_CompareStruct &operator[] (int event) const;
	EVD_CompareStruct       &operator[] (int event);

	// WARNING: If you change the number of events in a stream you must
	// call SetNumEvents when done.  The number of events is cached for
	// performance reasons.

	virtual const EVD_CompareStream *GetCompareStreamPtr () const;
	virtual EVD_CompareStream       *GetCompareStreamPtr ();
	virtual const EVD_CompareStruct *GetCompareArray () const;
	virtual EVD_CompareStruct       *GetCompareArray ();

	virtual void    SetStreamFailed (boolean failed);	// FALSE = Passed / TRUE = Failed
	virtual boolean GetStreamFailed () const;		// FALSE = Passed / TRUE = Failed

	virtual int   GetEventSize () const;
	virtual int   GetNumEventsCalc () const;

		// Returns the Time struct member of the requested event, EVD_DEFAULT_EVENT_TIME on error.
	virtual int64 GetEventTime (int event) const;

	virtual void DebugDump (FILE *file, int indent) const;
	virtual void DebugDump_dbg () const;

	static boolean           IsCompareEvent (UTL_StateType state);
	static EVD_CompareEvent  GetEvent (UTL_StateType state);
        static EVD_CompareEvent  AdjustEventForLowSpeed (EVD_LowSpeedSettings low_speed_settings, EVD_CompareEvent event);

    private:

	EVD_CompareStream ();	// Default Constructor is not valid

	boolean StreamFailed;
};

//
// class EVD_ResponseStream
//
// Class stores hardware sampler events and the time offsets for each event
//

enum EVD_ResponseEvent {
    EVD_R_LOW,
    EVD_R_FLOAT,
    EVD_R_HIGH,
    EVD_R_ERROR,
    EVD_R_MAX_RESPONSE
};

const char *EVD_ResponseEventString (EVD_ResponseEvent event);

struct EVD_ResponseStruct {
    int64             Time;
    EVD_ResponseEvent Event;
    int32             Spare;
};

class EVD_ResponseStream : public EVD_BaseStream {
    public:

	EVD_ResponseStream (EVD_StreamHandle handle, int32 pin_index, int32 group);
	EVD_ResponseStream (const EVD_ResponseStream &other);
	virtual ~EVD_ResponseStream ();

	EVD_ResponseStream &operator = (const EVD_ResponseStream &other);

	const EVD_ResponseStruct &operator[] (int event) const;
	EVD_ResponseStruct       &operator[] (int event);

	// WARNING: If you change the number of events in a stream you must
	// call SetNumEvents when done.  The number of events is cached for
	// performance reasons.

	virtual const EVD_ResponseStream *GetResponseStreamPtr () const;
	virtual EVD_ResponseStream       *GetResponseStreamPtr ();
	virtual const EVD_ResponseStruct *GetResponseArray () const;
	virtual EVD_ResponseStruct       *GetResponseArray ();

	virtual int   GetEventSize () const;
	virtual int   GetNumEventsCalc () const;

		// Returns the Time struct member of the requested event, EVD_DEFAULT_EVENT_TIME on error.
	virtual int64 GetEventTime (int event) const;

	virtual void DebugDump (FILE *file, int indent) const;
	virtual void DebugDump_dbg () const;

	static EVD_ResponseEvent  GetEvent (UTL_StateType state);

    private:

	EVD_ResponseStream ();	// Default Constructor is not valid
};

//
// class EVD_ScopeStream
//
// Class stores hardware sampler events and the time offsets for each event
//

struct EVD_ScopeStruct {
    int64 Time;
    float Event; // This is the float level
    int32 Spare;
};

class EVD_ScopeStream : public EVD_BaseStream {
    public:

	EVD_ScopeStream (EVD_StreamHandle handle, int32 pin_index, int32 group);
	EVD_ScopeStream (const EVD_ScopeStream &other);
	virtual ~EVD_ScopeStream ();

	EVD_ScopeStream &operator = (const EVD_ScopeStream &other);

	const EVD_ScopeStruct &operator[] (int event) const;
	EVD_ScopeStruct       &operator[] (int event);

	// WARNING: If you change the number of events in a stream you must
	// call SetNumEvents when done.  The number of events is cached for
	// performance reasons.

	virtual const EVD_ScopeStream *GetScopeStreamPtr () const;
	virtual EVD_ScopeStream       *GetScopeStreamPtr ();
	virtual const EVD_ScopeStruct *GetScopeArray () const;
	virtual EVD_ScopeStruct       *GetScopeArray ();

	virtual void   SetStreamResolution (double resolution);
	virtual double GetStreamResolution () const;
	virtual void   SetStreamLow (double low);
	virtual double GetStreamLow () const;
	virtual void   SetStreamHigh (double high);
	virtual double GetStreamHigh () const;

	virtual int   GetEventSize () const;
	virtual int   GetNumEventsCalc () const;

		// Returns the Time struct member of the requested event, EVD_DEFAULT_EVENT_TIME on error.
	virtual int64 GetEventTime (int event) const;

	virtual void DebugDump (FILE *file, int indent) const;
	virtual void DebugDump_dbg () const;

    private:

	double Resolution;
	double Low;
	double High;

	EVD_ScopeStream ();	// Default Constructor is not valid
};

//
// class EVD_EventCache
//
// Keeps events in proper order while filling in drive and compare streams.
// All events pass through this class before going into a stream.  The main
// objective is to keep extended period events in the proper cycle.
//

enum EVD_DriveState {
    EVD_DS_OFF,
    EVD_DS_ON,
    EVD_DS_UNKNOWN

};

class EVD_FailData;		/* forward reference */

class EVD_EventCache {
    public:
	EVD_EventCache (int pgid);
	EVD_EventCache (int pgid, int pgidmux);
	EVD_EventCache (EVD_EventCache &);
	~EVD_EventCache ();


	/* NextCycle adds the events for the current cycle and sets up the cycle
	 * info (RefTime and Period).  Also, returns if this cycle failed so
	 * the stream can be set as failed.
	 */
	boolean NextCycle (int64 ref_time, int64 period,
		EVw_TimesetData timeset, boolean drive, boolean compare,
		const EVD_FailData *fail_data, EVD_LowSpeedSettings low_speed_settings = EVD_LS_NO_LOW_SPEED);
        boolean AddMuxEvents (EV_Pgid pgid, EVw_TimesetData timeset, boolean drive, boolean compare,
		const EVD_FailData *fail_data, EVD_LowSpeedSettings low_speed_settings = EVD_LS_NO_LOW_SPEED);

	void NextCycleError (int64 ref_time, int64 period, boolean drive, boolean compare);
	void PostEvents (EVD_DriveStruct *drive,
		int &num_drive,
		boolean add_carry,
		EVD_CompareStruct *compare,
		int &num_compare);
	void PostEventsSplit (boolean odd,
		EVD_DriveStruct *drive,
		int &num_drive,
		boolean add_carry,
		EVD_CompareStruct *compare_a,
		int &num_compare_a,
		EVD_CompareStruct *compare_b,
		int &num_compare_b);


    private:
	int64 RefTime;
	int64 Period;
	VIntArray DriveEvents;
	VIntArray CompareEvents;
	int NumDrive;
	int NumCompare;
	EVD_DriveEvent LastDrive;
	EVD_DriveState DriveState;
	int Pgid;
	int PgidMux;

	void PreSizeDrive (int num);
	void PreSizeCompare (int num);

	EVD_DriveStruct *GetDriveArray ();
	EVD_CompareStruct *GetCompareArray ();

	void SortDrive ();
	void SortCompare ();

	void RemoveFromDrive (int num);
	void RemoveFromCompare (int num);

	void CheckEvent (EVD_DriveEvent &event);
	EVD_DriveEvent GetCarryEvent () const;

	EVD_DriveEvent GetLastDrive () const;
	void SetLastDrive (EVD_DriveEvent event);
};


//
// class EVD_PinInfo
//
// Class stores and accesses data for a specific pin. The method stores arrays
// of alias, color and other data stored for each cycle in a referenced range.
// The class is referenced by the EVD_SegInfo class.
//
enum evd_pininfo_dirty {
     EVD_Pin_NoneDirty =      0x0000,
     EVD_Pin_AliasDirty =     0x0001,
     EVD_Pin_AllDirty = (EVD_Pin_AliasDirty)
};

enum EVD_PatSource {
    EVD_PatSourceDefault,
    EVD_PatSourceDSPSend,
    EVD_PatSourceRegSend
};

class EVD_PinInfo {
    public:
	    EVD_PinInfo ();
    	EVD_PinInfo (const EVD_PinInfo &);
    	~EVD_PinInfo ();
    	EVD_PinInfo (EVD_SegInfo *seginfo, EV_Pgid pgid, int pinid, int numcycles);
    	
    	EVD_PinInfo &operator = (const EVD_PinInfo &);
    
    	void Zap ();

        EV_Pgid GetPgid();
        int GetNumCycles();

        int GetDirtyFlag();
        void SetDirtyFlag(int flag);
        void ResetDirtyFlag(int flag);


        // retrieve an array of pin alias characters for each cycle.
        // a non-defined pin in a pattern is loaded with a '*' character.
        const char* GetPinData();

        // retrieve an array of pin background color data for each cycle in the requested range
        // color data members of EVD_PatSource enum
        int* GetPinBkColorData();

        // retrieve an array of level data (0/1) for each cycle on this pin.
        int8* GetLevelData();
        
        // GEO
        void SetPinDataRatio(int ratio = 1);        

    private:
        EVD_SegInfo*    Parent;  // reference to the parent EVD_SegInfo class
        EV_Pgid         Pgid;
        int             Pinid;   // used for easy access to PinData in EVD_SegInfo class
        int             DirtyFlag;
        int             NumCycles;
        VByteArray      AliasChar;  // alias character array for each cycle
        VIntArray       ColorData;  // color information array
        VIntArray       BkColorData;
        VByteArray      EditFlags;   // flags to indicate if cycle is editable
        VByteArray      LevelData;  // level data (0/1) for each cycle

        // GEO
        int             PinDataRatio;
        int             PinGUICycles;

};  // end EVD_PinInfo

inline EV_Pgid EVD_PinInfo::GetPgid() { return Pgid; }
inline int EVD_PinInfo::GetNumCycles() { return NumCycles; }
inline int EVD_PinInfo::GetDirtyFlag() { return DirtyFlag; }
inline void EVD_PinInfo::SetDirtyFlag(int flag) { DirtyFlag |= flag; }
inline void EVD_PinInfo::ResetDirtyFlag(int flag) { DirtyFlag &= ~flag; }

//
// class EVD_TrigInfo
//
// Class stores and accesses data for various trigger refs. The class stores an array
// of data for a trigger ref for each cycle in a referenced range.
// The class is referenced by the EVD_SegInfo class.
//
enum evd_triginfo_dirty {
     EVD_Trig_NoneDirty =      0x0000,
     EVD_Trig_TrigDirty =      0x0001,
     EVD_Trig_AllDirty = (EVD_Trig_TrigDirty)
};

class EVD_TrigInfo {
    public:
	EVD_TrigInfo ();
	EVD_TrigInfo (const EVD_TrigInfo &);
	~EVD_TrigInfo ();
	EVD_TrigInfo (EVD_SegInfo *seginfo, const char* trigger_name, int numcycles);
	
	EVD_TrigInfo &operator = (const EVD_TrigInfo &);

	void Zap ();

        int GetNumCycles();

        int GetDirtyFlag();
        void SetDirtyFlag(int flag);
        void ResetDirtyFlag(int flag);

        const char* GetTrigName();

        // retrieve an array of flags for each cycle for this trigger ref. The flags
        // have the following meanings: 0 not-editable; 1 = No Trigger; 2 = Trigger;
        // 3 = trigger_init.
        int8* GetTrigData();

    private:
        EVD_SegInfo*    Parent;  // reference to the parent EVD_SegInfo class
        char*     TrigName;
        int             DirtyFlag;
        int             NumCycles;
        VByteArray      TrigData;    // flags to indicate trigger ref data for each cycle

};  // end EVD_TrigInfo
inline const char* EVD_TrigInfo::GetTrigName() { return TrigName; }
inline int EVD_TrigInfo::GetNumCycles() { return NumCycles; }
inline int EVD_TrigInfo::GetDirtyFlag() { return DirtyFlag; }
inline void EVD_TrigInfo::SetDirtyFlag(int flag) { DirtyFlag |= flag; }
inline void EVD_TrigInfo::ResetDirtyFlag(int flag) { DirtyFlag &= ~flag; }



//
// class EVD_PinReferenceInfo
//
// Class stores and accesses data for various PinReference instructions. The class stores an array
// of data for a pin reference instructions for each cycle in a referenced range.
// The class is referenced by the EVD_SegInfo class.
//
enum evd_pinreference_dirty {
     EVD_PinReference_NoneDirty =      0x0000,
     EVD_PinReference_InstrDirty =     0x0001,
     EVD_PinReference_AllDirty = (EVD_PinReference_InstrDirty)
};

class EVD_PinReferenceInfo {
    public:
	EVD_PinReferenceInfo ();
	EVD_PinReferenceInfo (const EVD_PinReferenceInfo &);
	~EVD_PinReferenceInfo ();
	EVD_PinReferenceInfo (EVD_SegInfo *seginfo, const char* trigger_name, int numcycles);
	
	EVD_PinReferenceInfo &operator = (const EVD_PinReferenceInfo &);

	void Zap ();

        int GetNumCycles();

        int GetDirtyFlag();
        void SetDirtyFlag(int flag);
        void ResetDirtyFlag(int flag);

        const char* GetPinRefName();

        // retrieve an array of integer codes respresenting the pin reference instruction for each cycle
        // in the requested range. pinref_index is the index of particular pin reference based on
        // GetNumPinRefs(). The codes are 0=No Instr, 1=Step, 2=Next, 3=Hold, 4=Incr, 5=Begin, 6=End, 7=Align
        int8* GetPinRefInstrData();

    private:
        EVD_SegInfo*    Parent;  // reference to the parent EVD_SegInfo class
        std::string     PinRefName;
        int             DirtyFlag;
        int             NumCycles;
        VByteArray      PinInstrData;    // flags to indicate pin reference data for each cycle

};  // end EVD_PinReferenceInfo
inline const char* EVD_PinReferenceInfo::GetPinRefName() { return PinRefName.c_str(); }
inline int EVD_PinReferenceInfo::GetNumCycles() { return NumCycles; }
inline int EVD_PinReferenceInfo::GetDirtyFlag() { return DirtyFlag; }
inline void EVD_PinReferenceInfo::SetDirtyFlag(int flag) { DirtyFlag |= flag; }
inline void EVD_PinReferenceInfo::ResetDirtyFlag(int flag) { DirtyFlag &= ~flag; }



// EVD_StreamArrayMap keeps track of which streams in EVD_VWFDataLog::StreamArray belong
// to which pin (indexed by EVD_SegInfo::PinInfoArray index).

class EVD_StreamArrayMap {
    public:
	EVD_StreamArrayMap ();
	EVD_StreamArrayMap (const EVD_StreamArrayMap &);
	~EVD_StreamArrayMap ();
	EVD_StreamArrayMap &operator= (const EVD_StreamArrayMap &);

	void Zap ();

	void AddHandle (int32 pin_index, EVD_StreamHandle handle);

	int NumPins () const;

	int NumEntries (int pin) const;
	const EVD_StreamHandle *GetEntries (int pin) const;

	void Save (FILE *fileptr) const;
	void Load (FILE *fileptr);

    private:
	void PreSizePin (int pin, int num_entries);
	EVD_StreamHandle *GetEntries (int pin);

	VInt2dArray Map;
};

// EVD_VWFDataLog stores an array of stream (EVD_BaseStream) pointers for a single pin.

class EVD_VWFDataLog {
    public:

	EVD_VWFDataLog (EVD_SegInfo *parent);
	EVD_VWFDataLog (const EVD_VWFDataLog &other);
	~EVD_VWFDataLog ();

	EVD_VWFDataLog &operator= (const EVD_VWFDataLog &other);

		// Cleanup
	void Zap ();					// Delete all stream

	void PreSize (int num_handles);

		// Operations to get the pointer to streams
	const EVD_BaseStream *operator[] (int handle) const;
	EVD_BaseStream       *operator[] (int handle);

	// WARNING: If you change the number of events in a stream you must
	// call SetNumEvents when done.  The number of events is cached for
	// performance reasons.

	const EVD_BaseStream *GetStreamPtr (EVD_StreamHandle handle) const;
	EVD_BaseStream       *GetStreamPtr (EVD_StreamHandle handle);

	void GetStreamPtrArray (EV_Pgid pgid, EVD_StreamPtrArray &ptrs) const;

		// Stream management
	int     NumStreams () const;				// Returns total number of streams
	boolean ValidHandle (EVD_StreamHandle handle) const;	// Checks if handle is valid

		// Get the handle based on type and group. EVD_NullStreamHandle returned if not found.
	EVD_StreamHandle FindStream (EVD_StreamType type, int32 pin_index, int32 group) const;

		// Add one stream.  AddStream returns the handle of the added stream,
		// EVD_NullStreamHandle returned if stream already exists or could not be created.
	EVD_StreamHandle AddStream (EVD_StreamType type, int32 pin_index, int32 group = EVD_DefaultStreamGroup);

	void SetParent (EVD_SegInfo *parent);

	static const char *GetFileName ();
	void Save (const char *filename = NULL) const;
	void Load (const char *filename = NULL);

    private:

	EVD_VWFDataLog (); // must be constructed with pointer to parent

	EVD_BaseStream *CreateStream (EVD_StreamHandle handle, EVD_StreamType type, int32 pin_index, int32 group);

		// search=FALSE - Get next stream handle at end of array
		// search=TRUE  - Search StreamArray from begining for the first empty location
	EVD_StreamHandle FindAvailableHandle (boolean search=FALSE) const;

	const EVD_BaseStream **GetStreamPtrArray () const;
	EVD_BaseStream **GetStreamPtrArray ();

	EVD_SegInfo       *Parent;
	VIntPtrArray       StreamArray;	// Array of pointers to EVD_BaseStream objects indexed by stream handle
	EVD_StreamArrayMap Map;         // list of stream handles per pin
};

//
// class EVD_SegInfo
//
// Class stores and accesses data for a segment. The method stores arrays
// of basic mapping, microinstruction, label, wfref, and comment data for each
// cycle in a referenced range.
//
enum evd_seginfo_dirty {
     EVD_Seg_NoneDirty =    0x0000,
     EVD_Seg_HeaderDirty =  0x0001,
     EVD_Seg_MicroDirty =   0x0002,
     EVD_Seg_LabelDirty =   0x0004,
     EVD_Seg_WFRefDirty =   0x0008,
     EVD_Seg_CommentDirty = 0x0010,
     EVD_Seg_TrigDirty =    0x0020,
     EVD_Seg_PinRefDirty =  0x0040,
     EVD_Seg_AllDirty = EVD_Seg_HeaderDirty | EVD_Seg_MicroDirty |EVD_Seg_LabelDirty |
                        EVD_Seg_WFRefDirty | EVD_Seg_CommentDirty | EVD_Seg_TrigDirty |
                        EVD_Seg_PinRefDirty
};

enum evd_w_seginfo_loaded {
     EVD_WSeg_NoneLoaded =         0x0000,
     EVD_WSeg_PatNameLoaded =      0x0001,
     EVD_WSeg_VectorOffsetLoaded = 0x0002,
     EVD_WSeg_CycleCountLoaded =   0x0004,
     EVD_WSeg_CycleTimeLoaded =    0x0008,
     EVD_WSeg_PeriodLoaded =       0x0010,
     EVD_WSeg_ScanIndexLoaded =    0x0020,
     EVD_WSeg_EvoLineLoaded =      0x0040,
     EVD_WSeg_EditFlagLoaded =     0x0080,
     EVD_WSeg_LabelStrLoaded =     0x0100,
     EVD_WSeg_MicroStrLoaded =     0x0200,
     EVD_WSeg_CommentStrLoaded =   0x0400,
     EVD_WSeg_WFRefStrLoaded =     0x0800,

     EVD_WSeg_AllLoaded =          0x0FFF
};

struct EVD_SetupPinrec_t; // forward reference

class EVD_SegInfo {
    friend class EVD_VectorData;
    friend class EVD_SegVMap;
    friend class EVD_PinInfo;
    friend class EVD_TrigInfo;
    friend class EVD_PinReferenceInfo;
    friend class EVD_StreamEngine;
    friend class EVD_VWFDataLog;
    public:
    	EVD_SegInfo ();
    	EVD_SegInfo (const EVD_SegInfo &);
        EVD_SegInfo (EVD_PatDebugDataSet* parent);
    	~EVD_SegInfo ();
    	
    	EVD_SegInfo &operator = (const EVD_SegInfo &);
    
        void Zap ();
        void ClearView();
    
        int GetDirtyFlag();
        void SetDirtyFlag(int flag);
        void ResetDirtyFlag(int flag);
    
        // set the segment name as well as load the SegVMap pointer for data loading.
        int SetSegName(const char *segname, EVD_SegVMap* segvmap);
        // retrieve the cycle number for a given cycle time.
        int GetCycleNumber(int64 cycle_time);
        int64 GetCycleTime(int cycle_num);
    
        // methods for retrieving data for display - based on the viewing window
        int GetNumCycles();
        const char* GetSegName();
        const char** GetPatternNameArray ();
        int*    GetVectorOffsetArray ();
        int64*  GetVectorPeriodArray ();
        int64*  GetCycleTimeArray ();
        int32*  GetCycleCountArray ();
        const unsigned int* GetPerCycleFlagsArray ();
        int*    GetScanIndexArray ();
        int*    GetEvoLineArray ();
        int8*   GetEditFlagArray ();
        const char** GetWFRefData();
        const char** GetCommentData();
        const char** GetLabelData();
        const char** GetMicroInstrData();
        char*   GetBusCharData(const EVD_SetupPinrec_t* pinrec, int size, int &block_size);
    
        // retrieve pointer for EVD_PinInfo
        EVD_PinInfo* GetPinInfoPtr(EV_Pgid pgid);
    
        int8* GetTrigData (int trig_index);
        int   GetNumTriggers ();
        const char* GetTriggerName(int trig_index);
    
        int8* GetPinRefInstrData (int pinref_index);
        int   GetNumPinRefs ();
        const char* GetPinRefName(int pinref_index);
    
        int UpdatePinData (int cycle_num, EV_Pgid pin_id, int alias);
        int UpdateMicroInstrData (int cycle_num, const char* micro);
        int UpdateTrigInstrData (int cycle_num, int trig_index, const char* trig_data);
        int UpdatePinReferenceInstrData (int cycle_num, int pinref_index, const char* pinreference_data);
        int UpdateCommentData (int cycle_num, const char* comment);
        int UpdateLabelData (int cycle_num, const char* label);
        int UpdateWFRefData (int cycle_num, const char* wfref);
    
    	boolean LoadWaveforms (EV_Pgid pgid);
    	boolean LoadPinData (EV_Pgid pgid);
    
    	void GetStreamPtrArray (EV_Pgid pgid, EVD_StreamPtrArray &ptrs);
    
    	EVD_VWFDataLog &GetWaveforms();
        const char* GetSupplementalErrorString(evpd_error error_flag);
        int GetWStart(); // 119017 05-01-2008 AE - promoted to public

    protected:
        // set the window for the indexes to be displayed.
        int SetViewWindow(int32 start, int32 end);
        // set the number of cycles and initialize headerstream
        void SetNumCycles(int num_cycles);
        // methods for loading data from the EVD_SegVMap class
	    EVD_HeaderStruct* GetHeaderArray();

        int16 FindPatName(const char* patname);
        int16 FindComment(const char* comment);
        int16 FindWFRef(const char* wfref);
        int16 FindLabel(const char* label);
        int16 FindMicroInst(const char* micro);
        // methods used by the PinInfo class
        // retrieve the total number of cycles stored in the data storage arrays.
        int GetTotalNumCycles();
        EVD_SegVMap* GetSegVMap();

    private:
        EVD_PatDebugDataSet*    Parent;
        VByteArray              SegName; // name of this segment
        EVD_SegVMap*            SegVMap; // pointers to EVD_SegVMap for data loading
        int                     DirtyFlag;

        // data storage for the full number of cycles retrieved
	    int                     NumCycles;
        int                     NumTriggers;
        int                     NumPinRefs;
        EVD_HeaderStream	    Headers;
        EVD_GeneralStream	    Labels;
        EVD_GeneralStream	    MicroInst;
        EVD_GeneralStream	    WFRefs;
        EVD_GeneralStream	    Comments;
        EVD_PinDataStream	    PinData;       // array of basic pin info (name, tc, etc)
        VIntArray               PgidArray;     // pgids read into buffer
        VIntPtrArray            PinInfoArray;  // pointers to pininfo class
        VIntPtrArray            TrigInfoArray; // pointers to triginfo class
        VIntPtrArray            PinReferenceInfoArray; // pointers to pinreferenceinfo class
	    EVD_VWFDataLog          Waveforms;     // array of waveform streams

        // data storage for retrieved data based on the viewing window
        // many of the arrays are arrays of pointers refering to the name pools in
        // the full data sets above.
        int                     W_StartIndex;
        int                     W_EndIndex;
        VIntPtrArray            W_PatNameArray;      // pointers to pattern names
        VIntArray               W_VectorOffsetArray; // vector offsets
        VIntArray               W_CycleCountArray;   // cycle count
        VDoubleArray            W_CycleTimeArray;    // time from beginning of thread
        VDoubleArray            W_PeriodArray;       // periods for each cycle
        VIntArray               W_ScanIndexArray;    // scan index 
        VIntArray               W_EvoLineArray;      // evo line numbers
        VByteArray              W_EditFlagArray;     // edit flags
        VIntPtrArray            W_LabelStrArray;     // pointers to label strings 
        VIntPtrArray            W_MicroStrArray;     // pointers to micro instructions
        VIntPtrArray            W_CommentStrArray;   // pointers to comments
        VIntPtrArray            W_WFRefStrArray;     // pointers to wfrefs
        VIntArray               W_BusCharArray;      // Bus characters in continuous stream
        int                     W_LoadedFlag;

        int FindCycleTime(int64 cycle_time);
        int FindPgid(EV_Pgid pgid);
public://AA.
        EVD_PinInfo* GetPinInfoPtr(int pin_id);

};  // end EVD_SegInfo

inline int EVD_SegInfo::GetWStart() {return W_StartIndex; }
inline EVD_SegVMap* EVD_SegInfo::GetSegVMap() {return SegVMap; }
inline int EVD_SegInfo::GetNumCycles() {return (W_StartIndex < 0) ? 0 : (W_EndIndex - W_StartIndex + 1); }
inline int EVD_SegInfo::GetTotalNumCycles() {return NumCycles; }
inline const char* EVD_SegInfo::GetSegName() { return ((SegName.LargestDefined() < 0) ? "" : (const char*) SegName.GetArray()); }
inline EVD_HeaderStruct* EVD_SegInfo::GetHeaderArray() { return Headers.GetArray();}
inline int EVD_SegInfo::GetDirtyFlag() { return DirtyFlag; }
inline void EVD_SegInfo::SetDirtyFlag(int flag) { DirtyFlag |= flag; }
inline void EVD_SegInfo::ResetDirtyFlag(int flag) { DirtyFlag &= ~flag; }
inline EVD_PinInfo* EVD_SegInfo::GetPinInfoPtr (int pin_id) {return (EVD_PinInfo*) PinInfoArray[pin_id]; }


enum EVD_StreamMapFlag {
    EVD_SMFlagNone       = 0,
    EVD_SMFlagDone       = 0x1,  // stream data collected
    EVD_SMFlagError      = 0x2,  // error during stream data collection
    EVD_SMFlagMuxA       = 0x4,  // mux 'a' pin
    EVD_SMFlagMuxB       = 0x8,  // mux 'b' pin
    EVD_SMFlagNoStream   = 0x10, // there is not a unique stream for this entry - ex. mux 'b' pin is merged into mux 'a' stream
    EVD_SMFlagSplitCompA = 0x20, // split the compare stream across two streams master pin
    EVD_SMFlagSplitCompB = 0x40, // split the compare stream across two streams mating pin
    EVD_SMFlagMux4       = 0x80, // mux4 'c' pin

    // Add useful flag combos here
    EVD_SMFlagDoneOrError = (EVD_SMFlagDone | EVD_SMFlagError),
    EVD_SMFlagNoCollect = (EVD_SMFlagDone | EVD_SMFlagError | EVD_SMFlagNoStream),
    EVD_SMFlagAnyMux = (EVD_SMFlagMuxA | EVD_SMFlagMuxB | EVD_SMFlagMux4),
    EVD_SMFlagAnySplitComp = (EVD_SMFlagSplitCompA | EVD_SMFlagSplitCompB),

    // Add all unique flags to EVD_SMFlagAll
    EVD_SMFlagAll = (EVD_SMFlagDone | EVD_SMFlagError | EVD_SMFlagMuxA | EVD_SMFlagMuxB |
	    EVD_SMFlagNoStream | EVD_SMFlagSplitCompA | EVD_SMFlagSplitCompB | EVD_SMFlagMux4)
};

class EVD_StreamMapEntry {
    public:
	EVD_StreamMapEntry ();
	EVD_StreamMapEntry (const EVD_StreamMapEntry &);
	~EVD_StreamMapEntry ();
	EVD_StreamMapEntry &operator= (const EVD_StreamMapEntry &);

	void Zap ();

	EVD_StreamType GetType () const;
	void SetType (EVD_StreamType type);

		// returns EV_Pgid::NIL if Type is Response or Scope
	EV_Pgid GetPgid () const;
	boolean SetPgid (EV_Pgid pgid);

		// returns -1 if Type is Drive or Compare
	int32 GetChannel () const;
	boolean SetChannel (int32 channel);

		// The EVD_SMFlagMuxA or EVD_SMFlagMuxB flag must be set in the Flag member for these to work properly
	EV_Pgid GetMuxPin () const;
	boolean SetMuxPin (EV_Pgid pgid);

	int32 GetGroup () const;
	void SetGroup (int32 group);

	EVD_StreamHandle GetHandle () const;
	void SetHandle (EVD_StreamHandle handle);
	boolean CheckFlag (EVD_StreamMapFlag flag) const;    // All bits in flag arg must be set to return TRUE
	boolean CheckAnyFlag (EVD_StreamMapFlag flag) const; // Any bit in flag arg must be set to return TRUE
	void SetFlag (EVD_StreamMapFlag flag);
	void ClearFlag (EVD_StreamMapFlag flag);

	int32 GetScopeLevelIndex () const;
	void SetScopeLevelIndex (int32 index);

    private:
	EVD_StreamType Type;
	int32 Pin;		// Pin = EV_Pgid for Drive & Compare types / Pin = tester channel for Response & Scope types
        int32 Pgid; 
	int32 MuxPin;		// Pgid for mux pin - EVD_SMFlagMux must be set
	int32 Group;
	EVD_StreamHandle Handle;
	EVD_StreamMapFlag Flag;
	int32 ScopeLevelIndex;
};

#define EVD_StreamMapEntrySize (sizeof (EVD_StreamMapEntry)/sizeof (int32))

class EVD_StreamMap {
    public:
	EVD_StreamMap ();
	EVD_StreamMap (const EVD_StreamMap &);
	~EVD_StreamMap ();
	EVD_StreamMap &operator= (const EVD_StreamMap &);

	void Zap ();
	void ClearStatusFlags ();
	void PreSize (int num_pins);
	void PreSizePin (int pin, int num_entries);

	int NumPins () const;

	int NumEntries (int pin) const;
	EVD_StreamMapEntry *GetEntries (int pin);
	const EVD_StreamMapEntry *GetEntries (int pin) const;

    private:
	VInt2dArray Map;
};

enum EVD_StreamPinType {
    EVD_NormalPinType, // normal pin
    EVD_MuxAPinType,   // user mux mode, merge streams from two pins
    EVD_Mux4PinType,   // user mux mode, merge streams from four pins
    EVD_SS2A_PinType,  // source sync mode 2 even channel (mux)
    EVD_SS2B_PinType,  // source sync mode 2 odd channel (mux)
    EVD_SS3_PinType,   // source sync mode 3 
    EVD_SS4_PinType,   // source sync mode 4 compare only
    EVD_SS4A_PinType   // source sync mode 4 adjacent drive only pin
};


enum EVD_SimTimingStatus {
  EVD_SimTimingError,
  EVD_SimTimingWaiting,
  EVD_SimTimingDataCollected
};

class EVD_StreamEngine {
    friend class EVD_SegVMap;
    public:
	EVD_StreamEngine (EVD_SegVMap *parent);
	EVD_StreamEngine (const EVD_StreamEngine &);
	~EVD_StreamEngine ();
	EVD_StreamEngine &operator= (const EVD_StreamEngine &);

	void Zap ();
	void Config (const EVD_SetupDef &setup, int pin_column);

	void SetupStreamPinType ();
	EVD_StreamPinType GetStreamPinType (EV_Pgid pgid);
	void ClearStreamPinType ();

	const EVD_SegVMap *GetParent () const;

	const EVD_StreamMap &GetMap () const;

	int FindPgid (EV_Pgid pgid) const;

	int LoadWaveforms (EV_Pgid pgid, EVD_SegInfo *seg_info, int num_cycles);

	void LoadHWWaveformData (EVD_HWWaveformData &wfdata, int seg_index); // load EVO_PatternDebug object EVD_HWWaveformData member
        EVD_SimTimingStatus LoadSimTimingData (EVD_SimTimingInfo &sim_timing_info,EVD_SegInfo* seg_info, int num_cycles); // load EVO_PatternDebug object EVD_SimTimingInfo with unique gcells

    private:
	void SetParent (EVD_SegVMap *parent);
	int LoadSimWaveforms (EV_Pgid pgid, EVD_SegInfo *seg_info, int num_cycles,
		EVD_StreamMapEntry *stream_entry_array, int num_entries);
	int LoadSimWaveformsMux (EV_Pgid pgid, EVD_SegInfo *seg_info, int num_cycles,
		EVD_StreamMapEntry *stream_entry_array, int num_entries);
	int LoadHWWaveforms (EV_Pgid pgid, EVD_SegInfo *seg_info);
	int TranslateHWWaveform (EV_Pgid pgid, int32 channel, EVD_SegInfo *seg_info, EVW_WFDataLog *dlog, EVD_VWFDataLog &waveforms, EVD_StreamMapEntry &map_entry);
	boolean CollectDataFromHW (EVD_SegInfo *seg_info); // tell Ev_exec to collect hardware streams based on setup
        EVD_SimTimingStatus CollectSimTiming (EVD_SegInfo *seg_info, int num_cycles);  // tell Ev_exec to collect simulate mode timing data
	boolean HardwareValid () const;
	void MarkAllStreamsDone ();
        EVD_LowSpeedSettings GetLowSpeedDriveCompareSettings (int pgid);
    int GetMuxPartnerPgid(int pgid, bool &isPrimary);
    int GetDiffPartnerPgid(int pgid, bool &isPrimary);
	EVD_SegVMap  *Parent;
	EVD_StreamMap StreamMap;      // per pin array of EVD_StreamMapEntry's (which streams to create)
	VInt2dArray   GCellId;        // per cycle gcell array per pin

	VIntArray     SSyncMode;      // source sync mode per pin (pins from EVD_SegVMap::FullPinList)
        EVO_PatSetup *PatSetup;
};

enum EVD_SearchMSDPattern {
    EVD_SearchForLabel,
    EVD_SearchForMicroInst
};


class EVD_SMScopeLevels;

class EVD_ScopeLevels {
    public:
	EVD_ScopeLevels ();
	EVD_ScopeLevels (const EVD_ScopeLevels &);
	~EVD_ScopeLevels ();
	EVD_ScopeLevels &operator = (const EVD_ScopeLevels &);

	void Init (const EVD_SMScopeLevels &scope);
	void Zap ();

	const char *GetTag () const;
	void SetTag (const char *string);
	void ZapTag ();
	
	const char *GetLow () const;
	void SetLow (const char *string);
	void ZapLow ();
	
	const char *GetHigh () const;
	void SetHigh (const char *string);
	void ZapHigh ();

	void DebugDump(FILE *fp=stdout, int indent=0) const;

    private:
	char *Tag;
	char *Low;
	char *High;
};


class EVD_SMScopeLevelTable;

struct EVD_ScopeLevelData {
    double Low;
    double High;
    double OneStep;
};

extern const int EVD_ScopeLevelDataNumD; /* Num doubles in EVD_ScopeLevelData */

class EVD_ScopeLevelTable {
    public:
	EVD_ScopeLevelTable ();
	EVD_ScopeLevelTable (const EVD_ScopeLevelTable &);
	~EVD_ScopeLevelTable ();
	EVD_ScopeLevelTable &operator = (const EVD_ScopeLevelTable &);

	void Init (const EVD_SMScopeLevelTable &table);
	void Zap ();

	int NumLevels () const;

	EVD_ScopeLevels **GetLevelArray ();
	const EVD_ScopeLevels **GetLevelArray () const;

	EVD_ScopeLevels *GetLevel (int index);


	int AddLevel (const char *string); // New rows must be named. Returns index or -1 if failed.
	boolean DeleteLevel (int index);

	int GetIndex (const char *string) const; // Given a level name get the index or -1 if not found.

	void DebugDump(FILE *fp=stdout, int indent=0) const;

    private:
	VIntPtrArray Levels; // Array of pointers to EVD_ScopeLevels objects
};


enum EVD_HWWaveformDataFlag {
    EVD_HWDFlagNone          = 0x0,
    EVD_HWDFlagDone          = 0x1,
    EVD_HWDFlagError         = 0x2,
    EVD_HWDFlagCollecting    = 0x4,
    EVD_HWDFlagDoingInit     = 0x8,
    EVD_HWDFlagInitDone      = 0x10,
    EVD_HWDFlagInitError     = 0x20,
    EVD_HWDFlagInitSegError  = 0x40,
    EVD_HWDFlagWaiting       = 0x80,

    EVD_HWDFlagNoCollect  = (EVD_HWDFlagDone | EVD_HWDFlagError),
    EVD_HWDFlagInProcess  = (EVD_HWDFlagCollecting | EVD_HWDFlagDoingInit | EVD_HWDFlagWaiting),
    EVD_HWDFlagBlockExec  = (EVD_HWDFlagInProcess | EVD_HWDFlagDone),
    EVD_HWDFlagAll        = (EVD_HWDFlagDone | EVD_HWDFlagError | EVD_HWDFlagCollecting |
				EVD_HWDFlagDoingInit | EVD_HWDFlagInitDone | EVD_HWDFlagInitError | EVD_HWDFlagInitSegError |
				EVD_HWDFlagWaiting)
};


class EVD_HWWaveformData : public BaseSharedObject {
    public:
	EVD_HWWaveformData ();
	EVD_HWWaveformData (const EVD_HWWaveformData &);
	~EVD_HWWaveformData ();
	EVD_HWWaveformData &operator= (const EVD_HWWaveformData &);

	void Zap ();
	void Reset ();

	void        SetVoltageStep (const char *value);
	double      GetVoltageStepValue () const;

	void        SetResolution (const char *value);
	double      GetResolutionValue () const;

	void  InitLevelsTable (const EVD_ScopeLevelTable &table);
	EVD_SMScopeLevelTable *GetLevelsTableNew ();

	void SetStart (int64 start);
	int64 GetStart () const;

	void SetStop (int64 start);
	int64 GetStop () const;

	void InitSegments (int max_segments); // presize SegData
	int  GetNumSegments () const;
	EVD_WFSegmentData *GetSegData (int seg_index);

	EVW_WFDataLog *GetDLog ();
	EVW_WFDataLog *GetDLogNew (); /* if Dlog is NULL, create a new one */

	boolean CheckFlag (EVD_HWWaveformDataFlag flag) const; // checks that all bits in 'flag' are set in 'Flag'
	boolean CheckAnyFlag (EVD_HWWaveformDataFlag flag) const; // checks that any bit in 'flag' is set in 'Flag'
	void SetFlag (EVD_HWWaveformDataFlag flag);
	void ClearFlag (EVD_HWWaveformDataFlag flag);

	void DebugDump (FILE *file, int indent) const;
	void DebugDump_dbg () const;

    private:
	ExprPtr VoltageStep;
	ExprPtr Resolution;
	EVD_SMScopeLevelTablePtr Levels;
	int64 Start;
	int64 Stop;
	EVD_WFSegmentDataArray SegData;
	EVW_WFDataLogPtr DLog;
	EVD_HWWaveformDataFlag Flag;
};


enum EVD_PinCycleType {
  EVD_PinCycleScan = 0x1,
  EVD_PinCycleDspSend = 0x2,
  EVD_PinCycleRegSend = 0x4,
  EVD_PinCycleDsp =  EVD_PinCycleDspSend |   EVD_PinCycleRegSend
};


enum EVD_CycleType {
  EVD_CycleGenPatData = 0x0,
  EVD_CycleScan = 0x1,
  EVD_CycleDspSend = 0x2,
  EVD_CycleRegSend = 0x4,
  EVD_CycleDSP = EVD_CycleRegSend | EVD_CycleDspSend,
  EVD_EditStartRpt = 0x8,  // old edit flag 2
  EVD_EditInRpt = 0x10    // old edit flag 1
};



//--------------------------------------------------------------------------------
// EVD_VectorData - This object contais the per cycle vector in
//--------------------------------------------------------------------------------
class EVD_VectorData {

public:

  EVD_VectorData(const UTLDigitalSlice &digSlice, VInt2dArray& gcellids, EVO_PatSetup* patsetup);
  ~EVD_VectorData();

  //----------------------------------------------------------------------
  // retrieve the VectorMap structure and PinCycle data using the start/stop times
  //----------------------------------------------------------------------
  int GetPatternData (int64 frame_start, int64 frame_end);

  //----------------------------------------------------------------------
  // fills in the per cycle gcellid  list, optionally the alias_data, color_data
  // bkcolor_data,  edit_flags, and levels_data.
  //----------------------------------------------------------------------
  int LoadPinData (EV_Pgid pgid, 
		   char* alias_data = NULL,
		   int* color_data = NULL, 
		   int* bkcolor_data = NULL,
		   int8* edit_flags = NULL,
		   int8* level_data = NULL);
    
  //----------------------------------------------------------------------
  // Reads the pattern_data, timing and fails data from the hardware.
  //----------------------------------------------------------------------
  boolean GetHWData(EV_Pgid pgid, 
		    int objectid,
		    int site,
		    EVD_HW_PatternData* hw_pattern_data, 
		    int start, 
		    int stop,
		    EVD_FailData* fails_data = NULL);
    
  //----------------------------------------------------------------------
  // Generate a complete list of all pins for the thread.
  //----------------------------------------------------------------------
  int GeneratePinList(EV_Pgid segpgid);

  int GetNumFullPins() { return FullPinList.LargestDefined() +1; }
  int* GetFullPinList() { return FullPinList.GetArray(); }
  int FindPgid (EV_Pgid pgid) const;

  int GetNumCycles() { return VectorMap.NumCycles; }
  int64* GetPeriodDataArray() { return VectorMap.GetPeriodDataArray(); }
  int64* GetCycleTimeArray() { return VectorMap.GetCycleTimeArray(); }
  int* GetCycleCountArray() { return VectorMap.GetCycleCountArray(); }
  int* GetInhibitedCountArray() { return VectorMap.GetInhibitedCountArray(); }
  const unsigned int* GetPerCycleFlagsArray() { return VectorMap.GetPerCycleFlagsArray(); }
  int8* GetTotalCycleMap();

  //----------------------------------------------------------------------
  // Load VectorMap data into the SegmentInfo CycleHeader
  //----------------------------------------------------------------------
  int LoadVectorMap (EVD_SegInfo *seg_info);

  //----------------------------------------------------------------------
  // Create per cycle map for each of the pattern pins which specifies
  // the source of the data. Data can come from pattern, dsp_send, marker
  // dash, scan.
  //----------------------------------------------------------------------
  int GeneratePinCycleMap (PatternLV* patlv, EV_PatternType &pat_type);

  void Zap();
  boolean IsDatalogMode() { return DatalogMode; }
  void SetDatalogMode(boolean datalog_mode) { DatalogMode = datalog_mode; }
  

  boolean ValidMap() { return ((VectorMap.NumCycles) ? TRUE : FALSE); }

  EV_VSegVectorMap& GetVectorMap() { return VectorMap; }
  VIntPtrArray& GetBriefPatLVList() { return BriefPatlv; } // 32_to_64_porting
  int GetNumBriefPatLV() { return NumBriefPatlv; }

  EVD_HW_PatternData* GetHWPatternData() { return HWPatternData.dref(); }
  void SetHWPatternData(EVD_HW_PatternData* hwdata) { HWPatternData = hwdata; }

  VInt2dArray& GetGCellIds() { return GCellIds; }

protected:
    EV_VSegVectorMap  VectorMap;      // Basic cycle data retrieved from segment lookup
    VByte2dArray      PinCycleMap;    // map of vector types for pin/cycles
    int               NumBriefPatlv;  // number of pattern in the execution thread.
    VIntPtrArray      BriefPatlv;     // short list of source patternlv
    boolean           DatalogMode;    // True from datalog(msd), False from seglookup(vlsi)
    VIntArray         FullPinList;    // complete list of pins for segment
    UTLDigitalSlice   m_digSlice;
    EV_SegErrorData   ErrData;        // additional error info for meaningful error messages
    VInt2dArray&      GCellIds;       // Per pin, per cycle list of gcells for the pattern execution
    VIntArray         HWIndexToCycle; // translate Relative Cycle Index to HW Cycle used when collecting HW data.


    EVD_HW_PatternDataPtr HWPatternData;  // Used to store Pattern data retrieved from the hardware.
    EVO_PatSetup* m_patsetup;
  
  void UpdateDspCycleMaps(int cycle, VBitArray& dsp_used, PatternLV* patlv, int8* cycle_map );

    
};




//
// class EVD_SegVMap
//
// Class retrieves VectorMap and provides access to the pattern data for a given
// segment.  Methods load the EVD_SegInfo class with this data.
// The class is referenced by the EVO_PatternDebug class.
//
class EVD_SegVMap {
    friend class EVD_StreamEngine;
private:
    EVO_PatternDebug* m_patterndebug;
    EVO_PatSetup*     m_patsetup;
    UTLDigitalSlice   m_digSlice;

    EVD_VectorData*   VectorData;
  
    VIntArray         DisplayPins;    // list of display pins 
    int32             MaxCycle;    // total number of cycles in thread
    int64             MaxTime;     // total time of thread
    int64             MinPeriod;   // minimum period in thread
    EVD_StreamEngine  StreamEngine; // generates streams
    EV_SegErrorData   ErrData;      // additional error info for meaningful error messages
    VIntArray         PinRefIdList; // local list of Pin Reference Ids
    VIntArray         TrigRefIdList; // local list of Trigger Reference Ids

    int               GetNumBriefPatLV() { return VectorData->GetNumBriefPatLV(); }
    VIntPtrArray&     GetBriefPatLVList() { return VectorData->GetBriefPatLVList(); } // 32_to_64_porting
  
    
public:
    EVD_SegVMap();
    EVD_SegVMap(const UTLDigitalSlice& digSlice, EVO_PatSetup* patsetup, EVO_PatternDebug* patterndebug);
    ~EVD_SegVMap();

    EVD_SegVMap (const EVD_SegVMap &);
    EVD_SegVMap &operator = (const EVD_SegVMap &);
    void Zap();

    EVO_PatternDebug* GetParent() { return m_patterndebug; }
    // Load the display pin list.
    int LoadInitialDisplayPinList();

    int GeneratePinList();

    // Find the pgid index in the PinList
    int FindPgid (EV_Pgid pgid) const;

    // retrieve the VectorMap structure using the start/stop times
    int GetPatternData (int64 frame_start, int64 frame_end);

    int LoadPinData (EV_Pgid pgid, 
		     char* alias_data,
		     int* color_data, 
		     int* bkcolor_data,
		     int8* edit_flags,
		     int8* level_data);


    //  checks to see if the pattern contains problems that the segment lookup
    //  object cannot process (infinite loops, jsri, etc. 
    int CheckSegmentLookup();

    int GeneratePinCycleMap (PatternLV* patlv, EV_PatternType &pat_type);
    int FindTimeIndex (int64 find_time, int end_flag = 0);
    // The number of cycles stored in the VectorMap
    int GetNumCycles ();
    // Use seglookup to find the cycle number from a cycle time;
    int GetCycleNumber(int64 cycle_time);
    int64 GetCycleTime(int cycle_num);

    int GetNumTriggers();
    const char* GetTriggerName(int trig_index);

    int GetNumPinRefs();
    const char* GetPinRefName(int pinref_index);

    //----------------------------------------------------------------------
    // Load VectorMap data into the SegmentInfo CycleHeader
    //----------------------------------------------------------------------
    int LoadVectorMap (EVD_SegInfo *seg_info);
    EV_VSegVectorMap& GetVectorMap() { return VectorData->GetVectorMap(); }

    // load data into EVD_SegInfo class for storage and access
    int LoadViewWindow (EVD_SegInfo *seg_info, int64 frame_start, int64 frame_end);
    int LoadLabelData (EVD_SegInfo* seginfo, int* label_array);
    int LoadMicroInstrData (EVD_SegInfo* seginfo, int* micro_array);
    int LoadTrigInstrData (EVD_SegInfo* seginfo, const char* trigger_name, int8* trig_array);
    int LoadPinReferenceInstrData (EVD_SegInfo* seginfo, const char* pinref_name, int8* pininstr_array);
    int LoadWFRefData (EVD_SegInfo* seginfo, int* wfref_array);
    int LoadCommentData (EVD_SegInfo* seginfo, int* comment_array);
    int LoadWaveforms (EV_Pgid pgid, EVD_SegInfo *seg_info);

    char* GetMsdiCommentData (int pat_id, int32 vec_index);
    // retrieve the cycle/time limit for the segment;
    int GetSegBounds (int32 &max_cycle, int64 &max_time, int force_reload = FALSE);
//    int GetMSDSegBounds (int32 &max_cycle, int64 &max_time);
    int GetMsdiSegBounds (int32 &max_cycle, int64 &max_time);
    // retrieve the minimum time period of the thread
    int64 GetMinPeriod();
    int64 GetMsdiMinPeriod();

    int UpdatePinData (int pat_id, int offset, int scan_offset, EV_Pgid pin_id, int alias, int cycle_index);
    int UpdateMicroInstrData (int pat_id, int vec_index, const char* micro_instr);
    int UpdateTrigInstrData (int pat_id, int vec_index, const char* trigger_name, const char* trig_data);
    int UpdatePinReferenceInstrData (int pat_id, int vec_index, const char* pinref_name, const char* pininstr_data);
    int UpdateCommentData (int pat_id, int vec_index, const char* comment);
    int UpdateWFRefData (int pat_id, int vec_index, const char* wfref);
    int UpdateLabelData (int pat_id, int vec_index, const char* label, const char* old_label);

    // retrieve the total number of pins in the segment
    int GetNumPins ();
    // retrieve the list of pins for the segment
    const EV_Pgid* GetPinList(int &num_pins);
    const EV_Pgid* GetDisplayPinList (int &num_pins);
    int SetDisplayPinList (int num_pins, int* pin_data);

    void Config (const EVD_SetupDef &setup, int pin_column);
    EVD_StreamEngine &GetStreamEngine ();
    const EVD_StreamEngine &GetStreamEngine () const;

    void LoadHWWaveformData (EVD_HWWaveformData &wfdata, int seg_index); // load EVO_PatternDebug object EVD_HWWaveformData member
    EVD_SimTimingStatus LoadSimTimingData (EVD_SimTimingInfo &sim_timing_info, EVD_SegInfo* seg_info, int num_cycles); // load EVO_PatternDebug object EVD_SimTimingInfo with unique gcells
    const char* GetSupplementalErrorString(evpd_error error_flag);
    boolean IsDatalogMode();
    void SetDatalogMode(boolean datalog_mode);
    // get a tester channel number that works with hS cards
    static int GetTCNum (EV_Pgid pgid, int site = 1); 

    boolean ValidMap() { return (VectorData != NULL) ? VectorData->ValidMap() : FALSE; }
	

    /*
    int InsertVector (int VSegId, int pattern_index, int vec_index, int mode);
    int DeleteVector (int VSegId, int pattern_index, int vec_index);
    */

    

};  //end SegVMap


/* ***************************************************************************** */
class EVD_SetupPinDef;		/* forward reference */
struct EVD_SMSetupColumn_t;	/* forward reference */

#define MAX_PINFO_PER_BLOCK	64

// May17,04 When increasing elements in enum please update corresponding bit-fields as well.
// Albina changed header column order
enum EVD_SetupColTypes {
    EVD_NoColumnType,
    EVD_ShowCount,
    EVD_ShowPatName,
    EVD_ShowVector,
    EVD_ShowEVOLine,
    EVD_ShowPeriod,
    EVD_ShowCTime,
    EVD_ShowLabel,
    EVD_ShowPins,
    EVD_ShowWFTRef,
    EVD_ShowUInst,//MicroInstruction
    EVD_ShowPinRefs,//Pin Refs
    EVD_ShowEvent, // Sync Refs //105758 add EVD_ShowEvent (TriggerRef) column definition
    EVD_ShowComment,
    EVD_MaxSetupType
};
const char *EVD_SetupColTypesToName(EVD_SetupColTypes);
const char *EVD_SetupColTypesToAsciiName(EVD_SetupColTypes);

enum EVD_SetupAttribute {
    EVD_AttrNone 	= 0x0,
    EVD_AttrFiltered	= 0x1,		/* flag that tells this object that it's not the original */
    EVD_AttrHidden	= 0x2,		/* pin or column is hidden, will not appear in visible array */
    EVD_AttrTempHide	= 0x4,		/* use this for a temporary GUI hiding filter, not for the user */
    EVD_AttrOnFail	= 0x8,		/* pin is normally hidden but added to visible when it fails */
    EVD_AttrHasFail	= 0x10,		/* use this with AttrOnFail to show failing pins */
    EVD_AttrBus		= 0x20,		/* display bus pins in bus mode */
    EVD_AttrGUI6	= 0x40,
    EVD_AttrGUI7	= 0x80,
    EVD_AttrGUI8	= 0x100,
    EVD_AttrGUI9	= 0x200,
    EVD_AttrGUI10	= 0x400,
    EVD_AttrGUI11	= 0x800 	/* we need to retool the structs below if this grows past here */
};
char EVD_GetSetupAttributeName(EVD_SetupAttribute attr, boolean ASCII = FALSE);
const char *EVD_SetupAttributeToName(EVD_SetupAttribute, boolean ASCII = FALSE);

enum EVD_WaveformMergeType {
    EVD_MergeDefault,
    EVD_MergeDriveCompare,
    EVD_MergeDriveResponse,
    EVD_MergeCompareResponse,
    EVD_MergeAll,
    EVD_MergeNone,
    EVD_MergeLast		/* must be last entry */
};
const char *EVD_WaveformMergeTypeName (EVD_WaveformMergeType type);
const char *EVD_WaveformMergeTypeName (int index); /* used by tool to build list of options */
#define EVD_WaveformMergeTypeNum      ((int)EVD_MergeLast)

/* EVD_WaveformScopeMode is only used per pin (EVD_SetupPinrec_t).  When EVD_ScopeModeDefault
 * is selected the mode of the pin will be equal to the Scope field in EVD_SetupPinDef:
 * FALSE = EVD_ScopeModeResponse and TRUE = EVD_ScopeModeScope
 */

enum EVD_WaveformScopeMode {
    EVD_ScopeModeDefault,
    EVD_ScopeModeResponse,
    EVD_ScopeModeScope,
    EVD_ScopeModeLast		/* must be last entry */
};
const char *EVD_WaveformScopeModeName (EVD_WaveformScopeMode mode);
#define EVD_WaveformScopeModeNum      ((int)EVD_ScopeModeLast)

enum EVD_WaveformDisplayMode {
    EVD_DisplayWaveform,
    EVD_DisplayAlias,
    EVD_DisplayWaveformAlias,
    EVD_DisplayLast		/* must be last entry */
};
const char *EVD_WaveformDisplayModeName (EVD_WaveformDisplayMode mode);
const char *EVD_WaveformDisplayModeName (int index); /* used by tool to build list of options */
#define EVD_WaveformDisplayModeNum      ((int)EVD_DisplayLast)

/* If you update this struct's parameters, you'll need to update the EVD_SMSetupColumn_t
   struct below and update the Init method in each struct as needed. */

struct EVD_SetupColumn_t {
// May17,04 When changing bit fields. Please make sure there are enough fields for all the elements in the enum.
    EVD_SetupColTypes Type			: 6;		/* type to be displayed */ 
    unsigned32 Seg				: 10;		/* segment it belongs in */
    EVD_SetupAttribute Attribute		: 16;		/* Show on fail, hidden, etc. */
    unsigned32 ScrollPosition			: 12;		/* present scroll position for field */
    unsigned32 Width				: 14;		/* width of column in pixels */
    unsigned32 Spare1				: 6;
    EVD_SetupPinDef *PinDef;				/* Will be NULL unless type is set via
							   SetType method below */
    void operator=(const EVD_SetupColumn_t &other);
    void FastCopy(const EVD_SetupColumn_t &other);
    void Init();					/* will initialize and make no assumptions */
    void Zap();						/* will remove pin record if defined */
    void SetBit(int bit)	{ Attribute = EVD_SetupAttribute(Attribute | bit); }
    void ResetBit(int bit)	{ Attribute = EVD_SetupAttribute(Attribute & ~bit); }
    boolean IsHidden() const { return (Attribute & (EVD_AttrHidden | EVD_AttrTempHide)); }
    boolean IsAvailable() const { return !(Attribute & EVD_AttrTempHide); }

    void Init(const EVD_SMSetupColumn_t &);
};
#define EVD_SetupColumnSize	(sizeof(EVD_SetupColumn_t)/sizeof(int))

/* This struct if very similar to the EVD_SetupColumn_t above. I was going to implement them
   with a common sub-struct but since the GUI tool will be actively using the EVD_SetupColumn_t
   struct, I felt that to be a burden. Also, a union of a live pointer and an integer is an
   invitation to a disaster. So I chose to implement these as two independent structures with
   a method on each to do the interchange between them. Both structs will have to be updated
   for any new parameters */

struct EVD_SMSetupColumn_t {
    EVD_SetupColTypes Type		: 6;		/* type to be displayed */ 
    unsigned32 Seg				: 10;		/* segment it belongs in */
    EVD_SetupAttribute Attribute	: 16;		/* Show on fail, hidden, etc. */
    unsigned32 ScrollPosition		: 12;		/* present scroll position for field */
    unsigned32 Width			: 14;		/* width of column in pixels */
    unsigned32 Spare1			: 6;
    int32 PinId;					/* index into pin array for data */

    void Init(const EVD_SetupColumn_t &);
};
#define EVD_SMSetupColumnSize	(sizeof(EVD_SMSetupColumn_t)/sizeof(int))

/* Pin information struct. */

struct EVD_SetupPinrec_t {
    unsigned32 Pgid				: 16;		/* pgid of pin for pins */
    EVD_SetupAttribute Attribute	: 16;		/* Show on fail, hidden, etc. */
    unsigned32 BusBit			: 12;		/* which bit in the bus I represent */
    unsigned32 BusWord			: 10;		/* word number it fits in */
    unsigned32 BusNum			: 8;		/* index into bus data structure, 0 for no bus */
    unsigned int PreceedingSpace: 1;		/* preceed pin column with space */
    unsigned32 Spare2			: 1;
    signed short ScopeLevel		: 16;		/* Index into Global LevelsTable.  -1 for default. */
    EVD_WaveformMergeType Merge		: 4;		/* how the user wants to display the waveforms */
    EVD_WaveformScopeMode Scope		: 2;
    unsigned32 Spare4			: 10;

    void operator=(const EVD_SetupPinrec_t &other);
    void Init();
    void SetBit(int bit)	{ Attribute = EVD_SetupAttribute(Attribute | bit); }
    void ResetBit(int bit)	{ Attribute = EVD_SetupAttribute(Attribute & ~bit); }
};
#define EVD_SetupPinrecSize	(sizeof(EVD_SetupPinrec_t)/sizeof(int))


class EVD_SMSetupGlobal;

class EVD_SetupGlobal {
    public:
	EVD_SetupGlobal ();
	EVD_SetupGlobal (const EVD_SetupGlobal &);
	~EVD_SetupGlobal ();
	EVD_SetupGlobal &operator = (const EVD_SetupGlobal &);

	void Init (const EVD_SMSetupGlobal &global);
	void Zap ();

	void SetResolution (const char *string);
	const char *GetResolution () const;
	void ZapResolution ();

	void SetVoltageStep (const char *string);
	const char *GetVoltageStep () const;
	void ZapVoltageStep ();

	void SetMerge (EVD_WaveformMergeType merge);
	EVD_WaveformMergeType GetMerge () const;

	void SetDMode (EVD_WaveformDisplayMode mode);
	EVD_WaveformDisplayMode GetDMode () const;

	EVD_ScopeLevelTable &GetLevels ();
	const EVD_ScopeLevelTable &GetLevels () const;

	void DebugDump(FILE *fp=stdout, int indent=0) const;

    private:
	char *Resolution;
	char *VoltageStep;
	EVD_WaveformMergeType Merge;
	EVD_ScopeLevelTable Levels;
	EVD_WaveformDisplayMode DMode;
};

class EVD_StreamPtrArray {
    friend class EVD_VWFDataLog;
    public:
	EVD_StreamPtrArray ();
	EVD_StreamPtrArray (const EVD_StreamPtrArray &);
	~EVD_StreamPtrArray ();
	EVD_StreamPtrArray &operator= (const EVD_StreamPtrArray &);

	const EVD_BaseStream *operator[] (int index) const;
	EVD_BaseStream *operator[] (int index);

	void Zap ();
	void PreSize (int num_streams);

	void AddStream (const EVD_BaseStream *stream);

	int NumStreams () const;
	const EVD_BaseStream **GetStreamsConst () const;
	const EVD_BaseStream **GetStreams () const;
	EVD_BaseStream **GetStreams ();

    private:
	VIntPtrArray Ptrs;
};

/* The EVD_SetupDef class and EVD_SetupPinDef sub class are used by the GUI tool to 
   manage the setup. The SetupDef can be initialized from a EVD_SMSetupDef which is 
   stored and saved in the EVO_PatternDebug. The idea is that the user can Load a saved 
   setup as a starting point. The setup is a transient to be dynamically modified as part 
   of the debug. But at any time, the user can save the setup back to the PatternDebug 
   object or do a SaveAs a new setup object. Any named setup objects in the PatternDebug 
   object will get saved to the eva or evo file upon save of the program. The EVD_SetupDef 
   class level lives in virtual memory and has two internal versions, the full definition 
   and the visual definition. */

class EVD_SetupPinDef {
    public:
	EVD_SetupPinDef();
	EVD_SetupPinDef(const EVD_SetupPinDef &);
	~EVD_SetupPinDef();

	EVD_SetupPinDef &operator=(const EVD_SetupPinDef &);

			/* for all the following services the filtered parameter will
			   determine which array is returned, the filtered or the user
			   setup version. */
				/* Will return the number of pins in the record. */
	int NumPins(boolean filtered = TRUE) const;
				/* Will return the number of columns for the filtered array, factoring 
				   for bus displays */
	int NumColumns() const;
				/* Will return a modifyable version of the array */
	EVD_SetupPinrec_t *GetPins(boolean filtered = TRUE);
				/* Will return a read only version of the array */
	const EVD_SetupPinrec_t *GetPins(boolean filtered = TRUE) const;

			/* the following pin editing services will work on the setup version. The
			   visable version should be manipulated with the attributes. */
				/* Will add a new pin in to the definition. Use -1 to put it at the end.
				   Will return the position in the array. Will default to non hidden and
				   non bus and can be edited from there. */
	int InsertPin(const EV_Pgid &pin, int pos = -1);
				/* Will move a pin to a new position, moving all others out or in, will
				   return position that it was placed in (out of bounds) */
	int MovePin(int from, int to);
				/* Will delete a pin out of the setup array. Will squeeze in the hole.
				   Will return -1 if it fails. */
	int DeletePin(int pos);

			/* Bus support */
				/* Will return the number of busses in this definition */
	int NumBusses() const;
				/* Will return the number of pins a specified bus */
	int NumBusPins(int bus_num) const;
				/* Will return the name of a specified bus, returns NULL if it fails. */
	const char *BusName(int bus_num) const;
				/* Will find a bus given the name, returns -1 if it fails. */
	int FindBus(const char *name) const;
				/* Will allocate a new bus in this definition */
	int AllocateBus(const char *name);
				/* Will delete a bus and change all pins refering to it to non bus.
				   Return -1 if it fails. */
	int DeleteBus(int bus_num);
				/* Will reorder bits of the given bus, return -1 if it fails, else returns total number of bits in bus */
	int ReorderBusBits(int bus_num);
				/* Will rename a bus. Return -1 if it fails. */
	int RenameBus(int bus_num, const char *name);

				/* Will insert specified pin to specified bus in specified position
				   in the bus. This will cause the pin to be ordered into the bus
				   unless it's the first pin there. If the specified position is
				   already being used, the other pins will be moved out. If the specified
				   position is out of the existing range of positions, the position
				   will be put at the end. Will return -1 on error. */
	int InsertBusPin(int &pin_index, int bus_num, int bit_num);
				/* Will remove the specified pin from a bus and squeeze the remaining pins
				   down. The pin will be moved to the end of the bus. Return -1 on error. */
	int RemoveBusPin(int pin_index);

				/* Will set bits on all pins of bus that specified pin is on. If the
				   specified pin is not configured for bus, it will just set that bit. */
	void SetBusBits(int pin_index, int bits);
				/* Will reset bits on all pins of bus that specified pin is on. If the
				   specified pin is not configured for bus, it will just reset that pin. */
	void ResetBusBits(int pin_index, int bits);

				/* mark the HasError flag based on an error record. Return the number
				   of columns that got markered. */
        int MarkError(const EVD_FailData &);

				/* Will cause the filtered array to be regenerated and return the
				   number of pins in the new filtered array. */
	int ProcessFilter();

	boolean GetScope () const;

				/* Get/Set the scope mode for a specific pin.
				 * allow_default means if the individual pin is set to
				 * EVD_ScopeModeDefault return 'Pins' row Scope.
				 * This could also be EVD_ScopeModeDefault which
				 * would mean to look at the Global Scope field.
				 */
	EVD_WaveformScopeMode GetPinScopeMode (int pin_index, boolean allow_default = TRUE, boolean filtered = FALSE) const;
	void SetPinScopeMode (int pin_index, EVD_WaveformScopeMode mode);

	EVD_WaveformMergeType GetMerge () const;

	int32 GetScopeLevel () const;

				/* Get/Set the scope level index of a pin.
				 * allow_default means if the individual pin has
				 * no scope level selected return the 'Pins' row ScopeLevel.
				 * The default for the 'Pins' row ScopeLevel is index 0.
				 */
	void SetPinScopeLevel (int pin_index, int32 level);
	void DeletePinLevel (int index);

	void Zap();
	void Init(const EVD_SMSetupPinDef &);
	void DebugDump(boolean filtered=FALSE, FILE *fp=stdout, int indent=0) const;
    private:
  	int NPins;
  	int NVPins;
	VIntArray Pins;
	VIntArray VPins;
	VNamePool BusNames;

	/* Scope, Merge and ScopeLevel are only for the Pins row, this is the logical place to keep them */
	boolean Scope;			/* display scope (TRUE) or response (FALSE) stream in hardware mode */
	EVD_WaveformMergeType Merge;	/* how the user wants to display the waveforms */
	int32 ScopeLevel;		/* Index into Global LevelsTable.  -1 for default. */
};
				   
class EVD_SetupDef {
    public:
	EVD_SetupDef();
	EVD_SetupDef(const EVD_SetupDef &);
  	~EVD_SetupDef();

	EVD_SetupDef &operator=(const EVD_SetupDef &);

				/* name handling */
	void SetName(const char *name);
	const char *GetName() const;
				/* header height handling */
	void SetHeaderHeight(int num);
	int GetHeaderHeight() const;
				/* Return the number of columns */
	int NumColumns (boolean filtered = TRUE) const;
				/* Return a read only version of the config */
	const EVD_SetupColumn_t *GetColumns(boolean filtered = TRUE) const;
				/* Return a writable version of the config */
	EVD_SetupColumn_t *GetColumns(boolean filtered = TRUE);

				/* insert a new column, shift everything above out. Will add to end
		   		if -1 is specified. Return actual position. */
	int InsertColumn(EVD_SetupColTypes type, int segment, int pos = -1);
				/* move column, move everything else out to compensate. Return position. */
	int MoveColumn(int from, int to);
				/* delete a column, compress the array down. Return -1 if it fails. */
	int DeleteColumn(int which);

				/* mark the HasError flag based on an error record. Return the number
				   of columns that got markered. */

        int MarkError(const EVD_FailData &);

				/* Will cause the filtered array to be regenerated and return the
				   number of columns in the new filtered array. */
	int ProcessFilter();

		/* Support for the Global Setup */

	const EVD_SetupGlobal &GetGlobal () const;
				/* Access to the Resolution member of Global */
	const char *GetResolution () const;
	void SetResolution (const char *string);
				/* Access to the VoltageStep member of Global */
	const char *GetVoltageStep () const;
	void SetVoltageStep (const char *string);
				/* Access to the Merge member of Global */
	EVD_WaveformMergeType GetGlobalMerge () const;
	void SetGlobalMerge (EVD_WaveformMergeType merge);
				/* Access to the DMode member of Global */
	EVD_WaveformDisplayMode GetGlobalDMode () const;
	void SetGlobalDMode (EVD_WaveformDisplayMode mode);
				/* Global LevelsTable Reference */
	const EVD_ScopeLevelTable &GetGlobalLevelsTable () const;
				/* Number of levels entries in the Global LevelsTable */ 
	int NumGlobalLevels () const;
				/* Access to the ScopeLevels entries.  Returns NULL if index/string invalid. */
	EVD_ScopeLevels *GetGlobalLevel (int index);

				/* Add new Level to Global LevelsTable.  Returns index or -1 if failed to add. */
	int AddGlobalLevel (const char *string);
				/* Delete Level from Global LevelsTable */
	void DeleteGlobalLevel (int index);
	void DeletePinLevel (int index);
				/* Given Level name get the index into the Global LevelsTable */
	int GetGlobalLevelIndex (const char *string) const;
				/* Get the scope mode for a specific pin. */
	EVD_WaveformScopeMode GetPinScopeMode (int seg, int pin_index, boolean filtered = FALSE) const;

				/* Initialize this setup using shared memory setup */
	void Init(const EVD_SMSetupDef &);
				/* Save the setup ASCII to a provided file */
	void Save(FILE *fp);
				/* Load the setup from provided ASCII file. If the object's
				   name if NULL or zero length and the file object name is
				   defined then the file object name will be put into the name.
				   A FALSE will be returned if any syntax error is encountered. */
	boolean Load(FILE *fp);
				/* Configure the setup with the segment indexes from the PatDebugDataSet */
	void Config(uint32_t *Slices, int NumSlice);
	void Config(EVD_PatDebugDataSet &pdset);
	const int *GetConfig(int &nsegs) const;
	int AllocSeg(int seg);
	void Zap();
        void AdjustSetupForPatternMode();

	void DebugDump(boolean filtered=FALSE, FILE *fp=stdout, int indent=0) const;
    private:
	int NCols;
	int NVCols;
	VIntArray Columns;
	VIntArray VColumns;
	VIntArray SliceConfig;
	char *Name;
	int HdrHeight;
	EVD_SetupGlobal Global;
};

/* Shared memory version of Setups for saving and loading */

class EVD_SMSetupPinDef : public BaseSharedObject {
    public:
	EVD_SMSetupPinDef();
	EVD_SMSetupPinDef(const EVD_SMSetupPinDef &);
	~EVD_SMSetupPinDef();
	EVD_SMSetupPinDef &operator = (const EVD_SMSetupPinDef &);

	int NumPins() const;
				/* create a SM pin block from the VM block */
	void Init(const EVD_SetupPinDef &);
	void Zap();

        // The following methods are used to create the shared memory object
        void addBusName(int busIndex, const char* busName);
        void defineNumPins(int numPins);
        void setPinData(int pinIndex, EVD_SetupPinrec_t pinData);
        const IntArray& GetPinInfo() { return PinInfo; }
        const ShmptrNamePool& GetBusNames() { return BusNames; }

	friend class EVD_SetupPinDef;
	friend class EVO_PatternDebug;
    private:
	IntArray PinInfo;
 	ShmptrNamePool BusNames;
	boolean Scope;
	EVD_WaveformMergeType Merge;
	int32 ScopeLevel;
};

class EVD_SMScopeLevels : public BaseSharedObject {
    public:
	EVD_SMScopeLevels ();
	EVD_SMScopeLevels (const EVD_SMScopeLevels &);
	~EVD_SMScopeLevels ();
	EVD_SMScopeLevels &operator = (const EVD_SMScopeLevels &);

	void Init (const EVD_ScopeLevels &scope);
	void Zap ();

	friend class EVD_ScopeLevels;
	friend class EVO_PatternDebug;
    private:
	sm_chrptr Tag;
	sm_chrptr Low;
	sm_chrptr High;
};

class EVD_SMScopeLevelTable : public BaseSharedObject {
    public:
	EVD_SMScopeLevelTable ();
	EVD_SMScopeLevelTable (const EVD_SMScopeLevelTable &);
	~EVD_SMScopeLevelTable ();
	EVD_SMScopeLevelTable &operator = (const EVD_SMScopeLevelTable &);

	void Init (const EVD_ScopeLevelTable &table);
	void Zap ();

	friend class EVD_ScopeLevelTable;
	friend class EVO_PatternDebug;
    private:
	EVD_SMScopeLevelsArray Levels;
};

class EVD_SMSetupGlobal : public BaseSharedObject {
    public:
	EVD_SMSetupGlobal ();
	EVD_SMSetupGlobal (const EVD_SMSetupGlobal &);
	~EVD_SMSetupGlobal ();
	EVD_SMSetupGlobal &operator = (const EVD_SMSetupGlobal &);

	void Init (const EVD_SetupGlobal &global);
	void Zap ();

	friend class EVD_SetupGlobal;
	friend class EVO_PatternDebug;
    private:
	sm_chrptr Resolution;
	sm_chrptr VoltageStep;
	EVD_WaveformMergeType Merge;
	EVD_SMScopeLevelTable Levels;
	EVD_WaveformDisplayMode DMode;
};

class EVD_SMSetupDef : public BaseSharedObject {
    public:
	EVD_SMSetupDef();
	EVD_SMSetupDef(const EVD_SMSetupDef &);
	~EVD_SMSetupDef();
	EVD_SMSetupDef &operator = (const EVD_SMSetupDef &);

	void SetName(const char *name);
	const char *GetName() const;
	int NumColumns() const;
				/* create a SM def from the VM def */
	void Init(const EVD_SetupDef &);
	void Zap();

       // The following methods are used to create the shared memory object
       int GetHeaderHeight() const { return HdrHeight; }
       const IntArray& GetColumns() const { return Columns; }
       const EVD_SMSetupPinDefArray& GetPins() const { return Pins; };
    
       void SetHeaderHeight(int hheight) { HdrHeight = hheight; }
       void createColmuns(int numColmums);
       void setNumSegments(int numSegments);
       void setColumnData(int columnIndex, int segmentID, EVD_SMSetupColumn_t columnData);
       void defineNumPins (int pinSegmentIndex, int numPins);
       void addBusName(int pinSegmentIndex, int busIndex, const char* busName);
       void setPinData (int pinSegmentIndex, int pinDataIndex, EVD_SetupPinrec_t pinSetupData);

 	friend class EVD_SetupDef;
	friend class EVO_PatternDebug;
    private:
	sm_chrptr Name;
	int HdrHeight;
	IntArray Columns;
	EVD_SMSetupGlobalPtr Global;
	EVD_SMSetupPinDefArray Pins;
};

/* ***************************************************************************** */

enum EVD_WFSegFlag {
    EVD_WFSegFlagNone     = 0x0,
    EVD_WFSegFlagResponse = 0x1,
    EVD_WFSegFlagScope    = 0x2
};

class EVD_WFSegmentData : public BaseSharedObject {
    public:
	EVD_WFSegmentData ();
	EVD_WFSegmentData (const EVD_WFSegmentData &);
	~EVD_WFSegmentData ();
	EVD_WFSegmentData &operator= (const EVD_WFSegmentData &);

	void Zap ();
	void Reset ();
	void  SetDigitalSlice (const UTLDigitalSlice &digitalSlice);

	void PreSize (int num_pins); // PreSize Pins and Flags Array
	int  GetNumPins () const;
	int32 *GetPins ();
	const int32 *GetPins () const;
	IntArray &GetPinsIntArray ();

	int32 *GetPgids ();
	IntArray &GetPgidIntArray ();

	const int32 *GetFlags () const;
	IntArray &GetFlagsIntArray ();

	int32 *GetLevelsIndex ();
	IntArray &GetLevelsIndexIntArray ();

	void DebugDump (FILE *file, int indent) const;
	void DebugDump_dbg () const;

    private:
	UTLDigitalSlice m_digitalSlice;
	IntArray Pins;        /* tester channels */
	IntArray Pgids;       /* pgids */
	IntArray Flags;       /* stream type, etc. */
	IntArray LevelsIndex;  /* index into scope levels table */
};



class EVD_Timeset2dArray {
     public:
	EVD_Timeset2dArray ();
	~EVD_Timeset2dArray ();

	EVD_Timeset2dArray &operator = (const EVD_Timeset2dArray &);

	void Config (int pin, int num_timesets);
	void Config (int num_pins);

	boolean ValidPin (int pin) const;

	EVw_TimesetData *GetData (int pin) const;
	void Zap ();

     private:
        EVD_Timeset2dArray (const EVD_Timeset2dArray &); // no implmented.
	Int2dArray Data;
};



enum EVD_SimTimingInfoFlag {
    EVD_SIMFlagNone          = 0x0,
    EVD_SIMFlagDone           = 0x1,
    EVD_SIMFlagError         = 0x2,
    EVD_SIMFlagCollecting    = 0x4,
    EVD_SIMFlagWaiting       = 0x8,

    EVD_SIMFlagBlockExec  = (EVD_SIMFlagCollecting | EVD_SIMFlagWaiting | EVD_HWDFlagDone),
};



class EVD_SimTimingInfo :public BaseSharedObject {      
public:
  EVD_SimTimingInfo();
  ~EVD_SimTimingInfo();

  //--------------------------------------------------------------------
  // Clears the Pins, UniqueGCells list and TimingPerGCell data. This is
  // called when the display is scrolled to an area beyond the bufferd
  // region.
  //--------------------------------------------------------------------
  void Zap ();
  void PreSizePins(int largest_pin);

  //--------------------------------------------------------------------
  // add pins for a segment to the list and resize the UniqueGCells
  // and TimingPerGcell objets
  //--------------------------------------------------------------------
  void AddPins(int num_pins, const EV_Pgid* pins);


  //--------------------------------------------------------------------
  // Returns list of pins (pgids) contained in the oject.  Also
  // returned is the number of pins in the list.
  //--------------------------------------------------------------------
  int* GetPinList(int& num_pins);

  
  boolean CheckFlag (EVD_SimTimingInfoFlag flag) const; // checks that all bits in 'flag' are set in 'Flag'
  boolean CheckAnyFlag (EVD_SimTimingInfoFlag flag) const; // checks that any bit in 'flag' is set in 'Flag'
  void SetFlag (EVD_SimTimingInfoFlag flag);
  void ClearFlag (EVD_SimTimingInfoFlag flag);

  void SetStart (int64 start) { Start = start; }
  int64 GetStart () const     { return Start; }
  void SetStop (int64 stop)   {Stop = stop; }
  int64 GetStop () const      { return Stop; }

  IntArray& GetUniqueGCells(int pgid) { return UniqueGCells[pgid]; }
  IntArray& GetGCellLookup(int pgid)  { return GCellLookup[pgid]; }

  void SetLargestPin(int largest_pin) { LargestPin = largest_pin; }
  int  GetLargestPin() { return LargestPin; }

  void TimingInfoConfig(int pin, int num_timesets);
  
  EVw_TimesetData* GetTimesetData(int pin);

private:
  IntArray              Pins;
  Int2dArray            UniqueGCells;
  Int2dArray            GCellLookup;
  EVD_Timeset2dArray    TimingPerGCell;
  EVD_SimTimingInfoFlag Flag;
  int64                 Start;
  int64                 Stop;
  int                   LargestPin;
};




/* ***************************************************************************** */

struct EVD_CycleAndFail {
    int64 CycleStart;
    boolean Fail;
    int32 Spare;    /* keep it 64 bit aligned */
};

class EVD_FailData : public BaseSharedObject {
    public:
	EVD_FailData();
	EVD_FailData(const EVD_FailData &);
	~EVD_FailData();

	EVD_FailData &operator = (const EVD_FailData &);
	void Zap();
	void Reset();		/* same as Zap but it doesn't delete memory */
	void AddFail(int64 cycle, int32 pin);
	void IncrementExecs(int num = 1);
        void SetContext(EVO_PatSetup *pat_setup);
				/* Read services */
		/* number of executions that were run to collect fails */
	int32 NumExecutions() const;
		/* number of failing cycle counts */
	int32 NumFailCycles() const;
		/* stuff provided list of failing pins, return superset of failing pins or end of array */
	int32 StuffFailingPins(int32 *list, int list_size) const;
		/* sort the pin records using a provided list of pins */
	void Sort(int32 *pins, int num_pins);
	void Sort(const EVD_SetupDef &setup) const;

					/* this service tells you the fail count at a specified
					   cycle start time on a specified pin. If the pin passes
					   or is not in this record it will return 0. */
	unsigned32 FailsAtLocation(int64 loc, int pgid) const;
	unsigned32 FailsAtLocation(double loc, int pgid) const;
                            /* allows random access to fails from last known location 89294 VG */
	unsigned32 UIFailsAtLocation(int64 loc, int pgid) const;

					/* this service tells you if a cycle failed for any of the requested pins.
					      cycles is a list of cycle start times that this function will
					           fill in the Fail member of the struct for each cycle.
					      num_cycles is the number of entries in the cycles array.
					      pins is an array of pgids that that caller cares about for
					           each cycle in the cycles array.  the function only
						   checks these pins for fails on the requested cycles.
					      num_pins is the number of entries in the pins array.
					      returns FALSE only if something is wrong with an input
					           such as NULL cycles or pins or 0 num_cycles or num_pins. */

	boolean DidCycleFail(EVD_CycleAndFail *cycles, int num_cycles, int *pins, int num_pins) const;

					/* these services are for direct control of the traversal */
		/* get the fail time at specified location */
	int64 GetCycle(int failn) const;
	double GetTime(int failn) const;
		/* get the number of failing pins for fail location */
	int NumFailingPins(int failn) const;
		/* get the pin pgid for the specified fail and pin index */
	int32 GetPin(int failn, int pinn) const;
		/* get the number of accumulated fails for the specified fail and pin index */
	int32 GetPinFailCount(int failn, int pinn) const;

					/* these services are for assisted traversal */
		/* assign locator to first fail, will return FALSE if there are no fails */
	boolean FirstFail();
		/* increment or decrement locator to next pin fail, increment or decrement
		   to next fail count as needed, return FALSE after end or beginning of fails. */
	boolean NextFailPin();
	boolean PreviousFailPin();
		/* increment or decrement locator to next fail count, set to first pin,
		   return FALSE after end or beginning of fails. */
	boolean NextFailCount();
	boolean PreviousFailCount();
		/* get the fail time at locator */
	int64 GetCycle() const;
		/* get the pin pgid at locator */
	int32 GetPin() const;

	const int *GetPinUsedFlags() const;
	int FindCountPosition(int64) const;
	int FindExactCount(int64) const;
	void DumpFails(FILE *fp = stdout, int indent = 0) const;
        void ResetLastFailLoc();

    private:
	int32 NumExecs;
	int32 NumFails;
	int32 NumSegs;
	EVD_PinFailInfo Locator;
	EVD_PinFailInfo LastFailLoc;
	IntArray FailCycles;
	Int2dArray FailingPins;
	IntArray SegConfig;
        EVO_PatSetupPtr PatSetup;
	boolean AddPin(int pin);
};

/* ***************************************************************************** */

enum EVD_ExecStatCell {
    EVD_EX_NumFails,		/* User defined number of fails to collect */
    EVD_EX_NumLoops,		/* User defined number of execution loops per exec */
    EVD_EX_RefSeg,		/* User defined reference segement */
    EVD_EX_IgnoreFail,		/* User defined ignore fail count - ref segment */
    EVD_EX_StopCount,		/* User defined stop count - ref segment */
    EVD_EX_PatternRow,		/* User defined Thread pattern row */
    EVD_EX_EnableStartLabel,    /* User defined Start Label enable */
    EVD_EX_StartLabel,          /* User defined Start Label */
    EVD_EX_ExecLimit,           /* User defined executioin loop limit for MSD */
    EVD_EX_RunToEnd,            /* User defined run to end */
    EVD_EX_MaxExecStatCell
};
const char *EVD_ExecStatCellName(EVD_ExecStatCell);

enum EVD_ExecStatStrs {
    EVD_ES_Segment,		/* Segment name for this row */
    EVD_ES_Count,		/* End cycle count for this segment */
    EVD_ES_Location,		/* End vector location for this segment */
    EVD_ES_NFails,		/* Number of fails recorded on this segment */
    EVD_ES_MaxStatStrs
};
const char *EVD_ExecStatStrsName(EVD_ExecStatStrs);

enum EVD_ExecMSDCollectMode {
    EVD_EX_MSDCollectFromStart,	/* Collect data from start of execution */
    EVD_EX_MSDCollectFromEnd,	/* Collect data from the end of execution */
    EVD_EX_MSDCollectFromLabel,	/* Collect data from label */
    EVD_EX_MSDCollectFromCount, /* Collect data from count */
    EVD_EX_MaxMSDCollectModes
};


#if defined(PHASE_EXEC_LIB)

struct EVD_HWWaveformStruct {
    int                NumSlices;
    EVD_WFSegmentData *SegDataPtr;
    boolean            Valid;
};

#endif

class EVD_ExecStatus : public BaseSharedObject {
    public:
	EVD_ExecStatus();
	EVD_ExecStatus(const EVD_ExecStatus &);
	~EVD_ExecStatus();

	EVD_ExecStatus &operator=(const EVD_ExecStatus &);
        struct EVD_LEVEL_STRUCT {
                double low;
                double high;
                double step;
        };

	void SetParent(const EVO_PatternDebug &);
	EVO_PatternDebug *GetParent() const;

				/* Return number of executions done for last execute command */
	unsigned32 GetNumExecs() const;
				/* Return number of segments for present setup */
	unsigned32 GetNumSegments() const;
				/* Return the execution transaction count */
	unsigned32 GetTransaction() const;
				/* Return user programable expression. Non const method will allocate 
				   expression as needed. Any improper input will return NULL. */
	Expr *GetExpr(EVD_ExecStatCell, boolean Allocate = FALSE);
	const Expr *GetExpr(EVD_ExecStatCell) const;
				/* Return status string for segment index. Will return safe strings
				   no matter of input. */
	const char *GetStatusStr(int segn, EVD_ExecStatStrs) const;

    	/* MSD support routines */
        static EVD_ExecMSDCollectMode GetCollectMode();
        void SetCollectMode(EVD_ExecMSDCollectMode mode);
        boolean IsStartLabelEnabled();
        void SetStartLabelEnabled(boolean status);
        const char* GetStartLabel();
        void SetStartLabel(const char *label);
        static const char* GetCollectLabel();
        void SetCollectLabel(const char *label);
        static int GetCollectCount();
        void SetCollectCount(const char* count);
        boolean IsRunToEnd();
        void SetRunToEnd(boolean status);
        unsigned32 GetIgnoreCount();
        void SetIgnoreCount(const char* ignore_count);
        unsigned32 GetStopCount();
        void SetStopCount(const char* stop_count);
        int GetPatternRow();
        void SetPatternRow(const char* pattern_row);
        int GetNumLabels();
        const char** GetLabelArray();

	void DebugDump(FILE *fp=stdout, int indent=0) const;
	void Zap();
#if defined(PHASE_EXEC_LIB)
	boolean ProcessExec();
	boolean ProcessLastExec();
	boolean ProcessUpdate();
	boolean ProcessHWWaveforms();
        boolean ProcessHWWaveformsUnison();
        int GetCycle(const UTLDigitalSlice &slice, int64 time, double &startTime) const;
        void GetPgid(EV_Pgid *pin_list, int num_pins, EV_Pgid &all_pins);
#endif
  friend class UTLPatDebugWFCapture;
    private:
	EVO_PatternDebugPtr Parent;		/* pointer to parent object */
	unsigned32 NumExecs;			/* total number of executions that were done */
	unsigned32 NumLoops;			/* number of execution loops that were done */
 	unsigned32 NumSegs;			/* number of segments in present setup */
  	unsigned32 LoopsToExecute;		/* number of expected loops */
	unsigned32 TransactionCount;		/* dirty transaction count */
	ExprPtr Params[EVD_EX_MaxExecStatCell];	/* array of transient user expressions */
 	Chrptr1dArray StatStrs;			/* array of execution status strings */
    	Chrptr1dArray LabelList;                /* array of label strings */
        IntPtrArray LabelArray;                 /* array of pointers to label strings */
        static int CollectEnum;
        static unsigned32 CollectCount;
        static EV_Plid CollectPlid;
        std::map<int, EVD_LEVEL_STRUCT> m_pinLevelMap;

	Expr *AllocExpr(EVD_ExecStatCell);
public:
	unsigned32 ReadyExecution(unsigned32 &fails);
	void IncrementExecs(boolean start_loop = TRUE);
private:

#if defined(PHASE_EXEC_LIB)
        std::map<int, EVD_LEVEL_STRUCT> m_pinLevelsMap;
//	int GetNumPasses (EVD_HWWaveformData &wfdata);
        // unison setup.
        boolean SetupCaptureUnison(EVD_HWWaveformData &wfdata,
                EVD_HWWaveformStruct *waveform_struct, int num_segments, int &total_num_pins);

  void CreatePgidFromTestChannelsList(int num_pins, int* pin_list, EV_Pgid& pgid);

	int BuildPinList (EVD_WFSegFlag type_flag, EVD_HWWaveformStruct *waveform_struct, int num_segments,
		int *pin_list, int *pin_seg_list, EVW_WFCStreamType *pin_type_list, int *levels_index_list = NULL);
        int BuildPinListUnison (EVD_HWWaveformStruct *waveform_struct,
                                int num_segments,
                                int *pin_list,
                                EVW_WFCStreamType *pin_type_list,
				int *pin_seg_list,
                                int *res_pin_list,
                                int *res_channel_list,
                                int &num_res_pins,
                                int *scope_pin_list,
                                int *scope_channel_list,
                                int &num_scope_pins,
                                int *levels_index_list = NULL);
	boolean HardwareValid () const;
        double GetCommonMaxScanTime(EVD_HWWaveformData &wfdata, int numSegments) const;
        double GetMaxScanTime(int testerChan) const;
        bool CreatePinLevelMap(int *pin_list, int num_pins,
                               int *levels_index_list, int num_voltage_steps,
                               const EVD_SMScopeLevelTable *levels_table);
        void CollectScopeWaveformsUnison (EVD_HWWaveformData &wfdata,
                        int *pin_list,
                        EVW_WFCStreamType *pin_type_list,
                        int *levels_index_list,
                        int num_pins);
#endif
};
/* *********************************************************************** */

const int NumPatternFlagEX = 5;
enum EVD_PatternFlagColumnTypes {
    EVD_PDFlagNameColumn,
    EVD_PDFlagStateColumn,
    EVD_PDFLagOnColumn,
    EVD_PDFLagOffColumn,
    EVD_PDFLagNoChangeColumn
};

enum EVD_PatternFlagState {         // enum type of the active state (on/off/nc)
    EVD_PDFLagOnState,
    EVD_PDFLagOffState,
    EVD_PDFLagNoChangeState
};

enum EVD_PatternFlagCellType {
    EVD_PDCellLabel,                     // read only field in the UI
    EVD_PDCellUserDefined,               // user data cell
    EVD_PDCellNonEditable,               // user data cell which is non editable by the user
    EVD_PDCellTypeUnknown = -1           // error return value
};
//
// the values in this enum match the row of the table on which they live.
enum EVD_PatternFlagEX {
    EVD_PDFlag1 = 1,
    EVD_PDFlag2 = 2,
    EVD_PDFlag3 = 3,
    EVD_PDContinueFlag
};

class EVD_FlagStatus
{
private:
    EVO_PatternDebugPtr Parent;		/* pointer to parent object */
    EVD_PatternFlagEX requestedFlag;   /* used for query flag command parameter */
    bool requestedFlagValue;            /* user for query flag command result */
    const int numPatternFlagRows;
    const int numPatternFlagCols;
    EVD_PatternFlagState userFlagSettings[NumPatternFlagEX];
    EVD_PatternFlagState hardwareFlagState[NumPatternFlagEX];

public:
    EVD_FlagStatus(EVO_PatternDebug *parent_ptr) : Parent(parent_ptr), numPatternFlagRows(NumPatternFlagEX),  numPatternFlagCols(NumPatternFlagEX) {
       for (int ii = 0; ii < numPatternFlagRows; ii++) {
            userFlagSettings[ii] = EVD_PDFLagNoChangeState;
	    hardwareFlagState[ii] = EVD_PDFLagOffState;
       }
    };


    // Returns the number of flags rows (incl. the header) in the UI. 
    // Row index 0 is for the header, rows 1 through n are data rows
    int GetNumPatternFlagRows () const;

    // Returns cell content for the given row and column. Row index 0 
    // will return the header strings. The Method will return Null for columns 
    // EVD_PDFLagOnColumn, EVD_PDFLagOffColumn, and EVD_PDFLagNoChangeColumn when row index >= 1
    const char *GetPatternFlagCellString (int row, EVD_PatternFlagColumnTypes type) const;

    // Sets the pattern flag state for the given column to TRUE (there is no reset method). 
    // Row index starts at 1 for data rows. This method returns TRUE for valid addressing, FALSE otherwise.
    boolean SetPatternFlag (int row, EVD_PatternFlagColumnTypes type);

    // Returns a boolean value for the given row and column
    boolean GetPatternFlag (int row, EVD_PatternFlagColumnTypes type) const;

    // Returns the cell type for the given row / column. 
    EVD_PatternFlagCellType  GetPatternFlagCellType (int row, EVD_PatternFlagColumnTypes type) const;

    // API for applying the user values to the hardware
    void ApplyPatternFlags () const;

    // read the state of the requested pattern flag from the hardware. Flag state will be held in
    // the object and can be read with GetPatternFlag();
    bool ReadPatternFlagState (); 

    void DebugDump ( FILE* the_file, unsigned int the_indent ) const;

    friend class EVO_PatternDebug;
};

/* ***************************************************************************** */

class EVD_PDDisplays;

/* ***************************************************************************** */

struct EVD_CommBuff {
    int32 WPtr;
    int32 RPtr;
    int32 Buff[256];

    void Init() { WPtr = 0; RPtr = 0; };
};

class EVD_SetupCache
{
    private:
	char *Resolution;
	char *VoltageStep;

	EVD_ScopeLevelTable LevelsTable; // list of levels for scope mode

    public:
	EVD_SetupCache ();
	EVD_SetupCache (const EVD_SetupCache &);
	EVD_SetupCache &operator= (const EVD_SetupCache &);
	~EVD_SetupCache ();

	void Zap ();

	void ZapResolution ();
	char *GetResolution ();
	void SetResolution (const char *);

	void ZapVoltageStep ();
	char *GetVoltageStep ();
	void SetVoltageStep (const char *);

	const EVD_ScopeLevelTable &GetLevelsTable () const;
	void InitLevelsTable (const EVD_ScopeLevelTable &table);
};

enum EVD_PatternDebugMode {
    EVD_PDMode_PatSetup,
    EVD_PDMode_PSeq,
    EVD_PDMode_Unknown
};

//
// class EVD_PatDebugDataSet
//
// Class stores arrays retrieves VectorMap and provides access to the pattern data for a given
// segment.  Methods load the EVD_SegInfo class with this data.
// The class is referenced by the EVO_PatternDebug class.
//

class EVD_PatDebugDataSet
{
private:
    EVO_PatSetup*     m_patsetup;
    EVO_PatternDebug* m_debugobject; // pattern debug object used to collect hardware waveforms

    int64             m_start;       // start/end times for the data retrieved
    int64             m_end;
    int               ForceReload;

    int               NumDigitalSlices;   // number of active segments
    VIntArray         Slice;         // list of active slices
    VIntPtrArray      SegInfoArray;  // pointers to EVD_SegInfo class
    VIntPtrArray      SegVMapArray;  // pointers to EVD_SegVMap class
    VIntArray         PgidSegLookup; // map which pins are available in which segment
    EVD_SetupCache    SetupCache;    // stores global info from EVD_SetupDef for later executions

    bool ValidSlice(int sliceIndex);
    boolean ValidPin(EV_Pgid pgid);

    EVD_SegVMap* GetSegVMapPtr(int SegId);
    
public:
    EVD_PatDebugDataSet( void );
    ~EVD_PatDebugDataSet( void );

    EVD_PatDebugDataSet (const EVD_PatDebugDataSet &);
    EVD_PatDebugDataSet &operator = (const EVD_PatDebugDataSet &);
    void Zap();

    int AttachActiveThread();
    int InitializeContext();
    void Config (const EVD_SetupDef &setup);
    void LoadHWWaveformData (); // simply call EVD_SegVMap::LoadHWWaveformData () for all segments
    EVD_SimTimingStatus GetSimTimingInfo(int num_cycles);

    int64 SearchForLabel(int domainId, const char* search_string, int64 RefTic, int search_forward = 1, int case_sensitive = 1);
    int64 SearchForMicroInst(int domainId, const char* search_string, int64 RefTic, int search_forward = 1, int case_sensitive = 1);

    void SetDebugObject (EVO_PatternDebug *debug);
    EVO_PatternDebug *GetDebugObject ();

    EVD_SegInfo* GetSegInfoPtr(int SegId);
    EVO_PatSetup*  GetPatSetup();

    int GetNumSlice();
    const char* GetDomainName(int sliceIndex) const;
    UTLDigitalSlice GetDigitalSlice(int sliceIndex);
    uint32_t GetDigitalSliceAsInt(int sliceIndex);
    void SetDigitalSlice (int sliceIndex, const UTLDigitalSlice &slice);
//    int GetSegId(int vsegid);  // retrieve SegId from vsegid
//    int GetVSegId (int segid) const;

    // Retrieve a basic vector/cycle map for all segments given a start/stop time.
    // A larger data set is retrieved and a view window is set.
    int GetPatternData (int64 frame_start, int64 frame_end);

    //  checks to see if the pattern contains problems that the segment lookup
    //  object cannot process (infinite loops, jsri, etc. 
    int CheckSegmentLookup();

    // Get the number of cycles retrieved in the segment
    int GetNumCycles (int SegId);

    // retrieve the cycle/time limit for the segment;
    int GetSegBounds (int SegId, int32 &max_cycle, int64 &max_time);
    int64 GetMinPeriod (int SegId);


    int GetNumPins (int SegId);
    const EV_Pgid* GetPinList(int SegId, int &num_pins);
    const EV_Pgid* GetDisplayPinList (int SegId, int &num_pins);
    void SetForceReload();
    void ResetForceReload();
    int IsForceReload();
    int64 GetStart() { return m_start; }
    int64 GetEnd() { return m_end; }
}; // EVD_PatDebugDataSet */

inline bool EVD_PatDebugDataSet::ValidSlice(int sliceIndex) {return ((sliceIndex >= 0 && sliceIndex < NumDigitalSlices)); }
inline boolean EVD_PatDebugDataSet::ValidPin(EV_Pgid pgid) {return ((!pgid.IsGroup() && (PgidSegLookup[pgid] != -1)) ? TRUE : FALSE); }
inline void EVD_PatDebugDataSet::SetForceReload() {ForceReload = TRUE; }
inline void EVD_PatDebugDataSet::ResetForceReload() {ForceReload = FALSE; }
inline int  EVD_PatDebugDataSet::IsForceReload() {return ForceReload; }
// GEO
inline EVO_PatSetup*  EVD_PatDebugDataSet::GetPatSetup() {return m_patsetup; }

//
// class EVO_PatternDebug
//
// Class stores arrays retrieves VectorMap and provides access to the pattern data for a given
// segment.  Methods load the EVD_SegInfo class with this data.
// The class is referenced by the EVO_PatternDebug class.
//

#define EVd_MAX_STATUS_BUFF	4096

class EVO_PatternDebug : public BaseSymbol
{
private:
    EVD_Command       Command;		/* What execution is needed */
    EVD_FailDataPtr   FailRec;		/* Pointer to fail record */
    volatile boolean  HaltFlag;		/* abort flag */
    EVD_ExecStatusPtr Exec;		/* Pointer to Execution class */
    EVD_FlagStatus    Flags;            /* interface into pattern flags */
    EVD_PDDisplayPtr  Display;		/* Pointer to ASCII dump display class */
    volatile EVD_CommBuff CommBuff;	/* Used to communicate data from Ev_exec to tool */
    int	              StatusOffs;	/* offset into StatusBuff of next message */
    char              StatusBuff[EVd_MAX_STATUS_BUFF];	/* Big string used for object to tool status messages */
    EVD_SMSetupDefArray SetupObjs;	/* array of EVD_SMSetupDef objects */
    EVD_HWWaveformData WFData;		/* Used to communicate Response and Scope waveform data between Ev_exec and tool */
    EVD_SimTimingInfo  SimTimingData;   /* Used to communicate timing information for gcells to created the simulated waveform */
    EVD_HW_PatternDataPtr HWPatternData;  // Valid only in FX1
    IntArray lowSpeedPins;
    IntArray lowSpeedSettings;
    IntArray muxPartner;
    IntArray diffPartner;
    IntArray muxIsPrimary;
    IntArray diffIsPrimary;
    int ID;
    EVO_TIPatternPtr  FirstPat;

#if defined(PHASE_EXEC_LIB) || defined(PHASE_TM) || defined(PHASE_EXEC_TOOLS)
    boolean ProcessExec();
    boolean ProcessLastExec();
    boolean ProcessUpdate();
    boolean ProcessHWWaveforms();
    void ProcessSimTiming();
#endif

public:
    EVO_PatternDebug( void );
    EVO_PatternDebug( const char* the_name );
    virtual ~EVO_PatternDebug( void );

    EVO_PatternDebug (const EVO_PatternDebug &);
    EVO_PatternDebug &operator = (const EVO_PatternDebug &);
    void Zap();
    void ZapWFData();
		/* Execute a command to Ev_exec process. Will return FALSE is command
		   to Ev_exec did not make it. If command makes it, the Ev_exec will
		   do a Notify when it is done with the task. */
    boolean ExecuteCommand(EVD_Command comm);
		/* Halt or abort the present execution action. If Ev_exec receives this
		   it will do a unique Notify stating that the data was aborted early. */
    void Halt(bool flag = true);
    		/* Get the fail data structure. The non-const version will create the
		   data structure if needed. */
    EVD_FailData *GetFailData();
    const EVD_FailData *GetFailData() const;

    int PutMessageStr(const char *str);	/* put a message string into StatusBuff and return start offset. */
		/* Will return a status message string from a rotating buffer. This string
		   is a transient so either use it directly or copy it off. If a negative
		   number is passed in, it will return NULL. */
    const char *GetMessageStr(int offset) const;
		/* Put str into StatusBuff and call Notify with EVD_StatusMessage. Returns TRUE if sucessful. */
    boolean SendStatusMessage(const char *str);

    // -----------------------------------------------------------------------
    // Message from UTLRT to pattern debug tool that says when the waveform data is
    // finished being retrieved (causes redraw of those cells). The status of
    // the retrieve is passed back in message3).
    // -----------------------------------------------------------------------
    void SendWaveFormCompletionStatus(int status);

		/* Allocate a new EVD_SMSetupDef object and store it in this object. */
    EVD_SMSetupDef *AllocSetup(const char *name);
		/* Delete a setup object from this object. Will delete the setup object. */
    void DeleteSetup(const EVD_SMSetupDef &);
		/* Find a Setup object based on name */
    EVD_SMSetupDef *FindSetup(const char *name);
    const EVD_SMSetupDef *FindSetup(const char *name) const;
		/* Get the number of setup objects stored in object. */
    int NumSetups() const;
		/* Get a Setup object based on the index. */
    EVD_SMSetupDef *GetSetup(int index);
    const EVD_SMSetupDef *GetSetup(int index) const;

		/* Get the EVD_ExecStatus sub-object for this object. Non const version will
		   allocate the object as needed. Execution of the object (I.E. ExecuteCommand)
		   will stuff the object with the data. On notification of a new breakpoint
		   or bringup of the tool from the BreakpointTool, the ExecuteCommand(EVD_CollectFails)
		   should be called before getting the results from this object. */
    EVD_ExecStatus *GetExecStatus();
    const EVD_ExecStatus *GetExecStatus() const;
		/* Will return TRUE if one of the PWT objects is dirty and ObjectUpdate is needed. */
    boolean ObjectUpdateNeeded() const;

    EVD_HWWaveformData& GetWFData ();
    const EVD_HWWaveformData& GetWFData () const;
  EVD_SimTimingInfo&   GetSimTimingData () { return SimTimingData; }

/****************** interface into Flags ***********************************/
    // Returns the number of flags rows (incl. the header) in the UI. 
    // Row index 0 is for the header, rows 1 through n are data rows
    int GetNumPatternFlagRows () const { return Flags.GetNumPatternFlagRows (); };

    // Returns cell content for the given row and column. Row index 0 
    // will return the header strings. The Method will return Null for columns 
    // EVD_PDFLagOnColumn, EVD_PDFLagOffColumn, and EVD_PDFLagNoChangeColumn when row index >= 1
    const char *GetPatternFlagCellString (int row, EVD_PatternFlagColumnTypes type) const { 
        return Flags.GetPatternFlagCellString (row, type); 
    };

    // Sets the pattern flag state for the given column to TRUE (there is no reset method). 
    // Row index starts at 1 for data rows. This method returns TRUE for valid addressing, FALSE otherwise.
    boolean SetPatternFlag (int row, EVD_PatternFlagColumnTypes type) { return Flags.SetPatternFlag (row, type); };

    // Returns a boolean value for the given row and column
    boolean GetPatternFlag (int row, EVD_PatternFlagColumnTypes type) const { return Flags.GetPatternFlag (row, type); };

    // Returns the cell type for the given row / column. 
    EVD_PatternFlagCellType  GetPatternFlagCellType (int row, EVD_PatternFlagColumnTypes type) const { 
        return Flags.GetPatternFlagCellType (row, type); 
    };

    // API for applying the user values to the hardware
    void ApplyPatternFlags () const { Flags.ApplyPatternFlags(); };

    // read the state of the requested pattern flag from the hardware. Flag state will be held in
    // the object and can be read with GetPatternFlag();
    void ReadPatternFlagState () { Flags.ReadPatternFlagState(); };

/****************** end of interface into Flags ***********************************/
	/* Conversion to and from double to int64 */
    double TicksToTime(int64 val) const;
    int64 TimeToTicks(double val) const;

    volatile boolean *GetHaltFlag();		/* used by drivers to know when to abort */
    int GetID() { return ID; }

    boolean CollectLowSpeedSettings(EV_Pgid pgid);
    EVD_LowSpeedSettings GetLowSpeedDriveCompareSettings (int pgid); // get the cached low speed settings (pin modes)
    int GetMuxPartnerPgid(int pgid, bool &isPrimary);
    int GetDiffPartnerPgid(int pgid, bool &isPrimary);
    
    EVD_HW_PatternData* GetHWPatternData();

#if defined (PHASE_EXEC_LIB)
    EVW_WFC_Waveform       *GetResponseWFByPgid(int pgid);
#endif

    bool GetStartStopFromReference (const UTLDigitalSlice& slice, int &startCount, double& startTime, int &stopCount, double &refTime) const;
    int GetStartCycle (const UTLDigitalSlice& slice) const; // get the starting cycle of the displayed debug data set
    int GetStopCount (const UTLDigitalSlice& slice) const;  // get the cycle count of the displayed debug data set
    double GetResolution () const;

    void SetFirstPat(EVO_TIPattern* first_pat) { FirstPat = first_pat; }
    EVO_TIPattern* GetFirstPat() { return FirstPat.dref(); }
   
private:
    
    virtual boolean ParseAndLoad__vtl( void );
    virtual void    SetAncChange__vtl( BaseStatusObj*    the_obj,
                       const EVO_Status& the_status,
                       EVO_StatusData*   the_data );
    virtual void    DebugDump__vtl( FILE*        the_file     = stderr,
                    unsigned int the_indent   = 0,
                    const char*  the_selector = NULL ) const;

    // hnalband: SPR161761 - these two functions were under "#if defined ..."  macros.
    virtual boolean ExecPrep__vtl ();
    virtual boolean Execute__vtl ();
}; // EVO_PatternDebug */


#if defined (PHASE_EXEC_LIB) || defined (PHASE_EV_LIB)  


///////////////////////////  MSD Support /////////////////////////////
#include <TestProg_Stage3.hxx>

extern int GetMSDAliasLevel(char alias);
extern char GetMSDAliasPartner(char alias);

/*
  Class EVD_HW_VectorData
*/

class EVD_HW_VectorData : public BaseSharedObject {
 public:
    EVD_HW_VectorData();
    ~EVD_HW_VectorData();
    void Zap();
    
    void SetVectorData(const char *pat_name, int offset);
    const char* GetPatternName() const;
    int  GetOffset() const;
    int GetWFTRefId() const;
    int64 GetPeriodTic() const;
    void SetPinData(int tch, int cellid);
    int GetPinData(int tch) const;
    boolean PinDataValid(int tch) const;
    int GetLargestPin() const;
    void DebugDump(FILE* file = stderr, int indent = 0) const;
    
private:    
    sm_chrptr PatternName;
    int Offset;
    int Addr;
    IntArray CellIds; // stores alias for every pin.
    int WFTRefId;
    float Period;

    // Copy constructor and assignment operator are private and are not defined.
    EVD_HW_VectorData(const EVD_HW_VectorData &);
    EVD_HW_VectorData &operator = (const EVD_HW_VectorData &);
};

inline const char* EVD_HW_VectorData::GetPatternName() const { return ((const char*)(PatternName.dref())); }
inline int EVD_HW_VectorData::GetOffset() const { return Offset; }
inline int EVD_HW_VectorData::GetWFTRefId() const { return WFTRefId; }
inline int64 EVD_HW_VectorData::GetPeriodTic() const { return EV_CURTP->Stage3()->TimeToTicks((double)Period); }
inline void EVD_HW_VectorData::SetPinData(int tch, int cellid) { CellIds[tch] = cellid; }
inline int EVD_HW_VectorData::GetPinData(int tch) const { return CellIds[tch]; }
inline int EVD_HW_VectorData::GetLargestPin() const { return (CellIds.LargestDefined()); }




/*
  Class EVD_HW_PatternData
*/

class EVD_HW_PatternData : public BaseSharedObject {
 public:
    EVD_HW_PatternData();
    ~EVD_HW_PatternData();
    void Zap();

    int NumCycles() const;
    boolean GetVectorData(int cycle, const char*& pat_name, int& offset, int& wftrefid, float& period) const;
    int   GetVectorWFTRefId(int cycle) const;
    boolean GetPinData(int tch, int cycle, int& cellid) const;
    int32 GetStartCount() const;
    boolean IsRealVector(int cycle) const;
    void DebugDump(FILE* file = stderr, int indent = 0) const;
#if defined (PHASE_EXEC_LIB)
#endif    
 private:
    EVD_HW_VectorDataArray VectorData;  // stores EVD_HW_VectorDataPtr for all the cycles.
    Int64Array StartTic;		     // start tic for each cycle based on the cumulative period - used by fail processor.
    int32 StartCount;			     // TestCount of the first vector in VectorData.	
    
    int NumOrigVectors() const;
    EVD_HW_VectorData* GetVectorData(int cycle);
    EVD_HW_VectorData* GetVectorData(int cycle) const;
    
    // Copy constructor and assignment operator are private and are not defined.
    EVD_HW_PatternData(const EVD_HW_PatternData &);
    EVD_HW_PatternData &operator = (const EVD_HW_PatternData &);
};

inline int EVD_HW_PatternData::NumCycles() const { return (VectorData.LargestDefined() + 1); }
inline int32 EVD_HW_PatternData::GetStartCount() const { return StartCount; }
#endif


#endif // EVO_PATTERNDEBUG_HXX






