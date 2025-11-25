//**************************************************************
//
//  Revision Information:
//
//  $Revision: 1 $
//  $Date:  07/18/03 4:30p $
//  $Author:    rtai $
//
//**************************************************************
//
//  $Workfile:   CSCVFM.cpp $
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
//  Description:    The implementation of class CSCVFM
//
//--------------------------------------------------------------
#include "CSCVFM.h"

using namespace std;
using namespace CSC::DMD;

//##ModelId=3F149F240146
void CSCVFM::insertFailRecord(csc::CycleCount failCycle, CSCVFMData *vfmData)
{
    CSCVFMData *foundVFMData;
    vector<csc::SignalID> failSignals;
    vector<CSCCompareState> actual;
    vector<CSCCompareState> expect;

    if (m_failRecordMap.size() == 0) {
        m_failRecordMap[failCycle] = vfmData;
    } else {
        if ((m_failRecordIterator = m_failRecordMap.find(failCycle)) !=
            m_failRecordMap.end() ) {
            foundVFMData = m_failRecordIterator->second;

            // 16M boards set the VmemAddr to the maximum value because their VMC does not support the DCM
            //    mode to capture the failing vector address along with the failing cycle number.  But 32M
            //    boards do return the actual failing vector address.  If any board returns an actual vector
            //    address, use it.
            if (foundVFMData->getVmemAddr() == 0xffffffffffffffffLL) {
                foundVFMData->setVmemAddr(vfmData->getVmemAddr());
            }

            vfmData->getFailSignals(failSignals);
            foundVFMData->addFailSignals(failSignals);
            vfmData->getActualStates(actual);
            foundVFMData->addActualStates(actual);
            vfmData->getExpectStates(expect);
            foundVFMData->addExpectStates(expect);
            for (unsigned int edge = 0; edge < 4; ++edge)
            {
              vector<CSCCompareState> actualList;
              vfmData->getActualStatesPerEdge(actualList, edge);
              vector<CSCCompareState> expectList;
              vfmData->getExpectStatesPerEdge(expectList,edge);
              unsigned int listSize = actualList.size();
              for (unsigned int pos = 0; pos < listSize; ++pos)
              {
                foundVFMData->addActualStatePerEdge(actualList[pos], edge);
                foundVFMData->addExpectStatePerEdge(expectList[pos], edge);
              }
            }
            // free up the vfmData which is constructed in the caller
            delete vfmData;
        } else { // not found, then insert a new record
           m_failRecordMap[failCycle] = vfmData;
        }
    }
    // set iterator to the begin for default
    if (m_indexOfFailRecord == 0) {
        m_failRecordIterator = m_failRecordMap.begin();
    }

}

//##ModelId=3F149F2C02AE
void CSCVFM::getFailRecord(csc::CycleCount *failCycle, CSCVFMData** vfmData)
{
    if (m_failRecordMap.empty()) {
        // No fail pin found
        CSCErrorFailDataNotMatchException  e;
        THROW_FORMAT(e);
    }
    *failCycle = m_failRecordIterator->first;
    *vfmData = m_failRecordIterator->second;
}

//##ModelId=3F149F8D0374
CSCVFM::CSCVFM() : m_indexOfFailRecord(0)
{
    // empty
}

//##ModelId=3F149F920140
CSCVFM::~CSCVFM()
{
    m_failRecordMap.clear();
    m_cumulativeFailSignals.clear();
}

//##ModelId=3F81A758035D
void CSCVFM::removeVFM()
{
    // only remove the fail record , not cumulative fail signals
    m_failRecordMap.clear();
}


//##ModelId=3F15C34F010E
unsigned int CSCVFM::getFailCount()
{
    return m_failRecordMap.size();
}

//##ModelId=3F15C6A10028
void CSCVFM::setIndex(unsigned int index)
{
    if (m_failRecordMap.empty()) {
        // No fail pin found
        CSCErrorFailDataNotMatchException  e;
        THROW_FORMAT(e);
    }
    // index is 0 base
    unsigned int i=0;
    unsigned int maxIndex = m_failRecordMap.size() - 1;
    // if the index is over the size, throw error exception
    if (index > maxIndex) {
        // throw error exception
        CSCErrorOutOfRangeException e;
        e.setFormattedMessage(e.getFormat(),
                             "VFM index",
                             0,
                             maxIndex);
        THROW_FORMAT(e);
    }
    if (index == (m_indexOfFailRecord + 1)) {
        // if the index is set to the next one, simply increment it
        if (m_failRecordIterator != m_failRecordMap.end()) {
            ++m_failRecordIterator;
            ++m_indexOfFailRecord;
        } else {
            m_indexOfFailRecord = maxIndex;
        }
    } else {
        for (m_failRecordIterator = m_failRecordMap.begin();
              m_failRecordIterator != m_failRecordMap.end();
              ++m_failRecordIterator, ++i) {
            if (index == i) {
                m_indexOfFailRecord = index;
                break;
            }
        }
    }
}


//##ModelId=40E064A50099
void CSCVFM::insertCumulativeFail(std::vector<csc::SignalID> &signalList)
{
    std::vector<csc::SignalID>::iterator itr;

    for (itr = signalList.begin(); itr != signalList.end(); ++itr) {
        m_cumulativeFailSignals.push_back(*itr);
    }
}

