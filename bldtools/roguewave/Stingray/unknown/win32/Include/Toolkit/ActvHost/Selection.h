///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//

#ifndef __CSELECTION_H_
#define __CSELECTION_H_

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

class SECACtrlItem;

class SECASelection
{
public:
	  SECASelection();

	  //methods
	  int  AddItem(SECACtrlItem *pItem);
	  BOOL RemoveItem(SECACtrlItem *pItem);
	  void Toggle (SECACtrlItem *pItem);
	  void Clear();
	  void SetMainItem(SECACtrlItem *pNewMainItem);
	  void SetAt(int index, SECACtrlItem *pItem);

	  //operations
	  int  GetCount();
  	  SECACtrlItem *operator[](int nIndex);
	  BOOL HasItem(SECACtrlItem *pItem);
	  SECACtrlItem *GetMainItem(); //main item in multi-select, NULL count=0

protected:
	  CArray < SECACtrlItem*, SECACtrlItem* >  m_Items;
	  SECACtrlItem *m_pMainItem;
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __CSELECTION_H_
