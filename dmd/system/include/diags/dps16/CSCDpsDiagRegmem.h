#pragma once
//##ModelId=4194F3F302CB
#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsDiagRegMem_H_HEADER_INCLUDED_BFE8AA5B
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsDiagRegMem_H_HEADER_INCLUDED_BFE8AA5B

#include <cstring>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <vector>
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <sys/types.h>                       //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include "CSCRM_ResMap.h"                    //    CSCRM_ResMap class
#include "CSCRM_SigSiteMap.h"                //    CSCRM_SigSiteMap class
#include "CSCRM_ResourceInfo.h"              //    CSCRM_ResourceInfo clas
#include "CSCRM_ServicesResMapInterfaceImpl.h" //   CSCRM_ServicesResMapIn
#include "CInstrumentManager.h"              //    CSCInstrumentManager cl
#include "CInstrumentType.h"
#include "CSCDpsDiagBaseClass.h"
#include "DPS16Type.h"
#include "CSCMessageDriverInterface.h"
#include "CInstrumentException.h"
#include "idTranslations.h"                  //    ID translations
#include "DPSManager.h"
#include "CDiagControl.h"
#include "CBoardDiagnostics.h"


namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    class CSCDpsDiagRegMem : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=4194F3F703D3
		    CSCDpsDiagRegMem( const std::string &configuration,
				      int                slot,
				      CTaskBase         *dcInterface = 0 );

		    //##ModelId=4194F3F703DD
		    ~CSCDpsDiagRegMem();

		    //##ModelId=4194F3F703DF
		    teDiagResult  runTest();

		    //##ModelId=4194F3F703E7
		    void loadResourceMap(void);

		    //##ModelId=4194F3F703CA
		    teDiagResult m_diagStatus;

		};

	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsDiagRegMem_H_HEADER_INCLUDED_BFE8AA5B */
