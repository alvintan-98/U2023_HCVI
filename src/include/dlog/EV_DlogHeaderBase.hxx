//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_DlogHeaderBase.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_DLOGHEADERBASE_HXX
#define EV_DLOGHEADERBASE_HXX

#include <dlog/EV_DlogBase.hxx>
#include <dlog/EV_TestBlock.hxx>
#include <dlog/EV_TestColDlog.hxx>

class EV_DlogHeaderBase
  : public EV_DlogBase
{
  public:
    EV_DlogHeaderBase(EV_DlogType);
    ~EV_DlogHeaderBase();

    boolean    GetResult(ev_SiteNumber = ev_AllSites);
    void  SetResult(boolean result, ev_SiteNumber site = ev_AllSites);
    void  SetCompositeResult(EV_DlogCompositeResult data, ev_SiteNumber site = ev_AllSites);
    void  SetTestName(const char *name);
    static void   SetBufferedTestName(const char *name);
    // This method should be used if the dlog object is being created in the 
    // background by the dlog thread.
    void updateActiveTestInfo()
    {
      // Change from last created to last active.
      TestObject = EV_TestBlock::GetActiveTestObjectName();
      TestObjectType = EV_TestBlock::GetActiveTestObjectType();
      TestColTitle = EV_TestColDlog::GetActiveColTitle();
    }

    // The following methods are provided for backwards compatibility with
    // custom user datalog methods.  New methods should retrieve this
    // information directly from the DlogProgInfo class.
    const char *GetProberHandler();
    static void ClearGlobalFail ();
    static boolean GetGlobalFail ();
    boolean GetTestResult();

    void  DebugDump();

  protected:
    static char *TestName;
    static boolean GlobalFail;

  private:
    boolean Result[ev_MaxSite+1];
    EV_DlogCompositeResult CompositeResult[ev_MaxSite+1];
    static char Test_Name_Array[MaxBufferedTestNameSize];

    const char *TestObject;
    ev_type TestObjectType;
    const char *TestColTitle;
    EV_DlogHeaderBase();		/* disabled */
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

