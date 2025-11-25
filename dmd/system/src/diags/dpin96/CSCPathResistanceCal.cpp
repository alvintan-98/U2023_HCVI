//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCPathResistanceCal.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2008 Credence Systems Corporation
//
// Version: 2.0
// 
// Date:	
// Author:  Cheng-Wei Lee 
//
// Description: This file is used to implemented resistance calculation 
//		between PPMU and DUT.
//             
//
// 05/14/08 CWL: Created
//

#include "CSCPathResistanceCal.h"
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
#define	DUMP_EEPROM_ENABLE	0
#define READ_EEPROM_ONLY	0
#define	USING_FORCE_VOLTAGE	0

#define	FIRST_FORCE_VALUE	30.0e-3
#define	SECOND_FORCE_VALUE	-15.0e-3
#define WAITING_PERIOD		0.0150

// If the resistance is greater than 200 Ohms, we can almost know the 
// loadboard is absent.
#define RESISTANCE_CHECK_POINT	10.0

using namespace std;
using namespace pate;
         
//************************************************************************
//*
//************************************************************************
CSCPathResistanceCal::CSCPathResistanceCal(TDpinCard* _dpin,
					CTaskBase *taskWrapper)
   : dpin(_dpin), m_DCInterface(taskWrapper)
{    
    dpin        = _dpin;
    num_ch      = CSCDCCalCommon::getNumCh();

    /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
    TCdParams  params = {21, 0, 0, 111};
    dpin->cd_setParams(params);
    dpin->init(0);  // always 0, see CDPIN96CalController.cpp line 62.
    m_nvm = dpin->getNvm();

    m_calUtil    = new CSCDCCalUtil();
    m_calUtil->set_name("PathResistanceCal");
    m_calUtil->set_desc("Calculate resistance of path for all channels.");
    m_calUtil->initPPmuBankRelays(dpin);

}  // end CSCPathResistanceCal

//************************************************************************
//*
//************************************************************************
CSCPathResistanceCal::~CSCPathResistanceCal()
{

    delete m_calUtil;

}  // end ~CSCPathResistanceCal

//************************************************************************
//* Interface function for SPE Controller.  The controller (or the
//* task wrapper function) should specify
//* the test mode (diag, cal, or verify) BEFORE calling ::Run().
//************************************************************************
void
CSCPathResistanceCal::setTestMode(TTestMode mode)
{

   m_calUtil->set_test_mode(mode);

} // end setTestMode

//************************************************************************
//*
//************************************************************************
CSC::Diag::teDiagResult 
CSCPathResistanceCal::Run()
{
   bool			select[96];
   int			chan;
#  if (!READ_EEPROM_ONLY)
   bool			saveState;
   double		meas1;
   double		meas2;
   double		meas3;
   double		pin_data[96];
   CSCDPIN96PlanetATE *	planet;
   
   //initalize pin_data
   for(int i = 0 ; i < 96 ; ++i)
	   pin_data[i] = 0.0;
#  endif

   CSC::Diag::teDiagResult overallResult  = CSC::Diag::keCalDiagPass;

  // sout << "M" << dpin->getModule() << "S" << dpin->getSlot() << " ";
   //sout << "PathResistanceCal: (using PPMU's FV & ADC)..." << endl;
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

#     if (!READ_EEPROM_ONLY)
      planet = dpin->getpPate();

      //******************************************************
      //* Set driver to HiZ
      //******************************************************
      dpin->setDriveModeHiZ( dpin96::SIG_SysAll );

      adcDisconnect();
      dpin->setCalResRelays(false, 0xFF);
      m_calUtil->setPPmuBankRelays(false, 0xFF);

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
#     endif  // !READ_EEPROM_ONLY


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
#        if (!READ_EEPROM_ONLY)
         saveState = m_nvm->isPerChnlPathResistanceValid();

         for (unsigned int ch = 0; ch < num_ch; ch++) { 
	    if (select[ch] == false) continue;
            //******************************************************
            //* Setup for current channel
            //******************************************************
#	    if (USING_FORCE_VOLTAGE)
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

		
	 if (! m_DCInterface->m_dlog->DLog(0, "(using PPMU's FV & ADC)...", meas3, -RESISTANCE_CHECK_POINT,  RESISTANCE_CHECK_POINT, U_Ohms, "", DiagSupportLib::GetSlotNumber(), ch)) {
               overallResult  = CSC::Diag::keCalDiagFail;

	       // If the data is out of range, the correction data sets no
	       // correction.
	       pin_data[ch] = 0.0;
               // m_nvm->setPerChnlPathResistance (ch, 0.0);
            //   m_DCInterface->ReportMsrmntResult(keTR_FAILED);
	    }
	    else {
	       pin_data[ch] = meas3;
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
         } // for (unsigned int ch = 0; ...

	 if (overallResult == CSC::Diag::keCalDiagFail) {
	    m_nvm->setPerChnlPathResistanceValidState (saveState);
         }
	 else {
	    // Only save the data when the entire test pass.
	    m_nvm->setPerChnlPathResistanceValidState (true);
            for (unsigned int ch = 0; ch < num_ch; ch++) { 
               m_nvm->setPerChnlPathResistance (ch, pin_data[ch]);
     	    }
	 }

#	 if (DEBUG_MODE2_ENABLE)
         for (unsigned int ch = 0; ch < num_ch; ch++) { 
	     double	meas;

	     dpin->getPathResistance(ch, meas);
	     printf("CH=%d Resistance=%e\n", ch, meas);
         }
#	 endif  // DEBUG_MODE2_ENABLE

#	 if (DUMP_EEPROM_ENABLE)
	     m_DCInterface->m_dlog->DLogTestMessage(1, m_nvm->dump());
#	 endif  // DUMP_EEPROM_ENABLE

#        else  // !READ_EEPROM_ONLY

         for (unsigned int ch = 0; ch < num_ch; ch++) { 
	     double	meas;

	     dpin->getPathResistance(ch, meas);
	     printf("CH=%d Resistance=%e\n", ch, meas);
         }
#        endif  // !READ_EEPROM_ONLY
      }
      catch(teTaskResult taskResult) {
 	 string str = m_DCInterface->GetName();
	 str += " : Aborted by User\n";
	 m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());

	 return CSC::Diag::keCalDiagFail;
      }

#     if (!READ_EEPROM_ONLY)
      m_calUtil->enableDrivers(dpin);   
#     endif  // !READ_EEPROM_ONLY
   }


#  if (!READ_EEPROM_ONLY)
   if (overallResult == CSC::Diag::keCalDiagPass) {
      if (m_calUtil->checkCommit(true, m_DCInterface) == true)  {
         dpin->getNvm()->set_eeprom();
      }
   }

#  endif  // !READ_EEPROM_ONLY

   return overallResult;    

} // end Run

