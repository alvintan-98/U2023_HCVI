//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_FloatDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_FLOATDLOG_HXX
#define EV_FLOATDLOG_HXX

#include <dlog/EV_DlogParamBase.hxx>

class EV_FloatDlog
  : public EV_DlogParamBase
{
  public:

    enum FloatDlogMode
    // FloatDlog can be done one of two ways. Either single or multi valued.
    {
        SINGLE,
        MULTI
    };


    EV_FloatDlog(FloatDlogMode mode = SINGLE);
    // Default constructor makes the mode be SINGLE. This makes the old dlog
    // stuff work properly.

    ~EV_FloatDlog();

    void        DebugDump();

    FloatDlogMode GetMode() { return Mode; }

    EV_DATALOG_ENUM  GetEvent() { return EV_FLOAT_DLOG; }
  private:
    char* log_msg;
    char* unit;
    int   range; // -1 indicates autorange.

    FloatDlogMode Mode;

    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

