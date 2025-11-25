////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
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
// Module:  SyncClocC0.cxx
//
// Purpose: TestMethod file for PECFX checker
//
// History:
//          060210  htc  Rev. 1.0  Created 
//          060213 -mpb- Rev. 1.1  Changed datalogger to global object.
//          060308 -mpb- Rev. 1.2  SPR 105949 - Implement Dave B. rewrite of this test.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//          071104 -htc- Rev. 3.0  Convert test to use dcv pattern loader
////////////////////////////////////////////////////////////////////////////////////

#include "SyncClockC0.hxx"
#include "SyncClockC0.mid"
#include "diagOpVar.hxx"
#include "diagRunPattern.hxx"
#include "diagLoaders.hxx"
#include "diagFindFile.hxx"
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>
#include "fxdig_check_wrappers.h"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup
#include "include/dev/UTLWaveformSupport.h"
#include "include/user/UnisonInclude.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
// Local Utilities
//---------------------------------------------/
static void burstHere (DiagNormalRun& ExecPatt, DiagLoaders& load,const char * labelName, int channel);
static void testDriveForClocks (DiagNormalRun& ExecPatt, DiagLoaders& load, char* HIGH, char* LOW,const MSD_TSET_CLK& t0c0, DiagPinInfo& pinInfo, int cmp, int &NumTests, int &NumFails, int bdtype = 0);
static void setupPinClock(int tchan, boolean sync_clock = TRUE, boolean sync_slave = TRUE );
static void checkResults(int cmp, int drv, MSD_TSET_CLK t0c0, int pattern, int &NumTests, int &NumFails );
static void connectChannels (int channel_drive, int channel_comp,  DiagPinInfo& pinInfo, const MSD_TSET_CLK& t0c0, int bdtype = 0);
static void DisconnectRelays(DiagPinInfo& pinInfo);
static void C0T0_testInit(DiagPinInfo& pinInfo, int bdtype = 0);
static  int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk = Clk0, dcv_Boardtype Bdtype = dcv_PEC);    
//---------------------------------------------//
namespace
{
   char PatternFile_arg[3][128] = {"'PatC0Test.pat'", "'PatC0Test_HD.pat'", "'PatC0Test.pat'"};
   char TimingFile_arg[3][128] = {"''", "''", "''"};
   char SequenceTable_arg[3][128] = {"'HIGH'", "'HIGH_HD'", "'HIGH'"};
  char SequenceTable_1_arg[3][128] = {"'LOW'", "'LOW_HD'","'LOW'"};
   dcv_Boardtype BoardType_arg[3] = {dcv_PEC16, dcv_PECFX2, dcv_PECFXHV };
   BaseSymbol* PreMicroflow_arg[3]  = {NULL, NULL, NULL};
   BaseSymbol* PostMicroflow_arg[3] = {NULL, NULL, NULL};

    //boolean Global_Fail_arg[2] = {FALSE, FALSE};
    //boolean Cycle_Count_arg[2] = {FALSE, FALSE};
    boolean NoMarkerCal_arg[3] = {TRUE, TRUE, TRUE};
    dcv_Clksel RefClock_arg[3] = {Clk0, Clk0, Clk0};
    //int GenericInt_arg[2] = {0, 0}; //???

    int boardType = -1;
    const char *subTstTitle[] = {"PEC16_CheckC0", "PECHD_CheckC0", "PECHV_CheckC0"};
};
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
tm_rslt SyncClockC0::Execute( void )
{
   XS_VerifyPinGroup(PinUT);

#if 0
   EVt_global_result = NO_TEST;
   boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); 
   EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); 
   EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); 
   EV_String*                          SequenceTable_arg    = ( EV_String* )SequenceTable.GetArray(); 
   EV_String*                          SequenceTable_1_arg  = ( EV_String* )SequenceTable_1.GetArray(); 
   boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); 
   dcv_Clksel*                         RefClock_arg         = ( dcv_Clksel* )RefClock.GetArray(); 
   dcv_Boardtype*                      BoardType_arg        = ( dcv_Boardtype* )BoardType.GetArray(); 
   int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); 
   int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); 
   tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); 
   const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); 
   BaseSymbol**                        PreMicroflow_arg     = ( BaseSymbol** )PreMicroflow.GetArray(); 
   BaseSymbol**                        PostMicroflow_arg    = ( BaseSymbol** )PostMicroflow.GetArray(); 
   int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); 
   int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); 
   int                                 number_of_columns    = TestEnable.GetNumOfElements();
#endif

   int                                NumberOfTests_arg[3] = {0, 0, 0};  //  = ( int* )NumberOfTests.GetArray();
   int                                NumberOfFails_arg[3] = {0, 0, 0};  //  = ( int* )NumberOfFails.GetArray();
   int                                number_of_columns    = 3;       //TestEnable.GetNumOfElements();

   int column = 0;
   for (column = 0; column < number_of_columns; column++)
   {
      NumberOfTests_arg[column] = 0;
      NumberOfFails_arg[column] = 0;
   }
   TotalTests = 0;
   TotalFails = 0;
   char  title[256];
   //int	  channel  = 0;
   //int	  pec_slot = 0;
   int	  i        = 0, pin = 0;
   int	  Head     = 0;
   //int32  expected = 0;
   DiagNormalRun   execPatt;
   DiagPinInfo     pinInfo(Head,PinUT);
   DiagOpVar       StoredState("MsdStoredState", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   msdStoredState(StoredState.Boolean());
   NewString       PatFile;
   NewString       TmgFile;
   NewString       SeqTbleName;
   NewString       SeqTbleName1;
   DiagLoaders     load;
   DLog.SetFormat(HexFormat);
   DLog.SetParameters(1, 0, 1024);
//    DLog.SetTestTitle("digital_ck:Pec_SyncClockC0Test");
   //sprintf(title,"digital_ck:%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
   sprintf(title,"digital_ck:CheckC0");
   DLog.SetTestTitle(title);
   DLog.setTestIDIncrement(0);

   setupHV_Pins(PinUT);

   dclLevelInit(PinUT);
   setupMsdMode(PinUT, TRUE);

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////
   DiagSupportLib::GetTaskParameter("BoardType", boardType, dcv_PEC16);

   column = (boardType == dcv_PEC16) ? 0 : (boardType == dcv_PECFX2) ? 1 : 2 /*PECHV*/;
   //for (column = 0; column < number_of_columns; column++)
   {
	   DLog.DispSubTitle(subTstTitle[column]);
      DiagNormalRun ExecPatt(PreMicroflow_arg[column], PostMicroflow_arg[column]);
      removeQuotes(PatternFile_arg[column], PatFile);
      removeQuotes(TimingFile_arg[column], TmgFile);
      removeQuotes(SequenceTable_arg[column], SeqTbleName);
      removeQuotes(SequenceTable_1_arg[column], SeqTbleName1);
      int entries = Entries(pinInfo, BdEnumToBd(BoardType_arg[column]));


      //////////////////////////////////////////////////////////////////////////////////////////////
      // Check for test enable 
      /////////////////////////////////////////////////////////////////////////////////////////////
      
      //if (!TestEnable_arg[column]) continue;
      //if (tr_sp->reset_flag != EVs_RUN_MODE)  EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
      
      //DLog.DispSubTitle((char*)(EV_NS(evc_RunTime::GetTestColTitle(column))));
      
      
      //////////////////////////////////////////////////////////////////////////////////////////////
      // Test C0/T0 Test 
      //////////////////////////////////////////////////////////////////////////////////////////////
      
      loadFile(load, PatFile, TmgFile, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column],BoardType_arg[column]); 
      
      C0T0_testInit(pinInfo, BdEnumToBd(BoardType_arg[column]));
      // If we use two comparator channels and the test did not fail, this means that we have covered at least all of the drivers on the card.
      // If we do have any failure, the loop keeps going till sixteen 
      int chanCnt = 0;
      DLog.setTestIDIncrement(0);
      
      for (i = 0; i < entries; i++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         
         //pec_slot = PinToTestHeadSlot(pin);
         
        
         if (/*(!(EV_CURTP->GetDlogFilter() == EV_FILTER_ON)) && */((chanCnt % PINS_PER_PE) == 0))
            DLog.Printf(".");
         
         testDriveForClocks (ExecPatt, load, SeqTbleName, SeqTbleName1, MSD_C0_CLK, pinInfo, pin, NumberOfTests_arg[column], NumberOfFails_arg[column],BdEnumToBd(BoardType_arg[column]));
         chanCnt++;
      }
      DLog.setTestIDIncrement(1);
      DLog.Printf("\n");
      
      /////////////////////////////////////////////////////////////////////////////////
      // Clean up and pattern unload
      /////////////////////////////////////////////////////////////////////////////////
      if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
      forceIdle();
      disconnectRelays();
      EVt_delay(0.1, "Delay added", __FILE__, __LINE__);//    WaitmSec(100);
      clearPatternTimingfileNames();
     
      tr_write_int(CBALL, ~0, 0x3, 0);
      tr_write_int(VXSCMD, ~0, 0x4AA, 0);  //Make sure sync clock mode is deselected
      tr_write_int(CBALL, ~0, 0x2, 0);
      
      /////////////////////////////////////////////////////////////////////////////////
      // DLOG Final Test results
      /////////////////////////////////////////////////////////////////////////////////
      TotalTests += NumberOfTests_arg[column];
      TotalFails += NumberOfFails_arg[column];
      //DLog.DisplayFailPins();
   }
   //DLog.DisplayTestSummary();
   
   //EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
   
   //EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
   return((tm_rslt)FALSE);
} // SyncClockC0::Execute */
void SyncClockC0::setupTask(evc_Pgid testPins)
{
    PinUT = testPins;
}
void MsdSyncClkC0Chk::TaskSetup(const utl_IPinML&)
{
    taskSel = -1;
    debugEnable = false;

    DiagSupportAPI::GetTaskParameter("TaskSel", taskSel, -1);
    DiagSupportAPI::GetTaskParameter("TmbdDebugEnable", debugEnable, false);
}

void MsdSyncClkC0Chk::TaskCleanup(const utl_IPinML& iPins)
{
   std::unique_ptr<SyncClockC0> inst(new SyncClockC0);

   inst->setupTask(iPins.GetPgid());
   inst->Reset();
}
//////////////////////////////////////
// Local functions                  //
//----------------------------------//
static void unmaskTestedPins(DiagPinInfo& pinInfo, int bd)
{
   write_int(FAPFM, getValidPins(pinInfo, 0), 0xFFFFFFFF,0);
   write_int(FAPFM, getValidPins(pinInfo, bd), 0xAAAAAAAA,0);
}
static void C0T0_testInit(DiagPinInfo& pinInfo, int bdtype)
{
   //				   T0			    		                                   T0					
   //				   C0			    		     C0 					       C0
   //				   |  |  |	|  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |	
   //                 0  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16 17 18 19 20
   //
   // Compare_Window ______________________________________________|~~|______________
   //
   //
   // Drive channel References T0
   // Drive_Data  _______|~~~~~~~~~~~~~~~~~|_________________________________________
   //
   // Drive channel References C0
   // Drive_Data  _______|~~~~~~~~~~~~~~~~~|____________|~~~~~~~~~~~~~~~~~|__________

   unmaskTestedPins(pinInfo, bdtype);
//                     unMasPkins(PinUT);
   
   firstFail(MSD_FIRST_FAIL_CONTINUE);	
   /*
       case dcv_PEC:     return 0;
       case dcv_PECFX:   return 1;
       case dcv_PECFXHV: return 2;
       case dcv_PECHS:   return 3;
       case dcv_PECFX2:  return 4;
       case dcv_PEC16:   return 8;

   if (bdtype==2)
      std::cout<<"bdtype ="<<bdtype <<" it is a PECFXHV"<<endl;
   else
      std::cout<<"bdtype ="<<bdtype <<" it is NOT a PECFXHV"<<endl;
*/  

   // Initialize all channels DCL Levels
   if (bdtype==2){
      write_float(PECVH,  getValidPins(pinInfo, bdtype), 1.1, __FILE__, __LINE__);
      write_float(PECVL,  getValidPins(pinInfo, bdtype), 0.7, __FILE__, __LINE__);
      write_float(PEDVH,  getValidPins(pinInfo, bdtype), 3.6, __FILE__, __LINE__);
   }	 
   else{
      write_float(PECVH,  getValidPins(pinInfo, bdtype), 0.9, __FILE__, __LINE__);  //1.1
      write_float(PECVL,  getValidPins(pinInfo, bdtype), 0.5, __FILE__, __LINE__);  //0.8
      write_float(PEDVH,  getValidPins(pinInfo, bdtype), 2.8, __FILE__, __LINE__);
   }	 

   write_float(PEDVL,  getValidPins(pinInfo, bdtype), 0.0, __FILE__, __LINE__);	 
   write_float(PEVREF, getValidPins(pinInfo, bdtype), 0.9, __FILE__, __LINE__);
   write_int(PERLY, getValidPins(pinInfo, bdtype), 0xAA, __FILE__, __LINE__);   //Open all relays

   EVt_delay(0.002, "Delay added", __FILE__, __LINE__);//    WaitmSec(2);

   // Mask global fails on all pins
   tr_write_int(FCMASKA, ~0, 0xffffffff, 0);
}  //C0T0_testInit


static void connectChannels (int channel_drive,
                             int channel_comp,
                             DiagPinInfo& pinInfo,
                             const MSD_TSET_CLK& t0c0, int bdtype)
{
   //boolean CLOSE = TRUE, OPEN  = FALSE;
   char buff[120];
   int entries = Entries(pinInfo, bdtype);
   DisconnectRelays(pinInfo);
   EVt_delay(0.002, "Delay added", __FILE__, __LINE__);

   int i;
   int pin = -1;
   for (i = 0; i < entries; i++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      pin = pinAvailable(pinInfo, i, bdtype);
      EV_Pgid pid = TCH(pin);

      if ((pin % PINS_PER_PE) == (channel_comp % PINS_PER_PE))
      {
         setPinState(pid,MSD_ZERO);
         tr_write_int(PERLY,   ~pin,          0x30, 0);              
         tr_write_int(PERLY,   ~pin,          0xc, 0);              
         tr_write_int(PERLY,   ~pin,          0x3, 0);              
         EVt_delay(0.005, "Delay added", __FILE__, __LINE__);//    WaitmSec(5);
         
         sprintf(buff, "compare @ch %i", pin);
      }
      else if ((pin % PINS_PER_PE) == (channel_drive % PINS_PER_PE))
      {
         setupPinClock(pin, (t0c0 == MSD_C0_CLK) ? TRUE : FALSE);
         tr_write_int(PERLY,   ~pin,          0x30, 0);              
         tr_write_int(PERLY,   ~pin,          0xc, 0);              
         tr_write_int(PERLY,   ~pin,          0x3, 0);              
         EVt_delay(0.005, "Delay added", __FILE__, __LINE__);//    WaitmSec(5);
   
         sprintf( buff, "drive @ch %i", pin);
      }
   }
}  //connectChannels
static void setupPinClock(int tchan, boolean sync_clock, boolean sync_slave )
{
   int Num_Pins_per_PATGEN = 4;
   int32 vxscmdWrMask = 0x4AA;
   int32 vxscmd = 0;
   vxscmd |= (1 << (2 * (tchan % Num_Pins_per_PATGEN))) |
             ((sync_clock ? 1 : 0) << (sync_slave ? 8 : 9)) |
             vxscmdWrMask;
   tr_write_int(VXSCMD, ~tchan, vxscmd,0);
}
static void DisconnectRelays(DiagPinInfo& pinInfo)
{
   write_int(PERLY, ~getValidPins(pinInfo, 0), 0xAA, __FILE__, __LINE__);
}

static void testDriveForClocks (DiagNormalRun& ExecPatt, DiagLoaders& load, char* HIGH, char* LOW, const MSD_TSET_CLK& t0c0, DiagPinInfo& pinInfo, int cmp, int &NumTests, int &NumFails, int bdtype)
{
   //const float RELAY_BOUNCE = 1;// mSec was 4 DLB
  // int	   Head = 0, i = 0;
   int  i = 0;
   int32 numChans = 0;
   int32 pinNum;
   int32 compareChannel = cmp;
   int32 driveChannel;
   char msgBuff[128];
   int entries = Entries(pinInfo, bdtype);
   DiagCriteriaInt log;

   sprintf (msgBuff,"    Compare @ CH %d C0 Test ...\n", compareChannel);
   log.dlog_printf(msgBuff);

   for (i = 0; i < entries; i++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      pinNum = pinAvailable(pinInfo, i, bdtype);

      driveChannel = pinNum;

      if (PinToTestHeadSlot(driveChannel) != PinToTestHeadSlot(cmp))
         continue;

      //This is to allow compare channel 15 to be tested by channel 0
      if ((compareChannel != 15) || (driveChannel != 0))
      {
         if ((((driveChannel - 1) % PINS_PER_PE) != (compareChannel % PINS_PER_PE)) || 
             (abs(driveChannel - compareChannel) > PINS_PER_PE))
            continue; // meaningless state
      }

      connectChannels (driveChannel, cmp, pinInfo, t0c0, bdtype);

      const int	COMP_HIGH =0,COMP_LOW =1;

      int pattern;
      for(pattern = 0; pattern <= 1; pattern++) //2 Patterns: Expect HIGH and Expect LOW
      {
         switch(pattern)//Set the compare edge in correspoding part of T0 period
         {
            case COMP_HIGH:
            burstHere (ExecPatt, load, HIGH, compareChannel);
            break;
            case COMP_LOW:
            burstHere (ExecPatt, load, LOW, compareChannel);
            break;
         } // switch

         checkResults(cmp, driveChannel, t0c0, pattern, NumTests, NumFails);  //Check the results
      } // for

      numChans++;
      setupPinClock(cmp);
      disconnectRelays();
   }  //Pin loop
}  //testDriveForClocks


static void checkResults(int cmp, int drv, MSD_TSET_CLK t0c0, int pattern, int &NumTests, int &NumFails)
{
   //int32 globalFailmask = 0x10001;
   const int COMP_HIGH = 0, COMP_LOW = 1;
   char msgBuff[110]; 
   char testinfo[128];
   //char PART[2][8] = {"first", "second"};
   //char COMPARE[2][8] = {"high", "low"};
   boolean expect_failure = FALSE;
   int32 cmpChan = cmp;

   sprintf (msgBuff,"            Drv %d Cmp %d Global fail", drv, cmp );
   sprintf(testinfo," ");
   switch (t0c0)  
   {
      case MSD_T0_CLK:  
      switch(pattern)
      {
         case COMP_HIGH:   //All vectors should pass
         expect_failure = FALSE;
         strcat(testinfo, "T0 Comp HI");
         break;
         case COMP_LOW:    //All vectors should fail
         expect_failure = TRUE; 
         strcat(testinfo, "T0 Comp LOW");
         break;
      }
      break;
      case MSD_C0_CLK:  
      switch(pattern)
      {
         case COMP_HIGH:  //All vectors should pass
         expect_failure = FALSE; 
         strcat(testinfo, "C0 Comp HI");
         break;
         case COMP_LOW:   //All vectors should fail
         expect_failure = TRUE;
         strcat(testinfo, "C0 Comp LO");
            break;
      }
      break;
   }  //switch (t0c0)

   strcat(msgBuff, EV_NS(testinfo));

   if (tr_sp->reset_flag != EVs_RUN_MODE) return;

   int expected = (expect_failure == TRUE) ? 1 : 0; 
   int fail_flag = tr_sp->hwp_to_hw ? 
                   ((tr_read_int(TPA_0, FAFPIN, ~cmpChan, 0) & (1 << (cmpChan % PINS_PER_PE))) ? 1 : 0) : 
                   expected;
  
   if (!DLog.Equal(cmpChan, fail_flag, expected, msgBuff))
   {
      strcat(msgBuff, " - Halt On Error!");
      DLog.HaltOnError(msgBuff);
      NumTests++;
      NumFails++;
   }
   else
   {
      strcat(msgBuff, " - Halt On Test!");
      DLog.HaltOnTest(msgBuff);
      NumTests++;
   }
}  //checkResults


static void burstHere (DiagNormalRun& ExecPatt, DiagLoaders& load,const char * labelName, int channel)
{
   char bchannel[20];
   
   sprintf( bchannel, "%s%i", labelName, (channel%PINS_PER_PE)+1);
   
   load.setSequence(bchannel);
   ExecPatt.start(0x3000);
} // burstHere

//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile,
             DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, dcv_Boardtype Bdtype) { 

   boolean  loaded = FALSE; 

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

  loaded = load.both(PatFile, &pinInfo, TmgFile, noMker, refclk, BdEnumToBd(Bdtype));

 
  return loaded ;
}

//------------------------------------------------------------------------------
void SyncClockC0::MakeReady( EVt_MethodStages  )
{
} // SyncClockC0::MakeReady */

//------------------------------------------------------------------------------
void SyncClockC0::StartUp( void )
{
} // SyncClockC0::StartUp */

//------------------------------------------------------------------------------
boolean SyncClockC0::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // SyncClockC0::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue SyncClockC0::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // SyncClockC0::RTParamCheck */

//------------------------------------------------------------------------------
void SyncClockC0::Reset( void )
{
} // SyncClockC0::Reset */

//------------------------------------------------------------------------------
void SyncClockC0::Release( void )
{
} // SyncClockC0::Release */

//------------------------------------------------------------------------------
void SyncClockC0::Help( void )
{
} // SyncClockC0::Help */

//------------------------------------------------------------------------------
void SyncClockC0::ProgramLoad( void )
{
} // SyncClockC0::ProgramLoad */

//------------------------------------------------------------------------------
void SyncClockC0::ProgramUnLoad( void )
{
} // SyncClockC0::ProgramUnLoad */

//------------------------------------------------------------------------------
void SyncClockC0::ProcessStart( void )
{
} // SyncClockC0::ProcessStart */

//------------------------------------------------------------------------------
void SyncClockC0::ProcessEnd( void )
{
} // SyncClockC0::ProcessEnd */

//------------------------------------------------------------------------------
void SyncClockC0::ResetRecover( void )
{
} // SyncClockC0::ResetRecover */

//------------------------------------------------------------------------------
const char* SyncClockC0::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // SyncClockC0::CompileDate */

