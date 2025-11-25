/////////////////////////////////////////////////////////////////////////////
//@doc CODMeasurePropSheet
//@module ODMeasurePropSheet.h | Interface of the <c CODMeasurePropSheet> class.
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
// <nl>Created: 5/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODMEASUREPROPSHEET_H__
#define __ODMEASUREPROPSHEET_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODMeasurePropPage

//@class Base class for all property pages on the diagram measurement
// property sheet.
//@base public | CPropertyPage
class CODMeasurePropPage : public CPropertyPage
{
	DECLARE_DYNCREATE(CODMeasurePropPage)

// Construction
public:
	//@cmember
	/* Constructor. */
	CODMeasurePropPage(IODRuler* pIRuler = NULL);
	//@cmember
	/* Constructor. */
	CODMeasurePropPage(UINT nIDTemplate, IODRuler* pIRuler = NULL);

// Attributes
protected:
	//@cmember
	/* Pointer to ruler for performing conversions. */
	IODRuler* m_pIRuler;
};

/////////////////////////////////////////////////////////////////////////////
// CODCanvasSizePage

//@class This property page contains units of measure and the width and
// height of the canvas.
//@base public | CODMeasurePropPage
class CODCanvasSizePage : public CODMeasurePropPage
{
	DECLARE_DYNCREATE(CODCanvasSizePage)

// Construction
public:
	//@cmember
	/* Constructor. */
	CODCanvasSizePage(IODRuler* pIRuler = NULL);

	//@cmember
	/* Destructor. */
	~CODCanvasSizePage();

	//@cmember
	/* Initialize default values for the property page controls. */
	void SetDefaults();

	//{{AFX_DATA(CODCanvasSizePage)
	enum { IDD = IDD_OD_CANVAS_SIZE_PAGE };
	//@cmember
	/* Unit of measure combo box object for DDX. */
	CComboBox	m_cUnitOfMeasure;
	//@cmember
	/* Canvas height variable for DDX. */
	float	m_fCanvasHeight;
	//@cmember
	/* Canvas width variable for DDX. */
	float	m_fCanvasWidth;
	//}}AFX_DATA

	//@cmember
	/* Data value for unit of measurement. */
	OD_UNIT_OF_MEASURE m_units;

// Overrides
protected:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODCanvasSizePage)
	protected:
	//@cmember
	/* Called on dialog initialization. */
	virtual BOOL OnInitDialog();
	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CODCanvasSizePage)
	//@cmember
	/* Called when new unit of measure is selected. */
	afx_msg void OnSelchangeUnitOfMeasure();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CODDrawingScalePage

//@class This property page contains drawing scale information. The drawing
// scale is defined by two measurements. The ratio of the two measurements
// is used to scale all measurements. The scale-from value represents a
// measurement on the output device and the scale-to value defines what that
// measurements on the output device represents.
//@base public | CODMeasurePropPage
class CODDrawingScalePage : public CODMeasurePropPage
{
	DECLARE_DYNCREATE(CODDrawingScalePage)

// Construction
public:
	//@cmember
	/* Constructor. */
	CODDrawingScalePage(IODRuler* pIRuler = NULL);

	//@cmember
	/* Destructor. */
	~CODDrawingScalePage();

	//@cmember
	/* Initialize default values for the property page controls. */
	void SetDefaults();

	//{{AFX_DATA(CODCanvasSizePage)
	enum { IDD = IDD_OD_DRAWING_SCALE };
	//@cmember
	/* Scale from value for DDX. */
	float	m_fScaleFrom;
	//@cmember
	/* Units combo box for scale from. */
	CComboBox	m_cScaleFromUnits;
	//@cmember
	/* Scale to value for DDX. */
	float	m_fScaleTo;
	//@cmember
	/* Units combo box for scale to. */
	CComboBox	m_cScaleToUnits;
	//}}AFX_DATA

	//@cmember
	/* Defines a measurement on the output device. */
	OD_UNIT_OF_MEASURE m_scaleFromUnits;
	//@cmember
	/* Defines a logical representation for the scale from value. */
	OD_UNIT_OF_MEASURE m_scaleToUnits;

// Overrides
protected:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODCanvasSizePage)
	protected:
	//@cmember
	/* Called on dialog initialization. */
	virtual BOOL OnInitDialog();
	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CODDrawingScalePage)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CODCoordinateMappingPage

//@class This property page contains mapping mode and extent values. The
// coordinate mapping defines how logical units are mapped to device units.
//@base public | CODMeasurePropPage
class CODCoordinateMappingPage : public CODMeasurePropPage
{
	DECLARE_DYNCREATE(CODCoordinateMappingPage)

// Construction
public:
	//@cmember
	/* Constructor. */
	CODCoordinateMappingPage(IODRuler* pIRuler = NULL);

	//@cmember
	/* Destructor. */
	~CODCoordinateMappingPage();

	//@cmember
	/* Initialize default values for the property page controls. */
	void SetDefaults();

	//@cmember
	/* Updates the static controls that display the size of one 
	   logical unit given the current coordinate mapping selected. */
	void UpdateLogUnitMeasure();

	//{{AFX_DATA(CODCoordinateMappingPage)
	enum { IDD = IDD_OD_COORDINATE_MAPPING_PAGE };
	//@cmember
	/* Combo box object for mapping mode. */
	CComboBox	m_cMappingMode;
	//@cmember
	/* Extent for X axis. */
	long	m_nXExtent;
	//@cmember
	/* Extent for Y axis. */
	long	m_nYExtent;
	//@cmember
	/* Logical extent for X axis. */
	long	m_nXLogExtent;
	//@cmember
	/* Logical extent for Y axis. */
	long	m_nYLogExtent;
	//@cmember
	/* Flag indicating if positive Y values are up or down (unused). */
	BOOL	m_bYAxisUp;
	//@cmember
	/* Static display of size of one logical unit on X axis. */
	CString m_strLogXUnitMeasure;
	//@cmember
	/* Static display of size of one logical unit on Y axis. */
	CString m_strLogYUnitMeasure;
	//}}AFX_DATA

	//@cmember
	/* Mapping mode value determined by combo box. */
	int m_nMapMode;

// Overrides
protected:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODCoordinateMappingPage)
	protected:
	//@cmember
	/* Called on dialog initialization. */
	virtual BOOL OnInitDialog();
	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//@cmember
	/* Get the combo box index of the given mapping mode. */
	int FindMapModeIdx(const int nMapMode);

	// Generated message map functions
	//{{AFX_MSG(CODCoordinateMappingPage)
	//@cmember
	/* Called when any of the extent values are changed. */
	afx_msg void OnChangeMapping();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CODMeasurePropSheet

//
// Flags to specify which property pages are displayed.
//
#define OD_CANVAS_SIZE_PAGE            0x01
#define OD_DRAWING_SCALE_PAGE          0x02
#define OD_COORDINATE_MAPPING_PAGE     0x04

//@class Dialog to set diagram size, unit of measure, drawing scale, and
// coordinate mapping information. This property sheet contains three
// pages. A page mask value can be passed into the constructor to
// determine which pages are displayed. By default, all three pages are
// visible.
//@base public | CDialog
//@base public | IODRuler
class CODMeasurePropSheet : public CPropertySheet, public IODRuler
{
// Construction
public:
	//@cmember
	/* Constructor. */
	CODMeasurePropSheet(UINT nIDCaption,
	                    CWnd *pParentWnd = NULL,
	                    UINT iSelectPage = 0,
	                    const int nPageMask = 0);

	//@cmember
	/* Constructor. */
	CODMeasurePropSheet(LPCTSTR pszCaption,
	                    CWnd *pParentWnd = NULL,
	                    UINT iSelectPage = 0,
	                    const int nPageMask = 0);

	//@cmember
	/* Destructor. */
	virtual ~CODMeasurePropSheet();

	//@cmember
	/* Creates a modal component property sheet. */
	virtual SEC_INT DoModal();
	//@cmember
	/* Creates a modeless component property sheet. */
	virtual BOOL Create(CWnd* pParentWnd = NULL, DWORD dwStyle = (DWORD)1, DWORD dwExStyle = 0);

	//@cmember
	/* Initialize default values for the property pages. */
	void SetDefaults();

	//////////////////////////////////////////////////////////////////////////////
	// IODRuler interface. This interface is implemented so that the property
	// pages can perform conversions against the current values in the property
	// sheet.

	//@cmember
	/* Sets the current unit of measure. */
	virtual void SetUnitOfMeasure(const OD_UNIT_OF_MEASURE units);
	//@cmember
	/* Gets the current unit of measure. */
	virtual OD_UNIT_OF_MEASURE GetUnitOfMeasure() const;
	//@cmember
	/* Sets a scaling factor for measurements. */
	virtual void SetMeasurementScale(const CODMeasure& scaleFrom, const CODMeasure& scaleTo);
	//@cmember
	/* Returns the ratio used to scale measurements. */
	virtual float GetScaleRatio() const;
	//@cmember
	/* Converts from real measurement to logical units. */
	virtual void MeasureToLog(const CODMeasure& measure, float& fLog, const BOOL bVertical = TRUE);
	//@cmember
	/* Converts from logical units to real measurement. */
	virtual void LogToMeasure(const float& fLog, CODMeasure& measure, const BOOL bVertical = TRUE);
	//@cmember
	/* Measure the width and height of a component. */
	virtual void MeasureSize(CODComponent* pComp, CODMeasure& width, CODMeasure& height);
	//@cmember
	/* Measure the position of a component. */
	virtual void MeasurePosition(CODComponent* pComp, CODMeasure& x, CODMeasure& y,
	                             const OD_CONTROL_POINT nControlPoint = OD_TOP_LEFT);

	//////////////////////////////////////////////////////////////////////////////
	// Get and set methods for data in property pages.

	//@cmember
	/* Set the mapping mode value in the coordinate mapping page. */
	void SetMapMode(const int nMapMode);
	//@cmember
	/* Get the mapping mode value in the coordinate mapping page. */
	int GetMapMode() const;

	//@cmember
	/* Set the extents value in the coordinate mapping page. */
	void SetExtents(const CSize& szExtents);
	//@cmember
	/* Get the extents value in the coordinate mapping page. */
	CSize GetExtents() const;

	//@cmember
	/* Set the logical extents value in the coordinate mapping page. */
	void SetLogExtents(const CSize& szLogExtents);
	//@cmember
	/* Get the logical extents value in the coordinate mapping page. */
	CSize GetLogExtents() const;

	//@cmember
	/* Set the diagram size value. */
	void SetCanvasSize(const CSize& szCanvas);
	//@cmember
	/* Get the diagram size value. */
	CSize GetCanvasSize();

	//@cmember
	/* Get the measurement scale values. */
	void GetMeasurementScale(CODMeasure& scaleFrom, CODMeasure& scaleTo);

	//@cmember
	/* Get the direction of the YAxis. */
	BOOL GetYAxisUp() const;

	//@cmember
	/* Set the direction of the YAxis*/
	void SetYAxisUp(BOOL bIsAxisUp);

// Attributes
public:
	//@cmember
	/* Mask that determines which pages are visible. */
	int m_nPageMask;
	//@cmember
	/* Canvas size property page. */
	CODCanvasSizePage* m_pCanvasSize;
	//@cmember
	/* Drawing scale property page. */
	CODDrawingScalePage* m_pDrawingScale;
	//@cmember
	/* Coordinate mapping property page. */
	CODCoordinateMappingPage* m_pCoordinateMapping;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODMeasurePropSheet)
	protected:
	//}}AFX_VIRTUAL

// Implementation
protected:
	//@cmember
	/* Initializes the property pages and adds them to the property sheet. */
	virtual void InitPages();
	
	// Generated message map functions
	//{{AFX_MSG(CODMeasurePropSheet)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODMEASUREPROPSHEET_H__

/////////////////////////////////////////////////////////////////////////////
