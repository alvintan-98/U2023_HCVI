//
// Copyright (C) LTX Corporation, Westwood, NA 2005
//               ALL RIGHTS RESERVED
//
// Module: queues.cxx
//
// Description: Background Cadence Queue Implementations
//
// History:
//    04-14-2005  bji   Initial version
//

#include <mtplib/queues.hxx>
#include <rtm.hxx>
#include "DLMid.hxx"

//------------------------------------------------------------------------------

// Uncomment these to debug the queue mechanism in dataviewer (stdout)
// #define DEBUG_BGC_QUEUES_BINNING
// #define DEBUG_BGC_QUEUES_TASKS

//------------------------------------------------------------------------------

extern boolean evtc_is_resetting;

#define QUEUE_TIMEOUT	1.0		// 5 second timeout on condition flags

#ifdef UNUSED_CADENCE
//----CadenceTask---------------------------------------------------------------

CadenceTask::CadenceTask(int task_id, void* data_ptr)
{
  QUEUE_CMD_HDR* cmd_hdr = (QUEUE_CMD_HDR*)data_ptr;

  id = task_id;
  data = data_ptr; 
  bin_task = NULL;

  if(data)
    {
      // Parse the header info out of the data

      task_code = cmd_hdr->command;            // data_ptr[0] expected to be LWORD task_code
      activeSites = cmd_hdr->sites;            // data_ptr[1] expected to be LWORD active site mask
      task_data_len = cmd_hdr->mem_req_size;   // data_ptr[2] expected to be LWORD task data length
      max_sites = cmd_hdr->max_site;           // data_ptr[3] is LWORD max_sites
      task_data = (LWORD*)data + (sizeof (QUEUE_CMD_HDR)/sizeof(LWORD));
      dlog_ptrs[0] = data;
    }
  else
    {
      // Set default values

      task_code = 0;
      activeSites = 1; // Site 1 default!
      task_data_len = 0;
      task_data = NULL;
      dlog_ptrs[0] = NULL;
    }

  init();

}

CadenceTask::CadenceTask(int task_id, LWORD tcode, LWORD active_sites, LWORD data_len, LWORD max_sites, void* data_ptr)
{
  id = task_id;
  data = data_ptr;
  dlog_ptrs[0] = data;

  bin_task = NULL;

  task_code = tcode;   
  activeSites = active_sites;    
  task_data_len = data_len;
  
  init();
}

CadenceTask::~CadenceTask()
{
  SubTaskList::iterator iter;
  SubTaskList* my_list;

  // Frees the following:
  //   1. Preallocated "data" used to create task
  //   2. Preallocated "dlog" data ptrs, populated with setDlogPtr().

  // Does NOT free the following
  //   1. The bin_task, which is handled by the bin queue with "delete"
  //      (unless this task was not binned at all!!!!)

  if(data)
    free(data);

  if(free_task_data && task_data)
    free(task_data);

  if(test_info)
    delete test_info;

  // Note: There is no need to delete the dlog_ptr list elements, since the list
  // destructors will do this for us!

  // Assumes that all data was allocated with malloc or equivalent.
  int i;
  for(i = 1 ; i <= MAX_SITES ; i++)
    {
      if(dlog_ptrs[i])
        {
          my_list = (SubTaskList*)dlog_ptrs[i];

          if(my_list->size() > 0)
            {
              for(iter = my_list->begin(); iter != my_list->end(); iter++)
                {                       
                  if(*iter != NULL)
                    {
                      free(*iter); // Free the allocated data
                    }                                  
                }
            }

          delete my_list;
        }
    }
}

// Initialization common to all contructors. Only constructors should call this!
void CadenceTask::init()
{
  // NULL the dlog data site ptrs
  int i;
  for(i = 1 ; i < (MAX_SITES+1) ; i++)
    {
      dlog_ptrs[i] = NULL;
    }

  // Create a new,empty binTask
  // This needs to be allocated here always because the foreground may perform 
  // binning before adding the task to the queue for the dlog portion.
  if(!bin_task)
    bin_task = new BinTask;

  // Default values...
  workingSites = 0;
  finishedSites = 0;  
  binned = FALSE;
  datalogged = FALSE;
  unlinked = FALSE;

  test_info = NULL;
  free_task_data = FALSE;
  max_dlog_list_size = 0;
}
#endif // UNUSED_CADENCE

//---BinTask---------------------------------------------------------------

BinTask::BinTask()
{
  finished = 0; 

  memset(bin_list, 0, (sizeof(SubTaskList*) * (MAX_SITES+1)));
  memset(bin_list_size, 0, (sizeof(int)*(MAX_SITES+1)));
}

BinTask::~BinTask()
{
  // Don't bother if there are no lists...
  if(!getMaxBinListSize())
    return;

  SubTaskList::iterator iter;
  BinTaskData* data;
  BinTaskSetup* setup;
  int site;

  // Delete the allocated list memory (and lists themselves).
  for(site = 0; site <= MAX_SITES; site++)
    {
      if(bin_list[site])
        {
          if(bin_list[site]->size() > 0)
            {
              for(iter = bin_list[site]->begin(); iter != bin_list[site]->end(); iter++)
                {   
                  // Site 0 is reserved for the BinTaskSetup object list.
                  if(site == 0)
                    {
                      setup = (BinTaskSetup*)*iter;
                      if(setup != NULL)
                        {
                          delete setup; // Free the allocated data
                        }        
                    }
                  else // Must be a BinTaskData list.
                    {
                      data = (BinTaskData*)*iter;
                      if(data != NULL)
                        {
                          delete data; // Free the allocated data
                        }        
                    }                          
                }
            }
          
          delete bin_list[site];
        }      
    }
}

int BinTask::getMaxBinListSize()
{
  int i,size;
  int max = 0;
  
  for(i=0 ; i <= MAX_SITES ; i++)
    {
      size = getBinListSize(i);

      if(size > max)
        max = size;
    }

  return(max);
}

//---BinTaskSetup---------------------------------------------------------------

BinTaskSetup::BinTaskSetup(int npins, int nbins)
{
#ifdef M64BIT_CADENCE_CODE
  int i;

  nPins = npins; 
  nBins = nbins;

  bin_strs.lptr = (LWORD*)new char*[nbins+1];

  // Init all pointers to NULL
  for(i=nBins ; i > 0 ; i--)
    bin_strs.lptr[i] = (LWORD)NULL;
#endif // M64BIT_CADENCE_CODE
}

BinTaskSetup::~BinTaskSetup() 
{
#ifdef M64BIT_CADENCE_CODE
  int i;

  if(bin_strs.lptr)
    {
      // Free each bin string...
      for(i=nBins ; i > 0 ; i--)
        {
          if((char*)bin_strs.lptr[i])
            free((char*)bin_strs.lptr[i]);
        }

      // Free the allocated bin ptr array
      delete [] bin_strs.lptr; 
    }
#endif // M64BIT_CADENCE_CODE
}

//---BinTaskData---------------------------------------------------------------

BinTaskData::BinTaskData(int npins)
{
  nPins = npins; 

  data_array = (LWORD*)calloc(nPins, sizeof(LWORD));
}

BinTaskData::~BinTaskData() 
{ 
  if(data_array) 
    free(data_array); 
}


//------------------------------------------------------------------------------
#include <time.h>
#include <sys/time.h>
#include <math.h>

void resetBackgroundDatalog()
{
  evx_reset_datalog();
}

