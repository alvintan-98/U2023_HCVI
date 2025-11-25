/*******************************************************************************
 *             Copyright(C) 2005 Credence Systems Corporation                  *
 *******************************************************************************/

/*
 *
 * FILE   CTHMBDiagTools.cpp
 *
 *
 *
 * ABSTRACT
 *
 *     This file contains a base class for all THMB diags and calls.
 *     It extends CTaskBase with some THMB specific stuff.
 *
 *
 * REVISION HISTORY
 *-------------------------------------------------------------------------------
 * Oct 04, 2007 Raimund Baltin       -  Created
 *-------------------------------------------------------------------------------
 * INCLUDES
 */
#include "CTHMBDiagTools.h"
#include <CSCRM_ResMap.h>                    //    CSCRM_ResMap class
#include <CSCRM_SigSiteMap.h>                //    CSCRM_SigSiteMap class
#include <CSCRM_ResourceInfo.h>              //    CSCRM_ResourceInfo clas
#include <CSCRM_ServicesResMapInterfaceImpl.h> //   CSCRM_ServicesResMapIn
#include <CInstrumentManager.h>              //    CSCInstrumentManager cl
#include <CInstrumentType.h>
#include <idTranslations.h>
#include <Util.h> 
#include <CSCHP34401AMeter.h>
#include <cmath>
#include <sys/types.h> 
#include <sys/wait.h> 
#include "CSCDiagSigGroup.h"
#include "THMBInterfaceImp.h"

#include "TestIDRegistry_ver.h"

const int SITE =  0;       /* The only site=0 */


using namespace csc;
using namespace std;
using namespace vis16;
using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace CSC::Services::THMB;
using namespace CSC::Services::Dibu;

CSCTHMBTaskBase::CSCTHMBTaskBase(): m_inst(0), m_thmb(0), m_slot(-1), 
                                   m_cscSigGroup(0),  m_vm(0),  m_testerMode(csc::keOffline), m_args(0)
{
}


CSCTHMBTaskBase::~CSCTHMBTaskBase()
{
   release();
}
 
void CSCTHMBTaskBase::release()
{
   delete m_vm;
   m_vm = 0;
   delete m_cscSigGroup;
   m_cscSigGroup = 0;
   m_thmb = 0;
}

int CSCTHMBTaskBase::getNumberOfInstruments ( )
							
							
{
    int numInst = 0;

    CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    for ( size_t i = 0; i < pTHConfig->get_m_configMapSize( ) ; i++ )  {

	const CSCTHConfigMap::SlotConfigMap& entry = pTHConfig->getConfigMapEntry( i ) ;
	csc::teInstrumentType instType = entry.get_m_instrumentType ( );

	if ( instType == csc::keInstrumentType_DIBU ) numInst++;

    }

    return numInst;
}


void CSCTHMBTaskBase::log(const std::stringstream& s, LogLevel l)
{
   log(s.str(),l);
   newMsg();
}

void CSCTHMBTaskBase::log(const std::string& str, LogLevel l)
{
   m_dlog->DLogTestMessage(1, str.c_str());
   newMsg();
}

void CSCTHMBTaskBase::trace(const std::stringstream& s, TraceLevel t)
{
   trace(s.str(),t);
}

void CSCTHMBTaskBase::trace(const std::string& s, TraceLevel t)
{
   m_dlog->DLogTestMessage(1, s.c_str());
}


int CSCTHMBTaskBase::getLogLevel(LogLevel l)
{
   int lOut = keDCLOG_NONE;
   if(l & LOG_PASS) {
      lOut |= keDCLOG_PASS;
   }
   if(l & LOG_FAIL) {
      lOut |= keDCLOG_FAIL;
   }
   if(l == LOG_ALL) {
         lOut = keDCLOG_ALL;
   }
   return lOut;
}


int CSCTHMBTaskBase::getTraceLevel(TraceLevel t)
{
   int lOut;
   if(t & TRACE_VERBOSE) {
         lOut |= keDCTRACE_VERBOSE;
   }
   if(t & TRACE_EXPANDED) {
         lOut |= keDCTRACE_EXPANDED;
   }
   if(t & TRACE_MODERATE) {
         lOut |= keDCTRACE_MODERATE;
   }
   if(t & TRACE_TERSE) {
         lOut |= keDCTRACE_TERSE;
   }
   if(t == TRACE_ALL) {
         lOut = keDCTRACE_ALL;
   }
   return lOut;
}





CSCHP34401AMeter* CSCTHMBTaskBase::vm()
{
   if((m_vm == 0) && (m_testerMode == csc::keOnline)) {
      m_vm = new CSCHP34401AMeter();
      char strRst[100] = "Unable to read Voltmeter ID!";
      int imax = 100;
      m_vm->getMeterID(strRst,imax);
      trace(strRst, TRACE_ALL);
      m_vm->dmdInit();
   }
   return m_vm;
}

void CSCTHMBTaskBase::UpdateCharParams()
{
    int n;
    if (DiagSupportLib::GetCharParameter("General Parameters/VIS16_DIAGS/BREAK", n))
    {
        m_breakLevel = n;
    }
}

int CSCTHMBTaskBase::runTask()
{
   //int res = 0;
   int iSlot;
   if(!GetTargetLocation(&iSlot))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle(DiagSupportLib::GetExternalName());

   m_slot = iSlot;
   //if(GetIntParameter("General Parameters/VIS16_DIAGS/CHANNEL", &intParam))
   //{
   //    m_channel = intParam;
  // }
  // int firstChanParam = 0, lastChanParam=15;
  // if(GetIntParameter("General Parameters/VIS16_DIAGS/FIRST_CHANNEL", &firstChanParam))
  // {
  //     m_firstChannel = firstChanParam;
  // }
  // if(GetIntParameter("General Parameters/VIS16_DIAGS/LAST_CHANNEL", &lastChanParam))
  // {
  //     m_lastChannel = lastChanParam;
  // }
 //  m_channels.clear(); 
 //  int id = GetFirstSelectedChannelID(); 
 //  while((id != -1) && (id < 16)) {
 //     m_channels.push_back(id);
 //     id = GetNextSelectedChannelID(id);
 //  }
   
 //  if(m_channels.size() == 0) {
 //     setChannel(allChannels());
 //     m_channels = allChannelsList();
 //  } else {
 //     setChannel(33); // this channel contains all the channels from the channels list
 //  }
   
   
 //  if(GetIntParameter("General Parameters/VIS16_DIAGS/READ_SAMPLE_RAM", &intParam))
 //  {
 //      m_readSampleRam = intParam;
 //  }  
 //  intParam=0;
  // m_noStoreCal = false;
  // if(GetIntParameter("General Parameters/VIS16_DIAGS/NO_STORE_CAL", &intParam))
  // {
  //     m_noStoreCal = intParam;
  // }  
   
   m_gbl = 100.0/100.0;
   m_gbh = 100.0/100.0;
   
   //msg("CHANNEL=") << intParam << endl;
   //trace(msg(), TRACE_ALL);
   //msg("FIRST_CHANNEL=") << m_firstChannel << "   LAST_CHANNEL=" << m_lastChannel << endl;
   //trace(msg(), TRACE_ALL);
   
   //msg("READ_SAMPLE_RAM=") << m_readSampleRam << endl;
   //trace(msg(), TRACE_ALL);
   //msg("BREAK=") << m_breakLevel << endl;
   
   //msg("GuardBandHigh=") << GetGuardBandHigh() << endl;
   //trace(msg(), TRACE_ALL);
   //msg("GuardBandLow=") << GetGuardBandLow() << endl;
   //trace(msg(), TRACE_ALL);
   
   
   CSCInstrumentManager *pIManager = 0;

   try{
     pIManager = CSCInstrumentManager::getIMInstance();
     m_cscSigGroup = new CSCDiagSigGroup(m_slot,  keInstrumentType_DIBU );
     pIManager->initInstruments();
     
     m_testerMode = (CSCTesterMode::getInstance())->getTesterMode();
     pIManager->loadInit();
     pIManager->sot();
     CSCInstrumentType *pInstrumentType = 0;
     m_inst = 0;
     CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
     //CSCRM_ResMapInterface *pRsMap      = pResMapIfImpl->getResMapInterface();

     pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( csc::keInstrumentType_DIBU );
     m_inst = (DIBUType *)pInstrumentType;

     if (!m_inst) {
         trace("No matching board available!!\n"); 
         return keTR_ABORTED;
     }
     
     // this has to be done after initializing the instrument.
     m_cscSigGroup->loadResource ( );
     
     // now get the THMB if available;
     if(!inst()->isTHMBpresent(0, 9)) {
        setPass();
        trace("Skipping test, no THMB found!\n"); 
        log("Skipping test, no THMB found!\n");
        
     } else {
        // get the thmb now.
         m_thmb = inst()->getTHMB(0, 9);
         setPass();
         try{
         test();
         } catch (AbortTestException &e)
         {
            msg("Aborting measurement: ") << e.measurement() << "  test=" << e.testName();
            msg() << "..." << endl;
            trace(msg().str().c_str(), TRACE_ALL);
            pIManager->eot();
            release();
            m_vm = 0;
            pIManager->initCleanup();
            return keTR_ABORTED;
         }
         pIManager->eot();
         release();
         pIManager->initCleanup();
     }

   }
   catch (CSCErrorException &e ){
            trace("Error:", TRACE_ALL);
            trace(e.getMessage().c_str(), TRACE_ALL);
            trace("Message:", TRACE_ALL);
            trace("THMB Fail\n", TRACE_ALL);
            release();
            if(pIManager) {
               pIManager->eot();
               pIManager->initCleanup();
            }
            return keTR_ABORTED;
   }
   catch (std::domain_error &ex) {
         //    output error description
         msg("") << ex.what() << endl;
         msg() << "THMB Fail\n";
         trace(msg().str().c_str(), TRACE_ALL);
         release();
	     if(pIManager) pIManager->initCleanup();
           m_inst = 0;
        return keTR_ABORTED;
   }
   
   release();
   m_inst = 0;
   
   if(result() == false)
   {
      return keDCLOG_FAIL;
   }
   else
   {
      return keDCLOG_PASS;
   }
}




//************************************************************
// make breakpoint for debuging,  print message and wait for any keyboard input
// ************************************************************

void CSCTHMBTaskBase::breakpoint(const string& message,  int stopLevel)
{
   if(m_breakLevel >= stopLevel) {
      GetAnswer(message.c_str(), keDlgType_OK, keDC_OK);
   }
}


void  CSCTHMBTaskBase::dispTestHeader(int testNr, const std::string& str)
{
    std::stringstream sout;

    newMsg();
    msg() << endl;
    msg() << "     =========================================================================================" << endl;
    msg() << "     Testnr " << setw(4) << testNr << ":  " << str << endl;
    msg() << "     ";
    msg() << "     =========================================================================================" << endl;

    log ( msg() );
}

void  CSCTHMBTaskBase::printDCMeasureHdr()
{
	//          "         10        20        30        40        50        60        70        80        90        100       110       120
	//          "123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-
	//          "0:0 123456789-12345 CHxxx |123456789-123456789-123456789-|1234567890|1234567890|123456789-12| 1234|1234567 
//    	strStrm << endl;
//	strStrm <<  "M:S Test Step       ChNum  Result Name                  | Value      | lo.Limit | up.Limit | Unit| Result " << endl;
//	strStrm <<  "=== =============== ===== ============================== ============ ========== ========== ===== ======= " << endl;

// only in unittest mode
   newMsg();
   msg() << endl;
	msg() <<  "M:S Test Step       ChNum  Result Name                  | Value      | lo.Limit | up.Limit |Unit | Result|Graphical Result" << endl;
	msg() <<  "=== =============== ===== ============================== ============ ========== ========== ===== ======= ===================" << endl;

   log ( msg() );
}

////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements, limits come from paramenter  and make pass/fail decision
//
// Arguments:
//    INPUT:
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//              int    &testNameflag	-- show testname only if 0; set flat to 1
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed;-1=hex; 
//		UINT32 actualValue,	-- real measured value
//		UINT32 vLoLimit,		-- limit vor compare
//		UINT32 vHiLimit,		-- limit vor compare
//		int    &hdrflag,		- flag to keep track if header has already
//		int calVal)		-- not used yet
//    OUTPUT:
//
// Return Value:  SUCCESS or FAIL status
//
////////////////////////////////////////////////////////////////////////////////

int CSCTHMBTaskBase::displayRegData(	const std::string& testName,
                                        		int    &testNameflag,
							const std::string& resultName,
                                       			const std::string& unit,
							int	digits,
                                        		csc::UINT32 actualValue,
							csc::UINT32 vLoLimit,
							csc::UINT32 vHiLimit,
                                        		int    &hdrflag)

{
   newMsg();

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


      msg() <<slot()<<" ";
	
      msg().setf(ios::fixed);
      msg().unsetf(ios::right);//default to right justified
      msg().setf(ios::left);//set to left justified
      if (testNameflag==0) {
	msg() <<setw(15)<<setfill(' ' )<<testName;
//	sout.write(testName,15);
      	testNameflag=1;		//show only once
	}
	else msg() <<setw(15)<<setfill(' ' ) << " ";
//      if (channel<0) msg() <<setw(6)<<setfill(' ') << " ";
//      	else msg() <<" CH"<<setw(3)<<setfill(' ')<<channel;

      msg() <<"|"<<setw(30)<<setfill(' ' )<<resultName;
      msg() .unsetf(ios::left);//reset left justified
      
      msg() .setf(ios::right);//default to right justified

      if (showHex==true) {	// show hex
	    msg()  <<hex; 
      	    msg() <<"|"<<setw(12-digits)<<setfill(' ')<<"0x";
	    	msg() <<setw(digits)<<setfill('0')<<actualValue;
      	    msg() <<"|"<<setw(10-digits)<<setfill(' ')<<"0x";
	    	msg() <<setw(digits)<<setfill('0')<<vLoLimit;
      	    msg() <<"|"<<setw(10-digits)<<setfill(' ')<<"0x";
	    	msg() <<setw(digits)<<setfill('0')<<vHiLimit;
	    msg() <<dec<<setfill(' ');
	}
	else {				// show normal presition
	    msg() <<"|"<< setw(12)<<setprecision(digits)<<actualValue;
	    msg() <<"|"<< setw(10)<<setprecision(digits)<<vLoLimit;
	    msg() <<"|"<< setw(10)<<setprecision(digits)<<vHiLimit;
	}

      msg() .unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);
      
      msg().setf(ios::left);//set to left justified
      msg() <<"| "<< setw(4)<<unit;
      msg().unsetf(ios::left);//reset left justified

      if (cresultFail==0) {
         msg() <<"|  PASS ";
      }
      else {
         msg() <<"| *FAIL* ";
      }
	msg() <<endl;

      log(msg(), (cresultFail==0)?LOG_PASS:LOG_FAIL);
   }
  return (cresultFail == 0);
}


////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements, calculate the limits and make pass/fail decision
//		calculate symetric limits regarding fsr or measvalue+offset
//
// Arguments:
//    INPUT:
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//              int    &testNameflag	-- flat to show testName  ==0 -> show teststep header and set to 1
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed digits
//		double expectValue,	-- expected value for limit calculation
//		double actualValue,	-- real measured value
//		double offsetError,	-- offset error limit for calucation (if useFSRError=0)
//		double rngError,	-- range error limit in % if not fsr calculation (if useFSRError=0)
//		int useFsrError,	-- 0=measvalue relative limits;  1=fsr relative limits
//		double fsrError,	-- fsr in %
//		double fsRange		-- fsr
//		int    &hdrflag,	-- flag to keep track if header has already ==0 -> show teststep header and set to 1
//		int calVal)		-- not used yet
//    OUTPUT:
//
// Return Value:  SUCCESS or FAIL status
//		if unity test:  0=pass   else fail
//
////////////////////////////////////////////////////////////////////////////////

int CSCTHMBTaskBase::displayDcDataGlobal(	const std::string& testName,
                                        		int    &testNameflag,
							const std::string& resultName,
                                       			const std::string& unit,
							int	digits,
                                        		double expectValue,
                                        		double actualValue,
                                        		double offsetAdj,
                                        		double rngError,
							int useFsrError,
							double fsrError,
							double fsRange,
                                        		int    &hdrflag )

{

//   int cResult = keDiagErrorCode_Success;
   int	cresultFail   = 0;
   double difference  = 0;
   double   vHiLimit  = 0;
   double   vLoLimit  = 0;
   double noCalError  = 1; //1=no additional error

   fsRange = fabs(fsRange);
   newMsg();

//   if(!calVal){//no cal values
//      noCalError = NO_CALIBRATION_ERROR_MULTIPLIER; //more error room WITHOUT cal values
//   }
   //use noCalError multiplier x offset error??

   if (useFsrError==1)		// limit calculation over FSR error
   	{
   //                          ======== hardware % gain error  *  ==== guardband adjust ==========
   vHiLimit = ((expectValue) +  (fabs(fsRange*fsrError/100)		* (gbh())));
   vLoLimit = ((expectValue) -  (fabs(fsRange*fsrError/100)		* (gbh())));
	}
   	else			// limit calculation over measError and offset  !!! tbd not coded
	{
	   //                          ======== hardware % gain error + offset adjust ===========    =========== guardband adjust ==========
   vHiLimit = ((expectValue) + ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (gbh())));
   vLoLimit = ((expectValue) - ((fabs (expectValue * rngError/100) + fabs(noCalError * offsetAdj)) * (gbl())));
	}


   difference = actualValue - expectValue;
   //need to determinr pass/fail........failing bit etc
   if ( actualValue > vHiLimit+1e-15 ||  actualValue < vLoLimit-1e-15 ){
      cresultFail = 1;
      setFail();
   }

   if( 1 ){
      if(hdrflag == 0){
         //print header only once
         printDCMeasureHdr();
         hdrflag = 1;//set the flag so header is not printed again
      }


      msg() <<slot()<<" ";

      msg().setf(ios::fixed);
      msg().unsetf(ios::right);	//default to right justified
      msg().setf(ios::left);	//set to left justified
   if (testNameflag==0) {
	msg() <<setw(15)<<setfill(' ' )<<testName;
      	testNameflag=1;		//show only once
	}
	else msg() <<setw(15)<<setfill(' ' ) << " ";
 //     if (channel<0) msg()<<setw(6)<<setfill(' ') << " ";
 //     	else msg() <<" CH"<<setw(3)<<setfill(' ' )<<channel;

      msg() <<"|"<<setw(30)<<setfill(' ' )<<resultName;
      msg().unsetf(ios::left);//reset left justified

      msg().setf(ios::right);//default to right justified
      msg() <<"|"<< setw(12)<<setprecision(digits)<< normToUnit (unit, actualValue);
      msg() <<"|"<< setw(10)<<setprecision(digits)<< normToUnit (unit, vLoLimit);
      msg() <<"|"<< setw(10)<<setprecision(digits)<< normToUnit (unit, vHiLimit);
      msg() .unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);
      
      msg() .setf(ios::left);//set to left justified
      msg() <<"| "<< setw(4)<<unit;
      msg() .unsetf(ios::left);//reset left justified

// only in diagmode
      if (cresultFail==0) {
         msg() <<"|  PASS ";
      }
      else {
         msg() <<"| *FAIL*";
      }
      msg()  << " " << graphRes(actualValue, vLoLimit, vHiLimit);
     	msg() <<endl;
   log(msg(), (cresultFail==0)?LOG_PASS:LOG_FAIL);
   }
  return (cresultFail == 0);
}


int CSCTHMBTaskBase::displayDcData(const std::string& testName,int &testNameflag,
                      const std::string& resultName, const std::string& unit, int	digits,
                      double expectValue, double actualValue,
                      double offsetAdj, double rngError, int &hdrflag)
{
   return 0;                   
}


int CSCTHMBTaskBase::displayDcDataFSR(std::string& testName,int &testNameflag,
                      const std::string& resultName, const std::string& unit, int	digits,
                      double expectValue, double actualValue,
                      double fsrError, double fsRange,int &hdrflag)
{
  return 0;
}

                      

////////////////////////////////////////////////////////////////////////////////
//
// Description: This will display the result for measurements,
// 		same output format as displazDcDate, only with absolute limits as parameter
//		unsymetric limits are possible
//
// Arguments:
//    INPUT:
//		int channel,		-- channelnr show CHxxx; write blanks if chnr < 0
//		std::string testName,	-- name of teststep
//              int    &testNameflag	-- flat to show testName  ==0 -> show teststep header and set to 1
//		std::string resultName,
//		std::string unit,	-- unit of displayed result
//		int	digits		-- nur of dipsplayed digits
//		double expectValue,	-- expected value for limit calculation
//		double actualValue,	-- real measured value
//		double highGB,		-- 100% is normal; higher values extend the specification
//		double lowGB,		-- 100% is normal; hihter values extend the specification
//		double offsetError,	-- offset error limit for calucation (if useFSRError=0)
//		double rngError,	-- range error limit in % if not fsr calculation (if useFSRError=0)
//		int useFsrError,	-- 0=measvalue relative limits;  1=fsr relative limits
//		double fsrError,	-- fsr in %
//		double fsRange		-- fsr
//		int    &hdrflag,	-- flag to keep track if header has already ==0 -> show teststep header and set to 1
//		int calVal)		-- not used yet
//    OUTPUT:
//
// Return Value:  SUCCESS or FAIL status
//		if unity test:  0=pass   else fail
//
////////////////////////////////////////////////////////////////////////////////

int CSCTHMBTaskBase::displayDcDataAbslimit( 	int channel,
					const std::string& testName,
					int   &testNameflag,
					const std::string& resultName,
					const std::string& unit,
					int	digits,
					double actualValue,
					double vLoLimit,
					double vHiLimit,
					int    &hdrflag,
					int calVal)

{

//   int cResult = keDiagErrorCode_Success;
   int	cresultFail   = 0;
   stringstream sout;

//   if(!calVal){//no cal values
//      noCalError = NO_CALIBRATION_ERROR_MULTIPLIER; //more error room WITHOUT cal values
//   }
   //use noCalError multiplier x offset error??

   newMsg();
   if ( actualValue > vHiLimit+1e-15 ||  actualValue < vLoLimit-1e-15 ){
       cresultFail = 1;
      setFail();
   }

   if( 1 ){
      if(hdrflag == 0){
         //print header only once
         printDCMeasureHdr();
         hdrflag = 1;//set the flag so header is not printed again
      }

      msg() <<slot()<<" ";

      msg().setf(ios::fixed);
      msg().unsetf(ios::right);	//default to right justified
      msg().setf(ios::left);	//set to left justified
      if (testNameflag==0) {
	msg() <<setw(15)<<setfill(' ' )<<testName;
      	testNameflag=1;		//show only once
	}
	else msg() <<setw(15)<<setfill(' ' ) << " ";
      if (channel<0) msg() <<setw(6)<<setfill(' ') << " ";
      	else msg() <<" CH"<<setw(3)<<setfill(' ' )<<channel;

      msg() <<"|"<<setw(30)<<setfill(' ' )<<resultName;
      msg().unsetf(ios::left);//reset left justified

      msg().setf(ios::right);//default to right justified
      msg() <<"|"<< setw(12)<<setprecision(digits)<< normToUnit (unit, actualValue);
      msg() <<"|"<< setw(10)<<setprecision(digits)<< normToUnit (unit, vLoLimit);
      msg() <<"|"<< setw(10)<<setprecision(digits)<< normToUnit (unit, vHiLimit);

      msg().unsetf(ios::right);//default to right justified
//      sout.unsetf(ios::fixed);
      
      msg().setf(ios::left);//set to left justified
      msg() <<"| "<< setw(4)<<unit;
      msg().unsetf(ios::left);//reset left justified

// only in diagmode
      if (cresultFail==0) {
         msg() <<"|  PASS ";
      }
      else {
         msg() <<"| *FAIL*";
      }
      msg() << " " << graphRes(actualValue, vLoLimit, vHiLimit);
     	msg() <<endl;
      log(msg(), (cresultFail==0)?LOG_PASS:LOG_FAIL);
  }
  return (cresultFail == 0);
}



// convert normed inputValue (in V,A,Ohm) to value with unit
double CSCTHMBTaskBase::normToUnit(const std::string& unitStr,double inValue) 	// should work with Ohm
{
	double returnValue = inValue;

	if(unitStr.size())
	{
		static map<char,double>	m_conversionMap;
		
		if(m_conversionMap.size() == 0)
		{
			m_conversionMap['m'] = 1e3;
			m_conversionMap['u'] = 1e6;
			m_conversionMap['n'] = 1e9;
			m_conversionMap['p'] = 1e12;
			m_conversionMap['k'] = 1e-3;
			m_conversionMap['M'] = 1e-6;
			m_conversionMap['G'] = 1e-9;
		}

		long r = unitStr.find_first_not_of(" ");
		map<char,double>::iterator it = m_conversionMap.find( (r == -1)?unitStr[0]:unitStr[r] );
		
		if(it != m_conversionMap.end())
		{
			returnValue *= it->second;
		} 
	}
	
	return returnValue;
}

std::string CSCTHMBTaskBase::graphRes(double result, double lowLimit, double highLimit)
{
   string res = "--|-------------|--";
   double limLow = min(lowLimit, highLimit);
   double limHigh = max(lowLimit, highLimit);
   double limDiff = abs(limHigh - limLow);
   double lowLimMax = limLow - limDiff * 0.1;
   double highLimMax = limHigh + limDiff * 0.1;
   
   if(result <= limLow) {
      if(result <= lowLimMax) {
         res[0] = '<';
      } else {
         int idx1 = static_cast<int>((3.0 / (limLow - lowLimMax)) * (result - lowLimMax));
         idx1 = min(idx1, 2);
         res[idx1] = '*';
      }
   } else if(result >= limHigh) {
      if(result >= highLimMax) {
         res[18] = '>';
      } else {
        int idx1 = static_cast<int>((3.0 / (highLimMax - limHigh)) * (result - limHigh));
        idx1 = min(2, idx1);
        res[idx1+16] = '*';
      }
   } else {
      int idx1 = static_cast<int>((13.0 / limDiff) * (result - limLow));
      idx1 = min(13, idx1);
      res[idx1+3] = '*';
   }
   return res;
}













