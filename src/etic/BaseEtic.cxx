//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney
// Module: EVe_BaseEtic.cxx
// Created: Nov 09, 1994
// Description:
//
// HISTORY:
// JWY 06-09-95 add param checking
//    11-07-95  vas  Revised for D100 multiple TPAs
//    12-08-95  vas  Corrected "new" for single upper TPA handling
//    05-23-96  vas  Revised EVe_PG_NOT_ALLOC error message to display pin/group name
//    08-15-95  vas  Revised two value parameter checking (SPR LTXtr07392)
//    04-08-97  RST  Added AutoProfiler.
//    07-29-97  MWS  Removed M_TPA code.
//    08-29-97  Niro Added method to get/set parameter check limits;
//                   SetParamCheckLimit(...) & GetParamCheckLimit(...).
//                   (SPR Nr : LTXtr08276)
//    08-30-97  Niro Added call to GetParamCheckLimit to get actual parameter values
//                   checked by the Parameter check routine. (SPR LTXtr08276)
//    09-11-98  vas  Revised datalog logic in TriggerAfter() (SPR LTXun00079).
//     6-18-99  vas  Revised calls of GetPinLog() for multi-site (SPR LTXun3434)
//     6-23-99  vas  Revised to bypass constraint checking for TCH pgids (SPR LTXun05018)
//    08-20-99  RST  change exec_fp[xx] to get_execfp( xx ) because of possible
//                   NULL pointer.
//    10-09-00  duan Robustness ii project, add code to non NULL pointer used for TriggerBefore() and
//                   TriggerAfter()
//    09-10-03  glm  Added support for validate functions

//

#include <etic/BaseEtic.hxx>
#include <string.h>
#ifndef LINUX
#include <sched.h>
#endif

#if !defined(TPA)
void driver(void);
#include <ev_datalog.hxx>
#include <param_limits.h>
#endif


#include <stdarg.h>
#include <sys/time.h>

#include <Profiler/Region_Timer.hxx>

#define MAX_TRACE_LINE_LENGTH 120

//JWY 6-12-95
#if !defined(TPA)
//The initialization is done in EticGlobals.cxx
//EVe_BaseEtic::EticMode EVe_BaseEtic::Mode          = EVe_BaseEtic::NORMAL;
/* The following global variable is set to TRUE, when
the callers(clients) of etic request a parameter-checking,
by default, it is TRUE */
//boolean EVe_BaseEtic::ParamCheckFlag   = TRUE;
//boolean EVe_BaseEtic::ParamCheckFail = FALSE;
/* In normal mode, if there exists any parameter errors, the
error messages will be displayed on the error tool. By
default, etic is in the normal mode */
#endif

#if defined(TPA)
boolean EVe_BaseEtic::InLastTestExec = FALSE;
int EVe_BaseEtic::SOCValue = -1;
int EVe_BaseEtic::IFCValue = -1;
int EVe_BaseEtic::VXTOCValue = -1;
boolean EVe_BaseEtic::NeedExecPrep = FALSE;
void EVe_BaseEtic::
SetSOC (int val)
{
   if ((val >= 0) && (val < TR_NO_INT)) {
      if (SOCValue != val) {
	 SOCValue = val;
	 EVe_BaseEtic::SetNeedExecPrep (TRUE);	// Need ExecPrep() before executing
      }
   }
   else
      SOCValue = -1;
}

void EVe_BaseEtic::
SetIFC (int val)
{
   if ((val >= 0) && (val < TR_NO_INT)) {
      if (IFCValue != val) {
	 IFCValue = val;
	 EVe_BaseEtic::SetNeedExecPrep (TRUE);	// Need ExecPrep() before executing
      }
   }
   else
      IFCValue = -1;
}

void EVe_BaseEtic::
SetVXTOC (int val)
{
   if ((val >= 0) && (val < TR_NO_INT)) {
      if (VXTOCValue != val) {
	 VXTOCValue = val;
	 EVe_BaseEtic::SetNeedExecPrep (TRUE);	// Need ExecPrep() before executing
      }
   }
   else
      VXTOCValue = -1;
}

void EVe_BaseEtic::
SetNeedExecPrep (boolean lValue)
{
   EVe_BaseEtic::NeedExecPrep = lValue;
}

#endif
int32 EVe_BaseEtic::ExecCount = 0;
int32 EVe_BaseEtic::LastTestExecCountSnapShot = 0;

const ev_multi_float _AR_ = ev_multi_float::GT_AUTO_RANGE;
const ev_multi_float _NC_ = ev_multi_float::GT_NO_CHANGE;
const ev_multi_float _BV_ = ev_multi_float::GT_BAD_VALUE;
const ev_multi_float _AV_ = ev_multi_float::GT_AMBIGUOUS_VALUE;
const ev_multi_float _NV_ = ev_multi_float::GT_NO_VALUE;
const ev_multi_int32 _NV_I_ = ev_multi_int32::GT_NO_VALUE;

EVe_BaseEtic::
EVe_BaseEtic (int id, const char *etic_name, const char *file, int line,
	      const ev_MinorId & minor_id)
   : File (file),
     Line (line),
     MinorId (minor_id),
     CompletedTransactionCount (0),
     EticStatus (NoStatus),
     EticId (id)
{
   strncpy (EticName, etic_name, ETIC_NAME_LENGTH);
   // DVO 11/4/94 - probably needed only if EticId is 0.
   EticName[ETIC_NAME_LENGTH-1] = '\0';

   // Save this MinorId for the Test Summary generation procedures
   if ((minor_id != ev_MinorId::NIL) && (minor_id.GetIdType () == ev_TestId_IsInteger)) {
     CachedMinorId = minor_id.GetMinorIdInt ();
   }
   else {
     CachedMinorId = 0;
   }

}

#if defined(TPA)
void EVe_BaseEtic::
SetupLastTest()
{
   if (EticStatus & RecordLastTest) // This field needs to be set up on the TC in DoRPC()
      // by calling this function (see below).
   {
      LastTest = this;
      SetStatusBits (RecordLastDlog);		/* This is temporary, S/B done by each Etic that supplies Dlog info */
   }
   SetStatusBits (LastTestSetup);	// Notify Ev_exec that EticStatus can be tested
}
#endif


void *EVe_BaseEtic::
operator new (size_t size, void *)
{
   static void *last_malloc = NULL;
   if (last_malloc != NULL) {
	free(last_malloc);
	last_malloc = NULL;
   }

   void *return_ptr = NULL;
   if (size > 0)
	return_ptr = last_malloc = malloc(size);
   return return_ptr;
}

void *EVe_BaseEtic::
operator new (size_t size, size_t extra_bytes, void *FIFO_FIFO)
{
   return EVe_BaseEtic::operator new(size + extra_bytes, FIFO_FIFO);
}

#if defined(TPA)

#define MAX_EXEC_ARRAY 512

static struct
{
      void (*(Exec)) (EVe_BaseEtic *);
      char Name[ETIC_NAME_LENGTH];
      tr_float_t TotalExecTime;
      int TotalNumOfExec;
} ExecArray[MAX_EXEC_ARRAY];

static int ExecArrayCount = 0;

void EVe_BaseEtic::
DumpEticFunctionTable()
{
   fprintf(stderr,"**** Total of %d ETIC Function Registered ****\n", ExecArrayCount);
   for(int cnt = 1; cnt <= ExecArrayCount; cnt++)
   {
      fprintf(stderr,"\tETIC ID %4d %20s: Exec Function ptr = %p ", cnt, EV_NS(ExecArray[cnt].Name), ExecArray[cnt].Exec);
      fprintf(stderr," Executed %8d times ", ExecArray[cnt].TotalNumOfExec);
      fprintf(stderr," average Execution Time = %g sec",
              (ExecArray[cnt].TotalNumOfExec == 0 ? 0 :
               ExecArray[cnt].TotalExecTime/(tr_float_t) ExecArray[cnt].TotalNumOfExec));
      fprintf(stderr,"\n");
   }
}

static char buf[100];


int EVe_BaseEtic::
RegisterETIC (const char *RtlsName, void (*(Exec)) (EVe_BaseEtic *))
{
   ++ExecArrayCount;
   strncpy ((char *) ExecArray[ExecArrayCount].Name,
            RtlsName, sizeof (ExecArray[ExecArrayCount].Name));
   ExecArray[ExecArrayCount].Exec = Exec;
   return ExecArrayCount;
}

void EVe_BaseEtic::
Execute()
{
}

#else /* !TPA */


void EVe_BaseEtic::
DebugDump (FILE * fout, unsigned int indent, const char *section) const
{
   LocalDebugDump (fout, indent, section);
}



void EVe_BaseEtic::
dbx_DebugDump () const
{
   DebugDump ();
}

#endif /* !TPA */

void EVe_BaseEtic::
LocalDebugDump (FILE * fout, unsigned int indent, const char *) const
{
   fprintf (stderr, "Debug %0*tX\n", int(sizeof(this)<<1), (uintptr_t)this); // 32_to_64_porting
   fprintf (fout, "%sEVe_BaseEtic::BaseDebugDump() this = %0*tx, tc_packet_address=%0*tx, ThisFifo=%0*tx\n",
            EV_NS(ev_Indent (indent)), int(sizeof(this)<<1), (uintptr_t)this, int(sizeof(void*)<<1), (uintptr_t)TCPacketAddr, int(sizeof(void*)<<1), (uintptr_t)ThisFifo); // 32_to_64_porting
   fprintf (fout, "%sEticName=%s\n", EV_NS(ev_Indent (indent + 1)), EV_NS(EticName));
   fprintf (fout, "%sFile/Line=%s/%d \n", EV_NS(ev_Indent (indent + 1)), EV_NS(File), Line);
   fprintf (fout, "%sCompletedTransactionCount=%d\n",
            EV_NS(ev_Indent (indent + 1)),
            CompletedTransactionCount);
   MinorId.DebugDump (fout, indent);
}


EVe_BaseEtic::EticStatusBits EVe_BaseEtic::
GetEticStatus () const
{
    return EticStatus;
}
void EVe_BaseEtic::
SetStatusBits (int bits)
{
   EticStatus = EticStatusBits (EticStatus | bits);
}

void EVe_BaseEtic::
ResetStatusBits (int bits)
{
   EticStatus = EticStatusBits (EticStatus & ~bits);
}

#if !defined(TPA)


void EVe_BaseEtic::
DoRPC (boolean synchronous)
{
   // sync all rpc's... for debug
   //synchronous = TRUE;

   Region_Timer rt( static_etic_name(), __FILE__, __LINE__, this );
   if ((EticStatus & BlockCpmu) == 0)  // Inhibit CPMU action to DPS1 if DPS1 is used as a PS
       if ((tr_sp->reset_flag != EVs_SOFT_RESET) || (GetEticStatus() & EVe_BaseEtic::AlwaysExecute)) {
         if (RecordAsLastTest()) {
            LastTest = this;
            LastTestExecCountSnapShot = ExecCount;
            SetStatusBits (RecordLastTest);
            ev_rtls_id::SetLastTestRtls(FALSE);
         }
         ResetStatusBits (LastTestSetup);   // Reset check setup flag
         SetupLastTest();
         EVe_ExecRecord::Register(this);
         TriggerBefore();

         int OldId = EticId;
         Execute();

         if (OldId != EticId)
         {
            StaticEticId () = EticId;
         }
         TriggerAfter();
      }
} // DoRPC()

boolean EVe_BaseEtic::
tc_driver_active() const
{
    return FALSE;
}

ev_RTLS_types EVe_BaseEtic::
EticType () const
{
   return EVr_RTLS_NORM;
}

boolean EVe_BaseEtic::
RecordAsLastTest() const
{
   return boolean(EticType() == EVr_RTLS_TEST);
}

boolean EVe_BaseEtic::
ParamCheck () const
{

   return TRUE;
}

tr_error_codes_t BadParamIntChecking(reg_names reg,
                                     int value,
                                     const EV_Pgid& pin_def)
{
   ev_param_union_t val;

   if(value == TR_NO_INT)
      return EVe_NO_ERROR;   /* unspecified doesn't fail */

   val.iv = value;
   return(reg_limits[reg].sp_limits(val,&reg,pin_def));
}

tr_error_codes_t BadParamFloatChecking(reg_names reg,
                                       float value,
                                       const EV_Pgid& pin_def)
{
   ev_param_union_t val;

   if(ev_rtls_id::null_float(value))
      return EVe_NO_ERROR;

   val.fv = value;
   return(reg_limits[reg].sp_limits(val,&reg,pin_def));
}

float EVe_BaseEtic::
GetConstraint(reg_names reg, float value, const EV_Pgid& unit)
{
   if (IS_PIN((int) unit) && (int) unit >= EV_MAX_POSSIBLE_PINS) return TR_NO_FLOAT; /* no constraint check for TCH pgids */

   EVO_PTConstraint *ptcs = EV_CURTP->GetConstraint(unit);
   tr_assert(ptcs != NULL);

   if(value == EV_MIN_CONSTRAINT)
      return ptcs->GetMinValue(reg_limits[reg].modifier);
   else
      return ptcs->GetMaxValue(reg_limits[reg].modifier);
}

void SetUpSiteName(char* site_name,ev_SiteNumber site)
{
   sprintf(site_name," at site %d",site);
}

void ProcessIntError(reg_names reg, int value, const EV_Pgid& unit,
                     tr_error_codes_t error, ev_SiteNumber site =0)
{
   const char* source_file                  = __FILE__;
   int line_no                        = __LINE__;
   statement_id statement             = FIRST_ID;
   char site_str_buf[100], *site_name =&site_str_buf[0];

   if (ETIC_IN_NORMAL_MODE())
   {
      if (site!=0)
         SetUpSiteName(site_name,site);
      else {
         *site_name = '\0';
	 site = 1;          // default to site 1
      }

      switch (error)
      {
         case EVe_MULTI_VALUES:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_MULTI_VALUES", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)), EV_NS(site_name));
         return;

         case EVe_BAD_REG_NAME:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_BAD_REG_NAME", 0, source_file, line_no);
         return;

         case EVe_PG_NOT_ALLOC:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_PG_NOT_ALLOC", 0,
                           source_file, line_no, EV_NS(evR_get_pin_name (value)), EV_NS(site_name), value, EV_NS(site_name));
         return;

         case EVe_PG_ALLOC:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_PG_ALLOC", 0, source_file, line_no, value, EV_NS(evR_get_pin_name (value)), EV_NS(site_name));
         return;

         case EVe_PG_SMALL_SIZE:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_PG_SMALL_SIZE", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)),EV_NS(site_name), value);
         return;

         case EVe_PG_BAD_VALUE:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_PG_BAD_VALUE", 0, source_file, line_no, value,EV_NS(site_name));
         return;

         case EVe_DPS_MISSING_RESOURCE:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_DPS_MISSING_RESOURCE", 0, source_file, line_no, EV_NS(evR_get_pin_name(unit)),
                           EV_NS(site_name));
         return;

         case EVe_DPS_NAME:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_DPS_NAME", 0,
                           source_file, line_no, EV_NS(evR_get_pin_name(unit)),
                           EV_NS(site_name)); //no evR_get_pin_name in original rtls file
         return;
	 case EVe_HCOVI_PINS_ERROR:
	   tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_HCOVI_PINS", 0,
                           source_file, line_no, EV_NS(evR_get_pin_name(unit)),
                           EV_NS(site_name)); //no evR_get_pin_name in original rtls file
         return;
         case EVe_BAD_PIN_NUMBER:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_BAD_PIN_NUMBER", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)),EV_NS(site_name));
         return;

         case EVe_NO_AUX_RELAY:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_NO_AUX_RELAY", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)),EV_NS(site_name));
         return;

         case EVe_FX1_NO_AUX_RELAY:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_FX1_NO_AUX_RELAY", 0, source_file, line_no);
         return;

         case EVe_BAD_TESTER_PIN:
         /* error information is handled by caller and provides tester hardware data for missing
         boards */
         return;

         case EVe_UNKNOWN:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_UNKNOWN", 0, source_file, line_no, reg_limits[reg].name, EV_NS(evR_get_pin_name (unit)), evR_get_int (value, TRUE));
         return;

         case EVe_UNIT_CONTROL:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_UNIT_CONTROL", 0,
                           source_file, line_no, EV_NS(site_name));
         return;

         case EVe_BAD_CRATE:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_BAD_CRATE", 0,
                           source_file, line_no, value, EV_NS(site_name));
         return;

         case EVe_INIT_MODE:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_INIT_MODE", 0,
                           source_file, line_no, value, EV_NS(site_name));
         return;

         case EVe_ODD_MUX_PIN:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_ODD_MUX_PIN", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)), EV_CURTP -> GetPinLog (unit,site),EV_NS(site_name));
         return;

         case EVe_MUX_PAIR_USED:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_MUX_PAIR_USED", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)), EV_CURTP -> GetPinLog (unit,site), EV_CURTP -> GetPinLog (unit,site) + 1,EV_NS(site_name));
         return;

         case EVe_FIFO_FULL:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_FIFO_FULL", 0, source_file, line_no);
         return;

         case TRE_TPA_MEMORY:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_TPA_MEMORY", 0, source_file, line_no);
         return;

         case TRE_PG_NOT_FOUND:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_PG_NOT_FOUND", 0, source_file, line_no);
         return;

         case TRE_PG_RECURSIVE:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_PG_RECURSIVE", 0, source_file, line_no);
         return;

         case TRE_PG_OVERFLOW:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_PG_OVERFLOW", 0, source_file, line_no);
         return;

         case EVe_PG_NOT_SIG:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_BAD_SIGNAL_PG", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)),EV_NS(site_name));
         return;

         case EVe_PG_NOT_PWR:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_BAD_POWER_PG", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)),EV_NS(site_name));
         return;

         case EVe_SILENT_ERROR:
         return;

         default:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_UNKNOWN", 0, source_file, line_no, reg_limits[reg].name, EV_NS(evR_get_pin_name (unit)), evR_get_int (value, TRUE));
         return;
      }
   }
}

void ProcessFloatError(reg_names reg, float value, const EV_Pgid& unit,
                       tr_error_codes_t error, ev_SiteNumber site = 0)
{
   const char* source_file      = __FILE__;
   int line_no            = __LINE__;
   statement_id statement = FIRST_ID;
   char site_str_buf[100], *site_name =&site_str_buf[0];

   if (ETIC_IN_NORMAL_MODE())
   {
      if (site!=0)
         SetUpSiteName(site_name,site);
      else {
         *site_name = '\0';
	 site = 1;           // default to site 1
      }
      tr_float_t loc_min_limit;
      tr_float_t loc_max_limit;

      switch (error)
      {
         case EVe_LIMIT_ERROR:
         /* 083097, Niro : Added call to GetParamCheckLimit to get actual parameter values
                           checked by the Parameter check routine.
         */
         EVe_BaseEtic::GetParamCheckLimit(loc_min_limit, loc_max_limit, &reg);
         tr_error_handler (ERR_SEVERE,
                           statement,
                           ERR_TR,
                           "ETIC_LIMIT_ERROR",
                           0,
                           source_file,
                           line_no,
                           EV_NS(reg_limits[reg].name),
                           EV_NS(ev_RunTime.GetTestName ()),
                           EV_NS(evR_get_pin_name (unit)),
                           EV_NS(site_name),
                           EV_NS(evR_get_float (loc_min_limit, reg_limits[(reg_names) reg].unit_code)),
                           EV_NS(evR_get_float (value,         reg_limits[(reg_names) reg].unit_code)),
                           EV_NS(evR_get_float (loc_max_limit, reg_limits[(reg_names) reg].unit_code)));
         return;

         case EVe_RANGE_FAIL:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_RANGE_FAIL", 0, source_file, line_no, evR_get_float (value, ' '), EV_NS(evR_get_pin_name (unit)),EV_NS(site_name));
         return;

         case EVe_ODD_MUX_PIN:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_ODD_MUX_PIN", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)), EV_CURTP -> GetPinLog (unit,site),EV_NS(site_name));
         return;

         case EVe_MUX_PAIR_USED:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_MUX_PAIR_USED", 0, source_file, line_no, EV_NS(evR_get_pin_name (unit)), EV_CURTP -> GetPinLog (unit,site), EV_CURTP -> GetPinLog (unit,site) + 1,EV_NS(site_name));
         return;

         case EVe_STD_LEVELS_ERROR:
         {
         EVe_BaseEtic::GetParamCheckLimit(loc_min_limit, loc_max_limit, &reg);
	 EVO_PTConstraint *ptcs = EV_CURTP -> GetConstraint (unit);
	    if (IS_PIN((int) unit) && (int) unit >= EV_MAX_POSSIBLE_PINS) { /* no constraint check for TCH pgids */
                return;
            }
	    else {
	        tr_error_handler(ERR_SEVERE,
				statement,
				ERR_TR,
				"ETIC_STD_LEVELS_ERROR",
				0,
				source_file,
				line_no,
				EV_NS (EVO_PinType::GetAllRowName (reg_limits[reg].modifier)),
				EV_NS(evR_get_pin_name (unit)),EV_NS(site_name),
				EV_NS(evR_get_float (loc_min_limit, reg_limits[(reg_names) reg].unit_code)),
				feng (value, 0),
				ptcs -> GetMinConstraint (reg_limits[reg].modifier) -> GetUnit (),
				EV_NS(evR_get_float (loc_max_limit, reg_limits[(reg_names) reg].unit_code)));
		return;
	    }
         }

         default:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_UNKNOWN", 0, source_file, line_no, reg_limits[reg].name, EV_NS(evR_get_pin_name (unit)), evR_get_float (value, ' '));
         return;
      }
   }
}

void Process2RegError(reg_names reg1,
                      float value1,
                      reg_names reg2,
                      float value2,
                      float offset,
                      const EV_Pgid& unit,
                      tr_error_codes_t error,
                      ev_SiteNumber site =0)
{
   const char* source_file      = __FILE__;
   int line_no            = __LINE__;
   statement_id statement = FIRST_ID;
   char site_str_buf[100], *site_name =&site_str_buf[0];

   if (site!=0)
   {
      SetUpSiteName(site_name,site);
   }
   else
   {
      *site_name = '\0';
   }

   if (ETIC_IN_NORMAL_MODE())
   {
      switch (error)
      {
         case EVe_LIMIT_ERROR:
         case EVe_LIMIT_FAIL:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_LIMIT_FAIL", 0, source_file, line_no, reg_limits[reg1].name, reg_limits[reg2].name,EV_NS(site_name));
         return;

         case EVe_GT_LIMIT_FAIL:	       /* greater than failure */
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_GT_LIMIT_FAIL", 0, source_file, line_no, reg_limits[reg1].name, reg_limits[reg2].name, EV_NS(evR_get_pin_name (unit)),EV_NS(site_name), feng (value1, 0), feng (value2, 0), feng (offset, 0));
         return;

         case EVe_LT_LIMIT_FAIL:	       /* less than failure */
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_LT_LIMIT_FAIL", 0, source_file, line_no, reg_limits[reg1].name, reg_limits[reg2].name, EV_NS(evR_get_pin_name (unit)),EV_NS(site_name), feng (value1, 0), feng (value2, 0), feng (offset, 0));
         return;

         case EVe_AGT_LIMIT_FAIL:	       /* absolute greater than failure */
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_AGT_LIMIT_FAIL", 0, source_file, line_no, reg_limits[reg1].name, reg_limits[reg2].name, EV_NS(evR_get_pin_name (unit)),EV_NS(site_name), feng (value1, 0), feng (value2, 0), feng (offset, 0));
         return;

         case EVe_ALT_LIMIT_FAIL:	       /* absolute less than failure */
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_ALT_LIMIT_FAIL", 0, source_file, line_no, reg_limits[reg1].name, reg_limits[reg2].name, EV_NS(evR_get_pin_name (unit)),EV_NS(site_name), feng (value1, 0), feng (value2, 0), feng (offset, 0));
         return;

         default:
         tr_error_handler (ERR_SEVERE, statement, ERR_TR, "ETIC_UNKNOWN", 0, source_file, line_no, reg_limits[reg1].name, EV_NS(evR_get_pin_name (unit)), evR_get_float (value1, ' '));
         return;
      }
   }
}


float EVe_BaseEtic::
CheckForConstraint(reg_names reg, float value, const EV_Pgid& unit)
{
   return (((value == EV_MIN_CONSTRAINT) || (value == EV_MAX_CONSTRAINT))
           ? EVe_BaseEtic::GetConstraint(reg,value,unit) : value);
}

boolean EVe_BaseEtic::
BadParameter(reg_names reg, int value, const EV_Pgid& pin_def)
{
   tr_error_codes_t result;

   result = BadParamIntChecking(reg,value,pin_def);
   if (result != EVe_NO_ERROR)
   {
      /*parameter failed*/
      /*insure dynamic config stays static */
      if(tr_sp->reset_flag == EVs_RUN_MODE)
         ProcessError(reg,value,pin_def,result);

      return TRUE; /* bad parameter found */
   }

   return FALSE; /* good parameter */
}

boolean EVe_BaseEtic::
BadParameter(reg_names reg, float value, const EV_Pgid& pin_def)
{
   tr_error_codes_t result;

   result = BadParamFloatChecking(reg,value,pin_def);
   if (result != EVe_NO_ERROR)
   {
      if(tr_sp->reset_flag==EVs_RUN_MODE)
         ProcessError(reg,value,pin_def,result);
      return TRUE;
   }
   return FALSE;
}

boolean EVe_BaseEtic::
BadParameter(reg_names reg,
             const ev_multi_float& value,
             const EV_Pgid& pin_def)
{
   ev_multi_boolean rval(FALSE), a_false(FALSE);
   ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
   float tmp_value;
   tr_error_codes_t result;

   for (ev_SiteNumber site=Iter.Start(); !Iter.Done(); site=Iter.Next())
   {
      tmp_value = value.GetValue(site);
      result    = BadParamFloatChecking(reg,tmp_value,pin_def);
      if (result != EVe_NO_ERROR)
      {
         if(tr_sp->reset_flag==EVs_RUN_MODE)
            ProcessFloatError(reg,tmp_value,pin_def,result,site);
         rval[site] = TRUE;
      }
      //multi-value checking could be called here.
   }

   return ( (rval!=a_false)?TRUE:FALSE);
}


tr_error_codes_t BadParam2RegChecking(reg_names,
                                      float value1,
                                      reg_names,
                                      float value2,
                                      float offset,
                                      const EV_Pgid&,
                                      ev_RTLS_check_mode mode)
{
   tr_error_codes_t result = EVe_NO_ERROR;

   if (ev_rtls_id::null_float(value1) || ev_rtls_id::null_float(value2))
      return EVe_NO_ERROR;   /* unspecified doesn't fail */

   switch (mode)
   {
      case EVp_GREATER_THAN:
      if (evFloatGTEQ(value2 + offset, value1))
         result = EVe_NO_ERROR;
      else
         result = EVe_GT_LIMIT_FAIL;
      break;

      case EVp_LESS_THAN:
      if (evFloatLTEQ(value2 + offset, value1))
         result = EVe_NO_ERROR;
      else
         result = EVe_LT_LIMIT_FAIL;
      break;

      case EVp_ABS_GREATER_THAN:
      if (evFloatGTEQ(ev_rtls_id::f_abs(value2) + offset, ev_rtls_id::f_abs(value1)))
         result = EVe_NO_ERROR;
      else
         result = EVe_AGT_LIMIT_FAIL;
      break;

      case EVp_ABS_LESS_THAN:
      if (evFloatLTEQ(ev_rtls_id::f_abs(value2) + offset, ev_rtls_id::f_abs(value1)))
         result = EVe_NO_ERROR;
      else
         result = EVe_ALT_LIMIT_FAIL;
      break;

      default:
      result = EVe_NO_ERROR;
      break;
   }

   return(result);
}

boolean EVe_BaseEtic::
BadParameter(reg_names reg1,
             float value1,
             reg_names reg2,
             float value2,
             float offset,
             const EV_Pgid& pin_def,
             ev_RTLS_check_mode mode)
{
   tr_error_codes_t result;

   if (!(ev_rtls_id::null_float(value1)))
      if ((result = BadParamFloatChecking(reg1, value1, pin_def)) != EVe_NO_ERROR) {
         if (tr_sp->reset_flag == EVs_RUN_MODE)
            ProcessError(reg1, value1, pin_def, result);
         return TRUE;
      }

   if (!(ev_rtls_id::null_float(value2)))
      if ((result = BadParamFloatChecking(reg2, value2, pin_def)) != EVe_NO_ERROR) {
         if (tr_sp->reset_flag == EVs_RUN_MODE)
            ProcessError(reg2, value2, pin_def, result);
         return TRUE;
      }

   result =  BadParam2RegChecking(reg1,value1,reg2,value2,offset,pin_def,mode);
   if (result != EVe_NO_ERROR)
   {
      if(tr_sp->reset_flag==EVs_RUN_MODE)
         ProcessError(reg1,value1,reg2,value2,offset,pin_def,result);
      return TRUE;
   }
   return FALSE;
}

boolean EVe_BaseEtic::
BadParameter(reg_names reg1,
             const ev_multi_float& value1,
             reg_names reg2,
             const ev_multi_float& value2,
             float offset,
             const EV_Pgid& pin_def,
             ev_RTLS_check_mode mode)
{
   ev_multi_boolean rval(FALSE), a_false(FALSE);
   ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
   float tmp_value1,tmp_value2;
   tr_error_codes_t result;

   for (ev_SiteNumber site=Iter.Start(); !Iter.Done(); site=Iter.Next())
   {
      tmp_value1 = value1.GetValue(site);
      tmp_value2 = value2.GetValue(site);

      if (!(ev_rtls_id::null_float(tmp_value1)))
         if ((result = BadParamFloatChecking(reg1, tmp_value1, pin_def)) != EVe_NO_ERROR) {
            if (tr_sp->reset_flag == EVs_RUN_MODE)
               ProcessError(reg1, tmp_value1, pin_def, result, site);
            rval[site] = TRUE;
         }

      if (!(ev_rtls_id::null_float(tmp_value2)))
         if ((result = BadParamFloatChecking(reg2, tmp_value2, pin_def)) != EVe_NO_ERROR) {
            if (tr_sp->reset_flag == EVs_RUN_MODE)
               ProcessError(reg2, tmp_value2, pin_def, result, site);
            rval[site] = TRUE;
         }

      result     = BadParam2RegChecking(reg1,tmp_value1,reg2,tmp_value2,offset,pin_def,mode);
      if (result != EVe_NO_ERROR)
      {
         if(tr_sp->reset_flag==EVs_RUN_MODE)
            Process2RegError(reg1,tmp_value1,reg2,tmp_value2,offset,pin_def,result,site);
         rval[site] = TRUE;
      }
      //multi-value checking could be called here.
   }
   return( (rval!=a_false)?TRUE:FALSE );
}

boolean EVe_BaseEtic::
BadParameter(reg_names reg1,
             const ev_multi_float& value1,
             reg_names reg2,
             float value2,
             float offset,
             const EV_Pgid& pin_def,
             ev_RTLS_check_mode mode)
{
   ev_multi_float mf_value2(value2);
   return(BadParameter(reg1,value1,reg2,mf_value2,offset,pin_def,mode));
}


void EVe_BaseEtic::
ProcessError(reg_names reg, int value, const EV_Pgid& unit, tr_error_codes_t error, ev_SiteNumber site)
{

   ProcessIntError(reg,value,unit,error,site);
}



void EVe_BaseEtic::
ProcessError(reg_names reg, float value, const EV_Pgid& unit, tr_error_codes_t error, ev_SiteNumber site)
{
   ProcessFloatError(reg,value,unit,error,site);
}


void EVe_BaseEtic::
ProcessError(reg_names reg1,
             float value1,
             reg_names reg2,
             float value2,
             float offset,
             const EV_Pgid& unit,
             tr_error_codes_t error)
{
   Process2RegError(reg1,value1,reg2,value2,offset,unit,error);
}

EVe_BaseEtic::EticMode EVe_BaseEtic::GetEticMode()
{
    return Mode;
}

void EVe_BaseEtic::SetParamCheckFlag(boolean flag)
{
    ParamCheckFlag = flag;
}

boolean EVe_BaseEtic::GetParamCheckFlag()
{
    return ParamCheckFlag;
}

void EVe_BaseEtic::SetParamCheckFail(boolean flag)
{
    ParamCheckFail = flag;
}

void EVe_BaseEtic::
FormatBreakBefore(char* buf, int) const
{
   sprintf(buf, "%s()\n", EV_NS(EticName));
}

void EVe_BaseEtic::
FormatBreakAfter(char* buf, int buflen) const
{
   FormatBreakBefore(buf,buflen);
}

void EVe_BaseEtic::
BreakBefore() const
{
   if (GetEticStatus () & EVe_BaseEtic::InternalEtic)
      return;

   char idbuf[128];
   MinorId.FormatStr(idbuf, sizeof(idbuf));

   // Buffer sizes changed from 4092 to 32K here and in BreakAfter(), TraceBefore()
   // and  TraceAfter() by Marc Daskalovic 2/9/98 per SPR LTXtr13953
   char breakbuf[32768];
   FormatBreakBefore(breakbuf,sizeof(breakbuf));

   char buf[32768];
   // SPR 161384 Klocwork memory leak
   snprintf(buf, 32767, "%s: %s\n", EV_NS(idbuf), EV_NS(breakbuf));

   // HELP, Took out break before because the packets in the FIFO was being wiped out. -MMS
   // EV_BreakPoint(buf);
}

void EVe_BaseEtic::
BreakAfter() const
{
    BreakAfterHook();

    if (GetEticStatus () & EVe_BaseEtic::InternalEtic)
	return;

   char buf[32768];
   FormatBreakAfter(buf,sizeof(buf));
   EV_BreakPoint(buf);
}

void EVe_BaseEtic::
BreakAfterHook() const
// Don't do anything in the default implementation
{
}

void EVe_BaseEtic::
TraceBefore(FILE* file) const
{
   if (GetEticStatus () & EVe_BaseEtic::InternalEtic)
      return;

   char idbuf[128];
   MinorId.FormatStr(idbuf, sizeof(idbuf));

   char breakbuf[32768];
   FormatBreakBefore(breakbuf,sizeof(breakbuf));

   char buf[32768];
   // SPR 161384 Klocwork memory leak
   snprintf(buf, 32767, "%s:%s: %s\n", EV_NS(EV_CURTP->GetMajorId()), EV_NS(idbuf), EV_NS(breakbuf));
   fprintf (file, "Trace BEFORE %s\n", EV_NS(buf));
}

void EVe_BaseEtic::
TraceAfter(FILE* file) const
{
   if (GetEticStatus () & EVe_BaseEtic::InternalEtic)
      return;

   char idbuf[128];
   MinorId.FormatStr(idbuf, sizeof(idbuf));

   char breakbuf[32768];
   FormatBreakAfter(breakbuf,sizeof(breakbuf));

   char buf[32768];
   // SPR 161384 Klocwork memory leak
   snprintf(buf, 32767, "%s:%s: %s", EV_NS(EV_CURTP->GetMajorId()), EV_NS(idbuf), EV_NS(breakbuf));
   fprintf (file, "Trace %s\n", EV_NS(buf));
}

boolean EVe_BaseEtic::
PackTraceBuffer(char *s1, char *s2, const char *s3, int buflen) const
{
   boolean ret_value = FALSE;
   if (((strlen(s2) + strlen(s3)) > MAX_TRACE_LINE_LENGTH))
   {
      strcat(s2,"\n");
      strncat(s1, s2, buflen - strlen(s1) - 1);
      strcpy(s2,"\t");
      ret_value = TRUE;
   }
   strcat(s2,s3);
   return (ret_value);
}


void EVe_BaseEtic::
DataLog(FILE*,int) const
{
}

void EVe_BaseEtic::
UpdateTestSummary() const
{
  // Don't do anything in the default implementation
}

void EVe_BaseEtic::
TriggerBefore() const
{
   TriggerBeforeHook();

   if (TR_DEBUG(RTLS_IDENTIFY, BIT_31, FALSE))
   {
      switch (EV_CURTP -> GetParamCheck ())
         // NOTE: RTLS parameter checking is always enabled until
         // the TPA server is robust enough to handle all errors
      {

         case PARAM_FORCE_OFF:
         case PARAM_NORMAL:
         case PARAM_FORCE_ON:
         case PARAM_EXTENSIVE:
         default:
         ParamCheck();
         break;
      }
   }

   EV_TriggerSet* ts = GetTriggerSet();

   int trigger_flags = (((ts != NULL) ? ts->GetBefore().CheckTrigger() : 0)
                       | EV_CURTP->GetGlobalBits()) & ~EV_DLOG_DO_TRIG;

   if (trigger_flags != EV_DO_NOTHING)
   {
      if ((trigger_flags & EV_DO_BREAKPOINT)
          && (!(trigger_flags & EV_BREAK_FAIL_ONLY)))
         // Process the breakpoints. Note that if BREAK_FAIL_ONLY
         // is on then breakpoint can never be entered before the
         // etic, because the result state is unknown.
         BreakBefore();
   }
}

boolean EVe_BaseEtic::
AllSitesPassed () const
{
   const ev_multi_boolean& Results = i_GetResult ();
   ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
   boolean rval = TRUE;
   for (ev_SiteNumber site = Iter.Start();
        !Iter.Done();
        site = Iter.Next())
   {
       boolean siteval = boolean(Results.GetValue(site) != 0.0);
       rval = boolean(rval && siteval);
       if (siteval != TRUE)
       {
           EVe_BaseEtic* THIS = (EVe_BaseEtic*)this;
           EVO_FlowNode* node = ev_RunTime.GetEVOFlowNode();
	   if (node != NULL) {
	       node->SetFailingMinorID(site, THIS->MinorId.GetMinorIdInt());
	   }
       }
   }

   return rval;
}

boolean EVe_BaseEtic::
GetSyncronousExecFlag()
{
   if (EticType() == EVr_RTLS_TEST)
      return TRUE;
   else
      return FALSE;
}

void EVe_BaseEtic::
Reset()
{
}

const char* EVe_BaseEtic::GetFile() const
{
    return File;
}

int EVe_BaseEtic::
GetLine() const
{
    return Line;
}

void EVe_BaseEtic::
UpdateLastDlogTest() const
{
    if (EticStatus & RecordLastDlog )
 	{
	    while (!(EticStatus & LastTestSetup))
 		{
 		    if (tr_sp->reset_flag != EVs_RUN_MODE)
 			break;
		    sched_yield();
 		}

 	    LastDlogTest = (EVe_BaseEtic *)this;
 	    ((EVe_BaseEtic *) this) -> ResetStatusBits (RecordLastDlog);
 	}
}

void EVe_BaseEtic::
TriggerAfter() const
{
   TriggerAfterHook();

   if (GetEticStatus () & EVe_BaseEtic::InternalEtic)
      return;

   UpdateLastDlogTest();
   EV_TriggerSet* ts = GetTriggerSet();

   boolean collect_tsr = FALSE;
   boolean datalogging = FALSE;
   int global_bits = EV_CURTP->GetGlobalBits() & ~EV_DLOG_DO_TRIG;
   if (EV_DlogEnable::Enabled())
	global_bits |= (EV_DLOG_ON_ALL | EV_DO_DLOG);
   int dlog_bits = EV_CURTP -> CheckEventAndReport(EV_TEST_DLOG);
   int before_flags  = (ts != NULL) ? ts->GetBefore().CheckTrigger() : 0;
   int after_flags = (ts != NULL) ? ts->GetAfter().CheckTrigger() : 0;
   EV_CURTP -> SetLastDlogBits (EV_TRIG_BIT_FIELD (after_flags | before_flags));
   before_flags |= global_bits;
   after_flags |= global_bits;
   if (EV_DlogBase::GetDlogSamplingFlag() == FALSE) {		/* shut off datalog if not sampling this part */
	before_flags &= ~EV_DLOG_BIT_FIELDS;
	after_flags &= ~EV_DLOG_BIT_FIELDS;
   }

   // If datalog is enabled, collect TSR data even if not datalogging this run due to
   // sampling or other filtering methods.
   if(dlog_bits != EV_DO_NOTHING)
     collect_tsr = TRUE;

   boolean result         = TRUE;
   unsigned int fail_bits = EV_DLOG_FAIL_ONLY
                            | EV_TRACE_FAIL_ONLY
                            | EV_BREAK_FAIL_ONLY;

      // Only need to worry about results on 'Test' etics and also
      //   if the 'fail only' trigger bits are set
      // AllSitesPassed() takes into account the 'Test' ETIC "expected" parameter
   if ((((before_flags & fail_bits) != 0) || ((after_flags & fail_bits) != 0)) && (EticType() == EVr_RTLS_TEST))
      result = AllSitesPassed ();

   after_flags |= (before_flags & EV_DLOG_BIT_FIELDS);


   // Check if we need to datalog this run
   if(after_flags != EV_DO_NOTHING && ((after_flags & EV_DLOG_ON_ALL) ||
                                       ((after_flags & EV_DLOG_FAIL_ONLY) && !result)))
     {
       datalogging = TRUE;
       collect_tsr = TRUE; // Always collect TSR when datalogging!
     }

   // Test Column Object Creation (Needed only when datalogging or collecting TSR data)
   if((EticType() == EVr_RTLS_TEST) && (collect_tsr || datalogging))
     {
       // Create a single EV_TestColDlog object for each DataLog/TestSummary update
       char buffer[200];
       int col = ev_RunTime.GetTMColumn();
       if (col != -1)
         sprintf(buffer, "%s", EV_NS(evc_RunTime::GetTestColTitle(col)));
       else
         sprintf(buffer, "Microflow:  %s", "");
      // SPR 161384 Klocwork memory leak
      // new EV_TestColDlog(buffer, col);
      EV_TestColDlog(buffer, col);
      printf("BaseEtic.cxx 1464 %s %d\n", buffer,col);
     }

   // Datalog / Trace
   if (after_flags != EV_DO_NOTHING)
     {
       // Datalog as needed
       if (datalogging)
         {
           DataLog(get_execfp( IO_DD ),
                   (int)(after_flags & EV_OVERRIDE_FAIL));
         }
     }

   // If Test Summary data collection is enabled, update the TSR hash table with the test results.
   // Initially, this only needs to be done if datalogging is enabled. Eventually, when the
   // ENVISION summary is unified with the STDF summary, the test summmary data will need
   // to be updated whether we are datalogging or not! The EV_TestColDlog object created above
   // will also need to be created if we're collection test summary data regardless of the
   // dlog setting. By saving and restoring the minor_id here, this call becomes self contained
   // and can be moved around as needed (ie. before or after the DataLog call, which can
   // potentially change the minorId.). NOTE: TestPattern/TestPatternContinue do this on their own!
   if (DlogTestInfo::GetTestSummaryEnabled() && collect_tsr && (EticType() == EVr_RTLS_TEST))
       {
       char saved_id_string[256];
       unsigned int saved_minor_id;
       boolean is_string = FALSE;

       // Save the current minorId , to restore it later
       if (EV_CURTP -> GetMinorIdType() == ev_TestId::IsInteger)
           saved_minor_id = EV_CURTP -> GetMinorIdInt ();
       else
           {
           strcpy (saved_id_string, EV_CURTP -> GetMinorId());
           is_string = TRUE;
           }

       EV_CURTP -> SetMinorId (CachedMinorId);

       // Update the TSR data table
       UpdateTestSummary();

       // Restore the minorId to what it was before we updated the test summary info
       if (is_string)
           EV_CURTP -> SetMinorId (saved_id_string);
       else
           EV_CURTP -> SetMinorId (saved_minor_id);
       }

   // Break
   if ((after_flags != EV_DO_NOTHING) && ((after_flags & EV_DO_BREAKPOINT) && (!((after_flags & EV_BREAK_FAIL_ONLY) && result))))
     BreakAfter();
}

void EVe_BaseEtic::
TriggerBeforeHook() const
// Don't do anything in the default implementation
{
}

void EVe_BaseEtic::
TriggerAfterHook() const
// Don't do anything in the default implementation
{
}

void EVe_BaseEtic::
LastTestHook() const
// Don't do anything in the default implementation
{
}

void EVe_BaseEtic::
SetResult(boolean)
{
}

const ev_multi_boolean& EVe_BaseEtic::
i_GetResult() const
{
   static ev_multi_boolean rval (TRUE);
   // Need this so we can return a reference
   return rval;
}

const ev_multi_boolean& EVe_BaseEtic::
GetResult() const
{
   EV_TriggerSet* ts = GetTriggerSet();
   EV_TRIG_BIT_FIELD bits = EV_TRIG_BIT_FIELD (EV_CURTP->GetGlobalBits()
                            | ((ts != NULL) ? ts->GetBefore().CheckTrigger() : 0)
                            | ((ts != NULL) ? ts->GetAfter().CheckTrigger() : 0));

   if ((bits & EV_OVERRIDE_FAIL) != 0)
   {
      static const ev_multi_boolean override_rval(TRUE);
      return override_rval;
   }
   else
      return i_GetResult();
}
float EVe_BaseEtic::
ResultFloat(EV_Pgid pin, ev_SiteNumber site)
{
   if (LastDlogTest != NULL)
      return LastDlogTest->i_ResultFloat(pin,site);
   else
      return TR_NO_FLOAT;
}

void EVe_BaseEtic::
ResultFloat(EV_Pgid pin, ev_multi_float& result)
{
   if (LastDlogTest != NULL)
      LastDlogTest->i_ResultFloat(pin,result);
   else
      result = ev_multi_float::NIL;
}




// 082997, Niro : Method to set parameter check limits.
void EVe_BaseEtic::
SetParamCheckLimit(tr_float_t MinParamLimit, tr_float_t MaxParamLimit, reg_names *regs_ptr)
{
    MinParamCheckLimit = MinParamLimit;
    MaxParamCheckLimit = MaxParamLimit;
    ParamCheckRegister = (reg_names)*regs_ptr;
}

// 082997, Niro : Method to get parameter check limits.
void EVe_BaseEtic::
GetParamCheckLimit(tr_float_t &MinParamLimit, tr_float_t &MaxParamLimit, reg_names *regs_ptr)
{
    if ((reg_names) *regs_ptr == ParamCheckRegister) {
        MinParamLimit = MinParamCheckLimit;
        MaxParamLimit = MaxParamCheckLimit;
    }
    else {
        MinParamLimit = reg_limits[(reg_names)*regs_ptr].min_limit;
        MaxParamLimit = reg_limits[(reg_names)*regs_ptr].max_limit;
    }
}

EV_Pgid EVe_BaseEtic::
i_ResultPins(int) const
{
   return EV_Pgid::NIL;
}

boolean EVe_BaseEtic::
i_ResultAttr(EV_Pgid, ev_SiteNumber) const
{
   return FALSE;
}

void EVe_BaseEtic::
i_ResultAttr(EV_Pgid, ev_multi_boolean& result) const
{
   result = ev_multi_boolean::NIL;
}

void EVe_BaseEtic::
i_SetResultAttr(EV_Pgid, ev_SiteNumber, int)
{
}

float EVe_BaseEtic::
i_ResultFloat(EV_Pgid, ev_SiteNumber) const
{
   return TR_NO_FLOAT;
}

void EVe_BaseEtic::
i_ResultFloat(EV_Pgid, ev_multi_float& result) const
{
   result = ev_multi_float::NIL;
}


int EVe_BaseEtic::
i_ResultInt(EV_Pgid, ev_SiteNumber) const
{
   return TR_NO_INT;
}

void EVe_BaseEtic::
i_ResultInt(EV_Pgid, ev_multi_int32& result) const
{
   result = ev_multi_int32::NIL;
}


int EVe_BaseEtic::
i_ResultSize() const
{
   return -1;
}

int EVe_BaseEtic::
i_PatternCount(ev_RTLS_tc_counter_type, ev_SiteNumber) const
{
   return -1;
}

int EVe_BaseEtic::
i_PatternPid(ev_RTLS_pattern_type, ev_SiteNumber) const
{
   return -1;
}

int EVe_BaseEtic::
i_PatternOffs(ev_RTLS_pattern_type, ev_SiteNumber) const
{
   return -1;
}

int EVe_BaseEtic::
i_ScanRegNum(ev_SiteNumber) const
{
   return -1;
}

int EVe_BaseEtic::
i_ScanBitNum(ev_SiteNumber) const
{
   return -1;
}

int EVe_BaseEtic::
i_FailWord(ev_SiteNumber) const
{
   return -1;
}

#if !defined(TPA)

VIntArray  EVe_BaseEtic::FailingPats[ev_MaxSite];
int        EVe_BaseEtic::NumFailingPats[ev_MaxSite];
int 	   EVe_BaseEtic::LastExecMode = 0;
#endif

VInt2dArray EVe_BaseEtic::CachedEtics;
const char *EVE_INVALID_ETIC = "EVe_InvalidEtic";
void EVe_BaseEtic::
UpdateCache(int)
{
}

void EVe_BaseEtic::
UpdateFromCache(int)
{
}

#endif /* !TPA */
