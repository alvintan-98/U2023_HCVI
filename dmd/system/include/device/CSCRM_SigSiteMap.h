#ifndef CSCRM_SIGSITEMAP_H_HEADER_INCLUDED
#define CSCRM_SIGSITEMAP_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_SigSiteMap.h $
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

//##ModelId=3EF8B3240127
//##Documentation
//## Signal/Site tables.
class CSCRM_SigSiteMap
{
public:
    virtual ~CSCRM_SigSiteMap() {}

    //##ModelId=3EF8B32601C0
    //##Documentation
    //## Returns Signal Map, table width in bytes and table depth.
    virtual void getSignalMap(char*& arrSigMap, csc::UINT32& uiWidth, csc::UINT32& uiDepth) = 0;

    //##ModelId=3EF8B32601CB
    //##Documentation
    //## Returns Site Map, table width in bytes and table depth.
    virtual void getSiteMap(char*& arrSiteMap, csc::UINT32& uiWidth, csc::UINT32& uiDepth) = 0;

    //##Documentation
    //## Returns Job Wide Signal Map, table width in bytes and table depth.
    virtual void getJobWideSignalMap(char*& arrJobWideSigMap, csc::UINT32& uiWidth, csc::UINT32& uiDepth) = 0;

    //##Documentation
    //## Returns Channel Map, table width in bytes and table depth.
    virtual void getChannelMap(char*& arrChanMap, csc::UINT32& uiWidth, csc::UINT32& uiDepth) = 0;

    //##Documentation
    //## Generates Signal Map.
    virtual void generateSigMap(csc::UINT32 uiSigGroupCount, csc::UINT32 uiSigTblWidth) = 0;

    //##Documentation
    //## Generates Site Map.
    virtual void generateSiteMap(csc::UINT32 uiSiteCount, csc::UINT32 uiSiteTblWidth) = 0;

    //##Documentation
    //## Generates Job Wide Signal Map.
    virtual void generateJobWideSigMap(csc::UINT32 uiSigGroupCount, csc::UINT32 uiSigTblWidth) = 0;

    //##Documentation
    //## Sets bit in Signal Map.
    virtual void setSigMapBit(csc::SignalID uiSigGroupID, csc::UINT32 uiBit) = 0;

    //##Documentation
    //## Sets bit in Site Map.
    virtual void setSiteMapBit(csc::Site uiSite, csc::UINT32 uiBit) = 0;

    //##Documentation
    //## Sets bit in Job Wide Signal Map.
    virtual void setJobWideSigMapBit(csc::SignalID uiSigGroupID, csc::UINT32 uiBit) = 0;

    //## Unsets bit in Job Wide Signal Map.
    virtual void unsetJobWideSigMapBit(csc::SignalID uiSigGroupID, csc::UINT32 uiBit) = 0;

    //##Documentation
    //## Generates Site Register. uiBytesPerReg should be 1,2 or 4.
    virtual void generateSiteReg(csc::UINT32 uiRegCount, csc::UINT32 uiBytesPerReg) = 0;

    //##Documentation
    //## Sets value in Site Register.
    virtual void setSiteRegVal(csc::UINT32 uiReg, csc::UINT32 uiValue) = 0;

    //##Documentation
    //## Returns value in Site Register.
    virtual csc::UINT32 getSiteRegVal(csc::UINT32 uiReg) = 0;

    //##Documentation
    //## Generates Channel Register. uiBytesPerReg should be 1,2 or 4.
    virtual void generateChannelReg(csc::UINT32 uiRegCount, csc::UINT32 uiBytesPerReg) = 0;

    //##Documentation
    //## Sets value in Channel Register.
    virtual void setChannelRegVal(csc::UINT32 uiReg, csc::UINT32 uiValue) = 0;

    //##Documentation
    //## Returns value in Channel Register.
    virtual csc::UINT32 getChannelRegVal(csc::UINT32 uiReg) = 0;

    // increment the sigmap size by count.
    virtual void addGroup(csc::UINT32 count) = 0;

    virtual void clearSigMapBit(csc::SignalID groupID) = 0;

		virtual csc::UINT32 getSigMapSize() = 0;

    //##ModelId=3F006B6B03E6
    //##Documentation
    //## Serializes the object into a stream.
    //virtual void serialize(std::iostream& stream, bool bSave, void* pParam) = 0;

    //##Documentation
    //## Serializes the object into XML document.
    //virtual void marshal(DOMDocument* doc, DOMElement* parent, void* pParam) = 0;

    //##Documentation
    //## Serializes the object from XML document.
    //virtual void unmarshal(DOMElement* parent, float fileVer, void* pParam) = 0;
};

#endif    /*    CSCRM_SIGSITEMAP_H_HEADER_INCLUDED    */

