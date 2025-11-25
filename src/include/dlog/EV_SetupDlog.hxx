//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_SetupDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_SETUPDLOG_HXX
#define EV_SETUPDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>

class EV_SetupDlog
  : public EV_DlogHeaderBase
{
  public:

    EV_SetupDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_SETUP_DLOG; }

    boolean CheckFileOpenEvent();
    boolean CheckFileCloseEvent();

    void  DebugDump();
    ~EV_SetupDlog();

  private:

    boolean DoUserDlog(unsigned32, boolean);
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

