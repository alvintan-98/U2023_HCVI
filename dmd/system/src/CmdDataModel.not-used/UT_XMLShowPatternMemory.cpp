#include <vector>
#include <string>
#include <iostream>
#include "CSCTstExecException.h"
#include "CscDmdApi.h"
#include "CmdScanEntry.h"
#include "CmdScanMemCol.h"
#include "CmdPatternEntry.h"
#include "CmdPatternMem.h"
#include "CmdPatternMemCol.h"
#include "CmdPatternBlk.h"
#include "CmdPatternBlkCol.h"
#include "CmdPatternLabel.h"
#include "CmdPatternLabelCol.h"

 /*  Copyright(C) Credence Systems Corporation 2005
 *  All rights reserved.
 *
 *  UT_XMLShowPatternMemory - unit test of CmdData Show Pattern Memory 
 * 
 *  Description:   The Unit Test is to test XML Data marsha and unmarshal
 *                 for show pattern memory classes
 *
 *   
 *  <unitTestName>UT_XMLShowPatternMemory/unitTestName>
 *  <unitTestFiles>
 *  CmdPatternMem.h
 *  CmdPatternMem.cpp
 *  CmdPatternMemCol.h
 *  CmdPatternMemCol.cpp
 *  CmdPatternBlk.h
 *  CmdPatternBlk.cpp
 *  CmdPatternBlkCol.h
 *  CmdPatternBlkCol.cpp
 *  CmdPatternLabel.h
 *  CmdPatternLabel.cpp
 *  CmdPatternLabelCol.h
 *  CmdPatternLabelCol.cpp
 *  CmdScanEntry.h
 *  CmdScanEntry.cpp
 *  CmdScanMemCol.h
 *  CmdScanMemCol.cpp 
 *  </unitTestFiles>
 *
 *  @author 
 *  @reversion 1/12/2005
 *
 *  **********************************************************************/
 
#if defined(_MSC_VER)
#pragma warning(disable : 4100)
#endif

using namespace std;

void testScanEntry();
void testScanMemCol();
void testPatternBlk();
void testPatternBlkCol();
void testPatternMemoryCol();
void testPatternLabelCol();

int main(int argc, char *argv[])
{
    vector <string> data;

    CSCCmdResult::initXML();
    try {
        testPatternLabelCol();
        testScanEntry();
        testScanMemCol();
        testPatternBlk();
        testPatternMemoryCol();
  
    } catch (CSCErrorException &e) {
	    cout<<e.getMessage()<<endl;
	    cout<<"unit test failed"<<endl;
	    return 0;
    }

    cout<<"Unit Test PASS"<<endl;
    CSCCmdResult::unsetXML();
    return 0;

}

void testPatternBlk()
{
    
    string doc;
    cout <<"** Test Pattern Blk**" << endl;	
    CSCCmdPatternBlk *pPatBlk = new CSCCmdPatternBlk;
    pPatBlk->setFileName("patone.patl");
    pPatBlk->setPatternName("patttern_one");
    pPatBlk->setStartAddr(0);
    pPatBlk->setSize(20);
    pPatBlk->setLabelAddr( 0, "label_0" );
    pPatBlk->setLabelAddr( 1, "label_1" );
    pPatBlk->setLabelAddr( 2, "label_2" );        
    doc = pPatBlk->toXML();
    cout << doc.c_str() << endl;

    delete pPatBlk;
    CSCCmdPatternBlk *pPatBlkResult = new CSCCmdPatternBlk();
    pPatBlkResult->parseXMLstring(doc);
    cout << "File Name: \t"  <<   pPatBlkResult->getFileName() << endl;
    cout << "Pattern Name: \t" << pPatBlkResult->getPatternName() << endl;
    cout << "Start Addr: \t" <<   pPatBlkResult->getStartAddr() << endl;
    cout << "Pattern Size: \t" << pPatBlkResult->getSize() << endl;
    
    cout << pPatBlkResult->toString();
    delete pPatBlkResult;
    cout << endl;
}

void testScanEntry()
{
    string doc;
    cout<<"** Test Scan Entry **"<<endl;
    CSCCmdScanEntry *pScanEntry = new CSCCmdScanEntry();
    string strScanIn   = "ScanIn";
    string strScanOut  = "ScanOut";
    string strScanClk  = "ScanClk";
    string strChainName= "A1";
    pScanEntry->setChainName( strChainName );
    pScanEntry->setScanInName( strScanIn );
    pScanEntry->setScanOutName( strScanOut );
    pScanEntry->setScanClkName( strScanClk );
    pScanEntry->setScanLength( 1234567890 );
    pScanEntry->setScanInversion( 1 );
    doc = pScanEntry->toXML();
    cout << doc.c_str() << endl;
    delete pScanEntry;

    CSCCmdScanEntry *pScanEntryResult = new CSCCmdScanEntry();
    pScanEntryResult->parseXMLstring(doc);
    cout << "ScanIn:  \t" << pScanEntryResult->getScanInName() << endl;
    cout << "ScanOut: \t" << pScanEntryResult->getScanOutName() << endl;
    cout << "ScanClk: \t" << pScanEntryResult->getScanClkName() << endl;
    cout << "Scan Length:\t" << pScanEntryResult->getScanLength() << endl;
    cout << "Scan Inversion:\t" << pScanEntryResult->getScanInversion() << endl;
    cout << pScanEntryResult->toString();
    delete pScanEntryResult;

    cout << endl;

}


void testPatternBlkCol()
{

}

void testPatternMemoryCol()
{
    string doc;
    
    cout << "** Test Pattern Memory ** " << endl;

    CSCCmdPatternMemCol  *pPatternMemCol  = new CSCCmdPatternMemCol();
    CSCCmdPatternMem     *pPatternMem     = new CSCCmdPatternMem();
    CSCCmdPatternBlkCol  *pPatternBlkCol  = new CSCCmdPatternBlkCol();
    CSCCmdPatternBlk     *pPatternBlk     = new CSCCmdPatternBlk();
    CSCCmdScanMemCol     *pScanMemCol     = new CSCCmdScanMemCol();
    CSCCmdScanEntry      *pScanEntry      = new CSCCmdScanEntry();

    string strScanIn  = "ScanIn_0";
    string strScanOut = "ScanOut_0";
    string strScanClk = "ScanClk_0";
    pScanEntry->setScanInName( strScanIn );
    pScanEntry->setScanOutName( strScanOut );
    pScanEntry->setScanClkName( strScanClk );
    pScanEntry->setScanLength( 0x100 );
    pScanEntry->setScanInversion( 0xf );
    pScanMemCol->addScanEntry( pScanEntry );

    CSCCmdScanEntry    *pScanEntry1  = new CSCCmdScanEntry();
    strScanIn  = "ScanIn_1";
    strScanOut = "ScanOut_1";
    strScanClk = "ScanClk_1";
    pScanEntry1->setScanInName( strScanIn );
    pScanEntry1->setScanOutName( strScanOut );
    pScanEntry1->setScanClkName( strScanClk );
    pScanEntry1->setScanLength( 0x5 );
    pScanEntry1->setScanInversion( 0x2 );
    pScanMemCol->addScanEntry( pScanEntry1 );    

  
    pPatternBlk->setFileName("patone.stil");
    pPatternBlk->setPatternName("patttern_one");
    pPatternBlk->setStartAddr(0);
    pPatternBlk->setSize(20);
    pPatternBlk->setLabelAddr( 0, "label_0" );
    pPatternBlk->setLabelAddr( 1, "label_1" );
    pPatternBlk->setLabelAddr( 2, "label_2" );   
    pPatternBlkCol->add( pPatternBlk );


    CSCCmdPatternBlk *pPatternBlk2= new CSCCmdPatternBlk();
    pPatternBlk2->setFileName("pattwo.stil");
    pPatternBlk2->setPatternName("patttern_two");
    pPatternBlk2->setStartAddr(20);
    pPatternBlk2->setSize(100);
    pPatternBlk2->setLabelAddr( 20, "label2_0" );
    pPatternBlk2->setLabelAddr( 21, "label2_1" );
    pPatternBlk2->setLabelAddr( 25, "label2_2" );  
    pPatternBlkCol->add( pPatternBlk2 );
 
    pPatternMem->setScanCol( pScanMemCol );
    pPatternMem->setPatternBlkCol( pPatternBlkCol );
    //doc = pPatternMem->toXML();
    //cout << doc.c_str() << endl;
      
    pPatternMemCol->setPatternMem( pPatternMem );
    doc = pPatternMemCol->toXML();
    cout << doc.c_str() << endl;

    delete pScanEntry;
    delete pScanMemCol;
    delete pPatternBlk;
    delete pPatternBlk2;
    delete pPatternMem;
    delete pPatternMemCol;
    
    //CSCCmdPatternMem *pPatternMemResult = new CSCCmdPatternMem();
    //pPatternMemResult->parseXMLstring(doc);
    //cout << pPatternMemResult->toString();
    //delete pPatternMemResult;
    CSCCmdPatternMemCol *pPatternMemColRst = new CSCCmdPatternMemCol();
    pPatternMemColRst->parseXMLstring(doc);
    cout << pPatternMemColRst->toString(); 
    delete pPatternMemColRst;

    cout << endl;
}

void testScanMemCol()
{
    string doc;
    cout<<"** Test Scan Mem Col **"<<endl;
    CSCCmdScanMemCol *pScanMemCol = new CSCCmdScanMemCol();
    CSCCmdScanEntry *pScanEntry0  = new CSCCmdScanEntry();
    CSCCmdScanEntry *pScanEntry1  = new CSCCmdScanEntry();
    CSCCmdScanEntry *pScanEntry2  = new CSCCmdScanEntry();

    string strScanIn   = "ScanIn_0";
    string strScanOut  = "ScanOut_0";
    string strScanClk  = "ScanClk_0";
    string strChainName= "A0";
    pScanEntry0->setChainName( strChainName );
    pScanEntry0->setScanInName( strScanIn );
    pScanEntry0->setScanOutName( strScanOut );
    pScanEntry0->setScanClkName( strScanClk );
    pScanEntry0->setScanLength( 20 );
    pScanEntry0->setScanInversion( 1 );


    strScanIn   = "ScanIn_1";
    strScanOut  = "ScanOut_1";
    strScanClk  = "ScanClk_1";
    strChainName= "A1";
    pScanEntry1->setChainName( strChainName );
    pScanEntry1->setScanInName( strScanIn );
    pScanEntry1->setScanOutName( strScanOut );
    pScanEntry1->setScanClkName( strScanClk );
    pScanEntry1->setScanLength( 10 );
    pScanEntry1->setScanInversion( 0 );

    strScanIn   = "ScanIn_2";
    strScanOut  = "ScanOut_2";
    strScanClk  = "ScanClk_2";
    strChainName= "A2";
    pScanEntry2->setChainName( strChainName );
    pScanEntry2->setScanInName( strScanIn );
    pScanEntry2->setScanOutName( strScanOut );
    pScanEntry2->setScanClkName( strScanClk );
    pScanEntry2->setScanLength( 2 );
    pScanEntry2->setScanInversion( 1 );


    pScanMemCol->addScanEntry( pScanEntry0 );
    pScanMemCol->addScanEntry( pScanEntry1 );
    pScanMemCol->addScanEntry( pScanEntry2 );
    doc = pScanMemCol->toXML();
    cout << doc.c_str() << endl;

    delete pScanEntry0;
    delete pScanEntry1;
    delete pScanEntry2;
    delete pScanMemCol;
   

    CSCCmdScanMemCol *pScanMemColRst = new CSCCmdScanMemCol();
    pScanMemColRst->parseXMLstring(doc);
    cout << pScanMemColRst->toString(); 
    delete pScanMemColRst;

    cout << endl;
}

void testPatternLabelCol()
{
    string doc;
    cout << " ** Test Pattern Label Collection ** " << endl;

    CSCCmdPatternLabel *pPatLabel0 = new CSCCmdPatternLabel();
    CSCCmdPatternLabel *pPatLabel1 = new CSCCmdPatternLabel();
    CSCCmdPatternLabel *pPatLabel2 = new CSCCmdPatternLabel();
    CSCCmdPatternLabelCol *pLabelCol = new CSCCmdPatternLabelCol();


    pPatLabel0->setLabelName( "pat1:label0" );
    pPatLabel0->setAddr( 0 );
    pPatLabel1->setLabelName( "pat1:label1" );
    pPatLabel1->setAddr( 1 );
    pPatLabel2->setLabelName( "pat1:label2" );
    pPatLabel2->setAddr( 2 );
    pLabelCol->addPatternLabel( pPatLabel0 );
    pLabelCol->addPatternLabel( pPatLabel1 );
    pLabelCol->addPatternLabel( pPatLabel2 );
    doc = pLabelCol->toXML();
    cout << doc.c_str() << endl;


    delete pPatLabel0;
    delete pPatLabel1;
    delete pPatLabel2;
    delete pLabelCol;

    CSCCmdPatternLabelCol *pLabelColRst = new CSCCmdPatternLabelCol();
    pLabelColRst->parseXMLstring(doc);
    cout << pLabelColRst->toString();
    delete pLabelColRst;
    cout << endl;
}
