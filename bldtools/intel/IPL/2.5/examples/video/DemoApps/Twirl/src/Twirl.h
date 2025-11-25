/*COPYRIGHT**
// -------------------------------------------------------------------------
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of the accompanying license
//  agreement or nondisclosure agreement with Intel Corporation and may not
//  be copied or disclosed except in accordance with the terms of that
//  agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
// -------------------------------------------------------------------------
**COPYRIGHT*/

// Twirl.h : main header file for the TWIRL application
// Author : Belenov Roman

#if !defined(AFX_TWIRL_H__ED45A6B2_876A_11D1_97BA_00A0C9904580__INCLUDED_)
#define AFX_TWIRL_H__ED45A6B2_876A_11D1_97BA_00A0C9904580__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#ifndef __AFXWIN_H__
        #error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"           // main symbols

/////////////////////////////////////////////////////////////////////////////
// CTwirlApp:
// See veltwirl.cpp for the implementation of this class
//

class CTwirlApp : public CWinApp
{
public:
        CTwirlApp();

// Overrides
        // ClassWizard generated virtual function overrides
        //{{AFX_VIRTUAL(CTwirlApp)
        public:
        virtual BOOL InitInstance();
        //}}AFX_VIRTUAL

// Implementation

        //{{AFX_MSG(CTwirlApp)
        //}}AFX_MSG
        DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TWIRL_H__ED45A6B2_876A_11D1_97BA_00A0C9904580__INCLUDED_)
