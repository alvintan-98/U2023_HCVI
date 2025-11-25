/////////////////////////////////////////////////////////////////////////////
//@doc IODLinkShape
//@module OdLinkShape.h | Interface to link shapes classes.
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
// <nl>Created: 11/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODLINKSHAPE_H__
#define __ODLINKSHAPE_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

class CODLinkComponent;  // forward reference

/////////////////////////////////////////////////////////////////////////////
// IODLinkShape
//
//@class The link shape interface defines a set of methods used by the
// <c CODLinkComponent> class for positioning a child component to
// dock with its connected symbols. This interface is mixed into classes
// derived from <c CODComponent> so that any type of shape (not just lines)
// can be used for links. The link shape defines a head and tail point that
// correspond to the head and tail ports of a link. The method
// <mf IODLinkShape::Dock> adjusts the shape so that the head and tail
// points are positioned over the given ports.  The
// <mf IODLinkShape::UpdateVertex> method is called to update the shape
// when a vertex is modified. The <mf IODLinkShape::GetComponent> provides
// a type-safe way to cast the link shape to a CODComponent object.
//
//@base public | IODObject
//
class IODLinkShape : public IODObject
{
public:
	//@cmember
	/* Return a pointer to the component that implements the line shape. */
	virtual CODComponent* GetComponent() = 0;
	//@cmember
	/* Return the point that represents the tail of the link. */
	virtual CPoint GetTailPoint() const = 0;
	//@cmember
	/* Return the point that represents the head of the link. */
	virtual CPoint GetHeadPoint() const = 0;
	//@cmember
	/* Adjusts the shape so that the head and tail dock with the given ports. */
	virtual BOOL Dock(CODPortComponent* pSourcePort,
	                  CODPortComponent* pTargetPort) = 0;
	//@cmember
	/* Adjust the shape when a vertex changes. */
	virtual BOOL UpdateVertex(const int nVertexIdx,
	                          CODPortComponent* pSourcePort,
	                          CODPortComponent* pTargetPort) = 0;
};

/////////////////////////////////////////////////////////////////////////////
// CODLineLinkShape
//
//@class This class implements the straight line shape for links. It is
// derived from <c CODLineComponent> and supports the <c IODLinkShape>
// interface.
//
//@base public | CODLineComponent
//@base public | IODLinkShape
//
//@xref <c CODLinkComponent>
//
class CODLineLinkShape : public CODLineComponent, public IODLinkShape
{
	DECLARE_SERIAL(CODLineLinkShape)
public:
	//@cmember
	/* Constructor. */
	CODLineLinkShape();
	//@cmember
	/* Copy constructor. */
	CODLineLinkShape(const CODLineComponent& src);

	/////////////////////////////////////////////////////////////////////////
	// IODLinkShape interface

	//@cmember
	/* Return a pointer to the component that implements the line shape. */
	virtual CODComponent* GetComponent();
	//@cmember
	/* Return the point that represents the tail of the link. */
	virtual CPoint GetTailPoint() const;
	//@cmember
	/* Return the point that represents the head of the link. */
	virtual CPoint GetHeadPoint() const;
	//@cmember
	/* Adjusts the shape so that the head and tail dock with the given ports. */
	virtual BOOL Dock(CODPortComponent* pSourcePort,
	                  CODPortComponent* pTargetPort);
	//@cmember
	/* Adjust the shape when a vertex changes. */
	virtual BOOL UpdateVertex(const int nVertexIdx,
	                          CODPortComponent* pSourcePort,
	                          CODPortComponent* pTargetPort);

	/////////////////////////////////////////////////////////////////////////
	// IODObject interface

	BEGIN_GUID_MAP(CODLineLinkShape)
		GUID_ENTRY(IODLinkShape)
		GUID_CHAIN_ENTRY(CODLineComponent)
	END_GUID_MAP

	//@cmember
	/* Add a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE AddRef();
	//@cmember
	/* Release a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE Release();

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODLineLinkShape)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();
};

/////////////////////////////////////////////////////////////////////////////
// CODOrthogonalLinkShape
//
//@class This class implements the orthogonal line shape for links. It is
// derived from <c CODLineComponent> and supports the <c IODLinkShape>
// interface.
//
//@base public | CODLineComponent
//@base public | IODLinkShape
//
//@xref <c CODLinkComponent>
//
class CODOrthogonalLinkShape : public CODLineComponent, public IODLinkShape
{
	DECLARE_SERIAL(CODOrthogonalLinkShape)
public:
	//@cmember
	/* Constructor. */
	CODOrthogonalLinkShape();

	/////////////////////////////////////////////////////////////////////////
	// IODLinkShape interface

	//@cmember
	/* Return a pointer to the component that implements the line shape. */
	virtual CODComponent* GetComponent();
	//@cmember
	/* Return the point that represents the tail of the link. */
	virtual CPoint GetTailPoint() const;
	//@cmember
	/* Return the point that represents the head of the link. */
	virtual CPoint GetHeadPoint() const;
	//@cmember
	/* Adjusts the shape so that the head and tail dock with the given ports. */
	virtual BOOL Dock(CODPortComponent* pSourcePort,
	                  CODPortComponent* pTargetPort);
	//@cmember
	/* Adjust the shape when a vertex changes. */
	virtual BOOL UpdateVertex(const int nVertexIdx,
	                          CODPortComponent* pSourcePort,
	                          CODPortComponent* pTargetPort);

	/////////////////////////////////////////////////////////////////////////
	// IODObject interface

	BEGIN_GUID_MAP(CODLineLinkShape)
		GUID_ENTRY(IODLinkShape)
		GUID_CHAIN_ENTRY(CODLineComponent)
	END_GUID_MAP

	//@cmember
	/* Add a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE AddRef();
	//@cmember
	/* Release a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE Release();

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODOrthogonalLinkShape)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();
};

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODLINKSHAPE_H__

///////////////////////////////////////////////////////////////////////////
