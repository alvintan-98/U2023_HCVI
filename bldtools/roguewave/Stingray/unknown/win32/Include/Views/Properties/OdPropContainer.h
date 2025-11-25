/////////////////////////////////////////////////////////////////////////////
// OdPropContainer.h : Implementation of IODPropertyContainer interface
//
// Stingray Software Extension Classes
// Copyright (C) 1999 Stingray Software Inc,
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//
// Authors:      Jeff Boenig and GF
// Description:  Implementation of IODPropertyContainer interface.
//
// $Header: $
// $NoKeywords: $

#pragma once

#pragma warning (disable:4786)  // identifier truncated to 255 in debug info

#include <map>

#include <Foundation\RefCount.h>
#include <Foundation\Properties\PropIface.h>
#include <Foundation\Properties\PropAccessor.h>
#include <Foundation\Properties\Property.h>

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL


#define OD_PROPERTY_MAP(T)  \
	virtual CODPropertyContainer<_PropertyAccessor>::Map& GetPropertyMap() \
	const { static CODPropertyContainer<_PropertyAccessor>::Map propMap;\
		return propMap; }

/////////////////////////////////////////////////////////////////////////////
// CODPropertyContainer

template <class _Accessor = sfl::CPropertyNoopAccessor>
class CODPropertyContainer : public sfl::CRefCountImpl<IODPropertyContainer>
{
// Embedded types
public:
	typedef CODPropertyContainer<_Accessor> _ThisClass;
	typedef _Accessor _PropertyAccessor;

	// The Map class implements a collection of property entries
	// for the property container.
	class Map
	{
	public:
		// The Entry class encapsulates an IProperty pointer and
		// an accessor. Entries are stored in the map.
		class Entry
		{
		public:
			sfl::IProperty* m_pProperty;
			_Accessor* m_pAccessor;

			Entry(sfl::IProperty* pProperty = NULL) :
				m_pProperty(pProperty),
				m_pAccessor(NULL)
			{
				if (m_pProperty != NULL)
					m_pProperty->AddRef();
			}

			Entry(sfl::IProperty* pProperty, const _Accessor& accessor) :
				m_pProperty(pProperty)
			{
				if (m_pProperty != NULL)
					m_pProperty->AddRef();
				m_pAccessor = new _Accessor(accessor);
			}

			Entry(const Entry& src)
			{
				m_pProperty = src.m_pProperty;
				if (m_pProperty != NULL)
					m_pProperty->AddRef();
				m_pAccessor = NULL;
				if (src.m_pAccessor != NULL)
					m_pAccessor = new _Accessor(*src.m_pAccessor);
			}

			~Entry()
			{
				delete m_pAccessor;
				if (m_pProperty != NULL)
					m_pProperty->Release();
			}

			Entry& operator=(const Entry& src)
			{
				if (src.m_pProperty != NULL)
					src.m_pProperty->AddRef();
				if (m_pProperty != NULL)
					m_pProperty->Release();
				m_pProperty = src.m_pProperty;
				if (m_pAccessor != NULL)
				{
					delete m_pAccessor;
					m_pAccessor = NULL;
				}
				if (src.m_pAccessor != NULL)
				{
					m_pAccessor = new _Accessor(*src.m_pAccessor);
				}
				return *this;
			}
		};

		~Map()
		{
			DeleteAll();
		}

		bool AddEntry(sfl::IProperty* pProp, const _Accessor& accessor)
		{
			if (pProp == NULL)
				return false;

			Entry entry(pProp, accessor);
			m_map[pProp->GetId()] = entry;

			return true;
		}

		bool AddEntry(sfl::IProperty* pProp)
		{
			if (pProp == NULL)
				return false;

			Entry entry(pProp);
			m_map[pProp->GetId()] = entry;

			return true;
		}

		int GetNumEntries() const
		{
			return m_map.size();
		}

		sfl::IProperty* GetProperty(const sfl::PropertyId id) const
		{
			std::map<sfl::PropertyId, Entry >::const_iterator iEntry = m_map.find(id);
			if (iEntry != m_map.end())
				return ((*iEntry).second.m_pProperty);
			return NULL;
		}

		_Accessor* GetAccessor(const sfl::PropertyId id) const
		{
			std::map<sfl::PropertyId, Entry >::const_iterator iEntry = m_map.find(id);
			if (iEntry != m_map.end())
				return ((*iEntry).second.m_pAccessor);
			return NULL;
		}

		sfl::IProperty* GetPropertyAt(const int nIdx) const
		{
			if (nIdx >= m_map.size())
			{
				return NULL;
			}

			std::map<sfl::PropertyId, Entry >::const_iterator iEntry = m_map.begin();

			for (int nCurIndex = 0; nCurIndex < nIdx; nCurIndex++)
			{
				iEntry++;
			}

			return (*iEntry).second.m_pProperty;
		}

		sfl::IProperty* GetPropertyByName(OLECHAR* propName) const
		{
			if (propName == NULL)
				return NULL;

			sfl::IProperty* pProp = NULL;

			std::map<sfl::PropertyId, Entry >::const_iterator iEntry = m_map.begin();

			while (iEntry != m_map.end() && pProp == NULL)
			{
				sfl::IProperty* pCurProp = (*iEntry).second.m_pProperty;
				_ASSERTE(pCurProp != NULL);
				BSTR bCurName;
				pCurProp->GetName(bCurName);
				if (bCurName != NULL && (wcscmp(bCurName, propName) == 0))
				{
					pProp = pCurProp;
					::SysFreeString(bCurName);
					bCurName = NULL;
				}
				else
				{
					iEntry++;
					::SysFreeString(bCurName);
					bCurName = NULL;
				}
			}

			return pProp;
		}

		sfl::IProperty* GetAccessorAt(const int nIdx) const
		{
			if (nIdx >= m_map.size())
			{
				return NULL;
			}

			std::map<sfl::PropertyId, Entry >::const_iterator iEntry = m_map.begin();

			for (int nCurIndex = 0; nCurIndex < nIdx; nCurIndex++)
			{
				iEntry++;
			}

			return (*iEntry).second.m_pAccessor;
		}

		void DeleteAll()
		{
			m_map.clear();
		}

		bool CopyProperties(const Map& sourceMap)
		{
			bool success = true;
			const count = sourceMap.GetNumEntries();
			for(int idx = 0; idx < count && success; ++idx)
			{
				success = AddEntry(sourceMap.GetPropertyAt(idx));
			}

			return success;
		}

		std::map<sfl::PropertyId, Entry > m_map;
	};

// Operations
public:
	OD_PROPERTY_MAP(_ThisClass)

	//@cmember
	/* Register a property with the container. */
	bool RegisterProperty(sfl::IProperty* pProp)
	{
		bool bSuccess = false;

		if (pProp != NULL)
		{
			bSuccess = GetPropertyMap().AddEntry(pProp);
			bSuccess = true;
		}

		return bSuccess;
	}

	//@cmember
	/* Register a property with the container. */
	bool RegisterProperty(sfl::IProperty* pProp, const _Accessor& accessor)
	{
		bool bSuccess = false;

		if (pProp != NULL)
		{
			bSuccess = GetPropertyMap().AddEntry(pProp, accessor);
			bSuccess = true;
		}

		return bSuccess;
	}

	//@cmember
	/* Register a property with the container. */
	bool RegisterProperty(const sfl::PropertyId id,
	                      LPCTSTR lpszName,
	                      LPCTSTR lpszDesc,
						  const _Accessor& accessor,
						  VARTYPE type = VT_EMPTY,
						  DWORD dwStyle = PROP_DIRECT,
						  sfl::IEnumeration *pIEnumeration = NULL)
	{
		bool bSuccess = false;

		sfl::CProperty* pProp = new sfl::CProperty(id, lpszName, lpszDesc);		
		ASSERT(pProp != NULL);
		if (pProp != NULL)
		{
			pProp->AddRef();
			pProp->SetVariantType(type);
			pProp->SetEnumeration(pIEnumeration);
			pProp->SetStyleFlags(dwStyle);
			bSuccess = RegisterProperty(pProp, accessor);
			pProp->Release();
		}

		return bSuccess;
	}

	//@cmember
	/* Register a property with the container. */
	bool RegisterProperty(const sfl::PropertyId id,
	                      UINT nIdName,
	                      UINT nIdDesc,
						  const _Accessor& accessor,
						  VARTYPE type = VT_EMPTY,
						  DWORD dwStyle = PROP_DIRECT,
						  sfl::IEnumeration *pIEnumeration = NULL)
	{
		// Property name and descriptions
		CString propName;
		CString propDesc;
		
		bool bSuccess = propName.LoadString(nIdName) != 0;
		
		if (bSuccess == true)
		{
			bSuccess = propDesc.LoadString(nIdDesc) != 0;
		}

		if (bSuccess == true)
		{
			sfl::CProperty* pProp = new sfl::CProperty(id, propName, propDesc);		
			ASSERT(pProp != NULL);
			if (pProp != NULL)
			{
				pProp->AddRef();
				pProp->SetVariantType(type);
				pProp->SetEnumeration(pIEnumeration);
				pProp->SetStyleFlags(dwStyle);
				bSuccess = RegisterProperty(pProp, accessor);
				pProp->Release();
			}
		}

		return bSuccess;
	}



	//@cmember
	/* Register a property with the container. */
	bool RegisterProperty(const sfl::PropertyId id,
	                      UINT nIdName,
	                      UINT nIdDesc,
						  _Accessor *accessor = NULL,
						  VARTYPE type = VT_EMPTY,
						  DWORD dwStyle = PROP_DIRECT,
						  sfl::IEnumeration *pIEnumeration = NULL)
	{
		// Property name and descriptions
		CString propName;
		CString propDesc;
		
		bool bSuccess = propName.LoadString(nIdName) != 0;
		
		if (bSuccess == true)
		{
			bSuccess = propDesc.LoadString(nIdDesc) != 0;
		}

		if (bSuccess == true)
		{
			sfl::CProperty* pProp = new sfl::CProperty(id, propName, propDesc);		
			ASSERT(pProp != NULL);
			if (pProp != NULL)
			{
				pProp->AddRef();
				pProp->SetVariantType(type);
				pProp->SetEnumeration(pIEnumeration);
				pProp->SetStyleFlags(dwStyle);
				if (accessor == NULL)
				{
					bSuccess = RegisterProperty(pProp);
				}
				else
				{
					bSuccess = RegisterProperty(pProp, *accessor);
				}

				pProp->Release();
			}
		}

		return bSuccess;
	}

	//@cmember
	/* Get the number of properties in the container. */
	virtual int GetPropertyCount() const
	{
		return GetPropertyMap().GetNumEntries();
	}

	//@cmember
	/* Get the property using an index into the container. */
	virtual sfl::IProperty* GetPropertyAt(const int nPropIdx) const
	{
		return GetPropertyMap().GetPropertyAt(nPropIdx);
	}

	//@cmember
	/* Retrieve a property by unique identifier. */
	virtual sfl::IProperty* GetProperty(const sfl::PropertyId propId) const
	{
		return GetPropertyMap().GetProperty(propId);
	}


	//@cmember
	/* Retrieve a property by name. */
	virtual sfl::IProperty* GetPropertyByName(OLECHAR* propName) const
	{
		return GetPropertyMap().GetPropertyByName(propName);
	}

	//@cmember
	/* Return the string name of a property category. */
	virtual bool GetCategoryName(const int nCatId, BSTR& catName) const
	{
		return false;
	}

	//@cmember
	/* Get a property value using the property ID. */
	virtual bool GetPropertyValue(const sfl::PropertyId propId, VARIANT& propVal) const
	{
		bool bSuccess = false;

		_Accessor* pAccessor = GetPropertyMap().GetAccessor(propId);

		if (pAccessor != NULL)
		{
			pAccessor->GetValue(static_cast<const _Accessor::_SourceClass*>(this), propVal);
			bSuccess = true;
		}

		return bSuccess;
	}

	//@cmember
	/* Get a property value as a string using the property ID. */
	virtual bool GetPropertyString(const sfl::PropertyId propId, BSTR& propVal) const
	{
		sfl::IProperty* pProp = GetPropertyMap().GetProperty(propId);

		if (pProp == NULL)
			return false;

		bool bSuccess = false;

#if 0
		switch (pProp->GetStyleFlags())
		{
		case PROP_ENUM:
			{
				int nIndex = 0;
				hr = get_EnumIndex(&nIndex);
				if(SUCCEEDED(hr))
				{
					IEnumValues* pValues = GetEnumValues();
					if(pValues)
					{
						pValues->GetEnumDescription(nIndex, pbstr);
						pValues->Release();
					}
				}
				break;
			}
		case PROP_COLOR:
			{
				// it's a color, show in hex
				TCHAR buf[256];
				CComVariant v = m_value;
				wsprintf(buf, _T("0x%08X"), v.lVal);
				*pbstr = T2BSTR(buf);
				v.bstrVal = NULL;
				break;
			}
		case PROP_FONT:
			{
				// fonts are IFontDisp dispatch interfaces
				if(m_value.pdispVal)
				{
					// read the font name
					CComDispatchDriver dd(m_value.pdispVal);
					CComVariant var;
					hr = dd.GetProperty(DISPID_FONT_NAME, &var);
					if(SUCCEEDED(hr) && (var.vt == VT_BSTR))
					{
						*pbstr = var.bstrVal;
						var.bstrVal = NULL;
					}
				}
				break;
			}
		default:
			{
				// try per property browsing first
				CComQIPtr<IPerPropertyBrowsing> spBrowse = m_spDisp;
				if(spBrowse)
				{
					CComBSTR bstrName;
					hr = spBrowse->GetDisplayString(GetId(), &bstrName);
					if(hr == S_OK)
						*pbstr = bstrName.Detach();
				}
				else
					hr = E_NOINTERFACE;

				VARIANT val;
				::VariantInit(&val);

				if ((bSuccess = GetPropertyValue(propId, val)))
				{
					WCHAR strValue[256];
					USES_CONVERSION;
					switch (pProp->GetVariantType())
					{
					case VT_R4:
						{
							swprintf(strValue, L"%-0.4f", val.fltVal);
							propVal = W2BSTR(strValue);
							bSuccess = true;
							break;
						}
					case VT_R8:
						{
							swprintf(strValue, L"%-0.8f", val.dblVal);
							propVal = W2BSTR(strValue);
							bSuccess = true;
							break;
						}
					default:
						{
							VARIANT strVal;
							::VariantInit(&strVal);

							HRESULT hrConvert = ::VariantChangeType(&strVal, &val, 0, VT_BSTR);

							if (SUCCEEDED(hrConvert))
							{
								propVal = ::SysAllocString(strVal.bstrVal);
								::VariantClear(&strVal);
								bSuccess = true;
							}
							CComVariant cvtVal(val);
							cvtVal.ChangeType(VT_BSTR);
							propVal = cvtVal.bstrVal;
							cvtVal.bstrVal = NULL;
							break;
						}
					}
				}
				break;
			}
		}
#else
		VARIANT val;
		::VariantInit(&val);

		if ((bSuccess = GetPropertyValue(propId, val)))
		{
			WCHAR strValue[256];
			USES_CONVERSION;
			switch (pProp->GetVariantType())
			// switch (val.vt)
			{
			case VT_R4:
				{
					swprintf(strValue, L"%-0.4f", val.fltVal);
					propVal = W2BSTR(strValue);
					bSuccess = true;
					break;
				}
			case VT_R8:
				{
					swprintf(strValue, L"%-0.8f", val.dblVal);
					propVal = W2BSTR(strValue);
					bSuccess = true;
					break;
				}
			case VT_I4:
				{
					swprintf(strValue, L"%d", val.pintVal);
					propVal = W2BSTR(strValue);
					bSuccess = true;
					break;
				}
			case VT_BSTR:
				{
					propVal = val.bstrVal;
					bSuccess = true;
					break;
				}
			}
		}
#endif

		return bSuccess;
	}

	//@cmember
	/* Set a property value using the property ID. */
	virtual bool PutPropertyValue(const sfl::PropertyId propId, const VARIANT& propVal)
	{
		bool bSuccess = false;

		_Accessor* pAccessor = GetPropertyMap().GetAccessor(propId);

		if (pAccessor != NULL)
		{
			pAccessor->PutValue(static_cast<_Accessor::_SourceClass*>(this), propVal);
			bSuccess = true;
		}

		return bSuccess;
	}

	//@cmember
	/* Set a property value as string using the property ID. */
	virtual bool PutPropertyString(const sfl::PropertyId propId, const BSTR& propVal)
	{
		return false;
	}
	
	/////////////////////////////////////////////////////////////////////////
	// IODPropertyContainer interface

	//@cmember
	/* Gets the value of the given string property. */
	virtual BOOL GetValue(const int nPropId, CString& strValue) const = 0;
	//@cmember
	/* Gets the value of the given integer property. */
	virtual BOOL GetValue(const int nPropId, int& nValue) const = 0;
	//@cmember
	/* Gets the value of the given unsigned integer property. */
	virtual BOOL GetValue(const int nPropId, UINT& nValue) const = 0;
	//@cmember
	/* Gets the value of the given DWORD property. */
	virtual BOOL GetValue(const int nPropId, DWORD& dwValue) const = 0;
	//@cmember
	/* Gets the value of the given float property. */
	virtual BOOL GetValue(const int nPropId, float& fValue) const = 0;

	//@cmember
	/* Sets the value of the given string property. */
	virtual BOOL SetValue(const int nPropId, LPCTSTR lpszValue) = 0;
	//@cmember
	/* Sets the value of the given integer property. */
	virtual BOOL SetValue(const int nPropId, const int nValue) = 0;
	//@cmember
	/* Sets the value of the given unsigned integer property. */
	virtual BOOL SetValue(const int nPropId, const UINT nValue) = 0;
	//@cmember
	/* Sets the value of the given unsigned DWORD property. */
	virtual BOOL SetValue(const int nPropId, const DWORD dwValue) = 0;
	//@cmember
	/* Sets the value of the given float property. */
	virtual BOOL SetValue(const int nPropId, const float fValue) = 0;

	BEGIN_GUID_MAP(sfl::CPropertyMap)
		GUID_ENTRY(sfl::IPropertyContainer)
		GUID_ENTRY(IODPropertyContainer)
	END_GUID_MAP
};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
