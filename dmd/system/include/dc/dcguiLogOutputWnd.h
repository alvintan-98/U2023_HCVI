#ifndef __LOG_OUTPUT_WINDOW__H__
#define __LOG_OUTPUT_WINDOW__H__

class wndLogOutput;
class wxLogWnd;
class wndLogOutVertScrollBar : public wxScrollBar
{
public:
    wndLogOutVertScrollBar(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize);
    virtual ~wndLogOutVertScrollBar(){}


    void SetScrollBarPosition(int iPos){m_iPosition = iPos;}
    int GetScrollBarPosition(){return m_iPosition;}
    void SetwxLogWndPtr(wxLogWnd* pwndLogOutput){m_pLogOutput = pwndLogOutput;}
    void ScrollToLine(int iLine);
protected:
    wndLogOutput* m_pParent;
    wxLogWnd* m_pLogOutput;
    int m_iPosition;

    void OnScroll(wxScrollEvent& event);

    DECLARE_EVENT_TABLE()
};

class wndLogOutHorzScrollBar : public wxScrollBar
{
public:
    wndLogOutHorzScrollBar(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize);
    virtual ~wndLogOutHorzScrollBar(){}

    int GetScrollBarPosition(){return m_iPosition;}
    void SetwxLogWndPtr(wxLogWnd* pwndLogOutput){m_pLogOutput = pwndLogOutput;}
    void ScrollToHorPos(int iPos);
protected:
    wndLogOutput* m_pParent;
    wxLogWnd* m_pLogOutput;
    int m_iPosition;

    void OnScroll(wxScrollEvent& event);

    DECLARE_EVENT_TABLE()
};

struct TextSelection
{
    wxString strText;
    bool bSelected;
#ifndef WIN32
    wxPoint ptStartSelection;
    wxPoint ptEndSelection;
#endif
};

//WX_DEFINE_ARRAY(TextSelection*, ArrayRowSelection);

class wxLogWnd : public wxWindow
{
public:
    wxLogWnd(wxWindow* parent, wndLogOutput* pwndLogOutput, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize);
    virtual ~wxLogWnd();

    wxString        m_strLastFind;
protected:
    wndLogOutput*   m_pwndLogOutput;
    wxFont*         m_pLogOutFont;

    TextSelection   m_arrSelection[3];

    void OnPaint(wxPaintEvent& event);
    void OnLeftButtonDown(wxMouseEvent& event);
    void OnLeftButtonUp(wxMouseEvent& event);
    void OnRightButtonUp(wxMouseEvent& event);
    void OnMouseMotion(wxMouseEvent& event);
    void OnPopUpMenuClear(wxCommandEvent& event);
    void OnPopUpMenuCopy(wxCommandEvent& event);
    void OnPopUpMenuFind(wxCommandEvent& event);
    void OnPopUpMenuFindNext(wxCommandEvent& event);
    void OnPopUpMenuSelectAll(wxCommandEvent& event);
    void OnPopUpMenuSaveToFile(wxCommandEvent& event);
    void OnLogPass(wxCommandEvent& event);
    void OnLogFail(wxCommandEvent& event);
    void OnLogAll(wxCommandEvent& event);
    void OnLogNone(wxCommandEvent& event);
    void OnTraceVerbose(wxCommandEvent& event);
    void OnTraceExpanded(wxCommandEvent& event);
    void OnTraceModerate(wxCommandEvent& event);
    void OnTraceTerse(wxCommandEvent& event);
    void OnTraceAll(wxCommandEvent& event);
    void OnTraceNone(wxCommandEvent& event);
    wxMenu* CreateLogMenu();
    wxMenu* CreateTraceMenu();
    void OnKeyDown(wxKeyEvent& event);

    bool FillLineSelection(int iLine);
    wxPoint GetPointFromPosition(wxPoint ptPosition, bool bStart);
    bool IsPointInSelectedArea(wxPoint pt);

    DECLARE_EVENT_TABLE()

};

class wxOutputFindDlg : public wxDialog
{
public:
    wxOutputFindDlg(wxWindow* parent, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize);
    virtual ~wxOutputFindDlg();

    wxString GetFindString();
    void SetInitText(wxString& strFind){m_FindText->SetValue(strFind);}
protected:
    wxTextCtrl* m_FindText;

    void OnCloseDlg(wxCloseEvent& event);
    void OnBtnOk(wxCommandEvent& event);
    void OnBtnCancel(wxCommandEvent& event);

    wxSizer* dcOutputFindDlg(wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE);

    DECLARE_CLASS(wxOutputFindDlg)
    DECLARE_EVENT_TABLE()
};

// LogReportFrame
// A simple window to output log information.

class wndLogOutput : public wxPanel
{
public:
    wndLogOutput(wxWindow* parent, wxWindowID id = -1, 
                       const wxPoint& pos = wxDefaultPosition,
                       const wxSize& size = wxDefaultSize);
    virtual ~wndLogOutput();

    void CreateGUI(const wxSize& size);
    void InitializeBuffer();

    void OnClose(wxCloseEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnButtonFreeze(wxCommandEvent& event);

    void SetScrollToLineNdx(int iLine){m_iScrolledToLineNdx = iLine;}
    void SetHorzScrollPos(int iPos);
    void SetText(const char* szText, bool bAddNewLine = FALSE);
    void Clear(bool bDeleteBuffer);

    int GetArrLinesCount(){return (int)m_arrpLines.GetCount();}
    int GetTotalLinesCount(){return m_iTotalLines;}
    int GetFirstLineNdx();
    void SetCharWidth(int iWidth){m_iCharWidth = iWidth;}
    int GetCharWidth(){return m_iCharWidth;}
    const char* GetLine(int ndxLine){return (const char*)m_arrpLines.Item(ndxLine);}

    void StartSelection(wxPoint startPoint);
    void EndSelection(wxPoint endPoint);

    void SelectAll();

    wxPoint GetSelectionStart(){return m_SelectionStart;}
    wxPoint GetSelectionEnd(){return m_SelectionEnd;}

    bool IsThereSelection(){return (m_SelectionStart != m_SelectionEnd);}
    void SetSelectedTextToClipboard();
    void SaveSelectionToFile();

    bool FindAndSelectNext(wxString& strFind, bool bFindNext = FALSE);

    wndLogOutVertScrollBar* GetVerticalScrollBar(){return m_pSbVertical;}
    wndLogOutHorzScrollBar* GetHorizontalScrollBar(){return m_pSbHorizontal;}

    void GetSelectedText(wxString& strSelection);
    int GetLongestLine(){return m_iMaxLineLength;}
    int GetHorzPos(){return m_iHorzScrollPos;}
    wxPanel* GetPanelUnderLogWnd(){return m_pUnderLogWnd;}
#ifdef __WXDEBUG__
    int VerifyLinePointers();
#endif

protected:
    bool AppendTextToBuffer(const char* szText);
    // Called right BEFORE cutting head part
    virtual void OnCuttingPartFromHead(const char* sxCutPart, int nCutPartLength, int nmbLinesCut);
    // Called right AFTER the head part is cut
    virtual void OnPartFromHeadCut(const char* sxCutPart, int nCutPartLength, int nmbLinesCut);

    wxPoint GetPositionFromPoint(wxPoint pt);
    wxRect GetInvalidRect(wxPoint StartPt, wxPoint EndPt);
private:
//    wxBitmapButton*       m_ButtonFreeze;
    wxBitmapButton*       m_ButtonFreeze;
    wndLogOutVertScrollBar*    m_pSbVertical;
    wndLogOutHorzScrollBar*    m_pSbHorizontal;

    wxPoint         m_SelectionStart;
    wxPoint         m_SelectionEnd;
    wxPoint         m_SelectionTemp;
    bool            m_bSelection;

    wxPanel*        m_pUnderLogWnd;
    wxLogWnd*       m_pOutputWnd;

    char*           m_pBuf;         // Internal text storage
    int             m_nBufSize;     // The size of currently allocated buffer
    int             m_nTxtSize;     // The size of textplaced in a buffer
    wxArrayPtrVoid  m_arrpLines;    // An array of line pointers (Always contains at least one element)

    int             m_iMaxLineLength;
    int             m_iHorzScrollPos;
    int             m_iFreezedLineNdx;
    int             m_iScrolledToLineNdx;
    int             m_iTotalLines;

    int             m_iCharWidth;

    DECLARE_EVENT_TABLE()
};

#endif // __LOG_OUTPUT_WINDOW__H__

