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





class LF_AWGdcTest : public MultiWaveTest
{
	public:
   		LF_AWGdcTest() : MultiWaveTest(100, "LF AWG DC ") {};
   	virtual bool test();
};

class HF_AWGdcTest : public MultiWaveTest
{
	public:
   			HF_AWGdcTest() : MultiWaveTest(110, "HF AWG DC ") {};
   			virtual bool test();
};


class LF_ACPdcTest : public MultiWaveTest
{
	public:
   			LF_ACPdcTest() : MultiWaveTest(120, "LF ACP DC ") {};
   			virtual bool test();
};

class HF_ACPdcTest : public MultiWaveTest
{
	public:
   			HF_ACPdcTest() : MultiWaveTest(130, "HF ACP DC ") {};
   			virtual bool test();
};



class LF_AWGbaseLineTest : public MultiWaveTest
{
	public:
   			LF_AWGbaseLineTest() : MultiWaveTest(150, "LF AWG baseline") {};
			virtual bool test();
};

class HF_AWGbaseLineTest : public MultiWaveTest
{
	public:
   			HF_AWGbaseLineTest() : MultiWaveTest(160, "HF AWG baseline") {};
			virtual bool test();
};


class HF_AWGBitTest : public MultiWaveTest
{
	public:
   			HF_AWGBitTest() : MultiWaveTest(360, "HF AWG bit test") {};
			virtual bool test();
};



class HF_ACPmaxRangeTest : public MultiWaveTest
{
	public:
   			HF_ACPmaxRangeTest() : MultiWaveTest(370, "HF ACP range check") {};
			virtual bool test();
};




class HfSineloopbackTest : public MultiWaveTest
{
   public:
      	 	   HfSineloopbackTest() : MultiWaveTest(210, "HF AWG/ACP sine") {};
      	 	   virtual bool test();
};




class LfSineloopbackTest : public MultiWaveTest
{
public:
   LfSineloopbackTest() : MultiWaveTest(220, "LF AWG/ACP sine") {};


   virtual bool test();
};


class LfAWGstartIssueDebugTest : public MultiWaveTest
{
public:
   LfAWGstartIssueDebugTest() : MultiWaveTest(8765, "Lf AWG start issue Debug") {};


   virtual bool test();
};



#endif

