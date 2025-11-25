//******************************************************************************
// History:     Date        Comments
//              --------    ----------------------------------------------------
//  Shirley T.  12/10/96    Add the class EVW_WFDataLog's member function
//                          PostEvent for dealing with the autopofiler.
//                          Add member variable, profiler_namepool, for storing
//                          both the description and filename of the autoprofer.
//                          Add member fnction, profiler_str, for accessing the
//                          description and filename.
//
//  Shirley T.  01/15/97    Add the class EVW_WFDataLog's member function
//                          number_strings for profiler_namepool.
//
//  Shirley T.  01/17/97    Comment on the profiler_namepool -- storing only one
//                          instance of description and filename for memory
//                          management.
//
//  Shirley T.  01/21/97    Take out the default value for description in the
//                          EVW_WFDataLog's member function PostEvent to
//                          differentiate from the other PostEvent.
//
//  Shirley T.  04/25/97    Increase resolution by changing from "float" to
//                          "double".
//
//  Shirley T   02/10/98    LTXtr15172 -- Adding member function ProcessStream
//                          so that it can presize the array in the stream.
//
//******************************************************************************

#ifndef WFDATA_LOG_HXX
#define WFDATA_LOG_HXX
#ifndef WFDATA_LOG_UTIL_HXX
#include <WFDataLogUtil.hxx>
#endif
#ifndef WAVEFORMTABLE_HXX
#include <WaveformTable.hxx>
#endif
#ifndef PIN_GROUP_ID_HXX
#endif


#ifndef PWT_BASE_HXX
#endif

#ifndef EV_DIGITALBASE_HXX
#include <EV_DigitalBase.hxx>
#endif

#include "PWTBase.hxx"

class EVO_SignalHeader;
class EVO_TIPattern;

enum EVW_WFCStreamType {
	EVW_WFCNullType       = 0x00,
	EVW_WFCDrive          = 0x01,
	EVW_WFCCompare        = 0x02,
	EVW_WFCResponse       = 0x04,
	EVW_WFCExpect         = 0x08,
	EVW_WFCProfiler       = 0x10,
	EVW_WFCAnalogWaveform = 0x20,
	EVW_WFCHeader         = 0x40
};
	

class EVW_WFDataLog : public EV_PWTBase {
private:
	enum UI_Action {
		DataLog_Cut,
		DataLog_Copy,
		DataLog_Pasted
	};

	//components of a data log object
	EVW_WFCStreamTbl	stream_tbl;
	EVW_WFCStartCyclesTbl	start_cycles_tbl;
	EVW_WFCRowMap		row_map;

	int			num_rows;
	ShmptrNamePool		patternlv_names;

	//caching purposes
	EVW_WFStreamHdl		cached_stream_hdl;
	EVW_WFCStream		*cached_stream;
	EVW_WFCStartCycles	*cached_start_cycles;
	int			cached_num_cycles;
	EVW_WFStreamHdl		header_cached_stream_hdl;
	EVW_WFCStream		*header_cached_stream;
	EVW_WFCStartCycles	*header_cached_start_cycles;
	int			header_cached_num_cycles;

	//cut, copy, paste buffer
	EVW_WFDataLog::UI_Action	last_action;
	EVW_WFCStreamHdlArray		buffered_streams;		

	sm_chrptr		file_path;
	sm_chrptr		file_name;

	float			display_pos;
	float			display_res;

	boolean			dirty;

	sm_chrptr		active_patsetup;

// PROFILER VARIABLE -----------------------------------------------------------
      // Name pool for both description and filename in the autoprofiler.  The
      // index of both description and filenmae is stored in the event array of
      // each stream.  To access the description or filename, an index must be
      // supplied to the member function profiler_str().  This variable has
      // nothing to do with any Waveform datalog itself.  No multiple copies of
      // the same string in the name pool.  If a string is in the pool, the
      // index corresponds to that string in the pool is used for memory
      // management.
      ShmptrNamePool      profiler_namepool;
//______________________________________________________________________________

	ev_dig_controller_t	DigCtrl;
	
        void ClearBuffer();
	void SyncStartCycleIndex();

	int AddPatternLVName(const char *name);
	/**
	 ** sort event based on time, the array which keeps track
	 ** of start of cycles events are also sorted as a result;
	 ** deals with streams on a per stream basis, as indicated by
	 ** a previous call to ProcessStream()
	 **/
	void SortEvents();

	void Init(int num_streams, EV_Pgid *pgids, EVW_WFCStreamType *types, char *colors);

public:
	/**
	 ** constructor/destructor
	 **/
	EVW_WFDataLog();
	EVW_WFDataLog(char *name);
	EVW_WFDataLog(char *name, int num_streams, EV_Pgid *pgids, EVW_WFCStreamType *types, char *colors = NULL);
	EVW_WFDataLog(char *name, char *file_name, char *path_name, int num_streams, EV_Pgid *pgids, EVW_WFCStreamType *types, char *colors = NULL);
	//load wfdatalog object from cache
	EVW_WFDataLog(char *name, char *f_name, char *f_path);
	~EVW_WFDataLog();

	/**
	 ** object dirty since last re-filtering?
	 **/
	void Dirty(boolean dirt);
	boolean Dirty() const;

	/**
	 ** set active pattern setup by the WFCapture object
	 **/
	void ActivePatSetup(const char *setup_name);
	EVO_PatSetup *ActivePatSetup();

	/**
	 ** add new streams
	 **/
	void AddStreams(int add_streams, EV_Pgid *pgids, EVW_WFCStreamType *types, char *colors = NULL, unsigned32 *row_datas = NULL, boolean update_row_map = TRUE);

	int NumRows() const;
	int IsRowFail(int row);
	int NumStreams() const;
	int NumCycles() const;
	int StreamExists(EVW_WFStreamHdl stream_handle);

	/**
	 ** pin information on a given row
	 **/
	int GetPgids(int row_num, EV_PgidArray &pgids);

	EVW_WFStreamHdl GetStream(EV_Pgid pgid, EVW_WFCStreamType type);

	/**
	 ** returns type of stream for a given handle
	 **/
	EVW_WFCStreamType GetStreamType(EVW_WFStreamHdl stream_handle);
	
	/**
	 ** retrieve stream(s) on a given row
	 **/
	int GetStreams(int row_num, IntArray &streams);


	/**
	 ** set which stream to process
	 **/
	void ProcessStream(EVW_WFStreamHdl strm_hdl);
        void ProcessStream( EVW_WFStreamHdl the_strm_hdl, int the_total_events );
	void ProcessHeaderStream(EVW_WFStreamHdl strm_hdl);

	/**
	 ** get pin information on the stream selected by ProcessStream()
	 **/
	void GetStreamInfo(EV_Pgid &pgid, EVW_WFCStreamType &type);
	EVW_WFCStreamType GetType() const;
	void SetResolution(float new_resolution);

	/**
	 ** reset the wfdatalog object to virgin state
	 **/
	void Reset();
	void ResetCache();    // reset the whole cache, including the stream handle
        void ResetPointers(); // refresh the cache pointers from the saved stream handle

	/**
	 ** clean up
	 ** clear data but does not remove memory
	 **/
	//zap on a per row basis
	void ZapStream();
	/**
	 ** post new events
	 ** deals with events on a per stream basis, as indicated by
	 ** a previous call to ProcessStream()
	 **/
	int PostEvent(double time, short state_type, boolean pass=(boolean)TRUE, boolean start_of_event=(boolean)FALSE);
	int PostEvent(EVW_WFCEventData *new_events, int num, boolean start_of_event=(boolean)FALSE);
	int PostEvent(double time, float per, unsigned count, boolean pass, boolean start_of_event=(boolean)FALSE);

	/**
	 ** get event(s)
	 ** deals with events on a per stream basis, as indicated by
	 ** a previous call to ProcessStream()
	 **/
	//at index
	const EVW_WFCEventData &GetEvent(EVW_WFEventHdl evt_hdl);

	//all events in one stream
	EVW_WFCEventData *GetEvents(int &size);
	/**
	 ** find event
	 ** closest neighbor
	 ** deals with events on a per steam basis, as indicated by
	 ** a previous call to ProcessStream()
	 **/
	//if time does not match exactly, return the closest neighboring event,
	//otherwise, return the first or last events with that time depending
	//on the search direction flag
	EVW_WFEventHdl FindEvent(double time, EVW_WFSearchDir dir=EVW_WF_FORWARD);

	//search starting at given index, the next event that matches the state type or 
	//simply the next event
	/**
	 ** preset number of events, memory is created according to num of events
	 ** deals with events on a per stream basis, as indicated by
	 ** a previous call to ProcessStream()
	 **/
	void PreSetNumOfEvents(int num_event);
	int NumEvents() const;
	int IsEventFail(EVW_WFEventHdl evt_hdl) const;
        void SetStreamFail() { cached_stream->SetStreamFail();  }
	int GetStartTimes(FloatArray &start_times);

	/**
	 ** set fail bits for each cycle
	 ** deals with events on a per stream basis, as indicated by
	 ** a previous call to ProcessStream()
	 **/
	void SetCycleFail(int cycle_idx);
	void SetCyclePass(int cycle_idx);
	int IsCycleFail(int cycle_idx) const;
	unsigned int GetDriveRowSize () const;
	unsigned int GetResponseRowSize () const;
	unsigned int GetScopeRowSize () const;

	/**
 	 ** Set/Get the header_handle of a specified stream
 	 ** Does not work off of ProcessStream()
	 **/
	 void SetHeaderHandle (EVW_WFStreamHdl handle, EVW_WFStreamHdl header_handle);
	 EVW_WFStreamHdl GetHeaderHandle (EVW_WFStreamHdl handle);
	 int GetVSegID (EVW_WFStreamHdl handle);
         int GetSliceIndex (EVW_WFStreamHdl handle);
         int GetSliceDataRatio (EVW_WFStreamHdl handle);
         const char *GetDomainName (EVW_WFStreamHdl handle);

         int GetVSegID ();
         int GetSliceIndex ();
	/**
 	 ** set and get Header cycle data
	 **/
	void SetHeaderCycle(int cycle_idx, unsigned actual_cycle);
	void SetHeaderCyclePeriod(int cycle_idx, float period);
	void SetHeaderCycleFail(int cycle_idx);
	void SetHeaderCyclePass(int cycle_idx);
	void SetHeaderCycleActivePattern(int cycle_idx, EVW_WFPatternType type);
	void SetHeaderCyclePatternLV(int cycle_idx, const char *lv_name, EVW_WFPatternType type);
	void SetHeaderCycleOffset(int cycle_idx, int offset, EVW_WFPatternType type);
	void SetHeaderCycleScanBit(int cycle_idx, int bit);

	unsigned GetHeaderCycle(int cycle_idx);
	float GetHeaderCyclePeriod(int cycle_idx);
	int IsHeaderCycleFail(int cycle_idx);
	int IsHeaderCycleTrigger(int cycle_idx);
	EVW_WFPatternType GetHeaderCycleActivePattern(int cycle_idx);
	const char *GetHeaderCyclePatternByName(int cycle_idx, EVW_WFPatternType type);
	EVO_TIPattern *GetHeaderCyclePattern(int cycle_idx, EVW_WFPatternType type);
        EV_PWTBase *GetHeaderCyclePWTBase(int cycle_idx, EVW_WFPatternType type);
	int GetHeaderCycleOffset(int cycle_idx, EVW_WFPatternType type);
	int GetHeaderCycleScanBit(int cycle_idx);
	void PreSetNumOfCycles(int num_cycle);
	virtual void DebugDump__vtl(FILE *, unsigned int, const char *selector=NULL) const;
	void DebugDump_dbg() const;
	virtual const char *Id__vtl() const;

	/**
	 ** pre-merge before bringing up the ui tool
	 **/
	int PreMerge(EVW_WFStreamHdl *streams, int num);

	/**
	 ** cut and copy stream
	 **/
	int CutStream(int row, EVW_WFStreamHdl cut_stream); //Cut followed by a Paste constitute a Merge streams action
	int CopyStream(EVW_WFStreamHdl cut_stream);
	int PasteStream(int row, boolean insert_new_row=(boolean)FALSE);
	int HideStream(int row, EVW_WFStreamHdl hide_stream);
	int HideStream(int row, EVW_WFStreamHdl *hide_streams, int num_to_hide); 
	int ShowStream(int row, EVW_WFStreamHdl show_stream, boolean insert_new_row=(boolean)FALSE); 
	/**
	 ** swap two rows, or two pins on the same row
	 **/
	int Move(int row1, int row2, boolean insert_before=(boolean)TRUE);

	/**
	 ** save to and load from cache
	 **/
	int SaveToCache(const char *file = NULL, const char *path = NULL);
	int LoadFromCache();

	/**
	 ** Access to UI informed scaling and position values, 6-9-94 VG
	 **/

	void SetDisplayPos ( float value ) { display_pos = value; }
	void SetDisplayRes ( float value ) { display_res = value; }
	float GetDisplayPos () { return display_pos; }
        float GetDisplayRes () { return display_res; }

// PROFILER STUFF --------------------------------------------------------------
      // Constructing Waveform datalog for autoprofiling, use EVW_WFDataLog with
      // argument -- char* name, int number_of_streams (levels), EV_Pgid* pgids,
      // EVW_WFCStreamType *types, and char *colors = NULL.

      // Posting new event for the autoprofiler -- time, type of event,
      // description, filename, linenumber, and start of event.
      // deals with events on a per stream basis, as indicated by a call to
      // ProcessStram()
      int PostEvent( double      time,
		     short       event_type,
		     const char* dscp,
		     const char* file = 0,
		     int         line = -1,
		     boolean     start_of_event = ( boolean )FALSE );

      // Getting all events in a stream, use member function, GetEvents.
      // deals with events on a per stream basis, as indicated by a call to
      // ProcessStream

      // Getting the string that stores in the name pool, profiler_namepool, for
      // both description and filename.
      const char* profiler_str( int index ) const;

      // Getting the number of strings in the profiler_namepool.
      int number_strings( void ) const;
    
      // this 2d array stores events for all the streams that have exceeded the limit of a segment size.
      static VInt2dArray VMEventArrays;
      
      int NumVMEventArrays();
      void ProcessVMStreamErrors();
      void ResetVMEventArrays();

      void SetDigCtrl(ev_dig_controller_t dctrl);
      ev_dig_controller_t GetDigCtrl();
      bool CompareStreams (EVW_WFStreamHdl expectedStream, EVW_WFStreamHdl actualStream, double calibration, double accuracy);
      
//______________________________________________________________________________
};


#endif
