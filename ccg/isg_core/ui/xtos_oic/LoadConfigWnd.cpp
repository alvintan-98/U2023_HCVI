// LoadConfigWnd.cpp : implementation file
//
#include <iostream>
#include <string.h>
#include "stdafx.h"
#include "oic.h"
#include "LotInform.h"
#include "LoadConfigWnd.h"
#include "HandlerSelectionDialog.h"
#include "ToolsEng.h"
#include <winbase.h>

#define _USE_OLD_IOSTREAMS

#include <fstream.h>
#include <iostream>	
//#include <iosfwd>

extern CoicApp theApp;
//  Datalog function DEFINITIONS

// CLoadConfigWnd

// Message Handler
BEGIN_MESSAGE_MAP(CLoadConfigWnd, CMDIChildWnd)
	//{{AFX_MSG_MAP(CMDIChildWnd)
	ON_WM_PAINT()
	ON_COMMAND(IDC_BUTTON_LOAD1, OnLoadProgramBtnPressed)
	ON_COMMAND(IDC_HANDLER_TYPE_BTN,OnLoadHandlerTypeBtnPressed)
	ON_COMMAND(IDC_BUTTON_UNLOAD_PRG,OnBnClickedUnloadBtn)
	ON_COMMAND(IDC_BUTTON_BIG_START,OnStartResumeBtnPressed)
	ON_CBN_SELCHANGE(IDC_COMBO_DATALOG_OPTS, OnDatalogOptsModify)
	ON_BN_CLICKED(IDC_EXIT, OnBnClickedExit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

CMenu NEAR CLoadConfigWnd::menu;     // menu for all HELLO windows

// CLoadConfigWnd

// Construction
BOOL CLoadConfigWnd::Create(LPCTSTR szTitle, LONG style /* = 0 */,
	const RECT& rect /* = rectDefault */,
	CMDIFrameWnd* parent /* = NULL */)
{
	// Setup the shared menu
	if (menu.m_hMenu == NULL)
		menu.LoadMenu(IDR_MAINFRAME);
	m_hMenuShared = menu.m_hMenu;

	// Register a custom WndClass and create a window.
	// This must be done because CHelloWnd has a custom icon.

	LPCTSTR lpszTestResultsClass =
		  AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW,
			LoadCursor(NULL, IDC_ARROW),
			(HBRUSH) (COLOR_WINDOW+1),
			LoadIcon(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_oicTYPE)));

	return CMDIChildWnd::Create(lpszTestResultsClass, szTitle, style, rect, parent);
}

IMPLEMENT_DYNCREATE(CLoadConfigWnd, CMDIChildWnd)

CLoadConfigWnd::CLoadConfigWnd()
{
	myCurrentRect = new CRect(600,1,1100,360); // 600,1,800,600
	CRect rectT3 = new CRect(800,1,1000,300);

	CRect rectT5 = new CRect(1,600,400,900);
	CRect rectT8 = new CRect(600,300,800,600);

	testDataBlock.m_totalTested = 0;
	testDataBlock.m_numPass = 0;
	testDataBlock.m_numFail = 0;
	testDataBlock.m_avg_testtime= 0.0;
	testDataBlock.m_total_testtime = 0.0;
	testDataBlock.m_ExpectedUpdateTime = 0.0;
	testDataBlock.m_cur_testtime = 0.0;
	btnTest_Mode = NULL;

	m_datalogOptionsCount=0;
	m_datalogOptionsDestList[0]=NULL;

	currentTestTime = new CTime(0,0);
	ptrLoadBtn = NULL;
	handlerTypeBtn = NULL;
	unloadCurrentProgramBtn = NULL;
	bigStartResumeBtn = NULL;

	m_unloadProgramOnExit = false; 
	testDataBlock.m_lotSize = 0; 	
	testDataBlock.m_directed_x = 1;
	testDataBlock.m_directed_y = 1;
	m_dlog_activate =false; 
	m_auto_datalog_fname =false;

	testDataBlock.m_curr_num_sites = 0; // As this is manual test, modifySitesReady is not being called!
	testDataBlock.m_cur_testtime=0.0;
	testDataBlock.m_DeviceTestedCounter=0;

	ptrProgPathTxt = NULL;
	ptrHandlerTypeTxt = NULL;
	ptrProgLoadStatus= NULL;
	m_comboBox_DatalogNames=NULL;
	m_programLoaded = false;
	m_comboBox_DatalogNames=NULL;

	m_handlerflag = false;
	m_PauseSet=0;
	std::string tempStr;

	pTestResultsWnd = NULL;
	pCummYieldResultsWnd = NULL; 
	pStOperatnlWnd= NULL;
	
	pWaferTestResults= NULL;
	pTestProgOutput= NULL;
	pToolsEng= NULL;
	pMiscWnd= NULL;
	pm_childW_HardBinInfo=NULL;
	pm_childW_SoftBinInfo=NULL;
	pm_childW_MapInfo=NULL;

	pMiscDialogR=NULL;
	first=true;

	if(pTestProgOutput == NULL)
	{
		CRect rectTestProgOutput = new CRect(1,400,1+700-1,400+260);
		pTestProgOutput = new CTestProgOutput;
		if (!pTestProgOutput->Create(
				_T("Test Program Output"),
				WS_CAPTION   |WS_THICKFRAME|WS_CHILD | WS_VISIBLE,
				rectTestProgOutput, NULL))
			return;
			// the default PostNcDestroy handler will delete this object when destroyed
	}

#define TEST_REAL_COMM 
#ifdef TEST_REAL_COMM 
		std::string tempStr5=baseDatalogPath("c:\\DATA\\LogFiles" );
	if(connect(true))
	{
		char buffer[256];
		sprintf(buffer,"Orion: User Name :%s \n", userName().c_str() ); 
		pTestProgOutput->setProgOutputNextLine(buffer);
		sprintf(buffer,"Orion: Status: %s \n", status().c_str() ); 
		pTestProgOutput->setProgOutputNextLine(buffer);
		sprintf(buffer,"Orion: Tester: %s \n", tester().c_str() ); 
		pTestProgOutput->setProgOutputNextLine(buffer);
		sprintf(buffer,"Orion: Domain: %s \n", domain().c_str() ); 
		pTestProgOutput->setProgOutputNextLine(buffer);

		sprintf(buffer,"Orion: Status: %s \n", status().c_str() ); 
		pTestProgOutput->setProgOutputNextLine(buffer);
		if(programLoaded())
		{ 
			MessageBox("Test Program Detected: Attaching to Test Program.","WARNING",MB_OK);
			if( ptrProgLoadStatus != NULL)
				ptrProgLoadStatus->SetWindowText("Status: Attaching to loaded program...");
			pTestProgOutput->setProgOutputNextLine("Attaching to Test Program...");

			// *** DATALOG
			std::vector<production_manager_interface::sampleData> mySamples;
			
			mySamples.push_back(production_manager_interface::sampleData(5, 100, 5));
			mySamples.push_back(production_manager_interface::sampleData(3, 30, 2));
			mySamples.push_back(production_manager_interface::sampleData(110, 500, 10));

			setDatalogSampling(mySamples);
			getDatalogSampling(mySamples);
			// *** DATALOG

			testProgram_IO_Window(true);	
			tempStr = get_m_xtosProgDir();
			const std::vector<std::string>& l_progPaths = programPaths();
			if (l_progPaths.size() > 0) {
				tempStr = l_progPaths[0];
				unsigned int i;
				for (i = 1; i < l_progPaths.size(); i++) {
					tempStr += std::string(";");
					tempStr += l_progPaths[i];
				}
				set_m_xtosProgDir(tempStr);
			}
			if (tempStr.length() > 0)
			{
				//if( ptrProgPathTxt != NULL)
				//	ptrProgPathTxt->SetWindowText(("Program Path: " , tempStr.c_str()));
			}
			if( ptrProgLoadStatus != NULL)
			{
				ptrProgLoadStatus->SetWindowText("Status: Test Program LOADED...");

				/*handlerTypeBtn->EnableWindow(TRUE);
				ptrLoadBtn->EnableWindow(TRUE);
				unloadCurrentProgramBtn->EnableWindow(TRUE);
				bigStartResumeBtn->EnableWindow(TRUE); */
			}

		}
		else
		{
			//  Display Test Program IO window message
			UpdateTestProgIO_Bool(true);		//  Clear the Test Program IO window
			pTestProgOutput->setProgOutputNextLine("Select test program to load...");	//  Print to the Test Program IO window
		}
	}
	else
	{
		MessageBox("ERROR:  Cannot launch ORION!!!","ERROR",MB_OK);
		if( ptrProgLoadStatus != NULL)
			ptrProgLoadStatus->SetWindowText("Status: Launching ORION FAILED!!!");
	}
#endif
	if (pm_childW_HardBinInfo == NULL)
	{
		CRect rectHardBinInfo = new CRect(1,300,1+420,300+280);
		pm_childW_HardBinInfo = new CNewHDBinInfo;
		if(!pm_childW_HardBinInfo->Create(
				_T("Hard Bin Information"),
				WS_CAPTION   |WS_THICKFRAME|WS_CHILD | WS_VISIBLE,
				rectHardBinInfo, NULL))
				return; 
	}   
	if (pm_childW_SoftBinInfo == NULL)
	{
		CRect rectSOFTBinInfo = new CRect(420,300,420+400,300+280);
		pm_childW_SoftBinInfo = new CNewSOFTBinInfo;
		if(!pm_childW_SoftBinInfo->Create(
				_T("Soft Bin Information"),
				WS_CAPTION   |WS_THICKFRAME|WS_CHILD | WS_VISIBLE,
				rectSOFTBinInfo, NULL))
				return; 
	}   
	pm_childW_HardBinInfo->lf_HideWindow();
	pm_childW_SoftBinInfo->lf_HideWindow();

/*	if(pm_childW_MapInfo == NULL)
	{
		CRect rectMapInfo_ChildW = new CRect(1,250,1+400-1,250+260);
		pm_childW_MapInfo = new CMapInfo;
		if (!pm_childW_MapInfo->Create(
				_T("Map Info"),
				WS_CAPTION   |WS_THICKFRAME|WS_CHILD | WS_VISIBLE,
				rectMapInfo_ChildW, NULL))
			return;
			// the default PostNcDestroy handler will delete this object when destroyed
	} */
	//pm_childW_MapInfo->ShowWindow(SW_SHOW);

	if(pStOperatnlWnd == NULL)
	{
		CRect rect4pStOperatnlWnd = new CRect(320, 1, 320+600, 1+200-1);
		pStOperatnlWnd = new CStOperatnlWnd;
		if (!pStOperatnlWnd->Create(_T("Status"),/* WS_DLGFRAME  | */ 
				WS_CAPTION   |WS_THICKFRAME|WS_CHILD | WS_VISIBLE,
			rect4pStOperatnlWnd, NULL))
			return;
			// the default PostNcDestroy handler will delete this object when destroyed
	}
	if(pCummYieldResultsWnd != NULL)
	{
		CRect rectT2 = new CRect(500,400,500+200,400+375);
		pCummYieldResultsWnd = new CCummYieldPerSite;
		if (!pCummYieldResultsWnd->Create(_T("ZCummulative Yield Per Site"),
			WS_CAPTION   |WS_THICKFRAME|WS_CHILD | WS_VISIBLE,
			rectT2, NULL))
			return;
		// the default PostNcDestroy handler will delete this object when destroyed
	}
	if(pTestResultsWnd != NULL)
	{
		CRect rectT1 = new CRect(320,210,320+480,210+280); // 600,1,800,600
	    pTestResultsWnd = new CTestResults;
		if( pTestResultsWnd != NULL)
		{	pTestResultsWnd->Create(
					_T("Cummulative Yield (per site)"),
					WS_THICKFRAME|WS_CHILD | WS_VISIBLE |WS_CAPTION,
					rectT1,
					NULL //,
					// IDD_TEST_RESULTS_DLG
					);
		}
	}

	if(pToolsEng != NULL)
	{
		pToolsEng = new CToolsEng;
		if (!pToolsEng->Create(_T("Tools-Engineering Window"),
			WS_CAPTION|WS_THICKFRAME|WS_CHILD /* WS_VISIBLE*/ ,
			rectT3, NULL))
				return;
			// the default PostNcDestroy handler will delete this object when destroyed
	}

	if(pMiscWnd != NULL)
	{
		pMiscWnd = new CMiscWnd;
		if (!pMiscWnd->Create(_T("Misc. Window"),
			WS_CAPTION|WS_THICKFRAME|WS_CHILD /*| WS_VISIBLE*/ ,
			rectT8, NULL))
				return;
			// the default PostNcDestroy handler will delete this object when destroyed
	}
	{ int index = 0;
	  // pWindowArray[index++] =(CMDIChildWnd*) this;
	  pWindowArray[index++] =(CMDIChildWnd*) pTestProgOutput;
	  pWindowArray[index++] =(CMDIChildWnd*) pStOperatnlWnd;
	  pWindowArray[index++] =(CMDIChildWnd*) pm_childW_SoftBinInfo;
	  pWindowArray[index++] =(CMDIChildWnd*) pTestResultsWnd;
	  pWindowArray[index++] =(CMDIChildWnd*) pCummYieldResultsWnd;
	  pWindowArray[index++] =(CMDIChildWnd*) pWaferTestResults;
	  pWindowArray[index++] =(CMDIChildWnd*) pm_childW_HardBinInfo;
	  pWindowArray[index++] =(CMDIChildWnd*) pTestResultsWnd;
	  pWindowArray[index++] =(CMDIChildWnd*) pMiscDialogR;
	  pWindowArray[index++] =(CMDIChildWnd*)  NULL;
	}
	pTestProgOutput->setProgOutputNextLine("XTOS Version:  " + sapphireBasePath());

	for (int i=0; i<NUM_SITES; ++i)
	{
		testDataBlock.m_siteTested[i] = 0;
		testDataBlock.m_sitePass[i] = 0;
		testDataBlock.m_siteFail[i] = 0;
		testDataBlock.m_SiteOffCumulative[i] = 0;
	}
}

CLoadConfigWnd::~CLoadConfigWnd()
{
	pause();

	if (unloadProgramOnExit()) unloadProgram();

	ptrLoadBtn = NULL;
	// ptrProgLoadBtn = NULL;
	handlerTypeBtn = NULL;
	unloadCurrentProgramBtn		= NULL;
	bigStartResumeBtn = NULL;

	ptrProgPathTxt = NULL;
	ptrHandlerTypeTxt = NULL;
	ptrProgLoadStatus = NULL;
}


// CLoadConfigWnd message handlers

// OnPaint:
// Draw a string in the center of the client area.
//
void CLoadConfigWnd::OnPaint()
{//
	CPaintDC dc(this);
	CRect rect;
	static bool firstTime = true;

//	dc.SetTextColor(m_clrText);
	//dc.SetBkColor(::GetSysColor(COLOR_WINDOW));
//	dc.SetBkColor(RGB(0,0,210));
//	dc.SetBkMode(OPAQUE);
	// dc.SetBkMode(TRANSPARENT);
	//dc.SetTextColor(RGB(0,0,210));
	// dc.SetBkColor(RGB(155, 155, 155));
	

	GetClientRect(rect);
	//dc.DrawText(_T("1"), -1, rect,
	//	DT_SINGLELINE | DT_CENTER );

	CRect loadBtnRect = new CRect(10,10,140,40);
	CRect unloadCurrentProgBtnRect = new CRect(150,10,150+140,10+30);
	CRect handlerTypeBtnRect = new CRect(10,50,140,50+30);
	CRect bigStartResumeBtnRect = new CRect(150,50,150+140,50+30);
	CRect summaryBtnRect = new CRect(170,205,320,245);

	CRect datalogComboRect = new CRect			(10,85,10+280,90+100);
	CRect progLoadStatusTextRect = new CRect	(10,90+25, 10+280,90+25+20);
	CRect progPathTextRect = new CRect			(10,90+25+25, 10+280,90+25+25+20);
	CRect handlerTypeRect = new CRect			(10,90+25+25+25, 10+280,90+25+25+25+20);

	if(ptrProgPathTxt == NULL)
	{
		ptrProgPathTxt = new CStatic;
		ptrProgPathTxt->Create(_T("Program Path: N/A"), 
			WS_CHILD|WS_VISIBLE|WS_BORDER,progPathTextRect,this,IDC_STATIC_PROG_PATH);
		ptrProgLoadStatus = new CStatic;
		ptrProgLoadStatus->Create(_T("Status:  Empty/NOT LOADED"),
			WS_CHILD|WS_VISIBLE|WS_BORDER,progLoadStatusTextRect,this,IDC_STATIC_PROG_STATUS_TEXT);
	}

	if(m_comboBox_DatalogNames==NULL)
	{
		m_comboBox_DatalogNames = new CComboBox;
		m_comboBox_DatalogNames->Create(
			WS_CHILD|WS_VISIBLE|CBS_DROPDOWN |SS_LEFT, 
			datalogComboRect,this,IDC_COMBO_DATALOG_OPTS);
		m_DatalogSelected_index = 0;
		m_comboBox_DatalogNames->ResetContent();
		m_comboBox_DatalogNames->AddString("Datalog:Destination Name.");
		m_comboBox_DatalogNames->SetCurSel(0);
	}

	if(ptrHandlerTypeTxt == NULL)
	{
		ptrHandlerTypeTxt = new CStatic;
		ptrHandlerTypeTxt->Create(_T("Handler Type: N/A"),
			WS_CHILD|WS_VISIBLE|WS_BORDER,handlerTypeRect,this,IDC_STATIC_HANDLER_TYPE);
	}

// handlerTypeBtn
	if(handlerTypeBtn == NULL)
	{
		handlerTypeBtn = new CButton;
		handlerTypeBtn->Create(_T("Handler Type"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|SS_CENTER|WS_BORDER,
			handlerTypeBtnRect,this,IDC_HANDLER_TYPE_BTN);

	}
	if(ptrLoadBtn == NULL)
	{
		ptrLoadBtn = new CButton;
		ptrLoadBtn->Create(_T("Select-LOAD"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|SS_CENTER|WS_BORDER,
			loadBtnRect,this,IDC_BUTTON_LOAD1);

	}

	if(unloadCurrentProgramBtn == NULL)
	{
		unloadCurrentProgramBtn = new CButton;
		unloadCurrentProgramBtn->Create(_T("UNLOAD Program"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|SS_CENTER|WS_BORDER,
			unloadCurrentProgBtnRect,this,IDC_BUTTON_UNLOAD_PRG);

	}

	if(bigStartResumeBtn == NULL)
	{
		bigStartResumeBtn = new CButton;
		bigStartResumeBtn->Create(_T("START"),WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|SS_CENTER|WS_BORDER,
			bigStartResumeBtnRect,this,IDC_BUTTON_BIG_START);
	}

	if(firstTime == true)
	{firstTime=false; updateLoadConfigState(idleState);}
	// TODO: add draw code for native data here
}

std::string CLoadConfigWnd::get_program_name()
{
	std::string temp_String= get_m_xtosProgDir();
	std::string retValueString;
	std::string::size_type pos = temp_String.rfind("\\");
	retValueString = temp_String.substr((pos+1), temp_String.length());
	set_m_xtosProgDir(retValueString);
	return retValueString;
}


void CLoadConfigWnd::OnBnClickedExit()
{	
	if (programLoaded())
	{
		int answer = AfxMessageBox("Program is still loaded.  Do you wish to unload and exit?", MB_YESNO|MB_ICONSTOP, 0);
		if (answer == IDYES) {
			//  Attempt to do an endLot() if we're not sure if endlot was done
			endLot();
			ptrProgLoadStatus->SetWindowText("Status: UNLOADING Test Program...");
			endAutoTest(true); // Here we pass true to let it know we are taking full control.
			if (m_dlog_activate)
			{
				if(stop_datalog(m_datalogOptionsDestList[m_DatalogSelected_index]) )

					 pTestProgOutput->setProgOutputNextLine("Datalog files SAVED...");
				else 
					pTestProgOutput->setProgOutputNextLine("Error:  Datalog file not SAVED properly!!");						
				// SamsungTransStdf(); ?????
			}
			if ( unloadProgram())
			{
				OnDatalogReset();
				ptrProgLoadStatus->SetWindowText("Status: Test Program UNLOADED");
				handlerTypeBtn->EnableWindow(FALSE);
				ptrLoadBtn->EnableWindow(TRUE);
				// this->pTestResultsWnd->resetSiteInfoResults();
			}
			else
			{
				ptrProgLoadStatus->SetWindowText("Status: Test Program UNLOAD Failure!!");
				MessageBox("ERROR:  Unload was unsuccessful!!",MB_OK);
			}
			ptrProgLoadStatus->SetWindowText("Status:  Exiting OICTool");
			MessageBox("Completed",MB_OK);
		}
		else
		{
			answer = AfxMessageBox("Do you wish to exit without unloading?", MB_YESNO|MB_ICONSTOP, 0);
			if (answer == IDYES) 
			{
				ptrProgLoadStatus->SetWindowText("Status: Exiting OICTool");
//  Next line does not work yet!!
				testProgram_IO_Window(false);
				MessageBox("Completed",MB_OK);
			}
		}
	}
	else
	{
		int answer = AfxMessageBox("Do you really want to exit?", MB_YESNO|MB_ICONSTOP, 0);
		if (answer == IDYES) 
		{
			ptrProgLoadStatus->SetWindowText("Status: Exiting OICTool");
			MessageBox("Completed",MB_OK);
		}
	}
}

void CLoadConfigWnd::OnLoadProgramBtnPressed()
{	
	//****  Put code here to select which test program to load  ****
	char buffer[256];
	char BASED_CODE szFilter[] = "XTOS Test Program (*.xml)|*.xml||";
    CFileDialog cfile(TRUE, "*.xml", NULL, OFN_EXPLORER, szFilter);
	bool fileopen=false;
	std::string temp_String;


	if (cfile.DoModal() != IDCANCEL)  
	{
		std::string datalogFileString("");
		temp_String = cfile.GetPathName();
		size_t dirEnd = temp_String.find_last_of("\\");
		temp_String = temp_String.substr(0, dirEnd);
		set_m_xtosProgDir(temp_String);

		ptrProgPathTxt->SetWindowText(buffer);

		datalogFileString+=temp_String;
		datalogFileString+=std::string("\\Datalog.xml");
		if(mlf_initDatalogOptionDestList(datalogFileString))
		{
			this->OnDatalogReload();
		}

		ptrProgLoadStatus->SetWindowText("Status: Test Program SELECTED");
		handlerTypeBtn->EnableWindow(FALSE);
		ptrLoadBtn->EnableWindow(FALSE);
		unloadCurrentProgramBtn->EnableWindow(FALSE);
		bigStartResumeBtn->EnableWindow(FALSE);

		ShowWindow(SW_SHOW);
		SetRedraw(TRUE);
		UpdateWindow();

		//  Display Test Program IO message
//		pTestProgOutput->setProgOutputNextLine("Click LOAD to load test program and patterns...");	//  Print to the Test Program IO window
		char line[CFG_MAX_LINE_SIZE];
		memset(line,0,CFG_MAX_LINE_SIZE*sizeof(char));

		SetXtosClassPath("");
		SetXtosClassPath("");

		HANDLE FileHandle = NULL;
		WIN32_FIND_DATA FileData;
		::ZeroMemory((WIN32_FIND_DATA*)&FileData,sizeof(FileData));

		fileopen = true;
		if (fileopen)
		{
			//  Load Test Program
			temp_String = get_m_xtosProgDir();
			if (temp_String.length() > 0)
			{
				ptrProgLoadStatus->SetWindowText("Status: LOADING Test Program...");
				//ptrProgLoadStatus->SetWindowText(temp_String.c_str());
				sprintf(buffer,"Path: %s\n",temp_String.c_str());
				set_m_xtosProgName(temp_String.c_str());
				programPath(md_programPath);

				if (loadProgram(temp_String))
				{
					ptrProgLoadStatus->SetWindowText("Status: INITIALIZING and LOADING Patterns...");
					this->UpdateWindow();
					if (runToReadyState())
					{
//						m_xtosProgName=get_program_name();
						set_m_xtosProgName(get_program_name());
						ptrProgLoadStatus->SetWindowText("Status: Test Program LOADED");
						pStOperatnlWnd->setLoadedProgName(this->get_program_name());
						pStOperatnlWnd->setProgModeStdStr(this->get_m_mode());
						pStOperatnlWnd->setLoadedProgLotID(this->get_m_lotid());
						handlerTypeBtn->EnableWindow(TRUE);
						unloadCurrentProgramBtn->EnableWindow(TRUE);
						bigStartResumeBtn->EnableWindow(TRUE);
						pTestProgOutput->setProgOutputNextLine("Select Handler Type to continue...");	//  Print to the Test Program IO window
					}
					else
					{
						ptrLoadBtn->EnableWindow(TRUE);
						ptrProgLoadStatus->SetWindowText("Status: ERROR:  Initializing & Pattern Loading FAILED!!!");
						pStOperatnlWnd->setLoadedProgName(this->get_program_name());
					}
				}
				else
				{
					ptrLoadBtn->EnableWindow(TRUE);
					MessageBox("ERROR:  Loading FAILED!!!");
					ptrProgLoadStatus->SetWindowText("Status: Loading FAILED!!!");
					pStOperatnlWnd->setLoadedProgName(this->get_program_name());
					testProgram_IO_Window(false);
					ShowWindow(SW_SHOW); // update window
					SetRedraw(TRUE);
					if (unloadProgram())
					{
						OnDatalogReset();
						ptrProgLoadStatus->SetWindowText("Status: Test Program UNLOADED");
						ptrLoadBtn->EnableWindow(TRUE);
						handlerTypeBtn->EnableWindow(FALSE);
						pStOperatnlWnd->setLoadedProgName(this->get_program_name());
						// this->pTestResultsWnd->resetSiteInfoResults();
					}
					else
					{
						ptrProgLoadStatus->SetWindowText("Status: Test Program UNLOAD Failure!!");
						handlerTypeBtn->EnableWindow(FALSE);
						unloadCurrentProgramBtn->EnableWindow(TRUE);
						pStOperatnlWnd->setLoadedProgName(this->get_program_name());
						MessageBox("ERROR:  Unload was unsuccessful!!");
					}
				}
			}
		}
	}
}

void CLoadConfigWnd::UpdateTestProgIO(std::string buffer)
{
	std::string::size_type loc;
	if (strcmp(buffer.c_str(),"\n")!=0)
	{
		buffer.append("\r\n");
	}
	else
	{
		while ( (loc = buffer.find( "\n", 0 )) != std::string::npos )
		{
			buffer.replace(loc, 1, "\r\n");
		}
	}
	m_testio_buffer.append(buffer);
	if (m_testio_buffer.length() > MAX_TESTIO_CHAR)
	{
		m_testio_buffer=m_testio_buffer.substr((m_testio_buffer.length()-MAX_TESTIO_CHAR), MAX_TESTIO_CHAR);
	}
	// Need to function to add a line into the different Dialog
	pTestProgOutput->setProgOutputNextLine(m_testio_buffer);
}

/*  The following pTestProgOutput->setProgOutputNextLine() is used to clear the TestProgram IO window.  The function requires TRUE to be passed  */
void CLoadConfigWnd::UpdateTestProgIO_Bool(bool clear)
{
	if (clear)
	{
		m_testio_buffer="";
		pTestProgOutput->setProgOutputNextLine(m_testio_buffer);
		// GetDlgItem(IDC_TESTIO)->SetWindowText(m_testio_buffer.c_str());
	}

}

void CLoadConfigWnd::OnLoadHandlerTypeBtnPressed()
{
	//  After selecting Handler, place name in display
	CHandlerSelectionDialog myHandlerList( this,(CWnd*)this);
	// We cannot access this dialog from here, so why have the class?
	// HandlerConfig myHandlerConfig(*this);
	//char buffer[128];

	myHandlerList.DoModal();
	if (myHandlerList.haveValidHandler()) 
	{	std::string tempString;
		//unloadCurrentProgramBtn->EnableWindow(TRUE);
		UpdateTestProgIO_Bool(true);		//  Clear the Test Program IO window
		pTestProgOutput->setProgOutputNextLine("Click Start Lot and enter information to continue...");	//  Print to the Test Program IO window
		tempString = "Handler Type: "+myHandlerList.HandlerSelection();
		ptrHandlerTypeTxt->SetWindowText(tempString.c_str());
		m_handlerflag = true;
		handlerTypeBtn->EnableWindow(TRUE);
		ptrLoadBtn->EnableWindow(FALSE);
		unloadCurrentProgramBtn->EnableWindow(TRUE);
		bigStartResumeBtn->EnableWindow(TRUE);
	}
	else {
		handlerTypeBtn->EnableWindow(TRUE);
		ptrLoadBtn->EnableWindow(FALSE);
		unloadCurrentProgramBtn->EnableWindow(TRUE);
		bigStartResumeBtn->EnableWindow(TRUE);
		MessageBox("ERROR:  Unable to select Handler Type!!\n\n");
	}


}

void CLoadConfigWnd::OnStartResumeBtnPressed()
{
	pTestProgOutput->ShowWindow(SW_SHOWNOACTIVATE);
	pStOperatnlWnd->ShowWindow(SW_SHOWNOACTIVATE);
	//  Pause and Resume
	if (!m_PauseSet)
	{ 
		std::vector<production_manager_interface::sampleData> mySamples;
		
		mySamples.push_back(production_manager_interface::sampleData(5, 100, 5));
		mySamples.push_back(production_manager_interface::sampleData(3, 30, 2));
		mySamples.push_back(production_manager_interface::sampleData(110, 500, 10));

		if(testDataBlock.m_hardBin>5)
		{	pm_childW_HardBinInfo->updateHardBinInfo(testDataBlock);
			pm_childW_SoftBinInfo->updateSoftBinInfo(testDataBlock);
		}

		this->setDatalogSampling(mySamples);
		this->getDatalogSampling(mySamples);

		if ( autoTest(TRUE))
		{
			updateLoadConfigState(runningState);
	 	

			UpdateTestProgIO_Bool(true);		//  Clear the Test Program IO window
			pTestProgOutput->setProgOutputNextLine("Starting new production run...");	//  Print to the Test Program IO window
			bigStartResumeBtn->SetWindowText("PAUSE");
			bigStartResumeBtn->SetWindowText("PAUSE");
			updateLoadConfigState(runningState);
			m_PauseSet = 1;
		}
		else
		{

			MessageBox("Error:  Could not start production run!!!");
		}
		if(m_PauseSet == 1)
		{
			Sleep(1000);
			if(pause() == true)
			{	m_PauseSet = 2;
				Sleep(1000);
				if( resume() == true)
					m_PauseSet =1;
			}
			pStOperatnlWnd->ShowWindow(SW_SHOW);
			if(m_PauseSet != 1)
			{
				MessageBox("Error:  Could not start production run!!!");
				m_PauseSet =0;
			}
		}
	}
	else if (m_PauseSet==1)
	{
		if ( pause())
		{
			updateLoadConfigState(pausingState);
			bigStartResumeBtn->SetWindowText("RESUME");
			pm_childW_HardBinInfo->pauseUpdateOfWindow();
			pm_childW_SoftBinInfo->pauseUpdateOfWindow();
			m_PauseSet = 2;
		}
		else
		{			
	 		updateLoadConfigState(errorState);
			MessageBox("Error:  Could not pause production run!!!");
		}
	}
	else if (m_PauseSet==2)
	{
		if (resume())
		{
			updateLoadConfigState(runningState);
	 	

			handlerTypeBtn->EnableWindow(FALSE);
			ptrLoadBtn->EnableWindow(FALSE);
			unloadCurrentProgramBtn->EnableWindow(FALSE);
			bigStartResumeBtn->EnableWindow(TRUE);
			bigStartResumeBtn->EnableWindow(TRUE);
			bigStartResumeBtn->SetWindowText("PAUSE");
			m_PauseSet = 1;
		}
		else
		{
			updateLoadConfigState(errorState);
			MessageBox("Error:  Could not restart production run!!!");
		}
	}
}
void CLoadConfigWnd::OnBnClickedUnloadBtn()
{	bool result;
	ptrProgLoadStatus->SetWindowText("Status:  UNLOADING");
	if(this->m_dlog_activate)
	{
		stop_datalog(m_datalogOptionsDestList[m_DatalogSelected_index]);
		UpdateTestProgIO("Datalog Deactivated");
		m_dlog_activate = false;
	}
	result = unloadProgram();
	if(result == true)
	{
			updateLoadConfigState(idleState);
	 	
		m_PauseSet=0;
		OnDatalogReset();
		// reset the values of the previously Loaded Program
		OnDatalogReset();
		for (int i=0; i<NUM_SITES; ++i)
		{
			testDataBlock.m_siteTested[i] = 0;
			testDataBlock.m_sitePass[i] = 0;
			testDataBlock.m_siteFail[i] = 0;
			testDataBlock.m_SiteOffCumulative[i] = 0;
		}
		testDataBlock.m_totalTested=0;
		testDataBlock.m_numPass=0;
		testDataBlock.m_numFail=0;
		testDataBlock.m_total_testtime=0.0;
		testDataBlock.m_ExpectedUpdateTime = 0.0;
		testDataBlock.m_cur_testtime=0;
		testDataBlock.m_avg_testtime=0;

		ptrProgPathTxt->SetWindowText("Program Path: N/A");
		ptrProgLoadStatus->SetWindowText("Status:  UNLOADED");
		ptrLoadBtn->EnableWindow(TRUE);
		bigStartResumeBtn->SetWindowText("START");
		// this->pTestResultsWnd->resetSiteInfoResults();
	}
	else
	{
		MessageBox("Unloading request failed!","WARNING!",MB_OK|MB_ICONEXCLAMATION   );
		ptrProgLoadStatus->SetWindowText("Status: LOADED");
		handlerTypeBtn->EnableWindow(TRUE);
		unloadCurrentProgramBtn->EnableWindow(TRUE);
		bigStartResumeBtn->EnableWindow(TRUE);

	}

}

int CLoadConfigWnd::set_datalog(unsigned int DLG_STATE, const char *dummy)
{
	if (DLG_STATE)
	{
		//m_dlog_activate=true;
		pTestProgOutput->setProgOutputNextLine("Datalog logging ON");
	}
	else
	{
		//m_dlog_activate=false;
		pTestProgOutput->setProgOutputNextLine("Datalog logging OFF");
	}
	return 1;
}

int CLoadConfigWnd::set_datalog(unsigned int DLG_STATE, unsigned int DLG_TEST, unsigned int DLG_SAMP_RATE, unsigned int DLG_SAMP_START, unsigned int DLG_SAMP_LIMIT, unsigned int DLG_OUTPUT, const char *DLG_FILE_NAME, const char *DLG_PATH)
{
	std::vector<production_manager_interface::sampleData> mySamples;
	int status=1;

	if (DLG_STATE)
	{
		//m_dlog_activate=true;
		pTestProgOutput->setProgOutputNextLine("Datalog logging ON");
	}
	else
		//m_dlog_activate=false;

	if (DLG_OUTPUT)
	{
		if (DLG_OUTPUT==DLG_O_STDF)
		{
pTestProgOutput->setProgOutputNextLine("Datalog output set to STDF");
			m_DATALOG_DESTINATION="Samsung_STDF";
		}
		else if (DLG_OUTPUT==DLG_O_XML)
		{
pTestProgOutput->setProgOutputNextLine("Datalog output set to XML");
			m_DATALOG_DESTINATION="Samsung_XML";
		}
		else if (DLG_OUTPUT==DLG_O_TXT)
		{
pTestProgOutput->setProgOutputNextLine("Datalog output set to TEXT");
			m_DATALOG_DESTINATION="Samsung_TEXT";
		}
	}

	if (DLG_TEST)
	{
		if (DLG_TEST & DLG_PASS_TEST)
		{
			if (!(setDatalogSwitchEntry(m_DATALOG_DESTINATION, "FunctionalResult", "PASS")))
				status=0;
pTestProgOutput->setProgOutputNextLine("Datalog logging PASS only");
		}
		if (DLG_TEST & DLG_FAIL_TEST)
		{
			if (!(setDatalogSwitchEntry(m_DATALOG_DESTINATION, "FunctionalResult", "FAIL")))
				status=0;
pTestProgOutput->setProgOutputNextLine("Datalog logging FAIL only");
		}
		if (DLG_TEST & DLG_DIGITAL_TEST)
		{
//  Set to datalog all digital tests
/*			if (!(setDatalogSwitchEntry(m_DATALOG_DESTINATION, "FunctionalResult", "DIGITAL_ON")))
				status=0;*/
pTestProgOutput->setProgOutputNextLine("Datalog logging DIGITAL Tests");
		}
		if (DLG_TEST & DLG_ANALOG_TEST)
		{
//  Set to datalog all analog tests
/*			if (!(setDatalogSwitchEntry(m_DATALOG_DESTINATION, "FunctionalResult", "ANALOG_ON")))
				status=0;*/
pTestProgOutput->setProgOutputNextLine("Datalog logging ANALOG Tests");
		}
		if (DLG_TEST & DLG_ALL_TEST)
		{
			if (!(setDatalogSwitchEntry(m_DATALOG_DESTINATION, "FunctionalResult", "PASS_FAIL")))
				status=0;
			if (!(setDatalogSwitchEntry(m_DATALOG_DESTINATION, "ParametricResult", "MEASURE")))
				status=0;
pTestProgOutput->setProgOutputNextLine("Datalog ALL Test ON");
		}
	}

	if (DLG_SAMP_RATE || DLG_SAMP_LIMIT || DLG_SAMP_START)
	{
		if (!DLG_SAMP_LIMIT)
		{
			DLG_SAMP_LIMIT=9999999;
pTestProgOutput->setProgOutputNextLine("Datalog sample limit set to UNLIMITED");
		}
		if (!DLG_SAMP_RATE)
		{
			DLG_SAMP_RATE=1;
pTestProgOutput->setProgOutputNextLine("Datalog sample rate set to 1");
		}
		if (!DLG_SAMP_START)
		{
			DLG_SAMP_START=0;
pTestProgOutput->setProgOutputNextLine("Datalog sampling start set to 0");
		}
		mySamples.push_back(production_manager_interface::sampleData(DLG_SAMP_START, DLG_SAMP_LIMIT, DLG_SAMP_RATE));
		if (!setDatalogSampling(mySamples))
		{
			updateLoadConfigState(errorState);
			pTestProgOutput->setProgOutputNextLine("ERROR: Datalog sampling was not set!!");
			status=0;
		}
		else
pTestProgOutput->setProgOutputNextLine("Datalog sampling parameters set");

	}
	
char buffer[100];
	if (strlen(DLG_FILE_NAME))
	{
		m_DlogFname=DLG_FILE_NAME;
		m_auto_datalog_fname=false;
sprintf(buffer, "Datalog FILE filename set: %s",m_DlogFname.c_str()); 
pTestProgOutput->setProgOutputNextLine(buffer);
	}
	else
		m_auto_datalog_fname=true;

	if (DLG_PATH)
	{
		m_DATALOG_PATH=DLG_PATH;
		pTestProgOutput->setProgOutputNextLine("Datalog path is set");
	}
	return status;
}

void CLoadConfigWnd::SetXtosPatternPath(CString patternPath)
{
	this->m_XTOS_PATTERNPATH = patternPath;
}
CString CLoadConfigWnd::GetXtosPatternPath(void)
{
	return((CString) m_XTOS_PATTERNPATH.c_str());
}

void CLoadConfigWnd::SetXtosClassPath(CString classPath)
{
	this->m_XTOS_CLASSPATH = classPath;
}

CString CLoadConfigWnd::GetXtosClassPath(void)
{
	return((CString) m_XTOS_CLASSPATH.c_str());
}

void CLoadConfigWnd::DisableSites(void)
{
	return;
}

bool CLoadConfigWnd::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	if (!loadStatus) m_curiEquipment =("<None>");
	else m_curiEquipment = equipmentID;
	ptrHandlerTypeTxt->SetWindowText((m_curiEquipment.c_str()));
#if 0
	if (loadStatus && mappingEquipment) autoUnloadWafer(false); // so onRobotCondition() will be called for endMap.

	std::cout << "Equipment Change : " << equipmentID << " : " << (loadStatus ? "loaded" : "unloaded");
	std::cout << (mappingEquipment ? " : Mapping Equipment : " : " : ");
	std::cout << "Time : ";
	showTime(std::cout, startTime);
	// We are not looking at run time at the moment, it holds the time since the last equipment status change.
	std::cout << std::endl;
#endif
	return true;
}

bool CLoadConfigWnd::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	char buffer[256];
	std::string timeStr("_20060914_100942_828ms_0us");
	showTime(timeStr, startTime, "%Y%m%d_%H%M%S_", "ms_", "us");	
	sprintf(buffer,"LOT START: START TIME: %d.",startTime.tv_sec);
	UpdateTestProgIO(buffer);
	
	mlf_resetSomeInfoAtStartLot();
	pm_childW_HardBinInfo->resetBinInfo();
	pm_childW_SoftBinInfo->resetBinInfo();

	m_DlogFname="";
	//  Save the date
	showTime(m_date, startTime, "%Y-%m-%d");
	//  Save the time
	showTime(m_time, startTime, "%H:%M:%S");
	//	Set the datalog filename
	showTime(m_timeStr, startTime, "%Y%m%d_%H%M%S");
	m_DlogFname+=m_datalogOptionsDestList[m_DatalogSelected_index];
	m_DlogFname+="_";
	m_DlogFname+=m_timeStr;

	setDatalogSwitchEntry(m_datalogOptionsDestList[m_DatalogSelected_index], "FlowResult", "DEVICE");
	std::string binDlogFname(m_DlogFname);

	if(start_datalog(m_datalogOptionsDestList[m_DatalogSelected_index], binDlogFname))
	{
		UpdateTestProgIO("Datalog Activated");
		m_dlog_activate=true;
	}
	else
	{
		UpdateTestProgIO("Error:  Datalog Activation FAILED");
		m_dlog_activate=false;
	}

	sprintf(buffer, "Datalog Save Directory:  %s", baseDatalogPath(m_DATALOG_PATH).c_str());
	UpdateTestProgIO(buffer);
	sprintf(buffer,"Lot Size: %d",programPaths().size());
	pStOperatnlWnd->lotSizeBtn->SetWindowText(buffer);
	pStOperatnlWnd->setLoadedProgName(get_program_name());
	pStOperatnlWnd->setProgModeStdStr(get_m_mode());
	pStOperatnlWnd->setLoadedProgLotID(get_m_lotid());

	long testProgramSites = 0;
	long robotSites = 0;
	getSiteInfo(testProgramSites, robotSites);

	pm_childW_HardBinInfo->countProgSites(testProgramSites);
	pm_childW_SoftBinInfo->countProgSites(testProgramSites);

	sprintf(buffer,"%d",testProgramSites);
	pStOperatnlWnd->activeSitesText->SetWindowText(buffer);
	if (m_auto_datalog_fname && m_dlog_activate)
	{
		UpdateTestProgIO("Datalog Set to Auto-filename");
		m_DlogFname="";
		//  Save the date
		showTime(m_date, startTime, "%Y-%m-%d");
		//  Save the time
		showTime(m_time, startTime, "%H:%M:%S");
		//	Set the datalog filename
		showTime(m_timeStr, startTime, "%Y%m%d_%H%M%S");
		m_DlogFname=m_testerName+"_";
		m_DlogFname+=m_xtosProgName+"_";
		m_DlogFname+= myStartLot.m_lotid+" ";// theApp->L p->L myStartLot // myStartLot.m_lotid+"_";
		m_DlogFname+=m_timeStr;
		if (m_DATALOG_DESTINATION.compare("Samsung_STDF")==0)
			sprintf(buffer, "Datalog Filename: %s.stdf", m_DlogFname.c_str());
		else if (m_DATALOG_DESTINATION.compare("Samsung_TEXT")==0)
			sprintf(buffer, "Datalog Filename: %s.txt", m_DlogFname.c_str());
		else if (m_DATALOG_DESTINATION.compare("Samsung_XML")==0)
			sprintf(buffer, "Datalog Filename: %s.xml", m_DlogFname.c_str());
		//UpdateTestProgIO(buffer);
		UpdateTestProgIO(buffer);
	//	pStOperatnlWnd->modeStateBtn->SetWindowText(myStartLot.tmode);
	}
	else
	{
		sprintf(buffer, "Datalog Filename: %s.stdf", m_DlogFname.c_str());
		UpdateTestProgIO(buffer);
	}

	return true;
}

bool CLoadConfigWnd::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
// #if (DEBUG_GUI)
//UpdateTestProgIO("sublot start");
// #endif
return true;
}

bool CLoadConfigWnd::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
//#if (DEBUG_GUI)
//UpdateTestProgIO("mapstart");
//#endif
return true;
}

bool CLoadConfigWnd::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
//#if (DEBUG_GUI)
 UpdateTestProgIO("mapEnd");
//#endif
return true;
}

bool CLoadConfigWnd::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
//#if (DEBUG_GUI)
//UpdateTestProgIO("subLotEnd");
//#endif
return true;
}
bool CLoadConfigWnd::lotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	char buffer[256];
	sprintf(buffer,"LOT END: END TIME: %d.\n",endTime.tv_sec);
//	#if DEBUG_GUI
	first=true;
	UpdateTestProgIO(buffer);
//#if (DEBUG_GUI)
//UpdateTestProgIO("LotEnd");
//#endif
return true;
}

bool CLoadConfigWnd::deviceStart(long site, long &deviceNumber, bool isMap, long x, long y, long z, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{ 
	first=false;
	testDataBlock.m_curr_num_sites = max(site, testDataBlock.m_curr_num_sites);
//#if (DEBUG_GUI)
//UpdateTestProgIO("deviceStart");
//#endif
return true;
}

bool CLoadConfigWnd::deviceEnd(const sitesReady &siteInfo, long &status, long &softBin, long &hardBin, const std::string &softBinID, const std::string &hardBinID, bool isMap, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{ // This function should return as fast as possible as it is in the critical path,
	char buffer[256];
	long site=0;

	// this->get_m_DATALOG_DESTINATION();
	site=siteInfo.site();

	testDataBlock.m_site = site;
	testDataBlock.m_hardBin = hardBin;
	testDataBlock.m_status =status;

	testDataBlock.m_totalTested++; 
	updateLoadConfigState(deviceEndEvent);
//	if(testDataBlock.m_totalTested%5)
//	{
//		ShowWindow(SW_SHOW);
//		SetRedraw(TRUE);
//	}

	testDataBlock.m_num_hard_bin++;
	testDataBlock.m_hard_bin_total_count_per_bin[hardBin]++;
	testDataBlock.m_hard_bin_count_per_bin_per_site[hardBin][site]++;
	testDataBlock.m_num_soft_bin++;										//  Total number of soft bins
	testDataBlock.m_soft_bin_count_per_bin_per_site[hardBin][site]++;	//  Total number per soft bin per site
	testDataBlock.m_soft_bin_total_count_per_bin[hardBin]++;			//  Total number per soft bin

	if (status == 1) 
	{
		testDataBlock.m_hard_bin_total_passed_count_per_site[site]++;
		testDataBlock.m_sitePass[site]++;
		testDataBlock.m_numPass++;
		testDataBlock.m_soft_bin_total_passed_count_per_site[site]++;
	}
	else
	{
		testDataBlock.m_siteFail[site]++;
		testDataBlock.m_numFail++;
	}
	
	testDataBlock.m_total_testtime=(runTime.tv_sec*1000000.0+runTime.tv_usec)/1000.0+testDataBlock.m_total_testtime;
	testDataBlock.m_cur_testtime=(runTime.tv_sec*1000000.0+runTime.tv_usec)/1000.0+testDataBlock.m_cur_testtime;

	double temp=0.0;
	temp=(runTime.tv_sec*1000000.0+runTime.tv_usec)/1000.0;
    testDataBlock.m_avg_testtime=testDataBlock.m_total_testtime/testDataBlock.m_totalTested;
	{ // SECTION TO UPDATE HARDBININFO ... 
		long siteCopy=site,hardBinCopy=hardBin,softBinCopy=softBin,statusCopy = status;
		char hardBinBufferID[256],softBinBufferID[256];

		if(hardBinID.length() < 255)
			sprintf(hardBinBufferID,"%s", hardBinID.c_str());
		else
			sprintf(hardBinBufferID,"%s","ID Too Long");

		if(softBinID.length() < 255)
			sprintf(softBinBufferID,"%s",softBinID.c_str());
		else
			sprintf(softBinBufferID,"%s","ID Too Long");
		 
		// send this string info ONCE ONLY : for performance
		if(!testDataBlock.hardBinIDTextSent[hardBinCopy])
		{
			pm_childW_HardBinInfo->updateHardBinTextInfo(hardBinCopy,hardBinBufferID);
			testDataBlock.hardBinIDTextSent[hardBinCopy] = true;
		}

		// send this string info ONCE ONLY : for performance
		if(!testDataBlock.softBinIDTextSent[softBinCopy])
		{
			pm_childW_SoftBinInfo->updateSoftBinTextInfo(softBinCopy,softBinBufferID);
			testDataBlock.softBinIDTextSent[softBinCopy] = true;
		}
		if(testDataBlock.m_ExpectedUpdateTime <testDataBlock.m_total_testtime
			||testDataBlock.m_totalTested%9 == 0)
		{
			sprintf(buffer, "Current Test Time: %.3fms", testDataBlock.m_cur_testtime);
			this->pStOperatnlWnd->currentTestTimeBtn->SetWindowText(buffer);

			sprintf(buffer, "Avg. Test Time: %.3fms", testDataBlock.m_avg_testtime);
			this->pStOperatnlWnd->avgTestTime_Text->SetWindowText(buffer);

			sprintf(buffer,"Total Passed: %d of %d",testDataBlock.m_numPass,testDataBlock.m_totalTested);
			pStOperatnlWnd->totalPassedText->SetWindowText(buffer);

			sprintf(buffer,"%3.2f%%",(((double)testDataBlock.m_numPass/(double)testDataBlock.m_totalTested)*100.0));
			pStOperatnlWnd->totalPassPercText->SetWindowText(buffer);
			
			sprintf(buffer,"Total Tested: %d Units",testDataBlock.m_totalTested);
			pStOperatnlWnd->totalTested_Text->SetWindowText(buffer);

			pm_childW_HardBinInfo->updateHardBinInfo(testDataBlock);
			pm_childW_SoftBinInfo->updateSoftBinInfo(testDataBlock);
			testDataBlock.m_ExpectedUpdateTime=testDataBlock.m_total_testtime+51;

			pm_childW_HardBinInfo->lf_ShowWindow();
			pm_childW_SoftBinInfo->lf_ShowWindow();
			pm_childW_SoftBinInfo->lf_UpdateWindow();
			testDataBlock.m_ExpectedUpdateTime=testDataBlock.m_total_testtime+50;
		}
	}
return true;
}

// // This function is to called the main Dialog to save the positions and sizes of the windows in memory/file for a latter use
void CLoadConfigWnd::myOnSaveWindowsPositions(void)
{
	CRect parentRect;
	CRect myRect;
	CMDIFrameWnd* parentFrame= (CMDIFrameWnd*)this;
	int index = 0;

	this->GetMDIFrame();
	parentFrame= GetMDIFrame();
	GetWindowRect(myRect);
	if( parentFrame != NULL)
	{
		parentFrame->GetWindowRect(parentRect);
		myCurrentRect.bottom = (parentRect.bottom-myRect.bottom);
		myCurrentRect.top = (myRect.top - parentRect.top);
		myCurrentRect.right = (parentRect.right - myRect.right);
		myCurrentRect.left = (myRect.left - parentRect.left) ;
	}

	for(index =0; index < 10; index ++)
	{
		if(this->pWindowArray[index] != NULL)
		{
			parentFrame = pWindowArray[index]->GetMDIFrame();
			if( parentFrame != NULL)
			{
				// WINDOWPLACEMENT* locWindPlace;
				parentFrame->GetWindowRect(parentRect);
				pWindowArray[index]->GetWindowRect(myRect);
				//pWindowArray[index]->GetWindowPlacement(locWindPlace);
				if(myRect[index].bottom != 0)
				{
					myWindowRect[index].bottom = (parentRect.bottom-myRect.bottom);
					myWindowRect[index].top = (myRect.top - parentRect.top);
					myWindowRect[index].right = (parentRect.right - myRect.right);
					myWindowRect[index].left = (myRect.left - parentRect.left) ;
				} else
					myWindowRect[index] = new CRect(0,0,0,0);
				//myWindowRect[index] = locWindPlace->rcNormalPosition;
			}
		}
	}
}

// // to relocate and to resize windows to saved positions
void CLoadConfigWnd::myOnLoadWindowsPositions(void)
{	int index = 0;
	CMDIFrameWnd* parentFrame;

	for(index =0; index < 10; index ++)
	{	if(this->pWindowArray[index] != NULL)
		{	CRect myRect;
			parentFrame = pWindowArray[index]->GetMDIFrame();
			if( parentFrame != NULL)
			{	if(pWindowArray[index]->IsWindowVisible()) // myWindowRect[index].bottom =! 0)
				{	int left=abs(myWindowRect[index].left);
					int top=abs(myWindowRect[index].top);
					int width=abs(myWindowRect[index].right -myWindowRect[index].left)*1;
					int len = abs(myWindowRect[index].bottom- myWindowRect[index].top)*1;

					pWindowArray[index]->SetWindowPos(NULL,
							left-5,			top-6,
						width, len,	SWP_NOSIZE|SWP_NOZORDER|SWP_SHOWWINDOW);
				}
			}
		}
	}
	{
		int left=abs(myCurrentRect.left);
		int top=abs(myCurrentRect.top);
		int width=abs(myCurrentRect.right -myCurrentRect.left)*1;
		int len = abs(myCurrentRect.bottom- myCurrentRect.top)*1;

		SetWindowPos(	NULL,
			left-6,			top-5,
			width,len,SWP_NOSIZE|SWP_NOZORDER|SWP_SHOWWINDOW);
	}
}

bool CLoadConfigWnd::modifySitesReady(const std::vector<sitesReady> &siteReadyList)
{	char buffer [128];

    IsFirstDeviceOfCycle = TRUE;
	if (testDataBlock.m_curr_num_sites && testDataBlock.m_cur_testtime)
	{
		testDataBlock.m_cur_testtime=testDataBlock.m_cur_testtime/testDataBlock.m_curr_num_sites;
		sprintf(buffer, "%.3fms", testDataBlock.m_cur_testtime);
		//this->pStOperatnlWnd->currentTestTimeBtn->SetWindowText(buffer);
	//		GetDlgItem(IDC_CURRENT_TESTTIME)->SetWindowText(buffer);
	}

	//  Check to see which sites were "OFF" during the last cycle of execution
	for (int i=0; i<NUM_SITES; ++i)
	{
		if (!testDataBlock.m_SiteOff[i] && !first)
		{
			//  This site was off during this cycle
			testDataBlock.m_SiteOffCumulative[i] = 0;
		}
		//  Re-initialize the testDataBlock.m_SiteOff[] array
		testDataBlock.m_SiteOff[i]=0;
	}

	for (int i=0; i<testDataBlock.m_curr_num_sites; ++i)
		testDataBlock.m_sitesUsed[i]=0;
	testDataBlock.m_curr_num_sites = 0;
	testDataBlock.m_cur_testtime=0.0;
	testDataBlock.m_DeviceTestedCounter=0;

//		GetDlgItem(IDC_LOADSTATUS)->SetWindowText((LPCTSTR)"  Waiting for next units...");
	return true;
}

void CLoadConfigWnd::mlf_resetSomeInfoAtStartLot()
{

	for(int i=0;i< MAX_SBIN; i++)
	{
		testDataBlock.softBinIDTextSent[i] = false;
	}
	for(int i=0;i< MAX_HBIN; i++)
	{
		testDataBlock.hardBinIDTextSent[i] = false;
	}

	testDataBlock.m_num_hard_bin=0;
	for(int hard_index=0;hard_index<MAX_HBIN;hard_index++)
	{
		testDataBlock.m_hard_bin_total_count_per_bin[hard_index]=0;			//  Total number per hard bin per
		for(int site_index=0;site_index<NUM_SITES;site_index++)
		{
			testDataBlock.m_hard_bin_total_passed_count_per_site[site_index]=0;
			testDataBlock.m_hard_bin_count_per_bin_per_site[hard_index][site_index]=0;	//  Total number per hard bin per site
		}
	} 

	testDataBlock.m_num_soft_bin=0;

	// INIT SOFT BIN INFO
	for(int soft_index=0;soft_index<MAX_SBIN;soft_index++)
	{
		testDataBlock.m_soft_bin_total_count_per_bin[soft_index]=0;			//  Total number per soft bin
		testDataBlock.m_soft_bin[soft_index]=0;								//  Total number of devices per soft bin

		for(int site_index=0;site_index<NUM_SITES;site_index++)
		{
			testDataBlock.m_soft_bin_total_passed_count_per_site[site_index]=0;			//  Total number per soft bin
			testDataBlock.m_soft_bin_count_per_bin_per_site[soft_index][site_index]=0;	//  Total number per soft bin per site
		}
	}
	testDataBlock.m_cur_testtime=0.0;
	testDataBlock.m_DeviceTestedCounter=0;
}

bool CLoadConfigWnd::mlf_initDatalogOptionDestList(std::string m_filename)
{
//	char *m_datalogOptionsDestList;
//	int	m_datalogOptionsCount;
	FILE *stream;
	char buffer[256*4];
	char *local_OptionList=NULL;
	int local_Count=0;
	char *localFileName;
	bool result = false;

	while(m_datalogOptionsCount > 0)
	{
		free(m_datalogOptionsDestList[m_datalogOptionsCount-1]);
		m_datalogOptionsCount--;
	}

	if(m_filename.length() < 1)
		return result;
	else
	{
		localFileName = (char*)malloc(sizeof(char)*m_filename.length()+3);
		sprintf(localFileName,"%s",m_filename.c_str());
		stream =fopen(localFileName,"r");
		while(stream != NULL)
		{	char ch;
			int i=0; char *pdest,*pdestEnd,*pdestBegin;
			while((ch =fgetc(stream)) != '\n' && ch != EOF)
			{
				buffer[i] = ch;i++;
			}
			if(ch == EOF) break;
			pdest=strstr(buffer,"Destination name=\"");
			if(pdest != NULL)
			{
				pdestBegin =strstr(pdest,"\"");
				if(pdestBegin != NULL)
				{	
					pdestEnd =strstr(pdestBegin+1,"\">");
					if(pdestEnd != NULL)
					{
						local_OptionList = (char*) malloc(sizeof(char)*(int)((pdestEnd-pdestBegin)+2)); // +2 for NULL TERMINATION
						strncpy(local_OptionList,pdestBegin+1,pdestEnd-pdestBegin);
						local_OptionList[pdestEnd-pdestBegin-1]= '\0'; // add NULL
						result = true;

						if(strlen(local_OptionList) > 5 && m_datalogOptionsCount < max_opt_count)
						{
							m_datalogOptionsDestList[m_datalogOptionsCount] =
								(char*) malloc(sizeof(char) * (strlen(local_OptionList)+2));
							sprintf(m_datalogOptionsDestList[m_datalogOptionsCount],
								"%s",local_OptionList);
							m_datalogOptionsCount++;
						}
					}
				}
			}
		}
	}
	return result;
}

void CLoadConfigWnd::OnDatalogReset()
{
	m_DatalogSelected_index = 0;
	if(m_comboBox_DatalogNames!=NULL)
	{
		m_comboBox_DatalogNames->ResetContent();
		m_comboBox_DatalogNames->AddString("Datalog:Destination Name.");
		m_comboBox_DatalogNames->SetCurSel(0);
	}
}

void CLoadConfigWnd::OnDatalogReload()
{
	m_DatalogSelected_index = 0;
	if(m_comboBox_DatalogNames== NULL)
		return;
	m_comboBox_DatalogNames->ResetContent();
	if(max_opt_count > m_datalogOptionsCount)
	for(int i=0;i<this->m_datalogOptionsCount;i++)
	{
		if(strlen(m_datalogOptionsDestList[i]) < 80)
		{
			m_comboBox_DatalogNames->AddString(m_datalogOptionsDestList[i]);
		}
		else
		{
			m_comboBox_DatalogNames->AddString("TOO LONG");
		}
	}
	m_comboBox_DatalogNames->SetCurSel(0);
}

void CLoadConfigWnd::OnDatalogOptsModify()
{
	if(m_dlog_activate == false)
	{
		m_DatalogSelected_index=
		m_comboBox_DatalogNames->GetCurSel();
	}
}


void CLoadConfigWnd::updateLoadConfigState(LoadConfigStates state)
{
	char buffer[256];
	//updateLoadConfigState
	return;	
	m_currentState = state;

	switch(m_currentState)
	{
		case initState:
				handlerTypeBtn->EnableWindow(FALSE);
				ptrLoadBtn->EnableWindow(FALSE);
				unloadCurrentProgramBtn->EnableWindow(FALSE);
				bigStartResumeBtn->EnableWindow(FALSE);
				pStOperatnlWnd->EnableWindow(TRUE);
				pm_childW_HardBinInfo->EnableWindow(FALSE);
				pm_childW_SoftBinInfo->EnableWindow(FALSE);
				//pm_childW_MapInfo->EnableWindow(FALSE);
				pm_childW_HardBinInfo->ShowWindow(SW_HIDE);
				pm_childW_SoftBinInfo->ShowWindow(SW_HIDE);
				//pm_childW_MapInfo->ShowWindow(SW_HIDE);
				break;
		case idleState:
				handlerTypeBtn->EnableWindow(FALSE);
				ptrLoadBtn->EnableWindow(TRUE);
				unloadCurrentProgramBtn->EnableWindow(TRUE);
				bigStartResumeBtn->EnableWindow(FALSE);
				pStOperatnlWnd->EnableWindow(FALSE);
				pm_childW_HardBinInfo->EnableWindow(FALSE);
				pm_childW_SoftBinInfo->EnableWindow(FALSE);
				//pm_childW_MapInfo->EnableWindow(FALSE);
				pm_childW_HardBinInfo->ShowWindow(SW_HIDE);
				pm_childW_SoftBinInfo->ShowWindow(SW_HIDE);
				//pm_childW_MapInfo->ShowWindow(SW_HIDE);
			break;
		case loadingState:
				handlerTypeBtn->EnableWindow(FALSE);
				ptrLoadBtn->EnableWindow(TRUE);
				unloadCurrentProgramBtn->EnableWindow(FALSE);
				bigStartResumeBtn->EnableWindow(FALSE);
				pStOperatnlWnd->EnableWindow(FALSE);
				pm_childW_HardBinInfo->EnableWindow(FALSE);
				pm_childW_SoftBinInfo->EnableWindow(FALSE);
				//pm_childW_MapInfo->EnableWindow(FALSE);
				pStOperatnlWnd->ShowWindow(SW_SHOW);
				pm_childW_HardBinInfo->ShowWindow(SW_HIDE);
				pm_childW_SoftBinInfo->ShowWindow(SW_HIDE);
				//pm_childW_MapInfo->ShowWindow(SW_HIDE);
			break;
		case loadedStated:
				handlerTypeBtn->EnableWindow(TRUE);
				ptrLoadBtn->EnableWindow(FALSE);
				unloadCurrentProgramBtn->EnableWindow(TRUE);
				bigStartResumeBtn->EnableWindow(TRUE);
				pStOperatnlWnd->EnableWindow(FALSE);
				pm_childW_HardBinInfo->EnableWindow(FALSE);
				pm_childW_SoftBinInfo->EnableWindow(FALSE);
				//pm_childW_MapInfo->EnableWindow(FALSE);
				pStOperatnlWnd->ShowWindow(SW_SHOW);
				pm_childW_HardBinInfo->ShowWindow(SW_HIDE);
				pm_childW_SoftBinInfo->ShowWindow(SW_HIDE);
				//pm_childW_MapInfo->ShowWindow(SW_HIDE);
			break;
		case runningState:
				handlerTypeBtn->EnableWindow(FALSE);
				ptrLoadBtn->EnableWindow(FALSE);
				unloadCurrentProgramBtn->EnableWindow(FALSE);
				bigStartResumeBtn->EnableWindow(TRUE);
				pStOperatnlWnd->EnableWindow(FALSE);
				//pm_childW_HardBinInfo->EnableWindow(TRUE);
				//pm_childW_SoftBinInfo->EnableWindow(TRUE);
				//pm_childW_MapInfo->EnableWindow(TRUE);
				pStOperatnlWnd->ShowWindow(SW_SHOW);
				//pm_childW_HardBinInfo->ShowWindow(SW_SHOW);
				//pm_childW_SoftBinInfo->ShowWindow(SW_SHOW);
				//pm_childW_MapInfo->ShowWindow(SW_SHOW);
				//pm_childW_HardBinInfo->SetRedraw(true);
				//pm_childW_SoftBinInfo->SetRedraw(true);
				//pm_childW_MapInfo->SetRedraw(true);
			break;
		case pausingState:
				handlerTypeBtn->EnableWindow(FALSE);
				ptrLoadBtn->EnableWindow(FALSE);
				unloadCurrentProgramBtn->EnableWindow(TRUE);
				bigStartResumeBtn->EnableWindow(TRUE);
				pStOperatnlWnd->EnableWindow(TRUE);
				pm_childW_HardBinInfo->EnableWindow(TRUE);
				pm_childW_SoftBinInfo->EnableWindow(TRUE);
				//pm_childW_MapInfo->EnableWindow(TRUE);
				pStOperatnlWnd->ShowWindow(SW_SHOW);
				//pm_childW_HardBinInfo->ShowWindow(SW_SHOW);
				//pm_childW_SoftBinInfo->ShowWindow(SW_SHOW);
				//pm_childW_MapInfo->ShowWindow(SW_SHOW);
				//pm_childW_HardBinInfo->SetRedraw(true);
				//pm_childW_SoftBinInfo->SetRedraw(true);
				//pm_childW_MapInfo->SetRedraw(true);
				//pm_childW_SoftBinInfo->updateSoftBinInfo(testDataBlock);
				//pm_childW_HardBinInfo->updateHardBinInfo(testDataBlock);
			break;
		case pausedState:
				handlerTypeBtn->EnableWindow(FALSE);
				ptrLoadBtn->EnableWindow(FALSE);
				unloadCurrentProgramBtn->EnableWindow(TRUE);
				bigStartResumeBtn->EnableWindow(TRUE);
				pStOperatnlWnd->EnableWindow(TRUE);
				//pm_childW_HardBinInfo->EnableWindow(TRUE);
				//pm_childW_SoftBinInfo->EnableWindow(TRUE);
				//pm_childW_MapInfo->EnableWindow(TRUE);
				pStOperatnlWnd->ShowWindow(SW_SHOW);
				//pm_childW_HardBinInfo->ShowWindow(SW_SHOW);
				//pm_childW_SoftBinInfo->ShowWindow(SW_SHOW);
				//pm_childW_MapInfo->ShowWindow(SW_SHOW);
				//pm_childW_HardBinInfo->SetRedraw(true);
				//pm_childW_SoftBinInfo->SetRedraw(true);
				//pm_childW_MapInfo->SetRedraw(true);
				//pm_childW_SoftBinInfo->updateSoftBinInfo(testDataBlock);
				// pm_childW_HardBinInfo->updateHardBinInfo(testDataBlock);			
				break;
		case errorState:
				handlerTypeBtn->EnableWindow(FALSE);
				ptrLoadBtn->EnableWindow(TRUE);
				unloadCurrentProgramBtn->EnableWindow(TRUE);
				bigStartResumeBtn->EnableWindow(FALSE);
				pStOperatnlWnd->EnableWindow(FALSE);
				pm_childW_HardBinInfo->EnableWindow(FALSE);
				pm_childW_SoftBinInfo->EnableWindow(FALSE);
				//pm_childW_MapInfo->EnableWindow(FALSE);
				pStOperatnlWnd->ShowWindow(SW_HIDE);
				pm_childW_HardBinInfo->ShowWindow(SW_HIDE);
				pm_childW_SoftBinInfo->ShowWindow(SW_HIDE);
				//pm_childW_MapInfo->ShowWindow(SW_HIDE);
				pm_childW_HardBinInfo->SetRedraw(false);
				pm_childW_SoftBinInfo->SetRedraw(false);
				//pm_childW_MapInfo->SetRedraw(false);
				pm_childW_SoftBinInfo->updateSoftBinInfo(testDataBlock);
				pm_childW_HardBinInfo->updateHardBinInfo(testDataBlock);			
			break;
		case deviceEndEvent:
				pm_childW_HardBinInfo->EnableWindow(TRUE);
				pm_childW_SoftBinInfo->EnableWindow(TRUE);
				//pm_childW_MapInfo->EnableWindow(TRUE);
				pStOperatnlWnd->ShowWindow(SW_SHOW);
				pm_childW_HardBinInfo->ShowWindow(SW_SHOW);
				pm_childW_SoftBinInfo->ShowWindow(SW_SHOW);
				//pm_childW_MapInfo->ShowWindow(SW_SHOW);
				pm_childW_SoftBinInfo->updateSoftBinInfo(testDataBlock);
				pm_childW_HardBinInfo->updateHardBinInfo(testDataBlock);			
			break;
		default:
			sprintf(buffer,"Unknown STATE: %d ",m_currentState);
				break;
	}
}