//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCSCDCExtCal.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author:  Emil Goranov 
//
// Description: This file describe DC calibration for DPIN128 board
//             
//
// 03/12/04 EG: Created
//

#include "CDCExtCal.h"
#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include "dcTaskBase.h"
#include "CDCCalUtil.h"

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined 
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif
//</SPR_128261>

using namespace std;

//---------------------------------------------------------------------------
// class CSCDCExtCal
//---------------------------------------------------------------------------

//##ModelId=40C910830039
// Obsolete ::Create for use with Emil's SPEController.
void CSCDCExtCal::Create(SPEController * ctrl, TDpinCard* _dpin, CSCHP34401AMeter* _extDMM)
{
    f_delete_extDMM     = false;
    dpin                = _dpin;
    extDMM              = _extDMM;
    m_calUtil->set_name("DCExtCal");
    m_calUtil->set_desc("Do complete 'external' DC cal (DAC, ADC, Cal Resistors) using DMM.");
    if (!previewOnly())    
        f_dmdInitOK         = extDMM->dmdInit();

    DCVrefCal           = new CSCDCVrefCal(dpin, extDMM, m_DCInterface);
    DCAdcCal            = new CSCDCAdcCal(dpin, m_DCInterface);
    DCResCal            = new CSCDCResCal(dpin, extDMM, m_DCInterface);

    sout << "AdcCalibrated=" << dpin->getNvm()->getAdcCalibrated() << endl;
    sout << "VrefCalibrated=" << dpin->getNvm()->getVrefCalibrated() << endl;
    sout << "ResCalibrated=" << dpin->getNvm()->getResCalibrated() << endl;
//    cout << "LevelsCalibrated=" << dpin->getNvm()->getLevelsCalibrated() << endl;
    sout << "RefLevelCalibrated=" << dpin->getNvm()->getRefLevelCalibrated() << endl;
    sout << "CmpLevelsCalibrated=" << dpin->getNvm()->getCmpLevelsCalibrated() << endl;
    sout << "DrvLevelsCalibrated=" << dpin->getNvm()->getDrvLevelsCalibrated() << endl;
    m_DCInterface->LogMessage(1,sout);
}

// New (primary) ::Create member func for use with SPE controller rev 2.
void CSCDCExtCal::Create(TDpinCard* _dpin, CSCHP34401AMeter* _extDMM)
{
    f_delete_extDMM     = false;
    dpin                = _dpin;
    extDMM              = _extDMM;
    m_calUtil->set_name("DCExtCal");
    m_calUtil->set_desc("Do complete 'external' DC cal (DAC, ADC, Cal Resistors) using DMM.");
#if EMIL_CONTROLLER
    if (!previewOnly())    
#endif
    f_dmdInitOK         = extDMM->dmdInit();

    DCVrefCal           = new CSCDCVrefCal(dpin, extDMM, m_DCInterface);
    DCAdcCal            = new CSCDCAdcCal(dpin, m_DCInterface);
    DCResCal            = new CSCDCResCal(dpin, extDMM, m_DCInterface);

#if 0
    sout << "AdcCalibrated=" << dpin->getNvm()->getAdcCalibrated() << endl;
    sout << "VrefCalibrated=" << dpin->getNvm()->getVrefCalibrated() << endl;
    sout << "ResCalibrated=" << dpin->getNvm()->getResCalibrated() << endl;
//    cout << "LevelsCalibrated=" << dpin->getNvm()->getLevelsCalibrated() << endl;
    sout << "RefLevelCalibrated=" << dpin->getNvm()->getRefLevelCalibrated() << endl;
    sout << "CmpLevelsCalibrated=" << dpin->getNvm()->getCmpLevelsCalibrated() << endl;
    sout << "DrvLevelsCalibrated=" << dpin->getNvm()->getDrvLevelsCalibrated() << endl;
   m_DCInterface->LogMessage(1,sout);
#endif
}

//---------------------------------------------------------------------------
//##ModelId=40C9108201FA
// Obsolete xtor for Emil's SPECalController.
CSCDCExtCal::CSCDCExtCal(SPEController * ctrl, TDpinCard *_dpin)
: extDMM(NULL), DCVrefCal(NULL), DCAdcCal(NULL), DCResCal(NULL)
{
    dpin                = _dpin;
    if (!previewOnly())    
        extDMM              = new CSCHP34401AMeter(); 
    Create(ctrl, _dpin, extDMM);
    f_delete_extDMM     = true; // MUST BE AFTER Create() !!!
}

// Primary xtor for SPE Controller rev 2.
CSCDCExtCal::CSCDCExtCal(TDpinCard *_dpin, CTaskBase *taskWrapper, unsigned int slot)
   : extDMM(NULL), DCVrefCal(NULL), DCAdcCal(NULL), DCResCal(NULL),
     m_DCInterface(taskWrapper), m_slot(slot)
{
    dpin                = _dpin;
    extDMM              = new CSCHP34401AMeter(); 
    m_calUtil           = new CSCDCCalUtil();
    Create(_dpin, extDMM);
    f_delete_extDMM     = true; // MUST BE AFTER Create() !!!, data );
}

//---------------------------------------------------------------------------
//##ModelId=4064BCC2031D
// Obsolete xtor for Emil's SPECalController.
CSCDCExtCal::CSCDCExtCal(SPEController * ctrl, TDpinCard *_dpin, CSCHP34401AMeter *_extDMM)
: DCVrefCal(NULL), DCAdcCal(NULL), DCResCal(NULL)
{
    Create(ctrl, _dpin, _extDMM);
}
//---------------------------------------------------------------------------
//##ModelId=4064BCC20332
CSCDCExtCal::~CSCDCExtCal()
{
    delete DCVrefCal;
    delete DCAdcCal;
    delete DCResCal;
    if (f_delete_extDMM)   delete extDMM;
}

//---------------------------------------------------------------------------
teTaskResult CSCDCExtCal::RunExternalDCCal()
{
      char ss[100];
      int ret_res_cal(keTR_NONE), ret_vref_verify(keTR_NONE), ret_vref_cal(keTR_NONE), ret_adc_verify(keTR_NONE), ret_adc_measure(keTR_NONE);
      teTaskResult overallResult = keTR_FAILED; // set initial value to keTR_FAILED
      int testID = 0;

      if (previewOnly())    return overallResult;

      if (!f_dmdInitOK) 
      { 
          m_DCInterface->m_dlog->DLogFailMessage(m_slot, 0, 0, "External DC Cal", 
          "Problem initializing DMM.  Make sure to select REAR terminals. Then, re-start calibration again.");
          return keTR_FAILED;
      }
      

/**/
//      m_DCInterface->m_dlog->DLogTestMessage(1, "START DCVrefCal...");
//      m_DCInterface->m_dlog->DLogTestMessage(1, "DCVrefCal->verify(PRE_CAL)");
      m_calUtil->set_test_mode(VER);
      ret_vref_verify = DCVrefCal->verify(PRE_CAL, testID); // verify VRef cal (PRE_CAL)
         //selectedFrameDPIN128->dispVrefErrors(errors, PRE_CAL);
//        m_DCInterface->m_dlog->DLogTestMessage(1, "DCVrefCal->calibrate()" );
      m_calUtil->set_test_mode(CAL);
      ret_vref_cal = DCVrefCal->calibrate(testID);       // cal VRef using Ext. DMM

          //selectedFrameDPIN128->dispVrefErrors(errors, POST_CAL);
/**/
//          m_DCInterface->m_dlog->DLogTestMessage(1, "START DCAdcCal..." );
      m_calUtil->set_test_mode(VER);
      ret_adc_verify = DCAdcCal->verify(PRE_CAL, testID);  // verify ADC cal (PRE_CAL)
 
            // Display GND offset.
      ret_adc_measure = DCAdcCal->measureGnd(PRE_CAL, testID);  // display GND offset
 
              //selectedFrameDPIN128->dispAdcErrors(errors, PRE_CAL);
      m_calUtil->set_test_mode(CAL);
      ret_vref_cal = DCAdcCal->calibrate(testID);        // cal ADC using VRef

      // DCResCal->calibrate() does not depend on success of ADC or Vref calibrations.
      // So, do it regardless of the their status.

      m_calUtil->set_test_mode(CAL);
      ret_res_cal = DCResCal->calibrate(testID);  // measure all resistors using Ext DMM

      if( (ret_vref_verify == keTR_PASSED) && (ret_vref_cal == keTR_PASSED) 
        && (ret_adc_verify == keTR_PASSED) && (ret_adc_measure == keTR_PASSED)
        && (ret_res_cal == keTR_PASSED))
      {
          // Only if successfully reached at this point set overall result to PASSED
          overallResult = keTR_PASSED;
      }
           

      // Terminate the task if the User choosed to
      if( (ret_vref_verify == keTR_ABORTED) || (ret_vref_cal == keTR_ABORTED) 
         ||(ret_adc_verify == keTR_ABORTED) || (ret_adc_measure == keTR_ABORTED)
         || (ret_res_cal == keTR_ABORTED)) //  ||  ret == keCMD_MAX_FAIL)
      {
          return keTR_ABORTED;
      }

      //selectedFrameDPIN128->dispAdcErrors(errors, POST_CAL);

      //selectedFrameDPIN128->dispResValues(res);

      // Do NOT save to file / EEPROM here!  Commit is handled inside
      // the individual cal items.        BJW, 2005-09-01.

      //AddLine(ss);
      //AddLine("");
      return overallResult;
}

teTaskResult CSCDCExtCal::RunExternalDCVerify()
{
      int ret, ret1, ret2;
      char ss[100];
      teTaskResult overallResult = keTR_FAILED; // set initial value to keTR_FAILED
      int testID = 0;
    /*  sprintf(ss, ">>> START EXTERNAL DC VERIFY <<<");
      sprintf(ss, ">>> START EXTERNAL DC VERIFY <<<");
      sout << endl << ss << endl;
      m_DCInterface->LogMessage(1,sout);*/
      if (previewOnly())    return overallResult;

      if (!f_dmdInitOK) 
      { 
          sout << "\nProblem initializing DMM.  Make sure to select REAR terminals. Then, re-start verification again.\nTerminated." << endl;
          m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), TR_NO_INT, 0, DiagSupportLib::GetExternalName(), sout);
          return keTR_FAILED;
      }
      
      
/**/
   /*   sout << "START DC Vref Verify..." << endl;
      m_DCInterface->LogMessage(1,sout);*/
      //sout << "DCVrefCal->verify(POST_CAL)" << endl;
     // m_DCInterface->LogMessage(1,sout);
      m_calUtil->set_test_mode(VER);

      ret = DCVrefCal->verify(POST_CAL, testID); // verify VRef cal (POST_CAL)
	  ret1 = DCAdcCal->verify(POST_CAL, testID);  // verify ADC cal (POST_CAL)
	  ret2 = DCAdcCal->measureGnd(POST_CAL, testID);  // display GND offset


      if (ret == keTR_PASSED)
      {
        //sout << "START DC Adc Verify..." << endl;
       // m_DCInterface->LogMessage(1,sout);

      //  ret = DCAdcCal->verify(POST_CAL, testID);  // verify ADC cal (POST_CAL)
        if (ret1 == keTR_PASSED)
        {

   //       ret = DCAdcCal->measureGnd(POST_CAL, testID);  // display GND offset
          if(ret2 == keTR_PASSED)
          {
          //  sout << "DC Res Verify... Program not available" << endl;
          //  m_DCInterface->LogMessage(1,sout);
            m_calUtil->set_test_mode(VER);

            // Only if successfully reached at this point set overall result to PASSED
            overallResult = keTR_PASSED;
          }
        }
      }

      // Terminate the task if the User choosed to
      if(ret == keTR_ABORTED || ret1 == keTR_ABORTED || ret2 == keTR_ABORTED)  //  ||  ret == keCMD_MAX_FAIL)
      {
          return keTR_ABORTED;
      }

#if 0
      // There is no DCResCal->verify() function implemented yet

      // DCResCal->calibrate() does not depend on success of Adc or Vref verifications.
      // So, do it regardless of the their status.
      ret = DCResCal->verify();  // measure all resistors using Ext DMM (not implemented yet)
      if(ret != keTR_PASSED)
      {
           assert(ret == keTR_FAILED  ||  ret == keTR_ABORTED);
         overallResult = (teTaskResult)ret;   // i.e. keTR_FAILED or keTR_ABORTED
         return overallResult;
      }
#endif

      //sprintf(ss, ">>> EXTERNAL DC VERIFY COMPLETE <<<");
      //sout << endl << ss << endl;
      //m_DCInterface->LogMessage(1,sout);

      return overallResult;
}


