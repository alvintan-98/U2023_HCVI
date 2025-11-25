//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_DlogBase.hxx  --
//
// EV_DlogBase serves 3 purposes:
// 1. It is the ancestor of all enVision datalog events.
// 2. It is a container object for all global test program data that needs to be
//    datalogged by various parts of the system
// 3. It is the engine that knows how to interface to the user dlog methods.
//
//////////////////////////////////////////////////////////////////////

#ifndef EV_DLOGBASE_HXX
#define EV_DLOGBASE_HXX

#include <DLMid.hxx>
#include <tr_typedefs.h>
#include <primitives.h>
#include <DlogTestId.hxx>
#include <DlogFilterExpr.hxx>
#include <DlogTestInfo.hxx>
#include "evxa/EVX_Types.hxx"
#include "util/ltx_trans_path.h"
#include "include/std_globs.hxx"
#include "include/strm.hxx"
#include "include/list.hxx"
#include "include/sts.hxx"
#include "include/ll.hxx"
#include "genutil/cfg_profile.hxx"
#include <Multisite.hxx>
#include <rtm.hxx>
#include "trigger.hxx"

/* ***************************************************************************** */
/* The following is an abstract struct that is used to store user specific data
   in a dlog class. This is needed because the R14.2.0 and greater datalog format
   methods execute in the dlog_thread psuedo asynchronous to the real execution.
   A new event was added to the datalog methods called GenericEvent that executes
   in the exec_thread, synchronous to the run-time drivers. So the datalog method
   writer can gather custom data using the GenericEvent but have it output in proper
   order in the dlog thread, a private struct that is derived from this struct can
   be created, attached to the dlog class by the GenericEvent method, and then
   gotten back in the formatter event to be output to the stream. The virtual
   constructor is provided to insure there is proper deletion of this data. The
   system software will delete this data as part of the datalog class cleanup.
   If you choose to use this facility, please design your struct in a proper
   manner. Properly delete all pointers that you new into this struct. */
   
struct EV_DlogCustom {
    	EV_DlogCustom() { };
    	virtual ~EV_DlogCustom() = 0;
};

/* ***************************************************************************** */

#define MY_NS(ss) (ss != NULL ? ss : "")

#define DLOG_COMPATIBILITY

enum EV_DlogCompositeResult
{
    EV_DLOG_RESULT_FAIL   = 0x000,
    EV_DLOG_RESULT_PASS   = 0x001,
    EV_DLOG_OVERRIDE_FAIL = 0x400
};

#define EVd_DLOG_EXPR_ENUM_NAME  "Dlog"

const unsigned short MaxBufferedTestNameSize = 128;

class EV_DlogBase
{
  public:
    EV_DlogBase(EV_DlogType dtype);
    static void SetEndOfWaferFlag(boolean flag) { EndOfWafer = flag; }
    static boolean GetEndOfWaferFlag() { return EndOfWafer; }

    // Generic routines - return TRUE if flag bit for ANY formatter is set...
    static boolean GetDlogSamplingFlag();

    boolean GetDlogTestIdFlag()
        { return (testid_flag ? TRUE : FALSE); }
    EV_DlogType GetDLType() const		{ return dl_type; };
    // formatter-specific routines - return flag for current formatter...
    static boolean GetDlogSamplingFlag(int index)
        { return ((sampling_flag & (1 << index)) ? TRUE : FALSE); }

    boolean GetDlogTestIdFlag(int index)
        { return ((testid_flag & (1 << index)) ? TRUE : FALSE); }

    static void SetDlogSamplingFlag(boolean flag)
        { if (flag) sampling_flag = 0; else sampling_flag = 0xFFFFFFFF; }
    static void SetDlogSamplingFlag(boolean flag, int dlog)
    { 
	if ((dlog >= 0) && (dlog < 32)) {
	    if (flag)
		sampling_flag &= ~(1 << dlog);
	    else
		sampling_flag |= (1 << dlog);
	}
    }

    virtual void SetDlogTestIdFlags() { testid_flag = 0xFFFFFFFF; }

    static void SetDlogSamplingFlags();

    static bool unloadProgram( void );
    static void UpdateDlogTestIdFilters();

    EV_TRIG_BIT_FIELD GetDlogFilterBits(int index) { return dlog_bits[index]; }

    virtual EV_DATALOG_ENUM       GetEvent() = 0;
    virtual void DebugDump();
    double GetTime();
    char *GetTimeStr(char *fmt);
    void SetTestId(const char *testId);
    void SetTestId(const ev_TestId& testId);

    void SetFile(const char* file) { File = file; }
    void SetLine(int line) { Line = line; }
    const char* GetFile() { return File; }
    int GetLine() { return Line; }

    const ev_SiteInfo& GetDLogSiteInfo ();

    // For back-compatibility...
    ev_PackedSiteInfo& GetDLogSite ()
        { return (ev_PackedSiteInfo&)GetDLogSiteInfo(); }

    void SetDLogSite (const ev_SiteInfo& site_list);
    static ev_SiteNumber GetDLogSiteNum(ev_SiteNumber site = ev_AllSites)
        {
            if (site == ev_AllSites)
                site = ev_AllSites;
            if (site != ev_AllSites)
                EV_ASSERT1(ValidSite(site), "Illegal DLog site %d\n", site);
            return site;
        }
    virtual ~EV_DlogBase();
    void DlogImmediateFormats();
    void DlogForeground();	/* same as FormatImmediate but calls DlogEvent as well */
    virtual boolean CheckFileOpenEvent();
    virtual boolean CheckFileCloseEvent();

    static boolean CheckUnloadEvent() { return(Unloading); }

    // Utility routines that should be used by the derived classes. These
    // use the internal memory allocation mechanism
    static char *dlog_strcpy( const char *s);

    // Set the unload flag to be true for clean unload.
    static void SetDlogUnloading();

    // Links the object to the global dlog linked list, managed by this class.
    // This routine is automatically called as part of the FormatImmediate call.
    void LinkObject();    

    static void InitDlogStaticMembers(); // internal service to init static members.

		/* The following are casting operators that will fault if called on the
		   wrong class type. They will protect you from making mistakes with the
		   upcast in the DefaultFmt or GenericEvent methods. Try not to upcast
		   the pointer, just cast the reference to the EV_DlogBase:
			Example:	EV_SetupDlog *sdlog = (EV_SetupDlog *)dlog;
		*/
    operator EV_SetupDlog *();
    operator EV_ExecStartDlog *();
    operator EV_ExecEndDlog *();
    operator EV_TestDlog *();
    operator EV_EndOfTestDlog *();
    operator EV_ResetDlog *();
    operator EV_SummaryDlog *();
    operator EV_WaferDlog *();
    operator EV_CharacterizeDlog *();
    operator EV_ReleaseDlog *();
    operator EV_VoltagePMUDlog *();
    operator EV_VoltageAdcDlog *();
    operator EV_CurrentPMUDlog *();
    operator EV_CurrentPSDlog *();
    operator EV_CurPSPatDlog *();
    operator EV_PatsDlog *();
    operator EV_PinsDlog *();
    operator EV_PSeqDlog *();
    operator EV_PinsTypeDlog *();
    operator EV_FloatDlog *();
    operator EV_IntDlog *();
    operator EV_CapacitanceDlog *();
    operator EV_TextDlog *();
    operator EV_LinearityDlog *();
    operator EV_FrequencyDlog *();
    operator EV_RedundancyDlog *();

#ifdef DLOG_COMPATIBILITY
    // These interfaces are only provided for compatibility and should not be
    // used anymore (in fact some of them do nothing)
    void SetFileName(const char* file) { SetFile(file); }
    void SetLineNo(int line) { SetLine(line); }
    void SetTestObject(const char*) {}
    void SetTestColTitle(const char*) {}
    void DlogImmediateFormat() { DlogImmediateFormats(); }
    void SetTime() {}
#endif

  protected:
    char* test_id_str;
    DlogTestId test_id;
    static boolean EndOfWafer;
    unsigned int testid_flag;     // Bits set to TRUE if testid matches filter.
    static DlogFilterExpr *TestIdFilter[EV_MAX_DLOG_FUNC];
    friend class DlogTestId;

    static int dlog_fprintf(FILE* file, const char* fmt, ...);
  private:
  // Member Data
    EV_DlogType dl_type;
    double log_time;
    const char* File;
    int Line;
    ev_SiteInfo DlogSites;
    EV_DlogBase* Next; // for linked list of dlog events.
    EV_TRIG_BIT_FIELD dlog_bits[EV_MAX_DLOG_FUNC];
    EV_DlogCustom *custom_data[EV_MAX_DLOG_FUNC];

    static int sampling_flag; // TRUE - print, FALSE don't execute.
                           // (This is now implemented as a bitmap to indicate
                           // the status of each individual formatter.

    static  evm_BaseDlogMethod *UserDlogImmediateFormats[EV_MAX_DLOG_FUNC];
    static  evm_BaseDlogMethod *UserDlogBufferedFormats[EV_MAX_DLOG_FUNC];

    static int exec_count;    // The number of times the program has executed.

    static char *dlog_file_name[EV_MAX_DLOG_FUNC];
    static boolean file_error[EV_MAX_DLOG_FUNC];
    static boolean temp_file_open[EV_MAX_DLOG_FUNC];

    static boolean Unloading;

    // This site is the site that is currently being datalogged. Note that this
    // is different than the DlogSites above (which indicates which sites a
    // particular record contains data for).

    static EV_DlogBase* Head;
    // first dlog event in the stream.

    static EV_DlogBase* Tail;
    // the last dlog event in the list. Used to append new events to the list

    static unsigned int streamSetting[EV_MAX_DLOG_FUNC];
    // I/O streams settings for different datalog block
    virtual void Format(evm_BaseDlogMethod*, FILE*, boolean immediate) = 0;
    virtual FILE* UserDlogStream(int which, boolean immediate);

    virtual boolean GetTestResult();
    // Used when deciding whether or not to output dlog info if dlog on fail
    // only is chosen. Each derived class should implement this if it datalogs
    // test results. Otherwise the default implementation is to return TRUE
    // which indicates a passing condition.

    virtual boolean DoUserDlog(unsigned32 filter_bits, boolean immediate);
    virtual boolean ForceUserDlog(unsigned32 filter_bits, boolean immediate);
    // Should we format the output on the given method?  The default
    // implementation of this covers 99% of the cases, but some (see
    // EV_SummaryDlog.hxx) require special processing.

    static int UpdateProductionString(char* buf, const Expr* ee);
    static int UpdateProductionInt(int& val, const Expr* ee);

    static char *GetDlogFileName(int index) { return dlog_file_name[index]; }

    EV_DlogBase();			/* made private to force derived classes to set dl_type */

    static TransCounter64 lastTestIDFilterTransactionCount;
};

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

