/////////////////////////////////////////////////////////////////////////////
//@doc CODRulerComponent
//@module OdRulerComp.h | Interface of the <c CODRulerComponent> class.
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
// <nl>Created: 12/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODRULERCOMP_H__
#define __ODRULERCOMP_H__

#ifndef __ODRULER_H__
#include "Views\OdRuler.h"
#endif

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@const Value for the OD_PROP_RULER_ORIENTATION property that indicates
// horizontal ruler orientation.
const int odg_nHorizontalRuler = 1;

//@const Value for the OD_PROP_RULER_ORIENTATION property that indicates
// vertical ruler orientation.
const int odg_nVerticalRuler = 2;

//@const Default value for the OD_PROP_UPPER_DETAIL_THRESHOLD property.
const int odg_nUpperDetailThreshold_Default = 500;

//@const Default value for the OD_PROP_LOWER_DETAIL_THRESHOLD property.
const int odg_nLowerDetailThreshold_Default = 5;

/////////////////////////////////////////////////////////////////////////////
//@doc CODRulerComponent
//
//@class The ruler component draws either a horizontal or vertical ruler
// within its bounds. In order to perform conversions, the ruler component
// is passed a pointer to an <c IODRuler> interface. The unit of measurement
// used for the ruler is determined by calling <mf IODRuler::GetUnitOfMeasure>
// on the ruler interface passed in.  The OD_PROP_RULER_ORIENTATION property
// determines whether the ruler is horizontal or vertical. The
// OD_PROP_RULER_ORIENTATION property can be set to either odg_nHorizontalRuler
// or odg_nVerticalRuler. The <mf CODRulerComponent::OnDraw> method draws the
// hash marks and numbers on the ruler.
//
// The ruler can draw up to 7 levels of detail. Each level of detail is a
// set of hash marks that are separated by a given increment value determined
// by the unit of measure. For example, the levels of detail for inches are
// 36, 12, 1, 1/2, 1/4, 1/8 and 1/16 inches. The OD_PROP_LOWER_DETAIL_THRESHOLD
// and OD_PROP_UPPER_DETAIL_THRESHOLD properties specify the minimum and
// maximum number of pixels that a given level of detail must occupy in order
// to be drawn on the ruler. In other words, if a given level of detail is too
// small or too large it isn't drawn.
//
// The following properties are added to the component by this class:
//
// OD_PROP_FILL, OD_PROP_LINE, OD_PROP_FONT,
// OD_PROP_RULER_ORIENTATION,
// OD_PROP_UPPER_DETAIL_THRESHOLD, OD_PROP_LOWER_DETAIL_THRESHOLD
//
//@base public | CODPointComponent
//
//@xref <t Component Property Identifiers>
//
class CODRulerComponent : public CODPointComponent
{
	DECLARE_SERIAL(CODRulerComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODRulerComponent(IODRuler* pIRuler = NULL);
	//@cmember
	/* Copy constructor. */
	CODRulerComponent(const CODRulerComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODRulerComponent();

// Attributes
protected:

	//@cmember
	/* Pointer to ruler object for unit of measure and conversions. */
	IODRuler* m_pIRuler;

	//@cmember
	/* Point on ruler that represents the origin. */
	CPoint m_ptRulerOrg;

	//@cmember
	/* Rotated font used for drawing vertical ruler. */
	CFont* m_pVerticalFont;

// Operations
public:
	//@cmember
	/* Creates the ruler component. */
	BOOL Create(const int nOrientation, const CRect& rcBounds);

	//@cmember
	/* Sets the ruler interface. */
	void SetRuler(IODRuler* pIRuler);

	//@cmember
	/* Return the ruler orientation */
	int GetOrientation() const;

	//@cmember
	/* Assignment operator. */
	CODRulerComponent& operator=(const CODRulerComponent& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODComponent* Dup() const;

	//@cmember
	/* Gets the local points to the given logical rectangle. */
	CRect GetLocalBounds() const;

	//@cmember
	/* Sets the local points to the given logical rectangle. */
	BOOL SetLocalBounds(const CRect& rect);

	//@cmember
	/* Creates GDI objects and sets up the device context for drawing. */
	virtual void OnPrepareDC(CDC* pDC);

	//@cmember
	/* Frees GDI objects and restores the state of the device context. */
	virtual void OnCleanupDC(CDC* pDC);

	//@cmember
	/* Draws the ruler component onto a device context. */
	virtual void OnDraw(CDC* pDC);

	//@cmember
	/* Calculates the bounding rectangle of the component. */
	virtual void CalculateRgn(CODRgn* pRgn);

	//@cmember
	/* Convert any real-world measurements, such as points, 
	   to logical units using the given device context.*/
	virtual void CalculateLogicalUnits(CDC* pDC);

	/////////////////////////////////////////////////////////////////////////
	// Serialization

	//@cmember
	/* Serializes the label component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Property Map
	SFL_PROPERTY_MAP(CODRulerComponent)

	/////////////////////////////////////////////////////////////////////////
	// Internal Helper functions.
private:
	bool RegisterProperties();

public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODRulerComponent inline methods

//@mfunc Return the ruler orientation.
//@rdesc Either odg_nHorizontalRuler or odg_nVerticalRuler.
//@comm Returns the value of the OD_PROP_RULER_ORIENTATION property.
inline int CODRulerComponent::GetOrientation() const
{
	int nOrientation = odg_nHorizontalRuler;
	GetValue(OD_PROP_RULER_ORIENTATION, nOrientation);
	return nOrientation;
}

/////////////////////////////////////////////////////////////////////////////
// CODRulerComponent member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODRULERCOMP_H__

/////////////////////////////////////////////////////////////////////////////
