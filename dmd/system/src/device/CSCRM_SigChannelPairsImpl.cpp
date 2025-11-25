//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCRM_SigChannelPairsImpl.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    A class representing Signal to Channel and Channel to Signal mapping. 
//
//--------------------------------------------------------------

#include "CSCRM_SigChannelPairsImpl.h"       //    CSCRM_SigChannelPairsImpl class
#include "serialization.h"                   //    stream serialization operations
#include "algorithm"

using namespace csc;
using namespace std;


//##ModelId=3EF8B3260152
CSCRM_SigChannelPairsImpl::CSCRM_SigChannelPairsImpl()
{
}

//##ModelId=3EF8B3260153
CSCRM_SigChannelPairsImpl::~CSCRM_SigChannelPairsImpl()
{
    clear();
}

//##ModelId=3EF8B326015C
void    CSCRM_SigChannelPairsImpl::addInfo(SignalID uiSignalID, Channel uiChannel)
{
    CSCRM_SigChannelPairImpl* pPair = new CSCRM_SigChannelPairImpl();
    pPair->setSignalID(uiSignalID);
    pPair->setChannel(uiChannel);
    m_arrSignals.push_back(pPair);

    {
        vector<Channel>* pVector;
        if (m_mapSigToCh[uiSignalID])
        {
            pVector = m_mapSigToCh[uiSignalID];
        }
        else
        {
            pVector = new vector<Channel>;
            m_mapSigToCh[uiSignalID] = pVector;
        }
        pVector->push_back(uiChannel);
    }
    {
        vector<SignalID>* pVector;
        if (m_mapChToSig[uiChannel])
        {
            pVector = m_mapChToSig[uiChannel];
        }
        else
        {
            pVector = new vector<SignalID>;
            m_mapChToSig[uiChannel] = pVector;
        }
        pVector->push_back(uiSignalID);
    }
}

void CSCRM_SigChannelPairsImpl::deleteSigInfo(SignalID uiSignalID)
{
    // clear m_arrSignals with signalID.
    std::vector<CSCRM_SigChannelPairImpl*>::iterator iter;
    for (iter = m_arrSignals.begin(); iter != m_arrSignals.end(); ++iter) {
        CSCRM_SigChannelPairImpl* pPair = *iter;
        if ( pPair && pPair->getSignalID() == uiSignalID ) {
            delete *iter;
            iter = m_arrSignals.erase(iter);
            if (iter == m_arrSignals.end()) {
                break;
            }
        }
    }
    // clear  m_mapSigToCh.
    map<SignalID, vector<Channel>*>::iterator sigIter;
    if ( (sigIter = m_mapSigToCh.find(uiSignalID)) != m_mapSigToCh.end()) {
        delete sigIter->second;
        m_mapSigToCh.erase(sigIter);
    }
    // clear m_mapChToSig.
    map<Channel, vector<SignalID>*>::iterator chIter;
    for (chIter = m_mapChToSig.begin(); chIter != m_mapChToSig.end(); ++chIter ) {
        vector<SignalID> * sigIDs = chIter->second;
        if ( sigIDs ) {
            sigIDs->erase(remove(sigIDs->begin(), sigIDs->end(), uiSignalID), sigIDs->end());
        }
    }
}

//##ModelId=3EF8B3260167
vector<Channel>* CSCRM_SigChannelPairsImpl::getChannel(SignalID uiSignalID)
{
    if (m_mapSigToCh.find(uiSignalID) != m_mapSigToCh.end())
    {
        return m_mapSigToCh[uiSignalID];
    }
    return 0;
}

//##ModelId=3EF8B326017A
vector<SignalID>* CSCRM_SigChannelPairsImpl::getSignal(Channel uiChannel)
{
    if (m_mapChToSig.find(uiChannel) != m_mapChToSig.end())
    {
        return m_mapChToSig[uiChannel];
    }
    return 0;
}

//##ModelId=3EF8B326018E
UINT32 CSCRM_SigChannelPairsImpl::getCount()
{
    return m_arrSignals.size();
}

//##ModelId=3EF8B3260198
bool CSCRM_SigChannelPairsImpl::getPair(UINT32 uiIndex, SignalID& uiSignalID, 
                                     Channel& uiChannel)
{
    if (uiIndex < m_arrSignals.size())
    {
        uiSignalID = m_arrSignals[uiIndex]->getSignalID();
        uiChannel = m_arrSignals[uiIndex]->getChannel();
        return true;
    }
    return false;
}

//##ModelId=3EF8B32601AC
void CSCRM_SigChannelPairsImpl::clear()
{
    std::vector<CSCRM_SigChannelPairImpl*>::iterator iter;
    for (iter = m_arrSignals.begin(); iter != m_arrSignals.end(); ++iter)
    {
        delete (*iter);
    }
    m_arrSignals.clear();

    map<SignalID, vector<Channel>*>::iterator sigIter;
    for (sigIter = m_mapSigToCh.begin(); sigIter != m_mapSigToCh.end(); ++sigIter)
    {
        delete sigIter->second;
    }
    m_mapSigToCh.clear();

    map<Channel, vector<SignalID>*>::iterator chIter;
    for (chIter = m_mapChToSig.begin(); chIter != m_mapChToSig.end(); ++chIter)
    {
        delete chIter->second;
    }
    m_mapChToSig.clear();
}

//##ModelId=3F006B6B038C
void CSCRM_SigChannelPairsImpl::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        vectorIO<CSCRM_SigChannelPairImpl>::writeRef(stream, m_arrSignals, pParam);
    }
    else
    {
        clear();
        std::vector<CSCRM_SigChannelPairImpl*> arrSignals;
        vectorIO<CSCRM_SigChannelPairImpl>::readRef(stream, arrSignals, pParam);
        vector<CSCRM_SigChannelPairImpl*>::iterator iter;
        for (iter = arrSignals.begin(); iter != arrSignals.end(); ++iter)
        {
            addInfo((*iter)->getSignalID(), (*iter)->getChannel());
            delete (*iter);
        }
    }
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCRM_SigChannelPairsImpl::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    vectorXmlIO<CSCRM_SigChannelPairImpl>::writeRef(doc, parent, "sigChanPairs", m_arrSignals, pParam);
}

void CSCRM_SigChannelPairsImpl::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    vector<CSCRM_SigChannelPairImpl*> arrSignals;
    vectorXmlIO<CSCRM_SigChannelPairImpl>::readRef(parent, "sigChanPairs", arrSignals, fileVer, pParam);
    vector<CSCRM_SigChannelPairImpl*>::iterator iter;
    for (iter = arrSignals.begin(); iter != arrSignals.end(); ++iter)
    {
        addInfo((*iter)->getSignalID(), (*iter)->getChannel());
        delete (*iter);
    }
}

#endif





