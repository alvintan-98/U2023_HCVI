
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCGndLevelCal.cpp $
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
// Description: This file describe DrvLevel calibration for DPIN96 board
//
//
// 06/29/04 EG: Created
//

#include <sstream>                      // ostringstream
#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <unistd.h>                     // usleep()
#include <cmath>
#include "CDCGndLevelCal.h"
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
using namespace pate;

//---------------------------------------------------------------------------
// class CSCDCGndLevelCal
//---------------------------------------------------------------------------
CSCDCGndLevelCal::CSCDCGndLevelCal(TDpinCard* _dpin, CTaskBase *taskWrapper)
   : m_DCInterface(taskWrapper)
{
    selChnls = 0; //m_DCInterface->GetNumberOfSelectedChannels();
    dpin     = _dpin;
    num_ch   = CSCDCCalCommon::getNumCh();
    num_pate = num_ch / 2;
    ALL_CH   = RT_VP_ALL_CH;

    // Pasted here by   BJW, 2005-09-08.
    /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
    TCdParams  params = {21, 0, 0, 111};
    dpin->cd_setParams(params);
    dpin->init(0);   // always 0
    dpin->setDriveModeHiZ( dpin96::SIG_SysAll );

    numPEGrpCh = dpin->getNumPEGrpCh();
    m_calUtil = new CSCDCCalUtil();
    //m_calUtil->setExecuted(false);
    m_calUtil->setPass(true);
    m_calUtil->setPass(CSCDCCalUtil::ALL_CHAN, true);    // BJW, 2005-09-22

    m_calUtil->initPPmuBankRelays(dpin);

    DUT_GND = new double [num_ch];
    FOR_EACH_CH     DUT_GND[ch] = 0;
    m_calUtil->set_name("DCGndLevelCal");
    m_calUtil->set_desc("Calibrate GND levels and store results in DUT_GND[96].");
}

//---------------------------------------------------------------------------
//##ModelId=4106A4420353
CSCDCGndLevelCal::~CSCDCGndLevelCal()
{
    if (DUT_GND)    { delete [] DUT_GND; DUT_GND = NULL; }

    delete m_calUtil;
}

#include <time.h>

//---------------------------------------------------------------------------
//##ModelId=4106A4420354
// Return value 0 == pass, anything else == fail
int CSCDCGndLevelCal::Run(double * DUT_GND)
{
/*
 time(&t1); NUM_ADC_SAMPLES = 1; for (int i=0; i<1000; i++) ; time(&t2);
 dt(" Nothing              : ");
 time(&t1); NUM_ADC_SAMPLES = 1; for (int i=0; i<1000; i++) adcMeasVolt(); time(&t2);
 dt(" 1000*adcMeasVolt(1)   : ");
 time(&t1); NUM_ADC_SAMPLES = 11; for (int i=0; i<1000; i++) adcMeasVolt(); time(&t2);
 dt(" 1000*adcMeasVolt(11)  : ");
 time(&t1); NUM_ADC_SAMPLES = 101; for (int i=0; i<1000; i++) adcMeasVolt(); time(&t2);
 dt(" 1000*adcMeasVolt(101) : ");
 time(&t1); NUM_ADC_SAMPLES = 1001; for (int i=0; i<1000; i++) adcMeasVolt(); time(&t2);
 dt(" 1000*adcMeasVolt(1001): ");
return 0;
*/
    bool result = true;
    int testID = 0;
//check channels
/*
   if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
   {
      char szRange[32]= {0};
      sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
      string msg("Selected channels are out of instrument channels range ");
      msg+=szRange;

      m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, 0, msg.c_str());
      result = false;
   }
  else
*/
	try
	{
        for(;;)
        {
            double /*stdev_, gnd_avg=0,*/ s1=0, s2=0, _min=100, _max=-100;
            m_calUtil->set_test_mode(CAL);
            sout << dec;
            //if (!execute(this))    return 0;
            if (previewOnly())    return 0;
            m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
            dpin->setCalBusFS(ALL_CH, false);       // disconnect all ch from calBus
            dpin->setCalResRelays(false, 0xFF);     // disconnect all res from calBus
            adcDisconnect();
            dpin->loadPateDataByBrdAll(A_PE_PPMU_DIAG, pate::Sel_MU_Diag_On | 0x1D/*DUT_GND*/);
            dpin->loadPateDataByBrdAll(A_PE_PPMU_CFG, pate::Sel_MU_Off);
            dpin->loadPateDataByBrdAll(A_PE_CENT_MNTR, pate::Mon_OE_Disable);
            REAL_TIME_SET_VOLT();  // wait 300us
            adcToMon(true);                         // connect ADC to CalBus Mon
            FOR_EACH_SEL_CH {
                 if (m_calUtil->PpmuBankRelayClosed(ch) == false) {
                    int a = 1<<(ch/numPEGrpCh);
                    m_calUtil->setPPmuBankRelays(true, a);
                    m_calUtil->setPPmuBankRelays(false, a>>1);
                    REAL_TIME_SET_VOLT();  // wait 300us
                    TIME_DELAY_us(10000);   // BJW, 2005-JUN-23
                }
                dpin->loadPateDataByPin(ch, A_PE_CENT_MNTR, pate::Mon_OE_Enable |
                                      (ch%2 ? pate::Sel_Mon_Chan_1 : pate::Sel_Mon_Chan_0));
        /**/        TIME_DELAY_us(50);
                    double mm = adcMeasVolt(); // error
                s1 += mm;
                if (_min > mm)   _min = mm;
                if (_max < mm)   _max = mm;
        //          sout << "ch#" << setw(2) << ch << "  DUT_GND = " << mm << endl;
        //          m_DCInterface->Trace(sout, keDCTRACE_VERBOSE);
                s2 += (mm*mm);
        /**/        DUT_GND[ch] = mm;

                m_DCInterface->m_dlog->DLog(testID ,"GND" , DUT_GND[ch] , -50e-3,  50e-3, U_V, "", DiagSupportLib::GetSlotNumber(), ch) ;

        	    if(m_DCInterface->CheckState() == keCMD_STOP)
        			 throw keTR_ABORTED;
            }
            double * x_data = new double[num_ch], * y_data = new double[num_ch];
            FOR_EACH_SEL_CH { x_data[ch] = ch; y_data[ch] = DUT_GND[ch] * 1e3; }

//            m_calUtil->chartGnd("=== [GND_OFS] ERRORS PER CHANNEL [mV] ===", y_data, x_data, num_ch,
//                        -15/*-15mV*/, +15/*+15mV*/, num_ch, m_DCInterface);
            delete [] x_data; delete [] y_data;

            //gnd_avg = s1 / num_ch;

					   //stdev_ = sqrt((num_ch*s2-s1*s1)/num_ch/(num_ch-1));
//            sout << endl
//                 << "M" << dpin->getModule() << "S" << dpin->getSlot() << " "
//                 << " SUMMARY: DUT_GND(min/avg/max/stdev_) = (" << _min  << " / " << gnd_avg
//                 << " / " << _max << " / " << stdev_ << ")" << endl;
//            m_DCInterface->LogMessage(1,sout);
            //sout << dpin->getInstrInfoObj()->getName() << dpin->getInstrInfoObj()->getSlotId() << endl;
            csc::UINT32 brdOffset;
            (void) dpin->readBrdOffsetReg(brdOffset);
//            sout << "BrdOffset " << brdOffset << endl;
//            m_DCInterface->LogMessage(1,sout);

            m_calUtil->setPPmuBankRelays(false, 0xFF);   // disconnect all ch from calBus
            adcDisconnect();
            dpin->loadPateDataByBrdAll(A_PE_PPMU_DIAG, pate::Sel_MU_Diag_Off);
            dpin->loadPateDataByBrdAll(A_PE_CENT_MNTR, pate::Mon_OE_Disable);
            //m_calUtil->setExecuted(true);
            result = true;
            if ((m_calUtil->getPass(CSCDCCalUtil::ALL_CHAN) == false) ||
                (m_calUtil->getPass() == false))  {
                   result = false;
            }

            FOR_EACH_SEL_CH{
               //m_DCInterface->SetChannelResult(m_calUtil->getPass(ch)?keTR_PASSED:keTR_FAILED, ch);
            }

            int ret = m_DCInterface->ReportMsrmntResult(result ? keTR_PASSED : keTR_FAILED);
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
    }
	catch(teTaskResult taskResul)
    {
		result = false;
        string str = m_DCInterface->GetName();
    	str += " : Aborted by User\n";
        m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), str.c_str());
    }

    adcDisconnect();
    dpin->setCalBusFS(ALL_CH, false);
    dpin->setCalResRelays(false, 0xFF);
    m_calUtil->setPPmuBankRelays(false, 0xFF);
    m_calUtil->enableDrivers(dpin);

    return !result;
}


