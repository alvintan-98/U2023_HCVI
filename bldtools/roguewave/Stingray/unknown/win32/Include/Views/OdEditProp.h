/////////////////////////////////////////////////////////////////////////////
//@doc CODEditProperties
//@module OdEditProp.h | Interface of the <c CODEditProperties> class.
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
#ifndef __ODEDITPROP_H__
#define __ODEDITPROP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#include <Foundation\Properties\PropContainer.h>

/////////////////////////////////////////////////////////////////////////////
// Edit change flags

//@topic Edit Properties Change Flags | Different aspects of the edit 
// properties that can be changed individually.
//@flag OD_CHANGE_EDIT_READ_ONLY | Change the read only property.
#define OD_CHANGE_EDIT_READ_ONLY 0x0001
//@flag OD_CHANGE_EDIT_CAN_SELECT | Change the can select property.
#define OD_CHANGE_EDIT_CAN_SELECT 0x0002
//@flag OD_CHANGE_EDIT_CAN_MOVE | Change the can move property.
#define OD_CHANGE_EDIT_CAN_MOVE 0x0004
//@flag OD_CHANGE_EDIT_CAN_ROTATE | Change the can rotate property.
#define OD_CHANGE_EDIT_CAN_ROTATE 0x0008
//@flag OD_CHANGE_EDIT_CAN_SCALE | Change the can scale property.
#define OD_CHANGE_EDIT_CAN_SCALE 0x0010
//@flag OD_CHANGE_EDIT_CAN_STRETCH | Change the can stretch property.
#define OD_CHANGE_EDIT_CAN_STRETCH 0x0020
//@flag OD_CHANGE_EDIT_CAN_EDIT_PROPS | Change the can edit properties property.
#define OD_CHANGE_EDIT_CAN_EDIT_PROPS 0x0040
//@flag OD_CHANGE_EDIT_CAN_CONTAIN | Change the can contain attribute.
#define OD_CHANGE_EDIT_CAN_CONTAIN 0x0080
//@flag OD_CHANGE_EDIT_CAN_EDIT_VERTICES | Change the can contain attribute.
#define OD_CHANGE_EDIT_CAN_EDIT_VERTICES 0x0100

/////////////////////////////////////////////////////////////////////////////
// Edit property IDs

//@topic Edit Property Identifiers | Identify the properties contained by
// <c CODEditProperties> objects. The CODEditProperties class is a property
// container for these sub-properties. These property identifiers are
// unique within a edit properties container. These identifiers are used
// in conjunction with the <c IODPropertyContainer> interface implemented
// by the edit property container.
//@flag OD_EDIT_READONLY | Identifier for the read-only property.
#define OD_EDIT_READONLY                  1
//@flag OD_EDIT_CANSELECT | Identifier for the select flag property.
#define OD_EDIT_CANSELECT                 2
//@flag OD_EDIT_CANMOVE | Identifier for the move flag property.
#define OD_EDIT_CANMOVE                   3
//@flag OD_EDIT_CANROTATE | Identifier for the rotate flag property.
#define OD_EDIT_CANROTATE                 4
//@flag OD_EDIT_CANSCALE | Identifier for the scale flag property.
#define OD_EDIT_CANSCALE                  5
//@flag OD_EDIT_CANSTRETCH | Identifier for the stretch flag property.
#define OD_EDIT_CANSTRETCH                6
//@flag OD_EDIT_CANEDITPROPS | Identifier for the edit properties flag property.
#define OD_EDIT_CANEDITPROPS              7
//@flag OD_EDIT_CANCONTAIN | Identifier for the containment flag property.
#define OD_EDIT_CANCONTAIN                8
//@flag OD_EDIT_CANEDITVERTICES | Identifier for the vertex editing flag property.
#define OD_EDIT_CANEDITVERTICES           9

/////////////////////////////////////////////////////////////////////////////
// Edit defaults

//@const Default read only setting: FALSE
const BOOL odg_bDefaultReadOnly = FALSE;
//@const Default selection setting: TRUE
const BOOL odg_bDefaultCanSelect = TRUE;
//@const Default movement setting: TRUE
const BOOL odg_bDefaultCanMove = TRUE;
//@const Default rotation setting: TRUE
const BOOL odg_bDefaultCanRotate = TRUE;
//@const Default scale setting: TRUE
const BOOL odg_bDefaultCanScale = TRUE;
//@const Default stretch setting: TRUE
const BOOL odg_bDefaultCanStretch = TRUE;
//@const Default edit setting: TRUE
const BOOL odg_bDefaultCanEditProps = TRUE;
//@const Default edit setting: TRUE
const BOOL odg_bDefaultCanContain = FALSE;
//@const Default edit setting: TRUE
const BOOL odg_bDefaultCanEditVertices = TRUE;

/////////////////////////////////////////////////////////////////////////////
// CODEditProperties

//@class This class holds all the standard editing properties of a component.
// By associating edit properties with a component, you can control the ability 
// of the user to select, move, rotate, scale, stretch, or otherwise change it.
//
// This class is both a property and a container for properties. It implements
// the <c IODPropertyContainer> interface for getting and setting values that
// it contains. Each sub-property contained by edit property objects has a
// unique identifier (see <t Edit Property Identifiers>) for getting and
// setting each value. There are also methods to directly set each property.
//
//@base public | CODProperty
//@base public | CPropertyContainer<lt>IODPropertyContainer, sfl::CPropertyAccessor<lt>CODEditProperties<gt> <gt>
//
class CODEditProperties : public CODProperty, 
	public sfl::CPropertyContainer<IODPropertyContainer, sfl::CPropertyAccessor<CODEditProperties> >
{
	DECLARE_SERIAL(CODEditProperties)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODEditProperties(int nId = OD_PROP_EDIT);
	//@cmember
	/* Copy constructor. */
	CODEditProperties(const CODEditProperties& propEdit);
	//@cmember
	/* Destructor. */
	virtual ~CODEditProperties();

// Attributes
protected:
	//@cmember
	/* True means user cannot move, rotate, scale or edit the properties. */
	BOOL m_bReadOnly;
	//@cmember
	/* Can this component be selected. */
	BOOL m_bCanSelect;
	//@cmember
	/* Can this component be moved. */
	BOOL m_bCanMove;
	//@cmember
	/* Can this component be rotated. */
	BOOL m_bCanRotate;
	//@cmember
	/* Can this component be scaled. */
	BOOL m_bCanScale;
	//@cmember
	/* Can this component be stretched out of proportion. */
	BOOL m_bCanStretch;
	//@cmember
	/* Can the component's properties be changed. */
	BOOL m_bCanEditProps;
	//@cmember
	/* Does this component support addition and removal 
	   of child components via drag and drop. */
	BOOL m_bCanContain;
	//@cmember
	/* Can the component's vertices be edited? */
	BOOL m_bCanEditVertices;

public:
	//@cmember
	/* Checks if the component is read only. */
	BOOL IsReadOnly() const;
	//@cmember
	/* Checks if the read only flag is set. */
	BOOL GetReadOnlyFlag() const;
	//@cmember
	/* Sets whether the component is read only. */
	void SetReadOnly(const BOOL bReadOnly);

	//@cmember
	/* Checks if the component can be selected. */
	BOOL CanSelect() const;
	//@cmember
	/* Checks if the selection flag is set. */
	BOOL GetCanSelectFlag() const;
	//@cmember
	/* Sets whether the component can be selected. */
	void SetCanSelect(const BOOL bCanSelect);

	//@cmember
	/* Checks if the component can be moved. */
	BOOL CanMove() const;
	//@cmember
	/* Checks if the component move flag is set. */
	BOOL GetCanMoveFlag() const;
	//@cmember
	/* Sets whether the component can be moved. */
	void SetCanMove(const BOOL bCanMove);

	//@cmember
	/* Checks if the component can be rotated. */
	BOOL CanRotate() const;
	//@cmember
	/* Checks if the component rotate flag is set. */
	BOOL GetCanRotateFlag() const;
	//@cmember
	/* Sets whether the component can be rotated. */
	void SetCanRotate(const BOOL bCanRotate);

	//@cmember
	/* Checks if the component can be scaled. */
	BOOL CanScale() const;
	//@cmember
	/* Checks if the component scale flag is set. */
	BOOL GetCanScaleFlag() const;
	//@cmember
	/* Sets whether the component can be scaled. */
	void SetCanScale(const BOOL bCanScale);

	//@cmember
	/* Checks if the component can be stretched out of proportion. */
	BOOL CanStretch() const;
	//@cmember
	/* Checks if the component stretch flag is set. */
	BOOL GetCanStretchFlag() const;
	//@cmember
	/* Sets whether the component can be stretched out of proportion. */
	void SetCanStretch(const BOOL bCanStretch);

	//@cmember
	/* Checks if the component's properties can be edited. */
	BOOL CanEditProps() const;
	//@cmember
	/* Checks if the component's property edit flag is set. */
	BOOL GetCanEditPropsFlag() const;
	//@cmember
	/* Sets whether the component's properties can be edited. */
	void SetCanEditProps(const BOOL bCanEditProps);

	//@cmember
	/* Checks if the component supports containment. */
	BOOL CanContain() const;
	//@cmember
	/* Checks if the component containment flag is set. */
	BOOL GetCanContainFlag() const;
	//@cmember
	/* Sets whether the component supports containment. */
	void SetCanContain(const BOOL bCanContain);

	//@cmember
	/* Checks if the component's vertices can be edited. */
	BOOL CanEditVertices() const;
	//@cmember
	/* Checks if the component's vertex editing flag is set. */
	BOOL GetCanEditVerticesFlag() const;
	//@cmember
	/* Sets whether the component's vertices can be edited. */
	void SetCanEditVertices(const BOOL bCanEditVertices);

// Operations
public:
	//@cmember
	/* Compare the property identifier with another identifier. */
	virtual BOOL CompareId(const int nId) const;

	//@cmember
	/* Sets this set of font properties equal to another. */
	CODEditProperties& operator=(const CODEditProperties& propEdit);

	//@cmember
	/* Determines if another set of fill properties is equal to this one. */
	BOOL operator==(const CODEditProperties propEdit) const;

	//@cmember
	/* Creates a copy of these properties. */
	virtual CODProperty* Dup();
	//@cmember
	/* Merges another set of properties with this one. */
	virtual void Merge(CODProperty* pProperty, DWORD dwChangeFlags = OD_CHANGE_ALL);
	//@cmember
	/* Determines if this set of properties is equal to another. */
	virtual BOOL IsEqual(CODProperty* pProp);

	BEGIN_GUID_MAP(CODEditProperties)
		GUID_ENTRY(IODPropertyContainer)
		GUID_ENTRY(sfl::IPropertyContainer)
		GUID_CHAIN_ENTRY(CODProperty)
	END_GUID_MAP

	//@cmember
	/* Add a reference to this object. */
	ULONG STDMETHODCALLTYPE AddRef();
	//@cmember
	/* Release a reference to this object. */
	ULONG STDMETHODCALLTYPE Release();

	/////////////////////////////////////////////////////////////////////////
	// IODPropertyContainer interface

	//@cmember
	/* Gets the value of the given string property. */
	virtual BOOL GetValue(const int nPropId, CString& strValue) const;
	//@cmember
	/* Gets the value of the given integer property. */
	virtual BOOL GetValue(const int nPropId, int& nValue) const;
	//@cmember
	/* Gets the value of the given unsigned integer property. */
	virtual BOOL GetValue(const int nPropId, UINT& nValue) const;
	//@cmember
	/* Gets the value of the given DWORD property. */
	virtual BOOL GetValue(const int nPropId, DWORD& dwValue) const;
	//@cmember
	/* Gets the value of the given float property. */
	virtual BOOL GetValue(const int nPropId, float& fValue) const;
	//@cmember
	/* Sets the value of the given string property. */
	virtual BOOL SetValue(const int nPropId, LPCTSTR lpszValue);
	//@cmember
	/* Sets the value of the given integer property. */
	virtual BOOL SetValue(const int nPropId, const int nValue);
	//@cmember
	/* Sets the value of the given unsigned integer property. */
	virtual BOOL SetValue(const int nPropId, const UINT nValue);
	//@cmember
	/* Sets the value of the given unsigned DWORD property. */
	virtual BOOL SetValue(const int nPropId, const DWORD dwValue);
	//@cmember
	/* Sets the value of the given float property. */
	virtual BOOL SetValue(const int nPropId, const float fValue);

	//@cmember
	/* Serializes the line properties. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
private:
	/* Registers the edit property meta-data. */
	bool RegisterProperties();

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODEditProperties inline methods

//@mfunc Add a reference to this object.
//@rdesc New reference count value.
inline ULONG CODEditProperties::AddRef()
{
	return CODProperty::AddRef();
}

//@mfunc Release a reference to this object.
//@rdesc New reference count value.
inline ULONG CODEditProperties::Release()
{
	return CODProperty::Release();
}

//@mfunc Checks if the component can be selected.
//@rdesc Non-zero if the component can be selected.
inline BOOL CODEditProperties::CanSelect() const
{ 
	return m_bCanSelect; 
}

//@mfunc Checks if the component selection flag is set.
//@rdesc Non-zero if the flag is set.
inline BOOL CODEditProperties::GetCanSelectFlag() const
{ 
	return m_bCanSelect; 
}

//@mfunc Sets whether the component can be selected.
//@rdesc void
//@parm Set to non-zero to make the component selectable.
inline void CODEditProperties::SetCanSelect(const BOOL bCanSelect) 
{ 
	m_bCanSelect = bCanSelect; 
}

//@mfunc Checks if the component can be moved.
//@rdesc Non-zero if the component can be moved.
inline BOOL CODEditProperties::CanMove() const
{ 
	return m_bCanMove && !IsReadOnly(); 
}

//@mfunc Checks if the component move flag is set.
//@rdesc Non-zero if the flag is set.
inline BOOL CODEditProperties::GetCanMoveFlag() const
{ 
	return m_bCanMove; 
}

//@mfunc Sets whether the component can be moved.
//@rdesc void
//@parm Set to non-zero to make the component movable.
inline void CODEditProperties::SetCanMove(const BOOL bCanMove) 
{ 
	m_bCanMove = bCanMove; 
}

//@mfunc Checks if the component can be rotated.
//@rdesc Non-zero if the component can be rotated.
inline BOOL CODEditProperties::CanRotate() const
{ 
	return m_bCanRotate && !IsReadOnly(); 
}

//@mfunc Checks if the component rotate flag is set.
//@rdesc Non-zero if the flag is set.
inline BOOL CODEditProperties::GetCanRotateFlag() const
{ 
	return m_bCanRotate; 
}

//@mfunc Sets whether the component can be rotated.
//@rdesc void
//@parm Set to non-zero to let the component be rotated.
inline void CODEditProperties::SetCanRotate(const BOOL bCanRotate) 
{ 
	m_bCanRotate = bCanRotate; 
}

//@mfunc Checks if the component can be scaled.
//@rdesc Non-zero if the component can be scaled.
inline BOOL CODEditProperties::CanScale() const
{ 
	return m_bCanScale && !IsReadOnly(); 
}

//@mfunc Checks if the component scale flag is set.
//@rdesc Non-zero if the component scale flag is set.
inline BOOL CODEditProperties::GetCanScaleFlag() const
{ 
	return m_bCanScale;
}

//@mfunc Sets whether the component can be scaled.
//@rdesc void
//@parm Set to non-zero to let the component be scaled.
inline void CODEditProperties::SetCanScale(const BOOL bCanScale) 
{ 
	m_bCanScale = bCanScale; 
}

//@mfunc Checks if the component can be stretched out of proportion.
//@rdesc Non-zero if the component can be stretched.
inline BOOL CODEditProperties::CanStretch() const
{ 
	return m_bCanStretch; 
}

//@mfunc Checks if the component stretch flag is set.
//@rdesc Non-zero if the flag is set.
inline BOOL CODEditProperties::GetCanStretchFlag() const
{ 
	return m_bCanStretch; 
}

//@mfunc Sets whether the component can be stretched out of proportion.
//@rdesc void
//@parm Set to non-zero to let the component be stretched.
inline void CODEditProperties::SetCanStretch(const BOOL bCanStretch) 
{ 
	m_bCanStretch = bCanStretch; 
}

//@mfunc Checks if the component's properties can be edited.
//@rdesc Non-zero if the component's properties can be edited.
inline BOOL CODEditProperties::CanEditProps() const
{ 
	return m_bCanEditProps && !IsReadOnly(); 
}

//@mfunc Checks if the property edit flag is set.
//@rdesc Non-zero if the flag is set.
inline BOOL CODEditProperties::GetCanEditPropsFlag() const
{ 
	return m_bCanEditProps;
}

//@mfunc Sets whether the component's properties can be edited.
//@rdesc void
//@parm Set to non-zero to let the component's properties be edited.
inline void CODEditProperties::SetCanEditProps(const BOOL bCanEditProps) 
{ 
	m_bCanEditProps = bCanEditProps; 
}

//@mfunc Checks if the component is read only.
//@rdesc Non-zero if the component is read only.
inline BOOL CODEditProperties::IsReadOnly() const
{ 
	return m_bReadOnly; 
}

//@mfunc Checks if the read only flag is set.
//@rdesc Non-zero if the component is read only.
inline BOOL CODEditProperties::GetReadOnlyFlag() const
{ 
	return m_bReadOnly; 
}

//@mfunc Sets whether the component is read only.
//@rdesc void
//@parm Set to non-zero to make the component read only.
inline void CODEditProperties::SetReadOnly(const BOOL bReadOnly) 
{ 
	m_bReadOnly = bReadOnly; 
}

//@mfunc Checks if the component supports containment.
//@rdesc Non-zero if the component supports containment.
inline BOOL CODEditProperties::CanContain() const
{ 
	return m_bCanContain;
}

//@mfunc Checks if the containment flag is set.
//@rdesc Non-zero if the component supports containment.
inline BOOL CODEditProperties::GetCanContainFlag() const
{ 
	return m_bCanContain;
}

//@mfunc Sets whether the component supports containment.
//@rdesc void
//@parm Set to non-zero to enable containment.
inline void CODEditProperties::SetCanContain(const BOOL bCanContain) 
{ 
	m_bCanContain = bCanContain; 
}

//@mfunc Checks if the component supports vertex editing.
//@rdesc Non-zero if the component supports vertex editing.
inline BOOL CODEditProperties::CanEditVertices() const
{ 
	return m_bCanEditVertices && !IsReadOnly() && CanMove();
}

//@mfunc Checks if the vertex editing flag is set.
//@rdesc Non-zero if the flag is set.
inline BOOL CODEditProperties::GetCanEditVerticesFlag() const
{ 
	return m_bCanEditVertices;
}

//@mfunc Sets whether the component supports containment.
//@rdesc void
//@parm Set to non-zero to enable containment.
inline void CODEditProperties::SetCanEditVertices(const BOOL bCanEditVertices) 
{ 
	m_bCanEditVertices = bCanEditVertices;
}

//@mfunc Creates a copy of this property.
//@rdesc A pointer to the new copy of the property. The caller is responsible
// for cleaning up this object.
inline CODProperty* CODEditProperties::Dup()
{
	return new CODEditProperties(*this);
}

/////////////////////////////////////////////////////////////////////////////
// CODEditProperties member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODEDITPROP_H__

/////////////////////////////////////////////////////////////////////////////
