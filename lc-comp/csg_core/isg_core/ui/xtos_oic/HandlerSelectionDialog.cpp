// HandlerSelectionDialog.cpp : implementation file
//

#include <map>
#include "stdafx.h"
#include "ProgramControlForOIC.h"
#include "oic.h"
#include "HandlerSelectionDialog.h"
#include "HandlerConfig.h"

// CHandlerSelectionDialog dialog

IMPLEMENT_DYNAMIC(CHandlerSelectionDialog, CDialog)
CHandlerSelectionDialog::CHandlerSelectionDialog(CLoadConfigWnd* ptrPMgrFOic, CWnd* pParent /*=NULL*/)
	: CDialog(CHandlerSelectionDialog::IDD, pParent),m_ptrProdMgrForOic(ptrPMgrFOic)
	, m_HandlerSelection(_T("")), m_haveValidHandler(false)
{
	printf("Here");
}

CHandlerSelectionDialog::~CHandlerSelectionDialog()
{
}

void CHandlerSelectionDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_LBString(pDX, IDC_HANDLER_LIST, m_HandlerSelection);
	DDX_Control(pDX, IDC_HANDLER_LIST, m_handlerList);
}


BEGIN_MESSAGE_MAP(CHandlerSelectionDialog, CDialog)
	ON_BN_CLICKED(IDC_HANDLER_CONFIG, OnBnClickedConfig)
END_MESSAGE_MAP()


// CHandlerSelectionDialog message handlers
BOOL CHandlerSelectionDialog::OnInitDialog()
{
	if (CDialog::OnInitDialog() != TRUE) return FALSE;

	m_haveValidHandler = false;

	m_handlerList.ResetContent();

	if (m_ptrProdMgrForOic->getCuriEquipmentList(m_prepList)) {
	unsigned int i;
	for(i = 0; i < this->m_prepList.size(); i++) {
		m_handlerList.AddString(m_prepList[i].c_str());
	}

	std::string curEquip;

	if (m_ptrProdMgrForOic->currentCuriEquipment(curEquip)) {
		// While the following function does return an error
		// if the string does not exist, LB_ERR, we don't care
		// about this as we do error checking in the OnOK & OnCancle
		// functions.
		m_handlerList.SelectString(-1, curEquip.c_str());
	}
	}

	return TRUE;

}

void CHandlerSelectionDialog::OnOK()
{
	int loc = 0;
	m_haveValidHandler = false;

	if ((loc = m_handlerList.GetCurSel()) != LB_ERR) {
		m_handlerList.GetText(loc, m_HandlerSelection);
		if (m_HandlerSelection.GetLength() > 0) {
			m_haveValidHandler = m_ptrProdMgrForOic->setCuriEquipment((LPCTSTR) m_HandlerSelection);
		}
	}

	CDialog::OnOK();
}
void CHandlerSelectionDialog::OnCancel()
{
	m_haveValidHandler = false;

	CDialog::OnCancel();
}

void CHandlerSelectionDialog::OnBnClickedConfig()
{
	//  After selecting Handler, place name in display
	int loc = 0;

	if ((loc = m_handlerList.GetCurSel()) != LB_ERR) {
		m_handlerList.GetText(loc, m_HandlerSelection);
		if (m_HandlerSelection.GetLength() > 0) {
			CHandlerConfig handlersetup(m_ptrProdMgrForOic, (LPCTSTR) m_HandlerSelection);
			if (IDOK != handlersetup.DoModal()) {
				// Some message box here....
			}
		}
	}
}
