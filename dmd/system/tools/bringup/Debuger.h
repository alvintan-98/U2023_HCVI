// Debugger.h: interface for the CSCDebugger class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_Debugger_H__8099C72B_E4C5_4998_92A4_E8DB005DFFD5__INCLUDED_)
#define AFX_Debugger_H__8099C72B_E4C5_4998_92A4_E8DB005DFFD5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "wx/thread.h"
#include <string>

#include "wx/string.h"

#ifndef __WXMSW__
#include "TextEdit.h"
#define  CSCTextEdit bu::CSCTextEdit
#else
class CSCTextEdit;
#endif

class CSCBringupFrame;

#define MAX_INT ((~0U) >> 1)
class CSCParser;
class CSCInstrument;
class CSCScriptLoop;
class CSCBringupView;
class CSCScriptInclude;
class wxFileName;
class CSCScriptFile;
class CSCBringupView;
class CSCBuTester;
class CSCBringupApp;

//-----------------------------------------------------------------------------
//          CSCDebugger
//-----------------------------------------------------------------------------

class CSCDebugger
{
  public:
    enum ECommand
    {
        STOP,
        RUN,
        STEP,
        REPEAT
    };


  public:
      CSCDebugger(CSCBringupFrame * pMainFrame);
      CSCDebugger(CSCBuTester *pBuTester);
      virtual ~ CSCDebugger();

  public:
    void SetActiveInstrument(CSCInstrument * pInst);
    CSCInstrument *GetActiveInstrument()
    {
        return m_pActInst;
    };

    void InitDebugger(CSCBringupView * pView);
    void InitDebuggerBM(wxFileName & fileName);

    int Run(bool bNewThread, bool bOneLine, int iRepeats);
    int RunBM(CSCBringupApp* pApp);

    //int Run(ECommand eCmd, int iFrom, int iTo, unsigned int uiRepeats, bool bNewThread=true);

    void ShowDebugOutput(wxString & strDebugOut);

    wxString FileExist(wxFileName & inclFile);
    wxString CheckCyclicInclusion(wxFileName & inclFile);
    void ReplaceRdData(CSCBuCommon::EDataRadix iReadDataRadix);
    int ReplaceRdDataBM(CSCBuCommon::EDataRadix iReadDataRadix);

    CSCScriptFile *FindScriptFile(wxFileName & inclFile);
    void ClearFileLists();

    void SetActiveView(CSCScriptFile * pScriptFile);
    void OpenScriptView(CSCScriptFile * pScriptFile);

    CSCBringupView *FindView(wxFileName inclFile);

  public:
    CSCBringupFrame * m_pMainFrame;
    std::string m_sMessage;

  protected:
    CSCParser * m_pParser;
    CSCInstrument *m_pActInst;

    CSCBringupView *m_pStartView;

    typedef std::list < CSCScriptFile * >ScriptFileList;
    ScriptFileList m_ScriptFileList;
    ScriptFileList m_IncludeList;
    bool m_bNewThread;
};


#endif // !defined(AFX_Debugger_H__8099C72B_E4C5_4998_92A4_E8DB005DFFD5__INCLUDED_)
