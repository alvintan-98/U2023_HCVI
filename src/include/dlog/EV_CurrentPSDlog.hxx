//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_CurrentPSDlog.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EV_CURRENTPSDLOG_HXX
#define EV_CURRENTPSDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_CurrentPSDlog
  : public EV_DlogParamBase
{
  public:

    EV_CurrentPSDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_CURRENT_PS_DLOG; }
    void  DebugDump();
    ~EV_CurrentPSDlog();
  private:
    char*   log_msg;
    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate); 
};

#endif

