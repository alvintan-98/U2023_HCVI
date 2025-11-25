//******************************************************************************
// History:     Date        Comments
//              --------    ----------------------------------------------------
//  Shirley T.  12/10/96    Add the class EVW_WFCStream's member function
//                          PostEvent for dealing with the autopofiler.
//
//  Shirley T.  12/10/96    Add three more variables, dscp_index, file_index,
//                          and linenumber to the class EVW_WFCEventData for
//                          the autopofiler.
//                          Modify constructor, member function overload
//                          operator=, and member function DebugDump for the
//                          class EVW_WFCEventData to take care of the three new
//                          variables.
//
//  Shirley T.  04/25/97    Increase resolution by changing from "float" to
//                          "double".  Also, change save version from 2 to 3.
//
//******************************************************************************

/* *****************************************************************************

        Copyright:      (C) Trillium a division of LTX 1992. All rights reserved

        Filename:       WFDataLogUtil.cxx
        Purpose:
   ***************************************************************************** */

#include <WFDataLog.hxx>
#include <string.h>
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"

extern char* EVw_StreamTypeStr(int type);


/****************************************************************************** */
/* EVW_WFCDataStore class */
/* ***************************************************************************** */

/* ***************************************************************************** */

EVW_WFCDataStore::EVW_WFCDataStore(const ev_ShmDebugInfo &debugInfo, int size,
				   char mem_paint, int step, int start, int double_step, int max_step_size)
{
        // store our debug info for retrieval during allocations
	ev_ShmDebugInfo::StoreInfo(*this, debugInfo);

	malloc(sizeof(EVW_WFCDataStoreHdr), GetDebugInfo());
	EVW_WFCDataStoreHdr *acct = (EVW_WFCDataStoreHdr*)dref();

	acct->used_num = 0;
	acct->alloc_num = 0;
	acct->step_size = step;
	acct->data_size = size;
	acct->memory_paint = mem_paint;

	tr_assert(double_step < 16);       //  double_step is only 4 bits
	acct->double_step = double_step;
	tr_assert(max_step_size < 65536);  // max_step_size is only 16 bits
        acct->max_step_size = max_step_size;
	
	acct->realloc_count = 0;
	
	if (start > 0)
		PreSize(start-1);
}

/* ***************************************************************************** */

EVW_WFCDataStore::~EVW_WFCDataStore()
{
        // remove our debug info from the lookup table
	ev_ShmDebugInfo::FindInfo(*this, true);

	if (dref() != NULL)
		free();
}

/* ***************************************************************************** */

char *
EVW_WFCDataStore::AccountingInfo(int alloc_num, int used_num, int old_alloc_num)
{
	char *mem = (char*)dref();
	EVW_WFCDataStoreHdr *acct = (EVW_WFCDataStoreHdr*)mem;
	acct->alloc_num = alloc_num;
	acct->used_num = used_num;

	char *data = (char*)(mem + sizeof(EVW_WFCDataStoreHdr)); 
	(void)memset((char*)&data[old_alloc_num*acct->data_size], (char)acct->memory_paint, (acct->alloc_num - old_alloc_num) * acct->data_size);

	return mem;
}

/* ***************************************************************************** */

char *
EVW_WFCDataStore::operator[](int index)
{
	char 			*mem = NULL;
	EVW_WFCDataStoreHdr 	*acct = NULL;
	int			 malloc_size = 0;

	mem = (char*)dref();
	tr_assert(mem != NULL);

	acct = (EVW_WFCDataStoreHdr*)mem;

	if (index >= acct->alloc_num) {
		int old_alloc_num = acct->alloc_num;
		int new_alloc_num = ((index / acct->step_size) + 1) * acct->step_size;
		malloc_size = sizeof(EVW_WFCDataStoreHdr) + (new_alloc_num * acct->data_size);

                int double_step   = acct->double_step;
                int max_step_size = acct->max_step_size;
                int realloc_count = acct->realloc_count;
                int step_size     = acct->step_size;

		realloc(malloc_size, GetDebugInfo());
		mem = AccountingInfo(new_alloc_num, index + 1, old_alloc_num);
		
		if ((double_step > 0) && (max_step_size > 0)) {
		    realloc_count++;
		    if ((realloc_count % double_step == 0))
		    {
			if ((step_size * 2) <= max_step_size)
			{
			    step_size *= 2;
			    TR_DEBUG4 (WF_CAPTURE, BIT_22, 0, "operator [] realloc_count : %d, double_step : %d,  max_step_size : %d, step_size :%d",
				       realloc_count, double_step, max_step_size, step_size);
			}
			realloc_count = 0;
		    }
		}

                mem = ( char* )dref();
                acct = ( EVW_WFCDataStoreHdr* )mem;
                acct->realloc_count = realloc_count;
                acct->step_size     = step_size;
	} else if (index >= acct->used_num) {
		acct->used_num = index + 1;
	}

	return (char*)(mem + sizeof(EVW_WFCDataStoreHdr) + index * acct->data_size); 
}

/* ***************************************************************************** */

char *
EVW_WFCDataStore::GetArray() const
{
	char 	*mem = NULL;

	if ((mem = (char*)dref()) == NULL)
		return NULL;

	return (char*)(mem + sizeof(EVW_WFCDataStoreHdr)); 
}


/* ***************************************************************************** */
int 
EVW_WFCDataStore::GetSize() const
{
	EVW_WFCDataStoreHdr *acct = NULL;

	if ((acct = (EVW_WFCDataStoreHdr*)dref()) == NULL)
		return 0;

	return acct->alloc_num;
}

/* ***************************************************************************** */
int 
EVW_WFCDataStore::LargestDefined() const
{
	EVW_WFCDataStoreHdr *acct = NULL;

	if ((acct = (EVW_WFCDataStoreHdr*)dref()) == NULL)
		return -1;

	return acct->used_num - 1;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int
EVW_WFCDataStore::GetStepSize() const
{
	EVW_WFCDataStoreHdr *acct=NULL;

	if ((acct = (EVW_WFCDataStoreHdr*)dref()) == NULL)
		return -1;

	return acct->step_size;
}

/* ***************************************************************************** */

void 
EVW_WFCDataStore::Squeeze(int index)
{
	char 			*mem = NULL;
	EVW_WFCDataStoreHdr 	*acct = NULL;
	char 			*data = NULL;

	if ((mem = (char*)dref()) == NULL)
		return;

	acct = (EVW_WFCDataStoreHdr*)mem;
	data = (char*)(mem + sizeof(EVW_WFCDataStoreHdr)); 

	int ii = 0;
	for (ii = index; ii < acct->used_num - 1; ii++)
		(void)memcpy(data + (ii * acct->data_size), data + ((ii+1) * acct->data_size), acct->data_size);
	(void)memset(data + (ii * acct->data_size), (char)acct->memory_paint, acct->data_size);

	if (acct->used_num > 0)
		acct->used_num--;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

void
EVW_WFCDataStore::PreSize(int index) 
{
	char 			*mem = NULL;
	EVW_WFCDataStoreHdr 	*acct = NULL;
	int			 malloc_size = 0;

	mem = (char*)dref();
	tr_assert(mem != NULL);

	acct = (EVW_WFCDataStoreHdr*)mem;

	int old_used_num = acct->used_num;
	if (index >= acct->alloc_num) {
		int old_alloc_num = acct->alloc_num;
		int new_alloc_num = ((index / acct->step_size) + 1) * acct->step_size;
		malloc_size = sizeof(EVW_WFCDataStoreHdr) + (new_alloc_num * acct->data_size);
		realloc(malloc_size, GetDebugInfo());
		mem = AccountingInfo(new_alloc_num, old_used_num, old_alloc_num);

		if ((acct->double_step > 0) && (acct->max_step_size > 0)) {
			acct->realloc_count++;
			if ((acct->realloc_count % acct->double_step == 0))
			{
				if ((acct->step_size * 2) <= acct->max_step_size)
				{
					acct->step_size *= 2;
					TR_DEBUG4 (WF_CAPTURE, BIT_22, 0, "operator [] realloc_count : %d, double_step : %d,  max_step_size : %d, step_size :%d",
						   acct->realloc_count, acct->double_step, acct->max_step_size, acct->step_size);
				}
				acct->realloc_count = 0;
			}
		}
	} 
}

/* ***************************************************************************** */

void
EVW_WFCDataStore::Zap() 
{
	char *mem = NULL;
	if ((mem = (char*)dref()) == NULL)
		return;

	EVW_WFCDataStoreHdr *acct = (EVW_WFCDataStoreHdr*)mem;
	char *data = (char*)(mem + sizeof(EVW_WFCDataStoreHdr)); 
	(void)memset(data, (char)acct->memory_paint, acct->data_size * acct->alloc_num);

	acct->used_num = 0;
}

/* ***************************************************************************** */
/* EVW_WFCRowMap class */
/* ***************************************************************************** */

/* ***************************************************************************** */

EVW_WFCStreamHdlArray &EVW_WFCRowMap::
operator[](int index) 
{ 
  return *(EVW_WFCStreamHdlArray*)&ShmptrArray::operator[](index); 
}

const EVW_WFCStreamHdlArray &EVW_WFCRowMap::
operator[](int index) const 
{ 
  return *(const EVW_WFCStreamHdlArray*)&ShmptrArray::operator[](index); 
}

EVW_WFCStreamHdlArray *EVW_WFCRowMap::
GetArray() const 
{ 
  return (EVW_WFCStreamHdlArray*)ShmptrArray::GetArray(); 
}

void
EVW_WFCRowMap::DebugDump(FILE *file, int indent) const
{
	int num_rows = LargestDefined() + 1;

	(void)fprintf(file, "%sDump of stream handles on each row.\n", EV_NS(BaseSharedObject::Indent(indent+1)));
	(void)fprintf(file, "%snum of rows = %d.\n", EV_NS(BaseSharedObject::Indent(indent+1)), num_rows);
	for (int ii = 0; ii < num_rows; ii++) {
		(void)fprintf(file, "%srow:%d, handles:", EV_NS(BaseSharedObject::Indent(indent+2)), ii);
		EVW_WFCRowMap *Ptr = (EVW_WFCRowMap*)this;
		EVW_WFCStreamHdlArray &strm_hdl_ary = (*Ptr)[ii];
		EVW_WFStreamHdl *strm_hdls = strm_hdl_ary.GetArray();
		int num_strm_on_row = strm_hdl_ary.LargestDefined() + 1;
 
		for (int jj = 0; jj < num_strm_on_row; jj++) {
			(void)fprintf(file, "  %d", strm_hdls[jj]);
		}
		(void)fprintf(file, "\n");
	}
}

/* ***************************************************************************** */
/* EVW_WFCTimeDataArray class */
/* ***************************************************************************** */

/* ***************************************************************************** */

double *
EVW_WFCTimeDataArray::Sort()
{
	int num_double = LargestDefined() + 1;
	double *double_ary = GetTimeData();
#if 0
	qsort((char*)double_ary, num_double, sizeof(double), EVW_ReverseDoubleCompare);
#endif
	return double_ary;
}

/* ***************************************************************************** */

void
EVW_WFCTimeDataArray::DebugDump(FILE *file, int indent) const
{
	int num_double = LargestDefined() + 1;
	double *double_ary = GetTimeData();

	(void)fprintf(file, "%ssize of array = %d.\n", EV_NS(BaseSharedObject::Indent(indent+1)), num_double);
	(void)fprintf(file, "%s", EV_NS(BaseSharedObject::Indent(indent+2)));
	for (int ii = 0; ii < num_double; ii++) {
		(void)fprintf(file, "  %g", double_ary[ii]);
	}
	(void)fprintf(file, "\n");
}

/* ***************************************************************************** */
/* EVW_WFCEventData class */
/* ***************************************************************************** */

/* ***************************************************************************** */
EVW_WFCEventData::EVW_WFCEventData( void )
   : time( 0 )
{
   memset( &data.word, 0, sizeof(data.word));
   data.my_state_pass.event_data.parts.state_type = 0x7FFFFFFF;
   data.my_state_pass.event_data.parts.pass       = 0;
}

EVW_WFCEventData::EVW_WFCEventData(short state, double t)
   : time( t )
{
   memset( &data.word, 0, sizeof(data.word));
   data.my_state_pass.event_data.parts.state_type = state;
   data.my_state_pass.event_data.parts.pass       = 1;
}

EVW_WFCEventData::EVW_WFCEventData(const EVW_WFCEventData &other)
   : time( other.time )
{
    memcpy( data.word, other.data.word, sizeof(data.word));
}

/* ***************************************************************************** */

EVW_WFCEventData::EVW_WFCEventData(double per, boolean pass_mode, boolean start_trigger,
	EVW_WFPatternType active, int cpm_lvid, int cpm_offset, int dpm_lvid, int dpm_offset)
   : time(per)
{ 
    memset (&data.word, 0, sizeof(data.word));

    if (start_trigger) data.head.hdr_data.parts.not_a_trigger = 0;
    else data.head.hdr_data.parts.not_a_trigger = 1;

    data.head.hdr_data.parts.pass = pass_mode;
    data.head.hdr_data.parts.active_pattern = active;
    data.head.lv_nameid[EVW_WF_CPM] = cpm_lvid;
    data.head.lv_nameid[EVW_WF_DPM] = dpm_lvid;
    data.head.offset[EVW_WF_CPM] = cpm_offset;
    data.head.offset[EVW_WF_DPM] = dpm_offset;
    data.head.hdr_data.parts.scan_bit = 0x7FFFF;
}

EVW_WFCEventData &
EVW_WFCEventData::operator=(const EVW_WFCEventData &other)
{
    time = other.time;
    memcpy(data.word, other.data.word, sizeof(data.word));
    return *this;
}

/* ***************************************************************************** */

void
EVW_WFCEventData::DebugDump(FILE *file, int) const
{
    FILE *dummy = file;
// las - help   ( void )fprintf( file, "  <%g, %d:%s, %d, %d, %d, %d>",  time, GetStateType(),
// las - help		    EV_NS(UTL_StateName(( UTL_StateType )GetStateType() )), data.my_state_pass.pass,
// las - help		    data.my_state_pass.dscp_index, data.my_state_pass.file_index, data.my_state_pass.linenumber );

    // figure out which part of the union contains MORE valid data, dont know what to do about "level"...
    if ( data.my_state_pass.event_data.parts.state_type > UTL_FIRST_STATE && data.my_state_pass.event_data.parts.state_type <= 0xff )
      {  // its a profiler, or capture stream 
	UTL_StateType wftstate = (UTL_StateType) data.my_state_pass.event_data.parts.state_type;
	if ( wftstate & UTL_PERIOD_MARK ) wftstate = UTL_PERIOD_MARK; // chop period carry states
	( void )fprintf( file, " <%ss, %s, %c>", feng(time,3), 
			 UTL_StateName(wftstate),
			 data.my_state_pass.event_data.parts.pass == 0 ? 'F' : 'P' );  
      }
    else // its a header event, do the other part of the union
      {
	( void )fprintf( file, " <%ss, Cycle %u, Period %ss, %c>", feng(time,3),
			 data.head.cycle_count, feng(data.head.period,3),
			 data.head.hdr_data.parts.pass == 0 ? 'F' : 'P' );  
      }
   /// what about scope events... theyre differnt still


}

/* ***************************************************************************** */
/* EVW_WFCEventDataArray class */
/* ***************************************************************************** */

EVW_WFCEventData *EVW_WFCEventDataArray::GetArray() const {
   
    if (slot_number < 0) {
	return (EVW_WFCEventData*)EVW_WFCDataStore::GetArray();
    }
    else {
	// return the array from the VMEventArrays table
	if (EVW_WFDataLog::VMEventArrays[slot_number].GetArray() != NULL)
	    return (EVW_WFCEventData*) (EVW_WFDataLog::VMEventArrays[slot_number].GetArray() + sizeof(EVW_WFCDataStoreHdr));
    }
    return NULL;
}

/* ***************************************************************************** */

EVW_WFCEventData &
EVW_WFCEventDataArray::operator[](int index)
{
    char 			*mem = NULL;
    EVW_WFCDataStoreHdr 	*acct = NULL;
    int			 malloc_size = 0;

    mem = (char*)dref();
    tr_assert(mem != NULL);

    acct = (EVW_WFCDataStoreHdr*)mem;

    if (index >= acct->alloc_num) {
	int old_alloc_num = acct->alloc_num;
	int new_alloc_num = ((index / acct->step_size) + 1) * acct->step_size;
	malloc_size = sizeof(EVW_WFCDataStoreHdr) + (new_alloc_num * acct->data_size);
	if (malloc_size < shmptr::largest_size()) {
	    realloc(malloc_size, GetDebugInfo());
	    mem = AccountingInfo(new_alloc_num, index + 1, old_alloc_num);

	    if ((acct->double_step > 0) && (acct->max_step_size > 0)) {
		acct->realloc_count++;
		if ((acct->realloc_count % acct->double_step == 0))
		{
		    if ((acct->step_size * 2) <= acct->max_step_size)
		    {
			acct->step_size *= 2;
			TR_DEBUG4 (WF_CAPTURE, BIT_22, 0, "operator [] realloc_count : %d, double_step : %d,  max_step_size : %d, step_size :%d",
				   acct->realloc_count, acct->double_step, acct->max_step_size, acct->step_size);
		    }
		    acct->realloc_count = 0;
		}
	    }
	}
	else {
	    // exceeding the limit of 1 shared memory segment. Move to virtual memory.
	    if (slot_number == -1) {     // Check if this was done earlier.
		TR_DEBUG1 (WF_CAPTURE, BIT_22, 0, "Moving to Virtual memory... (%d bytes) ",malloc_size);
		void *old_ptr = dref();
		int old_size = get_size();

		slot_number = EVW_WFDataLog::VMEventArrays.LargestDefined() + 1;
		EVW_WFDataLog::VMEventArrays[slot_number].PreSize(malloc_size/sizeof(int) + 1);
		EVW_WFDataLog::VMEventArrays[slot_number].SetStepSize(acct->step_size * (sizeof(EVW_WFCEventData)/sizeof(int) + 1));
		void* new_ptr = EVW_WFDataLog::VMEventArrays[slot_number].GetArray();
		if (old_ptr && new_ptr) {   
		    // copy from the old memory to the new memory.
		    memcpy((char *)new_ptr, (char *)old_ptr, old_size);
		    TR_DEBUG5 (WF_CAPTURE, BIT_22, 0, "slot_number : %d, old_ptr : 0x%x, new_ptr : 0x%x, old_size : %d, step_size : %d",slot_number, old_ptr, new_ptr, old_size, (acct->step_size * (sizeof(EVW_WFCEventData)/sizeof(int) + 1)) );
		}
	    }
	    else if (malloc_size > ( EVW_WFDataLog::VMEventArrays[slot_number].GetSize() * sizeof(int))) {
		// reallocate the virtual memory
		TR_DEBUG1 (WF_CAPTURE, BIT_22, 0, "Resizing the Virtual memory from ... (%d bytes) ", EVW_WFDataLog::VMEventArrays[slot_number].GetSize() * sizeof(int));
		EVW_WFDataLog::VMEventArrays[slot_number][(malloc_size/sizeof(int) + 1)];
		TR_DEBUG1 (WF_CAPTURE, BIT_22, 0, "                            to ... (%d bytes) ", EVW_WFDataLog::VMEventArrays[slot_number].GetSize() * sizeof(int));
	    }
	    //TR_DEBUG1 (WF_CAPTURE, BIT_22, 0, "Return1 : 0x%x", (EVW_WFDataLog::VMEventArrays[slot_number].GetArray() + sizeof(EVW_WFCDataStoreHdr) + index * acct->data_size));
	    return (*(EVW_WFCEventData*)(EVW_WFDataLog::VMEventArrays[slot_number].GetArray() + sizeof(EVW_WFCDataStoreHdr) + index * acct->data_size/sizeof(int))); 
	}
    } else if (index >= acct->used_num) {
	acct->used_num = index + 1;
    }

    return (*(EVW_WFCEventData*)(mem + sizeof(EVW_WFCDataStoreHdr) + index * acct->data_size)); 
}



/* ***************************************************************************** */
void
EVW_WFCEventDataArray::DebugDump(FILE *file, int indent) const
{
	int num_events = LargestDefined() + 1;
	EVW_WFCEventData *events = GetArray();

	(void)fprintf(file, "%snumber of events = %d, debug dump format < time, state type, pass >.\n", EV_NS(BaseSharedObject::Indent(indent)), num_events);
	(void)fprintf(file, "%s", EV_NS(BaseSharedObject::Indent(indent+1)));
	int ii = 0;
	for (ii = 0; ii < num_events; ii++) {
		if ((ii > 0) && ((ii % 5) == 0)) {
			(void)fprintf(file, "\n");
			(void)fprintf(file, "%s", EV_NS(BaseSharedObject::Indent(indent+1)));
		}
		events[ii].DebugDump(file, indent+2);
	}
	if ((ii % 5) != 0)
		(void)fprintf(file, "\n");
}

/* ***************************************************************************** */

void
EVW_WFCEventDataArray::PreSize(int index) 
{
	char 			*mem = NULL;
	EVW_WFCDataStoreHdr 	*acct = NULL;
	int			 malloc_size = 0;

	mem = (char*)dref();
	tr_assert(mem != NULL);

	acct = (EVW_WFCDataStoreHdr*)mem;

	int old_used_num = acct->used_num;
	if (index >= acct->alloc_num) {
		int old_alloc_num = acct->alloc_num;
		int new_alloc_num = ((index / acct->step_size) + 1) * acct->step_size;
		malloc_size = sizeof(EVW_WFCDataStoreHdr) + (new_alloc_num * acct->data_size);
		if (malloc_size < shmptr::largest_size()) {
                   int double_step   = acct->double_step;
                   int max_step_size = acct->max_step_size;
                   int realloc_count = acct->realloc_count;
                   int step_size     = acct->step_size;

		    realloc(malloc_size, GetDebugInfo());
		    mem = AccountingInfo(new_alloc_num, old_used_num, old_alloc_num);

		    if ((double_step > 0) && (max_step_size > 0)) {
			realloc_count++;
			if ((realloc_count % double_step == 0))
			{
			    if ((step_size * 2) <= max_step_size)
			    {
				step_size *= 2;
				TR_DEBUG4 (WF_CAPTURE, BIT_22, 0, " Presize ()realloc_count : %d, double_step : %d,  max_step_size : %d, step_size :%d",
					   acct->realloc_count, acct->double_step, acct->max_step_size, acct->step_size);
			    }
			    realloc_count = 0;
			}
		    }

                    mem = ( char* )dref();
                    acct = ( EVW_WFCDataStoreHdr* )mem;
                    acct->realloc_count = realloc_count;
                    acct->step_size     = step_size;
		}
		else {
		    // exceeding the limit of 1 shared memory segment. Move to virtual memory.
		    if (slot_number == -1) {     // Check if this was done earlier.
			TR_DEBUG1 (WF_CAPTURE, BIT_22, 0, "Presize - Moving to Virtual memory... (%d bytes) ",malloc_size);
			void *old_ptr = dref();
			int old_size = get_size();

			slot_number = EVW_WFDataLog::VMEventArrays.LargestDefined() + 1;
			EVW_WFDataLog::VMEventArrays[slot_number].PreSize(malloc_size/sizeof(int) + 1);
			EVW_WFDataLog::VMEventArrays[slot_number].SetStepSize(acct->step_size * (sizeof(EVW_WFCEventData)/sizeof(int) + 1));
			void* new_ptr = EVW_WFDataLog::VMEventArrays[slot_number].GetArray();
			if (old_ptr && new_ptr) {   
			    // copy from the old memory to the new memory.
			    memcpy((char *)new_ptr, (char *)old_ptr, old_size);
			    TR_DEBUG5 (WF_CAPTURE, BIT_22, 0, "slot_number : %d, old_ptr : 0x%x, new_ptr : 0x%x, old_size : %d, step_size : %d",slot_number, old_ptr, new_ptr, old_size, (acct->step_size * (sizeof(EVW_WFCEventData)/sizeof(int) + 1)) );
			}
		    }
		    else if (malloc_size > ( EVW_WFDataLog::VMEventArrays[slot_number].GetSize() * sizeof(int))) {
			// reallocate the virtual memory
			TR_DEBUG1 (WF_CAPTURE, BIT_22, 0, "Presize - Resizing the Virtual memory from ... (%d bytes) ", EVW_WFDataLog::VMEventArrays[slot_number].GetSize() * sizeof(int));
			EVW_WFDataLog::VMEventArrays[slot_number][(malloc_size/sizeof(int) + 1)];
			TR_DEBUG1 (WF_CAPTURE, BIT_22, 0, "                            to ... (%d bytes) ", EVW_WFDataLog::VMEventArrays[slot_number].GetSize() * sizeof(int));
		    }
		}
	} 
}


/* ***************************************************************************** */

int
EVW_WFCEventDataArray::GetSlotNumber()
{
	return slot_number;
}

/* ***************************************************************************** */

void
EVW_WFCEventDataArray::ResetSlotNumber()
{
	slot_number = -1;
}


/* ***************************************************************************** */

const char *evW_Merge_Type_String (evW_Merge_Type value)
{
    switch (value) {
	case EVW_Merge_DriveCompare:
	    return "EVW_Merge_DriveCompare";
	case EVW_Merge_DriveResponse:
	    return "EVW_Merge_DriveResponse";
	case EVW_Merge_CompareResponse:
	    return "EVW_Merge_CompareResponse";
	case EVW_Merge_All:
	    return "EVW_Merge_All";
	case EVW_Merge_Unmerged:
	    return "EVW_Merge_Unmerged";
    }
    return "*** Value Not Supported ***";
}

/* ***************************************************************************** */
/* EVW_WFCStream class */
/* ***************************************************************************** */

/* ***************************************************************************** */

EVW_WFCStream::EVW_WFCStream(int num_event)
   : events(BASE_SHARED_SHMINFO), 
     unsorted_items(BASE_SHARED_SHMINFO),
     num_events(num_event),
     last_sorted_idx(0),
     usage_cnt(1),
     failed(0),
     sorted(0),
     color(0),
     resolution(TR_NO_FLOAT),
     type(0),
     pgid(-1),
     handle(WF_NULL_STREAM_HDL),
     header_handle(WF_NULL_STREAM_HDL)
{
   if (num_event > 0)
      events.PreSize(num_event - 1);
   row_data.word = 0;
}

/* ***************************************************************************** */

EVW_WFEventHdl 
EVW_WFCStream::
#if 0
PostEvent(double time, short state_type, boolean pass, boolean start_of_event, boolean &start_events_shuffled)
#else
PostEvent(double time, short state_type, boolean pass, boolean, boolean &start_events_shuffled)
#endif
{
	tr_assert (state_type >= 0);
	start_events_shuffled = FALSE;

	tr_assert(GetType() != EVW_WFCAnalogWaveform);

	int index = num_events;
	(void)events[index];
	memset( reinterpret_cast<void*>(&events[index]), 0, sizeof( EVW_WFCEventData ));
	EVW_WFCEventData *events_vptr = events.GetArray();
	events_vptr[index].SetStateType(state_type);
	events_vptr[index].SetTime(time);
	if (pass)
		events_vptr[index].SetPass();
	else
		events_vptr[index].SetFail();
	if (events.GetSlotNumber() < 0)
	    num_events++;

	if (index == 0) {
		sorted = TRUE;
		return index;
	}

	EVW_WFCEventData last_event = events_vptr[index-1];

	//disable internal sorting by WFDataLog object
	last_sorted_idx = index;
	sorted = TRUE;

#if 0
	if (start_of_event) {
		if (!sorted || ((time < last_event.GetTime()) || (state_type < last_event.GetStateType()))) {
			index = FindEvent(time, state_type, start_events_shuffled);
		} else { 
			last_sorted_idx = index;
		}
		sorted = TRUE;
	} else {
		if (sorted && ((time >= last_event.GetTime()) && (state_type >= last_event.GetStateType()))) {
			last_sorted_idx = index;
		} else {
			sorted = FALSE;
		}
	}
#endif

	return index;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

EVW_WFEventHdl 
EVW_WFCStream::
#if 0
PostEvent(EVW_WFCEventData *new_events, int num, boolean start_of_event, boolean &start_events_shuffled)
#else
PostEvent(EVW_WFCEventData *new_events, int num, boolean, boolean &)
#endif
{
	tr_assert(new_events != NULL);
	tr_assert(num > 0);

	int index = num_events;
	
	int evts_alloced = events.GetSize();      // num events for which memory is allocated
	int evts_used = events.LargestDefined() + 1;  // num events used from the allocated ones.

	if ((num > (evts_alloced - evts_used)) && (events.GetSlotNumber() < 0)) {
	    // the space remaining in events is not enough, a reallocation is needed.
	    // so get the step size and see if all these events will fit in a segment or not.
	    int events_for_realloc = (((evts_used + num) / events.GetStepSize()) + 1) * events.GetStepSize();
	    int realloc_size = sizeof(EVW_WFCDataStoreHdr) + (events_for_realloc * sizeof(EVW_WFCEventData));
// 	    if (realloc_size > shmptr::largest_size()) {
		//tr_error_handler (ERR_ADVISORY, WF_CAPTURE, TR, "WFC_MAX_EVENTS_USED", 0, __FILE__, __LINE__, EV_NS(EVw_StreamTypeStr(type)), pgid.GetName());
		//return -1;
// 	    }
	}
	
	(void)events[index + num - 1];
	memset( reinterpret_cast<void*>(&events[index + num - 1]), 0, sizeof( EVW_WFCEventData ));
	EVW_WFCEventData *events_vptr = events.GetArray();

	for (int ii = 0; ii < num; ii++) {
		events_vptr[index].SetTime(new_events[ii].GetTime());
		if(GetType() == EVW_WFCAnalogWaveform) {
			events_vptr[index].SetLevel(new_events[ii].GetLevel());
		} else {
			events_vptr[index].SetStateType(new_events[ii].GetStateType());
			if (new_events[ii].IsFail())
				events_vptr[index].SetFail();
			else
				events_vptr[index].SetPass();
		}
		index++;
	}
	
	if (events.GetSlotNumber() < 0)
	    num_events += num;

	//disable internal sorting by WFDataLog object
	last_sorted_idx = index;
	sorted = TRUE;

#if 0
	/*
	 * the first new event is taken as the start of event
	 */
	if (start_of_event) {
		index = FindEvent(new_events[0].GetTime(), new_events[0].GetStateType(), start_events_shuffled);
		sorted = TRUE;
	} else {
		sorted = FALSE;
		start_events_shuffled = FALSE;
	}
#endif

	return index;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

EVW_WFEventHdl 
EVW_WFCStream::
PostEvent(double time, float per, unsigned count, boolean pass, boolean, boolean &start_events_shuffled)
{
	start_events_shuffled = FALSE;

	tr_assert(GetType() == EVW_WFCHeader);

	int index = num_events;
	(void)events[index];
	memset( reinterpret_cast<void*>(&events[index]), 0, sizeof( EVW_WFCEventData ));
	EVW_WFCEventData *events_vptr = events.GetArray();
	events_vptr[index].SetTime(time);
	events_vptr[index].SetPeriod(per);
	events_vptr[index].SetCycleCount(count);
	events_vptr[index].SetTrigger(FALSE);
	events_vptr[index].SetScanBit(-1);
	if (pass)
		events_vptr[index].SetHeaderPass();
	else
		events_vptr[index].SetHeaderFail();
	for (int ii = 0; ii < EVW_WF_KINDS_OF_PATTERN; ii++) {
	    events_vptr[index].SetLVId(-1, (EVW_WFPatternType)ii);
	}
	if (events.GetSlotNumber() < 0)
	    num_events++;

	if (index == 0) {
		sorted = TRUE;
		return index;
	}

	EVW_WFCEventData last_event = events_vptr[index-1];

	//disable internal sorting by WFDataLog object
	last_sorted_idx = index;
	sorted = TRUE;

	return index;
}

/* ***************************************************************************** */

const EVW_WFCEventData &
EVW_WFCStream::GetEvent(EVW_WFEventHdl evt_hdl)
{
	if ((evt_hdl >= 0) && (evt_hdl <= num_events-1))
		return events[evt_hdl];

	return WF_null_event;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

EVW_WFEventHdl
EVW_WFCStream::FindEvent(double time, EVW_WFSearchDir dir, boolean &start_events_shuffled)
{
	EVW_WFCEventData *events_vptr = events.GetArray();
	SortEvents(events_vptr, start_events_shuffled);

	int lower = 0;
	int upper = num_events - 1;
	int middle = 0;
	int idx = 0;

	while (lower <= upper) {
		middle = (upper + lower) / 2;
		if (time > events_vptr[middle].GetTime()) 
			lower = middle + 1;
		else if (time < events_vptr[middle].GetTime()) 
			upper = middle - 1;
		else {
			idx = middle;
			switch (dir) {
			case EVW_WF_FORWARD:
				while ((idx > 0) && (events_vptr[idx-1].GetTime() == time))
					idx--;
				break;
			case EVW_WF_BACKWARD:
				while ((idx < num_events - 1) && (events_vptr[idx+1].GetTime() == time))
					idx++;
				break;
			default:
				return -1;
			}
			return idx;
		}
	}
	switch (dir) {
		case EVW_WF_FORWARD:
			if (upper < 0)
				return -1;
			return upper;
		case EVW_WF_BACKWARD:
			if (lower >= num_events)
				return -1;
			return lower;
	}
	return -1;
}

/* ***************************************************************************** */
void
EVW_WFCStream::PreSetNumOfEvents(int num_event)
{
	if (num_event > 0) {
		events.PreSize(num_event - 1);
	}
}

/* ***************************************************************************** */
/* ***************************************************************************** */

void
EVW_WFCStream::
#if 0
SortEvents(EVW_WFCEventData *events_vptr)
#else
SortEvents(EVW_WFCEventData *)
#endif
{
#if 0
	qsort((char*)events_vptr, num_events, sizeof(EVW_WFCEventData), EVW_EventCompare);
#endif

	sorted = TRUE;
}

/* ***************************************************************************** */

void
EVW_WFCStream::SortEvents(EVW_WFCEventData *events_vptr, boolean &start_events_shuffled)
{
	if (last_sorted_idx != num_events - 1) {
		/*
		 * there are events which were out of order,
		 * note what these events are for later updating the start
		 * of event array
	 	 */
		unsorted_items.Zap();
		(void)unsorted_items[num_events - last_sorted_idx - 2];
		double *unsorted = unsorted_items.GetTimeData();
		int idx = 0;
		for (int ii = last_sorted_idx+1; ii < num_events; ii++) {
			unsorted[idx++] = events_vptr[ii].GetTime();
		}
		start_events_shuffled = TRUE;
		last_sorted_idx = num_events-1;
		SortEvents(events_vptr);
	} else {
		start_events_shuffled = FALSE;
	}
}

/* ***************************************************************************** */

EVW_WFCEventData *
EVW_WFCStream::SortEvents(boolean &start_events_shuffled)
{
	EVW_WFCEventData *events_ptr = events.GetArray();
	SortEvents(events_ptr, start_events_shuffled);

	return events_ptr;
}

/* ***************************************************************************** */
void
EVW_WFCStream::Zap()
{
	events.Zap();
	unsorted_items.Zap();
	num_events = 0;
	sorted = TRUE;
	last_sorted_idx = 0;
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int
EVW_WFCStream::IsEventFail(EVW_WFEventHdl evt_hdl)
{
	if ((evt_hdl >= 0) && (evt_hdl < num_events))
		return events[evt_hdl].IsFail();
	return 0;
}

/* ***************************************************************************** */

void
EVW_WFCStream::SetSorted()
{
	sorted = 1;
	last_sorted_idx = events.LargestDefined();
}

/* ***************************************************************************** */

void
EVW_WFCStream::DebugDump(FILE *file, int indent) const
{
	int l_num_events = events.LargestDefined() + 1;
	EVW_WFCEventData *events_vptr = events.GetArray();

	(void)fprintf(file, "%snumber of events = %d. debug dump format < time, state type, pass >\n", EV_NS(BaseSharedObject::Indent(indent)), l_num_events);
	(void)fprintf(file, "%s", EV_NS(BaseSharedObject::Indent(indent+1)));
	int ii = 0;
	for (ii = 0; ii < l_num_events; ii++) {
		if ((ii > 0) && ((ii % 5) == 0)) {
			(void)fprintf(file, "\n");
			(void)fprintf(file, "%s", EV_NS(BaseSharedObject::Indent(indent+1)));
		}
		events_vptr[ii].DebugDump(file, indent + 1);
	}
	if ((ii % 5) != 0)
		(void)fprintf(file, "\n");
	if (!sorted) {
		fprintf(file, "%sDump of unsorted items\n", EV_NS(BaseSharedObject::Indent(indent)));
		unsorted_items.DebugDump(file, indent+1);
	}
	fprintf(file, "%ssorted? = %d\n", EV_NS(BaseSharedObject::Indent(indent)), sorted);
	fprintf(file, "%slast sorted index = %d\n", EV_NS(BaseSharedObject::Indent(indent)), last_sorted_idx);
	fprintf(file, "%susage count = %d\n", EV_NS(BaseSharedObject::Indent(indent)), usage_cnt);
	fprintf(file, "%spgid = %d\n", EV_NS(BaseSharedObject::Indent(indent)), (int)pgid);
	fprintf(file, "%sstream type = 0x%x\n", EV_NS(BaseSharedObject::Indent(indent)), type);
}

/* ***************************************************************************** */
/* EVW_WFCStreamTbl class */
/* ***************************************************************************** */

/* ***************************************************************************** */

EVW_WFCStreamTbl::~EVW_WFCStreamTbl()
{
	int num_streams = LargestDefined() + 1;

	for (int ii = 0; ii < num_streams; ii++) {
		EVW_WFCStream *stream = (*this)[ii].dref();
		if (stream != NULL) {
			delete stream;
		}
	}
}

/* ***************************************************************************** */

void
EVW_WFCStreamTbl::DebugDump(FILE *file, int indent) const
{
	int num_streams = LargestDefined() + 1;
	EVW_WFCStreamPtr *streams = GetArray();

	fprintf(file, "%snumber of streams = %d\n", EV_NS(BaseSharedObject::Indent(indent)), num_streams);
	
	for (int ii = 0; ii < num_streams; ii++) {
		EVW_WFCStream *stream = streams[ii].dref();
		if (stream == NULL) {
			fprintf(file, "%sNo events for stream %d\n", EV_NS(BaseSharedObject::Indent(indent)), ii);
		} else {
			fprintf(file, "%sDump of events for stream %d, fail?:%d\n", EV_NS(BaseSharedObject::Indent(indent)), ii, stream->IsStreamFail());
			stream->DebugDump(file, indent + 1);
		}
	}
}

// PROFILER --------------------------------------------------------------------

EVW_WFEventHdl EVW_WFCStream::PostEvent( double   time,
					 short    event_type,
					 int      dscp_index,
					 int      file_index,
					 int      linenumber,
					 boolean  start_of_event,
					 boolean& start_events_shuffled )
{
   tr_assert(GetType() != EVW_WFCAnalogWaveform);

   int index = PostEvent( time, event_type, TRUE, start_of_event,
			  start_events_shuffled );

   EVW_WFCEventData& an_event = events[ index ];
   an_event.set_dscp( dscp_index );
   an_event.set_file( file_index );
   an_event.set_line( linenumber );
   return index;
} // EVW_WFCStream::PostEvent */
//______________________________________________________________________________

/* ***************************************************************************** */
/* EVW_WFCStartCycleData class */
/* ***************************************************************************** */

/* ***************************************************************************** */

EVW_WFCStartCycleData &
EVW_WFCStartCycleData::operator=(const EVW_WFCStartCycleData &data)
{
	time = data.time;	
	start_data.parts.event_handle = data.start_data.parts.event_handle;
	start_data.parts.pass = data.start_data.parts.pass;
	return *this;
}

/* ***************************************************************************** */

void
EVW_WFCStartCycleData::DebugDump(FILE *file, int) const
{
	(void)fprintf(file, " < %d, %g, %d >", start_data.parts.event_handle, time, start_data.parts.pass);
}

/* ***************************************************************************** */
/* EVW_WFCStartCycles class */
/* ***************************************************************************** */

/* ***************************************************************************** */

void
EVW_WFCStartCycles::Sort()
{
#if 0
	int num_start_evts = LargestDefined() + 1;
	EVW_WFCStartCycleData *ary = GetArray();
	qsort((char*)ary, num_start_evts, sizeof(EVW_WFCStartCycleData), EVW_StartCycleCompare);
#endif
}

/* ***************************************************************************** */

void
EVW_WFCStartCycles::DebugDump(FILE *file, int indent) const
{
	int num_events = LargestDefined() + 1;
	EVW_WFCStartCycleData *start_events = GetArray();

	(void)fprintf(file, "%snumber of cycles = %d, debug dump format < event_handle, time, pass >", EV_NS(BaseSharedObject::Indent(indent)), num_events);
	(void)fprintf(file, "%sindexes of start of cycles into the cycle events array\n", EV_NS(BaseSharedObject::Indent(indent)));
	(void)fprintf(file, "%s", EV_NS(BaseSharedObject::Indent(indent+1)));
	int ii = 0;
	for (ii = 0; ii < num_events; ii++) {
		if ((ii != 0) && ((ii % 5) == 0)) {
			(void)fprintf(file, "\n");
			(void)fprintf(file, "%s", EV_NS(BaseSharedObject::Indent(indent+1)));
		}
		start_events[ii].DebugDump(file, indent+2);
	}
	if ((ii % 5) != 0)
		(void)fprintf(file, "\n");
}

/* ***************************************************************************** */
/* EVW_WFStartCyclesTbl class */
/* ***************************************************************************** */

/* ***************************************************************************** */

EVW_WFCStartCyclesTbl::~EVW_WFCStartCyclesTbl()
{
	int num_arys = LargestDefined() + 1;
	EVW_WFCStartCycles *start_events = GetArray();

	for (int ii = 0; ii < num_arys; ii++) {
		if (!start_events[ii].IsNull()) {
			start_events[ii].free();
		}
	}
}

/* ***************************************************************************** */

EVW_WFCStartCycles &EVW_WFCStartCyclesTbl::
operator[](int index) 
{ 
  return *(EVW_WFCStartCycles*)&ShmptrArray::operator[](index); 
}

/* ***************************************************************************** */

const EVW_WFCStartCycles &EVW_WFCStartCyclesTbl::
operator[](int index) const 
{ 
  return *(const EVW_WFCStartCycles*)&ShmptrArray::operator[](index); 
}

/* ***************************************************************************** */

EVW_WFCStartCycles *EVW_WFCStartCyclesTbl::GetArray() const 
{ 
  return (EVW_WFCStartCycles*)ShmptrArray::GetArray(); 
}

/* ***************************************************************************** */

void 
EVW_WFCStartCyclesTbl::DebugDump(FILE *file, int indent) const
{
	int num_rows = LargestDefined() + 1;
	EVW_WFCStartCycles *start_events = GetArray();

	fprintf(file, "%snumber of rows in start cycle events table = %d\n", EV_NS(BaseSharedObject::Indent(indent)), num_rows);
	
	for (int ii = 0; ii < num_rows; ii++) {
		fprintf(file, "%sDump of start events for row %d\n", EV_NS(BaseSharedObject::Indent(indent)), ii);
		start_events[ii].DebugDump(file, indent + 1);
	}
}


static std::ostream& operator<<(std::ostream& out, const EVW_WFCEventData& eventData)
{
    static map<short, char> eventStates;
    if (eventStates.empty())
    {
        eventStates[UTL_DR_L] = 'L';
        eventStates[UTL_DR_H] = 'H';
        eventStates[UTL_DR_P] = 'P';
        eventStates[UTL_DR_OFF] = 'M';
        eventStates[UTL_XCARE] = 'X';
    }
    short state = eventData.GetStateType();
    if (eventStates.count(state) == 0)
        out << state;
    else
        out << eventStates[state];
    out << "@" << feng(eventData.GetTime()) << "s";
    return (out);
}

//
// output vector in the form:
//  [len] =
//  { data, data, data, }
template<class T>
std::ostream& operator<<(std::ostream& out, const vector<T>& data)
{
    int lineCounter = 0;
    int dataSize = data.size();
    out << "[" << dataSize << "] = " << endl << "{"; // endl is in there to break up the line
    for (typename vector<T>::const_iterator dataIter = data.begin(); dataIter != data.end(); dataIter++)
    {
        // break up long lines
        if (++lineCounter > 100)
        {
            out << endl;
            lineCounter = 0;
        }
        out << *dataIter << ",";
    }
    out << "}";
    return (out);
}

static bool GetScopeLevels(EVW_WFDataLog *wfd, double& lowLevel, double& highLevel, double& resolution)
{
    lowLevel = 0;
    highLevel = 0;
    resolution = 0;
    bool isScope = false;

    int numEvents = 0;
    EVW_WFCEventData *events = wfd->GetEvents(numEvents);
    for (int i = 0; i < min(numEvents, 3); i++)
    {
        // the scope wavefrom begins with 3 events at -3, -2, -1.
        if (events[i].GetTime() == -3.0)
        {
            resolution = events[i].GetLevel();
            isScope = true;
        }
        else if (events[i].GetTime() == -2.0)
            lowLevel = events[i].GetLevel();
        else if (events[i].GetTime() == -1.0)
            highLevel = events[i].GetLevel();
    }
    return (isScope);
}

// Scope events have voltage levels instead of event states. Make life easier by converting the voltage to
// a state.
static EVW_WFCEventData ConvertScopeEvent(bool isScope, double lowLevel, double highLevel, EVW_WFCEventData event)
{
    if (isScope)
    {
        double eventLevel = event.GetLevel();
        short eventState = ((eventLevel - lowLevel) < (highLevel - eventLevel)) ? UTL_DR_L : UTL_DR_H;
        return EVW_WFCEventData(eventState, event.GetTime());
    }
    else
        return event;
}

//
// get the actual waveform and clean it up by stripping out the excess stuff that makes comparison 
// difficult.
static vector<EVW_WFCEventData> GetStreamEvents(EVW_WFDataLog *wfd)
{
    vector<EVW_WFCEventData> rval;
    int numEvents = 0;
    EVW_WFCEventData *events = wfd->GetEvents(numEvents);
    short prevEvent = -1;
    double lowLevel = 0;
    double highLevel = 0;
    double levelResolution = 0;
    bool isScope = GetScopeLevels(wfd, lowLevel, highLevel, levelResolution);
    for (int eventIndex = 0; eventIndex < numEvents; eventIndex++)
    {
        EVW_WFCEventData event = ConvertScopeEvent(isScope, lowLevel, highLevel, events[eventIndex]);
        short eventState = event.GetStateType();
        double eventTime = event.GetTime();

        // the waveform algorithm inserts extra events before each transition, so we are
        // only looking for events where the state actually changes.
        // skip midband events, skip the scope special events with a negative time offset
        if (eventState != prevEvent && (eventState == UTL_DR_L || eventState == UTL_DR_H || eventState == UTL_DR_P) && eventTime >= 0)
        {
            prevEvent = eventState;
            rval.push_back(event);
        }
    }
    return rval;
}

//
// Compare the events in the expected stream to the events in the actual stream. Midband events are
// discarded. Scope mode events are converted to logic low or high. This function is used by the
// waveform capture HUTs for the digital drivers.
bool
EVW_WFDataLog::
CompareStreams (EVW_WFStreamHdl expectedStream, EVW_WFStreamHdl actualStream, double calibration, double accuracy)
{
    // param check
    if (expectedStream == WF_NULL_STREAM_HDL || actualStream == WF_NULL_STREAM_HDL) 
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, "EVW_WFDataLog::CompareStreams illegal parameters.");

    ProcessStream(expectedStream);
    vector<EVW_WFCEventData> expectedEvents = GetStreamEvents(this);
    ProcessStream(actualStream);
    vector<EVW_WFCEventData> actualEvents = GetStreamEvents(this);
    
    // the streams are allowed to differ in size by 1 event since the start of the response
    // log is dependant on the initial state of the driver. This could add or subtract an event
    // depending on whether the initial drive state matches the entry state of the expected waveform
    if (abs(int(expectedEvents.size() - actualEvents.size())) > 1)
    {
        cout << "Expected: " << expectedEvents << endl;
        cout << "  Actual: " << actualEvents << endl;
        return false;
    }
    //
    // Compare the events starting from the end of the list. The first event is not checked.
    for (int expectedIndex = expectedEvents.size()-1, actualIndex = actualEvents.size()-1; 
          expectedIndex > 0 && actualIndex > 0; expectedIndex--, actualIndex--)
    {
        // The state needs to match exactly, or if the expected is UTL_DR_P (unknown drive on state) the actual can be UTL_DR_L or UTL_DR_H
                           // exact match
        bool stateMatch = (expectedEvents[expectedIndex].GetStateType() == actualEvents[actualIndex].GetStateType() ||
                           // drive on and some drive on state
                           (expectedEvents[expectedIndex].GetStateType() == UTL_DR_P && 
                           (actualEvents[actualIndex].GetStateType() == UTL_DR_H || actualEvents[actualIndex].GetStateType() == UTL_DR_L)));

        bool timeMatch = (fabs(expectedEvents[expectedIndex].GetTime() - (actualEvents[actualIndex].GetTime() + calibration)) <= accuracy);
        if (!stateMatch || !timeMatch)
        {
            cout << "Expected: " << expectedEvents << endl;
            cout << "  Actual: " << actualEvents << endl;
            return false;
        }
    }
    return true;
}
