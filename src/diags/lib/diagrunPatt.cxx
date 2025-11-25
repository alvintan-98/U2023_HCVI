// Run Diagnostic Pattern


#include <diagrunPatt.hxx>
#include <breakInTest.hxx>
#include "include/RunTimeData.hxx"
#include <breakOnFail.hxx>
#include <diagFindFile.hxx>
#include <verilogSim.hxx>

using namespace DCV;

//#define HWDebug 1

struct timeperloop { int loopCnt; double time;};

timeperloop looptime[] = {{0x3000, 1.0}};         // This is the time per 0x3000 loop using 440MHz system.

// Local Functions

static int32 getMask(int halfBoard, int i, DiagPinInfo& pinInfo, int bd = 0 );
static int32 getLogMask(int quarterBoard,int i, int pos,DiagPinInfo& pinInfo,
                        int shift,int32 rdmask, int bd = 0);

// static int pinAvailable(DiagPinInfo& pinInfo, int pin, int bd = 0);
// static int Entries(DiagPinInfo& pinInfo, int bd = 0);

static int  BusyPoll(int headX, int32 timeout = 0x3000);
static void Reset();
static void clearlog();
static double delaystatus(double &delay, double loopdly);


regstruct bistreg[] = {
                       {_DIALRA4, _DIALGA4, "_DIALRA4", "_DIALGA4", 2},
                       {_DIALRB4, _DIALGB4, "_DIALRB4", "_DIALGB4", 2},
                       {_DIALRC4, _DIALGC4, "_DIALRC4", "_DIALGC4", 2},
                       {_DIALRD4, _DIALGD4, "_DIALRD4", "_DIALGD4", 2}
                      };

// Constructor -- set some uninteresting default values.
diagNorRun::diagNorRun(BaseSymbol* PreExecMicroFlow, BaseSymbol* PostExecMicroFlow) {

  preExecMicroFlow = PreExecMicroFlow; postExecMicroFlow = PostExecMicroFlow;

  headX = 0; SeqMatch = SeqMatchMask = 0; logMode = DlogA;
  }
diagNorRun::diagNorRun() {
  headX = 0; SeqMatch = SeqMatchMask = 0; logMode = DlogA;
  }


// Set up and execute a pattern
boolean diagNorRun::start(int32 timeout) {
int32          temp = 0;
int            r;

  // Clear continuous flag if it is set

  if (tr_read_int(headX, IGTSMD, ~0, &temp) & 0x100)
  {tr_write_int(IGTSMD, ~0, 0x200, 0); BusyPoll(headX, timeout);}

  tr_write_int(TSSEQM, ~0, (SeqMatchMask << 16) | (SeqMatch & 0xFFFF), 0);

  BreakInTest::create()->now("Halt On Test Before Pattern Execution !!!", 0);

  tr_write_int(TSSMODE, ~0, 3, 0); r = !BusyPoll(headX, timeout);       // Run pattern now!

  // Execute 2nd break point only if we are still running (i.e., reset not hit)

  if (tr_sp -> reset_flag == EVs_RUN_MODE)
      if(  BreakInTest::create()->now("Halt On Test after executing pattern!", 0))
           tr_write_int(TSSMODE, ~0, 3, 0); r = !BusyPoll(headX, timeout);   // In case waveform capturetool has been used
  return r;
  }

struct pack_word {

FILE*   lu;                                  // Source file of data
int     noData;                              // Number of elements of buffer in use

int     noWords;                             // Number of words in buffer
int32*  buf;                                 // Buffer of packed (right to left) nibbles
int32   buff[16][1024];
int32   buffz[32][1024];                       //--mk
boolean endOfLog;
boolean isASpace;
boolean isAQues;
int32   igaddr[16][1024];

  pack_word() {noData = 0; noWords = 0; buf = 0; endOfLog = TRUE; isASpace = FALSE; isAQues = FALSE;}
 ~pack_word() {if (buf)  {delete [] buf;  buf = 0;}}


  boolean fill(char* fileName);
  boolean Pfill(char *fileName, int& stop);
  boolean Mfill(char *fileName, int stop, int start = 0);
  boolean WFLogfill(char* fileName);
private:

  boolean getDigit(int& digit);
  boolean getDigits(int& digit);
  boolean getChar(int& digit);
  };

boolean SetupLog( dcv_ResultMode resultMode, dcv_DlogMode logMode, GenEnum source, GenEnum1 gate, const char* responseFileName, const char* patternFileName,
                  DiagPinInfo& pinInfo, int32& counter_A, int32& counter_B, int32& failcount, int32 Stopcnt, int bd){
   int i;

   switch (resultMode)
   {
      case dcv_BIST:
        //Clear fail status bit
          tr_write_int(CBALL,~0,3,0);
          for (i = 0; i < sizeof(bistreg) / sizeof(bistreg[0]); i++)
             tr_write_int(bistreg[i].dialg_register,~0, bistreg[i].wp,0);
          tr_write_int(CBALL,~0,2,0);
          clearlog();
          if (!dcv_loadlogmem(logMode,pinInfo,responseFileName,patternFileName,Stopcnt, bd))
           {
              printf(" Loading log memory failed.\n");
              return FALSE;
           }
           tr_write_int(DIALS, ~0, 0x300, 0);
           tr_write_int(PMDG, ~0, logMode | 0x2000, 0);
           return TRUE;
      case dcv_ResponseLog_16:
      case dcv_ResponseLog:
      case dcv_PatternLog:
      case dcv_WFCapture:
           clearlog();
           tr_write_int(PMDG, ~0, logMode | 0x2000, 0);
           return TRUE;
      case dcv_FrequencyCounter:
           if (counter_A >=TR_NO_INT )
           {
              printf(" Need to provide expected count.\n");  // Use counter A for expected counter
              counter_A = 0;
              return FALSE;
           }
           dcv_InitFreqCounter(source, gate);
           return TRUE;
      case dcv_FailCount:
           clearlog();
           if (failcount >=TR_NO_INT )
           {
              printf(" Need to provide expected fail count.\n");  // Use counter A for expected counter
              failcount = 0;
              return FALSE;
           }
           return TRUE;
      case dcv_TestCycle:
           if ((counter_A >=TR_NO_INT ) || (counter_B >=TR_NO_INT ))
           {
              printf(" Need to provide both expected A ans B count.\n");
              counter_A = counter_B = 0;
              return FALSE;
           }
           return TRUE;
      case dcv_FailStatusRegisters:
      case dcv_StateStatusRegisters:
      case dcv_CheckPatternTrigLog:
           printf(" Not available in this tester.\n");
           return FALSE;
      default:
           printf("Error: Object not found\n");
           return FALSE;
   }
   return FALSE;
}

void CheckLog( dcv_ResultMode resultMode, dcv_DlogMode logMode, GenEnum source, GenEnum1 gate, const char* expectedFileName, int headX, DiagPinInfo& pinInfo,
               DiagCriteriaInt& criteria, int& noTests, int& noFails, int* WFlgSkip, int WFSampleSkip, int32 Stopcnt, int32 counter_A, int32 counter_B, int32 failcount,
               diagNorRun& execStruct, boolean Debuglog, int bd)
{
   switch (resultMode)
   {
      case dcv_BIST:
         dcv_checklogstatus(headX, pinInfo, criteria, noTests, noFails, Debuglog, bd);
           tr_write_int(DIALS, ~0, 0x200, 0);
           return;
      case dcv_ResponseLog:
         dcv_responseLogCheck(expectedFileName, headX, pinInfo, criteria, noTests, noFails, Debuglog, bd);
           return;
      case dcv_ResponseLog_16:
         dcv_responseMuxLogCheck(expectedFileName, headX, pinInfo, Stopcnt, criteria, logMode, noTests, noFails, Debuglog, bd);
           return;
      case dcv_PatternLog:
         dcv_PLogCheck(expectedFileName, headX, pinInfo, Stopcnt, criteria, logMode, noTests,  noFails, Debuglog, bd);
           return;
      case dcv_TestCycle:
         dcv_cycleCounterABCheck(headX, counter_A, counter_B, criteria, pinInfo, noTests, noFails, bd);
           return;
      case dcv_WFCapture:
         dcv_CheckWaveFormLog(expectedFileName, pinInfo, WFSampleSkip, WFlgSkip, criteria, noTests, noFails, bd);
           return;
      case dcv_FrequencyCounter:
         dcv_CheckFreqCounter(pinInfo, source, gate, counter_A, counter_B, failcount, criteria, execStruct, bd);
           return;
      case dcv_FailCount:
         dcv_failCounterCheck(headX, failcount, criteria, pinInfo, noTests, noFails, bd);
           return;
      default:
           printf("Error: Object not found\n");
           return;
   }
}

// Check for result by examining the response log

boolean dcv_responseLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,
                         DiagCriteriaInt& criteria, int &noTests, int &noFails,
                         boolean Debuglog, int bd) {
NewString      fullPath;
pack_word      packed;
int            i, halfBoard;
int            pin;
int32          mask, data;
unsigned int  addr;
boolean        rslt = TRUE;
char           attr[100];

  criteria.set(HexFormat);
  criteria.setAttributeColumnTitle("FAILSD8", "Bits Read F7-F0");

  if (!expectedFileName || !*expectedFileName ||
                                    !diagFindFile(expectedFileName, fullPath)) return FALSE;

  if (!packed.fill(*fullPath)) return FALSE;
  criteria.setTestIDIncrement(0);
  for (i = 0, halfBoard = -1; i < Entries(pinInfo, bd); i++) {

    pin = pinAvailable(pinInfo, i, bd);   if (pin < halfBoard) continue;

    halfBoard = (pin / 8) * 8;   mask = getMask(halfBoard, i, pinInfo, bd);

    if (tr_sp->reset_flag != EVs_RUN_MODE) break;

    tr_write_int(LGPTR, ~0, 0, 0); enableAddrIncr();

    for (addr = 0; addr < packed.noData; addr++, noTests++) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;

      data = diagUseHW() ? tr_read_int(headX, FAILSD8, ~halfBoard, 0) :
                                                                           packed.buf[addr];
      if (!Debuglog){

        sprintf(attr, "FAILSD8@ %4d", halfBoard) ;

        for (int j = 0; j < 8 ; j++){
          if (!criteria.equal(halfBoard + (j % 8), addr, attr, data & mask & (0xf << j*4),
                                                   packed.buf[addr] & mask& (0xf << j*4))) {

             if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!"))
                               {tr_write_int(LGPTR, ~0, addr+1, 0); enableAddrIncr();}

             rslt = FALSE; noFails++;
          }
         }
       }
      else
        {
        sprintf(attr, "Read FAILSD8@ inst %4d", halfBoard) ;
        if (!criteria.equal(halfBoard, addr, attr, data & mask,packed.buf[addr] & mask)){

             if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!"))
                               {tr_write_int(LGPTR, ~0, addr+1, 0); enableAddrIncr();}

             rslt = FALSE; noFails++;
          }

        }
      }

    halfBoard += 8;
    }
  criteria.setTestIDIncrement(1);
  disableAddrIncr(); Reset(); return rslt;
  }

static int32 getMask(int halfBoard, int i, DiagPinInfo& pinInfo, int bd) {
int   end   = halfBoard + 8;
int32 nibble;
int32 mask  = 0;
int   noEntries = Entries(pinInfo, bd);

  for (; halfBoard < end; halfBoard++) {

    if (i < noEntries && pinAvailable(pinInfo, i, bd) == halfBoard) {nibble = 0xf; i++;}
    else                                                     nibble = 0;

    mask |= nibble << (4*(halfBoard % 8));
    }

  return mask;
  }

boolean dcv_failCounterCheck(int headX, int32 failcount, DiagCriteriaInt& criteria, DiagPinInfo& pinInfo,
                         int &noTests,  int &noFails, int bd) {
int       pin;
int       i;
int       pex;
const int format = 1;
int32     temp;
boolean   rslt   = TRUE;
int32     data;
char      attr[50];
reg_names reg    = PFCNT;

// Main function
   criteria.setTestIDIncrement(0);
   for(pex = 0; pex < PINS_PER_TPA / PINS_PER_PE; pex++)
   {
      if(((boolean)(ev_ts->GetBdStatus(EVb_PECFX, ~0, pex) != INSTALLED)) ||
         (!pinAvailable(pinInfo,(pex*PINS_PER_PE),bd)) || (tr_sp->reset_flag != EVs_RUN_MODE))
         continue;

      for (i = 0 ; i <  PINS_PER_TPA ; i = i + format, noTests++) {

         pin = pex*PINS_PER_PE + i;

         sprintf(attr, "read PFCNT @ %4d", (pin/format)*format) ;

         data = diagUseHW() ? tr_read_int(headX, reg, ~((pin/format)*format), &temp) : failcount;

         if (!(criteria.equal((pin/format)*format, attr, data, failcount)))
         {
            if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!", attr))

               rslt = FALSE; noFails++;
         }
      }

  }
  criteria.setTestIDIncrement(1);
  return rslt;
}

boolean dcv_cycleCounterABCheck(int headX, int32 counter_A, int32 counter_B, DiagCriteriaInt& criteria, DiagPinInfo& pinInfo,
                            int &noTests,  int &noFails, int bd) {
   int i;
   boolean   rslt   = TRUE;
   for(i = 0; i < PINS_PER_TPA / PINS_PER_PE; i++)
   {
      if(((boolean)(ev_ts->GetBdStatus(EVb_PECFX, ~0, i) != INSTALLED)) ||
         (!pinAvailable(pinInfo,(i*PINS_PER_PE),bd)) || (tr_sp->reset_flag != EVs_RUN_MODE))
         continue;
         rslt &= dcv_cycleCounterCheck(headX, TRUE, counter_A, i, criteria, noTests, noFails);
         rslt &= dcv_cycleCounterCheck(headX, FALSE, counter_B, i, criteria, noTests, noFails);
   }
   return rslt;
}

// Check the Test Cycle Counter
// headX    - head index, e.g. 0, 1
// A_Counter- Reads all A counters when true, else reads all B counters
// expected - expected value (all counters should contain the same value!)
// criteria - pointer to criteria object or zero (to check quietly)
//
//  Note:  Only the Pex boards in the configuration are checked.  All counters are tested.

boolean dcv_cycleCounterCheck(int headX, boolean counter_A, int32 expected, int pex, DiagCriteriaInt& criteria,
                                                                             int &noTests,  int &noFails) {
int       pin;
int       i;
const int format = 4;
int32     temp;
boolean   rslt   = TRUE;
int32     data;
char      attr[50]; char      name[8];
reg_names reg    = counter_A ? _TSTCA4 : _TSTCB4;


 // Get register name from the registers list
struct RegName {

    int32 regtr;
    const char* regname;
};

struct RegName getname[] = {
                           {_TSTCA4 , "_TSTCA4"},
                           {_TSTCB4 , "_TSTCB4"}
                           };


  for( i = 0; i < sizeof(getname)/sizeof(getname[0]) ;i++)
      if (reg == getname[i].regtr ) {  strcpy(name,getname[i].regname);}

 // Main function

  headX++;                                              // Adjust to TPA number
  criteria.setTestIDIncrement(0);

  for (i = 0; i < PINS_PER_PE ; i = i + format, noTests++) {

    pin = pex*PINS_PER_PE + i;

    sprintf(attr, "read %s @ %4d", name, (pin/format)*format) ;

    data = diagUseHW() ? tr_read_int(headX, reg, ~((pin/format)*format), &temp) : expected;

    if (!(criteria.equal((pin/format)*format, attr, data, expected)))
       {
         if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!", attr))

            rslt = FALSE; noFails++;
       }

  }
  criteria.setTestIDIncrement(1);
  return rslt;
  }


#if HWDebug

static void delayFn(int v);

#endif


// Check for busy signal
// SPR# LTXun14190 Added pass-in parameter timeout with a default value of 0x3000

static int  BusyPoll(int headX, int32 timeout)
{
   int32 temp = 0;
   int32 Busy, _Busy, ct_tssmode, ch_tssmode;
   int   pec, pin;
   int32  loop = timeout > 0 ? timeout : 0x3000;
   double delaytime = 0.0;
   double ratio = 0.0;
   double delayperloop = 1.1e-6;
   double status = 1.0;

   // Need to converge int dcv_TimeOut to double.  Converged delay time to a multiple of nano second and check
   // the busy bit every time until the time run out. 0x3000 loop ~ 475us.

   ratio = (double)(loop/looptime[0].loopCnt);
   delaytime = (double)(ratio*looptime[0].time);

   EVt_delay(1.0E-4, NULL, __FILE__, __LINE__);  //  -jnn- Changed from 1nS to 100uS the previous delay was on the edge

   Busy = tr_read_int(headX, TSBUSY, ~0, &temp);

   if ((Busy & EVr_AC_BUSY_BIT) == 0)
   {
      EVt_delay(1.0E-4, NULL, __FILE__, __LINE__);  //  -jnn- Added to ensure the tester has stopped running
      return 0;
   }

   if (Busy & 0x4) tr_write_int(TSSMODE, ~0, 0x0B, 0);            // turn off master only

   while((status)&&((Busy&EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT))
   {
      Busy = tr_read_int(headX, TSBUSY, ~0, &temp);

      if (tr_sp->reset_flag != EVs_RUN_MODE)
      {
	 tr_write_int(TSSMODE, ~0, 0x0A, 0);
	 EVt_delay(1.0E-4, NULL, __FILE__, __LINE__);  //  -jnn- Added to ensure the tester has stopped running
	 return 0;
      }
      if ((Busy & EVr_AC_BUSY_BIT) == 0)
      {
	 EVt_delay(1.0E-4, NULL, __FILE__, __LINE__);  //  -jnn- Added to ensure the tester has stopped running
	 return 0;
      }
      else if ((Busy & EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT )
      {
 	 EVt_delay(delayperloop, 0, __FILE__, __LINE__);
         status = delaystatus(delaytime, delayperloop);
      }

   }
   if ((!status) && ((Busy&EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT))  //Some patgen does not shut down when it should.
   {
      for (pec = 0; pec <MAX_TESTER_PINS/PINS_PER_PE; pec++)
      {
         _Busy = tr_read_int(headX, TSSTAT, ~pec, &temp);

         if ((_Busy & EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT)
         {
            ct_tssmode = tr_read_int(headX, _TSSMODE16, ~pec*PINS_PER_PE, &temp);
            if ((ct_tssmode& EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT )
               printf("Control PATGEN %d busy over run. \n", pec*PINS_PER_PE);

            for (pin = pec*PINS_PER_PE ; pin <((pec+1)*PINS_PER_PE); pin = pin + 4)
            {
               ch_tssmode = tr_read_int(headX, _TSSMODE4, ~pin, &temp);
               if ((ch_tssmode& EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT )
                  printf("Channel PATGEN %d busy over run. \n", pin);
            }
         }
      }
      printf("Pattern timeout! \n");
      tr_write_int(TSSMODE, ~0, 0x0A, 0);           //  make sure to stop the pattern
      EVt_delay(2.0E-4, NULL, __FILE__, __LINE__);  //  -jnn- Added to ensure the tester has stopped running
      return 1;
   }

   tr_write_int(TSSMODE, ~0, 0x0A, 0);           //  make sure to stop the pattern
   EVt_delay(2.0E-4, NULL, __FILE__, __LINE__);  //  -jnn- Added to ensure the tester has stopped running
   return 0;
}




static void Reset() {

  tr_write_int(CPATM1,  ~0, 0x4000, 0);              //Freq trig disable
  tr_write_int(CPAFTC, ~0, 0x0,    0);              //Freq on count

  allPinWrite();                                    //reset routine
  allPinWriteOff();
  }

static void clearlog() {
   int i;

   allPinWrite(); enableAddrIncr(); tr_write_int(LGPTR, ~0, 0, 0);

   for (i = 0; i < NoLogEntries; i++) {
     tr_write_int(_DLOGU0, ~0, 0, 0); tr_write_int(_DLOGU1, ~0, 0, 0);
     tr_write_int(_DLOGU2, ~0, 0, 0); tr_write_int(_DLOGU3, ~0, 0, 0);
     }

   disableAddrIncr(); allPinWriteOff();
}

// Make sure delay expired

static double delaystatus(double &delay, double loopdly) {

   delay = delay - loopdly;

   if (delay > 0.0)
      return (delay);
   else
      return (0);
}

// Pack each hex digit in file eight time into a 32 bit word.  That is, if the file contains
// "17f3" the buffer array will contain the following 4 32-bit words:
//
//    0x11111111
//    0x77777777
//    0xffffffff
//    0x33333333

boolean pack_word::fill(char* fileName) {
int    pos, digit, n;
int32* p;

  lu = fopen(fileName, "r"); noData = 0; noWords = 0;

  if (!lu) {printf("Unable to open expected file: %s\n", fileName); return FALSE;}

  noWords = 1;

  if (buf) delete [] buf;     buf = new int32[noWords];

  for (noData = 0; getDigit(digit); noData++) {

    if (noData >= noWords) {

      n = 2 * noWords; p = new int32[n];

      if (!p) {printf("Unable to allocate memory in pack_word\n"); break;}

      memcpy(p, buf, noWords * sizeof(int32)); delete [] buf; buf = p; noWords = n;
      }

    buf[noData] = 0;

    for (pos = 0; pos < 32; pos += 4) buf[noData] |= digit << pos;
    }

  fclose(lu); return TRUE;
  }

// Read one character from file, interpret as a hex digit and return value of digit in digit
// and TRUE.  When end of file is reached or the character is not a hex digit return FALSE.

boolean pack_word::getDigit(int& digit) {
int ch = fgetc(lu);

  if (ch == EOF) return FALSE;

  if ('0' <= ch && ch <= '9') {digit = ch - '0';      return TRUE;}

  if ('a' <= ch && ch <= 'z') {digit = ch - 'a' + 10; return TRUE;}

  if ('A' <= ch && ch <= 'Z') {digit = ch - 'A' + 10; return TRUE;}

  return FALSE;
  }


boolean pack_word::getChar(int& digit) {
int ch = fgetc(lu);
endOfLog = FALSE;
isASpace = FALSE;
isAQues  = FALSE;

  if (ch == EOF) return FALSE;

  if ('0' <= ch && ch <= '9' ) {digit = ch - '0';      return TRUE;}

  if ('a' <= ch && ch <= 'z' ) {digit = ch - 'a' + 10; return TRUE;}

  if ('A' <= ch && ch <= 'Z' ) {digit = ch - 'A' + 10; return TRUE;}

  if (ch == ';' )  {digit = ch ; endOfLog = TRUE; return endOfLog;}

  if (ch == '\n')  {digit = ch ; endOfLog = TRUE; return endOfLog;}

  if (ch == ' ')   {digit = ch ; isASpace = TRUE; return isASpace;}

  if ('?' == ch ) {digit = 0 ; isAQues = TRUE; return TRUE;}

  return FALSE;
  }
boolean pack_word::getDigits(int& digit) {
int ch = fgetc(lu);
endOfLog = FALSE;
isASpace = FALSE;

  if (ch == EOF) return FALSE;

  if ('0' <= ch && ch <= '9' ) {digit = ch - '0';      return TRUE;}

  if ('a' <= ch && ch <= 'z' ) {digit = ch - 'a' + 10; return TRUE;}

  if ('A' <= ch && ch <= 'Z' ) {digit = ch - 'A' + 10; return TRUE;}

  if ((ch == ';') || (ch == '\n') || (ch == ' '))
                    {digit = ch ; endOfLog = TRUE; return endOfLog;}


  return FALSE;
  }

// Pack each hex digit in file eight time or sixteen time into a 32 bit word.  That is, if
// the file contains "17f3" the buffer array will contain the following 4 32-bit words:
//
//    0x11111111
//    0x77777777
//    0xffffffff
//    0x33333333
//
// or the file contains "1203" the buffer array will contain the following a 32-bit words::
//
//    0x55555555
//    0xAAAAAAAA
//    0x00000000
//    0xFFFFFFFF

boolean pack_word::Pfill(char* fileName, int& stop) {
int     pin, pinlog, digit, n, m, stp;

  m = 0;

  for (pin = 0; pin < 16; pin++)
     for (pinlog = 0; pinlog < 1024; pinlog++) { buff[pin][pinlog] = 0; igaddr[pin][pinlog] = 0;}

  lu = fopen(fileName, "r"); noData = 0; noWords = 0;

  if (!lu) {printf("Unable to open expected file: %s\n", fileName); return FALSE;}

  for ( n = 0; n < 16 ; n ++ ) {

    // throw away the rest of the data after stop count reached

    while (!endOfLog && (m == stop)) getChar(digit);

    endOfLog = FALSE;

    for ( m = 0; m <stop && !endOfLog; m++) {

      isASpace = FALSE;
      isAQues  = FALSE;

      while (getChar(digit) && !isASpace && !endOfLog) {
         buff[n][m] = (buff[n][m]<<4) | digit;
         if (isAQues) { igaddr[n][m] = 1; isAQues = FALSE; }
      }
    }
    stp = m - 1;
  }
  stop = stp;
  fclose(lu); return TRUE;
}

boolean pack_word::Mfill(char* fileName, int stop, int start) {
int     pin, pinlog, digit, n, m;
  m = 0;
  endOfLog = FALSE;
  for (pin = 0; pin < 16; pin++)
     for (pinlog = 0; pinlog < 1024; pinlog++)
       buff[pin][pinlog] = 0;

  lu = fopen(fileName, "r"); noData = 0; noWords = 0;

  if (!lu) {printf("Unable to open expected file: %s\n", fileName); return FALSE;}

  for ( n = 0; n < 16 ; n ++ ){

      for (int stt = 0; stt < start; stt ++) {            // Throw away data before start count reached
          getDigits(digit);
      }

      for ( m = 0; m <stop && !endOfLog; m++){
          buff[n][m] = (getDigits(digit) && !endOfLog) ? digit : 0;
      }

      while (!endOfLog && (m == stop)) getDigits(digit);  // throw away the rest of the data after stop count reached
      endOfLog = FALSE;

  }

 fclose(lu); return TRUE;
}


boolean pack_word::WFLogfill(char* fileName) {
int    digit, n;
int32* p;

  lu = fopen(fileName, "r"); noData = 0; noWords = 0;

  if (!lu) {printf("Unable to open expected file: %s\n", fileName); return FALSE;}

  noWords = 1;

  if (buf) delete [] buf;     buf = new int32[noWords];

  for (noData = 0; getDigit(digit); noData++) {

    if (noData >= noWords) {

      n = 2 * noWords; p = new int32[n];

      if (!p) {printf("Unable to allocate memory in pack_word\n"); break;}

      memcpy(p, buf, noWords * sizeof(int32)); delete [] buf; buf = p; noWords = n;
      }

    buf[noData] = digit;

    }

  fclose(lu); return TRUE;
  }
  
static int32 getLogMask(int quarterBoard, int i, int pos, DiagPinInfo& pinInfo,
                        int shift, int32 rdmask , int bd) {
int   end   = quarterBoard + pos;
int32 nibble;
int32 mask  = 0;
int   noEntries = Entries(pinInfo, bd);

  for (; quarterBoard < end; quarterBoard++) {

    if (i < noEntries && pinAvailable(pinInfo, i, bd) == quarterBoard  ) {nibble = rdmask; i++;}
    else                                                     nibble = 0;

    mask = (mask << shift) | nibble;
    }

  return mask;
  }



boolean dcv_PLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,int stopCnt,
                            DiagCriteriaInt& criteria, dcv_DlogMode logMode,
                  int &noTests, int &noFails, boolean Debuglog, int bd) {
NewString      fullPath;
pack_word      packed;
int            i, quarterBoard, pin, maxAdd;
int32          mask, Rdmask, data, expectedlog;
unsigned int  addr;
boolean        rslt = TRUE;
char           attr[100];

  criteria.set(HexFormat);
  criteria.setAttributeColumnTitle("PLOGD4", "Bits Read F3-F0");

  if (!expectedFileName || !*expectedFileName ||
                                    !diagFindFile(expectedFileName, fullPath)) return FALSE;

  if (logMode == DlogA ) Rdmask = 0x0;
  if (logMode == DlogB ) Rdmask = 0xF;
  if (logMode == DlogC ) Rdmask = 0x3F;
  if (logMode == DlogD ) Rdmask = 0x3;

  if (!packed.Pfill(*fullPath,stopCnt)) return FALSE;
  criteria.setTestIDIncrement(0);

  for (i = 0, quarterBoard = -1; i < Entries(pinInfo, bd); i++) {

    pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;

    quarterBoard = (pin / 4) * 4; mask = getLogMask(quarterBoard, i, 4, pinInfo, 8, Rdmask);

    if (tr_sp->reset_flag != EVs_RUN_MODE) break;

    tr_write_int(LGPTR, ~0, 0, 0); enableAddrIncr();

    maxAdd = (stopCnt > 1024) ? 1024 : stopCnt;

    for (addr = 0; addr < maxAdd; addr++, noTests++) {

     if (tr_sp->reset_flag != EVs_RUN_MODE) break;

     expectedlog = (packed.buff[pin%16 + 3][addr]<<24) | (packed.buff[pin%16 + 2][addr]<<16)
                    | (packed.buff[pin%16 + 1][addr]<<8) | (packed.buff[pin%16][addr]);

      data = diagUseHW() ? tr_read_int(headX, PLOGD4, ~quarterBoard, 0) : expectedlog;

      if(packed.igaddr[pin%16 + 3][addr] | packed.igaddr[pin%16 + 2][addr] |
         packed.igaddr[pin%16 + 1][addr] | packed.igaddr[pin%16][addr])
         continue;

      if (!Debuglog)
      {

      sprintf(attr, "PLOGD4 @ Inst %4d", quarterBoard) ;
      for (int j = 0; j < 4 ; j++){

       if (!criteria.equal(quarterBoard + (j % 4), addr, attr, data & mask & (0x3f << j*8),
                                                      expectedlog & mask & (0x3f << j*8))) {

         if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!"))
                                {tr_write_int(LGPTR, ~0, addr+1, 0); enableAddrIncr();}

         rslt = FALSE; noFails++;
         }
        }
      }
    else
      {

      sprintf(attr, "Read PLOGD4 @ Inst %4d", quarterBoard) ;

      if (!criteria.equal(quarterBoard, addr, attr, data & mask, expectedlog & mask)) {

        if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!"))
                          {tr_write_int(LGPTR, ~0, addr+1, 0); enableAddrIncr();}

        rslt = FALSE; noFails++;
        }
      }
     }

    quarterBoard += 4;
    }
  criteria.setTestIDIncrement(1);

  disableAddrIncr(); Reset(); return rslt;
  }

// Mux log check

boolean dcv_responseMuxLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,int stopCnt,
                            DiagCriteriaInt& criteria, dcv_DlogMode logMode,
                            int &noTests, int &noFails, boolean Debuglog, int startCnt, int bd) {
NewString      fullPath;
pack_word      packed;
int            i, haftBoard, pin, upper;
int32          mask, Rdmask, data, expectedlog;
unsigned int  addr;
boolean        rslt = TRUE;
char           attr[100];

  criteria.set(HexFormat);
  criteria.setAttributeColumnTitle("FAILSD8", "Bits Read F7-F0");

  if (!expectedFileName || !*expectedFileName ||
                                    !diagFindFile(expectedFileName, fullPath)) return FALSE;

  if (logMode == DlogA ) Rdmask = 0xF;
  if (logMode == DlogB ) Rdmask = 0x3;
  if (logMode == DlogC ) Rdmask = 0x3;
  if (logMode == DlogD ) Rdmask = 0x3;

  if (!packed.Mfill(*fullPath,stopCnt,startCnt)) return FALSE;

  criteria.setTestIDIncrement(0);

  for (i = 0, haftBoard = -1; i < Entries(pinInfo, bd); i++) {

    pin = pinAvailable(pinInfo, i, bd);   if (pin < haftBoard) continue;

    haftBoard = (pin / 8) * 8; mask = getLogMask(haftBoard, i, 8, pinInfo, 4, Rdmask);

    upper = (pin%16 < 8) ? 0  : 8;

    if (tr_sp->reset_flag != EVs_RUN_MODE) break;

    tr_write_int(LGPTR, ~0, 0, 0); enableAddrIncr();

    for (addr = 0; addr < stopCnt; addr++, noTests++) {

     if (tr_sp->reset_flag != EVs_RUN_MODE) break;

     expectedlog =      (packed.buff[pin%8 + 7 + upper][addr]<<28) | (packed.buff[pin%8 + 6 + upper][addr]<<24)
                      | (packed.buff[pin%8 + 5 + upper][addr]<<20) | (packed.buff[pin%8 + 4 + upper][addr]<<16)
                      | (packed.buff[pin%8 + 3 + upper][addr]<<12) | (packed.buff[pin%8 + 2 + upper][addr]<<8)
                      | (packed.buff[pin%8 + 1 + upper][addr]<<4)  | (packed.buff[pin%8 + upper][addr]);

      data = tr_sp->hwp_to_hw ? tr_read_int(headX, FAILSD8, ~haftBoard, 0) : expectedlog;

   if (!Debuglog)
      {

      sprintf(attr, "FAILSD8 @ Inst %4d", haftBoard) ;
      for (int j = 0; j < 8 ; j++){

       if (!criteria.equal(haftBoard + (j % 8), addr, attr, data & mask & (0xf << j*4),
                                                      expectedlog & mask & (0xf << j*4))) {

         if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!"))
                                {tr_write_int(LGPTR, ~0, addr+1, 0); enableAddrIncr();}

         rslt = FALSE; noFails++;
         }
        }
      }
    else
      {

      sprintf(attr, "Read FAILSD8 @ Inst %4d", haftBoard) ;

      if (!criteria.equal(haftBoard, addr, attr, data & mask, expectedlog & mask)) {

        if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!"))
                          {tr_write_int(LGPTR, ~0, addr+1, 0); enableAddrIncr();}

        rslt = FALSE; noFails++;
        }
      }
     }

    haftBoard += 8;
    }
  criteria.setTestIDIncrement(1);

  disableAddrIncr(); Reset(); return rslt;
  }
boolean dcv_CheckWaveFormLog(const char* expectedFileName, DiagPinInfo& pinInfo, int WFSampleSkip,
                         int* WFlgSkip, DiagCriteriaInt& Criteria, int &noTests,  int &noFails, int bd)
{  // CheckWaveFormLog
NewString   fullPath;
pack_word   packed;
   int32* PinsDataI[PINS_PER_TPA + 1];
   int Index = 0;
   int temp = 0;
   int32 tempData = 0;
   int log_index = 0;
   int count = 0;
   int32 dcv_DataReg = WFCP;
   int32 dcv_PointerReg = LGPTR;
   int PinIndex = 0;
   int Pin      = 0;
   boolean Result = TRUE;


   char msg_local[510];
   Criteria.set(HexFormat);
   Criteria.setAttributeColumnTitle("WFCP", "Bits Read F15-F0");

   if (!*expectedFileName || !diagFindFile(expectedFileName, fullPath)) return FALSE;

   if (!packed.WFLogfill(*fullPath)) return FALSE;
   for( temp = 0; temp < (PINS_PER_TPA + 1); temp++ )
      PinsDataI[temp] = new int32[2056];

   int32 dcv_StartAddr = 0x0;
   Criteria.setTestIDIncrement(0);

   // Convert read data from WFCP to individual logged samples
   for ( Pin = 0; Pin < Entries(pinInfo, bd) ; Pin++)
   {
      PinIndex = pinAvailable(pinInfo,Pin,bd);

      tr_write_int(dcv_PointerReg, ~0, dcv_StartAddr, 0); //start address
      log_index = 0;
      enableAddrIncr();
      for (Index = 0; Index < ((packed.noData + WFlgSkip[PinIndex])/16); Index++) {
         if (tr_sp->hwp_to_hw == FALSE)
            {
                for( count = 0; count < 16; count++ )
                    {
                     PinsDataI[PinIndex][log_index] = packed.buf[log_index];
                     log_index++;
                    }
            }
         else
            {
                tempData = tr_read_int(TPA_0, dcv_DataReg, ~PinIndex, &temp);

                for( count = 0; count < 16; count++ )
	                {
	                 PinsDataI[PinIndex][log_index] = (tempData  >> (30 - (2*count) )) & 0x3;
	                 log_index++;
	                }
            }
        }

      // For non 16 dcv_VectorCount

     if( ( (packed.noData + WFlgSkip[PinIndex]) % 16 ) != 0 )
        if (tr_sp->hwp_to_hw == FALSE)
	       {
	           for( count = 0; count < 16; count++ )
	               {
	                PinsDataI[PinIndex][log_index] = packed.buf[log_index];
	                log_index++;
	               }
           }
        else
           {
	        tempData = tr_read_int(TPA_0, dcv_DataReg, ~PinIndex, &temp);
	        for( count = 0; count < ((packed.noData + WFlgSkip[PinIndex]) % 16) ; count++ )
	            {
	             PinsDataI[PinIndex][log_index] = (tempData  >> (30 - (2*count) )) & 0x3;
	             log_index++;
	            }
	       }
      disableAddrIncr();
   }//for loop

   for (Pin = 0; Pin < Entries(pinInfo, bd) ; Pin++)
   { //looping through each pin
       int i = 0;
       boolean tryAgain = TRUE;
       boolean notEqual = FALSE;
       boolean holdvalue = FALSE;
       int tempt = 0;
       int WFSkipArray[] = {0, -1, 1, -2, 2,-3, 3, -4, 4, -5, 5, -3, 3, -2, 2, -1, 1, 0};

       PinIndex = pinAvailable(pinInfo,Pin, bd);
       tempt = WFlgSkip[PinIndex];

     for ( i = 0; (i < 18) && tryAgain; i++) {
         tryAgain = FALSE;
         notEqual = FALSE;
         holdvalue= FALSE;

         WFlgSkip[PinIndex] = tempt + WFSkipArray[i];

         for (Index = 0; Index < packed.noData -1; Index++)
         {

             if (Index%WFSampleSkip != 0)
             {
                 if (PinsDataI[PinIndex][Index + WFlgSkip[PinIndex]] !=
                                     PinsDataI[PinIndex][Index - 1 + WFlgSkip[PinIndex]])
                     continue;
                 if (PinsDataI[PinIndex][Index + WFlgSkip[PinIndex]] != packed.buf[Index])
                     { notEqual = TRUE;
                     }

             }

             if (holdvalue != TRUE) holdvalue = notEqual;

         }
         if (tryAgain != TRUE) tryAgain = holdvalue;

     }

     for (Index = 0; Index < packed.noData -1; Index++)
      {
         //looping through vectors
           if (Index%WFSampleSkip != 0)
             {
               sprintf(msg_local, "WFCP bit read @ 0x%X", (Index + WFlgSkip[PinIndex])/16);
               if (PinsDataI[PinIndex][Index + WFlgSkip[PinIndex]] !=
                                        PinsDataI[PinIndex][Index - 1 + WFlgSkip[PinIndex]])
                  continue; // throw away the sample at the transaction

//               printf ("Data      = %d\n",PinsDataI[PinIndex][Index + WFlogSkip[PinIndex]]);
//               printf ("Expected  = %d\n",packed.buf[Index]);

               if (Criteria.equal(PinIndex, msg_local, PinsDataI[PinIndex][Index + WFlgSkip[PinIndex]],
                                                                                      packed.buf[Index]))
                 {
                  noTests++;
//                  printf ("Logskip at Pin %d     = %d\n",PinIndex, WFlgSkip[PinIndex]);
                 }
               else
                 {
                  BreakOnFail::create()->now("Halt On Error After Pattern Execution!");
                  noTests++;
                  noFails++;
                  Result = FALSE;
//                   printf ("Logskip at Pin %d     = %d\n",PinIndex, WFlgSkip[PinIndex]);
                 }

             }

      }

   }

   for( temp = 0; temp < (PINS_PER_TPA + 1); temp++ )
   {
      delete [] PinsDataI[temp];
      PinsDataI[temp] = NULL;
   }
   Criteria.setTestIDIncrement(1);


   return (Result);
}
boolean dcv_loadlogmem(dcv_DlogMode logMode, DiagPinInfo& pinInfo,const char* responseFile, const char* patternFile, int32 stopCnt, int bd)
{
NewString      fullPath;
NewString      fullPath1;
pack_word      packed;
int            i, quarterBoard, pin, mask0, mask1, mask2, mask3;
int32          dlogu0[512], dlogu1[512], dlogu2[512], dlogu3[512];
unsigned int  addr, addr1;
boolean        reslog = FALSE;
boolean        patlog = FALSE;

   mask0 = mask1 = mask2 = mask3 = 0;

   for (i = 0; i < 512; i++)
      dlogu0[i] = dlogu1[i] = dlogu2[i] = dlogu3[i] = 0;

   switch (logMode)
   {
      case DlogA:
      {
         if (!responseFile || !*responseFile ||
                                    !diagFindFile(responseFile, fullPath)) return FALSE;
         mask0 = mask1 = mask2 = mask3 = 0x3C0F;
         tr_write_int(DIALMA, ~0, mask0, 0);
         tr_write_int(DIALMB, ~0, mask1, 0);
         tr_write_int(DIALMC, ~0, mask2, 0);
         tr_write_int(DIALMD, ~0, mask3, 0);

         if (!packed.Mfill(*fullPath,stopCnt)) return FALSE;
         for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++ ){
            pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
            quarterBoard = (pin &(~0x3)) + 4;

            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            tr_write_int(LGPTR, ~0, 0, 0);

            for (addr = 0, addr1 = 0; addr < stopCnt; addr = addr + 2, addr1++) {

               if (tr_sp->reset_flag != EVs_RUN_MODE) break;

               dlogu0[addr1] =(((packed.buff[(pin&(~0x3))%16 + 3][addr]&1)<<3)    | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&1)<<2)
                             | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&1)<<1)    | ((packed.buff[(pin&(~0x3))%16][addr]&1))
                             | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&1)<<13) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&1)<<12)
                             | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&1)<<11) | ((packed.buff[(pin&(~0x3))%16][addr+1]&1)<<10));
               dlogu1[addr1] =(((packed.buff[(pin&(~0x3))%16 + 3][addr]&2)<<2)    | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&2)<<1)
                             | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&2))       | ((packed.buff[(pin&(~0x3))%16][addr]&2)>>1)
                             | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&2)<<12) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&2)<<11)
                             | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&2)<<10) | ((packed.buff[(pin&(~0x3))%16][addr+1]&2)<<9));
               dlogu2[addr1] =(((packed.buff[(pin&(~0x3))%16 + 3][addr]&4)<<1)    | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&4))
                             | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&4)>>1)    | ((packed.buff[(pin&(~0x3))%16][addr]&4)>>2)
                             | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&4)<<11) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&4)<<10)
                             | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&4)<<9)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&4)<<8));
               dlogu3[addr1] =(((packed.buff[(pin&(~0x3))%16 + 3][addr]&8))       | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&8)>>1)
                             | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&8)>>2)    | ((packed.buff[(pin&(~0x3))%16][addr]&8)>>3)
                             | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&8)<<10) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&8)<<9)
                             | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&8)<<8)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&8)<<7));

               tr_write_int(LGPTR, ~0, addr, 0);

               tr_write_int(_DLOGU0,~(pin&(~0x3)),dlogu0[addr1],0);
               tr_write_int(_DLOGU1,~(pin&(~0x3)),dlogu1[addr1],0);
               tr_write_int(_DLOGU2,~(pin&(~0x3)),dlogu2[addr1],0);
               tr_write_int(_DLOGU3,~(pin&(~0x3)),dlogu3[addr1],0);
            }
         }
         return TRUE;
      }
      case DlogB:
      {
         if (responseFile && *responseFile && diagFindFile(responseFile, fullPath)) {
            reslog = TRUE;
            mask0 |= 0;
            mask1 |= 0x3C0F;
            mask2 |= 0;
            mask3 |= 0x3C0F;
         }
         if (patternFile && *patternFile && diagFindFile(patternFile, fullPath1)) {
            patlog = TRUE;
            mask0 |= 0x3C0F;
            mask1 |= 0;
            mask2 |= 0x3FCFF;
            mask3 |= 0x3C0F0;
         }

         if (!reslog && !patlog) return FALSE;

         tr_write_int(DIALMA, ~0, mask0, 0);
         tr_write_int(DIALMB, ~0, mask1, 0);
         tr_write_int(DIALMC, ~0, mask2, 0);
         tr_write_int(DIALMD, ~0, mask3, 0);

         tr_write_int(LGPTR, ~0, 0, 0);
         if(reslog){
            if (!packed.Mfill(*fullPath,stopCnt)) return FALSE;
            for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++){
               pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
               quarterBoard = (pin &(~0x3)) + 4;
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;

               for (addr = 0, addr1 = 0; addr < stopCnt; addr = addr + 2, addr1++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;

                  dlogu0[addr1] = 0;
                  dlogu1[addr1] =(  (((packed.buff[(pin&(~0x3))%16 + 3][addr]&2)<<2)   | ((packed.buff[(pin&(~0x3))%16 + 3][addr]&1)<<3))
                                  | (((packed.buff[(pin&(~0x3))%16 + 2][addr]&2)<<1)   | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&1)<<2))
                                  | (((packed.buff[(pin&(~0x3))%16 + 1][addr]&2))      | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&1)<<1))
                                  | (((packed.buff[(pin&(~0x3))%16][addr]&2)>>1)       | ((packed.buff[(pin&(~0x3))%16][addr]&1)))
                                  | (((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&2)<<12)| ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&1)<<13))
                                  | (((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&2)<<11)| ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&1)<<12))
                                  | (((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&2)<<10)| ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&1)<<11))
                                  | (((packed.buff[(pin&(~0x3))%16][addr+1]&2)<<9)     | ((packed.buff[(pin&(~0x3))%16][addr+1]&1)<<10)));
                  dlogu2[addr1] = 0;
                  dlogu3[addr1] =(  (((packed.buff[(pin&(~0x3))%16 + 3][addr]&8))      | ((packed.buff[(pin&(~0x3))%16 + 3][addr]&4)<<1))
                                  | (((packed.buff[(pin&(~0x3))%16 + 2][addr]&8)>>1)   | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&4)))
                                  | (((packed.buff[(pin&(~0x3))%16 + 1][addr]&8)>>2)   | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&4)>>1))
                                  | (((packed.buff[(pin&(~0x3))%16][addr]&8)>>3)       | ((packed.buff[(pin&(~0x3))%16][addr]&4)>>2))
                                  | (((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&8)<<10)| ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&4)<<11))
                                  | (((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&8)<<9) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&4)<<10))
                                  | (((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&8)<<8) | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&4)<<9))
                                  | (((packed.buff[(pin&(~0x3))%16][addr+1]&8)<<7)     | ((packed.buff[(pin&(~0x3))%16][addr+1]&4)<<8)));
               }
            }
         }
         if(patlog){
            if (!packed.Pfill(*fullPath1,stopCnt)) return FALSE;
            for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++){
               pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
               quarterBoard = (pin&(~0x3)) + 4;
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;

               for (addr = 0, addr1 = 0; addr < stopCnt; addr = addr + 2, addr1++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;

                  dlogu0[addr1] |=(((packed.buff[(pin&(~0x3))%16 + 3][addr]&1)<<3)     | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&1)<<2)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&1)<<1)     | (packed.buff[(pin&(~0x3))%16][addr]&1)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&1)<<13)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&1)<<12)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&1)<<11)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&1)<<10));
                  dlogu1[addr1] |= 0;
                  dlogu2[addr1] |=(((packed.buff[(pin&(~0x3))%16 + 3][addr]&4)<<5)     | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&4)<<4)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&4)<<3)     | ((packed.buff[(pin&(~0x3))%16][addr]&4)<<2)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr]&2)<<2)     | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&2)<<1)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&2))        | ((packed.buff[(pin&(~0x3))%16][addr]&2)>>1)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&4)<<15)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&4)<<14)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&4)<<13)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&4)<<12)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&2)<<12)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&2)<<11)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&2)<<10)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&2)<<9));
                  dlogu3[addr1] |=(((packed.buff[(pin&(~0x3))%16 + 3][addr]&8)<<4)     | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&8)<<3)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&8)<<2)     | ((packed.buff[(pin&(~0x3))%16][addr]&8)<<1)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&8)<<14)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&8)<<13)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&8)<<12)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&8)<<11));

               }
            }
         }

         for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++){
            pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
            quarterBoard = (pin&(~0x3)) + 4;
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            for (addr = 0, addr1 = 0; addr < stopCnt; addr = addr + 2, addr1++) {

               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               tr_write_int(LGPTR, ~0, addr, 0);
               tr_write_int(_DLOGU0,~(pin&(~0x3)),dlogu0[addr1],0);
               tr_write_int(_DLOGU1,~(pin&(~0x3)),dlogu1[addr1],0);
               tr_write_int(_DLOGU2,~(pin&(~0x3)),dlogu2[addr1],0);
               tr_write_int(_DLOGU3,~(pin&(~0x3)),dlogu3[addr1],0);

            }
         }

         return TRUE;
      }
      case DlogC:
      {
         if (responseFile && *responseFile && diagFindFile(responseFile, fullPath)) {
            reslog = TRUE;
            mask0 |= 0;
            mask1 |= 0x3C0F;
            mask2 |= 0;
            mask3 |= 0x3C0F;
         }
         if (patternFile && *patternFile && diagFindFile(patternFile, fullPath1)) {
            patlog = TRUE;
            mask0 |= 0x3FCFF;
            mask1 |= 0x3C0F0;
            mask2 |= 0x3FCFF;
            mask3 |= 0x3C0F0;
         }

         if (!reslog && !patlog) return FALSE;

         tr_write_int(DIALMA, ~0, mask0, 0);
         tr_write_int(DIALMB, ~0, mask1, 0);
         tr_write_int(DIALMC, ~0, mask2, 0);
         tr_write_int(DIALMD, ~0, mask3, 0);
         tr_write_int(LGPTR, ~0, 0, 0);

         if (reslog){
            if (!packed.Mfill(*fullPath,stopCnt)) return FALSE;

            for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++){
               pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
               quarterBoard = (pin &(~0x3)) + 4;
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;

               for (addr = 0, addr1 = 0; addr < stopCnt; addr = addr + 2, addr1++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;

                  dlogu0[addr1] = 0;
                  dlogu1[addr1] =(  (((packed.buff[(pin&(~0x3))%16 + 3][addr]&2)<<2)    |  ((packed.buff[(pin&(~0x3))%16 + 3][addr]&1)<<3))
                                  | (((packed.buff[(pin&(~0x3))%16 + 2][addr]&2)<<1)    |  ((packed.buff[(pin&(~0x3))%16 + 2][addr]&1)<<2))
                                  | (((packed.buff[(pin&(~0x3))%16 + 1][addr]&2))       |  ((packed.buff[(pin&(~0x3))%16 + 1][addr]&1)<<1))
                                  | (((packed.buff[(pin&(~0x3))%16][addr]&2)>>1)        |  ((packed.buff[(pin&(~0x3))%16][addr]&1)))
                                  | (((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&2)<<12) |  ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&1)<<13))
                                  | (((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&2)<<11) |  ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&1)<<12))
                                  | (((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&2)<<10) |  ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&1)<<11))
                                  | (((packed.buff[(pin&(~0x3))%16][addr+1]&2)<<9)      |  ((packed.buff[(pin&(~0x3))%16][addr+1]&1)<<10)));
                  dlogu2[addr1] = 0;
                  dlogu3[addr1] =(  (((packed.buff[(pin&(~0x3))%16 + 3][addr]&8))       |  ((packed.buff[(pin&(~0x3))%16 + 3][addr]&4)<<1))
                                  | (((packed.buff[(pin&(~0x3))%16 + 2][addr]&8)>>1)    |  ((packed.buff[(pin&(~0x3))%16 + 2][addr]&4)))
                                  | (((packed.buff[(pin&(~0x3))%16 + 1][addr]&8)>>2)    |  ((packed.buff[(pin&(~0x3))%16 + 1][addr]&4)>>1))
                                  | (((packed.buff[(pin&(~0x3))%16][addr]&8)>>3)        |  ((packed.buff[(pin&(~0x3))%16][addr]&4)>>2))
                                  | (((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&8)<<10) |  ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&4)<<11))
                                  | (((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&8)<<9)  |  ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&4)<<10))
                                  | (((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&8)<<8)  |  ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&4)<<9))
                                  | (((packed.buff[(pin&(~0x3))%16][addr+1]&8)<<7)      |  ((packed.buff[(pin&(~0x3))%16][addr+1]&4)<<8)));
               }
            }
         }
         if (patlog){
            if (!packed.Pfill(*fullPath1,stopCnt)) return FALSE;

            for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++){
               pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
               quarterBoard = (pin&(~0x3)) + 4;
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;

               for (addr = 0,addr1 = 0; addr < stopCnt; addr = addr + 2, addr1++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;

                  dlogu0[addr1] |=(((packed.buff[(pin&(~0x3))%16 + 3][addr]&16)<<3)    | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&16)<<2)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&16)<<1)    | (packed.buff[(pin&(~0x3))%16][addr]&16)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr]&1)<<3)     | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&1)<<2)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&1)<<1)     | (packed.buff[(pin&(~0x3))%16][addr]&1)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&16)<<13) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&16)<<12)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&16)<<11) | ((packed.buff[(pin&(~0x3))%16][addr+1]&16)<<10)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&1)<<13)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&1)<<12)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&1)<<11)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&1)<<10));
                  dlogu1[addr1] |=(((packed.buff[(pin&(~0x3))%16 + 3][addr]&32)<<2)    | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&32)<<1)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&32))       | ((packed.buff[(pin&(~0x3))%16][addr]&32)>>1)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&32)<<12) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&32)<<11)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&32)<<10) | ((packed.buff[(pin&(~0x3))%16][addr+1]&32)<<9));
                  dlogu2[addr1] |=(((packed.buff[(pin&(~0x3))%16 + 3][addr]&4)<<5)     | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&4)<<4)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&4)<<3)     | ((packed.buff[(pin&(~0x3))%16][addr]&4)<<2)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr]&2)<<2)     | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&2)<<1)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&2))        | ((packed.buff[(pin&(~0x3))%16][addr]&2)>>1)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&4)<<15)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&4)<<14)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&4)<<13)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&4)<<12)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&2)<<12)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&2)<<11)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&2)<<10)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&2)<<9));
                  dlogu3[addr1] |=(((packed.buff[(pin&(~0x3))%16 + 3][addr]&8)<<4)     | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&8)<<3)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&8)<<2)     | ((packed.buff[(pin&(~0x3))%16][addr]&8)<<1)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&8)<<14)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&8)<<13)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&8)<<12)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&8)<<11));

               }
            }
         }

         for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++){
            pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
            quarterBoard = (pin&(~0x3)) + 4;
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            for (addr = 0, addr1 = 0; addr < stopCnt; addr = addr + 2, addr1++) {

               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               tr_write_int(LGPTR, ~0, addr, 0);
               tr_write_int(_DLOGU0,~(pin&(~0x3)),dlogu0[addr1],0);
               tr_write_int(_DLOGU1,~(pin&(~0x3)),dlogu1[addr1],0);
               tr_write_int(_DLOGU2,~(pin&(~0x3)),dlogu2[addr1],0);
               tr_write_int(_DLOGU3,~(pin&(~0x3)),dlogu3[addr1],0);

            }
         }
         return TRUE;
      }
      case DlogD:
      {
         if (responseFile && *responseFile && diagFindFile(responseFile, fullPath)) {
            reslog = TRUE;
            mask0 |= 0x3C0F;
            mask1 |= 0x3C0F;
            mask2 |= 0x3C0F;
            mask3 |= 0x3C0F;
         }
         if (patternFile && *patternFile && diagFindFile(patternFile, fullPath1)) {
            patlog = TRUE;
            mask0 |= 0;
            mask1 |= 0;
            mask2 |= 0x3C0F0;
            mask3 |= 0x3C0F0;
         }

         if (!reslog && !patlog) return FALSE;

         tr_write_int(DIALMA, ~0, mask0, 0);
         tr_write_int(DIALMB, ~0, mask1, 0);
         tr_write_int(DIALMC, ~0, mask2, 0);
         tr_write_int(DIALMD, ~0, mask3, 0);

         tr_write_int(LGPTR, ~0, 0, 0);
         if (reslog){
            if (!packed.Mfill(*fullPath,stopCnt)) return FALSE;
            for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++){
               pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
               quarterBoard = (pin &(~0x3)) + 4;
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;

               for (addr = 0,addr1 = 0; addr < stopCnt; addr = addr +2, addr1++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;

                  dlogu0[addr1] =(((packed.buff[(pin&(~0x3))%16 + 3][addr]&1)<<3)    | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&1)<<2)
                                | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&1)<<1)    | (packed.buff[(pin&(~0x3))%16][addr]&1)
                                | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&1)<<13) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&1)<<12)
                                | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&1)<<11) | ((packed.buff[(pin&(~0x3))%16][addr+1]&1)<<10));
                  dlogu1[addr1] =(((packed.buff[(pin&(~0x3))%16 + 3][addr]&2)<<2)    | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&2)<<1)
                                | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&2))       | ((packed.buff[(pin&(~0x3))%16][addr]&2)>>1)
                                | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&2)<<12) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&2)<<11)
                                | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&2)<<10) | ((packed.buff[(pin&(~0x3))%16][addr+1]&2)<<9));
                  dlogu2[addr1] =(((packed.buff[(pin&(~0x3))%16 + 3][addr]&4)<<1)    | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&4))
                                | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&4)>>1)    | ((packed.buff[(pin&(~0x3))%16][addr]&4)>>2)
                                | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&4)<<11) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&4)<<10)
                                | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&4)<<9)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&4)<<8));
                  dlogu3[addr1] =(((packed.buff[(pin&(~0x3))%16 + 3][addr]&8))       | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&8)>>1)
                                | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&8)>>2)    | ((packed.buff[(pin&(~0x3))%16][addr]&8)>>3)
                                | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&8)<<10) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&8)<<9)
                                | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&8)<<8)  | ((packed.buff[(pin&(~0x3))%16][addr+1]&8)<<7));
               }
            }
         }
         if (patlog){
            if (!packed.Pfill(*fullPath1,stopCnt)) return FALSE;
            for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++){
               pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
               quarterBoard = (pin&(~0x3)) + 4;
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;

               for (addr = 0,addr1 = 0; addr < stopCnt; addr = addr +2, addr1++) {

                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;

                  dlogu0[addr1] |= 0;
                  dlogu1[addr1] |= 0;
                  dlogu2[addr1] |=(((packed.buff[(pin&(~0x3))%16 + 3][addr]&1)<<7)    | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&1)<<6)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&1)<<5)    | ((packed.buff[(pin&(~0x3))%16][addr]&1)<<4)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&1)<<17) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&1)<<16)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&1)<<15) | ((packed.buff[(pin&(~0x3))%16][addr+1]&1)<<14));
                  dlogu3[addr1] |=(((packed.buff[(pin&(~0x3))%16 + 3][addr]&2)<<6)    | ((packed.buff[(pin&(~0x3))%16 + 2][addr]&2)<<5)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr]&2)<<4)    | ((packed.buff[(pin&(~0x3))%16][addr]&2)<<3)
                                 | ((packed.buff[(pin&(~0x3))%16 + 3][addr+1]&2)<<16) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+1]&2)<<15)
                                 | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&2)<<14) | ((packed.buff[(pin&(~0x3))%16][addr+1]&2)<<13));

               }
            }
         }

         for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++){
            pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
            quarterBoard = (pin&(~0x3)) + 4;
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            for (addr = 0, addr1 = 0; addr < stopCnt; addr = addr + 2, addr1++) {

               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               tr_write_int(LGPTR, ~0, addr, 0);
               tr_write_int(_DLOGU0,~(pin&(~0x3)),dlogu0[addr1],0);
               tr_write_int(_DLOGU1,~(pin&(~0x3)),dlogu1[addr1],0);
               tr_write_int(_DLOGU2,~(pin&(~0x3)),dlogu2[addr1],0);
               tr_write_int(_DLOGU3,~(pin&(~0x3)),dlogu3[addr1],0);

            }
         }
      return TRUE;
      }
      case Wfcp:
      {
         if (!responseFile || !*responseFile ||
                                    !diagFindFile(responseFile, fullPath)) return FALSE;
         mask0 = mask1 = mask2 = 0x3FCFF;
         tr_write_int(DIALMA, ~0, mask0, 0);
         tr_write_int(DIALMB, ~0, mask1, 0);
         tr_write_int(DIALMC, ~0, mask2, 0);
         tr_write_int(DIALMD, ~0, mask3, 0);

         if (!packed.Mfill(*fullPath,stopCnt)) return FALSE;

         for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++ ){
            pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
            quarterBoard = (pin &(~0x3)) + 4;

            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            tr_write_int(LGPTR, ~0, 0, 0);
            for (addr = 0, addr1 = 0; addr < stopCnt; addr = addr + 16, addr1++ ) {

               if (tr_sp->reset_flag != EVs_RUN_MODE) break;

               dlogu0[addr1] =( ((packed.buff[(pin&(~0x3))%16 + 3][addr+3]&2)<<6)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+2]&2)<<5)
                              | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&2)<<4)  | ((packed.buff[(pin&(~0x3))%16][addr]&2)<<3)
                              | ((packed.buff[(pin&(~0x3))%16 + 3][addr+3]&1)<<3)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+2]&1)<<2)
                              | ((packed.buff[(pin&(~0x3))%16 + 1][addr+1]&1)<<1)  | (packed.buff[(pin&(~0x3))%16][addr]&1));
               dlogu1[addr1] =( ((packed.buff[(pin&(~0x3))%16 + 3][addr+7]&2)<<6)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+6]&2)<<5)
                              | ((packed.buff[(pin&(~0x3))%16 + 1][addr+5]&2)<<4)  | ((packed.buff[(pin&(~0x3))%16][addr+4]&2)<<3)
                              | ((packed.buff[(pin&(~0x3))%16 + 3][addr+7]&1)<<3)  | ((packed.buff[(pin&(~0x3))%16 + 2][addr+7]&1)<<2)
                              | ((packed.buff[(pin&(~0x3))%16 + 1][addr+5]&1)<<1)  | (packed.buff[(pin&(~0x3))%16][addr+4]&1));
               dlogu2[addr1] =( ((packed.buff[(pin&(~0x3))%16 + 3][addr+11]&2)<<6) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+10]&2)<<5)
                              | ((packed.buff[(pin&(~0x3))%16 + 1][addr+9]&2)<<4)  | ((packed.buff[(pin&(~0x3))%16][addr+8]&2)<<3)
                              | ((packed.buff[(pin&(~0x3))%16 + 3][addr+11]&1)<<3) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+10]&1)<<2)
                              | ((packed.buff[(pin&(~0x3))%16 + 1][addr+9]&1)<<1)  | (packed.buff[(pin&(~0x3))%16][addr+8]&1));
               dlogu3[addr1] =( ((packed.buff[(pin&(~0x3))%16 + 3][addr+15]&2)<<6) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+14]&2)<<5)
                              | ((packed.buff[(pin&(~0x3))%16 + 1][addr+13]&2)<<4) | ((packed.buff[(pin&(~0x3))%16][addr+12]&2)<<3)
                              | ((packed.buff[(pin&(~0x3))%16 + 3][addr+3]&15)<<3) | ((packed.buff[(pin&(~0x3))%16 + 2][addr+14]&1)<<2)
                              | ((packed.buff[(pin&(~0x3))%16 + 1][addr+13]&1)<<1) | (packed.buff[(pin&(~0x3))%16][addr+12]&1));
            }
         }

         for (i = 0, quarterBoard = -1;  i < Entries(pinInfo, bd); i++){
            pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;
            quarterBoard = (pin&(~0x3)) + 4;
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;

            for (addr = 0, addr1 = 0; addr < stopCnt; addr = addr + 2, addr1++) {

               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               tr_write_int(LGPTR, ~0, addr, 0);
               tr_write_int(_DLOGU0,~(pin&(~0x3)),dlogu0[addr1],0);
               tr_write_int(_DLOGU1,~(pin&(~0x3)),dlogu1[addr1],0);
               tr_write_int(_DLOGU2,~(pin&(~0x3)),dlogu2[addr1],0);
               tr_write_int(_DLOGU3,~(pin&(~0x3)),dlogu3[addr1],0);

            }
         }
         return TRUE;
      }
      default:
      {
           printf("Error: Wrong Dlog mode.\n");
           return FALSE;
      }
   }
}

void dcv_checklogstatus(int headX, DiagPinInfo& pinInfo, DiagCriteriaInt& criteria, int &noTests,  int &noFails, boolean Debuglog, int bd)
{
   int            i, k, pin, quarterBoard;
   int32          addrMask = 0xFFC;
   unsigned int  failAddr = 0;
   int32          data     = 0;
   int32          failLog  = 0;
   int32          rsltMask = 1;
   char           attr[100];
   char           attf[100];

   criteria.set(HexFormat);
   criteria.setAttributeColumnTitle("_DIALG", "Bits Read 0");
   criteria.setTestIDIncrement(0);

   for (i = 0,quarterBoard = -1; i < Entries(pinInfo, bd); i++, noTests++ )
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) break;
      pin = pinAvailable(pinInfo, i, bd); if(pin < quarterBoard) continue;
      quarterBoard = (pin &(~0x3)) + 4;
      for (k = 0; k < sizeof(bistreg) / sizeof(bistreg[0]); k++)
      {
       failAddr = tr_sp->hwp_to_hw ? ((tr_read_int(headX, bistreg[k].dialg_register, ~(pin&(~0x3)), 0)&addrMask)>>2) : 0;

       sprintf(attr, " Read %s", bistreg[k].dialg_name);
       data = tr_sp->hwp_to_hw ? tr_read_int(headX, bistreg[k].dialg_register, ~(pin&(~0x3)), 0) : 0;

       if (!criteria.equal(pin&(~0x3), failAddr, attr, data&rsltMask, 0))
       {
          if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!"))
          {
             failAddr  = (tr_read_int(headX, bistreg[k].dialg_register, ~(pin&(~0x3)), 0)&addrMask)>>2;
             failLog   = tr_read_int(headX, bistreg[k].dialr_register, ~(pin&(~0x3)), 0);
          }
          noFails++;
       }
       if (Debuglog)
       {
          failAddr  = (tr_read_int(headX, bistreg[k].dialg_register, ~(pin&(~0x3)), 0)&addrMask)>>2;
          sprintf(attf, " Fail Address %s: %4u\n", bistreg[k].dialg_name, failAddr);
          criteria.printf (" %s \n", attf);
          failLog   = tr_read_int(headX, bistreg[k].dialr_register, ~(pin&(~0x3)), 0);
          sprintf(attf, " Fail Log Data %s: %4d\n", bistreg[k].dialr_name, failLog);
          criteria.printf (" %s \n", attf);
       }
      }
   }
   criteria.setTestIDIncrement(1);

   //Clear fail status bit
   tr_write_int(CBALL,~0,3,0);
   for (i = 0; i < sizeof(bistreg) / sizeof(bistreg[0]); i++)
      tr_write_int(bistreg[i].dialg_register,~0, bistreg[i].wp,0);
   tr_write_int(CBALL,~0,2,0);

}

boolean dcv_CheckFreqCounter(DiagPinInfo& pinInfo, GenEnum InputSource, GenEnum1 Gatetime, int lowlim, int hilim, int ExpectedCount, DiagCriteriaInt& criteria, diagNorRun& execStruct, int bd)
{
   int FreqCount, i, Pin;
   int InputSel;
   double delayvalue;
   boolean TestStatus = FALSE;
   boolean ExecStatus = FALSE;

   criteria.set(HexFormat);
   criteria.setTarget(ExpectedCount);
   criteria.setBounds(ExpectedCount - lowlim, ExpectedCount + hilim);
   criteria.setTestIDIncrement(0);
   for (i = 0;  i < Entries(pinInfo, bd); i++){
      Pin = pinAvailable(pinInfo, i, bd);
      InputSel = ((InputSource == RefClockB)||(InputSource == RefClockA)) ? 0x3015 :
         (InputSource == NilGenericEnum) ? (0x70 | (Pin & 3)) : (InputSource | 0x60);
   // Setup Freq Mode Register with External Trigger Enable, Source Select and GateTime
      tr_write_int(TSFREQM, ~Pin, InputSel | Gatetime, 0);

      delayvalue = 0.1;  //  -jnn- was 0.01 changed to ensure stability

      if((InputSource == RefClockB)||(InputSource == RefClockA)||(InputSource == MemClock))
         if (tr_sp->hwp_to_hw)
            EVt_delay(delayvalue, NULL, __FILE__, __LINE__);

      ExecStatus = tr_sp->hwp_to_hw ? execStruct.start(0x3000) : TRUE;

      if((InputSource == RefClockB)||(InputSource == RefClockA)||(InputSource == MemClock))
         if (tr_sp->hwp_to_hw)
            EVt_delay(delayvalue, NULL, __FILE__, __LINE__);

      FreqCount = !tr_sp->hwp_to_hw ? ExpectedCount : tr_read_int(TPA_0, TSFREQC, ~Pin, NULL);
      TestStatus |= criteria.between(Pin, FreqCount);

      if(!TestStatus)
      {
         BreakOnFail::create()->now("Halt On Error After Pattern Execution!");
      }

      tr_write_int(TSFREQM, ~Pin, 0x40, 0);     // Disable TriggerOn Mode
   }
   criteria.setTestIDIncrement(1);

   allPinWrite();
   tr_write_int(SETUP, ~0, 0x10000, 0);     // Restore DMO in Setup

   if (InputSource == RefClockB)
   {
      tr_write_int(SEGID, ~0, 0x10, 0);       // Restore all pins to Segment 0
      tr_write_int(CLKSEL, ~0, 0x10, 0);      // Restore CLKSEL to RefClk 0 for all pins
   }
   allPinWriteOff();
   return TestStatus&&ExecStatus;
}

boolean dcv_InitFreqCounter(GenEnum InputSource, GenEnum1 Gatetime)
{
   boolean successChannel = FALSE;
   boolean successGateTime = FALSE;
   double  delayvalue = 0;


   // Check for valid Source Select option
   switch (InputSource)
   {
   case NilGenericEnum:	/* defines select channel based off of pin */
   case Channel_A:
   case Channel_B:
   case Channel_C:
   case Channel_D:
   case MemClock:
   case RefClockA:
   case RefClockB: { successChannel = TRUE; break; }

      // On Error I do not currently load a default setting.  This may be asked for at a later time
   default: { printf("\nERROR: Invalid Source Select setting"); }
   }

   // Check for valid GateTime option
   switch (Gatetime)
   {
   case GateTime_6_4us:
   case GateTime_64us:
   case GateTime_640us:
   case GateTime_6_4ms:
   case GateTime_64ms:
   case GateTime_640ms: { successGateTime = TRUE; break; }

      // On Error I do not currently load a default setting.  This may be asked for at a later time
   default: { printf("\nERROR: Invalid Gatetime setting"); }
   }

   allPinWrite();
   tr_write_int(TSFREQM, ~0, 0x80000, 0);   // Reset Frequency Counter
   tr_write_int(SETUP, ~0, 0x12000, 0);     // Must set DMO in Setup to open gate for Channel Inputs

   if (InputSource == RefClockB)
   {
      tr_write_int(SEGID, ~0, 0x11, 0);       // Set all pins to Segment 1
      tr_write_int(CLKSEL, ~0, 0x11, 0);      // Set RefClk 1 (CLKSEL = 0x1) for all pins
   }

   allPinWriteOff();

   delayvalue = .01;

   if((InputSource == RefClockB)||(InputSource == RefClockA)||(InputSource == MemClock))
      if (tr_sp->hwp_to_hw)
	 EVt_delay(delayvalue, NULL, __FILE__, __LINE__);
   return (successGateTime & successChannel);

}

// int Entries(DiagPinInfo& pinInfo, int bd)
// {
//    switch (bd)
//    {
//       case 0: return pinInfo.noEntries;
//       case 1: return pinInfo.noFXEntries;
//       case 2: return pinInfo.noHVEntries;
//       case 3: return pinInfo.noHSEntries;
//       case 4: return pinInfo.noFX2Entries;
//       default: return pinInfo.noEntries;
//    }
// }

// int pinAvailable(DiagPinInfo& pinInfo, int pin, int bd)
// {
//    switch (bd)
//    {
//       case 0: return pinInfo.availPins[pin];
//       case 1: return pinInfo.availFXPins[pin];
//       case 2: return pinInfo.availHVPins[pin];
//       case 3: return pinInfo.availHSPins[pin];
//       case 4: return pinInfo.availFX2Pins[pin];
//       default: return pinInfo.availPins[pin];
//    }
// }
#if HWDebug
int delayVal;

static void delayFn(int v) {delayVal = v;}
#endif


