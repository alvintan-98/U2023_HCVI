//
// Copyright (C) LTX Corporation, Westwood, NA 2005
//               ALL RIGHTS RESERVED
//
// Module: queues.hxx
//
// Description: Background Cadence Queue Classes
//
// History:
//    04-14-2005  bji   Initial version
//

#ifndef BGC_QUEUES_HXX
#define BGC_QUEUES_HXX

#include <pthread.h>
#include <mtplib/tc_wrappers.hxx>
#include "include/intp.h"
#include <list>
#include <queue>

#define MAX_CADENCE_TASK_ID   2147483647    /* 0x7fffffff */
#define MAX_SITES     16

class BinTaskSetup;
class BinTaskData;
class BinTask;
#ifdef UNUSED_CADENCE
class CadenceTask;
#endif // UNUSED_CADENCE

/* Structure for command header for background command queue */
/* NOTE:  There is code that indexes into this struct with literal
 *  numbers in mtplib/queues.cxx
 */
typedef struct queue_cmd_hdr
    {
    LWORD command;
    LWORD sites;
    LWORD mem_req_size;
    LWORD max_site;    
    } QUEUE_CMD_HDR;



typedef std::list<void*> SubTaskList;
#ifdef UNUSED_CADENCE
typedef std::list<CadenceTask*> CadenceTaskList;

//------------------------------------------------------------------------
//
// CadenceTask - Background Cadence Queue Element
//
//               This object contains all "task" related routines/data
//               and provides routines to query the various aspects of the
//               task state.
//
//------------------------------------------------------------------------

class CadenceTask
{
 public:

  CadenceTask(int task_id, void* data_ptr);  // data_ptr will be dealloc'd with "free()".
  CadenceTask(int task_id, LWORD task_code, LWORD active_sites, LWORD data_len, LWORD max_sites, void* data_ptr);
  ~CadenceTask();

  int getId() { return(id); }                          // Query the CadenceTask Id

  LWORD getActiveSites() { return(activeSites); }        // Query the activeSite mask
  LWORD getFinishedSites() { return(finishedSites); }    // Query the finishedSites mask
  LWORD getWorkingSites() { return(workingSites); }      // Query the workingSites mask

  void* getData() { return(data); }
  void* getTaskData() { return(task_data); } // Query the task specific data
  LWORD getTaskDataLength() { return(task_data_len); } 

  // Setting the task data manually will free any command data and will automatically
  // free the data on object destruction unless the free_task_data state is set FALSE.
  void setTaskData(void* dat) { 
                                task_data = dat; 
                                free_task_data = TRUE;
                                if(data) 
                                  { 
                                    free(data); 
                                    data = NULL; 
                                  } 
                              }
  void setFreeTaskData(BOOL state=TRUE) { free_task_data = state; }

  void  setTaskCode(LWORD new_code) { task_code = new_code; }               
  LWORD getTaskCode() { return(task_code); }            

  SubTaskList* getDlogPtr(int site) { return((SubTaskList*)dlog_ptrs[site]); }

  
  BinTask* getBinTask() { return(bin_task); }

  void markSiteWorking(int site) { workingSites |= (1 << (site-1)); }    
  void markSiteFinished(int site) {  finishedSites |= (1 << (site-1)); } 
  void markFinished() { finishedSites = workingSites = activeSites; }              

  void setBinned(boolean state=TRUE)     { binned = state;      }
  void setDatalogged(boolean state=TRUE) { datalogged = state;  }
  void setUnlinked(boolean state=TRUE)   { unlinked = state;    }

  EvxTestInfo* getTestInfo() { return(test_info); }
  void setTestInfo(EvxTestInfo* tinfo) { test_info = tinfo; }


  int maxDlogListSize() { return max_dlog_list_size; }

  // Utilities

  boolean isAvailable()  { return(workingSites != activeSites); }
  boolean isBinned()     { return(binned); }
  boolean isDatalogged() { return(datalogged); }
  boolean isFinished()   { return(finishedSites == activeSites); }  
  boolean isSiteActive(int site)   { return((activeSites & (1 << (site-1)))); }
  boolean isSiteWorking(int site)  { return(!isSiteFinished(site) && (workingSites & (1 << (site-1)))); }
  boolean isSiteFinished(int site) { return(finishedSites & (1 << (site-1))); }
  boolean isTaskPending() { return(isDatalogged() || isBinned()); }
  boolean isUnlinked()    { return(unlinked); }
  boolean isWorking()     { return(!isFinished() && workingSites); }

 private:
  int id;                                // unique task identifier
  LWORD  task_code;                      // task specific code in 'data'

  LWORD  activeSites;                    // mask of active sites in 'data' which require work
  LWORD  workingSites;                   // mask of sites currently being worked on
  LWORD  finishedSites;                  // mask of completed sites
  LWORD  max_sites;                      // number of highest site index used.
    
  LWORD  task_data_len;                  // Length of the task specific data

  void* task_data;                       // Pointer to task specific data
 
  void* data;                             // Pointer to previously allocated data buffer
                                          // 
                                          // Format:
                                          //      LWORD task_opcode                   
                                          //      LWORD active_site_bitmask   
                                          //      LWORD task_data_length
                                          //      LWORD max site number
                                          //      <task specific data>
                                          //                        

  void* dlog_ptrs[MAX_SITES+1];          // index 0 is set to void* data for unlinked tasks.
                                         // All other induces contain pointers to pointer lists.
                                         // Data pointer lists are indexed by site.

  BinTask* bin_task;                     // ptr to task holding bin execution requests 

  boolean binned;                         // Indicates binned data available  
  boolean datalogged;                     // Indicates dlog data available  
  boolean unlinked;                       // Indicates whether the task has been unlinked

  boolean free_task_data;

  int max_dlog_list_size;                // Length of the longest dlog ptr list

  EvxTestInfo* test_info;                // Cached enVision test info at task creation
 
  void init();                           // Common contructor method
                                         // (Should only be called from the contructors!)
};
#endif // UNUSED_CADENCE


//---------------------------------------------------------------------
//
// BinTaskSetup - Contains all setup information for a bin event. These
//                objects are linked to the BinTask list at index 0, and
//                define the bin information for each individual test_value.
//
//                NOTE: These objects should only be created via the 
//                     CadenceTask::setupBinData() interface!
//---------------------------------------------------------------------

class BinTaskSetup
{
 public:
  int nPins;
  int nBins;

  DATA_PTR bin_strs;
 
  BinTaskSetup(int npins, int nbins);
  ~BinTaskSetup();

  int getNumBins() { return(nBins); }
  int getNumPins() { return(nPins); }

  char* getBinStr(int num) { return((char *)(uintptr_t)bin_strs.lptr[num]); } // quick fix. Will be under UNUSED_CADENCE macro
};


//---------------------------------------------------------------------
//
// BinTaskData - Encapsulates all data required for an execute_bin event
//               for a single site. Requires a valid BinTaskSetup pointer.
//
//               NOTE: These objects should only be created via the 
//                     CadenceTask::addBinData() interface!
//---------------------------------------------------------------------

class BinTaskData
{
 public:   
  BinTaskData(int npins);
  ~BinTaskData();
  
  int getNumPins() { return(nPins); }

  void setMask(int pin, LWORD mask);

 private:
  int nPins;
  LWORD* data_array;
};

//---------------------------------------------------------------------
//
// BinTask - Elements in the BinTaskQueue defining a bin event.
//
//               NOTE: These objects should only be created via the 
//                     CadenceTask object's bin interfaces!
//---------------------------------------------------------------------

class BinTask
{
 public:
  BinTask();
  ~BinTask();

  boolean isFinished() { return(finished); }
  void markFinished(boolean state=TRUE) { finished = state; }

  SubTaskList* getBinList(int site) { return(bin_list[site]); }
  void setBinList(int site, SubTaskList* list) { if((site >= 0) && (site <= MAX_SITES)) 
                                                   bin_list[site] = list; };

  int getBinListSize(int site) { return(bin_list_size[site]); }

  int getMaxBinListSize();
  void setBinListSize(int site, int size) { bin_list_size[site] = size; }

 private:
  SubTaskList* bin_list[MAX_SITES+1];
  int bin_list_size[MAX_SITES+1];
  boolean finished;
};


//---------------------------------------------------------------------
//
// Background Cadence Queue Utilities
//
//---------------------------------------------------------------------

void resetBackgroundDatalog();     // Resets dlog fields after a run completes.

#endif // BGC_QUEUES_HXX
