/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

    Module: ev_base_dlog.cxx

    Created: Ivy Chow    April 27, 1992

    Purpose:
         This file contains enVision datalog member functions.

    History:
      02-10-96  JFA  Modified ValueString to support different value spans.
      01-23-97  DHJ  LTXtr09016:  Initialize UserName and TestProgFileName
      10-13-99  TSM  Modified output header for LTXtr11010
//    09-20-02  JT.  check before delete pointer
 ***************************************************************************/
#include <stdio.h>
#include <string.h>
#include <alloca.h>

#include <dlog/EV_DlogBase.hxx>
#include <RunTimeData.hxx>

// for GetSessionType
#include <mtplib/mtp_client.hxx>

// Static member initializations...
EV_DlogBase*   EV_DlogBase::Head          = NULL;
EV_DlogBase*   EV_DlogBase::Tail          = NULL;
int            EV_DlogBase::sampling_flag = 0;
int            EV_DlogBase::exec_count    = 0;
boolean        EV_DlogBase::EndOfWafer    = FALSE;
boolean        EV_DlogBase::Unloading     = FALSE;
TransCounter64 EV_DlogBase::lastTestIDFilterTransactionCount( 0 );

char*          EV_DlogBase::dlog_file_name[]
    = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };

boolean        EV_DlogBase::file_error[]
    = { FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE };

boolean        EV_DlogBase::temp_file_open[]
    = { FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE, FALSE };

DlogFilterExpr*  EV_DlogBase::TestIdFilter[]
    = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };

evm_BaseDlogMethod* EV_DlogBase::UserDlogBufferedFormats[]
    = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };

evm_BaseDlogMethod* EV_DlogBase::UserDlogImmediateFormats[]
    = { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL };

unsigned int EV_DlogBase::streamSetting[]
    = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

EV_DlogBase::
EV_DlogBase()
{
}

EV_DlogBase::
EV_DlogBase(EV_DlogType )
{
}

/* ***************************************************************************** */
static pthread_key_t ExecThreadKey;
static pthread_key_t *ExecThreadKeyPtr = NULL;
static boolean *ExecThreadFlag = NULL;
void EV_DlogBase::
InitDlogStaticMembers()
{
}

/* ***************************************************************************** */

char * EV_DlogBase::
dlog_strcpy(const char *str)
{
    return NULL;
}

int EV_DlogBase::
dlog_fprintf(FILE* file, const char* fmt, ...)
{
    return 0;
}

double EV_DlogBase::
GetTime()
{
    return 0;
}
boolean EV_DlogBase::
GetDlogSamplingFlag()
{
    return FALSE;
}

// Set each formatter's flag based on sampling frequency and number of times
// the program has executed...
void EV_DlogBase::
SetDlogSamplingFlags()
{
    return;
}

//------------------------------------------------------------------------------
bool EV_DlogBase::unloadProgram( void ) 
{
    return true;
}

// Set each DlogFilterExpr based on the TestId filter expression for the
// corresponding formatter.  (Performed once at the beginning of each program
// run.)
void EV_DlogBase::
UpdateDlogTestIdFilters()
{
    return;
}

void EV_DlogBase::
SetTestId(const char *TestId)
{
    return;
}

void EV_DlogBase::
SetTestId(const ev_TestId& TestId)
{
    return;
}

const ev_SiteInfo& EV_DlogBase::
GetDLogSiteInfo()
{
    return DlogSites;
}

void EV_DlogBase::
SetDLogSite(const ev_SiteInfo& site_list)
{
    return;
}

void EV_DlogBase::
DebugDump()
{
    fprintf(stderr," next = %tx, log_time = %s",
            (uintptr_t)Next,EV_NS(ev_GetTime(log_time)));//32_to_64 porting
    fprintf(stderr,"test_id_str = %s\n", EV_NS(test_id_str));
}

EV_DlogBase::
~EV_DlogBase()
{
    return;
}

boolean EV_DlogBase::
GetTestResult()
{
    return TRUE;
}

FILE* EV_DlogBase::
UserDlogStream(int which, boolean)
{
    return NULL;
}

boolean EV_DlogBase::
DoUserDlog(unsigned32 filter_bits, boolean)
{
    return FALSE;
}

boolean EV_DlogBase::
ForceUserDlog(unsigned32, boolean)
{
    return FALSE;
}

void EV_DlogBase::
DlogImmediateFormats()
{
    return;
}

static pthread_mutex_t dl_key = PTHREAD_MUTEX_INITIALIZER;

void EV_DlogBase::
LinkObject()
{
    return;
}

void EV_DlogBase::
DlogForeground()
{
    return;
}

//flag the dlog unloading flag (used by evtc to cleanly unload dlog files).
void EV_DlogBase::
SetDlogUnloading()
{
    return;
}

// The following two virtual functions determine whether a dlog file should be
// opened of closed based on the event type and the DlgFileFreq option setting.
boolean EV_DlogBase::
CheckFileOpenEvent()
{
    return FALSE;
}

boolean EV_DlogBase::
CheckFileCloseEvent()
{
    return FALSE;
}

EV_DlogBase::
operator EV_SetupDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_ExecStartDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_ExecEndDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_TestDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_EndOfTestDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_ResetDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_SummaryDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_WaferDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_CharacterizeDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_ReleaseDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_VoltagePMUDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_VoltageAdcDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_CurrentPMUDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_CurrentPSDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_CurPSPatDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_PatsDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_PinsDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_PSeqDlog *()
{
     return NULL;
}

EV_DlogBase::
operator EV_PinsTypeDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_FloatDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_IntDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_CapacitanceDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_TextDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_LinearityDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_FrequencyDlog *()
{
    return NULL;
}

EV_DlogBase::
operator EV_RedundancyDlog *()
{
    return NULL;
}


