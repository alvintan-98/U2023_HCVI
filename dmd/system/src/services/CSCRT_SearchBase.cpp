
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCRT_SearchBase.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	
// Author: 
//
// Description: 
//             
//
// 08/05/08 KB: Created.
//
// ==========================================================

#include "CSCRT_SearchBase.h"
// 32_to_64_porting
csc_rt::STATUS CSCRT_SearchBase::Go (REAL *sval, unsigned int *vpl)
{
    if (vpl)
        vplist = vpl;
    if (sval)
        search_val = sval;
    ASSERT (search_val);
    ASSERT (vplist);
    ASSERT (lsb != 0); // The overide has to set this and some other reals
    ASSERT (rule);
    ASSERT (m_pRT);
    setup_run = PrivCallback;
    m_this = this;
    return m_pRT->w_rt_search(this);
}
// 32_to_64_porting
CSCRT_SearchBase *CSCRT_SearchBase::m_this;
void CSCRT_SearchBase::PrivCallback (unsigned int *fails)
{
    m_this->Callback(fails);
}
// 32_to_64_porting
CSCRT_SearchBase::CSCRT_SearchBase 
    (CSCKalosRT *pRT,
        bool pass_low, 
        int sType, 
        unsigned int *vpl, 
        REAL *sval)
{
    m_pRT = pRT;
    search_type = sType;
    vplist = vpl;
    low_pass = pass_low;
    search_val = sval;
    rule = 128;  // A popular value but not necesarily right
    lo_limit = hi_limit = lsb = fail_val = 0; // Must be set properly
}
