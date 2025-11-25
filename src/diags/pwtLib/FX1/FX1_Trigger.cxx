//################################################################################
//
//   Copyrightx (C) Trillium A Division of LTX 2004. All rights reserved.
//
//   Module :   FX1_Trigger.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   This Test Methods is for Drive and Strobe test.
//
//################################################################################


#include "diagTrigger.hxx"
#include "include/etic/EVe_Levels.hxx"
#include "breakOnFail.hxx"
#include "include/RunTimeData.hxx"
#include "breakInTest.hxx"

static const int32 CMP_MSK   = 0x0000C000;
static const int32 CVL_CMP   = 0x00004000;
static const int32 CVH_CMP   = 0x00008000;
static const int32 DRIVE_NORMAL = 0x00000020;
static const int32 DRIVE_ON     = 0x00000023;
static const int32 DRIVE_OFF    = 0x00000022;

void rundiagTrigger(Vx6DiagContext& pwtctx)
                        {diagTrigger trigger(pwtctx);  trigger.Execute();}

static boolean ItIsATestbay( boolean testbaystatus);

static void prepareTriggerSetup(int pec);
static void setuptrigger(int pec);

diagTrigger::diagTrigger(Vx6DiagContext& Pwtctx) :
                  Vx6DiagTestObjectBase(Pwtctx),
                  execPatt(PreExecMicroFlow, PostExecMicroFlow),
                  stopCount(0)
                  {};

/////////////////////////////////////////////////////////////////////////////////////////
//                 Main function
/////////////////////////////////////////////////////////////////////////////////////////

void diagTrigger::Execute() {
   int pec;
   int numfail = FailCount >= TR_NO_INT ? 0 : FailCount;
   boolean testbay = FALSE;
   char temp_message[256];
   Criteria.setAttributeColumnTitle("FAFMTMD", "Bits Read");
   Criteria.set(HexFormat);
   initializeNormalRun(dlogModeEnum, execPatt);
   Criteria.setTestIDIncrement(0);

   if ((boolean)(ev_ts->GetUserBdStatus(PEXBID, ~0, 0) == INSTALLED))
   {
      if (ItIsATestbay(testbay)&&(!SimulateMode))
      {
         sprintf(temp_message, "Please install the cable from TMU_Trig_Ext J6 (on TMBD)to pin 0 of PECFX 0 or connect jumper from F42 to F49 on Crate 0  DUT connector.\n");
         tr_error_handler (CONTINUE, TIMING_CAL, TR, "!ERROR_1_STR", 0, NULL, -1, temp_message);
      }
      else if (!SimulateMode)
      {
         sprintf(temp_message, "Please install EX-FX UNIVERSAL BOARD and connect cable from SAW1 to digital slot 16 pin 0.\n");
         tr_error_handler (CONTINUE, TIMING_CAL, TR, "!ERROR_1_STR", 0, NULL, -1, temp_message);
      }
      if (!loadFile(PatternFile,TimingFile))
      {  //Run low speed
         if (ItIsATestbay(testbay)&&(!SimulateMode))
            levels( (int) TCH(0), 0.0, 3.0, 0.75, 1.00, 0.001, 0, -0.001, 0, 0.85, -3.0, 7.0);
         else
            levels( (int) TCH(0), 0.0, 3.0, 0.30, 0.40, 0.0005, 0, -0.0005, 0, 0.10, -3.0, 7.0);

         for (pec = 0; pec < PINS_PER_TPA/PINS_PER_PE; pec++)
         {
            if(((boolean)(ev_ts->GetUserBdStatus(PEXBID, ~0, pec) != INSTALLED)) ||
               (!pinInfo.isAvailable(pec*PINS_PER_PE)) || (tr_sp->reset_flag != EVs_RUN_MODE))
               continue;
            checktrigger(pec,TRUE);
            checktrigger(pec,FALSE);
         }
      }
      else
      {
         for (pec = 0; pec < PINS_PER_TPA/PINS_PER_PE; pec++)
         {
            if(((boolean)(ev_ts->GetUserBdStatus(PEXBID, ~0, pec) != INSTALLED)) ||
               (!pinInfo.isAvailable(pec*PINS_PER_PE)) || (tr_sp->reset_flag != EVs_RUN_MODE))
               continue;
            prepareTriggerSetup(pec);
            setuptrigger(pec);
            execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
            readFailCount(numfail, pec);
         }
      }

      resetMode();

      if (ItIsATestbay(testbay)&&(!SimulateMode))
      {
         sprintf(temp_message, "Please remove the cable from TMU_Trig_Ext J6 (on TMBD)to pin 0 of PECFX 0 or disconnect jumper from F42 to F49 on Crate 0 DUT connector before continue diagnostics.\n");
         tr_error_handler (CONTINUE, TIMING_CAL, TR, "!ERROR_1_STR", 0, NULL, -1, temp_message);
      }
      else if (!SimulateMode)
      {
         sprintf(temp_message, "Please remove EX-FX UNIVERSAL BOARD before continue diagnostics.\n");
         tr_error_handler (CONTINUE, TIMING_CAL, TR, "!ERROR_1_STR", 0, NULL, -1, temp_message);
      }
   }
   else
      printf("\n This test requires a pincard installed at crate 0, slot 16. \n");
   Criteria.setTestIDIncrement(1);

}


//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int diagTrigger::loadFile(const char* PatFile, const char* TmgFile) {
   DiagLoaders load;
   int32 Err;
   boolean  loaded = FALSE;
   int32 sequenceloadaddress = 0;
   int32 stpcnt = 0;


  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************
   loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal, clkselEnum);

   if (loaded && *SequenceTableName)
   {
      loaded = load.setSequence(SequenceTableName);
      sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);

      tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);

      stpcnt    = (((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0) ||
                   ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x20000000)) ?
         (tr_read_int(TPA_0, CPASOC, ~0, &Err)) :
         ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x40000000) ?
         (tr_read_int(TPA_0, SQCN,   ~0, &Err)) :
         1023;
   }

   stopCount = ((GenericInt_1 >= TR_NO_INT) || (GenericInt_1 <= 0)) ? stpcnt : GenericInt_1;


   return loaded ;
}


void diagTrigger::resetMode() {

   tr_write_int (CBALL, ~0, 0x3, 0);
   tr_write_int (TMINSTRIG1, ~0, 0x220, 0);
   tr_write_int (TMUSEL, ~0, 0x924, 0);
   tr_write_int (PERLY,  ~0,  0x2, 0);
   tr_write_int (FAFMTMDCTC,   ~0,  DRIVE_NORMAL, 0);
   tr_write_int (FAFMTMD,  ~0,  DRIVE_NORMAL, 0);
   tr_write_int (CBALL, ~0, 0x2, 0);
}

void diagTrigger::checktrigger(int pec, boolean CompHi)
{
   char attr[100];
   int tpin = pec*PINS_PER_PE;
   int hilo = CompHi ? DRIVE_ON : DRIVE_OFF;
   int32 exp = CompHi ? CVH_CMP : CVL_CMP;

   tr_write_int (FAFMTMDCTC,   ~tpin,  DRIVE_NORMAL, 0);

   setuptrigger(pec);

   tr_write_int (PERLY,  ~0,  0x3, 0);
   tr_write_int (FAFMTMD, ~0,  DRIVE_OFF, 0);
   tr_write_int (FAFMTMDCTC, ~tpin,  hilo, 0);
   EVt_delay(0.001, "Delay added", __FILE__, __LINE__);
   int32 status = tr_read_int (TPA_0, FAFMTMD, ~0, 0) & CMP_MSK;

   sprintf(attr, "FAFMTMD 0xC000") ;

   if (!Criteria.equal(tpin,attr,status,exp))
   {
      if (BreakOnFail::create()->now("Halt On Error!"));
      NumberOfFails++;
      NumberOfTests++;
   }
   else
   {
      if (BreakInTest::create()->now("Halt On Test!"));
      NumberOfTests++;
   }
   tr_write_int (FAFMTMDCTC,   ~tpin,  DRIVE_NORMAL, 0);

}

void diagTrigger::readFailCount(int expfails, int pec)
{
   char attr[100];
   int tpin = pec*PINS_PER_PE;
   int status = tr_read_int (TPA_0, PFCNT, ~0, 0);

   sprintf(attr, "PFCNT") ;

   if (!Criteria.equal(tpin,attr,status,expfails))
   {
      if (BreakOnFail::create()->now("Halt On Error!"));
      NumberOfFails++;
      NumberOfTests++;
   }
   else
   {
      if (BreakInTest::create()->now("Halt On Test!"));
      NumberOfTests++;
   }

}

// Local function

static boolean ItIsATestbay( boolean testbaystatus)
{

    FILE * ExpFile;
    char NameOfFile[1024];
    char PathOfFile[1024];
    char TesterName[1024];
    char* NodeType = getenv ("TESTBAY");
    testbaystatus = FALSE;
    snprintf(NameOfFile, sizeof(NameOfFile), "%s", "Testbay");
    snprintf(TesterName, sizeof(TesterName), "%s", tr_sp->tester_name);
    snprintf(PathOfFile, sizeof(PathOfFile), "/ltx/testers/%s/pwrup/",TesterName);
    strcat(PathOfFile, NameOfFile);
    if ((NodeType)|| (!((ExpFile = fopen(PathOfFile, "r")) == NULL)))
        testbaystatus = TRUE;

    return (testbaystatus);
}
static void setuptrigger(int pec)
{
   int tch(0); // TMBD pin
   int tpin = pec*PINS_PER_PE; //pecfx pin
   int virt_slot = pec;
   int SelectPhysLocalPec = 0x200;
   int VirtToPhysPecPerCage[] = { 3, 4, 2, 5, 1, 6, 0, 7 };

   tr_write_int (CBALL, ~0, 0x3, 0);
   tr_write_int (TMUSEL, ~0, 0x924, 0);
   tr_write_int (TMINSTRIG1, ~0, 0x360, 0);
   tr_write_int (CBALL, ~0, 0x2, 0);

   //Setup TMU
   int phys_slot = VirtToPhysPecPerCage[virt_slot & 0x7];
   int32 csel_bits = 0x20 | (phys_slot & 0x7);
   int32 qsel_bits = 0;

   // Program TMBD in crate 0 to use the trigger resource.
   // If the trigger resource isn't in crate 0 then program TMBD differently.
   if ((virt_slot >= 0) && (virt_slot <= 7)) {  // crate 0
      qsel_bits = 0x200; tch = 0;
   }
   else if ((virt_slot >= 8) && (virt_slot <= 15)) {  // crate 1
      qsel_bits = 0x280; tch = 128;
   }
   else if ((virt_slot >= 16) && (virt_slot <= 23)) {  // crate 2
      qsel_bits = 0x2C0; tch = 256;
   }
   else if ((virt_slot >= 24) && (virt_slot <= 31)) {  // crate 3
      qsel_bits = 0x300; tch = 384;
   }
   tr_write_int (TMUSEL, ~tpin, 0x800, 0);
   tr_write_int (TMINSTRIG1, ~tch, (SelectPhysLocalPec | csel_bits), 0);  // program the TMBD for the TR pin
   if (virt_slot > 7)
      tr_write_int (TMINSTRIG1, ~0, (qsel_bits), 0); // Setup the first TMBD
}
void prepareTriggerSetup(int pec)
{
   int cchn = pec*PINS_PER_PE;

   tr_write_int (FAFMTMDCTC,   ~cchn,  0x20,       0);

   tr_write_int (TSPTRCTC,     ~cchn,  0x80,       0);
   tr_write_float (TGD1CTC,    ~cchn,  0.0e-9,     0);
   tr_write_float (TGD2CTC,    ~cchn,  0.0e-9,     0);
   tr_write_float (TGD3CTC,    ~cchn,  0.0e-9,     0);
   tr_write_float (TGD4CTC,    ~cchn,  0.0e-9,     0);
   tr_write_int (TGD12EVCTC,   ~cchn,  0x00a500a0, 0);
   tr_write_int (TGD34EVCTC,   ~cchn,  0x00a000a0, 0);

   tr_write_int (TSPTRCTC,     ~cchn,  0x81,       0);
   tr_write_float (TGD1CTC,    ~cchn,  0.0e-9,     0);
   tr_write_float (TGD2CTC,    ~cchn,  0.0e-9,     0);
   tr_write_float (TGD3CTC,    ~cchn,  0.0e-9,     0);
   tr_write_float (TGD4CTC,    ~cchn,  0.0e-9,     0);
   tr_write_int (TGD12EVCTC,   ~cchn,  0x00a400a0, 0);
   tr_write_int (TGD34EVCTC,   ~cchn,  0x00a000a0, 0);

}

