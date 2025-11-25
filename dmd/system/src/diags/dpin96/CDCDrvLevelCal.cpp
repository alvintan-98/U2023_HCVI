//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCDrvLevelCal.cpp $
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
// Description: This file describe DrvLevel calibration for DPIN128 board
//
//
// 12/30/03 EG: Created
//

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <iomanip>
#include <unistd.h>                     // usleep()
#include "CDCDrvLevelCal.h"
#include "dcTaskBase.h"
#include "CDCCalUtil.h"
#include "vector"
#include "string"
#include "CSCDMMInterface.h"
#include "DiagCommonValues.h"
#include <math.h>

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif
//</SPR_128261>



using namespace std;
using namespace pate;


//---------------------------------------------------------------------------
// class CDCDrvLevelCal
//---------------------------------------------------------------------------
CSCDCDrvLevelCal::CSCDCDrvLevelCal(TDpinCard* _dpin, CTaskBase *taskWrapper)
   : dpin(_dpin), m_DCInterface(taskWrapper)
{
   selChnls = m_DCInterface->GetNumberOfSelectedChannels();
   dpin     = _dpin;
   nvm      = dpin->getNvm();

   // Pasted here by   BJW, 2005-09-08.
   /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
   TCdParams  params = {21, 0, 0, 111};
   dpin->cd_setParams(params);
   dpin->init(0);  // always 0, see CDPIN96CalController.cpp line 62.
   dpin->setDriveModeHiZ( dpin96::SIG_SysAll );

   num_ch   = CSCDCCalCommon::getNumCh();
   num_pate = num_ch / 2;
   ALL_CH   = RT_VP_ALL_CH;
   numPEGrpCh = dpin->getNumPEGrpCh();
   m_calUtil = new CSCDCCalUtil();
   //setExecuted(false);
   m_calUtil->setPass(true);
   m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);    // BJW, 2005-09-22
   f_calibrated = false;
   m_calUtil->set_name("DCDrvLevelCal");
   m_calUtil->set_desc("Do DRV levels (VIL, VIH, VTT, FV) cal (using ADC).");

   m_calUtil->initPPmuBankRelays(dpin);
   try {   // TODO memory leak somewhere in this file
       DAC_CP1  = new double [num_ch];
       DAC_CP2  = new double [num_ch];
       m1       = new double [num_ch];
       m2       = new double [num_ch];
       m3       = new double [num_ch];
       gain     = new csc::UINT16 [num_ch];
       offset   = new csc::UINT16 [num_ch];
       all_pass = new bool [num_ch];
       _min     = new double [num_ch];
       _max     = new double [num_ch];
        FOR_EACH_CH  { all_pass[ch] = true; _min[ch] = 1e6; _max[ch] = -1e6; }
   }
   catch (...)
   {
   }
}

//---------------------------------------------------------------------------
//##ModelId=4011B7EE01A5
CSCDCDrvLevelCal::~CSCDCDrvLevelCal()
{
    delete [] DAC_CP1;
    delete [] DAC_CP2;
    delete [] m1;
    delete [] m2;
    delete [] m3;
    delete [] gain;
    delete [] offset;
    delete [] all_pass;
    delete [] _min;
    delete [] _max;

    delete m_calUtil;
}

// Interface function for SPE Controller.  The controller (or the
// task wrapper function) should specify
// the test mode (diag, cal, or verify) BEFORE calling ::Run().
void CSCDCDrvLevelCal::setTestMode(TTestMode mode)
{
   m_calUtil->set_test_mode(mode);
}

void CSCDCDrvLevelCal::useCalValues(bool val)
{
   m_calUtil->useCalValues(val);
}

//---------------------------------------------------------------------------
bool CSCDCDrvLevelCal::Run()
{
static Level_Type DCDrvLevels[] = {Level_VIH, Level_VIL, Level_VTT, Level_V_VForce };
bool overallResult = true;   // pass
const unsigned num_levels = sizeof(DCDrvLevels)/sizeof(DCDrvLevels[0]);
int      hdrflag   = 0;
int testID = 0;

//check channels
   if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
   {
      char szRange[32]= {0};
      sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
      string msg("Selected channels are out of instrument channels range ");
      msg+=szRange;

      m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), msg.c_str());
      overallResult = false;
   }
  else

    try
    {

    if (previewOnly())    return overallResult;

    m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
    dpin->setCalBusFS(ALL_CH, false);       // disconnect all ch from calBus
    dpin->setCalResRelays(false, 0xFF);     // disconnect all res from calBus
    adcDisconnect();                        // Disconnect Vref DAC from ADC
    adcToCalBusSHigh(true);                 // connect ADC to CalBus SH
    TIME_DELAY_us(10000);
    sout << dec;

    VR = VRangeSelect_VR1;
    for (unsigned int j = 0; j < num_levels; j++) {


        volt_type = DCDrvLevels[j];
        m_calUtil->set_details(::Levels[volt_type].name);
        dpin->doLevelTypeSetup(volt_type);
        TDCLvlParam *p = &DCLvlParam[volt_type][VR];
        CP1 = p->CP1; CP2 = p->CP2;
        TP0 = p->TP0; TP1 = p->TP1; TP2 = p->TP2;
        if (volt_type == Level_V_VForce) {
            dpin->setPPmuIForceAllChnls( 2.0e-3/*2mA range*/, +0.0e-3/* I=0mA */);
        }
//******************************************
      //m_calUtil->set_test_mode(DIAG);
      if (m_calUtil->runPretest(m_DCInterface)){
          FOR_EACH_SEL_CH {
             overallResult = true;
             // just update run_pass status (for now)
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  DIAG/*test_mode*/, GAIN/*gain_offset*/, true/*pass*/);
             nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                  DIAG/*test_mode*/, OFFSET/*gain_offset*/, true/*pass*/);

			 if(m_DCInterface->CheckState() == keCMD_STOP)
				throw keTR_ABORTED;

             //m_DCInterface->SetChannelResult(keTR_PASSED, ch);
          }
      }
/*****************************************/
        //m_calUtil->set_test_mode(CAL);
        if (m_calUtil->get_test_mode() == CAL) {
            if (calibrate(volt_type, testID) == false)  {
               overallResult = false;
            }
            f_calibrated = true;
        }
/*****************************************/

#define DRIVER_CHAR  1
#undef DRIVER_CHAR

        //m_calUtil->set_test_mode(VER);
        if (m_calUtil->get_test_mode() == VER) {
#if defined(DRIVER_CHAR)
           if ( characterize( volt_type, m_calUtil->useCalValues() ) == false )  {
#else
           if ( verify( volt_type, m_calUtil->useCalValues(), hdrflag ) == false )  {
#endif
               overallResult = false;
            }
        }
	hdrflag = 1;
/*****************************************/
    }

    }
    catch(teTaskResult taskResul)
    {
    	overallResult = false;
        string str = m_DCInterface->GetName();
    	str += " : Aborted by User\n";
        m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());

    }

    adcDisconnect();
    dpin->setCalBusFS(ALL_CH, false);
    dpin->setCalResRelays(false, 0xFF);
    m_calUtil->setPPmuBankRelays(false, 0xFF);
    m_calUtil->enableDrivers(dpin);
    dpin->setBPCalBusRelay(false);

    for (unsigned int j = 0; j < num_levels; j++) {
	if (  Level_V_IForce == DCDrvLevels[j] ) {
	    dpin->setPPmuIForceAllChnls( VR_range[VR], 0.0);
	} else {
       dpin->setVolt(RT_VP_ALL_CH, DCDrvLevels[j], VR_range[VR], 0.0);
	}
    }

    if (m_calUtil->checkCommit(overallResult, m_DCInterface) == true)  {
       nvm->set_eeprom();
    }

    // In DIAG mode print this unique Dlog for not to show 'unrun' in summary
    if (m_calUtil->get_test_mode() == DIAG)
    {
        m_DCInterface->m_dlog->DLog(0, "", 0, 0,  0, U_INT, "", DiagSupportLib::GetSlotNumber(), TR_NO_INT);
    }
    return(overallResult);
}

//---------------------------------------------------------------------------
bool CSCDCDrvLevelCal::calibrate(pate::Level_Type volt_type, int& testID)
{
int cor;
double _cor;
bool overallResult;   // pass
const int inc_gain = 11;

	for(;;)
	{
        overallResult = true;
            string level_name= string("Calibrate ") + string(::Levels[volt_type].name) + string(" ... (using ADC)" );
            string comment;

            FOR_EACH_SEL_CH {
                nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                     CAL/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/);
                nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                     CAL/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/);

                all_pass[ch] = true;
            }

            // Instruct the services functions NOT to apply cal values when
            // changing range.  Cal software does not want the cal DAC's
            // changing during calibration.
            dpin->getpPate()->setApplyCalWithRangeChange(false);

            nvm->setRefLevelCalibrated(false);
            m_calUtil->setPass(false);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, false);

            m_calUtil->setPass(true);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
            // meas & calc gain
            dpin->setGain(ALL_CH, volt_type, 0x3FFF);
            MeasGain(m1);
            dpin->setGain(ALL_CH, volt_type, 0xBFFF);
            MeasGain(m2);
            comment = string("gain correction, ") + level_name;
            FOR_EACH_SEL_CH {
                //if ((m2[ch] - m1[ch]) == 0)  throw;
                if ((m2[ch] - m1[ch]) == 0)
                {
                   sout << "Warning!  m1 == m2 for gain, " << level_name;
                   //chenal information is inserted in LogFail function
                   m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, testID, DiagSupportLib::GetExternalName(), sout);
                }
                else
                {

                    _cor = ((1 - m1[ch]) / (m2[ch] - m1[ch]));
	            _cor = dpin->getNvm()->getGainDacValue(ch, _cor);
                    cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                    csc::UINT16 gain_cor = 0x3FFF + m_calUtil->check_correction_value(testID + 1, comment.c_str(), volt_type, ch, cor, m_DCInterface);
                    dpin->setGain(ch, volt_type, gain_cor);            // apply gain cor !!!

                    dpin->storeLevelGainCor (ch, volt_type, gain_cor, pate::VRangeSelect_VR1);   // store gain cor
                    if (ch<5) {
    //                   sout << "ch# " << ch << "   gain_cor (m1=" << m1[ch] << ",m2=" << m2[ch] << ") = " << gain_cor << endl;
    //                   DCVLib::Trace(sout.str().c_str(), keDCTRACE_VERBOSE);

                    }
                }
            }
            // characterize the above applied gain_cor...
            MeasGain(m3);
            // ...and recalculate gain_cor modifying the m_goal from 1.0 to 1/m3
            comment = string("recalculated gain correction, ") + level_name;
            FOR_EACH_SEL_CH {
                //if ((m2[ch] - m1[ch]) == 0)  throw;
                if ((m2[ch] - m1[ch]) == 0)
                {
                   sout << "Warning!  m1 == m2 for recalculated gain, " << level_name;
                   //chenal information is inserted in LogFail function
                   m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, testID + 2, DiagSupportLib::GetExternalName(), sout);
                }
                else
                {

                    _cor = ((1.0/m3[ch] - m1[ch]) / (m2[ch] - m1[ch]));
	            _cor = dpin->getNvm()->getGainDacValue(ch, _cor);
                    cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                    csc::UINT16 gain_cor = 0x3FFF + m_calUtil->check_correction_value(testID + 3, comment.c_str(), volt_type, ch, cor, m_DCInterface);
                    dpin->setGain(ch, volt_type, gain_cor);            // apply gain cor !!!

                    dpin->storeLevelGainCor (ch, volt_type, gain_cor, pate::VRangeSelect_VR1);   // store gain cor
                    if (ch<5) {
    //                   sout << "ch# " << ch << "  gain_cor (m3=" << m3[ch] << ") = " << gain_cor << endl;
    //                   DCVLib::Trace(sout.str().c_str(), keDCTRACE_VERBOSE);
                    }
                    bool result = (gain_cor != 0 && gain_cor != 0xFFFF) && (m_calUtil->getPass(ch) == true);

                    if (result == false)  {
                       overallResult = false;   // fail
                    }
                    nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                         CAL/*test_mode*/, GAIN/*gain_offset*/,
                                         result /*pass*/);
                    all_pass[ch] = result;
                }
            }
            // characterize the above applied gain_cor
//            MeasGain(m3);
//            FOR_EACH_SEL_CH {
//                if (ch<5) {cout << "ch# " << ch << "  m3=" << m3[ch] << endl;}
//            }

            // meas & calc offset
            dpin->setOffset(ALL_CH, volt_type, 0x3FFF);
            MeasOffset(DAC_CP1);
            dpin->setOffset(ALL_CH, volt_type, 0xBFFF);
            MeasOffset(DAC_CP2);

//            cout << "ofs = (-GND_OFS-DUT_GND[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch])" << endl;
            comment = string("offset correction, ") + level_name;
            FOR_EACH_SEL_CH {
                // TODO:  get a real value for ground offset from Gnd Level Cal.
                double gndOffset = m_calUtil->getDUT_GND(ch);
                //if ((DAC_CP2[ch] - DAC_CP1[ch]) == 0)  throw;
                if ((DAC_CP2[ch] - DAC_CP1[ch]) == 0)
                {
                   sout << "Warning!  DAC_CP1 == DAC_CP2 for offset, "<< level_name;
                   //chenal information is inserted in LogFail function
                   m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, testID + 4, DiagSupportLib::GetExternalName(), sout);
                }
                else
                {
		    if ( dpin->getFeature()->getisDD109632Dash10() ){
			//GND_OFS for DD1093-10 and newer is 0
			_cor= (-gndOffset-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
		    }else{
                    _cor= (-GND_OFS-gndOffset-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
		    }
	            _cor = dpin->getNvm()->getOffsetDacValue(ch, _cor);
                    cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                    csc::UINT16 offset_cor = 0x3FFF + m_calUtil->check_correction_value(testID + 5, comment.c_str(), volt_type, ch, cor, m_DCInterface);
                    dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!

                    dpin->storeLevelOffsetCor (ch, volt_type, offset_cor, pate::VRangeSelect_VR1);
                    if (ch<5) {
    //                   sout << "ch# " << ch << "  offset_cor (m3=" << m3[ch] << ") = " << offset_cor << endl;
    //                   DCVLib::Trace(sout.str().c_str(), keDCTRACE_VERBOSE);
                    }
                }
            }
            // characterize the above applied offset_cor...
            MeasOffset(m3);
//            FOR_EACH_SEL_CH {
//                if (ch<5) {cout << "ch# " << ch << "  offset=" << m3[ch] << endl;}
//            }
//            cout << "ofs = (-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch])" << endl;
            // ...and recalculate offset_cor modifying the offset_goal from 0 to -m3
            comment = string("recalculated offset correction, ") + level_name;
            FOR_EACH_SEL_CH {
                //if ((DAC_CP2[ch] - DAC_CP1[ch]) == 0)  throw;
                if ((DAC_CP2[ch] - DAC_CP1[ch]) == 0)
                {
                   sout << "Warning!  DAC_CP1 == DAC_CP2 for recalculated offset, " << level_name;
                   //chenal information is inserted in LogFail function
                   m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), ch, testID + 6, DiagSupportLib::GetExternalName(), sout);
                }
                else
                {
                    _cor = (-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
	            _cor = dpin->getNvm()->getOffsetDacValue(ch, _cor);
                    cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                    csc::UINT16 offset_cor = 0x3FFF + m_calUtil->check_correction_value(testID + 7, comment.c_str(), volt_type, ch, cor, m_DCInterface);
                    dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!

                    dpin->storeLevelOffsetCor (ch, volt_type, offset_cor, pate::VRangeSelect_VR1);
                    if (ch<5) {
    //                   sout << "ch# " << ch << "  offset=" << m3[ch] << endl;
    //                   DCVLib::Trace(sout.str().c_str(), keDCTRACE_VERBOSE);
                    }
                    bool result = (offset_cor != 0 && offset_cor != 0xFFFF) && (m_calUtil->getPass(ch) == true);

                    if (result == false)  {
                       overallResult = false;   // fail
                    }
                    nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                         CAL/*test_mode*/, OFFSET/*gain_offset*/,
                                         result /*pass*/);
                    all_pass[ch] &= result;
                }
                //m_DCInterface->SetChannelResult(all_pass[ch]?keTR_PASSED:keTR_FAILED, ch);
            }
            // characterize the above applied offset_cor...
//            MeasOffset(m3);
//            FOR_EACH_SEL_CH {
//                if (ch<5) {cout << "ch# " << ch << "  offset=" << m3[ch] << endl;}
//            }



            dpin->getpPate()->setApplyCalWithRangeChange(true);
            nvm->setRefLevelCalibrated(true);
            //m_calUtil->setExecuted(true);

            testID = testID + 8;

            if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
                (m_calUtil->getPass() == false))  {
               overallResult = false;
            }
//            sout << "...EXECUTED...: " << ((overallResult) ? "<<<PASS>>>" : "<<<FAIL>>>") << endl;
//            m_DCInterface->LogMessage(1,sout);

            int ret = m_DCInterface->ReportMsrmntResult((overallResult == true) ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                m_DCInterface->m_dlog->DLogTestMessage(1, "Repeating the measurement");
				continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                throw keTR_ABORTED;
            }
            else
                break;

    }
            return overallResult;
}

//---------------------------------------------------------------------------
bool CSCDCDrvLevelCal::verify(pate::Level_Type volt_type, bool apply_offs_cor, int hdrflag)
{
#if 0
int cor;
double _cor;
#endif
bool overallResult;
int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
string   regName;
STI_UNITS unit = U_V;
string   buf1;
char     buf2[20];
string   buf3;
string   brdType;
string   btype;
string	 pointType;
char     slot[5];
double guardBandHigh = 100.0;
double guardBandLow  = 100.0;
const int inc_gain = 10;

    for(;;)
    {
        overallResult = true;   // pass

           /* sout << "VERIFY: check calibration for " << ::Levels[volt_type].name << endl;
            m_DCInterface->LogMessage(1,sout);
*/
            FOR_EACH_SEL_CH {
               nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                    VER/*test_mode*/, GAIN/*gain_offset*/, false/*pass*/);
               nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                    VER/*test_mode*/, OFFSET/*gain_offset*/, false/*pass*/);
               _min[ch] =  1.0E+99;
               _max[ch] = -1.0E+99;
               all_pass[ch] = true;
            }
            m_calUtil->setPass(false);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, false);

            m_calUtil->setPass(true);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
            dpin->applyLevelCal(volt_type);

            double Points[] = { TP1, TP2, TP0, -1.0,  6.5 };
            double error, stdev_, s1[sizeof( Points )/sizeof( Points[0] )] , s2[ sizeof( Points )/sizeof( Points[0] )];
	    double  e_avg, _min_[sizeof( Points )/sizeof( Points[0] )], _max_[sizeof( Points )/sizeof( Points[0] )];
            double point, mm, __min = +1e6, __max = -1e6, __avg = 0.0;
            double reading;

            __min = +1e6;
            __max = -1e6;
            __avg = -0.0;
            for (unsigned int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) {
                point = Points[p];
		if ( Level_V_IForce == volt_type ) {
		    dpin->setPPmuIForceAllChnls( VR_range[VR], point);
		} else {
		    dpin->setVolt(ALL_CH, volt_type, VR_range[VR], point);
		}
                REAL_TIME_SET_VOLT();  // wait 300us
                _min_[p] = 1e6; _max_[p] = -1e6; e_avg = 0; s1[p] = 0.0; s2[p] = 0.0;
                FOR_EACH_SEL_CH {
                   if (m_calUtil->PpmuBankRelayClosed(ch) == false) {
                       int a = 1<<(ch/numPEGrpCh);
                       m_calUtil->setPPmuBankRelays(true, a);
                       m_calUtil->setPPmuBankRelays(false, a>>1);
                       REAL_TIME_SET_VOLT();  // wait 300us
                       TIME_DELAY_us(10000);   // BJW
                   }
                   dpin->setCalBusFS(ch, true);
                   REAL_TIME_SET_ADC();  // wait 100us
                   reading = adcMeasVolt();
		   if ( dpin->getFeature()->getisDD109632Dash10() ){
		       //GND_OFS for DD1093-10 and newer is 0
		       error   = reading - point;
		       mm = error;
		   }else{
                   error   = reading - point + GND_OFS; // error
		       mm = error - GND_OFS;
		   }
		   dpin->setCalBusFS(ch, false);
                   s1[p] += mm;
                   if (_min[ch] > mm)   _min[ch] = mm;
                   if (_max[ch] < mm)   _max[ch] = mm;
                   if (_min_[p] > mm)      _min_[p] = mm;
                   if (_max_[p] < mm)      _max_[p] = mm;
   //                cout << "ch#" << setw(2) << ch << "  m1= " << m1[ch] << endl;
                   s2[p] += (mm*mm);
                   TLimits limits;
                   nvm->get_limits((TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type), limits);

                   btype = " ";
	           sprintf(slot,   "s%-3u",dpin->getSlot()  );//32_to_64 porting
	           brdType = btype + slot;   //build name
                   /*if ( ch < 10 ){
	               buf1 =  brdType + "0";
		       sprintf(buf2, "%-2d", ch);
		   }else{
		       buf1 =  brdType;
		       sprintf(buf2, "%-2d ", ch);
		   }		*/
			          buf1 =  brdType;
			int i = 0;
		   if ( volt_type == Level_VIH )
                   	regName = "Check calibration for VIH";
				else if ( volt_type == Level_VIL ) {
                   	regName = "Check calibration for VIL";
					i = 100;
				}
				else if ( volt_type == Level_VTT ){
                   	regName = "Check calibration forVTT";
					i = 200;
				}
				else if ( volt_type == Level_V_IForce ){
                   	regName = "Check calibration for V_IF";
					i = 300;
				}
				else if ( volt_type == Level_V_VForce ){
                   	regName = "Check calibration for FV";
					i = 400;
					}

					if (p < 3)
						pointType = " p1";
					else
						pointType = " p2";
		   unsigned gbflag = 0;
                   result = CSCDCCalUtil::compareVerData2(p * inc_gain + i,
							  ch,
							  regName + pointType,
							  unit,
							  point,
							  reading,
							  guardBandHigh,
							  guardBandLow,
							  limits.min,
							  limits.max,
							  hdrflag,
							  gbflag,
							  m_DCInterface);

                   if (CSC::Diag::keCalDiagFail == result)  {
                      overallResult = false;   // fail
                   };
                   all_pass[ch] &= (!result);

                }

		if(m_DCInterface->CheckState() == keCMD_STOP)
		  throw keTR_ABORTED;
	    } // for (int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) { // }

            for ( unsigned int q = 0; q < sizeof(Points)/sizeof(Points[0]); q++) {
		e_avg = stdev_ = 0.0;
                e_avg = s1[q] / num_ch;
                stdev_ = sqrt((num_ch*s2[q]-s1[q]*s1[q])/num_ch/(num_ch-1));
                m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
              /*  sout << ::Levels[volt_type].name << " SUMMARY: (point=" << Points[q] <<
		    "[V]) ERROR(min/avg/max/stdev_) = (" << setprecision(1) << _min_[q]
		     << " / " << setprecision(1) << e_avg <<
                    " / " << setprecision(1) << _max_[q]
		     << " / " << setprecision(1) << stdev_
		     << ")" << endl;
            // m_DCInterface->LogMessage(1,sout);*/
                __avg += e_avg;
	    }
            double median = 0.0;
            e_avg = 0.0; __min = +1e6, __max = -1e6;
            FOR_EACH_SEL_CH {
               if (__min > _min[ch])   __min = _min[ch];
               if (__max < _max[ch])   __max = _max[ch];
               if (apply_offs_cor) { //Apply errors' median offset_correction
                   median = (_min[ch] + _max[ch]) / 2;
#if APPLY_MEDIAN_OFFSET_CORRECTION
                   _min[ch] -= median;
                   _max[ch] -= median;
#endif
                   e_avg += median;
#if 0
                   // adjust the offset_cor with the errors' median value
                   if ((DAC_CP2[ch] - DAC_CP1[ch]) == 0)  throw;   // BJW
                   _cor = (-median-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
                   cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                   csc::UINT16 offset_cor = 0x3FFF + m_calUtil->check_correction_value(volt_type, ch, cor, m_DCInterface);
                   dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!
                   dpin->storeLevelOffsetCor (ch, volt_type, offset_cor, pate::VRangeSelect_VR1);
#endif
               }
               nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                     VER/*test_mode*/, GAIN/*gain_offset*/, all_pass[ch]/*pass*/);
               nvm->update_run_pass(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                     VER/*test_mode*/, OFFSET/*gain_offset*/, all_pass[ch]/*pass*/);
               nvm->set_errorsPerCh(ch, (TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type),
                                    _min[ch], _max[ch]);

	       //m_DCInterface->SetChannelResult( all_pass[ch]?keTR_PASSED:keTR_FAILED, ch );
            }
            __avg = __avg / (sizeof(Points)/sizeof(Points[0]));
            if (apply_offs_cor) {
              /* sout << ::Levels[volt_type].name
                    << ": Apply errors' median offset_correction....DONE" << endl;
               m_DCInterface->LogMessage(1,sout);*/
               median = e_avg / num_ch;
               __avg -= median;
            }

	   /* sout << ::Levels[volt_type].name << " SUMMARY: (min..max)= (" << setprecision(1) << __min
		 << ", " << setprecision(1) << __max
		 << ") range=" << setprecision(1) << __max - __min << endl;*/
            //m_calUtil->setExecuted(true);
            if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
                (m_calUtil->getPass() == false))  {
               overallResult = false;
            }
           // sout << "...EXECUTED...: " << ((overallResult) ? "<<<PASS>>>" : "<<<FAIL>>>") << endl;
            //m_DCInterface->LogMessage(1,sout);
			//m_DCInterface->m_dlog->DLog(500, "...EXECUTED...", overallResult, 1, 1,U_NULL, "", DiagSupportLib::GetSlotNumber(), -1);

            nvm->set_lvl_statistic(volt_type, __min, __avg, __max);

            int ret = m_DCInterface->ReportMsrmntResult((overallResult == true) ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                throw keTR_ABORTED;
            }
            else
                break;
    }
            return overallResult;
}



#define adcMeasVoltHisto()         dpin->cd_adcMeasVoltHisto(10000)

#if defined(DRIVER_CHAR)
bool CSCDCDrvLevelCal::characterize(pate::Level_Type volt_type, bool apply_offs_cor)
{
#if 0
int cor;
double _cor;
#endif
bool overallResult;
double Vmeas;

   CSCHP34401AMeter *extDMM = new CSCHP34401AMeter;

   //adcDisconnect();
   dpin->setADCRelays(true, dpin96::ANALOG_GND_TO_ADCIN);
   dpin->setBPCalBusRelay(true);  // closed
   extDMM->dmdInit();
   extDMM->dmdVoltConfig();
   // Set up for fastest measurement, least averaging.
   extDMM->setNPLC(FRes, 0.02);  // 10 PLC
   extDMM->setNPLC(Volt, 0.02);  // 10 PLC
   extDMM->confVoltRng(oneVolt, 1);   // 1 volt range, 1 sample

    for(;;)
    {
        overallResult = true;   // pass

            sout << "DRV CHAR: check calibration for " << ::Levels[volt_type].name << endl;
            m_DCInterface->LogMessage(1,sout);

            FOR_EACH_CH {
               _min[ch] =  1.0E+99;
               _max[ch] = -1.0E+99;
               all_pass[ch] = true;
            }
            m_calUtil->setPass(false);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, false);

            m_calUtil->setPass(true);
            m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);
            dpin->applyLevelCal(volt_type);

            double Points[] = { TP1, TP2, TP0, -1.0,  6.5 };
            double error, stdev_, s1=0, s2=0, e_avg, _min_, _max_;
            double point, mm, __min = +1e6, __max = -1e6, __avg = 0.0;
            __min = +1e6;
            __max = -1e6;
            __avg = -0.0;
#if 0
            //for (unsigned int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) {  // }
                //point = Points[p];
#else
            num_ch = 3;
            // -0.5 to +0.5V
            for (unsigned int p=4096; p < 12288 ; p++) {
                point = p * 0.000122072175 + (-1);
#endif

		if ( Level_V_IForce == volt_type ) {
		    dpin->setPPmuIForceAllChnls( VR_range[VR], point);
		} else {
		    dpin->setVolt(ALL_CH, volt_type, VR_range[VR], point);
		}
                REAL_TIME_SET_VOLT();  // wait 300us
                _min_ = 1e6; _max_ = -1e6; e_avg = 0; s1 = 0.0; s2 = 0.0;
                FOR_EACH_CH {
                   if(ch%numPEGrpCh==0) {
                       int a = 1<<(ch/numPEGrpCh);
                       dpin->setPPmuBankRelays(true, a);
                       dpin->setPPmuBankRelays(false, a>>1);
                       REAL_TIME_SET_VOLT();  // wait 300us
                       TIME_DELAY_us(10000);   // BJW
                   }
                   dpin->setCalBusFS(ch, true);
                   REAL_TIME_SET_ADC();  // wait 100us
                   CSCDPIN96CardImp::TAdcMap Adcmeas = adcMeasVoltHisto();
                   Vmeas = extDMM->measVoltFH();
                   sout << "Level = " << volt_type ;
                   sout << " Ch# " << setw(2) << setfill('0') << ch
                        << setfill(' ');
                   sout << setw(10) << setprecision(7);
                   sout << "Point = " << point;
                   sout << setw(10) << setprecision(7);
                   sout << " DMM Vmeas = " << Vmeas;
                   //sout << " ADC Vmeas = " << Adcmeas;
                   error = Vmeas - point /* + GND_OFS*/ ;
                   sout << " error = " << error << endl;
                   m_DCInterface->LogMessage(1,sout);
//                   cout << "ch#" << setw(2) << ch << "  error = " << error << endl;
                   CSCDPIN96CardImp::TAdcMap::iterator itr;
                   for (itr=Adcmeas.begin(); itr != Adcmeas.end(); ++itr) {
                      sout << itr->first << " : " << itr->second << endl;
                   }
                   sout;
                   dpin->setCalBusFS(ch, false);
		   if ( dpin->getFeature()->getisDD109632Dash10() ){
		       //GND_OFS for DD1093-10 and newer is 0
		       mm = error;
		   }else{
		       mm = error - GND_OFS;
		   }
                   s1 += mm;
                   if (_min[ch] > mm)   _min[ch] = mm;
                   if (_max[ch] < mm)   _max[ch] = mm;
                   if (_min_ > mm)      _min_ = mm;
                   if (_max_ < mm)      _max_ = mm;
   //                cout << "ch#" << setw(2) << ch << "  m1= " << m1[ch] << endl;
                   s2 += (mm*mm);
                   TLimits limits;
                   nvm->get_limits((TCalItem)(+CAL_ITEM_FIRST_LEVEL+volt_type), limits);
                   bool f_pass = mm > limits.min/*-10e-3*/ && mm < limits.max/*10e-3*/;
                   if (f_pass == false)  {
                      overallResult = false;   // fail
                   };
                   all_pass[ch] &= f_pass;
                ch++;  // skip chan 1
                }
                e_avg = s1 / num_ch;
                stdev_ = sqrt((num_ch*s2-s1*s1)/num_ch/(num_ch-1));
                dpin->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
#if 0
                sout << ::Levels[volt_type].name << " SUMMARY: (point=" << point <<
                    "[V]) ERROR(min/avg/max/stdev_) = (" << _min_  << " / " << e_avg <<
                    " / " << _max_ << " / " << stdev_ << ")";
                //DCVLib::Trace(sout.str().c_str(), keDCTRACE_MODERATE);
				m_DCInterface->LogMessage(1,sout);
#endif
//                if (__min > _min_)   __min = _min_;
//                if (__max < _max_)   __max = _max_;
                __avg += e_avg;

				if(m_DCInterface->CheckState() == keCMD_STOP)
					throw keTR_ABORTED;

			} // for (int p=0; p < sizeof(Points)/sizeof(Points[0]); p++) { // }
            double median = 0.0;
            e_avg = 0.0; __min = +1e6, __max = -1e6;
            FOR_EACH_CH {
               if (__min > _min[ch])   __min = _min[ch];
               if (__max < _max[ch])   __max = _max[ch];
               if (apply_offs_cor) { //Apply errors' median offset_correction
                   median = (_min[ch] + _max[ch]) / 2;
#if APPLY_MEDIAN_OFFSET_CORRECTION
                   _min[ch] -= median;
                   _max[ch] -= median;
#endif
                   e_avg += median;
#if 0
                   // adjust the offset_cor with the errors' median value
                   if ((DAC_CP2[ch] - DAC_CP1[ch]) == 0)  throw;   // BJW
                   _cor = (-median-m3[ch]-DAC_CP1[ch]) / (DAC_CP2[ch] - DAC_CP1[ch]);
                   cor = static_cast<int>(0x8000 * _cor + ((_cor>0)?.5:-.5));
                   csc::UINT16 offset_cor = 0x3FFF + m_calUtil->check_correction_value(volt_type, ch, cor, m_DCInterface);
                   dpin->setOffset(ch, volt_type, offset_cor);            // apply offset cor !!!
                   dpin->storeLevelOffsetCor (ch, volt_type, offset_cor, pate::VRangeSelect_VR1);
#endif
               }
            }
            __avg = __avg / (sizeof(Points)/sizeof(Points[0]));
            if (apply_offs_cor) {
               sout << ::Levels[volt_type].name
                    << ": Apply errors' median offset_correction....DONE" << endl;
               m_DCInterface->LogMessage(1,sout);
               median = e_avg / num_ch;
               __avg -= median;
            }

            sout << ::Levels[volt_type].name << " SUMMARY: (min..max)= (" << __min
                << ", " << __max  << ") range=" << __max - __min << endl;
            sout << ::Levels[volt_type].name << " SUMMARY: average = (" << __avg
                << ", " << __max  << ") range=" << __max - __min << endl;
            //m_calUtil->setExecuted(true);
            if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
                (m_calUtil->getPass() == false))  {
               overallResult = false;
            }
            sout << "...EXECUTED...: " << ((overallResult) ? "<<<PASS>>>" : "<<<FAIL>>>") << endl;
            m_DCInterface->LogMessage(1,sout);

/*            int ret = m_DCInterface->ReportMsrmntResult((overallResult == true) ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                m_DCInterface->Trace("Repeating the measurement\n", keDCTRACE_TERSE);
                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
                throw keTR_ABORTED;
            }
            else
                break;
*/
			bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str ( DiagSupportLib::GetExternalName() );   // base class member func
				str += " Interrupted by User\n";
                m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
				///<SPR_128061> In the original source (see above) "throw" statement is used
				return keTR_ABORTED;
				///</SPR_128061>
			}
    }
            dpin->setBPCalBusRelay(false);  // open
            delete extDMM;
            return overallResult;
}
#endif
//---------------------------------------------------------------------------
//##ModelId=4011B7EE01BA
void CSCDCDrvLevelCal::MeasGain(double *m)
{
    // set all channels to CP1 voltage
         if ( Level_V_IForce == volt_type ) {
	     dpin->setPPmuIForceAllChnls( VR_range[VR], CP1);
	 } else {
         dpin->setVolt(ALL_CH, volt_type, VR_range[VR], CP1);
	 }
         REAL_TIME_SET_VOLT();  // wait 300us
         // measure voltage (DAC_CP1[ch]) on all channels by ADC
         FOR_EACH_SEL_CH {
            if (m_calUtil->PpmuBankRelayClosed(ch) == false) {
                int a = 1<<(ch/numPEGrpCh);
                m_calUtil->setPPmuBankRelays(true, a);
                m_calUtil->setPPmuBankRelays(false, a>>1);
                REAL_TIME_SET_VOLT();  // wait 300us
                TIME_DELAY_us(10000);   // BJW, 2005-JUN-23
            }
            dpin->setCalBusFS(ch, true);
            REAL_TIME_SET_ADC();  // wait 100us
            DAC_CP1[ch] = adcMeasVolt();
            dpin->setCalBusFS(ch, false);
         }
         m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
         // set all channels to CP2 voltage
         if ( Level_V_IForce == volt_type ) {
	     dpin->setPPmuIForceAllChnls( VR_range[VR], CP2);
	 } else {
         dpin->setVolt(ALL_CH, volt_type, VR_range[VR], CP2);
	 }
         REAL_TIME_SET_VOLT();  // wait 300us
         // measure voltage (DAC_CP2[ch]) on all channels by ADC
         FOR_EACH_SEL_CH {
             if (m_calUtil->PpmuBankRelayClosed(ch) == false) {
                int a = 1<<(ch/numPEGrpCh);
                m_calUtil->setPPmuBankRelays(true, a);
                m_calUtil->setPPmuBankRelays(false, a>>1);
                REAL_TIME_SET_VOLT();  // wait 300us
                TIME_DELAY_us(10000);   // BJW, 2005-JUN-23
            }
            dpin->setCalBusFS(ch, true);
            REAL_TIME_SET_ADC();  // wait 100us
            DAC_CP2[ch] = adcMeasVolt();
            dpin->setCalBusFS(ch, false);
         }
         m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus

		 if(m_DCInterface->CheckState() == keCMD_STOP)
			 throw keTR_ABORTED;

   try {
      FOR_EACH_SEL_CH {
         if (CP2-CP1 == 0)  throw;
         m[ch] = (DAC_CP2[ch] - DAC_CP1[ch]) / (CP2 - CP1);
//         cout << "MasGain: ch# " << setw(2) << ch << "  DAC_CP1[ch] = " << DAC_CP1[ch]
//                  << "  DAC_CP2[ch] = " << DAC_CP2[ch] << "  m=" << m[ch] << endl;
      }
   } catch(...) {
      char ss[100];
      sprintf(ss, ">>>ERROR#1: CDCDrvCal4Ex, ch=%d", ch);
      sout << ss << endl;
      m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
      //AddLine(ss);
   }
}

//---------------------------------------------------------------------------
//##ModelId=4011B7EE01D7
void CSCDCDrvLevelCal::MeasOffset(double *DAC_CP)
{
         // set all channels to voltage = TP0
         if ( Level_V_IForce == volt_type ) {
	     dpin->setPPmuIForceAllChnls( VR_range[VR], TP0);
	 } else {
         dpin->setVolt(ALL_CH, volt_type, VR_range[VR], TP0);
	 }
         REAL_TIME_SET_VOLT();  // wait 300us
         // measure voltage (DAC_CP1[ch]) on all channels by ADC
         FOR_EACH_SEL_CH {
             if (m_calUtil->PpmuBankRelayClosed(ch) == false) {
                int a = 1<<(ch/numPEGrpCh);
                m_calUtil->setPPmuBankRelays(true, a);
                m_calUtil->setPPmuBankRelays(false, a>>1);
                REAL_TIME_SET_VOLT();  // wait 300us
                TIME_DELAY_us(10000);   // BJW, 2005-JUN-23
            }
            dpin->setCalBusFS(ch, true);
            REAL_TIME_SET_ADC();  // wait 100us
            DAC_CP[ch] = adcMeasVolt() - TP0;
            dpin->setCalBusFS(ch, false);
//            cout << "MeasOffset: ch# " << setw(2) << ch << "  offset = " << DAC_CP[ch] << endl;
         }
         m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus

		 if(m_DCInterface->CheckState() == keCMD_STOP)
			 throw keTR_ABORTED;
}





