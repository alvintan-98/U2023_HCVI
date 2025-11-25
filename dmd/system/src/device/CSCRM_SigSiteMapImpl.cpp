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
//  $Workfile:   CSCRM_SigSiteMapImpl.cpp $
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
//  Description:    A class representing Signal/Site mapping tables. 
//
//--------------------------------------------------------------

#include "CSCRM_SigSiteMapImpl.h"            //    CSCRM_SigSiteMapImpl class
#include "serialization.h"                   //    stream serialization operations
#include "CSCGenericException.h"             //    generic exceptions

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
#endif

using namespace csc;
using namespace std;

inline UINT32 getByteOffs(UINT32 uiBit)
{
    //  return uiBit / BYTE_SIZE
    return (uiBit >> 3);
}

inline UINT32 getBitOffs(UINT32 uiBit)
{
    //  return uiBit % BYTE_SIZE
    return (uiBit & 0x07);
}

//##ModelId=3EF8B3260256
CSCRM_SigSiteMapImpl::CSCRM_SigSiteMapImpl()
{
    m_uiSigMapWidth = 0;
    m_uiSiteMapWidth = 0;
    m_uiChanMapWidth = 0;
    m_uiJobWideSigMapWidth = 0;
    m_uiSigMapDepth = 0;
    m_uiSiteMapDepth = 0;
    m_uiChanMapDepth = 0;
    m_uiJobWideSigMapDepth = 0;
    m_arrSigMap = 0;
    m_arrSiteMap = 0;
    m_arrChanMap = 0;
    m_arrJobWideSigMap = 0;
}

//##ModelId=3EF8B3260257
CSCRM_SigSiteMapImpl::~CSCRM_SigSiteMapImpl()
{
    clear();
}

//##ModelId=3EF8B3260261
void CSCRM_SigSiteMapImpl::clear()
{
    if (m_arrJobWideSigMap)
    {
        delete[] m_arrJobWideSigMap;
        m_arrJobWideSigMap = 0;
    }
    if (m_arrChanMap)
    {
        delete[] m_arrChanMap;
        m_arrChanMap = 0;
    }
    if (m_arrSiteMap)
    {
        delete[] m_arrSiteMap;
        m_arrSiteMap = 0;
    }

    if (m_arrSigMap)
    {
        delete[] m_arrSigMap;
        m_arrSigMap = 0;
    }

    m_uiSigMapWidth = 0;
    m_uiSiteMapWidth = 0;
    m_uiChanMapWidth = 0;
    m_uiJobWideSigMapWidth = 0;
    m_uiSigMapDepth = 0;
    m_uiSiteMapDepth = 0;
    m_uiChanMapDepth = 0;
    m_uiJobWideSigMapDepth = 0;
}

//##ModelId=3EF8B3260262
void CSCRM_SigSiteMapImpl::generateSigMap(UINT32 uiSigGroupCount, UINT32 uiSigTblWidth)
{

    if (/*uiSigGroupCount > 0 && */uiSigTblWidth > 0)
    {

        if (m_arrSigMap)
        {
            delete[] m_arrSigMap;
            m_arrSigMap = 0;
        }

        if (getBitOffs(uiSigTblWidth) == 0)
        {
            m_uiSigMapWidth = getByteOffs(uiSigTblWidth);
        }
        else
        {
            m_uiSigMapWidth = getByteOffs(uiSigTblWidth) + 1;
        }
        m_uiSigMapDepth = uiSigGroupCount;

	
        if (m_uiSigMapDepth > 0)
        {
            m_arrSigMap = new char[m_uiSigMapDepth * m_uiSigMapWidth];
            memset(m_arrSigMap, 0, m_uiSigMapDepth * m_uiSigMapWidth);
        }
        else
        {
            m_arrSigMap = 0;
        }

    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (generateSigMap)");
        if (uiSigTblWidth == 0)
        {
            e.setFormattedMessage(e.getFormat(), "Signal table width can't be zero");
        }
        THROW_FORMAT(e);
    }
}

// increase the memory for sigmap by the count of groups.
void CSCRM_SigSiteMapImpl::addGroup(UINT32 uiSigGroupCount)
{
        char *arrSigMap;
        arrSigMap = new char[(m_uiSigMapDepth+uiSigGroupCount) * m_uiSigMapWidth];    
        memset(arrSigMap, 0, (m_uiSigMapDepth+uiSigGroupCount) * m_uiSigMapWidth);
        if (m_arrSigMap)
        {
            memcpy(arrSigMap, m_arrSigMap, m_uiSigMapDepth*m_uiSigMapWidth*sizeof(char));
            delete [] m_arrSigMap;
        }
        m_uiSigMapDepth += uiSigGroupCount;
        m_arrSigMap = arrSigMap;
}

void CSCRM_SigSiteMapImpl::generateSiteMap(UINT32 uiSiteCount, UINT32 uiSiteTblWidth)
{
    if (uiSiteCount > 0 && uiSiteTblWidth > 0)
    {
        if (m_arrSiteMap)
        {
            delete[] m_arrSiteMap;
            m_arrSiteMap = 0;
        }
        m_uiSiteMapWidth = 0;
        m_uiSiteMapDepth = 0;
        if (getBitOffs(uiSiteTblWidth) == 0)
        {
            m_uiSiteMapWidth = getByteOffs(uiSiteTblWidth);
        }
        else
        {
            m_uiSiteMapWidth = getByteOffs(uiSiteTblWidth) + 1;
        }
        m_uiSiteMapDepth = uiSiteCount;
        m_arrSiteMap = new char[m_uiSiteMapDepth * m_uiSiteMapWidth];
        memset(m_arrSiteMap, 0, m_uiSiteMapDepth * m_uiSiteMapWidth);
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (generate)");
        if (uiSiteCount == 0)
        {
            e.setFormattedMessage(e.getFormat(), "Site count can't be zero");
        }
        else
        {
            e.setFormattedMessage(e.getFormat(), "Site table width can't be zero");
        }
        THROW_FORMAT(e);
    }
}

void CSCRM_SigSiteMapImpl::generateJobWideSigMap(UINT32 uiSigGroupCount, UINT32 uiSigTblWidth)
{
    if (/*uiSigGroupCount > 0 && */uiSigTblWidth > 0)
    {
        if (m_arrJobWideSigMap)
        {
            delete[] m_arrJobWideSigMap;
            m_arrJobWideSigMap = 0;
        }
        if (getBitOffs(uiSigTblWidth) == 0)
        {
            m_uiJobWideSigMapWidth = getByteOffs(uiSigTblWidth);
        }
        else
        {
            m_uiJobWideSigMapWidth = getByteOffs(uiSigTblWidth) + 1;
        }
        m_uiJobWideSigMapDepth = uiSigGroupCount;
        if (m_uiJobWideSigMapDepth > 0)
        {
            m_arrJobWideSigMap = new char[m_uiJobWideSigMapDepth * m_uiJobWideSigMapWidth];
            memset(m_arrJobWideSigMap, 0, m_uiJobWideSigMapDepth * m_uiJobWideSigMapWidth);
        }
        else
        {
            m_arrJobWideSigMap = 0;
        }
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (generateJobWideSigMap)");
        if (uiSigTblWidth == 0)
        {
            e.setFormattedMessage(e.getFormat(), "Signal table width can't be zero");
        }
        THROW_FORMAT(e);
    }
}

//##ModelId=3EF8B326027F
void CSCRM_SigSiteMapImpl::getSignalMap(char*& arrSigMap, 
                                        UINT32& uiWidth, UINT32& uiDepth)
{
    uiWidth = m_uiSigMapWidth;
    uiDepth = m_uiSigMapDepth;
    arrSigMap = m_arrSigMap;  
}

//##ModelId=3EF8B326029C
void CSCRM_SigSiteMapImpl::getSiteMap(char*& arrSiteMap, 
                                      UINT32& uiWidth, UINT32& uiDepth)
{
    uiWidth = m_uiSiteMapWidth;
    uiDepth = m_uiSiteMapDepth;
    arrSiteMap = m_arrSiteMap;
}

void CSCRM_SigSiteMapImpl::getJobWideSignalMap(char*& arrSigMap, 
                                               UINT32& uiWidth, UINT32& uiDepth)
{
    uiWidth = m_uiJobWideSigMapWidth;
    uiDepth = m_uiJobWideSigMapDepth;
    arrSigMap = m_arrJobWideSigMap;
}

void CSCRM_SigSiteMapImpl::getChannelMap(char*& arrChanMap, 
                                      UINT32& uiWidth, UINT32& uiDepth)
{
    uiWidth = m_uiChanMapWidth;
    uiDepth = m_uiChanMapDepth;
    arrChanMap = m_arrChanMap;
}

// clear the sigMap bit, so it will be set later when updating a group.
void CSCRM_SigSiteMapImpl::clearSigMapBit(SignalID uiSigGroupID)
{
    if (uiSigGroupID < m_uiSigMapDepth ) {
        csc::UINT32 uitem = uiSigGroupID * m_uiSigMapWidth;
        for (csc::UINT32 i = 0; i < m_uiSigMapWidth; i++) {
            m_arrSigMap[uitem+i] = 0;
        }
    }        
}

//##ModelId=3F171FF001B8
void CSCRM_SigSiteMapImpl::setSigMapBit(SignalID uiSigGroupID, UINT32 uiBit)
{
   if (uiSigGroupID < m_uiSigMapDepth && getByteOffs(uiBit) < m_uiSigMapWidth
//        ((getBitOffs(uiBit) == 0 && getByteOffs(uiBit) < m_uiSigMapWidth) ||
//         (getBitOffs(uiBit) != 0 && getByteOffs(uiBit) + 1 < m_uiSigMapWidth))
        )
    {
        UINT32 uiOffset = getByteOffs(uiBit);
        UINT32 uiMask = (1 << getBitOffs(uiBit));
        m_arrSigMap[uiSigGroupID * m_uiSigMapWidth + uiOffset] |= uiMask;
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (setSigMapBit)");
        if (uiSigGroupID >= m_uiSigMapDepth)
        {
            char buf[256];
            sprintf(buf, "Signal group ID %u is out of bounds (valid values are from %d to %u)", 
                    uiSigGroupID, 0, m_uiSigMapDepth - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        else
        {
            char buf[256];
            sprintf(buf, "Channel number %u is out of bounds (valid values are from %d to %u)", 
                    getByteOffs(uiBit), 0, m_uiSigMapWidth - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        THROW_FORMAT(e);
    }



/*
    if (uiSigGroupID < m_uiSigMapDepth && getByteOffs(uiBit) < m_uiSigMapWidth
//        ((getBitOffs(uiBit) == 0 && getByteOffs(uiBit) < m_uiSigMapWidth) ||
//         (getBitOffs(uiBit) != 0 && getByteOffs(uiBit) + 1 < m_uiSigMapWidth))
       )
    {
        UINT32 uiOffset = getByteOffs(uiBit);
        UINT32 uiMask = (1 << getBitOffs(uiBit));
        m_arrSigMap[uiSigGroupID * m_uiSigMapWidth + uiOffset] |= uiMask;
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (setSigMapBit)");
        if (uiSigGroupID >= m_uiSigMapDepth)
        {
            char buf[256];
            sprintf(buf, "Signal group ID %ld is out of bounds (valid values are from %d to %ld)", 
                uiSigGroupID, 0, m_uiSigMapDepth - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        else
        {
            char buf[256];
            sprintf(buf, "Channel number %ld is out of bounds (valid values are from %d to %ld)", 
                getByteOffs(uiBit), 0, m_uiSigMapWidth - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        THROW_FORMAT(e);
    }
*/
}


//##ModelId=3F171FF001FE
void CSCRM_SigSiteMapImpl::setSiteMapBit(Site uiSite, UINT32 uiBit)
{
   if (uiSite < m_uiSiteMapDepth && getByteOffs(uiBit) < m_uiSiteMapWidth
//        ((getBitOffs(uiBit) == 0 && getByteOffs(uiBit) < m_uiSiteMapWidth) ||
//         (getBitOffs(uiBit) != 0 && getByteOffs(uiBit) + 1 < m_uiSiteMapWidth))
       )
    {
        UINT32 uiOffset = getByteOffs(uiBit);
        UINT32 uiMask = (1 << getBitOffs(uiBit));
        m_arrSiteMap[uiSite * m_uiSiteMapWidth + uiOffset] |= uiMask;
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (setSigMapBit)");
        if (uiSite >= m_uiSiteMapDepth)
        {
            char buf[256];
            sprintf(buf, "Site number %d is out of bounds (valid values are from %d to %d)", 
                uiSite, 0, m_uiSiteMapDepth - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        else
        {
            char buf[256];
            sprintf(buf, "Channel number %d is out of bounds (valid values are from %d to %d)", 
                getByteOffs(uiBit), 0, m_uiSiteMapWidth - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        THROW_FORMAT(e);
    }
}

void CSCRM_SigSiteMapImpl::setJobWideSigMapBit(SignalID uiSigGroupID, UINT32 uiBit)
{
    if (uiSigGroupID < m_uiJobWideSigMapDepth && getByteOffs(uiBit) < m_uiJobWideSigMapWidth
//        ((getBitOffs(uiBit) == 0 && getByteOffs(uiBit) < m_uiJobWideSigMapWidth) ||
//         (getBitOffs(uiBit) != 0 && getByteOffs(uiBit) + 1 < m_uiJobWideSigMapWidth))
       )
    {
        UINT32 uiOffset = getByteOffs(uiBit);
        UINT32 uiMask = (1 << getBitOffs(uiBit));
        m_arrJobWideSigMap[uiSigGroupID * m_uiJobWideSigMapWidth + uiOffset] |= uiMask;
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (setJobWideSigMapBit)");
        if (uiSigGroupID >= m_uiJobWideSigMapDepth)
        {
            char buf[256];
            sprintf(buf, "Signal group ID %u is out of bounds (valid values are from %d to %u)", 
                uiSigGroupID, 0, m_uiJobWideSigMapDepth - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        else
        {
            char buf[256];
            sprintf(buf, "Channel number %u is out of bounds (valid values are from %d to %u)", 
                getByteOffs(uiBit), 0, m_uiJobWideSigMapWidth - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        THROW_FORMAT(e);
    }
}

void CSCRM_SigSiteMapImpl::unsetJobWideSigMapBit(SignalID uiSigGroupID, UINT32 uiBit)
{
    if (uiSigGroupID < m_uiJobWideSigMapDepth && getByteOffs(uiBit) < m_uiJobWideSigMapWidth
//        ((getBitOffs(uiBit) == 0 && getByteOffs(uiBit) < m_uiJobWideSigMapWidth) ||
//         (getBitOffs(uiBit) != 0 && getByteOffs(uiBit) + 1 < m_uiJobWideSigMapWidth))
       )
    {
        UINT32 uiOffset = getByteOffs(uiBit);
        UINT32 uiMask = ~(1 << getBitOffs(uiBit));
        m_arrJobWideSigMap[uiSigGroupID * m_uiJobWideSigMapWidth + uiOffset] &= uiMask;
    }
}

void CSCRM_SigSiteMapImpl::generateSiteReg(UINT32 uiRegCount, UINT32 uiBytesPerReg)
{
    generateReg(uiRegCount, uiBytesPerReg, m_arrSiteMap, m_uiSiteMapWidth, m_uiSiteMapDepth);
}

void CSCRM_SigSiteMapImpl::setSiteRegVal(UINT32 uiReg, UINT32 uiValue)
{
    setRegVal(uiReg, uiValue, m_arrSiteMap, m_uiSiteMapWidth);
}

UINT32 CSCRM_SigSiteMapImpl::getSiteRegVal(csc::UINT32 uiReg)
{
    return getRegVal(uiReg, m_arrSiteMap, m_uiSiteMapWidth);
}

void CSCRM_SigSiteMapImpl::generateChannelReg(UINT32 uiRegCount, UINT32 uiBytesPerReg)
{
    generateReg(uiRegCount, uiBytesPerReg, m_arrChanMap, m_uiChanMapWidth, m_uiChanMapDepth);
}

void CSCRM_SigSiteMapImpl::setChannelRegVal(UINT32 uiReg, UINT32 uiValue)
{
    setRegVal(uiReg, uiValue, m_arrChanMap, m_uiChanMapWidth);
}

UINT32 CSCRM_SigSiteMapImpl::getChannelRegVal(UINT32 uiReg)
{
    return getRegVal(uiReg, m_arrChanMap, m_uiChanMapWidth);
}

void CSCRM_SigSiteMapImpl::generateReg(UINT32 uiRegCount, UINT32 uiBytesPerReg,
                                       char*& arrReg, UINT32& uiRegWidth, UINT32& uiRegDepth)
{
    if (uiRegCount > 0 && uiBytesPerReg > 0 && uiBytesPerReg < 5 && uiBytesPerReg != 3)
    {
        if (arrReg)
        {
            delete[] arrReg;
            arrReg = 0;
        }
        uiRegWidth = uiBytesPerReg;
        uiRegDepth = uiRegCount;
        arrReg = new char[uiRegDepth * uiRegWidth];
        memset(arrReg, 0, uiRegDepth * uiRegWidth);
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (generate)");
        if (uiRegCount == 0)
        {
            e.setFormattedMessage(e.getFormat(), "Site count can't be zero");
        }
        else
        {
            e.setFormattedMessage(e.getFormat(), "Number of bytes per site is invalid");
        }
        THROW_FORMAT(e);
    }
}

void CSCRM_SigSiteMapImpl::setRegVal(UINT32 uiReg, UINT32 uiValue, 
                                     char* arrReg, UINT32 uiRegWidth)
{
    char* pItem = arrReg + (uiReg * uiRegWidth); 
    switch (uiRegWidth)
    {
    case (4):
        *((UINT32*)pItem) = uiValue;
        break;
    case (2):
        *((UINT16*)pItem) = (UINT16)uiValue;
        break;
    case (1):
        *pItem = (char)uiValue;
        break;
    default:
        CSCErrorInvalidParam e("Invalid parameter (generate)");
        e.setFormattedMessage(e.getFormat(), "Number of bytes per site is invalid");
        THROW_FORMAT(e);
    }
}

UINT32 CSCRM_SigSiteMapImpl::getRegVal(UINT32 uiReg, char* arrReg, UINT32 uiRegWidth)
{
    char* pItem = arrReg + (uiReg * uiRegWidth);
    UINT32 uiResult;
    switch (uiRegWidth)
    {
    case (4):
        uiResult = *((UINT32*)pItem);
        break;
    case (2):
        uiResult = (UINT32)*((UINT16*)pItem);
        break;
    case (1):
        uiResult = (UINT32)*pItem;
        break;
    default:
        CSCErrorInvalidParam e("Invalid parameter (generate)");
        e.setFormattedMessage(e.getFormat(), "Number of bytes per site is invalid");
        THROW_FORMAT(e);
    }
    return uiResult;
}



//##ModelId=3F006B6C0059
void CSCRM_SigSiteMapImpl::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_uiSigMapWidth);
        writeStream(stream, m_uiSiteMapWidth);
        writeStream(stream, m_uiChanMapWidth);
        writeStream(stream, m_uiJobWideSigMapWidth);
        writeStream(stream, m_uiSigMapDepth);
        writeStream(stream, m_uiSiteMapDepth);
        writeStream(stream, m_uiChanMapDepth);
        writeStream(stream, m_uiJobWideSigMapDepth);
        if (m_uiSigMapDepth > 0)
        {
            writeStream(stream, m_arrSigMap, m_uiSigMapWidth * m_uiSigMapDepth);
        }

        writeStream(stream, m_arrSiteMap, m_uiSiteMapWidth * m_uiSiteMapDepth);
        if (m_uiChanMapDepth > 0)
        {
            writeStream(stream, m_arrChanMap, m_uiChanMapWidth * m_uiChanMapDepth);
        }
        if (m_uiJobWideSigMapDepth > 0)
        {
            writeStream(stream, m_arrJobWideSigMap, m_uiJobWideSigMapWidth * m_uiJobWideSigMapDepth);
        }
    }
    else
    {
        clear();
        readStream(stream, m_uiSigMapWidth);
        readStream(stream, m_uiSiteMapWidth);
        readStream(stream, m_uiChanMapWidth);
        readStream(stream, m_uiJobWideSigMapWidth);
        readStream(stream, m_uiSigMapDepth);
        readStream(stream, m_uiSiteMapDepth);
        readStream(stream, m_uiChanMapDepth);
        readStream(stream, m_uiJobWideSigMapDepth);
        if (m_uiSigMapDepth > 0)
        {
            m_arrSigMap = new char[m_uiSigMapDepth * m_uiSigMapWidth];
            readStream(stream, m_arrSigMap, m_uiSigMapWidth * m_uiSigMapDepth);
        }
        else
        {
            m_arrSigMap = 0;
        }
        m_arrSiteMap = new char[m_uiSiteMapDepth * m_uiSiteMapWidth];
        readStream(stream, m_arrSiteMap, m_uiSiteMapWidth * m_uiSiteMapDepth);
        if (m_uiChanMapDepth > 0)
        {
            m_arrChanMap = new char[m_uiChanMapDepth * m_uiChanMapWidth];
            readStream(stream, m_arrChanMap, m_uiChanMapWidth * m_uiChanMapDepth);
        }
        else
        {
            m_arrChanMap = 0;
        }
        if (m_uiJobWideSigMapDepth > 0)
        {
            m_arrJobWideSigMap = new char[m_uiJobWideSigMapDepth * m_uiJobWideSigMapWidth];
            readStream(stream, m_arrJobWideSigMap, m_uiJobWideSigMapWidth * m_uiJobWideSigMapDepth);
        }
        else
        {
            m_arrJobWideSigMap = 0;
        }
    }
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCRM_SigSiteMapImpl::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "sigMapWidth", m_uiSigMapWidth);
    XMLSerializer::setAttr(parent, "siteMapWidth", m_uiSiteMapWidth);
    XMLSerializer::setAttr(parent, "chanMapWidth", m_uiChanMapWidth);
    XMLSerializer::setAttr(parent, "jobWideSigMapWidth", m_uiJobWideSigMapWidth);
    XMLSerializer::setAttr(parent, "sigMapDepth", m_uiSigMapDepth);
    XMLSerializer::setAttr(parent, "siteMapDepth", m_uiSiteMapDepth);
    XMLSerializer::setAttr(parent, "chanMapDepth", m_uiChanMapDepth);
    XMLSerializer::setAttr(parent, "jobWideSigMapDepth", m_uiJobWideSigMapDepth);
    if (m_uiSigMapDepth > 0)
    {
        arrayXmlIO<char>::writeValue(doc, parent, "sigMap", m_arrSigMap, m_uiSigMapWidth * m_uiSigMapDepth);
    }
    arrayXmlIO<char>::writeValue(doc, parent, "siteMap", m_arrSiteMap, m_uiSiteMapWidth * m_uiSiteMapDepth);
    if (m_uiChanMapDepth > 0)
    {
        arrayXmlIO<char>::writeValue(doc, parent, "chanMap", m_arrChanMap, m_uiChanMapWidth * m_uiChanMapDepth);
    }
    if (m_uiJobWideSigMapDepth > 0)
    {
        arrayXmlIO<char>::writeValue(doc, parent, "jobWideSigMap", 
            m_arrJobWideSigMap, m_uiJobWideSigMapWidth * m_uiJobWideSigMapDepth);
    }
}

void CSCRM_SigSiteMapImpl::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    XMLSerializer::getAttr(parent, "sigMapWidth", m_uiSigMapWidth);
    XMLSerializer::getAttr(parent, "siteMapWidth", m_uiSiteMapWidth);
    XMLSerializer::getAttr(parent, "chanMapWidth", m_uiChanMapWidth);
    XMLSerializer::getAttr(parent, "jobWideSigMapWidth", m_uiJobWideSigMapWidth);
    XMLSerializer::getAttr(parent, "sigMapDepth", m_uiSigMapDepth);
    XMLSerializer::getAttr(parent, "siteMapDepth", m_uiSiteMapDepth);
    XMLSerializer::getAttr(parent, "chanMapDepth", m_uiChanMapDepth);
    XMLSerializer::getAttr(parent, "jobWideSigMapDepth", m_uiJobWideSigMapDepth);

    if (m_uiSigMapDepth > 0)
    {
        m_arrSigMap = new char[m_uiSigMapDepth * m_uiSigMapWidth];
        arrayXmlIO<char>::readValue(parent, "sigMap", m_arrSigMap);
    }
    else
    {
        m_arrSigMap = 0;
    }
    //m_arrSiteMap = new char[m_uiSiteMapDepth * m_uiSiteMapWidth];
    arrayXmlIO<char>::readValue(parent, "siteMap", m_arrSiteMap);
    if (m_uiChanMapDepth > 0)
    {
        //m_arrChanMap = new char[m_uiChanMapDepth * m_uiChanMapWidth];
        arrayXmlIO<char>::readValue(parent, "chanMap", m_arrChanMap);
    }
    else
    {
        m_arrChanMap = 0;
    }
    if (m_uiJobWideSigMapDepth > 0)
    {
        //m_arrJobWideSigMap = new char[m_uiJobWideSigMapDepth * m_uiJobWideSigMapWidth];
        arrayXmlIO<char>::readValue(parent, "jobWideSigMap", m_arrJobWideSigMap);
    }
    else
    {
        m_arrJobWideSigMap = 0;
    }
}

#endif

void CSCRM_SigSiteMapImpl::print(std::ostream& stream)
{
    stream << "\t\t\tSignalMap {" << endl;
    stream << "\t\t\t\tWidth = \"" << m_uiSigMapWidth << "\";" << endl;
    stream << "\t\t\t\tDepth = \"" << m_uiSigMapDepth << "\";" << endl;
    UINT32 i;
    char buf[32];
    i = 0;
    for (UINT32 y = 0; y < m_uiSigMapDepth; ++y)
    {
        stream << "\t\t\t\t";
        for (UINT32 x = 0; x < m_uiSigMapWidth; ++x)
        {
            sprintf(buf, "%02x ", (unsigned char)m_arrSigMap[i]);
            stream << buf;
            ++i;
        }
        stream << endl;
    }
    stream << "\t\t\t}" << endl;

    stream << "\t\t\tSiteMap {" << endl;
    stream << "\t\t\t\tWidth = \"" << m_uiSiteMapWidth << "\";" << endl;
    stream << "\t\t\t\tDepth = \"" << m_uiSiteMapDepth << "\";" << endl;
    i = 0;
    for (UINT32 y = 0; y < m_uiSiteMapDepth; ++y)
    {
        stream << "\t\t\t\t";
        for (UINT32 x = 0; x < m_uiSiteMapWidth; ++x)
        {
            sprintf(buf, "%02x ", (unsigned char)m_arrSiteMap[i]);
            stream << buf;
            ++i;
        }
        stream << endl;
    }
    stream << "\t\t\t}" << endl;

    stream << "\t\t\tChannelMap {" << endl;
    stream << "\t\t\t\tWidth = \"" << m_uiChanMapWidth << "\";" << endl;
    stream << "\t\t\t\tDepth = \"" << m_uiChanMapDepth << "\";" << endl;
    i = 0;
    for (UINT32 y = 0; y < m_uiChanMapDepth; ++y)
    {
        stream << "\t\t\t\t";
        for (UINT32 x = 0; x < m_uiChanMapWidth; ++x)
        {
            sprintf(buf, "%02x ", (unsigned char)m_arrChanMap[i]);
            stream << buf;
            ++i;
        }
        stream << endl;
    }
    stream << "\t\t\t}" << endl;
    stream << "\t\t\t}" << endl;

    stream << "\t\t\tJobWideSignalMap {" << endl;
    stream << "\t\t\t\tWidth = \"" << m_uiJobWideSigMapWidth << "\";" << endl;
    stream << "\t\t\t\tDepth = \"" << m_uiJobWideSigMapDepth << "\";" << endl;
    i = 0;
    for (UINT32 y = 0; y < m_uiJobWideSigMapDepth; ++y)
    {
        stream << "\t\t\t\t";
        for (UINT32 x = 0; x < m_uiJobWideSigMapWidth; ++x)
        {
            sprintf(buf, "%02x ", (unsigned char)m_arrJobWideSigMap[i]);
            stream << buf;
            ++i;
        }
        stream << endl;
    }
    stream << "\t\t\t}" << endl;
}


