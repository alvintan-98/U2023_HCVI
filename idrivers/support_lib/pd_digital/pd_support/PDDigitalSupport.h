#pragma once
/*************************************************************************\
* (c) Copyright 2013-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  PD Digital Support methods.
 * 
*/
/*
 * History:
 *   08/23/2023 Gary Tellgren
*/

#include "dev/PinSupport.h"
#include "UnisonDriver.h"

namespace PD {

    ////////////////////////////////////////////////////////////////////////////////
    // TMU Support
    ////////////////////////////////////////////////////////////////////////////////
    enum
    {
        TMU_CONNECTED = 1,
        TMU_STARTED = 2,
    };

    class PD3x_TMU_PR_STATE : public UTL_PROPERTY_UNSIGNED_PM1D
    {
    public:
        PD3x_TMU_PR_STATE(int maxChannels);
    }; // class PD3x_TMU_PR_STATE

    class PD3x_TMU_PR_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::TMU_CONNECT_PATH>
    {
    public:
        PD3x_TMU_PR_CONNECT_PATH(TMU_PR propertyId, int maxChannels);
        virtual void Read(const utl_IPinML& pins, TMUConnectPathM1D& value);
    }; // class PD3x_TMU_PR_CONNECT_PATH


    ////////////////////////////////////////////////////////////////////////////////
    // VI Support
    ////////////////////////////////////////////////////////////////////////////////
    class PD3x_PR_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
    {
    public:
        PD3x_PR_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    };


    class PD3x_PR_HS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
    {
    public:
        PD3x_PR_HS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels);
    };

    // ---------------------------------------------------------------------------

    // This class contains methods which are needed by PD Digital driver as well as other support driver.
    class PDDigitalSupport {
    public:
        PDDigitalSupport();
        ~PDDigitalSupport();
        static PDDigitalSupport &reference();

        // Get/Set for getting access to physical driver properties across different physical drivers
        PD3x_TMU_PR_STATE *GetTmuPRState();
        void SetTmuPRState(PD3x_TMU_PR_STATE *propPtr);
        PD3x_TMU_PR_CONNECT_PATH *GetTmuPRConnectPath();
        void SetTmuPRConnectPath(PD3x_TMU_PR_CONNECT_PATH *propPtr);
        PD3x_PR_CONNECT_PATH* GetPRConnectPath();
        void SetPRConnectPath(PD3x_PR_CONNECT_PATH* propPtr);
        PD3x_PR_HS_CONNECT_MODE* GetPRConnectMode();
        void SetPRConnectMode (PD3x_PR_HS_CONNECT_MODE* propPtr);

    private:
        PDDigitalSupport(const PDDigitalSupport&);
        PDDigitalSupport &operator=(const PDDigitalSupport&);

        PD3x_TMU_PR_STATE        *PD3xTmuPRState;
        PD3x_TMU_PR_CONNECT_PATH *PD3xTmuPRConnectPath;
        PD3x_PR_CONNECT_PATH     *PD3xPRConnectPath;
        PD3x_PR_HS_CONNECT_MODE  *PD3xPRConnectMode;

    }; // class PDDigitalSupport
}; // end namespace PD
