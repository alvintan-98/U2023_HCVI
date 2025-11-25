//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCRT_SearchBase.h $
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
    
    
#ifndef _CSCRT_SEARCHBASE_H__

#include "CSCKalosRT.h"

class CSCRT_SearchBase : public SEARCH
{   
    // 32_to_64_porting
    static void PrivCallback (unsigned int *fails);
    static CSCRT_SearchBase *m_this;
protected:
    CSCKalosRT *m_pRT;
    // 32_to_64_porting
    virtual void Callback (unsigned int *fails) = 0;
public:
    virtual ~CSCRT_SearchBase() {}

    CSCRT_SearchBase 
        (CSCKalosRT *pRT,
            bool pass_low, 
            int sType = RT_BINARY, 
            unsigned int *vpl = NULL, 
            REAL *sval = NULL);
    csc_rt::STATUS Go (REAL *sval = NULL, unsigned int *vpl = NULL);
};

#define _CSCRT_SEARCHBASE_H__

#endif // _CSCRT_SEARCHBASE_H__

