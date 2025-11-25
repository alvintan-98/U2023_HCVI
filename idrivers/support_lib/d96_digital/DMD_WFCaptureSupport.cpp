#include "CPateRegDef.h"
   #include <stdint.h>  //contains declaration for uint64_t
#include "CSCSV_DigiCaptureManager.h"
#include <vector>
#include <string>
#include "CSCWaveSchemeException.h"
#include <cmath>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class
#include "DMD_PatternExec.h"
#include "DMD_DigCaptMemMgr.h"

#include "DMD_WFCaptureSupport.h"
#include "DMD_BurstLoader.h"
#include "Profiler/Region_Timer.hxx"

using namespace std;
using namespace csc;
using namespace CSC::DMD;

extern string DMD_GetPinNameFromPgid(int pgid);


DMD_WFCPContext::DMD_WFCPContext():
  m_dcmCapturePtr(0),
  m_bDCMRestore(false),
  m_site(0),
  m_start(-1),
  m_capStartAddr(-1),
  m_count(-1),
  m_validContext (false),
  m_contextSaved(false)
{
    m_seqStartAddr = DMD_PatternExec::getLastBurstStartAddr();
    m_seqStopAddr = DMD_PatternExec::getLastBurstStopAddr();
    int activeDigitalId = UTLTestProgSupport::GetActiveDigitalID();
    m_wfCompiler = DMD_WFCManager::Instance()-> getWFCompiler(activeDigitalId);
    m_capMemoryAddr  = DMD_DigCaptMemMgr::getInstance()->getNextAvailAddr();
    m_vecInvalidFormat.clear();
}

void
DMD_WFCPContext::SetInstrumentInfo(void *instrumentPtr, int timeOut, int objId, int site)
{
    m_instrumentType = static_cast<CSCInstrumentType *>(instrumentPtr);
    m_pIM = CSCInstrumentManager::getIMInstance();
    m_WFCaptureObjID = objId;
    m_site = site;
}

DMD_WFCPContext::~DMD_WFCPContext()
{
  m_mapSigVohVal.clear();
  m_mapSigRange.clear();
  m_mapSigVolVal.clear();
  m_sigDisComparatorList.clear();
  m_vecInvalidFormat.clear();

  m_vecDCM_startLabelNameList.clear();
  m_vecDCM_endLabelNameList.clear();
  
  m_seqStartAddr  = 0;
  m_seqStopAddr = 0;
  m_capMemoryAddr = 0;

  map<int, map<csc::UINT32, signed int> >::iterator outIter;
  for(  outIter=  m_mapSweepableFsetEdge.begin();
	outIter!= m_mapSweepableFsetEdge.end();
	++outIter ) {
    outIter->second.clear();
  }
  m_mapSweepableFsetEdge.clear();

  map<int, std::map<csc::UINT32, signed int> >::iterator mapTsetIter;
  for( mapTsetIter =  m_mapTsetEdge.begin();
       mapTsetIter != m_mapTsetEdge.end();
       ++mapTsetIter ) {
    mapTsetIter->second.clear();
  }
  m_mapTsetEdge.clear();
  m_mapCycVmem.clear();
  m_tsetFsets.clear();
  m_mapVmemPeriod.clear();
}

unsigned int 
DMD_WFCPContext::getCapMemoryAddr()
{
    return m_capMemoryAddr;
}

void DMD_WFCPContext::saveContext(const utl_IPinML &pins,
                                        int capStartAddr,
                                        int start,
                                        int count)
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    m_capStartAddr = capStartAddr;
    m_start = start;
    m_count = count;
    // no need to save timing because the store state will store the data.
    // The setcapturetiming only update the hardware, not the store state.
    save_voltage(pins);
    save_dcm();
    saveDCMCapturePtr();
    setupForCaptureBurst(pins, m_start, m_capStartAddr, m_count);
    m_validContext = true;
    m_contextSaved = true;
}

void DMD_WFCPContext::getSweepableEdges(const utl_IPinML& pins)
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    if (!m_wfCompiler)
    {return; }

    readCapInfo(pins, m_start, m_count);

    for (utl_IPinMLIter pItr = pins.Begin(UTL_DMDSites::getUnisonSite(m_site)); !pItr.End(); pItr++)
    {
        std::map<csc::UINT32, signed int>  fsetEdges, tsetEdges;
        if (m_wfCompiler->GetCaptureEdge((*pItr).GetPgid(), m_tsetFsets, fsetEdges, tsetEdges) == false)
        {
            m_vecInvalidFormat.push_back(true);
        }
        else
            m_vecInvalidFormat.push_back(false);

        m_mapSweepableFsetEdge.insert(make_pair((*pItr).GetPgid(), fsetEdges));
        m_mapTsetEdge.insert(make_pair((*pItr).GetPgid(), tsetEdges));
    }
}

void DMD_WFCPContext::setNewContext()
{
    int startCyc, endCyc;
    getStartStopCycle (startCyc, endCyc);

    vector<VecMemAddr> DCMstartAddrList;
    vector<VecMemAddr> DCMendAddrList;
    
    DCMstartAddrList.push_back((m_capStartAddr != -1) ? m_capStartAddr : m_seqStartAddr);
    DCMendAddrList.push_back(m_seqStopAddr);

    setWaveTool_dcm(DCMstartAddrList, DCMendAddrList, startCyc, endCyc);
    setSweepableEdges();
}

void DMD_WFCPContext::restoreContext()
{
    if (m_contextSaved)
    {
        restore_voltage(); 

        vector<VecMemAddr> DCMstartAddrList;
        vector<VecMemAddr> DCMendAddrList;

        DCMstartAddrList.push_back(m_dcm.capStartAddr);
        DCMendAddrList.push_back(m_seqStopAddr);

        disableWaveTool_dcm(DCMstartAddrList, DCMendAddrList);
        restore_dcm();
        restoreDCMCapturePtr();
        restoreSweepableEdges();
        if (m_wfCompiler)
            m_wfCompiler->RestoreTiming();
        m_contextSaved = false;
    }

    m_count = -1;
    m_start = -1;
    m_capStartAddr = -1;
    m_validContext = false;
}

void DMD_WFCPContext::sweepEdgeOnFly(int iteration,
                                     const std::vector<int>& vecElementalSig,
                                     csc::CycleCount realCycCnt,
                                     int maxSample,
                                     double deltaTime,
                                     std::vector<CSCWaveToolCompareLevel *>& capSigLevels)
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    //
    // Setup Voltage levels
    if (iteration == 0 || iteration == maxSample)
    {
        vector<CSCWaveToolCompareLevel *>::iterator voltIter;
        double hi, lo, range;
        for (voltIter =   capSigLevels.begin(); voltIter !=  capSigLevels.end(); ++voltIter)
        {
            (*voltIter)->getCompareLevels(hi, lo, range);
            // DCM only use low comparator. first run, set lo, second run set
            // hi.
            if (iteration == 0)
            {
                setVoltage((*voltIter)->getSignalID(), lo, range);
            }
            else
            {
                setVoltage((*voltIter)->getSignalID(), hi, range);
            }
        }
    }
    //
    // Setup timing for next execution
    vector<int>::const_iterator sigIter;
    for (sigIter =  vecElementalSig.begin(); sigIter != vecElementalSig.end(); ++sigIter)
    {
        map<UINT32, signed int> mapTsetEdge;
        map<UINT32, signed int>::iterator iter;
        map<int, map<csc::UINT32, signed int> >::iterator tsetEdgeIter = m_mapTsetEdge.find(*sigIter);
        mapTsetEdge = tsetEdgeIter->second;
        for (iter =  mapTsetEdge.begin(); iter != mapTsetEdge.end(); ++iter)
        {
            UINT32 tset    = iter->first;
            UINT32 edgeNum = iter->second;
            double currTime = ((iteration % maxSample) + 1) * deltaTime;
            m_wfCompiler->SetCaptureTiming(*sigIter, tset, edgeNum, currTime);
        }
    } // for sigIter
      //
      // Set the address where we will capture the results of the next execution
//    VecMemAddr capMemAddr = realCycCnt * iteration + m_capMemoryAddr;
//    DMD_PatternExec::setStartAddress(m_seqStartAddr, capMemAddr);
}

void DMD_WFCPContext::save_voltage(const utl_IPinML &pins )
{
   CSC::DMD::CSCCmpStatus cmpStatus;

   m_mapSigVohVal.clear();
   m_mapSigRange.clear();
   m_mapSigVolVal.clear();
   m_sigDisComparatorList.clear();
   
   for (utl_IPinMLIter pItr = pins.Begin(UTL_DMDSites::getUnisonSite(m_site)); !pItr.End(); pItr++)
   {
      csc::SignalID sigId = UTL_DMDGetSignalID((*pItr));
      double voh, vol, range = 8; 
      m_instrumentType->getVOH(sigId, voh);
      m_instrumentType->getVOL(sigId, vol);
      m_instrumentType->getVRange(sigId, range);

      m_mapSigVohVal.insert( make_pair(sigId, voh) );
      m_mapSigRange.insert( make_pair(sigId, range ));
      m_mapSigVolVal.insert( make_pair(sigId, vol));
      //Enable comparator state 
     cmpStatus = m_instrumentType->getComparatorStatus(sigId);
     if (cmpStatus == CSC::DMD::CMP_DISABLE) {
      //cout<<"save PTdisabled Comparator="<<*iter<<endl;
      m_instrumentType->enableComparator(sigId);
      m_sigDisComparatorList.push_back(sigId );
    }

  } // for loop
} 

void  DMD_WFCPContext::setVoltage( csc::SignalID sigID,
					double vol,
					double range )
{
      // -1.0 is minimun voltage in DPIN96
      // Please see EL format for more detailed reference
      m_instrumentType->setVOH(sigID, range, 6.0 );
      //cout << "set sigName: " << *iter << "\tvol= " << vol << endl;
      m_instrumentType->setVOL(sigID, range, vol );
}

void DMD_WFCPContext::restore_voltage()
{
   if( m_mapSigVohVal.empty()&& 
      m_mapSigVolVal.empty()&& m_sigDisComparatorList.empty() ) {
      return;
   }


    map<csc::SignalID, double>::const_iterator voltIter;
    map<csc::SignalID, double>::const_iterator rangeIter;
   
    
    for( voltIter =  m_mapSigVohVal.begin(), rangeIter = m_mapSigRange.begin();
	 voltIter != m_mapSigVohVal.end();
	 ++voltIter, ++rangeIter ) {
      m_instrumentType->setVOH(voltIter->first, rangeIter->second, voltIter->second);
    }
    
    for( voltIter =  m_mapSigVolVal.begin(), rangeIter = m_mapSigRange.begin();
	 voltIter != m_mapSigVolVal.end();
	 ++voltIter, ++rangeIter ) {
     m_instrumentType->setVOL(voltIter->first, rangeIter->second, voltIter->second);
    }

    vector<csc::SignalID>::const_iterator vecIter;
    for( vecIter =  m_sigDisComparatorList.begin();
         vecIter != m_sigDisComparatorList.end();
         ++vecIter ) {
        //restore disabled comparator
        //cout<<"restore disabled Comparator="<<*vecIter<<endl;
         m_instrumentType->disableComparator(*vecIter);     
    }
}


void DMD_WFCPContext::save_dcm()
{
    m_dcm.armCtrl = m_pIM->getArmControl();
    m_pIM->getArmAddr(m_dcm.armAddr);
    m_dcm.trigCtrl = m_pIM->getTrigControl();
    m_dcm.trigCyc = m_pIM->getTrigCycle();
    m_dcm.stopCounterStatus = m_pIM->getStopCounterStatus();
    m_dcm.stopCounter = m_pIM->getStopCounter();
    m_dcm.capAttr = m_pIM->getCaptureAttribute();
	m_pIM->getCaptureMode(m_dcm.captureMode);

    // save user capture vectors
	UTLBurstExecSupport exec(UTLBurstExecSupport::GetActiveBurstId());
    const UTLBurstLoaderSupport burstLoader = exec.GetLoader();;
    int num_loader_rows = burstLoader.GetNumPatterns();
    for (int pi = 0; pi < num_loader_rows; pi++) {
        UTLPatternSupport patSupport = burstLoader.GetPattern(pi);
	UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
	for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
	    DMD_PatternLV* patLV = DMD_PatternExec::GetPatternLV(*dsIter, patSupport);  // will be NULL if this slice has no D96 pins
	    if (patLV) {
		unsigned int loadAddr = DMD_PatternAllocator::GetVMCAddr(patLV->GetPID());
		unsigned int numCaptureVectors = patLV->GetNumCaptureVectors();
		int captureDestOffset = -1;
		for ( int vecIndex = 0; vecIndex < numCaptureVectors; vecIndex++) {
		    patLV->GetCaptureVectorInfo(vecIndex, captureDestOffset);
		    int captureInstrAddr = captureDestOffset + loadAddr;
		    if ( captureInstrAddr >= m_seqStartAddr && captureInstrAddr <= m_seqStopAddr) {
			// save the addr. after the sequencer start addr and before
			// capture stop addr.
			m_dcm.capAddrs.push_back(captureInstrAddr);
		    }
		}
            }
        }
    }
    // clear DCStart/End bits.
    if (! m_dcm.capAddrs.empty() ) {
        m_instrumentType->disableCaptureSegments(m_dcm.capAddrs);
    }
}

void DMD_WFCPContext::restore_dcm()
{
    m_pIM->setArmControl(m_dcm.armCtrl);
    m_pIM->setArmAddr(m_dcm.armAddr);
    m_pIM->setTrigControl(m_dcm.trigCtrl);
    m_pIM->setTrigCycle(m_dcm.trigCyc);
    m_pIM->setStopCounter(m_dcm.stopCounter);
    if ( m_dcm.stopCounterStatus == CSC::DMD::ENABLE) {
        m_pIM->enableStopCounter();
    }
    else {
        m_pIM->disableStopCounter();
    }
     m_pIM->selectCaptureAttribute(m_dcm.capAttr);
    if ( !m_dcm.capAddrs.empty() ) {
        m_instrumentType->enableCaptureSegments(m_dcm.capAddrs);
    }
	m_pIM->setCaptureMode(m_dcm.captureMode);
}

void DMD_WFCPContext::setWaveTool_dcm( vector<VecMemAddr> &startAddrList,
					    vector<VecMemAddr> &endAddrList,csc::CycleCount startCyc,
					      csc::CycleCount endCyc )
{   
    m_pIM->setArmControl(CSC::DMD::DCM_ARM_ADDR);   
    m_pIM->setArmAddr(*(startAddrList.begin()));   
    m_pIM->setTrigControl(CSC::DMD::DCM_TRIG_CYCLE);   
    m_pIM->setTrigCycle(startCyc); 
    m_pIM->enableStopCounter();
    m_pIM->selectCaptureAttribute(CSC::DMD::DCM_ATTR_CYC);
    csc::CycleCount realCycCnt, cycCnt=endCyc - startCyc + 1;
    csc::CycleCount  minSizeDCM=64;
    csc::CycleCount i= cycCnt/minSizeDCM;
    if(cycCnt%minSizeDCM) i++;
    realCycCnt= minSizeDCM*i;
    m_pIM->setStopCounter(realCycCnt);
	CSCSV_DigiCaptureManager* digiCaptMgr = CSCSV_DigiCaptureManager::getInstance();
	digiCaptMgr->disableDeserializers();
 
  try {
    
    vector<CSC::DMD::CSCCaptureMode> captureModeList;
    vector<CSC::DMD::CSCMatchCaptureMode> captureMatchCycleList;
    captureModeList.push_back(CSC::DMD::CAPTURE_FAILS);
    captureMatchCycleList.push_back(CSC::DMD::NEVER_CAPTURE);
    vector<VecMemAddr> seqStartAddrList;
    seqStartAddrList.push_back(m_seqStartAddr);

    CSCSV_DigiCaptureManager *pCapManager=CSCSV_DigiCaptureManager::getInstance(); 
    pCapManager->disableCaptureSegments( seqStartAddrList, endAddrList,captureModeList,captureMatchCycleList); //disable the setup in the waveform engine
    pCapManager->enableCaptureSegments( startAddrList,endAddrList ); // set up for CAPTURE_ALL (DC)
  } catch ( CSCErrorException& ex ) {
    // throw exception
    CSCErrroWaveSchemeSetDCM e("DMD_WFCPContext::set_dcm");
    e.setFormattedMessage(e.getFormat() );
    THROW_FORMAT( e );
  }

}

void DMD_WFCPContext::disableWaveTool_dcm(  vector<VecMemAddr> &startAddrList,
						 vector<VecMemAddr> &endAddrList )
{


  try {
    CSCSV_DigiCaptureManager *pCapManager=CSCSV_DigiCaptureManager::getInstance();
    pCapManager->disableCaptureSegments( startAddrList,endAddrList);
					 
  } catch ( CSCErrorException& ex ) {
     CSCErrorWaveSchemeDisableDCM e("DMD_WFCPContext::disable_dcm");
    e.setFormattedMessage(e.getFormat() );
    THROW_FORMAT( e );
  }
}

void DMD_WFCPContext::saveDCMCapturePtr()
{
  CSCSV_DigiCaptureManager *pCapManager=CSCSV_DigiCaptureManager::getInstance();
  m_dcmCapturePtr =pCapManager->getCaptureStorePtr();    
}

void DMD_WFCPContext::restoreDCMCapturePtr()
{
  CSCSV_DigiCaptureManager *pCapManager=CSCSV_DigiCaptureManager::getInstance();
  pCapManager->setCaptureStorePtr( m_dcmCapturePtr );  
}


double DMD_WFCPContext::getMaxPeriod()
{
    set<pair<UINT32, UINT32> >::iterator pos;
    map<UINT32, bool > tsetFound;
    
    double maxPeriodVal = 0;
    double tempPeriodVal= 0;

    for( pos = m_tsetFsets.begin();
	 pos != m_tsetFsets.end();
	 ++pos ) {
        if ( tsetFound.find(pos->first) != tsetFound.end()) {
            continue;
        }
        tsetFound.insert(make_pair(pos->first, true));  
        FloatM periodM = m_wfCompiler->GetPeriodValue( pos->first );
        if ( periodM != UTL_VOID && periodM.GetDataConfig() == SV_SCALAR_S) {
            tempPeriodVal = periodM.GetScalarValue();
        }
        if ( tempPeriodVal > maxPeriodVal ) {
            maxPeriodVal = tempPeriodVal;
        }
    }
    return( maxPeriodVal);    
}


void DMD_WFCPContext::setSweepableEdges() 
{
  try {

    map<int, std::map<csc::UINT32, signed int> >::const_iterator iter;
    map<UINT32, signed int>::const_iterator innerIter;
    for( iter =   m_mapSweepableFsetEdge.begin();
	 iter !=  m_mapSweepableFsetEdge.end();
	 ++iter ) {
      for( innerIter =  iter->second.begin();
	   innerIter != iter->second.end();
	   ++innerIter ) {
	UINT32 fset  = innerIter->first;
	int edgeNum = (int) (innerIter->second);
        m_wfCompiler->SetCaptureFormat(iter->first, fset, edgeNum, csc::keEvent_CompareLow);
      }
    }

  } catch( CSCErrorException& ex ) {
    
    CSCErrorWaveSchemeSetSweepableEdge e("DMD_WFCPContext::setSweepableEdges");
    e.setFormattedMessage(e.getFormat() );
    THROW_FORMAT( e );    
  }
  
}

void DMD_WFCPContext::restoreSweepableEdges()
{
}

// execute pattern burst, capture cycle/vmem addr and tset/fset info. It will
// fill up the period map too.
// start can be cycle or vec offset. stop is the cycle.
void DMD_WFCPContext::setupForCaptureBurst(const utl_IPinML &pins, int start, int capStartAddr, int count)
{
    // save context already saved the dcm content.
    // set DCM.
    // 1st mc capture cycle, 2nd mc capture vmem addr and tset/fset.

  try {
    int startCycle = 1, stopCycle = 1; 
    if ( capStartAddr == -1 ) {
        startCycle = start;
        capStartAddr = m_seqStartAddr;
    }
    m_dcm.capStartAddr = capStartAddr; // this is for restore.
    m_pIM->setArmControl(CSC::DMD::DCM_ARM_ADDR);
    m_pIM->setArmAddr(capStartAddr); // arm address is the cycle counter starts.
    m_pIM->setTrigControl(CSC::DMD::DCM_TRIG_CYCLE);
    m_pIM->selectCaptureAttribute(CSC::DMD::DCM_ATTR_CYC, 1);
    m_pIM->selectCaptureAttribute(CSC::DMD::DCM_ATTR_VEC, 2);
    m_pIM->setTrigCycle(startCycle);
    m_pIM->enableStopCounter();
    m_pIM->setStopCounter(count);
	CSCSV_DigiCaptureManager* digiCaptMgr = CSCSV_DigiCaptureManager::getInstance();
	digiCaptMgr->disableDeserializers();

    vector<CSC::DMD::CSCCaptureMode> captureModeList;
    vector<CSC::DMD::CSCMatchCaptureMode> captureMatchCycleList;
    captureModeList.push_back(CSC::DMD::CAPTURE_FAILS);
    captureMatchCycleList.push_back(CSC::DMD::NEVER_CAPTURE);
    
    vector<VecMemAddr> seqStartAddrList;
    vector<VecMemAddr> seqStopAddrList;
    seqStartAddrList.push_back(m_seqStartAddr);
    seqStopAddrList.push_back(m_seqStopAddr);

    CSCSV_DigiCaptureManager *pCapManager=CSCSV_DigiCaptureManager::getInstance();
	pCapManager->disableDeserializers();
    pCapManager->disableCaptureSegments( seqStartAddrList,seqStopAddrList,captureModeList,captureMatchCycleList); //disable all capture setup.
    vector<VecMemAddr> capStartAddrList;
    vector<VecMemAddr> capStopAddrList;
    capStartAddrList.push_back(capStartAddr);
    capStopAddrList.push_back(m_seqStopAddr);
    pCapManager->enableCaptureSegments( capStartAddrList,capStopAddrList ); // set up for CAPTURE_ALL (DC) location. DC start/End
    
    DMD_PatternExec::setStartAddress(m_seqStartAddr, m_capMemoryAddr);

  } catch ( CSCErrorException& ex ) {
    // throw exception
    CSCErrroWaveSchemeSetDCM e("DMD_WFCPContext::set_dcm");
    e.setFormattedMessage(e.getFormat() );
    THROW_FORMAT( e );
  }
}

// execute pattern burst, capture cycle/vmem addr and tset/fset info. It will
// fill up the period map too.
// start can be cycle or vec offset. stop is the cycle.
void DMD_WFCPContext::readCapInfo(const utl_IPinML &pins, int start, int count)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    // save context already saved the dcm content.
    // set DCM.
    // 1 mc capture cycle, 2 mc capture vmem addr and tset/fset.

  try {
    m_pIM->flush_now_capture_store_cache();
    // read data.
    utl_IPinMLIter pItr = pins.Begin(UTL_DMDSites::getUnisonSite(m_site));
    m_instrumentType->getCapInfoFromDCM((*pItr).GetBoardSlot(), count, m_mapCycVmem, m_tsetFsets, m_mapVmemPeriod);
    

  } catch ( CSCErrorException& ex ) {
    // throw exception
    CSCErrroWaveSchemeSetDCM e("DMD_WFCPContext::set_dcm");
    e.setFormattedMessage(e.getFormat() );
    THROW_FORMAT( e );
  }
}


#define IS_EQUAL_DOUBLE(val1, val2)  \
           ( fabs(val1-val2) < 1.0e-4 ? true:false)

const UINT32 MIN_CYC_READ = 20;
DMD_WFCPManager * DMD_WFCPManager::m_pInstance = 0;

DMD_WFCPManager::DMD_WFCPManager():
  m_captureInProgress(false),
  m_uiMode(0),
  m_pWaveSchemePerSite_act(0),
  m_uiFocusCnt_act(0),
  m_cycStart_act(0),
  m_cycEnd_act(0),
  m_cycPrevEnd_act(0),
  m_voltRange_act(0),
  m_deltaTime_act(0),
  m_uiSite_act(0),
  m_nSamples(0)
{
    m_pWaveSchemePerSite_act = new CSCWaveSchemePerSite;
    m_pContext               = new DMD_WFCPContext;
    m_pInstrument = CSCInstrumentManager::getIMInstance()->getInstrumentTypePtr(csc::keInstrumentType_DPin96);
    m_statesTransMap.insert(std::make_pair(csc::keEventTrans_L, 2 )); //EVW_DR_L  low state
    m_statesTransMap.insert(std::make_pair(csc::keEventTrans_H, 1 )); // EVW_DR_H high state
    m_statesTransMap.insert(std::make_pair(csc::keEventTrans_M, 0 )); // EVW_DR_OFF  float state
    m_statesTransMap.insert(std::make_pair(csc::keEventTrans_Unknown, 0)); //EVW_XCARE  illegal state
}

DMD_WFCPManager::~DMD_WFCPManager()
{

  if( m_pContext ) {
    delete m_pContext;
  }
  m_pContext = 0;

  clearActualDataMem();
}

DMD_WFCPManager *
DMD_WFCPManager::getInstance()
{
  if( m_pInstance == 0 ) {
    m_pInstance = new DMD_WFCPManager();
  }

  return m_pInstance;
}


void DMD_WFCPManager::checkElementalSig_Actual(const utl_IPinML &pins) 
{
    for (utl_IPinMLIter pItr = pins.Begin(UTL_DMDSites::getUnisonSite(m_uiSite_act)); !pItr.End(); pItr++)
    {
        m_vecElementalSig_act.push_back(UTL_DMDGetSignalID((*pItr)));
        m_vecChannel_act.push_back( (*pItr).GetBoardChannel());
        m_pgids.push_back((*pItr).GetPgid());
    }
}

void
DMD_WFCPManager::processCompareLevels(const utl_IPinML &pins,double vol, double voh)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    if ( pins.GetNumPins() == 0 ) return;
    utl_IPinMLIter pItr = pins.Begin(UTL_DMDSites::getUnisonSite(m_uiSite_act));
    csc::SignalID sigId = UTL_DMDGetSignalID(pins, (*pItr).GetHardwareType());
    CSCWaveToolCompareLevel *pCompLevel = new CSCWaveToolCompareLevel(sigId, voh, vol, 8);
    m_vecCapSigLevels.push_back( pCompLevel);
}

void
DMD_WFCPManager::processCompareLevels(const utl_IPinML &pins, double volRatio, UTLWFCaptureVoltageType volType, double vohRatio, UTLWFCaptureVoltageType vohType)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    // input pins, vol/voh are not specified.
    
    for (utl_IPinMLIter pItr = pins.Begin(UTL_DMDSites::getUnisonSite(m_uiSite_act)); !pItr.End(); pItr++)
    {
        csc::SignalID sigId = UTL_DMDGetSignalID((*pItr));
        double vohVal, volVal;
        double vih, vil, voh, vol, vihh;
        m_pInstrument->getVOH(sigId, voh);
        m_pInstrument->getVOL(sigId, vol);

        if (volType == UTLWFCaptureFixedVoltage )
        {
            volVal = volRatio;
        }
        else if (volType == UTLWFCaptureRatioVoltage) 
        {
            // vol/voh is not programed. set default voh/vol value.
            CSC::DMD::CSCDriveMode drMode;
            m_pInstrument->getDriveMode(sigId, drMode);
            m_pInstrument->getVIH(sigId, vih);
            m_pInstrument->getVIL(sigId, vil);
            if ( vih < vil ) {
                double tmp = vih;
                vih = vil;
                vil = tmp;
            }
            if ( IS_EQUAL_DOUBLE(volRatio, 0) ) volRatio = 0.2;
            
            if ( drMode == CSC::DMD::DRIVE_HIZ ) {
                volVal = (vih-vil) * volRatio + vil;   
            }
            else {
                // VIHH mode
                m_pInstrument->getVIHH(sigId, vihh);
                if ( vihh > vih ) {
                    volVal = (vihh-vil) * volRatio + vil; 
                }
                else if ( vihh > vil ) {
                    volVal = (vih-vil) * volRatio + vil;
                }
                else {
                    volVal = (vih-vihh) * volRatio + vihh;
                }
            }
        }
        else // no voltage
        {
            volVal = vol;
        }
            
        if (vohType == UTLWFCaptureFixedVoltage )
        {
            vohVal = vohRatio;
        }
        else if (vohType == UTLWFCaptureRatioVoltage) 
        {
            if ( IS_EQUAL_DOUBLE(vohRatio, 0) ) vohRatio = 0.8;
            
            CSC::DMD::CSCDriveMode drMode;
            if ( drMode == CSC::DMD::DRIVE_HIZ ) {
                vohVal = (vih-vil) * vohRatio + vil;
            }
            else {
                // VIHH mode
                m_pInstrument->getVIHH(sigId, vihh);
                if ( vihh > vih ) {
                    vohVal = (vihh-vil) * vohRatio + vil;
                }
                else if ( vihh > vil ) {
                    vohVal = (vih-vil) * vohRatio + vil;
                }
                else {
                    vohVal = (vih-vihh) * vohRatio + vihh;
                }
            }
        }
        else // no voltage
        {
            vohVal = voh;
        }
        CSCWaveToolCompareLevel *pCompLevel = new CSCWaveToolCompareLevel(sigId, vohVal, volVal, 8);
        m_vecCapSigLevels.push_back( pCompLevel);
    }
} 



bool DMD_WFCPManager::setCycleRange_Actual( CycleCount startCyc, CycleCount stopCyc) 
{
  m_cycStart_act = startCyc;
  m_cycEnd_act   = stopCyc;
  return true;
}



void
DMD_WFCPManager::getTransInfoFromCaptureMemory(
                                          int nSample) // number of samples per voltage level
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    int startCyc, endCyc;
    m_pContext->getStartStopCycle (startCyc, endCyc);
    csc::CycleCount realCycCnt;
    csc::CycleCount  minSizeDCM=64;
    csc::CycleCount cycCnt = endCyc - startCyc + 1;
    csc::CycleCount i= cycCnt/minSizeDCM;
    if(cycCnt%minSizeDCM) i++;
    realCycCnt= minSizeDCM*i;

    CSCInstrumentManager::getIMInstance()->flush_now_capture_store_cache(); //flush the last DCM
    UINT32 triLevelVecCount = realCycCnt * nSample * 2;
    
    const std::map<int, csc::VecMemAddr> &cycVmem = m_pContext->getCycVmemMap();   
    std::map<int, csc::VecMemAddr>::const_iterator iter;
    const std::map<csc::VecMemAddr, csc::UINT32> & vmemPeriod = m_pContext->getVmemPeriod();
    std::map<csc::VecMemAddr, csc::UINT32>::const_iterator pos;
    int lastAddr = -1;
    csc::UINT32 period = 0;
    CSCWaveSchemeCycleCollection *pCycleCol= m_pWaveSchemePerSite_act->getCycleCollection();
    if ( !pCycleCol ) return;
    for (iter = cycVmem.begin(); iter != cycVmem.end(); ++iter) {
        CSCWaveSchemePerCycle *pSchemeCycle = pCycleCol->getPerCycle(iter->first);
        if ( lastAddr == -1 || lastAddr != iter->second ) {
            if ( (pos = vmemPeriod.find(iter->second)) != vmemPeriod.end()) {
                period = pos->second;
            } 
        }
        pSchemeCycle->setPeriod(period);
    }
    CSCSV_DigiCaptureManager::getInstance()->getActualWaveSchemeBySite( m_uiSite_act,
                                                                        m_pContext->getCapMemoryAddr(), 
                                                                        triLevelVecCount,
                                                                        m_vecElementalSig_act,
                                                                        m_vecVoltage,
                                                                        m_deltaTime_act,
                                                                        nSample,
                                                                        startCyc,
                                                                        cycCnt,
                                                                        m_pWaveSchemePerSite_act );
}

void
DMD_WFCPManager::getWaveSchemeData_Actual(int iteration,
                                          int nSample)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    int startCyc, endCyc;
    m_pContext->getStartStopCycle (startCyc, endCyc);
    if (iteration == 0)
    {
        if( m_uiFocusCnt_act == 0 ) {
        // throw exception
            CSCErrorWaveSchemeNonFocusFound e("getWaveSchemedata_Actual");
            e.setFormattedMessage(e.getFormat(), "" );
            THROW_FORMAT( e );        
            return;
         }

        if( (m_cycStart_act > startCyc ) ||
                       (m_cycEnd_act < endCyc )) {
            CSCErrorWaveSchemeInvalidRange e("getWaveSchemeData_Actual");
            e.setFormattedMessage(e.getFormat(), startCyc, endCyc, m_cycStart_act, m_cycEnd_act );
            THROW_FORMAT( e );
            return;
        }
        check_TriLevel_DCM_Limit( startCyc, endCyc, nSample, m_deltaTime_act );

        UTL_DMDSites utlSites;
        utlSites.setSite(m_uiSite_act);

        m_pContext->setNewContext();
    }

    csc::CycleCount realCycCnt;
    csc::CycleCount  minSizeDCM=64;
    csc::CycleCount cycCnt = endCyc - startCyc + 1;
    csc::CycleCount i= cycCnt/minSizeDCM;
    if(cycCnt%minSizeDCM) i++;
    realCycCnt= minSizeDCM*i;

    if (iteration > 0)
    {
        // allocate the capture memory used in the last iteration so that in the next cycle
        // we use different memory.
        unsigned int address = DMD_DigCaptMemMgr::getInstance()->allocate(realCycCnt);
        m_savedCaptureAddresses.push(address);
        VecMemAddr capMemAddr = realCycCnt * (iteration-1) + m_pContext->getCapMemoryAddr();
    }
    //
    // All but the last iteration, set up for next pattern execution
    m_pContext->sweepEdgeOnFly(
       iteration, 
       m_pgids,
       realCycCnt,
       nSample, 
       m_deltaTime_act,
       m_vecCapSigLevels );
}

double
DMD_WFCPManager::getDuration()
{
    CSCWaveSchemeCycleCollection *tricycCol = m_pWaveSchemePerSite_act->getCycleCollection();
    if ( !tricycCol ) return 0;

    const std::map<csc::CycleCount, CSCWaveSchemePerCycle *> &tricycles = tricycCol->getMapPerCycle();
    std::map<csc::CycleCount, CSCWaveSchemePerCycle *>::const_iterator iter;
    csc::UINT32 timeStamp = 0;

    for ( iter = tricycles.begin(); iter != tricycles.end(); ++iter ) {
        // for each cycle.
        csc::UINT32 period = iter->second->getPeriod();
        timeStamp += period;
    }
    double resolution = m_pWaveSchemePerSite_act->getPeriodResolution();
    return timeStamp*resolution;
}


bool DMD_WFCPManager::release_Actual()
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    if (!m_captureInProgress)
    {
        throw runtime_error ("DMD_WFCPManager::release_Actual no capture in progress.");
    }
  m_uiFocusCnt_act = 0;
  m_vecElementalSig_act.clear();
  m_vecChannel_act.clear();
  m_vecVoltage.clear();
  m_nSamples = 0;
  if( m_pWaveSchemePerSite_act ) {
    delete m_pWaveSchemePerSite_act;
  }
  m_pWaveSchemePerSite_act = 0;

  vector<CSCWaveToolCompareLevel *>::iterator levelIter;
  for( levelIter =  m_vecCapSigLevels.begin();
       levelIter != m_vecCapSigLevels.end();
       ++levelIter ) {
    delete (*levelIter);
  }
  m_vecCapSigLevels.clear();

  
  CSCSV_DigiCaptureManager::getInstance()->clear();
  m_captureInProgress = false;

  while (!m_savedCaptureAddresses.empty())
  {
      DMD_DigCaptMemMgr::getInstance()->deallocate(m_savedCaptureAddresses.top());
      m_savedCaptureAddresses.pop();
  }
  
  return true;
}

void DMD_WFCPManager::removeContext()
{
    if( m_pContext ) {
        delete m_pContext;
    }
    m_pContext = 0;
}

unsigned int DMD_WFCPManager::getNumSamples (double resolution)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    if (m_nSamples == 0)
    {
        double maxPeriod = m_pContext->getMaxPeriod();
        m_nSamples   = static_cast<unsigned int>(static_cast<int>(floor((maxPeriod / resolution) + .5)));
    }
    return m_nSamples;
}

void DMD_WFCPManager::setFocus_Actual(  csc::UINT32 siteNum,
					     double deltaTime,
                                             const utl_IPinML &pins)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    if (m_captureInProgress)
        throw runtime_error ("DMD_WFCPManager::setFocus_Actual capture is already in progress.");

    if(m_pContext==0) {
        m_pContext = new DMD_WFCPContext;
    }
    int startCyc = 0, endCyc = 0;
    m_pContext->getStartStopCycle (startCyc, endCyc);
    m_vecElementalSig_act.clear();
    m_vecChannel_act.clear();
    m_vecVoltage.clear();
    m_pgids.clear();
    m_uiSite_act = siteNum;
    m_deltaTime_act = deltaTime;

    checkElementalSig_Actual(pins);

    if( setCycleRange_Actual( startCyc, endCyc ) == false ) {
        clearActualDataMem();
        CSCErrorWaveSchemeInvalidFocusRange e("DMD_WFCPManager::setFocus_Actual" );
        e.setFormattedMessage(e.getFormat(), startCyc, endCyc );
        THROW_FORMAT( e );
    }


    if( m_pWaveSchemePerSite_act ) {
        delete m_pWaveSchemePerSite_act;
        m_pWaveSchemePerSite_act = 0;
    }

    if( m_pWaveSchemePerSite_act == 0 ) {
        m_pWaveSchemePerSite_act = new CSCWaveSchemePerSite;
    }
  
    if( construct_site_act( siteNum, 
			  m_vecElementalSig_act,
			  m_vecElementalSig_act,
                          m_vecChannel_act )== false ) {
        m_uiFocusCnt_act = 0;
        delete m_pWaveSchemePerSite_act;
        m_pWaveSchemePerSite_act = 0;
        return;
    }
  
    m_uiFocusCnt_act++;
    if( m_uiFocusCnt_act > 0x1000 ) {
        m_uiFocusCnt_act = 1;
    }
    m_captureInProgress = true;
}

const double DMD_WFCPManager::getPeriodResolution() const
{
    double periodLsb(0.0);
    m_pInstrument->getActiveTimingPeriodLSB(periodLsb);
    return periodLsb;
}

bool DMD_WFCPManager::construct_site_act( UINT32 siteNum,
                                          vector<SignalID> &vecGrpSigID,
                                          vector<SignalID> &vecElementalSigID,
                                          vector<Channel>  &vecChannel )
{

    m_pWaveSchemePerSite_act->setSite( siteNum );
    m_pWaveSchemePerSite_act->setPeriodResolution(getPeriodResolution());
    CSCWaveSchemeCycleCollection *pCycleCollection = new CSCWaveSchemeCycleCollection();
    if( construct_cycleCollection_act( vecGrpSigID, vecElementalSigID, 
				     vecChannel, pCycleCollection )== false ) {
        delete pCycleCollection;
        return false;
    }

    m_pWaveSchemePerSite_act->setCycleCollection( pCycleCollection );
    return true;
}

bool DMD_WFCPManager::construct_cycleCollection_act( vector<SignalID> &vecGrpSigID,
                                                          vector<SignalID> &vecElementalSigID,
                                                          vector<Channel> &vecChannel,
                                                          CSCWaveSchemeCycleCollection *pCycleCollection  )
{
 
    csc::CycleCount index;
    for( index = m_cycStart_act; index <= m_cycEnd_act; ++index ) {

        CSCWaveSchemePerCycle *pWaveCycle = new CSCWaveSchemePerCycle;
        if (construct_cycle_act( index,
			     vecGrpSigID,
			     vecElementalSigID, 
			     vecChannel, 
			     pWaveCycle )== false ){
                delete pWaveCycle;
                return false;
        }
        pCycleCollection->insert( index, pWaveCycle );
    }
    return true;
}

  
bool DMD_WFCPManager::construct_cycle_act( csc::CycleCount cyc,
						vector<csc::SignalID> &vecGrpSigID,
						vector<csc::SignalID> &vecElementalSigID,
						vector<csc::Channel> &vecChannel,
						CSCWaveSchemePerCycle *pWaveCycle )
{
    vector<SignalID>::const_iterator grp_iter;
    vector<SignalID>::const_iterator ele_iter;
    vector<Channel>::const_iterator  chan_iter;

    vector<SignalID> vecLocElementalSigID;
    vector<Channel>  vecLocChannel;

 
    for( grp_iter = vecGrpSigID.begin(), ele_iter = vecElementalSigID.begin(),
	 chan_iter = vecChannel.begin();
        grp_iter != vecGrpSigID.end();
        ++grp_iter, ++ele_iter, ++chan_iter ) {
        CSCWaveSchemePerSignals *pWaveSignal = new CSCWaveSchemePerSignals;
        vecLocElementalSigID.push_back( *ele_iter );
        vecLocChannel.push_back( *chan_iter );
        if( construct_signal_act( cyc, *grp_iter, 
			      vecLocElementalSigID, 
			      vecLocChannel, 
			      pWaveSignal ) == false ){
            delete pWaveSignal;
            return false;
        }
        vecLocElementalSigID.clear();
        vecLocChannel.clear();
        pWaveCycle->insert( *grp_iter, pWaveSignal ); 
    }
    return true;
}
 
 
bool DMD_WFCPManager::construct_signal_act( CycleCount cyc,
						 SignalID grpSigID,
						 vector<SignalID> &vecElementalSigID,
						 vector<Channel> &vecChannel,
						 CSCWaveSchemePerSignals *pWaveSignal )
{

    vector<SignalID>::iterator sig_iter;
    vector<Channel>::iterator  chan_iter;
    if( vecChannel.size() != vecElementalSigID.size() ){
          return false;
    }

    for( sig_iter =  vecElementalSigID.begin(), chan_iter = vecChannel.begin();
         sig_iter != vecElementalSigID.end();
         ++sig_iter, ++chan_iter ) {
        CSCWaveSchemePerElemental *pSchemeElemental = new CSCWaveSchemePerElemental();
        if( construct_elemental_act( cyc, *sig_iter, *chan_iter,pSchemeElemental ) == false ){
            delete pSchemeElemental;
            return false;
        } 
        pWaveSignal->insert( grpSigID, pSchemeElemental );
    }
    return true;
}
  
bool DMD_WFCPManager::construct_elemental_act( CycleCount cyc,
					        SignalID elementalSigID,
					        Channel chanNum,
						CSCWaveSchemePerElemental *pWaveElemental )
{

  return true;
}


void DMD_WFCPManager::check_TriLevel_DCM_Limit( csc::CycleCount startCyc,  
						     csc::CycleCount endCyc,
						     csc::UINT32 nSample,
						     double sampleRate )
{
   
   CSCInstrumentManager* m_pIM = CSCInstrumentManager::getIMInstance();
   VecMemSize vec_32M_Size=32*1024*1024;
   VecMemSize vec_16M_Size=16*1024*1024;
   VecMemAddr maxDCM = 0;
   VecMemSize memSize ;

   if (m_pIM->isTesterAvailable()){
        std::vector<csc::UINT32> boardList;
        //TODO: do everything once and store the board pointers, no need
        //to call them every time
        (void)m_pInstrument->getInstantiatedBrdList(boardList);
        for (std::vector<csc::UINT32>::const_iterator str(boardList.begin()), sEnd(boardList.end()); str != sEnd; ++str) {
            memSize = m_pIM->getVMemDepth(keInstrumentType_DPin96, *str);
            if (memSize==vec_16M_Size){
                maxDCM=vec_16M_Size;
                break;
            }
            else {
                  maxDCM=vec_32M_Size;
            }
        }
  }
  csc::CycleCount realCycCnt, cycCnt=endCyc - startCyc + 1;
  csc::CycleCount  minSizeDCM=64;
  csc::CycleCount i= cycCnt/minSizeDCM;
  if(cycCnt%minSizeDCM) i++;
  realCycCnt= minSizeDCM*i;
  VecMemAddr memUsage  = 2 * realCycCnt * nSample + DMD_DigCaptMemMgr::getInstance()->getNextAvailAddr();

  if( memUsage > maxDCM ) {
    CSCErrorWaveSchemeCaptureMemoryExhausted e("DMD_WFCPManager::check_TriLevel_DCM_Limit");
    e.setFormattedMessage(e.getFormat(),maxDCM, startCyc, endCyc, nSample );
    THROW_FORMAT( e );
  }

}

void DMD_WFCPManager::clearActualDataMem()
{
  
  m_uiFocusCnt_act = 0;

  m_vecElementalSig_act.clear();
  m_vecChannel_act.clear();
  m_vecVoltage.clear();
  m_vecCycVecMemAddr.clear();

  if( m_pWaveSchemePerSite_act ) {
    delete m_pWaveSchemePerSite_act;
  }
  m_pWaveSchemePerSite_act = 0;

  vector<CSCWaveToolCompareLevel *>::iterator levelIter;
  for( levelIter =  m_vecCapSigLevels.begin();
       levelIter != m_vecCapSigLevels.end();
       ++levelIter ) {
    delete (*levelIter);
  }
  m_vecCapSigLevels.clear();
}


void
DMD_WFCPManager::fillResponseDatalogStream(map<csc::SignalID, DMD_WFCPTrilevelTransInfo *> &transInfo)
{

    std::map<csc::SignalID, csc::keEvent> lastEvents;
    // init the lastEvents and trans info.
    std::vector<csc::SignalID>::iterator pos;
    std::vector<int>::iterator piter;
    std::vector<bool>::const_iterator viter;
    std::map<csc::SignalID, bool> invalidFmtSigs;
#if 0
    fstream fOut;
    fOut.open ( "/tmp/waveFileTrilevel.out", fstream::out );
    m_pWaveSchemePerSite_act->print(fOut, m_cycStart_act, m_cycEnd_act);
#endif
    double resolution = m_pWaveSchemePerSite_act->getPeriodResolution();

    const std::vector<bool> & vecInvalidFormat = m_pContext->getVecInvalidFormat();
    for ( pos = m_vecElementalSig_act.begin(), piter = m_pgids.begin(), viter = vecInvalidFormat.begin(); pos != m_vecElementalSig_act.end(); ++pos, ++piter, ++viter) {
        lastEvents[*pos] = csc::keEventTrans_Unknown;
        transInfo[*pos] = new DMD_WFCPTrilevelTransInfo(*piter);
        if ( *viter == true ) {
            invalidFmtSigs.insert(make_pair(*pos, true));
        }
    }

    CSCWaveSchemeCycleCollection *tricycCol = m_pWaveSchemePerSite_act->getCycleCollection();
    if ( !tricycCol ) return;

    const std::map<csc::CycleCount, CSCWaveSchemePerCycle *> &tricycles = tricycCol->getMapPerCycle();
    std::map<csc::CycleCount, CSCWaveSchemePerCycle *>::const_iterator iter;
    csc::UINT32 timeStamp = 0;
    int lastCycle = tricycles.size() -1;
    int cycle;
    bool is_error_display = true;

    for ( iter = tricycles.begin(), cycle = 0; iter != tricycles.end(); ++iter, ++cycle ) {
        // for each cycle.
        std::map<csc::SignalID, CSCWaveSchemePerSignals *>::const_iterator siter;
        const std::map<csc::SignalID, CSCWaveSchemePerSignals *> & trisignals = iter->second->getMapPerSignals();
        csc::UINT32 period = iter->second->getPeriod();
        for ( siter = trisignals.begin(); siter != trisignals.end(); ++siter) {
            // for each signal.
            const std::map<csc::SignalID,CSCWaveSchemePerElemental *> & trielems = siter->second->getMaptoElemental();
            std::map<csc::SignalID,CSCWaveSchemePerElemental *>::const_iterator eiter;
            for ( eiter = trielems.begin(); eiter != trielems.end(); ++eiter) {
                // for each elemental signal.
                if ( eiter->second == 0 ) continue;
                // get transInfo object.
                std::map<csc::SignalID, DMD_WFCPTrilevelTransInfo *>::iterator tpos;
                if ( (tpos = transInfo.find(eiter->first)) == transInfo.end()) continue;
                if ( tpos->second == 0) continue;
                if (invalidFmtSigs.find(eiter->first) != invalidFmtSigs.end()) {
                    if ( is_error_display == true) {
                        // invalid signal id or invalid waveform.
                        char  msg[256];
                        int pgid = tpos->second->GetPgid();
                        string pinName = DMD_GetPinNameFromPgid(pgid);
                        sprintf(msg, "No sweepable edge found for signal %s\n", pinName.c_str());

                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg);

                    }
                    continue;
                }
                // the output vector
                std::vector<std::pair<double, char> >&transitionVector = tpos->second->GetTransitionVector();

                std::map<csc::UINT32, CSCWaveSchemePerEvent *>::const_iterator edgePos;
                const std::map<csc::UINT32, CSCWaveSchemePerEvent *> & edges =eiter->second->getMapWaveformEdge();
                csc::UINT32 tdata = 0;
                csc::keEvent lastEvent = lastEvents[eiter->first];
                for ( edgePos = edges.begin(); edgePos != edges.end(); ++edgePos) {
                    // for each edge.
                    CSCWaveSchemePerEvent *event = edgePos->second;
                    if ( event && event->getEvent() != lastEvent ) {
                        tdata = event->getTsetTime() + timeStamp;
                        double transitionTime = tdata * resolution;
                        char transitionState = m_statesTransMap[event->getEvent()];
                        transitionVector.push_back(make_pair(transitionTime, transitionState));
                        lastEvent = event->getEvent();
                    }
                }
                if ( cycle == lastCycle ) {
                    // create last event.
                    int transitionTime = (timeStamp + period) * resolution;
                    int transitionState = m_statesTransMap[lastEvent];
                    transitionVector.push_back(make_pair(transitionTime, transitionState));
                }
                lastEvents[eiter->first] = lastEvent;
            }     
        }
        timeStamp += period;
        is_error_display = false;
    }
}


void
DMD_WFCPManager::fillScopeDatalogStream(std::map<csc::SignalID, DMD_WFCPScopeTransInfo *> &transInfo, double resoVal, int level)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    std::map<csc::SignalID, bool> invalidFmtSigs;
    std::vector<csc::SignalID>::iterator pos;
    std::vector<int>::iterator piter;
    std::vector<bool>::const_iterator viter;

    const std::vector<bool> &vecInvalidFormat = m_pContext->getVecInvalidFormat();
    // init the lastEvents and trans info.
    for ( pos = m_vecElementalSig_act.begin(), piter = m_pgids.begin(), viter = vecInvalidFormat.begin(); pos != m_vecElementalSig_act.end(); ++pos, ++piter, ++viter) {
        transInfo[*pos] = new DMD_WFCPScopeTransInfo(*piter);
        if ( *viter == true ) {
            invalidFmtSigs.insert(make_pair(*pos, true));
        }
    }

    double resolution = m_pWaveSchemePerSite_act->getPeriodResolution();

    CSCWaveSchemeCycleCollection *tricycCol = m_pWaveSchemePerSite_act->getCycleCollection();
    if ( !tricycCol ) return;

    const std::map<csc::CycleCount, CSCWaveSchemePerCycle *> &tricycles = tricycCol->getMapPerCycle();
    std::map<csc::CycleCount, CSCWaveSchemePerCycle *>::const_iterator iter;
    csc::UINT32 timeStamp = 0;
    bool is_error_display = true;

    for ( iter = tricycles.begin(); iter != tricycles.end(); ++iter ) {
        // for each cycle.
        std::map<csc::SignalID, CSCWaveSchemePerSignals *>::const_iterator siter;
        const std::map<csc::SignalID, CSCWaveSchemePerSignals *> & trisignals = iter->second->getMapPerSignals();
        csc::UINT32 period = iter->second->getPeriod();
        for ( siter = trisignals.begin(); siter != trisignals.end(); ++siter) {
            // for each signal.
            const std::map<csc::SignalID,CSCWaveSchemePerElemental *> & trielems = siter->second->getMaptoElemental();
            std::map<csc::SignalID,CSCWaveSchemePerElemental *>::const_iterator eiter;
            for ( eiter = trielems.begin(); eiter != trielems.end(); ++eiter) {
                // for each elemental signal.
                if ( eiter->second == 0 ) {
                    continue;
                }
                // get transInfo object.
                std::map<csc::SignalID, DMD_WFCPScopeTransInfo *>::iterator tpos;
                if ( (tpos = transInfo.find(eiter->first)) == transInfo.end()) continue;
                if ( tpos->second == 0) continue;
                if (invalidFmtSigs.find(eiter->first) != invalidFmtSigs.end()) {
                    if ( is_error_display == true && level == 0) { // only display the message once.
                        // invalid signal id or invalid waveform.
                        char  msg[256];
                        int pgid = tpos->second->GetPgid();
                        string pinName = DMD_GetPinNameFromPgid(pgid);
                        sprintf(msg, "No sweepable edge found for signal %s\n", pinName.c_str());

                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, msg);
                    }
                    continue;
                }
                // the output vector
                std::vector<std::pair<double, char> >&transitionVector = tpos->second->GetTransitionVector();

                std::map<csc::UINT32, CSCWaveSchemePerEvent *>::const_iterator edgePos;
                const std::map<csc::UINT32, CSCWaveSchemePerEvent *> & edges =eiter->second->getMapWaveformEdge();
                csc::UINT32 tdata = 0;
                for ( edgePos = edges.begin(); edgePos != edges.end(); ++edgePos) {
                    // for each edge.
                    CSCWaveSchemePerEvent *event = edgePos->second;
                    if ( event && event->getEvent() == csc::keEventTrans_Unknown )
                        continue;

                    tdata = event->getTsetTime() + timeStamp;
                    double transitionTime = tdata * resolution;
                    char state = m_statesTransMap[event->getEvent()];
                    transitionVector.push_back (make_pair(transitionTime, state));

                }
            }
        }
        timeStamp += period;
        is_error_display = false;
    }
}

