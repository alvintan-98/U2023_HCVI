// Run Diagnostic Pattern


#include <diagRunPattern.hxx>
#include <breakInTest.hxx>
#include "include/RunTimeData.hxx"
#include <breakOnFail.hxx>
#include <diagFindFile.hxx>
#include <verilogSim.hxx>
#include "DCVDatalog/diagCriteria.hxx"

//#define HWDebug 1

struct timeperloop { int loopCnt; double time;};

static timeperloop looptime[] = {{0x3000, 1.0}};         // This is the time per 0x3000 loop using 440MHz system.


// Local Functions

static int32 getMask(int halfBoard, int i, DiagPinInfo& pinInfo, int bd = 0 );
static int32 getLogMask(int quarterBoard,int i, int pos,DiagPinInfo& pinInfo,
                        int shift,int32 rdmask, int bd = 0);

static int  BusyPoll(int headX, int32 timeout = 0x3000);
static void Reset();
static double delaystatus(double &delay, double loopdly);
// static int pinAvailable(DiagPinInfo& pinInfo, int pin, int bd = 0);
// static int Entries(DiagPinInfo& pinInfo, int bd = 0);

// Constructor -- set some uninteresting default values.
DiagNormalRun::DiagNormalRun(BaseSymbol* PreExecMicroFlow, BaseSymbol* PostExecMicroFlow) {

  preExecMicroFlow = PreExecMicroFlow; postExecMicroFlow = PostExecMicroFlow;

  headX = 0; SeqMatch = SeqMatchMask = 0; logMode = DlogA;
  }
DiagNormalRun::DiagNormalRun() {
  headX = 0; SeqMatch = SeqMatchMask = 0; logMode = DlogA;
  }


// Set up and execute a pattern

boolean DiagNormalRun::start(int32 timeout) {
   int32          temp = 0/*, dummy_read = 0*/;
int            i;
int            r;

  // Clear continuous flag if it is set

  if (tr_read_int(headX, IGTSMD, ~0, &temp) & 0x100)
  {tr_write_int(IGTSMD, ~0, 0x200, 0); BusyPoll(headX, timeout);}

  tr_write_int(TSSEQM, ~0, (SeqMatchMask << 16) | (SeqMatch & 0xFFFF), 0);

  //  Clear out the logs

  allPinWrite(); enableAddrIncr(); tr_write_int(LGPTR, ~0, 0, 0);

  for (i = 0; i < NoLogEntries; i++) {
    tr_write_int(_DLOGU0, ~0, 0, 0); tr_write_int(_DLOGU1, ~0, 0, 0);
    tr_write_int(_DLOGU2, ~0, 0, 0); tr_write_int(_DLOGU3, ~0, 0, 0);
    }

  disableAddrIncr(); allPinWriteOff();

  tr_write_int(PMDG, ~0, logMode | 0x2000, 0);              // Set logging mode

  /*dummy_read =*/ tr_read_int(headX, TSSTAT, ~0, &temp);

  BreakInTest::create()->now("Halt On Test Before Pattern Execution !!!", 0);

  tr_write_int(TSSMODE, ~0, 3, 0); r = !BusyPoll(headX, timeout);       // Run pattern now!

  // Execute 2nd break point only if we are still running (i.e., reset not hit)

  if (tr_sp -> reset_flag == EVs_RUN_MODE)
      if(  BreakInTest::create()->now("Halt On Test after executing pattern!", 0))
           tr_write_int(TSSMODE, ~0, 3, 0); r = !BusyPoll(headX, timeout);   // In case waveform capturetool has been used
  return r;
  }

// Like ::start(), but intended for applications where the pattern runs
// continuously.  It does not poll the busy bit.
boolean DiagNormalRun::startContinuous(void)
{
int32          temp = 0/*, dummy_read = 0*/;
int            i;
boolean        r = FALSE;

  // Clear continuous flag if it is set
  if (tr_read_int(headX, IGTSMD, ~0, &temp) & 0x100) {
     tr_write_int(IGTSMD, ~0, 0x200, 0);
     EVt_delay(0.1e-3, NULL, __FILE__, __LINE__);
  }

  tr_write_int(TSSEQM, ~0, (SeqMatchMask << 16) | (SeqMatch & 0xFFFF), 0);

  //  Clear out the logs

  allPinWrite(); enableAddrIncr(); tr_write_int(LGPTR, ~0, 0, 0);

  for (i = 0; i < NoLogEntries; i++) {
    tr_write_int(_DLOGU0, ~0, 0, 0); tr_write_int(_DLOGU1, ~0, 0, 0);
    tr_write_int(_DLOGU2, ~0, 0, 0); tr_write_int(_DLOGU3, ~0, 0, 0);
    }

  disableAddrIncr(); allPinWriteOff();

  tr_write_int(PMDG, ~0, logMode | 0x2000, 0);              // Set logging mode

  /*dummy_read =*/ tr_read_int(headX, TSSTAT, ~0, &temp);

  BreakInTest::create()->now("Halt On Test Before Pattern Execution !!!", 0);

  tr_write_int(TSSMODE, ~0, 3, 0); // r = !BusyPoll(headX, timeout);       // Run pattern now!

  // Execute 2nd break point only if we are still running (i.e., reset not hit)

#if 0
  if (tr_sp -> reset_flag == EVs_RUN_MODE)
      if(  BreakInTest::create()->now("Halt On Test after executing pattern!", 0))
           tr_write_int(TSSMODE, ~0, 3, 0); r = !BusyPoll(headX, timeout);   // In case waveform capturetool has been used
#endif

  return r;
} // end DiagNormalRun::startContinuous()

// Similar to StopPattern, but does not check for a timeout, since the
// pattern is expected to be running.
boolean DiagNormalRun::stopPatternContinuous()
{
   const int32 Pattern_Poll_Count = 50;
   int32 clock = 0/*, busy_status*/;
   int32 errval, *errptr = &errval;

   /*busy_status =*/ tr_read_int(TPA_0, TSSMODE, -1, errptr);
   /*busy_status =*/ tr_read_int(TPA_0, TSSMODE, -1, errptr);

   /*if (! EVt_CONNECTED_TO_TESTER)
      busy_status = 0x0;*/

   EVt_delay(0.1e-3, NULL, __FILE__, __LINE__);
   if (1)
   {
      tr_write_int(TSSMODE, -1, 0x00A0A00A, 0);
   }

   return(true);
} // end DiagNormalRun::StopPatternContinuous()

struct Pack_Word {

FILE*   lu;                                  // Source file of data
int     noData;                              // Number of elements of buffer in use

int     noWords;                             // Number of words in buffer
int32*  buf;                                 // Buffer of packed (right to left) nibbles
int32   buff[16][1024];
int32   buffz[32][1024];                       //--mk
boolean endOfLog;
boolean isASpace;
boolean wildcard;

  Pack_Word() {noData = 0; noWords = 0; buf = 0; endOfLog = TRUE; isASpace = FALSE; wildcard = FALSE;}
 ~Pack_Word() {if (buf)  {delete [] buf;  buf = 0;}}


  boolean fill(char* fileName);
  boolean Apgfill(char* fileName, int start, int stop);
  boolean Pfill(char *fileName, int& stop);
  boolean Mfill(char *fileName, int stop, int start = 0);
  boolean stuff(int32* expectedlog, int32 logmask, int position, int32 stop);
  boolean WFLogfill(char* fileName);

private:

  boolean getDigit(int& digit);
  boolean getDigits(int& digit);
  boolean getChar(int& digit);


};


// Check for result by examining the response log

boolean responseLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,
                         DCV::DiagCriteriaInt& criteria, int &noTests, int &noFails,
                         boolean Debuglog, int bd) {
NewString      fullPath;
Pack_Word      packed;
int            i, halfBoard;
int            pin;
int32          mask, data;
unsigned int  addr;
boolean        rslt = TRUE;
char           attr[100];
int            noEntries = Entries(pinInfo, bd);

  criteria.set(HexFormat);
  criteria.setAttributeColumnTitle("FAILSD8", "Bits Read F7-F0");

  if (!expectedFileName || !*expectedFileName ||
                                    !diagFindFile(expectedFileName, fullPath)) return FALSE;

  if (!packed.fill(*fullPath))
      return FALSE;

  criteria.setTestIDIncrement(0);

  for (i = 0, halfBoard = -1; i < Entries(pinInfo, bd); i++) {

     pin = pinAvailable(pinInfo, i, bd);
     if (pin < halfBoard) continue;

    halfBoard = (pin / 8) * 8;
    mask = getMask(halfBoard, i, pinInfo, bd);

    if (tr_sp->reset_flag != EVs_RUN_MODE) break;

    tr_write_int(LGPTR, ~0, 0, 0);
    enableAddrIncr();

    for (addr = 0; addr < packed.noData; addr++, noTests++) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;

      data = diagUseHW() ? tr_read_int(headX, FAILSD8, ~halfBoard, 0) : packed.buf[addr];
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

  disableAddrIncr();

  Reset();

  return rslt;
  }


static int32 getMask(int halfBoard, int i, DiagPinInfo& pinInfo, int bd) {
int   end   = halfBoard + 8;
int32 nibble;
int32 mask  = 0;
int   noEntries = Entries(pinInfo, bd);

  for (; halfBoard < end; halfBoard++) {

     if (i < noEntries && pinAvailable(pinInfo,i,bd) == halfBoard) {
         nibble = 0xf;
         i++;
     }
     else
         nibble = 0;

     mask |= nibble << (4*(halfBoard % 8));
    }

  return mask;
  }



#if HWDebug

static void delayFn(int v);

#endif


// Check for busy signal
// SPR# LTXun14190 Added pass-in parameter timeout with a default value of 0x3000

static int  BusyPoll(int headX, int32 timeout)
{
   int32 temp = 0, /*dummy_read = 0,*/ kal_on = 0x2000000;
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

   /*dummy_read  =*/ tr_read_int(headX, TSSTAT, ~0, &temp);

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
   if ((!status) && ((Busy&EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT) && (!(Busy&kal_on)))  // Some patgen does not shut down when it should.
   {                                                                                  // Hack for now to get away with kal end pattern.
      for (pec = 0; pec <MAX_TESTER_PINS/PINS_PER_PE; pec++)                          // Need to provide new SQST then turn the kal off properly by writing 0xc00 to TSSMODE.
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

boolean Pack_Word::fill(char* fileName) {
int    pos, digit, n;
int32* p;

  lu = fopen(fileName, "r"); noData = 0; noWords = 0;

  if (!lu) {printf("Unable to open expected file: %s\n", fileName); return FALSE;}

  noWords = 1;

  if (buf) delete [] buf;     buf = new int32[noWords];

  for (noData = 0; getDigit(digit); noData++) {

    if (noData >= noWords) {

      n = 2 * noWords; p = new int32[n];

      if (!p) {printf("Unable to allocate memory in Pack_Word\n"); break;}

      memcpy(p, buf, noWords * sizeof(int32)); delete [] buf; buf = p; noWords = n;
      }

    buf[noData] = 0;

    for (pos = 0; pos < 32; pos += 4) buf[noData] |= digit << pos;
    }

  fclose(lu); return TRUE;
  }

boolean Pack_Word::Apgfill(char* fileName, int start, int stop) {
int    pos, digit, n;
int32* p;

  lu = fopen(fileName, "r"); noData = 0; noWords = 0;

  if (!lu) {printf("Unable to open expected file: %s\n", fileName); return FALSE;}

  noWords = 1;

  if (buf) delete [] buf;     buf = new int32[noWords];

  //Throw away unnessary data.
  for (int stt = 0; stt < start; stt ++) {
      getDigit(digit);
  }

  for (noData = 0; getDigit(digit)&& (noData < stop); noData++) {

    if (noData >= noWords) {

      n = 2 * noWords; p = new int32[n];

      if (!p) {printf("Unable to allocate memory in Pack_Word\n"); break;}

      memcpy(p, buf, noWords * sizeof(int32)); delete [] buf; buf = p; noWords = n;
      }

    buf[noData] = 0;

    for (pos = 0; pos < 32; pos += 4) buf[noData] |= digit << pos;
    }

  fclose(lu); return TRUE;
  }

// Read one character from file, interpret as a hex digit and return value of digit in digit
// and TRUE.  When end of file is reached or the character is not a hex digit return FALSE.

boolean Pack_Word::getDigit(int& digit) {
int ch = fgetc(lu);

  if (ch == EOF) return FALSE;

  if ('0' <= ch && ch <= '9') {digit = ch - '0';      return TRUE;}

  if ('a' <= ch && ch <= 'z') {digit = ch - 'a' + 10; return TRUE;}

  if ('A' <= ch && ch <= 'Z') {digit = ch - 'A' + 10; return TRUE;}

  return FALSE;
  }


boolean Pack_Word::getChar(int& digit) {
int ch = fgetc(lu);
endOfLog = FALSE;
isASpace = FALSE;
wildcard = FALSE;
  if (ch == EOF) return FALSE;

  if ('0' <= ch && ch <= '9' ) {digit = ch - '0';      return TRUE;}

  if ('a' <= ch && ch <= 'z' ) {digit = ch - 'a' + 10; return TRUE;}

  if ('A' <= ch && ch <= 'Z' ) {digit = ch - 'A' + 10; return TRUE;}

  if (ch == ';' )  {digit = ch ; endOfLog = TRUE; return endOfLog;}

  if (ch == '\n')  {digit = ch ; endOfLog = TRUE; return endOfLog;}

  if (ch == ' ')   {digit = ch ; isASpace = TRUE; return isASpace;}

  if (ch == '?')   {digit = ch ; wildcard = TRUE; return wildcard;}

  return FALSE;
  }
boolean Pack_Word::getDigits(int& digit) {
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

boolean Pack_Word::stuff(int32* expectedlog, int32 logmask, int position,  int32 stop){
int    pos;

  noData = 0;

  if (expectedlog == NULL) {printf("NULL expected log \n"); return FALSE;}

  if (buf) delete [] buf;     buf = new int32[stop];

  for (noData = 0; noData < stop ; noData++) {

    buf[noData] = 0;

    for (pos = 0; pos < 32; pos += position)
         buf[noData] |= (expectedlog[noData] & logmask) << pos;
    }

  return TRUE;
  }



boolean Pack_Word::Pfill(char* fileName, int& stop) {
int     pin, pinlog, digit, n, m, stp;

  m = 0;

  for (pin = 0; pin < 16; pin++)
    for (pinlog = 0; pinlog < 1024; pinlog++) buff[pin][pinlog] = 0;

  lu = fopen(fileName, "r"); noData = 0; noWords = 0;

  if (!lu) {printf("Unable to open expected file: %s\n", fileName); return FALSE;}

  for ( n = 0; n < 16 ; n ++ ) {

    // throw away the rest of the data after stop count reached

    while (!endOfLog && (m == stop)) getChar(digit);

    endOfLog = FALSE;

    for ( m = 0; m < stop && !endOfLog; m++) {

      isASpace = FALSE;

      while (getChar(digit) && !isASpace && !endOfLog)
      {
         if (wildcard) buff[n][m] = 0xff;
         else buff[n][m] = (buff[n][m]<<4) | digit;
      }
    }
    stp = m - 1;
  }
  stop = stp;
  fclose(lu); return TRUE;
}

boolean Pack_Word::Mfill(char* fileName, int stop, int start) {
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


boolean Pack_Word::WFLogfill(char* fileName) {
int    digit, n;
int32* p;

  lu = fopen(fileName, "r"); noData = 0; noWords = 0;

  if (!lu) {printf("Unable to open expected file: %s\n", fileName); return FALSE;}

  noWords = 1;

  if (buf) delete [] buf;     buf = new int32[noWords];

  for (noData = 0; getDigit(digit); noData++) {

    if (noData >= noWords) {

      n = 2 * noWords; p = new int32[n];

      if (!p) {printf("Unable to allocate memory in Pack_Word\n"); break;}

      memcpy(p, buf, noWords * sizeof(int32)); delete [] buf; buf = p; noWords = n;
      }

    buf[noData] = digit;

    }

  fclose(lu); return TRUE;
  }


boolean patternLogCheck(int32* expectedLog, int headX, DiagPinInfo& pinInfo, int32 Stopcnt,
                           dcv_DlogMode logMode, DCV::DiagCriteriaInt& criteria,
                        int &noTests,  int &noFails, boolean Debuglog, int bd) {
NewString      fullPath;
Pack_Word      packed;
int            i, quarterBoard;
int            pin;
int32          mask, data, Rdmask;
unsigned int  addr;
boolean        rslt = TRUE;
int            bitshift;
char           attr[100];
char           stdoutM[50];
char           stdoutN[50];
  criteria.set(HexFormat);
  criteria.setAttributeColumnTitle("Bits Read ", " P3-P0 or P15-P0");
  criteria.setTestIDIncrement(0);
  criteria.setAddressPresent();

  if (!expectedLog) return FALSE;        //need to verify later
   // Check PLOGD4
  if (logMode == DlogA ) { Rdmask = 0x0; sprintf(stdoutM, " Testing DlogA\n");}
  if (logMode == DlogB ) { Rdmask = 0xF; sprintf(stdoutM, " Testing DlogB\n");}
  if (logMode == DlogC ) { Rdmask = 0x3F; sprintf(stdoutM, " Testing DlogC\n");}
  if (logMode == DlogD ) { Rdmask = 0x3; sprintf(stdoutM, " Testing DlogD\n");}

  bitshift = 8;

  if (!packed.stuff(expectedLog, Rdmask, bitshift, Stopcnt)) return FALSE;

  for (i = 0, quarterBoard = -1; i < Entries(pinInfo, bd); i++) {

    pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;

    quarterBoard = (pin / 4) * 4; mask = getLogMask(quarterBoard, i, 4, pinInfo, 8, Rdmask, bd);

    if (tr_sp->reset_flag != EVs_RUN_MODE) break;

    tr_write_int(LGPTR, ~0, 0, 0); enableAddrIncr();

    for (addr = 0; addr < packed.noData; addr++, noTests++) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;

      data = diagUseHW() ? tr_read_int(headX, PLOGD4, ~quarterBoard, 0) : packed.buf[addr];

      if (!Debuglog){

        sprintf(attr, "PLOGD4@ %4d", quarterBoard) ;

        for (int j = 0; j < 4 ; j++){
         if (!criteria.equal(quarterBoard + (j % 4), addr, attr, data & mask & (0x3f << j*8),
                                                  packed.buf[addr] & mask& (0x3f << j*8))) {

             if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!",stdoutM))
                               {tr_write_int(LGPTR, ~0, addr+1, 0); enableAddrIncr();}

             rslt = FALSE; noFails++;
          }
         }
       }
      else
        {
         sprintf(attr, "Read PLOGD4 at  inst %4d", quarterBoard) ;

         if (!criteria.equal(quarterBoard, addr, attr, data & mask,
                                                                 packed.buf[addr] & mask)) {

            if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!",stdoutM))
                              {tr_write_int(LGPTR, ~0, addr+1, 0); enableAddrIncr();}

            rslt = FALSE; noFails++;
        }
       }
      }



    quarterBoard += 4;
    }
  criteria.setTestIDIncrement(1);
  disableAddrIncr(); Reset();
   // Check PLOGD16
 if (logMode == DlogD) {
     Rdmask   = 0x3;
     bitshift = 2;
     sprintf(stdoutN, " Testing DlogD. Reading PLOGD16\n");

 if (!packed.stuff(expectedLog, Rdmask, bitshift, Stopcnt)) return FALSE;
  criteria.setTestIDIncrement(0);

  for (i = 0, quarterBoard = -1; i < Entries(pinInfo, bd); i++) {

    pin = pinAvailable(pinInfo, i, bd);   if (pin < quarterBoard) continue;

    quarterBoard = (pin / 16) * 16; mask = getLogMask(quarterBoard, i, 16,
                                                      pinInfo, 2, Rdmask, bd);

    if (tr_sp->reset_flag != EVs_RUN_MODE) break;

    tr_write_int(LGPTR, ~0, 0, 0); enableAddrIncr();

    for (addr = 0; addr < packed.noData; addr++, noTests++) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;

      data = diagUseHW() ? tr_read_int(headX, PLOGD16, ~quarterBoard, 0) : packed.buf[addr];

      if (!Debuglog){

        sprintf(attr, "PLOGD16@ %4d", quarterBoard) ;

        for (int j = 0; j < 16 ; j++){
         if (!criteria.equal(quarterBoard + (j % 16), addr, attr,
                       data & mask & (0x3 << j*2), packed.buf[addr] & mask & (0x3 << j*2))){

             if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!",stdoutN))
                               {tr_write_int(LGPTR, ~0, addr+1, 0); enableAddrIncr();}

             rslt = FALSE; noFails++;
          }
         }
       }
      else
       {
         sprintf(attr, "Read PLOGD16 at  inst %4d", quarterBoard) ;

         if (!criteria.equal(quarterBoard, addr, attr, data & mask,
                                                                 packed.buf[addr] & mask)) {

           if (BreakOnFail::create()->now("Halt On Error After Pattern Execution!",stdoutN))
                             {tr_write_int(LGPTR, ~0, addr+1, 0); enableAddrIncr();}

           rslt = FALSE; noFails++;
          }
       }
     }
    quarterBoard += 16;
    }
  criteria.setTestIDIncrement(1);
   }
  disableAddrIncr(); Reset(); return rslt;
}


static int32 getLogMask(int quarterBoard, int i, int pos, DiagPinInfo& pinInfo,
                        int shift, int32 rdmask, int bd ) {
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


boolean PLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,int stopCnt,
                            DCV::DiagCriteriaInt& criteria, dcv_DlogMode logMode,
                  int &noTests, int &noFails, boolean Debuglog, int bd) {
NewString      fullPath;
Pack_Word      packed;
int            i, quarterBoard, pin;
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

    quarterBoard = (pin / 4) * 4; mask = getLogMask(quarterBoard, i, 4, pinInfo, 8, Rdmask, bd);

    if (tr_sp->reset_flag != EVs_RUN_MODE) break;

    tr_write_int(LGPTR, ~0, 0, 0); enableAddrIncr();

    for (addr = 0; addr < stopCnt; addr++, noTests++) {

      if (tr_sp->reset_flag != EVs_RUN_MODE) break;
      expectedlog = (packed.buff[pin%16 + 3][addr]<<24) | (packed.buff[pin%16 + 2][addr]<<16)
                   | (packed.buff[pin%16 + 1][addr]<<8) | (packed.buff[pin%16][addr]);

      data = diagUseHW() ? tr_read_int(headX, PLOGD4, ~quarterBoard, 0) : expectedlog;

       // skip wildcard
      if ((packed.buff[pin%16 + 3][addr] == 0xff) || (packed.buff[pin%16 + 2][addr] == 0xff)||
          (packed.buff[pin%16 + 1][addr] == 0xff) || (packed.buff[pin%16][addr] == 0xff))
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

boolean responseMuxLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,int stopCnt,
                            DCV::DiagCriteriaInt& criteria, dcv_DlogMode logMode,
                            int &noTests, int &noFails, boolean Debuglog, int startCnt, int bd) {
NewString      fullPath;
Pack_Word      packed;
int            i, haftBoard, pin, upper;
int32          mask, Rdmask, data, expectedlog;
unsigned int  addr;
boolean        rslt = TRUE;
char           attr[100];

  criteria.set(HexFormat);
  criteria.setAttributeColumnTitle("FAILSD8", "Bits Read F7-F0");
  criteria.setTestIDIncrement(0);

  if (!expectedFileName || !*expectedFileName ||
                                    !diagFindFile(expectedFileName, fullPath)) return FALSE;

  if (logMode == DlogA ) Rdmask = 0xF;
  if (logMode == DlogB ) Rdmask = 0x3;
  if (logMode == DlogC ) Rdmask = 0x3;
  if (logMode == DlogD ) Rdmask = 0x3;

  if (!packed.Mfill(*fullPath,stopCnt,startCnt)) return FALSE;



  for (i = 0, haftBoard = -1; i < Entries(pinInfo, bd); i++) {

    pin = pinAvailable(pinInfo, i, bd);   if (pin < haftBoard) continue;

    haftBoard = (pin / 8) * 8; mask = getLogMask(haftBoard, i, 8, pinInfo, 4, Rdmask, bd);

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


// Check for result by examining the response log

boolean ApgresponseLogCheck(const char* expectedFileName, int headX, DiagPinInfo& pinInfo,
                         DCV::DiagCriteriaInt& criteria, int &noTests, int &noFails,
                            int startcount, int stopcount, boolean Debuglog, int bd) {
NewString      fullPath;
Pack_Word      packed;
int            i, halfBoard;
int            pin;
int32          mask, data;
unsigned int  addr;
boolean        rslt = TRUE;
char           attr[100];

  criteria.set(HexFormat);
  criteria.setAttributeColumnTitle("FAILSD8", "Bits Read F7-F0");
  criteria.setTestIDIncrement(0);

  if (!expectedFileName || !*expectedFileName ||
                                    !diagFindFile(expectedFileName, fullPath)) return FALSE;

  if (!packed.Apgfill(*fullPath,startcount,stopcount)) return FALSE;

  for (i = 0, halfBoard = -1; i < Entries(pinInfo, bd); i++) {

    pin = pinAvailable(pinInfo, i, bd);   if (pin < halfBoard) continue;

    halfBoard = (pin / 8) * 8;   mask = getMask(halfBoard, i, pinInfo);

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


boolean CheckWaveFormLog(const char* expectedFileName, DiagPinInfo& pinInfo, int WFSampleSkip,
                         int* WFlgSkip, DCV::DiagCriteriaInt& Criteria, int &noTests,  int &noFails, int bd)
{  // CheckWaveFormLog
NewString   fullPath;
Pack_Word   packed;
   int32* PinsDataI[PINS_PER_TPA + 1];
   const int ConstVectors = 16; //16 response log vector per read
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
   Criteria.setTestIDIncrement(0);

   if (!*expectedFileName || !diagFindFile(expectedFileName, fullPath)) return FALSE;

   if (!packed.WFLogfill(*fullPath)) return FALSE;

   for( temp = 0; temp < (PINS_PER_TPA + 1); temp++ )
      PinsDataI[temp] = new int32[2056];

   int32 dcv_StartAddr = 0x0;
   int32 dcv_StopAddr = dcv_StartAddr + (packed.noData - 1);

   // Convert read data from WFCP to individual logged samples
   for ( Pin = 0; Pin < Entries(pinInfo, bd) ; Pin++)
   {
      PinIndex = pinAvailable(pinInfo,Pin,bd);

      tr_write_int(dcv_PointerReg, ~0, dcv_StartAddr, 0); //start address
      log_index = 0;
      enableAddrIncr();
      for (Index = 0; Index < ((packed.noData + WFlgSkip[PinIndex])/ConstVectors); Index++) {
         if (tr_sp->hwp_to_hw == FALSE)
            {
                for( count = 0; count < ConstVectors; count++ )
                    {
                     PinsDataI[PinIndex][log_index] = packed.buf[log_index];
                     log_index++;
                    }
            }
         else
            {
                tempData = tr_read_int(TPA_0, dcv_DataReg, ~PinIndex, &temp);

                for( count = 0; count < ConstVectors; count++ )
	                {
	                 PinsDataI[PinIndex][log_index] = (tempData  >> (30 - (2*count) )) & 0x3;
	                 log_index++;
	                }
            }
        }

      // For non 16 dcv_VectorCount

     if( ( (packed.noData + WFlgSkip[PinIndex]) % ConstVectors ) != 0 )
        if (tr_sp->hwp_to_hw == FALSE)
	       {
	           for( count = 0; count < ConstVectors; count++ )
	               {
	                PinsDataI[PinIndex][log_index] = packed.buf[log_index];
	                log_index++;
	               }
           }
        else
           {
	        tempData = tr_read_int(TPA_0, dcv_DataReg, ~PinIndex, &temp);
	        for( count = 0; count < ((packed.noData + WFlgSkip[PinIndex]) % ConstVectors) ; count++ )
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
       boolean holdvalue= FALSE;
       int WFSkipArray[] = {0, -1, 1, -2, 2,-3, 3, -4, 4, -3, 3, -2, 2, -1, 1, 0};

       PinIndex = pinAvailable(pinInfo,Pin,bd);
       int tempt = WFlgSkip[PinIndex];

     for ( i = 0; (i < 16) && tryAgain; i++) {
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

               //              printf ("Data      = %d\n",PinsDataI[PinIndex][Index + WFlgSkip[PinIndex]]);
               //              printf ("Expected  = %d\n",packed.buf[Index]);

               if (Criteria.equal(PinIndex, msg_local, PinsDataI[PinIndex][Index + WFlgSkip[PinIndex]],
                                                                                      packed.buf[Index]))
                  noTests++;
               else
                 {
                  BreakOnFail::create()->now("Halt On Error After Pattern Execution!");
                  noTests++;
                  noFails++;
                  Result = FALSE;
//                  printf ("Logskip at Pin %d     = %d\n",PinIndex, WFlgSkip[PinIndex]);
                 }

             }

      }

   }

   for( temp = 0; temp < (PINS_PER_TPA + 1); temp++ )
   {
      delete [] PinsDataI[temp];
      PinsDataI[temp] = NULL;
   }

  Criteria.setTestIDIncrement(0);

   return (Result);
}

void waveformCaptureLogSkip(DiagPinInfo& pinInfo,int* WFlgSkip, int bd)
{
    int temp;
    int templog;
    int wfcp;

    memset(WFlgSkip, 0, (PINS_PER_TPA+1)*sizeof(int));

    if(tr_sp->hwp_to_hw == TRUE){
      wfcp = 0;
      for (int ii = 0; ii < Entries(pinInfo, bd); ii++) {
         int i = pinAvailable(pinInfo,ii, bd);
       tr_write_int(LGPTR, ~0, 0x0 , 0); //start log address
       enableAddrIncr();
       for (int log = 0  ; log < 1024; log ++){
         templog = tr_read_int(TPA_0, WFCP, ~i, &temp);

        for (int log1 = 0; log1 <16; log1++){
                wfcp = (templog  >>  (30 - (2*log1))) & 0x3;
                if ((wfcp != 2)&& (WFlgSkip[i]<30))  // to speed up search time
                   WFlgSkip[i]++;
                else if (WFlgSkip[i] == 30)
                    {
                      printf("Calibration failed at pin %d -- Log trigger might be missing.\n",i);
                      log1 = 17; log = 1024;
                    }
                else {log1 = 17; log = 1024;}
        }
       }
       //      printf("WFlgSkip at pin %d: %d\n",i,WFlgSkip[i]);
       disableAddrIncr();
       tr_write_int(LGPTR, ~0, 0x0 , 0); //start log address
      }
    }
}


#if HWDebug
int delayVal;

static void delayFn(int v) {delayVal = v;}
#endif


