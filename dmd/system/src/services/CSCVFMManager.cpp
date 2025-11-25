//**************************************************************
//
//  Revision Information:
//
//  $Revision: 3 $
//  $Date:  08/20/03 5:30p $
//  $Author:    rtai $
//
//**************************************************************
//
//  $Workfile:   CSCVFMManager.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       07/18/03
//
//  Author:     Regine Tai
//
//  Description:    The implementation of class CSCVFMManager
//
//--------------------------------------------------------------
#include "CSCVFMManager.h"
#include <vector>
#include <map>
#include "CInstrumentManager.h"
#include "CSCRM_ResMap.h"
#include <sstream>
#include <iostream>
#include "CSCTracer.h"
using namespace std;
using namespace csc;
using namespace CSC::DMD;


//##ModelId=3F148A910110
void CSCVFMManager::createVFM()
{

    CSCInstrumentManager *instMgr = CSCInstrumentManager::getIMInstance();
    CSCInstrumentType **arrayOfInstType = 0, **instTypePtr = 0;
    int numOfTypes;
    vector<UINT32> brdList;
    vector<UINT32>::iterator brdItr;
    CSCRM_ResMap *resMap = CSCRM_ResMap::getInterface();

    // get array of instrument type from instrument manager
    instMgr->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);
    //arrayOfInstType = instMgr->getArrayOfInstTypePtr(numOfTypes);
    Slot slot;
    UINT08 *failPins = 0;
    UINT08 *failPinPtr = 0;
    UINT32 widthInByte;
    Channel channel;
    CSCRM_ResourceInfoImpl *resImpl;
    ResID resID;
    //teInstrumentType resType;
    vector<SignalID> signalList;
    vector<Site> siteList;
    vector<Site>::iterator siteItr, siteItrEnd;
    unsigned int width_idx, byte_idx;
    const unsigned int ByteLen = 8;
    const UINT08 Mask_0xff = 0xff;
    UINT08 failPinBits;
    int index;
    CSCVFM *vfm;
    // read fail data from each fail board
    for (index = 0, instTypePtr = arrayOfInstType;
         index < numOfTypes; index++, instTypePtr++ ) {
        if ((*instTypePtr) == 0) {
            continue;
        }
        if ((*instTypePtr)->isFuncTestAvailable()) {

            CSCTRACER_TMRSTART( "    getFuncFailBrdList()" );
            (*instTypePtr)->getFuncFailBrdList(brdList);
            CSCTRACER_TMREND( "    getFuncFailBrdList()", "" );

#ifdef SIMULATE_MODE
            // If no fail board, generate one
            // assign chassis 0, and slot 8
            //csc::UINT32 encodeResource = CSCRM_ResMapInterface::encodeLocation(0, 8);
            if (brdList.size() == 0) {
                brdList.push_back(CSCRM_ResMapInterface::encodeLocation(0, 0));
            }
#endif
            for (brdItr = brdList.begin(); brdItr != brdList.end(); ++brdItr) {
CSCTRACER_TMRSTART( "    getPinFailBits()" );
                (*instTypePtr)->getPinFailBits(*brdItr, widthInByte, failPins);
CSCTRACER_TMREND( "    getPinFailBits()", "" );

 //               (*instTypePtr)->getFailPin(*brdItr, widthInByte, failPins, 1);

                // get Resource ID
                resImpl = resMap->getResourceInfoAtLocEx(*brdItr);
                resID = resImpl->getID();
                //resType = resImpl->getInstrumentType();
                if (failPins == 0) {
                    break;
                }
                // write to VFM according to the capture depth and the width of fail channels
                for (width_idx = 0, failPinPtr = failPins ;
                     width_idx < widthInByte; width_idx++, failPinPtr++) {
                    // see if there is any pin fail in every Byte
                    failPinBits = (*failPinPtr) & Mask_0xff;
#ifdef SIMULATE_MODE
                    if ((failPinBits == 0) && (width_idx == 0)) {
                        failPinBits = 0x01;
                    }
#endif
                    if (failPinBits) {
                        for (byte_idx = 0; byte_idx < ByteLen; byte_idx++) {
                            // determine which pin failed
                            if (failPinBits & (1 << byte_idx)) {
        channel = byte_idx + (width_idx * ByteLen);
                                // map channel to signal
                                resMap->getSignalSite( resID, channel, signalList, siteList, true);
                                // if channel is shared among different sites, resID + channel will get
                                // multiple pair of signal + site
                                siteItrEnd = siteList.end();
                                for (siteItr = siteList.begin(); siteItr != siteItrEnd; ++siteItr) {
                                    vfm = getVFM(*siteItr);
                                    if (vfm==0) {
                                        try {
                                            vfm = new CSCVFM();
                                            m_VFMMap[*siteItr] = vfm;
                                        } catch (exception &e) {
                                            // Out Of Memory
                                            removeVFM();
                                            CSCErrorOutOfMemoryException e2("creating VFM");
                                            e2.setFormattedMessage(e2.getFormat(), "creating VFM");
                                            THROW_FORMAT(e2);
                                        }
                                    }
                                    vfm->insertCumulativeFail(signalList);
                                    signalList.clear();
                                    siteList.clear();
                                }
                            } // end of if failPinBits
                        } // end of loop Byte Len
                    }
                }

                // delete failPins
                if (failPins) {
                    delete [] failPins;
                }
            }
        }
    }

}


//##ModelId=3F81A75803A3
void CSCVFMManager::retrieveFailMemory()
{
    int index;

    VFM_ITR_TYPE itr;
    CSCVFM *vfm;
    csc::CycleCount failCycle;
    CSCVFMData *vfmData;
    int count = 0, i;

    // remove the vfmData and vfm from VFMMap
    for (itr=m_VFMMap.begin(); itr != m_VFMMap.end(); ++itr) {
        vfm = itr->second;
        if (vfm) {
            count = vfm->getFailCount();
            for (i=0; i < count; ++i ) {
                vfm->setIndex(i);
                vfm->getFailRecord(&failCycle, &vfmData);
                delete vfmData;
            }
            vfm->removeVFM();
        }
    }

    CSCInstrumentManager *instMgr = CSCInstrumentManager::getIMInstance();
    CSCInstrumentType **arrayOfInstType = 0, **instTypePtr = 0;
    int numOfTypes;
    vector<UINT32> brdList;
    vector<UINT32>::iterator brdItr;

    // get array of instrument type from instrument manager
    instMgr->getArrayOfInstTypePtr(arrayOfInstType, numOfTypes);
    //arrayOfInstType = instMgr->getArrayOfInstTypePtr(numOfTypes);
    UINT32 failCounter;
    csc::UINT32 depth =0;
    vector<CycleCount> cycleList;
    vector<VecMemAddr> vMemAddrList;
    bool *failResult = 0;
    CSCCompareState *actual = 0;
    CSCCompareState *expect = 0;
    vector<CSCCompareState> actualPerEdge1, actualPerEdge2, actualPerEdge3, actualPerEdge4;
    vector<CSCCompareState> expectPerEdge1, expectPerEdge2, expectPerEdge3, expectPerEdge4;
    UINT32 numChan;
    UINT32 chanStart, chanEnd;

    // read fail data from each fail board
    for (index = 0, instTypePtr = arrayOfInstType;
         index < numOfTypes; index++, instTypePtr++ ) {
        if ((*instTypePtr) == 0) {
            continue;
        }
        if ((*instTypePtr)->isFuncTestAvailable()) {
            (*instTypePtr)->getFuncFailBrdList(brdList);
			std::string errorBuf;
            if (!brdList.empty())
            {   // Flush data from cashe to DCM if the data size is less than 64 vectors 
                // Do it once for all boards so that we only incur the wait 1 time.
                (*instTypePtr)->flush_now_capture_store_cache();
            }
            for (brdItr = brdList.begin(); brdItr != brdList.end(); ++brdItr) {
                if (m_captureSource == CSC::DMD::DCM) {
                    // get fail from DCM for each OMNI
                    for(csc::UINT32 mc_num =0; mc_num < dpin96::OMNI_COUNT; mc_num++ ) {
                        CSCTRACER_TMRSTART( "getFailInfoFromDCM()" );
                        (*instTypePtr)->getFailInfoFromDCM(*brdItr, m_captureDepth, mc_num, failResult, actual, expect,
                                                           cycleList, vMemAddrList, depth, chanStart, chanEnd);
                        CSCTRACER_TMREND( "getFailInfoFromDCM()", "" );
                        if (depth > 0) {
                            CSCTRACER_TMRSTART( "consolidateFailData()" );
                            consolidateFailData(*brdItr, depth, failResult, actual, expect, cycleList, vMemAddrList, chanStart , chanEnd,
                                                 actualPerEdge1, actualPerEdge2, actualPerEdge3, actualPerEdge4,
                                                 expectPerEdge1, expectPerEdge2, expectPerEdge3, expectPerEdge4, errorBuf);
                            CSCTRACER_TMREND( "consolidateFailData()", "" );
                            // delete failPins, actual and expect which are allocated in getFailInfoFromDCM
                            if (failResult) {
                                delete [] failResult;
                                failResult = 0;
                            }
                            if (actual) {
                                delete [] actual;
                                actual = 0;
                            }
                            if (expect) {
                                delete [] expect;
                                expect = 0 ;
                            }
                            cycleList.clear();
                            vMemAddrList.clear();
                        }
                    }
                } else { //get fail from HRAM
                    (*instTypePtr)->getFailNumCounter(*brdItr, failCounter);
                    // determine the capture depth based on the real fail counter
                    depth = (m_captureDepth > failCounter) ? failCounter : m_captureDepth;
                    if (depth == 0) {
                        continue;
                    }
                    (*instTypePtr)->getFailCycleCount(*brdItr, cycleList, depth);
                    //(*instTypePtr)->getFailPinAdd(*brdItr, vMemAddrList, depth);
                    //(*instTypePtr)->getFailPin(*brdItr, widthInByte, failPins, depth);
                    (*instTypePtr)->getFailInfo(*brdItr, depth, numChan, failResult, actual, expect,
                                                actualPerEdge1, actualPerEdge2, actualPerEdge3, actualPerEdge4,
                                                expectPerEdge1, expectPerEdge2, expectPerEdge3, expectPerEdge4);
                    consolidateFailData(*brdItr, depth, failResult, actual, expect, cycleList, vMemAddrList,
                                         0, numChan-1,
                                         actualPerEdge1, actualPerEdge2, actualPerEdge3, actualPerEdge4,
                                         expectPerEdge1, expectPerEdge2, expectPerEdge3, expectPerEdge4, errorBuf);

                    // delete failPins, actual and expect which are allocated in getFailInfo
                    if (failResult) {
                        delete [] failResult;
                        failResult = 0;
                    }
                    if (actual) {
                        delete [] actual;
                        actual = 0;
                    }
                    if (expect) {
                        delete [] expect;
                        expect = 0 ;
                    }
                    cycleList.clear();
                    vMemAddrList.clear();
                    actualPerEdge1.clear();
                    actualPerEdge2.clear();
                    actualPerEdge3.clear();
                    actualPerEdge4.clear();
                    expectPerEdge1.clear();
                    expectPerEdge2.clear();
                    expectPerEdge3.clear();
                    expectPerEdge4.clear();
                }
            }
			if ( !errorBuf.empty()) {
				removeVFM();
				CSCErrorFailSiteMismatchException e("CSCVFMManager::consolidateFailData");
				e.setFormattedMessage(e.getFormat(), errorBuf.c_str());
				THROW_FORMAT(e);
			}

        }
    }

}

void CSCVFMManager::consolidateFailData(
    csc::Slot slot,
    unsigned int depth,
    bool *failResult,
    CSCCompareState *actual,
    CSCCompareState *expect,
    vector<CycleCount> cycleList,
    vector<VecMemAddr> vMemAddrList,
    unsigned int chanStart,
    unsigned int chanEnd,
    vector<CSCCompareState> &actualPerEdge1,
    vector<CSCCompareState> &actualPerEdge2,
    vector<CSCCompareState> &actualPerEdge3,
    vector<CSCCompareState> &actualPerEdge4,
    vector<CSCCompareState> &expectPerEdge1,
    vector<CSCCompareState> &expectPerEdge2,
    vector<CSCCompareState> &expectPerEdge3,
    vector<CSCCompareState> &expectPerEdge4,
	string &errorBuf)
{
    bool *failPtr;
    CSCCompareState *actPtr;
    CSCCompareState *expPtr;
    Channel channel;
    CSCRM_ResourceInfoImpl *resImpl;
    ResID resID;
    vector<SignalID> signalList;
    vector<Site> siteList;
    unsigned int depth_idx, chan_idx;
    CSCVFMData *vfmData;
    CSCVFM *vfm;
    vector<CSCCompareState>::iterator actPerEdgeItr1, actPerEdgeItr2, actPerEdgeItr3, actPerEdgeItr4;
    vector<CSCCompareState>::iterator expPerEdgeItr1, expPerEdgeItr2, expPerEdgeItr3, expPerEdgeItr4;

    // get Resource ID
    CSCRM_ResMap *resMap = CSCRM_ResMap::getInterface();
    resImpl = resMap->getResourceInfoAtLocEx(slot);
    resID = resImpl->getID();
    if (!failResult) {
        return;
    }

    // write to VFM according to the capture depth and the width of fail channels
    actPerEdgeItr1=actualPerEdge1.begin();
    actPerEdgeItr2=actualPerEdge2.begin();
    actPerEdgeItr3=actualPerEdge3.begin();
    actPerEdgeItr4=actualPerEdge4.begin();
    expPerEdgeItr1=expectPerEdge1.begin();
    expPerEdgeItr2=expectPerEdge2.begin();
    expPerEdgeItr3=expectPerEdge3.begin();
    expPerEdgeItr4=expectPerEdge4.begin();
    for (depth_idx = 0, failPtr = failResult, actPtr = actual, expPtr = expect;
         depth_idx < depth; depth_idx++)
    {
      for (chan_idx = chanStart; chan_idx <= chanEnd; chan_idx++, failPtr++, actPtr++, expPtr++)
      {

        // see if there is any pin fail in every Byte
        if (*failPtr == true)
        {
          channel = chan_idx;
          // map channel to signal
          resMap->getSignalSite( resID, channel, signalList, siteList, true);
          // should only get one signal + site per resID and channel if set elemental flag is true
          if (signalList.size() > 0)
          {
            // bturner: must walk all sites for Unison, in order to support channels shared between sites
            for (unsigned idx = 0; idx < siteList.size(); idx++) {
              vfm = getVFM(siteList[idx]);              // bturner: changed to use idx, not 0
              if (vfm == 0) {
				  /*
					  char buf[512];
					  sprintf( buf, "Slot: %d, Channel: %d\n", slot, chan_idx);
				  errorBuf += buf; */
				  continue;
			  }
              try {
                  vfmData = new CSCVFMData;
              } catch (exception &e) {
                  // Out of memory
                  removeVFM();
                  CSCErrorOutOfMemoryException e2("creating VFM");
                  e2.setFormattedMessage(e2.getFormat(), "creating VFM");
                  THROW_FORMAT(e2);
              }
  
              vfmData->setVmemAddr((vMemAddrList.size() > depth_idx) ? vMemAddrList[depth_idx] : 0xffffffffffffffffLL);
              vfmData->addFailSignal(signalList[idx]);    // bturner: changed to use idx, not 0
              vfmData->addActualState(*actPtr);
              vfmData->addExpectState(*expPtr);
              if (m_captureSource == CSC::DMD::DCM)
              {
                for (int edge = 0; edge < 4; edge++)
                {
                  vfmData->addActualStatePerEdge(*actPtr, edge);
                  vfmData->addExpectStatePerEdge(*expPtr, edge);
                }
              }
              else
              {
                vfmData->addActualStatePerEdge(*actPerEdgeItr1, 0);
                vfmData->addExpectStatePerEdge(*expPerEdgeItr1, 0);
                vfmData->addActualStatePerEdge(*actPerEdgeItr2, 1);
                vfmData->addExpectStatePerEdge(*expPerEdgeItr2, 1);
                vfmData->addActualStatePerEdge(*actPerEdgeItr3, 2);
                vfmData->addExpectStatePerEdge(*expPerEdgeItr3, 2);
                vfmData->addActualStatePerEdge(*actPerEdgeItr4, 3);
                vfmData->addExpectStatePerEdge(*expPerEdgeItr4, 3);
              }
              vfm->insertFailRecord(cycleList[depth_idx], vfmData);
            }
          }
          signalList.clear();
          siteList.clear();
        } // end of if failPtr

        if (m_captureSource == CSC::DMD::HRAM &&
            actPerEdgeItr1 != actualPerEdge1.end())
        {
          ++actPerEdgeItr1;
          ++actPerEdgeItr2;
          ++actPerEdgeItr3;
          ++actPerEdgeItr4;
          ++expPerEdgeItr1;
          ++expPerEdgeItr2;
          ++expPerEdgeItr3;
          ++expPerEdgeItr4;
        }

      } // end of loop numChan
    } // end of loop depth

}

//##ModelId=3F1582EE03E4
CSCVFMManager::CSCVFMManager() : m_captureDepth(0), m_captureSource(CSC::DMD::HRAM)
{
    // empty
}

//##ModelId=3F1582F70345
CSCVFMManager::~CSCVFMManager()
{
    removeVFM();
}


//##ModelId=3F15C33900B2
CSCVFM *CSCVFMManager::getVFM(csc::Site site)
{
    VFM_ITR_TYPE itr;

    if ((itr=m_VFMMap.find(site)) != m_VFMMap.end()) {
        return (itr->second);
    }
    return 0;
}

//##ModelId=3F15C44800FA
CSCControlFlags CSCVFMManager::getSiteStatus(csc::Site site)
{
    VFM_ITR_TYPE itr;
    if ((itr=m_VFMMap.find(site)) != m_VFMMap.end()) {
        return FAIL;
    }
    return PASS;
}

//##ModelId=3F15C50F001C
void CSCVFMManager::setCaptureDepth(unsigned int depth)
{

    if (m_captureSource == CSC::DMD::HRAM) {
        if (depth < csc::KMAX_CAPTURE_DEPTH) {
            m_captureDepth = depth;
        } else {
            m_captureDepth = csc::KMAX_CAPTURE_DEPTH;
            // display the warning message
#if 0
            CSCWarningOutOfRangeException e;
            e.setFormattedMessage(e.getFormat(),
                                  "VFM capture depth",
                                  0,
                                  csc::KMAX_CAPTURE_DEPTH);
        CSCOutputImpl *msg = CSCOutputImpl::getInstance();

            msg->output(csc::Warning_T, e.getMessage().c_str());
#endif
        }
    } else {
        // FIXME check capature depth for DCM
        m_captureDepth = depth;
    }
}


void CSCVFMManager::setCaptureSource(CSC::DMD::CSCCaptureSource captureSource)
{
    m_captureSource = captureSource;
}


//##ModelId=3F1C2EAE02A4
void CSCVFMManager::removeVFM()
{
    VFM_ITR_TYPE itr;
    CSCVFM *vfm;
    csc::CycleCount failCycle;
    CSCVFMData *vfmData;
    int count = 0;

    for (itr=m_VFMMap.begin(); itr != m_VFMMap.end(); ++itr) {
        vfm = itr->second;
        if (vfm) {
            count = vfm->getFailCount();
            for (int i=0; i < count; ++i ) {
                vfm->setIndex(i);
                vfm->getFailRecord(&failCycle, &vfmData);
                delete vfmData;
            }
            delete vfm;
        }
    }
    m_VFMMap.clear();
}

//##ModelId=4165EC530188
CSCVFMManager* CSCVFMManager::getInstance()
{
    if (m_VFMManager == 0) {
        m_VFMManager = new CSCVFMManager();
    }
    return m_VFMManager;
}


//##ModelId=4165EC530157
CSCVFMManager* CSCVFMManager::m_VFMManager = 0;

//#define DEBUG_VFM
