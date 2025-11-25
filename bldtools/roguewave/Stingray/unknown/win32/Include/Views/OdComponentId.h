/////////////////////////////////////////////////////////////////////////////
//@doc IODIdGenerator
//@module ODComponentId.h | Component ID generator interface.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 3/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODCOMPONENTID_H__
#define __ODCOMPONENTID_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@type ODComponentId | Unique component identifier (long).
typedef long ODComponentId;

class CODComponent;   // Forward reference
/////////////////////////////////////////////////////////////////////////////
// IODIdGenerator

//@class Component ID generator interface.
//
// This interface is used by <c CODComponent> to obtain unique IDs. It is
// implemented by <c CODModel> so that component IDs are unique
// within a given diagram model. The <mf CODComponent::GetIdGenerator> method
// enables individual components to get a pointer to an IODIdGenerator
// interface and obtain a unique ID. The current implementation of
// CODComponent::GetIdGenerator will return a pointer to the diagram model's
// IODIdGenerator interface.
//
// To implement your own ID generation scheme, override
// <mf CODModel::CreateUniqueID>.
//
class IODIdGenerator
{
public:
	//@cmember
	/* Creates a unique ID to register for a component. */
	virtual ODComponentId CreateUniqueID() = 0;

	//@cmember
	/* Registers the ID as unique to the component within this model. */
	virtual BOOL RegisterID(ODComponentId lID, CODComponent* pComp) = 0;

	//@cmember
	/* Unregisters an ID as unique */
	virtual BOOL UnregisterID(ODComponentId lID) = 0;

	//@cmember
	/* Unregisters an ID as unique */
	virtual BOOL UnregisterID(CODComponent* pComp) = 0;

	//@cmember
	/* Gets a component by ID */
	virtual CODComponent* GetComponent(ODComponentId lID) = 0;
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCOMPONENTID_H__

/////////////////////////////////////////////////////////////////////////////
