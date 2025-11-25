//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_PSeqDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_PSEQDLOG_HXX
#define EV_PSEQDLOG_HXX

#include <dlog/EV_DlogFuncBase.hxx>

class EV_PSeqDlog
  : public EV_DlogFuncBase
{
  public:
    EV_PSeqDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_PINS_SEQ_DLOG; }

    void  DebugDump();
    ~EV_PSeqDlog();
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

