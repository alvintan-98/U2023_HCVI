//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_ResetDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_RESETDLOG_HXX
#define EV_RESETDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>

class EV_ResetDlog
  : public EV_DlogHeaderBase
{
  public:

    EV_ResetDlog();
    ~EV_ResetDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_RESET_DLOG; }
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

