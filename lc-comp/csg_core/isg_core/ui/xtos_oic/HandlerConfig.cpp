// HandlerConfig.cpp : implementation file
//
//#include <iostream>
//#include <fstream>
#include <map>
#include <string.h>
#include "stdafx.h"
#include "oic.h"
#include "HandlerConfig.h"


// CHandlerConfig dialog

IMPLEMENT_DYNAMIC(CHandlerConfig, CDialog)
CHandlerConfig::CHandlerConfig(CLoadConfigWnd* ptrProdMgrForOic,
							   const std::string& whichHandler,
							   CWnd* pParent /*=NULL*/)
	: m_ptrProdMgrForOic(ptrProdMgrForOic), 
	m_whichHandler(whichHandler),
	CDialog(CHandlerConfig::IDD, pParent)
	, m_gpibAddr(0)
{
	try {m_gpibTimo2i.clear(); } catch (...) {}
	try {m_gpibTimo2s.clear(); } catch (...) {}
	
	m_gpibTimo2i["10us"] = "1";
	m_gpibTimo2i["30us"] = "2";
	m_gpibTimo2i["100us"] = "3";
	m_gpibTimo2i["300us"] = "4";
	m_gpibTimo2i["1ms"] = "5";
	m_gpibTimo2i["3ms"] = "6";
	m_gpibTimo2i["10ms"] = "7";
	m_gpibTimo2i["30ms"] = "8";
	m_gpibTimo2i["100ms"] = "9";
	m_gpibTimo2i["300ms"] = "10";
	m_gpibTimo2i["1s"] = "11";
	m_gpibTimo2i["3s"] = "12";
	m_gpibTimo2i["10s"] = "13";
	m_gpibTimo2i["30s"] = "14";
	m_gpibTimo2i["100s"] = "15";
	m_gpibTimo2i["300s"] = "16";
	m_gpibTimo2i["1000s"] = "17";

	std::map<std::string, std::string>::iterator iter;

	for (iter = m_gpibTimo2i.begin(); iter != m_gpibTimo2i.end(); iter++) {
		m_gpibTimo2s[iter->second] = iter->first;
	}
}

CHandlerConfig::~CHandlerConfig()
{
}

void CHandlerConfig::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_GPIB_ADDR, m_gpibAddr);
	DDV_MinMaxUInt(pDX, m_gpibAddr, 1, 31);
}

BOOL CHandlerConfig::OnInitDialog()
{
	if (CDialog::OnInitDialog() != TRUE) return FALSE;
	CString hConf("Handler Configuration : ");
	hConf += CString(m_whichHandler.c_str());
	SetWindowText(hConf);
	std::string access = m_whichHandler + std::string(":GPIB:PrimaryAddress");
	const std::string& gpibAddr = m_ptrProdMgrForOic->robotGet(access);
//char buffer[50];
//sprintf(buffer, "gpibA: %d", gpibAddr.length());
//CSamsungOICToolGUIDlg::UpdateTestProgIO(buffer);
	if (gpibAddr.length() > 0) {
		GetDlgItem(IDC_GPIB_ADDR)->EnableWindow(TRUE);
		GetDlgItem(IDC_GPIB_SPIN)->EnableWindow(TRUE);
		GetDlgItem(IDC_READ_TIMEOUT)->EnableWindow(TRUE);
		GetDlgItem(IDC_TERM_CRLF)->EnableWindow(TRUE);
		GetDlgItem(IDC_TERM_CR)->EnableWindow(TRUE);
		GetDlgItem(IDC_TERM_LF)->EnableWindow(TRUE);
		GetDlgItem(IDC_ASSERT_EOI)->EnableWindow(TRUE);

		sscanf(gpibAddr.c_str(), "%u", &m_gpibAddr);
		access = m_whichHandler + std::string(":GPIB:Termination");
		const std::string& termStr = m_ptrProdMgrForOic->robotGet(access);
		if ((termStr.compare("\\r\\n") == 0) || (termStr.compare("\r\n") == 0)) ((CButton *)GetDlgItem(IDC_TERM_CRLF))->SetCheck(BST_CHECKED);
		else if ((termStr.compare("\\r") == 0) || (termStr.compare("\r") == 0)) ((CButton *)GetDlgItem(IDC_TERM_CR))->SetCheck(BST_CHECKED);
		else if ((termStr.compare("\\n") == 0) || (termStr.compare("\n") == 0)) ((CButton *)GetDlgItem(IDC_TERM_LF))->SetCheck(BST_CHECKED);

		std::map<std::string, std::string>::iterator iter;

		for (iter = m_gpibTimo2i.begin(); iter != m_gpibTimo2i.end(); iter++) {
			((CComboBox *)GetDlgItem(IDC_READ_TIMEOUT))->AddString(iter->first.c_str());
		}

		access = m_whichHandler + std::string(":GPIB:IbcTMO");
		const std::string& tmoStr = m_ptrProdMgrForOic->robotGet(access);

		iter = m_gpibTimo2s.find(tmoStr);
		if (iter != m_gpibTimo2s.end()) {
			((CComboBox *)GetDlgItem(IDC_READ_TIMEOUT))->SelectString(-1, iter->second.c_str());
		}

		access = m_whichHandler + std::string(":GPIB:IbcEOT");
		const std::string& eotStr = m_ptrProdMgrForOic->robotGet(access);
		if (eotStr.compare("1") == 0) ((CButton *)GetDlgItem(IDC_ASSERT_EOI))->SetCheck(BST_CHECKED);
		UpdateData(FALSE);

	}
	// Lets get the settings that they may want to change.
	return 	TRUE;
}

void CHandlerConfig::OnOK()
{
	UpdateData(TRUE);
	std::string access;
	if (TRUE == GetDlgItem(IDC_GPIB_ADDR)->IsWindowEnabled()) {
		char buffer[128];
		sprintf(buffer, "%u", m_gpibAddr);
		access = m_whichHandler + std::string(":GPIB:PrimaryAddress");
		m_ptrProdMgrForOic->robotSet(access, std::string(buffer));
	}
	if (TRUE == GetDlgItem(IDC_READ_TIMEOUT)->IsWindowEnabled()) {
		int loc;
		if ((loc = ((CComboBox *)GetDlgItem(IDC_READ_TIMEOUT))->GetCurSel()) != CB_ERR) {
			CString tmo;
			((CComboBox *)GetDlgItem(IDC_READ_TIMEOUT))->GetLBText(loc, tmo);
			if (tmo.GetLength() > 0) {
				std::map<std::string, std::string>::iterator iter;
				iter = m_gpibTimo2i.find((LPCTSTR) tmo);
				if (iter != m_gpibTimo2i.end()) {
					access = m_whichHandler + std::string(":GPIB:IbcTMO");
					m_ptrProdMgrForOic->robotSet(access, iter->second);
				}
			}
		}
	}
	// If one is enabled then all 4 are enabled...
	if (TRUE == GetDlgItem(IDC_TERM_CRLF)->IsWindowEnabled()) {
		access = m_whichHandler + std::string(":GPIB:Termination");
		if (BST_CHECKED == (((CButton *)GetDlgItem(IDC_TERM_CRLF))->GetCheck())) {
			m_ptrProdMgrForOic->robotSet(access, "\r\n");
		}
		else if (BST_CHECKED == (((CButton *)GetDlgItem(IDC_TERM_CR))->GetCheck())) {
			m_ptrProdMgrForOic->robotSet(access, "\r");
		}
		else if (BST_CHECKED == (((CButton *)GetDlgItem(IDC_TERM_LF))->GetCheck())) {
			m_ptrProdMgrForOic->robotSet(access, "\n");
		}

		access = m_whichHandler + std::string(":GPIB:IbcEOT");
		if (BST_CHECKED == (((CButton *)GetDlgItem(IDC_ASSERT_EOI))->GetCheck())) {
			m_ptrProdMgrForOic->robotSet(access, "1");
		} else {
			m_ptrProdMgrForOic->robotSet(access, "0");
		}
	}

	// If we have modified the active equipment, then init it again
	std::string currentEquip;
	if (m_ptrProdMgrForOic->currentCuriEquipment(currentEquip)) {
		if (currentEquip.compare(m_whichHandler) == 0) m_ptrProdMgrForOic->robotInvoke("init", "true");
	}

	CDialog::OnOK();

}

// HandlerConfig message handlers

BEGIN_MESSAGE_MAP(CHandlerConfig, CDialog)
END_MESSAGE_MAP()


// CHandlerConfig message handlers
