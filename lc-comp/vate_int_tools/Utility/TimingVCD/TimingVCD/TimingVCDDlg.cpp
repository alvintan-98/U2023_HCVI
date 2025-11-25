// TimingVCDDlg.cpp : implementation file
//

#include "stdafx.h"
#include "TimingVCD.h"
#include "TimingVCDDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

/////////////////////////////////////////////////////////////////////////////

#define MAX_INPUT_FILES 16
#define VCD_FILE_VERSION "ASL_TEST_TIMINGS_V1_0"
#define TIME_SCALE_NAME "1 mS"
#define TICK_START_HOLDOFF 1000
#define TICK_EXTRA_COUNT 100

/////////////////////////////////////////////////////////////////////////////
// CTimingVCDDlg dialog

CTimingVCDDlg::CTimingVCDDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CTimingVCDDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CTimingVCDDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_FOLDER, m_EDIT_Folder);
	DDX_Control(pDX, IDC_EDIT_INPUT_FILES, m_EDIT_Input_files);
	DDX_Control(pDX, IDC_EDIT_OUTPUT_FILE_NAME, m_EDIT_Output_file_name);
	DDX_Control(pDX, IDC_CHECK_Launch_viewer, m_CHECK_Launch_viewer);
}

BEGIN_MESSAGE_MAP(CTimingVCDDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_EN_CHANGE(IDC_EDIT_FOLDER, &CTimingVCDDlg::OnEnChangeEditFolder)
END_MESSAGE_MAP()


// CTimingVCDDlg message handlers

BOOL CTimingVCDDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
//	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here

	m_EDIT_Folder.SetWindowText(m_sFolder);
	m_EDIT_Output_file_name.SetWindowText(m_sOutput_file_name);
	m_CHECK_Launch_viewer.SetCheck(BST_CHECKED);

	update_input_files_array();

	return TRUE;  // return TRUE  unless you set the focus to a control
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CTimingVCDDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CTimingVCDDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

/////////////////////////////////////////////////////////////////////////////

void CTimingVCDDlg::update_input_files_array()
{
	m_saInputFiles.RemoveAll();
	m_saInputFiles.SetSize(0, MAX_INPUT_FILES);

	CString list;
	CString name;
	CString path;
	for (int i = 1; i <= MAX_INPUT_FILES; i++)
	{
		name.Format("vcd.%03d", i);
		path.Format("%s\\%s", m_sFolder, name);
		if (0 == _access(path, 0))
		{
			m_saInputFiles.Add(path);
			if (!list.IsEmpty())
				list += ", ";
			list += name;
		}
	}
	m_EDIT_Input_files.SetWindowText(list);
}

/////////////////////////////////////////////////////////////////////////////

bool CTimingVCDDlg::save_vcd_file()
{
	CString path = m_sFolder + "\\" + m_sOutput_file_name;

	CStdioFile output_file(path, CFile::modeCreate | CFile::modeWrite); // If the file exists, it is truncated to 0 length

	if (!write_vcd_header(output_file))
	{
		CString msg = "ERROR in write_vcd_header:\n" + m_sLastError;
		AfxMessageBox(msg);
		output_file.Close();
		return false;
	}
	
	if (!write_vcd_data(output_file))
	{
		CString msg = "ERROR in write_vcd_data:\n" + m_sLastError;
		AfxMessageBox(msg);
		output_file.Close();
		return false;
	}

	output_file.Close();

	return true;
}

bool CTimingVCDDlg::write_vcd_header(CStdioFile& output_file)
{
	int n_var = (int)m_saInputFiles.GetSize();
	if (n_var < 1)
	{
		m_sLastError = "No input files";
		return false;
	}

	/////////////////////////////////////////////////////////////////////////
	// Write standard header

	CString s;
	CString sub;

	time_t t;
	time(&t);
	sub = ctime(&t);
	sub.TrimRight('\n');
	s = "$date " + sub + " $end\n";
	output_file.WriteString(s);

	s.Format("$version %s $end\n", VCD_FILE_VERSION);
	output_file.WriteString(s);

	sub = TIME_SCALE_NAME;
	s = "$timescale " + sub + " $end\n";
	output_file.WriteString(s);

	/////////////////////////////////////////////////////////////////////////
	// Wtite VCD variables

	s = "$scope module Timings $end\n";
	output_file.WriteString(s);

	for (int i = 0; i < n_var; i++)
	{
		char c = '!' + i;
		s = m_saInputFiles.GetAt(i);
		int tpid = atoi(s.Right(3));
		s.Format("$var wire 1 %c TP%d $end\n", c, tpid);
		output_file.WriteString(s);
	}

	output_file.WriteString("$upscope $end\n");

	output_file.WriteString("$enddefinitions $end\n");

	/////////////////////////////////////////////////////////////////////////
	// Write initial values

	output_file.WriteString("#0\n$dumpvars\n");

	for (int i = 0; i < n_var; i++)
	{
		char c = '!' + i;
		s.Format("x%c\n", c);
		output_file.WriteString(s);
	}

	output_file.WriteString("$end\n");

	/////////////////////////////////////////////////////////////////////////

	return true;
}

bool CTimingVCDDlg::write_vcd_data(CStdioFile& output_file)
{
	int n_var = (int)m_saInputFiles.GetSize();
	int i_var = 0;
	int n = 0;
	int i = 0;
	HANDLE hFile = NULL;
	DWORD t = 0;
	DWORD tick_min = 0xFFFFFFFF;
	DWORD tick_max = 0;
	DWORD NumberOfBytesToRead = 0;
	DWORD NumberOfBytesRead = 0;
	char c = '!';
	PDWORD vcd_array = NULL;
	bool e = true;
	char s[32];

	/////////////////////////////////////////////////////////////////////////
	// Open all input files. Calculate min and max tick values

	for (i_var = 0; i_var < n_var; i_var++)
	{
		CString path = m_saInputFiles.GetAt(i_var);

		hFile = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			m_sLastError.Format("Could not open file: \n%s \n(error %d)\n", path, GetLastError());
			return false;
		}
		NumberOfBytesToRead = GetFileSize(hFile, NULL);
		if (NumberOfBytesToRead == INVALID_FILE_SIZE)
		{
			m_sLastError.Format("Could not get file size: \n%s \n(error %d)\n", path, GetLastError());
			return false;
		}
		n = NumberOfBytesToRead / sizeof(DWORD);

		vcd_array = (PDWORD)malloc(NumberOfBytesToRead);

		BOOL ok = ReadFile(hFile, vcd_array, NumberOfBytesToRead, &NumberOfBytesRead, NULL);
		if (!ok)
		{
			m_sLastError.Format("Could read from file: \n%s \n(error %d)\n", path, GetLastError());
			return false;
		}

		if (tick_min > vcd_array[0])
			tick_min = vcd_array[0];


		if (tick_max < vcd_array[n - 1])
			tick_max = vcd_array[n - 1];

		free(vcd_array);

		CloseHandle(hFile);
	}
	
	tick_min -= TICK_START_HOLDOFF;
	tick_max += TICK_EXTRA_COUNT;

	m_delta = tick_max - tick_min;

	/////////////////////////////////////////////////////////////////////////

	for (i_var = 0; i_var < n_var; i_var++)
	{
		c = '!' + i_var;

		CString path = m_saInputFiles.GetAt(i_var);

		hFile = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			m_sLastError.Format("Could not open file: \n%s \n(error %d)\n", path, GetLastError());
			return false;
		}
		NumberOfBytesToRead = GetFileSize(hFile, NULL);
		if (NumberOfBytesToRead == INVALID_FILE_SIZE)
		{
			m_sLastError.Format("Could not get file size: \n%s \n(error %d)\n", path, GetLastError());
			return false;
		}
		n = NumberOfBytesToRead / sizeof(DWORD);

		vcd_array = (PDWORD)malloc(NumberOfBytesToRead);

		BOOL ok = ReadFile(hFile, vcd_array, NumberOfBytesToRead, &NumberOfBytesRead, NULL);
		if (!ok)
		{
			m_sLastError.Format("Could read from file: \n%s \n(error %d)\n", path, GetLastError());
			free(vcd_array);
			return false;
		}

		for (i = 0; i < n; i++)
		{
			t = vcd_array[i] - tick_min;
			if (e)
			{
				sprintf(s, "#%lu\n1%c\n", t, c);
				e = false;
			}
			else
			{
				sprintf(s, "#%lu\n0%c\n", t, c);
				e = true;
			}
			output_file.WriteString(s);
		}

		t++;
		sprintf(s, "#%lu\nx%c\n", t, c);
		output_file.WriteString(s);

		if (i_var == 0)  // only for first diagram
		{
			// Extra value to make diagrams well visible on the screen
			sprintf(s, "#%lu\nx%c\n", m_delta, c);
			output_file.WriteString(s);
		}

		free(vcd_array);

		CloseHandle(hFile);
	}

	/////////////////////////////////////////////////////////////////////////

	return true;
}

/////////////////////////////////////////////////////////////////////////////

void CTimingVCDDlg::save_layout_file()
{
	double koef = 1.4425 * log(0.001 * m_delta) + 6.9746;

	////////////////////////////////////////////////////////////////////////////

	CString path_sav = m_sFolder + "\\" + m_sOutput_file_name;
	path_sav.Replace(".vcd", ".sav");

	// If the file exists, it is truncated to 0 length
	CStdioFile file_sav(path_sav, CFile::typeBinary | CFile::modeCreate | CFile::modeWrite);

	CString s;

	char ls = 0x0A;

	s.Format("[timestart] 0%c[size] 1920 1031%c[pos] -1 -1%c", ls, ls, ls);
	file_sav.WriteString(s);

	s.Format("*-%8.6f -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1%c", koef, ls);
	file_sav.WriteString(s);

	s.Format("@28%c", ls);
	file_sav.WriteString(s);

	int tpid = 0;

	int n_var = (int)m_saInputFiles.GetSize();
	for (int i = 0; i < n_var - 1; i++)
	{
		s = m_saInputFiles.GetAt(i);
		tpid = atoi(s.Right(3));
		s.Format("Timings.TP%d%c", tpid, ls);
		file_sav.WriteString(s);
	}

	if (n_var > 1)
	{
		s.Format("@29%c", ls);
		file_sav.WriteString(s);
	}

	s = m_saInputFiles.GetAt(n_var - 1);
	tpid = atoi(s.Right(3));
	s.Format("Timings.TP%d%c", tpid, ls);
	file_sav.WriteString(s);

	file_sav.Close();
}

/////////////////////////////////////////////////////////////////////////////

bool CTimingVCDDlg::launch_viewer()
{
	CString path_vcd = m_sFolder + "\\" + m_sOutput_file_name;

	CString path_sav = path_vcd;
	path_sav.Replace(".vcd", ".sav");

	CString command_line;
	command_line.Format("gtkwave.exe %s %s", path_vcd, path_sav);

	STARTUPINFO StartupInfo;
	memset(&StartupInfo, 0, sizeof(StartupInfo));

	PROCESS_INFORMATION ProcessInfo;
	memset(&ProcessInfo, 0, sizeof(ProcessInfo));

	BOOL ok = CreateProcess(
		NULL,                         // Application name
		(LPSTR)LPCSTR(command_line),  // Command line
		NULL,                         // Process Attributes
		NULL,                         // Thread Attributes
		FALSE,                        // Inherit Handles (TRUE,FALSE)
		NORMAL_PRIORITY_CLASS,        // Creation flags
		NULL,                         // environment block - use Create's
		NULL,                         // current directory of child process - use Create's
		&StartupInfo,
		&ProcessInfo
		);

	if (!ok)
	{
		DWORD dwLastError = GetLastError();
		AfxMessageBox("Failed to launch GTKWave.exe", MB_ICONWARNING | MB_OK);
		return false;
	}

	return true;
}

/////////////////////////////////////////////////////////////////////////////

void CTimingVCDDlg::OnOK()
{
	m_EDIT_Folder.GetWindowText(m_sFolder);
	m_sFolder.TrimRight('\\');

	update_input_files_array();

	m_EDIT_Output_file_name.GetWindowText(m_sOutput_file_name);
	CString s = m_sOutput_file_name.Right(4);
	if (s.CompareNoCase(".vcd"))
		m_sOutput_file_name.Append(".vcd");

	bool ok = save_vcd_file();
	if (!ok)
	{
		CDialog::OnOK();
		return;
	}

	save_layout_file();

	if (BST_CHECKED == m_CHECK_Launch_viewer.GetCheck())
	{
		ok = launch_viewer();
	}

	CDialog::OnOK();
}

void CTimingVCDDlg::OnCancel()
{
	m_EDIT_Folder          .GetWindowText(m_sFolder          );
	m_EDIT_Output_file_name.GetWindowText(m_sOutput_file_name);

	CDialog::OnCancel();
}

void CTimingVCDDlg::OnEnChangeEditFolder()
{
	m_EDIT_Folder.GetWindowText(m_sFolder);
	update_input_files_array();

	if (m_saInputFiles.GetSize() < 1)
		m_sOutput_file_name = "NO_INPUT_FILES";
	else
	{
		int pos = m_sFolder.ReverseFind('\\');
		int n = m_sFolder.GetLength() - 1 - pos;
		if (n > 0)
			m_sOutput_file_name = m_sFolder.Right(n) +  ".vcd";
		else
			m_sOutput_file_name = "timings.vcd";
	}
	m_EDIT_Output_file_name.SetWindowText(m_sOutput_file_name);

}

