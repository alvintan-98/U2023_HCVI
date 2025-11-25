//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDMMChecker.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Ben White
//
// Description: Diagnostic to check basic functionality of DMM and
//              cal bus connections.
//             
//
// 01/10/05 BW: Created
//

#include "CDMMChecker.h"
#include <cmath>
#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



using namespace std;

//---------------------------------------------------------------------------
// class CSCDMMChecker
//---------------------------------------------------------------------------

//##ModelId=41FA8A2902DE
void CSCDMMChecker::Create(CSCDPIN96CardImp* _dpin, CSCHP34401AMeter* _extDMM)
{
    f_delete_extDMM     = false;
    dpin                = _dpin;
    extDMM              = _extDMM;
    f_dmdInitOK         = extDMM->dmdInit();  // 


    /*sout << "AdcCalibrated=" << dpin->getNvm()->getAdcCalibrated() << endl;
    sout << "VrefCalibrated=" << dpin->getNvm()->getVrefCalibrated() << endl;
    sout << "ResCalibrated=" << dpin->getNvm()->getResCalibrated() << endl;
    m_DCInterface->LogMessage(1,sout);*/
    m_DCInterface->CheckState();
}

//---------------------------------------------------------------------------
CSCDMMChecker::CSCDMMChecker(CSCDPIN96CardImp *_dpin, CTaskBase *DCInterface)
{
    dpin                = _dpin;
    extDMM              = new CSCHP34401AMeter(); 
    m_DCInterface       = DCInterface;
    Create( _dpin, extDMM);
    f_delete_extDMM     = true; // MUST BE AFTER Create() !!!
    sout.clear();
}

//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
//##ModelId=41FA8A2902CC
CSCDMMChecker::~CSCDMMChecker()
{
    if (f_delete_extDMM)   delete extDMM;
}

//---------------------------------------------------------------------------

void CSCDMMChecker::resetDMM()
{
    if (f_delete_extDMM) extDMM->reset();  // Reset the meter before leave
}

void CSCDMMChecker::OpenCalBusFromBP()
{
	dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus
}

//##ModelId=41FA8A2902D4
int CSCDMMChecker::checkOneResistor()
{
const int resRanges[] = {1200000, 300000, 75000, 19000, 4700, 1172, 293, 74}; // +20% 
// See comments re: rangeSelect in CDCResCal.cpp
const eRrng rangeSelect[8] = {
 oneMOhm, oneMOhm, hundredKOhm, hundredKOhm, tenKOhm, oneKOhm, oneKOhm, hundredOhm};
const int numResistors = sizeof(resRanges) / sizeof(int) ;
//double R[numResistors];
char ss[100];
int  result = 0;  // pass

   //AddLine("Res: calibrate...");
   adcDisconnect();
   dpin->setCalBusFS(VP_ALL_CH, false);    // disconnect all ch
   dpin->setPPmuBankRelays(false, 0xFF);
   dpin->setCalResRelays(false, 0xFF);  // disconnect all cal resistors
   dpin->setBPCalBusRelay(true);     // connect CalBus to DmdCalBus (i.e. to ext DMM)
   for (int i=0; i<1; i++) {
      dpin->setCalResRelays(true, 1<<i/*resID*/);   // connect resistor i
      sleep(i<1 ? 2-i : 1);   // for i=0..8 does {5,4,3,2,1,1,1,1}
      // This configures the meter for 4-wire ohms, and sets the requested
      // range.  # samples==1
      extDMM->confResRng(rangeSelect[i], 1);
      sleep(1);
      double r = extDMM->measRes();
	  bool ret = m_DCInterface->m_dlog->DLog(
		  0,
		  "Measure one resistor using Ext DMM ",
		  r,
		  0.80 * resRanges[i],
		  resRanges[i],
		  U_Ohms,
		  "",
		  DiagSupportLib::GetSlotNumber(),
		  TR_NO_INT);
      
      //if (r > resRanges[i] || r < 0.80*resRanges[i]) {
      if (!ret) {
          //R[i] = dpin->getNvm()->getCalRes(static_cast<pate::IRangeSelect>(i));
          //sout << "RES_CAL_ERROR: The Value for R[" << i << "] is out of limit !" << endl;
          result = -1;
          //sout << "         *FAIL* " ;
      }
      else {
          //sout << "          PASS  " ;
      }
      //sout << endl;
      //m_DCInterface->LogMessage(1,sout);
      m_DCInterface->CheckState();
      //R[i] = r;
      dpin->setCalResRelays(false, 1<<i/*resID*/);  // disconnect resistor i
   }
   // dpin->storeCalResValues(R);
   // dpin->getNvm()->setResCalibrated(true);
   dpin->setCalResRelays(false, 0xFF);  // disconnect all cal resistors
   dpin->setBPCalBusRelay(false);       // disconnect CalBus from DmdCalBus
   return result;
}
 
//##ModelId=41FA8A2902D5
int CSCDMMChecker::checkOneVoltage(const TVerify verify)
{
//double vlow ;
double vrefGainCor, vrefOffsetCor;
int result=0;  // pass

   if (verify == PRE_CAL) {
       vrefGainCor = dpin->getNvm()->getVrefGainCor();       // save old values
       vrefOffsetCor = dpin->getNvm()->getVrefOffsetCor();
       dpin->getNvm()->setVrefCor(1.0, 0.0);  // reset calibration values
       dpin->getNvm()->setVrefCalibrated(false);
   }
   adcDisconnect();
   dpin->setCalBusFS(RT_VP_ALL_CH, false);    // disconnect all ch
   dpin->setPPmuBankRelays(false, 0xFF);
   dpin->setCalResRelays(false, 0xFF);  // disconnect all cal resistors
   dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus
   adcToVref(true); 
   adcToCalBusHigh(true);  // connect VRef to CalBus
   dpin->setBPCalBusRelay(true);      // connect CalBus to DmdCalBus (i.e. to ext DMM)
   sleep(1);

// measure 'GND' voltage
   //vlow = 0;                     /**/

// measure v_TP0 voltage and store it in TP0
   double DACval = 2.5;
   double ADCval;
   double DMMval;
   dpin->setVRefVolt(DACval);
   TIME_DELAY_us (20000);
   //sleep(1);
   extDMM->dmdVoltConfig();
   DMMval = extDMM->measVoltFH();
/**/   dpin->startADCConversion();
/**/   dpin->getADCMeasResult(ADCval);
   // if (verify == PRE_CAL)   dpin->getNvm()->setVrefTP0(v_TP0);
   // Make the pass/fail limits +/- 100 milliVolt.

    bool ret = m_DCInterface->m_dlog->DLog(
		  10,
		  "Verify VRef cal ",
		  ADCval,
		  DACval - 0.100,
		  DACval + 0.100,
		  U_V,
		  " ADC val",		  
		  DiagSupportLib::GetSlotNumber(),
		  TR_NO_INT);

    ret &= m_DCInterface->m_dlog->DLog(
		  20,
		  "Verify VRef cal ",
		  DMMval,
		  DACval - 0.100,
		  DACval + 0.100,
		  U_V,
		  " DMM Val",		  
		  DiagSupportLib::GetSlotNumber(),
		  TR_NO_INT);

   if(!ret){
      result = -1;
   }

   adcDisconnect();
   dpin->setBPCalBusRelay(false);      // disconnect CalBus from DmdCalBus
   if (verify == PRE_CAL) {
       dpin->getNvm()->setVrefCor(vrefGainCor, vrefOffsetCor);    // restore old vref_cor_values
       dpin->getNvm()->setVrefCalibrated(true);
   }

   return result;
}


//---------------------------------------------------------------------------
//##ModelId=41FA8A2902D3
CSC::Diag::teDiagResult CSCDMMChecker::CheckCalBus()
{
      char ss[100];
      CSC::Diag::teDiagResult overallResult = CSC::Diag::keCalDiagPass;

      if (!f_dmdInitOK) {
          sout << "\nIf DMM is present, switch it to use REAR terminals and 4-wire connection." 
                   "\n ..then restart this diagnostic.\n"; 
          m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
          return CSC::Diag::keCalDiagFail;
      }
      //sprintf(ss, ">>> START external DMM and Cal Bus Check <<<");
      //sout << endl << ss << endl;
/**/
      //sout << "START resistor 4-wire measurement..." << endl;
      //m_DCInterface->LogMessage(1,sout);
      int result1 = this->checkOneResistor();  // measure one resistor using Ext DMM
      if (result1 != 0)  {
         overallResult = CSC::Diag::keCalDiagFail;
      }

      //sout << "START DPIN96 central Vref Check..." << endl;
      //m_DCInterface->LogMessage(1,sout);
      int result2 = this->checkOneVoltage(PRE_CAL); // verify VRef cal (PRE_CAL)
      if (result2 != 0)  {
         overallResult = CSC::Diag::keCalDiagFail;
      }

/**/

      //sprintf(ss, ">>> External DMM check complete <<<");
      //sout << endl << ss << endl;
      //m_DCInterface->LogMessage(1,sout);
      return overallResult;
}


