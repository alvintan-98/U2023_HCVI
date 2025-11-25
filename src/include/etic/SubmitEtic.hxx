//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: SubmitEtic.hxx
// Created: Nov 21, 1994
// Description:
// History:
//    09-03-97  vas  Revised SubmitEtic parameter to eliminate compiler warning (SPR LTXtr12897)
//

#ifndef SUBMITETIC_HXX
#define SUBMITETIC_HXX

#include <trigger.hxx>

class EVe_SubmitEtic	// This is used to dynamically load the trigger table
			// for rtls id type stuff. One of these should be
			// defined for each possible usage of an etic. For
			// instance, the EVe_Levels etic has both Get and Set
			// functions (i.e. it can be used both to read and write
			// the hardware). In such a case, two entries need to be
			// in this table. When Ev_exec starts up, it will
			// traverse this table and for each member it will enter
			// its name in the array indexed by the trigger tool,
			// and write that index into the id. From that point on,
			// when an etic checks its trigger info it will use that
			// id to index into the trigger table in EV_CURTP.
{
  public:
    EVe_SubmitEtic(const char* name, const EV_TriggerSet*& set);
    ~EVe_SubmitEtic();
    static void SubmitAllEtics();
			// Walk through the array that was accumulated at
			// initialization time and resynchronize with the table
			// in EV_CURTP's BeforeArray[] and AfterArray[].
    const char* GetName();
    void SetTriggerSet(const EV_TriggerSet* ts);
  private:
    const char* Name;
    const EV_TriggerSet*& TriggerSet;
    
    static EVe_SubmitEtic* ListOfEtics[512];
    static int NumOfEtics;

    // Brune 9/2005 made this static in SubmitEtic.cxx to satisfy studio10
    //static int Compare(const void* e1, const void* e2);
			// None of these are implemented.
    EVe_SubmitEtic();
    EVe_SubmitEtic(const EVe_SubmitEtic&);
    const EVe_SubmitEtic operator=(const EVe_SubmitEtic&);
};

#endif
