//******************************************************************************
// History:     Date        Comments
//              --------    ----------------------------------------------------
//  Shirley T.  12/10/96    Add the class EVW_WFCStream's member function
//                          PostEvent for dealing with the autopofiler.
//
//  Shirley T.  04/25/97    Increase resolution by changing from "float" to
//                          "double".
//
//******************************************************************************

#ifndef WFDATA_LOG_UTIL_HXX
#define WFDATA_LOG_UTIL_HXX

#if !defined(WFDATA_LOG_COMPONENT_HXX)
#include <WFDataLogComponent.hxx>
#endif


#if !defined (SHMPTRNAMEPOOL_HXX)
#endif

#if !defined(PIN_GROUP_ID_HXX)
#include <Pgid.hxx>
#endif

#define EVENT_ARRAY_INIT_STEP_SIZE 256
#define EVENT_ARRAY_DOUBLE_STEP    4
#define EVENT_ARRAY_MAX_STEP_SIZE  8192

#define EVe_WF_INVALID_SCAN_BIT  0x40000   /* 19 bits available for scan_bit in EVW_WFCEventHeaderUnion */

/* ***************************************************************************** */

/*
 * forward declarations
 */
class EVW_WFDataLog;
class EVW_WFCStream;
class EVW_WFCStreamTbl;
class EVW_WFCStartCyclesTbl;

struct EVW_WFCDataStoreHdr {
	int 		used_num;
	int		alloc_num;
	int		step_size;
	unsigned int		data_size:22;
	unsigned int		memory_paint:8;
	unsigned	bit:1; //general purposes bit
	unsigned	bit1:1; //general purposes bit
	
	unsigned int            max_step_size:16;   // stores the max value of the step_size that autoincrement can set.
	unsigned int            double_step:4;      // double the step_size every 'double_step' reallocs (max possible 15)
	unsigned int            realloc_count:4;    // stores no of times realloc has been called (max possible 15)
	                                   // realloc_count should be reset every double_step reallocs.
        unsigned int            spare1:8;          // spare bits
	
	int            spare2;            // spare int - this int is added so that the size of this struct becomes 24 bytes
	                                   
};

class EVW_WFCDataStore : public shmptr {
protected:
	char *AccountingInfo(int alloc_num, int used_num, int old_alloc_num=0);

protected:
	EVW_WFCDataStore(const ev_ShmDebugInfo &debugInfo, int size, char mem_paint, int step=8, int start=0, int double_step = 0, int max_step_size = 0);
	~EVW_WFCDataStore();
	char *operator [](int index);
	char *GetArray() const;

        const ev_ShmDebugInfo& GetDebugInfo() const
        {
          return ev_ShmDebugInfo::FindInfo(*this);
        }

public:
	int GetSize() const;
	int LargestDefined() const;
	int  GetStepSize() const;
	void PreSize(int index);
	void Squeeze(int index);
	void Zap();
};

/* ***************************************************************************** */

class EVW_WFCStreamHdlArray : public EVW_WFCDataStore {
public:
	EVW_WFCStreamHdlArray(const ev_ShmDebugInfo &debugInfo) : EVW_WFCDataStore(debugInfo, sizeof(EVW_WFStreamHdl), (char)0xFF) {}
	~EVW_WFCStreamHdlArray() {}

	EVW_WFStreamHdl &operator[](int index); //inline
	EVW_WFStreamHdl *GetArray() const; //inline
};

inline EVW_WFStreamHdl &EVW_WFCStreamHdlArray::operator[](int index) { return (*(EVW_WFStreamHdl*)EVW_WFCDataStore::operator[](index)); }
inline EVW_WFStreamHdl *EVW_WFCStreamHdlArray::GetArray() const { return (EVW_WFStreamHdl*)EVW_WFCDataStore::GetArray(); }

/* ***************************************************************************** */

/* SHMP_REPLACEMENT -diana - I tried to replace this - see below */
class EVW_WFCRowMap : public ShmptrArray {
public:
	EVW_WFCRowMap(const ev_ShmDebugInfo &debugInfo, int step=8, int start=0) : ShmptrArray(debugInfo, step, start) {}
	~EVW_WFCRowMap() {}

	EVW_WFCStreamHdlArray &operator[](int index); //inline
	const EVW_WFCStreamHdlArray &operator[](int index) const; //inline
	EVW_WFCStreamHdlArray *GetArray() const; //inline

	void DebugDump(FILE *file, int indent) const;
};

/* SHMP_REPLACEMENT -diana - I tried this -- it is problematic because now the
 * GetArray returns a EVW_WFCStreamHdlArrayPtr*, instead of a EVW_WFCStreamHdlArray*
 * You see EVW_WFCStreamHdlArray is already a shmptr... not sure how to fix this
class EVW_WFCRowMap : public EVW_WFCStreamHdl2dSArray {
public:
	EVW_WFCRowMap(const ev_ShmDebugInfo &debugInfo, int step=8, int start=0) : EVW_WFCStreamHdl2dSArray(debugInfo, step, start) {}
	~EVW_WFCRowMap() {}

	void DebugDump(FILE *file, int indent) const;
};
*/

/* ***************************************************************************** */

class EVW_WFCTimeDataArray : public EVW_WFCDataStore {
friend class EVW_WFCStream;
private:
	double *GetArray() const; //inline

public:
	EVW_WFCTimeDataArray(const ev_ShmDebugInfo &debugInfo) : EVW_WFCDataStore(debugInfo, sizeof(double), (char)0x0) {}
	~EVW_WFCTimeDataArray() {}

	double *Sort();
	double &operator[](int index); //inline
	double *GetTimeData() const; //inline

	void DebugDump(FILE *file, int indent) const;
};
inline double &EVW_WFCTimeDataArray::operator[](int index) { return (*(double*)EVW_WFCDataStore::operator[](index)); }
inline double *EVW_WFCTimeDataArray::GetTimeData() const { return (double*)EVW_WFCDataStore::GetArray(); }

/* ***************************************************************************** */

class EVW_WFCEventDataArray : public EVW_WFCDataStore {
friend class EVW_WFCStream;
private:
	EVW_WFCEventData *GetArray() const; 
	int  slot_number;       // index in WFDataLog::VMEventArrays where all the events will be posted,
                                // once a stream exceeds the size of 1 shared memory segment.

public:
	EVW_WFCEventDataArray(const ev_ShmDebugInfo &debugInfo, int num_events=0) :
		EVW_WFCDataStore(debugInfo, sizeof(EVW_WFCEventData), (char)0xFF, EVENT_ARRAY_INIT_STEP_SIZE, num_events, EVENT_ARRAY_DOUBLE_STEP, EVENT_ARRAY_MAX_STEP_SIZE) { slot_number = -1; }
	~EVW_WFCEventDataArray() {}

	EVW_WFCEventData &operator[](int index);
	EVW_WFCEventData *GetEvents() const; //inline

	void DebugDump(FILE *file, int indent) const;
	void PreSize(int index);
	int GetSlotNumber();
	void ResetSlotNumber();
};

inline EVW_WFCEventData *EVW_WFCEventDataArray::GetEvents() const { return GetArray();}

/* ***************************************************************************** */

/* The merge types are here because eventually the merge function should
 * be done by the WFDataLog class and not in the WFCapture class
 */
enum evW_Merge_Type {
    EVW_Merge_DriveCompare,
    EVW_Merge_DriveResponse,
    EVW_Merge_CompareResponse,
    EVW_Merge_All,
    EVW_Merge_Unmerged
};

const char *evW_Merge_Type_String (evW_Merge_Type value);

	struct _data_{
	    BITFIELD10(
		unsigned int Spare           : 12,
		unsigned int MergeRows       :  3,
		unsigned int ScopeRowSize    :  4,
		unsigned int ResponseRowSize :  4,
		unsigned int DriveRowSize    :  4,
		unsigned int ScopeEnable     :  1,
		unsigned int ResponseEnable  :  1,
		unsigned int DriveEnable     :  1,
		unsigned int BusEnable       :  1,
		unsigned int RowEnable       :  1
	    )
	} ;
struct EVw_row_data
{
    union {
	unsigned32 word;
	_data_ data;
    };

    EVw_row_data ();
};

/* ***************************************************************************** */

class EVW_WFCStream : public BaseSharedObject {
friend class EVW_WFCStreamTbl;
private:
	EVW_WFCEventDataArray	events;
	EVW_WFCTimeDataArray	unsorted_items;
	int			num_events;
	int			last_sorted_idx;
	unsigned int 			usage_cnt:14;
	unsigned		failed:1;
	unsigned		sorted:1;
	unsigned int			color:8;
	unsigned int			type:8;
	EV_Pgid			pgid;
	EVW_WFStreamHdl		handle;
	EVW_WFStreamHdl		header_handle;
	EVw_row_data		row_data;
        float                   resolution; // resolution of the data in this scope/response stream
	void SortEvents(EVW_WFCEventData *events);

public:
	EVW_WFCEventData *SortEvents(boolean &start_event_shuffled);
	void SortEvents(EVW_WFCEventData *events, boolean &start_event_shuffled);

	EVW_WFCStream(int num_event=0);
	~EVW_WFCStream() {}

      EVW_WFEventHdl PostEvent( double time,
				short state_type,
				boolean pass,
				boolean start_of_event,
				boolean &start_events_shuffled );
      EVW_WFEventHdl PostEvent( EVW_WFCEventData *events,
				int num,
				boolean start_of_event,
				boolean &start_events_shuffled);
      EVW_WFEventHdl PostEvent( double time,
				float per,
				unsigned count,
				boolean pass,
				boolean start_of_event,
				boolean &start_events_shuffled);

	//exect match
	const EVW_WFCEventData &GetEvent(EVW_WFEventHdl evt_hdl);
	//closest event at time
	EVW_WFEventHdl FindEvent(double time, EVW_WFSearchDir dir, boolean &start_events_shuffled);
	void PreSetNumOfEvents(int num_event);
	int NumEvents() const; //inline

	int Sorted() const; //inline
	void SetSorted(); 
	void Zap();
	int IsEventFail(EVW_WFEventHdl evt_hdl);

	void SetStreamFail(); //inline
	void SetStreamPass(); //inline
	int IsStreamFail() const; //inline

	void IncrUsage(int usage=1); //inline
	void DecrUsage(int usage=1); //inline
	int GetUsage() const; //inline

	void SetType(char new_type); //inline
	char GetType() const; //inline
	
	void SetColor(char new_color); //inline
	char GetColor() const; //inline

        void SetResolution(float new_color); //inline
        float GetResolution() const; //inline

	void SetPgid(const EV_Pgid &new_pgid); //inline
	EV_Pgid GetPgid() const; //inline

	void SetHandle(EVW_WFStreamHdl strm_hdl); //inline
	EVW_WFStreamHdl GetHandle() const; //inline

	void SetHeaderHandle(EVW_WFStreamHdl strm_hdl); //inline
	EVW_WFStreamHdl GetHeaderHandle() const; //inline

	void SetRowData (unsigned32 data);		// inline
	EVw_row_data GetRowData () const;		// inline
	unsigned int GetDriveRowSize () const;		// inline
	unsigned int GetResponseRowSize () const;	// inline
	unsigned int GetScopeRowSize () const;		// inline

	EVW_WFCTimeDataArray &GetUnsortedEvents(); //inline
	EVW_WFCEventData *GetEvents(); //inline
	EVW_WFCEventDataArray &GetEventArray(); //inline

	void DebugDump(FILE *file, int indent) const;

// PROFILER STUFF --------------------------------------------------------------
      // Posting new event for the autoprofiler -- time, type of event,
      // description, filename, linenumber, start of event, and start events
      // shuffled.
      EVW_WFEventHdl PostEvent( double   time,
				short    event_type,
				int      dscp_index,
				int      file_index,
				int      linenumber,
				boolean  start_of_event,
				boolean& start_events_shuffled );
//______________________________________________________________________________
	int GetEventSlotNumber();     // return the slot number of events
	void ResetEventSlotNumber();  // reset the slot number of events
};

inline int EVW_WFCStream::NumEvents() const { return num_events; }
inline int EVW_WFCStream::Sorted() const { return 1; } //disable internal sorting by WFDataLog object
inline void EVW_WFCStream::SetStreamFail() { failed = 1; }
inline void EVW_WFCStream::SetStreamPass() { failed = 0; }
inline int EVW_WFCStream::IsStreamFail() const { return failed; }
inline void EVW_WFCStream::SetType(char new_type) { type = new_type; }
inline char EVW_WFCStream::GetType() const { return type; }
inline void EVW_WFCStream::SetColor(char new_color) { color = new_color; }
inline char EVW_WFCStream::GetColor() const { return color; }
inline void EVW_WFCStream::SetResolution(float new_resolution) { resolution = new_resolution; }
inline float EVW_WFCStream::GetResolution() const { return resolution; }
inline void EVW_WFCStream::SetPgid(const EV_Pgid &new_pgid) { pgid = new_pgid; }
inline EV_Pgid EVW_WFCStream::GetPgid() const { return pgid; }
inline void EVW_WFCStream::SetHandle(EVW_WFStreamHdl new_strm_hdl) { handle = new_strm_hdl; }
inline EVW_WFStreamHdl EVW_WFCStream::GetHandle() const { return handle; }
inline void EVW_WFCStream::SetHeaderHandle(EVW_WFStreamHdl new_strm_hdl) { header_handle = new_strm_hdl; }
inline EVW_WFStreamHdl EVW_WFCStream::GetHeaderHandle() const { return header_handle; }
inline void EVW_WFCStream::SetRowData (unsigned32 data) { row_data.word = data; }
inline EVw_row_data EVW_WFCStream::GetRowData () const { return row_data; }
inline unsigned int EVW_WFCStream::GetDriveRowSize () const { return row_data.data.DriveRowSize; }
inline unsigned int EVW_WFCStream::GetResponseRowSize () const { return row_data.data.ResponseRowSize; }
inline unsigned int EVW_WFCStream::GetScopeRowSize () const { return row_data.data.ScopeRowSize; }
inline void EVW_WFCStream::IncrUsage(int usage) { usage_cnt += usage; }
inline void EVW_WFCStream::DecrUsage(int usage) { usage_cnt -= usage; }
inline int EVW_WFCStream::GetUsage() const { return usage_cnt; }
inline EVW_WFCTimeDataArray &EVW_WFCStream::GetUnsortedEvents() { return unsorted_items; }
inline EVW_WFCEventData *EVW_WFCStream::GetEvents() { return events.GetArray(); }
inline EVW_WFCEventDataArray &EVW_WFCStream::GetEventArray() { return events; }
inline int EVW_WFCStream::GetEventSlotNumber() {return events.GetSlotNumber();}
inline void EVW_WFCStream::ResetEventSlotNumber() {events.ResetSlotNumber();}

/* ***************************************************************************** */

class EVW_WFCStreamTbl : public EVW_WFCStreamArray {
public:
	EVW_WFCStreamTbl(const ev_ShmDebugInfo &debugInfo, int step=8, int start=0) : EVW_WFCStreamArray(debugInfo, step, start) {}
	~EVW_WFCStreamTbl();

	void DebugDump(FILE *file, int indent) const;
	// this is here to resolve compiler hiding warnings
	void DebugDump(FILE *file, int indent, const char *) const
	{ (*this).DebugDump(file,indent); }
};


/* ***************************************************************************** */

class EVW_WFCStartCycles : public EVW_WFCDataStore {
friend class EVW_WFCStartCyclesTbl;
private:
	EVW_WFCStartCycleData *GetArray() const; //inline

public:
	EVW_WFCStartCycles(const ev_ShmDebugInfo &debugInfo, int num_start_events=0) : EVW_WFCDataStore(debugInfo, sizeof(EVW_WFCStartCycleData), (char)0xFF, 8, num_start_events) {}
	~EVW_WFCStartCycles() {}

	void Sort();
	EVW_WFCStartCycleData &operator[](int index); //inline
	EVW_WFCStartCycleData *GetStartCycles() const; //inline
	int NumStartCycles() const; //inline

	void DebugDump(FILE *file, int indent) const;
};

inline EVW_WFCStartCycleData &EVW_WFCStartCycles::operator[](int index) { return *(EVW_WFCStartCycleData*)EVW_WFCDataStore::operator[](index); }
inline EVW_WFCStartCycleData *EVW_WFCStartCycles::GetArray() const { return (EVW_WFCStartCycleData*)EVW_WFCDataStore::GetArray(); }
inline EVW_WFCStartCycleData *EVW_WFCStartCycles::GetStartCycles() const { return (EVW_WFCStartCycleData*)EVW_WFCDataStore::GetArray(); }
inline int EVW_WFCStartCycles::NumStartCycles() const { return LargestDefined() + 1; }

/* ***************************************************************************** */

/* SHMP_REPLACEMENT -diana - I tried to replace this - see below */
class EVW_WFCStartCyclesTbl : public ShmptrArray {
public:
	EVW_WFCStartCyclesTbl(const ev_ShmDebugInfo &debugInfo, int step=8, int start=0) : ShmptrArray(debugInfo, step, start) {}
	~EVW_WFCStartCyclesTbl();

	EVW_WFCStartCycles &operator[](int index); 
	const EVW_WFCStartCycles &operator[](int index) const;
	EVW_WFCStartCycles *GetArray() const;

	void DebugDump(FILE *file, int indent) const;
};

/* SHMP_REPLACEMENT -diana - I tried this -- it is problematic because now the
 * GetArray returns a EVW_WFCStartCyclesPtr*, instead of a EVW_WFCStartCycles*
 * You see EVW_WFCStartCycles is already a shmptr... not sure how to fix this
class EVW_WFCStartCyclesTbl : public  EVW_WFCStartCyclesSArray {
public:
	EVW_WFCStartCyclesTbl(const ev_ShmDebugInfo &debugInfo, int step=8, int start=0) : EVW_WFCStartCyclesSArray(debugInfo, step, start) {}
	~EVW_WFCStartCyclesTbl();

	void DebugDump(FILE *file, int indent) const;
};
*/

/* ***************************************************************************** */

class EVW_WFDataLog;


#endif
