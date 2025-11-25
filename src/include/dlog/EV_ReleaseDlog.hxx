//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_ReleaseDlog.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EV_RELEASEDLOG_HXX
#define EV_RELEASEDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>

class EV_ReleaseDlog
  : public EV_DlogHeaderBase
{
  public:
    EV_ReleaseDlog();
    ~EV_ReleaseDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_RELEASE_DLOG; }
    void  DebugDump();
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

