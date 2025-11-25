// GPIBTest1Dlg.h : header file
//

#pragma once
#include "stdafx.h"
#include <string>
#include <map>
#include <list>
#include "GPIBParameters.h"

#include "ni_ttl_interface.h"
#include "afxwin.h"

// CGPIBTest1Dlg dialog
#define GPIB0        0                 // Board handle
#define ARRAYSIZE STRING_LEN1            // Size of read buffer
#define MAXLEN_FOR_STRING 256

typedef map<std::string,std::string> StringMapList;
typedef list<std::string> StringList;

class CReadPortThread {
private:
	unsigned long m_readData;
	std::string m_portData;
	unsigned long m_messageID;
	HWND m_mainWnd;
	ni_ttl_interface &m_ttl;
	bool m_endThread;
public:
	CReadPortThread(ni_ttl_interface & ttl) : m_ttl(ttl) {
		m_mainWnd = NULL; m_portData = std::string(""); m_messageID = 0; m_endThread = false; m_readData = 0;
	}
	CReadPortThread(ni_ttl_interface & ttl, HWND mainWnd, const std::string& portData, unsigned long messageID) : m_ttl(ttl) {
		m_mainWnd = mainWnd; m_portData = portData; m_messageID = messageID; m_endThread = false; m_readData = 0;
	}
	virtual ~CReadPortThread() {}
	inline const std::string& portData(void) { return m_portData; }
	inline const std::string& portData(const std::string& portRef) { m_portData = portRef; return m_portData; }
	inline unsigned long postTo(unsigned long messageID) { m_messageID = messageID; return m_messageID; }
	inline unsigned long postTo(void) { return m_messageID; }
	inline unsigned long readData(unsigned long readData) { m_readData = readData; return m_readData; }
	inline unsigned long readData(void) { return m_readData; }
	inline ni_ttl_interface& ttl(void) { return m_ttl; }
	inline void doEndThread(void) { m_endThread = true; }
	inline bool endThread(void) { return m_endThread; }
	inline HWND mainWnd(void) { return m_mainWnd; } 
};

#define WM_USER_READ_UPDATE1      (WM_USER + 1000 + 1)
#define WM_USER_EOT_COMPLETE      (WM_USER + 1000 + 2)

class CGPIBTest1Dlg : public CDialog, public ni_ttl_interface
{
// Construction
private:
	int deviceID_GPIB;
	std::string handlerConfFileStr;
	CComboBox *stateComboBox;
	CComboBox *replyComboBox;

	StringList coll_Settings; // set container for int/string values
	StringList myIncomingMesgMapList;
	StringList myEquipmentList;
	StringMapList myEquipmentMapList;

	std::string CGPIBTest1Dlg::searchStringAndReplace(std::string& actualString,
			std::string& searchStr, std::string& replaceStr);
	
	StringList coll; // set container for int/string values
	StringList localIncomingMesgMapList;
	StringList::iterator coll_pos;

	int counterMesgTable;
	static char myHandlerStatus[MAXLEN_FOR_STRING];
	CReadPortThread *m_readerPort;
	bool capableToRunAgain;

	bool copyStringList(StringList& des1tSettings, StringList& sourceSettings)
	{
		int counter=0;
		for(coll_pos=sourceSettings.begin(); coll_pos != sourceSettings.end(); ++coll_pos)
		{
			std::string f;
			std::string s;
			f =  coll_pos->data(); 
			s =	f;
			des1tSettings.push_front(s);
			counter++;
		}	 
		if(counter<=0) return false;
		else
			return true;
	}


public:
	CGPIBTest1Dlg(CWnd* pParent = NULL);	// standard constructor
	void OnBnClickedSotButton();
	LRESULT OnReadTTL(WPARAM wParam, LPARAM lParam);
	LRESULT OnEotComplete(WPARAM wParam, LPARAM lParam);
	static void SetHandlerStatus(char *strStatus);
	CString m_sendCommandEdit;	
// Dialog Data
	enum { IDD = IDD_GPIBTEST1_DIALOG };
	typedef enum { WRITE_CODE_TST, WRITE_CODE_READY_TO_TEST, WRITE_CODE_TEST_SITE1,
		WRITE_CODE_TEST_SITE2,WRITE_CODE_HANDLER_ID,
		WRITE_CODE_HANDLER_ID_REQ_DUT_ID,WRITE_CODE_UNKNOWN} 
	    WRITE_CODES_FOR_GPIB;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	int processGPIBMessages(int deviceDescriptor, char* bufferChar);
	CGeneralParameters myDlgHandlersPars;
	inline int getDeviceID_GPIB(void) { return deviceID_GPIB;};

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedFindInstr();
	afx_msg void OnBnClickedButton_Start();
	afx_msg void OnBnLoadConfig();
	afx_msg void OnBnClickedButtonStop();
	afx_msg void OnBnClickedButtonRs232Parameters();
	afx_msg void OnBnClickedButtonTtlParameters();
	afx_msg void OnBnClickedButtonGpibParameters();
	afx_msg void OnBnClickedRadio_GPIB();
	afx_msg void OnBnClickedRadio_RS232();
	afx_msg void OnBnClickedRadio_TTL();
	afx_msg void OnBnClickedButton4();
	std::string CGPIBTest1Dlg::getValueOfToken(std::string& token);
	std::string CGPIBTest1Dlg::getPortLineOfString(std::string& stringV1s);
	std::string CGPIBTest1Dlg::getNegOrPos(std::string& stringV1s);
	std::string CGPIBTest1Dlg::getCtrlString(std::string& stringV1s);
	std::string CGPIBTest1Dlg::getReadWriteOutInString(std::string& stringV1s);
	void loadConfigInfo(std::string& fileName);
	void loadConfigEquipmentListIntoDialog(std::string& fileName);
	void getElementValue(char *stringToBeProcessed, char* elementStr, char* valueFound);

	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	afx_msg void OnBnClickedAutoTestButton();
	afx_msg void OnBnClickedEowButton();

	afx_msg void OnBnClickedButtonHelp();
	// this function disable the TTL buttons and input/output entry points while the TTL is options are not configured
	virtual bool Enable_TTL_Windows(bool enableB);
	afx_msg void OnBnClickedButtonStartOfTest();
	afx_msg void OnBnClickedButtonAutoStartOnOff();
private:

	CFont m_TimeInfoFont;
	CFont m_BinInfoFont;
	void set_fonts(void);

	unsigned long m_eotSignal;
	bool m_autoTest;

	CButton m_site1;
	CButton m_site2;
	CButton m_site3;
	CButton m_site4;
	CButton m_site5;
	CButton m_site6;
	CButton m_site7;
	CButton m_site8;
	bool configFileLoaded;
private:
	CListBox m_mesgListBox;

	UINT m_binSite1;
	UINT m_binSite2;
	UINT m_binSite3;
	UINT m_binSite4;
public:

	afx_msg void OnCbnSelchangeComboReply();
	afx_msg void OnCbnSelchangeComboState();	
	afx_msg void OnCbnModifyComboState();
	afx_msg void OnCbnModifyComboReply();
	afx_msg void OnBnClickedForceStateBtn();
	afx_msg void OnBnClickedForceReplyBtn();
	afx_msg void OnStnClickedStaticSelectedHandler();
	afx_msg void OnCbnEditchangeComboEquiplist();
	afx_msg void OnCbnSelchangeComboEquiplist();
	afx_msg void OnCbnEditupdateComboEquiplist();
	afx_msg void OnCbnKillfocusComboEquiplist();
};
