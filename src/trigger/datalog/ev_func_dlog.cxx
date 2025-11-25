/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

        Module: ev_func_dlog.cxx

        Created: Ivy Chow    April 27, 1992

        Purpose:
          This file contains enVision functional datalog  member functions.

        History:
          12- 3-93  vas  Output format improvements
           4-12-94  vas  Corrected for missing pin test datalog output
           1-31-97  JFA  Added support for TEST name.

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <errno.h>
#include "ev_datalog.hxx"

/*************************************
       Functional Datalog
 ************************************/

EV_DlogFuncBase::
EV_DlogFuncBase(EV_DlogType dt)
  : EV_DlogHeaderBase(dt),
    pin_header(FALSE),
    pin_def(),
    cpm_addr(0),
    dpm_addr(0),
    cpm_evo_addr(0),
    dpm_evo_addr(0),
    generic_addr(0),
    generic_evo_addr(0),
    PatSeqName(0),
    count(0),
    inhibit_count(0),
    fail_type(0),
    result_size(0),
    data_a(NULL),
    data_b(NULL),
    pins(NULL),
    scan_bit (0),
    seginfo(NULL),
    seg_name(NULL),
    pin_offset (0),
    seg_pin_count (0),
    xfail_addr (TR_NO_INT),
    yfail_addr (TR_NO_INT)
{
    SetDlogTestIdFlags();
}

void
EV_DlogFuncBase::SetPins(int32 pin, int index)
{
    if (index >= 0 && index < result_size && pins != NULL)
       pins[index] = pin;
}

void
EV_DlogFuncBase::SetPinHeader(boolean h)
{
    pin_header = h;
}

void
EV_DlogFuncBase::SetPinDef(int32 pin)
{
   pin_def.SetPgid(pin);
}

void
EV_DlogFuncBase::SetCpmAddr(const char *addr)
{
    delete [] cpm_addr;
    cpm_addr = dlog_strcpy(addr);
}

void
EV_DlogFuncBase::SetDpmAddr(const char *addr)
{
    delete [] dpm_addr;
    dpm_addr = dlog_strcpy(addr);
}

void
EV_DlogFuncBase::SetCpmEVOAddr(const char *addr)
{
    delete [] cpm_evo_addr;
    cpm_evo_addr = dlog_strcpy(addr);
}

void
EV_DlogFuncBase::SetDpmEVOAddr(const char *addr)
{
    delete [] dpm_evo_addr;
    dpm_evo_addr = dlog_strcpy(addr);
}
void
EV_DlogFuncBase::SetCount(int32 n)
{
    count = n;
}

void
EV_DlogFuncBase::SetInhibitCount(int32 n)
{
    inhibit_count = n;
}

void
EV_DlogFuncBase::SetDataAIndex(char c,int index)
{
    data_a[index] = c;
}

void
EV_DlogFuncBase::SetFailType(int type)
{
    fail_type = type;
}

void
EV_DlogFuncBase::SetResultSize(int32 size)
{
    if (size <= 0)  return;

    if (data_a)
        free(data_a);
    data_a = (char *)malloc(size+1);

    if (data_b)
        free(data_b);
    data_b = (char *)malloc(size+1);

    if (pins)
        free(pins);
    pins = (int32 *)malloc(size * sizeof(int32));

    if ((data_a == NULL) || (pins == NULL)) {
       tr_error_handler(FATAL,TRIGGER,UNIX,"malloc",errno,
           __FILE__,__LINE__);
    }
    memset(data_a,0,size+1);

    memset(data_b,0,size+1);

    for (int ii = 0; ii < size; ii++)
       pins[ii] = 0;

    result_size = size;
}

void
EV_DlogFuncBase::DebugDump()
{
    EV_DlogBase::DebugDump();
    fprintf(stderr,"pin_def= %d, cmp_addr= %s, dpm_addr= %s, generic_addr= %s, scan_bit= %d\n",
	    pin_def.GetPgid(),EV_NS(cpm_addr),EV_NS(dpm_addr),EV_NS(generic_addr),scan_bit);
    fprintf(stderr,"cmp_evo_addr= %s, dpm_evo_addr= %s, generic_evo_addr= %s\n",
	    EV_NS(cpm_evo_addr),EV_NS(dpm_evo_addr),EV_NS(generic_evo_addr));
    fprintf(stderr,"xfail_addr= %d, yfail_addr= %d\n",
                    xfail_addr, yfail_addr);
    fprintf(stderr,"count= %d, inhibit_count = %d, result_size= %d\n",
                    count, inhibit_count, result_size);
    int ii = 0;
    for (ii = 0; ii < result_size; ii++)
       fprintf(stderr,"pins[%d]= %d, data[%d]= %d\n",
            ii, pins[ii],ii,data_a[ii]);
    for (ii = 0; ii < result_size; ii++)
       fprintf(stderr,"pins[%d]= %d, data[%d]= %d\n",
            ii, pins[ii],ii,data_b[ii]);
    fprintf(stderr,"fail_type = %d\n",fail_type);
    EV_DlogBase::DebugDump();
}

// Set each formatter's testid filter bit based on the TestId and the
// formatter's TestId filter setting.  (Performed for each test event);
void EV_DlogFuncBase::
SetDlogTestIdFlags()
{
    int index;
    testid_flag = 0;

    int test_id_int = test_id.GetTestIdInt(TRUE);

    for (index = 0; index < EV_MAX_DLOG_FUNC; index++)
    {
        if (TestIdFilter[index])
        {
            if ((TestIdFilter[index])->Match(test_id_int))
                testid_flag |= (1 << index);
        }
        else   // If no filter expression was specified, dlog the event
        {
            testid_flag |= (1 << index);
        }
    }
}

EV_DlogFuncBase::~EV_DlogFuncBase()
{
    delete [] cpm_addr;
    delete [] dpm_addr;
    delete [] cpm_evo_addr;
    delete [] dpm_evo_addr;
    delete [] generic_addr;
    delete [] generic_evo_addr;
    delete [] PatSeqName;
    delete [] seg_name;

    if (data_a)
        free (data_a);
    if (data_b)
        free (data_b);
    if (pins)
        free (pins);
    if (seginfo != NULL)
	delete seginfo;
}

/* ***************************************************************************** */
/* Fractional bus (segment) support */

/* ***************************************************************************** */

EV_DlogFuncSegData::
EV_DlogFuncSegData()
  : seg_name(NULL),
    cpm_addr(NULL),
    dpm_addr(NULL),
    cpm_evo_addr(NULL),
    dpm_evo_addr(NULL),
    generic_addr(NULL),
    generic_evo_addr(NULL),
    count(0),
    inhibit_count(0),
    pin_offset (0),
    pin_count (0)
{
}
EV_DlogFuncSegData::
~EV_DlogFuncSegData()
{
    delete [] cpm_addr;
    delete [] dpm_addr;
    delete [] cpm_evo_addr;
    delete [] dpm_evo_addr;
    delete [] generic_addr;
    delete [] generic_evo_addr;
    delete [] seg_name;
}

/* ***************************************************************************** */

EV_DlogFuncSegments::
EV_DlogFuncSegments()
  : nsegs(0),
    seginfo(NULL)
{
}
EV_DlogFuncSegments::
~EV_DlogFuncSegments()
{
    for (int ii = 0; ii < nsegs; ii++)
	delete seginfo[ii];
    delete []seginfo;
}


///////////////////////////////////////////////////////////////////////////////
// Automatic file management stuff...
//

boolean EV_DlogFuncBase::
CheckFileOpenEvent()
{
    // For all functional tests we want to open a new dlog file whenever there
    // is currently no open file...
    return TRUE;
}

boolean EV_DlogFuncBase::
CheckFileCloseEvent()
{
    // Never close a dlog file for this event
    return FALSE;
}

//
///////////////////////////////////////////////////////////////////////////////
