//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_VoltageAdcDlog.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EV_VOLTAGEADCDLOG_HXX
#define EV_VOLTAGEADCDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_VoltageAdcDlog
  : public EV_DlogParamBase
{
  public:

    EV_VoltageAdcDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_VOLTAGE_ADC_DLOG; }
    void  DebugDump();
    ~EV_VoltageAdcDlog();

  private:
    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate); 
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

