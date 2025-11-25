#pragma once

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef _WX_APP_H_BASE_
#include <wx/app.h>
#endif
#ifndef _WX_SYSOPT_H_
#include <wx/sysopt.h>
#endif
#ifndef _WX_IMAGE_H_
#include <wx/image.h>
#endif


#include "wx/process.h"
#include "wx/timer.h"

#define SMC_EXIT_NO_UNLOAD_NO_RT    0
#define SMC_EXIT_UNLOAD_NO_RT       1
#define SMC_EXIT_UNLOAD_RT          2
class SmcMainFrame;
 
class SmcApplication : public wxApp
{
   DECLARE_CLASS(SmcApplication)


public:
    SmcApplication () 
      {
      }
   ~SmcApplication ();

    static SmcMainFrame* CreateMainFrame();

    virtual bool OnInit();
    virtual int OnExit ();
    bool ReadCmdLineArgs();
    bool ResolvePath(const char* file);

	void setStartDiagsCmd(const wxString& startDiagsCmd) {m_startDiagsCmd = startDiagsCmd;};

	const char* getStartDiagsCmd(){return m_startDiagsCmd.c_str();};
    void SetRestartTester(int iRestart = SMC_EXIT_NO_UNLOAD_NO_RT){m_iRestartTester = iRestart;}

private:
	wxString m_startDiagsCmd;
    int m_iRestartTester;
};

