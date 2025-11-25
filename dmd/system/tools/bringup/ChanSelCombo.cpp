#include "ChanSelCombo.h"
using namespace std;

#include "BringupFrame.h"

#include <wx/textctrl.h>        //for EVT_TEXT_ENTER
#include <wx/msgdlg.h>          //wxMessageBox
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>

#include <algorithm>
using namespace std;


/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCChanSelCombo, wxComboBox)      
    EVT_TEXT_ENTER(CSCBringupFrame::ID_COMBO_CHANNELSELECTOR, CSCChanSelCombo::OnTextEnter)
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCChanSelCombo::CSCChanSelCombo(wxWindow * pParent, wxWindowID id,
                                 const wxString & value, const wxPoint & pos,
                                 const wxSize & size, int n,
                                 const wxString choices[], long style)
    :
wxComboBox(pParent, id, value, pos, size, n, choices, style)
{
    Init();
}

CSCChanSelCombo::~CSCChanSelCombo()
{
#ifndef BU_WXWIN_2_8
    for (int i = 0; i < GetCount(); ++i) {
#else
    for (unsigned int i = 0; i < GetCount(); ++i) {
#endif
        ChanRangeList *plsChannels = (ChanRangeList *) GetClientData(i);
        delete plsChannels;
    }
}

void
CSCChanSelCombo::Init()
{
#define CHANNALS 48
#if 0 && defined(EMULATOR)
    Append(wxString::Format("(0..%d), 0..%d", CHANNALS - 1, CHANNALS - 1));
    int iIndex = 0;
    ChanRangeList *plsChannels = new ChanRangeList;

    plsChannels->push_back(ChanRange(0, CHANNALS - 1));
    for (int i = 0; i < CHANNALS; i++)
        plsChannels->push_back(ChanRange(i, i));
#else
    Append("0");
    int iIndex = 0;
    ChanRangeList *plsChannels = new ChanRangeList;

    plsChannels->push_back(ChanRange(0, 0));
#endif


    SetClientData(iIndex, plsChannels);
    SetSelection(iIndex);
}

void
CSCChanSelCombo::OnTextEnter(wxCommandEvent & event)
{
    event.Skip();
}

bool
CSCChanSelCombo::InsertIntoCombo(int iFrom, int iTo)
{
    m_uiFrom = iFrom;
    m_uiTo = iTo;

    m_bSegment = false;
    ChanRangeList *plsChannels = new ChanRangeList;

    if (GetChannels(*plsChannels)) {
        int iChanList = SuchChanRegList(*plsChannels);

        if (iChanList == -1) {
            AddToTop(m_sChannels, plsChannels);
        } else {
            delete plsChannels;

            Replace(iChanList, m_sChannels);
        }

        SetSelection(0);
        return true;
    } else {
        delete plsChannels;

        return false;
    }
}

 /**/ int
CSCChanSelCombo::SuchChanRegList(ChanRangeList & lsChannels)
{
    int iCount = GetCount();

    for (int i = 0; i < iCount; i++) {
        ChanRangeList *pChanRegLs = (ChanRangeList *) GetClientData(i);

        if (*pChanRegLs == lsChannels)
            return i;
    }

    return -1;                  //there is no such chan list 
}

void
CSCChanSelCombo::Replace(int iChanList, wxString str)
{
    ChanRangeList *pChanRL = (ChanRangeList *) GetClientData(iChanList);

    Delete(iChanList);
    AddToTop(str, pChanRL);
}

void
CSCChanSelCombo::AddToTop(wxString str, ChanRangeList * plsChannels)
{
    Append(m_sChannels);
    int iIndex = GetCount() - 1;

    SetClientData(iIndex, plsChannels);

    ChanRangeList *pCurrChanRL;
    wxString sName;

    for (int i = 0; i < iIndex; ++i) {
        sName = GetString(0);
        pCurrChanRL = (ChanRangeList *) GetClientData(0);
        Delete(0);
        Append(sName, pCurrChanRL);
    }
}

bool
CSCChanSelCombo::GetChannels(ChanRangeList & lsChannels)
{
    m_sChannels = GetValue();
    m_pChannels = m_sChannels.c_str();
    m_iLen = m_sChannels.Length();

    if (m_iLen == 0) {
        //::wxMessageBox("Channels range is empty");
        _MessageBox("Channels range is empty");
        return false;
    }

    m_sLog = "";
    if (ParseChannels(lsChannels)) {
        return true;
    } else {
        //::wxMessageBox(m_sLog);
        _MessageBox(m_sLog);
        return false;
    }
}

void
CSCChanSelCombo::FillChannels(ChanRangeList & lsChannels, int &iFrom,
                              int &iTo)
{
    if (m_bSegment) {
        int i;

        for (i = iFrom; i <= iTo; i++) {
            if (lsChannels.end() ==
                find(lsChannels.begin(), lsChannels.end(), ChanRange(i, i)))
                lsChannels.push_back(ChanRange(i, i));
        }
        for (i = iFrom; i >= iTo; i--) {
            if (lsChannels.end() ==
                find(lsChannels.begin(), lsChannels.end(), ChanRange(i, i)))
                lsChannels.push_back(ChanRange(i, i));
        }
    } else {
        if (lsChannels.end() ==
            find(lsChannels.begin(), lsChannels.end(), ChanRange(iFrom, iTo)))
            lsChannels.push_back(ChanRange(iFrom, iTo));
    }
}


/*//second
channels -> exp {,exp}*
exp ->  range| segment | num
range -> S '(' segment ')' S
segment ->  num '.'S'.' num
num -> S [0-9]+ S
*/
bool
CSCChanSelCombo::ParseChannels(ChanRangeList & lsChannels)
{
    m_bStrCorrect = true;       //...

    int iInd = 0;

    int iFrom, iTo;

    bool bIsValid = GetExpr(iInd, iFrom, iTo);

    if (bIsValid) {
        FillChannels(lsChannels, iFrom, iTo);
    } else
        return false;           //error in exp

    while (iInd < m_iLen && m_pChannels[iInd] == ',') {
        iInd++;
        bIsValid = GetExpr(iInd, iFrom, iTo);
        if (bIsValid) {
            FillChannels(lsChannels, iFrom, iTo);
        } else
            return false;       //error in exp
    }
    if (iInd < m_iLen) {
        m_sLog = "',' is missing";
        return false;           //',' is missing
    }
    return true;
}

/*
exp -> range | segment | num  
*/
bool
CSCChanSelCombo::GetExpr(int &iInd, int &iFrom, int &iTo)
{
    if (iInd >= m_iLen) {
        m_sLog = "Unexpected end of expression encountered";
        return false;
    }

    bool isRange = GetRange(iInd, iFrom, iTo);

    if (isRange) {
        return true;
    }
    if (!m_bStrCorrect)
        return false;           //(num.xxx |(num..xxx

    //else

    bool isSegment = GetSegment(iInd, iFrom, iTo);

    if (isSegment) {
        return true;
    }
    if (!m_bStrCorrect)
        return false;           //num.xxx |num..xxx
    //else

    bool isNum = GetNum(iInd, iFrom);

    if (isNum) {
        iTo = iFrom;
        return true;
    }
    //else

    if (m_sLog == "")
        m_sLog = "number is expected";

    return false;               //
}

//range -> S '(' segment ')' S
bool
CSCChanSelCombo::GetRange(int &iInd, int &iFrom, int &iTo)
{
    SkipSpaces(iInd);

    int iCount = 0;
    int iFirst = iInd;

    if (m_pChannels[iInd] != '(')
        return false;

    iInd++;

    bool isSegment = GetSegment(iInd, iFrom, iTo);

    if (!isSegment || m_pChannels[iInd] != ')') {
        m_bStrCorrect = false;  //wrong range
        if (isSegment)
            m_sLog = "')' is missing";
        return false;
    }

    iInd++;
    m_bSegment = false;

    iCount = iInd - iFirst;
    wxString sRange = m_sChannels.Mid(iFirst, iCount);

    SkipSpaces(iInd);

    return true;
}

//segment ->  num '.'S'.' num
bool
CSCChanSelCombo::GetSegment(int &iInd, int &iFrom, int &iTo)
{
    int iIndPrev = iInd;
    bool bIsNum = GetNum(iInd, iFrom);

    if (!bIsNum || iInd + 1 > m_iLen) {
        iInd = iIndPrev;
        return false;
    }

    if (m_pChannels[iInd] != '.') {
        iInd = iIndPrev;
        return false;
    }

    iInd++;

    SkipSpaces(iInd);

    if (m_pChannels[iInd] != '.') {
        m_bStrCorrect = false;  //'.' is missing
        m_sLog = "'.' is missing";
        iInd = iIndPrev;
        return false;
    }

    iInd++;

    bIsNum = GetNum(iInd, iTo);

    if (!bIsNum || iInd > m_iLen) {
        m_bStrCorrect = false;  //number is expected after ".."
        if (m_sLog == "")
            m_sLog = "number is expected after ..";
        return false;
    }

    m_bSegment = true;
    return true;

}

//num -> S [0-9]+ S
bool
CSCChanSelCombo::GetNum(int &iInd, int &iNum)
{
    SkipSpaces(iInd);
    int iFirst = iInd;

    int iCount = 0;

    while (iInd < m_iLen && m_pChannels[iInd] >= '0'
           && m_pChannels[iInd] <= '9') {
        iCount++;
        iInd++;
    }

    if (iCount == 0) {
        iInd = iFirst;
        return false;
    }

    wxString sNum = m_sChannels.Mid(iFirst, iCount);

    sscanf(sNum.c_str(), "%d", &iNum);

     /**/ if (iNum > (int) m_uiTo)      //bs
    {
        m_sLog =
            "channel cannot be greater than " + wxString::Format("%d",
                                                                 m_uiTo);
        return false;
    } else if (iNum < (int) m_uiFrom)   //bs
    {
        m_sLog =
            "channel cannot be less than " + wxString::Format("%d", m_uiFrom);
        return false;
    }
    /**/ SkipSpaces(iInd);

    m_bSegment = false;
    return true;
}

bool
CSCChanSelCombo::SkipSpaces(int &iInd)
{
    while (iInd < m_iLen
           && (m_pChannels[iInd] == ' ' || m_pChannels[iInd] == '\t')) {
        iInd++;
    }
    if (iInd < m_iLen)
        return true;
    else
        return false;
}
