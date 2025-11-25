/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver header file (diagnostics functions)            *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#pragma once

#include "UnisonDriver.h"
#include "support_lib/include/vis72/vis72.h"

#include "dev/UTLDriverSupport.h"

class VIS72_VI_DIAGS
{

    // The constructor, copy constructor and assignment operator are all private
    // to ensure that the programmer using the singleton class can only create
    // a single instance of the class using only the GetInstance() function.
    private:
        VIS72_VI_DIAGS();
        VIS72_VI_DIAGS(const VIS72_VI_DIAGS&);
        VIS72_VI_DIAGS& operator=(const VIS72_VI_DIAGS&);
    public:
        static VIS72_VI_DIAGS& GetInstance();

        UTL::IntM1D     RegRead(
                const UTL::PinML& pins,
                const UTL::IntS& address,
                const UTL::IntS& simvalue = UTL_VOID);
        UTL::IntM2D     HydrantRead(
                const UTL::PinML& pins,
                const UTL::IntS& address,
                const UTL::IntS& count,
                const UTL::IntS& simvalue = UTL_VOID);
        void            RegWrite(
                const UTL::PinML& pins,
                const UTL::IntS& address,
                const UTL::IntS& data,
                const bool extendSlaves = false);   // address slaves too);

        void            SetCalibrationRelay(
                const UTL::PinML&                           pins,
                const VIS72::VI::VIS72_CALIBRATION_RELAYS&  relays,
                const bool&                                 relclose);

        void            SetBoardRelay(
                const UTL::PinML&                       pins,
                const VIS72::VI::VIS72_BOARD_RELAYS&    relays,
                const bool&                             relclose);
};

