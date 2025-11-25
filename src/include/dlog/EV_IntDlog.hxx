//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_IntDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_INTDLOG_HXX
#define EV_INTDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_IntDlog
  : public EV_DlogParamBase
{
  public:

    enum IntDlogMode
    {
        SINGLE,
        MULTI
    };

    EV_IntDlog(IntDlogMode mode = SINGLE);

    EV_DATALOG_ENUM       GetEvent() { return EV_INT_DLOG; }
    void DebugDump();

    IntDlogMode GetMode() { return Mode; }
    ~EV_IntDlog();
  private:
    char* log_msg;
    char* unit;
    IntDlogMode Mode;

    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

