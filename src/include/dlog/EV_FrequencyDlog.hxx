//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_FrequencyDlog.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EV_FREQUENCYDLOG_HXX
#define EV_FREQUENCYDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_FrequencyDlog
  : public EV_DlogParamBase
{
  public:

    EV_FrequencyDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_FREQUENCY_DLOG; }
    void  DebugDump();
    ~EV_FrequencyDlog();
  private:
    double value;
    char*  log_msg;
    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate); 
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

