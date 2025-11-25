#include <iostream>
#include <vector>
#include "CDPIN96RegDef.h"
#include "DPIN96CardImp.h"
#include "DPIN96VecBlkTrnsp_RevC.h"
#include "CSCDPIN96PVB.h"
#include "idTranslations.h"
#include "CSCCP_VecRec.h"
#include "CSCCP_VecData.h"
#include "CSCCP_VecRepeat.h"
#include "CSCCP_VecLoop.h"
#include "CSCCP_VecFactory.h"
#include "CSCEnv.h"

using namespace csc;                                                      
using namespace std; 

const int VEC_SIZE  =  7;
string GOLDEN_PATH = CSCEnv::getenv("DMD") + "/tools/unitTestSupportFiles/CSCCP_VecRec/";
string GOLDEN_FILE1= "Golden_UT_DrvDataBufConv_test1.txt";
string GOLDEN_FILE2= "Golden_UT_DrvDataBufConv_test2.txt";
string GOLDEN_FILE3= "Golden_UT_DrvDataBufConv_test3.txt";
string GOLDEN_FILE4= "Golden_UT_DrvDataBufConv_test4.txt";
//fstream logs;                               


int test1();
int test2();
int test3();
int test4();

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

void dispData( char *pData, csc::UINT32 size_in_byte )
{
    
    UINT32 j;
    char str[256];
    char *ptr = pData;

    for(j=0; j <  size_in_byte; j++ ) {
       sprintf ( str, "%02x ", (unsigned char )* ptr);
       cout << str;
       ptr++;
     }
     cout << endl;
}

void dispData( char *pData, csc::UINT32 size_in_byte, fstream& fOut )
{
    
    UINT32 j;
    char str[256];
    char *ptr = pData;

    for(j=0; j <  size_in_byte; j++ ) {
       sprintf ( str, "%02x ", (unsigned char )* ptr);
       fOut << str;
       ptr++;
     }
     fOut << endl;
}

void createResource(vector<csc::ResID> &vecResID, vector<csc::Channel> &vecChannel);
void createResource2(vector<csc::ResID> &vecResID, vector<csc::Channel> &vecChannel);

int main()
{
    cout << "Unit test for capture buffer conversion." << endl;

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


    if( test1() == 0 ) {
        cout << "Test 1 Success!" << endl;
    } else {
        return 1;
    }

    if( test2() == 0 ) {
        cout << "Test 2 Success!" << endl;
    } else {
        return 2;
    }

    if( test3() == 0 ) {
        cout << "Test 3 Success!" << endl;
    }else {
        return 3;
    }

    if( test4() == 0 ) {
        cout << "Test 4 Success!" << endl;
    }else {
        return 4;
    }
    return 0;
}


int test1() {

    string fileOut = "UT_DrvDataBufConv_test1.txt";
    fstream logs; 
    logs.open( fileOut.c_str(), fstream::out);
    if (!logs.is_open()){
        cerr << "Error can not open UT_DrvDataBufConv_test1.txt" << endl;
        return 1;
    }

    const int VEC_COUNT =  3;
    // This is fake data to test channel scramble algorith
    unsigned long pOmni0Out[VEC_COUNT* VEC_SIZE] = { 
        0x1, 0x0, 0x12520000, 0x235C1480, 0x535344C7, 0xfffe0000, 0xfff7ffff,
        0x2, 0x0, 0x000045BC, 0x0, 0x0, 0xfffd0000, 0xffefffff,
        0x3, 0x0, 0x1, 0x0, 0x0, 0xfffb0000, 0xffdfffff };

    unsigned long pOmni1Out[VEC_COUNT* VEC_SIZE] = { 
          0x1, 0x0, 0x1, 0x0, 0x0, 0xfffe0000, 0xfff7ffff,
          0x2, 0x0, 0x1, 0x0, 0x0, 0xfffd0000, 0xffefffff,
          0x3, 0x0, 0x1, 0x0, 0x0, 0xfffb0000, 0xffdfffff };
  
      unsigned long vecCount = VEC_COUNT;
      vector<ResID> vecResID;
      vector<Channel> vecChannel;
      ResID resID;

#if 0
  char *pTemp = (char *)&pOmni0Out[0];
  pTemp += 10;
  cout << "source emu A: ";
  dispData( pTemp, 6 );
  pTemp += 6;
  cout << "source emu B: ";
  dispData( pTemp, 6 );
  pTemp += 6;
  cout << "source emu C: ";
  dispData( pTemp, 6 );
#endif 

    createResource(vecResID, vecChannel);
  
  
    //  convert data for resource [0,1]
    resID = 0;
    setChassisInResID(resID, 0);
    setSlotInResID(resID, 1);
  
    //UINT32 siteNum =1;
  
  
    //CSCCP_VecDataCol dest;
    vector< CSCCP_VecData *> dest;
    CSCCP_VecDataCol cpVecDataCol;
    csc::CycleCount startCyc = 0;
    csc::CycleCount cycCnt   = vecCount;
    if (CSCDPIN96VecBlkTrnsp_RevC::convVecDataBuf(resID, pOmni0Out, pOmni1Out, 
                                                  vecCount, vecResID,
                                                  vecChannel, dest, 
						  startCyc,
						  cycCnt))
    {
        cout << "*** Result *** " << endl;
        logs << "*** Result *** " << endl;
        vector< CSCCP_VecData *>::iterator iter;
        for( iter =  dest.begin();
             iter != dest.end();
             ++iter ) {
            cout << *(*iter) << endl;
            logs << *(*iter) << endl;
        }
      
      //std::map<csc::VecMemAddr, CSCCP_VecData *> mapVecAddrToDrv;
      //std::map<csc::VecMemAddr, CSCCP_VecData *>::iterator iter;
      //dest.getVecData( mapVecAddrToDrv );
      
        int buffBitSize = vecChannel.size();
        UINT32 buff_BYTE_size = (vecChannel.size() % 8) ?
          (vecChannel.size() /8 + 1) : ( vecChannel.size() /8);
      
        unsigned char *pBuff = new unsigned char[buff_BYTE_size + 1];
      
        for( iter  = dest.begin();
             iter != dest.end();
             ++iter ) {
            cout << endl << "OpCode: \t";
            cout << (*iter)->getOpCode();

            logs << endl << "OpCode: \t";
            logs << (*iter)->getOpCode();

            cout << endl << "RepCnt: \t";
            cout << (*iter)->getOpArg();
            
            logs << endl << "RepCnt: \t";
            logs << (*iter)->getOpArg();

            cout << endl << "getFSet: \t";
            cout << (*iter)->getFSet();

            logs << endl << "getFSet: \t";
            logs << (*iter)->getFSet();

            cout << endl << "getTSet: \t";
            cout << (*iter)->getTSet();

            logs << endl << "getTSet: \t";
            logs << (*iter)->getTSet();
          
            (*iter)->getBuffA( pBuff, buffBitSize );
            cout << endl << "BuffA: \t";
            logs << endl << "BuffA: \t";
            dispData( (char *)pBuff, buff_BYTE_size );
            dispData( (char *)pBuff, buff_BYTE_size, logs );
            memset( pBuff, 0, buff_BYTE_size );
            cout << endl;
            logs << endl;

            cout << "BuffB: \t";
            logs << "BuffB: \t";
            (*iter)->getBuffB( pBuff, buffBitSize );
            dispData( (char *)pBuff, buff_BYTE_size );
            dispData( (char *)pBuff, buff_BYTE_size, logs );
            memset(pBuff, 0, buff_BYTE_size );
            cout << endl;
            logs << endl;
          
            cout << "BuffC: \t";
            logs << "BuffC: \t";
            (*iter)->getBuffC( pBuff, buffBitSize );
            dispData( (char *)pBuff, buff_BYTE_size );
            dispData( (char *)pBuff, buff_BYTE_size, logs );
            memset( pBuff, 0, buff_BYTE_size );
            cout << endl;
            logs << endl;
        } // for loop
        delete []pBuff;      
    }
    else
    {
        cerr << "convCaptureBuf returned false on resource [0,0]!" << endl;
        logs << "convCaptureBuf returned false on resource [0,0]!" << endl;
        return 1;
    }

    /*
    if (CSCDPIN96VecBlkTrnsp_RevC::expVecOpCode( dest, 
                                                 startCyc,
                                                 cpVecDataCol )){

    }else {
        cerr << "expVecOpCode returned false " << endl;
        logs << "expVecOpCode returned false " << endl;
        return 1;
    }
    */
   
    logs.close();

    char commandBuff[128];
    sprintf( commandBuff, "diff -b %s%s %s", GOLDEN_PATH.c_str(),GOLDEN_FILE1.c_str(),
             fileOut.c_str());
    if( system(commandBuff) ){
        cerr << "Fail" << endl;
        return 1;
    }

    return 0;

}

int test2()
{
    fstream logs; 
    string fileOut = "UT_DrvDataBufConv_test2.txt";
    logs.open(fileOut.c_str(), fstream::out);
    if (!logs.is_open()){
        cerr << "Error can not open UT_DrvDataBufConv_test2.txt" << endl;
        return 1;
    }

    const unsigned int VEC_COUNT = 7;
    unsigned long pOmni0Out[VEC_COUNT* VEC_SIZE]= {
        // Inc
        0x10000,      0x0,   0x1,     0x0,           0,  0xffff0000,  0xffffffff,

        // Inc
        0x10000,      0x0,   0x1,     0x0,           0,  0xffff0000,  0xffffffff,

        // Lp1_Hd 6
        0x10001,      0x6,   0x401,   0x0,  0x11111111,  0xffff1111,  0xffffffff,

        // Inc 
        0x10002,      0x0,   0x1,     0x0,  0x22222222,  0xffff2222,  0xffffffff,

        // Lp1_End
        0x10003,      0x0,   0xc01,   0x0,  0x44444444,  0xffff4444,  0xffffffff,

        // Inc
        0x10004,      0x0,   0x1,     0x0,  0x88888888,  0xffff8888,  0xffffffff,

        // Inc
        0x10000,      0x0,   0x1,     0x0,           0,  0xffff0000,  0xffffffff };
        
    unsigned long pOmni1Out[VEC_COUNT* VEC_SIZE]= {
        0x10000,      0x0,   0x1,     0x0,           0,  0xffff0000,  0xffffffff,
        0x10000,      0x0,   0x1,     0x0,           0,  0xffff0000,  0xffffffff,
        0x10001,      0x6,   0x401,   0x0,  0x11111111,  0xffff1111,  0xffffffff,
        0x10002,      0x0,   0x1,     0x0,  0x22222222,  0xffff2222,  0xffffffff,
        0x10003,      0x0,   0xc01,   0x0,  0x44444444,  0xffff4444,  0xffffffff,
        0x10004,      0x0,   0x1,     0x0,  0x88888888,  0xffff8888,  0xffffffff,
        0x10000,      0x0,   0x1,     0x0,           0,  0xffff0000,  0xffffffff };

        unsigned long vecCount = VEC_COUNT;
        vector<ResID> vecResID;
        vector<Channel> vecChannel;
        ResID resID;

        createResource2(vecResID, vecChannel);
        resID = 0;
        setChassisInResID(resID, 0);
        setSlotInResID(resID, 1);
  
        vector< CSCCP_VecData *> dest;
        CSCCP_VecDataCol cpVecDataCol;
        csc::CycleCount startCyc = 0;
	csc::CycleCount cycCnt   = vecCount;
        CSCDPIN96VecBlkTrnsp_RevC::convVecDataBuf(resID, pOmni0Out, pOmni1Out, 
                                                  vecCount, vecResID,
                                                  vecChannel, dest, 
						  startCyc, cycCnt);

        CSCDPIN96VecBlkTrnsp_RevC::expVecOpCode( dest, 
                                                 startCyc,
						 cycCnt,
                                                 cpVecDataCol );

        logs << "*** test 2 ***" << endl;
        cout << "*** test 2 ***" << endl;
        logs << cpVecDataCol << endl;
        //cout << cpVecDataCol << endl;
        logs.close();
        char commandBuff[128];
        sprintf( commandBuff, "diff -b %s%s %s", GOLDEN_PATH.c_str(),GOLDEN_FILE2.c_str(), fileOut.c_str());
        if( system(commandBuff) ){
            cerr << "Test2 Fail" << endl;
            return 1;
        }
        return 0;

}
int test3()
{
    fstream logs;
    string fileOut = "UT_DrvDataBufConv_test3.txt";
    logs.open(fileOut.c_str(), fstream::out);
    if (!logs.is_open()){
        cerr << "Error can not open UT_DrvDataBufConv_test3.txt" << endl;
        return 1;
    }
    const unsigned int VEC_COUNT = 11;
    unsigned long pOmni0Out[VEC_COUNT* VEC_SIZE]= {
        // inc
        0x10000,   0x0,    0x1,    0x0,  0x0,         0xffff0000,  0xffffffff,

        // inc
        0x10000,   0x0,    0x1,    0x0,  0x0,         0xffff0000,  0xffffffff,

        // Lp1_Hd  1
        0x10001,   0x1,    0x401,  0x0,  0x55555555,  0xffff5555,  0xffffffff,

        // Inc
        0x10002,   0x0,    0x1,    0x0,  0xaaaaaaaa,  0xffffaaaa,  0xffffffff,

        // Lp2_Hd  0
        0x10003,   0x0,    0x501,  0x0,  0x11111111,  0xffff1111,  0xffffffff,

        // Inc
        0x10004,   0x0,    0x1,    0x0,  0x22222222,  0xffff2222,  0xffffffff,

        // Lp2_End
        0x10005,   0x0,    0xd01,  0x0,  0x44444444,  0xffff4444,  0xffffffff,

        // Inc
        0x10006,   0x0,    0x1,    0x0,  0x88888888,  0xffff8888,  0xffffffff,

        // Lp1_End
        0x10001,   0x0,    0xc01,  0x0,  0x55555555,  0xffff5555,  0xffffffff,

        // Inc
        0x10002,   0x0,    0x1,    0x0,  0xaaaaaaaa,  0xffffaaaa,  0xffffffff,

        // Inc
        0x10000,   0x0,    0x1,    0x0,  0x0,         0xffff0000,  0xffffffff
    };

    unsigned long pOmni1Out[VEC_COUNT* VEC_SIZE]= {
        0x10000,   0x0,    0x1,    0x0,  0x0,         0xffff0000,  0xffffffff,
        0x10000,   0x0,    0x1,    0x0,  0x0,         0xffff0000,  0xffffffff,
        0x10001,   0x1,    0x401,  0x0,  0x55555555,  0xffff5555,  0xffffffff,
        0x10002,   0x0,    0x1,    0x0,  0xaaaaaaaa,  0xffffaaaa,  0xffffffff,
        0x10003,   0x0,    0x501,  0x0,  0x11111111,  0xffff1111,  0xffffffff,
        0x10004,   0x0,    0x1,    0x0,  0x22222222,  0xffff2222,  0xffffffff,
        0x10005,   0x0,    0xd01,  0x0,  0x44444444,  0xffff4444,  0xffffffff,
        0x10006,   0x0,    0x1,    0x0,  0x88888888,  0xffff8888,  0xffffffff,
        0x10001,   0x0,    0xc01,  0x0,  0x55555555,  0xffff5555,  0xffffffff,
        0x10002,   0x0,    0x1,    0x0,  0xaaaaaaaa,  0xffffaaaa,  0xffffffff,
        0x10000,   0x0,    0x1,    0x0,  0x0,         0xffff0000,  0xffffffff
    };

    unsigned long vecCount = VEC_COUNT;
    vector<ResID> vecResID;
    vector<Channel> vecChannel;
    ResID resID;

    createResource2(vecResID, vecChannel);
    resID = 0;
    setChassisInResID(resID, 0);
    setSlotInResID(resID, 1);
  
    vector< CSCCP_VecData *> dest;
    CSCCP_VecDataCol cpVecDataCol;
    csc::CycleCount startCyc = 0;
    csc::CycleCount cycCnt   = vecCount;
    CSCDPIN96VecBlkTrnsp_RevC::convVecDataBuf(resID, pOmni0Out, pOmni1Out, 
                                              vecCount, vecResID,
                                              vecChannel, dest, 
					      startCyc, cycCnt);

    CSCDPIN96VecBlkTrnsp_RevC::expVecOpCode( dest, 
                                             startCyc,
					     cycCnt,
                                             cpVecDataCol );

    logs << "*** test 3 ***" << endl;
    cout << "*** test 3 ***" << endl;
    logs << cpVecDataCol << endl;
    logs.close();
    char commandBuff[128];
    sprintf( commandBuff, "diff -b %s%s %s", GOLDEN_PATH.c_str(),GOLDEN_FILE3.c_str(), fileOut.c_str());
    if( system(commandBuff) ){
        cerr << "Test3 Fail" << endl;
        return 1;
    }

    return 0;
}

int test4()
{
    fstream logs;
    string fileOut = "UT_DrvDataBufConv_test4.txt";
    logs.open(fileOut.c_str(), fstream::out);
    if (!logs.is_open()){
        cerr << "Error can not open UT_DrvDataBufConv_test4.txt" << endl;
        return 1;
    }
    const unsigned int VEC_COUNT = 16;
    unsigned long pOmni0Out[VEC_COUNT* VEC_SIZE]= {
        // inc
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        // inc
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        // Lp1_Hd  1
        0x10001,    0x1,    0x401,    0,     0x55555555,   0xffff5555,     0xffffffff,
        // inc
        0x10002,    0,      0x1,      0,     0xaaaaaaaa,   0xffffaaaa,     0xffffffff,
        // Repeat
        0x10003,    0x1,    0x101,    0,     0xffffffff,   0xffffffff,     0xffffffff,
        // Inc
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        // Inc
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        // Lp2_Hd  0
        0x10004,    0,      0x501,    0,     0x11111111,   0xffff1111,     0xffffffff,
        // Inc
        0x10005,    0,      0x1,      0,     0x22222222,   0xffff2222,     0xffffffff,
        // Lp2_End
        0x10006,    0,      0xd01,    0,     0x44444444,   0xffff4444,     0xffffffff,
        // Inc
        0x10007,    0,      0x1,      0,     0x88888888,   0xffff8888,     0xffffffff,
        // Lp1_End
        0x10001,    0,      0xc01,    0,     0x55555555,   0xffff5555,     0xffffffff,
        // Inc
        0x10002,    0,      0x1,      0,     0xaaaaaaaa,   0xffffaaaa,     0xffffffff,
        // Inc
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        // Inc
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        // Inc
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff };

   unsigned long pOmni1Out[VEC_COUNT* VEC_SIZE]= {
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        0x10001,    0x1,    0x401,    0,     0x55555555,   0xffff5555,     0xffffffff,
        0x10002,    0,      0x1,      0,     0xaaaaaaaa,   0xffffaaaa,     0xffffffff,
        0x10003,    0x1,    0x101,    0,     0xffffffff,   0xffffffff,     0xffffffff,
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        0x10004,    0,      0x501,    0,     0x11111111,   0xffff1111,     0xffffffff,
        0x10005,    0,      0x1,      0,     0x22222222,   0xffff2222,     0xffffffff,
        0x10006,    0,      0xd01,    0,     0x44444444,   0xffff4444,     0xffffffff,
        0x10007,    0,      0x1,      0,     0x88888888,   0xffff8888,     0xffffffff,
        0x10001,    0,      0xc01,    0,     0x55555555,   0xffff5555,     0xffffffff,
        0x10002,    0,      0x1,      0,     0xaaaaaaaa,   0xffffaaaa,     0xffffffff,
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff,
        0x10000,    0,      0x1,      0,              0,   0xffff0000,     0xffffffff };

    unsigned long vecCount = VEC_COUNT;
    vector<ResID> vecResID;
    vector<Channel> vecChannel;
    ResID resID;

    createResource2(vecResID, vecChannel);
    resID = 0;
    setChassisInResID(resID, 0);
    setSlotInResID(resID, 1);
  
    vector< CSCCP_VecData *> dest;
    CSCCP_VecDataCol cpVecDataCol;
    csc::CycleCount startCyc = 0;
    csc::CycleCount cycCnt   = vecCount;

    CSCDPIN96VecBlkTrnsp_RevC::convVecDataBuf(resID, pOmni0Out, pOmni1Out, 
                                              vecCount, vecResID,
                                              vecChannel, dest, 
					      startCyc, cycCnt);

    CSCDPIN96VecBlkTrnsp_RevC::expVecOpCode( dest, 
                                             startCyc,
					     cycCnt,
                                             cpVecDataCol );

    logs << "*** test 4 ***" << endl;
    cout << "*** test 4 ***" << endl;
    logs << cpVecDataCol << endl;
    logs.close();
    char commandBuff[128];
    sprintf( commandBuff, "diff -b %s%s %s", GOLDEN_PATH.c_str(),GOLDEN_FILE4.c_str(), fileOut.c_str());
    if( system(commandBuff) ){
        cerr << "Test4 Fail" << endl;
        return 1;
    }

    return 0;

}


void createResource(vector<csc::ResID> &vecResID, vector<csc::Channel> &vecChannel)
{
  ResID resID;
  
  //  create stimuli
  
  //  add resource at [0,0]
  resID = 0;
  setChassisInResID(resID, 0);
  setSlotInResID(resID, 1);

  /*  
  vecResID.push_back(resID); vecChannel.push_back(1); //  res [0,0], OMNI 0, Channel 0
  vecResID.push_back(resID); vecChannel.push_back(4); //  res [0,0], OMNI 0, Channel 1
  */
  vecResID.push_back(resID); vecChannel.push_back(47); //  res [0,0], OMNI 0, Channel 0
  vecResID.push_back(resID); vecChannel.push_back(46); //  res [0,0], OMNI 0, Channel 1
  vecResID.push_back(resID); vecChannel.push_back(45); //  res [0,0], OMNI 0, Channel 2
  vecResID.push_back(resID); vecChannel.push_back(44); //  res [0,0], OMNI 0, Channel 3
  vecResID.push_back(resID); vecChannel.push_back(43); //  res [0,0], OMNI 0, Channel 4
  vecResID.push_back(resID); vecChannel.push_back(42); //  res [0,0], OMNI 0, Channel 5
  vecResID.push_back(resID); vecChannel.push_back(41); //  res [0,0], OMNI 0, Channel 6
  vecResID.push_back(resID); vecChannel.push_back(40);
  vecResID.push_back(resID); vecChannel.push_back(39);
  vecResID.push_back(resID); vecChannel.push_back(38);
  vecResID.push_back(resID); vecChannel.push_back(37);
  vecResID.push_back(resID); vecChannel.push_back(36);
  vecResID.push_back(resID); vecChannel.push_back(35);
  vecResID.push_back(resID); vecChannel.push_back(34);
  vecResID.push_back(resID); vecChannel.push_back(33);
  vecResID.push_back(resID); vecChannel.push_back(32);
  vecResID.push_back(resID); vecChannel.push_back(31);
  vecResID.push_back(resID); vecChannel.push_back(30);
  vecResID.push_back(resID); vecChannel.push_back(29);
  vecResID.push_back(resID); vecChannel.push_back(28);
  vecResID.push_back(resID); vecChannel.push_back(27);
  vecResID.push_back(resID); vecChannel.push_back(26);
  vecResID.push_back(resID); vecChannel.push_back(25);
  vecResID.push_back(resID); vecChannel.push_back(24);
  vecResID.push_back(resID); vecChannel.push_back(23);
  vecResID.push_back(resID); vecChannel.push_back(22);
  vecResID.push_back(resID); vecChannel.push_back(21);
  vecResID.push_back(resID); vecChannel.push_back(20);
  vecResID.push_back(resID); vecChannel.push_back(19);
  vecResID.push_back(resID); vecChannel.push_back(18);
  vecResID.push_back(resID); vecChannel.push_back(17);
  vecResID.push_back(resID); vecChannel.push_back(16);
  vecResID.push_back(resID); vecChannel.push_back(15);
  vecResID.push_back(resID); vecChannel.push_back(14);
  vecResID.push_back(resID); vecChannel.push_back(13);
  vecResID.push_back(resID); vecChannel.push_back(12);
  vecResID.push_back(resID); vecChannel.push_back(11);
  vecResID.push_back(resID); vecChannel.push_back(10);
  vecResID.push_back(resID); vecChannel.push_back(9);
  vecResID.push_back(resID); vecChannel.push_back(8);
  vecResID.push_back(resID); vecChannel.push_back(7);
  vecResID.push_back(resID); vecChannel.push_back(6);
  vecResID.push_back(resID); vecChannel.push_back(5);
  vecResID.push_back(resID); vecChannel.push_back(4);
  vecResID.push_back(resID); vecChannel.push_back(3);
  vecResID.push_back(resID); vecChannel.push_back(2);
  vecResID.push_back(resID); vecChannel.push_back(1);
  vecResID.push_back(resID); vecChannel.push_back(0);  
  
}


void createResource2(vector<csc::ResID> &vecResID, vector<csc::Channel> &vecChannel)
{
  ResID resID = 0x0;
  setChassisInResID(resID, 0);
  setSlotInResID(resID, 1);

  vecResID.push_back(resID); vecChannel.push_back(0); //  res [0,0], OMNI 0, Channel 0
  vecResID.push_back(resID); vecChannel.push_back(1); //  res [0,0], OMNI 0, Channel 1
  vecResID.push_back(resID); vecChannel.push_back(2); //  res [0,0], OMNI 0, Channel 2
  vecResID.push_back(resID); vecChannel.push_back(3); //  res [0,0], OMNI 0, Channel 2

}

