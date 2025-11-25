#pragma once

/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_CheckerSupport.h
//
// Purpose: Utility functions for use by Checker.
//
// History:
//          06/27/2013 Ming Fu.  Created
//
//////////////////////////////////////////////////////////////////////////
#include "dev/DcvReg.h"
#include "dev/PinGroupFilter.h"
#include "utl_PinML.h"               // for utl_IPinML
#include "genericDlog.h"                  // for GenericDlog::
#include "UDSDiagSupport.h"     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/ThreadInfo.h"

class utl_IPinML;

//------------------------------------------------------------------------
// Print debug info
//------------------------------------------------------------------------
#define DIAG_DEBUG(x, y)                                        \
do {                                                            \
    if (verbose) {                                              \
        cout << left << setw(30) << (x) << ": " << (y) << endl; \
    }                                                           \
} while(false)

#define DIAG_INFO(x)                                            \
do {                                                            \
    if (verbose) {                                              \
        cout << (x) << endl;                                    \
    }                                                           \
} while(false)


//*************************************************************************
// Checker Utility class:
//*************************************************************************
class ChkUtils
{
  public:
    ChkUtils() {};
    virtual ~ChkUtils();

    int  verbose;
    void FullReset(const utl_IPinML& iPins);
    void FpgaReset(const utl_IPinML& iPins);
    void XpatReset(const utl_IPinML& iPins);
    void MpatReset(const utl_IPinML& iPins);
//    void InitPEs(const utl_IPinML& iPins);
    void InitPEsForDiffComp(const utl_IPinML& iPins);
    void RestorePEsAfterDiffComp(const utl_IPinML& iPins);
    void SetPeToDefaultValues(const utl_IPinML& iPins);

    bool ForceV(const utl_IPinML& iPins, double vForce);
    void SetDAC(const utl_IPinML& iPins, double forceVal);
    void SetLevels(const utl_IPinML& iPins, double vLow, double vHigh);
//    void InitPmuFVMV(const utl_IPinML& iPins);
//    void InitPmuFVMI(const utl_IPinML& iPins);
//    void InitPmuFIMV(const utl_IPinML& iPins);
    void DisconnectPmu(const utl_IPinML& iPins);

    bool CheckMeasures(int testNum, const utl_IPinML& iPins,
                       string strMsg, double exptVal,
                       UTL::FloatM1D measureVal, double resolution,
                       STI_UNITS displayScale);
    bool CheckMeasures(int testNum, const utl_IPinML& iPins,
                       string strMsg, double exptVal,
                       UTL::FloatM1D measureVal,
                       double loExptVal, double hiExptVal,
                       STI_UNITS displayScale);
};
