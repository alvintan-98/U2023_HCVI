/////////////////////////////////////////////////////////////////////////////
//@doc CODGridDlg
//@module OdGridDlg.h | Interface of the <c CODGridDlg> class.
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
// <nl>Created: 11/97
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODGRIDDLG_H__
#define __ODGRIDDLG_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODGridDlg

//@class Grid settings dialog.
//@base public | CDialog
class CODGridDlg : public CDialog
{
// Construction
public:
	//@cmember
	/* Standard constructor. */
	CODGridDlg(CWnd* pParent = NULL);

// Dialog Data
protected:
	//@cmember,menum
	/* Grid settings dialog resource ID. */
	enum {
		IDD = IDD_OD_GRID_PROPS   //@@emem ID of grid settings dialog resource.
	};

	//{{AFX_DATA(CODGridDlg)
	//@cmember
	/* Non-zero if the grid is visible. */
	BOOL	m_bGridVisible;
	//@cmember
	/* Non-zero if snap to grid is on. */
	BOOL	m_bSnapToGrid;
	//@cmember
	/* Non-zero if angle snap is on. */
	BOOL	m_bAngleSnap;
	//@cmember
	/* The horizontal grid spacing. */
	float	m_fGridSpacingX;
	//@cmember
	/* The vertical grid spacing. */
	float	m_fGridSpacingY;
	//@cmember
	/* The grid color well button. */
	sfl::SECWellButton m_btnGridColor;
	//}}AFX_DATA

	//@cmember
	/* Unit of measurement for the grid. */
	OD_UNIT_OF_MEASURE m_units;
	//@cmember
	/* Minimum spacing value. */
	CODMeasure m_minSpacing;
	//@cmember
	/* Maximum spacing value. */
	CODMeasure m_maxSpacing;

public:
	//@cmember
	/* Sets the unit of measure for the grid. */
	void SetUnitOfMeasure(const OD_UNIT_OF_MEASURE units);

	//@cmember
	/* Returns TRUE if the grid is visible. */
	BOOL GetGridVisible() const;
	//@cmember
	/* Shows or hides the grid. */
	void SetGridVisible(const BOOL bGridVisible);

	//@cmember
	/* Returns non-zero if snap to grid is on. */
	BOOL GetSnapToGrid() const;
	//@cmember
	/* Turns on or off snap to grid. */
	void SetSnapToGrid(const BOOL bSnapToGrid);

	//@cmember
	/* Returns non-zero if angle snap is on. */
	BOOL GetAngleSnap() const;
	//@cmember
	/* Turns on or off angle snap. */
	void SetAngleSnap(const BOOL bAngleSnap);

	//@cmember
	/* Returns the horizontal grid spacing, in inches. */
	float GetHorizontalGridSpacing() const;
	//@cmember
	/* Sets the horizontal grid spacing. */
	void SetHorizontalGridSpacing(const float fGridSpacingX);

	//@cmember
	/* Returns the vertical grid spacing, in inches. */
	float GetVerticalGridSpacing() const;
	//@cmember
	/* Sets the vertical grid spacing. */
	void SetVerticalGridSpacing(const float fGridSpacingY);

	//@cmember
	/* Returns the grid color. */
	COLORREF GetGridColor() const;
	//@cmember
	/* Sets the grid color. */
	void SetGridColor(const COLORREF crColor);

	//@cmember
	/* Set the minimum grid spacing value. */
	void SetMinSpacing(const CODMeasure& minSpacing);
	//@cmember
	/* Set the maximum grid spacing value. */
	void SetMaxSpacing(const CODMeasure& maxSpacing);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODGridDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CODGridDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CODGridDlg inline methods

//@mfunc Gets grid-visible selection.
//@rdesc Non-zero if user selected visible grid.
inline BOOL CODGridDlg::GetGridVisible() const
{
	return m_bGridVisible;
}

//@mfunc Sets grid-visible selection.
//@rdesc void
//@parm Non-zero to select visible grid.
inline void CODGridDlg::SetGridVisible(const BOOL bGridVisible)
{
	m_bGridVisible = bGridVisible;
}

//@mfunc Gets snap-to-grid selection.
//@rdesc Non-zero if user selected snap-to-grid.
inline BOOL CODGridDlg::GetSnapToGrid() const
{
	return m_bSnapToGrid;
}

//@mfunc Sets snap-to-grid selection.
//@rdesc void
//@parm Non-zero to select snap-to-grid.
inline void CODGridDlg::SetSnapToGrid(const BOOL bSnapToGrid)
{
	m_bSnapToGrid = bSnapToGrid;
}

//@mfunc Gets the angle-snap selection.
//@rdesc Non-zero if angle-snap selected.
inline BOOL CODGridDlg::GetAngleSnap() const
{
	return m_bAngleSnap;
}

//@mfunc Sets the angle-snap selection.
//@rdesc void
//@parm Non-zero to select angle-snap.
inline void CODGridDlg::SetAngleSnap(const BOOL bAngleSnap)
{
	m_bAngleSnap = bAngleSnap;
}

//@mfunc Gets vertical grid spacing selection.
//@rdesc The vertical grid spacing selection.
inline float CODGridDlg::GetVerticalGridSpacing() const
{
	return m_fGridSpacingY;
}

//@mfunc Sets vertical grid spacing selection.
//@rdesc void
//@parm The vertical grid spacing selection.
inline void CODGridDlg::SetVerticalGridSpacing(const float fGridSpacingY)
{
	m_fGridSpacingY = fGridSpacingY;
}

//@mfunc Gets horizontal grid spacing selection.
//@rdesc The horizontal grid spacing selection.
inline float CODGridDlg::GetHorizontalGridSpacing() const
{
	return m_fGridSpacingX;
}

//@mfunc Sets horizontal grid spacing selection.
//@rdesc void
//@parm The horizontal grid spacing selection.
inline void CODGridDlg::SetHorizontalGridSpacing(const float fGridSpacingX)
{
	m_fGridSpacingX = fGridSpacingX;
}

//@mfunc Gets the selected grid color.
//@rdesc The selected grid color.
inline COLORREF CODGridDlg::GetGridColor() const
{
	return m_btnGridColor.GetColor();
}

//@mfunc Sets the selected grid color.
//@rdesc void
//@parm The grid color.
inline void CODGridDlg::SetGridColor(const COLORREF crColor)
{
	m_btnGridColor.SetColor(crColor);
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODGRIDDLG_H__

/////////////////////////////////////////////////////////////////////////////
