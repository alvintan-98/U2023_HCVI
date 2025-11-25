// ODScriptModel.h: interface for the CODScriptModel class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ODSCRIPTMODEL_H__B3F67D74_FE37_11D2_B382_006008AFB3D7__INCLUDED_)
#define AFX_ODSCRIPTMODEL_H__B3F67D74_FE37_11D2_B382_006008AFB3D7__INCLUDED_

using stingray::foundation::IMessage;
using stingray::foundation::ISubject;
using stingray::foundation::IObserver;

#include "Views\OdCodeEdit.h"
#include "Views\OdGuids.h"
#include "Edit\SecEdit.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


template <class base>
class CODScriptModel_T : public IODScriptModel,
 						 public base
						
{
public:
	CODScriptModel_T();
	virtual ~CODScriptModel_T();

// overrides
	void Serialize(CArchive& ar);
	virtual BOOL IsModified() const;
	virtual void Initialize();

	BEGIN_GUID_MAP(CODScriptModel_T<base>)
		GUID_ENTRY(IODScriptModel)
		GUID_ENTRY2(IQueryGuid,IODScriptModel)
		GUID_ENTRY2(IRefCount,IODScriptModel)
		GUID_CHAIN_ENTRY(base)
	END_GUID_MAP

	STDMETHOD_(ULONG, AddRef)() { return base::AddRef(); }
	STDMETHOD_(ULONG, Release)() {return base::Release(); }

	// IODScriptModel

	//@cmember
	/* Set the script language */
	virtual HRESULT SetScriptLanguage(DWORD dwLang);

	//@cmember
	/* Get the script language */
	virtual HRESULT GetScriptLanguage(DWORD* pdwLang);

	//@cmember
	/* Get the script language object pointer */
	virtual HRESULT GetLanguageObject(IODScriptLanguage** ppObj);

	//@cmember
	/* Get the form object pointer */
	virtual HRESULT GetFormObject(IUnknown** ppObj);

	//@cmember
	/* Executes a script for a form */
	virtual HRESULT Run(long hwnd);

	//@cmember
	/* Stops a script for a form */
	virtual HRESULT Stop();

	//@cmember
	/* Produces named items for a consumer */
	virtual HRESULT ProvideNamedItems(IOtlItemConsumer* pConsumer);

	//@cmember
	/* Accesses the contained edit model */
	virtual HRESULT GetEditModel(SECEdit** ppEditModel);

public:
	//@cmember
	/* Script language type */
	DWORD m_dwLanguage;

	//@cmember
	/* Script host smart pointer */
	CComPtr<IOtlActiveScriptSiteImpl> m_spScriptHost;

	//@cmember
	/* Form object smart pointer */
	CComPtr<IUnknown> m_spForm;

	//@cmember
	/* Script language implementation pointer */
	IODScriptLanguage* m_pLang;

	SECEdit m_editModel;

};

typedef CODScriptModel_T<CODModel> CODScriptModel;


template <class base>
CODScriptModel_T<base>::CODScriptModel_T() : m_dwLanguage(0), m_pLang(0) 
{
	m_editModel.Init();
}

template <class base>
CODScriptModel_T<base>::~CODScriptModel_T()
{
	if(m_pLang)
	{
		delete m_pLang;
		m_pLang = 0;
	}
}

// IODScriptModel

template <class base>
HRESULT CODScriptModel_T<base>::SetScriptLanguage(DWORD dwLang)
{
	if(m_dwLanguage != dwLang)
	{
		m_dwLanguage = dwLang;
		// force a language object change
		if(m_pLang)
		{
			delete m_pLang;
			m_pLang = 0;
		}
		IODScriptLanguage* pLang = 0;
		HRESULT hr = GetLanguageObject(&pLang);
		if(SUCCEEDED(hr))
			pLang->Release();
		SetModifiedFlag(TRUE);


		BOOL bLanguageChanged = FALSE;	
		switch(dwLang)
		{
		case (IODScriptModel::VBSCRIPT):
			bLanguageChanged = m_editModel.SetLanguage(_T("VBScript"));
			break;
		case (IODScriptModel::JAVASCRIPT):
			bLanguageChanged = m_editModel.SetLanguage(_T("JScript"));
			break;
		}
		return bLanguageChanged ? S_OK : E_FAIL;		
	}
	return S_OK;	
}

template <class base>
HRESULT CODScriptModel_T<base>::GetScriptLanguage(DWORD* pdwLang)
{
	_ASSERTE(pdwLang);
	*pdwLang = m_dwLanguage;
	return S_OK;
}

template <class base>
HRESULT CODScriptModel_T<base>::GetLanguageObject(IODScriptLanguage** ppObj)
{
	_ASSERTE(ppObj);
	if(!m_pLang)
	{
		switch(m_dwLanguage)
		{
		case VBSCRIPT:
			m_pLang = new CODVBLang;
			break;
		case JAVASCRIPT:
			m_pLang = new CODJavaLang;
			break;
		}
	}
	_ASSERTE(m_pLang);	// invalid language
	*ppObj = guid_cast<IODScriptLanguage*>(m_pLang);
	if (*ppObj != NULL)
		return S_OK;
	return E_NOINTERFACE;
}

template <class base>
HRESULT CODScriptModel_T<base>::GetFormObject(IUnknown** ppObj)
{
	_ASSERTE(ppObj);
	*ppObj = 0;
	HRESULT hr = S_OK;
	if(!m_spForm)
		hr = m_spForm.CoCreateInstance(CLSID_AVForm);

	_ASSERTE(m_spForm && SUCCEEDED(hr));
	return m_spForm.CopyTo(ppObj);
}

template <class base>
HRESULT CODScriptModel_T<base>::Run(long hwnd)
{
	if(!m_spScriptHost)
		m_spScriptHost.CoCreateInstance(CLSID_OtlActiveScriptSiteImpl);
	_ASSERTE(m_spScriptHost);

	m_spScriptHost->Reset();

	m_spScriptHost->AttachHostWindow(hwnd);

	// set the script language
	CLSID clsid;
	HRESULT hr = E_FAIL;
	switch(m_dwLanguage)
	{
		case VBSCRIPT:
			hr = CLSIDFromProgID( L"VBScript", &clsid );
			break;
		case JAVASCRIPT:
			hr = CLSIDFromProgID( L"JScript", &clsid );
			break;
		
	}
	
	// initialize the engine
	if(SUCCEEDED(hr))
		hr = m_spScriptHost->InitScriptEngine(&clsid);

	// load the script into the engine
	if(SUCCEEDED(hr))
	{
		// workaround. need an easy way to get the text buffer.
		LPCTSTR pszText;
		int cLines = m_editModel.GetLineCount();
		m_editModel.GetTextBlock(pszText, 
										0, 
										0, 
										cLines - 1,
										m_editModel.GetLineLength(cLines - 1));

		CComBSTR bstrScript(pszText); //m_strScript.AllocSysString();
		hr = m_spScriptHost->LoadScript(bstrScript);
	}

	// add top level objects
	if(SUCCEEDED(hr))
	{
		CComPtr<IOtlItemConsumer> spConsumer;
		hr = m_spScriptHost.QueryInterface(&spConsumer);
		if(SUCCEEDED(hr))
			hr = ProvideNamedItems(spConsumer);
	}

	// connect
	if(SUCCEEDED(hr))
		hr = m_spScriptHost->Connect();

	// fire the OnLoad event of the form
	if(SUCCEEDED(hr))
	{
		_ASSERTE(m_spForm);
		CComQIPtr<IAVForm> spAVForm = m_spForm;
		if(spAVForm)
			spAVForm->Load();
	}

	return hr;
}


template <class base>
HRESULT CODScriptModel_T<base>::Stop()
{
	// fire the OnUnload event of the form
	_ASSERTE(m_spForm);
	CComQIPtr<IAVForm> spAVForm = m_spForm;
	if(spAVForm)
		spAVForm->Unload();

	// close the scripting engine
	_ASSERTE(m_spScriptHost);
	m_spScriptHost->Reset();

	return S_OK;
}

template <class base>
HRESULT CODScriptModel_T<base>::ProvideNamedItems(IOtlItemConsumer* pConsumer)
{
	_ASSERTE(pConsumer);
	// add the form object
	IUnknown* pUnk = 0;
	CComBSTR bstrName;
	HRESULT hr = GetFormObject(&pUnk);
	if(SUCCEEDED(hr))
	{
		bstrName = L"Form";
		pConsumer->AddNamedItem(bstrName, pUnk);
		pUnk->Release();
		pUnk = NULL;
	}

	// add all controls and named items
	CODComponent* pComp = NULL;
	CString strName;
	CODComponentIterator i(GetComponents());
	for (pComp = i.GetFirst(); pComp != NULL; pComp = i.GetNext())
	{
		pUnk = pComp->GetAxControl();
		if(pUnk)
		{
			strName = pComp->GetName();
			bstrName = strName.AllocSysString();
			pConsumer->AddNamedItem(bstrName, pUnk);
			pUnk->Release();
			pUnk = NULL;
		}
	}
	return hr;
}

template <class base>
HRESULT CODScriptModel_T<base>::GetEditModel(SECEdit** ppEditModel)
{
	_ASSERTE(ppEditModel);
	*ppEditModel = &m_editModel;
	return S_OK;
}


// serialization
template <class base>
void CODScriptModel_T<base>::Serialize(CArchive& ar)
{
	base::Serialize(ar);

	if (ar.IsStoring())
	{
		ar << m_dwLanguage;
	}
	else
	{
		ar >> m_dwLanguage;
	}

	m_editModel.Serialize(ar);
}

template <class base>
BOOL CODScriptModel_T<base>::IsModified() const
{
	return base::IsModified() || m_editModel.IsModified();
}

template <class base>
void CODScriptModel_T<base>::Initialize()
{
	switch(m_dwLanguage)
	{
		//	Calling SetLanguage could fail
		//	if the lang has not been registered
		//	Perhaps we should return initialization errors? GRF
		case VBSCRIPT:
			m_editModel.SetLanguage(_T("VBScript"));
			break;
		case JAVASCRIPT:
			m_editModel.SetLanguage(_T("JScript"));
			break;
	}	

	base::Initialize();
}

#endif // !defined(AFX_ODSCRIPTMODEL_H__B3F67D74_FE37_11D2_B382_006008AFB3D7__INCLUDED_)
