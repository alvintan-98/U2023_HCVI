#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCBpmFanDiag.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Credence Systems Corporation
//
// Version: 1.0
//
// Date:
// Author:  Cheng-Wei Lee
//
// Description:
//
//
// 12/20/07 CWL: Created
//

#ifndef __CSCBPMFANDIAG_H__
#define __CSCBPMFANDIA_H__

#include "CSCDibuDiagBaseClass.h"

namespace CSC {
    namespace Diag {
	namespace Dibu {

	    class CSCBpmFanControl : public CSCDibuDiagBaseClass
		{

		public:
		    CSCBpmFanControl(int slot, CTaskBase *dcInterface);
		    ~CSCBpmFanControl(void);
		    int runTest();


		protected:

		private:
                    int         m_slot;
                    CTaskBase * m_DCInterface;
		};

	    class CSCBpmFanDiagWrapper : public CTaskBase
		{
		public:
		    CSCBpmFanDiagWrapper ( ) {;}

		    void registerTask();

		    int runTask();
		};

	} // namespace dibu
    } // namespace Diags
} // namespace CSC

#endif //  __CSCBPMFANDIAG_H__
