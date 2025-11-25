/*
 *  Copyright © Northwoods Software Corporation, 1995-2002. All Rights
 *  Reserved.
 *
 *  Restricted Rights: Use, duplication, or disclosure by the U.S.
 *  Government is subject to restrictions as set forth in subparagraph
 *  (c) (1) (ii) of DFARS 252.227-7013, or in FAR 52.227-19, or in FAR
 *  52.227-14 Alt. III, as applicable.
 *
 *  This software is proprietary to and embodies the confidential
 *  technology of Northwoods Software Corporation. Possession, use, or
 *  copying of this software and media is authorized only pursuant to a
 *  valid written license from Northwoods or an authorized sublicensor.
 */

// golinklabel.h : interface of the CGoLabeledLink class

#ifndef _GOLABELLINK_H_
#define _GOLABELLINK_H_

#include "godll.h"
#include "goobject.h" 
#include "gostroke.h"
#include "golink.h"
#include "gotext.h"

class CStroke;
class CGoPort;
class CGoLinkText;

/////////////////////////////////////////////////////////////////////////////
// class CGoLabeledLink
//

//:a CGoLink with support for 1 or more labels.
//
//<p>This class, as is, supports 1 label, centered over the link.  It is structured to support 
//multiple labels, but you must derive your own class and override LayoutLabel() to handle the
// positioning of the additional labels.

class CLASS_DECL_GODLL CGoLabeledLink : public CGoLink
{
public:
    CGoLabeledLink();
    DECLARE_SERIAL_EXTDLL(CGoLabeledLink)
    //:Null Constructor
    CGoLabeledLink(CGoPort* pFrom, CGoPort* pTo);
    //:Constructor with From, To ports
    CGoLabeledLink(CGoPort* pFrom, CGoPort* pTo, const CString& sLabel);
    //:Constructor with From, To ports and a label.
	CGoLabeledLink(CGoPort* pFrom, CGoPort* pTo, const CString& sLabelfrom, const CString& sLabelto);
    //:Constructor with From, To ports and a label on each end
    //Note: the positioning logic in LayoutLabel doesn't support this condifuration.

    virtual ~CGoLabeledLink();
    //:Destructor
    virtual void SetDocument(CGoDocument* pDocument);
    //:override to handle labels when added to document

	void AutoStroke();
    //:override to define the path the link

	virtual CGoLinkText* CreateLabel(const CString& sLabel, BOOL isEditable=FALSE);
    //:create a label
	virtual void AddLabel(CGoLinkText* pLabel);
    //:add a label to the link
	virtual void RemoveLabel(CGoLinkText* pLabel);
    //:remove a label from the link
    long    LabelCount() {return m_oblistLabels.GetCount();}
    //:the number of labels attached to this link
	virtual void OnLabelEdited(CGoLinkText* pLabel, CGoView* pView);
    //:called when a label is editted

    CObList* GetLabels() {return &m_oblistLabels;}
    //:returns the CObList of labels

public:

/* Implementation */

	void LayoutLabels();
    //:Internal method - Called to step through LayoutLabel for each label.
	virtual void LayoutLabel(CGoLinkText* pLabel, int nCur, int nCount);
    //:overridable that is called when it is time to position a label

private:
    CObList			m_oblistLabels;      // list of associated Labels
    
public:
    virtual void Serialize(CArchive& ar);
    //:Serialization support
};

class CGoLinkText : public CGoText
{
    DECLARE_SERIAL_EXTDLL(CGoLinkText)
public:
    CGoLinkText();
    CGoLinkText(CPoint location, CSize size, LPCTSTR pString, 
            LPCTSTR pFaceName = CGoText::DefaultFaceName,
            int nWeight = FW_NORMAL, BOOL bUnderline = FALSE, 
            BOOL bItalic = FALSE, int nAlignment = TextTopLeft, 
            BOOL bMultiLine = FALSE, BOOL bEditable = FALSE);
    virtual ~CGoLinkText();
    virtual CGoObject* RedirectSelection();
	virtual void SetUpdateNeeded(BOOL bFlag);
	virtual void DoEndEdit(CGoView* pView);
	void	SetPartner(CGoObject* pObject);        

protected:
    //virtual CGoObject* Copy() const;
	CGoObject*	m_pPartner;

// Helper functions
protected:

public:
    virtual void Serialize(CArchive& ar);
};

/////////////////////////////////////////////////////////////////////////// 

#endif //  _GOLABELLINK_H_
