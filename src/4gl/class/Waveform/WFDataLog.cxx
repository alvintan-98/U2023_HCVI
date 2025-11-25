//******************************************************************************
// History:     Date        Comments
//              --------    ----------------------------------------------------
//  Shirley T.  12/10/96    Add the class EVW_WFDataLog's member function
//                          PostEvent for dealing with the autopofiler.
//
//  Shirley T.  03/--/97    Modify "save" and "load" to incorporate the
//                          AutoProfiler.  And change save version from 1 to 2.
//
//  Shirley T.  04/25/97    Increase resolution by changing from "float" to
//                          "double".  Also, change save version from 2 to 3.
//
//  Shirley T   02/10/98    LTXtr15172 -- Adding member function ProcessStream
//                          so that it can presize the array in the stream.
//
//******************************************************************************

#include <sys/types.h>
#include <sys/unistd.h>
#include <unistd.h>

#ifndef WFDATA_LOG_UTIL_HXX
#endif
#ifndef WFDATA_LOG_HXX
#endif
#ifndef WFDATALOG_FILE_HXX
#endif
#ifndef EV_BUFF_HXX
#endif
#ifndef TESTPROG_HXX
#endif
#ifndef SIGNAL_HEADER_HXX
#endif
#ifndef PWT_BASE_HXX
#endif
#ifndef PATTERNLV_HXX
#endif
#ifndef TIPATTERN_HXX
#endif
#ifndef WFDATALOGLEGACY_HXX
#include <WFDatalogLegacy.hxx> // 75723
#endif
#include "PatSetup.hxx"

/* *****************************************************************************
 
        Copyright:      (C) Trillium a division of LTX 1992. All rights reserved
 
        Filename:       WFDataLog.cxx
        Purpose:
   ***************************************************************************** */

// initialize static variables of class WFDataLog
VInt2dArray  EVW_WFDataLog::VMEventArrays(BASE_SHMINFO, 0,  (EVENT_ARRAY_INIT_STEP_SIZE * sizeof(EVW_WFCEventData))/sizeof(int), 0, 1, 5);

const char* EVw_StreamTypeStr(int type) 
{
	switch(type) {
	case EVW_WFCDrive:
		return "Drive";
	case EVW_WFCCompare:
		return "Compare";
	case EVW_WFCResponse:
		return "Response";
	case EVW_WFCExpect:
		return "Expect";
	case EVW_WFCAnalogWaveform:
		return "AnalogWaveform";
	case EVW_WFCNullType:	
	default:
		return "None";
	}
}


/* ***************************************************************************** */
/* EVW_WFDataLog class */
/* ***************************************************************************** */

/* ***************************************************************************** */

EVW_WFDataLog::EVW_WFDataLog()
  : EV_PWTBase(EV_WFC_TABLE),
    stream_tbl(BASE_SYMBOL_SHMINFO, 8, 0),
    start_cycles_tbl(BASE_SYMBOL_SHMINFO, 8, 0),
    row_map(BASE_SYMBOL_SHMINFO, 8, 0),
    num_rows(0),
    cached_stream_hdl(0),
    buffered_streams(BASE_SYMBOL_SHMINFO),
    display_pos(TR_NO_FLOAT),
    display_res(TR_NO_FLOAT),
    dirty((boolean)FALSE),
    DigCtrl(ev_Dig_VLSI)
{
	char f_name[256];
	(void)sprintf(f_name, "wfdatalog.%d", getpid());
	file_name.strcpy(f_name, BASE_SYMBOL_SHMINFO);
	file_path.strcpy(".", BASE_SYMBOL_SHMINFO);
}

/* ***************************************************************************** */

EVW_WFDataLog::EVW_WFDataLog(char *name)
  : EV_PWTBase(name, EV_WFC_TABLE),
    stream_tbl(BASE_SYMBOL_SHMINFO, 8, 0),
    start_cycles_tbl(BASE_SYMBOL_SHMINFO, 8, 0),
    row_map(BASE_SYMBOL_SHMINFO, 8, 0),
    num_rows(0),
    cached_stream_hdl(0),
    buffered_streams(BASE_SYMBOL_SHMINFO),
    display_pos(TR_NO_FLOAT),
    display_res(TR_NO_FLOAT),
    dirty((boolean)FALSE),
    DigCtrl(ev_Dig_VLSI)
{
	char f_name[256];
	(void)sprintf(f_name, "wfdatalog.%d", getpid());
	file_name.strcpy(f_name, BASE_SYMBOL_SHMINFO);
	file_path.strcpy(".", BASE_SYMBOL_SHMINFO);
}

/* ***************************************************************************** */

EVW_WFDataLog::EVW_WFDataLog(char *name, char *f_name, char *f_path, int num_streams,
			     EV_Pgid *pgids, EVW_WFCStreamType *types, char *colors)
  : EV_PWTBase(name, EV_WFC_TABLE),
    stream_tbl(BASE_SYMBOL_SHMINFO, 8, num_streams),
    start_cycles_tbl(BASE_SYMBOL_SHMINFO, 8, num_streams),
    row_map(BASE_SYMBOL_SHMINFO, 8, num_streams),
    num_rows(num_streams),
    cached_stream_hdl(0),
    buffered_streams(BASE_SYMBOL_SHMINFO),
    display_pos(TR_NO_FLOAT),
    display_res(TR_NO_FLOAT),
    dirty((boolean)FALSE),
    DigCtrl(ev_Dig_VLSI)
{
	file_name.strcpy(f_name, BASE_SYMBOL_SHMINFO);
	file_path.strcpy(f_path, BASE_SYMBOL_SHMINFO);
	Init (num_streams, pgids, types, colors);
}

/* ***************************************************************************** */

EVW_WFDataLog::EVW_WFDataLog(char *name, int num_streams, EV_Pgid *pgids,
			     EVW_WFCStreamType *types, char *colors)
  : EV_PWTBase(name, EV_WFC_TABLE),
    stream_tbl(BASE_SYMBOL_SHMINFO, 8, num_streams),
    start_cycles_tbl(BASE_SYMBOL_SHMINFO, 8, num_streams),
    row_map(BASE_SYMBOL_SHMINFO, 8, num_streams),
    num_rows(num_streams),
    cached_stream_hdl(0),
    buffered_streams(BASE_SYMBOL_SHMINFO),
    display_pos(TR_NO_FLOAT),
    display_res(TR_NO_FLOAT),
    dirty((boolean)FALSE),
    DigCtrl(ev_Dig_VLSI)
{
	char f_name[256];
	(void)sprintf(f_name, "wfdatalog.%d", getpid());
	file_name.strcpy(f_name, BASE_SYMBOL_SHMINFO);
	file_path.strcpy(".", BASE_SYMBOL_SHMINFO);
	Init (num_streams, pgids, types, colors);
}

/* ***************************************************************************** */

EVW_WFDataLog::EVW_WFDataLog(char *name, char *f_name, char *f_path)
  : EV_PWTBase(name, EV_WFC_TABLE),
    stream_tbl(BASE_SYMBOL_SHMINFO, 8, 0),
    start_cycles_tbl(BASE_SYMBOL_SHMINFO, 8, 0),
    row_map(BASE_SYMBOL_SHMINFO, 8, 0),
    num_rows(0),
    cached_stream_hdl(0),
    buffered_streams(BASE_SYMBOL_SHMINFO),
    display_pos(TR_NO_FLOAT),
    display_res(TR_NO_FLOAT),
    dirty((boolean)FALSE),
    DigCtrl(ev_Dig_VLSI)
{
	file_name.strcpy(f_name, BASE_SYMBOL_SHMINFO);
	file_path.strcpy(f_path, BASE_SYMBOL_SHMINFO);
	if (!LoadFromCache()) {
		EV_WARNING2(0, "Cannot open cache file %s/%s.", f_path, f_name);
	}
}

/* ***************************************************************************** */

void
EVW_WFDataLog::Init(int num_streams, EV_Pgid *pgids, EVW_WFCStreamType *types, char *colors)
{
	if (num_streams > 0) {
		EVW_WFStreamHdl stream_hdl;
		EVW_WFCStreamPtr *stream_tbl_vptr = stream_tbl.GetArray();
		for (stream_hdl = 0; stream_hdl < num_streams; stream_hdl++) {
                    EVW_WFCStreamHdlArray *temp = new EVW_WFCStreamHdlArray(BASE_SYMBOL_SHMINFO);
			row_map[stream_hdl] = *temp;
                        delete (shmptr*)temp;
			row_map[stream_hdl][0] = stream_hdl;

			EVW_WFCStream *stream = new(BASE_SYMBOL_SHMINFO) EVW_WFCStream();
			if (colors != NULL)
				stream->SetColor(colors[stream_hdl]);
			stream->SetType((char)types[stream_hdl]);
			stream->SetPgid(pgids[stream_hdl]);
			stream->SetHandle(stream_hdl);
			stream_tbl_vptr[stream_hdl] = *stream;
		}
	}
}

/* ***************************************************************************** */

EVW_WFDataLog::~EVW_WFDataLog()
{
}

/* ***************************************************************************** */

void
EVW_WFDataLog::AddStreams(int add_streams, EV_Pgid *pgids, EVW_WFCStreamType *types, char *colors, unsigned32 *row_datas, boolean update_row_map)
{
	tr_assert(add_streams > 0);
	tr_assert(pgids != NULL);

	EVW_WFStreamHdl stream_hdl;
	int num_streams = stream_tbl.LargestDefined() + 1;
	int stream_tbl_size = stream_tbl.GetSize();
	if (num_streams + add_streams >= stream_tbl_size)
		stream_tbl.PreSize(num_streams + add_streams);

	EVW_WFCStreamPtr *stream_tbl_vptr = stream_tbl.GetArray();
	int ii = 0;
	for (ii = 0; ii < add_streams; ii++) {
		if ((stream_hdl = stream_tbl.FindEmpty()) != -1) {
			EVW_WFCStream *stream = new(BASE_SYMBOL_SHMINFO) EVW_WFCStream();
			if (colors != NULL)
				stream->SetColor(colors[ii]);
			if (row_datas != NULL)
				stream->SetRowData(row_datas[ii]);
			stream->SetType((char)types[ii]);
			stream->SetPgid(pgids[ii]);
			stream->SetHandle(stream_hdl);
			stream_tbl_vptr[stream_hdl] = *stream;
			if (update_row_map) {
			    row_map[num_rows + ii] = *(new EVW_WFCStreamHdlArray(BASE_SYMBOL_SHMINFO));
			    row_map[num_rows + ii][0] = stream_hdl;
			}
		} else {
			break;
		}
	}

	stream_hdl = stream_tbl.LargestDefined() + 1;
	if (ii < add_streams) {
		stream_tbl.PreSize(stream_hdl + add_streams - 1);
		start_cycles_tbl.PreSize(stream_hdl + add_streams - 1);

		for ( ; ii < add_streams; ii++, stream_hdl++) {
			EVW_WFCStream *stream = new(BASE_SYMBOL_SHMINFO) EVW_WFCStream();
			if (colors != NULL)
				stream->SetColor(colors[ii]);
			if (row_datas != NULL)
				stream->SetRowData(row_datas[ii]);
			stream->SetType((char)types[ii]);
			stream->SetPgid(pgids[ii]);
			stream->SetHandle(stream_hdl);
			stream_tbl_vptr[stream_hdl] = *stream;
			if (update_row_map) {
			    row_map[num_rows + ii] = *(new EVW_WFCStreamHdlArray(BASE_SYMBOL_SHMINFO));
			    row_map[num_rows + ii][0] = stream_hdl;
			}
		}
	}
	if (update_row_map)
	    num_rows += add_streams;
}

/* ***************************************************************************** */

int 
EVW_WFDataLog::NumRows() const
{
	return num_rows;
}

/* ***************************************************************************** */

int
EVW_WFDataLog::IsRowFail(int row)
{
	tr_assert((row >= 0) && (row < num_rows));
	EVW_WFStreamHdl old_hdl = cached_stream_hdl;
	EVW_WFCStreamHdlArray &strm_hdl_ary = row_map[row];
	EVW_WFStreamHdl *strm_hdls = strm_hdl_ary.GetArray();
	int num_strm_on_row = strm_hdl_ary.LargestDefined() + 1;

	for (int ii = 0; ii < num_strm_on_row; ii++) {
		ProcessStream(strm_hdls[ii]);
		if (cached_stream->IsStreamFail())
			return TRUE;
	}

        if ((old_hdl >= 0) && (old_hdl <= stream_tbl.LargestDefined()))
            ProcessStream(old_hdl);
	return FALSE;
}

/* ***************************************************************************** */

int 
EVW_WFDataLog::NumStreams() const
{
	int strm_tbl_size = stream_tbl.LargestDefined() + 1;
	EVW_WFCStreamPtr *stream_tbl_vptr = stream_tbl.GetArray();
	
	int num_streams = 0;
	for (int ii = 0; ii < strm_tbl_size; ii++) {
		if (!stream_tbl_vptr[ii].IsNull())
			num_streams++;
	}
	return num_streams;
}

/* ***************************************************************************** */

int 
EVW_WFDataLog::NumCycles() const
{
	if (header_cached_stream != NULL)
	    return header_cached_stream->NumEvents();
	return 0;
}

/* ***************************************************************************** */

int 
EVW_WFDataLog::StreamExists(EVW_WFStreamHdl stream_handle)
{
	int max_streams = stream_tbl.LargestDefined() + 1;

	if ((stream_handle == WF_NULL_STREAM_HDL) ||
	    (stream_handle < 0) ||
	    (stream_handle >= max_streams) ||
		(stream_tbl[stream_handle].IsNull()))
		return FALSE;

	return TRUE;
}

/* ***************************************************************************** */

EVW_WFCStreamType
EVW_WFDataLog::GetStreamType(EVW_WFStreamHdl stream_handle)
{
    if (StreamExists (stream_handle)) {
	EVW_WFCStream *stream = (EVW_WFCStream*)stream_tbl[stream_handle].dref();
	if (stream != NULL) {
	    return (EVW_WFCStreamType)stream->GetType ();
	}
    }
    return EVW_WFCNullType;
}

/* ***************************************************************************** */

int 
EVW_WFDataLog::GetPgids(int row_num, EV_PgidArray &pgids)
{
	tr_assert((row_num >= 0) && (row_num < num_rows));
	EVW_WFCStreamHdlArray &row = row_map[row_num];
	int *row_vptr = row.GetArray();
	int num_streams = row.LargestDefined() + 1;
	EVW_WFCStream *stream=NULL;

	int num_pgids = 0;
	for (int ii = 0; ii < num_streams; ii++) {
		stream = (EVW_WFCStream*)stream_tbl[row_vptr[ii]].dref();
		tr_assert(stream != NULL);
		pgids[num_pgids++] = stream->GetPgid();
	}
	return num_pgids;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

EVW_WFStreamHdl
EVW_WFDataLog::GetStream(EV_Pgid pgid, EVW_WFCStreamType type)
{
	int tot_num_streams = stream_tbl.LargestDefined() + 1;

	for (int ii = 0; ii < tot_num_streams; ii++) {
		EVW_WFCStream *stream = (EVW_WFCStream*)stream_tbl[ii].dref();
		if (stream != NULL) {
			if (((int)stream->GetPgid() == (int)pgid) && (stream->GetType() == type))
				return ii;
		}
	}
	return WF_NULL_STREAM_HDL;
}

/* ***************************************************************************** */

int
EVW_WFDataLog::GetStreams(int row_num, IntArray &streams)
{
    int num_streams  = 0;
    if ((row_num >= 0) && (row_num < num_rows))
    {
	EVW_WFCStreamHdlArray &row = row_map[row_num];
	int *row_vptr = row.GetArray();
	num_streams = row.LargestDefined() + 1;

	for (int ii = 0; ii < num_streams; ii++) {
            streams[ii] = row_vptr[ii];
	}
    }
    return num_streams;
}

/* ***************************************************************************** */

void 
EVW_WFDataLog::ProcessStream(EVW_WFStreamHdl stream_hdl)
{
	tr_assert((stream_hdl >= 0) && (stream_hdl <= stream_tbl.LargestDefined()));

	cached_stream_hdl = stream_hdl;
	EVW_WFCStreamPtr *streams = stream_tbl.GetArray();

	cached_stream = streams[cached_stream_hdl].dref();
	tr_assert(cached_stream != NULL);
	cached_start_cycles = &start_cycles_tbl[cached_stream_hdl];
	if (cached_start_cycles->IsNull())
        {
            EVW_WFCStartCycles *a = new EVW_WFCStartCycles(BASE_SYMBOL_SHMINFO);
            *cached_start_cycles = *a;
            delete (shmptr*)a; // delete the shared memory ptr, but don't execute the EVW_WFCStartCycles
                               // destructor.
        }
	cached_num_cycles = cached_start_cycles->LargestDefined() + 1;

	EVW_WFStreamHdl header_handle = cached_stream->GetHeaderHandle ();
	if ((header_handle >= 0) && (header_handle <= stream_tbl.LargestDefined()))
	    ProcessHeaderStream (header_handle);
}

/* ***************************************************************************** */

void 
EVW_WFDataLog::ProcessHeaderStream(EVW_WFStreamHdl stream_hdl)
{
	tr_assert((stream_hdl >= 0) && (stream_hdl <= stream_tbl.LargestDefined()));

	header_cached_stream_hdl = stream_hdl;
	EVW_WFCStreamPtr *streams = stream_tbl.GetArray();

	header_cached_stream = (EVW_WFCStream *)streams[header_cached_stream_hdl].dref();
	tr_assert(header_cached_stream != NULL);
	header_cached_start_cycles = &start_cycles_tbl[header_cached_stream_hdl];
	if ((*header_cached_start_cycles).IsNull())
		*header_cached_start_cycles = *(new EVW_WFCStartCycles(BASE_SYMBOL_SHMINFO));
	header_cached_num_cycles = header_cached_start_cycles->LargestDefined() + 1;
}

/* ***************************************************************************** */

void
EVW_WFDataLog::GetStreamInfo(EV_Pgid &pgid, EVW_WFCStreamType &type)
{
	pgid = cached_stream->GetPgid();
	type = (EVW_WFCStreamType)cached_stream->GetType();
}

/* ***************************************************************************** */
/* ***************************************************************************** */

EVW_WFCStreamType 
EVW_WFDataLog::GetType() const
{
	return (EVW_WFCStreamType)cached_stream->GetType();
}

/* ***************************************************************************** */
/* ***************************************************************************** */

void
EVW_WFDataLog::SetResolution(float resolution)
{
	cached_stream->SetResolution(resolution);
}

/* ***************************************************************************** */

int 
EVW_WFDataLog::PostEvent(double time, short state_type, boolean pass, boolean start_of_event)
{
	EVW_WFEventHdl evt_hdl;
	boolean start_events_shuffled = FALSE;

	evt_hdl = cached_stream->PostEvent(time, state_type, pass, start_of_event, start_events_shuffled);

	if (evt_hdl == -1)
		return -1;

	if (start_events_shuffled) {
		SyncStartCycleIndex();
	}

	if (start_of_event) {
		EVW_WFCStartCycleData &start_evt = (*cached_start_cycles)[cached_num_cycles++];
		start_evt.SetHandle(evt_hdl);
		start_evt.SetTime(time);
		cached_start_cycles->Sort();
	}
		
	dirty = (boolean)TRUE;
	return evt_hdl;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int 
EVW_WFDataLog::PostEvent(EVW_WFCEventData *new_events, int num, boolean start_of_event)
{
	EVW_WFEventHdl evt_hdl;
	boolean start_events_shuffled = FALSE;

	evt_hdl = cached_stream->PostEvent(new_events, num, start_of_event, start_events_shuffled);

	if (evt_hdl == -1)
		return -1;

	if (start_events_shuffled) {
		SyncStartCycleIndex();
	}

	if (start_of_event) {
		EVW_WFCStartCycleData &start_event = (*cached_start_cycles)[cached_num_cycles++];
		start_event.SetHandle(evt_hdl);
		start_event.SetTime(new_events[0].GetTime());
		cached_start_cycles->Sort();
	}
		
	dirty = (boolean)TRUE;
	return evt_hdl;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int 
EVW_WFDataLog::PostEvent(double time, float per, unsigned count, boolean pass, boolean start_of_event)
{
	EVW_WFEventHdl evt_hdl;
	boolean start_events_shuffled = FALSE;

	evt_hdl = header_cached_stream->PostEvent(time, per, count, pass, start_of_event, start_events_shuffled);

	if (evt_hdl == -1)
		return -1;

	if (start_events_shuffled) {
		SyncStartCycleIndex();
	}

	if (start_of_event) {
		EVW_WFCStartCycleData &start_evt = (*header_cached_start_cycles)[header_cached_num_cycles++];
		start_evt.SetHandle(evt_hdl);
		start_evt.SetTime(time);
		header_cached_start_cycles->Sort();
	}
		
	dirty = (boolean)TRUE;
	return evt_hdl;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

const EVW_WFCEventData& 
EVW_WFDataLog::GetEvent(EVW_WFEventHdl evt_hdl)
{
	tr_assert(cached_stream->Sorted());
	return cached_stream->GetEvent(evt_hdl);
}

/* ***************************************************************************** */

EVW_WFCEventData *
EVW_WFDataLog::GetEvents(int &size)
{
	SortEvents();
	size = cached_stream->NumEvents();
	return cached_stream->GetEvents();
}

/* ***************************************************************************** */
/* ***************************************************************************** */

EVW_WFEventHdl
EVW_WFDataLog::FindEvent(double time, EVW_WFSearchDir dir)
{
	boolean start_events_shuffled = FALSE;

	EVW_WFEventHdl evt_hdl = cached_stream->FindEvent(time, dir, start_events_shuffled);

	if (start_events_shuffled) {
		SyncStartCycleIndex();
	}

	return evt_hdl;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

void
EVW_WFDataLog::SortEvents()
{
	boolean start_events_shuffled = FALSE;

	/*
	 * if events are not sorted, force sorting of events, and 
	 * possibily updating of starte events array
	 */
	if (!cached_stream->Sorted()) {
		cached_stream->SortEvents(start_events_shuffled);
	}

	if (start_events_shuffled) {
		SyncStartCycleIndex();
	}
}

/* ***************************************************************************** */

void 
EVW_WFDataLog::PreSetNumOfEvents(int num_events)
{
	cached_stream->PreSetNumOfEvents(num_events);
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int
EVW_WFDataLog::NumEvents() const
{
	return cached_stream->NumEvents();
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int 
EVW_WFDataLog::IsEventFail(EVW_WFEventHdl evt_hdl) const
{
	return cached_stream->IsEventFail(evt_hdl);
}

/* ***************************************************************************** */
/* ***************************************************************************** */

void
EVW_WFDataLog::SetCycleFail(int cycle_idx)
{
        if (cycle_idx < 0)
            return;

        cached_stream->SetStreamFail();

        if (cycle_idx <= cached_start_cycles->LargestDefined()) {
            (*cached_start_cycles)[cycle_idx].SetFail();
        }

        if (cycle_idx <= header_cached_start_cycles->LargestDefined()) {
            (*header_cached_start_cycles)[cycle_idx].SetFail();
        }
	SetHeaderCycleFail (cycle_idx);
}

/* ***************************************************************************** */

void
EVW_WFDataLog::SetCyclePass(int cycle_idx)
{
	if ((cycle_idx < 0) || (cycle_idx > cached_start_cycles->LargestDefined())) {
		return;
	}
	(*cached_start_cycles)[cycle_idx].SetPass();

	int ii = 0;
	for (ii = 0; ii < cached_num_cycles; ii++) {
		if ((*cached_start_cycles)[ii].IsFail())
			break;
	}
	if (ii == cached_num_cycles)
		cached_stream->SetStreamPass();

	EVW_WFCStartCycles *cycle_tbl = start_cycles_tbl.GetArray();
	int num_streams = start_cycles_tbl.LargestDefined() + 1;
	for (ii = 0; ii < num_streams; ii++) {
		if (cycle_idx > cycle_tbl[ii].LargestDefined())
			continue;
		if (cycle_tbl[ii][cycle_idx].IsFail())
			break;
	}

	if (ii == num_streams) {
		SetHeaderCyclePass (cycle_idx);
		if (cycle_idx > header_cached_start_cycles->LargestDefined()) {
			EV_WARNING1(0, "Cannot set global cycle %d to pass.", cycle_idx);
			return;
		}
		(*header_cached_start_cycles)[cycle_idx].SetPass();
	}
}

/* ***************************************************************************** */

void 
EVW_WFDataLog::PreSetNumOfCycles(int num_cycle)
{
	tr_assert(num_cycle > 0);

	EVW_WFCStartCycles *start_tbl = start_cycles_tbl.GetArray();
	int num_streams = start_cycles_tbl.LargestDefined() + 1;
	for (int ii = 0; ii < num_streams; ii++) {
		start_tbl[ii].PreSize(num_cycle - 1);
	}
}

/* ***************************************************************************** */
/* ***************************************************************************** */

void
EVW_WFDataLog::SetHeaderHandle (EVW_WFStreamHdl handle, EVW_WFStreamHdl header_handle)
{
	tr_assert((handle >= 0) && (handle <= stream_tbl.LargestDefined()));
	tr_assert((header_handle >= 0) && (header_handle <= stream_tbl.LargestDefined()));

	EVW_WFCStreamPtr *streams = stream_tbl.GetArray();
	EVW_WFCStream *tmp_stream = (EVW_WFCStream *)streams[handle].dref();
	tr_assert(tmp_stream != NULL);
	tmp_stream->SetHeaderHandle (header_handle);
}

/* ***************************************************************************** */

EVW_WFStreamHdl
EVW_WFDataLog::GetHeaderHandle (EVW_WFStreamHdl handle)
{
	tr_assert((handle >= 0) && (handle <= stream_tbl.LargestDefined()));

	EVW_WFCStreamPtr *streams = stream_tbl.GetArray();
	EVW_WFCStream *tmp_stream = (EVW_WFCStream *)streams[handle].dref();
	tr_assert(tmp_stream != NULL);
	return tmp_stream->GetHeaderHandle ();
}

/* ***************************************************************************** */

int
EVW_WFDataLog::GetVSegID (EVW_WFStreamHdl handle)
{
    return GetSliceIndex (handle);
}

int EVW_WFDataLog::
GetSliceIndex (EVW_WFStreamHdl handle)
{
    if ((handle >= 0) && (handle <= stream_tbl.LargestDefined())) {
        EVW_WFCStreamPtr *streams = stream_tbl.GetArray();
        EVW_WFCStream *tmp_stream = (EVW_WFCStream *)streams[handle].dref();
        if (tmp_stream != NULL) {
            EVW_WFStreamHdl hhandle = tmp_stream->GetHeaderHandle ();
            if ((hhandle >= 0) && (hhandle <= stream_tbl.LargestDefined())) {
                tmp_stream = (EVW_WFCStream *)streams[hhandle].dref();
                if (tmp_stream != NULL) {
                    return (int)tmp_stream->GetPgid ();
                }
            }
        }
    }
    return ev_NoVSegment;
}

int EVW_WFDataLog::
GetSliceDataRatio (EVW_WFStreamHdl handle)
{
    int rval = 1;
    int sliceIndex = GetSliceIndex(handle);
    EVO_PatSetup *patsetup = ActivePatSetup();
    if (patsetup && sliceIndex >= 0)
        rval = patsetup->GetClockingControl()->GetDataRatio(sliceIndex);
    return rval;
}

const char* EVW_WFDataLog::
GetDomainName (EVW_WFStreamHdl handle)
{
    const char *rval = NULL;
    int sliceIndex = GetSliceIndex(handle);
    EVO_PatSetup *patsetup = ActivePatSetup();
    if (patsetup && sliceIndex >= 0) {
        EVP_DomainId domainId(patsetup->GetClockingControl()->GetDomainId(sliceIndex));
        rval = domainId.GetDomainName();
    }
    return rval;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int
EVW_WFDataLog::GetVSegID ()
{
    return GetSliceIndex();
}

int
EVW_WFDataLog::
GetSliceIndex ()
{
    if (header_cached_stream != NULL)
	return (int)header_cached_stream->GetPgid ();
    return 0;
}

/* ***************************************************************************** */

void
EVW_WFDataLog::SetHeaderCycle(int cycle_idx, unsigned actual_cycle)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	cycle_data.SetCycleCount(actual_cycle);
    }
}

/* ***************************************************************************** */

void
EVW_WFDataLog::SetHeaderCyclePeriod(int cycle_idx, float period)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	cycle_data.SetPeriod(period);
    }
}

/* ***************************************************************************** */
/* ***************************************************************************** */


void
EVW_WFDataLog::SetHeaderCycleFail(int cycle_idx)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	cycle_data.SetHeaderFail();
    }
}

/* ***************************************************************************** */

void
EVW_WFDataLog::SetHeaderCyclePass(int cycle_idx)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	cycle_data.SetHeaderPass();
    }
}

/* ***************************************************************************** */
/* ***************************************************************************** */

void
EVW_WFDataLog::SetHeaderCycleActivePattern(int cycle_idx, EVW_WFPatternType type)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	cycle_data.SetActivePattern(type);
    }
}

/* ***************************************************************************** */

void
EVW_WFDataLog::SetHeaderCyclePatternLV(int cycle_idx, const char *lv_name, EVW_WFPatternType type)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	int lv_nameid = AddPatternLVName(lv_name);
	cycle_data.SetLVId(lv_nameid, type);
    }
}

/* ***************************************************************************** */
/* ***************************************************************************** */

void
EVW_WFDataLog::SetHeaderCycleOffset(int cycle_idx, int offset, EVW_WFPatternType type)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	cycle_data.SetOffset(offset, type);
    }
}

/* ***************************************************************************** */

void
EVW_WFDataLog::SetHeaderCycleScanBit(int cycle_idx, int bit)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	cycle_data.SetScanBit(bit);
    }
}

/* ***************************************************************************** */

unsigned
EVW_WFDataLog::GetHeaderCycle(int cycle_idx)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	return cycle_data.GetCycleCount();
    }
    return 0;
}

/* ***************************************************************************** */

float
EVW_WFDataLog::GetHeaderCyclePeriod(int cycle_idx)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	return cycle_data.GetPeriod();
    }
    return 0.0;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int
EVW_WFDataLog::IsHeaderCycleFail(int cycle_idx)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	return cycle_data.IsHeaderFail();
    }
    return 0;
}

/* ***************************************************************************** */

int
EVW_WFDataLog::IsHeaderCycleTrigger(int cycle_idx)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	return cycle_data.IsTrigger();
    }
    return 0;
}

/* ***************************************************************************** */

EVW_WFPatternType
EVW_WFDataLog::GetHeaderCycleActivePattern(int cycle_idx)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	return cycle_data.GetActivePattern();
    }
    return ((EVW_WFPatternType) 0);
}

/* ***************************************************************************** */
/* ***************************************************************************** */

const char *
EVW_WFDataLog::GetHeaderCyclePatternByName(int cycle_idx, EVW_WFPatternType type)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	int lv_nameid =  cycle_data.GetLVId(type);
	return patternlv_names.GetName(lv_nameid);
    }
    return NULL;
}

/* ***************************************************************************** */

EVO_TIPattern *
EVW_WFDataLog::GetHeaderCyclePattern(int cycle_idx, EVW_WFPatternType type)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	int lv_nameid =  cycle_data.GetLVId(type);
	const char *lv_name = patternlv_names.GetName(lv_nameid);

	return (EVO_TIPattern*) TR_FindSymbol(lv_name, EV_TI_PATTERN);
    }
    return NULL;
}

/* ***************************************************************************** */

EV_PWTBase *
EVW_WFDataLog::GetHeaderCyclePWTBase(int cycle_idx, EVW_WFPatternType type)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	int lv_nameid =  cycle_data.GetLVId(type);
	const char *lv_name = patternlv_names.GetName(lv_nameid);

	EV_PWTBase *base = (EV_PWTBase*)TR_FindSymbol(lv_name, EV_TI_PATTERN);
	if (base == NULL)
		base = (EV_PWTBase*)TR_FindSymbol(lv_name, EV_THREAD);

	return base;
    }
    return NULL;
}

/* ***************************************************************************** */

int
EVW_WFDataLog::GetHeaderCycleOffset(int cycle_idx, EVW_WFPatternType type)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	return cycle_data.GetOffset(type);
    }
    return 0;
}

/* ***************************************************************************** */

int
EVW_WFDataLog::GetHeaderCycleScanBit(int cycle_idx)
{
    if (header_cached_stream != NULL) {
	EVW_WFCEventData &cycle_data = (header_cached_stream->GetEvents())[cycle_idx];
	return cycle_data.GetScanBit();
    }
    return 0;
}

/* ***************************************************************************** */

void
EVW_WFDataLog::Reset()
{
	int num_streams = stream_tbl.LargestDefined() + 1;
	int ii = 0;
	for (ii = 0; ii < num_streams; ii++) {
		EVW_WFCStream *local_stream = (EVW_WFCStream*)stream_tbl[ii].dref();
		if (local_stream != NULL)
			delete local_stream;
		stream_tbl.Zap(ii);
		EVW_WFCStartCycles &local_start_cycle = start_cycles_tbl[ii];
		local_start_cycle.free();
		start_cycles_tbl.Zap(ii);
	}

	for (ii = 0; ii < num_rows; ii++) {
		EVW_WFCStreamHdlArray &local_hdl = row_map[ii];
		local_hdl.free();
		row_map.Zap(ii);
	}
	num_rows = 0;

	int num_names = patternlv_names.NumNames();
	for (ii = num_names - 1; ii >= 0; ii--) {
		patternlv_names.SqueezeName(ii);
	}

/*
 *   I Commented these out, since one of their purposes is to provide display
 *   continuity, resetting these blows that feature to kingdom come. 6-28-94 VG
 *	display_pos = TR_NO_FLOAT;
 *	display_res = TR_NO_FLOAT;
 */

	dirty = FALSE;

	// free the memory 
	VMEventArrays.Zap();

	buffered_streams.Zap();

	DigCtrl = ev_Dig_VLSI;
}

/* ***************************************************************************** */

void
EVW_WFDataLog::ResetCache()
{
    cached_stream_hdl          = WF_NULL_STREAM_HDL;
    cached_stream              = NULL;
    cached_start_cycles        = NULL;
    cached_num_cycles          = 0;
    header_cached_stream_hdl   = WF_NULL_STREAM_HDL;
    header_cached_stream       = NULL;
    header_cached_start_cycles = NULL;
    header_cached_num_cycles   = 0;
}

/* ***************************************************************************** */
// refresh the pointers in the cache
void
EVW_WFDataLog::ResetPointers()
{
    cached_stream              = NULL;
    cached_start_cycles        = NULL;
    cached_num_cycles          = 0;
    header_cached_stream       = NULL;
    header_cached_start_cycles = NULL;
    header_cached_num_cycles   = 0;
    ProcessStream(cached_stream_hdl);
}
/* ***************************************************************************** */
/* ***************************************************************************** */

void
EVW_WFDataLog::ZapStream()
{
	cached_stream->DecrUsage();
	if (cached_stream->GetUsage() == 0) {
		EVW_WFStreamHdl strm_hdl = cached_stream->GetHandle();
		stream_tbl.Zap(strm_hdl);
		cached_stream->Zap();
		delete cached_stream;
		cached_stream = NULL;
	}
}

/* ***************************************************************************** */
/* ***************************************************************************** */

void
EVW_WFDataLog::ClearBuffer()
{
	int num_buffered_streams = buffered_streams.LargestDefined() + 1;
	EVW_WFStreamHdl *buffered_strm_hdls = buffered_streams.GetArray();
	if (last_action == EVW_WFDataLog::DataLog_Cut) {
		for (int ii = 0; ii < num_buffered_streams; ii++) {
			ProcessStream(buffered_strm_hdls[ii]);
			ZapStream();
		}
	}
	buffered_streams.Zap();
}

/* ***************************************************************************** */

int
EVW_WFDataLog::CutStream(int row, EVW_WFStreamHdl cut_strm_hdl)
{
    if ((row >= 0) && (row < num_rows))
    {
	if (cut_strm_hdl == WF_NULL_STREAM_HDL)
            return TRUE;
	ClearBuffer();

	EVW_WFCStreamHdlArray &strm_hdl_ary = row_map[row];
	EVW_WFStreamHdl *strm_hdls = strm_hdl_ary.GetArray();
	int num_strm_on_row = strm_hdl_ary.LargestDefined() + 1;
	int ii = 0;

	for (ii = 0; ii < num_strm_on_row; ii++) {
            if (strm_hdls[ii] == cut_strm_hdl) {
                strm_hdl_ary.Squeeze(ii);
                buffered_streams[0] = cut_strm_hdl;
                break;
            }
	}
	
	if (ii == num_strm_on_row)
            return FALSE;

	if (strm_hdl_ary.LargestDefined() < 0) {
            row_map.Squeeze(row);
            num_rows--;
	}

	last_action = EVW_WFDataLog::DataLog_Cut;
    }
    return TRUE;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int
EVW_WFDataLog::CopyStream(EVW_WFStreamHdl cpy_strm_hdl)
{
	if (cpy_strm_hdl == WF_NULL_STREAM_HDL)
		return TRUE;

	ClearBuffer();

	buffered_streams[0] = cpy_strm_hdl;
	last_action = EVW_WFDataLog::DataLog_Copy;

	return TRUE;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int
EVW_WFDataLog::PasteStream(int row, boolean insert_new_row)
{
	int num_buffered_streams = buffered_streams.LargestDefined() + 1;
	EVW_WFStreamHdl *buffered_strm_hdls = buffered_streams.GetArray();

	if (insert_new_row) {
		row_map.Skootch(row);
		row_map[row] = *(new EVW_WFCStreamHdlArray(BASE_SYMBOL_SHMINFO));
		num_rows++;
	} else {
		if (row_map[row].IsNull())
			row_map[row] = *(new EVW_WFCStreamHdlArray(BASE_SYMBOL_SHMINFO));
	}

	EVW_WFCStreamHdlArray &strm_hdl_ary = row_map[row];
	int num_strm_on_row = strm_hdl_ary.LargestDefined() + 1;
	(void)strm_hdl_ary[num_strm_on_row + num_buffered_streams - 1];
	EVW_WFStreamHdl *strm_hdls = strm_hdl_ary.GetArray();
	(void)memcpy(&strm_hdls[num_strm_on_row], buffered_strm_hdls, num_buffered_streams*sizeof(EVW_WFStreamHdl));

	EVW_WFCStreamPtr *stream_tbl_vptr = stream_tbl.GetArray();
	if (last_action != EVW_WFDataLog::DataLog_Cut) {
		for (int ii = 0; ii < num_buffered_streams; ii++) {
			EVW_WFCStream *stream=NULL;
			stream = stream_tbl_vptr[buffered_strm_hdls[ii]].dref();
			stream->IncrUsage();
		}
	}

	last_action = EVW_WFDataLog::DataLog_Pasted;
	return TRUE;
}



/* ***************************************************************************** */

int
EVW_WFDataLog::ShowStream(int row, EVW_WFStreamHdl show_strm_hdl, boolean insert_new_row)
{
        TR_DEBUG3 (WF_CAPTURE, BIT_0, FALSE, "ShowStreams row=%d, num_rows=%d, insert_new_row=%d", row, num_rows, insert_new_row);

	if (insert_new_row == TRUE) {
	    if ((row < 0) || (row > num_rows + 1))
		return 0;
	}
	else {
	    if ((row < 0) || (row >= num_rows))
		return 0;
	}
	

        
	if ((show_strm_hdl == WF_NULL_STREAM_HDL) || insert_new_row) {
            row_map.Skootch(row);
            EVW_WFCStreamHdlArray *temp = new EVW_WFCStreamHdlArray(BASE_SYMBOL_SHMINFO);
            row_map[row] = *temp;
            delete (shmptr*)temp; // delete the shared memory ptr, but don't execute the EVW_WFCStreamHdlArray
                                  // destructor.
            num_rows++;
	} else {
            if (row_map[row].IsNull())
            {
                EVW_WFCStreamHdlArray *temp = new EVW_WFCStreamHdlArray(BASE_SYMBOL_SHMINFO);
                row_map[row] = *temp;
                delete (shmptr*)temp; // delete the shared memory ptr, but don't execute the EVW_WFCStreamHdlArray
                                      // destructor.
            }
	}
	if (show_strm_hdl == WF_NULL_STREAM_HDL)
		return TRUE;

	EVW_WFCStreamHdlArray &strm_hdl_ary = row_map[row];
	int num_strm_on_row = strm_hdl_ary.LargestDefined() + 1;
	strm_hdl_ary[num_strm_on_row] = show_strm_hdl;

	EVW_WFCStreamPtr *stream_tbl_vptr = stream_tbl.GetArray();
	EVW_WFCStream *stream = stream_tbl_vptr[show_strm_hdl].dref();
	stream->IncrUsage();

	return TRUE;
}

/* ***************************************************************************** */

/* ***************************************************************************** */

int
EVW_WFDataLog::Move(int from, int to, boolean insert_before)
{
	tr_assert((from >= 0) && (from < num_rows));
	tr_assert((to >= 0) && (to < num_rows));
	if (from == to)
		return TRUE;

	int data_size = sizeof(shmptr);
 	shmptr *tmp_row_map = new shmptr[num_rows];
        EVW_WFCStreamHdlArray* row_map_vptr = row_map.GetArray();
	(void)memcpy(reinterpret_cast<void*>(tmp_row_map), row_map_vptr, num_rows * data_size);
	
	if (from < to) {
		if (insert_before)
			to--;
		(void)memcpy(reinterpret_cast<void*>(row_map_vptr), tmp_row_map, from * data_size);
		(void)memcpy(reinterpret_cast<void*>(&row_map_vptr[from]), &tmp_row_map[from+1], (to - from) * data_size);
		(void)memcpy(reinterpret_cast<void*>(&row_map_vptr[to]), &tmp_row_map[from], data_size);
		(void)memcpy(reinterpret_cast<void*>(&row_map_vptr[to+1]), &tmp_row_map[to+1], (num_rows - to) * data_size);
	} else {
		if (!insert_before)
			to++;
		(void)memcpy(reinterpret_cast<void*>(row_map_vptr), tmp_row_map, to * data_size);
		(void)memcpy(reinterpret_cast<void*>(&row_map_vptr[to]), &tmp_row_map[from], data_size);
		(void)memcpy(reinterpret_cast<void*>(&row_map_vptr[to+1]), &tmp_row_map[to], (from - to) * data_size);
		(void)memcpy(reinterpret_cast<void*>(&row_map_vptr[from+1]), &tmp_row_map[from+1], (num_rows - from) * data_size);
	}

	delete [] tmp_row_map;
	return TRUE;
}

/* ***************************************************************************** */

/*
enum evW_RowMapMethods {
    evW_RMM_Default = 0,
    evW_RMM_Unmerged,
    evW_RMM_Merged,
    evW_RMM_LastMethod
};

void
EVW_WFDataLog::BuildRowMap (evW_RowMapMethods method)
{
    if ((method < evW_RMM_Default) || (method > (evW_RMM_LastMethod - 1)))
	method = evW_RMM_Default;

    if (method == evW_RMM_Merged) {
	// Per pin drive stream, compare stream, and response or scope stream are in the same row
	ZapRows ();
	int num_streams = NumStreams ();
    }
    else if (method == evW_RMM_Unmerged) {
	// Per pin drive stream and compare stream are in the same row
	ZapRows ();
	int num_streams = NumStreams ();
    }
    else if (method == evW_RMM_Default) {
	// Each stream gets its own row
	ZapRows ();
	int num_streams = NumStreams ();
	for (int ii = 0; ii < num_streams; ii++) {
	    row_map[ii] = *(new EVW_WFCStreamHdlArray(BASE_SYMBOL_SHMINFO));
	    row_map[ii][0] = stream_hdl;
	    num_rows++;
	}
    }
}
*/
unsigned int
EVW_WFDataLog::GetDriveRowSize () const
{
    return cached_stream->GetDriveRowSize ();
}

unsigned int
EVW_WFDataLog::GetResponseRowSize () const
{
    return cached_stream->GetResponseRowSize ();
}

unsigned int
EVW_WFDataLog::GetScopeRowSize () const
{
    return cached_stream->GetScopeRowSize ();
}

/* ***************************************************************************** */
/* ***************************************************************************** */

const int  WFDATALOG_CACHE_ID_MAJOR = 4;
const int  WFDATALOG_CACHE_ID_MINOR = 3;

int
EVW_WFDataLog::SaveToCache(const char *file, const char *path)
{
   ClearBuffer();

   EVf_FlexFile *fileptr = new EVf_FlexFile();	//create the flex file object
   if (fileptr == NULL) return FALSE;

   const char* filepath = NULL;
   const char* filename = NULL;
   if (path == NULL)
      filepath = file_path.dref();	// get the resolved path
   else {
      filepath = path;
      file_path.strcpy(path, BASE_SYMBOL_SHMINFO);
   }
		
   if (file == NULL)
      filename = file_name.dref();
   else {
      filename = file;
      file_name.strcpy(file, BASE_SYMBOL_SHMINFO);
   }

   // get the resolved path, resolved relative paths, environment vars etc.
   const char* resolved_path = ResolveObjectFile("", filepath, FALSE,
					   GetAIODefaultPath());
   fileptr->SetDirName(resolved_path);	//set the path for the file

   // open the file
   EVf_FlexToc *wfdatalog_toc = fileptr->OpenFile(EVf_Create, filename, "");
   if  (wfdatalog_toc == NULL) {
      fileptr->CloseFile();
      delete fileptr;
      return FALSE;
   }

   wfdatalog_toc->SetValue1(WFDATALOG_CACHE_ID_MAJOR);
   wfdatalog_toc->SetValue2(WFDATALOG_CACHE_ID_MINOR);

   EVW_WFStreamFileData *stream_fdata = new EVW_WFStreamFileData(&stream_tbl);
   wfdatalog_toc->SubmitSection(stream_fdata);
   delete stream_fdata;

   EVW_WFStartCycleFileData *start_cycle_fdata
      = new EVW_WFStartCycleFileData(&start_cycles_tbl);
   wfdatalog_toc->SubmitSection(start_cycle_fdata);
   delete start_cycle_fdata;

   EVW_WFDataLogFileData *datalog_fdata
      = new EVW_WFDataLogFileData( &row_map, &num_rows, &patternlv_names,
				   &display_pos, &display_res, &dirty,
				   &profiler_namepool );
   wfdatalog_toc->SubmitSection(datalog_fdata);
   delete datalog_fdata;

   fileptr->CloseFile();
   delete fileptr;
   return TRUE;
}

/* ***************************************************************************** */

int
EVW_WFDataLog::LoadFromCache()
{
   EVf_FlexFile *fileptr = new EVf_FlexFile();
   fileptr->SetDirName(file_path.dref());

   EVf_FlexToc* wfdatalog_toc = fileptr->OpenFile( EVf_ReadOnly,
						   file_name.dref(), "");
   if (wfdatalog_toc == NULL)
     return FALSE;
   
   int major_rev = wfdatalog_toc->GetValue1();
   int minor_rev = wfdatalog_toc->GetValue2();
   
   // do the convert & load val_VX4E2_75723
   if (major_rev != WFDATALOG_CACHE_ID_MAJOR || minor_rev != WFDATALOG_CACHE_ID_MINOR)
     {
     if ( major_rev == 4 && minor_rev == 0 )
       {
	 EVW_v40StreamFileData *stream_fdata40 = new EVW_v40StreamFileData(&stream_tbl);
	 wfdatalog_toc->RetrieveSection(stream_fdata40);
	 delete stream_fdata40;
       }
     else if ( major_rev == 4 && minor_rev == 1 )
       {
	 EVW_v41StreamFileData *stream_fdata41 = new EVW_v41StreamFileData(&stream_tbl);
	 wfdatalog_toc->RetrieveSection(stream_fdata41);
	 delete stream_fdata41;
       }
     else if ( major_rev == 4 && minor_rev == 2 )
        {
          EVW_v42StreamFileData *stream_fdata42 = new EVW_v42StreamFileData(&stream_tbl);
          wfdatalog_toc->RetrieveSection(stream_fdata42);
          delete stream_fdata42;
        }
     else // cant convert this, whatever it is
       {
	 EV_WARNING4( FALSE, "  The current version of Unison supports datalog version v%d.%d\n"
		      "  Can not load a file with datalog version v%d.%d\n\n",
		      WFDATALOG_CACHE_ID_MAJOR, WFDATALOG_CACHE_ID_MINOR, major_rev, minor_rev);
	 return FALSE;
       }
     
     EVW_WFStartCycleFileData *start_cycle_fdata
       = new EVW_WFStartCycleFileData(&start_cycles_tbl);
     wfdatalog_toc->RetrieveSection(start_cycle_fdata);
     delete start_cycle_fdata;
     
     EVW_LGlobalCycleFileData *global_cycle_fdata  // convert globalcycle to header stream
       = new EVW_LGlobalCycleFileData(&stream_tbl );
     wfdatalog_toc->RetrieveSection(global_cycle_fdata);
     delete global_cycle_fdata;
     
     EVW_WFDataLogFileData *datalog_fdata
       = new EVW_WFDataLogFileData( &row_map, &num_rows, &patternlv_names,
				    &display_pos, &display_res, &dirty,
				    &profiler_namepool );
     wfdatalog_toc->RetrieveSection(datalog_fdata);
     delete datalog_fdata;
     
     fileptr->CloseFile();
     return TRUE;
   }

   EVW_WFStreamFileData *stream_fdata = new EVW_WFStreamFileData(&stream_tbl);
   wfdatalog_toc->RetrieveSection(stream_fdata);
   delete stream_fdata;

   EVW_WFStartCycleFileData *start_cycle_fdata
      = new EVW_WFStartCycleFileData(&start_cycles_tbl);
   wfdatalog_toc->RetrieveSection(start_cycle_fdata);
   delete start_cycle_fdata;

   EVW_WFDataLogFileData *datalog_fdata
      = new EVW_WFDataLogFileData( &row_map, &num_rows, &patternlv_names,
				   &display_pos, &display_res, &dirty,
				   &profiler_namepool );
   wfdatalog_toc->RetrieveSection(datalog_fdata);
   delete datalog_fdata;

   fileptr->CloseFile();
   delete fileptr;
   return TRUE;
}

/* ***************************************************************************** */
		
void
EVW_WFDataLog::SyncStartCycleIndex()
{
	EVW_WFCStartCycleData *start_cycles = cached_start_cycles->GetStartCycles();
	if (start_cycles == NULL)
		return;

	EVW_WFCTimeDataArray &unsorted = cached_stream->GetUnsortedEvents();
	double *unsorted_items = unsorted.Sort();
	int num_items = unsorted.LargestDefined() + 1;

	for (int jj = 0; jj < num_items; jj++) {
		for (int ii = cached_num_cycles-1; ii >= 0; ii--) {
			if (unsorted_items[jj] < start_cycles[ii].GetTime()) {
				start_cycles[ii].SetHandle(start_cycles[ii].GetHandle() + 1);
			} else {
				break;
			}
		}
	}
}

/* ***************************************************************************** */

int
EVW_WFDataLog::AddPatternLVName(const char *name)
{
	int id = -1;
	if ((id = patternlv_names.FindName(name)) == -1)
		return patternlv_names.AddName(name, BASE_SYMBOL_SHMINFO);
	
	return id;
}

/* ***************************************************************************** */

void
EVW_WFDataLog::ActivePatSetup(const char *setup_name)
{
	active_patsetup.strcpy(setup_name, BASE_SYMBOL_SHMINFO);
}

/* ***************************************************************************** */

EVO_PatSetup *
EVW_WFDataLog::ActivePatSetup()
{
	return (EVO_PatSetup*)TR_FindSymbol(active_patsetup.dref(), EV_PAT_SETUP);
}

/* ***************************************************************************** */

void
EVW_WFDataLog::DebugDump__vtl(FILE *file, unsigned int indent,
			      const char *) const
{
   (void)fprintf(file, "%sDump of DataLog object %s.\n", 
		 EV_NS(BaseSharedObject::Indent(indent)),
		 EV_NS(GetName() ? GetName() : "Anonymous"));
   (void)fprintf(file, "%sdisplay position = %g, display resolution = %g.\n", 
		 EV_NS(BaseSharedObject::Indent(indent)), display_pos, display_res);
   (void)fprintf(file, "%sobject dirty? = %d.\n", 
		 EV_NS(BaseSharedObject::Indent(indent)), dirty);
   row_map.DebugDump(file, indent+1);
   (void)fprintf(file, "\n");
   stream_tbl.DebugDump(file, indent+1);
   (void)fprintf(file, "\n");
   start_cycles_tbl.DebugDump(file, indent+1);
   (void)fprintf(file, "\n");

   (void)fprintf(file, "%sDump of patternlv names.\n", 
		 EV_NS(BaseSharedObject::Indent(indent)));
   const int *idx_ary = patternlv_names.GetIndexArray();
   const char *name_ary = patternlv_names.GetNameArray();
   int ii = 0;
   for (ii = 0; ii < patternlv_names.NumNames(); ii++) {
      if (idx_ary[ii] >= 0) {
	 (void)fprintf(file, "%spatternlv=%s, lv_nameid=%d.\n", 
		       EV_NS(BaseSharedObject::Indent(indent+1)),
		       EV_NS(&name_ary[idx_ary[ii]]), ii);
      } else {
	 (void)fprintf(file, "%slv_nameid %d not used.\n", 
		       EV_NS(BaseSharedObject::Indent(indent+1)), ii);
      }
   }


   ( void )fprintf( file, "%sDump of profiler name pool.\n", 
		  EV_NS(BaseSharedObject::Indent( indent )));
   const int*  array_index = profiler_namepool.GetIndexArray();
   const char* array_name  = profiler_namepool.GetNameArray();
   for( ii = 0; ii < profiler_namepool.NumNames(); ii++ )
   {
      if( array_index[ii] >= 0 )
	 ( void )fprintf( file, "%sProfiler=%s, profiler_id=%d.\n", 
			  EV_NS(BaseSharedObject::Indent( indent+1 )),
			  EV_NS(&array_name[ array_index[ii] ]), ii );
      else
	 ( void )fprintf( file, "%sprofiler_id %d not used.\n", 
			  EV_NS(BaseSharedObject::Indent( indent+1 )), ii );
   } // for
}

/* ***************************************************************************** */

void
EVW_WFDataLog::DebugDump_dbg () const
{
    DebugDump (stderr, 0, NULL);
}

/* ***************************************************************************** */

const char *
EVW_WFDataLog::Id__vtl () const
{
	char buff[256];
	sprintf (buff, "EVW_WFDataLog - %s @ %s", EV_NS(GetName () ? GetName () : "Anonymous"), EV_NS(EVW_WFDataLogPtr(*this).to_cmd_line ())); 
	return EV_Buffer::Submit (buff);
}

/* ***************************************************************************** */

/* ***************************************************************************** */
// PROFILER --------------------------------------------------------------------

int EVW_WFDataLog::PostEvent( double time,
			      short event_type,
			      const char* dscp,
			      const char* file,
			      int line,
			      boolean start_of_event )
{
   boolean start_events_shuffled = FALSE;

   // Searching both description and filename in the name pool.  If any string
   // is not in the pool, -1 is returned, so add that strings to the pool.
   int dscp_index = profiler_namepool.FindName( dscp );
   int file_index = profiler_namepool.FindName( file );
   if( dscp_index < 0 ) dscp_index = profiler_namepool.AddName( dscp, BASE_SYMBOL_SHMINFO );
   if( file_index < 0 ) file_index = profiler_namepool.AddName( file, BASE_SYMBOL_SHMINFO );

   EVW_WFEventHdl evt_hdl = cached_stream->PostEvent( time, event_type,
						      dscp_index, file_index,
						      line, start_of_event,
						      start_events_shuffled );

   if( evt_hdl == -1 ) return FALSE;

   if( start_events_shuffled ) SyncStartCycleIndex();

//   if( start_of_event )
//   {
//      EVW_WFCStartCycleData & start_evt =
//	 ( *cached_start_cycles )[ cached_num_cycles++ ];
//      start_evt.SetHandle( evt_hdl );
//      start_evt.SetTime( time );
//      cached_start_cycles->Sort();
//   }
		
   dirty = ( boolean )TRUE;
   return TRUE;
} // EVW_WFDataLog::PostEvent */

//------------------------------------------------------------------------------

int EVW_WFDataLog::number_strings( void ) const
{
   return profiler_namepool.NumNames();
} // EVW_WFDataLog::number_strings */

//------------------------------------------------------------------------------

const char* EVW_WFDataLog::profiler_str( int index ) const
{
   return( (( 0 <= index ) && ( index < number_strings() ))
	   ? profiler_namepool.GetName( index )
	   : ""
	 );
} // EVW_WFDataLog::profiler_str */

//------------------------------------------------------------------------------
void EVW_WFDataLog::ProcessStream( EVW_WFStreamHdl the_stream_hdl,
                                   int             the_total_events )
{
   ProcessStream( the_stream_hdl );
   cached_stream->PreSetNumOfEvents( the_total_events );
} // EVW_WFDataLog::ProcessStream */


//------------------------------------------------------------------------------
// Return the no of streams for which events have been moved to Virtual Mmeory

int EVW_WFDataLog::NumVMEventArrays()
{
	return (VMEventArrays.LargestDefined() + 1);
}

//------------------------------------------------------------------------------
// Display errors for all the streams that have event arrays in virtual memory.
// Events array for a stream is moved to virtual memory when the no of events posted to a
// stream exceed the max no events that can fit in a shared memory segment.

void EVW_WFDataLog::ProcessVMStreamErrors() 
{
	TR_DEBUG0(WF_CAPTURE, BIT_0, FALSE, "Entering EVW_WFDataLog::ProcessVMStreamErrors()");
	if (NumVMEventArrays() > 0) {
		char buffer[1024];
		strcpy(buffer, "\nPin        Stream");
		strcat(buffer, "\n---------- ------");
	
		int num_streams = stream_tbl.LargestDefined() + 1;
		for (int ii = 0; ii < num_streams; ii++) {
			EVW_WFCStream *local_stream = (EVW_WFCStream*)stream_tbl[ii].dref();
			if ((local_stream != NULL) && (local_stream->GetEventSlotNumber() >= 0)) {
                int len = strlen(buffer);
				snprintf(&buffer[len], sizeof(buffer) - len, "\n%-10s %s", EV_NS(local_stream->GetPgid().GetName()), EV_NS(EVw_StreamTypeStr(local_stream->GetType())));
			}
		}

		tr_error_handler (ERR_CONTINUE, WF_CAPTURE, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
				  "The number of cycles of captured data has been reduced because of the following pins/streams :",
				   EV_NS(buffer));
	}
	TR_DEBUG0(WF_CAPTURE, BIT_0, FALSE, "Exiting EVW_WFDataLog::ProcessVMStreamErrors()");  
}

//------------------------------------------------------------------------------
// Reset the Virt Memory event arrays.
void EVW_WFDataLog::ResetVMEventArrays()
{
	TR_DEBUG0(WF_CAPTURE, BIT_0, FALSE, "Entering EVW_WFDataLog::ResetVMEventArrays()");
	VMEventArrays.Zap();
	// reset the slot numbers for all the streams 
	int num_streams = stream_tbl.LargestDefined() + 1;
	for (int ii = 0; ii < num_streams; ii++) {
		EVW_WFCStream *local_stream = (EVW_WFCStream*)stream_tbl[ii].dref();
		if (local_stream != NULL)
			local_stream->ResetEventSlotNumber();
	}
	TR_DEBUG0(WF_CAPTURE, BIT_0, FALSE, "Exiting EVW_WFDataLog::ResetVMEventArrays()");
}

//------------------------------------------------------------------------------

void EVW_WFDataLog::SetDigCtrl(ev_dig_controller_t dctrl)
{
	DigCtrl = dctrl;
}

//------------------------------------------------------------------------------

ev_dig_controller_t EVW_WFDataLog::GetDigCtrl()
{
	return DigCtrl;
}

//------------------------------------------------------------------------------
