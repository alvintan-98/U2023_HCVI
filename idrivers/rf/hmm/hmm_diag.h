#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "dev/UTLProperty.h"

namespace mmWave_HMM
{
    class HMM_DRIVER;

    class HMM_DIAG
    {
    public:
        HMM_DIAG(HMM_DRIVER &);
        ~HMM_DIAG() {};
        HMM_DIAG(const HMM_DIAG&) = delete;  // No copies
		HMM_DIAG &operator=(const HMM_DIAG&) = delete; // No assignment
    private:
        void RegisterProperties();
        HMM_DRIVER &_driver;
    };
}
