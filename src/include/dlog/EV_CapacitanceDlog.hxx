//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_CapacitanceDlog.hxx  --  
// 
//////////////////////////////////////////////////////////////////////

#ifndef EV_CAPACITANCEDLOG_HXX
#define EV_CAPACITANCEDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_CapacitanceDlog
  : public EV_DlogParamBase
{
  public:

    EV_CapacitanceDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_CAPACITANCE_DLOG; }
    void  DebugDump();
    ~EV_CapacitanceDlog();
    void        SetLogMsg(const char* log_msg);
  private:
    char*   log_msg;
    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate); 
};
// Local Variables:
// End:
#endif
