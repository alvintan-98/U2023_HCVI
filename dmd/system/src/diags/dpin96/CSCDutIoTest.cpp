//*******************************************************************
  //
  // Revision Information:
  //
  //*******************************************************************
    //
    //	$Workfile: CSCDutIoTest.cpp $
    //
    //-------------------------------------------------------------------
    //
    // Copyright (C) 2008 Credence Systems Corporation
    //
    // Version: 2.0
    // 
    // Date:	
    // Author:  Adel Sawaya 
    //
    // Description: This test will check the connectivity/ resistance  
    //		between PPMU and DUT. It is based of the CSCPathResistanceCal.cpp.
    //             
    //
    // 10/05/11 asawaya: Created
    //
  
#include "CSCDutIoTest.h"
#include "dcTaskBase.h"
#include "CDCCalUtil.h"
#include "UtilImpl.h"
#include <cmath>
  
//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined 
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
#undef H
#endif
    //</SPR_128261>
  
  
#define DEBUG_MODE1_ENABLE	0
#define DEBUG_MODE2_ENABLE	0
#define	USING_FORCE_VOLTAGE	1
  
#define	FIRST_FORCE_VALUE	30.0e-3
#define	SECOND_FORCE_VALUE	15.0e-3
#define WAITING_PERIOD		0.0150
  
// If the resistance is greater than 25 Ohms, we can know that the 
// there is a problem in the dut path..
#define RESISTANCE_CHECK_POINT	25.0
// tighter limits for the Factory mode version
#define RESISTANCE_CHECK_POINT_FACTORY_MODE 7.5
  
  using namespace std;
using namespace pate;

//************************************************************************
//*
//************************************************************************
CSCDutIoTest::CSCDutIoTest(TDpinCard* _dpin,
                           CTaskBase *taskWrapper)
  : dpin(_dpin), m_DCInterface(taskWrapper)
{    
  dpin        = _dpin;
  num_ch      = CSCDCCalCommon::getNumCh();
  
  /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
  TCdParams  params = {21, 0, 0, 111};
  dpin->cd_setParams(params);
  dpin->init(0);  // always 0, see CDPIN96CalController.cpp line 62.
  // m_nvm = dpin->getNvm();
  
  m_calUtil    = new CSCDCCalUtil();
  m_calUtil->set_name("DutIoTest");
  m_calUtil->set_desc("Calculate resistance of path for all channels.");
  m_calUtil->initPPmuBankRelays(dpin);
  
}  // end CSCDutIoTest

//************************************************************************
//*
//************************************************************************
CSCDutIoTest::~CSCDutIoTest()
{
  
  delete m_calUtil;
  
}  // end ~CSCDutIoTest

//************************************************************************
//* Interface function for SPE Controller.  The controller (or the
                                                              //* task wrapper function) should specify
//* the test mode (diag, cal, or verify) BEFORE calling ::Run().
//************************************************************************
void
CSCDutIoTest::setTestMode(TTestMode mode)
{
  
  m_calUtil->set_test_mode(mode);
  
} // end setTestMode

//************************************************************************
//*
//************************************************************************
CSC::Diag::teDiagResult 
CSCDutIoTest::Run()
{
  bool			select[96];
  int			chan;
  //bool			saveState;
  double		meas1;
  double		meas2;
  double		meas3;
  //double		pin_data[96];
  CSCDPIN96PlanetATE *	planet;
  
  CSC::Diag::teDiagResult overallResult  = CSC::Diag::keCalDiagPass;
  
  // sout << "M" << dpin->getModule() << "S" << dpin->getSlot() << " ";
  //sout << "DutIoTest: (using PPMU's FV & ADC)..." << endl;
  // m_DCInterface->LogMessage(1,sout);
  if (previewOnly())    return overallResult;
  
  //check channels
  if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
    {
      char szRange[32]= {0};
      sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
      string msg("Selected channels are out of instrument channels range ");
      msg+=szRange;
      
      m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), msg.c_str());
      overallResult  = CSC::Diag::keCalDiagFail;
    }
  else {    
 /*    if ( m_DCInterface->GetAnswer("Mount the ground loadboard",keDlgType_OKCANCEL, keDC_OK) == keDC_CANCEL) {
      sout << endl << "Test is skipped." << endl;
      m_DCInterface->LogMessage(1,sout);
      return CSC::Diag::keCalDiagNone;
    }
  */
    planet = dpin->getpPate();
    
    //******************************************************
    //* Set driver to HiZ
    //******************************************************
    dpin->setDriveModeHiZ( dpin96::SIG_SysAll );
    
    adcDisconnect();
    dpin->setCalResRelays(false, 0xFF);
    m_calUtil->setPPmuBankRelays(false, 0xFF);
    
    //set all the pin electronics to drive 0 volts
    // This will simulate the shorted to ground loadBoard.
    dpin->setVolt(RT_VP_ALL_CH, Level_VIH, VR_RANGE_VR0, 0.0);
    // enable driver
    dpin->getpPate()->loadPateData(0, A_PE_CPU_FORCE, CPU_SV_0_Off);   // CPU_SV_0 = Off
    
    dpin->getpPate()->loadPateData(0, A_PE_CPU_FORCE, CPU_SV_0_On);   // CPU_SV_0 = On
    
    dpin->driverEnable(dpin96::SIG_SysAll); // CPU-En
    dpin->setForceHi (dpin96::SIG_SysAll); // Select VIH, CPU-D
    
    
    //******************************************************
    //* Disconnect all channel from central resources
    //******************************************************
    for (unsigned int ch = 0; ch < num_ch; ch++) { 
      dpin->setCalBusFS (ch, false);
      dpin->setCalBusMon(ch, false);
    }
    
    //******************************************************
    //* Connect ADC to monitor
    //******************************************************
     dpin->setADCRelays(true, monitor_to_adcin);
    
    //******************************************************
    //* Connect BI_CAL_BUS_RLY
    //******************************************************
    dpin->setBPCalBusRelay(false);
    
    chan = m_DCInterface->GetNumberOfSelectedChannels();
    
    if (chan == 0)  {
      for (unsigned int ch = 0; ch < num_ch; ch++) { 
        select[ch] = true;
      }
    }
    else {
      for (unsigned int ch = 0; ch < num_ch; ch++) { 
        select[ch] = false;
      }
      chan = m_DCInterface->GetFirstSelectedChannelID();
      while (chan != -1) {
        if (chan >= (int)num_ch) break;
        select[chan] = true;
        chan = m_DCInterface->GetNextSelectedChannelID(chan);
      }
    }
    
    try {
      //saveState = m_nvm->isPerChnlPathResistanceValid();
      
      for (unsigned int ch = 0; ch < num_ch; ch++) { 
        if (select[ch] == false) continue;
        //******************************************************
            //* Setup for current channel
                //******************************************************
#	    if (USING_FORCE_VOLTAGE)
                dpin->driverDisable(ch); // tristate the drive on the current ch 
        planet->setPpmuFiFv(ch, 0);         // Force voltage
        planet->setPpmuMiMv(ch, 1);		// Measure Current
        planet->setPpmuSelMv(ch, 0);        // Sel_MV = 0
#	    else
        planet->setPpmuFiFv(ch, 1);         // Force current
        planet->setPpmuMiMv(ch, 0);		// Measure voltage
        planet->setPpmuSelMv(ch, 1);        // Sel_MV = 0
#	    endif  // USING_FORCE_VOLTAGE
        
        planet->setPpmuLoop(ch, 1);         // Disable loop
        planet->setPpmuPpmuEn(ch, 1);       // Enable PPMU-EN
        planet->setCalBusFS(ch, true);      // Force on/Sense on/
        // CPU_SV on/ SEL_RT_SV off
        planet->loadPateData(ch, A_PE_PPMU_EXT_F_S, En_Ext_Force_Off |
                             En_Ext_Sense_Off);
        planet->setPpmuSelMuDiag(ch, 0);    // Sel-MU-Diag = 0
        planet->setPpmuSelMu(ch, 0);        // Sel_MU = 0
        dpin->setCalBusMon(ch, true);       // Connect to monitor
        dpin->setIRangeByPin(ch, IRangeSelect_IR7);
        
        //******************************************************
        //* Connect bank relays
        //******************************************************
        m_calUtil->setPPmuBankRelays(true, 0x01 << (ch / 24));
        
#	    if (USING_FORCE_VOLTAGE)
        dpin->setVolt(ch, Level_V_VForce, 4.0, FIRST_FORCE_VALUE);
        CSCUtilImpl::DMD_wait(WAITING_PERIOD);
        meas1 = adcMeasVolt() * IR_range[IRangeSelect_IR7];
#	    if (DEBUG_MODE1_ENABLE)
        printf("ch=%d V1=%e I1=%e R1=%e ", ch, FIRST_FORCE_VALUE,
               meas1, FIRST_FORCE_VALUE / meas1);
#	    endif
        
        dpin->setVolt(ch, Level_V_VForce, 4.0, SECOND_FORCE_VALUE);
        CSCUtilImpl::DMD_wait(WAITING_PERIOD);
        
        meas2 = adcMeasVolt() * IR_range[IRangeSelect_IR7];
#	    if (DEBUG_MODE1_ENABLE)
        printf("V2=%e I2=%e R2=%e ", SECOND_FORCE_VALUE, meas2, 
               SECOND_FORCE_VALUE / meas2);
#	    endif
        
        meas3 = (FIRST_FORCE_VALUE - SECOND_FORCE_VALUE) / (meas1 - meas2);
#	    if (DEBUG_MODE1_ENABLE)
        printf("R3=%e\n", meas3);
#	    endif
        
#	    else   // USING_FORCE_VOLTAGE
        
        dpin->setPPmuIForce(ch, 32.0e-3, FIRST_FORCE_VALUE);
        CSCUtilImpl::DMD_wait(WAITING_PERIOD);
        meas1 = adcMeasVolt();
#	    if (DEBUG_MODE1_ENABLE)
        printf("ch=%d I1=%e V1=%e R1=%e ", ch, FIRST_FORCE_VALUE,
               meas1, meas1 / FIRST_FORCE_VALUE);
#	    endif
        
        dpin->setPPmuIForce(ch, 32.0e-3, SECOND_FORCE_VALUE);
        CSCUtilImpl::DMD_wait(WAITING_PERIOD);
        meas2 = adcMeasVolt();
#	    if (DEBUG_MODE1_ENABLE)
        printf("I2=%e V2=%e R2=%e ", SECOND_FORCE_VALUE,
               meas2, meas2 / SECOND_FORCE_VALUE);
#	    endif
        
        meas3 = (meas1 - meas2) / (FIRST_FORCE_VALUE - SECOND_FORCE_VALUE);
#	    if (DEBUG_MODE1_ENABLE)
        printf("R3=%e\n", meas3);
#	    endif
        
#	    endif  // USING_FORCE_VOLTAGE
        
        sout << " " << setw(2) << ch << "   ";
        if (meas3 > 0) {
          sout << " ";
        }
        else {
          sout << "-";
        }
        sout << setiosflags(ios_base::scientific) << setw(11)
             << abs(meas3) << "   ";
        
        double resistanceCheckPoint = DiagSupportLib::GetFactoryMode() ? RESISTANCE_CHECK_POINT_FACTORY_MODE : RESISTANCE_CHECK_POINT;
        
        if (! m_DCInterface->m_dlog->DLog(0, "(using PPMU's FV & ADC)...", meas3, -resistanceCheckPoint,  resistanceCheckPoint, U_Ohms, "", DiagSupportLib::GetSlotNumber(), ch)) {
          overallResult  = CSC::Diag::keCalDiagFail;
          
          // If the data is out of range, the correction data sets no
          // correction.
          //pin_data[ch] = 0.0;
          // m_nvm->setPerChnlPathResistance (ch, 0.0);
          //   m_DCInterface->ReportMsrmntResult(keTR_FAILED);
        }
        else {
          //pin_data[ch] = meas3;
          // m_nvm->setPerChnlPathResistance (ch, meas3);
          //  m_DCInterface->ReportMsrmntResult(keTR_PASSED);
        }
        
        //******************************************************
            //* Restore the original states
                //******************************************************
                m_calUtil->setPPmuBankRelays(false, 0x01 << (ch / 24));
        
        planet->setCalBusFS(ch, false);     // Force off/Sense off
        planet->setPpmuLoop(ch, 0);         // Enable loop
        dpin->setCalBusMon(ch, false);      // disconnect to monitor
        planet->setPpmuPpmuEn(ch, 0);       // Disable PPMU-EN
        dpin->driverEnable(ch); // CPU-En

      } // for (unsigned int ch = 0; ...
      
      dpin->driverDisable(dpin96::SIG_SysAll); // Driver to tristate.
      
    }
    catch(teTaskResult taskResult) {
      string str = m_DCInterface->GetName();
      str += " : Aborted by User\n";
      m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
      
      return CSC::Diag::keCalDiagFail;
    }
    
    m_calUtil->enableDrivers(dpin);   
  }
  
  return overallResult;    
  
} // end Run

