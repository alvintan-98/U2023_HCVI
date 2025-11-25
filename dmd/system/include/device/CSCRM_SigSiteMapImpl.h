#ifndef CSCRM_SIGSITEMAPIMPL_H_HEADER_INCLUDED
#define CSCRM_SIGSITEMAPIMPL_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_SigSiteMapImpl.h $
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

#include "CSCBasicTypes.h"
#include "CSCRM_SigSiteMap.h"                //    CSCRM_SigSiteMap class
#include "CException.h"                      //    CSCException class

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
	#include "XMLSerializer.h"
#endif

//##ModelId=3EF8B3240145
//##Documentation
//## Signal/Site tables.
class CSCRM_SigSiteMapImpl : public CSCRM_SigSiteMap
{
public:
    //##ModelId=3EF8B3260256
    //##Documentation
    //## Constructor.
    CSCRM_SigSiteMapImpl();

    //##ModelId=3EF8B3260257
    //##Documentation
    //## Destructor.
    virtual ~CSCRM_SigSiteMapImpl();

    //##ModelId=3EF8B3260261
    //##Documentation
    //## Clear the content.
    void clear();

    //##ModelId=3EF8B3260262
    //##Documentation
    //## Generates Signal Map.
    //## uiSigTblWidth - number of bits in each row of the table.
    virtual void generateSigMap(csc::UINT32 uiSigGroupCount, csc::UINT32 uiSigTblWidth);

    //##Documentation
    //## Generates Site Map.
    //## uiSiteTblWidth - number of bits in each row of the table.
    virtual void generateSiteMap(csc::UINT32 uiSiteCount, csc::UINT32 uiSiteTblWidth);

    //##Documentation
    //## Generates Job Wide Signal Map.
    virtual void generateJobWideSigMap(csc::UINT32 uiSigGroupCount, csc::UINT32 uiSigTblWidth);

    //##ModelId=3EF8B326027F
    //##Documentation
    //## Returns Signal Map, table width in bytes and table depth.
    virtual void getSignalMap(char*& arrSigMap, csc::UINT32& uiWidth, csc::UINT32& uiDepth);


    //##ModelId=3EF8B326029C
    //##Documentation
    //## Returns Site Map, table width in bytes and table depth.
    virtual void getSiteMap(char*& arrSiteMap, csc::UINT32& uiWidth, csc::UINT32& uiDepth);

    //##Documentation
    //## Returns Job Wide Signal Map, table width in bytes and table depth.
    virtual void getJobWideSignalMap(char*& arrJobWideSigMap, csc::UINT32& uiWidth, csc::UINT32& uiDepth);

    //##Documentation
    //## Returns Channel Map, table width in bytes and table depth.
    virtual void getChannelMap(char*& arrChanMap, csc::UINT32& uiWidth, csc::UINT32& uiDepth);

    //##ModelId=3F171FF001B8
    //##Documentation
    //## Sets bit in Signal Map.
    virtual void setSigMapBit(csc::SignalID uiSigGroupID, csc::UINT32 uiBit);

   //##ModelId=3F171FF001FE
    //##Documentation
    //## Sets bit in Site Map.
    virtual void setSiteMapBit(csc::Site uiSite, csc::UINT32 uiBit);

    //##Documentation
    //## Sets bit in Job Wide Signal Map.
    virtual void setJobWideSigMapBit(csc::SignalID uiSigGroupID, csc::UINT32 uiBit);

    //## Unsets bit in Job Wide Signal Map.
    virtual void unsetJobWideSigMapBit(csc::SignalID uiSigGroupID, csc::UINT32 uiBit);

    //##Documentation
    //## Generates Site Register. uiBytesPerReg should be 1,2 or 4.
    virtual void generateSiteReg(csc::UINT32 uiRegCount, csc::UINT32 uiBytesPerReg);

    //##Documentation
    //## Sets value in Site Register.
    virtual void setSiteRegVal(csc::UINT32 uiReg, csc::UINT32 uiValue);

    //##Documentation
    //## Returns value in Site Register.
    virtual csc::UINT32 getSiteRegVal(csc::UINT32 uiReg);

    //##Documentation
    //## Generates Channel Register. uiBytesPerReg should be 1,2 or 4.
    virtual void generateChannelReg(csc::UINT32 uiRegCount, csc::UINT32 uiBytesPerReg);

    //##Documentation
    //## Sets value in Channel Register.
    virtual void setChannelRegVal(csc::UINT32 uiReg, csc::UINT32 uiValue);

    //##Documentation
    //## Returns value in Channel Register.
    virtual csc::UINT32 getChannelRegVal(csc::UINT32 uiReg);

    virtual void addGroup(csc::UINT32 count);

		virtual csc::UINT32 getSigMapSize() { return m_uiSigMapDepth; }

/*
    //##ModelId=3EF8B32602B0
    //##Documentation
    //## Sets bits in Signal and Site maps.
    void setTableInfo(csc::SignalID uiSigGroupID, csc::Site uiSite, csc::Channel uiChannel);
*/
    //##ModelId=3F006B6C0059
    //##Documentation
    //## Serializes the object into a stream.
    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

    void updateSigMap(csc::UINT32 uiSigGroupCount);
    void clearSigMapBit(csc::SignalID uiSigGroupID);

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

    //##Documentation
    //## Serializes the object into XML document.
    virtual void marshal(DOMDocument* doc, DOMElement* parent, void* pParam);

    //##Documentation
    //## Serializes the object from XML document.
    virtual void unmarshal(DOMElement* parent, float fileVer, void* pParam);
	
#endif

    //##Documentation
    //## Prints the contents of the object into a stream.
    virtual void print(std::ostream& stream);

private:
    //##Documentation
    //## Generate a register.
    void generateReg(csc::UINT32 uiRegCount, csc::UINT32 uiBytesPerReg,
                     char*& arrReg, csc::UINT32& uiRegWidth, csc::UINT32& uiRegDepth);

    //##Documentation
    //## Set value in a register.
    void setRegVal(csc::UINT32 uiReg, csc::UINT32 uiValue, char* arrReg, csc::UINT32 uiRegWidth);

    //##Documentation
    //## Get value from a register.
    csc::UINT32 getRegVal(csc::UINT32 uiReg, char* arrReg, csc::UINT32 uiRegWidth);

   //##ModelId=3F4A8365000D
    //##Documentation
    //## Width of the Signal Map table in bytes.
    csc::UINT32 m_uiSigMapWidth;

   //##ModelId=3F4A8365002B
    //##Documentation
    //## Width of the Site Map table in bytes.
    csc::UINT32 m_uiSiteMapWidth;

    //##Documentation
    //## Width of the Channel Map table in bytes.
    csc::UINT32 m_uiChanMapWidth;

    //##Documentation
    //## Width of the Job Wide Signal Map table in bytes.
    csc::UINT32 m_uiJobWideSigMapWidth;

   //##ModelId=3F4A83650053
    //##Documentation
    //## Signal Map depth.
    csc::UINT32 m_uiSigMapDepth;

   //##ModelId=3F4A83650071
    //##Documentation
    //## Site Map depth.
    csc::UINT32 m_uiSiteMapDepth;

    //##Documentation
    //## Channel Map depth.
    csc::UINT32 m_uiChanMapDepth;

    //##Documentation
    //## Job Wide Signal Map depth.
    csc::UINT32 m_uiJobWideSigMapDepth;

    //##ModelId=3EF8B3260238
    //##Documentation
    //## Signal Map.
    char*   m_arrSigMap;

    //##ModelId=3EF8B3260242
    //##Documentation
    //## Site map.
    char*   m_arrSiteMap;

    //##Documentation
    //## Channel map.
    char*   m_arrChanMap;

    //##Documentation
    //## Job Wide Signal Map.
    char*   m_arrJobWideSigMap;
};

#endif    /*    CSCRM_SIGSITEMAPIMPL_H_HEADER_INCLUDED    */

