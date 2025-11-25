#ifndef UT_MULTIWAVE_AC_H
#define UT_MULTIWAVE_AC_H

#include <stdio.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <string> 
#include <stdlib.h>



// includes

#include "CSCBasicTypes.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include "CSCRM_ResMap.h"
#include "CInstrumentManager.h"
#include "CException.h"
#include "CSCVFMManager.h"
#include "CSCRM_SigSiteMap.h"                //    CSCRM_SigSiteMap class 
#include "CSCRM_ResourceInfo.h"              //    CSCRM_ResourceInfo clas
#include "CSCRM_ServicesResMapInterfaceImpl.h" //   CSCRM_ServicesResMapIn
#include "CInstrumentType.h"
#include "CSCMessageDriverInterface.h"
#include "idTranslations.h"                  //    ID translations
#include "UT_ServicesUtil.h"
#include "CSCKalosRT.h"
#include "UT_ServicesUtil.h"
#include <CSCHP34401AMeter.h>
#include <CSC34410AMeter.h>

#include "UT_MultiWaveDiagUtil.h"
#include <Util.h>
#include "MW_units.h"
#include "DspWaveform.h"
#include "DspMarkers.h"
 
// multiwave
#include "CSCMultiWaveTypeAll.h"

class HfSineloopbackTest : public MultiWaveTest
{
   public:
      	 	   HfSineloopbackTest() : MultiWaveTest(210, "HF AWG/ACP sine") {};
      	 	   virtual bool test();
};

#endif

