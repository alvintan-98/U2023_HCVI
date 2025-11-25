//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_PatsDlog.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EV_PATSDLOG_HXX
#define EV_PATSDLOG_HXX

#include <dlog/EV_DlogFuncBase.hxx>

class EV_PatsDlog
  : public EV_DlogFuncBase
{
  public:

    EV_PatsDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_PATTERNS_DLOG; }

    void  DebugDump();
    ~EV_PatsDlog();
  private:
    char*   log_msg;
    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate); 
};
#endif

