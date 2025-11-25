//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_PinsDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_PINSDLOG_HXX
#define EV_PINSDLOG_HXX

#include <dlog/EV_DlogFuncBase.hxx>

class EV_PinsDlog
  : public EV_DlogFuncBase
{
  public:

    EV_PinsDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_PINS_DLOG; }

    void  DebugDump();
    ~EV_PinsDlog();

  private:
    char*   log_msg;
    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

