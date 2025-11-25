#ifndef _CGEM_EVXA_HEADER_INCLUDED_

#include "cmos_curi_platform.h"
#include "evxaTester.h" // Set of helper classes that address tester side access/threading
#include "cmdLineSwitches.h"

#include <unistd.h>
#include <pwd.h>
#include <iostream>
#include <fstream>

#define EVXA_DEMO_VERSION "1.00"


// This is to compile in both 32bit and 64bit
#if __x86_64__
typedef int32_t FA_LONG;
typedef uint32_t FA_ULONG;
#define _FAPROC_LONG_FS_ d
#define _FAPROC_ULONG_FS_ u
#else
typedef long FA_LONG;
typedef unsigned long FA_ULONG;
#define _FAPROC_LONG_FS_ ld
#define _FAPROC_ULONG_FS_ lu
#endif



////////////////////////////////////////

class XML_Node; // forward declaration.
class CuserEvxaInterface : public evxaTester::ConChangeAPI  {
private:

    CuserCmdSwitches m_args;
    evxaTester::CevxaTester *m_tester;

    
    // This section is for Thread synchronization 
    // It uses a condition variable to synchronize the recipeDecode thread
    // with the StateNotification thread.
    pthread_mutex_t m_condMutex;
    pthread_cond_t m_wakeUp;
    bool m_goAway;
    bool m_taskComplete;
    FA_ULONG m_currentState;
    FA_ULONG m_currentMinorState;
    std::vector<unsigned int> m_currentProgramStateArray;

    bool m_testerRestart;

    void setupWaitForNotification(FA_ULONG wait_state, FA_ULONG wait_minor_state);
    void setupProgramNotification(EVX_PROGRAM_STATE *wait_program_states);
    void waitForNotification();
    void sendNotificationComplete(FA_ULONG wait_state, FA_ULONG wait_minor_state);

    void commonInit();
    ProgramControl *PgmCtrl(); 

    bool updateProgramLoad();
    bool updateTestProgramData();
    bool executeRecipeReload();
    bool forceDownloadAndLoad();
    bool neverDownloadForceLoad();
    bool neverDownloadAttemptLoad();
    bool neverDownloadNeverLoad();
    bool attemptDownloadForceLoad();
    bool attemptDownloadAttemptLoad();
    bool clearAllParams();
    bool sendEndOfLot();
    bool sendEndOfWafer();
    bool sendStartOfLot();
    bool sendStartOfWafer();
    void sendRecipeResultStatus(bool result);

public:

    CuserEvxaInterface(void);
    CuserEvxaInterface(int argc, char *argv[], char *envp[]);
    CuserEvxaInterface(const std::string& testerName, bool connect);

    CuserEvxaInterface(const std::string& testerName, FA_ULONG headNumber, bool connect);
    virtual ~CuserEvxaInterface();
    evxaTester::CevxaTester* GetTesterClass();

    inline CuserCmdSwitches& args(void) { return m_args; }

    bool connectToTester(const std::string& testerName, int headNumber = 1);
    bool connectToTester(void);

    bool debug(void);
    bool debug(bool b);

    bool activeTester(void);
    bool registerCommandNotification(const int arr_size, const EVX_NOTIFY_COMMANDS evx_cmd[]);
    const char* getRecipeParseStatusName(EVX_RECIPE_PARSE_STATUS state);

    void shutdownTester(void);
    void setTesterRestart(bool val);
    bool isTesterRestart();

    void initRecipeHandler();


    /* Overloaded ConChangeAPI functions  */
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
                             const FA_LONG time_occurred, const char *description);
    void testerStateChange(const EVX_TESTER_STATE tester_state);
    void waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id);
    void lotChange(const EVX_LOT_STATE lot_state, const char *lot_id);
    void EvxioMessage(int responseNeeded, int responseAquired, char *evxio_msg);


    /* Recipe Handlers */
    void RecipeDecodeAvailable(const char *recipe_text, bool &result);
    void RecipeDecode(const char *recipe_text);

};

#define _CGEM_EVXA_HEADER_INCLUDED_
#endif // _CGEM_EVXA_HEADER_INCLUDED_
