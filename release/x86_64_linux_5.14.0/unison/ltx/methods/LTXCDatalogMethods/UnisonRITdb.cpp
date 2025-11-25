// *************************************************************************************
//  Module      : UnisonRITdb.cpp
//  Description : LTX-Credence standard ASCII and STDFV4 Datalog methods
//
//  Copyright (C) LTX-Credence Corporation 2009.  All rights reserved.
// *************************************************************************************

#include "UnisonRITdb.h"
#include <Unison.h>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <time.h>

using namespace std;
using namespace UTL_RITdb;
// Note to anyone making additions to the list of formatters
// Make sure the formatters have unique first characters.  Code below has a shortcut that
// only compares the first character of the formatter name for performance reasons.
static const char *formats[] = {"File", "Stream", 0};
const int DB_INDEX = 0;                // must match formats array above
const int STRM_INDEX = 1;        // must match formats array above

DATALOG_METHOD_CLASS(UnisonRITdb);

UnisonRITdb::
UnisonRITdb() : 
    DatalogMethod(formats),
    SummaryNeeded(false),
    AppendPinName(),
    UnitAutoscaling(),
    EnableScan2007(),
    FinishTime(),
    MinSerialNumber(0x7FFFFFFFFFFFFFFF),
    MaxSerialNumber(0),
    TouchdownNumber(0),
    SubstrateNumber(0),
    CommentIndexNum(1),
    ResultOrderNum(),
    NumTestsExecuted(),
    LimitInfo(),
    CachedEID(),
    StringCache(),
    BinInfoCache(),
    PinGroupEIDs(),
    PinInfoEIDs(),
    ProgramLoadTime(-1),
    ProgramLoadUUID()
{
    RegisterAttribute(AppendPinName, "AppendPinName", true);
    RegisterAttribute(UnitAutoscaling, "UnitAutoscaling", false);
    RegisterAttribute(EnableScan2007, "EnableScan2007", false);
    //            Datalog class  Data class               Parameter type           Datalog event name                       data needed
    RegisterEvent<UnisonRITdb,   StartOfTestRITdbData>                                 (StartOfTestRITdbData::GetEventName(),         false);
    RegisterEvent<UnisonRITdb,   EndOfTestRITdbData>                                   (EndOfTestRITdbData::GetEventName(),           false);
    RegisterEvent<UnisonRITdb,   ProgramResetRITdbData>                                (ProgramResetRITdbData::GetEventName(),        false);
    RegisterEvent<UnisonRITdb,   StartOfWaferRITdbData>                                (StartOfWaferRITdbData::GetEventName(),        false);
    RegisterEvent<UnisonRITdb,   EndOfWaferRITdbData>                                  (EndOfWaferRITdbData::GetEventName(),          false);
    RegisterEvent<UnisonRITdb,   StartOfLotRITdbData>                                  (StartOfLotRITdbData::GetEventName(),          false);
    RegisterEvent<UnisonRITdb,   SummaryRITdbData,             DatalogSummaryInfo>     (SummaryRITdbData::GetEventName(),             false);
    RegisterEvent<UnisonRITdb,   ParametricRITdbData,      DatalogParametric>      (ParametricRITdbData::GetEventName(),      true);
    RegisterEvent<UnisonRITdb,   ParametricRITdbDataArray, DatalogParametricArray> (ParametricRITdbDataArray::GetEventName(), true);
    RegisterEvent<UnisonRITdb,   FunctionalRITdbData,      DatalogFunctional>      (FunctionalRITdbData::GetEventName(),      true);
    RegisterEvent<UnisonRITdb,   ScanRITdbData,            DatalogFunctional>      (ScanRITdbData::GetEventName(),            true);
    RegisterEvent<UnisonRITdb,   TextRITdbData,                DatalogText>            (TextRITdbData::GetEventName(),                true);

}

UnisonRITdb::
~UnisonRITdb()
{
}

UTL::DatalogMethod::OutputType UnisonRITdb::
GetOutputType(const char * format) const
{
    std::string fmt = format;
    if (fmt == formats[0])
        return UTL::DatalogMethod::OutputType::RIT_DATABASE;
    else if (fmt == formats[1])
        return UTL::DatalogMethod::OutputType::RIT_STREAM;

    return UTL::DatalogMethod::OutputType::UNKNOWN;
}

DatalogMethod::DestinationTypes UnisonRITdb::
GetValidDestinations(const char *format) const
{
    std::string fmt = format;
    if (fmt == formats[1])
        return INTERNAL_DEST;   // No destinations enabled
    return FILE_DEST;           // Only file destination enabled
}

UnisonRITdbData::
UnisonRITdbData(DatalogMethod::SystemEvents event, UnisonRITdb &parent) : 
    DatalogData(), 
    Event(event),
    Parent(parent)
{
}

UnisonRITdbData::
~UnisonRITdbData()
{
}

bool UnisonRITdbData::
GetAppendPinName() const
{
    // Access of the bool value of the Parent UnisonRITdb class Attribute
    return Parent.AppendPinName.GetValue();
}

bool UnisonRITdbData::
GetUnitAutoscaling() const
{
    return Parent.UnitAutoscaling.GetValue();
}

bool UnisonRITdbData::
GetScanEnable() const
{
    // Access of the bool value of the Parent UnisonRITdb class Attribute
    return Parent.EnableScan2007.GetValue();
}

void UnisonRITdbData::
SetFinishTime()
{
    Parent.FinishTime = GetDatalogTime();
}

const time_t UnisonRITdbData::
GetFinishTime() const
{
    return Parent.FinishTime;
}

const DatalogMethod::SystemEvents UnisonRITdbData::
GetEvent() const
{
    return Event;
}

// Each datalog stream is independent so all information that is shared between the 
// the events needs to be stored in the Datalog method class. The UnisonRITdb method
// contains members called MinSerialNumber and MaxSerialNumber. The RITdb spec expects
// the minimum and maximum serial number tested during the execution to be logged as
// part of closing a Lot. The members of the Parent class are declared as int64_t.

void UnisonRITdbData::
ReportSerialNumber(int serial_num) const
{
    // Called upon EndOfTest event
    if (serial_num < Parent.MinSerialNumber)
        Parent.MinSerialNumber = serial_num;
    if (serial_num > Parent.MaxSerialNumber)
        Parent.MaxSerialNumber = serial_num;
}

int UnisonRITdbData::
GetMinSerialNumber() const
{
    return Parent.MinSerialNumber;
}

int UnisonRITdbData::
GetMaxSerialNumber() const
{
    return Parent.MaxSerialNumber;
}

void UnisonRITdbData::
IncNumTestsExecuted() const
{
    const Sites &dlog_sites = GetDlogSites();
    for (SiteIter s1 = dlog_sites.Begin(); !s1.End(); ++s1)
        Parent.NumTestsExecuted[*s1]++;
}

int64_t UnisonRITdbData::
GetNumTestsExecuted(SITE site) const
{
    if ((site >= 0) && (site < Parent.NumTestsExecuted.size()))
        return Parent.NumTestsExecuted[site];
    return 0;
}

void UnisonRITdbData::
ReportStartOfTest(const Sites &sites_selected) const
{
    Parent.TouchdownNumber++;
    for (int si = 0; si < Parent.NumTestsExecuted.size(); ++si)
        Parent.NumTestsExecuted[si] = 0;
}

int64_t UnisonRITdbData::
GetTouchdownNumber() const
{
    return Parent.TouchdownNumber;
}

void UnisonRITdbData::
ReportStartOfWafer() const
{
    ++(Parent.SubstrateNumber);
}

int UnisonRITdbData::
GetSubstrateNumber() const
{
    return Parent.SubstrateNumber;
}

int UnisonRITdbData::
GetNextPartResultNumber() const
{
    return ++(Parent.ResultOrderNum);
}

int64_t UnisonRITdbData::
GetNextCommentIndex() const
{
    return Parent.CommentIndexNum++;
}

void UnisonRITdbData::
ResetLotData(const Sites &sites_loaded) const
{
    // Clear all Lot related data upon open of a new Lot
    Parent.MinSerialNumber = 0x7FFFFFFFFFFFFFFF;
    Parent.MaxSerialNumber = 0;
    Parent.CachedEID.clear();
    Parent.StringCache.clear();
    Parent.TouchdownNumber = 0;
    Parent.SubstrateNumber = 0;
    Parent.ResultOrderNum = 0;
    Parent.NumTestsExecuted.resize(sites_loaded.GetLargestSite() + 1, 0);
    Parent.LimitInfo.clear();
    Parent.CommentIndexNum = 1;
    Parent.CachedEID["PART_RESULT_EVENT"].resize(sites_loaded.GetLargestSite() + 1, 0);
    Parent.CachedEID["PART_INSTANCE_IN"].resize(sites_loaded.GetLargestSite() + 1, 0);
    Parent.BinInfoCache.clear();
    Parent.PinInfoEIDs.clear();
    Parent.PinGroupEIDs.clear();
}

// Each datalog stream is independent so all information that is shared between the 
// the events needs to be stored in the Datalog method class. The UnisonRITdb method
// contains a member called CachedEID that is used to store arrays of Entity IDs (EID)
// that are accessed using a key name such as "PART_RESULT_EVENT" which is renewed
// each touchdown and the SelectedSites can change each touchdown.
// The CachedEID member of the Parent Datalog method is defined as:
//     std::map<std::string, std::vector<int64_t> > CachedEID;

void UnisonRITdbData::
SetCachedEIDSize(const char *name, int size) const
{
    // SetCachedEIDSize is used to resize an array within the CachedEID member
    if ((name != NULL) && (*name != '\0')) {
        auto nit = Parent.CachedEID.find(name);
        if (nit == Parent.CachedEID.end()) {
            (void)Parent.CachedEID[name];
            nit = Parent.CachedEID.find(name);
        }
        nit -> second.resize(size);
    }
}

int UnisonRITdbData::
GetCachedEIDSize(const char *name) const
{
    // GetCachedEIDSize returns the size of array within CachedEID member
    if ((name != NULL) && (*name != '\0')) {
        auto nit = Parent.CachedEID.find(name);
        if (nit != Parent.CachedEID.end())
            return nit -> second.size();
    }
    return 0;
}

void UnisonRITdbData::
SetCachedEID(const char *name, int loc, int64_t eid) const
{
    // SetCachedEID is used to assign an EID to a location within the CachedEID member
    if ((name != NULL) && (*name != '\0')) {
        auto nit = Parent.CachedEID.find(name);
        if (nit != Parent.CachedEID.end()) {
            if ((loc >= 0) && (loc < nit -> second.size()))
                nit -> second[loc] = eid;
        }
    }
}

int64_t UnisonRITdbData::
GetCachedEID(const char *name, int loc) const
{
    // GetCachedEID is returns an EID from a location within the CachedEID member
    if ((name != NULL) && (*name != '\0')) {
        auto nit = Parent.CachedEID.find(name);
        if (nit != Parent.CachedEID.end()) {
            if ((loc >= 0) && (loc < nit -> second.size()))
                return nit -> second[loc];
        }
    }
    return 0;
}

// Each datalog stream is independent so all information that is shared between the 
// the events needs to be stored in the Datalog method class. The UnisonRITdb method
// contains a member called StringCache that is used to store strings based on a
// key name so it can be used in multiple places within the RITdb structures.
// The StringCache member of the Parent Datalog method is defined as:
//     std::map<std::string, std::string> StringCache;

void UnisonRITdbData::
SetCachedString(const char *ref, const char *value) const
{
    // SetCachedString adds or updates the StringCache member for "ref" with the specified value
    if ((ref != NULL) && (value != NULL))
        Parent.StringCache[ref] = value;
}

const std::string & UnisonRITdbData::
GetCachedString(const char *ref) const
{
    static std::string emptyStr;
    // GetCachedString returns the value assigned to the StringCache member for "ref"
    if (ref != NULL) {
        auto it1 = Parent.StringCache.find(ref);
        if (it1 != Parent.StringCache.end())
            return it1 -> second;
    }
    return emptyStr;
}

void UnisonRITdbData::
CacheBinInfo(const StringM &bin_names) const
{
    // Need Bin P/F and count for defining any new Bin object but that
    // information is not part of the EOT record. Rather than download
    // all the Bin information to get this small amount of information,
    // it is cached as needed. Most of the time each bin will be found.
    for (SiteIter si = SelectedSites.Begin(); !si.End(); ++si) {
        const char *bin_name = bin_names[*si];
        if ((bin_name != NULL) && (*bin_name != '\0') && (Parent.BinInfoCache.find(bin_name) == Parent.BinInfoCache.end())) {
            Bin bin = Bin::Find(bin_name);
            if (bin.Valid()) {
                bool stat = (bin.GetBinStatus() == PASS_BIN) ? true : false;
                int max_count = bin.GetMaxCount();
                Parent.BinInfoCache[bin_name] = std::pair<bool, int>(stat, max_count);
            }
        }
    }
}

bool UnisonRITdbData::
StuffCachedBinInfo(const StringS &bin_name, bool &pf, int &max_count) const
{
    if (bin_name.Length() > 0) {
        auto bin_iter = Parent.BinInfoCache.find((const char *)bin_name);
        if (bin_iter != Parent.BinInfoCache.end()) {
            pf = bin_iter -> second.first;
            max_count = bin_iter -> second.second;
            return true;
        }
    }
    return false;
}

bool UnisonRITdbData::
LimitNeedsWritten(const DatalogLimitPair &limits, int64_t eid) const
{
    if (eid > 0)
        return Parent.LimitInfo[limits].insert(eid).second;
    return false;
}

void UnisonRITdbData::
UpdateProgramLoadTime(time_t raw_time, RITWriterBase &writer) const
{
    if (raw_time != Parent.ProgramLoadTime) {
        Parent.ProgramLoadTime = raw_time;
        Parent.ProgramLoadUUID = writer.GetUuid();
    }
}

time_t UnisonRITdbData::
GetProgramLoadTime() const
{
    return Parent.ProgramLoadTime;
}

std::string UnisonRITdbData::
GetProgramLoadUUID() const
{
    return Parent.ProgramLoadUUID;
}

void UnisonRITdbData::
SetSummaryNeeded(bool is_needed) const
{
    Parent.SummaryNeeded = is_needed;
}

bool UnisonRITdbData::
GetSummaryNeeded() const
{
    return Parent.SummaryNeeded;
}

RITWriterBase &UnisonRITdbData::
GetRITWriter(const char *format) const
{
    if ((format != NULL) && (format[0] != '\0') && (format[0] == formats[STRM_INDEX][0]))
        return Parent.GetRITStreamWriter();
    return Parent.GetRITDatabaseWriter();
}

const StringS UnisonRITdbData::
GetTestBlockName() const
{
    StringS testname = GetTestName();
    StringS blockname = GetBlockName();
    if (testname.Length() > 0) {
        if (blockname.Length() > 0)
            return testname + "_" + blockname;
        return testname;
    }
    else if (blockname.Length() > 0)
        return blockname;
    return "";
}

const int UnisonRITdbData::
GetDatalogSlot() const
{
    return Parent.GetDatalogSlot();
}

void UnisonRITdbData::
AddPinInfoEIDs(int pin_id, const std::map<int, int64_t> &eids) const
{
    if ((pin_id >= 0) && (eids.size() > 0))
        Parent.PinInfoEIDs[pin_id] = eids;
}

int64_t UnisonRITdbData::
GetPinGroupEID(int group_id) const
{
    auto it1 = Parent.PinGroupEIDs.find(group_id);
    if (it1 != Parent.PinGroupEIDs.end())
        return it1 -> second;
    return 0;
}

int64_t UnisonRITdbData::
AddPinGroupEID(int group_id, const PinML &pins, RITWriterBase &writer) const
{
    auto it1 = Parent.PinGroupEIDs.find(group_id);
    if (it1 == Parent.PinGroupEIDs.end()) {
        int64_t eid = writer.GetNewEntityID();
        writer.Write(eid, 0, "ENTITY_TYPE", "PIN_GROUP");
        const StringS pgname = DLPinCache.GetGroupName(group_id);
        if (pgname.Length() > 0) {
            writer.Write(eid, 0, "GROUP_ID", pgname);
            writer.Write(eid, 0, "GROUP_NAME", pgname);
        }
        else
            writer.Write(eid, 0, "GROUP_ID", std::to_string(group_id));
        int index = 1;
        int num_pins = DLPinCache.GetNumPinsInGroup(group_id);
        for (int ii = 0; ii < num_pins; ++ii) {
            int pin_id = DLPinCache.GetPinIdentifier(group_id, ii);
            auto it1 = Parent.PinInfoEIDs.find(pin_id);
            if (it1 != Parent.PinInfoEIDs.end())
                for (auto it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2)
                    writer.Write(eid, index++, "PIN_INFO_EID", it2 -> second);
        }
        Parent.PinGroupEIDs[group_id] = eid;
        return eid;
    }
    return it1 -> second;
}

void UnisonRITdbData::
ResyncPinGroupEIDs() const
{
    int ngroups = DLPinCache.GetNumPinGroups();
    std::set<int> to_delete;
    for (auto it1 = Parent.PinGroupEIDs.begin(); it1 != Parent.PinGroupEIDs.end(); ++it1)
        if (DLPinCache.GetNumPinsInGroup(it1 -> first) == 0)    // group has been or was a transient
            to_delete.insert(it1 -> first);
    for (auto it2 = to_delete.begin(); it2 != to_delete.end(); ++it2)
        Parent.PinGroupEIDs.erase(*it2);
}

// ***************************************************************************** 
// StartOfTest

StartOfTestRITdbData::
StartOfTestRITdbData(UnisonRITdb &parent, const DatalogBaseUserData *) : 
    UnisonRITdbData(DatalogMethod::StartOfTest, parent),
    SitesSelected(SelectedSites)
{
    ResyncPinGroupEIDs();
}

StartOfTestRITdbData::
~StartOfTestRITdbData()
{
}

const char *StartOfTestRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::StartOfTest);
}


void StartOfTestRITdbData::
ExecPART_RESULT_EVENT(UTL::RITWriterBase &writer)
{
    SiteIter s1;
    for (s1 = SitesSelected.Begin(); !s1.End(); ++s1) {
        SITE site = *s1;
        int64_t eid = writer.GetEntityID("PART_RESULT_EVENT", site, true);
        SetCachedEID("PART_RESULT_EVENT", site, eid);
        writer.Write(eid, 0, "ENTITY_TYPE", "PART_RESULT_EVENT");
        writer.Write(eid, 0, "PART_INFO_EID", writer.GetEntityID("PART_INFO"));
        writer.Write(eid, 0, "PART_RESULT_EVENT_GROUP", "Group" + std::to_string(GetTouchdownNumber()));
        writer.Write(eid, 0, "PART_RESULT_EVENT_ORDER", GetNextPartResultNumber());
        writer.Write(eid, 0, "SITE_INFO_EID", writer.GetEntityID("SITE_INFO", site));
        // PROGRAM_TEST_CONFIG_EID - Do not understand the RESULT_COND_INFO EID for the index
    }
    for (s1 = SitesSelected.Begin(); !s1.End(); ++s1) {
        SITE site = *s1;
        int64_t eid = writer.GetEntityID("PART_INSTANCE_IN", *s1, true);
        SetCachedEID("PART_INSTANCE_IN", site, eid);
        writer.Write(eid, 0, "ENTITY_TYPE", "PART_INSTANCE_IN");
        writer.Write(eid, 0, "PART_INFO_EID", writer.GetEntityID("PART_INFO"));
        // PART_ID_IN, PART_X, PART_Y, and SUBSTRATE_EVENT_EID are implemented in EndOfTestRITdbData
    }
}

void StartOfTestRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    UTL::RITWriterBase &writer = GetRITWriter(format);
    ReportStartOfTest(SitesSelected);
    ExecPART_RESULT_EVENT(writer);
}

// ***************************************************************************** 
// EndOfTest

EndOfTestRITdbData::
EndOfTestRITdbData(UnisonRITdb &parent, const DatalogBaseUserData *) : 
    UnisonRITdbData(DatalogMethod::EndOfTest, parent),
    WaferID(TestProg.GetLotInfo("WaferID")),
    Valid(false),
    IsLotRetest(TestProg.IsLotRetest()),
    EOT(),
    SitesSelected(SelectedSites)
{
    Valid = RunTime.GetEndOfTestData(EOT);
    if (Valid)
        CacheBinInfo(EOT.BinNames);
}

EndOfTestRITdbData::
~EndOfTestRITdbData()
{
}

const char *EndOfTestRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::EndOfTest);
}

void EndOfTestRITdbData::
ExecPartResults(UTL::RITWriterBase &writer)
{
    // This method processes the results for PART_RESULT_EVENT and the complete PART_INSTANCE_OUT
    // Warning: The same information is processed in ProgramResetRITdbData.
    int size = GetCachedEIDSize("PART_RESULT_EVENT");
    for (SiteIter s1 = SitesSelected.Begin(); !s1.End(); ++s1) {
        SITE site = *s1;
        int64_t part_result_event_eid = GetCachedEID("PART_RESULT_EVENT", site);
        if (part_result_event_eid > 0) {
            int64_t part_instance_out_eid = writer.GetEntityID("PART_INSTANCE_OUT", site, true);
            int64_t part_instance_in_eid = GetCachedEID("PART_INSTANCE_IN", site);
            writer.Write(part_instance_out_eid, 0, "ENTITY_TYPE", "PART_INSTANCE_OUT");
            writer.Write(part_result_event_eid, 0, "NUM_TESTS", GetNumTestsExecuted(site));
            int serial_num = EOT.SerialNumbers[site];
            if (serial_num > 0) {
                writer.Write(part_result_event_eid, 0, "PART_ID", std::to_string(serial_num));
                writer.Write(part_instance_out_eid, 0, "PART_ID", serial_num);
                writer.Write(part_instance_out_eid, 0, "PART_ID_OUT", serial_num);
                writer.Write(part_instance_in_eid, 0, "PART_ID_IN", std::to_string(serial_num));
                ReportSerialNumber(serial_num);
            }
            writer.Write(part_result_event_eid, 0, "RESULT_LIMIT_SET_EID", writer.GetEntityID("RESULT_LIMIT_SET"));
            if (EOT.BinNames[site].Length() > 0) {
                RITWriterBase::EntityID hbin_eid = writer.GetEntityID(EOT.BinNames[site], EOT.HardwareBinNumbers[site]);
                if (hbin_eid.IsNew()) {
                    writer.Write(hbin_eid, 0, "ENTITY_TYPE", "BIN");
                    writer.Write(hbin_eid, 0, "BIN_TYPE", "HARDBIN");
                    writer.Write(hbin_eid, 0, "BIN_NUMBER", EOT.HardwareBinNumbers[site]);
                    writer.Write(hbin_eid, 0, "BIN_NAME", EOT.BinNames[site]);
                    bool pf = false;
                    int max_count = 0;
                    if (StuffCachedBinInfo(EOT.BinNames[site], pf, max_count)) {
                        writer.Write(hbin_eid, 0, "BIN_PF", pf ? "PASS" : "FAIL");
                        writer.Write(hbin_eid, 0, "MAX_COUNT", max_count);
                    }
                    // BIN: RANK - Unison does not support ranking of Bins
                    // BIN: LIMIT_FILE - Need some work to be able to understand if the final bin came from a limit file
                }
                writer.Write(part_result_event_eid, 1, "BIN_EID", hbin_eid);
                writer.Write(part_instance_out_eid, 1, "BIN_EID", hbin_eid);
                writer.Write(part_instance_out_eid, 0, "DISPOSITION_BIN_EID", hbin_eid);
                RITWriterBase::EntityID sbin_eid = writer.GetEntityID(EOT.BinNames[site]);
                if (sbin_eid.IsNew()) {
                    writer.Write(sbin_eid, 0, "ENTITY_TYPE", "BIN");
                    writer.Write(sbin_eid, 0, "BIN_TYPE", "SOFTBIN");
                    writer.Write(sbin_eid, 0, "BIN_NUMBER", EOT.SoftwareBinNumbers[site]);
                    writer.Write(sbin_eid, 0, "BIN_NAME", EOT.BinNames[site]);
                    bool pf = false;
                    int max_count = 0;
                    if (StuffCachedBinInfo(EOT.BinNames[site], pf, max_count)) {
                        writer.Write(sbin_eid, 0, "BIN_PF", pf ? "PASS" : "FAIL");
                        writer.Write(sbin_eid, 0, "MAX_COUNT", max_count);
                    }
                    // BIN: RANK - Unison does not support ranking of Bins
                    // BIN: LIMIT_FILE - Need some work to be able to understand if the final bin came from a limit file
                }
                writer.Write(part_result_event_eid, 2, "BIN_EID", sbin_eid);
                writer.Write(part_instance_out_eid, 2, "BIN_EID", sbin_eid);
            }
            if (EOT.Results[site] == true)
                writer.Write(part_result_event_eid, 0, "PF", "PASS", "P");
            else 
                writer.Write(part_result_event_eid, 0, "PF", "FAIL", "F");
            if (EOT.Retest == true)
                writer.Write(part_result_event_eid, 0, "RETEST_CODE", "ONLINE_RETEST");
            else if (IsLotRetest)
                writer.Write(part_result_event_eid, 0, "RETEST_CODE", "OFFLINE_RETEST");
            writer.Write(part_result_event_eid, 0, "EVENT_TEST_TIME", EOT.TestTimes[site]);
            if (GetCachedString("StartOfWafer").length()) {
                int64_t wafer_eid = writer.GetEntityID("SUBSTRATE_EVENT");
                writer.Write(part_result_event_eid, 0, "SUBSTRATE_EVENT_EID", wafer_eid);
                writer.Write(part_instance_out_eid, 0, "PART_X", EOT.XCoord[site]);
                writer.Write(part_instance_out_eid, 0, "PART_Y", EOT.YCoord[site]);
                writer.Write(part_instance_in_eid, 0, "SUBSTRATE_EVENT_EID", wafer_eid);
                writer.Write(part_instance_in_eid, 0, "PART_X", EOT.XCoord[site]);
                writer.Write(part_instance_in_eid, 0, "PART_Y", EOT.YCoord[site]);
            }
            // PART_RESULT_EVENT: EVENT_INDEX_TIME - Unison does not have this number and datalog runs along with index time
            // PART_INSTANCE_OUT: ECID - Export to user
            // PART_RESULT_EVENT: ECID - Export to user
            // PART_INSTANCE_OUT: PART_INSTANCE_IN_EID - Do not have this information available. Requires incremental operation.
        }
    }
}

void EndOfTestRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    UTL::RITWriterBase &writer = GetRITWriter(format);
    if (Valid)
        ExecPartResults(writer);
    writer.FlushDatabase();
    std::string topic = GetCachedString("LOT_TOPIC");
    for (int ii = 0; ii < 2; ++ii) {
        size_t loc = topic.find("_touchdown_");
        if (loc != std::string::npos)
            topic.replace(loc, sizeof("_touchdown_") - 1, std::to_string(GetTouchdownNumber()));
    }
    writer.FlushStream(topic);
}

// ***************************************************************************** 
// ProgramReset

ProgramResetRITdbData::
ProgramResetRITdbData(UnisonRITdb &parent, const DatalogBaseUserData *) : 
    UnisonRITdbData(DatalogMethod::ProgramReset, parent),
    Valid(false),
    EOT(),
    SitesSelected(SelectedSites)
{
    Valid = RunTime.GetEndOfTestData(EOT);
    if (Valid)
        CacheBinInfo(EOT.BinNames);
}

ProgramResetRITdbData::
~ProgramResetRITdbData()
{
}

const char *ProgramResetRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::ProgramReset);
}

void ProgramResetRITdbData::
ExecPartResults(UTL::RITWriterBase &writer)
{
    // This method processes the results for PART_RESULT_EVENT and the complete PART_INSTANCE_OUT
    // Warning: The same information is processed in EndOfTestRITdbData.
    int size = GetCachedEIDSize("PART_RESULT_EVENT");
    for (int si = 0; si < size; ++si) {
        int64_t part_result_event_eid = GetCachedEID("PART_RESULT_EVENT", si);
        if (part_result_event_eid > 0) {
            SITE site = (SITE)si;
            int64_t part_instance_out_eid = writer.GetEntityID("PART_INSTANCE_OUT", site, true);
            int64_t part_instance_in_eid = GetCachedEID("PART_INSTANCE_IN", site);
            writer.Write(part_instance_out_eid, 0, "ENTITY_TYPE", "PART_INSTANCE_OUT");
            writer.Write(part_result_event_eid, 0, "NUM_TESTS", GetNumTestsExecuted(site));
            int serial_num = EOT.SerialNumbers[site];
            if (serial_num > 0) {
                writer.Write(part_result_event_eid, 0, "PART_ID", std::to_string(serial_num));
                writer.Write(part_instance_out_eid, 0, "PART_ID", serial_num);
                writer.Write(part_instance_out_eid, 0, "PART_ID_OUT", serial_num);
                writer.Write(part_instance_in_eid, 0, "PART_ID_IN", std::to_string(serial_num));
                ReportSerialNumber(serial_num);
            }
            writer.Write(part_result_event_eid, 0, "RESULT_LIMIT_SET_EID", writer.GetEntityID("RESULT_LIMIT_SET"));
            if (EOT.BinNames[site].Length() > 0) {
                RITWriterBase::EntityID hbin_eid = writer.GetEntityID(EOT.BinNames[site], EOT.HardwareBinNumbers[site]);
                if (hbin_eid.IsNew()) {
                    writer.Write(hbin_eid, 0, "ENTITY_TYPE", "BIN");
                    writer.Write(hbin_eid, 0, "BIN_TYPE", "HARDBIN");
                    writer.Write(hbin_eid, 0, "BIN_NUMBER", EOT.HardwareBinNumbers[site]);
                    writer.Write(hbin_eid, 0, "BIN_NAME", EOT.BinNames[site]);
                    bool pf = false;
                    int max_count = 0;
                    if (StuffCachedBinInfo(EOT.BinNames[site], pf, max_count)) {
                        writer.Write(hbin_eid, 0, "BIN_PF", pf ? "PASS" : "FAIL");
                        writer.Write(hbin_eid, 0, "MAX_COUNT", max_count);
                    }
                    // BIN: RANK - Unison does not support ranking of Bins
                    // BIN: DESTINATION_BIN_EID - Not sure what this field is
                    // BIN: LIMIT_FILE - Need some work to be able to understand if the final bin came from a limit file
                }
                writer.Write(part_result_event_eid, 1, "BIN_EID", hbin_eid);
                writer.Write(part_instance_out_eid, 0, "BIN_EID", hbin_eid);
                writer.Write(part_instance_out_eid, 0, "DISPOSITION_BIN_EID", hbin_eid);
                RITWriterBase::EntityID sbin_eid = writer.GetEntityID(EOT.BinNames[site]);
                if (sbin_eid.IsNew()) {
                    writer.Write(sbin_eid, 0, "ENTITY_TYPE", "BIN");
                    writer.Write(sbin_eid, 0, "BIN_TYPE", "SOFTBIN");
                    writer.Write(sbin_eid, 0, "BIN_NUMBER", EOT.SoftwareBinNumbers[site]);
                    writer.Write(sbin_eid, 0, "BIN_NAME", EOT.BinNames[site]);
                    bool pf = false;
                    int max_count = 0;
                    if (StuffCachedBinInfo(EOT.BinNames[site], pf, max_count)) {
                        writer.Write(sbin_eid, 0, "BIN_PF", pf ? "PASS" : "FAIL");
                        writer.Write(sbin_eid, 0, "MAX_COUNT", max_count);
                    }
                    // BIN: RANK - Unison does not support ranking of Bins
                    // BIN: DESTINATION_BIN_EID - Not sure what this field is
                    // BIN: LIMIT_FILE - Need some work to be able to understand if the final bin came from a limit file
                }
                writer.Write(part_result_event_eid, 2, "BIN_EID", sbin_eid);
                writer.Write(part_instance_out_eid, 0, "BIN_EID", sbin_eid);
            }
            if (EOT.Results[site] == true)
                writer.Write(part_result_event_eid, 0, "PF", "PASS", "P");
            else 
                writer.Write(part_result_event_eid, 0, "PF", "FAIL", "F");
            if (EOT.Retest == true)
                writer.Write(part_result_event_eid, 0, "RETEST_CODE", "ONLINE_RETEST");
            else if (IsLotRetest)
                writer.Write(part_result_event_eid, 0, "RETEST_CODE", "OFFLINE_RETEST");
            writer.Write(part_result_event_eid, 0, "EVENT_TEST_TIME", EOT.TestTimes[site]);
            if (GetCachedString("StartOfWafer").length()) {
                int64_t wafer_eid = writer.GetEntityID("SUBSTRATE_EVENT");
                writer.Write(part_result_event_eid, 0, "SUBSTRATE_EVENT_EID", wafer_eid);
                writer.Write(part_instance_out_eid, 0, "PART_X", EOT.XCoord[site]);
                writer.Write(part_instance_out_eid, 0, "PART_Y", EOT.YCoord[site]);
                writer.Write(part_instance_in_eid, 0, "SUBSTRATE_EVENT_EID", wafer_eid);
                writer.Write(part_instance_in_eid, 0, "PART_X", EOT.XCoord[site]);
                writer.Write(part_instance_in_eid, 0, "PART_Y", EOT.YCoord[site]);
            }
            // PART_RESULT_EVENT: EVENT_INDEX_TIME - Unison does not have this number and datalog runs along with index time
            // PART_INSTANCE_OUT: ECID - Export to user
            // PART_RESULT_EVENT: ECID - Export to user
            // PART_INSTANCE_OUT: PART_INSTANCE_IN_EID - Do not have this information available. Requires incremental operation.
        }
    }
}

void ProgramResetRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    UTL::RITWriterBase &writer = GetRITWriter(format);
    ExecPartResults(writer);
    writer.FlushDatabase();
    std::string topic = GetCachedString("LOT_TOPIC");
    for (int ii = 0; ii < 2; ++ii) {
        size_t loc = topic.find("_touchdown_");
        if (loc != std::string::npos)
            topic.replace(loc, sizeof("_touchdown_") - 1, std::to_string(GetTouchdownNumber()));
    }
    writer.FlushStream(topic);
}

// ***************************************************************************** 
// Summary

SummaryRITdbData::
SummaryRITdbData(UnisonRITdb &parent, const DatalogSummaryInfo *sdata) : 
    UnisonRITdbData(DatalogMethod::Summary, parent),
    IsFinalSummary(sdata != NULL ? !sdata -> GetPartialSummary() : false),
    FileClosingAfterSummary(sdata != NULL ? sdata -> GetFileClosingAfterSummary() : false),
    Valid(false),
    LotInfo(),
    UseCase("datalog.unit"),
    Passes(),
    Fails()
{
    BinInfoArrayStruct BinInfo;
    Valid = (FileClosingAfterSummary) ? RunTime.GetBinInfo(BinInfo, Passes, Fails) : false;
    if (Valid) {
        static const char *LotInfoNames[] = { 
            "LotDescription", "ExecDescription", "UserText", "WaferID"
        };
        for (int ii = 0; ii < sizeof(LotInfoNames)/sizeof(LotInfoNames[0]); ++ii)
            LotInfo[LotInfoNames[ii]] = TestProg.GetLotInfo(LotInfoNames[ii]);
        StringS WaferID = LotInfo["WaferID"];
        WaferMap wmap = TestProg.GetActiveWaferMap();
        if (wmap.Valid()) {
            StringS substrate_type = wmap.GetSubstrateType();
            if ((substrate_type == "Strip") || (substrate_type == "Tray"))
                UseCase = "datalog.strip";
            else
                UseCase = "datalog.wafer";
        }
    }
}

SummaryRITdbData::
~SummaryRITdbData()
{
}

const char *SummaryRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::Summary);
}

void SummaryRITdbData::
ExecRUN_INFO(int64_t eid, UTL::RITWriterBase &writer)
{
    writer.WriteUTCTime(eid, 0, "RUN_END_DTTM_UTC", GetDatalogTime());
    writer.WriteLocalTime(eid, 0, "RUN_END_DTTM", GetDatalogTime());
    writer.Write(eid, 0, "MIN_PART", std::to_string(GetMinSerialNumber()));
    writer.Write(eid, 0, "MAX_PART", std::to_string(GetMaxSerialNumber()));
    int total = Passes.FinalCount + Fails.FinalCount;
   	writer.Write(eid, 0, "PART_COUNT", total);
    double yield = (total > 0) ? (double(Passes.FinalCount) / double(total)) * 100.0 : 0.0;
    writer.Write(eid, 0, "YIELD", std::to_string(yield));
    writer.Write(eid, 0, "USECASE", UseCase);
    writer.Write(eid, GetNextCommentIndex(), "COMMENT", LotInfo["UserText"]);
    writer.Write(eid, GetNextCommentIndex(), "COMMENT", LotInfo["ExecDescription"]);
    writer.Write(eid, GetNextCommentIndex(), "COMMENT", LotInfo["LotDescription"]);
}

void SummaryRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    if (FileClosingAfterSummary) {
        UTL::RITWriterBase &writer = GetRITWriter(format);
        RITWriterBase::EntityID run_info_eid = writer.GetEntityID("RUN_INFO");
        if (run_info_eid.IsNew() == false) {   // Indicates StartOfLot entries were made
            ExecRUN_INFO(run_info_eid, writer);
            writer.FlushDatabase();
            std::string topic = GetCachedString("LOT_TOPIC");
            for (int ii = 0; ii < 2; ++ii) {
                size_t loc = topic.find("_touchdown_");
                if (loc != std::string::npos)
                    topic.replace(loc, sizeof("_touchdown_") - 1, "final");
            }
            writer.FlushStream(topic);
            writer.ClearEntityIDMemory();    // Get ready for next Lot
        }
        SetSummaryNeeded(false);
    }
}

// ***************************************************************************** 
// StartOfWafer

StartOfWaferRITdbData::
StartOfWaferRITdbData(UnisonRITdb &parent, const DatalogBaseUserData *) : 
    UnisonRITdbData(DatalogMethod::StartOfWafer, parent),
    Valid(false),
    WMap(TestProg.GetActiveWaferMap()),
    SubstrateType(),
    WaferID(TestProg.GetLotInfo("WaferID"))
{
    Valid = (WMap.Valid() && (WaferID.Length() > 0));
}

StartOfWaferRITdbData::
~StartOfWaferRITdbData()
{
}

const char *StartOfWaferRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::StartOfWafer);
}

void StartOfWaferRITdbData::
ExecSUBSTRATE_INFO(UTL::RITWriterBase &writer)
{
    RITWriterBase::EntityID sub_info_eid = writer.GetEntityID("SUBSTRATE_INFO");
    if (sub_info_eid.IsNew()) {
        writer.Write(sub_info_eid, 0, "ENTITY_TYPE", "SUBSTRATE_INFO");
        writer.Write(sub_info_eid, 0, "SUBSTRATE_INFO_ID", std::to_string(1));
        StringS substrate_type = WMap.GetSubstrateType();
        bool is_strip = substrate_type != "Wafer" ? true : false;
        writer.Write(sub_info_eid, 0, "SUBSTRATE_TYPE", is_strip ? "strip" : "wafer");
        FloatS w_size = WMap.GetWaferSize();
        StringS size_units = UTL_VOID;
        if ((w_size != UTL_VOID) && (is_strip == false)) {
            int wsize = (int)w_size;
            if (wsize > 0) {
                writer.Write(sub_info_eid, 0, "WAFER_SIZE", (int)w_size);
                if (is_strip == false)
                    size_units = w_size.GetUnits();
            }
        }
        if (size_units.Length() != 0) {
            if (size_units == "Inch")
                size_units = "in";
            else if (size_units == "uMeter")
                size_units = "mm";
            writer.Write(sub_info_eid, 0, "SUBSTRATE_UNITS", size_units);
        }
        WaferDirectionS inc_x = WMap.GetXDirection();
        WaferDirectionS inc_y = WMap.GetYDirection();
        if ((inc_y == WAFER_DIR_TOP) && (inc_x == WAFER_DIR_LEFT))
            writer.Write(sub_info_eid, 0, "AXIS_DIRECTION", "UpLeft");
        else if ((inc_y == WAFER_DIR_BOTTOM) && (inc_x == WAFER_DIR_RIGHT))
            writer.Write(sub_info_eid, 0, "AXIS_DIRECTION", "DownRight");
        else if ((inc_y == WAFER_DIR_BOTTOM) && (inc_x == WAFER_DIR_LEFT))
            writer.Write(sub_info_eid, 0, "AXIS_DIRECTION", "DownLeft");
        else
            writer.Write(sub_info_eid, 0, "AXIS_DIRECTION", "UpRight");
        writer.Write(sub_info_eid, 0, "ORIGIN_LOCATION", WMap.GetOriginLocation());
        WaferDirectionS w_orient = WMap.GetOrientation();
        if (w_orient != UTL_VOID) {
            int deg = 0;
            switch(w_orient) {
                case WAFER_DIR_BOTTOM:
                    deg = 0;
                    break;
                case WAFER_DIR_LEFT:
                    deg = 90;
                    break;
                case WAFER_DIR_TOP:
                    deg = 180;
                    break;
                case WAFER_DIR_RIGHT:
                    deg = 270;
                    break;
                default:
                    break;
            }
            if (deg >= 0)
                writer.Write(sub_info_eid, 0, "SUBSTRATE_ORIENTATION", deg);
        }
        IntS first_x = WMap.GetFirstDieXCoord();
        if (first_x != UTL_VOID)
            writer.Write(sub_info_eid, 0, "REFERENCE_DEVICE_X", first_x);
        IntS first_y = WMap.GetFirstDieYCoord();
        if (first_y != UTL_VOID)
            writer.Write(sub_info_eid, 0, "REFERENCE_DEVICE_Y", first_y);
        int64_t part_info_eid = writer.GetEntityID("PART_INFO");
        if (part_info_eid > 0) {
            const UnsignedS num_x_die = WMap.GetNumberDieX();
            if (num_x_die.Valid() && (num_x_die > 0))
                writer.Write(part_info_eid, 0, "DIMENSION_X", num_x_die);
            const UnsignedS num_y_die = WMap.GetNumberDieY();
            if (num_y_die.Valid() && (num_y_die > 0))
                writer.Write(part_info_eid, 0, "DIMENSION_Y", num_y_die);
            StringS units;
            FloatS w_height = WMap.GetDieHeight();
            if ((w_height != UTL_VOID) && (w_height > 0.0))
                if (units.Length() == 0)
                    units = w_height.GetUnits();
            FloatS w_width = WMap.GetDieWidth();
            if ((w_width != UTL_VOID) && (w_width > 0.0))
                if (units.Length() == 0)
                    units = w_width.GetUnits();
            double unit_multiplier = 1.0;
            if (units.Length() > 0) {
                if (units == "Inch")
                    unit_multiplier = 25.4;   // Number of mm per inch
                writer.Write(part_info_eid, 0, "PART_UNITS", "mm");
            }
            if ((w_height != UTL_VOID) && (w_height > 0.0))
                writer.Write(part_info_eid, 0, "PART_SIZE_Y", w_height * unit_multiplier);
            if ((w_width != UTL_VOID) && (w_width > 0.0))
                writer.Write(part_info_eid, 0, "PART_SIZE_X", w_width * unit_multiplier);
            writer.Write(part_info_eid, 0, "PARENT_INFO_EID", sub_info_eid);
        }
        // SUBSTRATE_SIZE_X - No Unison information for strip or tray physical size at this time
        // SUBSTRATE_SIZE_Y - No Unison information for strip or tray physical size at this time
        // SUBSTRATE_SIDE - No Unison information for this parameter
        // REF_DEVICE_POS_X - No Unison information for this parameter
        // REF_DEVICE_POS_Y - No Unison information for this parameter
    }
    RITWriterBase::EntityID eid = writer.GetEntityID("SUBSTRATE_EVENT", -1, true);
    if (eid.IsNew()) {
        ReportStartOfWafer();
        SetCachedString("StartOfWafer", "Valid");
        writer.Write(eid, 0, "ENTITY_TYPE", "SUBSTRATE_EVENT");
        writer.WriteUTCTime(eid, 0, "SUBSTRATE_START_DTTM_UTC", GetDatalogTime());
        writer.WriteLocalTime(eid, 0, "SUBSTRATE_START_DTTM", GetDatalogTime());
        std::string sub_marker = static_cast<const char *>(WaferID);
        sub_marker += "_";
        sub_marker += writer.GetUTCTime(GetDatalogTime());
        writer.Write(eid, 0, "SUBSTRATE_START_MARKER", sub_marker);
        writer.Write(eid, 0, "SUBSTRATE_INFO_EID", sub_info_eid);
        writer.Write(eid, 0, "SUBSTRATE_ID", WaferID);
        writer.Write(eid, 0, "SUBSTRATE_NUMBER", GetSubstrateNumber());
        // CARRIER_TYPE - No Unison information for this parameter
        // CARRIER_ID - No Unison information for this parameter
        // SLOT_NUMBER - No Unison information for this parameter
        // SUBSTATE_STATUS - No Unison information for this parameter
        // WAFER_MASK_ID - No Unison information for this parameter
        // SUBSTATE_USER_DESC - No Unison information for this parameter
        // SUBSTATE_EXEC_DESC - No Unison information for this parameter
    }
}

void StartOfWaferRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    if (Valid) {
        UTL::RITWriterBase &writer = GetRITWriter(format);
        ExecSUBSTRATE_INFO(writer);
    }
}

// ***************************************************************************** 
// EndOfWafer

EndOfWaferRITdbData::
EndOfWaferRITdbData(UnisonRITdb &parent, const DatalogBaseUserData *) : 
    UnisonRITdbData(DatalogMethod::EndOfWafer, parent)
{
}

EndOfWaferRITdbData::
~EndOfWaferRITdbData()
{
}

const char *EndOfWaferRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::EndOfWafer);
}

void EndOfWaferRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    if (GetCachedString("StartOfWafer").size() > 0) {
        UTL::RITWriterBase &writer = GetRITWriter(format);
        int64_t eid = writer.GetEntityID("SUBSTRATE_EVENT");
	writer.WriteUTCTime(eid, 0, "SUBSTRATE_STOP_DTTM_UTC", GetDatalogTime());
	writer.WriteLocalTime(eid, 0, "SUBSTRATE_STOP_DTTM", GetDatalogTime());
    }
    SetCachedString("StartOfWafer", "");
}

// ***************************************************************************** 
// StartOfLot

StartOfLotRITdbData::
StartOfLotRITdbData(UnisonRITdb &parent, const DatalogBaseUserData *) : 
    UnisonRITdbData(DatalogMethod::StartOfLot, parent),
    SitesLoaded(LoadedSites),
    TesterType(SYS.GetTestHeadType()),
    ProgLoadTime(TestProg.GetProgramLoadTime()),
    Limits(TestProg.GetActiveLimitTable()),
    LotType(RunTime.GetCurrentExecutionMode()),
    LotInfo()
{
    static const char *LotInfoNames[] = { 
        "TestTemp", "TestSpecName", "TestSpecRev", "ROMCode", "AuxDataFile", "ProtectionCode", "DateCode", "TestSetup", "DeviceName", 
        "TesterName", "TestMode", "LotID", "SubLotID", "ProgramName", "FileNameRev", "TestFacility", "TestFloor",
        "SystemName", "TargetName", "PHID", "HandlerType", "CardID", "CardType", "ActiveLoadBoard", "DIBType", "IFCableID", 
        "IFCableType", "LaserID", "LaserType", "ContactorID", "ContactorType", "ActiveFlow", "TestPhase"
    };
    for (int ii = 0; ii < sizeof(LotInfoNames)/sizeof(LotInfoNames[0]); ++ii)
        LotInfo[LotInfoNames[ii]] = TestProg.GetLotInfo(LotInfoNames[ii]);
    if (GetSummaryNeeded() == false)
        ResetLotData(SitesLoaded);  // Resets any of the base class variables due to start of a new lot
    SetSummaryNeeded(true);
}

StartOfLotRITdbData::
~StartOfLotRITdbData()
{
}

const char *StartOfLotRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::StartOfLot);
}

void StartOfLotRITdbData::
GenerateMarkers(UTL::RITWriterBase &writer)
{
    std::string tester_name = (const char *)LotInfo["TesterName"];
    std::string cell_name;
    StringS user_CELL_ID = DatalogBaseUserData::GetCellIdentityField("CELL_ID");
    if (user_CELL_ID.Length() > 0)
        cell_name = (const char *)user_CELL_ID;
    else {
        cell_name = tester_name;
        if (LotInfo["TestFacility"].Length() > 0) {
            cell_name += "_";
            cell_name += (const char *)LotInfo["TestFacility"];
        }
        if (LotInfo["TestFloor"].Length() > 0) {
            cell_name += "_";
            cell_name += (const char *)LotInfo["TestFloor"];
        }
    }
    SetCachedString("CELL_ID", cell_name.c_str());
    StringS user_CELL_NAME = DatalogBaseUserData::GetCellIdentityField("CELL_NAME");
    if (user_CELL_NAME.Length() > 0)
        SetCachedString("CELL_NAME", user_CELL_NAME);
    else
        SetCachedString("CELL_NAME", cell_name.c_str());
    std::string load_time_marker = cell_name;
    load_time_marker += "_";
    load_time_marker += writer.GetUTCTime(GetProgramLoadTime());
    SetCachedString("PGM_LOAD_MARKER", load_time_marker.c_str());
    std::string lot_time_marker = cell_name;
    std::string lot_time = writer.GetUTCTime(GetDatalogTime());
    lot_time_marker += "_";
    lot_time_marker += lot_time;
    SetCachedString("LOT_START_MARKER", lot_time_marker.c_str());
    std::string run_uuid = writer.GetUuid();
    SetCachedString("RUN_UUID", run_uuid.c_str());
    std::string message_id = run_uuid + ":_touchdown_";
    std::string source_id = tester_name + ":dlog" + std::to_string(GetDatalogSlot());
    std::string lot_name = (const char *)LotInfo["LotID"];
    StringS testmode = LotInfo["TestMode"];
    std::string lot_type = "PROD";
    if (LotType == ILQA_EXECUTION)
        lot_type = "QUAL";
    // The topic is formed as: channel/channel/api/msgID/type/sourceID/Lot/LotType/Touchdown
    //     domain = cell_name
    //     channel = tester_name
    //     api = "datalog"
    //     msdID = message_id
    //     type = "window"
    //     sourceID = tester_name
    //     Lot = lot_name
    //     LotType = QUAL" or "PROD 
    //     Touchdown = "_touchdown_" which will be substituted with real touchdown number or "Final"
    std::string topic = cell_name + "/" + tester_name + "/datalog/" + message_id + "/window/" + source_id + "/" + lot_name + "/" + lot_type + "/_touchdown_";
    SetCachedString("LOT_TOPIC", topic.c_str());
}

void StartOfLotRITdbData::
ExecRUN_INFO(int64_t eid, UTL::RITWriterBase &writer)
{
    writer.Write(eid, 0, "ENTITY_TYPE", "RUN_INFO");
    writer.Write(eid, 0, "SEQUENCE_REFERENCE", "1970-01-01T00:00:00");
    writer.Write(eid, 0, "RUN_UUID", GetCachedString("RUN_UUID"));
    writer.Write(eid, 0, "RUN_GROUP_UUID", GetProgramLoadUUID());
    // RITDB_SOURCE_ID - optional field to describe offline tools such as translators. Not applicable.
    writer.Write(eid, 0, "PGM_LOAD_MARKER", GetCachedString("PGM_LOAD_MARKER"));
    writer.Write(eid, 0, "LOT_START_MARKER", GetCachedString("LOT_START_MARKER"));
    writer.Write(eid, 0, "CELL_ID", GetCachedString("CELL_ID"));
    writer.Write(eid, 0, "CELL_NAME", GetCachedString("CELL_NAME"));
    writer.WriteUTCTime(eid, 0, "RUN_START_DTTM_UTC", GetDatalogTime());
    writer.WriteLocalTime(eid, 0, "RUN_START_DTTM", GetDatalogTime());
    writer.Write(eid, 0, "LOT_ID", LotInfo["LotID"], LotInfo["LotID"]);
    writer.Write(eid, 0, "PRODUCT_ID", LotInfo["DeviceName"]);
    writer.Write(eid, 0, "JOB_NAME", LotInfo["ProgramName"]);
    writer.Write(eid, 0, "JOB_VERSION", LotInfo["FileNameRev"]);
    if (LotInfo["TestFacility"].Valid() > 0)
        writer.Write(eid, 0, "TEST_FACILITY_ID", LotInfo["TestFacility"]);
    else
        writer.Write(eid, 0, "TEST_FACILITY_ID", DatalogBaseUserData::GetCellIdentityField("FACILITY_ID"));
    if (LotInfo["TestFloor"].Valid() > 0)
        writer.Write(eid, 0, "TEST_FLOOR_ID", LotInfo["TestFloor"]);
    else
        writer.Write(eid, 0, "TEST_FLOOR_ID", DatalogBaseUserData::GetCellIdentityField("FLOOR_ID"));
    // RETEST_CODE - RITdb rule: Only from STDF translation.
    StringS testmode = LotInfo["TestMode"];
    if ((testmode.Length() == 0) || (testmode[0] == ' '))
        testmode = (LotType == ILQA_EXECUTION ? "Q" : "P");
    writer.Write(eid, 0, "TEST_PASS_NAME", testmode);
}

void StartOfLotRITdbData::
ExecFILE_INFO(UTL::RITWriterBase &writer)
{
    int64_t eid = writer.GetEntityID("FILE_INFO");
    writer.Write(eid, 0, "ENTITY_TYPE", "FILE_INFO");
    writer.Write(eid, 0, "FILE_UUID", writer.GetUuid());
    writer.Write(eid, 0, "IS_TRANSLATED", "FALSE");
    writer.Write(eid, 0, "RITDB_GENERATOR_NAME", "Unison_UnisonRITdb");
    writer.Write(eid, 0, "RITDB_GENERATOR_VERSION", LotInfo["TargetName"]);
    writer.Write(eid, 0, "RITDB_VERSION", "P008");
    // CUSTOM_PREFIX - Not applicable to Unison
    // CUSTOM_RITDB_SPEC - Not applicable to Unison
    // CUSTOM_RITDB_VERSION - Not applicable to Unison
    // SOURCE_FILE - Translator specific field
    // SOURCE_FILE_TYPE - Translator specific field
    // SOURCE_GENERATOR_NAME - Translator specific field
    // SOURCE_GENERATOR_VERSION - Translator specific field
}

static time_t GetRawTime(const StringS &utc_string)
{
    struct tm tmval {};
    if (strptime((const char *)utc_string, "%c", &tmval) != NULL)
        return mktime(&tmval);
    return time_t(-1);
}

void StartOfLotRITdbData::
ExecPROGRAM_CELL_CONFIGURATION(UTL::RITWriterBase &writer)
{
    int64_t eid = writer.GetEntityID("PROGRAM_CELL_CONFIGURATION");
    writer.Write(eid, 0, "ENTITY_TYPE", "PROGRAM_CELL_CONFIGURATION");
    writer.Write(eid, 0, "JOB_NAME", LotInfo["ProgramName"]);
    writer.Write(eid, 0, "JOB_VERSION", LotInfo["ProgramName"]);
    writer.Write(eid, 0, "TEST_TEMPERATURE", LotInfo["TestTemp"]);
    writer.Write(eid, 0, "TEST_SPECIFICATION_NAME", LotInfo["TestSpecName"]);
    writer.Write(eid, 0, "TEST_SPECIFICATION_VERSION", LotInfo["TestSpecRev"]);
    time_t prog_load_raw = GetProgramLoadTime();
    if (prog_load_raw > 0) {
        writer.WriteUTCTime(eid, 0, "JOB_SETUP_DTTM_UTC", prog_load_raw);
        writer.WriteLocalTime(eid, 0, "JOB_SETUP_DTTM", prog_load_raw);
    }
    writer.Write(eid, 0, "ROM_CODE", LotInfo["ROMCode"]);
    writer.Write(eid, 0, "SETUP_ID", LotInfo["TestSetup"]);
    writer.Write(eid, 0, "DATA_PROTECTION_CODE", LotInfo["ProtectionCode"]);
    writer.Write(eid, 1, "AUXILARY_FILE", LotInfo["AuxDataFile"]);
    writer.Write(eid, 1, "CELL_INVENTORY_EID", writer.GetEntityID("TESTER_CELL_INVENTORY"));
    writer.Write(eid, 1, "CELL_SW_NAME", "Unison");
    writer.Write(eid, 1, "CELL_SW_TYPE", "CORE");
    writer.Write(eid, 1, "CELL_SW_VERSION", LotInfo["TargetName"]);
    writer.Write(eid, 1, "CELL_SW_STATUS", "ACTIVE");
    writer.Write(eid, 0, "SITE_COUNT", SitesLoaded.GetNumSites());
}

void StartOfLotRITdbData::
ExecCELL_INVENTORY(UTL::RITWriterBase &writer)
{
    // EQUIPMENTLOG_UUID - UUID of current equipment log file which has not been added to our design yet.
    int64_t tester_eid = writer.GetEntityID("TESTER_CELL_INVENTORY");
    writer.Write(tester_eid, 0, "ENTITY_TYPE", "CELL_INVENTORY");
    writer.Write(tester_eid, 0, "CELL_INVENTORY_CLASS", "TESTER");
    writer.Write(tester_eid, 0, "CELL_INVENTORY_HOSTNAME", LotInfo["TesterName"]);
    writer.Write(tester_eid, 0, "CELL_INVENTORY_TYPE", TesterType);
    const std::string cellid_str = GetCachedString("CELL_ID");
    writer.Write(tester_eid, 0, "CELL_INVENTORY_ID", cellid_str);
    writer.Write(tester_eid, 0, "CELL_INVENTORY_DESC", "Test Cell Tester");
    writer.Write(tester_eid, 0, "SITE_GROUP", 1);
    // CELL_INVENTORY_CONFIGURATION - Not sure what to put into this optional field based off specification description
    // CELL_INVENTORY_DESC - Not sure what to put into this optional field based off specification description
    StringS testmode = LotInfo["TestMode"];
    if ((testmode.Length() == 0) || (testmode[0] == ' '))
        testmode = (RunTime.GetCurrentExecutionMode() == ILQA_EXECUTION ? "Q" : "P");
    writer.Write(tester_eid, 0, "CELL_INVENTORY_MODE_CODE", testmode);
    writer.Write(tester_eid, 1, "CELL_SW_CLASS", "TESTER_EXEC");
    writer.Write(tester_eid, 1, "CELL_SW_NAME", "Unison");
    writer.Write(tester_eid, 1, "CELL_SW_TYPE", "CORE");
    writer.Write(tester_eid, 1, "CELL_SW_VERSION", LotInfo["TargetName"]);
    typedef std::tuple<std::string, std::string, std::string, std::string> inventory_type;
    static std::vector<inventory_type> inventory_items {
        inventory_type { "HANDLER", "PHID", "HandlerType", "Installed Robot" },
        inventory_type { "LOADBOARD", "CardID", "CardType", "Installed ProbeCard" },
        inventory_type { "LOADBOARD", "LoadBoardID", "LoadBoardType", "Installed DUTBoard" },
        inventory_type { "DIB", "ActiveLoadBoard", "DIBType", "Installed DIB" },
        inventory_type { "CABLE", "IFCableID", "IFCableType", "Installed IFCable" },
        inventory_type { "LASER", "LaserID", "LaserType", "Installed Lasar" },
        inventory_type { "SOCKET", "ContactorID", "ContactorType", "Installed Contactor" },
    };
    for (auto iter = inventory_items.begin(); iter != inventory_items.end(); ++iter) {
        const std::string &item = std::get<1>(*iter);
        if ((item.size() > 0) && (LotInfo[item].Length() > 0)) {
            const std::string &name = std::get<0>(*iter);
            const std::string &type = std::get<2>(*iter);
            const std::string &desc = std::get<3>(*iter);
            int64_t eid = writer.GetEntityID(name.c_str());
            writer.Write(eid, 0, "ENTITY_TYPE", "CELL_INVENTORY");
            writer.Write(eid, 0, "CELL_INVENTORY_CLASS", name);
            writer.Write(eid, 0, "CELL_INVENTORY_TYPE", LotInfo[type]);
            writer.Write(eid, 0, "CELL_INVENTORY_ID", LotInfo[item]);
            writer.Write(eid, 0, "CELL_INVENTORY_DESC", desc);
            writer.Write(eid, 0, "SITE_GROUP", 1);
        }
    }
}

void StartOfLotRITdbData::
ExecSITE_INFO(UTL::RITWriterBase &writer)
{
    int64_t tester_eid = writer.GetEntityID("TESTER_CELL_INVENTORY");
    for (SiteIter s1 = SitesLoaded.Begin(); !s1.End(); ++s1) {
        SITE site = *s1;
        RITWriterBase::EntityID site_eid = writer.GetEntityID("SITE_INFO", site);
        if (site_eid.IsNew()) {
            writer.Write(site_eid, 0, "ENTITY_TYPE", "SITE_INFO");
            writer.Write(site_eid, 0, "SITE_ID", "SITE_" + std::to_string(site));
            writer.Write(site_eid, 0, "PHYSICAL_SITE_NUMBER", site);
            writer.Write(site_eid, 0, "ACTIVE_SITE", "T");
            writer.Write(site_eid, 0, "SITE_GROUP", 1);
        }
    }
}

void StartOfLotRITdbData::
ExecPIN_INFO(UTL::RITWriterBase &writer)
{
    // Generate PIN_CLASS structures for each PinType
    int num_pins = DLPinCache.GetNumPins();
    int pi = 0;
    for (pi = 0; pi < num_pins; ++pi) {
        int pin_id = DLPinCache.GetPinIdentifier(pi);
        if (pin_id >= 0) {
            StringS pin_type_name = DLPinCache.GetPinPinType(pin_id);
            if (pin_type_name.Length() > 0) {
                RITWriterBase::EntityID pt_eid = writer.GetEntityID((const char *)pin_type_name, -1);
                if (pt_eid.IsNew()) {
                    writer.Write(pt_eid, 0, "ENTITY_TYPE", "PIN_CLASS");
                    writer.Write(pt_eid, 0, "PIN_CLASS_ID", std::string("PinType_") + std::to_string(DLPinCache.GetPinTypeIdentifier(pin_type_name)));
                    writer.Write(pt_eid, 0, "PIN_CLASS_NAME", pin_type_name);
                    writer.Write(pt_eid, 0, "PIN_TYPE", DLPinCache.GetPinTypeType(pin_type_name));
                }
            }
        }
    }
    for (pi = 0; pi < num_pins; ++pi) {
        int pin_id = DLPinCache.GetPinIdentifier(pi);
        if (pin_id >= 0) {
            StringS pin_name = DLPinCache.GetPinName(pin_id);
            if (pin_name.Length() > 0) {
                RITWriterBase::EntityID pg_eid = writer.GetEntityID((const char *)pin_name, -1);
                if (pg_eid.IsNew()) {
                    StringS ppid = DLPinCache.GetPinPPId(pin_id);
                    StringS pt_name = DLPinCache.GetPinPinType(pin_id);
                    std::map<int, int64_t> pin_eids;
                    int64_t pt_eid = pt_name.Length() > 0 ? writer.GetEntityID((const char *)pt_name, -1) : 0;
                    for (SiteIter s1 = SitesLoaded.Begin(); !s1.End(); ++s1) {
                        // Generate PIN_INFO structures for each Pin, each site
                        StringS ch_name = DLPinCache.GetPinChannelName(pin_id, *s1);
                        if (ch_name.Length()) {
                            int site = *s1;
                            int64_t eid = writer.GetEntityID((const char *)pin_name, site);
                            pin_eids[site] = eid;
                            writer.Write(eid, 0, "ENTITY_TYPE", "PIN_INFO");
                            writer.Write(eid, 0, "PIN_ID", pin_name);    // STDF uses PinName for Physical Name
                            writer.Write(eid, 0, "LOGICAL_NAME", ppid);
                            writer.Write(eid, 0, "CHANNEL_NAME", DLPinCache.GetPinChannelName(pin_id, *s1));
                            writer.Write(eid, 0, "SITE_INFO_EID", writer.GetEntityID("SITE_INFO", site));
                        }
                    }
                    AddPinInfoEIDs(pin_id, pin_eids);
                    // Generate PIN_GROUP structure representing Pin
                    writer.Write(pg_eid, 0, "ENTITY_TYPE", "PIN_GROUP");
                    writer.Write(pg_eid, 0, "GROUP_ID", pin_name);
                    writer.Write(pg_eid, 0, "GROUP_NAME", pin_name);
                    if (pt_eid > 0)
                        writer.Write(pg_eid, 0, "PIN_CLASS_EID", pt_eid);
                    int index = 1;
                    for (auto it3 = pin_eids.begin(); it3 != pin_eids.end(); ++it3)
                        writer.Write(pg_eid, index++, "PIN_INFO_EID", it3 -> second);
                }
            }
        }
    }
}

void StartOfLotRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    RITWriterBase &writer = GetRITWriter(format);
    RITWriterBase::EntityID run_info_eid = writer.GetEntityID("RUN_INFO");
    if (run_info_eid.IsNew()) {
        UpdateProgramLoadTime(GetRawTime(ProgLoadTime), writer);   // Must be first
        GenerateMarkers(writer);                                   // Must be second
        ExecRUN_INFO(run_info_eid, writer);
        ExecCELL_INVENTORY(writer);
        ExecFILE_INFO(writer);
        ExecPROGRAM_CELL_CONFIGURATION(writer);
        int64_t part_info_eid = writer.GetEntityID("PART_INFO");
        writer.Write(part_info_eid, 0, "ENTITY_TYPE", "PART_INFO");
        writer.Write(part_info_eid, 0, "PART_TYPE", TestProg.GetLotInfo("DeviceName"));
        writer.Write(part_info_eid, 0, "PRODUCT_ID", TestProg.GetLotInfo("DeviceName"));
        int64_t result_limit_eid = writer.GetEntityID("RESULT_LIMIT_SET");
        writer.Write(result_limit_eid, 0, "ENTITY_TYPE", "RESULT_LIMIT_SET");
        if (Limits.GetName().Length() > 0)
            writer.Write(result_limit_eid, 0, "LIMIT_SET_NAME", Limits.GetName());
        writer.Write(result_limit_eid, 0, "LIMIT_SET_TYPE", LotType == ILQA_EXECUTION ? "QUAL" : "PROD");
        StringS test_phase = LotInfo["TestPhase"];
        int64_t result_cond_eid = writer.GetEntityID("PIN_RESULT_COND_INFO");
        writer.Write(result_cond_eid, 0, "ENTITY_TYPE", "RESULT_COND_INFO");
        writer.Write(result_cond_eid, 0, "CONDITION_RESOURCE", "DEVICE");
        writer.Write(result_cond_eid, 0, "CONDITION_DATA_TYPE", "EID");
        writer.Write(result_cond_eid, 0, "CONDITION_NAME", "PIN");
        writer.Write(result_cond_eid, 0, "CONDITION_ID", "PIN");
        writer.Write(result_cond_eid, 0, "CONDITION_LABEL", "PIN");
        writer.Write(result_cond_eid, 0, "CONDITION_TYPE", "PIN");
        if (test_phase.Length() > 0) {
            int64_t mfg_eid = writer.GetEntityID("MFG_PROCESS_INFO");
            writer.Write(mfg_eid, 0, "ENTITY_TYPE", "MFG_PROCESS_INFO");
            // MES_STAGE_ID - This will have to come from the user
            writer.Write(mfg_eid, 0, "MES_STEP_ID", test_phase);
        }
        ExecSITE_INFO(writer);
        ExecPIN_INFO(writer);
    }
}

// ***************************************************************************** 
// ParametricTest

ParametricRITdbData::
ParametricRITdbData(UnisonRITdb &parent, const DatalogParametric *pdata) : 
    UnisonRITdbData(DatalogMethod::ParametricTest, parent),
    LTable(TestProg.GetActiveLimitTable()),
    PData(*pdata),
    GroupId(DLPinCache.GetPinGroupIdentifier(pdata -> GetPins()))
{
    SetSummaryNeeded(true);
}

ParametricRITdbData::
~ParametricRITdbData()
{
}

const char *ParametricRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::ParametricTest);
}

int64_t ParametricRITdbData::
ExecRESULT_INFO(UTL::RITWriterBase &writer, SITE site, SV_TYPE type, const std::string &ls_name)
{
    int test_num = PData.GetTestID();
    RITWriterBase::EntityID eid = writer.GetEntityID("RESULT_INFO", test_num);
    if (eid.IsNew()) {
        writer.Write(eid, 0, "ENTITY_TYPE", "RESULT_INFO");
        writer.Write(eid, 0, "RESULT_ID", std::to_string(test_num));
        if (ls_name.size() > 0)
            writer.Write(eid, 0, "RESULT_NAME", ls_name);
        else {
            std::stringstream strm;
            strm << "T_" << test_num;
            writer.Write(eid, 0, "RESULT_NAME", strm.str());
        }
        writer.Write(eid, 0, "RESULT_NUMBER", std::to_string(test_num));
        const StringS units = PData.GetUnits();
        StringS si_units, scale_units;
        double scale = 0.0;
        if (GetUnitAutoscaling())
            scale = PData.CalculateUnitScale(units, UTL_VOID, PData.GetBaseSData(DatalogParametric::LowLimit, site), PData.GetBaseSData(DatalogParametric::HighLimit, site), si_units, scale_units);
        else
            scale = PData.CalculateUnitScale(units, UTL_VOID, UTL_VOID, UTL_VOID, si_units, scale_units);
        if (scale != 0.0) {
            writer.Write(eid, 0, "RESULT_UNITS", si_units);
            writer.Write(eid, 0, "RESULT_SCALE", scale);
            writer.Write(eid, 0, "RESULT_LABEL", scale_units);
        }
        else if (si_units.Length() > 0)
            writer.Write(eid, 0, "RESULT_UNITS", si_units);
        StringS test_text = PData.GetComment();
        if (GetAppendPinName()) 
            DatalogData::AppendPinNameToTestText(PData.GetPins(), test_text);
        if (test_text.Length())
            writer.Write(eid, 0, "RESULT_TEXT", test_text);
        writer.Write(eid, 0, "ANALYZABLE", "Y");
        StringS group_name = GetTestBlockName();
        writer.Write(eid, 1, "RESULT_GROUP", group_name);
        writer.Write(eid, 0, "RESULT_DISTRIBUTION_TYPE", "continuous");
        writer.Write(eid, 0, "RESULT_DATA_TYPE", type == SV_FLOAT ? "FLOAT" : "INTEGER");
        writer.Write(eid, 0, "RESULT_ORDER", (double)GetNumTestsExecuted(site));
        if (GroupId >= 0) {
            int64_t pin_condition_eid = writer.GetEntityID("PIN_RESULT_COND_INFO");
            int64_t group_eid = GetPinGroupEID(GroupId);
            if (group_eid < 1)
                group_eid = AddPinGroupEID(GroupId, PData.GetPins(), writer);
            writer.Write(eid, pin_condition_eid, "RESULT_COND_RANGE_VALUE", group_eid);
        }
        // RESULT_RANGE_GROUP - Not applicable on Parametric due to single result per site
        // RESULT_COND_SET_EID - optional and not flushed out yet
        // RESULT_COND_RANGE_INDEX - Not applicable on Parametric due to single result per site
        // RESULT_TRANSFORMATION - For user or adaptive test
        // DYNAMIC_COND - For user or adaptive test
        // ALGO_INFO_EID - For user or adaptive test
        // RESULT_DATA_ENCODING - Not applicable
        // PATTERN_EXEC - Not applicable on Parametric
        // PATTERN_BURST - Not applicable on Parametric
    }
    return eid;
}

void ParametricRITdbData::
ExecR(UTL::RITWriterBase &writer, bool fail_only_mode)
{
    int64_t res_info_eid = 0;
    const TMResultM res = PData.GetResult();
    std::string ls_name;
    const IntS limit_struct_id = PData.GetLimitStructID();
    if ((limit_struct_id >= 0) && LTable.Valid()) {
       LimitStruct ls = LTable.FindLimit(limit_struct_id);
       if (ls.Valid())
           ls_name = (const char *)ls.GetName();
    }
    const Sites &dlog_sites = GetDlogSites();
    for (SiteIter s1 = dlog_sites.Begin(); !s1.End(); ++s1) {
        SITE site = *s1;
        const BasicVar &test_val = PData.GetBaseSData(DatalogParametric::Test, site);
        int64_t part_result_eid = GetCachedEID("PART_RESULT_EVENT", site);
        if ((test_val != UTL_VOID) && (part_result_eid > 0)) {
            SV_TYPE type = PData.GetType();
            const BasicVar &lo_limit = PData.GetBaseSData(DatalogParametric::LowLimit, site);
            const BasicVar &hi_limit = PData.GetBaseSData(DatalogParametric::HighLimit, site);
            if (res_info_eid == 0)
                res_info_eid = ExecRESULT_INFO(writer, site, type, ls_name);
            DatalogLimitPair limits(lo_limit, hi_limit);
            if (LimitNeedsWritten(limits, res_info_eid)) {
                int64_t result_limit_eid = writer.GetEntityID("RESULT_LIMIT_SET");
                switch(type) {
                    case SV_FLOAT:
                        writer.Write(result_limit_eid, res_info_eid, "UL", hi_limit.GetFloatS());
                        writer.Write(result_limit_eid, res_info_eid, "LL", lo_limit.GetFloatS());
                        break;
                    case SV_UINT:
                        writer.Write(result_limit_eid, res_info_eid, "UL", hi_limit.GetUnsignedS());
                        writer.Write(result_limit_eid, res_info_eid, "LL", lo_limit.GetUnsignedS());
                        break;
                    default:
                        writer.Write(result_limit_eid, res_info_eid, "UL", hi_limit.GetIntS());
                        writer.Write(result_limit_eid, res_info_eid, "LL", lo_limit.GetIntS());
                        break;
                }
                writer.Write(result_limit_eid, res_info_eid, "LIMIT_COMPARE_TYPE", ((lo_limit == UTL_VOID) && (hi_limit == UTL_VOID)) ? "N" : "I");
            }
            const char * res_char = (res[site] == TM_PASS) ? "PV" : (res[site] == TM_FAIL) ? "FD" : "XV";
            if ((fail_only_mode == false) || (res[site] == TM_FAIL)) {
                switch(type) {
                    case SV_FLOAT:
                        writer.Write(part_result_eid, res_info_eid, "R", test_val.GetFloatS(), res_char);
                        break;
                    case SV_UINT:
                        writer.Write(part_result_eid, res_info_eid, "R", test_val.GetUnsignedS(), res_char);
                        break;
                    default:
                        writer.Write(part_result_eid, res_info_eid, "R", test_val.GetIntS(), res_char);
                        break;
                }
            }
        }
    }
}

void ParametricRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    UTL::RITWriterBase &writer = GetRITWriter(format);
    IncNumTestsExecuted();
    ExecR(writer, fail_only_mode);
}

// ***************************************************************************** 
// ParametricTestArray

ParametricRITdbDataArray::
ParametricRITdbDataArray(UnisonRITdb &parent, const DatalogParametricArray *pdata) : 
    UnisonRITdbData(DatalogMethod::ParametricTestArray, parent),
    LTable(TestProg.GetActiveLimitTable()),
    PData(*pdata),
    GroupId(DLPinCache.GetPinGroupIdentifier(pdata -> GetPins()))
{
    SetSummaryNeeded(true);
}

ParametricRITdbDataArray::
~ParametricRITdbDataArray()
{
}

const char *ParametricRITdbDataArray::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::ParametricTestArray);
}

int64_t ParametricRITdbDataArray::
ExecRESULT_INFO(UTL::RITWriterBase &writer, SITE site, SV_TYPE type, const std::string &ls_name, int index, int num_values)
{
    int test_num = PData.GetTestID();
    RITWriterBase::EntityID eid = writer.GetEntityID("RESULT_INFO", test_num, index, false);
    if (eid.IsNew()) {
        writer.Write(eid, 0, "ENTITY_TYPE", "RESULT_INFO");
        if (index >= 0) {
            std::stringstream strm;
            strm << test_num << "_" << index;
            writer.Write(eid, 0, "RESULT_ID", strm.str());
        }
        else
            writer.Write(eid, 0, "RESULT_ID", std::to_string(test_num));
        if (ls_name.size() > 0)
            writer.Write(eid, 0, "RESULT_NAME", ls_name);
        else {
            std::stringstream strm;
            strm << "T_" << test_num;
            if (index >= 0)
                strm << "_" << index;
            writer.Write(eid, 0, "RESULT_NAME", strm.str());
        }
        writer.Write(eid, 0, "RESULT_NUMBER", std::to_string(test_num));
        const StringS units = PData.GetUnits();
        StringS si_units, scale_units;
        double scale = 0.0;
        if (GetUnitAutoscaling()) {
            BasicVar low_limit, high_limit;
            PData.StuffSData(low_limit, DatalogParametricArray::LowLimit, index, site);
            PData.StuffSData(high_limit, DatalogParametricArray::HighLimit, index, site);
            scale = PData.CalculateUnitScale(units, UTL_VOID, low_limit, high_limit, si_units, scale_units);
        }
        else
            scale = PData.CalculateUnitScale(units, UTL_VOID, UTL_VOID, UTL_VOID, si_units, scale_units);
        if (scale != 0.0) {
            writer.Write(eid, 0, "RESULT_UNITS", si_units);
            writer.Write(eid, 0, "RESULT_SCALE", scale);
            writer.Write(eid, 0, "RESULT_LABEL", scale_units);
        }
        else if (si_units.Length() > 0)
            writer.Write(eid, 0, "RESULT_UNITS", si_units);
        StringS test_text = PData.GetComment();
        if (GetAppendPinName()) 
            DatalogData::AppendPinNameToTestText(PData.GetPins(), test_text);
        if (test_text.Length())
            writer.Write(eid, 0, "RESULT_TEXT", test_text);
        writer.Write(eid, 0, "ANALYZABLE", "Y");
        writer.Write(eid, 0, "RESULT_DISTRIBUTION_TYPE", "continuous");
        writer.Write(eid, 0, "RESULT_DATA_TYPE", type == SV_FLOAT ? "FLOAT" : "INTEGER");
        StringS group_name = GetTestBlockName();
        writer.Write(eid, 1, "RESULT_GROUP", group_name);
        if (ls_name.size() > 0)
            writer.Write(eid, index + 2, "RESULT_RANGE_GROUP", ls_name);            // Use LimitStruct name first
        else if (PData.GetComment().Length() > 0)
            writer.Write(eid, index + 2, "RESULT_RANGE_GROUP", test_text);          // Use user text second
        writer.Write(eid, 0, "RESULT_ORDER", (double)GetNumTestsExecuted(site));
        int num_values = PData.GetNumValues(DatalogParametricArray::Test);
        if (GroupId >= 0) {
            int64_t pin_condition_eid = writer.GetEntityID("PIN_RESULT_COND_INFO");
            int64_t group_eid = GetPinGroupEID(GroupId);
            if (group_eid < 1)
                group_eid = AddPinGroupEID(GroupId, PData.GetPins(), writer);
            writer.Write(eid, pin_condition_eid, "RESULT_COND_RANGE_VALUE", group_eid);
        }
        if (index >= 0)
            writer.Write(eid, 0, "RESULT_COND_RANGE_INDEX", index);
        // RESULT_COND_SET_EID - optional and not flushed out yet
        // RESULT_UNITS_LABEL - optional and not needed
        // RESULT_TRANSFORMATION - For user or adaptive test
        // DYNAMIC_COND - For user or adaptive test
        // ALGO_INFO_EID - For user or adaptive test
        // RESULT_DATA_ENCODING - Not applicable
        // PATTERN_EXEC - Not applicable on ParametricArray
        // PATTERN_BURST - Not applicable on ParametricArray
    }
    return eid;
}

void ParametricRITdbDataArray::
ExecR(UTL::RITWriterBase &writer, bool fail_only_mode)
{
    SV_TYPE type = PData.GetType();
    const TMResultM1D results = PData.GetResults();
    int num_values = PData.GetNumValues(DatalogParametricArray::Test);
    int num_lo_limit = PData.GetNumValues(DatalogParametricArray::LowLimit);
    int num_hi_limit = PData.GetNumValues(DatalogParametricArray::HighLimit);
    if (num_values > 0) {
        std::vector<int64_t> res_info_eids(num_values, 0); 
        int64_t overall_res_info_eid = 0;
        std::string ls_name;
        const IntS limit_struct_id = PData.GetLimitStructID();
        if ((limit_struct_id >= 0) && LTable.Valid()) {
           LimitStruct ls = LTable.FindLimit(limit_struct_id);
           if (ls.Valid())
               ls_name = (const char *)ls.GetName();
        }
        const Sites &dlog_sites = GetDlogSites();
        for (SiteIter s1 = dlog_sites.Begin(); !s1.End(); ++s1) {
            SITE site = *s1;
            auto & siteResults = results[site];
            int64_t part_result_eid = GetCachedEID("PART_RESULT_EVENT", site);
            if (overall_res_info_eid == 0)
                overall_res_info_eid = ExecRESULT_INFO(writer, site, type, ls_name, -1, num_values);
            TM_RESULT overall_result = TM_NOTEST;
            int index = 0;
            for (index = 0; index < num_values; ++index) {
                if (res_info_eids[index] == 0)
                    res_info_eids[index] = ExecRESULT_INFO(writer, site, type, ls_name, index, num_values);
                if (overall_result != TM_FAIL) {
                    TM_RESULT res = siteResults[index];
                    if (res == TM_FAIL)
                        overall_result = TM_FAIL;
                    else if (res == TM_PASS)
                        overall_result = TM_PASS;
                }
            }
            if (part_result_eid > 0) {
                const char * res_char = (overall_result == TM_PASS ? "PV" : (overall_result == TM_FAIL ? "FV" : "XV"));
                if ((fail_only_mode == false) || (overall_result == TM_FAIL))
                    writer.Write(part_result_eid, overall_res_info_eid, "R", nullptr, res_char);
            }
            for (index = 0; index < num_values; ++index) {
                BasicVar test_val, lo_limit, hi_limit;
                PData.StuffSData(test_val, DatalogParametricArray::Test, index, site);
                if ((part_result_eid > 0) && test_val.Valid()) {
                    if (num_lo_limit > 0)
                        PData.StuffSData(lo_limit, DatalogParametricArray::LowLimit, (index < num_lo_limit) ? index : 0, site);
                    if (num_hi_limit > 0)
                        PData.StuffSData(hi_limit, DatalogParametricArray::HighLimit, (index < num_hi_limit) ? index : 0, site);
                    DatalogLimitPair limits(lo_limit, hi_limit);
                    if (LimitNeedsWritten(limits, res_info_eids[index])) {
                        int64_t result_limit_eid = writer.GetEntityID("RESULT_LIMIT_SET");
                        switch(type) {
                            case SV_FLOAT:
                                writer.Write(result_limit_eid, res_info_eids[index], "UL", hi_limit.GetFloatS());
                                writer.Write(result_limit_eid, res_info_eids[index], "LL", lo_limit.GetFloatS());
                                break;
                            case SV_UINT:
                                writer.Write(result_limit_eid, res_info_eids[index], "UL", hi_limit.GetUnsignedS());
                                writer.Write(result_limit_eid, res_info_eids[index], "LL", lo_limit.GetUnsignedS());
                                break;
                            default:
                                writer.Write(result_limit_eid, res_info_eids[index], "UL", hi_limit.GetIntS());
                                writer.Write(result_limit_eid, res_info_eids[index], "LL", lo_limit.GetIntS());
                                break;
                        }
                        writer.Write(result_limit_eid, res_info_eids[index], "LIMIT_COMPARE_TYPE", ((lo_limit == UTL_VOID) && (hi_limit == UTL_VOID)) ? "N" : "I");
                    }
                    TM_RESULT res = siteResults[index];
                    const char * res_char = (res == TM_PASS ? "PV" : (res == TM_FAIL ? "FV" : "XV"));
                    if ((fail_only_mode == false) || (res == TM_FAIL)) {
                        switch(type) {
                            case SV_FLOAT:
                                writer.Write(part_result_eid, res_info_eids[index], "R", test_val.GetFloatS(), res_char);
                                break;
                            case SV_UINT:
                                writer.Write(part_result_eid, res_info_eids[index], "R", test_val.GetUnsignedS(), res_char);
                                break;
                            default:
                                writer.Write(part_result_eid, res_info_eids[index], "R", test_val.GetIntS(), res_char);
                                break;
                        }
                    }
                }
            }
        }
    }
}

void ParametricRITdbDataArray::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    UTL::RITWriterBase &writer = GetRITWriter(format);
    IncNumTestsExecuted();
    ExecR(writer, fail_only_mode);
}

// ***************************************************************************** 
// FunctionalTest

FunctionalRITdbData::
FunctionalRITdbData(UnisonRITdb &parent, const DatalogFunctional *fdata) : 
    UnisonRITdbData(DatalogMethod::FunctionalTest, parent),
    Valid(false),
    FData(),
    MaxNumFails(0),
    LTable(),
    GroupId(-1),
    PatInfo()
{
    Valid = true;
    FData = *fdata;
    GroupId = DLPinCache.GetPinGroupIdentifier(fdata -> GetPins());
    MaxNumFails = TestProg.GetNumberOfFunctionalFails();
    PatInfo = DIGITAL.GetPatternInfo();
    SetSummaryNeeded(true);
}

FunctionalRITdbData::
~FunctionalRITdbData()
{
}

const char *FunctionalRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::FunctionalTest);
}

int64_t FunctionalRITdbData::
ExecRESULT_INFO(UTL::RITWriterBase &writer, SITE site, const std::string &ls_name)
{
    int test_num = FData.GetTestID();
    RITWriterBase::EntityID eid = writer.GetEntityID("RESULT_INFO", test_num);
    if (eid.IsNew()) {
        writer.Write(eid, 0, "ENTITY_TYPE", "RESULT_INFO");
        writer.Write(eid, 0, "RESULT_ID", std::to_string(test_num));
        if (ls_name.size() > 0)
            writer.Write(eid, 0, "RESULT_NAME", ls_name);
        else {
            std::stringstream strm;
            strm << "T_" << test_num;
            writer.Write(eid, 0, "RESULT_NAME", strm.str());
        }
        writer.Write(eid, 0, "RESULT_NUMBER", std::to_string(test_num));
        StringS test_text = FData.GetComment();
        if (GetAppendPinName()) 
            DatalogData::AppendPinNameToTestText(FData.GetPins(), test_text);
        if (test_text.Length())
            writer.Write(eid, 0, "RESULT_TEXT", test_text);
        writer.Write(eid, 0, "ANALYZABLE", "N");
        StringS group_name = GetTestBlockName();
        writer.Write(eid, 1, "RESULT_GROUP", group_name);
        writer.Write(eid, 0, "RESULT_DISTRIBUTION_TYPE", "discrete");
        writer.Write(eid, 0, "RESULT_DATA_TYPE", "INTEGER");
        writer.Write(eid, 0, "RESULT_ORDER", (double)GetNumTestsExecuted(site));
        if (GroupId >= 0) {
            int64_t pin_condition_eid = writer.GetEntityID("PIN_RESULT_COND_INFO");
            int64_t group_eid = GetPinGroupEID(GroupId);
            if (group_eid < 1)
                group_eid = AddPinGroupEID(GroupId, FData.GetPins(), writer);
            writer.Write(eid, pin_condition_eid, "RESULT_COND_RANGE_VALUE", group_eid);
        }
        writer.Write(eid, 0, "PATTERN_EXEC", PatInfo.Setup.GetName());
        writer.Write(eid, 0, "PATTERN_BURST", PatInfo.BurstName);
        // TEST_RANGE_GROUP - Not applicable on Functional due to single result per site
        // RESULT_COND_SET_EID - optional and not flushed out yet
        // RESULT_LABEL - Only applicable to measurements with scaling
        // RESULT_COND_RANGE_INDEX - Not applicable on Functional due to single result per site
        // RESULT_TRANSFORMATION - For user or adaptive test
        // DYNAMIC_COND - For user or adaptive test
        // ALGO_INFO_EID - For user or adaptive test
        // RESULT_DATA_ENCODING - Not applicable
    }
    return eid;
}

void FunctionalRITdbData::
ExecR(UTL::RITWriterBase &writer, bool fail_only_mode)
{
    if (Valid) {
        int64_t res_info_eid = 0;
        const TMResultM res = FData.GetResult();
        std::string ls_name;
        const IntS limit_struct_id = FData.GetLimitStructID();
        if ((limit_struct_id >= 0) && LTable.Valid()) {
           LimitStruct ls = LTable.FindLimit(limit_struct_id);
           if (ls.Valid())
               ls_name = (const char *)ls.GetName();
        }
        const Sites &dlog_sites = GetDlogSites();
        for (SiteIter s1 = dlog_sites.Begin(); !s1.End(); ++s1) {
            SITE site = *s1;
            int64_t part_result_eid = GetCachedEID("PART_RESULT_EVENT", site);
            TM_RESULT site_result = res[site];
            if ((part_result_eid > 0) && ((fail_only_mode == false) || (site_result == TM_FAIL))) {
                int num_recs = (PatInfo.NumRecords[site] < MaxNumFails) ? (int)PatInfo.NumRecords[site] : (site_result == TM_FAIL) ? (int)MaxNumFails : 1;
                const unsigned *cycle_ptr = NULL, *cycle_end = NULL;
                PatInfo.Count[site].GetPointers(cycle_ptr, cycle_end);
                if ((num_recs > 0) && (cycle_ptr != NULL)) {
                    if (res_info_eid == 0)
                        res_info_eid = ExecRESULT_INFO(writer, site, ls_name);
                    for (int ii = 0; ii < num_recs; ++ii)
                        writer.Write(part_result_eid, res_info_eid, "R", cycle_ptr[ii], (site_result == TM_PASS) ? "PD" : "FD"); 
                }
            }
        }
    }
}

void FunctionalRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    UTL::RITWriterBase &writer = GetRITWriter(format);
    IncNumTestsExecuted();
    ExecR(writer, fail_only_mode);
}

// *****************************************************************************
// Scan Test

ScanRITdbData::
ScanRITdbData(UnisonRITdb &parent, const DatalogFunctional *fdata) : 
    UnisonRITdbData(DatalogMethod::ScanTest, parent),
    Valid(false),
    FData(),
    GroupIds(),
    MaxNumFails(TestProg.GetNumberOfScanFails()),
    LTable(TestProg.GetActiveLimitTable()),
    ScanInfo()
{
    if (GetScanEnable() && DIGITAL.GetScanInfoAvailable()) {
        Valid = true;
        FData = *fdata;
        MaxNumFails = TestProg.GetNumberOfScanFails();
        LTable = TestProg.GetActiveLimitTable();
        ScanInfo = DIGITAL.GetScanInfo();
        int num_pins = ScanInfo.Pins.GetNumPins();
        GroupIds.resize(num_pins);
        for (int ii = 0; ii < num_pins; ++ii)
            GroupIds[ii] = DLPinCache.GetPinGroupIdentifier(ScanInfo.Pins[ii]);
        SetSummaryNeeded(true);
    }
}

ScanRITdbData::
~ScanRITdbData()
{
}

const char *ScanRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::ScanTest);
}

int64_t ScanRITdbData::
ExecRESULT_INFO(UTL::RITWriterBase &writer, SITE site, int pin_index, const std::string &ls_name)
{
    int test_num = FData.GetTestID();
    RITWriterBase::EntityID eid = writer.GetEntityID("RESULT_INFO", test_num, pin_index, false);
    if (eid.IsNew()) {
        writer.Write(eid, 0, "ENTITY_TYPE", "RESULT_INFO");
        writer.Write(eid, 0, "RESULT_ID", std::to_string(test_num));
        if (ls_name.size() > 0)
            writer.Write(eid, 0, "RESULT_NAME", ls_name);
        else {
            std::stringstream strm;
            strm << "T_" << test_num;
            writer.Write(eid, 0, "RESULT_NAME", strm.str());
        }
        writer.Write(eid, 0, "RESULT_NUMBER", std::to_string(test_num));
        StringS test_text = FData.GetComment();
        if (GetAppendPinName()) 
            DatalogData::AppendPinNameToTestText(FData.GetPins(), test_text);
        if (test_text.Length())
            writer.Write(eid, 0, "RESULT_TEXT", test_text);
        writer.Write(eid, 0, "ANALYZABLE", "N");
        StringS group_name = GetTestBlockName();
        writer.Write(eid, 1, "RESULT_GROUP", group_name);
        writer.Write(eid, 0, "RESULT_DISTRIBUTION_TYPE", "discrete");
        writer.Write(eid, 0, "RESULT_DATA_TYPE", "INTEGER");
        writer.Write(eid, 0, "RESULT_ORDER", (double)GetNumTestsExecuted(site));
        if (GroupIds[pin_index] >= 0) {
            int64_t pin_condition_eid = writer.GetEntityID("PIN_RESULT_COND_INFO");
            int64_t group_eid = GetPinGroupEID(GroupIds[pin_index]);
            if (group_eid < 1)
                group_eid = AddPinGroupEID(GroupIds[pin_index], ScanInfo.Pins[pin_index], writer);
            writer.Write(eid, pin_condition_eid, "RESULT_COND_RANGE_VALUE", group_eid);
        }
        writer.Write(eid, 0, "PATTERN_EXEC", ScanInfo.Setup.GetName());
        writer.Write(eid, 0, "PATTERN_BURST", ScanInfo.BurstName);
        // TEST_RANGE_GROUP - Not applicable on Scan due to single result per site
        // RESULT_COND_SET_EID - optional and not flushed out yet
        // RESULT_COND_RANGE_INDEX - Not applicable on Scan due to single result per site
        // RESULT_TRANSFORMATION - For user or adaptive test
        // DYNAMIC_COND - For user or adaptive test
        // ALGO_INFO_EID - For user or adaptive test
        // RESULT_DATA_ENCODING - Not applicable
    }
    return eid;
}

void ScanRITdbData::
ExecR(UTL::RITWriterBase &writer, bool fail_only_mode)
{
    const TMResultM res = FData.GetResult();
    std::string ls_name;
    const IntS limit_struct_id = FData.GetLimitStructID();
    if ((limit_struct_id >= 0) && LTable.Valid()) {
       LimitStruct ls = LTable.FindLimit(limit_struct_id);
       if (ls.Valid())
           ls_name = (const char *)ls.GetName();
    }
    int num_pins = ScanInfo.Pins.GetNumPins();
    std::vector<int64_t> rinfo_eids(num_pins, 0);
    const Sites &dlog_sites = GetDlogSites();
    for (SiteIter s1 = dlog_sites.Begin(); !s1.End(); ++s1) {
        SITE site = *s1;
        int64_t part_result_eid = GetCachedEID("PART_RESULT_EVENT", site);
        int num_cycle_fails = (ScanInfo.NumRecords[site] < MaxNumFails) ? (int)ScanInfo.NumRecords[site] : (int)MaxNumFails;
        if ((part_result_eid > 0) && (num_cycle_fails > 0) && (res[site] == TM_FAIL)) {         // Only report failures
            const unsigned *cycle_ptr = NULL, *cycle_end = NULL;
            const unsigned *pin_ptr = NULL, *pin_end = NULL;
            ScanInfo.FailCount[site].GetPointers(cycle_ptr, cycle_end);
            ScanInfo.FailPin[site].GetPointers(pin_ptr, pin_end);
            if ((cycle_ptr != NULL) && (pin_ptr != NULL)) {
                for (int ii = 0; ii < num_cycle_fails; ++ii) {
                    int pin_index = pin_ptr[ii];
                    if ((pin_index >= 0) && (pin_index < num_pins)) {
                        if (rinfo_eids[pin_index] == 0)
                            rinfo_eids[pin_index] = ExecRESULT_INFO(writer, site, pin_index, ls_name);
                        writer.Write(part_result_eid, rinfo_eids[pin_index], "R", cycle_ptr[ii], "FD");
                    }
                }
            }
        }
    }
}

void ScanRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    if (Valid) {
        UTL::RITWriterBase &writer = GetRITWriter(format);
        IncNumTestsExecuted();
        ExecR(writer, fail_only_mode);
    }
}

// ***************************************************************************** 
// Text

TextRITdbData::
TextRITdbData(UnisonRITdb &parent, const DatalogText *tdata) : 
    UnisonRITdbData(DatalogMethod::Text, parent),
    TData(*tdata)
{
    SetSummaryNeeded(true);
}

TextRITdbData::
~TextRITdbData()
{
}

const char *TextRITdbData::
GetEventName()
{
    return DatalogMethod::GetSystemEventName(DatalogMethod::Text);
}

void TextRITdbData::
Format(const char *format, bool fail_only_mode, std::ostream &output)
{
    if (TData.GetIsDebug() == false) {
        UTL::RITWriterBase &writer = GetRITWriter(format);
        int64_t eid = writer.GetEntityID("RUN_INFO");
        writer.Write(eid, GetNextCommentIndex(), "COMMENT", TData.GetText());
    }
}
