// SRGIndexBar.h: interface for the SRGIndexBar class.
//
//////////////////////////////////////////////////////////////////////

#ifdef _OBJCHART_DLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OC_DATA
#endif

#if !defined(AFX_SRGINDEXBAR_H__8319F186_C754_11D2_B341_006008AF1D5D__INCLUDED_)
#define AFX_SRGINDEXBAR_H__8319F186_C754_11D2_B341_006008AF1D5D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

 
//$head Specialized scale classes
//$level 2

/////////////////////////////
// AutoDuck tag block block for SRGIndexBar 
//@doc SRGIndexBar
//@mdata BOOL  | SRGIndexBar | m_bNodeAdjust | When TRUE the bar will place its nodes according to the line-chart pattern. When FALSE nodes will be places according to bar-chart patterns.

//@doc SRGIndexBar
//@mfunc void  | SRGIndexBar | SetNodeAdjust | Sets the <md SRGIndexBar::m_bNodeAdjust> variable. See the definition of this variable for full details. 
//@parm BOOL  | b | TRUE to turn on node adjustment.

//@doc SRGIndexBar
//@mfunc BOOL  | SRGIndexBar | GetNodeAdjust | Gets the <md SRGIndexBar::m_bNodeAdjust> variable. See the definition of this variable for full details. 

//@topic SRGIndexBar Class Overview |
//This class is a scale-bar object that displays data index text. See <c SRGScaleBar> for more details.

// adinsert AutoDuck insertion point for SRGIndexBar 
//@doc SRGIndexBar 
//@class SRGIndexBar is a scale-bar based class that displays axis scale information seperately from the display. It may be used to add multiple independant axis scales to displays.
//@base public | SRGScaleBar
class SRGIndexBar : public SRGScaleBar 
{
	DECLARE_SERIAL(SRGIndexBar)

	//@cmember
	/* The node adjustment variable */
		BOOL m_bNodeAdjust; 

public:
	//@cmember
	/* Create axis labels and tick marks position */
	virtual void CreateLabels();
	//@cmember
	/* Do the final setting for this axis before drawing */
	virtual void BeforeDraw();
	//@cmember
	/* Sets the node adjustment variable */
	void SetNodeAdjust(BOOL b = TRUE) { m_bNodeAdjust = b; }
	//@cmember
	/* Returns the node adjustment setting */
	BOOL GetNodeAdjust() { return m_bNodeAdjust; }
	//@cmember
	/* Constructor */
	SRGIndexBar();
	//@cmember
	/* Virtual destructor */
	virtual ~SRGIndexBar();

	// XML Formatter for SRGIndexBar
	friend class SRGIndexBar;
};


/////////////////////////////
// AutoDuck tag block block for SRGGroupBar 

//@topic SRGGroupBar Class Overview |
//The SRGGroupBar object is a component that can be used to add a scale bar which displays group annotations. The base class (<c SRGScaleBar>) has details of the basic operations of this family of objects.


// adinsert AutoDuck insertion point for SRGGroupBar 
//@doc SRGGroupBar 
//@class The SRGGroupBar is a scale-bar object used to display group annotations.
class SRGGroupBar : public SRGIndexBar
{
	DECLARE_SERIAL(SRGGroupBar)

public:
	//@cmember
	/* Create axis labels and tick marks position */
	virtual void CreateLabels();
	//@cmember
	/* Constructor */
	SRGGroupBar();
	//@cmember
	/* Virtual destructor. */
	virtual ~SRGGroupBar();

	// XML Formatter for SRGGroupBar
	friend class SRGGroupBar;
};

#endif // !defined(AFX_SRGINDEXBAR_H__8319F186_C754_11D2_B341_006008AF1D5D__INCLUDED_)

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
