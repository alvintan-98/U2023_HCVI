/////////////////////////////////////////////////////////////////////////////
// OdPropNotifySink.h : Template implementation of IPropertyNotifySink for
// OV components.
//
// Stingray Software Extension Classes
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//
// Authors:      Jeff Boenig
// Description:  Template implementation of IPropertyNotifySink for
// OV components.
//
// $Header: $
// $NoKeywords: $

#pragma once

/////////////////////////////////////////////////////////////////////////////
// CODPropertyNotifySink
//
//@class Implements IPropertyNotifySink for an Objective Views component.
// The <c CODModel> class queries components when they are added to the
// canvas for the IPropertyNotifySink interface. When a property in the
// model changes, components that support IPropertyNotifySink are notified
// through a call to the OnChanged function. This class implements OnChanged
// by calling the virtual method <mf CODComponent::OnAmbientPropertyChange>.
// Also note that QueryInterface is a no-op (not implemented) by this
// class since components are not COM objects. Clients can retrieve the
// IPropertyNotifySink function by calling QueryGuid or by using guid_cast.
//
//@base public | _ComponentBase
//@base public | IPropertyNotifySink

template <class _ComponentBase>
class CODPropertyNotifySink : public _ComponentBase, public IPropertyNotifySink
{
public:
	//@cmember
	/* Called when a property changes. */
	STDMETHOD(OnChanged)(DISPID dispID)
	{
		OnAmbientPropertyChange((int)dispID);
		return S_OK;
	}

	//@cmember
	/* Called when a client wants to edit a property. */
	STDMETHOD(OnRequestEdit)(DISPID /*dispID */)
	{
		return S_OK;
	}

	//@cmember
	/* Not implemented - returns E_NOINTERFACE. */
	STDMETHOD(QueryInterface)(REFIID, void **)
	{
		return E_NOINTERFACE;
	}

	//@cmember
	/* Add a reference to this object - delegates to base class. */
	virtual ULONG STDMETHODCALLTYPE AddRef()
	{
		return _ComponentBase::AddRef();
	}

	//@cmember
	/* Release a reference to this object - delegates to base class. */
	virtual ULONG STDMETHODCALLTYPE Release()
	{
		return _ComponentBase::Release();
	}

	// The GUID map implements the QueryGuid function
	BEGIN_GUID_MAP(CODPropertyNotifySink<_ComponentBase>)
		GUID_CHAIN_ENTRY(_ComponentBase)
		GUID_ENTRY_IID(IID_IPropertyNotifySink, IPropertyNotifySink)
	END_GUID_MAP
};
