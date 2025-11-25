#pragma once

/**************************************************************************
 * (c) Copyright 2020, Cohu, Inc.                                         *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD3x_MeasureCurrent.h
//
// Purpose: 
//
// History:
//          04/24/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"

class PD3x_MeasureCurrent : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&);
        PD3x_MeasureCurrent() {};
        virtual ~PD3x_MeasureCurrent() {};

        bool runtestMI(const utl_IPinML& iPins, int dcvMode, std::map<int,std::map<int,bool>> &chMICalStatus);
        bool runtestMICM(const utl_IPinML& iPins, int dcvMode, std::map<int,std::map<int,bool>> &chMICalStatus);

    private:

        bool useCustomFV;
        bool isRev3orAbove;
};
