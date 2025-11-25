////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007 by LTX,                 //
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
// Module:  tmuCalVer.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "tmuCalVer.hxx"
#include "tmuCalVer.mid"

//------------------------------------------------------------------------------

#define FXTMU_TEST_METHOD (1)
#include "FXTMU_Calibration.cxx"

//------------------------------------------------------------------------------
static int loadCalData( const unsigned int testhead  )
{
// The following code was copied & adapted from FX1_ev_load_std_cal.cxx

     int retval = 0;

     //
     // Begin Code for Loading CTMU Calibration Factors
     //
     // Get board revisions, etc.
     char board_SN[TMU_Board_Count][TMU_bufSize];
     char board_rev[TMU_Board_Count][TMU_bufSize];
     char board_partNum[TMU_Board_Count][TMU_bufSize];
     char board_version[TMU_Board_Count][TMU_bufSize];
     bool installedTMU[TMU_Board_Count];
     
     EVm_InstalledTMUs(installedTMU);
     EVm_ReadBoardInfo(board_SN, board_rev, board_partNum, board_version);
     
     if (installedTMU[0] || installedTMU[1] || installedTMU[2] || installedTMU[3]) 
     {
        VFile  cal(512, "TimeCal::CTMU_Calibration", TRUE);
        TMU_CalValues ctmuCalFactors;
        if (cal.fileopen("CTMU", testhead, "r")) 
        {
           printf("Loading TMU cal data \n");

           ctmuCalFactors.ascii_read(cal.file);
           //
           // Check to see that the Serial Numbers match
           for (int tmuBoard = 0; tmuBoard < TMU_Board_Count; tmuBoard++)
           {
               if (installedTMU[tmuBoard] && strncmp (board_SN[tmuBoard], ctmuCalFactors.board_SN[tmuBoard], TMU_bufSize))
                  printf("***WARNING*** system_reset -- TMU S/N %s for crate%d does not match TMU S/N %s stored in TMU calibration file!\n",
                         board_SN[tmuBoard], tmuBoard, ctmuCalFactors.board_SN[tmuBoard]);
           }
           // Pass calibration values into the TMU Driver
           EVm_LoadTMUCalFactors(&ctmuCalFactors);
           cal.fileclose();
        }
        else
           printf ("TMU found, but TMU calibration file not present\n");
     }
     else
        TR_DEBUG0(STD_CAL, BIT_0, FALSE, "CTMU Not Found. CTMU Calibration Factors not loaded.");
       
     //End Code for Loading CTMU Calibration Factors

     return retval;
} // loadCalData()


//------------------------------------------------------------------------------
tm_rslt tmuCalVer::Execute( void )
{
  // The loadboard was installed by a previous flowtool node.

  const unsigned int testhead = 1;
  tm_rslt retVal;

  if (!Enable_LevelsCalVer)
    return NO_TEST;

  g_debug_retry_invert = 0;
  g_debug_retry_calpoint = 0;
  g_debug_enable_levelSearchDump = false;
  g_debug_enable_ovi_measure = false;
  g_debug_enable_regDump     = false;
  if (Enable_debug)
  {
    if (NumberFailRepeatsOnInvert > 0)
      g_debug_retry_invert = NumberFailRepeatsOnInvert;

    if (NumberFailRepeatsOnCalpoint > 0)
      g_debug_retry_calpoint = NumberFailRepeatsOnCalpoint;

    g_debug_enable_ovi_measure      = Enable_OviMeasureAtCalpoint;
    g_debug_enable_regDump          = Enable_RegisterDump;
    g_debug_enable_levelSearchDump  = Enable_LevelSearchDump;
  }

  int calDataStatus = loadCalData(testhead);

  FXTMP_Calibration LevelsVrf(
    /* int32 th            */ testhead,
    /* boolean verify_mode */ LevelsVerifyMode);

  retVal = LevelsVrf.Execute();

  EVm_SetTMUNominalCalFactors();

  return retVal;

} // tmuCalVer::Execute */

//------------------------------------------------------------------------------
void tmuCalVer::MakeReady( EVt_MethodStages  )
{
} // tmuCalVer::MakeReady */

//------------------------------------------------------------------------------
void tmuCalVer::StartUp( void )
{
} // tmuCalVer::StartUp */

//------------------------------------------------------------------------------
boolean tmuCalVer::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // tmuCalVer::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue tmuCalVer::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // tmuCalVer::RTParamCheck */

//------------------------------------------------------------------------------
void tmuCalVer::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // tmuCalVer::Reset */

//------------------------------------------------------------------------------
void tmuCalVer::Release( void )
{
} // tmuCalVer::Release */

//------------------------------------------------------------------------------
void tmuCalVer::Help( void )
{
} // tmuCalVer::Help */

//------------------------------------------------------------------------------
void tmuCalVer::ProgramLoad( void )
{
} // tmuCalVer::ProgramLoad */

//------------------------------------------------------------------------------
void tmuCalVer::ProgramUnLoad( void )
{
} // tmuCalVer::ProgramUnLoad */

//------------------------------------------------------------------------------
void tmuCalVer::ProcessStart( void )
{
} // tmuCalVer::ProcessStart */

//------------------------------------------------------------------------------
void tmuCalVer::ProcessEnd( void )
{
} // tmuCalVer::ProcessEnd */

//------------------------------------------------------------------------------
void tmuCalVer::ResetRecover( void )
{
} // tmuCalVer::ResetRecover */

//------------------------------------------------------------------------------
const char* tmuCalVer::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // tmuCalVer::CompileDate */

