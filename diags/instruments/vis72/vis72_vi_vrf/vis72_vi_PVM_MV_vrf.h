#pragma once

/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "vis72_taskbase.h"

class vis72_vi_PVM_MV_vrf : public vis72_taskbase
{
public:
    vis72_vi_PVM_MV_vrf() {};
    virtual ~vis72_vi_PVM_MV_vrf() {};
    LTXC::DCVAPI::DiagStatus RunPart1();
    LTXC::DCVAPI::DiagStatus RunPart2();

    virtual LTXC::DCVAPI::DiagStatus RunTask();
private:
    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrSteps;
    double  XMLPARAM_guardBand;
    int     XMLPARAM_diagType; //0=Customer Verification, 1=Factory Verification, 2=Characterization
    int     XMLPARAM_maxNrSteps;
    
    int     testIdStepSize;
    int     stepNull;
};
