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
#include "diagFindFile.hxx"

void runWaveformCapture(Vx6DiagContext& pwtctx)
                            {WaveformCapture waveform(pwtctx);    waveform.Execute();}

WaveformCapture::WaveformCapture(Vx6DiagContext& Pwtctx) :
                        Vx6DiagTestObjectBase(Pwtctx), 
                        execPatt(PreExecMicroFlow, PostExecMicroFlow) {};

   /////////////////////////////////////////////////////////////////////////////////////////
   //                 Main function
   /////////////////////////////////////////////////////////////////////////////////////////
   
void WaveformCapture::Execute(){

   preExecute();
   int SkipSample = (GenericInt_1 >= TR_NO_INT) ? 0x3000 :
                                                 (GenericInt_1 == 0) ? 0x3000 : GenericInt_1;

   if(loadFile(PatternFile, TimingFile)){

     execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);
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
int Err = 0;
int sequenceloadaddress = 0;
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
           tr_write_int(CBALL,~0,0x2,0);
         }
      case dcv_DVMWaveformCaptureSingleCOMHI:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x300,0);
           tr_write_int(SETUP,~0,0x18000,0);
           tr_write_int(PMDG,~0,0xC0,0);
           tr_write_int(CBALL,~0,0x2,0);
         }
      case dcv_DVMWaveformCaptureDual:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x200,0);
           tr_write_int(SETUP,~0,0x10000,0);
           tr_write_int(PMDG,~0,0xC0,0);
           tr_write_int(CBALL,~0,0x2,0);
         }
      case dcv_WaveformCaptureSingleCOMLO:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x300,0);
           tr_write_int(SETUP,~0,0x10000,0);
           tr_write_int(CBALL,~0,0x2,0);
         }
      case dcv_WaveformCaptureSingleCOMHI:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x300,0);
           tr_write_int(SETUP,~0,0x18000,0);
           tr_write_int(CBALL,~0,0x2,0);
         }
      case dcv_WaveformCaptureDual:
         {
           tr_write_int(CBALL,~0,0x3,0);
           tr_write_int(TGMODE,~0,0x200,0);
           tr_write_int(SETUP,~0,0x10000,0);
           tr_write_int(CBALL,~0,0x2,0);
         }
    }
  }

void WaveformCapture::resetMode() { 
   
    {
    tr_write_int(CBALL,~0,0x3,0);
    tr_write_int(TGMODE,~0,0x200,0);
    tr_write_int(SETUP,~0,0x10000,0);
    tr_write_int(PMDG,~0,0x80,0);
    tr_write_int(CBALL,~0,0x2,0);
    }
  }

void WaveformCapture::calibration(const char* PatFile, const char* TmgFile, int* wflogSkip) { 
boolean  loaded = FALSE; 
  
    loaded = load.both(PatFile, &pinInfo, TmgFile, NoMarkerCal);

    if (loaded) 
     {
         loaded = load.setSequence(PatternFile1);
     }

    if (!loaded) printf( " Load for calibration failed.\n");

    // Need to program channel D of the control PATGEN to
    // TSPTRCTD.12 0x80
    // TGD12EVCTD.12 0x2a002a0
    // TGD34EVCTD.12 0x2a002a0
    // TSPTRCTD.12 0x81
    // TGD12EVCTD.12 0x2a202a7
    // TGD34EVCTD.12 0x2a202a3
    // TGD1CTD.12 0x0  <-- | can be adjust 
    // TGD2CTD.12 0x40 <-- | same as PEWFCEN
    // TGD3CTD.12 0x80 <-- | and PEWFC in VX4
    // TGD4CTD.12 0xc0 <-- | 
    
    // Clear all WF adjust value
    //   int WFAdjust = (GenericInt_2 >= TR_NO_INT) ? 0x0 : GenericInt_2;
    
      tr_write_int(CBALL,~0,0x3,0);
      tr_write_int(FAFMTMDCTD,~3,0x23,0);
      tr_write_int(TSPTRCTD,~3,0x80,0);
      tr_write_int(TGD12EVCTD,~3,0x2a002a0,0);
      tr_write_int(TGD34EVCTD,~3,0x2a002a0,0);
      tr_write_int(TSPTRCTD,~3,0x81,0);
      tr_write_int(TGD12EVCTD,~3,0x2a202a7,0);
      tr_write_int(TGD34EVCTD,~3,0x2a202a3,0);
      tr_write_int(TGD1CTD,~3,0x0,0);
      tr_write_int(TGD2CTD,~3,0x40,0);
      tr_write_int(TGD3CTD,~3,0x80,0);
      tr_write_int(TGD4CTD,~3,0xc0,0);
      tr_write_int(CBALL,~0,0x2,0);

  
      execPatt.start(GenericInt >= TR_NO_INT ? 0x3000 : GenericInt);

      waveformCaptureLogSkip(pinInfo,wflogSkip);

  
}

