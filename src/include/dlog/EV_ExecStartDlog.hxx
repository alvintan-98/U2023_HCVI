//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_ExecStartDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_EXECSTARTDLOG_HXX
#define EV_EXECSTARTDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>

class EV_ExecStartDlog
  : public EV_DlogHeaderBase
{
  public:
    EV_ExecStartDlog();
    EV_DATALOG_ENUM GetEvent() { return EV_EXEC_START_DLOG; }
    void  DebugDump();
    ~EV_ExecStartDlog();
  private:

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

