//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_PinsTypeDlog.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef EV_PINSTYPEDLOG_HXX
#define EV_PINSTYPEDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>

class EV_PinsTypeDlog
  : public EV_DlogHeaderBase
{
  public:

    EV_PinsTypeDlog() : EV_DlogHeaderBase(EV_DLTestPinType) {}
    ~EV_PinsTypeDlog(){}
  private:
};



//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

