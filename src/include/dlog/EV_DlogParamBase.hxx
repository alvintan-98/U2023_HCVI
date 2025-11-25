//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_DlogParamBase.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_DLOGPARAMBASE_HXX
#define EV_DLOGPARAMBASE_HXX

#include <dlog/EV_DlogHeaderBase.hxx>
#include <dlog/EV_DlogProgInfo.hxx>
#include "include/ltx_std.h"
#include "mtplib/evx_typedefs.hxx"
#include "include/shmem_struct.h"

class EV_DlogParamBase
  : public EV_DlogHeaderBase
{
  public:
    EV_DlogParamBase(EV_DlogType dt);
    void        SetPinDef(int32 pin);
    void        SetMin(double min_data, ev_SiteNumber site = ev_AllSites);
    void        SetMax(double max_data, ev_SiteNumber site = ev_AllSites);
    void        SetForce(double force_data, ev_SiteNumber site = ev_AllSites);
    virtual void SetResultSize(int32 size);
    void        SetPins(int32 pin, int index);
    void        SetAttr(int32 attr_value, int index = 0, ev_SiteNumber site = ev_AllSites);
    void        SetValue(double value, int index = 0, ev_SiteNumber site = ev_AllSites);

    boolean     GetTestResult();

    void SetDlogTestIdFlags();

    boolean CheckFileOpenEvent();
    boolean CheckFileCloseEvent();

    void        DebugDump();


    ~EV_DlogParamBase();

  private:

    EV_DlogPgid pin_def;
    double  min_value[ev_MaxSite+1];
    double  max_value[ev_MaxSite+1];
    double  force[ev_MaxSite+1];
    int32   result_size;
    int32*  pins;
    int32   (*attrs)[ev_MaxSite+1];
    double  (*f_value)[ev_MaxSite+1];
    boolean (*multi_result)[ev_MaxSite+1];
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

