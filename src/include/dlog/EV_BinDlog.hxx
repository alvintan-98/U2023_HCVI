//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_BinDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_BINDLOG_HXX
#define EV_BINDLOG_HXX

#include <dlog/EV_DlogBase.hxx>

class EVO_Bin;

class EV_BinDlog
  : public EV_DlogBase
{
  public:
    EV_BinDlog(EVO_Bin*, ev_SiteNumber);
    ~EV_BinDlog();

    static void Reset();

    EV_DATALOG_ENUM GetEvent() { return EV_VIRTUAL_DLOG_EVENT; }
    void DebugDump();
  private:
    void Execute();

    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
    void DefaultDlogFormat(FILE *fp = stderr);

    // don't implement these.
    const EV_BinDlog& operator=(const EV_BinDlog&);
    EV_BinDlog(const EV_BinDlog&);
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

