// Debugger.cpp: implementation of the CSCDebugger class.
//
//////////////////////////////////////////////////////////////////////
// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#if !wxUSE_MDI_ARCHITECTURE
#error You must set wxUSE_MDI_ARCHITECTURE to 1 in setup.h!
#endif

#include <string>
using namespace std;

#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "Debuger.h"
#include "Parser.h"
#include "BringupView.h"
#include "BringupDoc.h"
#include "DebugThread.h"
#include "BringupFrame.h"
#include "Script.h"

#ifdef __WXGTK__
#endif // __WXGTK__

/////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDebugger::CSCDebugger(CSCBringupFrame * pMainFrame):
m_pMainFrame(pMainFrame), m_pActInst(NULL), m_pStartView(NULL), m_bNewThread(true)
{
    m_pParser = new CSCParser(pMainFrame->GetTester());
}

CSCDebugger::CSCDebugger(CSCBuTester *pBuTester):
m_pMainFrame(NULL), m_pActInst(NULL), m_pStartView(NULL), m_bNewThread(true)
{
    m_pParser = new CSCParser(pBuTester);
}

CSCDebugger::~CSCDebugger()
{
    if (m_pParser)
        delete m_pParser;

    ClearFileLists();
}

void
CSCDebugger::SetActiveInstrument(CSCInstrument * pInst)
{
    m_pActInst = pInst;
    m_pParser->SetActiveInstrument(pInst);
};

void
CSCDebugger::InitDebugger(CSCBringupView * pView)
{
    m_pStartView = pView;

    ClearFileLists();
    CSCScriptFile *pScriptFile = new CSCScriptFile(m_pStartView);

    m_ScriptFileList.push_back(pScriptFile);
    m_IncludeList.push_back(pScriptFile);

    pScriptFile->SetActivate(true);

    wxTextCoord lCol;
    wxTextCoord iStartLine;

    m_pStartView->GetTextEdit()->CurrentXY(&lCol, &iStartLine);

    pScriptFile->SetStartLine(iStartLine);
}

void
CSCDebugger::InitDebuggerBM(wxFileName & fileName)
{
    ClearFileLists();
    CSCScriptFile *pScriptFile = new CSCScriptFile(fileName, wxGetApp().SaveChanges());

    m_ScriptFileList.push_back(pScriptFile);
    m_IncludeList.push_back(pScriptFile);

    pScriptFile->SetActivate(true);

    long iStartLine = 0;
    pScriptFile->SetStartLine(iStartLine);
}

void
CSCDebugger::ShowDebugOutput(wxString & strDebugOut)
{
    if (m_bNewThread)
        ::wxMutexGuiEnter();

    m_pMainFrame->GetStatusBar()->SetStatusText(strDebugOut,
                                                CSCBringupFrame::ST_RUN);

    if (m_bNewThread)
        ::wxMutexGuiLeave();
}

#ifdef __WXMSW__
#define MSW_CORRECTION(x) (pScriptFile->getView() ? (lLine + (x)) : (x))
#else
#define MSW_CORRECTION(x) (x)
#endif

// returns 0,1,2,3
// 0 - SUCCESS,//from parser
// 1 - ERROR,//from parser
// 2 - FATAL //from parser
// 3 - stop on fail
int
CSCDebugger::RunBM(CSCBringupApp* pApp)
{
    if (!m_pActInst)
        return 0;

    int ret = 0;//SUCCESS
    bool bOneLine = false;
    int iRepeats = 0;
    CSCScriptFile *pScriptFile = m_ScriptFileList.back();

    bool bRunFromCursor = false;//m_pMainFrame->RunFromCursor();

    m_bNewThread = false;//bNewThread;

    m_pParser->SetLexer(pScriptFile->Lexer());
    m_pParser->SetAttr(m_bNewThread,
                       true,
                       iRepeats,
                       pApp->StopOnFail(),
                       false
        );


    long lStartLine = 0;
    long lStartLinePos = 0;

    if (bOneLine || bRunFromCursor) {
        lStartLine = pScriptFile->GetStartLine();
        lStartLinePos = pScriptFile->GetLineOff(lStartLine);
        m_pParser->SetCharPos(lStartLinePos);
        pScriptFile->setBufOffset(lStartLinePos);
    }

    wxString strLoop;

    for (long lLine = lStartLine;; lLine++) {
        unsigned int ulSrcBufOff = pScriptFile->getBufOffset();

        // EOF
        if (ulSrcBufOff >= pScriptFile->getLength()) {
            if (pScriptFile->m_ScriptLoopStack.size()) {
                if (pScriptFile->m_ScriptLoopStack.top()->getLoopEndLine() ==
                    -1) {
                    SetActiveView(pScriptFile);
                    m_sMessage.
                        assign(wxString::
                               Format
                               ("%s(%li): \'loop\' has not matching \'endloop\'.\n",
                                pScriptFile->GetFullPath().c_str(),
                                lLine + 1).c_str());
                    return 0;
                }
            }

            if (m_IncludeList.size() == 1)
                return 0;
            else {
                m_IncludeList.pop_back();
                pScriptFile = m_IncludeList.back();
                lLine = pScriptFile->GetExecLine();
                m_pParser->SetLexer(pScriptFile->Lexer());
                continue;
            }
        }

        wxString strDebugOut;

        strDebugOut.Printf("Exec line [%li]%s", lLine + 1, strLoop.c_str());
        //ShowDebugOutput(strDebugOut);
        pScriptFile->SetExecLine(lLine);

//parse line
        CSCSrciptBase *pSrciptBase = NULL;
        CSCRegCommand pCmd;

        m_sMessage = pScriptFile->GetFullPath();

        ret = m_pParser->Parse(&pSrciptBase,
                             ulSrcBufOff, pCmd, m_sMessage, lLine + 1);
        if (ret) {
            SetActiveView(pScriptFile);
            return ret;
        }

        if (m_pParser->getBreak() && m_pParser->IsBlankLine()) {
            m_pParser->ResetBlankLine();
            m_sMessage = "Stopped on blank line!\n";
            SetActiveView(pScriptFile);
            return 1;
        }

        pScriptFile->setBufOffset(ulSrcBufOff);

        if (pSrciptBase) {
            switch (pSrciptBase->Command()) {
             case CSCSrciptBase::INCLUDE:
                 {
                     CSCScriptInclude *pScriptInclude =
                         (CSCScriptInclude *) pSrciptBase;
                     wxFileName inclFile(pScriptInclude->getFilePath());

                     m_sMessage = FileExist(inclFile).c_str();
                     if (m_sMessage != "")
                         return 1;

                     m_sMessage = CheckCyclicInclusion(inclFile).c_str();
                     if (m_sMessage != "")
                         return 1;

                     // change current file
                     pScriptFile = FindScriptFile(inclFile);

                     if (pScriptFile) {
                         pScriptFile->ResetLexer();
                         pScriptFile->ClearScriptLoopStack();
                     } else {
                         pScriptFile = new CSCScriptFile(inclFile, wxGetApp().SaveChanges());
                         m_ScriptFileList.push_back(pScriptFile);
                     }

                     m_IncludeList.push_back(pScriptFile);
                     m_pParser->SetLexer(pScriptFile->Lexer());
                     lLine = -1;
                 }
                 break;

             case CSCSrciptBase::BREAK:
                 if (m_pParser->getBreak()) {
                     m_sMessage = "Stopped on break!\n";
                     SetActiveView(pScriptFile);
                     return 1;
                 }
                 break;
             case CSCSrciptBase::LOOP:
                 {
                     CSCScriptLoop *pScriptLoop =
                         (CSCScriptLoop *) pSrciptBase;
                     pScriptLoop->SetBegOff(ulSrcBufOff);
                     pScriptFile->m_ScriptLoopStack.push(pScriptLoop);
                     strLoop.Printf(", loop [1]");
                 }
                 break;

             case CSCSrciptBase::ENDLOOP:
                 {
                     if (pScriptFile->m_ScriptLoopStack.size()) {
                         CSCScriptLoop *pScriptLoop =
                             pScriptFile->m_ScriptLoopStack.top();

                         pScriptLoop->setLoopEndLine(lLine);

                         if (pScriptLoop->getLoops() == 0)      // forever loop
                         {
                             lLine = pScriptLoop->getLoopBeginLine();
                             unsigned int lStartLinePos =
                                 pScriptLoop->GetBegOff();
                             m_pParser->SetCharPos(lStartLinePos);
                             pScriptFile->setBufOffset(lStartLinePos);
                         } else {
                             if (pScriptLoop->getCounter() <
                                 pScriptLoop->getLoops()) {
                                 pScriptLoop->IncCounter();
                                 lLine = pScriptLoop->getLoopBeginLine();
                                 unsigned int lStartLinePos =
                                     pScriptLoop->GetBegOff();
                                 m_pParser->SetCharPos(lStartLinePos);
                                 pScriptFile->setBufOffset(lStartLinePos);
                                 strLoop.Printf(", loop [%i]",
                                                pScriptLoop->getCounter());
                             } else {
                                 delete pScriptLoop;

                                 pScriptFile->m_ScriptLoopStack.pop();
                                 if (pScriptFile->m_ScriptLoopStack.size()) {
                                     pScriptLoop =
                                         pScriptFile->m_ScriptLoopStack.top();
                                     strLoop.Printf(", loop [%i]",
                                                    pScriptLoop->
                                                    getCounter());
                                 }
                             }
                         }
                     } else {
                         SetActiveView(pScriptFile);
                         m_sMessage.
                             assign(wxString::
                                    Format
                                    ("%s(%li): \'endloop\' has not matching \'loop\'.\n",
                                     pScriptFile->GetFullPath().c_str(),
                                     lLine + 1).c_str());
                         return 1;
                     }
                 }
                 break;


             default:
                 ;
            }
        }

        if (pCmd.lPosFrom != ~0L) {
            bool bFail = false;

            if (pCmd.m_eRdWrType == CSCRegCommand::READ_WRITE) {
                pScriptFile->AddReplaceData(pCmd.m_Dpin96RegCmd.m_pDpin96Rd->
                                            GetRadix(),
                                            CSCBuCommon::SHOW_EQUAL,
                                            pCmd.m_Dpin96RegCmd.m_pDpin96Rd->
                                            GetMeetExpect(),
                                            pScriptFile->GetExecLine(),
                                            MSW_CORRECTION(pCmd.lPosFrom),
                                            MSW_CORRECTION(pCmd.lPosTo),
                                            pCmd.m_Dpin96RegCmd.GetData());

                bFail =
                    pCmd.m_Dpin96RegCmd.m_pDpin96Rd->GetMeetExpect() ==
                    CSCBuCommon::NOT_MEET_EXPECT;
            } else {
                pScriptFile->AddReplaceData(CSCBuCommon::DATA_HEX,
                                            CSCBuCommon::HIDE_EQUAL,
                                            pCmd.
                                            bChanged ? CSCBuCommon::
                                            NOT_MEET_EXPECT : CSCBuCommon::
                                            MEET_EXPECT,
                                            pScriptFile->GetExecLine(),
                                            MSW_CORRECTION(pCmd.lPosFrom),
                                            MSW_CORRECTION(pCmd.lPosTo),
                                            pCmd.m_uiRegData);

                bFail = pCmd.bChanged;
            }

            if (m_pParser->getStopOnFail() && bFail) {
                m_sMessage = "Stopped on fail!\n";
                SetActiveView(pScriptFile);
                return 3;
            }
        }

        if (bOneLine)
            break;
    }
    return 0;
}

int
CSCDebugger::Run(bool bNewThread, bool bOneLine, int iRepeats)
{
    if (!m_pActInst)
        return 0;

    CSCScriptFile *pScriptFile = m_ScriptFileList.back();

    bool bRunFromCursor = m_pMainFrame->RunFromCursor();

    m_bNewThread = bNewThread;

    m_pParser->SetLexer(pScriptFile->Lexer());
    m_pParser->SetAttr(m_bNewThread,
                       !m_pMainFrame->BaskwardDpin128(),
                       iRepeats,
                       m_pMainFrame->StopOnFail(),
                       m_pMainFrame->GetEnableBreakpoints()
        );


    long lStartLine = 0;
    long lStartLinePos = 0;

    if (bOneLine || bRunFromCursor) {
        lStartLine = pScriptFile->GetStartLine();
        //lStartLinePos = pScriptFile->MoveToStratLinePos(lStartLine);
        lStartLinePos = pScriptFile->GetLineOff(lStartLine);
        m_pParser->SetCharPos(lStartLinePos);
        pScriptFile->setBufOffset(lStartLinePos);
    }

    wxString strLoop;

// for(long lLine = lStartLine; pScriptFile->GetStopLine()==-1 || lLine <= pScriptFile->GetStopLine(); lLine++)
    for (long lLine = lStartLine;; lLine++) {
        unsigned int ulSrcBufOff = pScriptFile->getBufOffset();

        // EOF
        if (ulSrcBufOff >= pScriptFile->getLength()) {
            if (pScriptFile->m_ScriptLoopStack.size()) {
                if (pScriptFile->m_ScriptLoopStack.top()->getLoopEndLine() ==
                    -1) {
                    SetActiveView(pScriptFile);
                    m_sMessage.
                        assign(wxString::
                               Format
                               ("%s(%li): \'loop\' has not matching \'endloop\'.\n",
                                pScriptFile->GetFullPath().c_str(),
                                lLine + 1).c_str());
                    return 0;
                }
            }

            if (m_IncludeList.size() == 1)
                return 0;
            else {
                m_IncludeList.pop_back();
                pScriptFile = m_IncludeList.back();
                lLine = pScriptFile->GetExecLine();
                m_pParser->SetLexer(pScriptFile->Lexer());
                continue;
            }
        }

        wxString strDebugOut;

        strDebugOut.Printf("Exec line [%li]%s", lLine + 1, strLoop.c_str());
        ShowDebugOutput(strDebugOut);
        pScriptFile->SetExecLine(lLine);

//parse line
        CSCSrciptBase *pSrciptBase = NULL;
        CSCRegCommand pCmd;

        m_sMessage = pScriptFile->GetFullPath();

        if (m_pParser->Parse(&pSrciptBase,
                             ulSrcBufOff, pCmd, m_sMessage, lLine + 1)) {
            SetActiveView(pScriptFile);
            return 0;
        }

        if (m_pParser->getBreak() && m_pParser->IsBlankLine()) {
            m_pParser->ResetBlankLine();
            m_sMessage = "Stopped on blank line!\n";
            SetActiveView(pScriptFile);
            return 0;
        }

        pScriptFile->setBufOffset(ulSrcBufOff);

        if (pSrciptBase) {
            switch (pSrciptBase->Command()) {
             case CSCSrciptBase::INCLUDE:
                 {
                     CSCScriptInclude *pScriptInclude =
                         (CSCScriptInclude *) pSrciptBase;
                     wxFileName inclFile(pScriptInclude->getFilePath());

                     m_sMessage = FileExist(inclFile).c_str();
                     if (m_sMessage != "")
                         return 0;

                     m_sMessage = CheckCyclicInclusion(inclFile).c_str();
                     if (m_sMessage != "")
                         return 0;

                     // change current file
                     pScriptFile = FindScriptFile(inclFile);

                     if (pScriptFile) {
                         pScriptFile->ResetLexer();
                         pScriptFile->ClearScriptLoopStack();
                     } else {
                         CSCBringupView *pBringupView = FindView(inclFile);

                         if (pBringupView)
                             pScriptFile = new CSCScriptFile(pBringupView);
                         else
                             pScriptFile = new CSCScriptFile(inclFile);

                         m_ScriptFileList.push_back(pScriptFile);
                     }

                     m_IncludeList.push_back(pScriptFile);
                     m_pParser->SetLexer(pScriptFile->Lexer());
                     lLine = -1;
                 }
                 break;

             case CSCSrciptBase::BREAK:
                 if (m_pParser->getBreak()) {
                     m_sMessage = "Stopped on break!\n";
                     SetActiveView(pScriptFile);
                     return 0;
                 }
                 break;
             case CSCSrciptBase::LOOP:
                 {
                     CSCScriptLoop *pScriptLoop =
                         (CSCScriptLoop *) pSrciptBase;
                     pScriptLoop->SetBegOff(ulSrcBufOff);
                     pScriptFile->m_ScriptLoopStack.push(pScriptLoop);
                     strLoop.Printf(", loop [1]");
                 }
                 break;

             case CSCSrciptBase::ENDLOOP:
                 {
                     if (pScriptFile->m_ScriptLoopStack.size()) {
                         CSCScriptLoop *pScriptLoop =
                             pScriptFile->m_ScriptLoopStack.top();

                         pScriptLoop->setLoopEndLine(lLine);

                         if (pScriptLoop->getLoops() == 0)      // forever loop
                         {
                             lLine = pScriptLoop->getLoopBeginLine();
                             unsigned int lStartLinePos =
                                 pScriptLoop->GetBegOff();
                             m_pParser->SetCharPos(lStartLinePos);
                             pScriptFile->setBufOffset(lStartLinePos);
                         } else {
                             if (pScriptLoop->getCounter() <
                                 pScriptLoop->getLoops()) {
                                 pScriptLoop->IncCounter();
                                 lLine = pScriptLoop->getLoopBeginLine();
                                 unsigned int lStartLinePos =
                                     pScriptLoop->GetBegOff();
                                 m_pParser->SetCharPos(lStartLinePos);
                                 pScriptFile->setBufOffset(lStartLinePos);
                                 strLoop.Printf(", loop [%i]",
                                                pScriptLoop->getCounter());
                             } else {
                                 delete pScriptLoop;

                                 pScriptFile->m_ScriptLoopStack.pop();
                                 if (pScriptFile->m_ScriptLoopStack.size()) {
                                     pScriptLoop =
                                         pScriptFile->m_ScriptLoopStack.top();
                                     strLoop.Printf(", loop [%i]",
                                                    pScriptLoop->
                                                    getCounter());
                                 }
                             }
                         }
                     } else {
                         SetActiveView(pScriptFile);
                         m_sMessage.
                             assign(wxString::
                                    Format
                                    ("%s(%li): \'endloop\' has not matching \'loop\'.\n",
                                     pScriptFile->GetFullPath().c_str(),
                                     lLine + 1).c_str());
                         return 0;
                     }
                 }
                 break;


             default:
                 ;
            }
        }

        if (pCmd.lPosFrom != ~0L) {
            bool bFail = false;

            if (pCmd.m_eRdWrType == CSCRegCommand::READ_WRITE) {
                pScriptFile->AddReplaceData(pCmd.m_Dpin96RegCmd.m_pDpin96Rd->
                                            GetRadix(),
                                            CSCBuCommon::SHOW_EQUAL,
                                            pCmd.m_Dpin96RegCmd.m_pDpin96Rd->
                                            GetMeetExpect(),
                                            pScriptFile->GetExecLine(),
                                            MSW_CORRECTION(pCmd.lPosFrom),
                                            MSW_CORRECTION(pCmd.lPosTo),
                                            pCmd.m_Dpin96RegCmd.GetData());

                bFail =
                    pCmd.m_Dpin96RegCmd.m_pDpin96Rd->GetMeetExpect() ==
                    CSCBuCommon::NOT_MEET_EXPECT;
            } else {
                pScriptFile->AddReplaceData(m_pMainFrame->BaskwardDpin128()?
                                            CSCBuCommon::
                                            DATA_NO_X_HEX : m_pMainFrame->
                                            GetReadDataRadix(),
                                            CSCBuCommon::HIDE_EQUAL,
                                            pCmd.
                                            bChanged ? CSCBuCommon::
                                            NOT_MEET_EXPECT : CSCBuCommon::
                                            MEET_EXPECT,
                                            pScriptFile->GetExecLine(),
                                            MSW_CORRECTION(pCmd.lPosFrom),
                                            MSW_CORRECTION(pCmd.lPosTo),
                                            pCmd.m_uiRegData);

                bFail = pCmd.bChanged;
            }

            if (m_pParser->getStopOnFail() && bFail) {
                m_sMessage = "Stopped on fail!\n";
                SetActiveView(pScriptFile);
                return 0;
            }
        }

        if (m_pMainFrame->m_pThread
            && m_pMainFrame->m_pThread->DebugThreadTestDestroy())
            return 1;

        if (bOneLine)
            break;
    }
    return 0;
}


wxString
CSCDebugger::FileExist(wxFileName & inclFile)
{
    if (inclFile.IsRelative()) {
        CSCScriptFile *pScriptFile = m_IncludeList.back();
        wxString prevPath =
            pScriptFile->getFileName().GetPath(wxPATH_GET_VOLUME);
        if (prevPath.IsEmpty())
            prevPath = wxFileName::GetCwd();

        if (!inclFile.Normalize(wxPATH_NORM_ALL, prevPath))
            return wxString::Format("Can't make file path \'%s\' absolute.",
                                    inclFile.GetFullPath().c_str());

        if (!inclFile.FileExists())
            return wxString::Format("\'%s\' does not exist.",
                                    inclFile.GetFullPath().c_str());
    }
    return "";
}

wxString
CSCDebugger::CheckCyclicInclusion(wxFileName & inclFile)
{
    wxString inclFilePath = inclFile.GetFullPath();

    ScriptFileList::iterator itr;
    for (itr = m_IncludeList.begin(); itr != m_IncludeList.end(); itr++) {
        if ((*itr)->getFileName() == inclFile)
            return wxString::Format("Cyclic inclusion of file \'%s\'.",
                                    inclFilePath.c_str());
    }
    return "";
}

int
CSCDebugger::ReplaceRdDataBM(CSCBuCommon::EDataRadix iReadDataRadix)
{
    m_sMessage.erase();
    bool bMeetExp = true;

    ScriptFileList::iterator itr;
    for (itr = m_ScriptFileList.begin(); itr != m_ScriptFileList.end(); itr++) {

        CSCScriptFile *pScriptFile = *itr;


        long lStopLine = pScriptFile->GetExecLine();

        if (!m_pParser->GetRepeat())    //SB
            if (lStopLine == pScriptFile->GetLines() - 1)
                lStopLine = 0;
            else
                lStopLine++;

        bool bMeetExpCurrLine = true;
        
        CSCTextEdit::ReplaceRdDataBM(pScriptFile,
                                                     lStopLine,
                                                     iReadDataRadix,
                                                     bMeetExpCurrLine);
        bMeetExp&=bMeetExpCurrLine;


        
    }

    return bMeetExp?0:1;
}

void
CSCDebugger::ReplaceRdData(CSCBuCommon::EDataRadix iReadDataRadix)
{
    m_sMessage.erase();

    ScriptFileList::iterator itr;
    for (itr = m_ScriptFileList.begin(); itr != m_ScriptFileList.end(); itr++) {

        CSCScriptFile *pScriptFile = *itr;

        if (pScriptFile->GetActivate())
            OpenScriptView(pScriptFile);

        CSCBringupView *pDebugView =
            (CSCBringupView *) pScriptFile->getView();

        if (!pDebugView)
            continue;

        long lStopLine = pScriptFile->GetExecLine();

        if (!m_pParser->GetRepeat())    //SB
            if (lStopLine == pScriptFile->GetLines() - 1)
                lStopLine = 0;
            else
                lStopLine++;

        long lendpos =
            pDebugView->GetTextEdit()->ReplaceRdData(pScriptFile->
                                                     getReplaceDataList(),
                                                     lStopLine,
                                                     iReadDataRadix);

        if (pScriptFile == m_ScriptFileList.front())
            pScriptFile->getView()->GetMDIChildFrame()->Enable();

        if (pScriptFile->GetActivate()) {
            lendpos += pScriptFile->GetLineOff(lStopLine)
#ifdef __WXMSW__
                + (pScriptFile->IsTextBufferEmpty()? 0 : lStopLine)
#endif
                ;
            pDebugView->SetCursorToStopPos(lendpos);
        }
    }
}

CSCScriptFile *
CSCDebugger::FindScriptFile(wxFileName & inclFile)
{
    ScriptFileList::iterator itr;
    for (itr = m_ScriptFileList.begin(); itr != m_ScriptFileList.end(); itr++) {
        if ((*itr)->GetFullPath() == inclFile.GetFullPath())
            return *itr;
    }
    return NULL;
}

void
CSCDebugger::ClearFileLists()
{
    ScriptFileList::iterator itr;
    for (itr = m_ScriptFileList.begin(); itr != m_ScriptFileList.end(); itr++)
        delete *itr;

    m_ScriptFileList.clear();
    m_IncludeList.clear();
}

void
CSCDebugger::SetActiveView(CSCScriptFile * pScriptFile)
{
    if (m_ScriptFileList.front() != pScriptFile) {
        pScriptFile->SetActivate(true);
        m_ScriptFileList.front()->SetActivate(false);
    }
}

void
CSCDebugger::OpenScriptView(CSCScriptFile * pScriptFile)
{
    CSCBringupView *pView = pScriptFile->getView();

    if (!pView) {
        CSCBringupDoc *pDoc =
            (CSCBringupDoc *) wxGetApp().GetDocManager()->
            CreateDocument(pScriptFile->GetFullPath(), wxDOC_SILENT);
        pView = (CSCBringupView *) pDoc->GetFirstView();
        pScriptFile->setView(pView);
    }
}

CSCBringupView *
CSCDebugger::FindView(wxFileName inclFile)
{
    CSCBringupDoc *pDoc =
        wxGetApp().GetDocManager()->FindDoc(inclFile.GetFullPath());

    if (pDoc)
        return (CSCBringupView *) pDoc->GetFirstView();
    else
        return NULL;
}
