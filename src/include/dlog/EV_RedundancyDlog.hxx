//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_RedundancyDlog.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EV_REDUNDANCYDLOG_HXX
#define EV_REDUNDANCYDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_RedundancyDlog
  : public EV_DlogParamBase
{
  public:

    EV_RedundancyDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_REDUNDANCY_DLOG; }
    void  DebugDump();
    ~EV_RedundancyDlog();

  private:
    void  *ptr;

    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate); 
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

