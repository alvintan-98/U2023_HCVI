#ifndef _OD_FRAMEBUTTON_H_
#define _OD_FRAMEBUTTON_H_


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Foundation\Properties\PropIface.h"
#include "Views\OdPropDefs.h"
#include "Views\OdColorPopDlg.h"
#include "Views\OdPropListBox.h"

/////////////////////////////////////////////////////////////////////////////
// CODFrameButton

class CODFrameButton : public CButton, 
					   public IODColorChangeSink,
					   public IODEnumChangeSink
{
public:
	SIZE m_sizeItem;
public:
	CODFrameButton();

	void SetProperty(sfl::IPropertyContainer* pContainer, sfl::IProperty* pProp);
	void SetItemSize(int cx, int cy);
	void SetPressed(BOOL bPressed);
public:
	virtual void Activate();

public:
// IUnknown
	STDMETHOD(QueryInterface)(REFIID iid, void ** ppvObject);
	STDMETHOD_(ULONG, AddRef)() { return 2; }
	STDMETHOD_(ULONG, Release)() {return 1; }
// IODPopNotifySink
	virtual HRESULT OnDestroyPopup(HWND hwndPop);
// IODColorChangeSink
	virtual HRESULT OnOLEColorChange(OLE_COLOR clr);
// IODEnumChangeSink
	virtual HRESULT OnSelectionChange(int nIndex);

protected:
	virtual void DoColorEdit();
	virtual void DoEnumEdit();
	virtual void DoFontEdit();
	virtual void PositionPopup(HWND hwndPop, SIZE* pSize = NULL);

protected:
	sfl::IPropertyContainer* m_pContainer;
	sfl::IProperty* m_pProp;
	DWORD m_dwPropType;

	CODColorPopDlg m_popcolorwnd;
	CODPropListBox m_enumlist;
	BOOL m_bPressed;

protected:
	afx_msg void DrawItem ( LPDRAWITEMSTRUCT lpDrawItemStruct );
	afx_msg void OnClicked();

	DECLARE_MESSAGE_MAP()

};

#endif // _OD_FRAMEBUTTON_H_