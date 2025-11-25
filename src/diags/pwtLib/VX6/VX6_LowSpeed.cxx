//################################################################################
//
//   Copyrightxinger (C) Trillium A Division of LTX 2004. All rights reserved.
//
//   Module :   LowSpeed.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   This Test Methods is for LowSpeed test.
//
//################################################################################


#include "LowSpeed.hxx"
#include "breakOnFail.hxx"
#include "breakInTest.hxx"

#include <evxa/EVX_Types.hxx>

//*******************************************************************************/
//*************************Local variables***************************************/
//*******************************************************************************/

static const int32 OLD_IO_ON   = 0x00000C00;
static const int32 OLD_IO_OFF  = 0x00000800;
static const int32 OLD_DATA_HI = 0x00000300;
static const int32 OLD_DATA_LO = 0x00000200;

static const int32 FORCE_OFF = 0x00000020;
static const int32 IO_ON     = 0x00000023;
static const int32 IO_OFF    = 0x00000022;
static const int32 DATA_HI   = 0x0000002C;
static const int32 DATA_LO   = 0x00000028;
static const int32 CMP_MSK   = 0x0000C000;
static const int32 FL_CMP    = 0x00000000;
static const int32 CVL_CMP   = 0x00004000;
static const int32 CVH_CMP   = 0x00008000;
static const int32 ERR_CMP   = 0x0000C000;

static const int32 DRIVE_NORMAL = 0x00000048;
static const int32 DRIVE_ON     = 0x00000050;
static const int32 DRIVE_OFF    = 0x00000060;
static const int32 DRIVE_HI     = 0x0000000B;
static const int32 DRIVE_LO     = 0x0000000A;
static const int32 DRIVE_HI1    = 0x0000000C;
static const int32 DRIVE_LO1    = 0x0000000D;
static const int32 STAT_CMP_ONHI    = 0x00000020;
static const int32 STAT_CMP_ONLO    = 0x00000010;
static const int32 STAT_CMP_OFF     = 0x00000000;
static const int32 STAT_CMP_MSK     = 0x00000030;


BreakOnFail*       breakOnFail;
BreakInTest*       breakInTest;



//*******************************************************************************/
//*************************Main functions****************************************/
//*******************************************************************************/


void runLowSpeed(Vx6DiagContext& pwtctx)
{
   LowSpeed lowSpeed(pwtctx);
   lowSpeed.Execute();
}


LowSpeed::LowSpeed(Vx6DiagContext& Pwtctx):Vx6DiagTestObjectBase(Pwtctx),ctx(Pwtctx) {};


void LowSpeed::Execute()
{
   preExecute();

   for (int i = 0; i < pinInfo.endPin(); i++)
   {
      if (!pinInfo.isAvailable(i))
	 continue;
      if (!LSTest(i))
      {
	 NumberOfTests++;
      }
      else
      {
	 NumberOfFails++;
	 NumberOfTests++;
      }
   }
   postExecute();
}

                  
LowSpeed::~LowSpeed(){};


void LowSpeed::preExecute()
{ 
   if (GenericInt_1) 
   {
      fprintf(stdout, "   TestFunction = dcv_DriverStateLowSpeed\n");
      fprintf(stdout, "   Executing LowSpeed test\n");
      fprintf(stdout, "   Setting up data reporting \n");
   }
   if (ev_ts->TesterHWConfig.tester_config.GetTesterType() == EVX_VX5 )
      Criteria.setAttributeColumnTitle("FAFMTMD & PESTAT", "Bits Read"); 
   else 
      Criteria.setAttributeColumnTitle("FAFMTMD", "Bits Read");
   Criteria.setAttributeColumnWidth(10);
   Criteria.setTarget(CVL_CMP);
   Criteria.set(HexFormat); 
   FL_criteria.setTarget(FL_CMP);
   FL_criteria.set(HexFormat);
   CVH_criteria.setTarget(CVH_CMP);
   CVH_criteria.set(HexFormat);
   ONHI_criteria.setTarget(STAT_CMP_ONHI);
   ONHI_criteria.set(HexFormat); 
   ONLO_criteria.setTarget(STAT_CMP_ONLO);
   ONLO_criteria.set(HexFormat);
   OFF_criteria.setTarget(STAT_CMP_OFF);
   OFF_criteria.set(HexFormat);
 
   breakOnFail = BreakOnFail::create();
   breakInTest = BreakInTest::create();
    
}

void LowSpeed::postExecute()
{
   if (GenericInt_1) fprintf(stdout, "   Exiting LowSpeed test\n");
}

//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/


boolean LowSpeed::LSTest(int32 TCNum)
{
   char InfoBuf[256];

   if(GenericInt_1) fprintf( stdout, "-- Executing Low Speed Test...\n");
   boolean DidTestFail = FALSE;
   int32 Err;
   int32 HAA;
   tr_write_int(FAFMTMD, ~TCNum, OLD_DATA_LO, 0);  // ensure non-interference
   tr_write_int(FAFMTMD, ~TCNum, OLD_IO_OFF, 0);   // ensure non-interference

   breakInTest->now("Break before test", "Break before test");

   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_ON), 0);

   if (GenericInt_1){   
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_ON no mask:  0x%08X\n", HAA);
      sprintf(InfoBuf," Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON);
   }
  
   int32 RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);
   if (SimulateMode)
      RdRslt |= CVL_CMP;  
   DidTestFail = (boolean)(DidTestFail | (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   breakInTest->now(InfoBuf, "Break after test");

   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_OFF), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_OFF );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= FL_CMP;
   DidTestFail = (boolean)(DidTestFail | (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_ON), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= CVH_CMP;
   DidTestFail = (boolean)(DidTestFail | (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_OFF), 0);
   
   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n", DATA_HI | IO_OFF);
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= FL_CMP;
   DidTestFail = (boolean)(DidTestFail | (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_ON), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= CVH_CMP;
   DidTestFail = (boolean)(DidTestFail | (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_OFF), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n", DATA_LO | IO_OFF);
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= FL_CMP;
   DidTestFail = (boolean)(DidTestFail | (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_ON), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= CVL_CMP;
   DidTestFail = (boolean)(DidTestFail | (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_OFF), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_OFF );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= FL_CMP;
   DidTestFail = (boolean)(DidTestFail | (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_ON), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= CVH_CMP;
   DidTestFail = (boolean)(DidTestFail | (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_ON), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= CVL_CMP;
   DidTestFail = (boolean)(DidTestFail | (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_ON), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= CVH_CMP;
   DidTestFail = (boolean)(DidTestFail | (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_ON), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= CVL_CMP;
   DidTestFail = (boolean)(DidTestFail | (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_ON), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= CVH_CMP;
   DidTestFail = (boolean)(DidTestFail | (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_ON), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= CVL_CMP;
   DidTestFail = (boolean)(DidTestFail | (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_OFF), 0);

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_OFF );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= FL_CMP;
   DidTestFail = (boolean)(DidTestFail | (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   
   tr_write_int(FAFMTMD, ~TCNum, 0x0000002F, 0);  //  IO = ON ; DATA HI
   tr_write_int(FAFMTMD, ~TCNum, 0x0000002B, 0);  //  IO = ON ; DATA LO
   tr_write_int(FAFMTMD, ~TCNum, 0x00000022, 0);  //  IO = OFF ; DATA = FORCE OFF
   tr_write_int(FAFMTMD, ~TCNum, FORCE_OFF, 0);
   
   return(DidTestFail);
}  

/*******************************************************************/


boolean LowSpeed::JPICLSTest(int32 TCNum)
{
   char InfoBuf[256];


   if(GenericInt_2) fprintf( stdout, "-- Executing JPIC Low Speed Test...\n");

   boolean DidTestFail = FALSE;
   int32 Err;
   int32 HAA;
   tr_write_int(FAFMTMD, ~TCNum, OLD_DATA_LO, 0);  // ensure non-interference
   tr_write_int(FAFMTMD, ~TCNum, OLD_IO_OFF, 0);   // ensure non-interference
   tr_write_int(PEMODE, ~TCNum, 0x48, 0);   // ensure non-interference.  Set PEIC to normal mode
 
   breakInTest->now("Break before test", "Break before test");

   tr_write_int(PEMODE, ~TCNum, (DRIVE_LO | DRIVE_ON), 0);

   if (GenericInt_2){   
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_LO | DRIVE_ON );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_LO | DRIVE_ON no mask:  0x%08X\n", HAA);
      sprintf(InfoBuf," Write to PEMODE 0x%08X\n",DRIVE_LO | DRIVE_ON);
   }

   int32 RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);
   if (SimulateMode)
      RdRslt |= STAT_CMP_ONLO;  
   DidTestFail = (boolean)(DidTestFail | (!ONLO_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   breakInTest->now(InfoBuf, "Break after test");

   tr_write_int(PEMODE, ~TCNum, (DRIVE_LO | DRIVE_OFF), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_LO | DRIVE_OFF );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_LO | DRIVE_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK) ;

   if (SimulateMode)
      RdRslt |= STAT_CMP_OFF;
   DidTestFail = (boolean)(DidTestFail | (!OFF_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_HI | DRIVE_ON), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_HI | DRIVE_ON );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_HI | DRIVE_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_ONHI;
   DidTestFail = (boolean)(DidTestFail | (!ONHI_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_HI | DRIVE_OFF), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n", DRIVE_HI | DRIVE_OFF);
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_HI | DRIVE_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_OFF;
   DidTestFail = (boolean)(DidTestFail | (!OFF_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_HI1 | DRIVE_ON), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_HI1 | DRIVE_ON );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_HI1 | DRIVE_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_ONHI;
   DidTestFail = (boolean)(DidTestFail | (!ONHI_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_LO | DRIVE_OFF), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n", DRIVE_LO | DRIVE_OFF);
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_LO | DRIVE_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_OFF;
   DidTestFail = (boolean)(DidTestFail | (!OFF_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_LO1 | DRIVE_ON), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_LO1 | DRIVE_ON );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_LO1 | DRIVE_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_ONLO;
   DidTestFail = (boolean)(DidTestFail | (!ONLO_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_HI | DRIVE_OFF), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_HI | DRIVE_OFF );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_HI | DRIVE_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_OFF;
   DidTestFail = (boolean)(DidTestFail | (!OFF_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_HI | DRIVE_ON), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_HI | DRIVE_ON );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_HI | DRIVE_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_ONHI;
   DidTestFail = (boolean)(DidTestFail | (!ONHI_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_LO | DRIVE_ON), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_LO | DRIVE_ON );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_LO | DRIVE_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_ONLO;
   DidTestFail = (boolean)(DidTestFail | (!ONLO_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_HI1 | DRIVE_ON), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_HI | DRIVE_ON );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_HI1 | DRIVE_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_ONHI;
   DidTestFail = (boolean)(DidTestFail | (!ONHI_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_LO1 | DRIVE_ON), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_LO1 | DRIVE_ON );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_LO1 | DRIVE_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_ONLO;
   DidTestFail = (boolean)(DidTestFail | (!ONLO_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_HI | DRIVE_ON), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_HI | DRIVE_ON );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_HI | DRIVE_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_ONHI;
   DidTestFail = (boolean)(DidTestFail | (!ONHI_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_LO | DRIVE_ON), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_LO | DRIVE_ON );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_LO | DRIVE_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & STAT_CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_ONLO;
   DidTestFail = (boolean)(DidTestFail | (!ONLO_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));

   tr_write_int(PEMODE, ~TCNum, (DRIVE_HI1 | DRIVE_OFF), 0);

   if(GenericInt_2){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to PEMODE 0x%08X\n",DRIVE_HI1 | DRIVE_OFF );
      HAA = tr_read_int(TPA_0, PESTAT, ~TCNum, &Err);
      printf (" Read PESTAT  DRIVE_HI1 | DRIVE_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, PESTAT, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= STAT_CMP_OFF;
   DidTestFail = (boolean)(DidTestFail | (!OFF_criteria.equal(TCNum,"PESTAT 0x30", RdRslt)));


   tr_write_int(PEMODE, ~TCNum, DRIVE_ON | DRIVE_HI, 0);  //  IO = ON ; DATA HI
   tr_write_int(PEMODE, ~TCNum, DRIVE_ON | DRIVE_LO, 0);  //  IO = ON ; DATA LO
   tr_write_int(PEMODE, ~TCNum, DRIVE_NORMAL, 0);  //  IO = OFF ; DATA = OFF

   return(DidTestFail);
}

