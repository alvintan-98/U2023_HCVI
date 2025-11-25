#pragma once

/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PSM5_GX1StabilizeTemperature.h
//
// Purpose: Waiting task until the PE temperature is stabled.
//
// History:
//    09/03/2021
//        Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"                                    // for DCVAPI
#include <set>
//#include "dev/DcvReg.h"
//#include "GX1_DcvRegSmasher.h"

// Forward declarations of classes and typedefs used in the header file.  The
// idea is to avoid dependencies on other header files whenever possible.

//**********************************************************************
//* The following enumerators are defined for ADC MH/ML connection MUX
//**********************************************************************
enum AdcConnectGroup
{
    PpmuToAdc = 0,
    DriverToAdc,
    ComparatorToAdc,
    VernierToAdc
};

enum AdcNotConnected
{
    NO_CONNECTION = 0
};

enum AdcMhPmuSelect
{
    DUT_OUTPUT = 1,
    FV_DAC,
    MI_OUTPUT, // MI output
    MI_INPUT, // MI output
    VCL_DAC = 8,
    VCH_DAC,
    PMU_MH_GND_REF = 12,
};

enum AdcMlPmuSelect
{
    PMU_DGS = 1,
    PMU_GND_REF,
    PMU_2P25_REF,
    MI_INPUT_ML,
    PMU_INT_GND = 6,
    PMU_INT_VCC_DIV_2,
    PMU_INT_VEE,
    PMU_INT_VHH_DIV_4,
};

class PSM5_GX1StabilizeTemperature : public LTXC::DCVAPI::DcvTaskBase
{

    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);

        bool runtest(const utl_IPinML& allGx1Ipins);

        bool setMvMi(const utl_IPinML &iPins, unsigned int mode);
        bool connectPeCalBusSenseToAdc(const utl_IPinML &pins, bool connect);
        bool connectPpmuToPeCalBusSense(const utl_IPinML &pins, bool connect);

        static bool selectAdcMeasTarget(const utl_IPinML &pins, AdcConnectGroup MhGroup, int MhSelect,
                                                                  AdcConnectGroup MlGroup, int MlSelect);

    private:
        bool statusPSM5Cage[2];
        std::string pinListBuff;
        std::set<int> validSlots;
        bool skipPsm5Check;
};

