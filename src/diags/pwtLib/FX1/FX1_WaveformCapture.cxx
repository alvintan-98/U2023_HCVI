//################################################################################
//
//   Copyrightx (C) Trillium A Division of LTX 1993. All rights reserved.
//
//   Module :   WaveformCapture.cxx
//
//   Created:   Harrison T. Chu
//
//   Purpose:   This Test Methods is for Waveform capture test.
//
//################################################################################


#include "WaveformCapture.hxx"
#include "breakOnFail.hxx"
#include "include/RunTimeData.hxx"

void runWaveformCapture(Vx6DiagContext& pwtctx)
                            {WaveformCapture waveform(pwtctx);    waveform.Execute();}

WaveformCapture::WaveformCapture(Vx6DiagContext& Pwtctx) :
                        Vx6DiagTestObjectBase(Pwtctx),
                        execPatt(PreExecMicroFlow, PostExecMicroFlow) {};
   /////////////////////////////////////////////////////////////////////////////////////////
   //                 Local function
   /////////////////////////////////////////////////////////////////////////////////////////

void WaveformCapture::checkWFClock()
{
   int board           = 0;
   int org_wfcpsync    = 0;
   int wfcpsync        = 0;
   int loop            = 0;
   int noloop          = (GenericInt_2 >= TR_NO_INT) ? 1 : (GenericInt_2 == 0) ? 1 : GenericInt_2;
   char OutP[256];

   for (board = 0; board < (PINS_PER_TPA/PINS_PER_PE); board ++)
   {
      if(((boolean)(ev_ts->GetUserBdStatus(PEXBID, ~0, board) != INSTALLED)) ||
         (!pinInfo.isFXHVAvailable(board*PINS_PER_PE)) || (tr_sp->reset_flag != EVs_RUN_MODE))
         continue;
      tr_write_int(FAFMTMDCTD,~(board*PINS_PER_PE),0x20,0); // clear out force bit
      for (loop = 0; loop < noloop; loop++)
      {
         org_wfcpsync = tr_read_int(TPA_0, _WFCPSYNC16, ~board*PINS_PER_PE,0) & 0x3;
         tr_write_int(FAFMTMDCTD,~(board*PINS_PER_PE),0x300,0); //HI
         EVt_delay(0.1, "Delay added", __FILE__, __LINE__);
         wfcpsync = tr_read_int(TPA_0, _WFCPSYNC16, ~board*PINS_PER_PE,0) & 0x3;

         sprintf(OutP, "Check WFCP counter (_WFCPSYNC16) on PECFX %1d", board*PINS_PER_PE);
         if (Criteria.equal(board*PINS_PER_PE,OutP, wfcpsync,(org_wfcpsync + 1)%4))
         {
            NumberOfTests++;
         }
         else
         {
            BreakOnFail::create()->now("Halt On Error!");
            NumberOfFails++;
            NumberOfTests++;
         }

         tr_write_int(FAFMTMDCTD,~(board*PINS_PER_PE),0x200,0); //LOW
      }
      tr_write_int(FAFMTMDCTD,~(board*PINS_PER_PE),0x20,0);

   }
}

   /////////////////////////////////////////////////////////////////////////////////////////
   //                 Main function
   /////////////////////////////////////////////////////////////////////////////////////////

void WaveformCapture::Execute(){

   checkWFClock();

   preExecute();
   int SkipSample = (GenericInt_1 >= TR_NO_INT) ? 5:
                                                 (GenericInt_1 == 0) ? 5 : GenericInt_1;

   if(loadFile(PatternFile, TimingFile)){

      execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
      EVt_delay(1, "Delay added", __FILE__, __LINE__);
      CheckWaveFormLog(ExpectedFile, pinInfo, SkipSample, WFlogSkip, Criteria, NumberOfTests, NumberOfFails);
   }

   postExecute();


}

WaveformCapture::~WaveformCapture(){};

void WaveformCapture::preExecute() {

   // **************************************************************************************
   // *   Load the Normal Run Pattern Structure  and Setup Mode
   // **************************************************************************************

   initializeNormalRun(dlogModeEnum, execPatt);

   setupMode(TestExecMode);

   calibration(PatternFile, TimingFile, WFlogSkip) ;

  }

void WaveformCapture::postExecute() {

  resetMode();

  }

  //*********************************************************************************/
  //*********************************Local Function**********************************/
  //*********************************************************************************/

int WaveformCapture::loadFile(const char* PatFile, const char* TmgFile) {
boolean  loaded = FALSE;
   // **************************************************************************************
   // *  Load the Pattern and Timing Objects
   // **************************************************************************************

  loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal);

  if (loaded && *SequenceTableName)
     {
       loaded = load.setSequence(SequenceTableName);
     }

  if (!loaded) printf( " Load failed.  Test will not be executed\n");

  return loaded;
}



void WaveformCapture::setupMode(dcv_ExecMode mode) {

    switch(mode){
      case dcv_DVMWaveformCaptureSingleCOMLO:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x300,0);
           tr_write_int(SETUP,~0,0x10000,0);
           tr_write_int(PMDG,~0,0xC0,0);
           tr_write_int(EXECMODE,  ~0, 0x11, 0);//for hardware tool to display properly
           tr_write_int(CBALL,~0,0x2,0);
         }
         break;
      case dcv_DVMWaveformCaptureSingleCOMHI:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x300,0);
           tr_write_int(SETUP,~0,0x18000,0);
           tr_write_int(PMDG,~0,0xC0,0);
           tr_write_int(EXECMODE,  ~0, 0x11, 0);//for hardware tool to display properly
           tr_write_int(CBALL,~0,0x2,0);
         }
         break;
      case dcv_DVMWaveformCaptureDual:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x200,0);
           tr_write_int(SETUP,~0,0x10000,0);
           tr_write_int(PMDG,~0,0xC0,0);
           tr_write_int(EXECMODE,  ~0, 0x11, 0);//for hardware tool to display properly
           tr_write_int(CBALL,~0,0x2,0);
         }
         break;
      case dcv_WaveformCaptureSingleCOMLO:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x300,0);
           tr_write_int(SETUP,~0,0x10000,0);
           tr_write_int(CBALL,~0,0x2,0);
         }
         break;
      case dcv_WaveformCaptureSingleCOMHI:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x300,0);
           tr_write_int(SETUP,~0,0x18000,0);
           tr_write_int(CBALL,~0,0x2,0);
         }
         break;
      case dcv_WaveformCaptureDual:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x200,0);
           tr_write_int(SETUP,~0,0x10000,0);
           tr_write_int(CBALL,~0,0x2,0);
         }
         break;
    }
  }

void WaveformCapture::resetMode() {

    {
    tr_write_int(CBALL,~0,0x3,0);
    tr_write_int(TGMODE,~0,0x200,0);
    tr_write_int(SETUP,~0,0x10000,0);
    tr_write_int(PMDG,~0,0x80,0);
    tr_write_int(REGCNL,  ~0, 0x8, 0);
    tr_write_int(CAPCNL,  ~0, 0x8, 0);
    tr_write_int(CBALL,~0,0x2,0);
    }
  }

void WaveformCapture::calibration(const char* PatFile, const char* TmgFile, int* wflogSkip) {
boolean  loaded = FALSE;
int i, pin, board, wfcpsync;

//**********************************************************************
// This is to make sure the waveform capture clock reset back

    for (board = 0; board < (PINS_PER_TPA/PINS_PER_PE); board ++)
    {
       if(((boolean)(ev_ts->GetUserBdStatus(PEXBID, ~0, board) != INSTALLED)) ||
          (!pinInfo.isFXHVAvailable(board*PINS_PER_PE)) || (tr_sp->reset_flag != EVs_RUN_MODE))
          continue;
       tr_write_int(FAFMTMDCTD,~(board*PINS_PER_PE),0x20,0);// Clear the force bit so the sync can work
       wfcpsync = tr_read_int(TPA_0, _WFCPSYNC16, ~(board*PINS_PER_PE),0) & 0x3;
       tr_write_int(_WFCPSYNC16,~(board*PINS_PER_PE),0xc,0);
       EVt_delay(10e-3, "Delay added", __FILE__, __LINE__);
       wfcpsync = tr_read_int(TPA_0, _WFCPSYNC16, ~(board*PINS_PER_PE),0) & 0x3;
       if ((wfcpsync != 0)&&(GenericBoolean))
          printf("\n _WFCPSYNC16 at pin %d is 0x%2X",board*PINS_PER_PE, wfcpsync);

    }
//***********************************************************************

    loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal);

    if (loaded)
     {
         loaded = load.setSequence(PatternFile1);
     }

    if (!loaded) printf( " Load for calibration failed.\n");

    for (i = 0; i < pinInfo.noEntries; i++)
    {
      if (tr_sp->reset_flag != EVs_RUN_MODE) break;
      pin = pinInfo.availPins[i];
      if (pin % PINS_PER_PE != 0) continue;
      tr_write_int(FAFMTMDCTD,~pin,0x20,0);
      tr_write_int(TSPTRCTD,~pin,0x80,0);
      tr_write_int(TGD12EVCTD,~pin,0x0a000a2,0);
      tr_write_int(TGD34EVCTD,~pin,0x0a000a0,0);
      tr_write_int(TSPTRCTD,~pin,0x81,0);
      tr_write_int(TGD12EVCTD,~pin,0x0a200a3,0);
      tr_write_int(TGD34EVCTD,~pin,0x0a200a3,0);
      tr_write_int(TGD1CTD,~pin,0x0,0);
      tr_write_int(TGD2CTD,~pin,0x40,0);
      tr_write_int(TGD3CTD,~pin,0x80,0);
      tr_write_int(TGD4CTD,~pin,0xc0,0);
   }
    execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
    EVt_delay(1, "Delay added", __FILE__, __LINE__);
    waveformCaptureLogSkip(pinInfo,wflogSkip);


}

