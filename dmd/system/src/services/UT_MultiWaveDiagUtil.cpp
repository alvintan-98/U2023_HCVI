//************************************************************************
//
//   Revision Information:
//
//   $Revision: 482 $
//   $Date: 2006-02-13 17:38:32 +0100 (Mon, 13 Feb 2006) $
//   $Author: marten $
//
//************************************************************************
//
//   $Workfile: VIS16DiagUtil.cpp $
//
//------------------------------------------------------------------------
//
//   Copyright(c) Credence-SZ Systems GmbH, 2004
//
//   Version:       1.0
//
//   Date:          May, 07, 2004
//
//   Author:        Raimund Baltin
//
//   Description:   Utilities for simple diag or advanced unit test.
//
//
//
//************************************************************************

#include "UT_ServicesUtil.h"
#include "UT_MultiWaveDiagUtil.h"
#include "UT_CSimpleDiagDatalog.h"
#include "MW_units.h"
#include <Util.h>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <ctime>
#include <cmath>
#include "UtilImpl.h"


UTDatalog * stdfDatalog;

using namespace std;
using namespace csc;
using namespace CSC::DMD;


int MultiWaveTest::mgtMultiplier=10;
  long MultiWaveTest::mw_chIdx;
  csc::UINT32 MultiWaveTest::loopSignal;
  int MultiWaveTest::hdr=0;
  int MultiWaveTest::hdr2=0;
  bool MultiWaveTest::dispPassRes=true;
  double MultiWaveTest::mgtFreq = 2.3E9;
  double MultiWaveTest::defaultFrequ = 2.3E9;


double MultiWaveTest::highGB =100;
double MultiWaveTest::lowGB =100;
double MultiWaveTest::offsetAdj =0;
double MultiWaveTest::rngError =100;
int    MultiWaveTest::useFsrError =0;
double MultiWaveTest::fsrError =100;
double MultiWaveTest::fsRange =0.0;
int    MultiWaveTest::calVal=0;
int    MultiWaveTest::digits=3;




MultiWaveTest::MultiWaveTest(csc::UINT32 key, const std::string description)
   : UTTest<CSCMultiWaveType>(key, description, csc::keInstrumentType_MULTI_WAVE)
{
}


MultiWaveTest::~MultiWaveTest()
{
}


csc::SignalID MultiWaveTest::channelToSignal(csc::UINT32 channel)
{   
   return  (keInstrumentType_MULTI_WAVE << 24) | channel;
}

int MultiWaveTest::getNumberOfMultiWaveInstruments ( )
{
	int numOfInst = 0;

	CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
	for ( size_t i = 0; i < pTHConfig->get_m_configMapSize( ) ; i++ )  
	{
		const CSCTHConfigMap::SlotConfigMap& entry = pTHConfig->getConfigMapEntry( i ) ;
		csc::teInstrumentType instType = entry.get_m_instrumentType ( );

		if ( instType == csc::keInstrumentType_MULTI_WAVE ) 
		{
			numOfInst++;
		}
	}

	return numOfInst;
}

class CSCMultiWaveResourcePatch : public CSCInstrumentResourcePatch
{
	public:	CSCMultiWaveResourcePatch()
			{
			}
			
			virtual ~CSCMultiWaveResourcePatch()
			{
			}
			
			virtual void patch(csc::UINT32 mod, csc::UINT32 slot, csc::UINT32 resourceID, csc::UINT32 site,CSCRM_ServicesResMapInterfaceImpl *resMap, csc::InstrumentTypeID instrumentTypeId)
			{
				cout << "MultiWaveTest: Patch Multiwave resource at mod = " << mod << " slot = " << slot << endl;
				
				// fill with all possible signalgroup combination
				
				csc::UINT32 mwChannelCount = 8;

				for(unsigned long sigPosition = 0; (unsigned long)sigPosition < (unsigned long)(1<<mwChannelCount); sigPosition++)
				{
					for(unsigned long bitCount = 0; bitCount < mwChannelCount; bitCount++)
					{
						if((1<<bitCount) & sigPosition)
						{
							UINT32 uiSignalID = (instrumentTypeId << 16) + sigPosition;	
							resMap->getResMap()->addSignalGroup(uiSignalID, site, resourceID, bitCount );
						}
					}
				}
			}
};


void MultiWaveTest::loadDiagonalResMap()
{
	
   patchMap_t patches;
   
   CSCMultiWaveResourcePatch multiWaveResourcePath; 	// make multiwave patch
   
   patches["MULTI_WAVE"] = &multiWaveResourcePath;
   
   loadResMap(&patches);
}


int main(int argc, const char* argv[])
{
	int result = 0;
	UTEnvironment::init(argc, argv);
	
	UTEnvironment *ute = UTEnvironment::env();
	
	int selectedChannel = ute->channel();
	if(selectedChannel == 0)
	{
		cout << "No Channelmask selected, using Channelmask 1 as default." << endl;
		ute->setChannel(1);
	}
	
	//CSCRM_ServicesResMapInterfaceImpl* pResMap =CSCRM_ServicesResMapInterfaceImpl::getInterface();
	
		//  if file can't be opened raise an exception
	if (!UTEnvironment::env()->logfile()->is_open())
	{
		cerr << "File write error" << endl;
		UTEnvironment::cleanup();
		return 1;
	}
	
		CSCInstrumentManager *pIManager = 0;
	
	stdfDatalog = new UTDatalog();
	
	stdfDatalog->startDatalog("UT_multiwave.std");
			
	try{
		pIManager = CSCInstrumentManager::getIMInstance();
		MultiWaveTest::loadDiagonalResMap();
		pIManager->initInstruments();
		pIManager->loadInit();
		pIManager->sot();
		UTController::runTest();
		pIManager->eot();
	
		pIManager->initCleanup();
	
	}
	catch (CSCErrorException &e ){
				result = 3;
				
				cerr << "CSCErrorException occure, Message: " <<   e.getMessage(); 
			// MSG->output(csc::Error_T, e.getMessage().c_str());
				MSG->output(csc::Message_T, "UT_MultiWave Fail\n");
				if(pIManager) {
				pIManager->eot();
				pIManager->initCleanup();
				}
	}
	catch (std::domain_error &ex) {
			//    output error description
			std::cerr << ex.what() << endl;
			std::cerr << "UT_MultiWave Fail\n";
			result = 2;
		if(pIManager) pIManager->initCleanup();
	}
	
	
	delete stdfDatalog;
	
	UTEnvironment::cleanup();
	return result;
}


bool MultiWaveTest::saveAsAWAV(vector<double> data, const string& filename,
                             const std::string& name, double sampleOffset,
                             const std::string& xUnit, const std::string& yUnit)
{
   string n(name);
   struct tm t;
   time_t timeVal = time(0);
   localtime_r(&timeVal, &t);

   if(name.size() == 0)
   {
      n = filename;
   }
   ofstream out;
   out.open(filename.c_str());
   if(out.good())
   {
      out << "version awav   0 2 0;" << endl;
      out << setfill('0');
      out << "date " << setw(2) << t.tm_mon+1 << " " << t.tm_mday << " " << setw(4)
          << t.tm_year+1900 << ";" << endl;
      out << "time " << setw(2) << t.tm_hour << " " << t.tm_min << " " << t.tm_sec << ";" << endl;
      out << setw(0);
      out << "name = \"" << n << "\";" << endl;
      out << "type = rrect;" << endl;
      out << "size = " << data.size() << ";" << endl;
      out << "sample_interval = " << sampleOffset << ";" << endl;
      out << "x_units = \"" << xUnit << "\";" << endl;
      out << "y_units = \"" << yUnit << "\";" << endl;
      out << "pattern;" << endl;
      out << showpoint;
      for(unsigned int i = 0;i < data.size();++i)
      {
         out << data[i] << ";" << endl;
      }
      out << "pattern_end;" << endl;
   }
   return out.good();
}








///////////

////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements, calculate the limits and make pass/fail decision
//
// Arguments:
//    INPUT:
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//  int &testNameflag	-- show testname only if 0; set flat to 1		
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed digits
//		double expectValue,	-- expected value for limit calculation
//		double actualValue,	-- real measured value
//		double highGB,		-- 100% is normal; higher values extend the specification
//		double lowGB,		-- 100% is normal; hihter values extend the specification
//		double offsetError,	-- offset error limit for  calucation
//		double rngError,	-- range error limit in % if not fsr calculation
//		int useFsrError,	-- 0=measvalue relative limits;  1=fsr relative limits
//		double fsrError,	-- fsr in %
//		double fsRange		-- fsr
//		int    &hdrflag,		- flag to keep track if header has already
//		int calVal)		-- not used yet
//    OUTPUT:
//
// Return Value:  SUCCESS or FAIL status
//
////////////////////////////////////////////////////////////////////////////////

int MultiWaveTest::displayDcData(int channel,
		  const std::string& testName,
                  int    &testNameflag,
		  const std::string& resultName,
		  const std::string& unit,
		  int	digits,
                  double expectValue,
                  double actualValue,
                  double highGB,
                  double lowGB,
                  double offsetAdj,
                  double rngError,
		  int useFsrError,
		  double fsrError,
		  double fsRange,
                  int    &hdrflag,
                  int calVal,
                  int module,
                  int slot)

{

//   int cResult = keDiagErrorCode_Success;
   int	cresultFail 	= 0;
   double difference  = 0;
   double   vHiLimit  = 0;
   double   vLoLimit  = 0;
   double noCalError      = 1; //1=no additional error
   stringstream sout;
   stringstream resultNameStream;

   fsRange = fabs(fsRange);
   channel &=0xFFFF;

   if(!calVal){//no cal values
      noCalError = 4.0; //more error room WITHOUT cal values
   }
   //use noCalError multiplier x offset error??

   if (useFsrError==1)		// limit calculation over FSR error
   {
      //                          ======== hardware % gain error  *  ==== guardband adjust ==========
      vHiLimit = ((expectValue) +  (fabs(fsRange*fsrError/100)		* (highGB/100.0)));
      vLoLimit = ((expectValue) -  (fabs(fsRange*fsrError/100)		* (lowGB/100.0)));
   }
   else			// limit calculation over measError and offset  !!! tbd not coded
   {
      //                          ======== hardware % gain error + offset adjust ===========    =========== guardband adjust ==========    
      vHiLimit = ((expectValue) + ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (highGB/100.0)));
      vLoLimit = ((expectValue) - ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (lowGB /100.0)));
   }

    

   difference = actualValue - expectValue;
   //need to determinr pass/fail........failing bit etc
   if ( actualValue > vHiLimit ||  actualValue < vLoLimit ){
      cresultFail = 1;
      setFail();
   }

   if( cresultFail || dispPassRes  )
   {
      if(hdrflag == 0){
         //print header only once 
         printDCMeasureHdr();
         hdrflag = 1;//set the flag so header is not printed again
      }

// only in unittest mode
	 {
	    if (cresultFail==0) {
	       sout<<" PASS //";
	    }
	    else {
	       sout<<"*FAIL*//";
	    }
	 }

	 resultNameStream << testName << "-" << resultName;
	 if(channel>= 0)
	    resultNameStream << "-" << channel;
	 if(stdfDatalog)
	    stdfDatalog->storeResult(resultNameStream.str(), 0, actualValue, vLoLimit, vHiLimit);
     
     
	 sout<<module<<":"<<slot<<" ";
     	
	 sout.setf(ios::fixed);
	 sout.unsetf(ios::right);//default to right justified
	 sout.setf(ios::left);//set to left justified
	 if (testNameflag==0) {
	    sout<<setw(15)<<setfill(' ' )<<testName;
//	sout.write(testName,15);
	    testNameflag=1;		//show only once
	 }
	 else sout<<setw(15)<<setfill(' ' ) << " ";
	 if (channel<0) sout<<setw(6)<<setfill(' ') << " ";
	 else sout<<" CH"<<setw(3)<<setfill(' ' )<<channel;

	 sout<<"|"<<setw(30)<<setfill(' ' )<<resultName;
	 sout.unsetf(ios::left);//reset left justified
      
	 sout.setf(ios::right);//default to right justified
	 sout<<"|"<< setw(12)<<setprecision(digits)<<  normToUnit (unit, actualValue);
	 sout<<"|"<< setw(10)<<setprecision(digits)<< normToUnit (unit, vLoLimit);
	 sout<<"|"<< setw(10)<<setprecision(digits)<< normToUnit (unit, vHiLimit);
	 sout.unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);
      
	 sout.setf(ios::left);//set to left justified
	 sout<<"| "<< setw(4)<<unit;
	 sout.unsetf(ios::left);//reset left justified

// only in diagmode
//      if (cresultFail==0) {
//         sout<<"|  PASS ";
//      }
//      else {
//         sout<<"| *FAIL* ";
//      }
	 sout<<endl;

	 logMessage ( sout );
   }
   return cresultFail;
}


////////////////////////////////////////////////////////////////////////////////////////

int MultiWaveTest::dlogDcData(int channel,
		  const std::string& testName,
		  const std::string& resultName,
		  const std::string& unit,
                  double expectValue,
                  double actualValue,
                  double offsetAdj)
{

return (displayDcData(channel,
		  testName,
                  hdr,
		  resultName,
		  unit,
		  digits,
                  expectValue,
                  actualValue,
                  highGB,
                  lowGB,
                  offsetAdj,
                  rngError,
		  useFsrError,
		  fsrError,
		  fsRange,
                  hdr2,
                  calVal,
                  module(),
                  slot()));


}
















void  MultiWaveTest::logMessage (std::stringstream& sout)
{
//	cout << "." ;

   if (DISPLAY == 0)
      cout << sout.str();
   LOGFILE  << sout.str();
}

void  MultiWaveTest::printDCMeasureHdr()
{
   std::stringstream strStrm;
    
    
   // if UNIT_TEST_MODE {
   // else    // diag mode
   //   {
   //   }
   

   //          "         10        20        30        40        50        60        70        80        90        100       110       120
   //          "123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-
   //          "0:0 123456789-12345 CHxxx |123456789-123456789-123456789-|1234567890|1234567890|123456789-12| 1234|1234567 
//    	strStrm << endl;
//	strStrm <<  "M:S Test Step       ChNum  Result Name                  | Value      | lo.Limit | up.Limit | Unit| Result " << endl;
//	strStrm <<  "=== =============== ===== ============================== ============ ========== ========== ===== ======= " << endl;

// only in unittest mode
   strStrm << endl;
   strStrm <<  "Result//M:S Test Step       ChNum  Result Name                  | Value      | lo.Limit | up.Limit | Unit " << endl;
   strStrm <<  "======//=== =============== ===== ============================== ============ ========== ========== ===== " << endl;

   logMessage ( strStrm );
}

double MultiWaveTest::normToUnit(const std::string& unitStr,double inValue) 	// should work with Ohm
{
	double returnValue = inValue;

	if(unitStr.size())
	{
		map<string,double>	m_conversionMap;
		
		m_conversionMap["m"] = 1e3;
		m_conversionMap["u"] = 1e6;
		m_conversionMap["n"] = 1e9;
		m_conversionMap["p"] = 1e12;
		m_conversionMap["k"] = 1e-3;
		m_conversionMap["M"] = 1e-6;
		m_conversionMap["G"] = 1e-9;

		long r = unitStr.find_first_not_of(" ");
		char unit[2] = {0,0};
		unit[0] = (r == -1)?unitStr[0]:unitStr[r];
				
		map<string,double>::iterator it = m_conversionMap.find( string(unit) );
		
		if(it != m_conversionMap.end())
		{
			returnValue *= it->second;
		} 
	}
	
	return returnValue;
}

// ************************************************************
//  setDMMVoltMode  with range and accuraccy
//  
// vRange = expected voltage for select range - ca. 20% overhead available
// mode    = accurracy		digit,   	periods,   autozero 
//		0 = standard		6,5		10		on
// 		1 = high 		    6,5		100		on
//		2 = fast		    6,5		    1		on
//		3 = veryfast		 6,5		10		off
// ************************************************************

void MultiWaveTest::setDMMVoltMode(double vRange, long mode, long sample, double &measTime)
{
	long value = 0;
	//double res = 0.0;
	//double dummyD = 0.0;
	//long dummyL =0;
	double vRng = abs(vRange);
	//int returnValue = 0;

   vm()->writePort("INP:IMP:AUTO ON\n");
	vm()->setTrigDel(0.0);				// no delay after trigger

	vm()->setVoltRng(vRng);
 
   	switch(mode)
   	{
	case 0:	// standard
		value = vm()->setNPLC(Volt, 10);
		measTime = 0.2;
		break;
	case 1:		// high presision
//		value = vm()->setNPLC(Volt, 100);
		measTime = 2.0;
		break;
	case 2:		// fast   5,5 digits 1 period
		value = vm()->setNPLC(Volt, 1);	
		measTime = 0.02;
		break;
	case 3:		// very fast
		value = vm()->setNPLC(Volt, 0.2);	
		measTime = 0.002;
		break;

	 default:  //incorrect;
	 	break;
	}
#if false	
	 vm()->getVoltRes(dummyD);
   	 cout << "VoltageResolution=" << dummyD << endl;
	 vm()->getNPLC(Volt, dummyD);
  	 cout << "NPLC=" << dummyD << endl;
	 vm()->getVoltRng(dummyD);
  	 cout << "VoltRange=" << dummyD << endl;
	 vm()->getTrigDel(dummyD);
  	 cout << "Triggerdelay=" << dummyD << endl;
	 
#endif
	 
	return;
	
}


// ************************************************************
//  trigger DMM,  wait and read value return   // with new routine
//  
// read data from the meter
// return < 0 --> error occur
// return > 0 --> number of characters read
// ************************************************************

double MultiWaveTest::MWmeasDMM(double measTime)
{
   double result=0;
   
   result = vm()->measRes();
   return (result);
  
   
}

// ************************************************************
//  setDMMPath
//  
// mode	  0 = all off
//		2 = 2 wire voltage mode
//		4 = 4 wire mode for resitance measurement
// busDMM  0 = do not connect to BUS connected DMM
//			1 == connect also to BUS connected DMM
// guardOn = 1  default connect with guard
//		 	other future
// ************************************************************

void MultiWaveTest::setDMMPath(long mode, long busDMM, long guardOn)
{
	fprintf(stderr,"MultiWaveTest::setDMMPath: not implemented!!!\n");

/*	//double dd =0;
	
	if (mode==0)			// open DMM lines
	{
						// setDMMToCalSBus(module, slot, hiF, hiS, hiGuard, loF, loS, loGuard)
		inst()->setDMMToCalSBus(module(),slot(), Off, Off, Off, Off, Off, Off);
						// setDMMCalSToCalBus(module, slot, hiSTS, hiFTS, hiFTF, loSTS, loFTS, loFTF)
		inst()->setDMMCalSToCalBus(module(),slot(), Off, Off, Off, Off, Off, Off);
	}
	else
	{
		//  connect CALS bus to internal CAL_BUS  - always with guard connection
	     switch(mode)
	    {
	    case 2:		// 2-wire measurement on calbus sense path for basic voltage measurement
			inst()->setDMMCalSToCalBus(module(),slot(), Off, On, Off, Off, On, Off);
			 break;
	    case 4:		// 4-wire measurement basic resitance measurement
			inst()->setDMMCalSToCalBus(module(),slot(), On, Off, On, On, Off, On);
				  break;
	    default:
			  break;
	    }

	  if  (busDMM==1)  	// connect  busDMM to internal bus
	  {
	     switch(mode)
	    {
	    case 2:		// 2-wire measurement on calbus sense path for basic voltage measurement
	  		  inst()->setDMMToCalSBus(module(),slot(), On, Off, On, On, Off, On);
			  break;
	    case 4:		// 4-wire measurement basic resitance measurement
	  		  inst()->setDMMToCalSBus(module(),slot(), On, On, On, On, On, On);
			  break;
	    default:
			  break;
	    }
	}
	}   // else   */
}  // setDMMPath


////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements, limits come from paramenter  and make pass/fail decision
//	
// Arguments:
//  INPUT:  	
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//  int    &testNameflag	-- show testname only if 0; set flat to 1		
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed;-1=hex; 
//		UINT32 actualValue,	-- real measured value
//		UINT32 vLoLimit,		-- limit vor compare
//		UINT32 vHiLimit,		-- limit vor compare
//		int    &hdrflag,		- flag to keep track if header has already
//		int calVal)		-- not used yet
//  OUTPUT:
//
//  Return Value:  SUCCESS or FAIL status
//
////////////////////////////////////////////////////////////////////////////////

int MultiWaveTest::displayRegData(int channel,
		   const std::string& testName,
                   int    &testNameflag,
		   const std::string& resultName,
		   const std::string& unit,
		   int	digits,
		   csc::UINT32 actualValue,
		   csc::UINT32 vHiLimit,
		   csc::UINT32 vLoLimit,	
                   int &hdrflag,
                   int calVal,
                   int module, int slot)

{

//   int cResult = keDiagErrorCode_Success;
   int	cresultFail 	= 0;
   bool  showHex = false;
   stringstream sout;

   if (digits < 0) {
      showHex=true;
      digits = abs(digits);
   }

   //need to determinr pass/fail........failing bit etc
   if ( actualValue > vHiLimit ||  actualValue < vLoLimit ){
      cresultFail = 1;
      setFail();
   }

   if( 1 ){ 
      if(hdrflag == 0){
         //print header only once 
         printDCMeasureHdr();
         hdrflag = 1;//set the flag so header is not printed again
      }

// only in unittest mode
	 {	
	    if (cresultFail==0) {
	       sout<<" PASS //";
	    }
	    else {
	       sout<<"*FAIL*//";
	    }
	 }

	 sout<<module<<":"<<slot<<" ";
	
	 sout.setf(ios::fixed);
	 sout.unsetf(ios::right);//default to right justified
	 sout.setf(ios::left);//set to left justified
	 if (testNameflag==0) {
	    sout<<setw(15)<<setfill(' ' )<<testName;
//	sout.write(testName,15);
	    testNameflag=1;		//show only once
	 }
	 else sout<<setw(15)<<setfill(' ' ) << " ";
	 if (channel<0) sout<<setw(6)<<setfill(' ') << " ";
	 else sout<<" CH"<<setw(3)<<setfill(' ')<<channel;

	 sout<<"|"<<setw(30)<<setfill(' ' )<<resultName;
	 sout.unsetf(ios::left);//reset left justified
      
	 sout.setf(ios::right);//default to right justified

	 if (showHex==true) {	// show hex
	    sout <<hex; 
      	    sout<<"|"<<setw(12-digits)<<setfill(' ')<<"0x";
	    sout<<setw(digits)<<setfill('0')<<actualValue;
      	    sout<<"|"<<setw(10-digits)<<setfill(' ')<<"0x";
	    sout<<setw(digits)<<setfill('0')<<vLoLimit;
      	    sout<<"|"<<setw(10-digits)<<setfill(' ')<<"0x";
	    sout<<setw(digits)<<setfill('0')<<vHiLimit;
	    sout<<dec<<setfill(' ');
	 }
	 else {				// show normal presition
	    sout<<"|"<< setw(12)<<setprecision(digits)<<actualValue;
	    sout<<"|"<< setw(10)<<setprecision(digits)<<vLoLimit;
	    sout<<"|"<< setw(10)<<setprecision(digits)<<vHiLimit;
	 }

	 sout.unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);
      
	 sout.setf(ios::left);//set to left justified
	 sout<<"| "<< setw(4)<<unit;
	 sout.unsetf(ios::left);//reset left justified

// only in diagmode
//      if (cresultFail==0) {
//         sout<<"|  PASS ";
//      }
//      else {
//         sout<<"| *FAIL* ";
//      }
	 sout<<endl;

	 logMessage ( sout );
   }
   return cresultFail;
}

 


void MultiWaveTest::enableMWLog(bool enable)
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


 

CSC::DMD::CSCRunStatus  MultiWaveTest::wait4Digitizer( long signals )
      {
	 CSCRunStatus status;
	 long loopCnt=0; 

	 inst()->getAcpStatus(signals ,status);
	 while ( status != READY  && loopCnt<2000 )
	 {
	    CSCUtilImpl::DMD_wait ( 1 ms );  
	    loopCnt++;
	    inst()->getAcpStatus(signals ,status);
	 }
	 if( status != READY )
         {
            cout << "timeout runs = " << loopCnt << endl;
         }
	 return status;
      }


      
      
 void MultiWaveTest::setClk( csc::UINT32 signals ,CSCSignalPath  sigPath, double freq,CSCClockSelection dds ,bool onOff)
 {
   csc::UINT32	brdVersion = inst()->getBoardVersion(sig());

      
   double midDDS = 570E6;
   double maxDDS= 600E6;
   double minDDS= 550E6;
   double mgtMultiplier=4;
   long divider;
   double ddsFreq;
   
   
   if(brdVersion >=2)
   {
         maxDDS= 400E6;
         minDDS= 350E6;
         mgtMultiplier=10;
         midDDS = 356E6;
   }
  
      
   divider = (long)(  ( midDDS *mgtMultiplier)  /freq +0.5 );
   ddsFreq = freq*divider / ( double)mgtMultiplier ;                        // mgt freq
  
   inst()->dds()->setRefFrequency(signals,dds, ddsFreq);
   inst()->clock()->setClockDivider(signals,dds,divider);
   inst()->clock()->setClockEnable(signals,true);  		
   
   
   if( signals & 0x55 )  // only AWGs
   {
      csc::UINT32 awgSignal = signals & 0xFFFFFF55;  // only AWG
      if( sigPath == HIGH_FREQUENCY )
      {
         inst()->awg()->setAwgHfClock(awgSignal,onOff);  
      }
      else if ( sigPath == LOW_FREQUENCY )
      {
          inst()->awg()->setAwgLfClock(awgSignal,onOff);  
      }
   }
   
   if( signals & 0xAA )// only ACPs
   {
      csc::UINT32 acpSignal = signals & 0xFFFFFFAA;  // only ACP

      if( sigPath == HIGH_FREQUENCY )
      {
         inst()->acp()->setAcpHfClock(acpSignal,onOff);  
         
      }
      else if ( sigPath == LOW_FREQUENCY )
      {
          inst()->acp()->setAcpLfClock(acpSignal,onOff);  
      }
   }
  }    
      
      


