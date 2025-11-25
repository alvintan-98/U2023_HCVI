//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DPSManager.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: Nov 12, 2003
//
// Author: Regine Tai
//
// History:
//
// 11/12/03 RT: Created.
//
//-------------------------------------------------------------------

#include "DPSManager.h"
#include <unistd.h>                          //    for usleep()

using namespace std;
using namespace csc;


//##ModelId=3FB28DBE0130
CSCDPSManager::CSCDPSManager()
{

   // Get Instrument manager instance
    m_pInstMgr = CSCInstrumentManager::getIMInstance();

    // Get Resource map interface
    m_pResMap = CSCRM_ResMap::getInterface();

    // init data 
    memset(m_ADCDataAry, 0, sizeof(m_ADCDataAry));
    memset(m_latchStatusAry, 0, sizeof(m_latchStatusAry));

    m_getAcquiredData = false;

    m_maskBit[0]  = 0x0001;
    m_maskBit[1]  = 0x0002;
    m_maskBit[2]  = 0x0004;
    m_maskBit[3]  = 0x0008;
    m_maskBit[4]  = 0x0010;
    m_maskBit[5]  = 0x0020;
    m_maskBit[6]  = 0x0040;
    m_maskBit[7]  = 0x0080;
    m_maskBit[8]  = 0x0100;
    m_maskBit[9]  = 0x0200;
    m_maskBit[10] = 0x0400;
    m_maskBit[11] = 0x0800;
    m_maskBit[12] = 0x1000;
    m_maskBit[13] = 0x2000;
    m_maskBit[14] = 0x4000;
    m_maskBit[15] = 0x8000;
}

//##ModelId=3FB28DC700D9
CSCDPSManager::~CSCDPSManager()
{
    // empty
}


//##ModelId=3FDE0D51020E
CSCDPSManager* CSCDPSManager::m_DPSManager = 0;


