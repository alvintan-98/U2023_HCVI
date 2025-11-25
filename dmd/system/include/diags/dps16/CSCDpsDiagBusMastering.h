#pragma once
#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGBUSMASTERING_H_HEADER_INCLUDED_BFE88FC3
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGBUSMASTERING_H_HEADER_INCLUDED_BFE88FC3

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
//#include "CSCDebugMessage.h"
#include "CSCMessageDriverInterface.h"
#include "CInstrumentException.h"
#include "idTranslations.h"                  //    ID translations
#include "DPSManager.h"
#include "CDiagControl.h"


namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    //##ModelId=4161BA55035E
	    class CSCDpsDiagBusMastering : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=4161BA590164
		    CSCDpsDiagBusMastering(  const std::string &configuration, 
					     const std::string &slot,
					     bool invokedFromSpe = true );

		    //##ModelId=4161BA59016F
		    ~CSCDpsDiagBusMastering();

		    //##ModelId=4161BA590171
		    teDiagResult  runTest();

		    //##ModelId=4161BA590172
		    void loadResourceMap(void);

		    //##ModelId=4161BA590152
		    teDiagResult m_diagStatus;

		};

	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGBUSMASTERING_H_HEADER_INCLUDED_BFE88FC3 */
