//################################################################################
//
//   Copyrightx (C) Trillium A Division of LTX 2004. All rights reserved.
//
//   Module :   DiffDriveComp.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   This Test Methods is for Differential Drive test.
//
//################################################################################


#include "DiffDriveComp.hxx"
void runDiffDrvCmp(Vx6DiagContext& pwtctx)
                                             {DiffDriveComp Diff(pwtctx);    Diff.Execute();}

DiffDriveComp::DiffDriveComp(Vx6DiagContext& Pwtctx) :
                  Vx6DiagTestObjectBase(Pwtctx),
                  execPatt(PreExecMicroFlow, PostExecMicroFlow),
                  stopCount(0)
                  {};

/////////////////////////////////////////////////////////////////////////////////////////
//                 Main function
/////////////////////////////////////////////////////////////////////////////////////////

void DiffDriveComp::Execute() {
  initializeNormalRun(dlogModeEnum, execPatt);

  setupPEIC();  // Set to correct mode

  if (loadFile(PatternFile,TimingFile)) {

	  Criteria.setAddressPresent();

     execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

     responseMuxLogCheck(ExpectedFile, Head, pinInfo, stopCount, Criteria, dlogModeEnum,
                         NumberOfTests, NumberOfFails,UseDataLogger, 0, BdType);
  }

  resetMode();
}

//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int DiffDriveComp::loadFile(const char* PatFile, const char* TmgFile) {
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


void DiffDriveComp::resetMode() {

   tr_write_int(CBALL, ~0, 0x3, 0);
   tr_write_int(DCLCR, ~0, 0x880000, 0);
   tr_write_int(CBALL, ~0, 0x2, 0);
}

void DiffDriveComp::setupPEIC() {
   int i, pin;

   resetMode();

   switch (compareModeEnum)
   {
      case DiffComp:
      {
         for (i = 0; i < Entries(pinInfo, BdType); i++)
         {
            pin = pinAvailable(pinInfo, i, BdType);
            if (pin%2 == 0)
               tr_write_int(DCLCR, ~pin, 0x90000, 0);
         }
      }; break;
      case CompareNormalMode:
      {
         for (i = 0; i < Entries(pinInfo, BdType); i++)
         {
            pin = pinAvailable(pinInfo, i, BdType);
            if (pin%2 == 0)
               tr_write_int(DCLCR, ~pin, 0x80000, 0);
         }
      }; break;

      default: printf(" Wrong compare mode selection"); break;
   }

   switch (driveModeEnum)
   {
      case DiffDrv:
      {
         for (i = 0; i < Entries(pinInfo, BdType); i++)
         {
            pin = pinAvailable(pinInfo, i, BdType);
            if (pin%2 == 0)
               tr_write_int(DCLCR, ~pin, 0x900000, 0);
         }
      }; break;
      case DriveNormalMode:
      {
         for (i = 0; i < Entries(pinInfo, BdType); i++)
         {
            pin = pinAvailable(pinInfo, i, BdType);
            if (pin%2 == 0)
               tr_write_int(DCLCR, ~pin, 0x800000, 0);
         }
      }; break;
      default: printf(" Wrong drive mode selection\n"); break;
   }
}
