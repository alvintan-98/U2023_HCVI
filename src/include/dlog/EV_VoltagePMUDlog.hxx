//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_VoltagePMUDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_VOLTAGEPMUDLOG_HXX
#define EV_VOLTAGEPMUDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_VoltagePMUDlog
  : public EV_DlogParamBase
{
  public:

    EV_VoltagePMUDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_VOLTAGE_PMU_DLOG; }
    void SetPpmu(boolean ppmu) { PpmuType = ppmu; }   // selects PMU or PPMU datalog format
    boolean GetPpmu() { return PpmuType; }
    void  DebugDump();
    ~EV_VoltagePMUDlog();
    void        SetLogMsg(const char* log_msg);

  private:
    boolean PpmuType;  // select PMU or PPMU datalog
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

