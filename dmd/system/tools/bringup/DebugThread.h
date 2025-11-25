// DebugThread.h: interface for the CSCDebugThread class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DEBUGTHREAD_H__131AF18B_15B1_4FDF_9819_405C3EF7ECF6__INCLUDED_)
#define AFX_DEBUGTHREAD_H__131AF18B_15B1_4FDF_9819_405C3EF7ECF6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <wx/thread.h>

class CSCDebugger;

#ifndef __WXMSW__
#include "TextEdit.h"
#define  CSCTextEdit bu::CSCTextEdit
#else
class CSCTextEdit;
#endif

// ----------------------------------------------------------------------------
// worker thread
// ----------------------------------------------------------------------------

class CSCDebugThread:public wxThread
{
  public:
    CSCDebugThread(CSCDebugger * pDebugger, CSCTextEdit * pTextEdit,
                   bool bOneLine, int iRepeats);

    // thread execution starts here
    virtual void *Entry();

    // called when the thread exits - whether it terminates normally or is
    // stopped with Delete() (but not when it is Kill()ed!)
    virtual void OnExit();
    bool DebugThreadTestDestroy()
    {
        return TestDestroy();
    };

  private:
    CSCDebugger * m_pDebugger;
    CSCTextEdit *m_pTextEdit;
    bool m_bOneLine;
    int m_iRepeats;
};

#if defined(__WXGTK__)

class CSCOutputText;

// ----------------------------------------------------------------------------
// worker thread
// ----------------------------------------------------------------------------

class CSCStdoutThread:public wxThread
{
  public:
    CSCStdoutThread(CSCOutputText * pOutText, int pipeOut, wxMutex * mutex,
                    wxCondition * condition
#ifdef REDIRECT_STDOUT
                    , bool bEnableMutexGui
#endif
                    );
    // thread execution starts here
    virtual void *Entry();

    // called when the thread exits - whether it terminates normally or is
    // stopped with Delete() (but not when it is Kill()ed!)
    virtual void OnExit();
    bool DebugThreadTestDestroy()
    {
        return TestDestroy();
    };

  private:
    CSCOutputText * m_pOutputText;
    int m_PipeIn;
    wxMutex *m_pMutex;
    wxCondition *m_pCondition;

#ifdef REDIRECT_STDOUT
    bool m_bEnableMutexGui;
#endif
};

#endif // defined(__WXGTK__)


#endif // !defined(AFX_DEBUGTHREAD_H__131AF18B_15B1_4FDF_9819_405C3EF7ECF6__INCLUDED_)
