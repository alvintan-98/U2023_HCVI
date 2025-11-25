/////////////////////////////////////////////////////////////////////////////
//@doc CODIndexedCommand
//@module OdIndexedCmd.h | Declaration of the <c CODIndexedCommand> object.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: William Loeb
// <nl>Created: 01/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODINDEXEDCMD_H__
#define __ODINDEXEDCMD_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////

//@type CODIndexMap | A CMap map from components to integer indices.
typedef CMap<CODComponent*,CODComponent*,int,int> CODIndexMap;

/////////////////////////////////////////////////////////////////////////////
// CODIndexedCommand

//@class A command object which must save an index value for components.
//@base public | CODCommand
class CODIndexedCommand : public CODCommand
{
public:
	//@cmember
	/* Constructor. */
	CODIndexedCommand(CODModel* pModel);
	//@cmember
	/* Destructor. */
	virtual ~CODIndexedCommand();

// Attributes
protected:
	//@cmember
	/* A map of indices for components. */
	CODIndexMap m_mapIndices;

public:
	//@cmember
	/* Removes all entries from the map of indices. */
	void ClearIndices();
	//@cmember
	/* Gets the index associated with a component. */
	BOOL GetIndex(CODComponent* pComp, int& nIndex) const;
	//@cmember
	/* Saves an index value for a component. */
	void SetIndex(CODComponent* pComp, int nIndex);
	//@cmember
	/* Gets index from the model for each component in the set 
	   and updates the map appropriately.*/
	void UpdateIndices(CODComponentSet* pCompSet);
};

/////////////////////////////////////////////////////////////////////////////
// CODIndexedCommand inline methods

//@mfunc Removes all index entries.
//@rdesc void
inline void CODIndexedCommand::ClearIndices()
{
	m_mapIndices.RemoveAll();
}

//@mfunc Gets the index associated with a component.
//@rdesc TRUE if an index was found for the component.
//@parm A pointer to the component whose index we are looking for.
//@parm A reference to place the index in.
inline BOOL CODIndexedCommand::GetIndex(CODComponent* pComp, int& nIndex) const
{
	return m_mapIndices.Lookup(pComp, nIndex);
}

//@mfunc Sets the index assocatied with a component.
//@rdesc void
//@parm A pointer to the component whose index is being set.
//@parm The index to set for the component.
inline void CODIndexedCommand::SetIndex(CODComponent* pComp, int nIndex)
{
	m_mapIndices.SetAt(pComp, nIndex);
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODINDEXEDCMD_H__

/////////////////////////////////////////////////////////////////////////////
