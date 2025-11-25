//
// Copyright (C) LTX Corporation 2013
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: SyncPointsPerfTest.cpp
// Created: Jul 30, 2013
// Description:
//
#include <unistd.h>
#include <unit_test/LtxSutMacros.h>
#include <NewFlow.hxx>
#include <UTL_MidData.h>

#include <iostream>
#include <stdio.h>

#include <dlfcn.h>

static double start_t, stop_t;

double getTime()
{
  struct timeval value;
  double ret = 0.0;
  if (gettimeofday(&value, NULL) == 0)
      ret = ((double)value.tv_sec + ((double)value.tv_usec * 1e-6));
  return ret;
}


static void START_TIMER() { 
  start_t = getTime();  
} 

static void STOP_TIMER() { 
  stop_t = getTime();
} 

static double ELAPSE_TIME(const char *str, int numLoops) { 
  double elapsedTime;
  elapsedTime = stop_t - start_t;

  printf("Total elapsed time for %d runs of %s is %lf Sec, %lf Sec each \n", 
         numLoops, str, elapsedTime, elapsedTime/numLoops); 
  printf("Start time was %lf Sec, Stop time was %lf Sec\n", start_t, stop_t);

  return elapsedTime;
} 

TEST(Performance)
{
  // First execute the forty node subflow without any sync points
  EVO_SharedSubFlow *sharedFortyFlow = (EVO_SharedSubFlow *)TR_FindSymbol("FortyNodeSubFlow",EV_SHARED_SUBFLOW);

  // We are having intermittent issues where the subflow is not found
  // For now just don't do anything if we have NULL pointers
  EVO_SubFlow *fortyFlow = NULL;
  if (sharedFortyFlow != NULL)
    fortyFlow = sharedFortyFlow->GetFirstSubFlow();

  if (sharedFortyFlow == NULL  ||  fortyFlow == NULL)
    cout << "\n\nCan't run performance tests because the subflow is NULL" << endl;
  else {

    // Times when I ran this in my build (which was on the 20130729 UDIG baseline)
    // running on mil-vsweng11, 0.001024 Sec per run, and it is the same time in another
    // build that does not have these sync point updates.
    START_TIMER();
    for (int i = 0; i < 20; i++)
      fortyFlow->Execute();
    STOP_TIMER();
    ELAPSE_TIME("Execute FortyFlowNoSync: ", 20);
    
    // Now delete that flow so we can load in the one with the sync points
    sharedFortyFlow->DestroySubFlow();
    UTLoadEvoFile("FortyNodeSubFlowForSyncTest.uno");

    sharedFortyFlow = (EVO_SharedSubFlow *)TR_FindSymbol("FortyNodeSubFlow",EV_SHARED_SUBFLOW);
    fortyFlow = NULL;
    if (sharedFortyFlow != NULL)
      fortyFlow = sharedFortyFlow->GetFirstSubFlow();

    if (sharedFortyFlow == NULL  ||  fortyFlow == NULL)
      cout << "\n\nCan't run 2nd set of performance tests because the subflow is NULL" << endl;
    else {
      // Times when I ran this was 0.001002 Sec -- performance is good.
      START_TIMER();
      for (int i = 0; i < 20; i++)
        fortyFlow->Execute();
      STOP_TIMER();
      ELAPSE_TIME("Execute FortyFlowWithSync: ", 20);
    }


	if (sharedFortyFlow)
      sharedFortyFlow->DestroySubFlow();
  }
}


//-----------------------------------------------------------------------------
bool LoadMyUnso()
{
  // I need to set this so that my error checking in
  // EVO_SharedSubFlow::AddFlowNodeConnection thinks it is being called from
  // ObjectProcessor so that I can test the load time versions of the circularity
  // error 
  extern int ev_i_am_object_mgr;
  ev_i_am_object_mgr = 1;

  // load my .un.so
  const char *unso = "./libSyncPoints.un.so";
  bool dlstat = true;
  if (access(unso, F_OK) == 0) {
    void *dlOpenPtr1 = dlopen(unso, RTLD_NOW);
    if (dlOpenPtr1 == NULL) {
      cout << "FAILED: dlopen(" << unso << ", RTLD_NOW): " << dlerror() << endl;
      dlstat = false;
    }
  }
  else {
    cout << "FAILED: access(" << unso << ", F_OK)" << endl;
    dlstat = false;
  }

  if (dlstat)
    return UTL_MidData::InstallTableIntoSharedMemory();

  return dlstat;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("FortyNodeNoSync.uno", LoadMyUnso);
