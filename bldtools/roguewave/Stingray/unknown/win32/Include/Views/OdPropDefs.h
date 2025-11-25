#ifndef _ODPROPDEFS_H_
#define _ODPROPDEFS_H_

#include <ocidl.h> // for OLE_COLOR


interface IODWindowNotifySink : public IUnknown
{
	virtual HRESULT OnChildKillFocus(HWND hwndChild, HWND hwndNew) = 0;	
};

interface IODPopNotifySink : public IUnknown
{
	virtual HRESULT OnDestroyPopup(HWND hwndPop) = 0;
};

interface IODColorChangeSink : public IODPopNotifySink
{
	virtual HRESULT OnOLEColorChange(OLE_COLOR clr) = 0;
};

interface IODEnumChangeSink : public IODPopNotifySink
{
	virtual HRESULT OnSelectionChange(int nIndex) = 0;
};


#endif // _ODPROPDEFS_H_