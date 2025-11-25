//**************************************************************
//
//  Revision Information:
//
//  $Revision:  0.2$
//  $Date:  09/23/03 8:25a $
//  $Author:    gschaps$
//
//**************************************************************
//
//  $Workfile:   CSCTesterMode.h $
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
//  Revision History
//  ----------------
//  9/23/03	GLS	m_testerMode declared static
//
//--------------------------------------------------------------
// CSCTesterMode maintains the state of the DMD_TESTER_MODE environment
// variable, one of online, offline or simulation.
#ifndef INCLUDE_TESTERMODE_H
#define INCLUDE_TESTERMODE_H

#include <iostream>
#include "CSCInstrumentTypes.h"

class CSCTesterMode;

class CSCTesterMode
{
    public:

        ~CSCTesterMode();

        static CSCTesterMode* getInstance();

	csc::teOnlineMode getTesterMode() const;

	void setTesterMode(csc::teOnlineMode mode);

	bool isTesterOnLine ( );

	bool isTesterOffLine ( );


    private:

        CSCTesterMode();

        static CSCTesterMode *m_pTesterMode;

        static int  m_instanceCount;

	static csc::teOnlineMode m_testerMode;

};

#endif /* INCLUDE_DEVICE_CSCTHCONFIGMAP_H_HEADER_INCLUDED_C1049A53 */
