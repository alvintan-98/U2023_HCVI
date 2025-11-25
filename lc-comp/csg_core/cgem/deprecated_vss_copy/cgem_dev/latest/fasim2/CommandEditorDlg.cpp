//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      3 $
//  $Date:          19.05.05 20:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The methods OnButtonAdd(), OnButtonEdit(),
//                  OnButtonPrmAdd(), OnButtonPrmDel()
//                  are upgraded.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          12.02.05 16:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The handler for the user message GM_SETCELLTEXT is added.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.01.03 17:17 $
//  $Author:        Suren Baghdasaryan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      CommandEditorDlg.cpp $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           16/01/03
//
//  Author:         Suren Baghdasaryan
//
//  Description:    Implementation for the CommandEditorDlg class.
//
//-----------------------------------------------------------------------------


// CommandEditorDlg.cpp : implementation file
//

#include "stdafx.h"
#include "fasim2.h"
#include "CommandEditorDlg.h"

#include "MainFrm.h"
#include "Fasim2Doc.h"
#include "ChildFrm.h"

#include "SMLMsg.h"

#include <DIRECT.H>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCommandEditorDlg dialog

#define TYPENAME_INT	"INTEGER"
#define TYPENAME_FLOAT	"FLOAT"
#define TYPENAME_STR	"STRING"
//#define TYPENAME_ARRAY	"ARRAY"

extern CFasim2App theApp;

CCommandEditorDlg::CCommandEditorDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCommandEditorDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CCommandEditorDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CCommandEditorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCommandEditorDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCommandEditorDlg, CDialog)
	//{{AFX_MSG_MAP(CCommandEditorDlg)
	ON_BN_CLICKED(IDC_APPLY, OnApply)
	ON_BN_CLICKED(IDC_BUTTON_ADD, OnButtonAdd)
	ON_BN_CLICKED(IDC_BUTTON_EDIT, OnButtonEdit)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, OnButtonDelete)
	ON_BN_CLICKED(IDC_BUTTON_PRM_ADD, OnButtonPrmAdd)
	ON_BN_CLICKED(IDC_BUTTON_PRM_EDIT, OnButtonPrmEdit)
	ON_BN_CLICKED(IDC_BUTTON_PRM_DEL, OnButtonPrmDel)
	ON_LBN_SELCHANGE(IDC_LIST_COMMANDS, OnSelchangeListCommands)
	ON_LBN_DBLCLK(IDC_LIST_COMMANDS, OnDblclkListCommands)
	ON_EN_CHANGE(IDC_EDIT_CMDNAME, OnChangeEditCmdname)
	ON_EN_CHANGE(IDC_EDIT_CMDDESC, OnChangeEditCmddesc)
	ON_EN_CHANGE(IDC_EDIT_MSG, OnChangeEditMsg)
	ON_BN_CLICKED(IDC_BUTTON_COPY, OnButtonCopy)
	//}}AFX_MSG_MAP
	ON_MESSAGE(GM_GETOPTIONS, OnGetOptions)
    ON_MESSAGE(GM_SELCHANGED, OnSelChanged)
    ON_MESSAGE(GM_SETCELLTEXT, OnSetCellText)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCommandEditorDlg message handlers

BOOL CCommandEditorDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();
	
	// TODO: Add extra initialization here
   
    m_pCmdFileName = theApp.GetCmdMsgCfgFile();
    CCommands* pCommands = &theApp.m_commands;

	CListBox* pList = (CListBox*)GetDlgItem(IDC_LIST_COMMANDS);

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

    // get grid window position and size by encircling group window.
    CWnd* pwndGroupPrms = GetDlgItem(IDC_STATIC_PARAMS);
    CPoint pntLT;
    CSize  sizeR;
    CRect rectParent;
    CRect rectPrm;

    GetWindowRect(rectParent);
    pwndGroupPrms->GetWindowRect(rectPrm);
    pntLT.x = rectPrm.left - rectParent.left  - 3;// + 2;
    pntLT.y = rectPrm.top - rectParent.top - 2;
    sizeR.cx = rectPrm.right - rectPrm.left - 1;// - 12;//30;
    sizeR.cy = rectPrm.bottom - rectPrm.top - 53;
    
    //CRect rect(226, 104, 560, 242);
    CRect rect(pntLT, sizeR);
    m_gridParams.Create(rect, this, 0);
    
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
//    m_arrTypes.Add(TYPENAME_ARRAY);

    EnableChanges();
    m_nLastCmdIndex = -1;

	m_mode = none;

    m_bIsSaved = FALSE;

    CWnd* pwndMessage = GetDlgItem(IDC_EDIT_MSG);
    VERIFY(m_fontMsg.CreateFont(
        14,                      // nHeight
        0,                       // nWidth
        0,                       // nEscapement
        0,                       // nOrientation
        FW_NORMAL,               // nWeight
        FALSE,                   // bItalic
        FALSE,                   // bUnderline
        0,                       // cStrikeOut
        ANSI_CHARSET,            // nCharSet
        OUT_DEFAULT_PRECIS,      // nOutPrecision
        CLIP_DEFAULT_PRECIS,     // nClipPrecision
        PROOF_QUALITY,			 // nQuality
        DEFAULT_PITCH | FF_SWISS,// nPitchAndFamily
        "Courier New"));   // lpszFacename

    pwndMessage->SetFont(&m_fontMsg);

	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CCommandEditorDlg::DestroyWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
	m_gridParams.DestroyWindow();

    m_fontMsg.DeleteObject();
    //
	return CDialog::DestroyWindow();
}


LRESULT CCommandEditorDlg::OnGetOptions(WPARAM wParam, LPARAM lParam)
{
	((CAdvGridGetOptData*)lParam)->m_pArray = &m_arrTypes;
	((CAdvGridGetOptData*)lParam)->m_nResult = RES_OK;
	return 0;
}

LRESULT CCommandEditorDlg::OnSelChanged(WPARAM wParam, LPARAM lParam)
{
	UINT nRow = ((CAdvGridGetOptData*)lParam)->m_nRow;
    UINT nCol = ((CAdvGridGetOptData*)lParam)->m_nCol;
    return 0;
}

LRESULT CCommandEditorDlg::OnSetCellText(WPARAM wParam, LPARAM lParam)
{
    m_ControlStates.bIDC_APPLY = TRUE;
    EnableChanges();
    return 0;
}



void CCommandEditorDlg::OnOK() 
{
	// TODO: Add extra validation here
    if (m_ControlStates.bIDC_APPLY)
    {
        //m_bIsSaved = false;
        OnApply();

        if (!m_bIsSaved)
        {
            return;
        }
    }
    //
	CDialog::OnOK();
}

void CCommandEditorDlg::OnCancel() 
{
	// TODO: Add extra cleanup here
/*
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
*/
    //	
	CDialog::OnCancel();
}

void CCommandEditorDlg::OnApply() 
{
    CPrmList	prmlist;//list;
    CCommand* pCmd = new CCommand();

    CString	szErrorDesc;
    try
    {
        // Validation of the message fields
        SetValidateCmd(pCmd);

        const char* pszCmdName = pCmd->GetName();

        if (m_mode == copy && isExistedCommand(pszCmdName))
        {
            GetDlgItem(IDC_EDIT_CMDNAME)->SetFocus();
            std::string sErrorDesc = "\nThe Specified message name is existed.";
            throw FAHSErrCode(sErrorDesc, illegal_msg_name);
        }

        // Message is valid
		CListBox* pListBox = (CListBox*)GetDlgItem(IDC_LIST_COMMANDS);

        CCommands*	pCommands = &theApp.m_commands;

		POSITION	pos;
		if (m_mode == add)
		{
			pCommands->AddCommand(pCmd);

            m_bIsSaved = Save();

            if (m_bIsSaved)
            {
                // Updating of the list box of the message names
                listBoxUpdate(add, pCmd, pListBox, pCommands);
            }
            else
            {
                // unsuccessful saving
                pCommands->RemCommand(pCmd);
                m_ControlStates.Init();
            }

            m_ControlStates.bIDC_BUTTON_ADD = TRUE;
            m_ControlStates.bIDC_BUTTON_DELETE = TRUE;
            m_ControlStates.bIDC_BUTTON_COPY = TRUE;
            m_ControlStates.bIDC_APPLY = FALSE;

		}   // if (m_mode == add)

        else if (m_mode == copy)
		{
			pCommands->AddCommand(pCmd);

            m_bIsSaved = Save();

            if (m_bIsSaved)
            {
                // Updating of the list box of the message names
                listBoxUpdate(copy, pCmd, pListBox, pCommands);

            }
            else
            {
                // unsuccessful saving
                pCommands->RemCommand(pCmd);
                m_ControlStates.Init();
            }
        }
        
		else    // m_mode == edit
		{
            CCommand* pItem = GetCommand(m_nLastCmdIndex);
            
            const char* pItemName = pItem->GetName();
            const char* pCmdName = pCmd->GetName();
            if (strcmp(pCmdName, pItemName) != 0)
            {
                pos = pCommands->AddCommand(pCmd);
                pCommands->RemCommand(pItem);
                delete pItem;
                
                m_bIsSaved = Save();
            }
            else
            {
                // create copy of the pItem
                CCommand* pItemCopy = new CCommand(*pItem);
	            
                pCommands->RemCommand(pItem);
    
	            *pItem = *pCmd;

                delete pCmd;

                pos = pCommands->AddCommand(pItem);
                
                m_bIsSaved = Save();

                if (m_bIsSaved)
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

            if (m_bIsSaved)
            {
                listBoxUpdate(edit, pCmd, pListBox, pCommands);
            }

            m_ControlStates.bIDC_BUTTON_ADD    = TRUE;
            m_ControlStates.bIDC_BUTTON_DELETE    = TRUE;
            m_ControlStates.bIDC_BUTTON_COPY = TRUE;
            m_ControlStates.bIDC_APPLY  = FALSE;
		}

//        if (bIsSaved)
//            m_bIsModified = true;

        EnableChanges();
    }
    catch(FAHSErrCode& exc)
    {
        switch (exc.err())
        {
        case illegal_msg_name:
            GetDlgItem(IDC_EDIT_CMDNAME)->SetFocus();
            break;
        case msg_def_error:
            GetDlgItem(IDC_EDIT_MSG)->SetFocus();
            break;
        case msg_desc_error:
		    GetDlgItem(IDC_EDIT_CMDDESC)->SetFocus();
            break;
        }
        szErrorDesc.Format(_T("Command message error.\n%s"), exc.what());
        AfxMessageBox(szErrorDesc, MB_OK  | MB_ICONSTOP);
//		POSITION pos = prmlist.GetHeadPosition();
//		while (pos)
//			delete prmlist.GetNext(pos);
		delete pCmd;
/*

    GetDlgItem(IDC_EDIT_CMDDESC)->GetWindowText(str);
	if (!pCmd->SetDesc(str))
	{
		GetDlgItem(IDC_EDIT_CMDDESC)->SetFocus();
        sErrorDesc = "\nDefine the description.";
        throw FAHSErrCode(sErrorDesc, msg_desc_error);

    msg_def_error,          //"Define the message.";
    msg_desc_error,         //"Define the description.";
    cmd_param_name_error,   //"Specify the parameter name,";
    cmd_param_type_error,   //"Specify the parameter type,";
    cmd_param_def_error,

*/
    }
    catch(FAHSErr& exc)
    {
        szErrorDesc.Format(_T("%s"), exc.what());
//        CString szError;
//        szError.Format(_T("Error! \n%s"), szErrorDesc);
        AfxMessageBox(szErrorDesc, MB_OK  | MB_ICONSTOP);
		POSITION pos = prmlist.GetHeadPosition();
		while (pos)
			delete prmlist.GetNext(pos);
		delete pCmd;

        m_gridParams.SetFocus();
	}
    catch(SECSError::SML_error& E)
    {
        szErrorDesc.Format(_T("%s"),
            E.ExAdditionalDescription());

        CString szError;
        szError.Format(_T("Error! \n%s"), szErrorDesc);
        AfxMessageBox(szError, MB_OK  | MB_ICONSTOP);
		POSITION pos = prmlist.GetHeadPosition();
		while (pos)
			delete prmlist.GetNext(pos);
		delete pCmd;

        m_gridParams.SetFocus();
	}
}

// Updating of the list box of the message names
void CCommandEditorDlg::listBoxUpdate(edit_mode mode,
                                      CCommand* pCmd,
                                      CListBox* pListBox,
                                      CCommands* pCommands)
{
//    CListBox* pListBox = (CListBox*)GetDlgItem(IDC_LIST_COMMANDS);
//    CCommands*	pCommands = &theApp.m_commands;
	int	nIndex;
	POSITION	pos;
    if (mode == add || mode == copy)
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
        //
    
        OnButtonEdit();
//        m_ControlStates.bIDC_BUTTON_ADD = TRUE;
//        m_ControlStates.bIDC_BUTTON_DELETE = TRUE;
//        m_ControlStates.bIDC_BUTTON_COPY = TRUE;
//        m_ControlStates.bIDC_APPLY = FALSE;
    }
    
    else if (mode = edit)
    {
        int nNewIndex = pListBox->GetCurSel();
        pListBox->DeleteString(m_nLastCmdIndex);

		nIndex = 0;
		pos = pCommands->GetFirstPosition();
		POSITION prev = pos;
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
    }
}



void CCommandEditorDlg::OnButtonAdd() 
{
	m_mode = add;
	((CListBox*)GetDlgItem(IDC_LIST_COMMANDS))->SetCurSel(-1);
    
	ClearParameterFields();
	GetDlgItem(IDC_EDIT_MSG)->SetWindowText("");
	GetDlgItem(IDC_EDIT_CMDDESC)->SetWindowText("");
	GetDlgItem(IDC_EDIT_CMDNAME)->SetWindowText("");

    m_ControlStates.bIDC_BUTTON_ADD = FALSE;
    m_ControlStates.bIDC_BUTTON_DELETE = FALSE;
    m_ControlStates.bIDC_BUTTON_EDIT = FALSE;
    m_ControlStates.bIDC_BUTTON_COPY = FALSE;

    m_ControlStates.bIDC_EDIT_CMDNAME = FALSE;
    m_ControlStates.bIDC_EDIT_CMDDESC       = FALSE;

    m_ControlStates.bGridParams     = TRUE;
    m_ControlStates.bIDC_BUTTON_PRM_ADD = TRUE;

    BOOL bPrmEnable = (BOOL)(m_gridParams.GetRowCount() > 0);
    m_ControlStates.bIDC_BUTTON_PRM_EDIT = bPrmEnable;
    m_ControlStates.bIDC_BUTTON_PRM_DEL = bPrmEnable;

    m_ControlStates.bIDC_EDIT_MSG = FALSE;

    m_ControlStates.bIDC_APPLY = FALSE;
    EnableChanges();

	GetDlgItem(IDC_EDIT_CMDNAME)->SetFocus();
	
}

void CCommandEditorDlg::OnButtonEdit() 
{
	m_mode = edit;

    CListBox*	pList = (CListBox*)GetDlgItem(IDC_LIST_COMMANDS);
    m_nLastCmdIndex = pList->GetCurSel();

    m_ControlStates.bIDC_BUTTON_ADD = FALSE;
    m_ControlStates.bIDC_BUTTON_DELETE = FALSE;
    m_ControlStates.bIDC_BUTTON_EDIT = FALSE;
    m_ControlStates.bIDC_BUTTON_COPY = FALSE;

    m_ControlStates.bIDC_EDIT_CMDNAME = FALSE;
    m_ControlStates.bIDC_EDIT_CMDDESC = FALSE;

    m_ControlStates.bGridParams     = TRUE;
    m_ControlStates.bIDC_BUTTON_PRM_ADD = TRUE;
    
    BOOL bPrmEnable = (BOOL)(m_gridParams.GetRowCount() > 0);
    m_ControlStates.bIDC_BUTTON_PRM_EDIT = bPrmEnable;
    m_ControlStates.bIDC_BUTTON_PRM_DEL = bPrmEnable;

    m_ControlStates.bIDC_EDIT_MSG = FALSE;

    EnableChanges();

	GetDlgItem(IDC_EDIT_CMDNAME)->SetFocus();
}

void CCommandEditorDlg::OnButtonDelete() 
{
	CListBox* pList = (CListBox*)GetDlgItem(IDC_LIST_COMMANDS);
	if (pList->GetCurSel() != -1 && 
        AfxMessageBox("Are you sure you want to delete the message?",
                      MB_YESNO | MB_ICONQUESTION) == IDYES)
	{
		CCommand* pCmd = GetCurCommand();
        CCommands* pCommands = &theApp.m_commands;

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

                OnSelchangeListCommands();
            }
            else 
            {
                pCommands->AddCommand(pCmd);
            }
        }
	}
}

void CCommandEditorDlg::OnButtonCopy() 
{
    OnButtonEdit();
    OnChangeEditCmdname();

    m_mode = copy;
    return;
}


void CCommandEditorDlg::OnButtonPrmAdd() 
{
	int i = m_gridParams.GetRowCount();
	m_gridParams.InsertRow(i);
	CString str;
	str.Format("param%d", i + 1);
	m_gridParams.SetCellText(i, 0, str);

    m_ControlStates.bIDC_APPLY = TRUE;

    BOOL bPrmEnable = (BOOL)(m_gridParams.GetRowCount() > 0);
    m_ControlStates.bIDC_BUTTON_PRM_EDIT = bPrmEnable;//TRUE;    
    m_ControlStates.bIDC_BUTTON_PRM_DEL = bPrmEnable;//TRUE;

    EnableChanges();
}

void CCommandEditorDlg::OnButtonPrmEdit() 
{
    int i = m_gridParams.GetRowCount();
    if (i <= 0)
        return;

    UINT nRow;  UINT nCol;
	BOOL bGetCurSel = m_gridParams.GetCurSel(&nRow, &nCol);
    if (!bGetCurSel)
    {
        AfxMessageBox("Please select editing parameter attribute", 
                      MB_OK | MB_ICONWARNING);
        return;
    }

    CRect refRect;
    m_gridParams.GetSubItemRect(nRow, nCol, LVIR_ICON, refRect);

    CPoint pt((refRect.left + refRect.right)/2,
             (refRect.top + refRect.bottom)/2);
    LPARAM lParam = MAKELPARAM(pt.x, pt.y);

    m_gridParams.SendMessage(WM_LBUTTONDBLCLK, (WPARAM)1, lParam);
}

void CCommandEditorDlg::OnButtonPrmDel() 
{
	UINT nRow;
	BOOL bGetCurSel = m_gridParams.GetCurSel(&nRow, NULL);
	if (bGetCurSel)
    {
        m_gridParams.DeleteRow(nRow);
        m_ControlStates.bIDC_APPLY = TRUE;

        BOOL bPrmEnable = (BOOL)(m_gridParams.GetRowCount() > 0);
        m_ControlStates.bIDC_BUTTON_PRM_EDIT = bPrmEnable;//TRUE;    
        m_ControlStates.bIDC_BUTTON_PRM_DEL = bPrmEnable;//TRUE;

        EnableChanges();
    }
    else
    {
        AfxMessageBox("Please select deleting parameter", 
                      MB_OK | MB_ICONWARNING);
    }
}


void CCommandEditorDlg::OnSelchangeListCommands() 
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

	ClearParameterFields();
	CCommand* pCmd = GetCurCommand();
	if (pCmd)
	{
        CString sName;
        sName.Format(_T("%s %s"), pCmd->GetName(), pCmd->GetAbbreviation());

        GetDlgItem(IDC_EDIT_CMDNAME)->SetWindowText(sName);
		GetDlgItem(IDC_EDIT_MSG)->SetWindowText(pCmd->GetMsg());
		GetDlgItem(IDC_EDIT_CMDDESC)->SetWindowText(pCmd->GetDesc());

		CParam* pPrm;
		POSITION pos;
		CString	str;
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
//            case (type_array):
//	            m_gridParams.SetCellText(i, 1, TYPENAME_ARRAY);
//	            break;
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
		GetDlgItem(IDC_EDIT_CMDNAME)->SetWindowText("");
		GetDlgItem(IDC_EDIT_MSG)->SetWindowText("");
		GetDlgItem(IDC_EDIT_CMDDESC)->SetWindowText("");
	}

    m_ControlStates.Init();
    m_ControlStates.bIDC_BUTTON_DELETE = TRUE;
    m_ControlStates.bIDC_BUTTON_EDIT = TRUE;
    m_ControlStates.bIDC_BUTTON_COPY = TRUE;
    EnableChanges();

    m_mode = none;
}

void CCommandEditorDlg::OnDblclkListCommands() 
{
    OnButtonEdit();	
}


void CCommandEditorDlg::OnChangeEditCmdname() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
    m_ControlStates.bIDC_APPLY = TRUE;
    EnableChanges();
}

void CCommandEditorDlg::OnChangeEditCmddesc() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
    m_ControlStates.bIDC_APPLY = TRUE;
    EnableChanges();
}

void CCommandEditorDlg::OnChangeEditMsg() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
    m_ControlStates.bIDC_APPLY = TRUE;
    EnableChanges();
}
//////////////////////////////////////////////////////////////////////////

void CCommandEditorDlg::ClearParameterFields()
{
	int i;
	i = m_gridParams.GetRowCount();
	while (i)
	{
		m_gridParams.DeleteRow(0);
		i--;
	}
}

void CCommandEditorDlg::EnableChanges(void)
{
	GetDlgItem(IDC_LIST_COMMANDS)->EnableWindow(m_ControlStates.bIDC_LIST_COMMANDS);

	((CEdit*)GetDlgItem(IDC_EDIT_CMDNAME))->SetReadOnly(m_ControlStates.bIDC_EDIT_CMDNAME);
	m_gridParams.EnableWindow(m_ControlStates.bGridParams);
	((CEdit*)GetDlgItem(IDC_EDIT_MSG))->SetReadOnly(m_ControlStates.bIDC_EDIT_MSG);
	((CEdit*)GetDlgItem(IDC_EDIT_CMDDESC))->SetReadOnly(m_ControlStates.bIDC_EDIT_CMDDESC);
    
	GetDlgItem(IDC_BUTTON_PRM_ADD)->EnableWindow(m_ControlStates.bIDC_BUTTON_PRM_ADD);
    GetDlgItem(IDC_BUTTON_PRM_EDIT)->EnableWindow(m_ControlStates.bIDC_BUTTON_PRM_EDIT);
	GetDlgItem(IDC_BUTTON_PRM_DEL)->EnableWindow(m_ControlStates.bIDC_BUTTON_PRM_DEL);

	GetDlgItem(IDC_BUTTON_ADD)->EnableWindow(m_ControlStates.bIDC_BUTTON_ADD);
	GetDlgItem(IDC_BUTTON_EDIT)->EnableWindow(m_ControlStates.bIDC_BUTTON_EDIT);	
	GetDlgItem(IDC_BUTTON_DELETE)->EnableWindow(m_ControlStates.bIDC_BUTTON_DELETE);
	GetDlgItem(IDC_BUTTON_COPY)->EnableWindow(m_ControlStates.bIDC_BUTTON_COPY);
    
	GetDlgItem(IDOK)->EnableWindow(m_ControlStates.bIDOK);
	GetDlgItem(IDCANCEL)->EnableWindow(m_ControlStates.bIDCANCEL);
    GetDlgItem(IDC_APPLY)->EnableWindow(m_ControlStates.bIDC_APPLY);    
}


//bool CCommandEditorDlg::IsModified(void)
//{
//    return m_bIsModified;
//}


// Set and Validation of the message fields
void CCommandEditorDlg::SetValidateCmd(CCommand* pCmd)//,
                                       //CPrmList& prmlist)//,//CString& szErrorDesc)
throw (eFAHSErrCode)
{
    CString	str;
    std::string sErrorDesc;
    
    GetDlgItem(IDC_EDIT_CMDNAME)->GetWindowText(str);
    
	if (!pCmd->SetName(str))
	{
        GetDlgItem(IDC_EDIT_CMDNAME)->SetFocus();
        sErrorDesc = "\nSpecify the message name.";
        throw FAHSErrCode(sErrorDesc, illegal_msg_name);
//        sErrorDesc = "\nSpecify the message name.";
//        throw FAHSErr(sErrorDesc);
	}

	GetDlgItem(IDC_EDIT_MSG)->GetWindowText(str);
	if (!pCmd->SetMsg(str))
	{
		GetDlgItem(IDC_EDIT_MSG)->SetFocus();
        sErrorDesc = "\nDefine the message.";
        throw FAHSErrCode(sErrorDesc, msg_def_error);
	}

    GetDlgItem(IDC_EDIT_CMDDESC)->GetWindowText(str);
	if (!pCmd->SetDesc(str))
	{
		GetDlgItem(IDC_EDIT_CMDDESC)->SetFocus();
        sErrorDesc = "\nDefine the description.";
        throw FAHSErrCode(sErrorDesc, msg_desc_error);
	}

    CParam*		pParam;
	unsigned int i = 0;
    while (i < m_gridParams.GetRowCount())
	{
		m_gridParams.GetCellText(i, 1, str);
        
		if (str.Compare(TYPENAME_INT) == 0)
			pParam = new CIntParam();
		else if (str.Compare(TYPENAME_FLOAT) == 0)
			pParam = new CFloatParam();
		else if (str.Compare(TYPENAME_STR) == 0)
			pParam = new CStrParam();
//        else if (str.Compare(TYPENAME_ARRAY) == 0)
//	        pParam = new CArrayParam();
		else
		{
			m_gridParams.SetCurSel(i, 1);
            sErrorDesc = "\nSpecify the parameter type.";
            throw FAHSErrCode(sErrorDesc, cmd_param_type_error);
		}

		m_gridParams.GetCellText(i, 0, str);
		if (pParam->SetName(str))
		{
			// set default value of parameter.
            m_gridParams.GetCellText(i, 2, str);
			if (str.GetLength())
			{
				if (pParam->Validate(str))
					pParam->SetAttribStr(attr_def, str);
				else
				{
					m_gridParams.SetCurSel(i, 2);
                    sErrorDesc = "\nInvalid default value of parameter.";
                    throw FAHSErrCode(sErrorDesc, cmd_param_def_error);
				}
			}

            // set min value of parameter.
            m_gridParams.GetCellText(i, 3, str);
			if (str.GetLength())
			{
				if (pParam->Validate(str))
					pParam->SetAttribStr(attr_min, str);
				else
				{
					m_gridParams.SetCurSel(i, 3);
                    sErrorDesc = "\nInvalid minimum value of parameter.";
                    throw FAHSErrCode(sErrorDesc, cmd_param_def_error);
				}
			}

            // set max value of parameter.
            m_gridParams.GetCellText(i, 4, str);
			if (str.GetLength())
			{
				if (pParam->Validate(str))
					pParam->SetAttribStr(attr_max, str);
				else
				{
					m_gridParams.SetCurSel(i, 4);
                    sErrorDesc = "\nInvalid maximum value of parameter.";
                    throw FAHSErrCode(sErrorDesc, cmd_param_def_error);
				}
			}

            pCmd->AddParam(pParam);
		}
		else
		{
			m_gridParams.SetCurSel(i, 0);
            sErrorDesc = "\nSpecify the parameter name.";
            throw FAHSErrCode(sErrorDesc, cmd_param_def_error);
		}
		i++;
	}

//if (bError)
//	m_gridParams.SetFocus();

    // Check SML syntax
    const char* pSML = pCmd->GetMsg();
    try
    {
        CSMLMsg::ValiditySMLMsg(pSML);
    }
    catch(SECSError::SML_item_value_error E)
    {
        if (pCmd->GetParamsCount() == 0)
        //if (prmlist.GetCount() == 0)
        {
//            const char* pszErrDI = E.ExAdditionalDescription();
//            char* p = strchr(pszErrDI, '%');
            //std::string sErrDesc;
            format(sErrorDesc, "%s", E.ExAdditionalDescription());
            throw FAHSErrCode(sErrorDesc, msg_def_error);
        }
    }
    catch(SECSError::SML_error& E)
    {
        // Process SML error
        char* pCRr = strchr(pSML,'\r');
        char* pCRn = strchr(pSML,'\n');
        char* pCR = NULL;
        if ( pCRr && pCRn)
            pCR = (pCRr < pCRn)? pCRr :pCRn;
        else
            pCR = (pCRr)? pCRr : pCRn;
        int nLen = (pCR)? (pCR - pSML) : 10;
        format(sErrorDesc, "\n%.*s ...  \n%s\n%s\n%s",
                    nLen, pSML, E.ExBaseDescription(), E.ExDescription(),
                    E.ExAdditionalDescription());
        throw FAHSErrCode(sErrorDesc, msg_def_error);
    }
}

CCommand* CCommandEditorDlg::GetCurCommand()
{
	CListBox* pList = (CListBox*)GetDlgItem(IDC_LIST_COMMANDS);

    CCommands* pCommands = &theApp.m_commands;

	int nIndex;
	if ((nIndex = pList->GetCurSel()) > -1)
		return pCommands->GetCommand((POSITION)pList->GetItemData(nIndex));
	return NULL;
}

CCommand* CCommandEditorDlg::GetCommand(int nIndex)
{
	CListBox* pList = (CListBox*)GetDlgItem(IDC_LIST_COMMANDS);

    CCommands* pCommands = &theApp.m_commands;
	if (nIndex > -1)
		return pCommands->GetCommand((POSITION)pList->GetItemData(nIndex));
	return NULL;
}

bool CCommandEditorDlg::isExistedCommand(const char* pszCmdName)
{
    CCommands* pCommands = &theApp.m_commands;

    CCommand* pCmd = pCommands->GetCommand(pszCmdName);
    if (pCmd)
        return true;
    else 
        return false;
}


BOOL CCommandEditorDlg::Save()
{
    CCommands*	pCommands = &theApp.m_commands;

    BOOL bSaveRet = pCommands->Save(m_pCmdFileName);
    
    if (!bSaveRet)
    {
        CString szMsg;
        szMsg.Format(_T("Cannot save the \"%s\" file!"), m_pCmdFileName);
        AfxMessageBox(szMsg, MB_OK | MB_ICONWARNING);
    }
    return bSaveRet;
}





//////////////////////////////////////////////////////////////////////////

/*
    CFont* pFont = pwndMessage->GetFont();
    LOGFONT logfont;
    pFont->GetLogFont(&logfont);
    logfont.lfHeight = 14;
    logfont.lfWeight = FW_NORMAL;
    logfont.lfCharSet = ANSI_CHARSET;   //lfWeight = FW_NORMAL;
//        logfont.lfOutPrecision = OUT_DEFAULT_PRECIS;
//        logfont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
    logfont.lfQuality = PROOF_QUALITY;
    logfont.lfPitchAndFamily = DEFAULT_PITCH | FF_SWISS;
    lstrcpy(logfont.lfFaceName, _T("Cuurier New"));  //Arial")); 
    CFont fontNew;
    BOOL bRes = fontNew.CreateFontIndirect(&logfont);
    pwndMessage->SetFont(&fontNew);
*/


/*
    {
        CFont* pFont = pwndMessage->GetFont();
        LOGFONT logfont;
        pFont->GetLogFont(&logfont);
        int a = 0;
    }
*/

/*
    CFont fontNew;
    BOOL bRes = fontNew.CreateFontIndirect(&logfont);
    CClientDC dc(pwndMessage);
    CFont* pOldFont = dc.SelectObject(&fontNew);


    {
    CFont* pFont = pwndMessage->GetFont();
    LOGFONT logfont;
    pFont->GetLogFont(&logfont);
    
    }

*/



/*
void CCommandEditorDlg::OnApply() 
{
	// TODO: Add your control notification handler code here
	CCommand* pCmd;
	CPrmList	list;
	pCmd = new CCommand();

	BOOL    bError = FALSE;
    CString	szErrorDesc;

    try
    {
        // Validation of the message fields
        bError = SetValidateCmd(pCmd, list, szErrorDesc);
    }
    catch(SECSError::SML_error& E)
    {
        bError = TRUE;
        szErrorDesc.Format(_T("%s"),
            E.ExAdditionalDescription());
    }
    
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
		CListBox* pListBox = (CListBox*)GetDlgItem(IDC_LIST_COMMANDS);

        CFasim2App* pFaSimApp = (CFasim2App*)AfxGetApp();
        CCommands*	pCommands = &(pFaSimApp->m_commands);

        BOOL bIsSaved = FALSE;
		int				nIndex;
		POSITION	pos;
		if (mode == add)
		{
            pCmd->SetParams(&list);
			pCommands->AddCommand(pCmd);

            bIsSaved = Save();
            if (bIsSaved)
            {
                // Updating of the list box of the message names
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
                //
            
                OnButtonEdit();

                m_ControlStates.bIDC_BUTTON_ADD    = TRUE;
                m_ControlStates.bIDC_BUTTON_DELETE    = TRUE;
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
                // Updating of the list box of the message names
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

            m_ControlStates.bIDC_BUTTON_ADD    = TRUE;
            m_ControlStates.bIDC_BUTTON_DELETE    = TRUE;
            m_ControlStates.bIDC_APPLY  = FALSE;
		}
        if (bIsSaved)
        {
            m_bIsModified = true;
        }
        EnableChanges();
	}
}

*/

/*

// Set and Validation of the message fields
void CCommandEditorDlg::SetValidateCmd(CCommand* pCmd,
                                   CPrmList& list)//,
                                   //CString& szErrorDesc)
throw (FAHErr)//SECSError::SML_error)
{
    //BOOL    bError = FALSE;
    CString	str;
    //CString szErrorDesc;
    std::string sErrorDesc;
    
    GetDlgItem(IDC_EDIT_CMDNAME)->GetWindowText(str);
	if (!pCmd->SetName(str))
	{
		GetDlgItem(IDC_EDIT_CMDNAME)->SetFocus();
        sErrorDesc = "\nSpecify the message name.";
		//bError = TRUE;
        throw FAHErr(sErrorDesc);
	}

//	if (!bError)
//	{
		GetDlgItem(IDC_EDIT_MSG)->GetWindowText(str);
		if (!pCmd->SetMsg(str))
		{
			GetDlgItem(IDC_EDIT_MSG)->SetFocus();
            sErrorDesc = "\nDefine the message.";
			//bError = TRUE;
            throw FAHErr(sErrorDesc);
		}
//		else
//		{
			GetDlgItem(IDC_EDIT_CMDDESC)->GetWindowText(str);
			if (!pCmd->SetDesc(str))
			{
				GetDlgItem(IDC_EDIT_CMDDESC)->SetFocus();
                sErrorDesc = "\nDefine the description.";
				//bError = TRUE;
                throw FAHErr(sErrorDesc);
			}
//		}

//		if (!bError)
//		{
			CParam*		pParam;
			unsigned int i = 0;
			//while (i < m_gridParams.GetRowCount() && !bError)
            while (i < m_gridParams.GetRowCount())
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
					//bError = TRUE;
					m_gridParams.SetCurSel(i, 1);
                    sErrorDesc = "\nSpecify the parameter type.";
                    throw FAHErr(sErrorDesc);
				}

//				if (!bError)
//				{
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
								//bError = TRUE;
								m_gridParams.SetCurSel(i, 2);
                                sErrorDesc = "\nInvalid default value of parameter.";
                                throw FAHErr(sErrorDesc);
							}
						}
						//if (!bError)
						//{
							m_gridParams.GetCellText(i, 3, str);	//	min
							if (str.GetLength())
							{
								if (pParam->Validate(str))
									pParam->SetAttribStr(attr_min, str);
								else
								{
									//bError = TRUE;
									m_gridParams.SetCurSel(i, 3);
                                    sErrorDesc = "\nInvalid minimum value of parameter.";
                                    throw FAHErr(sErrorDesc);
								}
							}
						//}
						//if (!bError)
						//{
							m_gridParams.GetCellText(i, 4, str);	//	max
							if (str.GetLength())
							{
								if (pParam->Validate(str))
									pParam->SetAttribStr(attr_max, str);
								else
								{
									//bError = TRUE;
									m_gridParams.SetCurSel(i, 4);
                                    sErrorDesc = "\nInvalid maximum value of parameter.";
                                    throw FAHErr(sErrorDesc);
								}
							}
						//}
					}
                    
					else
					{
						//bError = TRUE;
						m_gridParams.SetCurSel(i, 0);
                        sErrorDesc = "\nSpecify the parameter name.";
                        throw FAHErr(sErrorDesc);
					}
				//}
				i++;
			}

			//if (bError)
			//	m_gridParams.SetFocus();
		//}


    //}

    //if (!bError)
	//{
        //Check SML syntax
        const char* pSML = pCmd->GetMsg();
        try
        {
            CSMLMsg::ValiditySMLMsg(pSML);
        }
        catch(SECSError::SML_item_value_error E)
        {
            if (list.GetCount() == 0)
            {
//            const char* pszErrDI = E.ExAdditionalDescription();
//            char* p = strchr(pszErrDI, '%');
                //std::string sErrDesc;
                format(sErrorDesc, "%s", E.ExAdditionalDescription());
                throw FAHErr(sErrorDesc);
            }
        }
        catch(SECSError::SML_error& E)
        {
            // Process SML error
            //bError = TRUE;//FALSE;
            char* pCRr = strchr(pSML,'\r');
            char* pCRn = strchr(pSML,'\n');
            char* pCR = NULL;
            if ( pCRr && pCRn)
                pCR = (pCRr < pCRn)? pCRr :pCRn;
            else
                pCR = (pCRr)? pCRr : pCRn;
            int nLen = (pCR)? (pCR - pSML) : 10;
            format(sErrorDesc, "\n%.*s ...  \n%s\n%s\n%s",
                        nLen, pSML, E.ExBaseDescription(), E.ExDescription(),
                        E.ExAdditionalDescription());
            throw FAHErr(sErrorDesc);
        }
    //}

    //return bError;
}

*/

