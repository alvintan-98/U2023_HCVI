//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_DlogFuncBase.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_DLOGFUNCBASE_HXX
#define EV_DLOGFUNCBASE_HXX

#include <dlog/EV_DlogHeaderBase.hxx>
#include <dlog/EV_DlogProgInfo.hxx>
#include "include/ltx_std.h"
#include "mtplib/evx_typedefs.hxx"
#include "include/shmem_struct.h"

class EV_DlogFuncSegData
{
  public:
    EV_DlogFuncSegData();
    ~EV_DlogFuncSegData();
  private:
    char*  seg_name;
    char*  cpm_addr;
    char*  dpm_addr;
    char*  cpm_evo_addr;
    char*  dpm_evo_addr;
    char*  generic_addr;
    char*  generic_evo_addr;
    int32  count;
    int32  inhibit_count;
    int32  pin_offset;
    int32  pin_count;
};

class EV_DlogFuncSegments
{
  public:
    EV_DlogFuncSegments();
    ~EV_DlogFuncSegments();
  private:
    int nsegs;
    EV_DlogFuncSegData **seginfo;
};

class EV_DlogFuncBase
  : public EV_DlogHeaderBase
{
  public:
    EV_DlogFuncBase(EV_DlogType dt);
    void        SetPinHeader(boolean);
    void        SetPins(int32 pin, int index);
    void        SetPinDef(int32 pin);
    void        SetCpmAddr(const char *addr);
    void        SetDpmAddr(const char *addr);
    void        SetCpmEVOAddr(const char *addr);
    void        SetDpmEVOAddr(const char *addr);
    void        SetCount(int32 n);
    void        SetInhibitCount(int32 n);
    void        SetDataAIndex(char c,int index); // ResultSize has to be
    void        SetFailType(int type);
    void        SetResultSize(int32 size);
    boolean     CheckFileOpenEvent();
    boolean     CheckFileCloseEvent();
    void        SetDlogTestIdFlags();
    void        DebugDump();
    ~EV_DlogFuncBase();

  private:
    // small model include following
    boolean pin_header;
    EV_DlogPgid pin_def;    // cached pin group info
    char*  cpm_addr;
    char*  dpm_addr;
    char*  cpm_evo_addr;
    char*  dpm_evo_addr;
    char*  generic_addr;
    char*  generic_evo_addr;
    char*  PatSeqName;
    int32  count;
    int32  inhibit_count;
    int32* pins;
    char*  TestObject;
    char*  TestColTitle;
    char*  data_a;
    char*  data_b;
    int    fail_type;
    int32  result_size;
    int32  scan_bit;
    int32  xfail_addr;
    int32  yfail_addr;
    EV_DlogFuncSegments *seginfo;
    char*  seg_name;			/* first segment uses internal data */
    int32  pin_offset;
    int32  seg_pin_count;

    EV_DlogFuncBase();			/* disabled */
};


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

