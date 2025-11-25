#pragma once

/**************************************************************************
 * (c) Copyright 2023, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_Capacitance.h
//
// Purpose: 
//
// History:
//          08/09/2023 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class PD3x_Capacitance : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        PD3x_Capacitance() {};
        virtual ~PD3x_Capacitance() {};

        bool runtestResistanceMeasure(const utl_IPinML& iPins, std::map<int,std::map<int,double>> &chResSenseR);
        bool runtestCapacitanceMeasure(const utl_IPinML& iPins, std::map<int,std::map<int,double>> &chResSenseR, std::map<int,std::map<int,double>> &chCalcCap);
        bool runtestLoadBoardCapacitanceMeasure(const utl_IPinML& iPins, std::map<int,std::map<int,double>> &chResSenseR, std::map<int,std::map<int,double>> &chCalcCap);

};
