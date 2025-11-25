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
//  $Workfile:   CSCVFMData.cpp $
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
//  Description:    The implementation of class CSCVFMData 
//
//--------------------------------------------------------------
#include "CSCVFMData.h"

using namespace std;
using namespace CSC::DMD;

//##ModelId=3F14946600BE
csc::VecMemAddr CSCVFMData::getVmemAddr()
{
    return m_vmemAddr;
}

//##ModelId=3F14946C03E7
void CSCVFMData::getFailSignals(vector<csc::SignalID> &failSignals)
{
    failSignals = m_failSignals;
}

//##ModelId=4165ED06039F
void CSCVFMData::getActualStates(vector<CSCCompareState> &actual)
{
    actual = m_actualStates;
}

//##ModelId=4165ED0700A7
void CSCVFMData::getExpectStates(vector<CSCCompareState> &expect)
{
    expect = m_expectStates;
}

void CSCVFMData::getActualStatesPerEdge(vector<CSCCompareState> &actual, unsigned int edge)
{
    actual = m_actualStatesPerEdge[edge];
}

void CSCVFMData::getExpectStatesPerEdge(vector<CSCCompareState> &expect, unsigned int edge)
{
    expect = m_expectStatesPerEdge[edge];
}


//##ModelId=3F14947A00C6
void CSCVFMData::setVmemAddr(csc::VecMemAddr vmemAddr)
{
    m_vmemAddr = vmemAddr;
}

//##ModelId=3F14947F018C
void CSCVFMData::addFailSignals(vector<csc::SignalID> &failSignals)
{
    vector<csc::SignalID>::iterator index;
    for (index = failSignals.begin(); index != failSignals.end(); ++index) {
        addFailSignal(*index);
    }
}

//##ModelId=4165ED0701A2
void CSCVFMData::addActualStates(vector<CSCCompareState> &actual)
{
    vector<CSCCompareState>::iterator index;
    for (index = actual.begin(); index != actual.end(); ++index) {
        addActualState(*index);
    }
}

//##ModelId=4165ED070292
void CSCVFMData::addExpectStates(vector<CSCCompareState> &expect)
{
    vector<CSCCompareState>::iterator index;
    for (index = expect.begin(); index != expect.end(); ++index) {
        addExpectState(*index);
    }
}

//##ModelId=3F29B11100B0
void CSCVFMData::addFailSignal(csc::SignalID failSignals)
{
    m_failSignals.push_back(failSignals);
}

//##ModelId=4165ED07038C
void CSCVFMData::addActualState(CSCCompareState actual)
{
    m_actualStates.push_back(actual);
}

//##ModelId=4165ED0800A9
void CSCVFMData::addExpectState(CSCCompareState expect)
{
    m_expectStates.push_back(expect);
}

void CSCVFMData::addActualStatePerEdge(CSCCompareState actual, unsigned int edge)
{
    m_actualStatesPerEdge[edge].push_back(actual);
}

//##ModelId=4165ED0800A9
void CSCVFMData::addExpectStatePerEdge(CSCCompareState expect, unsigned int edge)
{
    m_expectStatesPerEdge[edge].push_back(expect);
}

//##ModelId=3F15833203D8
CSCVFMData::CSCVFMData() : m_vmemAddr(0)
{   
}

//##ModelId=3F15833801E1
CSCVFMData::~CSCVFMData()
{
    m_failSignals.clear();
}

