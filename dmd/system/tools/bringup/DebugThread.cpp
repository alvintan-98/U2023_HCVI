// DebugThread.cpp: implementation of the CSCDebugThread class.
//
//////////////////////////////////////////////////////////////////////
#include <string>
using namespace std;

#include "DebugThread.h"
#include "Debuger.h"
#include "BringupFrame.h"

#include <wx/event.h>
#include <wx/app.h>
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>


// ----------------------------------------------------------------------------
//       CSCDebugThread
// ----------------------------------------------------------------------------

// worker thread

CSCDebugThread::CSCDebugThread(CSCDebugger * pDebugger, CSCTextEdit * pTextEdit, bool bOneLine, int iRepeats):
wxThread(wxTHREAD_JOINABLE),
m_pDebugger(pDebugger),
m_pTextEdit(pTextEdit), m_bOneLine(bOneLine), m_iRepeats(iRepeats)
{
    if (Create() != wxTHREAD_NO_ERROR) {
        //wxLogError(wxT("Can't create thread!"));
        _MessageBox(wxT("Can't create thread!"));
        exit(0);
    }
    //SetPriority(WXTHREAD_MIN_PRIORITY);
}

void
CSCDebugThread::OnExit()
{
}

void *
CSCDebugThread::Entry()
{
    if (!m_pDebugger->Run(true, m_bOneLine, m_iRepeats)) {
        wxCommandEvent event(wxEVT_COMMAND_MENU_SELECTED,
                             CSCBringupFrame::ID_BTN_DEBUGSTOP);
        wxPostEvent(m_pDebugger->m_pMainFrame, event);
    }
    return NULL;
}

// ----------------------------------------------------------------------------
//    CSCStdoutThread
// ----------------------------------------------------------------------------

#if defined(__WXGTK__)

#include "OutputText.h"
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/ioctl.h>


#ifdef __WXDEBUG__
#define DBG_THREAD
#endif

// worker thread 

CSCStdoutThread::CSCStdoutThread(CSCOutputText * pOutText, 
                                 int pipeIn, 
                                 wxMutex * mutex, 
                                 wxCondition * condition
#ifdef REDIRECT_STDOUT
                                 , bool bEnableMutexGui
#endif
                                 ):
wxThread(wxTHREAD_JOINABLE),
m_pOutputText(pOutText),
m_PipeIn(pipeIn), 
m_pMutex(mutex), 
m_pCondition(condition)

#ifdef REDIRECT_STDOUT
, m_bEnableMutexGui(bEnableMutexGui)
#endif
{
    if (Create() != wxTHREAD_NO_ERROR) {
        //wxLogError(wxT("Can't create thread!"));
        _MessageBox(wxT("Can't create thread!"));
        exit(0);
    }
    //SetPriority(WXTHREAD_MIN_PRIORITY);
}

void
CSCStdoutThread::OnExit()
{
}

void *
CSCStdoutThread::Entry()
{
#define BUFFER_SIZE 256
    char buffer[BUFFER_SIZE + 1];

    int bytesReady = 0;
    int actRd = 0;
    int waiting = 0;

#if defined (DBG_THREAD)
    int iPoll;

    for (iPoll = 0;; iPoll++)
#else

    for (;;)
#endif
    {

#if 0 && defined (DBG_THREAD)
        fprintf(stderr, "iPoll = %d\n", iPoll);
#endif
//
        if (ioctl(m_PipeIn, FIONREAD, &bytesReady) == -1) {
            fprintf(stderr,
                    "Error: ioctl (m_PipeIn, FIONREAD, &bytesReady)\n");
            exit(0);
        }

        if (bytesReady) {
#if 0 && defined (DBG_THREAD)
            fprintf(stderr, "iPoll = %d\n", iPoll);
#endif

#if 0 && defined (DBG_THREAD)
            fprintf(stderr, "bytesReady = %d\n", bytesReady);
#endif
            while ((actRd = read(m_PipeIn, &buffer, BUFFER_SIZE)) != 0) {
#if 0 && defined (DBG_THREAD)
                fprintf(stderr, "actRd = %d\n", actRd);
#endif

                buffer[actRd] = 0;

#ifdef REDIRECT_STDOUT
                if(m_bEnableMutexGui)
#endif
                    ::wxMutexGuiEnter();

                m_pOutputText->AppendText(buffer);

#ifdef REDIRECT_STDOUT
                if(m_bEnableMutexGui)
#endif
                    ::wxMutexGuiLeave();

                bytesReady -= actRd;

#if 0 && defined (DBG_THREAD)
                fprintf(stderr, "bytesReady = %d\n", bytesReady);
#endif

                if (!bytesReady)
                    break;
            }

            if (!bytesReady) {
#if 0 && defined (DBG_THREAD)
                fprintf(stderr, "continue read\n");
#endif
                continue;
            }
        }

        fflush(stdout);
#if 0 && defined (DBG_THREAD)
        fprintf(stderr, "fflush( stdout )\n");
#endif

        if (waiting == 1) {
            waiting = 2;
#if 0 && defined (DBG_THREAD)
            fprintf(stderr, "before m_pMutex in CSCStdoutThread\n");
#endif

            if (m_pMutex->Lock() != wxMUTEX_NO_ERROR) {
#if 0 && defined (DBG_THREAD)
                fprintf(stderr, "Error: m_pMutex->Lock()\n");
#endif
            }
#if 0 && defined (DBG_THREAD)
            fprintf(stderr, "m_pCondition->Signal()\n");
#endif
            m_pCondition->Signal();

            if (m_pMutex->Unlock() != wxMUTEX_NO_ERROR) {
#if 0 && defined (DBG_THREAD)
                fprintf(stderr, "Error: m_pMutex->Unlock()\n");
#endif
            }

        } else if (waiting == 0) {

#if 0 && defined (DBG_THREAD)
            fprintf(stderr, "wxGetApp().m_Waiting\n");
#endif
            if (m_pMutex->Lock() != wxMUTEX_NO_ERROR) {
#if 0 && defined (DBG_THREAD)
                fprintf(stderr, "Error: m_pMutex->Lock()\n");
#endif
            }

            waiting = !!wxGetApp().m_Waiting;
            wxGetApp().m_Waiting = false;

            if (m_pMutex->Unlock() != wxMUTEX_NO_ERROR) {
#if 0 && defined (DBG_THREAD)
                fprintf(stderr, "Error: m_pMutex->Unlock()\n");
#endif
            }
            if (waiting)
                continue;
        }

        if (DebugThreadTestDestroy()) {
#if 0 && defined (DBG_THREAD)
            fprintf(stderr, "DebugThreadTestDestroy()\n");
#endif
            return NULL;
        }
    }
    return NULL;
}
#endif // defined(__WXGTK__)
