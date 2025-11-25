//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_TestColDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_TESTCOLDLOG_HXX
#define EV_TESTCOLDLOG_HXX

#include <dlog/EV_DlogBase.hxx>
#include <TestProg.hxx>
#include <RunTimeData.hxx>

class EVO_FlowNode;

class EV_TestColDlog
  : public EV_DlogBase
{
  public:
    EV_TestColDlog(const char *title, const int number, boolean immediate=FALSE);
    ~EV_TestColDlog();

    static const char* GetActiveColTitle() { return ActiveColTitle; }
    static int GetActiveColNumber() { return ActiveColNumber; }
    static const char* GetLastColTitle() { return LastColTitle; }
    static int GetLastColNumber() { return LastColNumber; }
    EV_DATALOG_ENUM GetEvent() { return EV_VIRTUAL_DLOG_EVENT; }
    void DebugDump();

  private:

    static char* ActiveColTitle;
    static int ActiveColNumber;

    static char* LastColTitle;
    static int LastColNumber;

    char *ColTitle;
    int ColNumber;

    boolean DoUserDlog(unsigned32, boolean);
    void Execute();
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);

    // ensure that these are not automatically implemented.
    const EV_TestColDlog& operator=(const EV_TestColDlog&);
    EV_TestColDlog(const EV_TestColDlog&);
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

