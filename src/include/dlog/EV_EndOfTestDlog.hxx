//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_EndOfTestDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_ENDOFTESTDLOG_HXX
#define EV_ENDOFTESTDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>
#include <ev_timer.hxx>

class EV_EndOfTestDlog
  : public EV_DlogHeaderBase
{
  public:
    EV_EndOfTestDlog();
    ~EV_EndOfTestDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_END_TEST_DLOG; }

    void    SetSerialNumber (int number, ev_SiteNumber site);
    void    SetSoftBinNumber (int number, ev_SiteNumber site);
    void    SetHardBinNumber (int number, ev_SiteNumber site);
    void    SetResult (boolean res, ev_SiteNumber site);
    void    SetBinName (const char *name, ev_SiteNumber site);
    void    SetPartText (const char *desc, ev_SiteNumber site);
    void    SetTestTime (eVt_time time, ev_SiteNumber site);
    void    SetWaferXCoord (int XCoord, ev_SiteNumber site);
    void    SetWaferYCoord (int YCoord, ev_SiteNumber site);
    void    DebugDump();

  private:
    int  SerialNumbers[ev_MaxSite];
    int  HardBinNumbers[ev_MaxSite];
    int  SoftBinNumbers[ev_MaxSite];
    const char *BinNames[ev_MaxSite];
    const char *PartTexts[ev_MaxSite];
    boolean Results[ev_MaxSite];
    eVt_time TestTimes[ev_MaxSite];

    int  WaferXCoord[ev_MaxSite];
    int  WaferYCoord[ev_MaxSite];

    boolean ForceUserDlog(unsigned32 filter_bits, boolean immediate);
    boolean DoUserDlog(unsigned32, boolean);

    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

