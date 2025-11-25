/**
 *  Copyright(C) Credence Systems Corporation 2006
 *  All rights reserved.
 *
 *  UT_CaptureTest - unit test of Capture at service layer
 * 
 *  <unitTestName>UT_CaptureTest</unitTestName>
 *  <unitTestFiles>
 *  CSCCP_CaptureData.cpp
 *  CSCCP_CaptureData.
 *  </unitTestFiles>
 *
 *  @author Charles Ko
 *  @version 09/06/2006
 *
 ***********************************************************************
 */                                                               
#include <iostream>
#include <fstream>
#include <string>
#include "CSCRM_ResMap.h"
#include "CInstrumentManager.h"
#include "CException.h"
#include "CInstrumentType.h"
#include "CSCMessageDriverInterface.h"
#include "idTranslations.h"                  //    ID translations
#include "UT_ServicesUtil.h"
#include "CDPIN96RegDef.h"

#include "CSCDPIN96PVS.h"
#include "CSCDPIN96PVB.h"
#include "CSCCP_VecData.h"
#include "CSCCP_VecRepeat.h"
#include "CSCCP_VecLoop.h"
#include "CSCCP_VecFactory.h"
                            
using namespace std;
using namespace csc;


namespace {

    CSCCP_VecRec* createVecRec(){
        return new CSCCP_VecRec( dpin96::IC_VPM_IO_CHAN_NUM);
    }

    CSCCP_VecRec* createVecLoop() {
        return new CSCCP_VecLoop( dpin96::IC_VPM_IO_CHAN_NUM );
    }

    CSCCP_VecRec* createVecRepeat() {
        return new CSCCP_VecRepeat( dpin96::IC_VPM_IO_CHAN_NUM );
    }
};

CSCCP_VecData *createVecData(UINT32 offset, UINT32 opCode, UINT32 opArg,
			     UINT32 fSet,   UINT32 tSet,   double period, 
			     UINT32 dataBit,
			     UINT32 buffByteSize,
			     unsigned char *pBuffA,
			     unsigned char *pBuffB,
			     unsigned char *pBuffC );

CSCCP_VecRec *createVecRec( UINT32 offset, UINT32 opCode, UINT32 opArg,
			    UINT32 fSet,   UINT32 tSet,   double period, 
			    UINT32 dataBit,
			    UINT32 buffByteSize,
			    unsigned char *pBuffA,
			    unsigned char *pBuffB,
			    unsigned char *pBuffC );

void unitTestCapture();
void testVecData();
void testVecRec();
void testVecRepeat();
void testVecLoop();

fstream logs;

int main(int argc, char *argv[])
{


    try {
        logs.open("UT_CaptureTest.txt", fstream::out);
        if (!logs.is_open()){
            string errorMsg = 
	       "Can't open file UT_Capturetest.txt for writing!";
            throw domain_error(errorMsg);
        }

        const unsigned int vecRec = CSCDPIN96PVB::Inc;
        CSCCP_VecFactory::getInstance()->registerVec(vecRec, createVecRec );

        const unsigned int vecRep = CSCDPIN96PVB::Return;
        CSCCP_VecFactory::getInstance()->registerVec(vecRep,  createVecRepeat );

        const unsigned int vecLoop1= CSCDPIN96PVB::LoopStart1;
        CSCCP_VecFactory::getInstance()->registerVec(vecLoop1 , createVecLoop );

	const unsigned int vecLoopEnd1= CSCDPIN96PVB::LoopEnd1;
	// treat as a regular vector
	CSCCP_VecFactory::getInstance()->registerVec(vecLoopEnd1 ,createVecRec );
    
        const unsigned int vecLoop2 = CSCDPIN96PVB::LoopStart2;
        CSCCP_VecFactory::getInstance()->registerVec(vecLoop2 , createVecLoop );
	
	const unsigned int vecLoopEnd2= CSCDPIN96PVB::LoopEnd2;
	// treat as a regular vector
	CSCCP_VecFactory::getInstance()->registerVec(vecLoopEnd2 ,createVecRec );

        //  do Capture testing
        unitTestCapture();
        if( system( "diff -b UT_CaptureTest.txt $DMD/tools/unitTestSupportFiles/CSCCP_VecRec/Golden_UT_CaptureTest.txt" ) ){             
            cout << "Failed !" << endl;
            return 1;
        }
        cout << "Pass !" << endl;
    	return 0;
    }
    catch (CSCException& ex)
    {
        cerr << "ERROR: " << ex.getMessage() << endl;
    }
    catch (exception& ex)
    {
        cerr << "ERROR: " << ex.what() << endl;
    }
    return 1;
}

void unitTestCapture()
{
  testVecData();
  testVecRec();
  testVecRepeat();
  testVecLoop();
}

void testVecData() {
  UINT32 dataBit = dpin96::IC_VPM_IO_CHAN_NUM;
  CSCCP_VecData *pVecData;
  int buffByteSize = dataBit/8;
  unsigned char *pDataA = new unsigned char[buffByteSize];
  unsigned char *pDataB = new unsigned char[buffByteSize];
  unsigned char *pDataC = new unsigned char[buffByteSize];
  memset( pDataA, 0, buffByteSize );
  memset( pDataB, 0, buffByteSize );
  memset( pDataC, 0, buffByteSize );

  int i;
  unsigned char *pTempA = pDataA;
  unsigned char *pTempB = pDataB;
  unsigned char *pTempC = pDataC;
  for( i=0; i < buffByteSize; i++ ) {
    *pTempA = i & 0xff;
    *pTempB = (i + 1 ) & 0xff;
    *pTempC = (i + 2 ) & 0xff;
      
    if( (i + 1 ) != buffByteSize ){
      pTempA++;
      pTempB++;
      pTempC++;
    }
  }

  UINT32 offset = 0;
  UINT32 opCode = 0;
  UINT32 opArg  = 0;
  UINT32 fSet   = 1;
  UINT32 tSet   = 2;
  double period = 0.000050;
  
  //pVecData->setBuffSizeInByte( buffByteSize );
  /*
  pVecData->setOffset( 0 );
  pVecData->setOpCode( 0 );
  pVecData->setFSet( 1 );
  pVecData->setTSet( 2 );
  pVecData->setPeriod( 0.000050 );
  pVecData->setBuffA(pDataA, dataBit);
  pVecData->setBuffB(pDataB, dataBit);
  pVecData->setBuffC(pDataC, dataBit);
  */

  pVecData =createVecData( offset, opCode, opArg,
			   fSet,   tSet,   period,
			   dataBit,
			   buffByteSize,
			   pDataA, 
			   pDataB,
			   pDataC );

  logs << *pVecData << endl;
  delete pVecData;
  delete []pDataA;
  delete []pDataB;
  delete []pDataC;
}

void testVecRec()
{
  UINT32 dataBit = dpin96::IC_VPM_IO_CHAN_NUM;
  CSCCP_VecData *pVecData;
  int buffByteSize = dataBit/8;
  unsigned char *pDataA = new unsigned char[buffByteSize];
  unsigned char *pDataB = new unsigned char[buffByteSize];
  unsigned char *pDataC = new unsigned char[buffByteSize];
  memset( pDataA, 0, buffByteSize );
  memset( pDataB, 0, buffByteSize );
  memset( pDataC, 0, buffByteSize );

  int i;
  unsigned char *pTempA = pDataA;
  unsigned char *pTempB = pDataB;
  unsigned char *pTempC = pDataC;
  for( i=0; i < buffByteSize; i++ ) {
    *pTempA = (i + 5 ) & 0xff;
    *pTempB = (i + 6 ) & 0xff;
    *pTempC = (i + 7 ) & 0xff;
      
    if( (i + 1 ) != buffByteSize ){
      pTempA++;
      pTempB++;
      pTempC++;
    }
  }

  UINT32 offset = 0;
  UINT32 opCode = 1;
  UINT32 opArg  = 1;
  UINT32 fSet   = 1;
  UINT32 tSet   = 2;
  double period = 0.000050;

  CSCCP_VecRec *pVecRec = createVecRec( offset, opCode, opArg,
					fSet,   tSet,   period,
					dataBit,
					buffByteSize,
					pDataA, 
					pDataB,
					pDataC );

  logs  << "*** test VecRec *** " << endl;
  logs << *pVecRec << endl;
  delete pVecData;
  delete []pDataA;
  delete []pDataB;
  delete []pDataC;

}

void testVecRepeat()
{
  UINT32 dataBit = dpin96::IC_VPM_IO_CHAN_NUM;
  //CSCCP_VecRepeat *pVecRep = new CSCCP_VecRepeat( dataBit );
  int buffByteSize = dataBit/8;
  unsigned char *pDataA = new unsigned char[buffByteSize];
  unsigned char *pDataB = new unsigned char[buffByteSize];
  unsigned char *pDataC = new unsigned char[buffByteSize];
  memset( pDataA, 0, buffByteSize );
  memset( pDataB, 0, buffByteSize );
  memset( pDataC, 0, buffByteSize );

  int i;
  unsigned char *pTempA = pDataA;
  unsigned char *pTempB = pDataB;
  unsigned char *pTempC = pDataC;
  for( i=0; i < buffByteSize; i++ ) {
    *pTempA = (i + 5 ) & 0xff;
    *pTempB = (i + 6 ) & 0xff;
    *pTempC = (i + 7 ) & 0xff;
      
    if( (i + 1 ) != buffByteSize ){
      pTempA++;
      pTempB++;
      pTempC++;
    }
  }

  UINT32 offset = 0;
  UINT32 opCode = 1;
  UINT32 opArg  = 5;
  UINT32 fSet   = 1;
  UINT32 tSet   = 2;
  double period = 0.000050;
  CSCCP_VecRec *pVecRep = createVecRec( offset, opCode, opArg,
					   fSet,   tSet,   period,
					   dataBit,
					   buffByteSize,
					   pDataA, 
					   pDataB,
					   pDataC );

  //pVecRep->setVecData( *pVecData );

  logs << "*** VecRep before expansion ***" << endl;
  logs << *pVecRep << endl;
  logs << "*** VecRep after expansion ***" << endl;
  pVecRep->setExp( true );
  
  logs << *pVecRep << endl;
  delete pVecRep;
  //delete pVecData;
  delete []pDataA;
  delete []pDataB;
  delete []pDataC;
}


void testVecLoop()
{
  UINT32 dataBit = dpin96::IC_VPM_IO_CHAN_NUM;
  int buffByteSize = dataBit/8;
  
  UINT32 loopOpCode = 4;
  CSCCP_VecFactory *pVecFactor = CSCCP_VecFactory::getInstance();
  CSCCP_VecLoop* pVecLoop = dynamic_cast<CSCCP_VecLoop *> (pVecFactor->createVec( loopOpCode ));


  unsigned char *pDataA = new unsigned char[buffByteSize];
  unsigned char *pDataB = new unsigned char[buffByteSize];
  unsigned char *pDataC = new unsigned char[buffByteSize];
  memset( pDataA, 0, buffByteSize );
  memset( pDataB, 0, buffByteSize );
  memset( pDataC, 0, buffByteSize );

  int i;
  unsigned char *pTempA = pDataA;
  unsigned char *pTempB = pDataB;
  unsigned char *pTempC = pDataC;
  for( i=0; i < buffByteSize; i++ ) {
    *pTempA = (i + 0x10 ) & 0xff;
    *pTempB = (i + 0x11 ) & 0xff;
    *pTempC = (i + 0x12 ) & 0xff;
      
    if( (i + 1 ) != buffByteSize ){
      pTempA++;
      pTempB++;
      pTempC++;
    }
  }
  UINT32 offset = 0;
  UINT32 opCode = 4; // Loop Start1
  UINT32 opArg  = 3;
  UINT32 fSet   = 5;
  UINT32 tSet   = 0;
  double period = 0.000025;
  CSCCP_VecRec *pVecRec00 = createVecRec( offset, opCode, opArg,
					  fSet,   tSet,   period,
					  dataBit,
					  buffByteSize,
					  pDataA, 
					  pDataB,
					  pDataC );


  opCode = 0x0; // regular vector
  unsigned char *pTempA0 = pDataA;
  unsigned char *pTempB0 = pDataB;
  unsigned char *pTempC0 = pDataC;
  for( i=0; i < buffByteSize; i++ ) {
    *pTempA0 = (i + 0x20 ) & 0xff;
    *pTempB0 = (i + 0x21 ) & 0xff;
    *pTempC0 = (i + 0x22 ) & 0xff;
      
    if( (i + 1 ) != buffByteSize ){
      pTempA0++;
      pTempB0++;
      pTempC0++;
    }
  }
  fSet = 3;
  tSet = 1;
  opArg= 0;

  CSCCP_VecRec *pVecRec0 = createVecRec( offset, opCode, opArg,
                                         fSet,   tSet,   period,
                                         dataBit,
                                         buffByteSize,
                                         pDataA, 
                                         pDataB,
                                         pDataC );


  opCode = 0xC; // Loop End1
  unsigned char *pTempA1 = pDataA;
  unsigned char *pTempB1 = pDataB;
  unsigned char *pTempC1 = pDataC;
  for( i=0; i < buffByteSize; i++ ) {
    *pTempA1 = (i + 0x30 ) & 0xff;
    *pTempB1 = (i + 0x31 ) & 0xff;
    *pTempC1 = (i + 0x32 ) & 0xff;
      
    if( (i + 1 ) != buffByteSize ){
      pTempA1++;
      pTempB1++;
      pTempC1++;
    }
  }

  fSet = 2;
  tSet = 1;
  opArg= 0;
  CSCCP_VecRec *pVecRec1 = createVecRec( offset, opCode, opArg,
                                         fSet,   tSet,   period,
                                         dataBit,
                                         buffByteSize,
                                         pDataA, 
                                         pDataB,
                                         pDataC );
  
  vector< CSCCP_VecRec *> vecRec;
  vecRec.push_back( pVecRec00 );
  vecRec.push_back( pVecRec0 );
  vecRec.push_back( pVecRec1 );

  pVecLoop->insertVecRec( vecRec );
  pVecLoop->setLoopCnt( 3 );
  pVecLoop->setLoopLevel( 1 );

  logs << "*** VecLoop before expansion ***" << endl;
  logs << *pVecLoop<< endl;
  logs << "*** VecLoop after expansion ***" << endl;
  pVecLoop->setExp( true );
  
  logs << *pVecLoop << endl;

  delete pVecLoop;
  //delete pVecData0;
  //delete pVecData1;
  delete []pDataA;
  delete []pDataB;
  delete []pDataC;

}

CSCCP_VecData *createVecData( UINT32 offset, UINT32 opCode, UINT32 opArg,
			      UINT32 fSet,   UINT32 tSet,   double period, 
			      UINT32 dataBit,
			      UINT32 buffByteSize,
			      unsigned char *pBuffA,
			      unsigned char *pBuffB,
			      unsigned char *pBuffC )
{
  CSCCP_VecData *pVecData = new CSCCP_VecData( dataBit );
  //pVecData->setBuffSizeInByte( buffByteSize );
  pVecData->setOffset( offset );
  pVecData->setOpCode( opCode );
  pVecData->setOpArg( opArg );
  pVecData->setFSet( fSet );
  pVecData->setTSet( tSet );
  pVecData->setPeriod( period );
  pVecData->setBuffA(pBuffA, dataBit);
  pVecData->setBuffB(pBuffB, dataBit);
  pVecData->setBuffC(pBuffC, dataBit);

  return pVecData;
}


CSCCP_VecRec *createVecRec( UINT32 offset, UINT32 opCode, UINT32 opArg,
			    UINT32 fSet,   UINT32 tSet,   double period, 
			    UINT32 dataBit,
			    UINT32 buffByteSize,
			    unsigned char *pBuffA,
			    unsigned char *pBuffB,
			    unsigned char *pBuffC )
{
  
  CSCCP_VecFactory *pVecFactor = CSCCP_VecFactory::getInstance();
  CSCCP_VecRec* pVecRec =pVecFactor->createVec( opCode );
  //pVecData->setBuffSizeInByte( buffByteSize );

  CSCCP_VecData *pVecData = new CSCCP_VecData( dataBit );
  pVecData->setOffset( offset );
  pVecData->setOpCode( opCode );
  pVecData->setOpArg( opArg );
  pVecData->setFSet( fSet );
  pVecData->setTSet( tSet );
  pVecData->setPeriod( period );
  pVecData->setBuffA(pBuffA, dataBit);
  pVecData->setBuffB(pBuffB, dataBit);
  pVecData->setBuffC(pBuffC, dataBit);

  pVecRec->setVecData( *pVecData );
  return pVecRec;
}
