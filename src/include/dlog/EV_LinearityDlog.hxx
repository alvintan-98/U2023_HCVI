//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_LinearityDlog.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EV_LINEARITYDLOG_HXX
#define EV_LINEARITYDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_LinearityDlog
  : public EV_DlogParamBase
{
  public:

    EV_LinearityDlog();
    void  SetResultSize(int32 size);

    EV_DATALOG_ENUM       GetEvent() { return EV_LINEARITY_DLOG; }
    void  DebugDump();
    ~EV_LinearityDlog();

  private:
    double integ_min_value[ev_MaxSite+1];
    double integ_max_value[ev_MaxSite+1];
    double (*integ_value)[ev_MaxSite+1];
    int32  (*integ_attrs)[ev_MaxSite+1];
    
    double off_min_value[ev_MaxSite+1];
    double off_max_value[ev_MaxSite+1];
    double (*off_value)[ev_MaxSite+1];
    int32  (*off_attrs)[ev_MaxSite+1];
    
    double gain_min_value[ev_MaxSite+1];
    double gain_max_value[ev_MaxSite+1];
    double (*gain_value)[ev_MaxSite+1];
    int32  (*gain_attrs)[ev_MaxSite+1];

    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate); 
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

