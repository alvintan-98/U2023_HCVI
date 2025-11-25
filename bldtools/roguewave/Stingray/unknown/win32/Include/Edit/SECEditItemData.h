/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef __SECEDITITEMDATA_H__
#define __SECEDITITEMDATA_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// SECEditItemData.h: interface for the SECEditItemData class.
//
//////////////////////////////////////////////////////////////////////

/////////////////////////////
// AutoDuck tag block block for SECEditItemData  

//@doc SECEditItemData
//@mdata SEC_DWORD  | SECEditItemData | m_dwItemData | Platform specific user assignable data. 
// m_dwItemData is 32 bits on Win32 and 64-bits on the Win64 platform.
//@devnote Care should be taken if assigning pointer
// information to this value.  If the <c SECEditItemData> object is destroyed,
// there is no callback operation performed to notify the user that the pointer
// may be orphaned.
//@xref <c SECEditItemData>

//@doc SECEditItemData
//@mdata SECBitArray  | SECEditItemData | m_FlagDataArray | 
// A 32-bit bit array containing text line state information (breakpoint, 
// bookmark, and internal state information).  Bits 
// 0 through 15 can be used assigned by the user; bits 16 through 31 are 
// reserved for use by the Objective Edit framework.  For example,
//<nl>#define ID_SECEDIT_ITEMDATA_BREAKPOINT      16
//<nl>#define ID_SECEDIT_ITEMDATA_BOOKMARK        17
//<nl>#define ID_SECEDIT_ITEMDATA_LINE_MODIFIED   18
//@xref <c SECEditItemData>


// adinsert AutoDuck insertion point for SECEditItemData  
//@doc SECEditItemData  
//@class SECEditItemData represents the per line data in a text document.  Each line of
// text has a SECEditItemData object associated with it.  The user can store any 32/64-bit value,  
// depending on Win32 or Win64, in the public m_dwItemData.  In addition, there is a 
// 32-bit bit array, of which bits 0 through 15 can be used to hold user defined flags.
//
// In class SECEdit, objects of this type are contained in an array of pointers, and 
// also a map:
//
// CTypedPtrArray\<CPtrArray, SECEditItemData*\> m_ItemDataArray; <nl>
// CTypedPtrMap\<CMapPtrToPtr, SECEditItemData*, void*\> m_ItemDataMap;
//
// The array is for quick access to the data for a specific line, and the map is for
// quick iterating through only those lines that have an SECItemData allocated.
//
// The SECEdit class has a number of method for getting and setting for getting and 
// setting a bit flag or the user data for a line:  
//
// SECEdit::<mf SECEdit::SetItemDataFlag>,
// SECEdit::<mf SECEdit::GetItemDataFlag>,
// SECEdit::<mf SECEdit::SetItemData>, and
// SECEdit::<mf SECEdit::GetItemData>
//
// as well as for walking through all lines with a particular bit index set:
//
// SECEdit::<mf SECEdit::DeleteAllItemDataFlag>,
// SECEdit::<mf SECEdit::ToggleItemDataFlag>,
// SECEdit::<mf SECEdit::GetNextFlag>, and 
// SECEdit::<mf SECEdit::CountItemDataFlag>
//@xref <c SECEdit>
class SECEditItemData  
{
public:

//@access Construction

	//@cmember
	/* Constructor. */
	SECEditItemData();

	virtual ~SECEditItemData();

//@access Attributes

	//@cmember
	/* Tests a SECEditItemData object for the empty condition. */
	BOOL IsEmpty() const;

	//@cmember
	/* Sets or clears an indexed bit flag. */
	void SetFlag(unsigned int nFlag, BOOL bSet);

	//@cmember
	/* Retrieves the state of an indexed bit flag. */
	BOOL GetFlag(unsigned int nFlag) const;

//@access Public data members

	// Stores the User Item Data
	//@cmember
	/* User data (32/64-bit). */
	SEC_DWORD m_dwItemData;


//@access Protected data members
protected:

	//@cmember
	/* A bit array containing text line state information. */
	SECBitArray<32, DWORD> m_FlagDataArray;
};

/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITITEMDATA_H__
