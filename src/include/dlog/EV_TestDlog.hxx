//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_TestDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_TESTDLOG_HXX
#define EV_TESTDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>

class EV_TestDlog
  : public EV_DlogHeaderBase
{
  public:

    EV_TestDlog();
    ~EV_TestDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_TEST_DLOG; }

    static void Event(const char* file = NULL, int lineno = 0);

    boolean CheckFileOpenEvent();
    boolean CheckFileCloseEvent();

    void DebugDump();

  private:

    boolean ForceUserDlog(unsigned32 filter_bits, boolean immediate);
    boolean DoUserDlog(unsigned32, boolean);

    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

