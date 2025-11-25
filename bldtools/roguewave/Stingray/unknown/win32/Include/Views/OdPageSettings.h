/////////////////////////////////////////////////////////////////////////////
//@doc CODPageSettings
//@module OdPageSettings.h | Interface of the <c CODPageSettings> class.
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
// <nl>Created: 2/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODPAGESETTINGS_H__
#define __ODPAGESETTINGS_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODPageSettings

//@class The page settings keep track of the current page settings for a
// diagram.
//@base public | CObject
class CODPageSettings : public CObject
{
	DECLARE_SERIAL(CODPageSettings)

public:
	//@cmember
	/* Constructor. */
	CODPageSettings();
	//@cmember
	/* Copy constructor. */
	CODPageSettings(const CODPageSettings& src);
	//@cmember
	/* Destructor. */
	virtual ~CODPageSettings();

	//@cmember
	/* Copies another page settings object. */
	CODPageSettings& operator=(const CODPageSettings& src);

	//@cmember
	/* Initialize page settings to match default printer. */
	void SetDefaults();
	//@cmember
	/* Set the printer's paper orientation. */
	void SetPaperOrientation(short dmNewOrientation);
	//@cmember
	/* Set the printer's paper size. */
	void SetPaperSize(short dmNewSize);
	//@cmember
	/* Sets the margins. */
	void SetMargins(const CRect& rcMargin);
	//@cmember
	/* Sets the unit of measure used by the page settings. */
	DWORD SetUnitMeasure(const DWORD dwUnitMeasure);

	//@cmember
	/* Gets the unit of measure used by the page settings. */
	DWORD GetUnitMeasure() const;
	//@cmember
	/* Gets the paper size. */
	void GetPaperSize(POINT& ptPaperSize);
	//@cmember
	/* Gets the paper size. */
	void GetPaperSize(int& nPaperWidth, int& nPaperHeight);
	//@cmember
	/* Gets the margins. */
	void GetMargins(CRect& rcMargin);
	//@cmember
	/* Gets the minimum value for the margins. */
	void GetMinMargins(CRect& rcMinMargin);

	//@cmember
	/* Get current printer information in CWinApp object. */
	void GetAppPrinter(CWinApp* pApp);
	//@cmember
	/* Set current printer information in CWinApp object. */
	void SetAppPrinter(CWinApp* pApp);
	//@cmember
	/* Change printer settings to match the given DEVNAMES structure. */
	void ChangePrinter(HGLOBAL hDevNames);
	//@cmember
	/* Test to see if the selected printer exists. */
	BOOL PrinterExists() const;
	//@cmember
	/* Check for valid printer and correct printer settings if necessary. */
	BOOL ValidatePrinter();

	//@cmember
	/* Get page setup information. */
	void GetPageSetupDlg(PAGESETUPDLG& pageSetupDlg);
	//@cmember
	/* Put page setup information. */
	void SetPageSetupDlg(const PAGESETUPDLG& pageSetupDlg);

	//@cmember
	/* Gets the print dialog information. */
	void GetPrintDlg(PRINTDLG& printDlg);
	//@cmember
	/* Gets the printing information. */
	void GetPrintInfo(CPrintInfo* pInfo);

	//@cmember
	/* Create a device context using the page and device settings. */
	HDC CreateDC();

	//@cmember
	/* Serializes the page settings. */
	virtual void Serialize(CArchive& ar);

protected:
	//@cmember
	/* Return a copy of the DEVNAMES structure. */
	HGLOBAL GetDevNames();
	//@cmember
	/* Copy the DEVNAMES structure into the page settings. */
	void SetDevNames(HGLOBAL hSrcDevNames);
	//@cmember
	/* Return a copy of the DEVMODE structure. */
	HGLOBAL GetDevMode();
	//@cmember
	/* Copy the DEVMODE structure into the page settings. */
	void SetDevMode(HGLOBAL hSrcDevMode);

	//@cmember
	/* Information for the page setup dialog. */
	PAGESETUPDLG m_pageSetupDlg;
};

/////////////////////////////////////////////////////////////////////////////
// Printer information

//@func Retrieve the physical margins from the current printer in the given
// CWinApp object.
void ODGetPrinterMargins(CWinApp* pApp, CRect& rcPrinterMargins,
                         const DWORD dwUnitMeasure = PSD_INHUNDREDTHSOFMILLIMETERS);

//@func Translate the OD_UNIT_OF_MEASURE into a Page Settings Dialog unit
// of measure.
DWORD ODUnitsToPSDUnits(const OD_UNIT_OF_MEASURE unitMeasure);

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPAGESETTINGS_H__

/////////////////////////////////////////////////////////////////////////////
