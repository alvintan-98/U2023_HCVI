//################################################################################
//
//   Copyrightx (C) Trillium A Division of LTX 2008. All rights reserved.
//
//   Module :   SeaOfScan.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   This Test Methods is for Drive and Strobe test.
//
//################################################################################


#include "SeaOfScan.hxx"

void runSeaOfScan(Vx6DiagContext& pwtctx)
                                  {SeaOfScan highSpeed(pwtctx);    highSpeed.Execute();}

static void PortSetup(int port, int bitshift, DiagPinInfo& pinInfo, int bd);

SeaOfScan::SeaOfScan(Vx6DiagContext& Pwtctx) :
                  Vx6DiagTestObjectBase(Pwtctx),
                  execPatt(PreExecMicroFlow, PostExecMicroFlow),
                  stopCount(0)
                  {};

/////////////////////////////////////////////////////////////////////////////////////////
//                 Main function
/////////////////////////////////////////////////////////////////////////////////////////

void SeaOfScan::Execute() {
  int i = 0, j = 0;
  int NumOfSeq = (genericEnum1 == MultiPatSeq) ? GenericInt_2 : 0;
  initializeNormalRun(dlogModeEnum, execPatt);

  Criteria.setAddressPresent();
  if (genericEnum1 == MultiPatSeq)
  {
     DiagLoaders load;

     load.both(PatternFile, &pinInfo, TimingFile, NoMarkerCal, clkselEnum, BdEnumToBd(BdType));

     for (j = 0; j < NumOfSeq; j++)
     {
        switch(j)
        {
           case 0:
           {
              load.setSequence(SequenceTableName);
              execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
              responseLogCheck(ExpectedFile, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                               UseDataLogger, BdEnumToBd(BdType));
           }
           case 1:
           {
              load.setSequence(SequenceTableName1);
              execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
              responseLogCheck(ExpectedFile1, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                               UseDataLogger, BdEnumToBd(BdType));
           }
           case 2:
           {
              load.setSequence(SequenceTableName2);
              execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
              responseLogCheck(ExpectedFile2, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                               UseDataLogger, BdEnumToBd(BdType));
           }
           case 3:
           {
              load.setSequence(SequenceTableName3);
              execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
              responseLogCheck(ExpectedFile3, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                               UseDataLogger, BdEnumToBd(BdType));
           }
           case 4:
           {
              load.setSequence(SequenceTableName4);
              execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
              responseLogCheck(ExpectedFile4, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                               UseDataLogger, BdEnumToBd(BdType));
           }
           default:
           continue;
        }

     }
  }
  else
  {
     if (loadFile(PatternFile,TimingFile,BdEnumToBd(BdType))) {

        PortSetup((GenericInt_5 >= TR_NO_INT ? 0 : GenericInt_5),(GenericInt_4 >= TR_NO_INT ? 0 : GenericInt_4),pinInfo, BdEnumToBd(BdType));

        execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

        if (genericEnum == MuxDrive)
           responseMuxLogCheck(ExpectedFile, Head, pinInfo, stopCount, Criteria, dlogModeEnum,
                               NumberOfTests, NumberOfFails,UseDataLogger, i, BdEnumToBd(BdType));
        else if (CheckPatternLog)
           PLogCheck(ExpectedPattLog, Head, pinInfo, stopCount, Criteria, dlogModeEnum,
                     NumberOfTests, NumberOfFails, UseDataLogger, BdEnumToBd(BdType));
        else
           responseLogCheck(ExpectedFile, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                            UseDataLogger, BdEnumToBd(BdType));
     }
  }

  resetMode();
}

//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int SeaOfScan::loadFile(const char* PatFile, const char* TmgFile, int bd) {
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


void SeaOfScan::resetMode() {

   int i;
   for (i = 0; i < PINS_PER_TPA; i++)
   {
      tr_write_int(PSCAN0C, ~i,         0x90101010, 0);
      tr_write_int(PSCAN2C, ~i,         0x10101010, 0);
      tr_write_int(PSCAND,  ~i,         0x10101010, 0);
   }

}

void PortSetup(int port, int bitshift, DiagPinInfo& pinInfo, int bd)
{
   int entries = Entries(pinInfo, bd);
   int i, pin, lowerpin, upperpin;

   for (i = 0; i < entries; i++)
   {
      pin = pinAvailable(pinInfo, i,  bd);
      if ((pin%PINS_PER_PE != 0) || (pin/512 != 0))  continue;
      lowerpin = pin;
      upperpin = pin + 512;
      switch ( bitshift){
         case 1:
         {
            switch ( port ){
               case 247:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101110, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10121010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x1b1a1918, 0);

               }
               break;

               case 258:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101110, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10121010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x1b1a1918, 0);

               }
               break;

               case 269:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101110, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10121010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x1b1a1918, 0);

               }
               break;

               case 347:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101210, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10131010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x1b1a1918, 0);

               }
               break;

               case 358:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101210, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10131010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x1b1a1918, 0);

               }
               break;

               case 369:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101210, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10131010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x1b1a1918, 0);

               }
               break;

               case 13212:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101910, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10121010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101210, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10121010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101110, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10131010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101110, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10111010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x1b1a1918, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x1b1a1918, 0);

               }
               break;

               default: printf("This is not one of the port options\n");
                  break;
            }
            break;
         }
         case 2:
         {
            switch ( port ){
               case 247:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101110, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10121010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x13121110, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x13121110, 0);

               }
               break;

               case 258:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101110, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10121010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x13121110, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x13121110, 0);

               }
               break;

               case 269:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101110, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10121010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x13121110, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x13121110, 0);

               }
               break;

               case 347:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101210, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10141010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101610, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10131010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x13121110, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x13121110, 0);

               }
               break;

               case 358:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101210, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10151010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101710, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10131010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x13121110, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x13121110, 0);

               }
               break;

               case 369:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101210, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10161010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101810, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10131010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x13121110, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x13121110, 0);

               }
               break;

               case 13212:
               {
                  tr_write_int(PSCAN0C, ~lowerpin,         0xD0101910, 0);
                  tr_write_int(PSCAN2C, ~lowerpin,         0x10121010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 4),   0xD0101210, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 4),   0x10121010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 8),   0xD0101110, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 8),   0x10131010, 0);
                  tr_write_int(PSCAN0C, ~(lowerpin + 12),  0xD0101110, 0);
                  tr_write_int(PSCAN2C, ~(lowerpin + 12),  0x10111010, 0);
                  // Tap out
                  tr_write_int(PSCAND,  ~(lowerpin),       0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(lowerpin + 12),  0x13121110, 0);
                  tr_write_int(PSCAND,  ~upperpin,         0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 4),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 8),   0x13121110, 0);
                  tr_write_int(PSCAND,  ~(upperpin + 12),  0x13121110, 0);

               }
               break;

               default: printf("This is not one of the port options\n");
                  break;
            }
            break;
         }
         default: printf("This is not one of the bitshift options\n");
            break;
      }
   }
}
