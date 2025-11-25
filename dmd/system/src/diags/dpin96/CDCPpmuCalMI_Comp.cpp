
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
// Version: 1.0
//
// Date:
// Author:  Ben White
//
// Description: This class is used for calibrating the PMU comparators for
// go/no-go current measurements.
//
//

#include <fstream>                      // ofstream, ifsream
#include <iostream>                     // stream classes
#include <unistd.h>                     // usleep()
#include "CDCPpmuCalMI_Comp.h"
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
CSCDCPpmuCalMI_Comp::CSCDCPpmuCalMI_Comp(TDpinCard* _dpin, CTaskBase *taskWrapper)
   : dpin(_dpin), m_DCInterface(taskWrapper)
{
    dpin        = _dpin;
    num_ch      = CSCDCCalCommon::getNumCh();

    // ADC_NUM_SAMPLES, ADC_DELAY_PRE, ADC_DELAY_SAMPLE, CMP_READ_SAMPLES
    TCdParams  params = {21, 0, 0, 111};
    dpin->cd_setParams(params);

    dpin->init(0);  // always 0, see CDPIN96CalController.cpp line 62.
    dpin->setDriveModeHiZ( dpin96::SIG_SysAll );

    numPEGrpCh  = dpin->getNumPEGrpCh();
    n_grp       = num_ch / numPEGrpCh;
    m_calUtil    = new CSCDCCalUtil();
    m_calUtil->set_name("DCPpmuCalMIComp");
    m_calUtil->set_desc("Do PPMU MI-Comparator diag/cal/ver for all current ranges.");
    grp         = new CSCDCPpmuCalMI_Comp_ls * [n_grp];
    for (int i=0; i<n_grp; i++) {
        grp[i] = new CSCDCPpmuCalMI_Comp_ls(dpin, i*numPEGrpCh, numPEGrpCh,
           taskWrapper, m_calUtil);
    }

}

//---------------------------------------------------------------------------
CSCDCPpmuCalMI_Comp::~CSCDCPpmuCalMI_Comp()
{
    for (int i=0; i < n_grp; i++) {
        delete grp[i];
    }
    delete [] grp;
    delete m_calUtil;
}

// Interface function for SPE Controller.  The controller (or the
// task wrapper function) should specify
// the test mode (diag, cal, or verify) BEFORE calling ::Run().
void CSCDCPpmuCalMI_Comp::setTestMode(TTestMode mode)
{
   m_calUtil->set_test_mode(mode);
}


//---------------------------------------------------------------------------
bool CSCDCPpmuCalMI_Comp::Run()
{
    bool overallResult = true;    // pass
     int      hdrflag   = 0;
    int testID = 0;

    if (previewOnly())    return overallResult;

    try {

    // Do not remove these lines, we have to disable the driver before we
    // start the test.  -- CWLEE 100266
    unsigned int allPinGrp = dpin96::SIG_SysAll;
    dpin->getpPate()->driverDisable(allPinGrp);

    for (int i=0; i<n_grp; i++)  {
        bool result = grp[i]->Run( hdrflag );
	hdrflag = 1;
        if (result == false) {
           overallResult = false;    // fail
        }
    }

    // Restore the driver back to force low condition. -- CWLEE 100266
    dpin->getpPate()->driverEnable(allPinGrp);
    dpin->getpPate()->setForceLo(allPinGrp);

    if (m_calUtil->get_test_mode() == VER)
    {
        for (pate::IRangeSelect IR = (pate::IRangeSelect)0; IR < pate::NUM_IR; IR=(pate::IRangeSelect)(IR+1))
        {
            double  min_offset_all =  1e99;
            double  max_offset_all = -1e99;
            double  min_gain_all =  1e99;
            double  max_gain_all = -1e99;
	    double  min_imeas_err_all =  1e99;
            double  max_imeas_err_all = -1e99;
            double  avg_offset_all =  0;
            double  avg_gain_all =  0;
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
            dpin->getNvm()->set_Comp_MI_statistic(	IR,
							min_offset_all, avg_offset_all/n_grp, max_offset_all,
							min_imeas_err_all,   avg_imeas_err_all/n_grp,   max_imeas_err_all);
        }
    }
    }
    catch(teTaskResult taskResul)
    {
        overallResult = false;
		string str ( DiagSupportLib::GetExternalName() );
        str += " : Aborted by User\n";
        m_DCInterface->m_dlog->DLogTestMessage(1, str.c_str());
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


