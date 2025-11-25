//************************************************************************
//                                                                        
// File Name: UT_ServicesPPMU.cpp                                                                      
//------------------------------------------------------------------------
//                                                                        
//   Copyright(c) Credence Systems Inc., 2003                             
//                                                                        
//   Version:       1.0                                                   
//                                                                        
//   Date:          Dec 30th 2003
//                                                                        
//   Author:        cko
//                                                                        
//   Description:   The UnitTest for Instrument Layer Pin PMU API calls.
//                  
//                                                                        
//                                                                        
//------------------------------------------------------------------------
//                                                                        
//   Change log:                                                          
//                                                                        
//   Date       Rev ID.     Author              Description               
//   --------   ----------  ------              --------------------------
//   12/30/2003    0.1      cko                  Create     
//   03/01/04 KS Add DPIN96 test code.
//                                                                                                                                 
//========================================================================
                                                                          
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
#include "OutputImpl.h"
#include "UT_ServicesUtil.h"
#include "CSCStreamHandler.h"


//<unitTestName>UT_ServicesPPMU</unitTestName>
//<unitTestFiles>
//CInstrumentType.h
//CInstrumentType.cpp
//CInstrumentManager.h
//CInstrumentManager.cpp
//DPIN128Type.cpp
//DPIN128CardImp.h
//DPIN128CardImp.cpp
//CPlanetATE.h
//CPlanetATE.cpp
//DPIN96Type.h
//DPIN96Type.cpp
//DPIN96CardImp.h
//DPIN96CardImp.cpp
//DPIN96PlanetATE.h
//DPIN96PlanetATE.cpp
//</unitTestFiles>

                                                                          
using namespace std;                                                      
using namespace csc;
using namespace CSC::DMD;                                                      
 
#define START_SCREEN    "UT_ServicesPPMU is an unit test for Instrment Layer Pin PMU API calls.\n" \
                        " Copyright(c) Credence Systems Inc., 2003"

const double DeltaValue = 1.0e-9; // Delta value for floating point value comparasion.

int result = 0;  // indicates error type
                 // result = 0;   pass
                 // result = 1; Can't detect invalid  range passing through 
                 // result = 4: Can't detect invalid values;    
                 // result = 5;  CSCErrorException error detected on DPIN96PPmuReadWriteTest()
                 // result = 10; error detected on DPIN96PPmuTest() function.
                 // result = 3; CSCErrorException error detected on main() loop;
                 // result = 2; std::domain_error error detected on main() loop;
                 

enum PPmuApiFuncName {	
    testSetForceMode = 0,
    testSetVLimitHi,
    testSetVLimitLo,
    testSetILimitHi,
    testSetILimitLo,
    testSetVForce,
    testSetIForce,
	UnknownAPIName
};

enum PPmuIRngSelect {
    CurrentIR0 = 0,
    CurrentIR1,
	CurrentIR2,
	CurrentIR3,
	CurrentIR4,
	CurrentIR5,
	CurrentIR6,
	CurrentIR7
};

void DPIN96PPmuTest ( CSCInstrumentType *pInstType, CSCRM_ResMapInterface *pRsMap );
void resMapSetup();
void APITest();
void createSigForTest( CSCInstrumentType *pInstType, CSCRM_ResMapInterface *pRsMap, csc::SignalID &sigNo );
void DPIN96PPmuReadWriteTest( CSCInstrumentType *pInstType, CSCRM_ResMapInterface *pRsMap, csc::SignalID uiSignal_0);
void DPIN96PPmuBoundaryCheck( CSCInstrumentType *pInstType, csc::SignalID sigID);
void testValidValueOnVR2(CSCInstrumentType *pInstType, csc::SignalID sigID, PPmuApiFuncName whichAPI, double value);
void testValidValueOnVR0(CSCInstrumentType *pInstType, csc::SignalID sigID, PPmuApiFuncName whichAPI, double value);
void testValidValueOnVR1(CSCInstrumentType *pInstType, csc::SignalID sigID, PPmuApiFuncName whichAPI, double value);
void testValidVoltage(CSCInstrumentType *pInstType, csc::SignalID sigID, PPmuApiFuncName whichAPI);
void testValidVRange(CSCInstrumentType *pInstType, csc::SignalID sigID, PPmuApiFuncName whichAPI, double range);
void testValidCurrent(CSCInstrumentType *pInstType, csc::SignalID sigID, PPmuApiFuncName whichAPI);
void testValidIRange(CSCInstrumentType *pInstType, csc::SignalID sigID, PPmuApiFuncName whichAPI, double range);
void testValidValueOnIRng(CSCInstrumentType *pInstType, csc::SignalID sigID, PPmuApiFuncName whichAPI, PPmuIRngSelect IRngSelect, double value);

void    openFile(const string& sFileName, fstream& stream, bool bWriteAccess)
{
    if (bWriteAccess)
        stream.open(sFileName.c_str(), fstream::out | fstream::binary);
    else
        stream.open(sFileName.c_str(), fstream::in | fstream::binary);
    if (!stream.is_open())
    {
        char    buf[256];
        if (bWriteAccess)
            sprintf(buf, "Can't open %s file for writing!", sFileName.c_str());
        else
            sprintf(buf, "Can't open %s file for reading!", sFileName.c_str());
        throw domain_error(buf);
    }
}

void resMapSetup() {

  vector<UINT32> vec_mod;
  vector<UINT32> vec_slot;
  vector<UINT32> vec_brdOffset;
  vector<csc::teInstrumentType> vec_instType;
  UT_ServicesUtil util;
  
  if( util.getTestHeadConfigMapByInstType( csc::keInstrumentType_DPin96, vec_mod, vec_slot ) == false ) {
    cerr << "Error: UT_ServicesUtil::getTestHeadConfigMapByInstType() " << endl;
    return; 
  }

  vector<UINT32>::iterator iter;
  UINT32 i =0;
  for( iter = vec_slot.begin(); iter != vec_slot.end(); ++iter ) {
    vec_brdOffset.push_back(i++);
    vec_instType.push_back(csc::keInstrumentType_DPin96 );
  }

  util.createDiagonalResMap(vec_mod, vec_slot, vec_instType, vec_brdOffset);
  
}
                                                
int main(int argc, char* argv[])
{
    int result = 0;
    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
    //CSCRM_ServicesResMapInterfaceImpl* pResMap =CSCRM_ServicesResMapInterfaceImpl::getInterface();
    CSCOutputHandler *streamHandler = new CSCStreamHandler;

    msg->addHandler(streamHandler);
    result = 0;

    try {

        CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
        pIManager->initIM();
        pIManager->initInstruments();
        pIManager->initCleanup();
        resMapSetup();
        APITest();
    } 
    catch (CSCErrorException &e ){
        result = 3;
	    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        msg->output(csc::Error_T, e.getMessage().c_str());
        msg->output(csc::Error_T, "UT_ServicesPPMU unit test fail.\n");
    } 
    catch (std::domain_error &ex){
            cout << "UT_ServicesPPMU unit test fail " << endl;
            result = 2;
    }

    if( result == 0 ) {
        cout << "UT_ServicesPPMU Unit Test is PASS " << endl;

    } else {
        cout << "UT_ServicesPPMU Unit Test is FAIL " << endl;
    }

    return result;
}

void APITest()
{
    CSCInstrumentType *pInstrumentType = 0;
    CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    CSCRM_ResMapInterface *pRsMap      = pResMapIfImpl->getResMapInterface();    
    csc::UINT32 instTypeCount          = pRsMap->getInstrumentTypeCount();
    csc::UINT32 i                      = 0;
    csc::InstrumentTypeID instrumentType_ID;

    for( i=0; i < instTypeCount; ++i ) {
        CSCRM_InstrumentTypeInfo *pInsTypeInfo= pRsMap->getInstrumentTypeInfo( i ); 
        instrumentType_ID = createInstrumentTypeID(pInsTypeInfo->getType(), 0);

        switch( getInstrumentType(instrumentType_ID) ){ // from idTranslations.h
            case csc::keInstrumentType_DPin96:
                pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( pInsTypeInfo->getType());               
                DPIN96PPmuTest(pInstrumentType, pRsMap);               
                break;
                
            default:
                break;
        }
    }   
}

// Create signals to use for DPIN96 instrument type test
void createSigForTest( CSCInstrumentType *pInstType,
					   CSCRM_ResMapInterface *pRsMap, 
					   csc::SignalID &sigNo )    
{
	csc::UINT32 sigIndex =0;
    int instTypeCount = pRsMap->getInstrumentTypeCount();
    csc::ResID  resID    = 0;
    csc::Site   site     = 0;
    csc::Channel channel = 0;
    csc::UINT32 sigCount = 0;
    csc::SignalID     uiSignal   = 0;
    csc::SignalID     uiSignal_0 = 0;
    csc::SignalID     uiSignal_1 = 0;

    CSCRM_SigChannelPairs *pSigChannelPairs;
   
    vector<csc::Site> *pSiteVec = pRsMap->getQualifiedSites();   
       
    site = pSiteVec->at(0); // only test first site

    for( int i = 0; i < instTypeCount; ++i ) {
        CSCRM_InstrumentTypeInfo *pInsTypeInfo= pRsMap->getInstrumentTypeInfo( i ); 
        vector<csc::ResID > *pResIDVec = 0;
        
        switch( pInsTypeInfo->getType() ){
            case csc::keInstrumentType_DPin96:
                pResIDVec= pInsTypeInfo->getResourceIDs();
                if( !pResIDVec->empty() ){
                    resID = pResIDVec->at(0);   // Test first resource
                    pSigChannelPairs = pRsMap->getSignalChannel( resID, site );
                    sigCount = pSigChannelPairs->getCount();

                    for( sigIndex = 0; sigIndex < sigCount; sigIndex++ ){
                        pSigChannelPairs->getPair(sigIndex, uiSignal, channel );
                        if( sigIndex == 0 ){
                            uiSignal_0 = uiSignal;
                        }
                        if( sigIndex == 1 ){
                            uiSignal_1 = uiSignal;
                        }
                    }                 
                }
                break;

            default:
                break; 
        }
    }

	sigNo = uiSignal_0;
}

void DPIN96PPmuTest( CSCInstrumentType *pInstType, CSCRM_ResMapInterface *pRsMap )    
{
	csc::SignalID sigNo = 0;

	// 4/15/04
	// By now, only do Online or Offline test, not DSIM simulation test 
	// which is done on UT_DPIN96CardImpDC.
    if( UT_ServicesUtil::isOnline() ){
        cout << "*** DPIN96 Instrument PPmu Services Layer Online Unit Test *** " << endl;
    } 
    else {
        cout << "*** DPIN96 Instrument PPmu Services Layer Offline Unit Test *** " << endl;
    }

	// Create a signal to do the test
    createSigForTest( pInstType, pRsMap, sigNo);

    // Pin PMU API Basic write/read test
    DPIN96PPmuReadWriteTest(pInstType, pRsMap, sigNo);
    
    // Pin PMU API passing parameter boundary check
	DPIN96PPmuBoundaryCheck(pInstType, sigNo);

}


void DPIN96PPmuBoundaryCheck( CSCInstrumentType *pInstType, csc::SignalID sigID)
{
    cout << "Pin PMU API setter boundary check:" << endl;
    
    // Test  valid voltage range / voltage value. 
    cout << "Test setVLimitHi() valid passing paratemters: voltage rangee and voltage value." << endl;
    testValidVoltage(pInstType, sigID, testSetVLimitHi);
    
    cout << "Test setVLimitLo() valid passing paratemters: voltage rangee and voltage value." << endl;
    testValidVoltage(pInstType, sigID, testSetVLimitLo);

    cout << "Test setVForce() valid passing paratemters: voltage rangee and voltage value." << endl;
	testValidVoltage(pInstType, sigID, testSetVForce);

    // Test valid current range/min/max values
    cout << "Test setILimitHi() valid passing paratemters: current rangee and min/max current value." << endl;
    testValidCurrent(pInstType, sigID, testSetILimitHi);

    cout << "Test setILimitLo() valid passing paratemters: current rangee and min/max current value." << endl;
    testValidCurrent(pInstType, sigID, testSetILimitLo);

    cout << "Test setIForce() valid passing paratemters: current rangee and min/max current value." << endl;
    testValidCurrent(pInstType, sigID, testSetIForce);

    cout << "  Pin PMU API setter boundary check is complete." << endl;
}


void DPIN96PPmuReadWriteTest( CSCInstrumentType *pInstType, CSCRM_ResMapInterface *pRsMap, csc::SignalID uiSignal_0)
{    
    CSCForceMode fMode;
    double vRange = 0.0;
    double iRange = 0.0;
    double setValue = 0.0;
	double getValue = 0.0;
    csc::Site site = 0;

    vector<csc::Site> *pSiteVec = pRsMap->getQualifiedSites();   
       
    site = pSiteVec->at(0); // only test first site

    try {   
        // set/get force mode
        fMode = IFVM;
        pInstType->setPPmuForceMode(uiSignal_0, fMode);
        cout << "Set PPMU to 'Force current, measure voltage' mode." << endl;
        fMode = UNKNOWN_FORCEMODE;
        cout << "Read back Pin PMU Force mode setup." << endl;
        pInstType->getPPmuForceMode(uiSignal_0, fMode);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(fMode == IFVM) {
            cout << "PASS: Read back force mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back Drive Mode is not equal to the setup." << endl;
        }
        cout << endl;
        //}
		 
	fMode = VFIM;
        pInstType->setPPmuForceMode(uiSignal_0, fMode);
        cout << "Set PPMU to 'Force voltage, measure current' mode." << endl;
        fMode = UNKNOWN_FORCEMODE;
        cout << "Read back Pin PMU Force mode setup." << endl;
        pInstType->getPPmuForceMode(uiSignal_0, fMode);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(fMode == VFIM) {
            cout << "PASS: Read back force mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back Drive Mode is not equal to the setup." << endl;
        }
        cout << endl;
        //}

        fMode = IFIM;
        pInstType->setPPmuForceMode(uiSignal_0, fMode);
        cout << "Set PPMU to 'Force current, measure current' mode." << endl;
        fMode = UNKNOWN_FORCEMODE;
        cout << "Read back Pin PMU Force mode setup." << endl;
        pInstType->getPPmuForceMode(uiSignal_0, fMode);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(fMode == IFIM) {
            cout << "PASS: Read back force mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back Drive Mode is not equal to the setup." << endl;
        }
        cout << endl;
        //}
		 
        fMode = VFVM;
        pInstType->setPPmuForceMode(uiSignal_0, fMode);
        cout << "Set PPMU to 'Force voltage, measure voltage' mode." << endl;
        fMode = UNKNOWN_FORCEMODE;
        cout << "Read back Pin PMU Force mode setup." << endl;
        pInstType->getPPmuForceMode(uiSignal_0, fMode);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(fMode == VFVM) {
            cout << "PASS: Read back force mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back Drive Mode is not equal to the setup." << endl;
        }
        cout << endl;
        //}
		 
        fMode = RFVM;
        pInstType->setPPmuForceMode(uiSignal_0, fMode);
        cout << "Set PPMU to 'Force resistive, measure voltage' mode." << endl;
        fMode = UNKNOWN_FORCEMODE;
        cout << "Read back Pin PMU Force mode setup." << endl;
        pInstType->getPPmuForceMode(uiSignal_0, fMode);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(fMode == RFVM) {
            cout << "PASS: Read back force mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back Drive Mode is not equal to the setup." << endl;
        }
        cout << endl;
        //}
		 
        fMode = RFIM;
        pInstType->setPPmuForceMode(uiSignal_0, fMode);
        cout << "Set PPMU to 'Force resistive, measure current' mode." << endl;
        fMode = UNKNOWN_FORCEMODE;
        cout << "Read back Pin PMU Force mode setup." << endl;
        pInstType->getPPmuForceMode(uiSignal_0, fMode);
        // Only done at online mode
        //if( UT_ServicesUtil::isOnline() ) {        
        if(fMode == RFIM) {
            cout << "PASS: Read back force mode is equal to the setup. \n" << endl;
        }
        else {
            cout << "FAIL: Read back Drive Mode is not equal to the setup." << endl;
        }
        cout << endl;
        //}
		 
	// set/get voltage high limit
        vRange = 8.0;
        setValue = 1.5;
        pInstType->setPPmuVHighLimit(uiSignal_0, vRange, setValue);
        cout << "PPMU high voltage limit sets to: " << (double)setValue << endl;
        getValue = 0.0;
        pInstType->getPPmuVHighLimit(uiSignal_0, getValue);
        cout << "PPMU high voltage limit read back from HW is: " << (double)getValue << endl;
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
        if((getValue <= setValue + DeltaValue) || 
           (getValue >= setValue - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW." << endl;
        }
        
        getValue = 0.0;
        pInstType->getPPmuLimitVRange(uiSignal_0, getValue);
        cout << "PPMU voltage high limit range read back from HW is: " << (double)getValue << endl;
        if((getValue <= vRange + DeltaValue) || 
           (getValue >= vRange - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW." << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW." << endl;
        }
        cout << endl;
        //} 

        // set/get voltage low limit
        vRange = 8.0;
        setValue = 0.5;
        pInstType->setPPmuVLowLimit(uiSignal_0, vRange, setValue);
        cout << "PPMU low voltage limit sets to: " << (double)setValue << endl;
        getValue = 0.0;
        pInstType->getPPmuVHighLimit(uiSignal_0, getValue);
        cout << "PPMU low voltage limit read back from HW is: " << (double)getValue << endl;
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
        if((getValue <= setValue + DeltaValue) || 
           (getValue >= setValue - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW." << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW." << endl;
        }

        getValue = 0.0;
        pInstType->getPPmuLimitVRange(uiSignal_0, getValue);
        cout << "PPMU voltage low limit range read back from HW is: " << (double)getValue << endl;
        if((getValue <= vRange + DeltaValue) || 
           (getValue >= vRange - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW." << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW." << endl;
        }
        cout << endl;
        //} 

        // set/get current high limit
        iRange = 2.0e-3;       // 2 mA
        setValue = 1.2e-3;
        pInstType->setPPmuIHighLimit(uiSignal_0, iRange, setValue);
        cout << "PPMU high current limit sets to: " << (double)setValue << endl;
        getValue = 0.0;
        pInstType->getPPmuIHighLimit(uiSignal_0, getValue);
        //if( UT_ServicesUtil::isOnline()== true ) {
        pInstType->getPPmuIHighLimit(uiSignal_0, getValue);
        cout << "PPMU high current limit read back from HW is: " << setValue << endl;
        if((getValue <= setValue + DeltaValue) || 
           (getValue >= setValue - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW.\n" << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW?????\n" << endl;
        }

        getValue = 0.0;
        pInstType->getIRange(uiSignal_0, getValue);
        cout << "Test getIRange() API." << endl; 
        cout << "The range setting for PPMU high current limit is: " << (double)getValue << endl;
        if((getValue <= iRange + DeltaValue) || 
           (getValue >= iRange - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW." << endl;
                
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW." << endl;
        }
        cout << endl;
        //}

        // set/get current low limit
        iRange = 512.0e-6;       // 512 uA
        setValue = 350.0e-6;
        pInstType->setPPmuILowLimit(uiSignal_0, iRange, setValue);
        cout << "PPMU low current limit sets to: " << (double)setValue << endl;
        getValue = 0.0;
        //if( UT_ServicesUtil::isOnline()== true ) {
            // this API can not run in offline
            pInstType->getPPmuILowLimit(uiSignal_0, getValue);
            cout << "PPMU low current limit read back from HW is: " << (double)getValue << endl;
            if((getValue <= setValue + DeltaValue) || 
               (getValue >= setValue - DeltaValue)){
                cout << "PASS: The read back value is equal to the data written to the HW." << endl;
            }
            else {
                cout << "FAIL: The read back value is not equal to the data written to the HW" << endl;
            }
            getValue = 0.0;
            pInstType->getIRange(uiSignal_0, getValue);
            cout << "Test getIRange() API.\n" << endl; 
            cout << "The range setting for PPMU low current limit is: " << (double)getValue << endl;
            if((getValue <= iRange + DeltaValue) || 
               (getValue >= iRange - DeltaValue)){
                cout << "PASS: The read back value is equal to the data written to the HW." << endl;
            }
            else {
                cout << "FAIL: The read back value is not equal to the data written to the HW" << endl;
            }
            cout << endl;
        //}

        // Test setVForce
        vRange = 8.0;
        setValue = 2.2;
        pInstType->setVForce(uiSignal_0, vRange, setValue);
        cout << "Set Force Voltage to  " << (double)setValue << endl;
        getValue = 0.0;
        pInstType->getVForce(uiSignal_0, getValue);
        // Only compare the readback value if it is online mode.
        //if( UT_ServicesUtil::isOnline() ){
            cout << "Force Voltage value read back from HW is: " << getValue << endl;
            if((getValue <= setValue + DeltaValue) || 
               (getValue >= setValue - DeltaValue)){
                cout << "PASS: The read back value is equal to the data written to the HW." << endl;
            }
            else {
                cout << "FAIL: The read back value is not equal to the data written to the HW." << endl;
            }
            cout << endl;

        getValue = 0.0;
        pInstType->getForceClampVRange(uiSignal_0, getValue);
        cout << "Read back vforce range via getForceClampVRange()." << endl; 
        cout << "The range setting for PPMU force voltage is: " << (double)getValue << endl;
        if((getValue <= vRange + DeltaValue) || 
           (getValue >= vRange - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW." << endl;
                
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW." << endl;
        }
        cout << endl;
        //} 

        // Test setIForce()
        iRange = 32.0e-6;   // 32 uA
        setValue = 10.0e-6;
        pInstType->setIForce(uiSignal_0, iRange, setValue);
        cout << "Set Force current to  \n" << (double)setValue << endl;
        getValue = 0.0;
        //if( UT_ServicesUtil::isOnline() ){
        pInstType->getIForce(uiSignal_0, getValue);
        cout << "Force current value read back from HW is: " << (double)getValue << endl;
        if((getValue <= setValue + DeltaValue) || 
           (getValue >= setValue - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW." << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW" << endl;
        }
        getValue = 0.0;
        pInstType->getIRange(uiSignal_0, getValue);
        cout << "Test getIRange() API." << endl; 
        cout << "The range setting for forcing current is: " << (double)getValue << endl;
        if((getValue <= iRange + DeltaValue) || 
           (getValue >= iRange - DeltaValue)){
            cout << "PASS: The read back value is equal to the data written to the HW." << endl;
        }
        else {
            cout << "FAIL: The read back value is not equal to the data written to the HW." << endl;
        }
        cout << endl;
        //}
        
        // connect
        CSCConnectStatus connectStatus;
        pInstType->connectPPmu(uiSignal_0);
        cout << "Connect specified Pin PMU. \n";
        cout << "Read back Pin PMU connection setup via getPPmuConnectStatus()." << endl;
        pInstType->getPPmuConnectStatus(uiSignal_0, connectStatus);        
        if(connectStatus == CONNECT) {
		    cout << "PASS: Pin PMU connection read back is equal to the setup. " << endl; 	      	
		}
		else {
            cout << "FAIL: Pin PMU connection read back IS NOT equal to the setup." << endl;
	    }
        cout << endl;
		
        // connectByPattern
        pInstType->connectPPmuByPattern(uiSignal_0);
        cout << "ConnectByPattern specified Pin PMU. \n";
        cout << "Read back Pin PMU connection setup via getPPmuConnectStatus()." << endl;
        pInstType->getPPmuConnectStatus(uiSignal_0, connectStatus);        
        if(connectStatus == CONNECT_PATTERN) {
		    cout << "PASS: Pin PMU connection read back is equal to the setup. " << endl; 	      	
		}
		else {
            cout << "FAIL: Pin PMU connection read back IS NOT equal to the setup." << endl;
	    }
        cout << endl;
		
        // disconnect
        pInstType->disconnectPPmu(uiSignal_0);
        cout << "Disconnect specified Pin PMU. \n";
        cout << "Read back Pin PMU connection setup via getPPmuConnectStatus()." << endl;
        pInstType->getPPmuConnectStatus(uiSignal_0, connectStatus);        
        if(connectStatus == DISCONNECT) {
		    cout << "PASS: Pin PMU connection read back is equal to the setup. " << endl; 	      	
		}
		else {
            cout << "FAIL: Pin PMU connection read back IS NOT equal to the setup." << endl;
	    }
        cout << endl;

        // Turn on ppmu
        CSCPinPMUStatus ppmuStatus;
        pInstType->turnOnPPmu(uiSignal_0);
        cout << "Turn on specified Pin PMU. \n";
        cout << "Read back Pin PMU On/Off setup via getPPmuStatus()." << endl;
        pInstType->getPPmuStatus(uiSignal_0, ppmuStatus);        
        if(ppmuStatus == PINPMU_ON) {
		    cout << "PASS: Pin PMU On/Off status read back is equal to the setup. " << endl; 	      	
		}
		else {
            cout << "FAIL: Pin PMU On/Off status read back IS NOT equal to the setup." << endl;
	    }
        cout << endl;

        // Turn off ppmu
        pInstType->turnOffPPmu(uiSignal_0);
        cout << "Turn off specified Pin PMU. \n";
        cout << "Read back Pin PMU On/Off setup via getPPmuStatus()." << endl;
        pInstType->getPPmuStatus(uiSignal_0, ppmuStatus);        
        if(ppmuStatus == PINPMU_OFF) {
		    cout << "PASS: Pin PMU On/Off status read back is equal to the setup. " << endl; 	      	
		}
		else {
            cout << "FAIL: Pin PMU On/Off status read back IS NOT equal to the setup." << endl;
	    }
        cout << endl;

        // Test getPPmuFailStatus()  
        CSCControlFlags failstatus = FAIL;  // given wrong status
        cout << "Test getPPmuFailStatus() API." << endl;
        //if( UT_ServicesUtil::isOnline() == true ) {       
            // this api works on online only
        pInstType->getPPmuFailStatus(uiSignal_0, failstatus);
        if(failstatus == FAIL) {
            cout << "Read back PPmu test status: FAIL. \n";
        }
        else if(failstatus == PASS) {
            cout << "Read back PPmu test status: PASS \n";
        }
        else {
            cout << "Read back PPmu test status: UNKNOWN \n";
        }
        cout << endl;
        //}

        // Test getPPmuFailSignals()
        cout << "Test getPPmuFailSignals() API." << endl;
        //if( UT_ServicesUtil::isOnline() == true ) {
        vector<csc::SignalID> failSignalList;
        if(!failSignalList.empty()) {
            failSignalList.clear();
        }
        // API doesn't work on offline
        pInstType->getPPmuFailSignals(uiSignal_0, failSignalList);
        if(!failSignalList.empty()) {   
            for(unsigned int i = 0; i < failSignalList.size(); ++i){
                cout << "PPMU test fail signal: " << failSignalList[i] << "   " << endl;    
            }
        }
        cout << endl;
        //}

        // Test getPPmuFailSites()
        cout << "Test getPPmuFailSites()." << endl;
        //if( UT_ServicesUtil::isOnline() == true ) {
            vector<csc::Site> failSiteList;
            // API doesn't work on offline
            pInstType->getPPmuFailSites(uiSignal_0, failSiteList);
            if(!failSiteList.empty()) {   
                cout << "PPMU test fail sites are: ";
                for(unsigned int i = 0; i < failSiteList.size(); ++i){
                    cout << "  " << failSiteList[i] << "   ";    
                }
                cout << endl;
            }
        //}

        // Test getPPmuFailStatusBySite()
        cout << "Test getPPmuFailStatusBySite()." << endl;
        //if( UT_ServicesUtil::isOnline() == true ) {
            site = pSiteVec->at(0);    // first site
            failstatus = FAIL;  // given wrong status
            // API doesn't work on offline
            pInstType->getPPmuFailStatusBySite(uiSignal_0, site, failstatus);
            if(failstatus == PASS) {
                cout << "PPMU test fail status at site " << site << " is PASS.\n" << endl;
            }
            else {
                cout << "PPMU test fail status at site " << site << " is FAIL.\n" << endl;
            }
        //}

        // Test getPPmuFailSignalsBySite()
        cout << "Test getPPmuFailSignalBySite()." << endl;
        //if( UT_ServicesUtil::isOnline() == true ) {
            site = pSiteVec->at(0);    // first site
            
            if(!failSignalList.empty()) {
                failSignalList.clear();
            }

            // API doesn't work on offline
            pInstType->getPPmuFailSignalsBySite(uiSignal_0, site, failSignalList);
            if(!failSignalList.empty()) { 
                cout << "PPMU test fail signals at site are: " << site;
                for(unsigned int i = 0; i < failSignalList.size(); ++i){
                    cout << " " << failSignalList[i] << "   " << endl;    
                }
                cout << endl;
            }
            cout << endl;
        //}
                  
       // get ppmu voltage limit range
       //if( UT_ServicesUtil::isOnline() == true ) {
           // online only
       //    vRange = 0.0;
       //    pInstType->getPPmuLimitVRange(uiSignal_0, vRange);
       //    cout << "Pin PMU voltage limit range setup read back from HW is: " << vRange << endl;
       //}

    } 
    catch (CSCErrorException &e ){
        cout << "DPIN96 Pin PMU API Read/Write Unit Test Fail." << endl;
        result = 6;
        //CSCOutputImpl *msg = CSCOutputImpl::getInstance();
        //msg->output(csc::Error_T, e.getMessage().c_str());
        //char buf[128];
        //sprintf(buf, "DPIN128 PPMU Test Fail");
        //throw domain_error(buf);       
            
    } 
}

void testValidCurrent(CSCInstrumentType *pInstType, csc::SignalID sigID, PPmuApiFuncName whichAPI)
{
	double rngValue = 0.0;
	//double data = 0.0;
	double minValue = 0.0;
	double maxValue = 0.0;

	cout << "DC Levels API setter boundary check:" << endl;
    
    cout << "   Valid Current range, valid min/max value test" << endl;

	// IR0  2.0ua
	rngValue = 2.1e-6; 
	cout << "Test 2.0uA current range." << endl;
	testValidIRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 2.0uA current range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 2.0uA current range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 2.0 uA range." << endl;
    minValue = -2.0e-6 - 2.0e-6 * 0.1;  // use 10% of current range as offset. 
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR0, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 2.0 uA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 2.0uA range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 2.0uA range." << endl;
    maxValue = 2.0e-6 + 2.0e-6 * 0.15;  // use 15% of current range as offset.
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR0, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 2.0 uA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 2.0 uA range." << endl;
	}
	cout << endl;
    
    // IR1 8.0uA range
    rngValue = 7.5e-6; 
	cout << "Test 8.0uA current range." << endl;
	testValidIRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 8.0uA current range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 8.0uA current range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 8.0 uA range." << endl;
    minValue = -8.0e-6 - 8.0e-6 * 0.1;  // use 10% of current range as offset. 
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR1, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 8.0 uA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 8.0uA range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 8.0uA range." << endl;
    maxValue = 8.0e-6 + 8.0e-6 * 0.15;  // use 15% of current range as offset.
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR1, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 8.0 uA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 8.0 uA range." << endl;
	}
	cout << endl;

    // IR2 32.0uA range
	rngValue = 29.0e-6; 
	cout << "Test 32.0uA current range." << endl;
	testValidIRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 32.0uA current range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 32.0uA current range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 32.0 uA range." << endl;
    minValue = -32.0e-6 - 32.0e-6 * 0.1;  // use 10% of current range as offset. 
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR2, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 32.0 uA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 32.0uA range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 32.0uA range." << endl;
    maxValue = 32.0e-6 + 32.0e-6 * 0.15;  // use 15% of current range as offset.
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR2, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 32.0 uA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 32.0 uA range." << endl;
	}
	cout << endl;
    
	// IR3 128.0uA range
    rngValue = 129.0e-6; 
	cout << "Test 128.0uA current range." << endl;
	testValidIRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 128.0uA current range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 128.0uA current range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 128.0 uA range." << endl;
    minValue = -128.0e-6 - 128.0e-6 * 0.1;  // use 10% of current range as offset. 
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR3, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 128.0 uA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 128.0uA range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 128.0uA range." << endl;
    maxValue = 128.0e-6 + 128.0e-6 * 0.15;  // use 15% of current range as offset.
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR3, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 128.0 uA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 128.0 uA range." << endl;
	}
	cout << endl;


    // IR4 512.0uA range
    rngValue = 511.9e-6; 
	cout << "Test 512.0uA current range." << endl;
	testValidIRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 512.0uA current range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 512.0uA current range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 512.0 uA range." << endl;
    minValue = -512.0e-6 - 512.0e-6 * 0.1;  // use 10% of current range as offset. 
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR4, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 512.0 uA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 512.0uA range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 512.0uA range." << endl;
    maxValue = 512.0e-6 + 512.0e-6 * 0.15;  // use 15% of current range as offset.
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR4, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 512.0 uA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 512.0 uA range." << endl;
	}
	cout << endl;


    // IR5 2.0mA range
    rngValue = 2.1e-3; 
	cout << "Test 2.0mA current range." << endl;
	testValidIRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 2.0mA current range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 2.0mA current range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 2.0mA range." << endl;
    minValue = -2.0e-3 - 2.0e-3 * 0.1;  // use 10% of current range as offset. 
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR5, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 2.0 mA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 2.0 mA range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 2.0 mA range." << endl;
    maxValue = 2.0e-3 + 2.0e-3 * 0.15;  // use 15% of current range as offset.
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR5, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 2.0 mA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 2.0 mA range." << endl;
	}
	cout << endl;


	// IR6 8.0mA range
    rngValue = 8.01e-3; 
	cout << "Test 8.0mA current range." << endl;
	testValidIRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 8.0mA current range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 8.0mA current range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 8.0mA range." << endl;
    minValue = -8.0e-3 - 8.0e-3 * 0.1;  // use 10% of current range as offset. 
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR6, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 8.0 mA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 8.0 mA range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 8.0 mA range." << endl;
    maxValue = 8.0e-3 + 8.0e-3 * 0.15;  // use 15% of current range as offset.
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR6, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 8.0 mA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 8.0 mA range." << endl;
	}
	cout << endl;

	// IR7 32.0mA range
	rngValue = 31.91e-3; 
	cout << "Test 32.0mA current range." << endl;
	testValidIRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 32.0mA current range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 32.0mA current range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 32.0mA range." << endl;
    minValue = -32.0e-3 - 32.0e-3 * 0.1;  // use 10% of current range as offset. 
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR7, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 32.0 mA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 32.0 mA range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 32.0 mA range." << endl;
    maxValue = 32.0e-3 + 32.0e-3 * 0.15;  // use 15% of current range as offset.
    testValidValueOnIRng(pInstType, sigID, whichAPI, CurrentIR7, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 32.0 mA range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 32.0 mA range." << endl;
	}
	cout << endl;

}


// Validate voltage range and voltage value passing to DC Levels API functions.
// Valid voltage ranges are: 
// range 4.0v, min = -0.5v / max = 3.5v
// rnage 8.0v, min = -1.0v / max = 7.0v
// rnage 16.0v min = -2.0v / max = 14.0v
void testValidVoltage(CSCInstrumentType *pInstType, csc::SignalID sigID, PPmuApiFuncName whichAPI)
{
	double rngValue = 0.0;
	//double data = 0.0;
	double minValue = 0.0;
	double maxValue = 0.0;

	cout << "   Valid voltage range, valid min/max value test" << endl;
	//CR CSC00083499 4.0v Voltage Range no longer support 
	// Test 4.0v range 
	/*rngValue = 4.1;
	cout << "Test 4.0v range." << endl;
	testValidVRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 4.0v range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 4.0 range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 4.0 v range." << endl;
    minValue = -1.0;
    testValidValueOnVR0(pInstType, sigID, whichAPI, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 4.0v range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 4.0v range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 4.0 v range." << endl;
    maxValue = 3.8;
    testValidValueOnVR0(pInstType, sigID, whichAPI, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 4.0v range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 4.0v range." << endl;
	}
	cout << endl;*/
	
    // Test 8.0v range
    rngValue = 7.9;
	cout << "Test 8.0v range." << endl;
	testValidVRange(pInstType, sigID, whichAPI, rngValue);
    if(result == 0) {
	    cout << "PASS on 8.0v range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 8.0 range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 8.0 v range." << endl;
    minValue = -1.2;
    testValidValueOnVR1(pInstType, sigID, whichAPI, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 8.0v range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 8.0v range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 8.0 v range." << endl;
    maxValue = 7.1;
    testValidValueOnVR1(pInstType, sigID, whichAPI, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 8.0v range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 8.0v range." << endl;
	}
	cout << endl; 

	// Test 16.0v range
    rngValue = 17.0;
	cout << "Test 8.0v range." << endl;
	testValidVRange(pInstType, sigID, whichAPI, rngValue);
	if(result == 0) {
	    cout << "PASS on 16.0v range test." << endl;
	}
	if (result == 1) {
        cout << "FAIL on 16.0 range test." << endl;
	}
	cout << endl;

	cout << "Test valid minimum value on 16.0 v range." << endl;
    minValue = -2.2;
    testValidValueOnVR2(pInstType, sigID, whichAPI, minValue);
	if(result == 0) {
	    cout << "PASS on valid minimum value test on 16.0v range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid minimum value test on 16.0v range." << endl;
	}
	cout << endl;

	cout << "Test valid maximum value on 8.0 v range." << endl;
    maxValue = 14.1;
    testValidValueOnVR2(pInstType, sigID, whichAPI, maxValue);
	if(result == 0) {
	    cout << "PASS on valid maximum value test on 16.0v range." << endl;
	}
	if (result == 4) {
        cout << "FAIL on valid maximum value test on 16.0v range." << endl;
	}
	cout << endl;
    

}

void testValidVRange(CSCInstrumentType *pInstType, csc::SignalID sigID, 
					 PPmuApiFuncName whichAPI, double range)
{
    double value = 1.0;
	
    try{
        switch(whichAPI) {
		    case testSetVLimitHi:
				pInstType->setPPmuVHighLimit(sigID, range, value);
			    break;

            case testSetVLimitLo:
				pInstType->setPPmuVLowLimit(sigID, range, value);
			    break;

		    case testSetVForce:
				pInstType->setVForce(sigID, range, value);
			    break;
		    
		    default:
				cout << "Unknown API Name!" << endl;
			    break;   
		}
	}
	catch (CSCErrorServicesInvalidVRngException &e ){
        cout << "   Have detected invalid range passing through." << endl;
		result = 0;
		return;
	}

	cout << "    Can not detect invalid voltage range passing through." << endl;
	result = 1;

}

void testValidIRange(CSCInstrumentType *pInstType, csc::SignalID sigID, 
					 PPmuApiFuncName whichAPI, double range)
{
    double value = 1.0e-6; // a valid value to all the ranges
	
    try{
        switch(whichAPI) {
		    case testSetILimitHi:
				pInstType->setPPmuIHighLimit(sigID, range, value);
			    break;

            case testSetILimitLo:
				pInstType->setPPmuILowLimit(sigID, range, value);
			    break;

		    case testSetIForce:
				pInstType->setIForce(sigID, range, value);
			    break;
		    
		    default:
				cout << "Unknown API Name!" << endl;
			    break;   
		}
	}
	catch (CSCErrorServicesInvalidIRngException &e ){
        cout << "   Have detected invalid range passing through." << endl;
		result = 0;
		return;
	}

	cout << "    Can not detect invalid voltage range passing through." << endl;
	result = 1;

}


void testValidValueOnIRng(CSCInstrumentType *pInstType, csc::SignalID sigID, 
						  PPmuApiFuncName whichAPI, PPmuIRngSelect IRngSelect, 
						  double value)
{
	double range = 0.0;
	
    switch (IRngSelect) {
	    case CurrentIR0:
			range = 2.0e-6;
		    break;

        case CurrentIR1:
			range = 8.0e-6;
		    break;

	    case CurrentIR2:
			range = 32.0e-6;
		    break;

 	    case CurrentIR3:
			range = 128.0e-6;
		    break;

	    case CurrentIR4:
            range = 512.0e-6;
		    break;

	    case CurrentIR5:
            range = 2.0e-3;
		    break;

	    case CurrentIR6:
			range = 8.0e-3;
		    break;

	    case CurrentIR7:
			range = 32.0e-3;
		    break;

	    default:
			cout << "Unknown curent range defined." << endl;
		    break;

	}

    try{
        switch(whichAPI) {
		    case testSetILimitHi:
                pInstType->setPPmuIHighLimit(sigID, range, value);
			    break;

            case testSetILimitLo:
				pInstType->setPPmuILowLimit(sigID, range, value);
			    break;

		    case testSetIForce:
				pInstType->setIForce(sigID, range, value);
			    break;

		    default:
				cout << "Unknown API Name!" << endl;
			    break;   
		}		
	}
	catch (CSCErrorServicesIOutOfRngException &e ){
        cout << "   Have detected invalid current value passing through." << endl;
		result = 0;
		return;
	}

	cout << "   Can not detect invalid current value passing through." << endl;
	result = 4;


}

// 4.0v range. test valid min/max value.
void testValidValueOnVR0(CSCInstrumentType *pInstType, csc::SignalID sigID, 
					     PPmuApiFuncName whichAPI, double value)
{
    double range = 4.0;
	
    try{
        switch(whichAPI) {
		    case testSetVLimitHi:
                pInstType->setPPmuVHighLimit(sigID, range, value);
			    break;

            case testSetVLimitLo:
				pInstType->setPPmuVLowLimit(sigID, range, value);
			    break;

		    case testSetVForce:
				pInstType->setVForce(sigID, range, value);
			    break;

		    default:
				cout << "Unknown API Name!" << endl;
			    break;   
		}		
	}
	catch (CSCErrorServicesVOutOfRngException &e ){
        cout << "   Have detected invalid voltage value passing through on 4.0v range." << endl;
		result = 0;
		return;
	}

	cout << "   Can not detect invalid voltage value passing through on 4.0v range." << endl;
	result = 4;

}


// 8.0v range
void testValidValueOnVR1(CSCInstrumentType *pInstType, csc::SignalID sigID, 
					     PPmuApiFuncName whichAPI, double value)
{
	double range = 8.0;
	
    try{
        // test minimum value
        switch(whichAPI) {
		    case testSetVLimitHi:
                pInstType->setPPmuVHighLimit(sigID, range, value);
			    break;

            case testSetVLimitLo:
				pInstType->setPPmuVLowLimit(sigID, range, value);
			    break;

		    case testSetVForce:
				pInstType->setVForce(sigID, range, value);
			    break;

		    default:
				cout << "Unknown API Name!" << endl;
			    break;   
		}

	}
	catch (CSCErrorServicesVOutOfRngException &e ){
        cout << "Have detected invalid value passing through on 8.0v range." << endl;
		result = 0;
		return;
	}

	cout << "Can not detect invalid value passing through on 8.0v range." << endl;
	result = 4;

}

// 16.0v range
void testValidValueOnVR2(CSCInstrumentType *pInstType, csc::SignalID sigID, 
					     PPmuApiFuncName whichAPI, double value)
{
	double range = 16.0;
	
    try{
        
        switch(whichAPI) {
		    case testSetVLimitHi:
                pInstType->setPPmuVHighLimit(sigID, range, value);
			    break;

            case testSetVLimitLo:
				pInstType->setPPmuVLowLimit(sigID, range, value);
			    break;

		    case testSetVForce:
				pInstType->setVForce(sigID, range, value);
			    break;

		    default:
				cout << "Unknown API Name!" << endl;
			    break;   
		}

	}
	catch (CSCErrorServicesVOutOfRngException &e ){
        cout << "Have detected invalid value passing through on 16.0v range." << endl;
		result = 0;
		return;
	}

	cout << "Can not detect invalid value passing through on 16.0v range." << endl;
	result = 4;

}
