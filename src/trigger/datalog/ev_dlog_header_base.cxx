//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// ev_dlog_header_base.cxx  --
//
//////////////////////////////////////////////////////////////////////

#include <dlog/EV_DlogHeaderBase.hxx>

#define EVd_NS(str)     ((str != NULL) ? str : "")

// static member initialization...
char * EV_DlogHeaderBase::TestName = NULL;
char   EV_DlogHeaderBase::Test_Name_Array[MaxBufferedTestNameSize] = {'0'};
boolean EV_DlogHeaderBase::GlobalFail = FALSE;

EV_DlogHeaderBase::
EV_DlogHeaderBase(EV_DlogType dt)
  : EV_DlogBase(dt)
{
    memset(Result, FALSE, sizeof(Result));
    memset(CompositeResult, 0, sizeof(CompositeResult));

    TestObject = EV_TestBlock::GetLastTestObjectName();
    TestObjectType = EV_TestBlock::GetLastTestObjectType();
    TestColTitle = EV_TestColDlog::GetLastColTitle();
}

EV_DlogHeaderBase::
~EV_DlogHeaderBase()
{
}

boolean EV_DlogHeaderBase::
GetResult(ev_SiteNumber site)
{
    site = GetDLogSiteNum(site);
    if (site == ev_AllSites)
    {
        // return the value from the first site...
        ev_SiteIterator Iter(GetDLogSiteInfo());
        ev_SiteNumber lsite = Iter.Start();
        return Result[lsite];
    }
    else
        return Result[site];
}

void EV_DlogHeaderBase::
SetResult(boolean data, ev_SiteNumber site)
{
    site = GetDLogSiteNum(site);

    if (site == ev_AllSites)
    {
        ev_SiteIterator Iter(GetDLogSiteInfo());
        for (ev_SiteNumber lsite = Iter.Start();
             Iter.Done() == FALSE;
             lsite = Iter.Next())
        {
            Result[lsite] = data;
        }
    }
    else
        Result[site] = data;

    if (data == FALSE)
        GlobalFail = TRUE;
}

void EV_DlogHeaderBase::
SetCompositeResult(EV_DlogCompositeResult data, ev_SiteNumber site)
{
    site = GetDLogSiteNum(site);

    if (site == ev_AllSites)
    {
        ev_SiteIterator Iter(GetDLogSiteInfo());
        for (ev_SiteNumber lsite = Iter.Start();
             Iter.Done() == FALSE;
             lsite = Iter.Next())
        {
            CompositeResult[lsite] = data;
        }
    }
    else
        CompositeResult[site] = data;
}

static const char *ni = "Not Implemented";

void EV_DlogHeaderBase::
DebugDump()
{
    EV_DlogBase::DebugDump();
    fprintf(stderr,"Result=%td\n", (uintptr_t)Result);//32_to_64 porting
}
void
EV_DlogHeaderBase::SetTestName(const char *name)
{
    delete [] TestName;
    TestName = dlog_strcpy(name);
}

void
EV_DlogHeaderBase::SetBufferedTestName(const char *name)
{
   // strcpy(EV_DlogHeaderBase::Test_Name_Array,name);
   int ii = 0;
   while ( (EV_DlogHeaderBase::Test_Name_Array[ii] = *name) != '\0') {
      if (ii == (MaxBufferedTestNameSize - 1)) {
         EV_DlogHeaderBase::Test_Name_Array[ii] = '\0';
         break;
      }
      name++;
      ii += 1;
   }
}



// The following methods are provided for backwards compatibility with custom
// user datalog methods.  New methods should retrieve this information
// directly from the DlogProgInfo class.
void EV_DlogHeaderBase::
ClearGlobalFail ()
{
    GlobalFail = FALSE;
}

boolean EV_DlogHeaderBase::
GetGlobalFail ()
{
    return GlobalFail;
}

boolean EV_DlogHeaderBase::
GetTestResult()
{
    return GetResult();
}

// end of file

//
// Local Variables:
// c-file-style: "envision"
// End:
//

