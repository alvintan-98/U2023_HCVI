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
//#include "breakOnFail.hxx"
//#include "breakInTest.hxx"


#if !defined(CHECKER_DLOG_HXX)
#include <checker_dlog.hxx>
#endif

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


//static BreakOnFail*       breakOnFail;
//static BreakInTest*       breakInTest;
static int32 tb_TCNum = 0;
static int32 tb_rdbak = 0;
static int32 tb_Err;
static int tb_GenericInt_1;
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
   Criteria.setTestIDIncrement(0);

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
   Criteria.setTestIDIncrement(1);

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
   if (GenericInt_3)
   {
      tr_write_int(CBALL, ~0, 0x3, 0);
      tr_write_int(PERLY, ~0, 0x3, 0);
      tr_write_int(CBALL, ~0, 0x2, 0);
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

 ////  breakOnFail = BreakOnFail::create();
 //// breakInTest = BreakInTest::create();

}

void LowSpeed::postExecute()
{
   if (GenericInt_1) fprintf(stdout, "   Exiting LowSpeed test\n");
   if (GenericInt_3)
   {
      tr_write_int(CBALL, ~0, 0x3, 0);
      tr_write_int(PERLY, ~0, 0x2, 0);
      tr_write_int(CBALL, ~0, 0x2, 0);
   }

}

//*********************************************************************************/
//********************************* Debug  Loops **********************************/
//*********************************************************************************/
static const char *BPLowSpeed = {
" At Breakpoint For Test\n\
  Loop1 =            Reset  State to DATA_LO | IO_ON \n\
  Loop2 =  DATA_LO | IO_ON  state to DATA_LO | IO_OFF \n\
  Loop3 =  DATA_LO | IO_OFF state to DATA_HI | IO_ON \n\
  Loop4 =  DATA_HI | IO_ON  state to DATA_HI | IO_OFF \n\
  Loop5 =  DATA_HI | IO_OFF state to DATA_HI | IO_ON \n\
  Loop6 =  DATA_HI | IO_ON  state to DATA_LO | IO_OFF \n\
  Loop7 =  DATA_LO | IO_OFF state to DATA_LO | IO_ON \n\
  Loop8 =  DATA_LO | IO_ON  state to DATA_HI | IO_OFF \n\
  Loop9 =  DATA_HI | IO_OFF state to DATA_HI | IO_ON \n\
  Loop10 = DATA_HI | IO_ON  state to DATA_LO | IO_ON \n\
  Loop11 = DATA_LO | IO_ON  state to DATA_HI | IO_ON \n"
};


static boolean Loop1(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: Reset State to DATA_LO | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: Reset State to DATA_LO | IO_ON\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop: Reset State to DATA_LO | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "End Loop: Reset State to DATA_LO | IO_ON\n");
	}
    else //************ Reset to DATA_LO | IO_ON Loop *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, OLD_DATA_LO, 0);  // ensure non-interference
	tr_write_int(FAFMTMD, ~tb_TCNum, OLD_IO_OFF, 0);   // ensure non-interference Reset

	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_LO | IO_ON), 0); //Write Data

        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);

	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}

static boolean Loop2(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: From DATA_LO | IO_ON state to DATA_LO | IO_OFF (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: From DATA_LO | IO_ON state to DATA_LO | IO_OFF\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop: From DATA_LO | IO_ON state to DATA_LO | IO_OFF (With Delay)\n");
	else
		fprintf(stdout, "End Loop: From DATA_LO | IO_ON state to DATA_LO | IO_OFF\n");
	}
    else //************ From DATA_LO | IO_ON state to DATA_LO | IO_OFF Loop *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_LO | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_LO | IO_OFF), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}
static boolean Loop3(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: From DATA_LO | IO_OFF state to DATA_HI | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: From DATA_LO | IO_OFF state to DATA_HI | IO_ON\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop: From DATA_LO | IO_OFF state to DATA_HI | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "End Loop: From DATA_LO | IO_OFF state to DATA_HI | IO_ON\n");
	}
    else //************ From DATA_LO | IO_OFF state to DATA_HI | IO_ON Loop *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_LO | IO_OFF), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}
static boolean Loop4(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: From DATA_HI | IO_ON state to DATA_HI | IO_OFF (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: From DATA_HI | IO_ON state to DATA_HI | IO_OFF\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop: From DATA_HI | IO_ON state to DATA_HI | IO_OFF (With Delay)\n");
	else
		fprintf(stdout, "End Loop: From DATA_HI | IO_ON state to DATA_HI | IO_OFF\n");
	}
    else //************ From DATA_HI | IO_ON state to DATA_HI | IO_OFF *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_OFF), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}
static boolean Loop5(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: From DATA_HI | IO_OFF state to DATA_HI | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: From DATA_HI | IO_OFF state to DATA_HI | IO_ON\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop: From DATA_HI | IO_OFF state to DATA_HI | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "End Loop: From DATA_HI | IO_OFF state to DATA_HI | IO_ON\n");
	}
    else //************ From DATA_HI | IO_OFF state to DATA_HI | IO_ON *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_OFF), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}
static boolean Loop6(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: From DATA_HI | IO_ON state to DATA_LO | IO_OFF (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: From DATA_HI | IO_ON state to DATA_LO | IO_OFF\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop: From DATA_HI | IO_ON state to DATA_LO | IO_OFF (With Delay)\n");
	else
		fprintf(stdout, "End Loop: From DATA_HI | IO_ON state to DATA_LO | IO_OFF\n");
	}
    else //************ From DATA_HI | IO_ON state to DATA_LO | IO_OFF *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_LO | IO_OFF), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}

static boolean Loop7(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: From DATA_LO | IO_OFF state to DATA_LO | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: From DATA_LO | IO_OFF state to DATA_LO | IO_ON\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop: From DATA_LO | IO_OFF state to DATA_LO | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "End Loop: From DATA_LO | IO_OFF state to DATA_LO | IO_ON\n");
	}
    else //************ From DATA_LO | IO_OFF state to DATA_LO | IO_ON *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_LO | IO_OFF), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_LO | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}
static boolean Loop8(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: From DATA_LO | IO_ON state to DATA_HI | IO_OFF (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: From DATA_LO | IO_ON state to DATA_HI | IO_OFF\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop: From DATA_LO | IO_ON state to DATA_HI | IO_OFF (With Delay)\n");
	else
		fprintf(stdout, "End Loop: From DATA_LO | IO_ON state to DATA_HI | IO_OFF\n");
	}
    else //************ From DATA_LO | IO_ON state to DATA_HI | IO_OFF *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_LO | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_OFF), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}
static boolean Loop9(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: From DATA_HI | IO_OFF state to DATA_HI | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: From DATA_HI | IO_OFF state to DATA_HI | IO_ON\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop: From DATA_HI | IO_OFF state to DATA_HI | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "End Loop: From DATA_HI | IO_OFF state to DATA_HI | IO_ON\n");
	}
    else //************ From DATA_HI | IO_OFF state to DATA_HI | IO_ON *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_OFF), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}
static boolean Loop10(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: From DATA_HI | IO_ON state to DATA_LO | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: From DATA_HI | IO_ON state to DATA_LO | IO_ON\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop:  From DATA_HI | IO_ON state to DATA_LO | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "End Loop:  From DATA_HI | IO_ON state to DATA_LO | IO_ON\n");
	}
    else //************ From DATA_HI | IO_ON state to DATA_LO | IO_ON *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_LO | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}
static boolean Loop11(int phase)
{

    if (phase == 1)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "Start Loop: From DATA_LO | IO_ON state to DATA_HI | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "Start Loop: From DATA_LO | IO_ON state to DATA_HI | IO_ON\n");
	}
    else if (phase == 0)
    	{
    	if(tb_GenericInt_1)
		fprintf(stdout, "End Loop: From DATA_LO | IO_ON state to DATA_HI | IO_ON (With Delay)\n");
	else
		fprintf(stdout, "End Loop: From DATA_LO | IO_ON state to DATA_HI | IO_ON\n");
	}
    else //************ From DATA_LO | IO_ON state to DATA_HI | IO_ON *************************
	{
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_LO | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	tr_write_int(FAFMTMD, ~tb_TCNum, (DATA_HI | IO_ON), 0); //Write Data
        if(tb_GenericInt_1)
		EVt_delay(1, "Delay added", __FILE__, __LINE__);
	tb_rdbak = (tr_read_int(TPA_0, FAFMTMD, ~tb_TCNum, &tb_Err) & CMP_MSK); //Read back comparator bits in FAFMTMD
	}
    return TRUE;
}

static evR_DiagLoopDef LowSpeedLoopDefs[] = {
    { "Loop1",Loop1 },
    { "Loop2",Loop2 },
    { "Loop3",Loop3 },
    { "Loop4",Loop4 },
    { "Loop5",Loop5 },
    { "Loop6",Loop6 },
    { "Loop7",Loop7 },
    { "Loop8",Loop8 },
    { "Loop9",Loop9 },
    { "Loop10",Loop10 },
    { "Loop11",Loop11 }
};

//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

boolean LowSpeed::LSTest(int32 TCNum)
{
   char InfoBuf[256];

   tb_GenericInt_1 = GenericInt_1;

   if(GenericInt_1) fprintf( stdout, "-- Executing Low Speed Test...\n");
   boolean DidTestFail = FALSE;
   int32 Err;
   int32 HAA;
   tr_write_int(DCLCR, ~TCNum, 0xA, 0);  //
   tr_write_int(FAFMTMD, ~TCNum, OLD_DATA_LO, 0);  // ensure non-interference
   tr_write_int(FAFMTMD, ~TCNum, OLD_IO_OFF, 0);   // ensure non-interference

//   breakInTest->now("Break before test", "Break before test");

//************ DATA_LO | IO_ON *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_ON), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if (GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_ON no mask:  0x%08X\n", HAA);
      sprintf(InfoBuf," Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON);
   }

   int32 RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK); //only care about response Hi and Lo bits: 4000 : 8000 = C000.
   if (SimulateMode)
      RdRslt |= CVL_CMP;  //expect the CVL bit to be true = 4000 : Data Lo is Lower than CVL threshold.
   DidTestFail = (boolean)(DidTestFail | (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d From Reset state to DATA_LO | IO_ON *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d From Reset state to DATA_LO | IO_ON *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}


   //breakInTest->now(InfoBuf, "Break after test");

//************ DATA_LO | IO_OFF *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_OFF), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_OFF );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= FL_CMP; //expect CVH / CVL bits to be false = 0000.
   DidTestFail = (boolean)(DidTestFail | (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_ON state to DATA_LO | IO_OFF *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_ON state to DATA_LO | IO_OFF *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_HI | IO_ON *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_ON), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= CVH_CMP;//expect the CVH bit to be true = 8000 : Data Hi is Higher than CVH threshold.
   DidTestFail = (boolean)(DidTestFail | (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_OFF state to DATA_HI | IO_ON *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_OFF state to DATA_HI | IO_ON *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_HI | IO_OFF *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_OFF), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n", DATA_HI | IO_OFF);
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= FL_CMP;//expect CVH / CVL bits to be false = 0000.
   DidTestFail = (boolean)(DidTestFail | (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_ON state to DATA_HI | IO_OFF *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_ON state to DATA_HI | IO_OFF *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_HI | IO_ON *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_ON), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= CVH_CMP;//expect the CVH bit to be true = 8000 : Data Hi is Higher than CVH threshold.
   DidTestFail = (boolean)(DidTestFail | (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_OFF state to DATA_HI | IO_ON *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_OFF state to DATA_HI | IO_ON *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_LO | IO_OFF *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_OFF), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n", DATA_LO | IO_OFF);
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_OFF no mask:  0x%08X\n", HAA);//only care about response Hi and Lo bits: 4000 : 8000 = C000.
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= FL_CMP;//expect CVH / CVL bits to be false = 0000.
   DidTestFail = (boolean)(DidTestFail | (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_ON state to DATA_LO | IO_OFF *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_ON state to DATA_LO | IO_OFF *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_LO | IO_ON *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_ON), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= CVL_CMP;//expect the CVL bit to be true = 4000 : Data Lo is Lower than CVL threshold.
   DidTestFail = (boolean)(DidTestFail | (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_OFF state to DATA_LO | IO_ON *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_OFF state to DATA_LO | IO_ON *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_HI | IO_OFF *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_OFF), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_OFF );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= FL_CMP;//expect CVH / CVL bits to be false = 0000.
   DidTestFail = (boolean)(DidTestFail | (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_ON state to DATA_HI | IO_OFF *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_ON state to DATA_HI | IO_OFF *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_HI | IO_ON *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_ON), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= CVH_CMP;//expect the CVH bit to be true = 8000 : Data Hi is Higher than CVH threshold.
   DidTestFail = (boolean)(DidTestFail | (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_OFF state to DATA_HI | IO_ON *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_OFF state to DATA_HI | IO_ON *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_LO | IO_ON *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_ON), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= CVL_CMP;//expect the CVL bit to be true = 4000 : Data Lo is Lower than CVL threshold.
   DidTestFail = (boolean)(DidTestFail | (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_ON state to DATA_LO | IO_ON *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_ON state to DATA_LO | IO_ON *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_HI | IO_ON *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_ON), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= CVH_CMP;//expect the CVH bit to be true = 8000 : Data Hi is Higher than CVH threshold.
   DidTestFail = (boolean)(DidTestFail | (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_ON state to DATA_HI | IO_ON *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_ON state to DATA_HI | IO_ON *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_LO | IO_ON *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_ON), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= CVL_CMP;//expect the CVL bit to be true = 4000 : Data Lo is Lower than CVL threshold.
   DidTestFail = (boolean)(DidTestFail | (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_ON state to DATA_LO | IO_ON *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_ON state to DATA_LO | IO_ON *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_HI | IO_ON *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_ON), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);

   if (SimulateMode)
      RdRslt |= CVH_CMP;//expect the CVH bit to be true = 8000 : Data Hi is Higher than CVH threshold.
   DidTestFail = (boolean)(DidTestFail | (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!CVH_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_ON state to DATA_HI | IO_ON *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_ON state to DATA_HI | IO_ON *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_LO | IO_ON *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_LO | IO_ON), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_LO | IO_ON );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_LO | IO_ON no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= CVL_CMP;//expect the CVL bit to be true = 4000 : Data Lo is Lower than CVL threshold.
   DidTestFail = (boolean)(DidTestFail | (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!Criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_ON state to DATA_LO | IO_ON *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_HI | IO_ON state to DATA_LO | IO_ON *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}

//************ DATA_HI | IO_OFF *************************
   tr_write_int(FAFMTMD, ~TCNum, (DATA_HI | IO_OFF), 0);
   EVt_delay(10e-9, "Delay added", __FILE__, __LINE__); // to be sure there is enough time for the response to register.

   if(GenericInt_1){
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      printf (" Write to FAFMTMD 0x%08X\n",DATA_HI | IO_OFF );
      HAA = tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err);
      printf (" Read FAFMTMD  DATA_HI | IO_OFF no mask:  0x%08X\n", HAA);
   }

   RdRslt = (tr_read_int(TPA_0, FAFMTMD, ~TCNum, &Err) & CMP_MSK);//only care about response Hi and Lo bits: 4000 : 8000 = C000.

   if (SimulateMode)
      RdRslt |= FL_CMP;//expect CVH / CVL bits to be false = 0000.
   DidTestFail = (boolean)(DidTestFail | (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt)));

   if (!FL_criteria.equal(TCNum,"FAFMTMD 0xC000", RdRslt))
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_ON state to DATA_LO | IO_OFF *** Failed ***\n", TCNum);
	DLog.HaltOnError(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}
   else
   	{
        if (GenericInt_1) fprintf(stdout,"\n Channel %d  From DATA_LO | IO_ON state to DATA_LO | IO_OFF *** PASSED *** \n", TCNum);
	DLog.HaltOnTest(BPLowSpeed, LowSpeedLoopDefs, sizeof(LowSpeedLoopDefs)/sizeof(LowSpeedLoopDefs[0]));
	}


   tr_write_int(FAFMTMD, ~TCNum, 0x0000002F, 0);  //  IO = ON ; DATA HI
   tr_write_int(FAFMTMD, ~TCNum, 0x0000002B, 0);  //  IO = ON ; DATA LO
   tr_write_int(FAFMTMD, ~TCNum, 0x00000022, 0);  //  IO = OFF ; DATA = FORCE OFF
   tr_write_int(FAFMTMD, ~TCNum, FORCE_OFF, 0);


   return(DidTestFail);
}

