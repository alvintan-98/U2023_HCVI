#pragma once
#if !defined (_DIBU_DIAG_GEOGRAPHICAL_ADDR_)
#define _DIBU_DIAG_GEOGRAPHICAL_ADDR_

#include "CSCDibuDiagBaseClass.h"
#include <fstream>                           //    file stream
#include <sstream>
#include <time.h>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <unistd.h>
#include <vector>
#include <sys/time.h>
#include <map>
#include <string>


namespace CSC {
    namespace Diag {
	namespace Dibu {

	    class CSCDibuDiagGeographicAdrs : public CSCDibuDiagBaseClass
		{

		public:

		    CSCDibuDiagGeographicAdrs(int slot, CTaskBase *dcInterface);

		    ~CSCDibuDiagGeographicAdrs( );

		    int runTest();

		protected:

		private:
			CTaskBase *	m_dcInterface;

		    int checkGeographicAddress ( );
		    
		    void setupResultDisplay ( );
		};

	    class CSCDibuDiagGeographicAdrsWrapper : public CTaskBase 
		{
		public:
		    CSCDibuDiagGeographicAdrsWrapper ( ) {;}

		    void registerTask();

		    int runTask();
		};

	} // namespace dibu
    } // namespace Diags
} // namespace CSC

#endif // _DIBU_DIAG_NEW_
