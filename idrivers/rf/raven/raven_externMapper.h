#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "UnisonDriver.h"

namespace RAVEN {
    class ExternDspMapper_PR_DoWrite: public UTL_PROPERTY_STRUCT_PINML {
    public:
        ExternDspMapper_PR_DoWrite();
        void Write 	  (const utl_IPinML&, const UTL_GENERIC_STRUCT&);
    };
    
    class ExternDspMapper_PR_DoRead: public UTL_PROPERTY_STRUCT_PINML {
    public:
        ExternDspMapper_PR_DoRead();
        void Read	  (const utl_IPinML&, UTL_GENERIC_STRUCT&);
    };
    
    class ExternDspMapper_PR_ResultM1D: public UTL_PROPERTY_FLOAT_PM1D {
    public:
        ExternDspMapper_PR_ResultM1D( int maxResources); 
        void Read (const utl_IPinML&, FloatM1D&);
    };
    
    class ExternDspMapper_PR_ResultM2D: public UTL_PROPERTY_FLOAT_PM2D {
    public:
        ExternDspMapper_PR_ResultM2D(); 
        void Read (const utl_IPinML&, FloatM2D&);
    };
}
