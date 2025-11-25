// Script.h: interface for the CSCProject class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SCRIPT_H__8D15F205_A79A_4BCB_80F3_80ADFF33506B__INCLUDED_)
#define AFX_SCRIPT_H__8D15F205_A79A_4BCB_80F3_80ADFF33506B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <wx/string.h>
#include <wx/filename.h>
#include <wx/file.h>
#include <stack>

#include "BuCommon.h"
#include "wx/string.h"

class CSCLexer;
class CSCScriptLoop;

//-------------------------------------------------------------------------------
//              CSCScriptFile 
//-------------------------------------------------------------------------------

class CSCBringupView;

class CSCScriptFile
{
  public:
    CSCScriptFile(CSCBringupView * pView);
    CSCScriptFile(wxFileName & fileName);
    CSCScriptFile(wxFileName & fileName, bool bSaveChangBM );//for batch mode

    CSCScriptFile();
    virtual ~ CSCScriptFile();

    void CalcBMBuffSize(int iBuffOffset);
    void Remove(long lPosFrom, long lPosTo);
    void WriteText(long lInsertionPoint, wxString sRdData);
    void SaveBMChanges();

  public:
    void setView(CSCBringupView * pView);
    CSCBringupView *getView();

      wxFileName & getFileName()
    {
        return m_wxFileName;
    };

    char *getBuffPtr()
    {
        return m_pBuffer;
    };
    off_t getLength()
    {
        return m_Length;
    };

    unsigned int getBufOffset()
    {
        return m_dwBufOffset;
    };
    void setBufOffset(unsigned int uiBufOffset)
    {
        m_dwBufOffset = uiBufOffset;
    };
    wxString GetFullPath() const;

    CSCBuCommon::ReplaceDataList & getReplaceDataList() {
        return m_lstReplaceData;
    };

    long GetStartLine()
    {
        return m_lStartLine;
    };
    void SetStartLine(long lStartLine)
    {
        m_lStartLine = lStartLine;
    };

    long GetStopLine()
    {
        return m_lStopLine;
    };
    void SetStopLine(long lStopLine)
    {
        m_lStopLine = lStopLine;
    };

    long GetExecLine()
    {
        return m_lExecLine;
    };
    void SetExecLine(long lExecLine)
    {
        m_lExecLine = lExecLine;
    };

    void AddReplaceData(CSCBuCommon::EDataRadix iRadix,
                        CSCBuCommon::EEqualSign eEqualSign,
                        CSCBuCommon::EExpect eExpect, long lLine, long lFrom,
                        long lTo, unsigned int uiRdData);

// long MoveToStratLinePos(long iStartLine);

    bool GetActivate()
    {
        return m_bActivate;
    };
    void SetActivate(bool bActivate)
    {
        m_bActivate = bActivate;
    };

    CSCLexer *Lexer()
    {
        return m_pLx;
    };
    void LineOffsets();

    long GetLineOff(unsigned int uiLine);
    void ResetLexer();

    long GetLines()
    {
        return m_lstLinePos.size();
    };
    void ClearScriptLoopStack();

    bool IsTextBufferEmpty()
    {
        return m_strText.IsEmpty();
    };

    typedef std::stack < CSCScriptLoop * >ScriptLoopStack;
    ScriptLoopStack m_ScriptLoopStack;

  private:
    CSCBringupView * m_pView;

    wxFileName m_wxFileName;
    wxFile *m_pFile;

    char *m_pBuffer;
    off_t m_Length;
    unsigned int m_dwBufOffset;

    //<batch mode>
    bool m_bSaveChangBM;
    char *m_pBM_Buffer;
    off_t m_BM_Length;
    off_t m_BMBuffSize;
    //</batch mode>

    CSCBuCommon::ReplaceDataList m_lstReplaceData;

    long m_lExecLine;

    long m_lStartLine;
    long m_lStopLine;

    std::list < long >m_lstLinePos;
    bool m_bActivate;
    wxString m_strText;
    CSCLexer *m_pLx;
};

//-------------------------------------------------------------------------------
//              CSCSrciptBase 
//-------------------------------------------------------------------------------

class CSCSrciptBase
{
  public:
    enum ECommand
    {
        NOOP,

        RL,
        WL,
        READ,
        WRITE,

        SCRIPT_DIRECTIVE,
        BREAK = SCRIPT_DIRECTIVE,
        BLANK_LINE,

        LOOP,
        ENDLOOP,

        INCLUDE
    };

      CSCSrciptBase();
      virtual ~ CSCSrciptBase();

    virtual ECommand Command() = 0;
};

//-------------------------------------------------------------------------------
//              CSCSrciptBreak 
//-------------------------------------------------------------------------------

class CSCSrciptBreak:public CSCSrciptBase
{
  public:
    CSCSrciptBreak();
    virtual ~ CSCSrciptBreak();


    virtual ECommand Command()
    {
        return BREAK;
    };
};

//-----------------------------------------------------------------------------
//          CSCScriptLoop
//-----------------------------------------------------------------------------

class CSCScriptLoop:public CSCSrciptBase
{
  public:
    CSCScriptLoop(unsigned int uiLoops, long iLoopBeginLine);

    virtual ECommand Command()
    {
        return LOOP;
    };

    unsigned int getLoops()
    {
        return m_uiLoops;
    };

    unsigned int getLoopBeginLine()
    {
        return m_iLoopBeginLine;
    };

    long getLoopEndLine()
    {
        return m_iLoopEndLine;
    };
    void setLoopEndLine(long iLoopEndLine)
    {
        m_iLoopEndLine = iLoopEndLine;
    };

    unsigned int getCounter()
    {
        return m_uiCounter;
    }
    void IncCounter();

    unsigned int GetBegOff()
    {
        return m_uiBegOff;
    };
    void SetBegOff(unsigned int uiBegOff)
    {
        m_uiBegOff = uiBegOff;
    };

  private:
    unsigned int m_uiLoops;
    unsigned int m_uiCounter;

    long m_iLoopBeginLine;
    long m_iLoopEndLine;

    unsigned int m_uiBegOff;
};

//-------------------------------------------------------------------------------
//              CSCSrciptEndLoop 
//-------------------------------------------------------------------------------

class CSCSrciptEndLoop:public CSCSrciptBase
{
  public:
    CSCSrciptEndLoop();
    virtual ~ CSCSrciptEndLoop();


    virtual ECommand Command()
    {
        return ENDLOOP;
    };
};

//-------------------------------------------------------------------------------
//              CSCScriptInclude 
//-------------------------------------------------------------------------------

class CSCScriptInclude:public CSCSrciptBase
{
  public:
    CSCScriptInclude();
    virtual ~ CSCScriptInclude();

    virtual ECommand Command()
    {
        return INCLUDE;
    };

    const char *getFilePath()
    {
        return m_strFilePath.c_str();
    };
    void setFilePath(char *strFilePath);

    long getLineNum()
    {
        return m_iLine;
    };
    void setLineNum(long iLine)
    {
        m_iLine = iLine;
    };

  private:
    // include command argument
    wxString m_strFilePath;

    // include command line + 1
    long m_iLine;
};






#endif // !defined(AFX_SCRIPT_H__8D15F205_A79A_4BCB_80F3_80ADFF33506B__INCLUDED_)
