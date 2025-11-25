//******************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Description: See Header file and notes below.
//
// Author:      Harrison Chu
// Module:      MicroInstructions.cxx
// Created:     03/092007
//
//******************************************************************************************

//
// NOTES TO USER:
//    General Test Instructions:
//                1.) dcv_TestFunction must be set to microinstruction
//                2.) genericEnum contains the Microinstruction tests available for VX6
//                3.) ExpectedCount contains the Cycle Count value for the Microinstruction tests
//                4.) GenericInt contains the TimeOut value needed by the PatternLoader
//
//    Specific Test Instructions:
//                5.) GenericInt_1 contains an address value for the JSRI tests
//                6.) loopCount contains the expected Loop Counter value
//                7.) to run the Reload Counter tests, you must select ReloadCounter from the loopMode field
//                    and set the appropriate LoopCounter in genericEnum
//
//



#include "MicroInstructions.hxx"
#include "diagFindFile.hxx"
#include "cosmlib/numeric/Random.h"
#include "breakInTest.hxx"
#include "include/RunTimeData.hxx"

enum { NoChannels = 4 };



struct Item : public Node {
int value;

  Item();
 ~Item() {}

  Node* clone() {return 0;};
  };

Item::Item(){
  value = 0;
  }


class ItemListIterator : public ListIterator {
public:

  ItemListIterator(List& l) : ListIterator(l) {}

  Item* startLoop()     {return (Item*) ListIterator::startLoop();}

  Item* nextNode()      {return (Item*) ListIterator::nextNode();}

  Item* removeCurNode() {return (Item*) ListIterator::removeCurNode();}
  };


// Local functions

static boolean local_BusyPoll(int timeOut);
static boolean CONT_BusyCheck(int32 timeout);
static int ReadCycleCounter(DiagPinInfo &pinInfo);

// Create diagnostic object and execute the test.
void ExecuteMicroIn(Vx6DiagContext& ctx)
{
   MicroInst diag(ctx);
   diag.ExecuteTest();
} // end ExecuteMicroInstTest


void MicroInst::ExecuteTest()
{
   int           TimeOut;
   //boolean       result;
   DiagLoaders   load;
   DiagNormalRun patternRun(PreExecMicroFlow, PostExecMicroFlow);

   if (!FileLoaded(load))
      return;

   initializeNormalRun(dlogModeEnum, patternRun);

   if (loopMode == dcv_ReloadCounter && !SimulateMode)                       // if running the Reload Counter Test
   {
      tr_write_int(IGTSMD, ~0, 0x30000, 0);                                  // set the LR bit in IGTSMD register
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
   }
   // Execute the pattern
   switch (genericEnum)
   {
      case ContinuousRun: { startContMode();       break; }
      case Jsri:          { startJSRI(patternRun); break; }
      case Lda:           { CpmCallingDpm(patternRun);break;}
      default:
      {
         TimeOut = GenericInt < TR_NO_INT ? GenericInt : 0x3000;             // GenericInt contains the timeout value passed to the patternloader

         if (!patternRun.start(TimeOut))
         {
            Criteria.printf("Test timed out\n");
            return;
         }
      }
   } // end switch

   // Check appropriate log
   switch (genericEnum)
   {
      case IgnoreFail:
      case Lda:
      case Jsri:            { /*result = TRUE;*/                                     break; } // No logs checked
      case Tci:             { /*result =*/ std::ignore = CheckCycleCounter();                      break; } // No logs checked
      case ContinuousRun:   { /*result =*/ std::ignore = CheckCONT();                              break; }
      case JsrStack:        { /*result =*/ std::ignore = CheckJsrStack();                          break; } // Checks JSR Stack
      case Jsr:             { /*result =*/ std::ignore = CheckExpectedResult(LGPTR, CPMALD);       break; } // JSR test checks CPM Address
      case DpmRepeat:       { /*result =*/ std::ignore = (boolean)(CheckCycleCounter() & CheckExpectedResult(LGPTR, DPMALD, 64, 379)); break; }
      case LoopCounter1:    { /*result =*/ std::ignore = (boolean)(CheckCycleCounter() & CheckLoopCounter(IGCNT1));  break; } // Checks Loop Counter 1 value
      case LoopCounter2:    { /*result =*/ std::ignore = (boolean)(CheckCycleCounter() & CheckLoopCounter(IGCNT2));  break; } // Checks Loop Counter 2 value
      case LoopCounter3:    { /*result =*/ std::ignore = (boolean)(CheckCycleCounter() & CheckLoopCounter(IGCNT3));  break; } // Checks Loop Counter 3 value
      case LoopCounter4:    { /*result =*/ std::ignore = (boolean)(CheckCycleCounter() & CheckLoopCounter(IGCNT4));  break; } // Checks Loop Counter 4 value
      case Stp:             { /*result =*/ std::ignore = (boolean)(CheckCycleCounter() & CheckStopOnFail());         break; } // Checks Cycle Counter --mk
      case RepeatUntilPass: { /*result =*/ std::ignore = (boolean)(CheckCycleCounter() & CheckRPTP());             break; } // Checks for repeat until pass --mk
      default:              { /*result =*/ std::ignore = (boolean)(CheckCycleCounter() & CheckExpectedResult(LGPTR, CPMALD)); break; } // Default Checks CPM Address Log
   } // end switch

   if (loopMode == dcv_ReloadCounter && !SimulateMode)                       // if running the Reload Counter Test
   {
      tr_write_int(IGTSMD, ~0, 0x20000, 0);                                  // clear the LR bit in IGTSMD register
      EVt_delay(1, "Delay added", __FILE__, __LINE__); //make sure the busy bit is off
   }
} // end MicroInst::ExecuteTest()



//
// This function compares the register value against the values stored
// in the expected file.
//
boolean MicroInst::CheckExpectedResult(int RegisterPtr, int Register,
				       int StartCount, int EndCount)
{
   List             list;
   ItemListIterator iter(list);
   Item*            item;
   int              pin, v;
   unsigned int    j;
   boolean          success;

   LoadFile(ExpectedFile, list);

//   Criteria.forceHeading();
   if (genericEnum != Jsri)
      Criteria.setAddressPresent();
   Criteria.setTestIDIncrement(0);

   for (pin = 0; pin < pinInfo.endPin(); pin += 16)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;

      for (item = iter.startLoop(), j = StartCount;
	   item && j < EndCount;
	   item = iter.nextNode(), j++)
      {
         tr_write_int(RegisterPtr, ~0, j, 0);                               // Move to the next address

         v = SimulateMode ? item->value + simErr() : tr_read_int(TPA_0, Register, ~pin, 0);  // If not sim mode, read the CPM register value

         v = (Register == CPMALD) && !SimulateMode ? v & 0x0fff : v;           // If reading CPM address, keep only the first 12 bits

         if (!Criteria.equal(pin, j, v, item->value))                         // If register value not equal to expected value
            NumberOfFails++;                                                 // increment the number of test fails

         NumberOfTests++;                                                    // Increment number of tests
      } // end for j   (Expected file loop)
   } // end for i   (Pin loop)

   Criteria.setTestIDIncrement(1);

   success = NumberOfFails == 0 ? TRUE : FALSE;

   return success;
} // end MicroInst::CheckExpectedResult()



// Compare Register value against the expected file.

boolean MicroInst::CheckCycleCounter()
{
   int           pin =0;
   int           v = 0;
   int           w = 0;
   boolean       success = FALSE;
   char          textmsg[128];
   char          AttrHeading[128];

   memset(textmsg, char(0), sizeof(textmsg));
   memset(AttrHeading, char(0), sizeof(AttrHeading));

   sprintf(AttrHeading, "Message\t\t");

//   Criteria.forceHeading();
   Criteria.setAttributeColumnTitle(AttrHeading);
   Criteria.setTestIDIncrement(0);

   for (pin = 0; pin < pinInfo.endPin(); pin += 16)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;

      v = SimulateMode ? ExpectedCount + simErr() : tr_read_int(TPA_0, _TSTCA16, ~pin, 0);

      sprintf(textmsg, "Test Counter A (_TSTCA16)");

      if (!Criteria.equal(pin, textmsg, v, ExpectedCount))
	 NumberOfFails++;

      NumberOfTests++;
   } // end for

//   Criteria.forceHeading();

   for (pin = 0; pin < pinInfo.endPin(); pin += 16)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;

      w = SimulateMode ? ExpectedCount_B + simErr() : tr_read_int(TPA_0, _TSTCB16, ~pin, 0);

      sprintf(textmsg, "Test Counter B (_TSTCB16)");

      if (!Criteria.equal(pin, textmsg, w, ExpectedCount_B))
	 NumberOfFails++;

      NumberOfTests++;
   } // end for

   Criteria.setTestIDIncrement(1);

   success = NumberOfFails > 0 ? FALSE : TRUE;

   return success;
} // end MicroInst::CheckCycleCounter()


//check cycle counter and tsfs --mk

boolean MicroInst::CheckStopOnFail()
{
   int           pin = 0;
   int           w = 0;
   boolean       success = FALSE;
   int32         ExpectedData = 0x20000;

//   Criteria.forceHeading();

   Criteria.setTarget(ExpectedData);

   Criteria.setTestIDIncrement(0);

   for (pin = 0; pin < pinInfo.endPin(); pin += 16)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;

      w = SimulateMode ? ExpectedData + simErr(): (tr_read_int(TPA_0, TSFS, ~pin, 0)&0X20000);

      if (!Criteria.equal(pin, w))
	 NumberOfFails++;

      NumberOfTests++;
   } // end for

   Criteria.setTestIDIncrement(1);

   success = NumberOfFails > 0 ? FALSE : TRUE;

   return success;
} // end MicroInst::CheckStopOnFail()


// Compare JSR stack against the second expected file.

boolean MicroInst::CheckJsrStack()
{
   List             list;
   ItemListIterator iter(list);
   Item*            item;
   int              pin, v;
   unsigned int    j;
   boolean          success;

   LoadFile(ExpectedFile1, list);

//   Criteria.forceHeading();

   Criteria.set(HexFormat);
   Criteria.setTestIDIncrement(0);
   Criteria.setAddressPresent();
   for (pin = 0; pin < pinInfo.endPin(); pin += 16)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;

      item = iter.startLoop();

      for (item = iter.nextNode(), j = 1; item; item = iter.nextNode(), j++)
      {
         tr_write_int(IGSTKP, pin, j, 0);

         v = SimulateMode ? item->value + simErr() : tr_read_int(TPA_0, IGSTK, ~pin, 0);

         if (!Criteria.equal(pin, j, v, item->value))
            NumberOfFails++;

         NumberOfTests++;
      } // end for
   } // end for

   Criteria.set(NilValueFormat);
   Criteria.setTestIDIncrement(1);

   success = NumberOfFails > 0 ? FALSE : TRUE;

   return success;
} // end MicroInst::CheckJsrStack()



// Compare Loop Counter value against the expected value

boolean MicroInst::CheckLoopCounter(int WhichLC)
{
   int  v, pin;
   unsigned int i = 0;               // not used
   boolean success = FALSE;

//   Criteria.forceHeading();

   Criteria.setTestIDIncrement(0);
   for (pin = 0; pin < pinInfo.endPin(); pin += 16)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;

      v = SimulateMode ? loopCount + simErr() : tr_read_int(TPA_0, WhichLC, ~pin, 0);     // Determine correct value

      if (!Criteria.equal (pin, i, v, loopCount))                            // If CycleCounter is different than expected value
         NumberOfFails++;                                                    // increment number of fails

      NumberOfTests++;                                                       // Increment number of tests
   } // end for i   (Pin loop)

   Criteria.setTestIDIncrement(1);

   success = NumberOfFails > 0 ? FALSE : TRUE;

   return (success);
} // end MicroInst::CheckLoopCounter()



boolean MicroInst::CheckCONT()
{
   int           pin = 0, i ;
   int           v = 0;
   int           w = 0;
   boolean       success = FALSE;
   int           ExpectedCONTBit = 0x100;
   int           ExpectedBusyBit = EVr_AC_BUSY_BIT;  // 0x1;
   char          textmsg[128];
   char          AttrHeading[128];

   memset(textmsg, char(0), sizeof(textmsg));
   memset(AttrHeading, char(0), sizeof(AttrHeading));

   sprintf(AttrHeading, "Message\t\t");

//   Criteria.forceHeading();
   Criteria.setAttributeColumnTitle(AttrHeading);
   Criteria.setTestIDIncrement(0);

   int Timeout = GenericInt < TR_NO_INT ? GenericInt : 0x3000;

   CONT_BusyCheck(Timeout);
   EVt_delay(0.001, "Delay added", __FILE__, __LINE__); //1ms Delay SPR169031

   for (i = 0; i < pinInfo.endPin(); i++)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;
      pin = pinInfo.availPins[i];

      if (pin%PINS_PER_PE !=0) continue;

      v = SimulateMode ? ExpectedCONTBit + simErr() : (tr_read_int(TPA_0, IGTSMD, ~pin, 0) & 0x100);

      sprintf(textmsg, "IGTSMD(bit 8) CONT is ON");

      if (!Criteria.equal(pin, textmsg, v, ExpectedCONTBit))
	 NumberOfFails++;

      NumberOfTests++;

      w = SimulateMode ? ExpectedBusyBit + simErr() : tr_read_int(TPA_0, TSSTAT, ~pin, 0) & EVr_AC_BUSY_BIT;

      sprintf(textmsg, "TSSTAT(bit 0) Busy is ON");

      if (!Criteria.equal(pin, textmsg, w, EVr_AC_BUSY_BIT))
	 NumberOfFails++;

      NumberOfTests++;
   } // end for

   // Turn Off CONT Flags
   tr_write_int(IGTSMD, ~0, 0x200, 0);
   EVt_delay(1, "Delay added", __FILE__, __LINE__);

   ExpectedCONTBit = 0x0;
   ExpectedBusyBit = 0x0;
   for (pin = 0; pin < pinInfo.endPin(); pin += 16)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;

      v = SimulateMode ? ExpectedCONTBit + simErr() : (tr_read_int(TPA_0, IGTSMD, ~pin, 0) & 0x100);

      sprintf(textmsg, "IGTSMD(bit 8) CONT is OFF");

      if (!Criteria.equal(pin, textmsg, v, (signed int)0x0))
	 NumberOfFails++;

      NumberOfTests++;

      w = SimulateMode ? ExpectedBusyBit + simErr() : tr_read_int(TPA_0, TSSMODE, ~pin, 0) & EVr_AC_BUSY_BIT;

      sprintf(textmsg, "TSSMODE(bit 0) Busy is OFF");

      if (!Criteria.equal(pin, textmsg, w, (signed int)0x0))
	 NumberOfFails++;

      NumberOfTests++;
   }// end for

   Criteria.setTestIDIncrement(1);

   success = NumberOfFails > 0 ? FALSE : TRUE;

   return success;
} // end MicroInst::CheckCONT()



boolean MicroInst::CheckRPTP()
{
   int           pin =0;
   int           v = 0;
   int           ExpectedCycleCount = 1000;
   int           cyclecount =0;
   boolean       sofrslt = FALSE;
   boolean       addressrslt = FALSE;

//   Criteria.forceHeading();
   Criteria.setTestIDIncrement(0);

   for (pin = 0; pin < pinInfo.endPin(); pin += 16)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;

      cyclecount = SimulateMode ? ExpectedCycleCount : tr_read_int( TPA_0, _TSTCA16, ~pin, 0 );

      tr_write_int( LGPTR, ~0, (cyclecount - 1) % 1024, 0 );

      v = SimulateMode ? GenericInt + simErr() : (tr_read_int(TPA_0, CPMALD, ~pin, 0) & 0xfff);

      Criteria.printf("\n CPM AddrLog@LGPTR=%d \n", (cyclecount - 1) % 1024);
//      Criteria.forceHeading();

      Criteria.setTarget(GenericInt);  //expected values of cpm address read from GenericInt

      if (!Criteria.equal(pin, v))
	 NumberOfFails++;

      NumberOfTests++;
   } // end for

   sofrslt = CheckStopOnFail();

   Criteria.setTestIDIncrement(1);

   addressrslt = NumberOfFails > 0 ? FALSE : TRUE;

   return (sofrslt && addressrslt);
} // end MicroInst::CheckRPTP()



// Load file containing a sequence of integers or half integers (in syntax dd:dd) separated
// by white space and/or eol.  half integers are combined into one 32 bit integer by
// shifting the left part to the upper 16 bits of the 32 bit word.  Comments in the file
// may begin with a '#' character.  The rest of the line is ignored when the comment
// character is seen.
//   filename - name of file
//   buf      - array into which to the data is stored
//   n        - number of entries in buf
// Returns
//   value    - number of integers stored in buf
//   buf      - contains data read from file

void MicroInst::LoadFile(const char* filename, List& list)
{
   NewString name;
   FILE*     lu;
   char      line[128];
   char*     p;
   char*     q;
   char*     endptr;
   int       v;
   Item*     item;

   if (!diagFindFile(filename, name)) return;

   lu = fopen(name, "r");         if (!lu) return;
   char* l;
   while (fgets(line, sizeof(line), lu) != 0)
   {
      for (p = line; (q = strtok_r(p, " \t\n", &l)) != 0 && *q != '#'; p = 0)
      {
         v = strtol(q, &endptr, 10);

         if (*endptr == ':')
         {
            q = endptr + 1;
            v = (v << 16) | strtol(q, &endptr, 10);
         }

         item = new Item;

         item->value = v;          // Set the Linked List Value = value from file (v)
         list.append(item);
      } // end for
   } // end while

   fclose(lu);
} // end MicroInst::LoadFile



boolean MicroInst::startContMode()
{
   int success = TRUE;

   tr_write_int(CPASOA, ~0, 31, 0);   //workaround to set stop on address value

   EVt_delay(1, "Delay added", __FILE__, __LINE__);

   BreakInTest::create()->now("Halt On Test Before Pattern Execution !!!", 0);

   tr_write_int(TSSMODE, ~0, 3, 0);

   if (tr_sp -> reset_flag == EVs_RUN_MODE)
      BreakInTest::create()->now("Halt On Test after executing pattern!", 0);

   return (success);
}


boolean MicroInst::CpmCallingDpm(DiagNormalRun& PatternStruct)
{
   int StopCount = tr_read_int(TPA_0, CPASOC, ~0, NULL);
   int StartCount    = 0;
   int EndCount      = 0;
   int temp = 0;
   int TimeOut = GenericInt < TR_NO_INT ? GenericInt : 1000000;     // GenericInt contains the timeout value passed to the patternloader

   boolean DpmAddrStatus = TRUE;
   boolean busy_status = TRUE;

   tr_write_int(TSSEQM, ~0, (PatternStruct.SeqMatchMask << 16) | (PatternStruct.SeqMatch & 0xFFFF), 0);

   if ((tr_read_int(TPA_0, IGTSMD, ~0, &temp) & 0x100) == 0x100)
   {
      tr_write_int(IGTSMD, ~0, 0x200, 0);
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      local_BusyPoll(TimeOut);
   }

//  Clear out the logs
   allPinWrite();
   enableAddrIncr();
   tr_write_int(LGPTR, ~0, 0, 0); //clear log pointer

   for (int i = 0; i < NoLogEntries; i++)
   {
      tr_write_int(_DLOGU0, ~0, 0, 0);
      tr_write_int(_DLOGU1, ~0, 0, 0);
      tr_write_int(_DLOGU2, ~0, 0, 0);
      tr_write_int(_DLOGU3, ~0, 0, 0);
   }

   EVt_delay(1, "", __FILE__, __LINE__);
   disableAddrIncr();
   allPinWriteOff();
   setupMode(TestExecMode);
   setupMask();
   BreakInTest::create()->now("Halt On Test Before Pattern Execution !!!", NULL);

   int tssm;
   tssm = tr_read_int( TPA_0, TSSMODE, ~0, NULL );
   if(tssm != 0x1000040 )
   {
       DCV::GenericDlog::DLogFailMessage(-1, 0, 0, "TSSMODE", "Busy Before Pattern Execution");
   }
   else
       DCV::GenericDlog::DLogPassMessage(-1, 0, 0, "", "");
   
   // Execute the pattern here
   tr_write_int(TSSMODE, ~0, 3, 0);

   BreakInTest::create()->now("Halt On Test after executing pattern!", NULL);

   if (local_BusyPoll(TimeOut))
   {
      tr_write_int(TSSMODE, ~0, 0x0A, 0);                        // Pattern is still executing...kill it
      fprintf(stdout, " TimeOut: Busy bit stuck high\n");
      fflush(stdout);
      busy_status = FALSE;

      NumberOfFails++;
   }
   else
   {

      EndCount = SimulateMode ? StopCount : (ReadCycleCounter(pinInfo) % 1024);

      if (EndCount < StopCount)
         StartCount = 1024 - (StopCount - EndCount);
      else
         StartCount = EndCount - StopCount;
      DpmAddrStatus = CheckExpectedResult(LGPTR, DPMALD, StartCount+64, EndCount);
   }

   resetMask();
   return (busy_status && DpmAddrStatus);

}

void MicroInst::setupMode(dcv_ExecMode mode)
{
   if (mode == dcv_HFM)
   {
      tr_write_int(CBALL,~0,0x3,0);
      tr_write_int(PMDG,~0,0xC0,0);
      tr_write_int(CBALL,~0,0x2,0);
   }
   else
   {
      tr_write_int(CBALL,~0,0x3,0);
      tr_write_int(PMDG, ~0,0x2000, 0);
      tr_write_int(CBALL,~0,0x2,0);
   }
}

void MicroInst::setupMask()
{
   tr_write_int(CBALL,~0,0x3,0);

   for (int i = 0; i < PINS_PER_PE; i++)

     tr_write_int(FAPFM, ~0, 0xffffffff, 0);  //  FAPFM works on the PATIQT

   tr_write_int(CBALL,~0,0x2,0);
}

void MicroInst::resetMask()
{
   tr_write_int(CBALL,~0,0x3,0);

   for (int i = 0; i < PINS_PER_PE; i++)

     tr_write_int(FAPFM, ~0, 0xCCCCCCCC, 0);  //  FAPFM works on the PATIQT

   tr_write_int(CBALL,~0,0x2,0);
}


boolean MicroInst::startJSRI(DiagNormalRun& PatternStruct)
{
   int cycleCounter  = 0;
   int delaycount    = 0;
   int jsri_addr     = GenericInt_1;
   int cont_bit      = 0x0;
   int busy_bit      = 0x0;
   int StartCount    = 0;
   int EndCount      = 0;
   int StopCount = tr_read_int(TPA_0, CPASOC, ~0, NULL);
   boolean CpmAddrStatus = TRUE;
   boolean cont_status   = TRUE;
   boolean busy_status   = TRUE;
   char textmsg[128];
   char AttrHeading[128];

   memset(textmsg, char(0), sizeof(textmsg));
   memset(AttrHeading, char(0), sizeof(AttrHeading));

   sprintf(AttrHeading, "Message\t\t\t");

//   Criteria.forceHeading();
   Criteria.setAttributeColumnTitle(AttrHeading);

   tr_write_int(TSSEQM, ~0, (PatternStruct.SeqMatchMask << 16) | (PatternStruct.SeqMatch & 0xFFFF), 0);

   // write IGJSRI register to something OTHER than an expected register value per Mike Davis' request
   tr_write_int(IGJSRI, ~0, 2347, 0);  // This value is never used in the JSRI diagnostic

   //  Clear out the logs
   allPinWrite();
   enableAddrIncr();
   tr_write_int(LGPTR, ~0, 0, 0);

   for (int i = 0; i < NoLogEntries; i++)
   {
      tr_write_int(_DLOGU0, ~0, 0, 0);
      tr_write_int(_DLOGU1, ~0, 0, 0);
      tr_write_int(_DLOGU2, ~0, 0, 0);
      tr_write_int(_DLOGU3, ~0, 0, 0);
   }

   disableAddrIncr();
   allPinWriteOff();

   tr_write_int(PMDG, ~0, PatternStruct.logMode | 0x2000, 0);              // Set logging mode
   EVt_delay(1, "Delay added", __FILE__, __LINE__);

   // Execute 1st break point if set
   BreakInTest::create()->now("Halt On Test Before Pattern Execution !!!", 0);

   // Execute the pattern here
   tr_write_int(TSSMODE, ~0, 3, 0);

   // Execute 2nd break point only if we are still running (i.e., reset not hit)
   if (tr_sp -> reset_flag == EVs_RUN_MODE)
      BreakInTest::create()->now("Halt On Test after executing pattern!", 0);

   // Set Delay
   while ((!cycleCounter) && (delaycount < 21))
   {
      cycleCounter = ReadCycleCounter(pinInfo);
      delaycount++;
   }

    Criteria.setTestIDIncrement(0);
  // Check each INSTALLED PECVX board for CONT and BUSY signals
   int pin;
   for (pin = 0; pin < pinInfo.endPin(); pin += 16)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;

      cont_bit = SimulateMode ? 0x100 : tr_read_int(TPA_0, IGTSMD, ~pin, NULL ) & 0x100;

      sprintf(textmsg, "IGTSMD(bit 8) CONT is ON ");

      if (!Criteria.equal(pin, textmsg, cont_bit, (signed int)0x100))
      {
	 cont_status = FALSE;
	 NumberOfFails++;
      }

      NumberOfTests++;

      busy_bit = SimulateMode ? EVr_AC_BUSY_BIT : tr_read_int( TPA_0, TSSMODE, ~pin, NULL ) &  EVr_AC_BUSY_BIT;

      sprintf(textmsg, "TSSMODE(bit 0) Busy is ON");

      if (!Criteria.equal(pin, textmsg, busy_bit,  (signed int)EVr_AC_BUSY_BIT))
      {
	 busy_status = FALSE;
	 NumberOfFails++;
      }

      NumberOfTests++;

   } // end for

   // write IGJSRI register while CONT mode is active
   tr_write_int(IGJSRI, ~0, jsri_addr, 0);

   // Execute 3rd break point only if we are still running (i.e., reset not hit)
   if (tr_sp -> reset_flag == EVs_RUN_MODE)
      BreakInTest::create()->now("Halt On Test While the Busy and CONT are ON and IGJSRI is set !!!", 0);

   // Turn Off CONT Flags
   tr_write_int(IGTSMD, ~0, 0x200, 0);
   EVt_delay(1, "Delay added", __FILE__, __LINE__);

   // Check each INSTALLED PECVX board to make sure CONT signal is off
   for (pin = 0; pin < pinInfo.endPin(); pin += 16)
   {
      if (!pinInfo.isAvailable(pin))
	 continue;

      cont_bit = SimulateMode ? 0x0 : tr_read_int(TPA_0, IGTSMD, ~pin, NULL ) & 0x100;

      sprintf(textmsg, "IGTSMD(bit 8) CONT is OFF");

      if (!Criteria.equal(pin, textmsg, cont_bit, (signed int)0x0))
      {
	 cont_status = FALSE;
	 NumberOfFails++;
      }

      NumberOfTests++;
   } // end for

   int TimeOut = GenericInt < TR_NO_INT ? GenericInt : 0x3000;     // GenericInt contains the timeout value passed to the patternloader

   if (local_BusyPoll(TimeOut))
   {
      tr_write_int(TSSMODE, ~0, 0x0A, 0);                        // Pattern is still executing...kill it
      fprintf(stdout, " TimeOut: Busy bit stuck high\n");
      fflush(stdout);
      busy_status = FALSE;

      NumberOfFails++;
   }
   else
   {

      EndCount = SimulateMode ? StopCount : (ReadCycleCounter(pinInfo) % 1024);

      if (EndCount < StopCount)
         StartCount = 1024 - (StopCount - EndCount);
      else
         StartCount = EndCount - StopCount;

      CpmAddrStatus = CheckExpectedResult(LGPTR, CPMALD, StartCount, EndCount);
   }

   Criteria.setTestIDIncrement(1);

   return (cont_status && busy_status && CpmAddrStatus);
} // MicroInst::startJSRI()



// Called only when simulating, this function will simulate random errors
// Set left most 10315 to 10 to simulate lots of errors.

int MicroInst::simErr()
{
   double rnd48_result;
   LTXC::Cosmos::drand48_r(&rnd48_result);

   unsigned int rv = static_cast<unsigned int>(static_cast<int>(rnd48_result * 524287));
   int           result = 0;

   if (ctx.SimulateErrors)
      result = 10315 <= rv && rv <= 10315;

   return result;
} // end simErr()

struct Minst_timeperloop { int loopCnt; double time;};

Minst_timeperloop Minst_looptime[] = {{0x3000, 1.0}};         // This is the time per 0x3000 loop using 440MHz system.

static double delaystatus(double &delay, double loopdly) {

   delay = delay - loopdly;

   if (delay > 0.0)
      return (delay);
   else
      return (0);
}
static boolean  CONT_BusyCheck(int32 timeout)
{
    int n = 0;
    int busy = tr_read_int(TPA_0, TSSTAT, 0, 0) & EVr_AC_BUSY_BIT;

    while ((n < timeout) && (busy) && (n > 0))
    {
       busy = tr_read_int(TPA_0, TSSTAT, 0, 0) & EVr_AC_BUSY_BIT;
       n++;
    }

    return busy;     // if the loop exits because busy is false, busy is false
                     // but if loop exits because it timed out, busy is true
}

static boolean local_BusyPoll(int timeOut)
{

   int32 temp = 0, /*dummy_read = 0,*/ kal_on = 0x2000000;
   int32 Busy, _Busy, ct_tssmode, ch_tssmode;
   int   pec, pin;
   int32  loop = timeOut > 0 ? timeOut : 0x3000;
   double delaytime = 0.0;
   double ratio = 0.0;
   double delayperloop = 1.1e-6;
   double status = 1.0;

   // Need to converge int dcv_TimeOut to double.  Converged delay time to a multiple of nano second and check
   // the busy bit every time until the time run out. 0x3000 loop ~ 475us.

   ratio = (double)(loop/Minst_looptime[0].loopCnt);
   delaytime = (double)(ratio*Minst_looptime[0].time);

   /*dummy_read  =*/ tr_read_int(TPA_0, TSSTAT, ~0, &temp);

   EVt_delay(1.0E-4, NULL, __FILE__, __LINE__);

   Busy = tr_read_int(TPA_0, TSSTAT, ~0, &temp);

   if ((Busy & EVr_AC_BUSY_BIT) == 0)
   {
      EVt_delay(1.0E-4, NULL, __FILE__, __LINE__);
      return 0;
   }

   if (Busy & 0x4) tr_write_int(TSSMODE, ~0, 0x0B, 0);            // turn off master only

   while((status)&&((Busy&EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT))
   {
      Busy = tr_read_int(TPA_0, TSSTAT, ~0, &temp);

      if (tr_sp->reset_flag != EVs_RUN_MODE)
      {
	 tr_write_int(TSSMODE, ~0, 0x0A, 0);
	 EVt_delay(1.0E-4, NULL, __FILE__, __LINE__);
	 return 0;
      }
      if ((Busy & EVr_AC_BUSY_BIT) == 0)
      {
	 EVt_delay(1.0E-4, NULL, __FILE__, __LINE__);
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
         _Busy = tr_read_int(TPA_0, TSSTAT, ~pec, &temp);

         if ((_Busy & EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT)
         {
            ct_tssmode = tr_read_int(TPA_0, _TSSMODE16, ~pec*PINS_PER_PE, &temp);
            if ((ct_tssmode& EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT )
               printf("Control PATGEN %d busy over run. \n", pec*PINS_PER_PE);

            for (pin = pec*PINS_PER_PE ; pin <((pec+1)*PINS_PER_PE); pin = pin + 4)
            {
               ch_tssmode = tr_read_int(TPA_0, _TSSMODE4, ~pin, &temp);
               if ((ch_tssmode& EVr_AC_BUSY_BIT) == EVr_AC_BUSY_BIT )
                  printf("Channel PATGEN %d busy over run. \n", pin);
            }
         }
      }
      printf("Pattern timeout! \n");
      tr_write_int(TSSMODE, ~0, 0x0A, 0);           //  make sure to stop the pattern
      EVt_delay(2.0E-4, NULL, __FILE__, __LINE__);
      return 1;
   }

   tr_write_int(TSSMODE, ~0, 0x0A, 0);           //  make sure to stop the pattern
   EVt_delay(2.0E-4, NULL, __FILE__, __LINE__);
   return 0;
}

int ReadCycleCounter(DiagPinInfo &pinInfo)
{
   int count(0);
   int pin, i;

   for (i = 0; i < pinInfo.endPin(); i++)
   {
      if (!pinInfo.isAvailable(i))
	 continue;
      pin = pinInfo.availPins[i];

      count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
      break;
   }
   return count;
}
