#ifndef CExcelClass
#define CExcelClass

#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes

#define STRCONVERT_MAXLEN 500

typedef enum
{
	xlSheetVisible		= -1,
	xlSheetHidden		=  0,
	xlSheetVeryHidden	=  2	// Cannot be unhide manually from Excel
} xlSheetVisibility;

class CExcel
{
public:

	CExcel ();
	~CExcel ();

	void DiplayErrors (const bool visible );		// Enables/Disables Error Message boxes (good for debugging)

	bool Connect ();		// Establish Interface with Excel and creates instance
	bool Disconnect ();		// Removes Excel Instance

	bool NewWorkbook (const int worksheetsNum);	// Creates new workbook
	bool OpenWorkbook (const char * filename);	// Opens Workbook from file
	bool DiscardWorkbook ();				// Marks Workbook "Saved" so Excel wouldn't prompt for saving upon Disconnect
	bool SaveAs(const char * filename);			// Saves Workbook As filename. Excel will prompt before overwritting the file

	bool SelectWorksheet (const int index);		// Selects Worksheet as current. No default.
	bool SelectWorksheet (const char * name);	// Selects Worksheet as current. No default.
	bool NewWorksheet ();					// Creates new Worksheet and sets it as current.
	bool SetWorksheetName (const char * name);	// Renames an active Worksheet
	bool SetWorksheetVisibility (const xlSheetVisibility type);	// Sets visibility of an active Worksheet
	bool ProtectWorksheet (bool protection, const char * password = NULL );	// Sets or Removes an active worksheet's protection

	bool SelectCells (const char * cellRange);	// Selects range of cells. If cellRange parameter in cells operation is NULL
											// last selected range will be used (any range functions with cellRange other
											// then NULL reselects range.

	bool SetCellsValue   (const char * cellRange, const char * value);
//	bool GetCellsValue   (char * cellRange, char * value); // Returns value of Top-Left most cell
//	bool LockCells       (char * cellRange, bool   lock ); // Prevents cells from being modified in protected worksheet
//	bool HideCellsValues (char * cellRange, bool   hide ); // Prevents cell values from being seen in protected worksheet

	char * CellRange (char * buffer, const int col1, const int row1, const int col2 = 0, const int row2 = 0);
	char * CellRange (char * buffer, const char * col1, const int row1, const char * col2 = NULL, const int row2 = 0);

protected:    

	void ErrorHandler (HRESULT hr, EXCEPINFO excep);
	OLECHAR* ConvertToUnicode(const char FAR* szA);
    
	IDispatch* pDispApp;		// Excel Application
	IDispatch* pDispWorkbooks;  // WorkBooks collection
    IDispatch* pDispWorkbook;   // Active WorkBook
    IDispatch* pDispWorksheets; // WorkSheets collection
    IDispatch* pDispWorksheet;  // Active WorkSheet
    IDispatch* pDispRange;      // Range object

    IUnknown* pUnk;				// Excel Application Interface

	bool ErrDisplay;
}; 

#endif
