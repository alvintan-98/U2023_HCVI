/////////////////////////////////////////////////////////////////////////////
//@doc CODAlignCommand
//@module OdAlignCmd.h | Declaration of the <c CODAlignCommand> object.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Matthew Mead
// <nl>Created: 01/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODALIGNCMD_H__
#define __ODALIGNCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#include "Views\OdAll.h"

/////////////////////////////////////////////////////////////////////////////
// CODAlignCommand

//@class Aligns components relative to an anchor component (the last component
//        in the set.
//@base public | CODMacroCommand
class CODAlignCommand : public CODMacroCommand
{
	MVC_DECLARE_COMMAND()

public:
	//@cmember
	/* Constructor. */
	CODAlignCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODAlignCommand();

// Attributes
protected:

	//@cmember
	/* The alignment type used to reposition components. */
	OD_ALIGNMENT m_nAlignment;

// Accessors
public:
	//@cmember
	/* Gets the alignment type. */
	void GetAlignment(OD_ALIGNMENT& nAlignment) const;
	//@cmember
	/* Sets the alignment type. */
	void SetAlignment(OD_ALIGNMENT nAlignment);

// Operations
public:
	//@cmember
	/* Adds a component to the list of affected components. */
	virtual void AddComponent(CODComponent* pComp);
	//@cmember
	/* Adds multiple components to the list of affected components. */
	virtual void AddComponents(CODComponentSet* pCompSet);
	//@cmember
	/* Removes a component to the list of affected components. */
	virtual void RemoveComponent(CODComponent* pComp);
	//@cmember
	/* Removes all of the components of affected components. */
	virtual void RemoveAllComponents();

	//@cmember
	/* Align the components, updating the position of the any affected links. */        
	virtual BOOL Execute();

	//@cmember
	/* Print information on the command for logging purposes. */
	virtual void Sprint(CString& strCmd);
};

///////////////////////////////////////////////////////////////////////////
// CODAlignCommand inline methods

//@mfunc Gets the alignment type used to reposition the components.
//@rdesc void
//@parm The alignment type.  Can be any one of the following values:
//@flag OD_ALIGN_TOP       | Align the tops of components.
//@flag OD_ALIGN_MIDDLE    | Align the middles of components.
//@flag OD_ALIGN_BOTTOM    | Align the bottoms of components.
//@flag OD_ALIGN_LEFT      | Align the left sides of components.
//@flag OD_ALIGN_CENTER    | Align the centers of components.
//@flag OD_ALIGN_RIGHT     | Align the right sides of components.

inline void CODAlignCommand::GetAlignment(OD_ALIGNMENT& nAlignment) const
{
	nAlignment = m_nAlignment;
}

//@mfunc Sets the alignment type used to reposition the components.
//@rdesc void
//@parm The alignment type.  Can be any one of the following values:
//@flag OD_ALIGN_TOP       | Align the tops of components.
//@flag OD_ALIGN_MIDDLE    | Align the middles of components.
//@flag OD_ALIGN_BOTTOM    | Align the bottoms of components.
//@flag OD_ALIGN_LEFT      | Align the left sides of components.
//@flag OD_ALIGN_CENTER    | Align the centers of components.
//@flag OD_ALIGN_RIGHT     | Align the right sides of components.
inline void CODAlignCommand::SetAlignment(OD_ALIGNMENT nAlignment)
{
	m_nAlignment = nAlignment;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODALIGNCMD_H__

/////////////////////////////////////////////////////////////////////////////
