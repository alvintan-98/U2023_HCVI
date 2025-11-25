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
// Module: PD3x_MemoryTests.h
//
// Purpose: 
//
// History:
//          03/27/2020 Hossein Moghadam  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////


#include "dev/DcvTaskBase.h"


class PD3x_DdrBistTest : public LTXC::DCVAPI::DcvTaskBase
{
    public:
        virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
        virtual void TaskSetup(const utl_IPinML&) {};
        virtual void TaskCleanup(const utl_IPinML&) {};

    private:
        int verbose;
        bool isSim;
};


class PD3x_DdrMemoryTest : public LTXC::DCVAPI::DcvTaskBase
{
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
};


class DcvDdrBist
{
    public:
        const char *fpgaName;            // fpga name (also the subtitle)
        int csrAddr;                     // BIST Control and Status (CSR register)
        int dpthAddr;                    // BIST Depth register
        int eadrAddr;                    // BIST Error Address register
        int edatAddr;                    // BIST Error Bits register
        unsigned int depthVal;           // size (e.g. number of bytes) to be tested
        unsigned int patSelWe;           // pattern select enable in CSR register
        unsigned int patSelOffset;       // pattern select shift offset in CSR register
        unsigned int bistStartVal;       // writing this to CSR starts the BIST test
        unsigned int bistErrFlag;        // BIST error flag in CSR register
        unsigned int edatAddr_Ptr;       // The hydrant pointer for edatAddr.
        unsigned int edatAddr_Ptr_WE;    // The hydrant pointer write-enable for edatAddr.
        unsigned int edatAddr_PtrOffset; // The hydrant pointer for edatAddr. To determine the depth.
        unsigned int statusDdrInit;      // memory controller init error. This belongs in the STATUS Register

        bool runTest(const utl_IPinML iPins, int verbose);
};
