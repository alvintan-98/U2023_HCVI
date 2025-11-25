//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// EV_SummaryDlog.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EV_SUMMARYDLOG_HXX
#define EV_SUMMARYDLOG_HXX

#include <dlog/EV_DlogHeaderBase.hxx>
#include <evxa/EVX_Types.hxx>

struct BinData
{
    char *SoftBinName;
    char *Description;
    int SoftBinNumber;
    int HardBinNumber;
    int MaxCount;
    char *OverFlow;
    int Count[ev_MaxSite+1];
    int FinalCount[ev_MaxSite+1];
};

class EV_SummaryDlog
  : public EV_DlogHeaderBase
{
  public:

    int  op_command;   // summary is from an operator command
    EV_SummaryDlog();
    EV_DATALOG_ENUM       GetEvent() { return EV_SUMMARY_DLOG; }
    boolean GetSummaryBySite () const;
    void SetSummaryBySite (boolean sbs);
    int        GetNumberOfEntries();
    const char *GetSoftBinName(int index);
    const char *GetDescription (int index);
    int        GetSoftBinNumber(int index);
    int        GetHardBinNumber(int index);
    int        GetCount(int index, ev_SiteNumber = ev_AllSites);
    int        GetFinalCount(int index, ev_SiteNumber = ev_AllSites);
    int        GetTotalPass(ev_SiteNumber = ev_AllSites);
    int        GetTotalFail(ev_SiteNumber = ev_AllSites);
    int        GetTotalPassFinal(ev_SiteNumber = ev_AllSites);
    int        GetTotalFailFinal(ev_SiteNumber = ev_AllSites);
    ev_summary_param1 GetSummaryOption();
    void       SetSummaryOption(ev_summary_param1 &option);
    boolean    GetSummaryType(EVX_SUMMARY_TYPE type);
    void       SetSummaryType(EVX_SUMMARY_TYPE type, boolean value);
    void       SetNumberOfEntries(int value);
    void       SetSoftBinName(int index, const char *value);
    void       SetDescription (int index, const char *value);
    void       SetSoftBinNumber(int index, int value);
    void       SetHardBinNumber(int index, int value);
    void       SetMaxCount(int index, int value);
    void       SetOverFlow(int index, const char * value);
    void       SetCount(int index, int value, ev_SiteNumber = ev_AllSites);
    void       SetFinalCount(int index, int value, ev_SiteNumber = ev_AllSites);
    void       SetTotalPass(int value, ev_SiteNumber = ev_AllSites);
    void       SetTotalFail(int value, ev_SiteNumber = ev_AllSites);
    void       SetTotalPassFinal(int value, ev_SiteNumber = ev_AllSites);
    void       SetTotalFailFinal(int value, ev_SiteNumber = ev_AllSites);

    // generate default enVision summary report...
    void DoDefaultSummaryFormat();

    boolean CheckFileOpenEvent();
    boolean CheckFileCloseEvent();

    void  DebugDump();
    ~EV_SummaryDlog();
  private:
    ev_summary_param1 SummaryOption;
    boolean SummaryTypes[MAX_EVX_SUMMARY_TYPE];
    BinData *BinArray;
    int NumberOfEntries;
    int TotalPass[ev_MaxSite+1];      //Total devices passed
    int TotalFail[ev_MaxSite+1];      //Total devices failed
    int TotalPassFinal[ev_MaxSite+1]; //Total devices Passed for Final Summary
    int TotalFailFinal[ev_MaxSite+1]; //Total devices Failed for Final Summary
    boolean SummaryBySite;

    void  SetSoftBinNumber(int) { EV_ASSERT0(FALSE ,"Method not defined"); }
    void  SetHardBinNumber(int) { EV_ASSERT0(FALSE ,"Method not defined"); }

    boolean DoUserDlog(unsigned32 filter_bits, boolean);
    boolean ForceUserDlog(unsigned32 filter_bits, boolean immediate);

    // Deal with various ways to format the data
    void Format(evm_BaseDlogMethod*, FILE*, boolean immediate);

    void DefaultSummaryDlog(FILE *fp = stderr, int partial = 0);
    void DefaultSummaryFormat(FILE *fp = stderr);
    void DefaultTotalFormat(FILE *fp = stderr, int partial = 0,
                            ev_SiteNumber site = ev_AllSites);
    void DefaultBinFormat(int TotalTested, FILE *fp = stderr,
                          int partial = 0, ev_SiteNumber site = ev_AllSites);
};



//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

