//################################################################################
//
//   Copyrightx (C) Trillium A Division of LTX 2006. All rights reserved.
//
//   Module :   ApgDiag.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   This Test Methods is for APG test.
//
//################################################################################


#include "ApgDiag.hxx"
//#include "diagrunPatt.hxx"

void runApgDiag(Vx6DiagContext& pwtctx)
                            {ApgDiag apgDiag(pwtctx);    apgDiag.Execute();}

ApgDiag::ApgDiag(Vx6DiagContext& Pwtctx) :
                  Vx6DiagTestObjectBase(Pwtctx),
//                execPatt(PreExecMicroFlow, PostExecMicroFlow),
                  stopCount(0),
                  bitToTest(0),
                  btsl(GenericInt_1),
                  apscm(GenericInt_2),
                  vregx(GenericInt_3),
                  vregy(GenericInt_4),
                  vregz(GenericInt_5)
                  {};

   /////////////////////////////////////////////////////////////////////////////////////////
   //                 Main function
   /////////////////////////////////////////////////////////////////////////////////////////

void ApgDiag::Execute(){

  int startcount = 0;
  char msg_local[510];
  DiagNormalRun execPatt(PreExecMicroFlow, PostExecMicroFlow);

  memset( msg_local, (char)0, sizeof(msg_local));

//  printf(">>>>>>>>>>APG diag needs work!!!!! <<<<<<<<<<\n");
//#ifdef NOT_READY_YET
  if (loadFile(PatternFile, TimingFile, BdEnumToBd(BdType))) {

      setupMode(TestExecMode);

      initializeNormalRun(dlogModeEnum, execPatt);


      for (int bitIndex = 0; bitIndex <16; bitIndex++) {

           startcount = stopCount*bitIndex;

           apgBitToTest(bitIndex);

           registerSetup(bitToTest);

           sprintf(msg_local, "             ApgOut Bit %d\n",  bitIndex);

           if (UseDataLogger)
              Criteria.printf(msg_local);

           Criteria.setAddressPresent();

           execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

           ApgresponseLogCheck(ExpectedFile, Head, pinInfo, Criteria, NumberOfTests,
                               NumberOfFails, startcount, stopCount, UseDataLogger, BdEnumToBd(BdType));
           clearSetup();

      }
      resetMode(TestExecMode);
  }

  else printf("Pattern file and timing file unsuccessfully loaded --Exit\n");

//#endif
}


ApgDiag::~ApgDiag(){};


int ApgDiag::loadFile(const char* PatFile, const char* TmgFile, int bd) {
int32 Err;
boolean loadOK = TRUE;
int sequenceloadaddress = 0;
DiagLoaders            load;

  // **************************************************************************************
  // *  Load the Pattern and Timing Objects
  // **************************************************************************************
  loadOK = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal, clkselEnum, bd);

  if (loadOK && *SequenceTableName){

         loadOK = load.setSequence(SequenceTableName);
         sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);
      }

  tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);

  stopCount = ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0) ?
                                                    (tr_read_int(TPA_0, CPASOC, ~0, &Err)) :
              ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x40000000) ?
                                                      (tr_read_int(TPA_0, SQCN, ~0, &Err)) :
              0;

  return loadOK ;
}

void ApgDiag::registerSetup(int i) {

    tr_write_int(CBALL, ~0, 0x3,0);
    tr_write_int(BTSL, ~0, i | btsl ,0);
    tr_write_int(APSCM, ~0, apscm,0);
    tr_write_int(VREGX, ~0, vregx,0);
    tr_write_int(VREGY, ~0, vregy,0);
    tr_write_int(VREGZ, ~0, vregz,0);
    tr_write_int(CBALL, ~0,0x2,0);
}
void ApgDiag::clearSetup() {

    tr_write_int(CBALL, ~0, 0x3,0);
    tr_write_int(BTSL, ~0, 0 ,0);
    tr_write_int(APSCM, ~0, 0,0);
    tr_write_int(VREGX, ~0, 0,0);
    tr_write_int(VREGY, ~0, 0,0);
    tr_write_int(VREGZ, ~0, 0,0);
    tr_write_int(CBALL, ~0,0x2,0);
}

void ApgDiag::apgBitToTest(int bitselected) {

    switch( genericEnum )
     {
      case APG_BTSL_0xAAAA:
      case APG_BTSL_0x5555:
          bitToTest = bitselected | (bitselected << 8) | (bitselected << 16) | (bitselected << 24);
          break;

      case APG_Bitout_0x1:
          bitToTest = bitselected;
          break;

      case APG_Bitout_0x2:
          bitToTest = bitselected << 8;
          break;

      case APG_Bitout_0x3:
          bitToTest = bitselected | (bitselected << 8);
          break;

      case APG_Bitout_0x4:
          bitToTest = bitselected << 16;
          break;

      case APG_Bitout_0x5:
          bitToTest = bitselected | (bitselected << 16);
          break;

      case APG_Bitout_0x6:
          bitToTest = (bitselected << 8) | (bitselected << 16);
          break;

      case APG_Bitout_0x7:
          bitToTest = bitselected | (bitselected << 8) | (bitselected << 16);
          break;

      case APG_Bitout_0x8:
          bitToTest = bitselected << 24;
          break;

      case APG_Bitout_0x9:
          bitToTest = bitselected | (bitselected << 24);
          break;

      case APG_Bitout_0xA:
          bitToTest = (bitselected << 8) | (bitselected << 24);
          break;

      case APG_Bitout_0xB:
          bitToTest = bitselected | (bitselected << 8) | (bitselected << 24);
          break;

      case APG_Bitout_0xC:
          bitToTest = (bitselected << 16) | (bitselected << 24);
          break;

      case APG_Bitout_0xD:
          bitToTest =  bitselected | (bitselected << 16) | (bitselected << 24);
          break;

      case APG_Bitout_0xE:
          bitToTest = (bitselected << 8)  | (bitselected << 16) | (bitselected << 24);
          break;

      case APG_Bitout_0xF:
          bitToTest = bitselected | (bitselected << 8) | (bitselected << 16) | (bitselected << 24);
          break;


    }
}

void ApgDiag::setupMode(dcv_ExecMode mode) {

  if (mode == dcv_HFM)
     {
       tr_write_int(CBALL,~0,0x3,0);
       tr_write_int(PMDG,~0,0xC0,0);
       tr_write_int(CBALL,~0,0x2,0);
     }
}

void ApgDiag::resetMode(dcv_ExecMode mode) {

  if (mode == dcv_HFM)
    {
    tr_write_int(CBALL,~0,0x3,0);
    tr_write_int(PMDG,~0,0x80,0);
    tr_write_int(CBALL,~0,0x2,0);
    }
}
