//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      4 $
//  $Date:          17.02.05 19:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The functions
//                      void CCommandEditor::OnDel()
//                      void CCommandEditor::OnApply()
//                  are updated (in case that Save() return false).$
//  ---------------------------------------------------------------------------
//
//  $Revision:      3 $
//  $Date:          28.01.05 16:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The validation of a SML message before its addition
//                  to the command list is implemented.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          05.12.04 12:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The functions
//                      CCommand* CCommandEditor::GetCommand(int nIndex)
//                  is added.$
//  ---------------------------------------------------------------------------

//
//  $Revision:      1 $
//  $Date:          16.01.03 17:17 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      CCommandEditor.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/01/03
//
//  Author:         Victor Dallakyan
//
//  Description:    CCommandEditor dialog base class implementation.
//                  Interface for the CCommandEditor class.
//
//-----------------------------------------------------------------------------

// CommandEditor.cpp : implementation file
//

#include "stdafx.h"
#include "FASIM.h"
#include "CommandEditor.h"
#include "Commands.h"
#include "commondefs.h"

#include "SMLMsg.h"

#include <DIRECT.H>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCommandEditor dialog

#define TYPENAME_INT	"INTEGER"
#define TYPENAME_FLOAT	"FLOAT"
#define TYPENAME_STR	"STRING"
#define TYPENAME_ARRAY	"ARRAY"


CCommandEditor::CCommandEditor(CWnd* pParent /*=NULL*/)
	: CDialog(CCommandEditor::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCommandEditor)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CCommandEditor::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCommandEditor)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCommandEditor, CDialog)
	//{{AFX_MSG_MAP(CCommandEditor)
	ON_LBN_SELCHANGE(IDC_COMMANDS, OnSelchangeCommands)
	ON_BN_CLICKED(IDC_ADD, OnAdd)
	ON_BN_CLICKED(IDC_EDIT, OnEdit)
	ON_BN_CLICKED(IDC_DEL, OnDel)
	ON_BN_CLICKED(IDC_APPLY, OnApply)
	ON_BN_CLICKED(IDC_PRMADD, OnPrmadd)
	ON_BN_CLICKED(IDC_PRMEDIT, OnPrmedit)
	ON_BN_CLICKED(IDC_PRMDEL, OnPrmdel)
	ON_LBN_DBLCLK(IDC_COMMANDS, OnDblclkCommands)
	ON_LBN_SELCHANGE(IDC_LIST_SCND_MSG, OnSelchangeListScndMsg)
	ON_EN_CHANGE(IDC_CMDNAME, OnChangeCmdname)
	ON_EN_CHANGE(IDC_DESC, OnChangeDesc)
	ON_EN_CHANGE(IDC_MSG, OnChangeMsg)
	//}}AFX_MSG_MAP
	ON_MESSAGE(GM_GETOPTIONS, OnGetOptions)
    ON_MESSAGE(GM_SELCHANGED, OnSelChanged)
ON_MESSAGE(GM_SETCELLTEXT, OnSetCellText)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCommandEditor message handlers

BOOL CCommandEditor::Create(LPCTSTR lpszClassName,
                            LPCTSTR lpszWindowName,
                            DWORD dwStyle,
                            const RECT& rect,
                            CWnd* pParentWnd,
                            UINT nID,
                            CCreateContext* pContext) 
{
	// TODO: Add your specialized code here and/or call the base class
	return CDialog::Create(IDD, pParentWnd);
}

BOOL CCommandEditor::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
    CFASimApp* pFASimApp = (CFASimApp*)AfxGetApp();

    //	fill the commands
    CCommands*	pCommands = &pFASimApp->m_commands;
	CListBox* pList = (CListBox*)GetDlgItem(IDC_COMMANDS);

	CCommand*		pCmd;
	CString			str;
	POSITION		prev, pos = pCommands->GetFirstPosition();
	while (pos)
	{
		prev = pos;
		pCmd = pCommands->GetNext(pos);
        CString sName;
        sName.Format(_T("%s %s"), pCmd->GetName(), pCmd->GetAbbreviation());
        pList->SetItemData(pList->AddString(sName), (DWORD)prev);
	}

    m_gridParams.Create(CRect(242, 90, 572, 242), this, 0);
	m_gridParams.SetMsqReceiver(this);

	m_gridParams.InsertCol(m_gridParams.GetColCount(), "Name",
                           CAdvGrid::_editbox_, "param");
	m_gridParams.InsertCol(m_gridParams.GetColCount(), "Type",
                           CAdvGrid::_combobox_, "");

	m_gridParams.InsertCol(m_gridParams.GetColCount(), "Default",
                           CAdvGrid::_editbox_, "");
	m_gridParams.InsertCol(m_gridParams.GetColCount(), "Min",
                           CAdvGrid::_editbox_, "");
	m_gridParams.InsertCol(m_gridParams.GetColCount(), "Max",
                           CAdvGrid::_editbox_, "");

	m_arrTypes.Add(TYPENAME_INT);
	m_arrTypes.Add(TYPENAME_FLOAT);
	m_arrTypes.Add(TYPENAME_STR);
    m_arrTypes.Add(TYPENAME_ARRAY);

    EnableChanges();
    m_nLastCmdIndex = -1;

	mode = none;

    // fill the secondary 
    CSMLMap* pSMLMap = pFASimApp->m_pHostCfg->GetSMLMap();
    CListBox* pListSMLs = (CListBox*)GetDlgItem(IDC_LIST_SCND_MSG);

    CSMLMap::iterator iter;
    for (iter = pSMLMap->begin(); iter != pSMLMap->end(); iter++)
    {
        SMLMessage* msg = (*iter).second;
        std::string strSML = msg->strText;
        CString szSML(strSML.c_str());

        CString szType(msg->strType.c_str());
        pListSMLs->AddString(szType);
    }

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}


BOOL CCommandEditor::DestroyWindow() 
{
	m_gridParams.DestroyWindow();
	
	return CDialog::DestroyWindow();
}

LRESULT CCommandEditor::OnGetOptions(WPARAM wParam, LPARAM lParam)
{
	((CAdvGridGetOptData*)lParam)->m_pArray = &m_arrTypes;
	((CAdvGridGetOptData*)lParam)->m_nResult = RES_OK;
	return 0;
}

LRESULT CCommandEditor::OnSelChanged(WPARAM wParam, LPARAM lParam)
{
	UINT nRow = ((CAdvGridGetOptData*)lParam)->m_nRow;
    UINT nCol = ((CAdvGridGetOptData*)lParam)->m_nCol;
    return 0;
}

LRESULT CCommandEditor::OnSetCellText(WPARAM wParam, LPARAM lParam)
{
    m_ControlStates.bIDC_APPLY = TRUE;
    EnableChanges();
    return 0;
}


void CCommandEditor::OnPrmadd() 
{
	int i = m_gridParams.GetRowCount();
	m_gridParams.InsertRow(i);
	CString str;
	str.Format("param%d", i + 1);
	m_gridParams.SetCellText(i, 0, str);

    m_ControlStates.bIDC_APPLY = TRUE;
    EnableChanges();
}

void CCommandEditor::OnPrmedit() 
{
    int i = m_gridParams.GetRowCount();
    if (i <= 0)
        return;

    UINT nRow;  UINT nCol;
	BOOL bGetCurSel = m_gridParams.GetCurSel(&nRow, &nCol);
    if (!bGetCurSel)
        return;

    CRect refRect;
    m_gridParams.GetSubItemRect(nRow, nCol, LVIR_ICON, refRect);

    CPoint pt((refRect.left + refRect.right)/2,
             (refRect.top + refRect.bottom)/2);
    LPARAM lParam = MAKELPARAM(pt.x, pt.y);

    m_gridParams.SendMessage(WM_LBUTTONDBLCLK, (WPARAM)1, lParam);
//    m_ControlStates.bIDC_APPLY = TRUE;
//    EnableChanges();
}

void CCommandEditor::OnPrmdel() 
{
	UINT nRow;
	BOOL bGetCurSel = m_gridParams.GetCurSel(&nRow, NULL);
	if (bGetCurSel)
    {
        m_gridParams.DeleteRow(nRow);
        m_ControlStates.bIDC_APPLY = TRUE;
        EnableChanges();
    }
}

CCommand* CCommandEditor::GetCurCommand()
{
	CListBox*		pList = (CListBox*)GetDlgItem(IDC_COMMANDS);
	CCommands*	pCommands = &((CFASimApp*)AfxGetApp())->m_commands;
	int nIndex;
	if ((nIndex = pList->GetCurSel()) > -1)
		return pCommands->GetCommand((POSITION)pList->GetItemData(nIndex));
	return NULL;
}

CCommand* CCommandEditor::GetCommand(int nIndex)
{
	CListBox*		pList = (CListBox*)GetDlgItem(IDC_COMMANDS);
	CCommands*	pCommands = &((CFASimApp*)AfxGetApp())->m_commands;
	if (nIndex > -1)
		return pCommands->GetCommand((POSITION)pList->GetItemData(nIndex));
	return NULL;
}


void CCommandEditor::OnSelchangeCommands() 
{

    if (m_ControlStates.bIDC_APPLY)
    {
        int bRet = IDYES;
        bRet = AfxMessageBox("Do you want to apply the changes?",
                                MB_YESNO | MB_ICONQUESTION);
        if (bRet == IDYES)
        {
            OnApply();
        }
    }

    ((CListBox*)GetDlgItem(IDC_LIST_SCND_MSG))->SetCurSel(-1);

	ClearParameterFields();
	CCommand*		pCmd = GetCurCommand();
	if (pCmd)
	{
        CString sName;
        sName.Format(_T("%s %s"), pCmd->GetName(), pCmd->GetAbbreviation());

        GetDlgItem(IDC_CMDNAME)->SetWindowText(sName);
		GetDlgItem(IDC_MSG)->SetWindowText(pCmd->GetMsg());
		GetDlgItem(IDC_DESC)->SetWindowText(pCmd->GetDesc());

		CParam*		pPrm;
		POSITION	pos;
		CString		str;
		for (int i = 0; i < pCmd->GetParamsCount(); i++)
		{
			pPrm = pCmd->GetParam(i, &pos);
			m_gridParams.InsertRow(i);
			m_gridParams.SetCellText(i, 0, pPrm->GetName());
			switch (pPrm->GetType())
			{
			case (type_int):
				m_gridParams.SetCellText(i, 1, TYPENAME_INT);
				break;
			case (type_float):
				m_gridParams.SetCellText(i, 1, TYPENAME_FLOAT);
				break;
			case (type_str):
				m_gridParams.SetCellText(i, 1, TYPENAME_STR);
				break;
            case (type_array):
	            m_gridParams.SetCellText(i, 1, TYPENAME_ARRAY);
	            break;
			}

			if (pPrm->GetAttribStr(attr_def, str))
				m_gridParams.SetCellText(i, 2, str);
			else if (!pPrm->SupportsAttrib(attr_def))
				m_gridParams.SetCellState(i, 2, FALSE);

			if (pPrm->GetAttribStr(attr_min, str))
				m_gridParams.SetCellText(i, 3, str);
			else if (!pPrm->SupportsAttrib(attr_min))
				m_gridParams.SetCellState(i, 3, FALSE);

			if (pPrm->GetAttribStr(attr_max, str))
				m_gridParams.SetCellText(i, 4, str);
			else if (!pPrm->SupportsAttrib(attr_max))
				m_gridParams.SetCellState(i, 4, FALSE);


			CString str, sValues = "";
			POSITION pos = pPrm->GetFirstValuePos();
			while (pos)
			{
				pPrm->GetValueStr(pos, str);
				if (pos)
					sValues += str + ',';
				else
					sValues += str;
			}
			m_gridParams.SetCellText(i, 5, sValues);
		}
	}
	else
	{
		GetDlgItem(IDC_CMDNAME)->SetWindowText("");
		GetDlgItem(IDC_MSG)->SetWindowText("");
		GetDlgItem(IDC_DESC)->SetWindowText("");
	}

    m_ControlStates.Init();
    m_ControlStates.bIDC_DEL = TRUE;
    m_ControlStates.bIDC_EDIT = TRUE;
    EnableChanges();

    mode = none;

}

void CCommandEditor::ClearParameterFields()
{
	int i;
	i = m_gridParams.GetRowCount();
	while (i)
	{
		m_gridParams.DeleteRow(0);
		i--;
	}
}

void CCommandEditor::EnableChanges(void)
{
	GetDlgItem(IDC_COMMANDS)->EnableWindow(m_ControlStates.bIDC_COMMANDS);
    GetDlgItem(IDC_LIST_SCND_MSG)->EnableWindow(m_ControlStates.bIDC_LIST_SCND_MSG);

	((CEdit*)GetDlgItem(IDC_CMDNAME))->SetReadOnly(m_ControlStates.bIDC_CMDNAME);
	m_gridParams.EnableWindow(m_ControlStates.bGridParams);
	((CEdit*)GetDlgItem(IDC_MSG))->SetReadOnly(m_ControlStates.bIDC_MSG);
	((CEdit*)GetDlgItem(IDC_DESC))->SetReadOnly(m_ControlStates.bIDC_DESC);
    
	GetDlgItem(IDC_PRMADD)->EnableWindow(m_ControlStates.bIDC_PRMADD);
    GetDlgItem(IDC_PRMEDIT)->EnableWindow(m_ControlStates.bIDC_PRMEDIT);
	GetDlgItem(IDC_PRMDEL)->EnableWindow(m_ControlStates.bIDC_PRMDEL);

	GetDlgItem(IDC_ADD)->EnableWindow(m_ControlStates.bIDC_ADD);	
	GetDlgItem(IDC_EDIT)->EnableWindow(m_ControlStates.bIDC_EDIT);	
	GetDlgItem(IDC_DEL)->EnableWindow(m_ControlStates.bIDC_DEL);
    
	GetDlgItem(IDOK)->EnableWindow(m_ControlStates.bIDOK);
	GetDlgItem(IDCANCEL)->EnableWindow(m_ControlStates.bIDCANCEL);
    GetDlgItem(IDC_APPLY)->EnableWindow(m_ControlStates.bIDC_APPLY);    
}


void CCommandEditor::OnAdd() 
{
	mode = add;
	((CListBox*)GetDlgItem(IDC_COMMANDS))->SetCurSel(-1);
    
	ClearParameterFields();
	GetDlgItem(IDC_MSG)->SetWindowText("");
	GetDlgItem(IDC_DESC)->SetWindowText("");
	GetDlgItem(IDC_CMDNAME)->SetWindowText("");

    m_ControlStates.bIDC_ADD = FALSE;
    m_ControlStates.bIDC_DEL = FALSE;
    m_ControlStates.bIDC_EDIT = FALSE;

    m_ControlStates.bIDC_CMDNAME = FALSE;
    m_ControlStates.bIDC_DESC       = FALSE;

    m_ControlStates.bGridParams     = TRUE;
    m_ControlStates.bIDC_PRMADD = TRUE;
    m_ControlStates.bIDC_PRMEDIT = TRUE;
    m_ControlStates.bIDC_PRMDEL = TRUE;

    m_ControlStates.bIDC_MSG = FALSE;

    m_ControlStates.bIDC_APPLY = FALSE;
    EnableChanges();

	GetDlgItem(IDC_CMDNAME)->SetFocus();
}

void CCommandEditor::OnEdit() 
{
	mode = edit;

    CListBox*	pList = (CListBox*)GetDlgItem(IDC_COMMANDS);
    m_nLastCmdIndex = pList->GetCurSel();

    m_ControlStates.bIDC_ADD = FALSE;
    m_ControlStates.bIDC_DEL = FALSE;
    m_ControlStates.bIDC_EDIT = FALSE;

    m_ControlStates.bIDC_CMDNAME = FALSE;
    m_ControlStates.bIDC_DESC       = FALSE;

    m_ControlStates.bGridParams     = TRUE;
    m_ControlStates.bIDC_PRMADD = TRUE;
    m_ControlStates.bIDC_PRMEDIT = TRUE;
    m_ControlStates.bIDC_PRMDEL = TRUE;

    m_ControlStates.bIDC_MSG = FALSE;

    EnableChanges();

	GetDlgItem(IDC_CMDNAME)->SetFocus();
}

void CCommandEditor::OnDblclkCommands() 
{
	OnEdit();
}


void CCommandEditor::OnDel() 
{
	CListBox*		pList = (CListBox*)GetDlgItem(IDC_COMMANDS);
	if (pList->GetCurSel() != -1 && 
        AfxMessageBox("Are you sure you want to delete the message?",
                      MB_YESNO | MB_ICONQUESTION) == IDYES)
	{
		CCommand*		pCmd = GetCurCommand();
		CCommands*	pCommands = &((CFASimApp*)AfxGetApp())->m_commands;

        if (pCommands->RemCommand(pCmd))
        {
            if (Save())
            {
                delete pCmd;
                
                int i = pList->GetCurSel();
	            pList->DeleteString(i);
	            if (pList->GetCount())
	            {
		            if (i > 0)
			            pList->SetCurSel(i - 1);
		            else
			            pList->SetCurSel(i);
	            }

                OnSelchangeCommands();
            }
            else 
            {
                pCommands->AddCommand(pCmd);
            }
        }
	}
}


void CCommandEditor::OnApply()
{
	CCommand* pCmd;
	CPrmList	list;
	pCmd = new CCommand();

	BOOL    bError = FALSE;
    CString	szErrorDesc;

    // Validation of the message fields
    bError = SetValidateCmd(pCmd, list, szErrorDesc);
    
    if (bError)
	{
		CString szError;
        szError.Format(_T("Error! \n%s"), szErrorDesc);
        AfxMessageBox(szError, MB_OK  | MB_ICONSTOP);
		POSITION pos = list.GetHeadPosition();
		while (pos)
			delete list.GetNext(pos);
		delete pCmd;
	}
    

    if (!bError)
    {
        // Message is valid
		CListBox* pListBox = (CListBox*)GetDlgItem(IDC_COMMANDS);
		CCommands*	pCommands = &((CFASimApp*)AfxGetApp())->m_commands;
		int				nIndex;
		POSITION	pos;
		if (mode == add)
		{
			pCmd->SetParams(&list);
			pCommands->AddCommand(pCmd);

            if (Save())
            {
			    pos = pCommands->GetFirstPosition();
			    nIndex = 0;
			    while (pos)
			    {
				    if (pos != (POSITION)pListBox->GetItemData(nIndex))
					    break;
				    nIndex++;
				    pCommands->GetNext(pos);
			    }
                CString sName;
                sName.Format(_T("%s %s"), pCmd->GetName(), pCmd->GetAbbreviation());
			    nIndex = pListBox->InsertString(nIndex, sName);
			    pListBox->SetItemData(nIndex, (DWORD)pos);

                int nI = pListBox->GetCurSel();
                if (nI == -1)
                    pListBox->SetCurSel(nIndex);
                else
                    pListBox->SetCurSel(nI);
            
                OnEdit();

                m_ControlStates.bIDC_ADD    = TRUE;
                m_ControlStates.bIDC_DEL    = TRUE;
                m_ControlStates.bIDC_APPLY  = FALSE;
            }
            else //if (!Save())
            {
                // unsuccessful saving
                pCommands->RemCommand(pCmd);
                m_ControlStates.Init();
            }
		}
        
		else    // mode == edit
		{
            BOOL bIsSaved = FALSE;

            CCommand* pItem = GetCommand(m_nLastCmdIndex);
            
            const char* pItemName = pItem->GetName();
            const char* pCmdName = pCmd->GetName();
            if (strcmp(pCmdName, pItemName))
            {
                pos = pCommands->AddCommand(pCmd);
                pCommands->RemCommand(pItem);
                delete pItem;
                bIsSaved = Save();
            }
            else
            {
                // create pItemCopy 
                CCommand* pItemCopy = new CCommand();
	            pItemCopy->SetName(pItem->GetName());
                pItemCopy->SetAbbreviation(pItem->GetAbbreviation());
	            pItemCopy->SetMsg(pItem->GetMsg());
	            pItemCopy->SetDesc(pItem->GetDesc());
                int nParamsCount = pItem->GetParamsCount();
	            POSITION	pos;
                for (int i = 0; i < nParamsCount; i++)
	            {
		            CParam* pPrm = pItem->GetParam(i, &pos);
                    pItemCopy->AddParam(pPrm);
                }
                //
	            
                pCommands->RemCommand(pItem);
    
	            pItem->SetName(pCmd->GetName());
                pItem->SetAbbreviation(pCmd->GetAbbreviation());
	            pItem->SetMsg(pCmd->GetMsg());
	            pItem->SetDesc(pCmd->GetDesc());
	            pItem->SetParams(&list);

                delete pCmd;
                pos = pCommands->AddCommand(pItem);
                bIsSaved = Save();
                if (bIsSaved)
                {
                    delete pItemCopy;
                    pCmd = pItem;
                }
                else
                {
                    // restore (recover) 
                    pCommands->RemCommand(pItem);
                    pCommands->AddCommand(pItemCopy);
                }
            }

            if (bIsSaved)
            {
                // Update list box
                int nNewIndex = pListBox->GetCurSel();
                pListBox->DeleteString(m_nLastCmdIndex);

			    nIndex = 0;
			    pos = pCommands->GetFirstPosition();
			    POSITION	prev = pos;
                while (pCmd != pCommands->GetNext(pos))
			    {
				    prev = pos;
				    nIndex++;
			    }
                CString sName;
                sName.Format(_T("%s %s"), pCmd->GetName(), pCmd->GetAbbreviation());

                pListBox->InsertString(nIndex, sName);
			    pListBox->SetItemData(nIndex, (DWORD)prev);

                pListBox->SetCurSel(nNewIndex);
                //
            }

            m_ControlStates.bIDC_ADD    = TRUE;
            m_ControlStates.bIDC_DEL    = TRUE;
            m_ControlStates.bIDC_APPLY  = FALSE;
		}
        EnableChanges();
	}
}



void CCommandEditor::OnCancel() 
{
    if (m_ControlStates.bIDC_APPLY)
    {
        int bRet = IDYES;
        bRet = AfxMessageBox("Do you want to apply the changes?",
                                MB_YESNO | MB_ICONQUESTION);
        if (bRet == IDYES)
        {
            OnApply();
        }
    }
	
	CDialog::OnCancel();
}

void CCommandEditor::OnOK() 
{
    // TODO: Add extra validation here
    // Save Commands
    if (m_ControlStates.bIDC_APPLY)
        OnApply(); 
    //
    CDialog::OnOK();
}

void CCommandEditor::OnSelchangeListScndMsg() 
{
    if (m_ControlStates.bIDC_APPLY)
    {
        int bRet = IDYES;
        bRet = AfxMessageBox("Do you want to apply the changes?",
                                MB_YESNO | MB_ICONQUESTION);
        if (bRet == IDYES)
        {
            OnApply();
        }
    }

   	((CListBox*)GetDlgItem(IDC_COMMANDS))->SetCurSel(-1);


	CListBox*		pList = (CListBox*)GetDlgItem(IDC_LIST_SCND_MSG);
	int nIndex;
	nIndex = pList->GetCurSel();

    CString sName;
    pList->GetText(nIndex, sName);

    CFASimApp* pFASimApp = (CFASimApp*)AfxGetApp();
    
    std::string strMsgType = sName;
    MSGID msgID = pFASimApp->m_pHostCfg->GetSMLId(strMsgType);

    std::string strSML = pFASimApp->m_pHostCfg->GetSMLbyID(msgID);
    CString szDesc(pFASimApp->m_pHostCfg->GetSMLDescriptionbyID(msgID).c_str());
    
    GetDlgItem(IDC_CMDNAME)->SetWindowText(sName);
	GetDlgItem(IDC_MSG)->SetWindowText(strSML.c_str());
	GetDlgItem(IDC_DESC)->SetWindowText(szDesc);
    
    m_ControlStates.Init();
    m_ControlStates.bIDC_ADD = FALSE;
    m_ControlStates.bIDC_DEL = FALSE;
    m_ControlStates.bIDC_EDIT = FALSE;

    m_ControlStates.bIDC_APPLY = FALSE;
    EnableChanges();

    ClearParameterFields();
}

void CCommandEditor::OnChangeCmdname() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
    m_ControlStates.bIDC_APPLY = TRUE;
    EnableChanges();
}

void CCommandEditor::OnChangeDesc() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
    m_ControlStates.bIDC_APPLY = TRUE;
    EnableChanges();
}

void CCommandEditor::OnChangeMsg() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
    m_ControlStates.bIDC_APPLY = TRUE;
    EnableChanges();
}


BOOL CCommandEditor::Save()
{
    // Save messages
    //Getting the current working directory
    char buffer[MAX_PATH + 1];
    _getcwd(buffer, MAX_PATH);
    CString szCurDir;

    szCurDir.Format(_T("%s//%s\\%s"),
                buffer, CONFIG_FOLDER_NAME, CMD_FILE_NAME);
    int nLen = szCurDir.GetLength();
    const char* pszConf = szCurDir.GetBuffer(nLen);

    // prepare to save configuration data to appropriate ini file
    const char*	pFileName = pszConf;
    CCommands*	pCommands = &((CFASimApp*)AfxGetApp())->m_commands;    

    BOOL bSaveRet = pCommands->Save(pFileName);
    if (!bSaveRet)
    {
        CString szMsg;
        szMsg.Format(_T("Cannot save the \"%s\" file!"), CMD_FILE_NAME);
        AfxMessageBox(szMsg, MB_OK | MB_ICONWARNING);//MB_ICONINFORMATION);
    }
    return bSaveRet;
}

// Set and Validation of the message fields
BOOL CCommandEditor::SetValidateCmd(CCommand* pCmd,
                                   CPrmList& list,
                                   CString& szErrorDesc)
{
    BOOL    bError = FALSE;
    CString	str;
    GetDlgItem(IDC_CMDNAME)->GetWindowText(str);
	if (!pCmd->SetName(str))
	{
		GetDlgItem(IDC_CMDNAME)->SetFocus();
        szErrorDesc = "\nSpecify the message name.";
		bError = TRUE;
	}

	if (!bError)
	{
		GetDlgItem(IDC_MSG)->GetWindowText(str);
		if (!pCmd->SetMsg(str))
		{
			GetDlgItem(IDC_MSG)->SetFocus();
            szErrorDesc = "\nDefine the message.";
			bError = TRUE;
		}
		else
		{
			GetDlgItem(IDC_DESC)->GetWindowText(str);
			if (!pCmd->SetDesc(str))
			{
				GetDlgItem(IDC_DESC)->SetFocus();
                szErrorDesc = "\nDefine the description.";
				bError = TRUE;
			}
		}

		if (!bError)
		{
			CParam*		pParam;
			unsigned int i = 0;
			while (i < m_gridParams.GetRowCount() && !bError)
			{
				m_gridParams.GetCellText(i, 1, str);
				if (str.Compare(TYPENAME_INT) == 0)
					pParam = new CIntParam();
				else if (str.Compare(TYPENAME_FLOAT) == 0)
					pParam = new CFloatParam();
				else if (str.Compare(TYPENAME_STR) == 0)
					pParam = new CStrParam();
                else if (str.Compare(TYPENAME_ARRAY) == 0)
	                pParam = new CArrayParam();
				else
				{
					bError = TRUE;
					m_gridParams.SetCurSel(i, 1);
                    szErrorDesc = "\nSpecify the parameter type.";
				}

				if (!bError)
				{
					list.AddTail(pParam);
					m_gridParams.GetCellText(i, 0, str);
					if (pParam->SetName(str))
					{
						m_gridParams.GetCellText(i, 2, str);	    //	default
						if (str.GetLength())
						{
							if (pParam->Validate(str))
								pParam->SetAttribStr(attr_def, str);
							else
							{
								bError = TRUE;
								m_gridParams.SetCurSel(i, 2);
                                szErrorDesc = "\nInvalid default value of parameter.";
							}
						}
						if (!bError)
						{
							m_gridParams.GetCellText(i, 3, str);	//	min
							if (str.GetLength())
							{
								if (pParam->Validate(str))
									pParam->SetAttribStr(attr_min, str);
								else
								{
									bError = TRUE;
									m_gridParams.SetCurSel(i, 3);
                                    szErrorDesc = "\nInvalid minimum value of parameter.";
								}
							}
						}
						if (!bError)
						{
							m_gridParams.GetCellText(i, 4, str);	//	max
							if (str.GetLength())
							{
								if (pParam->Validate(str))
									pParam->SetAttribStr(attr_max, str);
								else
								{
									bError = TRUE;
									m_gridParams.SetCurSel(i, 4);
                                    szErrorDesc = "\nInvalid maximum value of parameter.";
								}
							}
						}
					}
                    
					else
					{
						bError = TRUE;
						m_gridParams.SetCurSel(i, 0);
                        szErrorDesc = "\nSpecify the parameter name.";
					}
				}
				i++;
			}

			if (bError)
				m_gridParams.SetFocus();
		}
	}

    if (!bError)
	{
        //Check SML syntax
        const char* pSML = pCmd->GetMsg();
        try
        {
            CSMLMsg::ValiditySMLMsg(pSML);
        }
        catch(SECSError::SML_item_value_error E)
        {}
        catch(SECSError::SML_error& E)
        {
            // Process SML error
            bError = TRUE;//FALSE;
            char* pCRr = strchr(pSML,'\r');
            char* pCRn = strchr(pSML,'\n');
            char* pCR = NULL;
            if ( pCRr && pCRn)
                pCR = (pCRr < pCRn)? pCRr :pCRn;
            else
                pCR = (pCRr)? pCRr : pCRn;
            int nLen = (pCR)? (pCR - pSML) : 10;
            szErrorDesc.Format(_T("\n%.*s ...  \n%s\n%s\n%s"), 
                        nLen, pSML, E.ExBaseDescription(), E.ExDescription(),
                        E.ExAdditionalDescription());
        }
    }

    return bError;
}

