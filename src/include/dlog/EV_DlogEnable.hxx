
//////////////////////////////////////////////////////////////////////
//             Copyright 2008, LTX Corporation, Milpitas, CA
//
// Author: Mark Deome
// EV_DlogEnable.hxx  --
//
// This class is used to dynamically enable and disable the datalogger
// during the execution stream. The class gets stored in the datalog
// queue in the order of execution so it can preserve the user's intent
// even when using Background Cadence or Buffered datalog. When this
// datalog is executed it stores the user's intent and when it is
// formatted, it tells the BaseDlog class to enable the dlog if needed.
//////////////////////////////////////////////////////////////////////
#ifndef EV_DLOGENABLE_HXX
#define EV_DLOGENABLE_HXX

#include <dlog/EV_DlogBase.hxx>
#include <TestProg.hxx>

class EV_DlogEnable
  : public EV_DlogBase
{
  public:
    EV_DlogEnable(EV_FILTER_TYPE filter);		// affects all datalogs
    EV_DlogEnable(int dlog, EV_FILTER_TYPE filter);	// specific to a datalog stream
    ~EV_DlogEnable();

    static EV_FILTER_TYPE GetFormatEnable(int dlog)
    {
	return ((dlog >= 0) && (dlog < EV_MAX_DLOG_FUNC)) ? FormatEnable[dlog] : EV_FILTER_OFF;
    }
    static EV_FILTER_TYPE GetEventEnable(int dlog)
    {
	return ((dlog >= 0) && (dlog < EV_MAX_DLOG_FUNC)) ? EventEnable[dlog] : EV_FILTER_OFF;
    }
    static boolean Enabled();
    EV_DATALOG_ENUM GetEvent() { return EV_ENABLE_DLOG_EVENT; }
    void DebugDump();

  private:
    int DlogNum;
    EV_FILTER_TYPE Filter;

    static EV_FILTER_TYPE EventEnable[EV_MAX_DLOG_FUNC];
    static EV_FILTER_TYPE FormatEnable[EV_MAX_DLOG_FUNC];
    static int NumEventEnables;
    static int NumFormatEnables;

    void Execute();
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
    boolean ForceUserDlog(unsigned32 filter_bits, boolean immediate);

    // ensure that these are not automatically implemented.
    const EV_DlogEnable& operator=(const EV_DlogEnable&);
    EV_DlogEnable(const EV_DlogEnable&);
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

