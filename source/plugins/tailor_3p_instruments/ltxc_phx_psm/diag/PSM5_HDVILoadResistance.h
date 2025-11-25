#pragma once

/**************************************************************************
 * (c) Copyright 2021, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PSM5_HDVILoadResistance.h
//
// Purpose: Check load resistance using CBits to control switches to connect HDVI channels to resistors.
//
// History:
//          09/07/2021 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "manager/TesterBusIf.h"

class PSM5_HDVILoadResistance : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        PSM5_HDVILoadResistance() {};
        virtual ~PSM5_HDVILoadResistance() {};

        bool runtest(const utl_IPinML& iPinsHdvi, const utl_IPinML& iPinsSduCbit, const utl_IPinML& iPinsSduPowerSupply, int cage);

    private:
        bool statusPSM5Cage[2];
        std::string pinListBuff;
        std::string pinListSduCbitBuff;
        std::string pinListSduPowerSupplyBuff;
        std::set<int> validSlotsHdvi;
        std::set<int> validSlotsSdu;
        bool skipPsm5Check;

        // common parameters all resistances
        int verbose;
        double iclampMin;
        double iclampMax;
        double vclampMin;
        double vclampMax;
        double mvPctLimit;
        double resPctLimit;
        int measSamples;

        // parameters per resistance (1 KOhms, 12 Ohms, 3 Ohms, or 50 Ohms)
        double vforce;
        double fvRange;
        double miRange;

        double mvExpect;
        double mvLowLimit;
        double mvHighLimit;
        double miExpect;
        double miLowLimit;
        double miHighLimit;
        double rExpect;
        double rLowLimit;
        double rHighLimit;

        void doMeasure(
            const utl_IPinML &iPinUsableCbit,
            const utl_IPinML &iPinHdviForce,
            const utl_IPinML &iPinHdviMeas,
            const utl_IPinML &iPinsHdviBoth,
            int cbitChan,
            int slot,
            int forceChan,
            int measChan,
            int dlogId,
            const std::string &dlogMsg);
        void measure1KOhms(const utl_IPinML& iPinsHdvi, const utl_IPinML& iPinsSduCbit, int cage);
        void measure12Ohms(const utl_IPinML& iPinsHdvi, const utl_IPinML& iPinsSduCbit, int cage);
        void measure3Ohms (const utl_IPinML& iPinsHdvi, const utl_IPinML& iPinsSduCbit, int cage);
        void measure50Ohms(const utl_IPinML& iPinsHdvi, const utl_IPinML& iPinsSduCbit, int cage);
};
