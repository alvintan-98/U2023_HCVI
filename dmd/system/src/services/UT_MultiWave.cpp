#include <cmath>
#include <iostream>
#include <string> 
#include <vector>
#include "CSCKalosRT.h"
// multiwave
#include "UT_MultiWaveDiagUtil.h"
#include "UT_MultiWave.h"
                             
using namespace multiwave;
using namespace multiwave::alarm;
using namespace multiwave::cal;
using namespace multiwave::eeprom;
using namespace std;
using namespace csc;
using namespace CSC::DMD;

//     zur Info :
//  Aufruf ohne   --channel=x -> AWG1
//  Aufruf mit    --channel=0 -> AWG1
//  Aufruf mit    --channel=1 -> AWG2
//  Aufruf mit    --channel=2 -> AWG3
//  Aufruf mit    --channel=3 -> AWG4
//  Aufruf mit    --channel=4 -> DIG1
//  Aufruf mit    --channel=5 -> DIG2
//  Aufruf mit    --channel=6 -> DIG3
//  Aufruf mit    --channel=7 -> DIG4
//                


#include "UT_CSimpleDiagDatalog.h"

extern UTDatalog * stdfDatalog;




/////    extern function declaration  ///////////
static LF_AWGdcTest LF_AWGdcTest;
static HF_AWGbaseLineTest HF_AWGbaseLineTest;
static LF_AWGbaseLineTest LF_AWGbaseLineTest;
static LF_ACPdcTest LF_ACPdcTest;
static HF_AWGdcTest HF_AWGdcTest;
static HF_ACPdcTest HF_ACPdcTest;
static HfSineloopbackTest HfSineloopbackTest;
static LfSineloopbackTest LfSineloopbackTest;
static LfAWGstartIssueDebugTest LfAWGstartIssueDebugTest;



//static HF_AWGBitTest HF_AWGBitTest;
//static HF_ACPmaxRangeTest HF_ACPmaxRangeTest;





bool isAwgSignal(csc::UINT32 sig)
{
   csc::UINT32 msk = sig & 0xffUL;
   
   return (msk & 0xaa)?false:true;
}

bool isAcpSignal(csc::UINT32 sig)
{
   csc::UINT32 msk = sig & 0xffUL;
   
   return (msk & 0x55)?false:true;
}
/*
  void enableMWLog(bool enable)
  {
  multiwave::extended::CSCMWDLogManager *m = multiwave::extended::CSCMWDLogManager::getInstance();
	
  if(enable == true)
  {
  m->permit();
  }
  else
  {
  m->forbid();
  }
  }
*/
/**
******************************************************************************

\brief unitTestMW

\param


*****************************************************************************/
CSCMultiWaveType	*multiWave = 0;
csc::UINT32             module;
csc::UINT32             slot;


void unitTestMW(int argc, char **argv)
{
	
   cout << "@ Get Services" << endl;
	
   CSCRM_ServicesResMapInterfaceImpl* pResMap = CSCRM_ServicesResMapInterfaceImpl::getInterface();
	
   CSCInstrumentType	*pInstrumentType = 0;
		    
   cout << "@ Get Instrument" << endl;
	
   // get multiwave instrument (pInstrumentType are equal objects multiWave)
   pInstrumentType = pResMap->getInstrumentTypePtr(keInstrumentType_MULTI_WAVE);
   multiWave      = (CSCMultiWaveType *)pInstrumentType;

   if (!multiWave) 
   {
      cout << "No MultiWave board available" << endl;
      return;
   }

   if(multiWave->getCardCount() == 0)
   {
      cout << "No Cards found" << endl;
      return;
   } 
	
	
   if(multiWave->getModuleSlot(0,module,slot) == false)
   {
      cout << "Cant read Module Slot of Board 0" << endl;
      return;
   }
	
   cout << "Use Module=" << module << " Slot=" << slot << endl;

	
}

/**
******************************************************************************

\brief loadDiagonalResMap

\param

\return

*****************************************************************************/

#if FALSE
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

class mwInfo: public MultiWaveTest
{
public:
   mwInfo() : MultiWaveTest(42, "Boardinformation") {};

   virtual bool test();
};

static mwInfo mwInfo;

bool mwInfo::test()
{
   cout << "****************************************************************************" << endl;
   cout << "***************        Boardinformation                         ************" << endl;
   cout << "****************************************************************************" << endl;

   csc::UINT32	version = inst()->getBoardVersion(sig());
   std::string serial  = inst()->getSerialNumber(sig());

   const char *serialCStr = serial.c_str();
	
   printf("Boardversion is %ld\n",version);
   printf("Serialnumber is '%s'\n",(serialCStr)?serialCStr:"UNKNOWN");
	
   fflush(stdout);
	
   return true;
	
}
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////


class SupplyVoltage : public MultiWaveTest
{
public:
   SupplyVoltage()
      : MultiWaveTest(2, "Supply test") {};

   virtual bool test();
};

static SupplyVoltage SupplyVoltageTest;

bool SupplyVoltage::test()
{
   double voltage[48];
//   int   i;
//   long  failCnt=0;
   long boardVersion;

   hdr=0;



   boardVersion = inst()->getBoardVersion(sig());

  

   
   if( boardVersion <=1 )
   {
      for(int i=0;i<32;i++)
   {

      voltage[i] = inst()->getSupplyMeas(sig(),i);
   }

      displayDcData(0,"supply voltage",hdr,"P5V0        ","V",3, 5.0 V,voltage[ 0 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P3V3_A      ","V",3, 3.3 V,voltage[ 1 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P3V3        ","V",3, 3.3 V,voltage[ 2 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P2V5        ","V",3, 2.5 V,voltage[ 3 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V8        ","V",3, 1.8 V,voltage[ 4 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V5        ","V",3, 1.5 V,voltage[ 5 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2        ","V",3, 1.2 V,voltage[ 6 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH3   ","V",3, -15 V,voltage[ 8 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH4   ","V",3, -15 V,voltage[ 9 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH3    ","V",3, -5 V,voltage[ 10],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH4    ","V",3, -5 V,voltage[ 11],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N12V0 CH34  ","V",3, -12 V,voltage[ 12],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH34  ","V",3, 15 V,voltage[ 13],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V1 CH3    ","V",3, 1.1 V,voltage[ 14],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V1 CH4    ","V",3, 1.1 V,voltage[ 15],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P18V0       ","V",3, 18 V,voltage[ 16],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V5       ","V",3, 15.5 V,voltage[ 17],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V5       ","V",3, -15.5 V,voltage[ 18],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P12V0       ","V",3, 12 V,voltage[ 19],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N9V6        ","V",3, -9.6 V,voltage[ 20],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P5V5        ","V",3, 5.5 V,voltage[ 21],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V5        ","V",3, -5.5 V,voltage[ 22],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P12V0       ","V",3, 12 V,voltage[ 23],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH1   ","V",3, -15 V,voltage[ 24],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH2   ","V",3, -15 V,voltage[ 25],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH1    ","V",3, -5 V,voltage[ 26],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH2    ","V",3, -5 V,voltage[ 27],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N12V0 CH12  ","V",3, -12 V,voltage[ 28],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH12  ","V",3, 15 V,voltage[ 29],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V1 CH1    ","V",3, 1.1 V,voltage[ 30],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V1 CH2    ","V",3, 1.1 V,voltage[ 31],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());

   }


   else  if( boardVersion >=2 )
   {
      for(int i=0;i<48;i++)
   {

      voltage[i] = inst()->getSupplyMeas(sig(),i);
   }


      displayDcData(0,"supply voltage",hdr,"P15V0 CH3   ","V",3, 15.0 V,voltage[ 0 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P4V0        ","V",3,  4.0 V,voltage[ 1 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P3V3        ","V",3,  3.3 V,voltage[ 2 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P2V5        ","V",3,  2.5 V,voltage[ 3 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V8        ","V",3,  1.8 V,voltage[ 4 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V5        ","V",3,  1.5 V,voltage[ 5 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2        ","V",3, 1.25 V,voltage[ 6 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P18V0 CH34  ","V",3, 18.0 V,voltage[ 7 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH2   ","V",3,-15.0 V,voltage[ 8 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH3   ","V",3,-15.0 V,voltage[ 9 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH3    ","V",3, -5.0 V,voltage[ 10],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH4    ","V",3, -5.0 V,voltage[ 11],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N12V0 CH34  ","V",3,-12.0 V,voltage[ 12],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH34  ","V",3, 15.0 V,voltage[ 13],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2 CH3    ","V",3,  1.2 V,voltage[ 14],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2 CH4    ","V",3,  1.2 V,voltage[ 15],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P18V0 CH12  ","V",3, 18.0 V,voltage[ 16],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH4   ","V",3, 15.0 V,voltage[ 17],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH1   ","V",3,-15.0 V,voltage[ 18],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH1   ","V",3, 15.0 V,voltage[ 19],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH2   ","V",3, 15.0 V,voltage[ 20],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P5V0  CH12  ","V",3,  5.0 V,voltage[ 21],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P5V0  CH34  ","V",3,  5.0 V,voltage[ 22],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH4   ","V",3,-15.0 V,voltage[ 23],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH12  ","V",3,-15.0 V,voltage[ 24],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH34  ","V",3,-15.0 V,voltage[ 25],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH1    ","V",3, -5.0 V,voltage[ 26],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH2    ","V",3, -5.0 V,voltage[ 27],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N12V0 CH12  ","V",3,-12.0 V,voltage[ 28],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH12  ","V",3, 15.0 V,voltage[ 29],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2 CH1    ","V",3,  1.2 V,voltage[ 30],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2 CH2    ","V",3,  1.2 V,voltage[ 31],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());

      displayDcData(0,"supply voltage",hdr,"P3V5 CH12    ","V",3,  3.5 V,voltage[ 32],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P3V5 CH34    ","V",3,  3.5 V,voltage[ 33],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P2V5A        ","V",3,  2.5 V,voltage[ 34],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N1V5 CH12    ","V",3, -1.5 V,voltage[ 35],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N1V5 CH34    ","V",3, -1.5 V,voltage[ 36],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V8RF DDS1  ","V",3,  1.8 V,voltage[ 37],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V8RF DDS2  ","V",3,  1.8 V,voltage[ 38],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P5V5         ","V",3,  5.5 V,voltage[ 39],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V5        ","V",3, 15.5 V,voltage[ 40],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V5        ","V",3, 15.5 V,voltage[ 41],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P18V5        ","V",3, 18.5 V,voltage[ 42],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V5         ","V",3, -5.5 V,voltage[ 43],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V5 CH12   ","V",3,-15.5 V,voltage[ 44],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V5 CH34   ","V",3,-15.5 V,voltage[ 45],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N12V5        ","V",3,-12.5 V,voltage[ 46],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V5        ","V",3,-15.5 V,voltage[ 47],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());


   }


   return( result() );

}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////


class faultSupplyVoltage : public MultiWaveTest
{
public:
   faultSupplyVoltage()
      : MultiWaveTest(1200, "Fault Supply Test") {};

   virtual bool test();
};

static faultSupplyVoltage faultSupplyVoltage;

bool faultSupplyVoltage::test()
{
   double voltage[48];
   long boardVersion;
  
   hdr=0;
 
   
   
   boardVersion = inst()->getBoardVersion(sig());
  
 
   cout << "stored voltages"<<endl;


  if( boardVersion <=1 )
   {
   for(int i=0;i<32;i++)
   {

      voltage[i] = inst()->getSupplyStored(sig(),i);
   }

      displayDcData(0,"fault supply"  ,hdr,"P5V0        ","V",3, 5.0 V,voltage[ 0 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P3V3_A      ","V",3, 3.3 V,voltage[ 1 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P3V3        ","V",3, 3.3 V,voltage[ 2 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P2V5        ","V",3, 2.5 V,voltage[ 3 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V8        ","V",3, 1.8 V,voltage[ 4 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V5        ","V",3, 1.5 V,voltage[ 5 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2        ","V",3, 1.2 V,voltage[ 6 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH3   ","V",3, -15 V,voltage[ 8 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH4   ","V",3, -15 V,voltage[ 9 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH3    ","V",3, -5 V,voltage[ 10],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH4    ","V",3, -5 V,voltage[ 11],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N12V0 CH34  ","V",3, -12 V,voltage[ 12],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH34  ","V",3, 15 V,voltage[ 13],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V1 CH3    ","V",3, 1.1 V,voltage[ 14],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V1 CH4    ","V",3, 1.1 V,voltage[ 15],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P18V0       ","V",3, 18 V,voltage[ 16],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V5       ","V",3, 15.5 V,voltage[ 17],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V5       ","V",3, -15.5 V,voltage[ 18],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P12V0       ","V",3, 12 V,voltage[ 19],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());

      displayDcData(0,"supply voltage",hdr,"N9V6        ","V",3, -9.6 V,voltage[ 20],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P5V5        ","V",3, 5.5 V,voltage[ 21],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V5        ","V",3, -5.5 V,voltage[ 22],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P12V0       ","V",3, 12 V,voltage[ 23],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH1   ","V",3, -15 V,voltage[ 24],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH2   ","V",3, -15 V,voltage[ 25],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH1    ","V",3, -5 V,voltage[ 26],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH2    ","V",3, -5 V,voltage[ 27],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N12V0 CH12  ","V",3, -12 V,voltage[ 28],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH12  ","V",3, 15 V,voltage[ 29],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V1 CH1    ","V",3, 1.1 V,voltage[ 30],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V1 CH2    ","V",3, 1.1 V,voltage[ 31],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());

   }


   else  if( boardVersion >=2 )
   {
       for(int i=0;i<48;i++)
      {

      voltage[i] = inst()->getSupplyStored(sig(),i);
      }

      displayDcData(0,"fault supply"  ,hdr,"P15V0 CH3   ","V",3, 15.0 V,voltage[ 0 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P4V0        ","V",3,  4.0 V,voltage[ 1 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P3V3        ","V",3,  3.3 V,voltage[ 2 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P2V5        ","V",3,  2.5 V,voltage[ 3 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V8        ","V",3,  1.8 V,voltage[ 4 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V5        ","V",3,  1.5 V,voltage[ 5 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2        ","V",3, 1.25 V,voltage[ 6 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P18V0 CH34  ","V",3, 18.0 V,voltage[ 7 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH2   ","V",3,-15.0 V,voltage[ 8 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH3   ","V",3,-15.0 V,voltage[ 9 ],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH3    ","V",3, -5.0 V,voltage[ 10],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH4    ","V",3, -5.0 V,voltage[ 11],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N12V0 CH34  ","V",3,-12.0 V,voltage[ 12],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH34  ","V",3, 15.0 V,voltage[ 13],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2 CH3    ","V",3,  1.1 V,voltage[ 14],100,100,0,10,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2 CH4    ","V",3,  1.1 V,voltage[ 15],100,100,0,10,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P18V0 CH12  ","V",3, 18.0 V,voltage[ 16],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH4   ","V",3, 15.0 V,voltage[ 17],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH1   ","V",3,-15.0 V,voltage[ 18],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH1   ","V",3, 15.0 V,voltage[ 19],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH2   ","V",3, 15.0 V,voltage[ 20],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P5V0  CH12  ","V",3,  5.0 V,voltage[ 21],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P5V0  CH34  ","V",3,  5.0 V,voltage[ 22],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH4   ","V",3,-15.0 V,voltage[ 23],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH12  ","V",3,-15.0 V,voltage[ 24],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V0 CH34  ","V",3,-15.0 V,voltage[ 25],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH1    ","V",3, -5.0 V,voltage[ 26],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V0 CH2    ","V",3, -5.0 V,voltage[ 27],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N12V0 CH12  ","V",3,-12.0 V,voltage[ 28],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V0 CH12  ","V",3, 15.0 V,voltage[ 29],100,100,0,5 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2 CH1    ","V",3,  1.2 V,voltage[ 30],100,100,0,10,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V2 CH2    ","V",3,  1.2 V,voltage[ 31],100,100,0,10,0,0,0,hdr2,0,module(),slot());

      displayDcData(0,"supply voltage",hdr,"P3V5 CH12    ","V",3,  3.5 V,voltage[ 32],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P3V5 CH34    ","V",3,  3.5 V,voltage[ 33],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P2V5A        ","V",3,  2.5 V,voltage[ 34],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N1V5 CH12    ","V",3, -1.5 V,voltage[ 35],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N1V5 CH34    ","V",3, -1.5 V,voltage[ 36],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V8RF DDS1  ","V",3,  1.8 V,voltage[ 37],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P1V8RF DDS2  ","V",3,  1.8 V,voltage[ 38],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P5V5         ","V",3,  5.5 V,voltage[ 39],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V5        ","V",3, 15.5 V,voltage[ 40],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P15V5        ","V",3, 15.5 V,voltage[ 41],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"P18V5        ","V",3, 18.5 V,voltage[ 42],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N5V5         ","V",3, -5.5 V,voltage[ 43],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V5 CH12   ","V",3,-15.5 V,voltage[ 44],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V5 CH34   ","V",3,-15.5 V,voltage[ 45],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N12V5        ","V",3,-12.5 V,voltage[ 46],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
      displayDcData(0,"supply voltage",hdr,"N15V5        ","V",3,-15.5 V,voltage[ 47],100,100,0,8 ,0,0,0,hdr2,0,module(),slot());
   }

   return true;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TempSensor : public MultiWaveTest
{
public:
   TempSensor()
      : MultiWaveTest(3, "Temp Sensor") {};

   virtual bool test();
};

static TempSensor TempSensor;

bool TempSensor::test()
{

   hdr=0;
   double temp;

//      enableMWLog(true);

   temp=inst()->getTemperature(sig(),TEMPERATURE_SENSOR_1) ;
   displayDcData(channel(),"Board temp",hdr,"Temp @ CH4 HF DAC","C",1,50.0 ,temp,100,100,00,30.0,0,0,0,hdr2,0,module(),slot());

   temp=inst()->getTemperature(sig(),TEMPERATURE_SENSOR_2) ;
   displayDcData(channel(),"Board temp",hdr,"Temp @ CH1/CH2 FPGA","C",1,40.0 ,temp,100,100,00,30.0,0,0,0,hdr2,0,module(),slot());

   temp=inst()->getTemperature(sig(),TEMPERATURE_SENSOR_3) ;
   displayDcData(channel(),"Board temp",hdr,"Temp @ DC/DC conv","C",1,60.0 ,temp,100,100,00,30.0,0,0,0,hdr2,0,module(),slot());

   temp=inst()->getTemperature(sig(),TEMPERATURE_SENSOR_4) ;
   displayDcData(channel(),"Board temp",hdr,"Temp @CH1 HF DAC","C",1,50.0 ,temp,100,100,00,30.0,0,0,0,hdr2,0,module(),slot());

   return( result() );




}




///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class clearEEPROM : public MultiWaveTest
{
public:
   clearEEPROM() : MultiWaveTest(5000, "EEPROM clear") {};

   virtual bool test();
};

static clearEEPROM clearEEPROM;

bool clearEEPROM::test()
{
//   csc::UINT32 storedData[512*4];
//   csc::UINT32 tmpData[512*4];
   csc::UINT32 eAdr  = 0;
   csc::UINT32 eData = 0;
//   csc::UINT32 eOffset = 0;
   long fails;
 //   char    muehle[4][10]={ "\b\b\\ ", "\b\b| " ,"\b\b/ ","\b\b- "  };




   hdr=0;


   // store new values
   for(eAdr = 0;eAdr < 512*4;eAdr++)
   {
      inst()->eeprom()->writeBufferd(sig(),eAdr,0);
//      wait (10 ms );
   }

   inst()->eeprom()->flushBuffer(sig());

   // compare stored values
   fails=0;
   for(eAdr = 0;eAdr < 512*4;eAdr++)
   {
      inst()->eeprom()->read(sig(),eAdr ,eData);
      if( eData != 0 )
      {
         fails++;
         cout << "EEPROM fail @"<<eAdr << " = " <<fails << endl;
      }
//      cout << muehle[ (eAdr>>4)&3] << flush;

   }

   displayDcData(channel(),"clear EEPROM",hdr,"data = 0","FAIL",0,0 ,fails,0,0,00,1.0,0,0,0,hdr2,0,module(),slot());

   return( result());
   }    

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class readEEPROM : public MultiWaveTest
{
public:
   readEEPROM() : MultiWaveTest(5001, "EEPROM dump") {};

   virtual bool test();
};

static readEEPROM readEEPROM;

bool readEEPROM::test()
{
   csc::UINT32 storedData[512*4];
//   csc::UINT32 tmpData[512*4];
   csc::UINT32 eAdr  = 0;
//   csc::UINT32 eData = 0;
//   csc::UINT32 eOffset = 0;
//   long fails;
   hdr=0;



   for(eAdr = 0;eAdr < 512*4;eAdr++)
   {
      inst()->eeprom()->read(sig(),eAdr ,storedData[eAdr]);
      cout << "EEPROM data @"<<hex<<eAdr << " = " <<storedData[eAdr] << dec<<endl;
   }

   displayDcData(channel(),"read EEPROM",hdr,"data cnt","",0,512*4 ,eAdr,0,0,00,1.0,0,0,0,hdr2,0,module(),slot());

   return( result());
   }    





///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class EEPROMTest : public MultiWaveTest
{
public:
   EEPROMTest() : MultiWaveTest(4, "EEPROM test") {m_seed=1;};

   virtual bool test();
   unsigned int m_seed;
};

static EEPROMTest EEPROMTest;

bool EEPROMTest::test()
{

   hdr = 0;
   long fail=0;
//   int hdr=0,hdr2=0;
   csc::UINT32 storeData[2048*4];

   for(unsigned long i=0; i < 2048;i++)   // store
   {
      inst()->eeprom()->read(sig(),i,storeData[i]);
   }

   bool enableLog = false;
   enableMWLog(enableLog);

   csc::UINT32 adr    = 0;
   csc::UINT32 data   = 0;
   csc::UINT32 offset = 0;


   csc::UINT32 linearCount = 2048;

//   cout << "-- EEPROM linear test --" << endl;
   fail=0;
   for(adr = 0;adr < linearCount;adr++)
   {
      inst()->eeprom()->writeBufferd(sig(),adr + offset,adr + offset); 
   }

   inst()->eeprom()->flushBuffer(sig());

   for(adr = 0;adr < linearCount;adr++)
   {
      inst()->eeprom()->read(sig(),adr + offset,data);
      if( data != ( adr + offset ) ) fail++;

            
//          cout << "adr " << adr + offset << " = " << data << endl;
   }
   
   displayDcData(channel(),"EEPROM test ",hdr,"w/r eeprom linear","fail",0,0 ,fail,0,0,00,1.0,0,0,0,hdr2,0,module(),slot());

   
   
   


//   cout << "-- EEPROM random test --" << endl;

   csc::UINT32	randomCount = 2048;
   csc::UINT32	randomAdr[randomCount];
   fail=0;

   for(csc::UINT32 i = 0;i < randomCount;i++)
   {
      randomAdr[i] = rand_r(&m_seed) & 0x7ff;				// fill with rands
   }

   for(csc::UINT32 i = 0;i < randomCount;i++)
   {
      inst()->eeprom()->writeBufferd(sig(),randomAdr[i],randomAdr[i]);	// write bufferd 
   }

   inst()->eeprom()->flushBuffer(sig());	// to eeprom

   for(csc::UINT32 i = 0;i < randomCount;i++)
   {
      inst()->eeprom()->read(sig(),randomAdr[i],data);					// read back 
      if( data != randomAdr[i] )
	 fail++;
   }
  
   displayDcData(channel(),"EEPROM test ",hdr,"w/r eeprom random","fail",0,0 ,fail,0,0,00,1.0,0,0,0,hdr2,0,module(),slot());

   
    
   // restore
   
   for(unsigned long i=0; i < 2048;i++)   // store
   {
      inst()->eeprom()->writeBufferd(sig(),i,storeData[i]);
   }
   
   inst()->eeprom()->flushBuffer(sig());	// to eeprom


   return( result());



}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class  SRAMTest : public MultiWaveTest
{
public:
   SRAMTest() : MultiWaveTest(10, "SRAM test") { m_seed=1;};

   virtual bool test();
   unsigned int m_seed;
};

static SRAMTest SRAMTest;

bool SRAMTest::test()
{
   long n;
   long memSize=1024*1024;

   double randWave[1024*1024];
   double   *upload;
   const double m15Bit = 0x8000; // 1 << 15
  // const double m23Bit = 0x800000; // 1 << 23
   DspWaveform *uploadDspWave1,*uploadDspWave2;

   hdr = 0;
   // enableMWLog(enableLog);

   for ( n=0;n<memSize; n++)
   {
      randWave[n]= (2.0*rand_r(& m_seed)) /(double)RAND_MAX -1.0;
   }   
   randWave[0]=1.0;
   randWave[1]=-1.0;

  
   DspWaveform *sramRandWave1 = new DspWaveform(memSize ,DspWaveform::wftRRect,"sramRandWave",randWave,NULL);
//   DspWaveform *sramRandWave2 = new DspWaveform(memSize ,DspWaveform::wftRRect,"sramRandWave",randWave,NULL);

   sramRandWave1->writeAwavFile("./sramRandWave.awav");

   CSCMultiWaveArbitraryWave  sramWave1("sramWave1_1M");
   sramWave1.setDspWaveform(sramRandWave1);
   sramWave1.setPath(HIGH_FREQUENCY);

   CSCMultiWaveArbitraryWave  sramWave2("sramWave2_1M");
   sramWave2.setDspWaveform(sramRandWave1);
   sramWave2.setPath(HIGH_FREQUENCY);

  unsigned long maxMemorySize;
  std::vector<CSCMultiWaveMemoryInfo> memoryInformations;

  unsigned long waveLength = 0;
  
   CH_LOOP;

    maxMemorySize  = inst()->memory()->getSizeOfMemory(loopSignal);   // get memorysize for this channel
    displayDcData(mw_chIdx,"SRAM test",hdr,"mem size ","dW",0,1024*1024 ,maxMemorySize,100,0,0,100,0,0,0,hdr2,0,module(),slot());

    inst()->memory()->loadWaveform(loopSignal,&sramWave1);
    inst()->memory()->getMemoryInformations(loopSignal,memoryInformations);

    for(unsigned long i = 0; i < memoryInformations.size(); i++)	// search for wave named ... in memory informations
    {
      CSCMultiWaveMemoryInfo &memInfo   = memoryInformations[i];
     if( memInfo.getName() == "sramWave1_1M" )
      {
      	waveLength = memInfo.getLength();
      	break;
      }
    }
//    displayDcData(mw_chIdx,"SRAM ",hdr,"wave1 size HF 1M","dW",0,1024*512 ,waveLength,0,0,0,0,0,0,0,hdr2,0,module(),slot());


    inst()->memory()->loadWaveform(loopSignal,&sramWave2);
    inst()->memory()->getMemoryInformations(loopSignal,memoryInformations);

    for(unsigned long i = 0; i < memoryInformations.size(); i++)	// search for wave named ... in memory informations
    {
      CSCMultiWaveMemoryInfo &memInfo   = memoryInformations[i];
     if( memInfo.getName() == "sramWave2_1M" )
      {
      	waveLength = memInfo.getLength();
      	break;
      }
    }
//    displayDcData(mw_chIdx,"SRAM ",hdr,"wave2 size HF 1M","dW",0,1024*512 ,waveLength,0,0,0,0,0,0,0,hdr2,0,module(),slot());






   // print Values (for every hunk)
 #if FALSE
    unsigned long usedMemorySize = 0;

   for(unsigned long i = 0; i < memoryInformations.size(); i++)
   {
      CSCMultiWaveMemoryInfo &memInfo = memoryInformations[i];

      std::string hunkName		=	memInfo.getName();
      unsigned long hunkLength 		=	memInfo.getLength();
      unsigned long hunkAddress 	= 	memInfo.getAddress();
      std::string hunkHash		=	memInfo.getHash();
      bool hunkHashSet 			= 	memInfo.isHashSet();

      std::cout      << " Hunk #" <<   setw(3)  << i
		     << " Name = "<<   setw(20) << hunkName
		     << " at $"   <<   setw(5)  <<std::hex << hunkAddress << std::dec
		     << " length = "<< setw(9)  << hunkLength
		     << " hash = $" << hunkHash
		     << " hashSet = " << hunkHashSet
		     << std::endl;

      usedMemorySize += hunkLength;
   }



#endif

//   cout << "Stats for Channel " << mw_chIdx << ": " << usedMemorySize << " words of " << maxMemorySize << " words used (" << maxMemorySize - usedMemorySize << " words free)" << std::endl;





   inst()->memory()->getWaveform(loopSignal,&sramWave1);
   uploadDspWave1 = sramWave1.getDspWaveform();
   upload=uploadDspWave1->getDoubleDataPtr();
   long fails = 0;
   for( n=0;n<memSize;n++)
   {
      if( (fabs( upload[n] - randWave[n]) > (1.0/m15Bit))  )
      {
	 if(fails < 10)
	 {
	    cout << "SRAM fail @" << n << "   down : " <<  randWave[n] << " up : " <<   upload[n] << endl;
	 }
	 fails++;
      }
   }
    displayDcData(mw_chIdx,"SRAM test ",hdr,"w/r wave1 data 1M W","fail",0,0 ,fails,0,0,00,1.0,0,0,0,hdr2,0,module(),slot());



   inst()->memory()->getWaveform(loopSignal,&sramWave2);
   uploadDspWave2 = sramWave2.getDspWaveform();
   upload=uploadDspWave2->getDoubleDataPtr();
   for( n=0;n<memSize;n++)
   {
      if( (fabs( upload[n] - randWave[n]) > (1.0/m15Bit))  )
      {
	 if(fails < 10)
	 {
	    cout << "SRAM fail @" << n << "   down : " <<  randWave[n] << " up : " <<   upload[n] << endl;
	 }
	 fails++;
      }
   }
    displayDcData(mw_chIdx,"SRAM test ",hdr,"w/r wave2 data 1M W","fail",0,0 ,fails,0,0,00,1.0,0,0,0,hdr2,0,module(),slot());




   LOOP_END;
   inst()->memory()->removeWaveform(sig(),&sramWave1);
   inst()->memory()->removeWaveform(sig(),&sramWave2);

   delete uploadDspWave1;
   delete uploadDspWave2;

   delete sramRandWave1;

   return( result());



}



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class PMU_Test : public MultiWaveTest
{
public:   PMU_Test() : MultiWaveTest(7, "PMU test") {};


virtual bool test();
};

static PMU_Test PMU_Test;

bool PMU_Test::test()
{

//   double   pFSvoltage,nFSvoltage, current, pmuMeas;
   double   currRanges[]={25.0 mA , 2.0 mA , 200.0 uA,20 uA,2 uA};
//   long     calMuxReg[]={0x8, 0x9, 0xA,0xB,0xC};
   long  n,mult;
   double   fset,pClamp,nClamp;
//   char logStr[200];
//   double dmmMeasTime, dmmValue;
//   double result=0;
//   char id[501], str[500];
//   int dmmOk;
//   double fgain=1.0,foffset=0.0,mgain=1.0,moffset=0.0;
//   double   res;
   long  signal;
   long failCount=0;
   
   multiwave::cal::sense_t calSense[]={multiwave::cal::CAL_PMU_DAC1_SENSE, multiwave::cal::CAL_PMU_ADC1_SENSE,
				       multiwave::cal::CAL_PMU_DAC2_SENSE, multiwave::cal::CAL_PMU_ADC2_SENSE,
				       multiwave::cal::CAL_PMU_DAC3_SENSE,multiwave::cal::CAL_PMU_ADC3_SENSE, 
				       multiwave::cal::CAL_PMU_DAC4_SENSE, multiwave::cal::CAL_PMU_ADC4_SENSE,
				       multiwave::cal::CAL_OPEN};  

   // disconnect everything
   
 
   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux;

   bool  useDMM=false;
   double dmmVal;
   double min,max,mean;


//   useDMM=isUsbVm();

   if( useDMM)
   {
      char id[500];
//      ViStatus status;
//      double val;

      usbVm()->dmdInit( );
      usbVm()->getMeterID(id);
      cout <<id<<endl;
//     usbVm()->dmdVoltConfig();
      usbVm()->setVoltRng(14 V);
      usbVm()->setNPLC(usb::Volt,10);
      usbVm()->readMeter(dmmVal);

/*
  ViStatus CSC34410AMeter::setVoltRng(double Vrng)
  ViStatus CSC34410AMeter::setVoltRes(double Vres)
  ViStatus CSC34410AMeter::setNPLC(usb::eMode mode, double nplc)
  ViStatus CSC34410AMeter::setWireMode(usb::eWire wire)
  ViStatus CSC34410AMeter::setAutoZero(usb::eAutoZero autoZero)
  ViStatus CSC34410AMeter::confVoltRng(usb::eVrng Vrng,int sample = 1)
  ViStatus CSC34410AMeter::readMeter(double &result)
  ViStatus CSC34410AMeter::getMin(double &Min)
  ViStatus CSC34410AMeter::getAver(double &Aver)
*/

    

//   inst()->connectDMM( module(),slot() , OPEN);
//   inst()->connectCALRes(module(),slot(),MW_ROPEN );
//   inst()->connectCALSense(module(),slot(),CAL_OPEN );



   }




   signal =sig()&0xFF;
   pmu = inst()->pmu();
   mux = inst()->mux();
   mux->connect(sig()  , CAL_BUS , MUX_DISCONNECT);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);

   mult = 100;
   pClamp=15.0 V;
   nClamp = -5.0 V;

   n=0;
   pmu->setVForce(sig(),0 V,15 V);
   pmu->setIForce(sig(),0 mA,currRanges[n] );  // dummy to setup current ranges
   pmu->setForceMode(sig(),VFVM );
   //pmu->setMeasModeV(sig(),15 V);
   pmu->setMultiple(sig(), 100 );
//   pmu->setVClamp(sig(),15, -5) ;
   pmu->setVClampPositive(sig(),15 V) ;
   pmu->setVClampNegative(sig(),- 5 V) ;
   pmu->setVMeasRange(sig(),11,-4);


//////////////////////////////////////////////////////////////////////////////////////////////////////////
   mux->connect(sig()  , GND_SENSE , MUX_INTERN);
   mux->connect(sig()  , PMU_PATH , MUX_SINGLE_P);

   pmu->linkFS(sig(),  true );
   pmu->turnOn(sig());

   double results[8];
   bool cal=false; 
   hdr = 0;
 
   int gain=0;
   int offset = 0;
   double offsetError, rangeError ;
 
 
  
//   inst()->eeprom()->readout(sig(),1000);  // max 1000 ms timeout  
   if( cal)
   {
      int mgain,moff,fgain,foff;
      
      pmu->getMeasGain(sig() , mgain ); 
      pmu->getMeasOffset(sig() , moff ); 

      pmu->getForceGain(sig() , fgain ); 
      pmu->getForceOffset(sig() , foff ); 
     
      
      
      pmu->setMeasGain(sig() , gain ); 
      pmu->setMeasOffset(sig() , offset ); 
 
      pmu->setForceGain(sig() , gain ); 
      pmu->setForceOffset(sig() , offset ); 
   }

   offsetError = 5 mV;
   rangeError  = 0.1;
   fset = -4; 
   pmu->setVForce(sig(),fset,15 V);
   if( useDMM){usbVm()->setVoltRng(5 );}
   wait (10 ms );
   pmu->trigger(sig());
   CH_LOOP;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FV/MV",hdr,"R=15V meas@-4V","V",4,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,hdr2,0,module(),slot());
   if( useDMM){usbVm()->readMeter(dmmVal);}
   LOOP_END;

                               
   fset = 0; 
   pmu->setVForce(sig(),fset,15 V);
   if( useDMM){usbVm()->setVoltRng( 1 );}
   wait (10 ms );
   pmu->trigger(sig());
   CH_LOOP;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FV/MV",hdr,"R=15V meas@ 0V","V",4,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,hdr2,0,module(),slot());
   if( useDMM){usbVm()->readMeter(dmmVal);}
   LOOP_END;

   fset = 5; 
   if( useDMM){usbVm()->setVoltRng( 6 );}
   pmu->setVForce(sig(),fset,15 V);
   wait (10 ms );
   pmu->trigger(sig());
   CH_LOOP;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FV/MV",hdr,"R=15V meas@ 5V","V",4,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,hdr2,0,module(),slot());
   if( useDMM){usbVm()->readMeter(dmmVal);}
   LOOP_END;

   fset = 10; 
   if( useDMM){usbVm()->setVoltRng(11 );}
   pmu->setVForce(sig(),fset,15 V);
   wait (10 ms );
   pmu->trigger(sig());
   CH_LOOP;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FV/MV",hdr,"R=15V meas@10V","V",4,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,hdr2,0,module(),slot());
   if( useDMM){usbVm()->readMeter(dmmVal);}
   LOOP_END;

   fset = 14; 
   if( useDMM){usbVm()->setVoltRng(15);}
   pmu->setVForce(sig(),fset,15 V);
   wait (10 ms );
   pmu->trigger(sig());
   CH_LOOP;
   pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FV/MV",hdr,"R=15V meas@14V","V",4,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,hdr2,0,module(),slot());
   if( useDMM){usbVm()->readMeter(dmmVal);}
   LOOP_END;
          
   if( cal)
   {
      pmu->writeCalDataToEeprom(sig());
   }
   
          
   //////////////////////////////////////////////////////////////////////////////////////////////////////////        
   hdr = 0;
  
    
// return(-1);   
    
   pmu->setIForce(sig(),0 mA,25 mA );  // dummy to setup current ranges
   pmu->setForceMode(sig(),IFIM );
   pmu->setMultiple(sig(), 100 );
   pmu->setVClampPositive(sig(),15 V) ;   
   pmu->setVClampNegative(sig(),- 5 V) ;   
   
   CH_LOOP;
   mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
   mux->connect(loopSignal  , CAL_BUS , MUX_SINGLE_P);

   inst()->connectCALSense(module(),slot(), calSense[mw_chIdx]); // ????

   ////////////////////////  25 mA range - 200R //////////////////////////////////////// 

   offsetError = 10 uA;

   inst()->connectCALRes(module(),slot(),multiwave::cal::R500R);
   pmu->turnOn(loopSignal);  

   fset = 20 mA;
   pmu->setIForce(loopSignal,fset,25 mA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=25 mA meas@  20mA","mA",4,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,hdr2,0,module(),slot());
  
   fset = 0 mA;
   pmu->setIForce(sig(),fset,25 mA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=25 mA meas@   0mA","mA",4,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,hdr2,0,module(),slot());
          
   fset = -8 mA;
   pmu->setIForce(sig(),fset,25 mA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=25 mA meas@ -8mA","mA",4,fset,results[mw_chIdx],100,100,offsetError,rangeError,0,0,0,hdr2,0,module(),slot());

        
   pmu->setIForce(sig(),0,25 mA );  // dummy to setup current ranges
   pmu->turnOff(loopSignal);  
  
   
   ////////////////////////  2 mA range - 5k //////////////////////////////////////// 
   inst()->connectCALRes(module(),slot(),multiwave::cal::R5k);
   pmu->turnOn(loopSignal);  

   fset = 2 mA;
   pmu->setIForce(loopSignal,fset,2 mA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=2 mA meas@  2mA","mA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());
  
   fset = 0 mA;
   pmu->setIForce(sig(),fset,2 mA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=2 mA meas@   0mA","mA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());
          
   fset = -0.4 mA;
   pmu->setIForce(sig(),fset,2 mA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=2 mA meas@ -0.4mA","mA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());

        
   pmu->setIForce(sig(),0,2 mA );  // dummy to setup current ranges
   pmu->turnOff(loopSignal);  
   
   
   ////////////////////////  200 uA range - 50k //////////////////////////////////////// 
   inst()->connectCALRes(module(),slot(),multiwave::cal::R50k);
   pmu->turnOn(loopSignal);  

   fset = 200 uA;
   pmu->setIForce(loopSignal,fset,200 uA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=200 uA meas@  200uA","uA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());
  
   fset = 0 mA;
   pmu->setIForce(sig(),fset,200 uA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=200uA meas@   0uA","uA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());
          
   fset = -0.04 mA;
   pmu->setIForce(sig(),fset,200 uA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=200 uA meas@ -40uA","uA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());

        
   pmu->setIForce(sig(),0,200 uA );  // dummy to setup current ranges
   pmu->turnOff(loopSignal);  
   
   ////////////////////////  20 uA range - 500k //////////////////////////////////////// 
   inst()->connectCALRes(module(),slot(),multiwave::cal::R500k);
   pmu->turnOn(loopSignal);  

   fset = 20 uA;
   pmu->setIForce(loopSignal,fset,20 uA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=20 uA meas@  20uA","uA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());
  
   fset = 0 mA;
   pmu->setIForce(sig(),fset,20 uA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=20uA meas@   0uA","uA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());
          
   fset = -4 uA;
   pmu->setIForce(sig(),fset,20 uA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=20 uA meas@ -4uA","uA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());

        
   pmu->setIForce(sig(),0,20 uA );  // dummy to setup current ranges
   pmu->turnOff(loopSignal);  
   
   
   ////////////////////////  2 uA range - 1M //////////////////////////////////////// 
   inst()->connectCALRes(module(),slot(),multiwave::cal::R1M);
   pmu->turnOn(loopSignal);  

   fset = 2 uA;
   pmu->setIForce(loopSignal,fset,2 uA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=2 uA meas@  2uA","uA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());
  
   fset = 0 mA;
   pmu->setIForce(sig(),fset,2 uA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=2uA meas@   0uA","uA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());
          
   fset = -2 uA;
   pmu->setIForce(sig(),fset,2 uA );  // dummy to setup current ranges
   wait (10 ms );
   pmu->trigger(sig());
   pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
   failCount+= displayDcData(mw_chIdx,"PMU FI/MI",hdr,"R=2 uA meas@ -2uA","uA",4,fset,results[mw_chIdx],100,100,2 uA,0,0,0,0,hdr2,0,module(),slot());

        
   pmu->setIForce(sig(),0,200 uA );  // dummy to setup current ranges
   pmu->turnOff(loopSignal);  
   
   
   
   
   
   ////////////////////////  disconnect //////////////////////////////////////// 
   
   inst()->connectCALSense(module(),slot(), multiwave::cal::CAL_OPEN); // ????
   inst()->connectCALRes(module(),slot(),multiwave::cal::ROPEN);
   mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
   mux->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);
        
   LOOP_END;
   ////////////////////////  disconnect //////////////////////////////////////// 
          
          
   hdr = 0;
         
   CH_LOOP;
  
   inst()->connectCALSense(module(),slot(), calSense[mw_chIdx]); 
   inst()->connectCALRes(module(),slot(),multiwave::cal::R1M);
   mux->connect(loopSignal  , PMU_PATH , MUX_LOOP_BACK_P);
   mux->connect(loopSignal  , CAL_BUS , MUX_SINGLE_P);
      
   pmu->setForceMode(loopSignal,IFIM );
   pmu->setIForce(loopSignal,0,2 uA );   
   pmu->setMultiple(loopSignal, 1 );
   pmu->turnOn(loopSignal);  

   fset = 2 uA; 
   pmu->setIForce(loopSignal,fset,2 uA );  // dummy to setup current ranges
   wait (10 ms );
    
   min=1E20;
   max=-1E20;
   mean =0;      
          
   for( n=0;n<200;n++)
   {
      pmu->trigger(loopSignal);
      pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
        
      mean +=results[mw_chIdx];
      if( max < results[mw_chIdx])  max = results[mw_chIdx];
      if( min > results[mw_chIdx])  min = results[mw_chIdx];
   }
   mean /=200.0;
    
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"IFIM 200      mean","uA",4,0.00 ,mean    ,100,100,10 uA,0,0,0,0,hdr2,0,module(),slot());
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"IFIM 200 max delta","nA",4,0.00 ,max-mean,100,100,10 nA,0,0,0,0,hdr2,0,module(),slot());
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"IFIM 200 min delta","nA",4,0.00 ,mean-min,100,100,10 nA,0,0,0,0,hdr2,0,module(),slot());
     
   pmu->turnOff(loopSignal);  
 
             
   //////////////////////////////////// V-meas stability IFVM mode  ///////////////////////////////////////////////////        
   pmu->setForceMode(loopSignal,IFVM );
   pmu->setVMeasRange(loopSignal,11,-4);
   pmu->setMultiple(loopSignal, 1 );
   pmu->turnOn(loopSignal);  
   wait (10 ms );

     
   min=1E20;
   max=-1E20;
   mean =0;      
          
   for( n=0;n<200;n++)
   {
      pmu->trigger(loopSignal);
      pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
        
      mean +=results[mw_chIdx];
      if( max < results[mw_chIdx])  max = results[mw_chIdx];
      if( min > results[mw_chIdx])  min = results[mw_chIdx];
   }
   mean /=200.0;
    
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"IFVM 200      mean", "V",4,0.00 ,mean    ,100,100,10  V,0,0,0,0,hdr2,0,module(),slot());
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"IFVM 200 max delta","mV",4,0.00 ,max-mean,100,100,10 mV,0,0,0,0,hdr2,0,module(),slot());
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"IFVM 200 min delta","mV",4,0.00 ,mean-min,100,100,10 mV,0,0,0,0,hdr2,0,module(),slot());
       
   pmu->turnOff(loopSignal);  

 

          
   //////////////////////////////////// I-meas stability  FVMI mode ///////////////////////////////////////////////////        
    
   pmu->setForceMode(loopSignal,VFIM );
   pmu->setVForce(loopSignal,0,14 V );       // dummy to setup current ranges
   pmu->setIForce(loopSignal,0 uA,2 uA );    // dummy to setup current ranges
   pmu->setMultiple(loopSignal, 1 );

   pmu->turnOn(loopSignal);  
   wait (1 ms );
   pmu->setVForce(loopSignal,2,14 V );       // dummy to setup current ranges
 
   wait (10 ms );
    
   min=1E20;
   max=-1E20;
   mean =0;      
          
   for( n=0;n<200;n++)
   {
      pmu->trigger(loopSignal);
      pmu->getMeasValueI(loopSignal,results[mw_chIdx]);
        
      mean +=results[mw_chIdx];
      if( max < results[mw_chIdx])  max = results[mw_chIdx];
      if( min > results[mw_chIdx])  min = results[mw_chIdx];
   }
   mean /=200.0;
    
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"VFIM 200      mean","uA",4,0.00 ,mean    ,100,100,10 uA,0,0,0,0,hdr2,0,module(),slot());
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"VFIM 200 max delta","nA",4,0.00 ,max-mean,100,100,10 nA,0,0,0,0,hdr2,0,module(),slot());
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"VFIM 200 min delta","nA",4,0.00 ,mean-min,100,100,10 nA,0,0,0,0,hdr2,0,module(),slot());
       
   pmu->turnOff(loopSignal);  
  
    
    
   //////////////////////////////////// V-meas stability  VFVM mode ///////////////////////////////////////////////////        
    
   pmu->setForceMode(loopSignal,VFVM );
   pmu->setVForce(loopSignal,0,14 V );       // dummy to setup current ranges
   pmu->setIForce(loopSignal,0 uA,2 uA );    // dummy to setup current ranges
   pmu->setMultiple(loopSignal, 1 );

   pmu->turnOn(loopSignal);  
   wait (1 ms );
   pmu->setVForce(loopSignal,1.9,14 V );       // dummy to setup current ranges
 
   wait (10 ms );
    
   min=1E20;
   max=-1E20;
   mean =0;      
          
   for( n=0;n<200;n++)
   {
      pmu->trigger(loopSignal);
      pmu->getMeasValueV(loopSignal,results[mw_chIdx]);
        
      mean +=results[mw_chIdx];
      if( max < results[mw_chIdx])  max = results[mw_chIdx];
      if( min > results[mw_chIdx])  min = results[mw_chIdx];
   }
   mean /=200.0;
    
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"VFVM 200      mean"," V",4,0.00 ,mean    ,100,100,10  V,0,0,0,0,hdr2,0,module(),slot());
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"VFVM 200 max delta","mV",4,0.00 ,max-mean,100,100,10 mV,0,0,0,0,hdr2,0,module(),slot());
   failCount+= displayDcData(mw_chIdx,"meas stability",hdr,"VFVM 200 min delta","mV",4,0.00 ,mean-min,100,100,10 mV,0,0,0,0,hdr2,0,module(),slot());
       
   pmu->turnOff(loopSignal);  

    

      
                   
   inst()->connectCALSense(module(),slot(), cal::CAL_OPEN); // ????
   inst()->connectCALRes(module(),slot(),cal::ROPEN);
   mux->connect(sig()  , PMU_PATH , MUX_DISCONNECT);
   mux->connect(loopSignal  , CAL_BUS , MUX_DISCONNECT);

   LOOP_END




      return( result() );
      }










///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


class lockTest : public MultiWaveTest
{
public:
   lockTest() : MultiWaveTest(80, "Clock locking test") {};

   virtual bool test();
};

static lockTest lockTest;



bool lockTest::test()
{
#if 0
   
   long mgtMult=4;
   csc::UINT32	boardVers = inst()->getBoardVersion(sig());

   csc::UINT32 awgSignal = sig();                                 // C G C G C G C G
   csc::UINT32 acpSignal = ((sig() & 0xff) << 1) | (sig() & ~0xff); // C G C G C G C G

   awgSignal = ( sig()&0xFF000000 )  | (sig() & 0x55 );
   acpSignal = ( sig()&0xFF000000 )  | (sig() & 0xAA );
   
   hdr=0;


      
   channelAlarmBits_t   alarmBits,alarmBitsGetStored,alarmBitsGetCurrent ;
     
   alarmBits.set(CLAMP_4P);
   alarmBits.set(CLAMP_4N);
   alarmBits.set(CLAMP_11P);
   alarmBits.set(CLAMP_11N);
   alarmBits.set(CLAMP_15P);
   alarmBits.set(CLAMP_15N);
   alarmBits.set(RAM_CLK_LSYNC);
   alarmBits.set(DDS_LSYNC);
   alarmBits.set(ADC_CLK_LSYNC);
   alarmBits.set(DAC_CLK_LSYNC);
   alarmBits.set(TRIGGER_STATUS_0);
   alarmBits.set(TRIGGER_STATUS_1);
   alarmBits.set(DATA_STATUS_0);
   alarmBits.set(DATA_STATUS_1);
   alarmBits.set(DAC_CLK_INT_LSYNC);
   
   // enable
   
   inst()->alarm()->clear(sig(),alarmBits);
   inst()->alarm()->enableStored(sig(),alarmBits);
   

   //
   
   inst()->alarm()->getStored(sig(),alarmBitsGetStored);
   
   /*if(alarmBits[DAC_CLK_INT_LSYNC])
     {
     }
   */
   
//   cout << CSCMultiWaveTypeAlarm::alarmBitsToString(alarmBitsGetStored) << endl;
   

   double frequ, frequMult;
   double maxFrequ, minFrequ, midFrequ;
   double    dfreq;
   string maxStr, minStr;
   double adcRamClk;
 
///////////////////////////////////////////////////////////////////////////////////
/////                         DDS lock test                       //////////////////////
///////////////////////////////////////////////////////////////////////////////////
 
      csc::UINT32 ch1Signal = (sig() & 0xff000000 ) |  0x1;
      csc::UINT32 ch2Signal = (sig() & 0xff000000 ) | 0x80;
 
      if( boardVers >=4)
      {
	 minFrequ = 350E6;
	 maxFrequ =390E6;
	 maxStr="390 MHz";
	 minStr="350 MHz";
	 frequMult = 10.0;
	 mgtMult = 10;
	 adcRamClk=175E6;
      }
      else if( boardVers >=2)
      {
	 minFrequ = 350E6;
	 maxFrequ =390E6;
	 maxStr="390 MHz";
	 minStr="350 MHz";
	 frequMult = 10.0;
	 mgtMult = 10;
	 adcRamClk=150E6;
      }
      else
      {
	 minFrequ = 500E6;
	 maxFrequ = 640E6;
	 maxStr="620 MHz";
	 minStr="540 MHz";
	 frequMult = 16.0;
	 mgtMult = 4;
	 adcRamClk=150E6;
      }

      dfreq = ( maxFrequ - minFrequ );
      frequ = minFrequ;
      midFrequ = 0.5*( maxFrequ + minFrequ );
         
      //------------------------------------------------------------------------------------      
      //--------------------------------- DDS setup ----------------------------------------
      //------------------------------------------------------------------------------------  

      inst()->dds()->powerUpRefClock(sig(),CLOCK_1,true);
      inst()->dds()->setRefFrequency(sig(),CLOCK_1,midFrequ);

      inst()->dds()->powerUpRefClock(sig(),CLOCK_2,true);
      inst()->dds()->setRefFrequency(sig(),CLOCK_2,midFrequ);


      //------------------------------------------------------------------------------------      
      //--------------------------------- check DDS1 lock range   ---------------------------
      //------------------------------------------------------------------------------------  
  
 
      // check max lock
      inst()->dds()->setRefFrequency(ch1Signal,CLOCK_1,maxFrequ);
      CSCUtilImpl::DMD_wait ( 100 ms );  
      inst()->alarm()->getCurrent(ch1Signal,alarmBitsGetCurrent);
      displayDcData(0,"DDS lock test ",hdr,"DDS1 lock err @"+ maxStr,"MHz",0, 0 ,alarmBitsGetCurrent[DDS_LSYNC],0,0,0,20 ,0,0,0,hdr2,0,module(),slot());
 
      inst()->dds()->setRefFrequency(ch1Signal,CLOCK_1,minFrequ);
      CSCUtilImpl::DMD_wait ( 100 ms );  
      inst()->alarm()->getCurrent(ch1Signal,alarmBitsGetCurrent);
      displayDcData(0,"DDS lock test ",hdr,"DDS1 lock err @"+minStr,"MHz",0, 0 ,alarmBitsGetCurrent[DDS_LSYNC],0,0,0,20 ,0,0,0,hdr2,0,module(),slot());
 
    
    
      frequ = maxFrequ; 
      dfreq = ( 40E6* frequMult - maxFrequ );
 
      // search upper lock frequency 
      while ( dfreq > 0.1E6 )
      {
    
	 inst()->dds()->setRefFrequency(ch1Signal,CLOCK_1,frequ);
	 CSCUtilImpl::DMD_wait ( 100 ms );  
	 inst()->alarm()->getCurrent(ch1Signal,alarmBitsGetCurrent);

	 dfreq =     dfreq/2.0;

	 if ( alarmBitsGetCurrent[DDS_LSYNC] )
	    frequ -= dfreq;
	 else
	    frequ += dfreq;
      }
      inst()->dds()->setRefFrequency(ch1Signal,CLOCK_1,midFrequ);
      displayDcData(0,"DDS lock test ",hdr,"DDS1 lock max frequ","MHz",2, maxFrequ ,frequ,100,0,0,20 ,0,0,0,hdr2,0,module(),slot());


  
      frequ = minFrequ; 
      dfreq = ( midFrequ - minFrequ);
 
      // search upper lock frequency 
      while ( dfreq > 0.1E6 )
      {
	 inst()->dds()->setRefFrequency(ch1Signal,CLOCK_1,frequ);
	 CSCUtilImpl::DMD_wait ( 100 ms );  
	 inst()->alarm()->getCurrent(ch1Signal,alarmBitsGetCurrent);

	 dfreq =     dfreq/2.0;

	 if ( alarmBitsGetCurrent[DDS_LSYNC] )
	    frequ += dfreq;
	 else
	    frequ -= dfreq;
      }
      inst()->dds()->setRefFrequency(ch1Signal,CLOCK_1,midFrequ);
      displayDcData(0,"DDS lock test ",hdr,"DDS1 lock min frequ","MHz",2, minFrequ ,frequ,0,100,0,20 ,0,0,0,hdr2,0,module(),slot());
  
  
      //------------------------------------------------------------------------------------      
      //--------------------------------- check DDS2 lock range   ---------------------------
      //------------------------------------------------------------------------------------  
  
 
      // check max lock
      inst()->dds()->setRefFrequency(ch2Signal,CLOCK_2,maxFrequ);
      CSCUtilImpl::DMD_wait ( 100 ms );  
      inst()->alarm()->getCurrent(ch2Signal,alarmBitsGetCurrent);
      displayDcData(3,"DDS lock test ",hdr,"DDS2 lock err @"+ maxStr,"MHz",0, 0 ,alarmBitsGetCurrent[DDS_LSYNC],0,0,0,20 ,0,0,0,hdr2,0,module(),slot());
 
      inst()->dds()->setRefFrequency(ch2Signal,CLOCK_2,minFrequ);
      CSCUtilImpl::DMD_wait ( 100 ms );  
      inst()->alarm()->getCurrent(ch2Signal,alarmBitsGetCurrent);
      displayDcData(3,"DDS lock test ",hdr,"DDS1 lock err @"+minStr,"MHz",0, 0 ,alarmBitsGetCurrent[DDS_LSYNC],0,0,0,20 ,0,0,0,hdr2,0,module(),slot());
 
    
    
      frequ = maxFrequ; 
      dfreq = ( 40E6* frequMult - maxFrequ );
 
      // search upper lock frequency 
      while ( dfreq > 0.1E6 )
      {
    
	 inst()->dds()->setRefFrequency(ch2Signal,CLOCK_2,frequ);
	 CSCUtilImpl::DMD_wait ( 100 ms );  
	 inst()->alarm()->getCurrent(ch2Signal,alarmBitsGetCurrent);

	 dfreq =     dfreq/2.0;

	 if ( alarmBitsGetCurrent[DDS_LSYNC] )
	    frequ -= dfreq;
	 else
	    frequ += dfreq;
      }
      inst()->dds()->setRefFrequency(ch2Signal,CLOCK_2,midFrequ);
      displayDcData(3,"DDS lock test ",hdr,"DDS2 lock max frequ","MHz",2, maxFrequ ,frequ,100,0,0,20 ,0,0,0,hdr2,0,module(),slot());


  
      frequ = minFrequ; 
      dfreq = ( midFrequ - minFrequ);
 
      // search upper lock frequency 
      while ( dfreq > 0.1E6 )
      {
	 inst()->dds()->setRefFrequency(ch2Signal,CLOCK_2,frequ);
	 CSCUtilImpl::DMD_wait ( 100 ms );  
	 inst()->alarm()->getCurrent(ch2Signal,alarmBitsGetCurrent);

	 dfreq =     dfreq/2.0;

	 if ( alarmBitsGetCurrent[DDS_LSYNC] )
	    frequ += dfreq;
	 else
	    frequ -= dfreq;
      }
      inst()->dds()->setRefFrequency(ch2Signal,CLOCK_2,midFrequ);
      displayDcData(3,"DDS lock test ",hdr,"DDS2 lock min frequ","MHz",2, minFrequ ,frequ,0,100,0,20 ,0,0,0,hdr2,0,module(),slot());
 
  
 
 
///////////////////////////////////////////////////////////////////////////////////
/////                         MGT test                       //////////////////////
///////////////////////////////////////////////////////////////////////////////////
	 double dacFrequ, dacParFrequ, dacRamFrequ;
	 double measWindow;
   
	 hdr=0;
	 measWindow = 0.1;  // 0.1 s 
   
	 inst()->setMeasDacClk(awgSignal,measWindow );
	 inst()->setMeasDacParClk(awgSignal,measWindow );
	 inst()->memory()->setMeasRamDataClk(awgSignal,measWindow );

	 inst()->setMeasAdcClk(acpSignal,measWindow );
	 inst()->setMeasAdcParClk(acpSignal,measWindow );
	 inst()->memory()->setMeasRamDataClk(acpSignal,measWindow );


	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,midFrequ);
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,maxFrequ);
	 inst()->awg()->clock()->setClockDivider(sig(),CLOCK_1,50 );    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->awg()->clock()->setClockEnable(sig(),true);  		

	 CSCUtilImpl::DMD_wait ( measWindow*2 );  

	 AWG_LOOP
	    inst()->measDacParClk(loopSignal,dacParFrequ );
	 displayDcData(mw_chIdx,"PCLK @"+maxStr,hdr,"DAC clk      @DDS1="+maxStr,"MHz",6, maxFrequ*mgtMult /32.0  ,(double)dacParFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END
 
	    ACP_LOOP( sig())
	    inst()->measAdcParClk(loopSignal,dacParFrequ );
	 displayDcData(mw_chIdx,"PCLK @"+maxStr,hdr,"ADC clk      @DDS1="+maxStr,"MHz",6, maxFrequ*mgtMult /32.0  ,(double)dacParFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END
   
	    hdr=0;
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,minFrequ);

	 CSCUtilImpl::DMD_wait ( measWindow*2 );  

	 AWG_LOOP
	    inst()->measDacParClk(loopSignal,dacParFrequ );
	 displayDcData(mw_chIdx,"PCLK @"+minStr,hdr,"DAC clk      @DDS1="+minStr,"MHz",6, minFrequ*mgtMult /32.0  ,(double)dacParFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END
 
   
	 ACP_LOOP( sig())
	 inst()->measAdcParClk(loopSignal,dacParFrequ );
	 displayDcData(mw_chIdx,"PCLK @"+minStr,hdr,"ADC clk      @DDS1="+minStr,"MHz",6, minFrequ*mgtMult /32.0  ,(double)dacParFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END
  
   

   
///////////////////////////////////////////////////////////////////////////////////
/////                         RAM clock                      //////////////////////
///////////////////////////////////////////////////////////////////////////////////

	 hdr=0;

	 inst()->awg()->clock()->setClockDivider(sig(),CLOCK_1,50);    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->awg()->clock()->setClockEnable(sig(),true);

	 CSCUtilImpl::DMD_wait ( measWindow*2 );

	 AWG_LOOP
	 inst()->memory()->measRamDataClk(loopSignal,dacRamFrequ );
	 displayDcData(mw_chIdx,"SRAM clock",hdr,"DAC Ram frequ       ","MHz",6, 225.0 MHz ,(double)dacRamFrequ/measWindow,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END

	 ACP_LOOP( sig())
	 inst()->memory()->measRamDataClk(loopSignal,dacRamFrequ );
	 displayDcData(mw_chIdx,"SRAM clock",hdr,"ADC Ram frequ       ","MHz",6, 150.0 MHz ,(double)dacRamFrequ/measWindow,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END


         

///////////////////////////////////////////////////////////////////////////////////
/////                         DAC clock   DDS1=maxclock      //////////////////////
///////////////////////////////////////////////////////////////////////////////////
   
         
	    hdr=0;

	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,midFrequ);
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,maxFrequ);
	 inst()->clock()->setClockDivider(sig(),CLOCK_1,50);    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->clock()->setClockEnable(sig(),true);  		
  
	 CSCUtilImpl::DMD_wait ( measWindow*2 );  
   
	 AWG_LOOP
	    inst()->measDacClk(loopSignal,dacFrequ );
	 displayDcData(mw_chIdx,"CLK @"+maxStr,hdr,"DAC clk      @DDS1="+maxStr,"MHz",6, maxFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END

	    ACP_LOOP( sig())
	    inst()->measAdcClk(loopSignal,dacFrequ );
	 displayDcData(mw_chIdx,"ADC @"+maxStr,hdr,"ADC clk      @DDS1="+maxStr,"MHz",6, maxFrequ*mgtMult /50.0     ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END
  
         
         
	    ///////////////////////////////////////////////////////////////////////////////////
/////                         DAC clock   DDS2=maxclock      //////////////////////
///////////////////////////////////////////////////////////////////////////////////
    
	    inst()->dds()->setRefFrequency(sig(),CLOCK_2,maxFrequ);
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,midFrequ);
	 inst()->clock()->setClockDivider(sig(),CLOCK_2,50);    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->clock()->setClockEnable(sig(),true);  		
         
	 CSCUtilImpl::DMD_wait ( measWindow*2 );  
   
	 AWG_LOOP
	    inst()->measDacClk(loopSignal,dacFrequ );
	 displayDcData(mw_chIdx,"DAC @"+maxStr,hdr,"DAC clk      @DDS2="+maxStr,"MHz",6, maxFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END
        
	    ACP_LOOP( sig())
	    inst()->measAdcClk(loopSignal,dacFrequ );
	 displayDcData(mw_chIdx,"ADC @"+maxStr,hdr,"ADC clk      @DDS2="+maxStr,"MHz",6, maxFrequ*mgtMult /50.0     ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END

         
           
         
///////////////////////////////////////////////////////////////////////////////////
/////                         DAC clock   DDS1=minclock      //////////////////////
///////////////////////////////////////////////////////////////////////////////////
    
	    hdr=0;
	 inst()->dds()->setRefFrequency(sig(),CLOCK_1,minFrequ);
	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,midFrequ);
	 inst()->clock()->setClockDivider(sig(),CLOCK_1,50);    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->clock()->setClockEnable(sig(),true);  		

	 CSCUtilImpl::DMD_wait ( measWindow*2 );  
   
	 AWG_LOOP
	    inst()->measDacClk(loopSignal,dacFrequ );
	 displayDcData(mw_chIdx,"CLK @"+minStr,hdr,"DAC clk      @DDS1="+minStr,"MHz",6, minFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END
   
	    ACP_LOOP( sig())
	    inst()->measAdcClk(loopSignal,dacFrequ );
	 displayDcData(mw_chIdx,"ADC @"+minStr,hdr,"ADC clk      @DDS1="+minStr,"MHz",6, minFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END
 

///////////////////////////////////////////////////////////////////////////////////
/////                         DAC clock   DDS2=minclock      //////////////////////
///////////////////////////////////////////////////////////////////////////////////
    
	    inst()->dds()->setRefFrequency(sig(),CLOCK_1,midFrequ);
	 inst()->dds()->setRefFrequency(sig(),CLOCK_2,minFrequ);
	 inst()->clock()->setClockDivider(sig(),CLOCK_2,50);    ////   527 MHz *4 = 2.108 GB  / 20 = 105.4 MHz Fs  
	 inst()->clock()->setClockEnable(sig(),true);  		
  	 CSCUtilImpl::DMD_wait ( measWindow*2 );  
      

	 AWG_LOOP
	    inst()->measDacClk(loopSignal,dacFrequ );
	 displayDcData(mw_chIdx,"DAC @"+minStr,hdr,"DAC clk      @DDS2="+minStr,"MHz",6, minFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());

	 LOOP_END
   
	    ACP_LOOP( sig())
	    inst()->measAdcClk(loopSignal,dacFrequ );
	 displayDcData(mw_chIdx,"ADC @"+minStr,hdr,"ADC clk      @DDS2="+minStr,"MHz",6, minFrequ*mgtMult /50.0  ,(double)dacFrequ/measWindow   ,100,100,0,0.001 ,0,0,0,hdr2,0,module(),slot());
	 LOOP_END
          
#endif

	    return( result() );

}




















///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

class pciIfboardInfo : public MultiWaveTest
{
public:
   pciIfboardInfo()
      : MultiWaveTest(13, "PCI_IF version") {};

   virtual bool test();
};

static pciIfboardInfo pciIfboardInfo;


//  ***************************************************************************
//  test basic current with different current ranges
//  test all ranges with 0V, -FS , +FS
//
//  ***************************************************************************
// testStart
bool pciIfboardInfo::test()
{
//   long n;
   csc::UINT32 data;
   long  address, addOffset=0;
//   long  chAdrOffset[]={0x40000,0x48000,0x50000,0x500};

   int flag1=0,flag2=1;


// PCB version
   address		= 0x30;
   inst()->readReg(module(),slot(),address,data,0.0);
   data &=0xF;
//   failCnt +=       dLog(    data  ,  0, 10,  "ver","PCB version");
   displayRegData( channel(),"PCI IF FPGA",flag1,"PCB version","ver",-4,data,100,0,flag2,0,module(),slot());

   if(data >=3 )addOffset=0x1000;

   address		= 0x34+addOffset;
        
   inst()->writeReg(module(),slot(),    address,   0   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=  hLog(    data  ,  0, 10,  "ver","Revision");
   displayRegData( channel(),"PCI IF FPGA",flag1,"revision","ver",-4,data>>8,0xFFFF,0,flag2,0,module(),slot());
   displayRegData( channel(),"PCI IF FPGA",flag1,"version ","ver",-4,data&0xFF,0xFFFF,0,flag2,0,module(),slot());


   inst()->writeReg(module(),slot(),     address,   1   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=  hLog(    data  ,  0, 0xFFFF,  "ver","build no");
   displayRegData( channel(),"PCI IF FPGA",flag1,"build no","no",-4,data,0xFFFF,0,flag2,0,module(),slot());
  
   inst()->writeReg(module(),slot(),     address,   2   ,0.00010 ) ;
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","svn version no");
   displayRegData( channel(),"PCI IF FPGA",flag1,"svn version no","no",-4,data&0x7FFF,0xFFFF,00,flag2,0,module(),slot());
  
   inst()->writeReg(module(),slot(),     address,   3   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","svn version year");
   displayRegData( channel(),"PCI IF FPGA",flag1,"svn version year","no",-4,data,0xFFFF,00,flag2,0,module(),slot());
 
   inst()->writeReg(module(),slot(),     address,   4   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","svn version date");
   displayRegData( channel(),"PCI IF FPGA",flag1,"svn version date","no",-4,data,0xFFFF,00,flag2,0,module(),slot());

   inst()->writeReg(module(),slot(),     address,   5   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","svn version time");
   displayRegData( channel(),"PCI IF FPGA",flag1,"svn version time","no",-4,data,0xFFFF,00,flag2,0,module(),slot());

   inst()->writeReg(module(),slot(),     address,   6   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","build version year");
   displayRegData( channel(),"PCI IF FPGA",flag1,"build version year","no",-4,data,0xFFFF,00,flag2,0,module(),slot());

   inst()->writeReg(module(),slot(),     address,   7   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","build version date");
   displayRegData( channel(),"PCI IF FPGA",flag1,"build version date","no",-4,data,0xFFFF,00,flag2,0,module(),slot());
   
   inst()->writeReg(module(),slot(),     address,   8   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt += hLog(    data  ,  0, 0xFFFF,  "ver","build version time");
   displayRegData( channel(),"PCI IF FPGA",flag1,"build version time","no",-4,data,0xFFFF,00,flag2,0,module(),slot());

   return( result());
}




class channelFPGAver : public MultiWaveTest
{
public:
   channelFPGAver()
      : MultiWaveTest(14, "CH_IF version") {};

   virtual bool test();
};

static channelFPGAver channelFPGAver;


//  ***************************************************************************
//  test basic current with different current ranges
//  test all ranges with 0V, -FS , +FS
//
//  ***************************************************************************
// testStart
bool channelFPGAver::test()
{
//   long failCnt = 0,n;
   csc::UINT32 data;
   long  address;
   long  chAdrOffset[]={0x40000,0x48000,0x50000,0x58000};
   

   int flag1=0,flag2=1;
  
 

           
   address		= chAdrOffset[channel()] +0x34;	
       
   inst()->writeReg(module(),slot(),    address,   0   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=  hLog(    data  ,  0, 10,  "ver","Revision");
   displayRegData( channel()+1,"ch FPGA ",flag1,"revision","VER",-4,data>>8,0xFFFF,00,flag2,0,module(),slot());
   displayRegData( channel()+1,"ch FPGA ",flag1,"version","VER",-4,data&0xFF,0xFFFF,00,flag2,0,module(),slot());


   

   inst()->writeReg(module(),slot(),     address,   1   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=  hLog(    data  ,  0, 0xFFFF,  "ver","build no");
   displayRegData( channel()+1,"ch FPGA ",flag1,"build no","",-4,data&0x7FFF,0xFFFF,00,flag2,0,module(),slot());
  
   inst()->writeReg(module(),slot(),     address,   2   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","svn version no");
   displayRegData( channel()+1,"ch FPGA ",flag1,"svn version no","",-4,data,0xFFFF,00,flag2,0,module(),slot());
  
   inst()->writeReg(module(),slot(),     address,   3   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","svn version year");
   displayRegData( channel()+1,"ch FPGA ",flag1,"svn version year","",-4,data,0xFFFF,00,flag2,0,module(),slot());
 
   inst()->writeReg(module(),slot(),     address,   4   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","svn version date");
   displayRegData( channel()+1,"ch FPGA ",flag1,"svn version date","",-4,data,0xFFFF,00,flag2,0,module(),slot());

   inst()->writeReg(module(),slot(),     address,   5   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","svn version time");
   displayRegData( channel()+1,"ch FPGA ",flag1,"svn version time","",-4,data,0xFFFF,00,flag2,0,module(),slot());

   inst()->writeReg(module(),slot(),     address,   6   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","build version year");
   displayRegData( channel()+1,"ch FPGA ",flag1,"build version year","",-4,data,0xFFFF,00,flag2,0,module(),slot());
 
   inst()->writeReg(module(),slot(),     address,   7   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt +=hLog(    data  ,  0, 0xFFFF,  "ver","build version date");
   displayRegData( channel()+1,"ch FPGA ",flag1,"build version time","",-4,data,0xFFFF,00,flag2,0,module(),slot());

   inst()->writeReg(module(),slot(),     address,   8   ,0.0001);
   inst()->readReg(module(),slot(),address,data,0.0);
//   failCnt += hLog(    data  ,  0, 0xFFFF,  "ver","build version time");
   displayRegData( channel()+1,"ch FPGA ",flag1,"build version time","",-4,data,0xFFFF,0,flag2,0,module(),slot());
  return( result());       
   
}










///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#if FALSE

class wtest : public MultiWaveTest
{
public:
   wtest() : MultiWaveTest(55, "wtest") {};

   virtual bool test();
};

static wtest wtest;



bool wtest::test()
{
	for(int i = 0;i < 1000;i++)
	{
		try
		{
			inst()->waitForAcpCaptureFinish(sig());
		}
		catch( ... )
		{
			cout << "catch" << endl;
		};
	}
}

#endif

class allTest : public MultiWaveTest
{
public:
   allTest() : MultiWaveTest(0, "execute all tests") {};

   virtual bool test();
};

static allTest allTest;



bool allTest::test()
{
   bool pass;


   dispPassRes = false;


   cout << "execute all DC tests" << endl<< endl;


   cout << "running temperatur sensor test   ............................ "<<flush ;
   hdr=0;
   hdr2=0;
   pass=TempSensor.run(sig());
   if(pass )   cout << "PASS" << endl;


   cout << "running supply voltage test     ............................. "<<flush ;
   hdr=0;
   hdr2=0;
   pass=SupplyVoltageTest.run(sig());
   if(pass )   cout << "PASS" << endl;


   cout << "running eeprom test             ............................. "<<flush ;
   hdr=0;
   hdr2=0;
   pass=EEPROMTest.run(sig());
   if(pass )   cout << "PASS" << endl;


   cout << "running clock lock test         ............................. "<<flush ;
   hdr=0;
   hdr2=0;
   pass=lockTest.run(sig());
   if(pass )   cout << "PASS" << endl;



    cout << "running SRAM test            ................................."<<flush ;
   hdr=0;
   hdr2=0;
   pass=SRAMTest.run(sig());
   if(pass )   cout << "PASS" << endl;


   cout << "running PMU test                ............................. "<<flush ;
   hdr=0;
   hdr2=0;
   pass=PMU_Test.run(sig());
   if(pass )   cout << "PASS" << endl;


   cout << "running AWG LF baseline test     ............................ "<<flush ;
   hdr=0;
   hdr2=0;
   pass=LF_AWGbaseLineTest.run(sig());
   if(pass )   cout << "PASS" << endl;


   cout << "running AWG LF DC test     .................................. "<<flush ;
   hdr=0;
   hdr2=0;
   pass=LF_AWGdcTest.run(sig());
   if(pass )   cout << "PASS" << endl;

   cout << "running AWG HF baseline test     ............................ "<<flush ;
   hdr=0;
   hdr2=0;
   pass=HF_AWGbaseLineTest.run(sig());
   if(pass )   cout << "PASS" << endl;


   cout << "running AWG HF DC test     .................................. "<<flush ;
   hdr=0;
   hdr2=0;
   pass=HF_AWGdcTest.run(sig());
   if(pass )   cout << "PASS" << endl;


   cout << "running ADC LF DC test     .................................. "<<flush ;
   hdr=0;
   hdr2=0;
   pass=LF_ACPdcTest.run(sig());
   if(pass )   cout << "PASS" << endl;


   cout << "running ADC HF DC test     .................................. "<<flush ;
   hdr=0;
   hdr2=0;
   pass=HF_ACPdcTest.run(sig());
   if(pass )   cout << "PASS" << endl;


//   HfSineloopbackTest.run(sig());

return( result());


}







void uwait(unsigned long ust)
{
   struct timeval  stv;
   struct timezone stz;

   struct timeval  ctv;
   struct timezone ctz;

   gettimeofday(&stv,&stz);

   unsigned long long srt = (((unsigned long long)stv.tv_sec) * 1000000ULL) + ((unsigned long long)stv.tv_usec + ((unsigned long long)ust));
   unsigned long long rt;

   do
   {
      gettimeofday(&ctv,&ctz);
      rt = (((unsigned long long)ctv.tv_sec) * 1000000ULL) + ((unsigned long long)ctv.tv_usec);
   }
   while(srt > rt);


}



#if FALSE
/////////////////////////////////////////////////////////////////////////////////////

class StephTest : public MultiWaveTest
{
public:
   StephTest() : MultiWaveTest(5555, "StephTest") {};

   virtual bool test();
};

static StephTest StephTest;



bool StephTest::test()
{



   long awgCh,acpCh;
   string wname;
   int hdr=0,hdr2=0;
   long signal;
   char testName[100];
//   double vnotch  = 2110 / 110;   	// 19.18181818;


   bool passDetect=false;
   double   specLimitHfOffsetR3,
      specLimitHfOffsetR1,
      specLimitHfOffsetR0P5;
   CSCMultiWaveTypePmu *pmu;
   CSCMultiWaveTypeMux *mux; 
   CSCMultiWaveTypeGenerator *awg;
   CSCMultiWaveTypeDigitizer *acp;




   csc::UINT32 signals = sig();

   csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
   csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP

   awgCh =  awgSignal | (( acpSignal & 0xAA )>>1); 		// add  AWG if the depending ACP is selected
   acpCh =  acpSignal | (( awgSignal & 0x55 )<<1); 		 // add  ACP if the depending AWG is selected
   
   signal =sig()&0xFF;
   pmu = inst()->pmu();
   mux = inst()->mux();
   awg = inst()->awg();
   acp = inst()->acp();

     setClk( acpCh ,HIGH_FREQUENCY ,  100E6, CLOCK_1 ,true);



      inst()->setAcpHfLowPassFilter(acpCh, BYPASS);
      inst()->setAcpHfInputTermination(acpCh, SINGLE_ENDED );
      inst()->setAcpHfTermMinus(acpCh, DIG_HF_TERMINATION_50);
      inst()->setAcpHfTermPlus(acpCh,DIG_HF_TERMINATION_50);
      CSCUtilImpl::DMD_wait ( 10 ms );   							//  wait for HW settling
      mux->connect(acpCh  , SIGNAL_PATH_HF , MUX_DISCONNECT);			// 2 lines just for debug


      long gain=0;
      long offset=0;
      inst()->setAcpHfRange(acpCh, 1 V , DIFFERENTIAL);
      acp->setAcpCalibrationGain(acpCh, HIGH_FREQUENCY, gain);
      acp->setAcpCalibrationOffset(acpCh, HIGH_FREQUENCY, offset);

}

#endif







