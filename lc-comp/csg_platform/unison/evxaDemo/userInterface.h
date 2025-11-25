#ifndef _CGEM_EVXA_HEADER_INCLUDED_

#include <cmos_curi_platform.h>
#include "evxaTester.h" // Set of helper classes that address tester side access/threading
#include "cmdLineSwitches.h"
#include <unistd.h>
#include <pwd.h>
#include <iostream>
#include <fstream>

#define EVXA_DEMO_VERSION "1.00"

////////////////////////////////////////

class CuserEvxaInterface : public evxaTester::ConChangeAPI {
private:
    CuserCmdSwitches m_args;
    evxaTester::CevxaTester *m_tester;
    bool m_testerRestart;

    void commonInit(void);
    ProgramControl *PgmCtrl(); 


public:

    CuserEvxaInterface(void);
    CuserEvxaInterface(int argc, char *argv[], char *envp[]);
    CuserEvxaInterface(const std::string& testerName, bool connect);
    CuserEvxaInterface(const std::string& testerName, unsigned long headNumber, bool connect);
    virtual ~CuserEvxaInterface();
 
    evxaTester::CevxaTester* GetTesterClass();

    inline CuserCmdSwitches& args(void) { return m_args; }

    bool connectToTester(const std::string& testerName, int headNumber, bool start = false);
    bool connectToTester(bool start = false);
    bool debug(void);
    bool debug(bool b);
    bool activeTester(void);
    void setTesterRestart(bool val);
    bool isTesterRestart();
    bool registerCommandNotification(const int arr_size, const EVX_NOTIFY_COMMANDS evx_cmd[]);
    void shutdownTester(void);
    bool getEnvVar(const std::string& token, std::string& value);
    bool getTesterDirectories(std::string& mainTesterDir, std::string& pwrupDir, std::string& logDir);

    ///////////////// Overloaded ConChangeAPI functions  //////////////
   ///
   ///

    void dlogChange(const EVX_DLOG_STATE state);
    void expressionChange(const char *expr_obj_name);
    void expressionChange(const char *expr_obj_name, const char *expr_name,
                                  const char *expr_value, int site);
    void objectChange(const XClientMessageEvent xmsg);
    void programChange(const EVX_PROGRAM_STATE state, const char *text_msg);
    void modVarChange(const int id, char *value);
    void programRunDone(const int array_size,
                            int site[],
                            int serial[],
                            int swbin[],
                            int hwbin[],
                            int pass[],
                            LWORD dsp_status
                            );
    void restartTester(void);
    void evtcDisconnected(void);
    void evtcConnected(void);
    void streamChange(void);
    void tcBooting(void);
    void testerReady(void);
    void gemRunning(void);
    void alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                             const long time_occurred, const char *description);
    void testerStateChange(const EVX_TESTER_STATE tester_state);
    void waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id);
    void lotChange(const EVX_LOT_STATE lot_state, const char *lot_id);
    void EvxioMessage(int responseNeeded, int responseAquired, char *evxio_msg);

    // Temporarilly return constant value untill find the way how to identify that
    bool IsRobotPresent() {  return false;  }

};



#define _CGEM_EVXA_HEADER_INCLUDED_
#endif // _CGEM_EVXA_HEADER_INCLUDED_
