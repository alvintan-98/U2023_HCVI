#ifndef _QA_FRAMEWORK_RUN_H_

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/unistd.h>
#include <sys/param.h>
#include <time.h>
#include <libgen.h>
#include <wx/wx.h>
#include <wx/filename.h>
#include <wx/process.h>
#include <wx/dialog.h>
#include <wx/log.h>
#include <wx/txtstrm.h>
#include <wx/timer.h>
#include "CmdResult.h"
#include "CmdNodeFactory.h"
#include "qaCriteriaProps.h"
#include "qaParserUtils.h"
#include "qacTypes.h"
#include "CSCQAFFrame.h"

class MyPipedProcess;
WX_DEFINE_ARRAY(MyPipedProcess *, MyProcessesArray);

class qafRun: public wxDialog {
public:

  qafRun(): wxDialog() {}

  qafRun(qafFrame *parent, std::string qfcName);

  ~qafRun() { 
    if (m_debug) {
      std::cout << "\nINFO: Changing directory back to: " << m_cwdBefore << std::endl;
    }
    chdir(m_cwdBefore.c_str()); // Restore the original working directory
  }

  // polling output of async processes
  void OnTimer(wxTimerEvent& event);
  void OnIdle(wxIdleEvent& event);
  void OnProcessTerminated(MyPipedProcess *process, int status);
  
  QAFStatusFlag Test(bool clean);
  QAFStatusFlag Clean();
  void setDebug(bool debug) { m_debug = debug; } // Print debug messages to stdout
  void setPrint(bool print) { m_print = print; } // Just print the QFC file
  void setGUI(bool gui) { m_gui = gui; } // Just print the QFC file
  long long getMakeTime() const { return m_makeTime; }
  long long getRunTime() const { return m_runTime; }
  void SetPut(std::string a_strPut) { m_strRunPut = a_strPut; }  //  TODO Just set PUT key

 private:

  QAFStatusFlag checkError(long long makeTime, long long runTime);
  int runCmd(std::string command);

  void AddAsyncProcess(MyPipedProcess *process) {
    if ( m_running.IsEmpty() ) {
      // we want to start getting the timer events to ensure that a
      // steady stream of idle events comes in -- otherwise we
      // wouldn't be able to poll the child process input
      m_timerIdleWakeUp.Start(2);
      m_dialogTextTimer.Start(50);
    }
    //else: the timer is already running
    m_running.Add(process);
  }

  void RemoveAsyncProcess(MyPipedProcess *process) {
    m_running.Remove(process);
    if ( m_running.IsEmpty() ) {
      // we don't need to get idle events all the time any more
      m_timerIdleWakeUp.Stop();
      m_dialogTextTimer.Stop();
    }
  }

  long m_pidLast;

  MyProcessesArray m_running;

  // the idle event wake up timer
  wxTimer m_timerIdleWakeUp;
  wxTimer m_dialogTextTimer;

  qafFrame *m_parent;
  std::string m_qfcFilename;
  std::string m_cwdBefore;
  std::string m_logFilename;
  std::string m_resultFilename;
  std::string m_strRunPut;        //TODO
  long long m_makeTime;
  long long m_runTime;
  QAFStatusFlag m_error;
  int m_status;
  bool m_logfile;
  bool m_logging;
  bool m_debug;
  bool m_print;
  bool m_gui;
  FILE *m_resFile;

    enum run
      {
	RUN_MIN_TIMER_ID,
	RUN_WAKEUP_TIMER_ID
      };

    DECLARE_EVENT_TABLE()
};

// ----------------------------------------------------------------------------
// wxProcess-derived classes
// ----------------------------------------------------------------------------

// This is the handler for process termination events
class MyProcess : public wxProcess
{
public:
    MyProcess(qafRun *parent, const wxString& cmd)
        : wxProcess(parent), m_cmd(cmd)
    {
        m_parent = parent;
    }

    // instead of overriding this virtual function we might as well process the
    // event from it in the frame class - this might be more convenient in some
    // cases
    virtual void OnTerminate(int pid, int status);

protected:
    qafRun *m_parent;
    wxString m_cmd;
};

// A specialization of MyProcess for redirecting the output
class MyPipedProcess : public MyProcess
{
public:
    MyPipedProcess(qafRun *parent, const wxString& cmd)
        : MyProcess(parent, cmd)
        {
            Redirect();
        }

    virtual void OnTerminate(int pid, int status);

    virtual bool HasInput();
};

#define  _QA_FRAMEWORK_RUN_H_
#endif //_QA_FRAMEWORK_RUN_H_
