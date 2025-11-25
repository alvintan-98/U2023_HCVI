//////////////////////////////////////////////////////////////////////////////
// File:		cscAsyncProcessManager.h
// Purpose:		Header file for the Asynchronus Process Manager
// Maintainer:  John Jerger
// Created:		05-13-04
// Copyright:   (c) Credence System Corpoation
// Licence:		wxWindows licence
//////////////////////////////////////////////////////////////////////////////

#ifndef CSCASYNCPROCESSMANAGER_H
#define CSCASYNCPROCESSMANAGER_H

//----------------------------------------------------------------------------
// information
//----------------------------------------------------------------------------

// This file was created with vi tabstop=4 and shiftwidth=4
// Use these settings for best view

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------

#include <wx/wx.h>
#include <wx/process.h>


//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------
class cscAsyncProcess: public wxProcess
{
public:
	cscAsyncProcess(const wxString& cmd): m_cmd(cmd), m_pid(0) {}

	bool IsOk() { return (m_pid > 0) ? true : false; }
	void Kill();
	int GetPid() { return m_pid; }
	void SetPid(int pid) { m_pid = pid; }

	virtual void OnTerminate(int pid, int status);

private:
	wxString m_cmd;
	int m_pid;
};


WX_DEFINE_ARRAY(cscAsyncProcess*, AsyncProcessArray);

class cscAsyncProcessManager
{
public:

    cscAsyncProcessManager(wxWindow* parent = NULL, int id = -1) {}

	cscAsyncProcess* RunProcess(const wxString& cmd);
	bool IsProcessRunning(cscAsyncProcess* process);
	void RemoveProcess(cscAsyncProcess* process);
	void KillProcess(cscAsyncProcess* process);
	void KillAllProcesses();

	int GetCount() { return m_processes.GetCount(); }

private:
	AsyncProcessArray m_processes;
	
};

#endif // CSCASYNCPROCESSMANAGER_H
