#ifndef CSCPT_OMNIID_H_HEADER_INCLUDED
#define CSCPT_OMNIID_H_HEADER_INCLUDED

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
//  $Workfile:   CSCPT_OmniID.h $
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
//  Description:    Structure representing DPIN96 Omni identificator.
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
	#include "XMLSerializer.h"
#endif

#include "fbigstream.h"
#include "idTranslations.h"

//##Documentation
//## Structure representing DPIN96 Omni identificator.
class CSCPT_OmniID
{
public:
    //##Documentation
    //## Constructor.
    CSCPT_OmniID()
        { m_resID = 0; m_uiOmni = 0; }

    //##Documentation
    //## Constructor.
    CSCPT_OmniID(csc::ResID resID, csc::UINT32 uiOmni)
        { m_resID = resID; m_uiOmni = uiOmni; }
    
    //##Documentation
    //## Destructor.
    virtual ~CSCPT_OmniID() {}
    
	//##Documentation
	//## Sets resource ID.
	void setResID(csc::ResID resID)
        { m_resID = resID; }

	//##Documentation
	//## Returns resource ID.
	csc::ResID getResID() const 
        { return m_resID; }

	//##Documentation
	//## Sets OMNI number.
	void setOmni(csc::UINT32 uiOmni)
        { m_uiOmni = uiOmni; }

	//##Documentation
	//## Sets OMNI number.
	csc::UINT32 getOmni() const 
        { return m_uiOmni; }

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

    //##Documentation
    //## Comparison operator.
	bool operator()(const CSCPT_OmniID& id1, const CSCPT_OmniID& id2) const
	{
        csc::ResID resID1 = maskBoardNoInResID(id1.m_resID);
        csc::ResID resID2 = maskBoardNoInResID(id2.m_resID);
		if (resID1 == resID2)
		{
			return (id1.m_uiOmni < id2.m_uiOmni);
		}
		return (resID1 < resID2);
	}

protected:
    //##Documentation
    //## Clear the content.
    void clear()
        { m_resID = 0; m_uiOmni = 0; }

	//##Documentation
	//## Resource ID.
	csc::ResID m_resID;

	//##Documentation
	//## OMNI number.
	csc::UINT32 m_uiOmni;
};

#endif /* CSCPT_OMNIID_H_HEADER_INCLUDED */

