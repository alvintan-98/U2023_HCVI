//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: DigitalSend.cxx
// Created: Jan 3, 2006
// Description:  This module contains the digital send tests
//
//****************************************************************************************************


#include "DigitalSend.hxx"


// The following parameters from the DiagTestObjext are used in this test method...
// EV_ArgStrArray	PatternFile;	  // Name of file containing pattern to be used
// EV_ArgStrArray	PatternFile1;	  // Use PatternFile1 as an enable/disable pin to pay attention to LLB (default LLA)
// EV_ArgStrArray	SequenceTableName;// Name of Sequence to be used
// EV_FloatArray	GenericBoolean;   // True if using LLB
// EV_IntArray	        GenericInt_1;	  // DPACM address.
// EV_IntArray	        GenericInt_2;	  // LLA address.
// EV_IntArray	        GenericInt_3;	  // DPACM address.
// EV_IntArray	        GenericInt_4;	  // LLB address.
// EV_IntArray	        GenericInt_5;	  // Boardtype. ( 0 : all type, 1: FX, 2: HV, 3: HS, 4: FX2)
// EV_FloatArray	GenericBoolean_1; // True if using hs/hd board type
// EV_IntArray	        GenericBoolean_2; // True if DIV from even and Counter from odd channel.

void ExecuteDigitalSendTest(Vx6DiagContext & ctx)
{
   DigitalSend dig_send(ctx);
   dig_send.ExecuteTest();
}

DigitalSend::DigitalSend(Vx6DiagContext& TestCtx) : Vx6DiagTestObjectBase(TestCtx)
{
   // Constructor Definition
}


DigitalSend::~DigitalSend( void )
{
   // Destructor Definition
}


//---------------------------------------------------------------------------------------------------

void DigitalSend::ExecuteTest()
{
   int           TimeOut;
   DiagNormalRun PatternStruct(PreExecMicroFlow, PostExecMicroFlow);

   SetLlaLlb();

   clearPatternTimingfileNames();

   if (!loadFile(PatternFile,TimingFile, BdEnumToBd(BdType)))
      return;

   initializeNormalRun(dlogModeEnum, PatternStruct);


   // ************************************************************************************************
   // *   Initialize Registers
   // ************************************************************************************************

   TimeOut = GenericInt < TR_NO_INT ? GenericInt : 0x3000;     // GenericInt contains the timeout value passed to the patternloader

   if (!PatternStruct.start(TimeOut))
   {
      Criteria.printf("Test Timed Out\n");
      NumberOfFails++;
      return;
   }

//   Criteria.forceHeading();
   Criteria.setAddressPresent();
   if(CheckPatternLog)
      PLogCheck(ExpectedPattLog, Head, pinInfo, stopCount, Criteria, dlogModeEnum, NumberOfTests, NumberOfFails, UseDataLogger, BdEnumToBd(BdType));
   else
      responseLogCheck(ExpectedFile, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails, UseDataLogger, BdEnumToBd(BdType));

   allPinWrite();
   tr_write_int(PMDP,  ~0, 0x4, 0);  // disable Digital Send Bit
   allPinWriteOff();
   EVt_delay(0.001, "Delay added", __FILE__, __LINE__);

} // end DigitalSend::Execute

void DigitalSend::SetLlaLlb()
{
   char buffer[512];
   int llbIdx, i, selbit, pin;
   int even = GenericBoolean_2 ? 2 : 1;
   boolean enableLlb[512];
   int entries = Entries(pinInfo, BdEnumToBd(BdType));
   if(GenericBoolean)
   {

      if (GenericBoolean_1)
         for (i = 0; i < entries; i++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) continue;
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BdType));
            if (!(pin%even))
            {
               tr_write_int(PMDP,  ~pin, 0x5, 0);  // enable digital send bit.
               EVt_delay(0.001, "Delay added", __FILE__, __LINE__);
            }
         }
      else
      {
         allPinWrite();
         tr_write_int(PMDP,  ~0, 0x5, 0);  // disable Digital Send Bit
         allPinWriteOff();
         EVt_delay(0.001, "Delay added", __FILE__, __LINE__);
      }
   }
   else
   {
      if (strlen((const char *)PatternFile1))
         sprintf (buffer, "%s", (const char *)PatternFile1);
      for ( llbIdx = 0; llbIdx < 512; llbIdx++)
         enableLlb[llbIdx] = (buffer[llbIdx] != 'N');
      for (i = 0; i < entries; i++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) continue;
         pin = pinAvailable(pinInfo, i, BdEnumToBd(BdType));
         selbit = enableLlb[i]? 0x5:0x7;
         tr_write_int(PMDP,  ~0, selbit, 0);  // enable digital send bit.
      }
      tr_write_int(CPMPTR,  ~0,GenericInt_1, 0);
      tr_write_int(DPACM,  ~0,0x2000000, 0);
      tr_write_int(VXLLAI,  ~0,GenericInt_2, 0);
      tr_write_int(CPMPTR,  ~0,GenericInt_3, 0);
      tr_write_int(DPACM,  ~0,0x4000000, 0);
      tr_write_int(VXLLBI,  ~0,GenericInt_4, 0);

   }
}
int DigitalSend::loadFile(const char* PatFile, const char* TmgFile, int bd) {
DiagLoaders load;
int32 Err;
boolean  loaded = FALSE;
int32 sequenceloadaddress = 0;
int32 stpcnt = 0;


  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

  loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal, clkselEnum, bd);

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
