////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  StdTimeCalVX6.cxx
//
// Purpose: TestMethod file StdTimeCalVX6
//
// History:
//          040121 -mpb- Rev. 1.0  Created from StdTimeCalVX4
//
////////////////////////////////////////////////////////////////////////////////////

#include "StdTimeCalVX6.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "StdTimeCalVX6.mid"

#if !defined(TIMECAL_HXX)
#include "EVc_TCalDefs.hxx"
#include "RunTimeData.hxx"
#include "tm_globals.h"
#include "rtts_stubs.h"
#endif

#if !defined(CALIBRATION_HXX)
#endif
// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "dev/DcvApiDiagSupport.h"
#include <stdarg.h>
#include "xs/XS_Utilities.h" // For XS_VerifyPinGroup


using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;



extern int32 SetupTestHead(evc_Pgid Pins, int32 TestHead );
//extern boolean EVc_DSCMInstalled(int TestHead );
void StdTimeCalVX6::setupTask(evc_Pgid testPins)
{


	    //set up test input parameters
	   //	XS_VerifyPinGroup (testPins);
	    DiagPins_TH1 = testPins;
	    XS_VerifyPinGroup (DiagPins_TH1);
	   // DiagPins_TH2 = NULL;
	    //DiagPins_TH2;
	    CompositeDrivePins_TH1 = testPins;
	    XS_VerifyPinGroup (CompositeDrivePins_TH1);
	    //CompositeDrivePins_TH2 = NULL;

	    DebugAnalysis = SWITCH_ON;
	    TestCharacteristics = SWITCH_ON;

		bool tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("Test_Enable", tmpBool)) Test_Enable= tmpBool;
			else	Test_Enable= false;
		tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("Pin_PS_Capture_Cal", tmpBool)) Pin_PS_Capture_Cal= tmpBool;
			else	Pin_PS_Capture_Cal= false;
		if(DiagSupportAPI::GetCharParameter("Fail_PS_Capture_Cal", tmpBool)) Fail_PS_Capture_Cal= tmpBool;
			else	Fail_PS_Capture_Cal= false;
		if(DiagSupportAPI::GetCharParameter("Vernier_Span_Cal", tmpBool)) Vernier_Span_Cal= tmpBool;
			else	Vernier_Span_Cal= false;
		if(DiagSupportAPI::GetCharParameter("Rise_Fall_Cal", tmpBool)) Rise_Fall_Cal= tmpBool;
			else	Rise_Fall_Cal= false;
		if(DiagSupportAPI::GetCharParameter("Load_Board_Length_Measure", tmpBool)) Load_Board_Length_Measure= tmpBool;
			else	Load_Board_Length_Measure= false;
		if(DiagSupportAPI::GetCharParameter("TP_Length_Measure", tmpBool)) TP_Length_Measure= tmpBool;
			else	TP_Length_Measure= false;
		if(DiagSupportAPI::GetCharParameter("Comparator_Align", tmpBool)) Comparator_Align= tmpBool;
			else	Comparator_Align= false;
		if(DiagSupportAPI::GetCharParameter("Driver_Align", tmpBool)) Driver_Align= tmpBool;
			else	Driver_Align= false;
		if(DiagSupportAPI::GetCharParameter("Measure_Group_Offsets", tmpBool)) Measure_Group_Offsets= tmpBool;
			else	Measure_Group_Offsets= false;
		if(DiagSupportAPI::GetCharParameter("FXTMU_Cal", tmpBool)) FXTMU_Cal= tmpBool;
			else	FXTMU_Cal= false;
		if(DiagSupportAPI::GetCharParameter("FXTMU_Verify", tmpBool)) FXTMU_Verify= tmpBool;
			else	FXTMU_Verify= false;
		if(DiagSupportAPI::GetCharParameter("FXTMU_TED_MUX_Verify", tmpBool)) FXTMU_TED_MUX_Verify= tmpBool;
			else	FXTMU_TED_MUX_Verify= false;
		if(DiagSupportAPI::GetCharParameter("FXTMP_DC_Cal", tmpBool)) FXTMP_DC_Cal= tmpBool;
			else	FXTMP_DC_Cal= false;
		if(DiagSupportAPI::GetCharParameter("FXTMP_DC_Verify", tmpBool)) FXTMP_DC_Verify= tmpBool;
			else	FXTMP_DC_Verify= false;
		if(DiagSupportAPI::GetCharParameter("Save_Cal_File", tmpBool)) Save_Cal_File= tmpBool;
			else	Save_Cal_File= false;
		if(DiagSupportAPI::GetCharParameter("Quick_Cheque", tmpBool)) Quick_Cheque= tmpBool;
			else	Quick_Cheque= false;
		if(DiagSupportAPI::GetCharParameter("Source_Sync_Cal", tmpBool)) Source_Sync_Cal= tmpBool;
				else	Source_Sync_Cal= false;

		const char *taskName;
	    DiagSupportAPI::GetTaskParameter("TaskName",  taskName,NULL);
	    strncpy(TaskName, taskName, sizeof(TaskName));

}

/****************************************************************************
 *                        MAIN TIMING CALIBRATION                           *
 ****************************************************************************/

ev_multi_int32 StdTimeCalVX6::Execute(void)
{
#define STORED_STATE_OFF  if (EV_CURTP -> GetSSFlag()) EV_CURTP -> SetSSFlag (FALSE);    // turn OFF stored state
#define STORED_STATE_ON   EV_CURTP -> SetSSFlag (TRUE);
    boolean StoredState = FALSE;    // save current status
    ev_multi_int32 Cal_result  = TRUE;
    CalOptInfo CalOptions;
    memset( &CalOptions, 0, sizeof( CalOptInfo ));

    CalOptions.tctype      = EVf_DiagCal;
    CalOptions.use_calfile  = FALSE;  //Not used in standard cal so set to default.
    CalOptions.calobj_info  = NULL;   //Not used in standard cal so set to default.
    CalOptions.ctmu_cal     = FXTMU_Cal;
    CalOptions.ctmu_vrf     = FXTMU_Verify;
    CalOptions.ctmu_vrf_mux     = FXTMU_TED_MUX_Verify;
    CalOptions.tmu_dp_cal   = FXTMP_DC_Cal;
    CalOptions.tmu_dp_vrf   = FXTMP_DC_Verify;
    CalOptions.pin_ps_capture   = Pin_PS_Capture_Cal;
    CalOptions.fail_ps_capture  = Fail_PS_Capture_Cal;
    CalOptions.span_adjust   = Vernier_Span_Cal;
    CalOptions.lb_cal        = Load_Board_Length_Measure;
    CalOptions.length_cal    = TP_Length_Measure;
    CalOptions.comp_align    = Comparator_Align;
    CalOptions.drive_align   = Driver_Align;
    CalOptions.group_offsets = Measure_Group_Offsets;
    CalOptions.savecal       = Save_Cal_File;
    CalOptions.ignoreprior = FALSE;
    CalOptions.rf_cal        = Rise_Fall_Cal;
    CalOptions.ss_cal        = Source_Sync_Cal;
    //CalOptions.TaskName = TaskName;
    strncpy( CalOptions.calTaskName, (const char*)TaskName, sizeof(CalOptions.calTaskName));
//    FILE* the_file;
//   the_file= fopen("/u/pyakovle/Dump/ParametersDump.txt","w");
//    DebugDump( the_file,0 );
//  fclose(the_file	);
    if (Test_Enable)
    {
        if (DiagPins_TH1.Valid() || DiagPins_TH2.Valid())
        {

            StoredState = EV_CURTP -> GetSSFlag();    // save current status
            STORED_STATE_OFF;

            if (DiagPins_TH1.Valid())
            {
                printf("\n\n\nStart of Diagnostic Timing Calibration on TestHead #1\n\n");
                int32 numpins = SetupTestHead(DiagPins_TH1, 1);
                TR_DEBUG1(TIMING_CAL, BIT_0, FALSE, "    Found %d pins in pin group on TestHead #1\n", numpins);

		if (!ev_StandardTiming(1, &DiagPins_TH1, &CompositeDrivePins_TH1, TRUE, CalOptions))
                    Cal_result = FALSE;
            }
            if (DiagPins_TH2.Valid())
            {
                printf("\n\n\nStart of Diagnostic Timing Calibration on TestHead #2\n\n");
                /*int32 numpins =*/ SetupTestHead(DiagPins_TH2, 2);
                TR_DEBUG1(TIMING_CAL, BIT_0, FALSE, "    Found %d pins in pin group on TestHead #2\n", numpins);

		if (!ev_StandardTiming(2, &DiagPins_TH2, &CompositeDrivePins_TH2, TRUE, CalOptions))
                    Cal_result = FALSE;
               /*numpins =*/ SetupTestHead(DiagPins_TH1, 1);  //Return context to TH1
            }
            EV_CURTP -> SetSSFlag (StoredState);             // return to previous stored state state
        }  //if any valid pins
        else
        {
            printf("\n**FAIL**\n");
            printf("***** No Valid Pins found! Timing Calibration not run! *****\n\n");
            Cal_result = FALSE;
        }
    }  //if Test_Enable

    if (!Cal_result)
        printf("\nStandard Timing Calibration Failed!\n\n");
   // EVt_TM_RETURN(Cal_result, EVt_result_colors);
    return Cal_result;
}

void StdTimeCalVX6::StartUp(void) 
{
}

boolean StdTimeCalVX6::ParamCheck(void) 
{ 
    return(TRUE);
}

void StdTimeCalVX6::Reset(void) 
{
}

void StdTimeCalVX6::Release(void) 
{
}

void StdTimeCalVX6::Help(void) 
{
}

void StdTimeCalVX6::ProgramLoad(void) 
{
}

void StdTimeCalVX6::ProgramUnLoad(void) 
{
}

void StdTimeCalVX6::ProcessStart(void) 
{
}

void StdTimeCalVX6::ProcessEnd(void) 
{
}

void StdTimeCalVX6::ResetRecover(void) 
{
}

const char* StdTimeCalVX6::CompileDate ()
 
{
    return __DATE__ " " __TIME__;
}
