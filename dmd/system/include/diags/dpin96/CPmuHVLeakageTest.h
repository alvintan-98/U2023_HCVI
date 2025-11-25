#pragma once
/*************************************************************************\
 * (c) Copyright 2023, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

#ifndef CPmuHVLeakageTest_h
#define CPmuHVLeakageTest_h

#include "CDiagBaseClass.h"


class CSCPmuHVLeakageTest  : public CSCDiagBaseClass
{
    public:

        CSCPmuHVLeakageTest(unsigned int slot, CTaskBase *DCInterface);

        ~CSCPmuHVLeakageTest( void );

        void registerTest(void);
        int runTest(void);

        void loadResourceMap(void) {}
        void calibrate(csc::UINT32 slot) {}

        CSCDPIN96CardImp *p_srv;

    private:

        CSCTHConfigMap *p_THConfig;
        CSCMessageDriverInterface * p_MsgIf ;
        csc::UINT32 p_slot;
        csc::UINT32 m_boardOffset;
        csc::UINT32 p_currentSlot;
        csc::UINT32 p_currentBoard;
        CTaskBase  *m_DCInterface;
        CSC::Diag::DiagDisplayUtil*    m_diagDisplayUtil;

};

#endif   //CPmuHVLeakageTest_h
