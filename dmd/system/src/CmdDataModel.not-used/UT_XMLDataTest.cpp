#include "CmdStringCollection.h"
#include "CmdDoubleCollection.h"
#include "CmdIntCollection.h"
#include "CmdLongLongCollection.h"
#include <vector>
#include <string>
//#include "Tester.h"
//#include "Exec.h"
//#include "Util.h"
#include "CmdDCLevels.h"
#include "CmdSignal.h"
#include "CmdSignalCollection.h"
#include "CmdDCLevelsCollection.h"
#include "iostream"
#include "CSCTstExecException.h"
#if !defined(_MSC_VER)
#include <sys/time.h>
#endif
#include "CmdGateTimer.h"
#include "CmdGateTimerCollection.h"
#include "CmdCharCollection.h"
#include "CmdEDAFeedback.h"
#include "CmdEDAFeedbackCollection.h"
#include "CmdWFTName.h"
#include "CmdWFTNameCollection.h"
#include "CmdScanEntry.h"
#include "CscDmdApi.h"
#include "CmdUpdateNotice.h"


/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *
 *  UT_XMLDataTest - unit test of CmdData Model
 * 
 *  Description:   The Unit Test is to test XML Data marsha and unmarshal
 *
 *   
 *  <unitTestName>UT_XMLDataTest</unitTestName>
 *  <unitTestFiles>
 *  CmdDCLevels.h
 *  CmdDCLeves.cpp
 *  CmdSignal.h
 *  CmdSignal.cpp
 *  CmdSignalCollection.h
 *  CmdSignalCollection.cpp
 *  CmdDCLevelsCollection.h
 *  CmdDCLevelsCollection.cpp
 *  CmdGateTimer.h
 *  CmdGateTimer.cpp
 *  CmdGateTimerCollection.h
 *  CmdGateTimerCollection.cpp
 *  CmdCharCollection.h
 *  CmdCharCollection.cpp
 *  CmdEDAFeedBack.h
 *  CmdEDAFeedback.cpp
 *  CmdEDAFeedbackCollection.h
 *  CmdEDAFeedbackCollection.cpp
 *  CmdWFTName.h
 *  CmdWFTName.cpp
 *  CmdWFTNameCollection.h
 *  CmdWFTNameCollection.cpp
 * 
 *  </unitTestFiles>
 *
 *  @author 
 *  @reversion 11/12/2004
 *
 *  **********************************************************************/

//CSCExec *cscExec = CSCExec::getInstance();
//CSCTester *cscTester = CSCTester::getInstance();
//CSCUtil cscUtilObj;
//CSCUtil *cscUtil = &cscUtilObj;

using namespace std;
using namespace CSC::DMD;

#if defined(_MSC_VER)
#pragma warning(disable : 4100)
#endif
int main(int argc, char *argv[])
{
    string doc;
    vector <string> data;
    vector <string>::iterator pos;
    CSCCmdResult *result, *myResult;
#if !defined(_MSC_VER)
    struct timeval  tp;
    struct timezone tzp;
    long   startTime, stopTime;
#endif

    CSCCmdResult::initXML();
    try {
        result = new CSCCmdStringCollection("myCmd");

        ((CSCCmdStringCollection *) result)->add("message1");
        ((CSCCmdStringCollection *)result)->add("message2");
        ((CSCCmdStringCollection *)result)->add("message3");
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
	doc = result->toXML();
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
	cout<<"toXML time:"<<stopTime - startTime<<endl;
#endif
	delete result;

	myResult = new CSCCmdStringCollection;
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
	myResult->parseXMLstring(doc);
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
	cout<<"parse XML time:"<<stopTime - startTime<<endl;
#endif
        data = ((CSCCmdStringCollection*)myResult)->getResult();
	if ( data.empty() != true ) {
        for ( pos = data.begin(); pos != data.end(); ++pos)
        {
	    cout <<*pos<<endl;
        }
	}
	delete myResult;

        result = new CSCCmdIntCollection("intCmd");
        ((CSCCmdIntCollection *) result)->add(10);
        ((CSCCmdIntCollection *)result)->add(20);
        ((CSCCmdIntCollection *)result)->add(30);

#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
        doc = result->toXML();
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
	cout<<"create XML time:"<<stopTime - startTime<<endl;
#endif
        delete result;
        myResult = new CSCCmdIntCollection;
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
        myResult->parseXMLstring(doc);
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
	cout<<"parse XML time:"<<stopTime - startTime<<endl;
#endif
        vector <unsigned long> idata;
        vector <unsigned long>::iterator ipos;
        idata = ((CSCCmdIntCollection*)myResult)->getResult();
        if ( idata.empty() != true ) {
            cout << "Int:"<<endl;
            for ( ipos = idata.begin(); ipos != idata.end(); ++ipos) {
                cout <<*ipos<<endl;
            }
        }
        delete myResult;

        result = new CSCCmdDoubleCollection("intCmd");
        ((CSCCmdDoubleCollection *)result)->add(100.10);
        ((CSCCmdDoubleCollection *)result)->add(200.20);
        ((CSCCmdDoubleCollection *)result)->add(300.30);
        doc = result->toXML();
        delete result;

        myResult = new CSCCmdDoubleCollection;
        myResult->parseXMLstring(doc);
        vector <double> fdata;
        vector <double>::iterator fpos;

        fdata = ((CSCCmdDoubleCollection*)myResult)->getResult();
        if ( fdata.empty() != true ) {
           cout << "Double:"<<endl;
           for ( fpos = fdata.begin(); fpos != fdata.end(); ++fpos) {
                cout <<*fpos<<endl;
                }
           }
        delete myResult;

	CSCCmdSignalCollection *signalCol = new CSCCmdSignalCollection();
                      
	CSCCmdDCLevels *dcLevel = new CSCCmdDCLevels;
        CSCCmdDCLevelsPerSignal *dcLevelPerSig = new CSCCmdDCLevelsPerSignal;
	CSCCmdSignal *signal = new CSCCmdSignal;
	CSCCmdDCLevelsCollection *dcLevels = new CSCCmdDCLevelsCollection;
        // set signal.
	signal->setName("mySig");
	signal->setID(1234);
	signal->setSlot(0, 1);
	signal->setType(SIGTYPE_IN);
        signal->setAPGMSigType(APGSIGTYPE_ADDR);
        signal->setAPGASigType(APGSIGTYPE_NA);
        signal->setAPGMRes(X0);
        signal->setAPGARes(Y1);

	CSCCmdSignal *copySignal = new CSCCmdSignal;
	*copySignal = *signal;
	signalCol->add(copySignal);

	doc = signal->toXML();


	myResult = new CSCCmdSignal;
        myResult->parseXMLstring(doc);
	cout<<"Signal Name:"<<((CSCCmdSignal*)myResult)->getName()<<endl;
	cout<<"Signal ID:"<<((CSCCmdSignal*)myResult)->getID()<<endl;
        delete myResult;

	dcLevelPerSig->setSignal(signal);
        dcLevel->addDCLevelsPerSignal(dcLevelPerSig);
        dcLevel->setName("DCLevel1");
        // set DCLevels valueMap.
        CSCCmdValueSiteMap *valMap = new CSCCmdValueSiteMap;
        valMap->setExpr("vdd*0.8");
        valMap->setValueType(cscCmdData::CSC_VIH);
        std::map<unsigned long, double> values;
        values.insert(make_pair(0, 2.5));
        values.insert(make_pair(1, 3.5));
        valMap->setValue(values);
        dcLevelPerSig->setVih(valMap);
        values.clear();
        valMap = new CSCCmdValueSiteMap;
        valMap->setExpr("vdd*0.2");
        values.insert(make_pair(0, 0.0));
        values.insert(make_pair(1, 0.1));
        valMap->setValue(values);
        valMap->setValueType(cscCmdData::CSC_VIL);
        dcLevelPerSig->setVil(valMap);
	doc = dcLevel->toXML();
        dcLevel->toXMLFile("myDCLevel");
	myResult = new CSCCmdDCLevels;
	myResult->parseXMLstring(doc);
        myResult->toXMLFile("myDCLevel1");
        delete myResult;

	dcLevels->addDCLevels(dcLevel);
	signal = new CSCCmdSignal;
	signal->setName("mySig2");
	signal->setID(2345);
	signal->setSlot(0, 1);
	signal->setType(SIGTYPE_IN);

	copySignal = new CSCCmdSignal;
	*copySignal = *signal;
	signalCol->add(copySignal);

	doc = signalCol->toXML();

	CSCCmdSignalCollection *mySigCol = new CSCCmdSignalCollection;

	mySigCol->parseXMLstring(doc);
	cout<<"Test signal collection"<<endl;
	vector <CSCCmdSignal *> mySigs = mySigCol->getSignals();
	vector <CSCCmdSignal *>::iterator pos1;
	for ( pos1 = mySigs.begin(); pos1 != mySigs.end(); ++pos1) {
		cout<<"Signal Name:"<<(*pos1)->getName()<<endl;
		cout<<"Signal ID:"<<(*pos1)->getID()<<endl;
	        cout<<"isElemental:"<<(*pos1)->isElemental()<<endl;
	}
	delete signalCol;
	delete mySigCol;

	dcLevel = new CSCCmdDCLevels;
        dcLevelPerSig = new CSCCmdDCLevelsPerSignal;
	dcLevelPerSig->setSignal(signal);
        dcLevel->addDCLevelsPerSignal(dcLevelPerSig);
        dcLevel->setName("DCLevel2"); 
        // set DCLevels valueMap. 
        valMap = new CSCCmdValueSiteMap; 
        valMap->setExpr("vdd*0.9"); 
        valMap->setValueType(cscCmdData::CSC_VIH); 
        values.clear(); 
        values.insert(make_pair(0, 2.9)); 
        values.insert(make_pair(1, 3.3)); 
        valMap->setValue(values); 
        dcLevelPerSig->setVih(valMap); 
        values.clear(); 
        valMap = new CSCCmdValueSiteMap; 
        valMap->setExpr("0.0V"); 
        values.insert(make_pair(0, 0.01)); 
        values.insert(make_pair(1, 0.12)); 
        valMap->setValue(values); 
        valMap->setValueType(cscCmdData::CSC_VIL); 
        dcLevelPerSig->setVil(valMap);

	dcLevels->addDCLevels(dcLevel);
#if !defined(_MSC_VER)
        gettimeofday(&tp, &tzp);
	startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
	doc = dcLevels->toXML();
        dcLevels->toXMLFile("myDCLevelsCol");
	delete dcLevels;
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
	cout<<"toXML time:"<<stopTime - startTime<<endl;
#endif
	myResult = new CSCCmdDCLevelsCollection;
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
	myResult->parseXMLstring(doc);
#if !defined(_MSC_VER)
	gettimeofday(&tp, &tzp);
	stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
	cout<<"parse XML time:"<<stopTime - startTime<<endl;
#endif

        vector< CSCCmdDCLevels *> results = ((CSCCmdDCLevelsCollection *)myResult)->getDCLevels();
	vector <CSCCmdDCLevels *>::iterator pos;
	for ( pos = results.begin(); pos != results.end(); ++pos ){
            cout<<"DCLevels:"<<(*pos)->getName()<<endl;
	}
	delete myResult;

    // test CSCGateTimer and CSCGateTimerCollection
	CSCCmdGateTimerCollection *timerCol = new CSCCmdGateTimerCollection("timerCollection");
	CSCCmdGateTimer *timer = new CSCCmdGateTimer;
	timer->setDelay(0.002);
	timer->setDuration(0.0005);
	timer->setTrgSrc(TIMER_SOFTWARE);
	timer->setInvert(true);

	timerCol->add(timer);

	doc = timerCol->toXML();

	CSCCmdGateTimerCollection *myTimerCol = new CSCCmdGateTimerCollection;

	myTimerCol->parseXMLstring(doc);
	cout<<"Test GateTimerCollection"<<endl;
	vector <CSCCmdGateTimer *> myTimers = myTimerCol->getResult();
	vector <CSCCmdGateTimer *>::iterator idx;
	for ( idx = myTimers.begin(); idx != myTimers.end(); ++idx) {
		cout<<"Delay:"<<(*idx)->getDelay()<<endl;
		cout<<"Duration:"<<(*idx)->getDuration()<<endl;
		cout<<"Trg Src:"<<(*idx)->getTrgSrc()<<endl;
		cout<<"Invert:"<<(*idx)->getInvert()<<endl;
    }
    delete timerCol;
    delete myTimerCol;


    // LongLongCollection Unit Test
    cout<<"Test LongLong Collection"<<endl;
    result = new CSCCmdLongLongCollection("LongLongLongCmd");
    ((CSCCmdLongLongCollection *) result)->add(0x1111111111111111ULL);
    ((CSCCmdLongLongCollection *)result)->add(0x2222222222222222ULL);
    ((CSCCmdLongLongCollection *)result)->add(0x3333333333333333ULL);

#if !defined(_MSC_VER)
    gettimeofday(&tp, &tzp);
    startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
    doc = result->toXML();
#if !defined(_MSC_VER)
    gettimeofday(&tp, &tzp);
    stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
    cout<<"create XML time:"<<stopTime - startTime<<endl;
#endif
    delete result;

    myResult = new CSCCmdLongLongCollection;
#if !defined(_MSC_VER)
    gettimeofday(&tp, &tzp);
    startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
    myResult->parseXMLstring(doc);
#if !defined(_MSC_VER)
    gettimeofday(&tp, &tzp);
    stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
    cout<<"parse XML time:"<<stopTime - startTime<<endl;
#endif
    vector <unsigned long long> lldata;
    vector <unsigned long long>::iterator llpos;
    lldata = ((CSCCmdLongLongCollection*)myResult)->getResult();
    if ( lldata.empty() != true ) {
          cout << "Long Long:"<<endl;
          for ( llpos = lldata.begin(); llpos != lldata.end(); ++llpos) {
              cout << showbase << hex <<*llpos<<endl;
          }
          cout << dec;
    }
    delete myResult;


    // CmdCharCollection Unit Test
    cout<<"Test CmdCharCollection Collection"<<endl;
    result = new CSCCmdCharCollection("CharCmd");
    ((CSCCmdCharCollection *)result)->add('A');
    ((CSCCmdCharCollection *)result)->add('B');
    ((CSCCmdCharCollection *)result)->add('C');

#if !defined(_MSC_VER)
    gettimeofday(&tp, &tzp);
    startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
    doc = result->toXML();
#if !defined(_MSC_VER)
    gettimeofday(&tp, &tzp);
    stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
    cout<<"create XML time:"<<stopTime - startTime<<endl;
#endif
    delete result;

    myResult = new CSCCmdCharCollection;
#if !defined(_MSC_VER)
    gettimeofday(&tp, &tzp);
    startTime = tp.tv_sec * 1000000 +  tp.tv_usec;
#endif
    myResult->parseXMLstring(doc);
#if !defined(_MSC_VER)
    gettimeofday(&tp, &tzp);
    stopTime = tp.tv_sec * 1000000 +  tp.tv_usec;
    cout<<"parse XML time:"<<stopTime - startTime<<endl;
#endif
    vector <char> charDataList;
    vector <char>::iterator iterChar;
    charDataList = ((CSCCmdCharCollection*)myResult)->getResult();
    if ( charDataList.empty() != true ) {
          cout << "Char:"<<endl;
          for ( iterChar = charDataList.begin(); iterChar != charDataList.end(); ++iterChar) {
              cout << *iterChar <<endl;
          }
          
    }
    delete myResult;

    // test CSCEDAFeedback and CSCEDAFeedbackCollection
	CSCCmdEDAFeedbackCollection *pEDACol = new CSCCmdEDAFeedbackCollection("EDACollection");
	CSCCmdEDAFeedback *pEDA = new CSCCmdEDAFeedback;
    string EDATag   = "_NRZ_LABEL";
    string chainStr = "_chain1";
	pEDA->setXref( EDATag );
	pEDA->setChain(chainStr);
	pEDA->setCell(4);
  
	pEDACol->add( pEDA);

	doc = pEDACol->toXML();

	CSCCmdEDAFeedbackCollection *pMyEDACol = new CSCCmdEDAFeedbackCollection;

	pMyEDACol->parseXMLstring(doc);
	cout<<"Test EDAFeedBack Collection"<<endl;
	vector <CSCCmdEDAFeedback *> pMyEDA = pMyEDACol->getResult();
	vector <CSCCmdEDAFeedback *>::iterator idxEDA;
	for ( idxEDA = pMyEDA.begin(); idxEDA != pMyEDA.end(); ++idxEDA) {
		cout<<"EDATag:"<<(*idxEDA)->getXref()<<endl;
		cout<<"Chain:"<<(*idxEDA)->getChain()<<endl;
		cout<<"Cell:"<<(*idxEDA)->getCell()<<endl;
    }
    delete pEDACol;
    delete pMyEDACol;

    // test WFTName & WFTNameCollection
    CSCCmdWFTNameCollection *pWFTNameCol = new CSCCmdWFTNameCollection("WFTNameCollection");
	CSCCmdWFTName *pWFTName = new CSCCmdWFTName;
    string strTimeName = "_RZ_";
    string strWFTName  = "_A1_";
	pWFTName->setTimeName( strTimeName );
	pWFTName->setWftName( strWFTName );
    
	pWFTNameCol->add( pWFTName );

	doc = pWFTNameCol->toXML();

	CSCCmdWFTNameCollection *pMyWFTNameCol = new CSCCmdWFTNameCollection;

	pMyWFTNameCol->parseXMLstring(doc);
	cout<<"Test WFTName Collection"<<endl;
	vector <CSCCmdWFTName *> pMyWFTName = pMyWFTNameCol->getResult();
	vector <CSCCmdWFTName *>::iterator idxWFT;
	for ( idxWFT = pMyWFTName.begin(); idxWFT != pMyWFTName.end(); ++idxWFT) {
		cout<<"timeName:"<<(*idxWFT)->getTimeName()<<endl;
		cout<<"wftName:"<<(*idxWFT)->getWftName()<<endl;

    }
    delete pWFTNameCol;
    delete pMyWFTNameCol;




   // Scan Pattern  Unit Test
    cout<<"** Test Scan Entry **"<<endl;
    CSCCmdScanEntry *pScanEntry = new CSCCmdScanEntry();
    string strScanIn  = "ScanIn";
    string strScanOut = "ScanOut";
    string strScanClk = "ScanClk";
    pScanEntry->setScanInName( strScanIn );
    pScanEntry->setScanOutName( strScanOut );
    pScanEntry->setScanClkName( strScanClk );
    pScanEntry->setScanLength( 1234567890 );
    pScanEntry->setScanInversion( 11 );
    doc = pScanEntry->toXML();
    delete pScanEntry;

    CSCCmdScanEntry *pScanEntryResult = new CSCCmdScanEntry();
    pScanEntryResult->parseXMLstring(doc);
    cout << "ScanIn:  " << pScanEntryResult->getScanInName() << endl;
    cout << "ScanOut: " << pScanEntryResult->getScanOutName() << endl;
    cout << "ScanClk: " << pScanEntryResult->getScanClkName() << endl;
    cout << "Scan Length: " << pScanEntryResult->getScanLength() << endl;
    cout << "Scan Inversion: " << pScanEntryResult->getScanInversion() << endl;
    delete pScanEntryResult;
    // Cmd update notice.
    CSCCmdUpdateNotice *cmdUpdate = new CSCCmdUpdateNotice;
    cmdUpdate->setCmdHost(csc::CSC_VISUALIZE_TOOL);
    cmdUpdate->setUpdateType(csc::CSC_TIMING);
    cmdUpdate->setSignal("All_pins");
    cmdUpdate->setPatAddr(10000);
    cmdUpdate->toTaggedXML(doc);
    delete cmdUpdate;

    CSCCmdResult *resultObj = CSCCmdResult::getObject(doc);
    if ( resultObj ) {
        cmdUpdate = dynamic_cast<CSCCmdUpdateNotice *>(resultObj);
        if ( cmdUpdate ) {
            cout<<"Cmd Host:"<<cmdUpdate->getCmdHost()<<endl;
            cout<<"Cmd Update Type:"<<cmdUpdate->getUpdateType()<<endl;
            cout<<"Cmd Update Signal:"<<cmdUpdate->getSignal()<<endl;
            cout<<"Cmd Update Pat Addr:"<<cmdUpdate->getPatAddr()<<endl;
        }
    }
    delete resultObj;
    }
    catch (CSCErrorException &e) {
	    cout<<e.getMessage()<<endl;
	    cout<<"unit test failed"<<endl;
	    return 1;
    }
    cout<<"PASS"<<endl;
    CSCCmdResult::unsetXML();
    return 0;
}
