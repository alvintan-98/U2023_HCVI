/////////////////////////////////////////////////////////////////////////////
//@doc CODPointComponent
//@module OdPointComp.h | Interface of the <c CODPointComponent> class.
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

#ifndef __ODPOINTCOMP_H__
#define __ODPOINTCOMP_H__

#include <Views\OdGuids.h>

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODPointComponent
//
//@class This is the base class for any component which is made up of a 
// series of vertices.  All primitive components are derived from 
// CODPointComponent, but you may have components which do not have vertices.
// The point component contains a set of local points which are stored in
// m_lpPoints. Local points are relative to the local coordinate system of
// the component. Applying the component's transform to the local points
// yields a set of world points. The world points are stored in the
// m_lpDrawingPoints member. The world points are used to draw the component,
// and are logical coordinates that can be used in a device context. The
// coordinate mapping information (i.e. mapping mode and extents) in the
// device context map the world points to device points.
//
// The point arrays are allocated by the <mf CODPointComponent::AllocatePointMemory>
// method. The class has several methods for adding, updating, and deleting
// vertices. Coordinates passed to the vertex editing methods should always be
// world coordinates, because they are converted by these functions into local
// coordinates using an inverse transform.
//
//@base public | CODComponent
//
//@xref <c CODComponent>, <c IODVertices>
//
class CODPointComponent : public CODComponent, public IODVertices
{
	DECLARE_SERIAL(CODPointComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODPointComponent();
	//@cmember
	/* Copy constructor. */
	CODPointComponent(const CODPointComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODPointComponent();

	//@cmember
	/* Creates the component after the object has been instaniated. */
	BOOL Create(UINT nID);

	//@cmember
	/* Overloaded '=' assignment operator. */
	CODPointComponent& operator=(const CODPointComponent& src);
   
	//@cmember
	/* Creates and returns a duplicate component. */
	virtual CODComponent* Dup() const;

// Attributes
protected:
	//@cmember
	/* Count of the points. */
	int m_nPointCount;
	//@cmember
	/* The vertices of the component. */
	LPPOINT m_lpPoints;
	//@cmember
	/* The vertices of the component used for drawing. */
	LPPOINT m_lpDrawingPoints;

// Operations
public:

	/////////////////////////////////////////////////////////////////////////
	// IODVertices interface

	//@cmember
	/* Retrieves the number of vertices associated with this component. */
	virtual int GetPointCount() const;
	//@cmember
	/* Retrieves the vertices associated with the component. */
	virtual int GetPoints(LPPOINT lpPoints) const;
	//@cmember
	/* Retrieves the vertices associated with the component. */
	virtual int GetPoints(CODPointArray& ptArray) const;
	//@cmember
	/* Sets the component's vertex positions. */
	virtual void SetPoints(LPPOINT lpPoints, const int nCount);
	//@cmember
	/* Sets the component's vertex positions. */
	virtual void SetPoints(const CODPointArray& ptArray);
	//@cmember
	/* Gets one of the vertices of the component. */
	virtual CPoint GetVertex(const int nIndex) const;
	//@cmember
	/* Sets the value of a vertex. */
	virtual CPoint SetVertex(const int nIndex, const CPoint& ptVertex);
	//@cmember
	/* Adds a vertex to the component. */
	virtual void AddVertex(const CPoint& ptVertex);
	//@cmember
	/* Inserts a vertex into the component. */
	virtual void InsertVertex(const int nIndex, const CPoint& ptVertex);
	//@cmember
	/* Removes a vertex from the component. */
	virtual CPoint DeleteVertex(const int nIndex);
	//@cmember
	/* Moves one of the component's vertices. */
	virtual OD_MOVEVERTEX_RC MoveVertex(int nIndex, int nOffsetX, int nOffsetY);
	//@cmember
	/* Calculates the new position of a vertex given an offset. */
	virtual OD_MOVEVERTEX_RC CalculateMovedVertices(int nIndex, int nOffsetX, int nOffsetY);

	//@cmember
	/* Allocates memory for the arrays of points. */
	void AllocatePointMemory(int nCount);
	//@cmember
	/* Retrieves a pointer to the points for this component. */
	LPPOINT GetPoints();
	//@cmember
	/* Gets the component's vertex positions. */
	virtual void GetVertices(CODPointArray* pVertexArray, BOOL bTracking = FALSE);
	//@cmember
	/* Move all vertices by a given offset. */
	virtual void MoveAllVertices(int nOffsetX, int nOffsetY);
	//@cmember
	/* Gets the component's handle (transformed) positions. */
	virtual void GetHandles(CODPointArray* pHandleArray, BOOL bVertexHandles = FALSE);

	//@cmember
	/* Returns the current position and size of the component as an object. */
	virtual CODComponentPosition* GetPosition();
	//@cmember
	/* Restores the position and size of the component to a previously saved state. */
	virtual BOOL SetPosition(CODComponentPosition* pCompPos);

	// Override these base class methods so that points are updated when the
	// origin is changed.

	//@cmember
	/* Set the origin of this component relative to the container and in the container's units */
	virtual CPoint SetOrigin(int x, int y);
	//@cmember
	/* Move the origin of this component by specified deltas */
	virtual CPoint MoveOrigin(int xOff,int yOff);
	//@cmember
	/* Offset the origin of this component by specified deltas */
	virtual CPoint OffsetOrigin(int xOff, int yOff);

	//@cmember
	/* Creates GDI objects and sets up the device context for drawing. */
	virtual void OnPrepareDC(CDC* pDC);
	//@cmember
	/* Returns a region surrounding the edges of the component. */
	virtual CODRgn GetEdgeRgn();
	//@cmember
	/* Calculates the bounding rectangle of the component. */
	virtual void CalculateRgn(CODRgn* pRgn);

	//@cmember
	/* Calculates the aligment rectangle of the component. */
	virtual CRect CalculateAlignRect();

	//@cmember
	/* Serialize the component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// IODObject interface

	BEGIN_GUID_MAP(CODPointComponent)
		GUID_ENTRY(IODPoints)
		GUID_ENTRY(IODVertices)
		GUID_CHAIN_ENTRY(CODComponent)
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
	SFL_PROPERTY_MAP(CODPointComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();



public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPOINTCOMP_H__

/////////////////////////////////////////////////////////////////////////////
