//**************************************************************
//
//  Revision Information:
//
//  $Revision:  0.1$
//  $Date:  09/15/03 10:15p $
//  $Author:    gschaps$
//
//**************************************************************
//
//  $Workfile:   CSCTesterMode.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(C) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       09/15/03
//
//  Author:     Gary L. Schaps
//
//  Description:  This class maintains the state of
//      tester/offline/simulation mode.  Also see 
//      CSCTHConfigMap.
//
//--------------------------------------------------------------

#include "CSCTesterMode.h"

using namespace std;


//##ModelId=3F674709031F
CSCTesterMode * CSCTesterMode::m_pTesterMode = 0;

//##ModelId=3F6747090331
int             CSCTesterMode::m_instanceCount = 0;

csc::teOnlineMode CSCTesterMode::m_testerMode = csc::keOnline;

//##ModelId=3F6747090347
CSCTesterMode* CSCTesterMode::getInstance()
{
   if (m_pTesterMode == 0) {
      m_pTesterMode = new CSCTesterMode();
   }
   return m_pTesterMode;
}

// Constructor

//##ModelId=3F674709035A
CSCTesterMode::CSCTesterMode(void)
{
    m_instanceCount++;
    if (m_instanceCount > 1) {
       cerr << "Warning: too many instances of CSCTesterMode." << endl;
    }
}


//##ModelId=3F674709033C
CSCTesterMode::~CSCTesterMode()
{
    m_instanceCount--;
}


//##ModelId=3F6747090349
csc::teOnlineMode CSCTesterMode::getTesterMode() const
{
    return m_testerMode;
}

//##ModelId=3F6747090351
void CSCTesterMode::setTesterMode(csc::teOnlineMode mode) 
{
    m_testerMode = mode;
}

bool CSCTesterMode::isTesterOnLine ( )
{
    return csc::keOnline == m_testerMode;
}

bool CSCTesterMode::isTesterOffLine ( )
{
    return csc::keOffline == m_testerMode;
}


