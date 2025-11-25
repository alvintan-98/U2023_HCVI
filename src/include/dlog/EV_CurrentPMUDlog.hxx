//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_CurrentPMUDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_CURRENTPMUDLOG_HXX
#define EV_CURRENTPMUDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_CurrentPMUDlog
  : public EV_DlogParamBase
{
  public:

    EV_CurrentPMUDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_CURRENT_PMU_DLOG; }
    void SetPpmu(boolean ppmu) { PpmuType = ppmu; }   // selects PMU or PPMU datalog format
    boolean GetPpmu() { return PpmuType; }
    void  DebugDump();
    ~EV_CurrentPMUDlog();
    void        SetLogMsg(const char* log_msg);
  private:
    boolean PpmuType;  // select PMU or PPMU datalog
    char*   log_msg;
    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
};

#endif
