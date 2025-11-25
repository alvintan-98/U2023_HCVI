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
//  $Workfile:   CSCRM_InstrumentTypeInfoImpl.cpp $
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
//  Description:    A class representing Instrument Type information in the Resource Map. 
//
//--------------------------------------------------------------

#include "CSCRM_InstrumentTypeInfoImpl.h"    //    CSCRM_InstrumentTypeInfoImpl class
#include "CSCRM_ResChannelPairImpl.h"        //    CSCRM_ResChannelPairImpl class
//#include "CSCInstrumentType.h"             //    CSCInstrumentType class
#include "CSCGenericException.h"             //    generic exceptions
#include "serialization.h"                   //    stream serialization operations
#include "idTranslations.h"                  //    ID translations
using namespace csc;
using namespace std;
using namespace CSC::DMD;


//##ModelId=3EF8B324027B
CSCRM_InstrumentTypeInfoImpl::CSCRM_InstrumentTypeInfoImpl(UINT32 uiFirstSigGroup, UINT32 uiLastSigGroup, UINT32 uiSiteCount)
{
    m_type = keInstrumentType_Unknown;
    m_uiFirstSigGroup = uiFirstSigGroup;
    m_uiLastSigGroup = uiLastSigGroup;
    m_uiSiteCount = uiSiteCount;
    m_uiItemCount = (m_uiLastSigGroup - m_uiFirstSigGroup) * uiSiteCount;
    m_uiChannelCount = 0;
    m_arrResourceIDs.clear();
    //  create m_arrSigSiteMap table
    m_arrSigSiteMap = new vector<CSCRM_ResChannelPair*>*[m_uiItemCount];
    memset(m_arrSigSiteMap, 0, m_uiItemCount * sizeof(vector<CSCRM_ResChannelPair*>*));
    //  create m_arrSigGroupTypes array
    if (m_uiLastSigGroup > m_uiFirstSigGroup)
    {
        m_arrSigGroupTypes = new char[m_uiLastSigGroup - m_uiFirstSigGroup];
        memset(m_arrSigGroupTypes, 0, m_uiLastSigGroup - m_uiFirstSigGroup);
        m_arrSigTypes = new CSCSignalType[m_uiLastSigGroup - m_uiFirstSigGroup];
        memset(m_arrSigTypes, 0, (m_uiLastSigGroup - m_uiFirstSigGroup) * sizeof(CSCSignalType));
    }
    else
    {
        m_arrSigGroupTypes = 0;
        m_arrSigTypes = 0;
    }
}

//##ModelId=3EF8B324027C
CSCRM_InstrumentTypeInfoImpl::~CSCRM_InstrumentTypeInfoImpl()
{
    clear();
}

//##ModelId=3EF8B3240285
void CSCRM_InstrumentTypeInfoImpl::clear()
{
    //  clear m_arrSigGroupTypes
    if (m_arrSigGroupTypes)
    {
        delete[] m_arrSigTypes;
        m_arrSigTypes = 0;
        delete[] m_arrSigGroupTypes;
        m_arrSigGroupTypes = 0;
    }
    //  clear m_arrSigSiteMap table
    if (m_arrSigSiteMap)
    {
        vector<CSCRM_ResChannelPair*>*  pVector;
        vector<CSCRM_ResChannelPair*>::iterator iter;

        for (UINT32 uiItem = 0; uiItem < m_uiItemCount; ++uiItem)
        {
            if (m_arrSigSiteMap[uiItem])
            {
                pVector = m_arrSigSiteMap[uiItem];
                for (iter = pVector->begin(); iter != pVector->end(); ++iter)
                {
                    delete (*iter);
                }
                delete pVector;
            }
        }
        delete[] m_arrSigSiteMap;
        m_arrSigSiteMap = 0;
    }
    m_type = keInstrumentType_Unknown;
    m_uiFirstSigGroup = 0;
    m_uiLastSigGroup = 0;
    m_uiChannelCount = 0;
    m_arrResourceIDs.clear();
}

//##ModelId=3F006B6902E8
teInstrumentType CSCRM_InstrumentTypeInfoImpl::getType()
{
    return m_type;
}

//##ModelId=3F006B6902FC
void CSCRM_InstrumentTypeInfoImpl::setType(teInstrumentType type)
{
    m_type = type;
}

//##ModelId=3EF8B3240286
UINT32 CSCRM_InstrumentTypeInfoImpl::getFirstSigGroup()
{
    return m_uiFirstSigGroup;
}

//##ModelId=4050A69B030D
UINT32 CSCRM_InstrumentTypeInfoImpl::getLastSigGroup()
{
    return m_uiLastSigGroup;
}

//##ModelId=3EF8B3240299
UINT32 CSCRM_InstrumentTypeInfoImpl::getChannelCount()
{
    return m_uiChannelCount;
}

//##ModelId=3EF8B32402A3
void CSCRM_InstrumentTypeInfoImpl::setChannelCount(UINT32 uiChannelCount)
{
    if (uiChannelCount > 0)
    {
        m_uiChannelCount = uiChannelCount;
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (setChannelCount)");
        e.setFormattedMessage(e.getFormat(), "Channel count can't be zero");
        THROW_FORMAT(e);
    }
}

//##ModelId=3EF8B32402AD
vector<ResID>* CSCRM_InstrumentTypeInfoImpl::getResourceIDs()
{
    return &m_arrResourceIDs;
}

//##ModelId=3EF8B32402AF
void CSCRM_InstrumentTypeInfoImpl::addResourceID(ResID uiResID)
{
    m_arrResourceIDs.push_back(uiResID);
}

//##ModelId=3F006B69032E
vector<CSCRM_ResChannelPair*>* CSCRM_InstrumentTypeInfoImpl::getResChannel(SignalID uiSigGroupID, Site uiSite)
{
    UINT32 uiItem = (uiSigGroupID - m_uiFirstSigGroup) * m_uiSiteCount + uiSite;

    if (uiItem < m_uiItemCount)
    {
        return m_arrSigSiteMap[uiItem];
    }
    else
    {
        return 0;
    }
}

//##ModelId=3F006B6903B0
void CSCRM_InstrumentTypeInfoImpl::addSignal(SignalID uiSigGroupID, bool bGroup, 
        CSCSignalType sigType, Site uiSite, ResID uiResID, Channel uiChannel) 
{
    if (uiSigGroupID >= m_uiFirstSigGroup &&
        uiSigGroupID < m_uiLastSigGroup)
    {
       // UINT32 uiItem = uiSite * (m_uiLastSigGroup - m_uiFirstSigGroup) + (uiSigGroupID - m_uiFirstSigGroup);
        UINT32 uiItem = (uiSigGroupID - m_uiFirstSigGroup) * m_uiSiteCount + uiSite;
        if (uiItem < m_uiItemCount)
        {
            vector<CSCRM_ResChannelPair*>* pVector = m_arrSigSiteMap[uiItem];
            if (!pVector)
            {
                pVector = new vector<CSCRM_ResChannelPair*>;
                m_arrSigSiteMap[uiItem] = pVector;
            }
            CSCRM_ResChannelPairImpl* pPair = new CSCRM_ResChannelPairImpl();
            pPair->setResourceID(uiResID);
            pPair->setChannel(uiChannel);
            pVector->push_back(pPair);
            m_arrSigGroupTypes[uiSigGroupID - m_uiFirstSigGroup] = (char)bGroup;
            m_arrSigTypes[uiSigGroupID - m_uiFirstSigGroup] = sigType;
        }
        else
        {
            CSCErrorInvalidParam e("Invalid parameter (addSignal)");
            e.setFormattedMessage(e.getFormat(), "Site number is out of bounds");
            THROW_FORMAT(e);
        }
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (addSignal)");
        e.setFormattedMessage(e.getFormat(), "Signal group ID is out of bounds");
        THROW_FORMAT(e);
    }
}

//##ModelId=3F12E11B006A
bool CSCRM_InstrumentTypeInfoImpl::isGroup(SignalID uiSigGroupID)
{
    if (uiSigGroupID >= m_uiFirstSigGroup && uiSigGroupID < m_uiLastSigGroup)
    {
        return m_arrSigGroupTypes[uiSigGroupID - m_uiFirstSigGroup];
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (isGroup)");
        e.setFormattedMessage(e.getFormat(), "Signal group ID is out of bounds");
        THROW_FORMAT(e);
    }
}

//##ModelId=4068BE6D0022
CSCSignalType CSCRM_InstrumentTypeInfoImpl::getSigType(SignalID uiSigGroupID)
{
    if (uiSigGroupID >= m_uiFirstSigGroup && uiSigGroupID < m_uiLastSigGroup)
    {
        return m_arrSigTypes[uiSigGroupID - m_uiFirstSigGroup];
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (getSigType)");
        e.setFormattedMessage(e.getFormat(), "Signal group ID is out of bounds");
        THROW_FORMAT(e);
    }
}


// resize the number of the group.
void
CSCRM_InstrumentTypeInfoImpl::setLastGroup(csc::UINT32 group)
{
    group = group + m_uiFirstSigGroup;
    if ( group < m_uiLastSigGroup ) {
        return;
    }
    vector<CSCRM_ResChannelPair*>** arrSigSiteMap =  m_arrSigSiteMap;
    
    csc::UINT32 uiItemCount = (group - m_uiFirstSigGroup) * m_uiSiteCount;
    m_arrSigSiteMap = new vector<CSCRM_ResChannelPair*>*[uiItemCount];
    memset(m_arrSigSiteMap, 0, uiItemCount * sizeof(vector<CSCRM_ResChannelPair*>*));
    //copy the existing data.
    memcpy(m_arrSigSiteMap, arrSigSiteMap, (m_uiLastSigGroup - m_uiFirstSigGroup)*m_uiSiteCount*sizeof(vector<CSCRM_ResChannelPair*>*));
    delete [] arrSigSiteMap;
    //  create m_arrSigGroupTypes array
    char*   arrSigGroupTypes = m_arrSigGroupTypes;
    m_arrSigGroupTypes = new char[group - m_uiFirstSigGroup];
    memset(m_arrSigGroupTypes, 0, group - m_uiFirstSigGroup);
    memcpy(m_arrSigGroupTypes, arrSigGroupTypes, m_uiLastSigGroup - m_uiFirstSigGroup);
    delete [] arrSigGroupTypes;

    CSC::DMD::CSCSignalType* arrSigTypes = m_arrSigTypes;
    m_arrSigTypes = new CSCSignalType[group - m_uiFirstSigGroup];
    memset(m_arrSigTypes, 0, (group - m_uiFirstSigGroup) * sizeof(CSCSignalType));
    memcpy(m_arrSigTypes, arrSigTypes, (m_uiLastSigGroup - m_uiFirstSigGroup) * sizeof(CSCSignalType));
    delete [] arrSigTypes;

    m_uiLastSigGroup = group;
    m_uiItemCount = uiItemCount;
}

void CSCRM_InstrumentTypeInfoImpl::deleteSigGroup(csc::SignalID sig)
{
    // get group ID from SignalID.
    csc::UINT16 uiSigGroupID = getSignalGroup(sig);
    for ( UINT32 uSite = 0; uSite < m_uiSiteCount; uSite++) {
        //UINT32 uiItem = uSite * (m_uiLastSigGroup - m_uiFirstSigGroup) + (uiSigGroupID - m_uiFirstSigGroup);
        UINT32 uiItem = (uiSigGroupID - m_uiFirstSigGroup) * m_uiSiteCount + uSite;
        vector<CSCRM_ResChannelPair*> *pVector = m_arrSigSiteMap[uiItem];
        if ( pVector) {
            vector<CSCRM_ResChannelPair*>::iterator iter;
            for (iter = pVector->begin(); iter != pVector->end(); ++iter) {
                delete (*iter);
            }
            delete pVector;
        }
        m_arrSigSiteMap[uiItem] = 0;
    }
}

//##ModelId=3F006B6A004A
void CSCRM_InstrumentTypeInfoImpl::serialize(iostream& stream, bool bSave, void* pParam)
{
    UINT32 uiCount;
    vector<CSCRM_ResChannelPair*>* pVector;

    if (bSave)
    {
        writeStream(stream, (UINT32)m_type);
        writeStream(stream, m_uiFirstSigGroup);
        writeStream(stream, m_uiLastSigGroup);
        writeStream(stream, m_uiItemCount);
        writeStream(stream, m_uiChannelCount);
        vectorIO<ResID>::writeValue(stream, m_arrResourceIDs);
        uiCount = 0;
        for (UINT32 uiItem = 0; uiItem < m_uiItemCount; ++uiItem)
        {
            if (m_arrSigSiteMap[uiItem])
            {
                ++uiCount;
            }
        }
        writeStream(stream, uiCount);
        for (UINT32 uiItem = 0; uiItem < m_uiItemCount; ++uiItem)
        {
            if (m_arrSigSiteMap[uiItem])
            {
                writeStream(stream, uiItem);
                pVector = m_arrSigSiteMap[uiItem];
                vectorIO<CSCRM_ResChannelPair, CSCRM_ResChannelPairImpl>::writeRef(stream, *pVector, pParam);
            }
        }
        if (m_uiLastSigGroup > m_uiFirstSigGroup)
        {
            writeStream(stream, m_arrSigGroupTypes, m_uiLastSigGroup - m_uiFirstSigGroup);
            writeStream(stream, (char*)m_arrSigTypes, (m_uiLastSigGroup - m_uiFirstSigGroup) * sizeof(CSCSignalType));
        }
    }
    else
    {
        clear();
        UINT32 uiType;
        readStream(stream, uiType);
        m_type = (teInstrumentType)uiType;
        readStream(stream, m_uiFirstSigGroup);
        readStream(stream, m_uiLastSigGroup);
        readStream(stream, m_uiItemCount);
        readStream(stream, m_uiChannelCount);
        vectorIO<ResID>::readValue(stream, m_arrResourceIDs);
        m_arrSigSiteMap = new vector<CSCRM_ResChannelPair*>*[m_uiItemCount];
        memset(m_arrSigSiteMap, 0, m_uiItemCount * sizeof(vector<CSCRM_ResChannelPair*>*));
        readStream(stream, uiCount);
        UINT32  uiItem;
        while (uiCount > 0)
        {
            readStream(stream, uiItem);
            pVector = new vector<CSCRM_ResChannelPair*>;
            vectorIO<CSCRM_ResChannelPairImpl, CSCRM_ResChannelPairImpl>::readRef(stream, *(vector<CSCRM_ResChannelPairImpl*>*)pVector, pParam);
            m_arrSigSiteMap[uiItem] = pVector;
            --uiCount;
        }
        if (m_uiLastSigGroup > m_uiFirstSigGroup)
        {
            m_arrSigGroupTypes = new char[m_uiLastSigGroup - m_uiFirstSigGroup];
            readStream(stream, m_arrSigGroupTypes, m_uiLastSigGroup - m_uiFirstSigGroup);
            m_arrSigTypes = new CSCSignalType[m_uiLastSigGroup - m_uiFirstSigGroup];
            readStream(stream, (char*)m_arrSigTypes, (m_uiLastSigGroup - m_uiFirstSigGroup) * sizeof(CSCSignalType));
        }
    }
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCRM_InstrumentTypeInfoImpl::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "type", (UINT32)m_type);
    XMLSerializer::setAttr(parent, "firstSigGroup", m_uiFirstSigGroup);
    XMLSerializer::setAttr(parent, "lastSigGroup", m_uiLastSigGroup);
    XMLSerializer::setAttr(parent, "itemCount", m_uiItemCount);
    XMLSerializer::setAttr(parent, "chanCount", m_uiChannelCount);
    vectorXmlIO<ResID>::writeValue(doc, parent, "resIdList", m_arrResourceIDs);

    UINT32 uiCount = 0;
    for (UINT32 uiItem = 0; uiItem < m_uiItemCount; ++uiItem)
    {
        if (m_arrSigSiteMap[uiItem])
        {
            ++uiCount;
        }
    }
    DOMElement* item = doc->createElement(X("sigSiteMap"));
    parent->appendChild(item);
    XMLSerializer::setAttr(item, "count", uiCount);
    vector<CSCRM_ResChannelPair*>* pVector;
    for (UINT32 uiItem = 0; uiItem < m_uiItemCount; ++uiItem)
    {
        if (m_arrSigSiteMap[uiItem])
        {
            DOMElement* child = doc->createElement(X("entry"));
            item->appendChild(child);
            XMLSerializer::setAttr(child, "item", uiItem);
            pVector = m_arrSigSiteMap[uiItem];
            vectorXmlIO<CSCRM_ResChannelPair, CSCRM_ResChannelPairImpl>::writeRef(doc, child, "resChanList", *pVector, pParam);
        }
    }
    if (m_uiLastSigGroup > m_uiFirstSigGroup)
    {
        arrayXmlIO<char>::writeValue(doc, parent, "sigGroupTypes", m_arrSigGroupTypes, m_uiLastSigGroup - m_uiFirstSigGroup);
        arrayXmlIO<CSCSignalType, int>::writeValue(doc, parent, "sigTypes", m_arrSigTypes, m_uiLastSigGroup - m_uiFirstSigGroup);
    }
}

void CSCRM_InstrumentTypeInfoImpl::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    UINT32 uiType;
    XMLSerializer::getAttr(parent, "type", uiType);
    m_type = (teInstrumentType)uiType;
    XMLSerializer::getAttr(parent, "firstSigGroup", m_uiFirstSigGroup);
    XMLSerializer::getAttr(parent, "lastSigGroup", m_uiLastSigGroup);
    XMLSerializer::getAttr(parent, "itemCount", m_uiItemCount);
    XMLSerializer::getAttr(parent, "chanCount", m_uiChannelCount);
    vectorXmlIO<ResID>::readValue(parent, "resIdList", m_arrResourceIDs);
    m_arrSigSiteMap = new vector<CSCRM_ResChannelPair*>*[m_uiItemCount];
    memset(m_arrSigSiteMap, 0, m_uiItemCount * sizeof(vector<CSCRM_ResChannelPair*>*));
    DOMElement* item = XMLSerializer::getChild(parent, "sigSiteMap", 0);
    if (item)
    {
        UINT32 uiCount;
        XMLSerializer::getAttr(item, "count", uiCount);
        UINT32  uiItem;
        DOMNode* child;
        char* tmp;
        vector<CSCRM_ResChannelPair*>* pVector;
        while (uiCount > 0)
        {
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, "entry") == 0)
                    {
                        XMLString::release(&tmp);
                        XMLSerializer::getAttr((DOMElement*)child, "item", uiItem);
                        pVector = new vector<CSCRM_ResChannelPair*>;
                        vectorXmlIO<CSCRM_ResChannelPair, CSCRM_ResChannelPairImpl>::readRef((DOMElement*)child, "resChanList", *pVector, fileVer, pParam);
                        if(uiItem >= m_uiItemCount) return;
                        m_arrSigSiteMap[uiItem] = pVector;
                        --uiCount;
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }
    if (m_uiLastSigGroup > m_uiFirstSigGroup)
    {
        //m_arrSigGroupTypes = new char[m_uiLastSigGroup - m_uiFirstSigGroup];
        //m_arrSigTypes = new CSCSignalType[m_uiLastSigGroup - m_uiFirstSigGroup];
        arrayXmlIO<char>::readValue(parent, "sigGroupTypes", m_arrSigGroupTypes);
        arrayXmlIO<CSCSignalType, int>::readValue(parent, "sigTypes", m_arrSigTypes);
    }
}
#endif

void CSCRM_InstrumentTypeInfoImpl::print(ostream& stream)
{
    stream << "\t\tType = \"" << (UINT32)m_type << "\";" << endl;
    stream << "\t\tfirstSigGroup = \"" << m_uiFirstSigGroup << "\";" << endl;
    stream << "\t\tlastSigGroup = \"" << m_uiLastSigGroup << "\";" << endl;
    stream << "\t\titemCount = \"" << m_uiItemCount << "\";" << endl;
    stream << "\t\tchanCount = \"" << m_uiChannelCount << "\";" << endl;
/*
    stream << "\t\t = \"" <<  << "\";" << endl;
    stream << "\t\t = \"" <<  << "\";" << endl;
    stream << "\t\t = \"" <<  << "\";" << endl;
    stream << "\t\t = \"" <<  << "\";" << endl;
    stream << "\t\t = \"" <<  << "\";" << endl;

    vector<CSCRM_ResChannelPair*>* pVector;
    for (UINT32 uiItem = 0; uiItem < m_uiItemCount; ++uiItem)
    {
        if (m_arrSigSiteMap[uiItem])
        {
            DOMElement* child = doc->createElement(X("entry"));
            item->appendChild(child);
            XMLSerializer::setAttr(child, "item", uiItem);
            pVector = m_arrSigSiteMap[uiItem];
            vectorXmlIO<CSCRM_ResChannelPair, CSCRM_ResChannelPairImpl>::writeRef(doc, child, "resChanList", *pVector, pParam);
        }
    }
    if (m_uiLastSigGroup > m_uiFirstSigGroup)
    {
        arrayXmlIO<char>::writeValue(doc, parent, "sigGroupTypes", m_arrSigGroupTypes, m_uiLastSigGroup - m_uiFirstSigGroup);
        arrayXmlIO<CSCSignalType, int>::writeValue(doc, parent, "sigTypes", m_arrSigTypes, m_uiLastSigGroup - m_uiFirstSigGroup);
    }
*/
}


