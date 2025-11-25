//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: SubmitEtic.cxx
// Created: Nov 21, 1994
// Description:
// History:
//    09-03-97  vas  Revised SubmitEtic parameter to eliminate compiler warning (SPR LTXtr12897)
//

#ifndef TPA

#include <etic/SubmitEtic.hxx>

#include <TestProg.hxx>

int EVe_SubmitEtic::NumOfEtics = 0;
EVe_SubmitEtic* EVe_SubmitEtic::ListOfEtics[512]
   = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,

       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,

       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,

       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,

       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,

       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    };

EVe_SubmitEtic::
EVe_SubmitEtic(const char* name, const EV_TriggerSet*& set)
  : Name(name),
    TriggerSet(set)
{
    ListOfEtics[NumOfEtics++] = this; 
}

EVe_SubmitEtic::
~EVe_SubmitEtic()
{
}

extern "C"
{
  static int Compare(const void* e1, const void* e2)
  {
    EVe_SubmitEtic *E1 = (EVe_SubmitEtic*)(e1); 
    EVe_SubmitEtic *E2 = (EVe_SubmitEtic*)(e2); 
    return strcmp(E1->GetName(), E2->GetName());
  }
}

   void EVe_SubmitEtic::
   SubmitAllEtics()
   {
			// First sort the array so that a sorted array will be
			// presented to the user after these submissions take
			// place. 
   qsort(ListOfEtics,
         NumOfEtics,
	  sizeof(EVe_SubmitEtic*),
	  Compare);

    int curtp_index = 0; 
    for (int ii = 0; ii < NumOfEtics; ii++)
    {
			// do something here with ListOfEtics.
			// Assume that the list in EV_CURTP is sorted, so we can
			// scan through the list there and find a place to
			// insert this one, or just ignore it.
	const EV_TriggerSet *ts	= EV_CURTP->GetEticTriggerSet(curtp_index);
	if (ts != NULL)
	{
	    int check = strcmp(ListOfEtics[ii]->GetName(), ts->GetName());
			// Check can either be <0, >0, or =0. If check is <0 it
			// indicates that we've reached the spot in the list
			// where the etic should be inserted. If its >0, then
			// the EV_CURTP's trigger set is not longer needed and
			// should be deleted. If it's =0, then the etic is
			// already in the table only the local pointer needs to
			// be updated.
	    if (check < 0)
			// etic should be inserted into EV_CURTP list
	    {
		EV_TriggerSet *ts_inner =
		    new(BASE_SHMINFO) EV_TriggerSet(ListOfEtics[ii]->GetName());

		EV_CURTP->InsertEticTriggerSet(curtp_index, ts_inner);
			// Insert the new trigger set into EV_CURTP
		ListOfEtics[ii]->SetTriggerSet(ts_inner);
			// Update the pointer to it for this etic.
		curtp_index++;
	    }
	    else if (check > 0)
			// this indicates that the current etic from EV_CURTP is
			// no longer in envision, so we need to delete it and
			// then continue with the rest of the table.
			//
			// Note that we don't increment curtp_index in this
			// case, because the delete action moves larger elements
			// down an index, and we'll need to compare against the
			// new trigger set at this position.
	    {
		EV_CURTP->DeleteEticTriggerSet(curtp_index);
	    }
	    else	// check == 0
	    {
		ListOfEtics[ii]->SetTriggerSet(ts);
		curtp_index++;
	    }
	}
	else
	{
	    EV_TriggerSet *ts_inner = 
		new(BASE_SHMINFO) EV_TriggerSet(ListOfEtics[ii]->GetName());
	    
	    EV_CURTP->InsertEticTriggerSet(curtp_index, ts_inner);
			// Insert the new trigger set into EV_CURTP
	    ListOfEtics[ii]->SetTriggerSet(ts_inner);
			// Update the pointer to it for this etic.
	    curtp_index++;
	}
    }
}

const char* EVe_SubmitEtic::
GetName() 
{ 
    return ( Name ? Name : "" ); 
}

void EVe_SubmitEtic::
SetTriggerSet(const EV_TriggerSet* ts) 
{ 
    TriggerSet = ts; 
}

#endif
