/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#pragma once

#include "vis72_taskbase.h"

namespace
{
    // Test number offset
    const int TN_OFFSET_PVM     = 0;
    const int TN_OFFSET_RES     = 100;
    const int TN_OFFSET_DPS_FV  = 200;
    const int TN_OFFSET_DPS_MV  = 300;
    const int TN_OFFSET_DPS_MI  = 400;
    const int TN_OFFSET_DPS_IC  = 500;
    const int TN_OFFSET_PCL_SI  = 600;
    const int TN_OFFSET_PCL_MI  = 700;
    const int TN_OFFSET_DPS_CP  = 800;
    const int TN_OFFSET_FAIL    = 1000;
    const int TN_OFFSET_INIT    = 10000;
    const int TN_OFFSET_FINI    = 10100;
    const int TN_OFFSET_WRITE   = 10200;
}

class VIS72_VI_cal : vis72_taskbase
{
public:
    VIS72_VI_cal();
    virtual ~VIS72_VI_cal();

    virtual LTXC::DCVAPI::DiagStatus RunTask();
private:
    int m_Param_TN_START;
    int m_Param_TN_END;
    int m_Param_CAL_TARGETS;
    bool m_Param_CAL_FORCE_SAVE;
    bool m_Param_CAL_MI_CMRR;
    
    enum
    {
        CAL_PVM         = 0x0001,
        CAL_RESISTORS   = 0x0002,
        CAL_DPS_FVMV    = 0x0010,
        CAL_DPS_FVMI    = 0x0020,
        CAL_DPS_ICLAMPS = 0x0040,
        CAL_DPS_CPOV    = 0x0080,
        CAL_DPS_CPOI    = 0x0100,
        CAL_PCL_SIMI    = 0x0200,
        CAL_INIT        = 0x1000,
        CAL_WRITE_HW    = 0x2000,
        CAL_SAVE_FILE   = 0x4000,
        CAL_EVERYTHING  = 0xFFFF
    };
    
    LTXC::DCVAPI::DiagStatus Calibrate_PVM_MV();
    LTXC::DCVAPI::DiagStatus Calibrate_Resistors();
    LTXC::DCVAPI::DiagStatus Calibrate_DPS_FVMV();
    LTXC::DCVAPI::DiagStatus Calibrate_DPS_FVMI();
    LTXC::DCVAPI::DiagStatus Calibrate_DPS_ICLAMP();
    LTXC::DCVAPI::DiagStatus Calibrate_PCL_SIMI();
    LTXC::DCVAPI::DiagStatus Calibrate_DPS_CPOV();
    LTXC::DCVAPI::DiagStatus Calibrate_DPS_CPOI();

    
    void SetCalMode(int calMode, bool force = false);
   
    int CalculatePolyCoef(std::vector<double> &meas1D, std::vector<double> &expect1D, std::vector<double> &calfactors1D);

    void SetCal_Fail(int slotnr, int calmode);  
    int GetCal_Status(int slotnr);  
    
    void SetPVMCal_Fail(int slotnr)     {SetCal_Fail(slotnr, CAL_PVM);};
    void SetResistor_Fail(int slotnr)   {SetCal_Fail(slotnr, CAL_RESISTORS);};
    void SetFVMVCal_Fail(int slotnr)    {SetCal_Fail(slotnr, CAL_DPS_FVMV);};
    void SetFVMICal_Fail(int slotnr)    {SetCal_Fail(slotnr, CAL_DPS_FVMI);};
    void SetICLAMPCal_Fail(int slotnr)  {SetCal_Fail(slotnr, CAL_DPS_ICLAMPS);};
    void SetSIMICal_Fail(int slotnr)    {SetCal_Fail(slotnr, CAL_PCL_SIMI);};
    void SetCPOVCal_Fail(int slotnr)    {SetCal_Fail(slotnr, CAL_DPS_CPOV);};
    void SetCPOICal_Fail(int slotnr)    {SetCal_Fail(slotnr, CAL_DPS_CPOI);};
    
    void SetADCConfig(PinML pins, bool setdefault);
};
