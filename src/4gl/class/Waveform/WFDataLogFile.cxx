//******************************************************************************
// History:     Date        Comments
//              --------    ----------------------------------------------------
//  Shirley T.  03/--/97    Modify "save" and "load" to incorporate the
//                          AutoProfiler
//
//  Shirley T.  04/25/97    Increase resolution by changing from "float" to
//                          "double".
//
//  Shirley T.  07/10/97    Modify the FLWrite of writing individual member data
//                          into writing the whole class.  To get rid of
//                          inconsistancy between FLWrite and FLRead.
//                          Also FLWrite the size of the array before checking
//                          for empty array.
//
//******************************************************************************

#ifndef WFDATALOGLEGACY_HXX
#include <WFDatalogLegacy.hxx> // 75723
#endif

/******************************************************************************/

EVW_WFStreamFileData::
EVW_WFStreamFileData(EVW_WFCStreamTbl *tbl)
   : EVf_Section(EVf_StreamTbl_ID), stream_tbl(tbl)
{
}

/******************************************************************************/

EVW_WFStreamFileData::
~EVW_WFStreamFileData()
{
}


/******************************************************************************/
// Byte swap the event data in the memory, the data was read in from the file
// before the type of the stream was known. This method swaps the data around
// based on the stream type so it can be read on SPARC or X86 architecture.
/******************************************************************************/

void EVW_WFStreamFileData::
ByteSwapEventData (EVW_WFCStreamType type, EVW_WFCEventData& evt_data)
{
  EVF_FU fdata, fdata2;
  EVF_DBL ddata, ddata2;

  // swap the time byes
  ddata.d = evt_data.time;
  ddata2.i =  EVf_FlexFileIO::SwapEightBytes(ddata.i);
  evt_data.time = ddata2.d;

  switch (type) {
  case EVW_WFCDrive:
  case EVW_WFCCompare:
  case EVW_WFCResponse:
  case EVW_WFCExpect:
  case EVW_WFCProfiler:
    // swap the data event bytes
    evt_data.data.my_state_pass.event_data.data = EVf_FlexFileIO::SwapFourBytes(evt_data.data.my_state_pass.event_data.data);
    evt_data.data.my_state_pass.dscp_index = EVf_FlexFileIO::SwapFourBytes(evt_data.data.my_state_pass.dscp_index);
    evt_data.data.my_state_pass.file_index = EVf_FlexFileIO::SwapFourBytes(evt_data.data.my_state_pass.file_index);
    evt_data.data.my_state_pass.linenumber = EVf_FlexFileIO::SwapFourBytes(evt_data.data.my_state_pass.linenumber);
    break;
  case EVW_WFCAnalogWaveform:
    fdata.f = evt_data.data.level;
    fdata2.i = EVf_FlexFileIO::SwapFourBytes(fdata.i);
    evt_data.data.level = fdata2.f;
    break;
  case EVW_WFCHeader:
    evt_data.data.head.hdr_data.data = EVf_FlexFileIO::SwapFourBytes(evt_data.data.head.hdr_data.data);
    evt_data.data.head.cycle_count = EVf_FlexFileIO::SwapFourBytes(evt_data.data.head.cycle_count);
    
    fdata.f = evt_data.data.head.period;
    fdata2.i = EVf_FlexFileIO::SwapFourBytes(fdata.i);
    evt_data.data.head.period = fdata2.f;
    
    evt_data.data.head.lv_nameid[0] = EVf_FlexFileIO::SwapTwoBytes(evt_data.data.head.lv_nameid[0]);
    evt_data.data.head.lv_nameid[1] = EVf_FlexFileIO::SwapTwoBytes(evt_data.data.head.lv_nameid[1]);
    evt_data.data.head.lv_nameid[2] = EVf_FlexFileIO::SwapTwoBytes(evt_data.data.head.lv_nameid[2]);
    evt_data.data.head.offset[0] = EVf_FlexFileIO::SwapFourBytes(evt_data.data.head.offset[0]);
    evt_data.data.head.offset[1] = EVf_FlexFileIO::SwapFourBytes(evt_data.data.head.offset[1]);
    evt_data.data.head.offset[2] = EVf_FlexFileIO::SwapFourBytes(evt_data.data.head.offset[2]);
    break;
    
  }
}

/******************************************************************************/

int EVW_WFStreamFileData::
FlexRead()
{
   int bytes_read = 0;
   EVf_Section::FlexRead();                     // read flex file section header

   int tbl_size = 0;
   bytes_read += FLReadInt32(tbl_size);  // read stream table size
 
   if (tbl_size <= 0) return bytes_read;

   stream_tbl->PreSize(tbl_size-1);
   EVW_WFCStreamPtr* local_stream_tbl = stream_tbl->GetArray();
   tr_assert(local_stream_tbl != NULL);

   int num_evts = 0;
   for (int ii = 0; ii < tbl_size; ii++) {
      bytes_read += FLReadInt32(num_evts);  // read number of events

      if (num_evts < 0) {
         local_stream_tbl[ii].SetNull();
         continue;
      }

      EVW_WFCStream* stream = new(BASE_SHMINFO) EVW_WFCStream(num_evts);
      local_stream_tbl[ii] = *stream;
      EVW_WFCEventData* evt_data = NULL;

      if (num_evts > 0) {
         EVW_WFCEventDataArray &evt_data_ary = stream->GetEventArray();
         (void)evt_data_ary[num_evts-1];
         evt_data = evt_data_ary.GetEvents();
	 // we don't know the stream type yet we are reading in the data as int8s. When
	 // we know the stream type, we will do byte swapping if it is needed. to make
	 // the file be portable between SPARC and X86.
         bytes_read += FLReadInt8Array((int8*)evt_data, num_evts *sizeof(EVW_WFCEventData));
      }

      int usage =0;
      bytes_read += FLReadInt32(usage);  
      if (usage >= 0)
         stream->IncrUsage(usage-1);

      int failed = 0;
      bytes_read += FLReadInt32(failed);  
      if (failed)
         stream->SetStreamFail();
      else
         stream->SetStreamPass();

      stream->SetSorted();

      int color = 0;
      bytes_read += FLReadInt32(color);  
      stream->SetColor((char)color);

      int type = 0;
      bytes_read += FLReadInt32(type);  
      stream->SetType((char)type);

      // perform the byte swapping on the event data if required. This is based on the
      // file type and the current cpu architecture.

#if CPU_ARCHITECTURE == EVF_BIG_ENDIAN
      // cpu architecture is big endian
      if (GetFileArch() == EVf_LittleEndian)
	{
	  // need to swap the bytes for the event data
	  for (int index = 0; index < num_evts; index++)
	    ByteSwapEventData((EVW_WFCStreamType)type, evt_data[index]);
	}
#else
      // cpu architecture is little endian
      if (GetFileArch() == EVf_BigEndian)
	{
	  // need to swap the bytes for the event data
	  for (int index = 0; index < num_evts; index++)
	    ByteSwapEventData((EVW_WFCStreamType)type, evt_data[index]);
	}
#endif      
      

      int pgid = 0; 
      bytes_read += FLReadInt32(pgid);  
      EV_Pgid Pgid(pgid);
      stream->SetPgid(Pgid);

      EVW_WFStreamHdl hdl;
      bytes_read += FLReadInt32((int32&)hdl);  
      stream->SetHandle(hdl);

      bytes_read += FLReadInt32((int32&)hdl);  
      stream->SetHeaderHandle(hdl);

      unsigned32 row_data;
      bytes_read += FLReadInt32((int32&)row_data);
      stream->SetRowData(row_data);
   }

   return bytes_read;
}


/******************************************************************************/

int EVW_WFStreamFileData::
FlexWrite()
{
   int bytes_written = 0;
   EVf_Section::FlexWrite();	//  write the section header
	
	//sort events before saving
   int tbl_size = stream_tbl->LargestDefined() + 1;
   bytes_written += FLWriteInt32(tbl_size); // write the table size
	
   EVW_WFCStreamPtr *local_stream_tbl = stream_tbl->GetArray();
   tr_assert(local_stream_tbl != NULL);

   int num_evts = 0;
   for (int ii = 0; ii < tbl_size; ii++) {
      EVW_WFCStream* stream = local_stream_tbl[ii].dref();
      if (stream == NULL) {
         num_evts = -1;
         bytes_written += FLWriteInt32(num_evts);
         continue;
      }
	
      num_evts = stream->NumEvents();
      bytes_written += FLWriteInt32(num_evts);
      if( num_evts > 0 ) // write info if exists
      {
         EVW_WFCEventData* evt_data = stream->GetEvents();
         for (int index = 0; index < num_evts; index++)
         {
            EVW_WFCEventData &evt = evt_data[index];
	    bytes_written += FLWriteDouble(evt.time);

	    // write the event data based on the type of data that is contained in that event
	    // Determine the type data data from the stream type.
	    switch (stream->GetType()) {
	    case EVW_WFCDrive:
	    case EVW_WFCCompare:
	    case EVW_WFCResponse:
	    case EVW_WFCExpect:
	    case EVW_WFCProfiler:
	      bytes_written += FLWriteInt32(evt.data.my_state_pass.event_data.data);
	      bytes_written += FLWriteInt32(evt.data.my_state_pass.dscp_index);
	      bytes_written += FLWriteInt32(evt.data.my_state_pass.file_index);
	      bytes_written += FLWriteInt32(evt.data.my_state_pass.linenumber);
	      // write four int32 of value 0 to fill the union
	      bytes_written += FLWriteInt32(0);
	      bytes_written += FLWriteInt32(0);
	      bytes_written += FLWriteInt32(0);
	      bytes_written += FLWriteInt32(0);
	      break;
	    case EVW_WFCAnalogWaveform:
	      bytes_written += FLWriteFloat(evt.data.level);
	      // write seven int32 of value 0 to fill the union
	      bytes_written += FLWriteInt32(0);
	      bytes_written += FLWriteInt32(0);
	      bytes_written += FLWriteInt32(0);
	      bytes_written += FLWriteInt32(0);
	      bytes_written += FLWriteInt32(0);
	      bytes_written += FLWriteInt32(0);
	      bytes_written += FLWriteInt32(0);
	      break;
	    case EVW_WFCHeader:
	      bytes_written += FLWriteInt32(evt.data.head.hdr_data.data);
	      bytes_written += FLWriteInt32(evt.data.head.cycle_count);
	      bytes_written += FLWriteFloat(evt.data.head.period);
	      bytes_written += FLWriteInt16(evt.data.head.lv_nameid[0]);
	      bytes_written += FLWriteInt16(evt.data.head.lv_nameid[1]);
	      bytes_written += FLWriteInt16(evt.data.head.lv_nameid[2]);
	      bytes_written += FLWriteInt16(0); // write 2 bytes to fill up the union
	      bytes_written += FLWriteInt32(evt.data.head.offset[0]);
	      bytes_written += FLWriteInt32(evt.data.head.offset[1]);
	      bytes_written += FLWriteInt32(evt.data.head.offset[2]);
              break;
	    }
         }
      }
      
      int usage = stream->GetUsage();
      bytes_written += FLWriteInt32(usage);

      int failed = ( stream->IsStreamFail() ? 1 : 0 );
      bytes_written += FLWriteInt32(failed);

      int color = (int)stream->GetColor();
      bytes_written += FLWriteInt32( color);

      int type = (int)stream->GetType();
      bytes_written += FLWriteInt32( type);

      int pgid = (int)stream->GetPgid();
      bytes_written += FLWriteInt32( pgid);

      EVW_WFStreamHdl hdl = WF_NULL_STREAM_HDL;
      hdl = stream->GetHandle();
      bytes_written += FLWriteInt32( hdl);

      hdl = stream->GetHeaderHandle();
      bytes_written += FLWriteInt32( hdl);

      EVw_row_data row_data = stream->GetRowData();
      bytes_written += FLWriteInt32(row_data.word);
   }

   return bytes_written;
}


/******************************************************************************/

void EVW_WFStreamFileData::
DebugDump(FILE *file, unsigned int indent) const
{
   stream_tbl->DebugDump(file, indent);
   (void)fprintf(file, "\n");
}

/******************************************************************************/

const char * EVW_WFStreamFileData::
Id() const
{
   return "EVW_WFStreamFileData";
}

/******************************************************************************/

EVW_WFStartCycleFileData::
EVW_WFStartCycleFileData(EVW_WFCStartCyclesTbl *tbl)
   : EVf_Section(EVf_StartCycleTbl_ID), start_cycle_tbl(tbl)
{
}

/******************************************************************************/

EVW_WFStartCycleFileData::
~EVW_WFStartCycleFileData()
{
}

/******************************************************************************/

int EVW_WFStartCycleFileData::
FlexRead()
{
   int bytes_read = 0;
   EVf_Section::FlexRead(); // read flex file section header
 
   int tbl_size = 0;
   bytes_read += FLReadInt32(tbl_size);  //read stream table size
 
   if (tbl_size <= 0) return bytes_read;

   start_cycle_tbl->PreSize(tbl_size-1);
   EVW_WFCStartCycles* local_start_cycle_tbl = start_cycle_tbl->GetArray();
   tr_assert(local_start_cycle_tbl != NULL);

   int num_start_cycles = 0;
   for (int ii = 0; ii < tbl_size; ii++) {
      bytes_read += FLReadInt32(num_start_cycles);  //read stream table size
	
      if (num_start_cycles <= 0) {
         local_start_cycle_tbl[ii].SetNull();
         continue;
      }

      EVW_WFCStartCycles* start_cycle = new EVW_WFCStartCycles(BASE_SHMINFO, num_start_cycles);
      local_start_cycle_tbl[ii] = *start_cycle;

      (void)(*start_cycle)[num_start_cycles-1];
      EVW_WFCStartCycleData* start_cycle_data = start_cycle->GetStartCycles();
      for (int sindex = 0; sindex < num_start_cycles; sindex++)
	{
	  bytes_read += FLReadDouble(start_cycle_data[sindex].time);
	  bytes_read += FLReadInt32(start_cycle_data[sindex].start_data.data);
	  // read dummy bytes to fill in the class (sizeof(EVW_WFCStartCycleData) == 16)
	  int32 dummy =0;
	  bytes_read += FLReadInt32(dummy);
	}
      delete (shmptr*)start_cycle; // delete just the virtual memory pointer. The shared memory is stored in the table

   }

   return bytes_read;
}


/******************************************************************************/

int EVW_WFStartCycleFileData::
FlexWrite()
{
   int bytes_written = 0;
   EVf_Section::FlexWrite();	//write the section header
	
	//sort events before saving
   int tbl_size = start_cycle_tbl->LargestDefined() + 1;
   bytes_written += FLWriteInt32(tbl_size); // write the table size

   if (tbl_size <= 0) return bytes_written;
	
   EVW_WFCStartCycles* local_start_cycle_tbl = start_cycle_tbl->GetArray();
   tr_assert(local_start_cycle_tbl != NULL);

   int num_start_cycles = 0;
   for (int ii = 0; ii < tbl_size; ii++) {
      if (local_start_cycle_tbl[ii].IsNull()) {
         num_start_cycles = 0;
         bytes_written += FLWriteInt32( num_start_cycles);
         continue;
      }
	
      num_start_cycles = local_start_cycle_tbl[ii].NumStartCycles();
      bytes_written += FLWriteInt32( num_start_cycles);
      if( num_start_cycles > 0 )
      {
         EVW_WFCStartCycleData* start_cycle_data = local_start_cycle_tbl[ii].GetStartCycles();
         for (int sindex = 0; sindex < num_start_cycles; sindex++)
         {
            EVW_WFCStartCycleData &start_cycle = start_cycle_data[sindex];
	    bytes_written += FLWriteDouble(start_cycle.time);
	    bytes_written += FLWriteInt32(start_cycle.start_data.data);

	    // write 4 more bytes so the correct number of bytes are written per entry.
	    bytes_written += FLWriteInt32(-1);
         }
      }
   }

   return bytes_written;
}


/******************************************************************************/

void EVW_WFStartCycleFileData::
DebugDump(FILE *file, unsigned int indent) const
{
   start_cycle_tbl->DebugDump(file, indent);
   (void)fprintf(file, "\n");
}

/******************************************************************************/

const char *EVW_WFStartCycleFileData::
Id() const
{
   return "EVW_WFStartCycleFileData";
}

/******************************************************************************/

EVW_WFDataLogFileData::
EVW_WFDataLogFileData( EVW_WFCRowMap*  map,
		       int*            rows,
		       ShmptrNamePool* patternlvs,
		       float*          pos,
		       float*          res,
		       boolean*        dirt,
		       ShmptrNamePool* profiler )
   : EVf_Section(EVf_WFDataLog_ID),
     row_map(map),
     num_rows(rows),
     patternlv_names(patternlvs),
     display_pos(pos),
     display_res(res),
     dirty(dirt),
     profiler_namepool( profiler )
{
}

/******************************************************************************/

EVW_WFDataLogFileData::
~EVW_WFDataLogFileData()
{
}
/******************************************************************************/

int EVW_WFDataLogFileData::
FlexRead()
{
   int bytes_read = 0;
   EVf_Section::FlexRead(); // read flex file section header

   // read stream table size
   bytes_read += FLReadInt32(*num_rows);  
 
   if (*num_rows <= 0) return bytes_read;

   row_map->PreSize(*num_rows-1);
   EVW_WFCStreamHdlArray* local_row_map = row_map->GetArray();
   tr_assert(local_row_map != NULL);

   int  num_hdls         = 0;
   int ii = 0;
   for ( ii = 0; ii < *num_rows; ii++) {
      // read stream table size
      bytes_read += FLReadInt32(num_hdls);
	
      if (num_hdls <= 0) {
         EVW_WFCStreamHdlArray null_hdl = (*row_map)[ii];
         null_hdl.SetNull();
	 continue;
      }
      EVW_WFCStreamHdlArray* temp = new EVW_WFCStreamHdlArray(BASE_SHMINFO);
      local_row_map[ii] = *temp;
      delete (shmptr*)temp;

      (void)((local_row_map[ii])[num_hdls-1]);
      EVW_WFStreamHdl* strm_hdls = local_row_map[ii].GetArray();
      bytes_read += FLReadInt32Array((int32*)strm_hdls, num_hdls); //read events
   }

   // read display_pos and display_res
   bytes_read += FLReadFloat(*display_pos);
   bytes_read += FLReadFloat(*display_res);

   // read dirty
   bytes_read += FLReadInt32((int32&)*dirty);

   int num_names = 0;
   bytes_read += FLReadInt32(num_names); // patternlv

   if( num_names > 0 )
   {
      int last_byte = 0;
      bytes_read += FLReadInt32(last_byte);
      if( last_byte > 0 )
      {
         vector<int> idx_ary(num_names);
         vector<char> name_pool(last_byte);
         bytes_read += FLReadInt32Array(&(idx_ary.front()), idx_ary.size());  

         char* name = NULL;
         for (ii = 0; ii < idx_ary.size(); ii++) {
            name = &name_pool[idx_ary[ii]];
            bytes_read += FLReadString(name, last_byte - idx_ary[ii] +1);
         } // for ii
         patternlv_names->Initialize(&(name_pool.front()), &(idx_ary.front()), idx_ary.size(), BASE_SHMINFO);
      } // if last_byte
   } // if patternlv

   num_names = 0;
   bytes_read += FLReadInt32(num_names);  // profiler

   if( num_names > 0 )
   {
      int last_byte = 0;
      bytes_read   += FLReadInt32(last_byte);
      if( last_byte > 0 )
      {
          vector<int> idx_ary(num_names);
          vector<char> name_pool(last_byte+1);
         bytes_read     += FLReadInt32Array(&(idx_ary.front()), idx_ary.size());

         char* name = NULL;
         for( ii = 0; ii < idx_ary.size(); ii++ )
         {
            name = &name_pool[ idx_ary[ii] ];
            bytes_read += FLReadString(name, last_byte - idx_ary[ii] + 1);
         } // for ii

         profiler_namepool->Initialize( &(name_pool.front()), &(idx_ary.front()), idx_ary.size(), BASE_SHMINFO );
      } // if last_byte
   } // if profiler
   return bytes_read;
}

/******************************************************************************/

int EVW_WFDataLogFileData::
FlexWrite()
{
   int bytes_written = 0;
   EVf_Section::FlexWrite();	//write the section header
	
   bytes_written += FLWriteInt32(*num_rows);        // writing num_rows to the file
 
   if( *num_rows <= 0 ) return bytes_written;

   EVW_WFCStreamHdlArray* local_row_map = row_map->GetArray();
   tr_assert(local_row_map != NULL);

   // writting the row_map to the file
   int  num_hdls         = 0;
   int ii = 0; 
   for ( ii = 0; ii < *num_rows; ii++) {
      num_hdls = local_row_map[ii].LargestDefined() + 1;
      bytes_written += FLWriteInt32( num_hdls);
	
      if( num_hdls > 0 )
      {
         EVW_WFStreamHdl* strm_hdls = local_row_map[ii].GetArray();
         bytes_written += FLWriteInt32Array((int32*)strm_hdls, num_hdls);
      }
   }

   bytes_written += FLWriteFloat(*display_pos);          // writing display_pos
   bytes_written += FLWriteFloat(*display_res);          // writing display_res

   bytes_written += FLWriteInt32(*dirty);          // writing dirty

   int num_names = patternlv_names->NumNames();
   bytes_written += FLWriteInt32(num_names);          // writing num_names for patternlv

   if( num_names > 0 )
   {
      int last_byte = patternlv_names->LastByte();
      bytes_written += FLWriteInt32( last_byte);       // writing last_byte for patternlv
      if( last_byte > 0 )
      {
         const int* idx_ary = patternlv_names->GetIndexArray();
         bytes_written += FLWriteInt32Array((int32*)idx_ary, num_names);
         char* name_pool = (char*)patternlv_names->GetNameArray();
         for (ii = 0; ii < num_names; ii++) {
            char* name = &name_pool[idx_ary[ii]];
            int name_size = strlen(name);
            bytes_written += FLWriteInt32(name_size); // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)name, name_size);
         }
      } // if last_byte
   } // if patternlv

   num_names = profiler_namepool->NumNames();
   bytes_written += FLWriteInt32(num_names);       // writing num_names for profiler

   if( num_names > 0 )
   {
      int last_byte = profiler_namepool->LastByte();
      bytes_written += FLWriteInt32(last_byte);
      if( last_byte > 0 )
      {
         const int* idx_ary = profiler_namepool->GetIndexArray();
         bytes_written += FLWriteInt32Array((int32*)idx_ary, num_names);
         char* name_pool = (char*)profiler_namepool->GetNameArray();
         for( ii = 0; ii < num_names; ii++ )
         {
            char* name      = &name_pool[ idx_ary[ii] ];
            int   name_size = strlen( name );
            bytes_written += FLWriteInt32(name_size); // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)name, name_size);
         } // for
      } // if last_byte
   } // if profiler

   return bytes_written;
}


/******************************************************************************/

void EVW_WFDataLogFileData::
DebugDump(FILE *file, unsigned int indent) const
{
   row_map->DebugDump(file, indent);
   (void)fprintf(file, "\n");
   fprintf(file, "%sdisplay position = %g, display resolution = %g.\n", 
	   EV_NS(BaseSharedObject::Indent(indent)), *display_pos, *display_res);

   int num_names = patternlv_names->NumNames();
   if (num_names > 0)
      (void)fprintf(file, "%spattern lvs\n", EV_NS(BaseSharedObject::Indent(indent)));
   int ii = 0;
   for (ii = 0; ii < num_names; ii++)
   {
      (void)fprintf(file, "%spattern lv name=%s, id=%d\n", 
		    EV_NS(BaseSharedObject::Indent(indent)),
		    EV_NS(patternlv_names->GetName(ii)), ii);
   }

   num_names = profiler_namepool->NumNames();
   if( num_names > 0 )
      ( void )fprintf( file, "%sprofiler name\n", 
		       EV_NS(BaseSharedObject::Indent( indent )));
   for( ii = 0; ii < num_names; ii++ )
   {
      ( void )fprintf( file, "%sprofiler name=%s, id=%d\n", 
		       EV_NS(BaseSharedObject::Indent( indent )),
		       EV_NS(profiler_namepool->GetName( ii )), ii );
   } // for
}

/******************************************************************************/

const char *EVW_WFDataLogFileData::
Id() const
{
   return "EVW_WFDataLogFileData";
}





//  #       ######   ####     ##     ####    #   #
//  #       #       #    #   #  #   #    #    # #
//  #       #####   #       #    #  #          #
//  #       #       #  ###  ######  #          #
//  #       #       #    #  #    #  #    #     #
//  ######  ######   ####   #    #   ####      #
// Need to declare legacy structures for unloading old cache files.
// DO NOT CHANGE THESE DATA STRUCTURES ( or else ). 75723, 7/8/03 VG


EVW_v40StreamFileData::EVW_v40StreamFileData( EVW_WFCStreamTbl *tbl) :
  EVW_WFStreamFileData( tbl)
{
}

EVW_v40StreamFileData::~EVW_v40StreamFileData()
{
}

// we've determined its a legacy wfdatalog, were going to 
// unpack the data into the legacy structures and convert
// them into the current data structures. 
int EVW_v40StreamFileData::FlexRead()
{
  int bytes_read = 0;
  EVf_Section::FlexRead(); // read flex file section header
 
  int tbl_size = 0;
  bytes_read += FLReadInt32(tbl_size);  // read stream table size

  if (tbl_size <= 0) return bytes_read; 

  //  stream_tbl->PreSize(tbl_size-1); // this is the current stream table
  stream_tbl->PreSize(tbl_size+1); // make room for the header stream well create later
  EVW_WFCStreamPtr* local_stream_tbl = stream_tbl->GetArray();
  tr_assert(local_stream_tbl != NULL);

  EVW_v40EventData *convert_data = NULL; // event collection
  int ee = 0, num_evts = 0;
  for (int ii = 0; ii < tbl_size; ii++)
    {
      bytes_read += FLReadInt32(num_evts);  // read number of events fro this stream

      if (num_evts < 0)  // has no events, we lucked out - no conversion is necessary
	{
	  local_stream_tbl[ii].SetNull();
	  continue;
	}

      // we have events, create a current stream object
      EVW_WFCStream* stream = new(BASE_SHMINFO) EVW_WFCStream(num_evts);
      local_stream_tbl[ii] = *stream; // hook it up to the local stream table

      // go fetch the events from file stored streams 
      if (num_evts > 0) // from legacy structures to current.
	{
	  convert_data = new EVW_v40EventData[num_evts+1];  

	  for (int eindex = 0; eindex < num_evts; eindex++)
	    {
	      bytes_read += FLReadDouble(convert_data[eindex].time);
	      bytes_read += FLReadInt32(convert_data[eindex].my_state_pass.data);
	      bytes_read += FLReadInt32(convert_data[eindex].dscp_index);
	      bytes_read += FLReadInt32(convert_data[eindex].file_index);
	      bytes_read += FLReadInt32(convert_data[eindex].linenumber);
	    }
	}
      
      int usage =0;
      bytes_read += FLReadInt32(usage);  
      if (usage >= 0)
	stream->IncrUsage(usage-1);
      
      int failed = 0;
      bytes_read += FLReadInt32(failed);  
      if (failed)
	stream->SetStreamFail();
      else
	stream->SetStreamPass();
      
      stream->SetSorted();
      
      int color = 0;
      bytes_read += FLReadInt32(color);  
      stream->SetColor((char)color);
      
      // we (kindof) need the declared type of the stream to convert
      // the events, we really dont, but if we have the type we can 
      // assume that the event types will match the stram type,
      // and do a simple conversion instead of figuring out what type
      // the events are based solely on their contents.
      int type = 0;
      bytes_read += FLReadInt32(type);  
      stream->SetType((char)type);
      
      int pgid = 0; 
      bytes_read += FLReadInt32(pgid);  
      EV_Pgid Pgid(pgid);
      stream->SetPgid(Pgid);
      
      EVW_WFStreamHdl hdl;
      bytes_read += FLReadInt32(hdl);  
      stream->SetHandle(hdl);
      
      // legacy data does not contain this, synthesize it.
      // Were going to create the header stream from the 
      // GlobalCycle information later.
      stream->SetHeaderHandle( tbl_size ); // stick the header stream at the end
      
      // legacy data does not contain this, synthesize it.      
      stream->SetRowData(0); // need a better default data...

      // finally do the event conversion, since we have more 
      // information about this stream.
      EVW_WFCEventDataArray &evt_data_ary = stream->GetEventArray();
      (void)evt_data_ary[num_evts-1];
      EVW_WFCEventData* evt_data = evt_data_ary.GetEvents();
      
      // now connect the dots, convert to current structures.	  
      for ( ee=0; ee<num_evts; ee++)
	{
	  if ( type >= 0x01 && type < 0x10 ) // waveform events
	    {
	      // simp conversion
	      evt_data[ee].SetTime( convert_data[ee].GetTime() );
	      evt_data[ee].SetStateType(convert_data[ee].GetStateType());
	      if (convert_data[ee].IsFail() ) 
		evt_data[ee].SetFail();
	      else evt_data[ee].SetPass();
	    }
  	  else if ( type == 0x10 /*EVW_WFCProfiler*/ ) // profiler events
 	    {
	      evt_data[ee].SetTime( convert_data[ee].GetTime() );
	      evt_data[ee].SetStateType(convert_data[ee].GetStateType());
	      if (convert_data[ee].IsFail() ) 
		evt_data[ee].SetFail();
	      else evt_data[ee].SetPass();
	      evt_data[ee].set_dscp( convert_data[ee].get_dscp() );
	      evt_data[ee].set_file( convert_data[ee].get_file() );
	      evt_data[ee].set_line( convert_data[ee].get_line() );
 	    }
 	  // else weve got serious problems...
	}
      delete [] convert_data;
      convert_data = NULL;
    }
  return bytes_read;
}


EVW_v41StreamFileData::EVW_v41StreamFileData( EVW_WFCStreamTbl *tbl) :
  EVW_WFStreamFileData( tbl)
{
}

EVW_v41StreamFileData::~EVW_v41StreamFileData()
{
}

// we've determined its a legacy wfdatalog, were going to 
// unpack the data into the legacy structures and convert
// them into the current data structures. 
int EVW_v41StreamFileData::FlexRead()
{
  int bytes_read = 0;
  EVf_Section::FlexRead(); // read flex file section header
 
  int tbl_size = 0;
  bytes_read += FLReadInt32(tbl_size);  // read stream table size

  if (tbl_size <= 0) return bytes_read; 

  //  stream_tbl->PreSize(tbl_size-1); // this is the current stream table
  stream_tbl->PreSize(tbl_size+1); // make room for the header stream well create later
  EVW_WFCStreamPtr* local_stream_tbl = stream_tbl->GetArray();
  tr_assert(local_stream_tbl != NULL);

  EVW_v41EventData *convert_data = NULL; // event collection
  int ee = 0, num_evts = 0;
  for (int ii = 0; ii < tbl_size; ii++)
    {
      bytes_read += FLReadInt32(num_evts);  // read number of events fro this stream

      if (num_evts < 0)  // has no events, we lucked out - no conversion is necessary
	{
	  local_stream_tbl[ii].SetNull();
	  continue;
	}

      // we have events, create a current stream object
      EVW_WFCStream* stream = new(BASE_SHMINFO) EVW_WFCStream(num_evts);
      local_stream_tbl[ii] = *stream; // hook it up to the local stream table

      // go fetch the events from file stored streams 
      if (num_evts > 0) // from legacy structures to current.
	{
	  convert_data = new EVW_v41EventData[num_evts+1];  

	  // read out the data in legacy form, convert later.
	  for (int eindex = 0; eindex < num_evts; eindex++)
	    {
	      bytes_read += FLReadDouble(convert_data[eindex].time);
	      bytes_read += FLReadInt32(convert_data[eindex].Level_or_State.my_state_pass.data);
	      bytes_read += FLReadInt32(convert_data[eindex].dscp_index);
	      bytes_read += FLReadInt32(convert_data[eindex].file_index);
	      bytes_read += FLReadInt32(convert_data[eindex].linenumber);
	    }

	}
      
      int usage =0;
      bytes_read += FLReadInt32(usage);  
      if (usage >= 0)
	stream->IncrUsage(usage-1);
      
      int failed = 0;
      bytes_read += FLReadInt32(failed);  
      if (failed)
	stream->SetStreamFail();
      else
	stream->SetStreamPass();
      
      stream->SetSorted();
      
      int color = 0;
      bytes_read += FLReadInt32(color);  
      stream->SetColor((char)color);
      
      // we (kindof) need the declared type of the stream to convert
      // the events, we really dont, but if we have the type we can 
      // assume that the event types will match the stram type,
      // and do a simple conversion instead of figuring out what type
      // the events are based solely on their contents.
      int type = 0;
      bytes_read += FLReadInt32(type);  
      stream->SetType((char)type);
      
      int pgid = 0; 
      bytes_read += FLReadInt32(pgid);  
      EV_Pgid Pgid(pgid);
      stream->SetPgid(Pgid);
      
      EVW_WFStreamHdl hdl;
      bytes_read += FLReadInt32(hdl);  
      stream->SetHandle(hdl);
      
      // legacy data does not contain this, synthesize it.
      // Were going to create the header stream from the 
      // GlobalCycle information later.
      stream->SetHeaderHandle( tbl_size ); // stick the header stream at the end
      
      // legacy data does not contain this, synthesize it.      
      stream->SetRowData(0); // need a better default data...

      // finally do the event conversion, since we have more 
      // information about this stream.
      EVW_WFCEventDataArray &evt_data_ary = stream->GetEventArray();
      (void)evt_data_ary[num_evts-1];
      EVW_WFCEventData* evt_data = evt_data_ary.GetEvents();

      // now connect the dots, convert to current structures.	  
      for ( ee=0; ee<num_evts; ee++)
	{
	  if ( type >= 0x01 && type < 0x10 ) // waveform events
	    {
	      // simp conversion
	      evt_data[ee].SetTime( convert_data[ee].GetTime() );
	      evt_data[ee].SetStateType(convert_data[ee].GetStateType());
	      if (convert_data[ee].IsFail() ) 
		evt_data[ee].SetFail();
	      else evt_data[ee].SetPass();
	    }
  	  else if ( type == 0x10 /*EVW_WFCProfiler*/ ) // profiler events
 	    {
	      evt_data[ee].SetTime( convert_data[ee].GetTime() );
	      evt_data[ee].SetStateType(convert_data[ee].GetStateType());
	      if (convert_data[ee].IsFail() ) 
		evt_data[ee].SetFail();
	      else evt_data[ee].SetPass();
	      evt_data[ee].set_dscp( convert_data[ee].get_dscp() );
	      evt_data[ee].set_file( convert_data[ee].get_file() );
	      evt_data[ee].set_line( convert_data[ee].get_line() );
 	    }
  	  else if ( type == 0x20 /*EVW_WFCAnalogWaveform*/ ) // scope events
 	    {
	      evt_data[ee].SetTime( convert_data[ee].GetTime() );
	      evt_data[ee].SetLevel( convert_data[ee].GetLevel() );
 	    }
 	  // else weve got serious problems...
	}
      delete [] convert_data;
      convert_data = NULL;
    }
  return bytes_read;
}



/******************************************************************************/

EVW_v42StreamFileData::EVW_v42StreamFileData( EVW_WFCStreamTbl *tbl) :
  EVW_WFStreamFileData( tbl)
{
}

EVW_v42StreamFileData::~EVW_v42StreamFileData()
{
}

int EVW_v42StreamFileData::FlexRead()
{
   int bytes_read = 0;
   EVf_Section::FlexRead();                     // read flex file section header

   int tbl_size = 0;
   bytes_read += FLReadInt32(tbl_size);  // read stream table size
 
   if (tbl_size <= 0) return bytes_read;

   stream_tbl->PreSize(tbl_size-1);
   EVW_WFCStreamPtr* local_stream_tbl = stream_tbl->GetArray();
   tr_assert(local_stream_tbl != NULL);

   int num_evts = 0;
   for (int ii = 0; ii < tbl_size; ii++) {
      bytes_read += FLReadInt32(num_evts);  // read number of events

      if (num_evts < 0) {
         local_stream_tbl[ii].SetNull();
         continue;
      }

      EVW_WFCStream* stream = new(BASE_SHMINFO) EVW_WFCStream(num_evts);
      local_stream_tbl[ii] = *stream;
      EVW_WFCEventData* evt_data = NULL;
      EVW_v42EventData* convert_data = NULL;

      if (num_evts > 0) {
         EVW_WFCEventDataArray &evt_data_ary = stream->GetEventArray();
         (void)evt_data_ary[num_evts-1];
         evt_data = evt_data_ary.GetEvents();
         convert_data = new EVW_v42EventData[num_evts];
         if (convert_data) {
             bytes_read += FLReadInt8Array((int8*)convert_data, num_evts * sizeof(EVW_v42EventData));
         }
      }

      int usage =0;
      bytes_read += FLReadInt32(usage);  
      if (usage >= 0)
         stream->IncrUsage(usage-1);

      int failed = 0;
      bytes_read += FLReadInt32(failed);  
      if (failed)
         stream->SetStreamFail();
      else
         stream->SetStreamPass();

      stream->SetSorted();

      int color = 0;
      bytes_read += FLReadInt32(color);  
      stream->SetColor((char)color);

      int type = 0;
      bytes_read += FLReadInt32(type);  
      stream->SetType((char)type);

        for (int ee = 0; ee < num_evts; ee++)
        {
            // now that we know the type, we can convert the data
            switch (type)
            {
            case EVW_WFCDrive:
            case EVW_WFCCompare:
            case EVW_WFCResponse:
            case EVW_WFCExpect:
            case EVW_WFCProfiler:
                 evt_data[ee].SetTime( convert_data[ee].GetTime());
                 evt_data[ee].SetStateType(convert_data[ee].GetStateType());
                 if (convert_data[ee].IsFail() ) 
                   evt_data[ee].SetFail();
                 else evt_data[ee].SetPass();
                 evt_data[ee].set_dscp( convert_data[ee].get_dscp());
                 evt_data[ee].set_file( convert_data[ee].get_file());
                 evt_data[ee].set_line( convert_data[ee].get_line());
                break;
            case EVW_WFCAnalogWaveform:
                 evt_data[ee].SetTime( convert_data[ee].GetTime());
                 evt_data[ee].SetLevel( convert_data[ee].GetLevel() );
                break;
            case EVW_WFCHeader:
                evt_data[ee].SetTime( convert_data[ee].GetTime());

                if (convert_data[ee].IsHeaderFail() ) 
                   evt_data[ee].SetHeaderFail();
                else evt_data[ee].SetHeaderPass();

                evt_data[ee].SetTrigger (convert_data[ee].IsTrigger());
                evt_data[ee].SetCycleCount (convert_data[ee].GetCycleCount());
                evt_data[ee].SetPeriod (convert_data[ee].GetPeriod());
                evt_data[ee].SetLVId(convert_data[ee].GetLVId(EVW_WF_DPM), EVW_WF_DPM);
                evt_data[ee].SetLVId(convert_data[ee].GetLVId(EVW_WF_CPM), EVW_WF_CPM);
                evt_data[ee].SetOffset(convert_data[ee].GetOffset(EVW_WF_DPM), EVW_WF_DPM);
                evt_data[ee].SetOffset(convert_data[ee].GetOffset(EVW_WF_CPM), EVW_WF_CPM);
                break;
            }
        }
        if (convert_data)
            delete [] convert_data;
        convert_data = NULL;

      int pgid = 0; 
      bytes_read += FLReadInt32(pgid);  
      EV_Pgid Pgid(pgid);
      stream->SetPgid(Pgid);

      EVW_WFStreamHdl hdl;
      bytes_read += FLReadInt32((int32&)hdl);  
      stream->SetHandle(hdl);

      bytes_read += FLReadInt32((int32&)hdl);  
      stream->SetHeaderHandle(hdl);

      unsigned32 row_data;
      bytes_read += FLReadInt32((int32&)row_data);
      stream->SetRowData(row_data);
   }

   return bytes_read;
}




// Val's custom header reconstructor
EVW_LGlobalCycleFileData::
EVW_LGlobalCycleFileData( EVW_WFCStreamTbl* tbl )
  : EVf_Section(EVf_GlobalCycleData_ID, EVf_WriteNormal), stream_tbl(tbl)
{
}

EVW_LGlobalCycleFileData::
~EVW_LGlobalCycleFileData()
{
  stream_tbl = NULL;
}

//
// convert legacy global header information into a header stream
//
int EVW_LGlobalCycleFileData::FlexRead() // and convert...
{
  int bytes_read = 0;
  EVf_Section::FlexRead(); // read flex file section header

  int index = 0;
  int num_cycles=0;
  bytes_read += FLReadInt32(num_cycles);  //read num of global cycles

  if (num_cycles <= 0) return bytes_read;

  EVW_LGlobalCycleData* global_cycle_data = new EVW_LGlobalCycleData[num_cycles+1];
  
  for( index = 0; index < num_cycles; index++ ) // unpack cycles
    {

      for (int cindex = 0; cindex < num_cycles; cindex++)
	    {
	      bytes_read += FLReadDouble(global_cycle_data[cindex].period);
	      bytes_read += FLReadInt32(global_cycle_data[cindex].cycle_data.data);
	      bytes_read += FLReadInt32((int32&)global_cycle_data[cindex].cycle_count);
	      bytes_read += FLReadInt32(global_cycle_data[cindex].lv_nameid[0]);
	      bytes_read += FLReadInt32(global_cycle_data[cindex].lv_nameid[1]);
	      bytes_read += FLReadInt32(global_cycle_data[cindex].offset[0]);
	      bytes_read += FLReadInt32(global_cycle_data[cindex].offset[1]);
	      bytes_read += FLReadInt32(global_cycle_data[cindex].x_address);
	      bytes_read += FLReadInt32(global_cycle_data[cindex].y_address);
	      bytes_read += FLReadInt32(global_cycle_data[cindex].scan_bit);
	    }
    }

  // make the header stream
  EVW_WFCStreamPtr* local_stream_tbl = stream_tbl->GetArray();
  EVW_WFCStream* stream = new(BASE_SHMINFO) EVW_WFCStream(num_cycles);
  int last1 = stream_tbl->LargestDefined() + 1; 
  local_stream_tbl[last1] = *stream; //add it to the existing stream table

  // get the event array out of the stream
  EVW_WFCEventDataArray &evt_data_ary = stream->GetEventArray();
  (void)evt_data_ary[num_cycles-1];
  EVW_WFCEventData* header_data = evt_data_ary.GetEvents();

  // setup common stream attributes...
  stream->IncrUsage(1);
  stream->SetStreamPass();
  stream->SetSorted();
  stream->SetColor(0);
  stream->SetType(0x40 /*EVW_WFCHeader*/ );  
  stream->SetPgid(0); // for segment 0 ??
  stream->SetHandle(last1);
  stream->SetHeaderHandle(last1); // reference me?
  stream->SetRowData(0); // need a better default data...

  double cumm_time = 0.0;

  // fill in the header stream, feel the joy.
  for( index = 0; index < num_cycles; index++ ) // unpack cycles
    {      
      header_data[index].SetTime ( cumm_time ); // cumm time - is this the right way??? 
      cumm_time += global_cycle_data[index].GetPeriod(); // crank it up

      header_data[index].SetPeriod ( global_cycle_data[index].GetPeriod() ); // period
      
      if (global_cycle_data[index].GetActivePattern() == EVW_L_ACTIVE_PATTERN ) // active pattern
	header_data[index].SetActivePattern ( EVW_WF_ACTIVE_PATTERN );  
      else if (global_cycle_data[index].GetActivePattern() == EVW_L_DPM )
	header_data[index].SetActivePattern ( EVW_WF_DPM ); 
      else if (global_cycle_data[index].GetActivePattern() == EVW_L_CPM )
	header_data[index].SetActivePattern ( EVW_WF_CPM ); 
      else  
	header_data[index].SetActivePattern ( EVW_WF_DPM ); // bad input APG or other, replace with DPM

      if ( global_cycle_data[index].IsFail() ) header_data[index].SetHeaderFail(); // pass
      else header_data[index].SetHeaderPass();

      header_data[index].SetTrigger ( global_cycle_data[index].IsTrigger() ); // trigger 

      header_data[index].SetCycleCount ( global_cycle_data[index].GetCycleCount() ); // cycle count

      header_data[index].SetLVId( global_cycle_data[index].GetLVId(EVW_L_CPM), EVW_WF_CPM );  // lv_nameid
      header_data[index].SetLVId( global_cycle_data[index].GetLVId(EVW_L_DPM), EVW_WF_DPM );
      header_data[index].SetLVId( global_cycle_data[index].GetLVId(EVW_L_ACTIVE_PATTERN), EVW_WF_ACTIVE_PATTERN );

      header_data[index].SetOffset ( global_cycle_data[index].GetOffset(EVW_L_CPM), EVW_WF_CPM );  // offset
      header_data[index].SetOffset ( global_cycle_data[index].GetOffset(EVW_L_DPM), EVW_WF_DPM );
      header_data[index].SetOffset ( global_cycle_data[index].GetOffset(EVW_L_ACTIVE_PATTERN),EVW_WF_ACTIVE_PATTERN );

      header_data[index].SetScanBit(global_cycle_data[index].GetScanBit() ); // scan bit

      header_data[index].SetAction_Wire(0);
      header_data[index].SetAction_Init(0);
    }
  
  delete [] global_cycle_data;
  global_cycle_data = NULL;
  return bytes_read;
}


/******************************************************************************/

void EVW_LGlobalCycleFileData::
DebugDump(FILE *file, unsigned int ) const
{
  (void)fprintf(file, "EVW_LGlobalCycleFileData::DebugDump()\n");
}

/******************************************************************************/

const char *EVW_LGlobalCycleFileData::
Id() const
{
  return "EVW_LGlobalCycleFileData";
}


EVW_v40EventData::EVW_v40EventData() 
  : time( 0 )
{
  my_state_pass.parts.state_type = 0x7FFFFFFF;
  my_state_pass.parts.pass = 0;
  dscp_index = -1;
  file_index = -1;
  linenumber = -1; 
}

EVW_v40EventData::EVW_v40EventData(short s, double t)
  : time( t )
{
  my_state_pass.parts.state_type = s;
}

EVW_v40EventData::EVW_v40EventData(const EVW_v40EventData &other) 
  : time( other.time )
{
  my_state_pass.parts.state_type = 0x7FFFFFFF;
  my_state_pass.parts.pass = 0;
}


EVW_v41EventData::EVW_v41EventData() 
  : time( 0 )
{
   Level_or_State.my_state_pass.parts.state_type = 0x7FFFFFFF;
   Level_or_State.my_state_pass.parts.pass       = 0;
}

EVW_v41EventData::EVW_v41EventData(short s, double t)
  : time( t )
{
   Level_or_State.my_state_pass.parts.state_type = s;
}

EVW_v41EventData::EVW_v41EventData(const EVW_v41EventData &other) 
  : time( other.time )
{
   Level_or_State.my_state_pass.parts.state_type = 0x7FFFFFFF;
   Level_or_State.my_state_pass.parts.pass = 0;
}

EVW_v42EventData::EVW_v42EventData() 
  : time( 0 )
{
}

EVW_LGlobalCycleData::EVW_LGlobalCycleData(double per, 
					   boolean pass_mode, 
					   boolean start_trigger, 
					   EVW_LPatternType active, 
					   int  , 
					   int  ,
					   int  ,
					   int  , 
					   int  ,
					   int  ,
					   int xaddress,
					   int yaddress )
  : period  (per),
    cycle_count(0XFFFFFFFF),
    x_address(xaddress ),
    y_address(yaddress),
    scan_bit(-1)
{
    cycle_data.parts.unused = 0;
    cycle_data.parts.active_pattern = active;
    cycle_data.parts.pass = pass_mode;
    cycle_data.parts.not_a_trigger = start_trigger;

    lv_nameid[EVW_L_ACTIVE_PATTERN] = -1;
    lv_nameid[EVW_L_APG] = -1;
    lv_nameid[EVW_L_DPM] = -1;
    lv_nameid[EVW_L_CPM] = -1;
    offset[EVW_L_ACTIVE_PATTERN] = -1;
    offset[EVW_L_APG] = -1;
    offset[EVW_L_DPM] = -1;
    offset[EVW_L_CPM] = -1;
}












