//////////////////////////////////////////////////////////////////////////////
// File:		cscAsyncProcessManager.cpp
// Class:		cscAsyncProcessManager
// Purpose:	 	Implementation for cscAsyncProcessManager
// Maintainer:  John Jerger
// Created:	 	05-13-04
// Copyright:   (c) Credence System Corpoation
// Licence:	 	wxWindows licence
//////////////////////////////////////////////////////////////////////////////


//----------------------------------------------------------------------------
// information
//----------------------------------------------------------------------------

// This file was created with vi tabstop=4 and shiftwidth=4
// Use these settings for best view

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <sys/types.h>
#include <signal.h>

#include <wx/wx.h>
#include "AsyncProcessManager.h"

#include "CSCQAFFrame.h"

using namespace std;
//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// implementation
//----------------------------------------------------------------------------
void cscAsyncProcess::Kill()
{
	if (  m_pid > 1 /*&& wxProcess::Exists(m_pid)*/ )
	{
		wxKill(-m_pid, wxSIGTERM);
		wxThread::Sleep(250);
		wxKill(-m_pid, wxSIGKILL);
	}
}

void cscAsyncProcess::OnTerminate(int pid, int status)
{
	// This may be called after a _qafFrame is destroyed, so make sure the
	// qafFrame is still valid.
	if ( qafFrame::getInstance() )
		qafFrame::getInstance()->OnAsyncProcessTerminated(this);
}

cscAsyncProcess* cscAsyncProcessManager::RunProcess(const wxString& cmd)
{
	cscAsyncProcess* asyncProcess = new cscAsyncProcess(cmd);
	int pid = wxExecute(cmd, wxEXEC_ASYNC | wxEXEC_MAKE_GROUP_LEADER, asyncProcess);
	if ( pid > 0 )
	{
		asyncProcess->SetPid(pid);
		m_processes.Add(asyncProcess);
	}
	return asyncProcess;
}

bool cscAsyncProcessManager::IsProcessRunning(cscAsyncProcess* asyncProcess)
{
	for(unsigned int i=0; i<m_processes.GetCount(); i++)
	{
		if ( m_processes[i] == asyncProcess )
			return true;
	}
	return false;
}

void cscAsyncProcessManager::KillProcess(cscAsyncProcess* asyncProcess)
{

	asyncProcess->Kill();
	//RemoveProcess(asyncProcess);
}

void cscAsyncProcessManager::RemoveProcess(cscAsyncProcess* asyncProcess)
{
	for(unsigned int i=0; i<m_processes.GetCount(); i++)
	{
		if ( m_processes[i] == asyncProcess )
		{
			delete asyncProcess;
			m_processes.Remove(asyncProcess);
		}
	}
}

void cscAsyncProcessManager::KillAllProcesses()
{
	for(unsigned int i=0; i<m_processes.GetCount(); i++)
		m_processes[i]->Kill();
	//m_processes.Clear();
}
