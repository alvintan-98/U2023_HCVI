//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_CurPSPatDlog.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EV_CURPSPATDLOG_HXX
#define EV_CURPSPATDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_CurPSPatDlog
  : public EV_DlogParamBase
{
  public:

    EV_CurPSPatDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_CURRENT_PS_PATTERN_DLOG; }
    void  DebugDump();
    ~EV_CurPSPatDlog();
  private:
    char*   log_msg;
    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate); 
};


#endif
