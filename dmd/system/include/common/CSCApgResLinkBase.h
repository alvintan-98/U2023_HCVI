#ifndef CSCAPGRESLINKBASE_H_HEADER_INCLUDED
#define CSCAPGRESLINKBASE_H_HEADER_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  08/04/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCApgResLinkBase.h $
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
//  Description:    Signal to APG resource assocuation
//
//--------------------------------------------------------------

#ifdef WIN32
#pragma warning(disable:4786)
#endif  //  WIN32

#include <string>                            //    STL string class
#include <vector>                            //    STL vector class
//#include "cscmndef.h"                        //    csc namespace header
#include "CSCBasicTypes.h"

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
#include "XMLSerializer.h"
#endif

#include "CscDmdApi.h"
#include "fbigstream.h"

//##Documentation
//## Signal to APG resource assocuation.
class CSCApgResLinkBase
{
  public:
    //##Documentation
    //## Constructor.
   CSCApgResLinkBase();

    //##Documentation
    //## Copy constructor.
   CSCApgResLinkBase(CSCApgResLinkBase* pObj);

    //##Documentation
    //## Destructor.
   virtual ~CSCApgResLinkBase();

    //##Documentation
    //## Sets signal name.
   void setSignalName(const std::string& sName)
        { m_sSignalName = sName; }

    //##Documentation
    //## Returns signal name.
   std::string getSignalName() const;

    //##Documentation
    //## Sets signal ID. The value is valid only after linkage, otherwise it's 0.
   void setSignalID(csc::SignalID sigID)
        { m_sigID = sigID; }

    //##Documentation
    //## Returns signal ID. The value is valid only after linkage, otherwise it's 0.
   csc::SignalID getSignalID()
        { return m_sigID; }

    //##Documentation
    //## Sets signal main type.
   void setMainType(CSC::DMD::CSCAPGSignalType mainType)
        { m_mainType = mainType; }

    //##Documentation
    //## Returns signal main type.
   const CSC::DMD::CSCAPGSignalType getMainType() const
        { return m_mainType; }

    //##Documentation
    //## Sets signal alternative type.
   void setAltType(CSC::DMD::CSCAPGSignalType altType)
        { m_altType = altType; }

    //##Documentation
    //## Returns signal alternative type.
   CSC::DMD::CSCAPGSignalType getAltType() const
        { return m_altType; }

    //##Documentation
    //## Returns res value from string
   static const CSC::DMD::CSCAPGResourceID getResValue(const std::string& resStr);

    //##Documentation
    //## Returns APG main resource.
   const CSC::DMD::CSCAPGResourceID getMainRes() const
        { return m_mainRes; }

    //##Documentation
    //## Returns APG alternative resource.
   const CSC::DMD::CSCAPGResourceID getAltRes() const
        { return m_altRes; }


    //##Documentation
    //## Serializes the object into a stream.
   virtual void serialize(fbigstream& stream, bool bSave, void* pParam);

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

  protected:

    //##Documentation
    //## Signal name.
   std::string m_sSignalName;

    //##Documentation
    //## Signal ID. The value is valid only after linkage, otherwise it's 0.
   csc::SignalID m_sigID;

    //##Documentation
    //## Signal main type.
   CSC::DMD::CSCAPGSignalType m_mainType;

    //##Documentation
    //## Signal alternative type.
   CSC::DMD::CSCAPGSignalType m_altType;

    //##Documentation
    //## APG main resource name, holds a value from enum CSC::DMD::CSCAPGResourceID.
   CSC::DMD::CSCAPGResourceID m_mainRes;

    //##Documentation
    //## APG alternative resource name, holds a value from enum CSC::DMD::CSCAPGResourceID.
   CSC::DMD::CSCAPGResourceID m_altRes;
};

#endif /* CSCAPGRESLINKBASE_H_HEADER_INCLUDED */
