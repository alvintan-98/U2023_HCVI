//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_ExecEndDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_EXECENDDLOG_HXX
#define EV_EXECENDDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>

class EV_ExecEndDlog
  : public EV_DlogHeaderBase
{
  public:
    EV_ExecEndDlog();
    ~EV_ExecEndDlog();

    boolean CheckFileOpenEvent();
    boolean CheckFileCloseEvent();

    EV_DATALOG_ENUM GetEvent() { return EV_EXEC_END_DLOG; }
    void  DebugDump();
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

