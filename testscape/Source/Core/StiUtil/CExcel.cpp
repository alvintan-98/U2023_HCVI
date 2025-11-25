#include "stdafx.h"
#include "CExcel.h"


CExcel::CExcel ()
{
	pUnk = NULL;
    pDispApp = NULL;
	pDispWorkbooks = NULL;
    pDispWorkbook = NULL;
    pDispWorksheets = NULL;
    pDispWorksheet = NULL;
    pDispRange = NULL;

	ErrDisplay = false;

    //Initialize the COM libraries
    ::CoInitialize(NULL);
}

CExcel::~CExcel ()
{
    if (pDispApp) pDispApp->Release();
	if (pDispWorkbooks) pDispWorkbooks->Release();
    if (pDispWorkbook) pDispWorkbook->Release();
    if (pDispWorksheets) pDispWorksheets->Release();
    if (pDispWorksheet) pDispWorksheet->Release();
    if (pDispRange) pDispRange->Release();
	if (pUnk) pUnk->Release();

	::CoUninitialize();
}

void CExcel::DiplayErrors ( bool visible )
{
	ErrDisplay = visible;
}

void CExcel::ErrorHandler (HRESULT hr, EXCEPINFO excep)
{
	if (!ErrDisplay)
		return;

    if(hr==DISP_E_EXCEPTION)
    {
        char errDesc[512];
        char errMsg[512];
		if ( excep.bstrDescription )
			wcstombs(errDesc, excep.bstrDescription, 512);
		else
			sprintf (errDesc, "Unknown Error");

        sprintf(errMsg, "Run-time error %d:\n\n %s", 
                excep.scode & 0x0000FFFF,  //Lower 16-bits of SCODE
                errDesc);                  //Text error description
        ::MessageBox(NULL, errMsg, "Server Error", MB_SETFOREGROUND | 
                     MB_OK);
    }
    else
    {
        LPVOID lpMsgBuf;
        ::FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | 
                        FORMAT_MESSAGE_FROM_SYSTEM | 
                        FORMAT_MESSAGE_IGNORE_INSERTS, NULL, hr,
                        MAKELANGID(LANG_NEUTRAL, 
                        SUBLANG_DEFAULT),(LPTSTR) &lpMsgBuf,
                        0, NULL);
        ::MessageBox(NULL, (LPCTSTR)lpMsgBuf, "COM Error", 
                     MB_OK | MB_SETFOREGROUND);
        ::LocalFree( lpMsgBuf );
    }

}

#ifdef UNICODE
OLECHAR* CExcel::ConvertToUnicode(const char FAR* szA)
{
  return szA; 
}

#else
OLECHAR* CExcel::ConvertToUnicode(const char FAR* szA)
{
  static OLECHAR achW[STRCONVERT_MAXLEN]; 

  MultiByteToWideChar(CP_ACP, 0, szA, -1, achW, STRCONVERT_MAXLEN);  
  return achW; 
}
#endif

bool CExcel::Connect ()
{
    // Create an instance of the Excel application and obtain the 
    // pointer to the application's IDispatch interface.

	if (pUnk)
	{
		if ( ErrDisplay )
			::MessageBox(NULL, "Already Connected to Excel.", "Error", 0x10010);

		return false;
	}

    CLSID clsid;
    CLSIDFromProgID (L"Excel.Application", &clsid);  

    HRESULT hr = ::CoCreateInstance( clsid, NULL, CLSCTX_SERVER,
                                     IID_IUnknown, (void**) &pUnk);
	if ( FAILED(hr) )
	{      
		if ( ErrDisplay )
			::MessageBox(NULL, "CLSIDFromProgID() failed", "Error", 0x10010);

		return false;
	}

	if (pDispApp) pDispApp->Release();

    hr = pUnk->QueryInterface(IID_IDispatch, (void**)&pDispApp);
	if ( FAILED(hr) )
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Excel not registered properly", "Error", 0x10010);

      return false;
    }

	OLECHAR FAR* szFunction;
	VARIANT vResult;
	EXCEPINFO excep;

    // Get IDispatch* for the Documents collection object
	DISPID dispid_Workbooks;
	DISPPARAMS dpNoArgs = {NULL, NULL, 0, 0};

    szFunction = OLESTR("Workbooks");
    hr = pDispApp->GetIDsOfNames (IID_NULL, &szFunction, 1, 
                                  LOCALE_USER_DEFAULT, &dispid_Workbooks);

    hr = pDispApp->Invoke (dispid_Workbooks, IID_NULL, 
                           LOCALE_USER_DEFAULT, DISPATCH_PROPERTYGET, 
                           &dpNoArgs, &vResult, &excep, NULL);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

	if (pDispWorkbooks) pDispWorkbooks->Release();

    pDispWorkbooks = vResult.pdispVal;

	return true;
}

bool CExcel::NewWorkbook (int worksheetsNum)
{
	if (!pDispWorkbooks || !pDispApp)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Not interfacing with Excel.", "Error", 0x10010);

	  return false;
	}

	if (worksheetsNum <= 0)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "NumberOfWorksheets must be positive.", "Error", 0x10010);

	  return false;
	}

	OLECHAR FAR* szFunction;
	VARIANT vResult;
	EXCEPINFO excep;
	DISPPARAMS dpNoArgs = {NULL, NULL, 0, 0};
	HRESULT hr;

	// Invoke the Add method on the Workbooks collection object
    // to create a new workbook in Excel
	DISPID dispid_AppNewNumSheets;
	int NewNumOfSheets;

	szFunction = OLESTR("SheetsInNewWorkbook");
    hr = pDispApp->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                 LOCALE_USER_DEFAULT, 
                                 &dispid_AppNewNumSheets);

    hr = pDispApp->Invoke(dispid_AppNewNumSheets, IID_NULL, 
                          LOCALE_USER_DEFAULT, DISPATCH_PROPERTYGET, 
                          &dpNoArgs, &vResult, &excep, NULL);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

	NewNumOfSheets = (int) vResult.dblVal;

	if ( NewNumOfSheets != worksheetsNum )	// Set Number of sheets for new Workbook
	{
		VARIANT vArgs[1];
		DISPPARAMS dp;
		DISPID dispid_put = DISPID_PROPERTYPUT;

		vArgs[0].vt = VT_R8;
		vArgs[0].dblVal = (double) worksheetsNum;
	 	dp.rgdispidNamedArgs = &dispid_put;
		dp.cArgs = 1;
		dp.cNamedArgs = 1;
		dp.rgvarg = vArgs;

		hr = pDispApp->Invoke(dispid_AppNewNumSheets, IID_NULL, 
							  LOCALE_USER_DEFAULT, DISPATCH_PROPERTYPUT, 
							  &dp, &vResult, &excep, NULL);

		if (FAILED(hr))
		{
			ErrorHandler(hr, excep);
			return false;
		}
	}


	DISPID dispid_WorkbookAdd;

    szFunction = OLESTR("Add");
    hr = pDispWorkbooks->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                       LOCALE_USER_DEFAULT, 
                                       &dispid_WorkbookAdd);

    hr = pDispWorkbooks->Invoke(dispid_WorkbookAdd, IID_NULL, 
                           LOCALE_USER_DEFAULT, DISPATCH_METHOD, 
                           &dpNoArgs, &vResult, &excep, NULL);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

    if (pDispWorkbook) pDispWorkbook->Release();

    pDispWorkbook = vResult.pdispVal;

	if ( NewNumOfSheets != worksheetsNum )	// Reset Number of sheets for new Workbook
	{
		VARIANT vArgs[1];
		DISPPARAMS dp;
		DISPID dispid_put = DISPID_PROPERTYPUT;

		vArgs[0].vt = VT_R8;
		vArgs[0].dblVal = (double) NewNumOfSheets;
	 	dp.rgdispidNamedArgs = &dispid_put;
		dp.cArgs = 1;
		dp.cNamedArgs = 1;
		dp.rgvarg = vArgs;

		hr = pDispApp->Invoke(dispid_AppNewNumSheets, IID_NULL, 
							  LOCALE_USER_DEFAULT, DISPATCH_PROPERTYPUT, 
							  &dp, &vResult, &excep, NULL);

		if (FAILED(hr))
		{
			ErrorHandler(hr, excep);
			return false;
		}
	}

    // Get IDispatch* for the Selection object
	DISPID dispid_Worksheets;

    szFunction = OLESTR("Worksheets");
    hr = pDispWorkbook->GetIDsOfNames (IID_NULL, &szFunction, 1, 
                                       LOCALE_USER_DEFAULT, &dispid_Worksheets);

    hr = pDispWorkbook->Invoke (dispid_Worksheets, IID_NULL, LOCALE_USER_DEFAULT,
                                DISPATCH_PROPERTYGET, &dpNoArgs, &vResult, 
                                &excep, NULL);
    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

    if (pDispWorksheets) pDispWorksheets->Release();

    pDispWorksheets = vResult.pdispVal;


// 	// Make Workbook Visible
// 
// 	szFunction = OLESTR("Visible");
// 	DISPID dispid_WorkbookVisible;
// 	
//     hr = pDispWorkbook->GetIDsOfNames(IID_NULL, &szFunction, 1, 
//                                       LOCALE_USER_DEFAULT, 
//                                       &dispid_WorkbookVisible);
// 
// 
//     VARIANT vArgsV[1];
//     DISPPARAMS dpV;
// 	DISPID dispid_put = DISPID_PROPERTYPUT;
// 
//     vArgsV[0].vt = VT_I4;
//     vArgsV[0].intVal = (int) TRUE;
//  	dpV.rgdispidNamedArgs = &dispid_put;
//     dpV.cArgs = 1;
//     dpV.cNamedArgs = 1;
//     dpV.rgvarg = vArgsV;
//     	
// 	hr = pDispWorkbook->Invoke (dispid_WorkbookVisible, IID_NULL, 
//                                  LOCALE_USER_DEFAULT, DISPATCH_PROPERTYPUT, 
//                                  &dpV, NULL, &excep, NULL);
//     if (FAILED(hr))
//     {
//         ErrorHandler(hr, excep);
// 		return false;
//     }


	return true;
}

bool CExcel::OpenWorkbook (const char * filename)
{
	if (!pDispWorkbooks)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Not interfacing with Excel.", "Error", 0x10010);

	  return false;
	}

	OLECHAR FAR* szFunction;
	VARIANT vResult;
	EXCEPINFO excep;
	DISPPARAMS dpNoArgs = {NULL, NULL, 0, 0};

	// Invoke the Open method on the Workbooks collection object
    // to open a workbook in Excel
	DISPID dispid_WorkbookOpen;

    szFunction = OLESTR("Open");
    HRESULT hr = pDispWorkbooks->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                               LOCALE_USER_DEFAULT, 
                                               &dispid_WorkbookOpen);

    VARIANT vArgs[1];
    DISPPARAMS dp;

	BSTR Name;

    Name = ::SysAllocString(ConvertToUnicode(filename));

    vArgs[0].vt = VT_BSTR;
    vArgs[0].bstrVal = Name;
    dp.cArgs = 1;
    dp.cNamedArgs = 0;
    dp.rgvarg = vArgs;

    hr = pDispWorkbooks->Invoke(dispid_WorkbookOpen, IID_NULL, 
                                LOCALE_USER_DEFAULT, DISPATCH_METHOD, 
                                &dp, &vResult, &excep, NULL);

	::SysFreeString(Name);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

    if (pDispWorkbook) pDispWorkbook->Release();

    pDispWorkbook = vResult.pdispVal;

    // Get IDispatch* for the Selection object
	DISPID dispid_Worksheets;

    szFunction = OLESTR("Worksheets");
    hr = pDispWorkbook->GetIDsOfNames (IID_NULL, &szFunction, 1, 
                                       LOCALE_USER_DEFAULT, &dispid_Worksheets);

    hr = pDispWorkbook->Invoke (dispid_Worksheets, IID_NULL, LOCALE_USER_DEFAULT,
                                DISPATCH_PROPERTYGET, &dpNoArgs, &vResult, 
                                &excep, NULL);
    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

    if (pDispWorksheets) pDispWorksheets->Release();

    pDispWorksheets = vResult.pdispVal;

	return true;
}

bool CExcel::DiscardWorkbook ()
{
	if (!pDispWorkbook)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Workbook is not created.", "Error", 0x10010);

	  return false;
	}

	OLECHAR FAR* szFunction = OLESTR("Saved");
	DISPID dispid_WorkbookSaved;
	EXCEPINFO excep;

    HRESULT hr = pDispWorkbook->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                              LOCALE_USER_DEFAULT, 
                                              &dispid_WorkbookSaved);

    VARIANT vArgs[1];
    DISPPARAMS dp;
	DISPID dispid_put = DISPID_PROPERTYPUT;

    vArgs[0].vt = VT_BOOL;      
    vArgs[0].boolVal = TRUE;            
 	dp.rgdispidNamedArgs = &dispid_put;
    dp.cArgs = 1;
    dp.cNamedArgs = 1;
    dp.rgvarg = vArgs;
    
	
	hr = pDispWorkbook->Invoke (dispid_WorkbookSaved, IID_NULL, 
                                LOCALE_USER_DEFAULT, DISPATCH_PROPERTYPUT, 
                                &dp, NULL, &excep, NULL);
    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

	return true;
}

bool CExcel::Disconnect()
{
	if (!pDispApp)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Not Connected to Excel.", "Error", 0x10010);

	  return false;
	}

	DISPPARAMS dpNoArgs = {NULL, NULL, 0, 0};
	OLECHAR FAR* szFunction = OLESTR("Quit");
	DISPID dispid_Quit;
	EXCEPINFO excep;

    HRESULT hr = pDispApp->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                         LOCALE_USER_DEFAULT, &dispid_Quit);
    hr = pDispApp->Invoke (dispid_Quit, IID_NULL, 
                           LOCALE_USER_DEFAULT, DISPATCH_METHOD,
                           &dpNoArgs, NULL, &excep, NULL);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

	pUnk->Release();

	return true;
}

bool CExcel::SaveAs(const char * filename)
{
	if (!pDispWorkbook)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Workbook is not created.", "Error", 0x10010);

	  return false;
	}

    //Set up the DISPPARAMS for the SaveAs method
	DISPID dispid_SaveAs;
	EXCEPINFO excep;

    VARIANT vArgsSaveAs[6];
    DISPPARAMS dpSaveAs;
    dpSaveAs.cArgs = 6;
    dpSaveAs.cNamedArgs = 0;
    dpSaveAs.rgvarg = vArgsSaveAs;

	BSTR FileName;
    BSTR bstrEmptyString;
    bstrEmptyString = ::SysAllocString(OLESTR(""));

    VARIANT vFalse;
    vFalse.vt = VT_BOOL;
    vFalse.boolVal = FALSE;

    FileName = ::SysAllocString(ConvertToUnicode(filename));
    vArgsSaveAs[5].vt = VT_BSTR;
    vArgsSaveAs[5].bstrVal = FileName;
    vArgsSaveAs[4].vt = VT_I2;
    vArgsSaveAs[4].lVal = -4143;
    vArgsSaveAs[3].vt = VT_BSTR;
    vArgsSaveAs[3].bstrVal = bstrEmptyString;
    vArgsSaveAs[2].vt = VT_BSTR;
    vArgsSaveAs[2].bstrVal = bstrEmptyString;
    vArgsSaveAs[1].vt = VT_BOOL;
    vArgsSaveAs[1].boolVal = FALSE;
    vArgsSaveAs[0].vt = VT_BOOL;
    vArgsSaveAs[0].boolVal = FALSE;

    //Invoke the SaveAs method
    OLECHAR FAR* szFunction = OLESTR("SaveAs");
    HRESULT hr = pDispWorkbook->GetIDsOfNames(IID_NULL, &szFunction, 1,
                                              LOCALE_USER_DEFAULT,
                                              &dispid_SaveAs);
    hr = pDispWorkbook->Invoke(dispid_SaveAs, IID_NULL,
                               LOCALE_USER_DEFAULT, DISPATCH_METHOD,
                               &dpSaveAs, NULL, &excep, NULL);
    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

    ::SysFreeString(bstrEmptyString);
	::SysFreeString(FileName);

	return true;
}

bool CExcel::SelectWorksheet (int index)
{
	if (!pDispWorksheets /* || !pDispWorkbook */)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Workbook is not created.", "Error", 0x10010);

	  return false;
	}

	EXCEPINFO excep;
	DISPPARAMS dpNoArgs = {NULL, NULL, 0, 0};
    VARIANT vArgsSelect[1];
    DISPPARAMS dpSelect;
	VARIANT vResult;
	DISPID dispid_WorksheetSelect;

    vArgsSelect [0].vt = VT_I4;
    vArgsSelect [0].intVal = (int) index;
    dpSelect.cArgs = 1;
    dpSelect.cNamedArgs = 0;
    dpSelect.rgvarg = vArgsSelect;

    OLECHAR FAR* szFunction = OLESTR("Item");
    HRESULT hr = pDispWorksheets->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                                LOCALE_USER_DEFAULT, 
                                                &dispid_WorksheetSelect);
    hr = pDispWorksheets->Invoke(dispid_WorksheetSelect, IID_NULL, 
                                 LOCALE_USER_DEFAULT, DISPATCH_PROPERTYGET, 
                                 &dpSelect, &vResult, &excep, NULL);


    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

    if (pDispWorksheet) pDispWorksheet->Release();

    pDispWorksheet = vResult.pdispVal;

	return true;
}

bool CExcel::SelectWorksheet (const char * name)
{
	if (!pDispWorksheets || !pDispWorkbook)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Workbook is not created.", "Error", 0x10010);

	  return false;
	}

	EXCEPINFO excep;
	DISPPARAMS dpNoArgs = {NULL, NULL, 0, 0};
    VARIANT vArgsSelect[1];
    DISPPARAMS dpSelect;
	VARIANT vResult;
	DISPID dispid_WorksheetSelect;

	BSTR WorksheetName;
    WorksheetName = ::SysAllocString(ConvertToUnicode(name));

    vArgsSelect [0].vt = VT_BSTR;
    vArgsSelect [0].bstrVal = WorksheetName;;
    dpSelect.cArgs = 1;
    dpSelect.cNamedArgs = 0;
    dpSelect.rgvarg = vArgsSelect;

    OLECHAR FAR* szFunction = OLESTR("Item");
    HRESULT hr = pDispWorksheets->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                                LOCALE_USER_DEFAULT, 
                                                &dispid_WorksheetSelect);
    hr = pDispWorksheets->Invoke(dispid_WorksheetSelect, IID_NULL, 
                                 LOCALE_USER_DEFAULT, DISPATCH_METHOD, 
                                 &dpSelect, &vResult, &excep, NULL);

	::SysFreeString (WorksheetName);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

    if (pDispWorksheet) pDispWorksheet->Release();

    pDispWorksheet = vResult.pdispVal;

	return true;
}

bool CExcel::NewWorksheet ()
{
	if (!pDispWorksheets || !pDispWorkbook)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Workbook is not created.", "Error", 0x10010);

	  return false;
	}

	EXCEPINFO excep;
	DISPPARAMS dpNoArgs = {NULL, NULL, 0, 0};
	VARIANT vResult;
	DISPID dispid_WorksheetAdd;

    OLECHAR FAR* szFunction = OLESTR("Add");
    HRESULT hr = pDispWorksheets->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                                LOCALE_USER_DEFAULT, 
                                                &dispid_WorksheetAdd);
    hr = pDispWorksheets->Invoke(dispid_WorksheetAdd, IID_NULL, 
                                 LOCALE_USER_DEFAULT, DISPATCH_METHOD, 
                                 &dpNoArgs, &vResult, &excep, NULL);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

    if (pDispWorksheet) pDispWorksheet->Release();

    pDispWorksheet = vResult.pdispVal;

	return true;
}

bool CExcel::SetWorksheetName (const char * name)
{
	if (!pDispWorksheet)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Worksheet is not selected.", "Error", 0x10010);

	  return false;
	}

	OLECHAR FAR* szFunction = OLESTR("Name");
	DISPID dispid_WorksheetName;
	EXCEPINFO excep;

    HRESULT hr = pDispWorksheet->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                               LOCALE_USER_DEFAULT, 
                                               &dispid_WorksheetName);


	BSTR WorksheetName;
    VARIANT vArgs[1];
    DISPPARAMS dp;
	DISPID dispid_put = DISPID_PROPERTYPUT;

    WorksheetName = ::SysAllocString(ConvertToUnicode(name));
    vArgs[0].vt = VT_BSTR;      
    vArgs[0].bstrVal = WorksheetName;            
 	dp.rgdispidNamedArgs = &dispid_put;
    dp.cArgs = 1;
    dp.cNamedArgs = 1;
    dp.rgvarg = vArgs;
    
	
	hr = pDispWorksheet->Invoke (dispid_WorksheetName, IID_NULL, 
                                 LOCALE_USER_DEFAULT, DISPATCH_PROPERTYPUT, 
                                 &dp, NULL, &excep, NULL);

	::SysFreeString(WorksheetName);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

	return true;
}

bool CExcel::SetWorksheetVisibility (xlSheetVisibility type)
{
	if (!pDispWorksheet)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Worksheet is not selected.", "Error", 0x10010);

	  return false;
	}

	OLECHAR FAR* szFunction = OLESTR("Visible");
	DISPID dispid_WorksheetVisible;
	EXCEPINFO excep;

    HRESULT hr = pDispWorksheet->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                               LOCALE_USER_DEFAULT, 
                                               &dispid_WorksheetVisible);


    VARIANT vArgs[1];
    DISPPARAMS dp;
	DISPID dispid_put = DISPID_PROPERTYPUT;

    vArgs[0].vt = VT_I4;
    vArgs[0].intVal = (int) type;
 	dp.rgdispidNamedArgs = &dispid_put;
    dp.cArgs = 1;
    dp.cNamedArgs = 1;
    dp.rgvarg = vArgs;
    	
	hr = pDispWorksheet->Invoke (dispid_WorksheetVisible, IID_NULL, 
                                 LOCALE_USER_DEFAULT, DISPATCH_PROPERTYPUT, 
                                 &dp, NULL, &excep, NULL);
    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

	return true;
}

bool CExcel::ProtectWorksheet (const bool protection, const char * password )
{
	if (!pDispWorksheet)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Worksheet is not selected.", "Error", 0x10010);

	  return false;
	}

	OLECHAR FAR* szFunction;

	if ( protection ) 
		szFunction = OLESTR("Protect");
	else
		szFunction = OLESTR("Unprotect");

	DISPID dispid_WorksheetProtect;
	EXCEPINFO excep;

    HRESULT hr = pDispWorksheet->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                               LOCALE_USER_DEFAULT, 
                                               &dispid_WorksheetProtect);

	BSTR Password;
    VARIANT vArgs[1];
    DISPPARAMS dp;

	if ( password == NULL || !password )
		Password = ::SysAllocString(OLESTR(""));
	else
		Password = ::SysAllocString(ConvertToUnicode(password));

    vArgs[0].vt = VT_BSTR;      
    vArgs[0].bstrVal = Password;            
    dp.cArgs = 1;
    dp.cNamedArgs = 0;
    dp.rgvarg = vArgs;
    
	
	hr = pDispWorksheet->Invoke (dispid_WorksheetProtect, IID_NULL, 
                                 LOCALE_USER_DEFAULT, DISPATCH_METHOD, 
                                 &dp, NULL, &excep, NULL);

	::SysFreeString (Password);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

	return true;
}

bool CExcel::SelectCells (const char * cellRange)
{
	if (!pDispWorksheet)
	{
	  if ( ErrDisplay )
		::MessageBox(NULL, "Worksheet is not selected.", "Error", 0x10010);

	  return false;
	}

	if ( !cellRange || cellRange == NULL )
	{
		if ( !pDispRange )
		{
		  if ( ErrDisplay )
			::MessageBox(NULL, "CellRange is not selected.", "Error", 0x10010);

		  return false;
		}

		return true;
	}
	
	DISPID dispid_Range;
    OLECHAR FAR* szFunction = OLESTR("Range");
    HRESULT hr = pDispWorksheet->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                               LOCALE_USER_DEFAULT, 
                                               &dispid_Range);

    VARIANT vArgsRange[1];
    DISPPARAMS dpRange;
	EXCEPINFO excep;
	VARIANT vResult;

	BSTR Cell;

    Cell = ::SysAllocString(ConvertToUnicode(cellRange));

    vArgsRange [0].vt = VT_BSTR;
    vArgsRange [0].bstrVal = Cell;
    dpRange.cArgs = 1;
    dpRange.cNamedArgs = 0;
    dpRange.rgvarg = vArgsRange;
	
	hr = pDispWorksheet->Invoke (dispid_Range, IID_NULL, 
                                 LOCALE_USER_DEFAULT, DISPATCH_PROPERTYGET, 
                                 &dpRange, &vResult, &excep, NULL);

	::SysFreeString (Cell);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

    if (pDispRange) pDispRange->Release();

	pDispRange = vResult.pdispVal;

	return true;
}

bool CExcel::SetCellsValue   (const char * cellRange, const char * value)
{
	if (!SelectCells(cellRange))
		return false;

	DISPID dispid_Value;
    OLECHAR FAR* szFunction = OLESTR("Value");
    HRESULT hr = pDispRange->GetIDsOfNames(IID_NULL, &szFunction, 1, 
                                           LOCALE_USER_DEFAULT, 
                                           &dispid_Value);

    VARIANT vArgs[1];
    DISPPARAMS dp;
	DISPID dispid_put = DISPID_PROPERTYPUT;
	EXCEPINFO excep;

 	BSTR DVal;

    DVal = ::SysAllocString(ConvertToUnicode(value));

    vArgs[0].vt = VT_BSTR;
    vArgs[0].bstrVal = DVal;
 	dp.rgdispidNamedArgs = &dispid_put;
    dp.cArgs = 1;
    dp.cNamedArgs = 1;
    dp.rgvarg = vArgs;
    
	
	hr = pDispRange->Invoke (dispid_Value, IID_NULL, 
                             LOCALE_USER_DEFAULT, DISPATCH_PROPERTYPUT, 
                             &dp, NULL, &excep, NULL);
	
	::SysFreeString(DVal);

    if (FAILED(hr))
    {
        ErrorHandler(hr, excep);
		return false;
    }

	return true;
}

//	bool GetCellsValue   (char * cellRange, char * value); // Returns value of Top-Left most cell
//	bool LockCells       (char * cellRange, bool   lock ); // Prevents cells from being modified in protected worksheet
//	bool HideCellsValues (char * cellRange, bool   hide ); // Prevents cell values from being seen in protected worksheet

char * CExcel::CellRange (char * buffer, const int col1, const int row1, const int col2, const int row2)
{
	char temp[6] = "\0\0\0\0\0";

	buffer[0] = '\0';

	if ( col1 <= 0 || row1 <= 0)
		return NULL;


	if ( col1 <= ('Z'-'A'+1) )
		temp[0] = 'A' + col1 - 1;
	else if ( col1 <= 230 ) // 'IV'
	{
		temp[0] = 'A' + ( ( col1 - 1 ) / ('Z'-'A'+1) ) - 1;
		temp[1] = 'A' + ( ( col1 - 1 ) % ('Z'-'A'+1) );
	}
	else
		return NULL;

	sprintf (buffer, "%s%d", temp, row1);

	if ( col2 <= 0 || row2 <= 0)
		return buffer;


	temp[0] = temp[1] = '\0';

	if ( col2 <= ('Z'-'A'+1) )
		temp[0] = 'A' + col2 - 1;
	else if ( col2 <= 230 ) // 'IV'
	{
		temp[0] = 'A' + ( ( col2 - 1 ) / ('Z'-'A'+1) ) - 1;
		temp[1] = 'A' + ( ( col2 - 1 ) % ('Z'-'A'+1) );
	}
	else
		return NULL;

	sprintf (buffer, "%s:%s%d", buffer, temp, row2);

	return buffer;
}

char * CExcel::CellRange (char * buffer, const char * col1, const int row1, const char * col2, const int row2)
{
	buffer[0] = '\0';

	if ( !col1 || col1 == NULL || row1 <= 0)
		return NULL;

	sprintf (buffer, "%s%d", col1, row1);

	if ( !col2 || col2 == NULL || row2 <= 0)
		return buffer;

	sprintf (buffer, "%s:%s%d", buffer, col2, row2);

	return buffer;
}
