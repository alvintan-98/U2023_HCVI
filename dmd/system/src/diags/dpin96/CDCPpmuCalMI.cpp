
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CDCPpmuCalMI.cpp $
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
// Description: This file describe PpmuCalMI calibration for DPIN96 board
//
//
// 08/30/04 EG: Created
//

#include "CDCPpmuCalMI.h"
#include "dcTaskBase.h"
#include "CDCCalUtil.h"
#include <math.h>

//<SPR_128261>
// added this undef for resolving redifinition conflict error: "H" redefined
// /vobs/source/include/user/UnitModifier.h:76:1:
// /vobs/dmd/system/include/services/CSCRT_DPIN96TimingGeneratorRT.h:62:1
#ifdef H
  #undef H
#endif
//</SPR_128261>

#define MIP_SWEEP_TEST_ENABLE 0

using namespace std;


//---------------------------------------------------------------------------
CSCDCPpmuCalMI::CSCDCPpmuCalMI(TDpinCard* _dpin, CTaskBase *taskWrapper)
   : dpin(_dpin), m_DCInterface(taskWrapper)
{
    dpin        = _dpin;
    num_ch      = CSCDCCalCommon::getNumCh();

    /* ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES,  */
    TCdParams  params = {21, 0, 0, 111};
    dpin->cd_setParams(params);
    dpin->init(0);  // always 0, see CDPIN96CalController.cpp line 62.
    dpin->setDriveModeHiZ( dpin96::SIG_SysAll );

    numPEGrpCh  = dpin->getNumPEGrpCh();
    n_grp       = num_ch / numPEGrpCh;
    m_calUtil    = new CSCDCCalUtil();
    m_calUtil->set_name("DCPpmuCalMI");
    m_calUtil->set_desc("Do PPMU MI diag/cal/ver for all current ranges.");
    m_calUtil->initPPmuBankRelays(dpin);

    grp         = new CSCDCPpmuCalMI_ls * [n_grp];
    for (int i=0; i<n_grp; i++) {
        grp[i] = new CSCDCPpmuCalMI_ls(dpin, i*numPEGrpCh, numPEGrpCh,
           taskWrapper, m_calUtil);
    }

#   if (MIP_TEST_ENABLE)
    ext_src_meter = 0;
    ext_hp_meter  = 0;
#   endif

}

//---------------------------------------------------------------------------
//##ModelId=41421CAC0113
CSCDCPpmuCalMI::~CSCDCPpmuCalMI()
{
    for (int i=0; i < n_grp; i++) {
        delete grp[i];
    }
    delete [] grp;
    delete m_calUtil;
#   if (MIP_TEST_ENABLE)
    if (ext_src_meter != 0) {
        delete ext_src_meter;
        ext_src_meter = 0;
    }
    if (ext_hp_meter != 0) {
        delete ext_hp_meter;
        ext_hp_meter = 0;
    }
#   endif  // MIP_TEST_ENABLE
}

// Interface function for SPE Controller.  The controller (or the
// task wrapper function) should specify
// the test mode (diag, cal, or verify) BEFORE calling ::Run().
void CSCDCPpmuCalMI::setTestMode(TTestMode mode)
{
   m_calUtil->set_test_mode(mode);
}


//---------------------------------------------------------------------------
#if (MIP_TEST_ENABLE)

#if (CHARACTERIZATION_TOOL_ENABLE)
const float vstart[3] = {-0.5, -1.0, -2.0};
const float vend[3]   = { 3.5,  7.0,  14.0};

//*************************************************************************
//*
//*************************************************************************
bool
CSCDCPpmuCalMI::VenusResistorVerify(void)
{

   bool        overallResult = true;    // pass

   unsigned int allPinGrp = dpin96::SIG_SysAll;
   dpin->driverDisable(allPinGrp);

   for (int i=0; i<n_grp; i++) {
       bool result;
       result = grp[i]->VenusResistorVerify();
       if (result == false) {
          overallResult = false;    // fail
       }
   }

   dpin->driverEnable(allPinGrp);

   return(overallResult);

}       // end VenusResistorVerify

//*************************************************************************
//*
//*************************************************************************
bool
CSCDCPpmuCalMI::PpmuVForceVerify(void)
{

   int         vrange;
   bool        overallResult = true;    // pass

   if (ext_hp_meter == 0) {
      ext_hp_meter = new CSCHP34401AMeter();
   }
   ext_hp_meter->dmdInit();

   dpin->sot();

   unsigned int allPinGrp = dpin96::SIG_SysAll;
   dpin->driverDisable(allPinGrp);
   for (vrange = 0; vrange < 3; vrange++) {
      printf("PMU Voltage verify for VR%d\n", vrange);
      for (int i=0; i<n_grp; i++) {
          bool result;
          result = grp[i]->PpmuVForceVerify(ext_hp_meter, VR_range[vrange],
                                                vstart[vrange], vend[vrange]);
          if (result == false) {
   	      overallResult = false;    // fail
          }
      }
   }
   dpin->driverEnable(allPinGrp);

   dpin->eot();

   return(overallResult);

}  // end PpmuVForceVerify
#endif  // CHARACTERIZATION_TOOL_ENABLE

//*************************************************************************
//*
//*************************************************************************
bool CSCDCPpmuCalMI::MIPerformance(void)
{
#   if (!MIP_SWEEP_TEST_ENABLE)
    int         n;
    double      mip_min;
    double      mip_max;
    double      mip_mean;
    double      mip_stdev;
    double      volt;
    double      curr;
#   endif  // !MIP_SWEEP_TEST_ENABLE
    bool        overallResult = true;    // pass

    //*********************************************************************
    //* Since we have not included CMRR as the formal calibration process,
    //* there is no proper EEPROM space for CMRR calibration data to store.
    //* If we want to run MIP test with the correction data of CMRR
    //* calibration, we have to run "Measure Current Calibation"  first to
    //* generate CMRR data in memory and run MIP test.   -- CWLEE
    //*********************************************************************
#   if (0)
    Run();      // Run measure current calibration
#   endif

    if (ext_src_meter == 0) {
        ext_src_meter = new CSCK2420Meter;
        if (ext_src_meter->checkMeterModel() == 0) {
            delete ext_src_meter;
            ext_src_meter = 0;
			m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0,
												   "", "Keithley 2420 SourceMeter is required.");
            return false;
        }
        ext_src_meter->setTermRear();
        ext_src_meter->setOutputDisable();
        ext_src_meter->setSourceCurrentFixed();
        ext_src_meter->setAutoZeroOff();
        ext_src_meter->setCurrentAutoRangeOff();
        ext_src_meter->setSourceCurrentOn();
        ext_src_meter->setSenseVoltOn();
        ext_src_meter->setProtectVoltageVal(12.0);
    }

    try {
        dpin->sot();

        // Do not remove these lines, we have to disable the driver before we
        // start the test.
        unsigned int allPinGrp = dpin96::SIG_SysAll;
        dpin->driverDisable(allPinGrp);
        ext_src_meter->setOutputEnable();       // Turns on meter output
	for (int i=0; i<n_grp; i++) {
   	    bool result;
#           if (!MIP_SWEEP_TEST_ENABLE)
   	    result = grp[i]->MIPerformance(ext_src_meter, m_seven_pts_test,
                                                m_percent, m_display_error);
#           else  // !MIP_SWEEP_TEST_ENABLE
   	    result = grp[i]->VISweepTest(ext_src_meter);
#           endif // !MIP_SWEEP_TEST_ENABLE
	    if (result == false) {
		overallResult = false;    // fail
	    }
	}
        ext_src_meter->setOutputDisable();      // Turns off meter output

        sout << "Summary of Measure Current Performance, Slot:"
             << setw(2) << dpin->getSlot() <<  endl << endl;

#       if (!MIP_SWEEP_TEST_ENABLE)
//*****************************************************************************
//*         Test Point           Vol  Cur     Maximum        Minimum          Mean        Standard        Three
//*   Voltage        Current     Rng  Rng     Error          Error            Error       Deviation       Sigma
//*=============  =============  ===  ===  =============  =============  =============  =============  =============
//*****************************************************************************
        sout << "         Test Point           Vol  Cur     Maximum       ";
        sout << " Minimum          Mean        Standard        Three" << endl;
        sout << "   Voltage        Current     Rng  Rng     Error          ";
        sout << "Error            Error       Deviation       Sigma" << endl;
        sout << "=============  =============  ===  ===  =============  ===";
        sout << "==========  =============  =============  ============="
             << endl;
		 m_DCInterface->LogMessage(1,sout);
        for (int vrange = 1; vrange <= 2; vrange++) {
        for (int range = 0; range < pate::NUM_IR; range++) {
            if (m_seven_pts_test)         n = 7;
            else                        n = 3;
            for (int point = 0; point < n; point++) {
                mip_min   =  1.0e99;
                mip_max   = -1.0e99;
                mip_mean  =  0.0;
                mip_stdev =  0.0;
	        for (int group = 0; group < n_grp; group++) {
                   if (mip_max < grp[group]->mip_max[range][point]) {
                       mip_max = grp[group]->mip_max[range][point];
                   }
                   if (mip_min > grp[group]->mip_min[range][point]) {
                       mip_min = grp[group]->mip_min[range][point];
                   }
                   mip_mean  += grp[group]->mip_sum[range][point];
                   mip_stdev += grp[group]->mip_square_sum[range][point];
                }
                   mip_stdev = sqrt((NUM_CH_D96*mip_stdev - mip_mean*mip_mean)
                                 / NUM_CH_D96 / (NUM_CH_D96 - 1));
                mip_mean /= NUM_CH_D96;
                grp[0]->GetMIPerformPoint(m_seven_pts_test, m_percent, range,
                                                vrange, point, &volt, &curr);
                sout << setiosflags(ios_base::scientific);
                if (volt >= 0.0)        sout << " ";
                else                    sout << "-";
                sout << setw(9) << ::fabs(volt) << "  ";
                if (curr >= 0.0)        sout << " ";
                else                    sout << "-";
                sout << setw(9) << ::fabs(curr) << "  ";
                sout << resetiosflags(ios_base::scientific);
                   sout << " " << setw(1) << vrange << "   ";
                sout << " " << setw(1) << range << "   ";
                sout << setiosflags(ios_base::scientific);
                if (mip_max >= 0.0)     sout << " ";
                else                    sout << "-";
                sout << setw(9) << ::fabs(mip_max) << "  ";
                if (mip_min >= 0.0)     sout << " ";
                else                    sout << "-";
                sout << setw(9) << ::fabs(mip_min) << "  ";
                if (mip_mean >= 0.0)    sout << " ";
                else                    sout << "-";
                sout << setw(9) << ::fabs(mip_mean) << "  ";
                if (mip_stdev >= 0.0)   sout << " ";
                else                    sout << "-";
                sout << setw(9) << ::fabs(mip_stdev) << "  ";
                if (mip_stdev >= 0.0)   sout << " ";
                else                    sout << "-";
                sout << setw(9) << ::fabs(3 * mip_stdev) << endl;
                sout << resetiosflags(ios_base::scientific);
				m_DCInterface->LogMessage(1,sout);
            }
           }    // range
        }       // vrange
#       endif   // !MIP_SWEEP_TEST_ENABLE

        dpin->driverEnable(allPinGrp);

        dpin->eot();
    }
    catch(teTaskResult taskResult)
	{
		string str ( DiagSupportLib::GetExternalName() );
		str += " : Aborted by User\n";
		m_DCInterface->Trace(str.c_str(), keDCTRACE_ALL);

		return false;
	}

    return overallResult;

}       // end CSCDCPpmuCalMI::Run

#endif  // MIP_TEST_ENABLE

bool CSCDCPpmuCalMI::Run()
{
    bool overallResult = true;    // pass
    int      hdrflag   = 0;

    if (previewOnly())    return overallResult;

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
		for (int i=0; i<n_grp; i++) {
			bool result = grp[i]->Run( hdrflag );
			hdrflag = 1;
                        m_calUtil->enableDrivers(dpin);
			if (result == false) {
				overallResult = false;    // fail
			}
		}

        if (m_calUtil->get_test_mode() == VER)
        {
    		for (pate::IRangeSelect IR = (pate::IRangeSelect)0; IR < pate::NUM_IR; IR=(pate::IRangeSelect)(IR+1))
			{
    			double  min_offset_all =  1e99;
    			double  max_offset_all = -1e99;
    			double  min_gain_all =  1e99;
    			double  max_gain_all = -1e99;
    			double  avg_offset_all =  0;
    			double  avg_gain_all =  0;
			double  min_imeas_err_all =  1e99;
    			double  max_imeas_err_all = -1e99;
			double  avg_imeas_err_all =  0;

    			for (int i=0; i<n_grp; i++) {
    				if (min_offset_all > grp[i]->min_offset_all_points[IR])
    					{ min_offset_all = grp[i]->min_offset_all_points[IR];}
    				if (max_offset_all < grp[i]->max_offset_all_points[IR])
    					{ max_offset_all = grp[i]->max_offset_all_points[IR];}
    				if (min_gain_all > grp[i]->min_gain_all_points[IR])
    					{ min_gain_all = grp[i]->min_gain_all_points[IR];}
    				if (max_gain_all < grp[i]->max_gain_all_points[IR])
    					{ max_gain_all = grp[i]->max_gain_all_points[IR];}
				if (min_imeas_err_all > grp[i]->min_imeas_err_all_points[IR])
    					{ min_imeas_err_all = grp[i]->min_imeas_err_all_points[IR];}
    				if (max_imeas_err_all < grp[i]->max_imeas_err_all_points[IR])
    					{ max_imeas_err_all = grp[i]->max_imeas_err_all_points[IR];}
    				avg_offset_all += grp[i]->avg_offset_all_points[IR];
    				avg_gain_all   += grp[i]->avg_gain_all_points[IR];
				avg_imeas_err_all   += grp[i]->avg_imeas_err_all_points[IR];
    			}
    		    dpin->getNvm()->set_MI_statistic(	IR,
							min_offset_all, avg_offset_all/n_grp, max_offset_all,
							min_imeas_err_all,   avg_imeas_err_all/n_grp,   max_imeas_err_all);
            }
        }
	}
	catch(teTaskResult taskResult)
	{
		string str ( DiagSupportLib::GetExternalName() );
		str += " : Aborted by User\n";
		m_DCInterface->Trace(str.c_str(), keDCTRACE_ALL);

		return false;
	}

    if (m_calUtil->checkCommit(overallResult, m_DCInterface) == true)  {
       dpin->getNvm()->set_eeprom();
    }

    // In DIAG mode print this unique Dlog for not to show 'unrun' in summary
    if (m_calUtil->get_test_mode() == DIAG)
    {
        m_DCInterface->m_dlog->DLog(0, "", 0, 0,  0, U_INT, "", DiagSupportLib::GetSlotNumber(), TR_NO_INT);
    }

    return overallResult;
}

