#ifndef _GX_EX_OLE_H__
#define _GX_EX_OLE_H__

#ifndef __ATLBASE_H__
#include <atlbase.h>
#endif // __ATLBASE_H__

//
// GridMFC Extension DLL
// initialize declaration context
//

#if	defined(_GXDLL) && !defined(_GXNOEXTSTATE) 
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    GX_DATAEXT
#endif

// IDataObject and IEnumFORMATETC for clipboard support

class CGXEnumFormatEtc : public IEnumFORMATETC    
{    
 public: 
        CGXEnumFormatEtc(ULONG, LPFORMATETC); 
        ~CGXEnumFormatEtc(void);  
        
		//IUnknown members
        STDMETHODIMP         QueryInterface(REFIID, LPVOID *); 
        STDMETHODIMP_(ULONG) AddRef(void); 
        STDMETHODIMP_(ULONG) Release(void);          //IEnumFORMATETC members 
        STDMETHODIMP Next(ULONG, LPFORMATETC, ULONG *); 
        STDMETHODIMP Skip(ULONG);         STDMETHODIMP Reset(void); 
        STDMETHODIMP Clone(IEnumFORMATETC **);     

protected: 
        ULONG           m_cRef;     //Object reference count 
        ULONG           m_iCur;     //Current element 
        ULONG           m_cfe;      //Number of FORMATETCs we hold
        LPFORMATETC     m_prgfe;    //Source of FORMATETCs     
};  

//////////////////////////////////////////////////////////////////////////////
// CGXDataObjectImpl
// 
class  CGXDataObjectImpl : public IDataObject
{
public:
	CGXDataObjectImpl(IStorage* pStorage, HGLOBAL hG);
	~CGXDataObjectImpl();

	// IUnknown
	//
	virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void ** ppvObject);
	virtual ULONG STDMETHODCALLTYPE AddRef( void);
    virtual ULONG STDMETHODCALLTYPE Release( void);

	// IDataObject
	//
	STDMETHOD(GetData)(FORMATETC *pformatetcIn, STGMEDIUM *pmedium);
	STDMETHOD(GetDataHere)(FORMATETC* /* pformatetc */, STGMEDIUM* /* pmedium */);
	STDMETHOD(QueryGetData)(FORMATETC* /* pformatetc */);
	STDMETHOD(GetCanonicalFormatEtc)(FORMATETC* /* pformatectIn */,FORMATETC* /* pformatetcOut */);
	STDMETHOD(SetData)(FORMATETC* /* pformatetc */, STGMEDIUM* /* pmedium */, BOOL /* fRelease */);
	STDMETHOD(EnumFormatEtc)(DWORD dwDirection, IEnumFORMATETC**  ppenumFormatEtc);
	STDMETHOD(DAdvise)(FORMATETC *pformatetc, DWORD advf, IAdviseSink *pAdvSink,
		DWORD *pdwConnection);
	STDMETHOD(DUnadvise)(DWORD dwConnection);
	STDMETHOD(EnumDAdvise)(IEnumSTATDATA **ppenumAdvise);
	
protected:
	CComPtr<IDataAdviseHolder> m_spDataAdviseHolder;
	ULONG m_cRef;
	
	IStorage* m_pStorage;
	HGLOBAL m_hGlobal;

	CGXEnumFormatEtc* pEnumFormatEtc;
};

//
// GridMFC extension DLL
// reset declaration context
//

#if !defined(_GXNOEXTSTATE) 
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
#endif

#endif //_GX_EX_OLE_H__
