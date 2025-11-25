/**
 *  Copyright(C) Credence Systems Corporation 2004.
 *  All rights reserved.
 *
 *  UT_DPIN96CardImp - unit test of DPIN96 at service layer
 * 
 * //<unitTestName>UT_DPIN96CardImp</unitTestName>
 * //<unitTestFiles>
 * //DPIN96CardImp.cpp
 * //</unitTestFiles>
 *
 * @author Gary L. Schaps
 * @version 11/11/04
 */
#include <iostream>
#include <fstream>

#include "CInstrumentInfo.h"
#include "CException.h"
#include "CSCGenericException.h"
#include "CscDmdApi.h"
                               
#include "DPIN96CardImp.h"
#include "CInstrumentManager.h"

#include "CSCMessageDriverInterface.h"
#include "CSCRT_DPIN96PGCommRamRT.h"

#include "testerbus/instrument/InstrumentInfo.h"

#ifdef CSC_BENCHMARK_EN
#include "CSCTracer.h"
#endif

#include "UT_ServicesUtil.h"

#ifdef DIAMOND_LINUX
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#endif
#include "csc_rt.h"

using namespace std;
using namespace csc;
using namespace CSC::DMD;
using namespace LTXC;

bool testDPIN96Timing(
    Core::InstrumentInfo const * instInfo,
    int mod,
    int slot,
    bool simulation);
#ifdef CSC_BENCHMARK_EN
void runBenchMarkTest(Core::InstrumentInfo const * instInfo, int mod, int slot, bool simulation);
#endif
void testCommRam(Core::InstrumentInfo const * instInfo);

//const string LOGFILE  = getenv("DMD") + "/tools/unitTestSupportFiles/test_DPIN96_2.log";

//constants for benchmarking
#ifdef CSC_BENCHMARK_EN
double CPU_SPEED = 2395.902;  //MHz  
#endif


int main()
{
  //int timerSetup = 0;	
    int result = 0;
    // bool errFlag = false;
    
    CSCMessageDriverInterface *pMsgDrvIf = CSCMessageDriverInterface::getInstance();
    //CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
    vector<CSCTHConfigMap::SlotConfigMap> slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator  configIter;

    //for benchmarking purposes
#ifdef CSC_BENCHMARK_EN
     CSCTRACER_SETCLKRATE(CPU_SPEED); //MHz
#endif

    pMsgDrvIf->getTestHeadConfig( slotConfigMapVec );
    
    try {
      CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
      pIManager->initIM();
      pIManager->initInstruments();
      pIManager->initCleanup();
      int module = 0;
      int slot   = 0;
      int n      = 0;
      int brdOffset = 0;
      //char filNameBuff[64];
      //char tempBuff[128];
      teInstrumentType instType;
      //UINT32 data;
      fstream fOut;
      for( configIter = slotConfigMapVec.begin(), brdOffset=0;
           configIter != slotConfigMapVec.end();
           ++configIter ){
        module  = configIter->get_m_module();
        slot    = configIter->get_m_slot();
        instType= configIter->get_m_instrumentType();
        n       = module * KMAX_SLOT + slot;
        
        if (instType == csc::keInstrumentType_DPin96){
          if (UT_ServicesUtil::isOnline()){
            testDPIN96Timing(
              pMsgDrvIf->getInstInfoObj(module, slot),
              module,
              slot,
              false);
            //testing out the PG Communication RAM access
            testCommRam(pMsgDrvIf->getInstInfoObj(module, slot));
          }
          
#ifdef CSC_BENCHMARK_EN
          runBenchMarkTest(pMsgDrvIf->getInstInfoObj(module, slot), module, slot, false);
#endif
          
        }else if (UT_ServicesUtil::isSimulation()){
          if (testDPIN96Timing(0, 0, 0, true) != 0){
            cerr << "Timing load failed" << endl;
            result = 1;
          }
#ifdef CSC_BENCHMARK_EN
          runBenchMarkTest(0, 0, 0, true);
#endif
        }else{
          // primarily an online / simulation test
#ifdef CSC_BENCHMARK_EN
          runBenchMarkTest(0, 0, 0, true);
#endif
        }
      }
    } 

    catch (CSCErrorException &e ) {
      result = 10;
    }

    catch(exception& e){
      cerr << e.what() << endl;
      result = 12;
    }


    if( result == 0 ){
        cout << "UT_DPIN96CardImp Test PASSED!" << endl;
    }else{
        cout << "UT_DPIN96CardImp Test FAILED!" << endl;
    }
    return result;
}

void
testCommRam(Core::InstrumentInfo const * instInfo){
  //create the RT reader writer
  unsigned long dataSize = 20; 
  unsigned long numStart = 10;
  unsigned long commRamSize = 1024;
  unsigned long i, j;
  unsigned long addr;
  unsigned long addr_readback;
  unsigned long omni;
  unsigned long long dataList[20];
  unsigned long long dataList_readback[20];
  unsigned long long entireCommRam[1024];
  unsigned long long content = 0;

  DPIN96ReaderWriterRT* pReaderWriter = new DPIN96ReaderWriterRT(instInfo);
  DPIN96PGCommRamRT* pCommRam = new DPIN96PGCommRamRT(pReaderWriter);
  
  for(i = 0; i < numStart; i++){
    addr = i * 100;
    for(omni = 0; omni <2; omni++){
      for(j = 0; j < dataSize; j++){
        dataList[j] = (j*100+1);
      }
      //write dataList to the start address
      cout << "Setting CommRam address for omni#" << omni 
           << " to address " << addr << endl;
      pCommRam->setAddress(omni, addr);
      
      pCommRam->getAddress(omni, addr_readback);      
      //write dataList to the start address
      cout << "Getting CommRam address for omni#" << omni 
           << " address readback is " << addr_readback << endl;
      
      if(addr != addr_readback){
        throw domain_error("SetCommRamAddress() and GetCommRamAddress() does not work!");
      }

      cout << "Setting CommRam content for omni#" << omni 
           << " to address " << addr << endl;
      pCommRam->setContent(omni, 
                           addr, 
                           (addr+dataSize-1), 
                           dataList);
      cout << "Getting CommRam content for omni#" << omni 
           << " at address " << addr_readback << endl;
      pCommRam->getContent(omni, 
                           addr, 
                           (addr+dataSize-1), 
                           dataList_readback);
      for(j = 0; j < dataSize; j++){
        if(dataList[j] != dataList_readback[j]){ 
          throw domain_error("SetCommRamContent() and getCommRamContent() does not work!");
        }
      }
      //check to see clearing a single address content works
      cout << "Clearing CommRam Entry #" << (addr+5) << " for Omni#" << omni << endl;
      pCommRam->setContent(omni, 
                           addr+5,
                           addr+5,
                           &content);
      dataList[5] = content;
      pCommRam->getContent(omni, 
                           addr, 
                           (addr+dataSize-1), 
                           dataList_readback); 
      for(j = 0; j < dataSize; j++){
        if(dataList[j] != dataList_readback[j]){ 
          throw domain_error("clearCommRAM(address) does not work!");
        }
      }      
    }
  }

  //check out the clear
  for(omni = 0; omni <2; omni++){
    cout << "Clearing CommRam for Omni#" << omni << endl;
    pCommRam->clearRam(omni);
    pCommRam->getContent(omni, 0, (commRamSize-1), entireCommRam);
    for(i = 0 ; i < commRamSize; i++){
      if(entireCommRam[i] != 0){
        throw domain_error("clearCommRam() does not work!");
      }
    }
  }
  delete pReaderWriter;
  delete pCommRam;
  
}

#ifdef CSC_BENCHMARK_EN
void
runBenchMarkTest(Core::InstrumentInfo const * instInfo, int mod, int slot, bool simulation){
    //
    //  instantiate DPIN96CardImp and exercise its'
    //  load{Period, Timing, Format} methods as well as
    //  set/get Timing and set/get Period
    //
    CSCDPIN96CardImp *pCardImp;
    if (simulation == true){
        pCardImp = new CSCDPIN96CardImp(instInfo, 0, 0, "");
    }else{
        pCardImp = new CSCDPIN96CardImp(instInfo, mod, slot, "");
    }
    DPIN96RT* pRT = pCardImp->getRT();
    pRT->init_vars_l(96);
    pRT->vp_init(0);
    
    csc::UINT32 temp1 = 0;
    csc::UINT32 &EdgePlacement = temp1;
    csc::UINT32 temp2 = 1234570;
    csc::SignalID sigID;
    int  offset, edgeNum, i;

    cout << "Bench Marking CSCDPIN96CardImpl::setTiming() & CSCDPIN96CardImpl::getTiming()" << endl;
    sigID=0; 
    offset=0;
    edgeNum=0;
    for(i = 0; i<50; i++){
      CSCTRACER_TMRSTART( "pCardImpl->setTiming()                            ");
      pCardImp->setTiming(sigID, offset, edgeNum, temp2);
      CSCTRACER_TMREND(   "pCardImpl->setTiming()                            ", "");
    }

    for(i = 0; i<50; i++){
      CSCTRACER_TMRSTART( "pCardImpl->getTiming()                            ");
      pCardImp->getTiming(sigID, offset, edgeNum, EdgePlacement);
      CSCTRACER_TMREND(   "pCardImpl->getTiming()                            ", "");
    }
    
    //benchmark loadFormat()
    cout << "Bench Marking CSCDPIN96CardImpl::LoadFormat() with loading all 256 Format values" << endl;
    sigID = 4;
    vector<UINT32> fset_temp;
    for(i = 0; i<256; i++){
      fset_temp.push_back(i);
    }

    for(i = 0; i<50; i++){
      CSCTRACER_TMRSTART( "pCardImpl->loadFormat()                           ");
      pCardImp->loadFormat(sigID, fset_temp); 
      CSCTRACER_TMREND(   "pCardImpl->loadFormat()                           ", "");
    }

    //benchmarking loadEdgePlacement()
    cout << "Bench Marking CSCDPIN96CardImpl::LoadEdgePlacement() with loading all 4*256 EP values" << endl;
    sigID=4; 
    vector<UINT32> EP_temp0;
    vector<UINT32> EP_temp1;
    vector<UINT32> EP_temp2;
    vector<UINT32> EP_temp3;
    
    for(i = 0; i< 256; i++){
      EP_temp0.push_back(i);
    }

    for(i = 0; i< 256; i++){
      EP_temp1.push_back(i);
    }

    for(i = 0; i< 256; i++){
      EP_temp2.push_back(i);
    }

    for(i = 0; i< 256; i++){
      EP_temp3.push_back(i);
    }

    for(i = 0; i<50; i++){
      CSCTRACER_TMRSTART( "pCardImpl->loadEdgePlacement()                    ");
      pCardImp->loadEdgePlacement(sigID, 0, EP_temp0);
      pCardImp->loadEdgePlacement(sigID, 1, EP_temp1);
      pCardImp->loadEdgePlacement(sigID, 2, EP_temp2);
      pCardImp->loadEdgePlacement(sigID, 3, EP_temp3);
      CSCTRACER_TMREND(   "pCardImpl->loadEdgePlacement()                    ", "");
    }

    //benchmarking loadPeriod()
    cout << "Bench Marking CSCDPIN96CardImpl::LoadPeriod() with loading all 256 EP values" << endl;
    sigID=7; 
    vector<UINT32> period_temp;
    int min_period_value = 10000;
    for(i = 0; i<256; i++){
      period_temp.push_back(i+min_period_value);
    }

    for(i = 0; i<50; i++){
      CSCTRACER_TMRSTART( "pCardImpl->loadPeriod()                           ");
      pCardImp->loadPeriod(period_temp); 
      CSCTRACER_TMREND(   "pCardImpl->loadPeriod()                           ", "");
    }

    //benchmarking disable/enable Comparator()
    cout << "Bench Marking CSCDPIN96CardImpl::disableComparator() & CSCDPIN96CardImpl::enableComparator()" << endl;
    for(i = 0; i<50; i++){
      CSCTRACER_TMRSTART( "pCardImpl->disableComparator()                    ");
      pCardImp->disableComparator(4); 
      CSCTRACER_TMREND(   "pCardImpl->disableComparator()                    ", "");
    }

    for(i = 0; i<50; i++){
      CSCTRACER_TMRSTART( "pCardImpl->enableComparator()                     ");
      pCardImp->enableComparator(4); 
      CSCTRACER_TMREND(   "pCardImpl->enableComparator()                     ", "");
    }

    for(i = 0; i<50; i++){
      CSCTRACER_TMRSTART( "pCardImpl->getComparatorStatus()                  ");
      pCardImp->enableComparator(4); 
      CSCTRACER_TMREND(   "pCardImpl->getComparatorStatus()                  ", "");
    }

}
#endif

bool testDPIN96Timing(
    Core::InstrumentInfo const * instInfo,
    int mod,
    int slot,
    bool simulation)
{
    //
    //  instantiate DPIN96CardImp and exercise its'
    //  load{Period, Timing, Format} methods as well as
    //  set/get Timing and set/get Period
    //
    CSCDPIN96CardImp *pCardImp;
    if (simulation == true){
        pCardImp = new CSCDPIN96CardImp(instInfo, 0, 0, "");
    }else{
        pCardImp = new CSCDPIN96CardImp(instInfo, mod, slot, "");
    }
    DPIN96RT* pRT = pCardImp->getRT();
    pRT->init_vars_l(96);
    pRT->vp_init(0);
    
    csc::UINT32 temp1 = 0;
    csc::UINT32 &EdgePlacement = temp1;
    csc::UINT32 temp2 = 1234570;
    csc::SignalID sigID;
    int  offset, edgeNum, i;
    bool result = true;
    //csc::SignalID ASignalInOmni0 = 4;
    csc::SignalID ASignalInOmni1 = 56;
    vector<UINT32> fset_temp;
    vector<UINT32> EP_temp;
    int t1 = 0;
    csc_rt::UINT vplist[2];

    unsigned long setValue = 0;
    unsigned long getValue = 0;
    
    //
    // set/getTiming() test
    //
    cout << "Set/Get Timning Test" << endl;

    for(sigID = 0; sigID < 96; sigID++){
      //sigID=ASignalInOmni1; 
      offset=0;
      edgeNum=0;
      pCardImp->setTiming(sigID, offset, edgeNum, temp2);
      cout << "setTiming: signal=" << sigID << ", offset=" << offset << ", edge=" 
           << edgeNum << ", EdgePlacement=" << temp2 << endl;  
      pCardImp->getTiming(sigID, offset, edgeNum, EdgePlacement);
      cout << "getTiming: signal=" << sigID << ", offset=" << offset << ", edge=" 
           << edgeNum << ", EdgePlacement=" << EdgePlacement<< endl;  
      if (EdgePlacement != temp2){
        throw domain_error("getTiming returned wrong value"); 
      }
    }
#if 0
    sigID=ASignalInOmni0; 
    offset=255;
    edgeNum=2;
    pCardImp->setTiming(sigID, offset, edgeNum, temp2);
    cout << "setTiming: signal=" << sigID << ", offset=" << offset << ", edge=" 
	    << edgeNum << ", EdgePlacement=" << temp2 << endl;  
    pCardImp->getTiming(sigID, offset, edgeNum, EdgePlacement);
    cout << "getTiming: signal=" << sigID << ", offset=" << offset << ", edge=" 
	    << edgeNum << ", EdgePlacement=" << EdgePlacement<< endl;  
    if (EdgePlacement != temp2){
        cerr << "  getTiming returned wrong value" << endl; 
	result = false;
    }

    sigID=2; 
    offset=150;
    edgeNum=3;
    pCardImp->setTiming(sigID, offset, edgeNum, temp2);
    cout << "setTiming: signal=" << sigID << ", offset=" << offset << ", edge=" 
	    << edgeNum << ", EdgePlacement=" << temp2 << endl;  
    pCardImp->getTiming(sigID, offset, edgeNum, EdgePlacement);
    cout << "getTiming: signal=" << sigID << ", offset=" << offset << ", edge=" 
	    << edgeNum << ", EdgePlacement=" << EdgePlacement<< endl;  
    if (EdgePlacement != temp2){
        cerr << "  getTiming returned wrong value" << endl; 
	result = false;
    }

    sigID=3; 
    offset=90;
    edgeNum=3;
    pCardImp->setTiming(sigID, offset, edgeNum, temp2);
    cout << "setTiming: signal=" << sigID << ", offset=" << offset << ", edge=" 
	    << edgeNum << ", EdgePlacement=" << temp2 << endl;  
    pCardImp->getTiming(sigID, offset, edgeNum, EdgePlacement);
    cout << "getTiming: signal=" << sigID << ", offset=" << offset << ", edge=" 
	    << edgeNum << ", EdgePlacement=" << EdgePlacement<< endl;  
    if (EdgePlacement != temp2){
        cerr << "  getTiming returned wrong value" << endl; 
	result = false;
    }

#endif

    //
    // set/getPeriod() test - minimum period is 10000 (10 ns)
    //
    cout << "Set Period Test" << endl;
    sigID=3; 
    const csc::UINT32 period = 10000;
    csc::UINT32 temp = 0;
    csc::UINT32& periodValue = temp;
    pCardImp->setPeriod(sigID, period);
    cout << "setPeriod: signal=" << sigID << ", period=" << period << endl;
    pCardImp->getPeriod(sigID, periodValue);
    cout << "getPeriod: signal=" << sigID << ", period=" << periodValue << endl;
    if (periodValue != period){
        throw domain_error("getPeriod returned wrong value"); 
    }
    sigID=ASignalInOmni1; 
    const csc::UINT32 period2 = 20000;
    temp = 0;
    periodValue = temp;
    pCardImp->setPeriod(sigID, period2);
    cout << "setPeriod: signal=" << sigID << ", period=" << period2 << endl;
    pCardImp->getPeriod(sigID, periodValue);
    cout << "getPeriod: signal=" << sigID << ", period=" << periodValue << endl;
    if (periodValue != period2){
        throw domain_error("getPeriod returned wrong value"); 
    }
    sigID=4; 
    const csc::UINT32 period3 = 30000;
    temp = 0;
    periodValue = temp;
    pCardImp->setPeriod(sigID, period3);
    cout << "setPeriod: signal=" << sigID << ", period=" << period3 << endl;
    pCardImp->getPeriod(sigID, periodValue);
    cout << "getPeriod: signal=" << sigID << ", period=" << periodValue << endl;
    if (periodValue != period3){
        throw domain_error("getPeriod returned wrong value"); 
    }

    //
    // load fset test
    //
    cout << "Load FSET Test" << endl;
    sigID=4; 
    for(sigID = 0; sigID < 96; sigID++){
      cerr << "Loading Fset test for signal " << sigID << endl;
      fset_temp.push_back(0x01010101);
      fset_temp.push_back(0x02020202);
      fset_temp.push_back(0x03030303);
      fset_temp.push_back(0x04040404);
      fset_temp.push_back(0x05050505);
      fset_temp.push_back(0x06060606);
      fset_temp.push_back(0x07070707);
      fset_temp.push_back(0x08080808);
      vector<UINT32>& FormatList = fset_temp;
      pCardImp->loadFormat(sigID, FormatList);
      RtTgFmt f1[8];
      RtTgFmt f2[8];
      RtTgFmt f3[8];
      RtTgFmt f4[8];
      pCardImp->getOmniVPList(sigID, vplist); 
      pRT->tg_get_rng_f1(vplist[1], 0, 8, f1); 
      pRT->tg_get_rng_f2(vplist[1], 0, 8, f2); 
      pRT->tg_get_rng_f3(vplist[1], 0, 8, f3); 
      pRT->tg_get_rng_f4(vplist[1], 0, 8, f4); 
      for (i=0; i<8; ++i){
        t1 =  f1[i] & 0xff;
	t1 |= (f2[i] & 0xff) << 8;
	t1 |= (f3[i] & 0xff) << 16;
	t1 |= (f4[i] & 0xff) << 24;
	if ((unsigned long)t1 != FormatList.at(i)){
            cerr << " format " << hex << "0x" << t1 << " != 0x" << hex << FormatList.at(i) << endl; 
	    throw domain_error("Load FSET test failed!");
        }else{
          cerr << " format " << hex << "0x" << t1 << " == 0x" << hex << FormatList.at(i) << endl; 
	}
      }
      fset_temp.clear();
    }
    //
    // load timing test
    //
    cout << "Load Timing Test" << endl;
    sigID=4; 
    for(sigID = 0; sigID < 96; sigID++){
      cerr << "Loading Timing test for signal " << sigID << endl;
      EP_temp.push_back(10000);
      EP_temp.push_back(10000);
      EP_temp.push_back(10000);
      EP_temp.push_back(10000);
      EP_temp.push_back(20000);
      EP_temp.push_back(20000);
      EP_temp.push_back(20000);
      EP_temp.push_back(20000);
      EP_temp.push_back(30000);
      EP_temp.push_back(30000);
      EP_temp.push_back(30000);
      EP_temp.push_back(30000);
      EP_temp.push_back(40000);
      EP_temp.push_back(40000);
      EP_temp.push_back(40000);
      EP_temp.push_back(40000);
      EP_temp.push_back(50000);
      EP_temp.push_back(50000);
      EP_temp.push_back(50000);
      EP_temp.push_back(50000);
      EP_temp.push_back(60000);
      EP_temp.push_back(60000);
      EP_temp.push_back(60000);
      EP_temp.push_back(60000);
      EP_temp.push_back(70000);
      EP_temp.push_back(70000);
      EP_temp.push_back(70000);
      EP_temp.push_back(70000);
      EP_temp.push_back(80000);
      EP_temp.push_back(80000);
      EP_temp.push_back(80000);
      EP_temp.push_back(80000);
      vector<UINT32> EPList = EP_temp;
      vector<UINT32> EPList_converted = EPList;
      
      pCardImp->loadEdgePlacement(sigID, 0, EPList);
      pCardImp->loadEdgePlacement(sigID, 1, EPList);
      pCardImp->loadEdgePlacement(sigID, 2, EPList);
      pCardImp->loadEdgePlacement(sigID, 3, EPList);
      UINT32 edge1[32];
      UINT32 edge2[32];
      UINT32 edge3[32];
      UINT32 edge4[32];
      pCardImp->getOmniVPList(sigID, vplist); 
      pRT->tg_set_get_tset(vplist[1], static_cast<RtTgEdge>(0), 0, 31, &edge1[0], true); 
      pRT->tg_set_get_tset(vplist[1], static_cast<RtTgEdge>(1), 0, 31, &edge2[0], true); 
      pRT->tg_set_get_tset(vplist[1], static_cast<RtTgEdge>(2), 0, 31, &edge3[0], true); 
      pRT->tg_set_get_tset(vplist[1], static_cast<RtTgEdge>(3), 0, 31, &edge4[0], true);
      
      for (i=0; i<32; ++i){
       	pRT->conv_kalos_to_int(RT_CONV_TG_TSET, edge1[i], &t1);
	if ((unsigned long)t1 != EPList[i]){
          cerr << "edge one placement " << dec << t1 << " != " << dec << EPList[i] << endl; 
          throw domain_error("Load Tset failed on egde 1");
        }else{
          cerr << "edge one placement " << dec << t1 << " == " << dec << EPList[i] << endl; 
        }
      }
      for (i=0; i<32; ++i){
       	pRT->conv_kalos_to_int(RT_CONV_TG_TSET, edge2[i], &t1);
	if ((unsigned long)t1 != EPList[i]){
          cerr << "edge two placement " << dec << t1 << " != " << dec << EPList[i] << endl; 
          throw domain_error("Load Tset failed on egde 2");
	}else{
          cerr << "edge two placement " << dec << t1 << " == " << dec << EPList[i] << endl; 
	}
        
      }
      for (i=0; i<32; ++i){
       	pRT->conv_kalos_to_int(RT_CONV_TG_TSET, edge3[i], &t1);
	if ((unsigned long)t1 != EPList[i]){
          cerr << "edge three placement " << dec << t1 << " != " << dec << EPList[i] << endl; 
          throw domain_error("Load Tset failed on egde 3");
        }else{
          cerr << "edge three placement " << dec << t1 << " == " << dec << EPList[i] << endl;
        }
      }
      for (i=0; i<32; ++i){
       	pRT->conv_kalos_to_int(RT_CONV_TG_TSET, edge4[i], &t1);
	if ((unsigned long)t1 != EPList[i]){
          cerr << "edge four placement " << dec << t1 << " != " << dec << EPList[i] << endl; 
          throw domain_error("Load Tset failed on egde 4");
        }else{
          cerr << "edge four placement " << dec << t1 << " == " << dec << EPList[i] << endl; 
	}
      }
      EP_temp.clear();
    }
    
    //
    // load period test
    //
    cout << "Load Period Test" << endl;
    sigID=7; 
    vector<UINT32> period_temp;
    period_temp.push_back(10000);
    period_temp.push_back(20000);
    period_temp.push_back(30000);
    period_temp.push_back(40000);
    period_temp.push_back(50000);
    period_temp.push_back(60000);
    period_temp.push_back(70000);
    period_temp.push_back(80000);
    period_temp.push_back(90000);
    period_temp.push_back(100000);
    vector<UINT32>& PeriodList = period_temp;
    pCardImp->loadPeriod(PeriodList);
    UINT32 periods[10];
    pRT->tg_get_kalos_periods(OMNI, 0, 9, periods); 
    for (i=0; i<10; ++i){
        if (periods[i] != PeriodList.at(i)){
            cerr << "period " << dec << periods[i] << " != " << dec << PeriodList.at(i) << endl; 
            throw domain_error("Load period test failed");
        }else{
            cerr << "period " << dec << periods[i] << " == " << dec << PeriodList.at(i) << endl; 
	}
    }

    //disable/enable comparator and get comparator status check
    //writing to group id 4, this is constant so we can test out just 
    //the functions and not the vp map
    cout << "Disable/Enable comparator Test" << endl;
    pCardImp->disableComparator(4);
    if(pCardImp->getComparatorStatus(4) == CMP_ENABLE){
      throw domain_error("CSCDPIN96CardImp::disableComparator() is not working.");
    }

    pCardImp->enableComparator(4);
    if(pCardImp->getComparatorStatus(4) != CMP_ENABLE){
      throw domain_error("CSCDPIN96CardImp::enableComparator() is not working.");
    }
    
    //test out the set and get format stuff
    cout << "Testing setFormat() and getFormat() functionality" << endl;
    for(sigID = 0; sigID < 96; sigID++){
      for(offset = 0; offset < 256; offset++){
        setValue = sigID+offset;
        pCardImp->setFormat(sigID, offset, setValue);
        pCardImp->getFormat(sigID, offset, getValue);
        if(setValue != getValue){
          throw domain_error("CSCDPIN96CardImp::setFormat() & getFormat() is not working.");
        }else{
          cout << "SetValue = " << setValue << "      getValue = " << getValue << endl;
        }
      }
    }

    delete(pCardImp);
    pCardImp =  0;
    return result;

}
