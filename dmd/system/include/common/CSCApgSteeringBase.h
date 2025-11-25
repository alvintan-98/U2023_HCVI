#ifndef CSCAPGSTEERINGBASE_H_HEADER_INCLUDED
#define CSCAPGSTEERINGBASE_H_HEADER_INCLUDED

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
//  $Workfile:   CSCApgSteeringBase.h $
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
//  Description:    APGSteering data
//
//--------------------------------------------------------------

#ifdef WIN32
#pragma warning(disable:4786)
#endif  //  WIN32

#include <string>                            //    STL string class
#include <vector>                            //    STL vector class
#include "CSCApgResLinkBase.h"

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
#endif


//##Documentation
//## APGSteering data.
class CSCApgSteeringBase
{
  public:
    //##Documentation
    //## Constructor.
   CSCApgSteeringBase();

    //##Documentation
    //## Copy constructor.
   CSCApgSteeringBase(CSCApgSteeringBase* pObj);

    //##Documentation
    //## Destructor.
   virtual ~CSCApgSteeringBase();

    //##Documentation
    //## Sets APG steering name.
   void setName(const std::string& sName)
        { m_sName = sName; }

    //##Documentation
    //## Returns APG steering name.
   const std::string getName() const
        { return m_sName; }

    //##Documentation
    //## Adds signal-APG resource link.
   void addResLink(CSCApgResLinkBase* pLink)
        { m_listResLink.push_back(pLink); }

    //##Documentation
    //## Returns number of signal-APG resource links.
   csc::UINT32 getResLinkCount()
        { return static_cast<csc::UINT32>(m_listResLink.size()); }

    //##Documentation
    //## Returns list of signal-APG resource links.
   std::vector<CSCApgResLinkBase*>* getResLinks()
        { return &m_listResLink; }

   const std::vector<CSCApgResLinkBase*>&getResLink() const {
      return m_listResLink;
   }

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
    //## Clears contents of the object.
    void clear();

    //##Documentation
    //## APG steering name.
    std::string m_sName;

    //##Documentation
    //## List of signal-APG resource links.
    std::vector<CSCApgResLinkBase*> m_listResLink;
};

#endif /* CSCAPGSTEERINGBASE_H_HEADER_INCLUDED */

