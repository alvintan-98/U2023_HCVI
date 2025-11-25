/****************************************************************************\
* (c) Copyright xxxx-2018, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *  Stdf server and userAPI implementation.
 *  
 *  *** Split out from DatalogMethod.cpp in RITdb project 05/31/2018. ***
 *  
*/

#include "StdfServer.h" // First include to assure can compile standalone

#include "UtlDatalogMethod.h"
#include "STDFv4.h"
#include "DatalogMethod.h"
#include "RunTimeData.hxx"
#include "VarDoubleDispatch.h"
#include "ExternalVarSupport.h"

#include "cosmlib/thread_support/Mutex.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"

#include <boost/date_time/posix_time/posix_time.hpp>

using namespace UTL;
using namespace LTXC;
using namespace LTXC::STDFv4;
using LTXC::Datalog::StdfServer;

// Friend class for access to user STDFV4Stream 
class utl_STDFV4Stream { // utl_STDFV4Stream is a dummy object only needed for access.
    utl_STDFV4Stream() {}
    ~utl_STDFV4Stream() {}
public:
    static LTXC::STDFv4::Record *getRecordPtr(const STDFV4_BaseRecord& rec) {
        return rec.Ptr;
    }
};

namespace {
    const int DL_STDF_MAX_SITE = 256; // SPR 158396
    const int DL_STDF_HEAD_SKIP = 16; // SPR 158396
    const int DL_STDF_SITE_GRP = DL_STDF_MAX_SITE - 1; 

    Cosmos::Mutex mainMu;

    // ***************************************************************************** 
    // lcl_STDFV4Stream class - internal storage class for STDFV4Stream class. Used
    // as interface between Datalog engine and STDFv4 engine.
    class lcl_STDFV4Stream {
    public:
        lcl_STDFV4Stream() : Open(false), FileOpen(false), Enable(false), Locked(false), 
                             FileSetup(false), WaferSetup(false), NeedSummary(false), 
                             Opt(STDFV4Stream::STDFOptimization), DlogWriter(), PMRMap(), 
                             SiteLU(), SIndex(0), PSRDone(), MaxPMRIndex(-1)
        { // Called from main thread at startup
            memset(PartStarted, char(false), sizeof(PartStarted));
        }
        
        ~lcl_STDFV4Stream()
        {
        }

        bool GetOpen() const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            return Open;
        }
        void SetOpen(bool stat)
        { // Called from main thread at startup of each datalog session
            Cosmos::Mutex::Lock lock(mainMu);
            Open = stat;
        }
        bool GetEnable() const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            return Enable;
        }
        void SetEnable(bool stat)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            Enable = stat;
        }
        bool GetLocked() const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            return Locked;
        }
        void SetLocked(bool stat)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            Locked = stat;
        }
        bool GetFileSetup() const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            return FileSetup;
        }
        void SetFileSetup(bool stat)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            FileSetup = stat;
        }
        bool GetWaferSetup() const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            return WaferSetup;
        }
        void SetWaferSetup(bool stat)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            WaferSetup = stat;
        }
        bool GetPartStarted(SITE site) const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            return PartStarted[site];
        }
        void SetPartStarted(SITE site, bool stat)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            PartStarted[site] = stat;
        }
        bool GetNeedSummary() const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            return NeedSummary;
        }
        void SetNeedSummary(bool stat)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            NeedSummary = stat;
        }
        STDFV4Stream::OptimizationLevel GetOpt() const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            return Opt;
        }
        void SetOpt(STDFV4Stream::OptimizationLevel stat)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            Opt = stat;
        }
        void SetDatalogType(LTXC::Datalog::BinaryType type)
        {
            BinaryDatalogType = type;
        }
        LTXC::Datalog::BinaryType GetDatalogType() const
        {
            return BinaryDatalogType;
        }

        void ReportFileOpen(int fd)         // The file was opened by the datalogger
        { // Called from main thread at startup of each datalog session
            Cosmos::Mutex::Lock lock(mainMu);
            DlogWriter.SetStream(fd);
            FileSetup = WaferSetup = NeedSummary = false;
            memset(PartStarted, char(false), sizeof(PartStarted));
            FileOpen = true;
        }
        void ReportFileOpen(std::ostream & strm)
        { // Called from main thread at startup of each datalog session
            Cosmos::Mutex::Lock lock(mainMu);
            DlogWriter.SetStream(strm);
            FileSetup = WaferSetup = NeedSummary = false;
            memset(PartStarted, char(false), sizeof(PartStarted));
            FileOpen = true;
        }
        void ReportFileClose()                      // The file is now being closed by the datalogger
        { // Called from main thread at end of each datalog session
            Cosmos::Mutex::Lock lock(mainMu);
            DlogWriter.ResetStream();
            FileOpen = false;
            PSRDone.clear();
        }
        int Write(const STDFV4_BaseRecord &rec)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            LTXC::STDFv4::Record *Ptr(utl_STDFV4Stream::getRecordPtr(rec));
            if (Open && FileOpen && Enable && (Ptr != NULL)) {
                int ret = DlogWriter.Write(*Ptr);
                DlogWriter.FlushStream();
                return ret;
            }
            return 0;
        }
        void AddPMRIndex(const StringS &physical_name, int index, SITE site)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            int pgid = UTL_GetPgidFromPinM(PinM((const char *)physical_name));
            if (IS_PIN(pgid)) {
                if (pgid >= PMRMap.size())
                    PMRMap.resize(pgid + 1);
                if (PMRMap[pgid].size() == 0) {
                    std::vector<int> sinfo;
                    sinfo.resize(SIndex, -1);
                    PMRMap[pgid] = sinfo;
                }
                if (site < SiteLU.size()) {
                    int sindex = SiteLU[site];
                    if (sindex >= 0) {
                        PMRMap[pgid][sindex] = index;
                        if (index > MaxPMRIndex)
                            MaxPMRIndex = index;
                    }
                }
            }
        }
        int GetPMRIndex(const PinM &pinm, SITE site = NO_SITES) const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            int pgid = UTL_GetPgidFromPinM(pinm); 	// pinm.Valid() is insided UTL_GetPgidFromPinM - this is a highly used routine
            if ((pgid >= 0) && (pgid < PMRMap.size()) && (PMRMap[pgid].size() > 0)) {
                int sindex = ((site >= SITE_1) && (site < SiteLU.size())) ? SiteLU[(int)site] : 0;
                return PMRMap[pgid][sindex];
            }
            return -1;
        }
        int GetMaxPMRIndex() const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            return MaxPMRIndex;
        }
        int GetNumPMRPins() const
        {
            Cosmos::Mutex::Lock lock(mainMu);
            return PMRMap.size();
        }
        void SetLoadedSites(const Sites &sites)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            SiteLU.clear();
            SiteLU.resize(sites.GetLargestSite() + 1, -1);
            SIndex = 0;
            for (SiteIter s1 = sites.Begin(); !s1.End(); ++s1)
                SiteLU[(int)(*s1)] = SIndex++;
        }
        bool IsPSRNeeded(int psr_ref)
        {
            Cosmos::Mutex::Lock lock(mainMu);
            if (PSRDone.find(psr_ref) != PSRDone.end())
                return false;
            PSRDone.insert(psr_ref);
            return true;
        }

        lcl_STDFV4Stream(const lcl_STDFV4Stream&) = delete;
        lcl_STDFV4Stream operator=(const lcl_STDFV4Stream&) = delete;

    private:
        bool Open;                                  // Does the datalog engine have this open for writing?
        bool FileOpen;                              // Does the DlogWriter have a valid file pointer?
        bool Enable;                                // Has a Datalog Method enabled this for use?
        bool Locked;                                // Is this private or can be used by STDFV4Interface?
        bool FileSetup;                             // Has the initial records (AUT, etc.) been written since the file was opened?
        bool WaferSetup;                            // Has the initial Wafer config (WCR) been written?
        bool PartStarted[MAX_SUPPORTED_SITES];      // Has the first MIR been written?
        bool NeedSummary;                           // Has any values (PTR, FTR, etc.) been posted?
        STDFV4Stream::OptimizationLevel Opt;        // How does the Datalog Method want the file optimization done?
        STDFv4::Writer DlogWriter;                  // Internal writer class used to write data to the stream.
        std::vector<std::vector<int> > PMRMap;      // PMR mapping indexed by pin Pgid, contains array per site of PMR indexes
        std::vector<int> SiteLU;                    // SITE to PMRMap index lookup
        int SIndex;                                 // Site index into SiteLU
        std::set<int> PSRDone;                      // Has each specific TSR been written yet for this stream?
        int MaxPMRIndex;                            // Maximum 
        LTXC::Datalog::BinaryType BinaryDatalogType = LTXC::Datalog::BinaryType::UNKNOWN;
    };

    //-----------------------------------------------------------------------------------------
    // StreamTbl manager to provide thread-safe access to individual streams in the table.
    //  Only the table access is controlled.  It is assumed that each stream will only be 
    //  accessed sequentially from a given thread.  A stream can be used by multiple threads, 
    //  both not at the same time.  The Datalog usage model is expected to enforce this so 
    //  the individual streams do not need locked.
    class StreamTbl {
        mutable Cosmos::Mutex _mutex;        
        typedef std::vector<lcl_STDFV4Stream*> MyTbl;
        MyTbl _table;

        StreamTbl() {}
        ~StreamTbl() {}
    public:
        static StreamTbl &get() {
            static StreamTbl *self(new StreamTbl); //Compiler assures thread-safe onetime access.
            return *self;
        }
        lcl_STDFV4Stream *activate(int slot) {
            Cosmos::Mutex::Lock lock(_mutex);
            if (slot < 0) return 0;
            while (slot >= _table.size()) 
                _table.push_back(new lcl_STDFV4Stream);
            return _table[slot];
        }
        lcl_STDFV4Stream *operator[](int slot) {
            Cosmos::Mutex::Lock lock(_mutex);
            if ((slot < 0) || (slot >= _table.size())) return 0;
            return _table[slot];
        }
        int size() const {
            Cosmos::Mutex::Lock lock(_mutex);
            return _table.size();
        }
        int countEnabled(LTXC::Datalog::BinaryType type) const {
            int count(0);
            Cosmos::Mutex::Lock lock(_mutex);
            for(MyTbl::const_iterator itr(_table.begin()), etr(_table.end()); itr != etr; ++itr)
            {
                auto & slotData = *(*itr);
                if (slotData.GetOpen() && slotData.GetEnable() && slotData.GetDatalogType() == type)
                    count++;
            }
            return count;
        }
        int countWritable(LTXC::Datalog::BinaryType type) const {
            int count(0);
            Cosmos::Mutex::Lock lock(_mutex);
            for(MyTbl::const_iterator itr(_table.begin()), etr(_table.end()); itr != etr; ++itr)
            {
                auto & slotData = *(*itr);
                if (slotData.GetOpen() && slotData.GetEnable() && 
                    slotData.GetDatalogType() == type &&
                    !slotData.GetLocked())
                    count++;
            }
            return count;
        }
    };
}

//----------------------------------------------------------------------------------------------
void Datalog::StdfServer::
Activate(int slot)
{
    StreamTbl::get().activate(slot);
}

void Datalog::StdfServer::
SetOpen(int slot, bool is_open)
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[slot]);
    if (stm)
        stm->SetOpen(is_open);
}

void Datalog::StdfServer::
ReportFileClose(int slot)
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[slot]);
    if (stm)
        stm->ReportFileClose();
}

void Datalog::StdfServer::
ReportFileOpen(int slot, int fd)
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[slot]);
    if (stm)
        stm->ReportFileOpen(fd);
}

void Datalog::StdfServer::
ReportFileOpen(int slot, std::ostream & strm)
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[slot]);
    if (stm)
        stm->ReportFileOpen(strm);
}

// ***************************************************************************** 
// STDFV4 interface
namespace {
// SDR Support class
class SDR_support_struct : public Record
{
public:
    static const Record::TYPES TYPE = Record::CUSTOM_TYPE;
    SDR_support_struct() : Record(Record::CUSTOM_TYPE), Data(), StartingGroupNum(0) {}
    ~SDR_support_struct() {}
    
    SDR_struct &GetData() { return Data; }
    void Reset() 
    { 
        Sites.Clear(); 
        StartingGroupNum = 0;
    }
    void SetSiteInfo(int group_num, const Sites &sites) 
    {
        Sites = sites;
        StartingGroupNum = group_num;
    }

private:
    SDR_struct Data;
    UTL::Sites Sites;
    int StartingGroupNum;

protected:

    virtual std::ostream & serialize_custom(std::ostream & strm, Writer & writer) const
    {
        // Only output the SDR record if there are 255 or less sites.
        // if more than 255 sites don't output any SDR records.
        int largestSite = Sites.GetLargestSite();
        if (largestSite <= DL_STDF_SITE_GRP) {
            SDR_struct toWrite(Data);
            SiteIter s1 = Sites.Begin();
            toWrite.SITE_NUM.clear();
            toWrite.SITE_CNT = 0;
            for (; !s1.End() && *s1 < DL_STDF_SITE_GRP ; ++s1) {
                toWrite.SITE_NUM.push_back(_u1(*s1 & DL_STDF_SITE_GRP)); 
            }
            toWrite.SITE_CNT = toWrite.SITE_NUM.size();
            toWrite.HEAD_NUM = Data.HEAD_NUM;
            toWrite.SITE_GRP = StartingGroupNum;
            writer.Write(toWrite);
        }
        return strm;
    }
};

// GDR Support class

class GDR_array : public Record
{
public:
    static const Record::TYPES TYPE = Record::CUSTOM_TYPE;

    GDR_array() : Record(Record::CUSTOM_TYPE), records(),sites(), numSites(0), multisite(false) {}
    GDR_array(const GDR_array & ot) : Record(Record::CUSTOM_TYPE), records(ot.records),sites(ot.sites),numSites(ot.numSites),multisite(ot.multisite) {}
    virtual ~GDR_array() {}
    virtual GDR_array & operator=(const GDR_array & ot)
    {
        records = ot.records;
        sites = ot.sites;
        numSites = ot.numSites;
        multisite = ot.multisite;
        return *this;
    }

    template<class T>
    void PushM(const T & var); // Multisite
    template<class T>
    void PushS(const T & var, int site_index = -1); // Singlesite
    template<class T>
    void PushP(const T & var, int site_index = -1); // Primitive

    void Resize(size_t val)
    {
        records.resize(val);
        valid_records.resize(val,false);
    }
    void ResizeIfRequired(size_t val)
    {
        if (val > records.size())
            Resize(val);
    }    
    void SetSites(const Sites & val)
    {
        sites = val;
        numSites = sites.GetNumSites();
    }

    void Clear()
    {
        records.clear();
        valid_records.clear();
        sites = UTL_VOID;
        numSites = 0;
        multisite = false;
    }

    // Ensures that the size of the GEN_DATA array is valid (<= max size of _u2)
    // And that the record size is not too big (Again, must be <= max size of _u2)
    BoolM Valid()
    {
        // Default to true, even if nothing was written
        BoolM valid(true);
        if (multisite)
        {
            SiteIter it = sites.Begin();
            bool val = true;
            int index = 0;
            for (; !it.End(); ++it, ++index)
            {
                if (records[index].GEN_DATA.size() <= std::numeric_limits<_u2>::max())
                {
                    records[index].FLD_CNT = records[index].GEN_DATA.size();
                    valid_records[index] = val = valid[*it] = records[index].size().bytes <= std::numeric_limits<_u2>::max();
                }
                else
                    valid_records[index] = val = valid[*it] = false;
            }
            // If all of 'valid' is equal to the last value (or any value for that matter),
            // make the entire BoolM scalar valued.
            if (valid == val)
                valid = val;
        }
        else
        {
            if (records[0].GEN_DATA.size() <= std::numeric_limits<_u2>::max())
            {
                records[0].FLD_CNT = records[0].GEN_DATA.size();
                valid = valid_records[0] = records[0].size().bytes <= std::numeric_limits<_u2>::max();
            }
            else
                valid = valid_records[0] = false;
        }

        return valid;
    }
private:
    std::vector<GDR_struct> records;
    std::vector<bool> valid_records;
    Sites sites;
    size_t numSites;
    bool multisite;
protected:

    virtual std::ostream & serialize_custom(std::ostream & strm, Writer & writer) const
    {
        size_t index = 0;
        for (size_t index = 0; index < records.size(); ++index)
        {
            if (valid_records[index])
            {
                writer.Write(records[index]);
            }
        }
        return strm;
    }
};
}

STDFV4_BaseRecord::
STDFV4_BaseRecord(RecordType type) : Type(type)
{
    switch(type) {
        case V4_FAR:
            Ptr = new FAR_struct();
            break;
        case V4_ATR:
            Ptr = new ATR_struct();
            break;
        case V4_MIR:
            Ptr = new MIR_struct();
            break;
        case V4_MRR:
            Ptr = new MRR_struct();
            break;
        case V4_PCR:
            Ptr = new PCR_struct();
            break;
        case V4_HBR:
            Ptr = new HBR_struct();
            break;
        case V4_SBR:
            Ptr = new SBR_struct();
            break;
        case V4_PMR:
            Ptr = new PMR_struct();
            break;
        case V4_PGR:
            Ptr = new PGR_struct();
            break;
        case V4_PLR:
            Ptr = new PLR_struct();
            break;
        case V4_RDR:
            Ptr = new RDR_struct();
            break;
        case V4_SDR:
            Ptr = new SDR_support_struct();
            break;
        case V4_WIR:
            Ptr = new WIR_struct();
            break;
        case V4_WRR:
            Ptr = new WRR_struct();
            break;
        case V4_WCR:
            Ptr = new WCR_struct();
            break;
        case V4_PIR:
            Ptr = new PIR_struct();
            break;
        case V4_PRR:
            Ptr = new PRR_struct();
            break;
        case V4_TSR:
            Ptr = new TSR_struct();
            break;
        case V4_PTR:
            Ptr = new PTR_struct();
            break;
        case V4_MPR:
            Ptr = new MPR_struct();
            break;
        case V4_FTR:
            Ptr = new FTR_struct();
            break;
        case V4_BPS:
            Ptr = new BPS_struct();
            break;
        case V4_EPS:
            Ptr = new EPS_struct();
            break;
        case V4_GDR:
            Ptr = new GDR_array();
            break;
        case V4_DTR:
            Ptr = new DTR_struct();
            break;
        case V4_VUR:
            Ptr = new VUR_struct();
            break;
        case V4_PSR:
            Ptr = new PSR_struct();
            break;
        case V4_STR:
            Ptr = new STR_struct();
            break;
        case NO_RECORD_TYPE:
        case END_RECORD_TYPE:
        default:
            break;
    }
}

STDFV4_BaseRecord::
STDFV4_BaseRecord(const STDFV4_BaseRecord &ot) : Type(ot.Type)
{
    switch(Type) {
        case V4_FAR:
            Ptr = new FAR_struct(ot.Ptr->Get<FAR_struct>());
            break;
        case V4_ATR:
            Ptr = new ATR_struct(ot.Ptr->Get<ATR_struct>());
            break;
        case V4_MIR:
            Ptr = new MIR_struct(ot.Ptr->Get<MIR_struct>());
            break;
        case V4_MRR:
            Ptr = new MRR_struct(ot.Ptr->Get<MRR_struct>());
            break;
        case V4_PCR:
            Ptr = new PCR_struct(ot.Ptr->Get<PCR_struct>());
            break;
        case V4_HBR:
            Ptr = new HBR_struct(ot.Ptr->Get<HBR_struct>());
            break;
        case V4_SBR:
            Ptr = new SBR_struct(ot.Ptr->Get<SBR_struct>());
            break;
        case V4_PMR:
            Ptr = new PMR_struct(ot.Ptr->Get<PMR_struct>());
            break;
        case V4_PGR:
            Ptr = new PGR_struct(ot.Ptr->Get<PGR_struct>());
            break;
        case V4_PLR:
            Ptr = new PLR_struct(ot.Ptr->Get<PLR_struct>());
            break;
        case V4_RDR:
            Ptr = new RDR_struct(ot.Ptr->Get<RDR_struct>());
            break;
        case V4_SDR:
            Ptr = new SDR_support_struct(ot.Ptr->Get<SDR_support_struct>());
            break;
        case V4_WIR:
            Ptr = new WIR_struct(ot.Ptr->Get<WIR_struct>());
            break;
        case V4_WRR:
            Ptr = new WRR_struct(ot.Ptr->Get<WRR_struct>());
            break;
        case V4_WCR:
            Ptr = new WCR_struct(ot.Ptr->Get<WCR_struct>());
            break;
        case V4_PIR:
            Ptr = new PIR_struct(ot.Ptr->Get<PIR_struct>());
            break;
        case V4_PRR:
            Ptr = new PRR_struct(ot.Ptr->Get<PRR_struct>());
            break;
        case V4_TSR:
            Ptr = new TSR_struct(ot.Ptr->Get<TSR_struct>());
            break;
        case V4_PTR:
            Ptr = new PTR_struct(ot.Ptr->Get<PTR_struct>());
            break;
        case V4_MPR:
            Ptr = new MPR_struct(ot.Ptr->Get<MPR_struct>());
            break;
        case V4_FTR:
            Ptr = new FTR_struct(ot.Ptr->Get<FTR_struct>());
            break;
        case V4_BPS:
            Ptr = new BPS_struct(ot.Ptr->Get<BPS_struct>());
            break;
        case V4_EPS:
            Ptr = new EPS_struct(ot.Ptr->Get<EPS_struct>());
            break;
        case V4_GDR:
            Ptr = new GDR_array(ot.Ptr->Get<GDR_array>());
            break;
        case V4_DTR:
            Ptr = new DTR_struct(ot.Ptr->Get<DTR_struct>());
            break;
        case V4_VUR:
            Ptr = new VUR_struct(ot.Ptr->Get<VUR_struct>());
            break;
        case V4_PSR:
            Ptr = new PSR_struct(ot.Ptr->Get<PSR_struct>());
            break;
        case V4_STR:
            Ptr = new STR_struct(ot.Ptr->Get<STR_struct>());
            break;
        case NO_RECORD_TYPE:
        case END_RECORD_TYPE:
        default:
            break;
    }
}

STDFV4_BaseRecord::
~STDFV4_BaseRecord()
{
    if (Ptr != NULL)
        delete Ptr;
    Ptr = NULL;
}

STDFV4_BaseRecord &STDFV4_BaseRecord::
operator = (const STDFV4_BaseRecord &ot)
{
    if ((ot.Ptr != NULL) && (Ptr != NULL))
        *(Ptr) = *(ot.Ptr);
    return *this;
}

STDFV4_BaseRecord::RecordType STDFV4_BaseRecord::
GetType() const
{
     return Type;
}

// ***************************************************************************** 
// Shared functions. These are not put on the base class because the base class 
// appears in the user domain. So these are all implemented at static functions
// here in the file.
namespace {
static _u4 Getu4Time(const FloatS &time)
{
    if (time != UTL_VOID) {
        double ftime = (double)time;
        return _u4(ftime);
    }
    return 0;
}
}
// ******** FAR

STDFV4_FAR::
STDFV4_FAR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_FAR)
{
    FAR_struct &far = Ptr -> Get<FAR_struct>();
}

STDFV4_FAR::
STDFV4_FAR(const STDFV4_FAR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_FAR::
~STDFV4_FAR()
{
}

STDFV4_FAR &STDFV4_FAR::
operator = (const STDFV4_FAR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

// ******** ATR

STDFV4_ATR::
STDFV4_ATR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_ATR)
{
}

STDFV4_ATR::
STDFV4_ATR(const STDFV4_ATR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_ATR::
~STDFV4_ATR()
{
}

STDFV4_ATR &STDFV4_ATR::
operator = (const STDFV4_ATR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_ATR::
SetInfo(const StringS &command, const FloatS &mod_time)
{
    ATR_struct &atr = Ptr -> Get<ATR_struct>();
    atr.CMD_LINE = (command.Length() > 0) ? (const char *)command : "";
    atr.MOD_TIM = (Getu4Time(mod_time));
}

// ******** VUR

STDFV4_VUR::
STDFV4_VUR(FileRev rev) : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_VUR)
{
    if (rev != V4_STANDARD) {
        VUR_struct &vur = Ptr -> Get<VUR_struct>();
        int nstrs = (rev == V4_SCAN_MEM) ? 2 : 1;
        vur.UPD_CNT = nstrs;
        vur.UPD_NAM.resize(nstrs);
        int offs = 0;
        if (rev & V4_SCAN)
            vur.UPD_NAM[offs++] = "Scan:2007.1";
        if (rev & V4_MEMORY)
            vur.UPD_NAM[offs++] = "Memory:2010.1";
    }
}

STDFV4_VUR::
STDFV4_VUR(const STDFV4_VUR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_VUR::
~STDFV4_VUR()
{
}

STDFV4_VUR &STDFV4_VUR::
operator = (const STDFV4_VUR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

// ******** MIR

namespace
{
    FloatS GetLocalTimeFloatFromStr(const StringS & timeStr)
    {
	    tm time_info = {0};
	    char* ret = ::strptime(timeStr, "%a %b %d %H:%M:%S %Y", &time_info);
	    if (ret == NULL) {
		    return UTL_VOID;
		}
        boost::posix_time::ptime pt = boost::posix_time::ptime_from_tm(time_info); 
	    boost::posix_time::ptime epoch(boost::gregorian::date(1970,1,1));
	    boost::posix_time::time_duration::sec_type sec = (pt - epoch).total_seconds();
	    FloatS secFs(sec);
        return (secFs);
    }
}

STDFV4_MIR::
STDFV4_MIR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_MIR)
{
    Reset();
}

STDFV4_MIR::
STDFV4_MIR(const STDFV4_MIR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_MIR::
~STDFV4_MIR()
{
}

STDFV4_MIR &STDFV4_MIR::
operator = (const STDFV4_MIR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_MIR::
Reset()
{
    MIR_struct &mir = Ptr -> Get<MIR_struct>();
    mir.SETUP_T = 0;
    mir.START_T = 0;
    mir.STAT_NUM = 1;
    mir.MODE_COD = ' ';
    mir.RTST_COD = ' ';
    mir.PROT_COD = ' ';
    mir.BURN_TIM = 65535;
    mir.CMOD_COD = ' ';
    mir.LOT_ID = "";
    mir.PART_TYP = "";
    mir.NODE_NAM = "";
    mir.TSTR_TYP = "";
    mir.JOB_NAM = "";
    mir.JOB_REV = "";
    mir.SBLOT_ID = "";
    mir.OPER_NAM = "";
    mir.EXEC_TYP = "";
    mir.EXEC_VER = "";
    mir.TEST_COD = "";
    mir.TST_TEMP = "";
    mir.USER_TXT = "";
    mir.AUX_FILE = "";
    mir.PKG_TYP = "";
    mir.FAMLY_ID = "";
    mir.DATE_COD = "";
    mir.FACIL_ID = "";
    mir.FLOOR_ID = "";
    mir.PROC_ID = "";
    mir.OPER_FRQ = "";
    mir.SPEC_NAM = "";
    mir.SPEC_VER = "";
    mir.FLOW_ID = "";
    mir.SETUP_ID = "";
    mir.DSGN_REV = "";
    mir.ENG_ID = "";
    mir.ROM_COD = "";
    mir.SERL_NUM = "";
    mir.SUPR_NAM = "";
}

void STDFV4_MIR::
SetInfo(const FloatS &setup_time, const FloatS &start_time, int station_num)
{
    MIR_struct &mir = Ptr -> Get<MIR_struct>();
    if (setup_time == start_time) {
        FloatS timeFloatS = GetLocalTimeFloatFromStr(TestProg.GetLotInfo("StartTime"));
        if (timeFloatS != UTL_VOID) {
            mir.SETUP_T = Getu4Time(timeFloatS);
        } else {
            mir.SETUP_T = Getu4Time(setup_time);
        }
        // now fix Start time, too
        timeFloatS = GetLocalTimeFloatFromStr(TestProg.GetLotInfo("LotStartTime"));
        if (timeFloatS != UTL_VOID) {
            mir.START_T = Getu4Time(timeFloatS);
        } else {
            mir.START_T = Getu4Time(start_time);
        }
    } else {
        mir.SETUP_T = Getu4Time(setup_time);
        mir.START_T = Getu4Time(start_time);
    }
    mir.STAT_NUM = station_num;
}

void STDFV4_MIR::
SetCodes(char mode_code, char retest_code, char prot_code, char com_code)
{
    MIR_struct &mir = Ptr -> Get<MIR_struct>();
    mir.MODE_COD = mode_code;
    mir.RTST_COD = retest_code;
    mir.PROT_COD = prot_code;
    mir.CMOD_COD = com_code;
}

void STDFV4_MIR::
SetBurnInTime(const FloatS &burn_in_time)
{
    MIR_struct &mir = Ptr -> Get<MIR_struct>();
    mir.BURN_TIM = (burn_in_time != UTL_VOID) ? _u2((double)burn_in_time) : 65535;
}

void STDFV4_MIR::
SetField(MIR_Field which, const StringS &str)
{
    MIR_struct &mir = Ptr -> Get<MIR_struct>();
    switch(which) {
        case LOT_ID:
            mir.LOT_ID = (const char *)str;
            break;
        case PART_TYPE:
            mir.PART_TYP = (const char *)str;
            break;
        case NODE_NAME:
            mir.NODE_NAM = (const char *)str;
            break;
        case TESTER_TYPE:
            mir.TSTR_TYP = (const char *)str;
            break;
        case JOB_NAME:
            mir.JOB_NAM = (const char *)str;
            break;
        case JOB_REVISION:
            mir.JOB_REV = (const char *)str;
            break;
        case SUBLOT_ID:
            mir.SBLOT_ID = (const char *)str;
            break;
        case OPERATOR_NAME:
            mir.OPER_NAM = (const char *)str;
            break;
        case EXEC_TYPE:
            mir.EXEC_TYP = (const char *)str;
            break;
        case EXEC_VERSION:
            mir.EXEC_VER = (const char *)str;
            break;
        case TEST_CODE:
            mir.TEST_COD = (const char *)str;
            break;
        case TEST_TEMP:
            mir.TST_TEMP = (const char *)str;
            break;
        case USER_TEXT:
            mir.USER_TXT = (const char *)str;
            break;
        case AUX_FILE:
            mir.AUX_FILE = (const char *)str;
            break;
        case PACKAGE_TYPE:
            mir.PKG_TYP = (const char *)str;
            break;
        case FAMILY_ID:
            mir.FAMLY_ID = (const char *)str;
            break;
        case DATE_CODE:
            mir.DATE_COD = (const char *)str;
            break;
        case FACILITY_ID:
            mir.FACIL_ID = (const char *)str;
            break;
        case FLOOR_ID:
            mir.FLOOR_ID = (const char *)str;
            break;
        case PROCESS_ID:
            mir.PROC_ID = (const char *)str;
            break;
        case OPERATION_FREQ:
            mir.OPER_FRQ = (const char *)str;
            break;
        case SPEC_NAME:
            mir.SPEC_NAM = (const char *)str;
            break;
        case SPEC_VERSION:
            mir.SPEC_VER = (const char *)str;
            break;
        case FLOW_ID:
            mir.FLOW_ID = (const char *)str;
            break;
        case SETUP_ID:
            mir.SETUP_ID = (const char *)str;
            break;
        case DESIGN_REV:
            mir.DSGN_REV = (const char *)str;
            break;
        case ENG_LOT_ID:
            mir.ENG_ID = (const char *)str;
            break;
        case ROM_CODE:
            mir.ROM_COD = (const char *)str;
            break;
        case TESTER_SN:
            mir.SERL_NUM = (const char *)str;
            break;
        case SUPERVISOR:
            mir.SUPR_NAM = (const char *)str;
            break;
        default:
            break;
    }
}


// ******** RDR

STDFV4_RDR::
STDFV4_RDR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_RDR)
{
    RDR_struct &rdr = Ptr -> Get<RDR_struct>();
    rdr.NUM_BINS = 0;
}

STDFV4_RDR::
STDFV4_RDR(const STDFV4_RDR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_RDR::
~STDFV4_RDR()
{
}

STDFV4_RDR &STDFV4_RDR::
operator = (const STDFV4_RDR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_RDR::
SetHWBins(const IntS1D &bins)
{
    RDR_struct &rdr = Ptr -> Get<RDR_struct>();
    int num_bins = bins.GetSize();
    _kxu2 &bin_arr = rdr.RTST_BIN;
    bin_arr.clear();
    for (int ii = 0; ii < num_bins; ii++)
        bin_arr.push_back(_u2(bins[ii]));
    rdr.NUM_BINS = num_bins;
}

void STDFV4_RDR::
SetBins(const ObjectS1D &bins)
{
    RDR_struct &rdr = Ptr -> Get<RDR_struct>();
    if (bins.GetSize() > 0) {
        _kxu2 &bin_arr = rdr.RTST_BIN;
        std::set<int> hwbins_found;
        bin_arr.clear();
        for (int ii = 0; ii < bins.GetSize(); ii++) {
            Bin a_bin(bins[ii]);
	    if (a_bin.Valid()) {
                int hwbin = a_bin.GetBinNumber();
                if (hwbins_found.find(hwbin) == hwbins_found.end()) {
		    bin_arr.push_back(_u2(hwbin));
                    hwbins_found.insert(hwbin);		// Make sure we put the number in only once
                }
            }
        }
        rdr.NUM_BINS = bin_arr.size();
    }
    else {
        rdr.NUM_BINS = 0;
        rdr.RTST_BIN.clear();
    }
}


// ******** SDR

STDFV4_SDR::
STDFV4_SDR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_SDR)
{
    Reset();
}

STDFV4_SDR::
STDFV4_SDR(const STDFV4_SDR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_SDR::
~STDFV4_SDR()
{
}

STDFV4_SDR &STDFV4_SDR::
operator = (const STDFV4_SDR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_SDR::
Reset()
{
    SDR_support_struct & support = Ptr->Get<SDR_support_struct>();
    SDR_struct &sdr = support.GetData();
    support.Reset();
    
    sdr.HEAD_NUM = 1;
    sdr.SITE_CNT = 0;
    sdr.SITE_GRP = 0;
    sdr.SITE_NUM.clear();
    sdr.HAND_TYP = "";
    sdr.HAND_ID = "";
    sdr.CARD_TYP = "";
    sdr.CARD_ID = "";
    sdr.LOAD_TYP = "";
    sdr.LOAD_ID = "";
    sdr.DIB_TYP = "";
    sdr.DIB_ID = "";
    sdr.CABL_TYP = "";
    sdr.CABL_ID = "";
    sdr.CONT_TYP = "";
    sdr.CONT_ID = "";
    sdr.LASR_TYP = "";
    sdr.LASR_ID = "";
    sdr.EXTR_TYP = "";
    sdr.EXTR_ID = "";
}

void STDFV4_SDR::
SetHeadNumber(int num)
{
    SDR_struct &sdr = Ptr -> Get<SDR_support_struct>().GetData();
    sdr.HEAD_NUM = num;
}

void STDFV4_SDR::
SetSiteInfo(int group_num, const Sites &sites)
{
    SDR_support_struct & support = Ptr->Get<SDR_support_struct>();
    support.SetSiteInfo(group_num, sites);

#if 0
    SDR_struct &sdr = Ptr->Get<SDR_struct>();
    sdr.SITE_NUM.clear();
    sdr.SITE_GRP = group_num;
    for (SiteIter s1 = sites.Begin(); (!s1.End() && (*s1 <  DL_STDF_MAX_SITE)); ++s1)
        sdr.SITE_NUM.push_back(_u1(*s1));
    sdr.SITE_CNT = sdr.SITE_NUM.size();
#endif

}

void STDFV4_SDR::
SetField(SDR_Fields which, const StringS &type, const StringS &id)
{
    // SDR_struct &sdr = Ptr -> Get<SDR_struct>();
    SDR_struct &sdr = Ptr -> Get<SDR_support_struct>().GetData();
    switch(which) {
        case HANDLER:
            sdr.HAND_TYP = (const char *)type;
            sdr.HAND_ID = (const char *)id;
            break;
        case PROBE_CARD:
            sdr.CARD_TYP = (const char *)type;
            sdr.CARD_ID = (const char *)id;
            break;
        case LOAD_BOARD:
            sdr.LOAD_TYP = (const char *)type;
            sdr.LOAD_ID = (const char *)id;
            break;
        case DIB_BOARD:
            sdr.DIB_TYP = (const char *)type;
            sdr.DIB_ID = (const char *)id;
            break;
        case CABLE:
            sdr.CABL_TYP = (const char *)type;
            sdr.CABL_ID = (const char *)id;
            break;
        case CONTACTOR:
            sdr.CONT_TYP = (const char *)type;
            sdr.CONT_ID = (const char *)id;
            break;
        case LASER:
            sdr.LASR_TYP = (const char *)type;
            sdr.LASR_ID = (const char *)id;
            break;
        case EXTRA_EQUIP:
            sdr.EXTR_TYP = (const char *)type;
            sdr.EXTR_ID = (const char *)id;
            break;
        default:
            break;
    }
}

// ******** PMR 

STDFV4_PMR::
STDFV4_PMR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_PMR)
{
    Reset();
}

STDFV4_PMR::
STDFV4_PMR(const STDFV4_PMR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_PMR::
~STDFV4_PMR()
{
}

STDFV4_PMR &STDFV4_PMR::
operator = (const STDFV4_PMR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_PMR::
Reset()
{
    PMR_struct &pmr = Ptr -> Get<PMR_struct>();
    pmr.PMR_INDX = 0;
    pmr.CHAN_TYP = 0;
    pmr.CHAN_NAM = "";
    pmr.PHY_NAM = "";
    pmr.LOG_NAM = "";
    pmr.HEAD_NUM = 1;
    pmr.SITE_NUM = 1;
}

void STDFV4_PMR::
SetInfo(unsigned int index, unsigned int type, const StringS &chan_name, const StringS &physical_name, 
        const StringS &logical_name, SITE site, unsigned int test_head)
{
    PMR_struct &pmr = Ptr -> Get<PMR_struct>();
    pmr.PMR_INDX = index;
    pmr.CHAN_TYP = type;
    pmr.CHAN_NAM = (const char *)chan_name;
    pmr.PHY_NAM = (const char *)physical_name;
    pmr.LOG_NAM = (const char *)logical_name;
    pmr.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + test_head;  // SPR 158396
    pmr.SITE_NUM = _u1(site & DL_STDF_SITE_GRP);  // SPR 158396
}

// ******** PGR 

STDFV4_PGR::
STDFV4_PGR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_PGR)
{
    Reset();
}

STDFV4_PGR::
STDFV4_PGR(const STDFV4_PGR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_PGR::
~STDFV4_PGR()
{
}

STDFV4_PGR &STDFV4_PGR::
operator = (const STDFV4_PGR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_PGR::
Reset()
{
    PGR_struct &pgr = Ptr -> Get<PGR_struct>();
    pgr.GRP_INDX = 0;
    pgr.GRP_NAM = "";
    pgr.INDX_CNT = 0;
    pgr.PMR_INDX.clear();
}

void STDFV4_PGR::
SetInfo(unsigned int index, const StringS &name, const PinML &pins)
{
    PGR_struct &pgr = Ptr -> Get<PGR_struct>();
    pgr.GRP_INDX = index;
    pgr.GRP_NAM = (const char *)name;
    pgr.PMR_INDX.clear();
    pgr.INDX_CNT = 0;
    Pins = pins;
}

void STDFV4_PGR::
SetInfo(const PinML &pins)
{
    PGR_struct &pgr = Ptr -> Get<PGR_struct>();
    Reset();
    if (pins.Valid()) {
        utl_IPinML ip = UTL_GetInternalPinML(pins);
        pgr.GRP_INDX = ip.GetPgid();
        pgr.GRP_NAM = (const char *)pins.GetName();
    }
    Pins = pins;
}


// ******** PLR 

STDFV4_PLR::
STDFV4_PLR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_PLR)
{
    Reset();
}

STDFV4_PLR::
STDFV4_PLR(const STDFV4_PLR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_PLR::
~STDFV4_PLR()
{
}

STDFV4_PLR &STDFV4_PLR::
operator = (const STDFV4_PLR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_PLR::
Reset()
{
    PLR_struct &plr = Ptr -> Get<PLR_struct>();
    plr.GRP_CNT = 0;
    plr.GRP_INDX.clear();
    plr.GRP_MODE.clear();
    plr.GRP_RADX.clear();
    plr.PGM_CHAR.clear();
    plr.RTN_CHAR.clear();
    plr.PGM_CHAL.clear();
    plr.RTN_CHAL.clear();
}


// ******** WCR 

STDFV4_WCR::
STDFV4_WCR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_WCR)
{
    Reset();
}

STDFV4_WCR::
STDFV4_WCR(const STDFV4_WCR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_WCR::
~STDFV4_WCR()
{
}

STDFV4_WCR &STDFV4_WCR::
operator = (const STDFV4_WCR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_WCR::
Reset()
{
    WCR_struct &wcr = Ptr -> Get<WCR_struct>();
    wcr.WAFR_SIZ = 0;
    wcr.DIE_HT = 0;
    wcr.DIE_WID = 0;
    wcr.WF_UNITS = 0;
    wcr.WF_FLAT = ' ';
    wcr.CENTER_X = -32768;
    wcr.CENTER_Y = -32768;
    wcr.POS_X = ' ';
    wcr.POS_Y = ' ';

}

void STDFV4_WCR::
SetInfo(unsigned int units, const FloatS &size, const FloatS &height, const FloatS &width, char orientation, 
        char x_positive, char y_positive, const IntS &center_x, const IntS &center_y)
{
    WCR_struct &wcr = Ptr -> Get<WCR_struct>();
    wcr.WAFR_SIZ = (size != UTL_VOID) ? _r4((double)size) : 0;
    wcr.DIE_HT = (height != UTL_VOID) ? _r4((double)height) : 0;
    wcr.DIE_WID = (width != UTL_VOID) ? _r4((double)width) : 0;
    wcr.WF_UNITS = units;
    wcr.WF_FLAT = orientation;
    wcr.CENTER_X = (center_x != UTL_VOID) ? _i2((int)center_x) : -32768;
    wcr.CENTER_Y = (center_y != UTL_VOID) ? _i2((int)center_y) : -32768;
    wcr.POS_X = x_positive;
    wcr.POS_Y = y_positive;
}


// ******** WIR 

STDFV4_WIR::
STDFV4_WIR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_WIR)
{
    Reset();
}

STDFV4_WIR::
STDFV4_WIR(const STDFV4_WIR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_WIR::
~STDFV4_WIR()
{
}

STDFV4_WIR &STDFV4_WIR::
operator = (const STDFV4_WIR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_WIR::
Reset()
{
    WIR_struct &wir = Ptr -> Get<WIR_struct>();
    wir.HEAD_NUM = 1;
    wir.SITE_GRP = 255;
    wir.START_T = 0;
    wir.WAFER_ID = "";
}

void STDFV4_WIR::
SetInfo(const FloatS &start_time, const StringS &wafer_id, unsigned int test_head, unsigned int site_group)
{
    WIR_struct &wir = Ptr -> Get<WIR_struct>();
    wir.HEAD_NUM = test_head;
    wir.SITE_GRP = site_group;
    wir.START_T = Getu4Time(start_time);
    wir.WAFER_ID = (const char *)wafer_id;
}


// ******** WRR

STDFV4_WRR::
STDFV4_WRR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_WRR)
{
    Reset();
}

STDFV4_WRR::
STDFV4_WRR(const STDFV4_WRR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_WRR::
~STDFV4_WRR()
{
}

STDFV4_WRR &STDFV4_WRR::
operator = (const STDFV4_WRR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_WRR::
Reset()
{
    WRR_struct &wrr = Ptr -> Get<WRR_struct>();
    wrr.HEAD_NUM = 1;
    wrr.SITE_GRP = 255;
    wrr.FINISH_T = 0;
    wrr.PART_CNT = 0;
    wrr.RTST_CNT = 0xFFFFFFFF;
    wrr.ABRT_CNT = 0xFFFFFFFF;
    wrr.GOOD_CNT = 0xFFFFFFFF;
    wrr.FUNC_CNT = 0xFFFFFFFF;
    wrr.WAFER_ID = "";
    wrr.FABWF_ID = "";
    wrr.FRAME_ID = "";
    wrr.MASK_ID = "";
    wrr.USR_DESC = "";
    wrr.EXC_DESC = "";
}

void STDFV4_WRR::
SetCounts(const UnsignedS &part_count, const UnsignedS &passing_count, const UnsignedS &funct_count, const UnsignedS &retest_count, const UnsignedS &abort_count)
{
    WRR_struct &wrr = Ptr -> Get<WRR_struct>();
    wrr.PART_CNT = (part_count != UTL_VOID) ? (unsigned int)part_count : 0;
    wrr.RTST_CNT = (retest_count != UTL_VOID) ? (unsigned int)retest_count : 0xFFFFFFFF;
    wrr.ABRT_CNT = (abort_count != UTL_VOID) ? (unsigned int)abort_count : 0xFFFFFFFF;
    wrr.GOOD_CNT = (passing_count != UTL_VOID) ? (unsigned int)passing_count : 0xFFFFFFFF;
    wrr.FUNC_CNT = (funct_count != UTL_VOID) ? (unsigned int)funct_count : 0xFFFFFFFF;
}

void STDFV4_WRR::
SetIDs(const StringS &wafer_id, const StringS &fab_id, const StringS &frame_id, const StringS &mask_id)
{
    WRR_struct &wrr = Ptr -> Get<WRR_struct>();
    wrr.WAFER_ID = (const char *)wafer_id;
    wrr.FABWF_ID = (const char *)fab_id;
    wrr.FRAME_ID = (const char *)frame_id;
    wrr.MASK_ID = (const char *)mask_id;
}

void STDFV4_WRR::
SetInfo(const FloatS &finish_time, const StringS &user_desc, const StringS &exec_desc, unsigned int test_head, unsigned int site_group)
{
    WRR_struct &wrr = Ptr -> Get<WRR_struct>();
    wrr.HEAD_NUM = test_head;
    wrr.SITE_GRP = site_group;
    wrr.FINISH_T = Getu4Time(finish_time);
    wrr.USR_DESC = (const char *)user_desc;
    wrr.EXC_DESC = (const char *)exec_desc;
}


// ******** PIR

STDFV4_PIR::
STDFV4_PIR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_PIR)
{
}

STDFV4_PIR::
STDFV4_PIR(const STDFV4_PIR &ot) : STDFV4_BaseRecord(ot)
{
    PIR_struct &pir = Ptr -> Get<PIR_struct>();
    pir.HEAD_NUM = 1;
    pir.SITE_NUM = _u1(SITE_1);
}

STDFV4_PIR::
~STDFV4_PIR()
{
}

STDFV4_PIR &STDFV4_PIR::
operator = (const STDFV4_PIR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_PIR::
SetInfo(SITE site, unsigned int test_head)
{
    PIR_struct &pir = Ptr -> Get<PIR_struct>();
    pir.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + test_head;  // SPR 158396
    pir.SITE_NUM = _u1(site & DL_STDF_SITE_GRP);  // SPR 158396
}


// ******** PRR

STDFV4_PRR::
STDFV4_PRR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_PRR)
{
    Reset();
}

STDFV4_PRR::
STDFV4_PRR(const STDFV4_PRR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_PRR::
~STDFV4_PRR()
{
}

STDFV4_PRR &STDFV4_PRR::
operator = (const STDFV4_PRR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_PRR::
Reset()
{
    PRR_struct &prr = Ptr -> Get<PRR_struct>();
    prr.HEAD_NUM = 1;
    prr.SITE_NUM = _u1(SITE_1);
    prr.PART_FLG = 0x10;                              // result not valid
    prr.NUM_TEST = 0;
    prr.HARD_BIN = 0;
    prr.SOFT_BIN = 0xFFFF;
    prr.X_COORD = -32768;
    prr.Y_COORD = -32768;
    prr.TEST_T = 0;
    prr.PART_ID = "";
    prr.PART_TXT = "";
    prr.PART_FIX.clear();
}

void STDFV4_PRR::
SetResult(bool good_result, bool part_passed, PRR_RetestMode retest, SITE site, unsigned int test_head)
{
    PRR_struct &prr = Ptr -> Get<PRR_struct>();
    prr.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + test_head;  // SPR 158396
    prr.SITE_NUM = _u1(site & DL_STDF_SITE_GRP);  // SPR 158396
    prr.PART_FLG = 0;
    prr.PART_FLG |= (good_result) ? 0x0 : 0x10;
    prr.PART_FLG |= (part_passed) ? 0x0 : 0x8;
    switch(retest) {
    case REPACE_ON_WAFER:
        prr.PART_FLG |= 0x2;
        break;
    case REPLACE:
        prr.PART_FLG |= 0x1;
        break;
    case NEW_PART:
    default:
        break;
    }
}

void STDFV4_PRR::
SetInfo(const FloatS &test_time, const UnsignedS &num_tested, const UnsignedS &hw_bin_num, const UnsignedS &sw_bin_num, const StringS &part_id, 
        const StringS &part_text, const IntS &x_coord, const IntS &y_coord)
{
    PRR_struct &prr = Ptr -> Get<PRR_struct>();
    prr.TEST_T = (test_time != UTL_VOID) ? _u4((double)test_time * 1000.0) : 0;
    prr.NUM_TEST = (num_tested != UTL_VOID) ? _u2((unsigned)num_tested) : 0;
    prr.HARD_BIN = (hw_bin_num != UTL_VOID) ? _u2((unsigned)hw_bin_num) : 0;
    prr.SOFT_BIN = (sw_bin_num != UTL_VOID) ? _u2((unsigned)sw_bin_num) : 0xFFFF;
    prr.X_COORD = (x_coord != UTL_VOID) ? _i2((int)x_coord) : -32768;
    prr.Y_COORD = (y_coord != UTL_VOID) ? _i2((int)y_coord) : -32768;
    prr.PART_ID = (const char *)part_id;
    prr.PART_TXT = (const char *)part_text;
}

void STDFV4_PRR::
SetPartFix(const BasicVar &info)
{
    PRR_struct &prr = Ptr -> Get<PRR_struct>();
    prr.PART_FIX.clear();
    if (info != UTL_VOID) {
        switch(UTL_SV_Helpers::GetVarType(info)) {
        case SV_FLOAT:
            {
                if (UTL_SV_Helpers::GetVarConfig(info) == SV_SCALAR_S) {
                    double val = (double)static_cast<const FloatS &>(info);
                    prr.PART_FIX.resize(sizeof(val));
                    memcpy(&(prr.PART_FIX.at(0)), &val, sizeof(val));
                }
                else if (UTL_SV_Helpers::GetVarConfig(info) == SV_ARRAY_S1D) {
                    const double *start, *end;
                    static_cast<const FloatS1D &>(info).GetPointers(start, end);
                    if (start != NULL) {
                        int num = end - start;
                        prr.PART_FIX.resize(num * sizeof(double));
                        memcpy(&(prr.PART_FIX.at(0)), start, num *sizeof(double));
                    }
                }
            }
            break;
        case SV_INT:
            {
                if (UTL_SV_Helpers::GetVarConfig(info) == SV_SCALAR_S) {
                    int val = (int)static_cast<const IntS &>(info);
                    prr.PART_FIX.resize(sizeof(val));
                    memcpy(&(prr.PART_FIX.at(0)), &val, sizeof(val));
                }
                else if (UTL_SV_Helpers::GetVarConfig(info) == SV_ARRAY_S1D) {
                    const int *start, *end;
                    static_cast<const IntS1D &>(info).GetPointers(start, end);
                    if (start != NULL) {
                        int num = end - start;
                        prr.PART_FIX.resize(num * sizeof(int));
                        memcpy(&(prr.PART_FIX.at(0)), start, num *sizeof(int));
                    }
                }
            }
            break;
        case SV_UINT:
            {
                if (UTL_SV_Helpers::GetVarConfig(info) == SV_SCALAR_S) {
                    unsigned int val = (unsigned int)static_cast<const UnsignedS &>(info);
                    prr.PART_FIX.resize(sizeof(val));
                    memcpy(&(prr.PART_FIX.at(0)), &val, sizeof(val));
                }
                else if (UTL_SV_Helpers::GetVarConfig(info) == SV_ARRAY_S1D) {
                    const unsigned int *start, *end;
                    static_cast<const UnsignedS1D &>(info).GetPointers(start, end);
                    if (start != NULL) {
                        int num = end - start;
                        prr.PART_FIX.resize(num * sizeof(unsigned int));
                        memcpy(&(prr.PART_FIX.at(0)), start, num *sizeof(unsigned int));
                    }
                }
            }
            break;
        case SV_STRING:
            {
                if (UTL_SV_Helpers::GetVarConfig(info) == SV_SCALAR_S) {
                    const StringS str = info.GetStringS();
                    int len = str.Length();
                    if (len > 0) {
                        prr.PART_FIX.resize(len + 1);
                        memcpy(&(prr.PART_FIX.at(0)), (const char *)str, len);
                        prr.PART_FIX.at(len) = '\0';
                    }
                }
            }
        default:
            break;
        }
    }
}


// ******** BPS

STDFV4_BPS::
STDFV4_BPS() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_BPS)
{
    BPS_struct &bps = Ptr -> Get<BPS_struct>();
    bps.SEQ_NAME = "";
}

STDFV4_BPS::
STDFV4_BPS(const STDFV4_BPS &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_BPS::
~STDFV4_BPS()
{
}

STDFV4_BPS &STDFV4_BPS::
operator = (const STDFV4_BPS &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_BPS::
SetInfo(const StringS &seq_name)
{
    BPS_struct &bps = Ptr -> Get<BPS_struct>();
    bps.SEQ_NAME = (const char *)seq_name;
}


// ******** EPS

STDFV4_EPS::
STDFV4_EPS() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_EPS)
{
}

STDFV4_EPS::
STDFV4_EPS(const STDFV4_EPS &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_EPS::
~STDFV4_EPS()
{
}

STDFV4_EPS &STDFV4_EPS::
operator = (const STDFV4_EPS &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

// ******** EPS

STDFV4_PSR::
STDFV4_PSR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_PSR)
{
}

STDFV4_PSR::
STDFV4_PSR(const STDFV4_PSR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_PSR::
~STDFV4_PSR()
{
}

STDFV4_PSR &STDFV4_PSR::
operator = (const STDFV4_PSR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

static std::map<std::string, int> PSRRefs;

void STDFV4_PSR::
SetTestSequence(const StringS &name)
{
    PSR_struct &rec = Ptr -> Get<PSR_struct>();
    rec.CONT_FLG = 0;
    rec.PSR_NAME = (const char *)name;
    rec.PSR_INDX = FindTestSequence(name);
}

void STDFV4_PSR::
SetPatternInfo(const StringS1D &patterns, const UnsignedS1D &counts)
{
    int npats = patterns.GetSize();
    if (npats < 1)
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "STDFV4_PSR::SetPatternInfo() called with empty pattern list.");
    if (counts.GetSize() != npats) {
        char buff[512];
        sprintf(buff, "STDFV4_PSR::SetPatternInfo(): patterns list size %d, counts size %d. They must match.", npats, counts.GetSize());
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff);
    }
    PSR_struct &rec = Ptr -> Get<PSR_struct>();
    rec.TOTP_CNT = npats;
    rec.LOCP_CNT = npats;
    rec.OPT_FLG = 0x5F;               // currently we don't supply any optionals, count starts at 1, pat starts at 0, bit starts at 1
    rec.PAT_BGN.resize(npats);
    rec.PAT_END.resize(npats);
    rec.PAT_FILE.resize(npats);
    unsigned int count = 0;
    for (int ii = 0; ii < npats; ii++) {
        rec.PAT_BGN[ii] = count + 1;
        count += counts[ii];
        rec.PAT_END[ii] = count;
        rec.PAT_FILE[ii] = (const char *)patterns[ii];
    }
}

int STDFV4_PSR::
FindTestSequence(const StringS &name)
{
    std::map<std::string, int>::iterator it1 = PSRRefs.find((const char *)name);
    if (it1 != PSRRefs.end())
        return it1 -> second;
    int refno = PSRRefs.size();
    PSRRefs[(const char *)name] = refno;
    return refno;
}

// ******** PTR

STDFV4_PTR::
STDFV4_PTR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_PTR)
{
    Reset();
}

STDFV4_PTR::
STDFV4_PTR(const STDFV4_PTR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_PTR::
~STDFV4_PTR()
{
}

STDFV4_PTR &STDFV4_PTR::
operator = (const STDFV4_PTR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_PTR::
Reset()
{
    PTR_struct &ptr = Ptr -> Get<PTR_struct>();
    ptr.TEST_NUM = 0;
    ptr.HEAD_NUM = 1;
    ptr.SITE_NUM = SITE_1;
    ptr.TEST_FLG = 0x52;
    ptr.PARM_FLG = 0xC0;
    ptr.RESULT = 0.0;
    ptr.TEST_TXT = "";
    ptr.ALARM_ID = "";
    ptr.OPT_FLAG.set();
    ptr.RES_SCAL = 0;
    ptr.LLM_SCAL = 0;
    ptr.HLM_SCAL = 0;
    ptr.LO_LIMIT = 0.0;
    ptr.HI_LIMIT = 0.0;
    ptr.UNITS = "";
    ptr.C_RESFMT = "";
    ptr.C_LLMFMT = "";
    ptr.C_HLMFMT = "";
    ptr.LO_SPEC = 0.0;
    ptr.HI_SPEC = 0.0;
}

void STDFV4_PTR::
SetInfo(unsigned int testid, const StringS &test_text, const StringS &alarm)
{
    PTR_struct &ptr = Ptr -> Get<PTR_struct>();
    ptr.TEST_NUM = testid;
    ptr.TEST_TXT = (const char *)test_text;
    ptr.ALARM_ID = (const char *)alarm;
    if (alarm.Length() > 0)
        ptr.TEST_FLG |= 0x01;
    else
        ptr.TEST_FLG &= 0xFE;
}

void STDFV4_PTR::
SetContext(SITE site,
unsigned int test_head)
{
    PTR_struct &ptr = Ptr -> Get<PTR_struct>();
    ptr.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + test_head;  // SPR 158396
    ptr.SITE_NUM = _u1(site & DL_STDF_SITE_GRP);  // SPR 158396
}

namespace LTXC
{
    bool GetR4FromBasicVar(const BasicVar &value, _r4 &val)
    {
        if (value != UTL_VOID)
        {
            switch (UTL_SV_Helpers::GetVarConfig(value))
            {
            case SV_SCALAR_S:
                {
                    switch(UTL_SV_Helpers::GetVarType(value)) {
                    case SV_FLOAT: {
                        double rv = (double)static_cast<const FloatS &>(value);
                        if (rv != UTL_VOID_VALUE) {
                            val = _r4(rv);
                            return true;
                        }
                    }
                    break;
                    case SV_INT: {
                        int rv = (int)static_cast<const IntS &>(value);
                        if (rv != UTL_VOID_VALUE) {
                            val = _r4(rv);
                            return true;
                        }
                    }
                    break;
                    case SV_UINT: {
                        unsigned int rv = (unsigned int)static_cast<const UnsignedS &>(value);
                        if (rv != UTL_VOID_VALUE) {
                            val = _r4(rv);
                            return true;
                        }
                    }
                    break;
                    default:
                        break;
                    }
                }
            case SV_ARRAY_S1D:
                {
                    switch(UTL_SV_Helpers::GetVarType(value))
                    {
                    case SV_FLOAT:
                        {
                            const FloatS1D &sv = static_cast<const FloatS1D &>(value);
                            int len = sv.GetSize();
                            if (len > 0) {
                                double rv = sv[0];
                                if (((len == 1) || (sv == rv)) && (rv != UTL_VOID_VALUE)) {
                                    val = _r4(rv);
                                    return true;
                                }
                            }
                        }
                        break;
                    case SV_INT:
                        {
                            const IntS1D &sv = static_cast<const IntS1D &>(value);
                            int len = sv.GetSize();
                            if (len > 0) {
                                int rv = sv[0];
                                if (((len == 1) || (sv == rv)) && (rv != UTL_VOID_VALUE)) {
                                    val = _r4(rv);
                                    return true;
                                }
                            }
                        }
                        break;
                    case SV_UINT:
                        {
                            const UnsignedS1D &sv = static_cast<const UnsignedS1D &>(value);
                            int len = sv.GetSize();
                            if (len > 0) {
                                unsigned int rv = sv[0];
                                if (((len == 1) || (sv == rv)) && (rv != UTL_VOID_VALUE)) {
                                            val = _r4(rv);
                                    return true;
                                }
                            }
                        }
                        break;
                    default:
                        break;
                    }
                }
                default: break;
            }
        }
        val = 0.0;
        return false;
    }
}
using LTXC::GetR4FromBasicVar;
namespace {
static double TwoDoubleLSBs = 0.9999999999995;  // See SPR 164198

static struct {
    double Val;
    _i1 Exp;
} STDFScales[] = {
    { 1e12*TwoDoubleLSBs,       -12 },
    { 1e9*TwoDoubleLSBs,        -9 },
    { 1e6*TwoDoubleLSBs,        -6 },
    { 1e3*TwoDoubleLSBs,        -3 },
    { 1e0*TwoDoubleLSBs,        0 },
    { 1e-3*TwoDoubleLSBs,       3 },
    { 1e-6*TwoDoubleLSBs,       6 },
    { 1e-9*TwoDoubleLSBs,       9 },
    { 1e-12*TwoDoubleLSBs,      12 },
    { 1e-15*TwoDoubleLSBs,      15 }
};
}
namespace LTXC
{
    bool GetSTDFScale(const FloatS &scale, _i1 &sc)
    {
        if (scale != UTL_VOID) {
            double val = fabs((double)scale);
            if (val == 0.0)
               sc = 0;
            else {
                sc = STDFScales[(sizeof(STDFScales)/sizeof(STDFScales[0])) - 1].Exp;
                for (int ii = 0; ii < sizeof(STDFScales)/sizeof(STDFScales[0]); ii++) {
                    if (val >= STDFScales[ii].Val) {
                        sc = STDFScales[ii].Exp;
                        break;
                    }
                }

            }
            return true;
        }
        return false;
    }
}
using LTXC::GetSTDFScale;

void STDFV4_PTR::
SetResult(const TMResultS &res, const BasicVar &value, const FloatS &scale, const StringS &format)
{
    // SPR146604
    // For STDFV4_PTR when the value is: 
    // UTL_VOID or UTL_VOID_VALUE: Bit 1 of the TEST_FLG field should be set, Bit 6 should be set, and Bit 7 should be reset (Pass). 
    // UTL_FAIL_VALUE: Bit 1 of the TEST_FLG field should be set, Bit 6 should be reset, and Bit 8 should be set (Fail).

    // These flags are set by the if(res == TM_PASS) and else if (res == TM_FAIL) statements

    PTR_struct &ptr = Ptr -> Get<PTR_struct>();
    ptr.TEST_FLG |= 0xF0; // 11110000
    if (res == TM_PASS)
        ptr.TEST_FLG &= 0x3F;         // 00111111 test executed, pass/fail valid, pass
    else if (res == TM_FAIL)
        ptr.TEST_FLG &= 0xBF;         // 10111111 test executed, pass/fail valid, fail
    else if (res == TM_NOTEST)
        ptr.TEST_FLG &= 0x7F;         // 'pass', but not really as test 'completed' with no pass/fail (ie notest)
    _r4 val = 0.0;
    ptr.TEST_FLG |= 0x02; // 00000010
    if (GetR4FromBasicVar(value, val))
        ptr.TEST_FLG &= 0xC4; // 11000100
    ptr.RESULT = val;
    if (ptr.RES_SCAL != 2) {     // If value is already set to 2, it was done so in SetUnits
        _i1 sc = 0;
        if (scale != UTL_VOID)
            GetSTDFScale(scale, sc);
        else if ((value != UTL_VOID) && (UTL_SV_Helpers::GetVarType(value) == SV_FLOAT) && (UTL_SV_Helpers::GetVarConfig(value) == SV_SCALAR_S)) {
            const FloatS &fv = static_cast<const FloatS &>(value);
            if (fv.GetUnits().Length() > 0) {
                if ((EV_CURTP -> get_limit_scale_level() > 0) && (fv.GetUnits()[0] == '%'))
                    sc = 2;
                else
                    GetSTDFScale(fv.GetUnitRange(), sc);
            }
            else
                GetSTDFScale((double)fv, sc);
        }
        ptr.RES_SCAL = sc;
    }
    ptr.OPT_FLAG.reset(0);
    ptr.C_RESFMT = (const char *)format;
}

void STDFV4_PTR::
SetLimit(PTR_Limit which, const BasicVar &value, const FloatS &scale, const StringS &format)
{
    PTR_struct &ptr = Ptr -> Get<PTR_struct>();
    _r4 val = 0.0;
    bool ValidVal = GetR4FromBasicVar(value, val);
    _i1 orig_sc = (which == PTR_LO_LIMIT) ? ptr.LLM_SCAL : (which == PTR_HI_LIMIT) ? ptr.HLM_SCAL : 0;
    _i1 sc = 0;
    if (orig_sc != 2) {     // If value is already set to 2, it was done so in SetUnits
        if (scale != UTL_VOID)
            GetSTDFScale(scale, sc);
        else if ((value != UTL_VOID) && (UTL_SV_Helpers::GetVarType(value) == SV_FLOAT) && (UTL_SV_Helpers::GetVarConfig(value) == SV_SCALAR_S)) {
            const FloatS &fv = static_cast<const FloatS &>(value);
            if (fv.GetUnits().Length() > 0) {
                if ((EV_CURTP -> get_limit_scale_level() > 0) && (fv.GetUnits()[0] == '%'))
                    sc = 2;
                else
                    GetSTDFScale(fv.GetUnitRange(), sc);
            }
            else
                GetSTDFScale((double)fv, sc);
        }
    }
    else
        sc = orig_sc;
    switch(which) {
    case PTR_LO_LIMIT:
        ptr.LO_LIMIT = val;
        if (ValidVal) {
            ptr.OPT_FLAG.reset(4);
            ptr.OPT_FLAG.reset(6);
        }
        else {
            ptr.OPT_FLAG.set(4);
            ptr.OPT_FLAG.set(6);
        }
        ptr.LLM_SCAL = sc;
        ptr.C_LLMFMT = (const char *)format;
        break;
    case PTR_HI_LIMIT:
        ptr.HI_LIMIT = val;
        if (ValidVal) {
            ptr.OPT_FLAG.reset(5);
            ptr.OPT_FLAG.reset(7);
        }
        else {
            ptr.OPT_FLAG.set(5);
            ptr.OPT_FLAG.set(7);
        }
        ptr.HLM_SCAL = sc;
        ptr.C_HLMFMT = (const char *)format;
        break;
    default:
        break;
    }
}

void STDFV4_PTR::
SetUnits(const StringS &str)
{
    PTR_struct &ptr = Ptr -> Get<PTR_struct>();
    ptr.UNITS = (const char *)str;
    if ((EV_CURTP -> get_limit_scale_level() > 0) && (str.Length() > 0) && (str[0] == '%')) {
        ptr.RES_SCAL = 2;
        ptr.HLM_SCAL = 2;
        ptr.LLM_SCAL = 2;
    }
}

void STDFV4_PTR::
SetSpecs(const BasicVar &lo_spec, const BasicVar &hi_spec)
{
    PTR_struct &ptr = Ptr -> Get<PTR_struct>();
    _r4 val = 0.0;
    if (GetR4FromBasicVar(lo_spec, val))
        ptr.OPT_FLAG.reset(2);
    else
        ptr.OPT_FLAG.set(2);
    ptr.LO_SPEC = val;
    if (GetR4FromBasicVar(hi_spec, val))
        ptr.OPT_FLAG.reset(3);
    else
        ptr.OPT_FLAG.set(3);
    ptr.HI_SPEC = val;
}

void STDFV4_PTR::
SetTestFlag(PTR_TestFlag flag, bool set_to_one)
{
    PTR_struct &ptr = Ptr -> Get<PTR_struct>();
    if (set_to_one)
        ptr.TEST_FLG |= flag;
    else
        ptr.TEST_FLG &= ~flag;
}

void STDFV4_PTR::
SetParmFlag(PTR_ParmFlag flag, bool set_to_one)
{
    PTR_struct &ptr = Ptr -> Get<PTR_struct>();
    if (set_to_one)
        ptr.PARM_FLG |= flag;
    else
        ptr.PARM_FLG &= ~flag;
}

void STDFV4_PTR::
SetOptFlag(PTR_OptFlag bit, bool set_to_one)
{
    PTR_struct &ptr = Ptr -> Get<PTR_struct>();
    if ((bit >= 0) && (bit <= 7)) {
        if (set_to_one)
            ptr.OPT_FLAG.set(bit);
        else
            ptr.OPT_FLAG.reset(bit);
    }
}

// ******** MPR

STDFV4_MPR::
STDFV4_MPR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_MPR)
{
    Reset();
}

STDFV4_MPR::
STDFV4_MPR(const STDFV4_MPR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_MPR::
~STDFV4_MPR()
{
}

STDFV4_MPR &STDFV4_MPR::
operator = (const STDFV4_MPR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_MPR::
Reset()
{
    MPR_struct &mpr = Ptr -> Get<MPR_struct>();
    mpr.TEST_NUM = 0;
    mpr.HEAD_NUM = 1;
    mpr.SITE_NUM = SITE_1;
    mpr.TEST_FLG = 0x52;
    mpr.PARM_FLG = 0xC0;
    mpr.RTN_ICNT = 0;
    mpr.RSLT_CNT = 0;
    mpr.RTN_STAT.clear();
    mpr.RTN_RSLT.clear();
    mpr.TEST_TXT = "";
    mpr.ALARM_ID = "";
    mpr.OPT_FLAG.set();
    mpr.RES_SCAL = 0;
    mpr.LLM_SCAL = 0;
    mpr.HLM_SCAL = 0;
    mpr.LO_LIMIT = 0.0;
    mpr.HI_LIMIT = 0.0;
    mpr.START_IN = 0.0;
    mpr.INCR_IN = 0.0;
    mpr.RTN_INDX.clear();
    mpr.UNITS = "";
    mpr.UNITS_IN = "";
    mpr.C_RESFMT = "";
    mpr.C_LLMFMT = "";
    mpr.C_HLMFMT = "";
    mpr.LO_SPEC = 0.0;
    mpr.HI_SPEC = 0.0;
    Pins = UTL_VOID;
}

void STDFV4_MPR::
SetInfo(unsigned int testid, const StringS &test_text, const StringS &alarm)
{
    MPR_struct &mpr = Ptr -> Get<MPR_struct>();
    mpr.TEST_NUM = testid;
    mpr.TEST_TXT = (const char *)test_text;
    mpr.ALARM_ID = (const char *)alarm;
}

void STDFV4_MPR::
SetContext(SITE site, unsigned int test_head)
{
    MPR_struct &mpr = Ptr -> Get<MPR_struct>();
    mpr.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + test_head;  // SPR 158396
    mpr.SITE_NUM = _u1(site & DL_STDF_SITE_GRP);  // SPR 158396
}

// SPr146604
// For STDFV4_MPR when the value is: 
// UTL_VOID_VALUE: It should not cause an overall fail in the TEST_FLG. The RTN_RSLT for the index should be set to zero. 
// If process_states is true then state for this index should be 0x4 (undetermined). 
// UTL_FAIL_VALUE: It should casue an overall fail in the TEST_FLG. The RTN_RSLT for the index should be set to zero. 
// If process_states is true then state for this index should be 0x7 (fail midband). 
namespace {
// Helper - returns true if the value is NOT UTL_VOID/FAIL_VALUE
template<class T>
bool MPR_CheckForVoidFailValue(const T & val, MPR_struct & mpr, int ii, bool process_states)
{
    if (val == UTL_VOID_VALUE) // Add UTL_FAIL_VALUE later
    {
        mpr.RTN_RSLT[ii] = 0;
        if (process_states)
        {
            if (ii & 1)
                mpr.RTN_STAT[ii/2].second = 0x4; // 0x7 if UTL_FAIL_VALUE - update for 4.1.X
            else
                mpr.RTN_STAT[ii/2].first = 0x4; // 0x7 if UTL_FAIL_VALUE - update for 4.1.X
        }
        return false;
    }
    return true;
}
}
void STDFV4_MPR::
SetResult(const PinML &pins, const TMResultS1D &res, const BasicVar &value, bool process_states, const FloatS &scale, const StringS &format)
{

    MPR_struct &mpr = Ptr -> Get<MPR_struct>();
    Pins = pins;
    int rlen = res.GetSize();
    int plen = pins.GetNumPins();
    mpr.RTN_STAT.clear();
    mpr.RTN_ICNT = 0;
    if (rlen > 0) {
        mpr.TEST_FLG |= 0xF2; // 11110010
        if (res == TM_PASS)                     // all must be equal to PASS for overall pass to be true
            mpr.TEST_FLG &= 0x3F;             // 00111111 test executed, pass/fail valid, pass
        else if (res.AnyEqual(TM_FAIL))
            mpr.TEST_FLG &= 0xBF;             // 10111111 test executed, pass/fail valid, fail
        if (process_states) {
            mpr.RTN_ICNT = rlen;
            _n1 init_n1;
            init_n1._byte = 0x55;
            mpr.RTN_STAT.resize((rlen + 1)/2, init_n1);
            for (int ii = 0; ii < rlen; ii++) {
                if (res[ii] == TM_PASS || res[ii] == TM_NOTEST) {
                    if (ii & 1)
                        mpr.RTN_STAT[ii / 2].second = 0x2;
                    else
                        mpr.RTN_STAT[ii / 2].first = 0x2;
                }
            }
        }
    }
    mpr.RSLT_CNT = 0;
    mpr.RTN_RSLT.clear();
    _i1 orig_sc = mpr.RES_SCAL;
    _i1 sc = (orig_sc == 2) ? 2 : 0;    // if orig_sc == 2 it was set to this value in SetUnits()
    if ((value != UTL_VOID) && (UTL_SV_Helpers::GetVarConfig(value) == SV_ARRAY_S1D)) {
        if (UTL_SV_Helpers::GetVarType(value) == SV_FLOAT) {
            mpr.TEST_FLG &= 0xC4;
            const FloatS1D &val = static_cast<const FloatS1D &>(value);
            int vlen = val.GetSize();
            mpr.RSLT_CNT = vlen;
            mpr.RTN_RSLT.resize(vlen, 0.0);
            if (orig_sc != 2) {      // if orig_sc == 2 it was set to this value in SetUnits()
                if (scale != UTL_VOID)
                    GetSTDFScale(scale, sc);
                else if (val.GetUnits().Length() > 0) {
                    if ((EV_CURTP -> get_limit_scale_level() > 0) && (val.GetUnits()[0] == '%'))
                        sc = 2;
                    else
                        GetSTDFScale(val.GetUnitRange(), sc);
                }
                else
                    GetSTDFScale((double)MATH.Min(MATH.Abs(val)), sc);
            }
            for (int ii = 0; ii < vlen; ii++)
                if (MPR_CheckForVoidFailValue(val[ii], mpr, ii, process_states))
                    mpr.RTN_RSLT[ii] = _r4(val[ii]);
        }
        else if (UTL_SV_Helpers::GetVarType(value) == SV_INT) {
            mpr.TEST_FLG &= 0xC4;
            const IntS1D &val = static_cast<const IntS1D &>(value);
            int vlen = val.GetSize();
            mpr.RSLT_CNT = vlen;
            mpr.RTN_RSLT.resize(vlen, 0.0);
            if (orig_sc != 2)       // if orig_sc == 2 it was set to this value in SetUnits()
                if (scale != UTL_VOID)
                    GetSTDFScale(scale, sc);
            for (int ii = 0; ii < vlen; ii++)
                if (MPR_CheckForVoidFailValue(val[ii], mpr, ii, process_states))
                    mpr.RTN_RSLT[ii] = _r4(val[ii]);
        }
        else if (UTL_SV_Helpers::GetVarType(value) == SV_UINT) {
            mpr.TEST_FLG &= 0xC4;
            const UnsignedS1D &val = static_cast<const UnsignedS1D &>(value);
            int vlen = val.GetSize();
            mpr.RSLT_CNT = vlen;
            mpr.RTN_RSLT.resize(vlen, 0.0);
            if (orig_sc != 2)       // if orig_sc == 2 it was set to this value in SetUnits()
                if (scale != UTL_VOID)
                    GetSTDFScale(scale, sc);
            for (int ii = 0; ii < vlen; ii++)
                if (MPR_CheckForVoidFailValue(val[ii], mpr, ii, process_states))
                    mpr.RTN_RSLT[ii] = _r4(val[ii]);
        }
    }
    mpr.OPT_FLAG.reset(0);
    mpr.RES_SCAL = sc;
    mpr.C_RESFMT = (const char *)format;
}

void STDFV4_MPR::
SetLimit(MPR_Limit which, const BasicVar &value, const FloatS &scale, const StringS &format)
{
    MPR_struct &mpr = Ptr -> Get<MPR_struct>();
    _r4 val = 0.0;
    bool ValidVal = GetR4FromBasicVar(value, val);
    _i1 orig_sc = (which == MPR_LO_LIMIT) ? mpr.LLM_SCAL : (which == MPR_HI_LIMIT) ? mpr.HLM_SCAL : 0;
    _i1 sc = (orig_sc == 2) ? 2 : 0;    // if orig_sc == 2 it was set to this value in SetUnits()
    if (orig_sc != 2) {    // if unit starts with percent sign then the scale should be set to 2 no matter what
        if (scale != UTL_VOID)
            GetSTDFScale(scale, sc);
        else if ((value != UTL_VOID) && (UTL_SV_Helpers::GetVarType(value) == SV_FLOAT)) {
            if (UTL_SV_Helpers::GetVarConfig(value) == SV_SCALAR_S) {
                const FloatS &fv = static_cast<const FloatS &>(value);
                if (fv.GetUnits().Length() > 0) {
                    if ((EV_CURTP -> get_limit_scale_level() > 0) && (fv.GetUnits()[0] == '%'))
                        sc = 2;
                    else
                        GetSTDFScale(fv.GetUnitRange(), sc);
                }
                else
                    GetSTDFScale((double)fv, sc);
            }
            else if (UTL_SV_Helpers::GetVarConfig(value) == SV_ARRAY_S1D) {
                const FloatS1D &fv = static_cast<const FloatS1D &>(value);
                if (fv.GetUnits().Length() > 0) {
                    if ((EV_CURTP -> get_limit_scale_level() > 0) && (fv.GetUnits()[0] == '%'))
                        sc = 2;
                    else
                        GetSTDFScale(fv.GetUnitRange(), sc);
                }
                else
                    GetSTDFScale((double)MATH.Min(MATH.Abs(fv)), sc);
            }
        }
    }
    switch(which) {
    case MPR_LO_LIMIT:
        mpr.LO_LIMIT = val;
        if (ValidVal) {
            mpr.OPT_FLAG.reset(4);
            mpr.OPT_FLAG.reset(6);
        }
        else {
            mpr.OPT_FLAG.set(4);
            mpr.OPT_FLAG.set(6);
        }
        mpr.LLM_SCAL = sc;
        mpr.C_LLMFMT = (const char *)format;
        break;
    case MPR_HI_LIMIT:
        mpr.HI_LIMIT = val;
        if (ValidVal) {
            mpr.OPT_FLAG.reset(5);
            mpr.OPT_FLAG.reset(7);
        }
        else {
            mpr.OPT_FLAG.set(5);
            mpr.OPT_FLAG.set(7);
        }
        mpr.HLM_SCAL = sc;
        mpr.C_HLMFMT = (const char *)format;
        break;
    default:
        break;
    }
}

void STDFV4_MPR::
SetUnits(const StringS &str)
{
    MPR_struct &mpr = Ptr -> Get<MPR_struct>();
    mpr.UNITS = (const char *)str;
    if ((EV_CURTP -> get_limit_scale_level() > 0) && (str.Length() > 0) && (str[0] == '%')) {
        mpr.RES_SCAL = 2;
        mpr.HLM_SCAL = 2;
        mpr.LLM_SCAL = 2;
    }
}

void STDFV4_MPR::
SetInput(const FloatS &start, const FloatS &inc_value, const StringS &input_units)
{
    MPR_struct &mpr = Ptr -> Get<MPR_struct>();
    mpr.START_IN = 0.0;
    mpr.INCR_IN = 0.0;
    if (start != UTL_VOID)
        mpr.START_IN = _r4((double)start);
    if (inc_value != UTL_VOID)
        mpr.INCR_IN = _r4((double)inc_value);
    mpr.UNITS_IN = (const char *)input_units;
}

void STDFV4_MPR::
SetSpecs(const BasicVar &lo_spec, const BasicVar &hi_spec)
{
    MPR_struct &mpr = Ptr -> Get<MPR_struct>();
    _r4 val = 0.0;
    if (GetR4FromBasicVar(lo_spec, val))
        mpr.OPT_FLAG.reset(2);
    else
        mpr.OPT_FLAG.set(2);
    mpr.LO_SPEC = val;
    if (GetR4FromBasicVar(hi_spec, val))
        mpr.OPT_FLAG.reset(3);
    else
        mpr.OPT_FLAG.set(3);
    mpr.HI_SPEC = val;
}

void STDFV4_MPR::
SetTestFlag(MPR_TestFlag flag, bool set_to_one)
{
    MPR_struct &mpr = Ptr -> Get<MPR_struct>();
    if (set_to_one)
        mpr.TEST_FLG |= flag;
    else
        mpr.TEST_FLG &= ~flag;
}

void STDFV4_MPR::
SetParmFlag(MPR_ParmFlag flag, bool set_to_one)
{
    MPR_struct &mpr = Ptr -> Get<MPR_struct>();
    if (set_to_one)
        mpr.PARM_FLG |= flag;
    else
        mpr.PARM_FLG &= ~flag;
}

// ******** FTR

STDFV4_FTR::
STDFV4_FTR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_FTR)
{
    Reset();
}

STDFV4_FTR::
STDFV4_FTR(const STDFV4_FTR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_FTR::
~STDFV4_FTR()
{
}

STDFV4_FTR &STDFV4_FTR::
operator = (const STDFV4_FTR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_FTR::
Reset()
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    ftr.TEST_NUM = 0;
    ftr.HEAD_NUM = 1;
    ftr.SITE_NUM = SITE_1;
    ftr.TEST_FLG = 0xFD; // Bit_1 needs to be 0
    ftr.OPT_FLAG.set();
    ftr.CYCL_CNT = 0;
    ftr.REL_VADR = 0;
    ftr.REPT_CNT = 0;
    ftr.NUM_FAIL = 0;
    ftr.XFAIL_AD = 0;
    ftr.YFAIL_AD = 0;
    ftr.VECT_OFF = 0;
    ftr.RTN_ICNT = 0;
    ftr.PGM_ICNT = 0;
    ftr.RTN_INDX.clear();
    ftr.RTN_STAT.clear();
    ftr.PGM_INDX.clear();
    ftr.PGM_STAT.clear();
    ftr.FAIL_PIN.clear();
    ftr.VECT_NAM = "";
    ftr.TIME_SET = "";
    ftr.OP_CODE = "";
    ftr.TEST_TXT = "";
    ftr.ALARM_ID = "";
    ftr.PROG_TXT = "";
    ftr.RSLT_TXT = "";
    ftr.PATG_NUM = 255;
    ftr.SPIN_MAP.clear();
    RtnPins = UTL_VOID;
    ProgPins = UTL_VOID;
    FailStat = UTL_VOID;
}

void STDFV4_FTR::
SetInfo(unsigned int testid, const StringS &test_text, const StringS &alarm)
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    ftr.TEST_NUM = testid;
    ftr.TEST_TXT = (const char *)test_text;
    ftr.ALARM_ID = (const char *)alarm;
    if (alarm.Length() < 1)
        ftr.TEST_FLG &= 0xFE;
}

void STDFV4_FTR::
SetContext(SITE site, unsigned int test_head)
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    ftr.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + test_head;  // SPR 158396
    ftr.SITE_NUM = _u1(site & DL_STDF_SITE_GRP);  // SPR 158396
}

void STDFV4_FTR::
SetVector(const UnsignedS &cycle, const UnsignedS &vec, const UnsignedS &rpt, const UnsignedS &vec_off)
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    ftr.OPT_FLAG.set(CYCL_CNT_INVALID);
    if (cycle != UTL_VOID) {
        ftr.CYCL_CNT = (unsigned int)cycle;
        ftr.OPT_FLAG.reset(CYCL_CNT_INVALID);
    }
    ftr.OPT_FLAG.set(REL_VADR_INVALID);
    if (vec != UTL_VOID) {
        ftr.REL_VADR = (unsigned int)vec;
        ftr.OPT_FLAG.reset(REL_VADR_INVALID);
    }
    ftr.OPT_FLAG.set(REPT_CNT_INVALID);
    if (rpt != UTL_VOID) {
        ftr.REPT_CNT = (unsigned int)rpt;
        ftr.OPT_FLAG.reset(REPT_CNT_INVALID);
    }
    ftr.OPT_FLAG.set(VECT_OFF_INVALID);
    if (vec_off != UTL_VOID) {
        ftr.VECT_OFF = (unsigned int)vec_off;
        ftr.OPT_FLAG.reset(VECT_OFF_INVALID);
    }
}

void STDFV4_FTR::
SetFailInfo(const TMResultS &result, const UnsignedS &nfails, const IntS &xaddr, const IntS &yaddr)
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    ftr.TEST_FLG |= 0xFC;
    if (result == TM_PASS)
        ftr.TEST_FLG &= 0x3;
    else if (result == TM_FAIL)
        ftr.TEST_FLG &= 0x83;
    ftr.OPT_FLAG.set(NUM_FAIL_INVALID);
    if (nfails != UTL_VOID) {
        ftr.NUM_FAIL = (unsigned int)nfails;
        ftr.OPT_FLAG.reset(NUM_FAIL_INVALID);
    }
    ftr.OPT_FLAG.set(XYFAIL_AD_INVALID);
    ftr.XFAIL_AD = -1;
    ftr.YFAIL_AD = -1;
    if (xaddr != UTL_VOID) {
        ftr.XFAIL_AD = (int)xaddr;
        ftr.OPT_FLAG.reset(XYFAIL_AD_INVALID);
    }
    if (yaddr != UTL_VOID) {
        ftr.YFAIL_AD = (int)yaddr;
        ftr.OPT_FLAG.reset(XYFAIL_AD_INVALID);
    }
}

void STDFV4_FTR::
SetReturn(const PinML &pins, const StringS &pin_info, const std::vector<FTR_RetState> &lookup, const StringS &text, bool set_fails, bool set_stat)
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    RtnPins = pins;
    ftr.RTN_STAT.clear();
    ftr.FAIL_PIN.clear();
    FailStat = UTL_VOID;
    int npins = pins.GetNumPins();
    int info_len = pin_info.Length();
    if (npins < info_len)
        npins = info_len;
    ftr.RTN_ICNT = 0;
    if (npins > 0) {
        int lu_size = lookup.size();
        const char *str = (const char *)pin_info;
        if (set_stat) {
            _n1 init_n1;
            init_n1.first = RET_UN;
            init_n1.second = RET_UN;
            ftr.RTN_ICNT = npins;
            ftr.RTN_STAT.resize((npins + 1) / 2, init_n1);
        }
        if (set_fails)
            FailStat.Resize(npins, false);
        for (int ii = 0; ii < npins; ii++) {
            char i1 = str[ii];
            if ((i1 >= 0) && (i1 < lu_size)) {
                FTR_RetState state = lookup[i1];
                if (state < NO_RET_STATE) {
                    if (set_stat) {
                        if (ii & 1)
                            ftr.RTN_STAT[ii / 2].second = state;
                        else
                            ftr.RTN_STAT[ii / 2].first = state;
                    }
                    if (set_fails && (state >= RET_FAIL_LO) && (state <= RET_FAIL_GL))
                        FailStat[ii] = true;
                }
            }
        }
    }
    ftr.RSLT_TXT = (const char *)text;
}

void STDFV4_FTR::
SetReturn(const PinML &pins, const std::vector<FTR_RetState> &pin_info, const StringS &text, bool set_stat, bool set_fails)
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    RtnPins = pins;
    ftr.RTN_STAT.clear();
    ftr.FAIL_PIN.clear();
    FailStat = UTL_VOID;
    int npins = pins.GetNumPins();
    int info_len = pin_info.size();
    if (npins < info_len)
        npins = info_len;
    ftr.RTN_ICNT = 0;
    if (npins > 0) {
        if (set_stat) {
            _n1 init_n1;
            init_n1.first = RET_UN;
            init_n1.second = RET_UN;
            ftr.RTN_ICNT = npins;
            ftr.RTN_STAT.resize((npins + 1) / 2, init_n1);
        }
        if (set_fails)
            FailStat.Resize(npins, false);
        for (int ii = 0; ii < npins; ii++) {
            FTR_RetState state = pin_info[ii];
            if (state < NO_RET_STATE) {
                if (set_stat) {
                    if (ii & 1)
                        ftr.RTN_STAT[ii / 2].second = state;
                    else
                        ftr.RTN_STAT[ii / 2].first = state;
                }
                if (set_fails && (state >= RET_FAIL_LO) && (state <= RET_FAIL_GL))
                    FailStat[ii] = true;
            }
        }
    }
    ftr.RSLT_TXT = (const char *)text;
}

void STDFV4_FTR::
SetStates(const PinML &pins, const StringS &pin_info, const std::vector<FTR_ProgState> &lookup, const StringS &text)
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    ProgPins = pins;
    ftr.PGM_STAT.clear();
    int npins = pins.GetNumPins();
    int info_len = pin_info.Length();
    if (npins < info_len)
        npins = info_len;
    ftr.PGM_ICNT = npins;
    if (npins > 0) {
        int lu_size = lookup.size();
        const char *str = (const char *)pin_info;
        _n1 init_n1;
        init_n1.first = NO_CARE;
        init_n1.second = NO_CARE;
        ftr.PGM_STAT.resize((npins + 1) / 2, init_n1);
        for (int ii = 0; ii < npins; ii++) {
            char i1 = str[ii];
            if ((i1 >= 0) && (i1 < lu_size)) {
                FTR_ProgState state = lookup[i1];
                if (state < NO_PROG_STATE) {
                    if (ii & 1)
                        ftr.PGM_STAT[ii / 2].second = state;
                    else
                        ftr.PGM_STAT[ii / 2].first = state;
                }
            }
        }
    }
    ftr.PROG_TXT = (const char *)text;
}

void STDFV4_FTR::
SetStates(const PinML &pins, const std::vector<FTR_ProgState> &pin_info, const StringS &text)
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    ProgPins = pins;
    ftr.PGM_STAT.clear();
    int npins = pins.GetNumPins();
    int info_len = pin_info.size();
    if (npins < info_len)
        npins = info_len;
    ftr.PGM_ICNT = npins;
    if (npins > 0) {
        _n1 init_n1;
        init_n1.first = NO_CARE;
        init_n1.second = NO_CARE;
        ftr.PGM_STAT.resize((npins + 1) / 2, init_n1);
        for (int ii = 0; ii < npins; ii++) {
            FTR_ProgState state = pin_info[ii];
            if (state < NO_PROG_STATE) {
                if (ii & 1)
                    ftr.PGM_STAT[ii / 2].second = state;
                else
                    ftr.PGM_STAT[ii / 2].first = state;
            }
        }
    }
    ftr.PROG_TXT = (const char *)text;
}

void STDFV4_FTR::
SetPatInfo(const StringS &pat, const StringS &time_set, const StringS &op_code, const IntS &pat_gen)
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    ftr.VECT_NAM = (const char *)pat;
    ftr.TIME_SET = (const char *)time_set;
    ftr.OP_CODE = (const char *)op_code;
    ftr.PATG_NUM = (pat_gen != UTL_VOID) ? (int)pat_gen : 255;
}

namespace
{
    struct FTRReturnStateData
    {
        std::vector<_n1> RTN_STAT;
        std::vector<_n1> PGM_STAT;
        _u2 RTN_ICNT;
        _u2 PGM_ICNT;
        BoolS1D FailStat;
    };

    void CalculateFTRReturnStateDataHelper(FTRReturnStateData & ret, int & rtnOffs, int & failOffs, int & pgmOffs, SITE site,
                                           int cycle_index, const DigitalPatternPinStruct & PPI, const std::vector<STDFV4_FTR::FTR_RetState> & ret_lu,
                                           const std::vector<STDFV4_FTR::FTR_ProgState> & state_lu,  bool set_fails, bool set_stat, bool set_prog,
                                           std::vector<int> & hdr_indexes, std::vector<bool> & pat_header, int si, StringS & DLC, int npins, bool headerGood)
    {
        if (si >= hdr_indexes.size())
            return;
        int hsi = hdr_indexes[si];
        if (hsi >= PPI.HeaderPins.GetSize())
            return;
        const PinML HPins = PPI.HeaderPins[hsi];

        int nhpins = HPins.GetNumPins();

        for (int ii = 0; ii < nhpins; ii++)
        {
            char i1 = '.';
            if (headerGood)
            {
                int pos = PPI.Pins.Find(HPins[ii]);
                if ((pos >= 0) && (pos < npins))
                    i1 = pat_header[si] ? DLC[pos] : '?'; // if header was less than -1 then show ? character
            }
            else
            {
                i1 = DLC[ii];
            }
            if ((i1 >= 0) && (i1 < ret_lu.size()))
            {
                STDFV4_FTR::FTR_RetState retState = ret_lu[i1];
                if (retState < STDFV4_FTR::FTR_RetState::NO_RET_STATE)
                {
                    if (set_stat)
                    {
                        if (ii & 1)
                            ret.RTN_STAT[rtnOffs++ / 2].second = retState;
                        else
                            ret.RTN_STAT[rtnOffs++ / 2].first = retState;
                    }
                    if (set_fails && (retState >= STDFV4_FTR::FTR_RetState::RET_FAIL_LO) && (retState <= STDFV4_FTR::FTR_RetState::RET_FAIL_GL))
                        ret.FailStat[failOffs++] = true;
                }
            }
            if (set_prog && (i1 >= 0) && (i1 < state_lu.size()))
            {
                STDFV4_FTR::FTR_ProgState progState = state_lu[i1];
                if (progState < STDFV4_FTR::FTR_ProgState::NO_PROG_STATE)
                {
                    if (ii & 1)
                        ret.PGM_STAT[pgmOffs++ / 2].second = progState;
                    else
                        ret.PGM_STAT[pgmOffs++ / 2].first = progState;
                }
            }
        }
    };

    FTRReturnStateData CalculateFTRReturnStateData(SITE site, int cycle_index, const DigitalPatternPinStruct & PPI, const std::vector<STDFV4_FTR::FTR_RetState> & ret_lu,
                                                   const std::vector<STDFV4_FTR::FTR_ProgState> & state_lu, bool set_fails, bool set_stat, bool set_prog)
    {
        FTRReturnStateData ret = FTRReturnStateData();
        StringS DLC = PPI.DatalogChar[site][cycle_index];
        int npins = DLC.Length();
        _n1 init_n1;
        init_n1.first = STDFV4_FTR::RET_UN;
        init_n1.second = STDFV4_FTR::RET_UN;
        if (set_stat)
            ret.RTN_STAT.resize((npins + 1) / 2, init_n1);
        if (set_prog)
            ret.PGM_STAT.resize((npins + 1) / 2, init_n1);
        ret.FailStat = UTL_VOID;

        int rtnOffs = 0;
        int failOffs = 0;
        int pgmOffs = 0;

        if (set_fails)
            ret.FailStat.Resize(npins, false);
        
        if ((cycle_index >= 0) && (cycle_index < PPI.NumRecords[site]) && (cycle_index < PPI.HeaderPinIndex[site].GetSize(0)) &&
            (PPI.HeaderPinIndex[site][cycle_index].GetSize(1) > 0) && PPI.Pins.Valid())
        {
            int nslice = PPI.HeaderPinIndex[site].GetSize(1);
            std::vector<int> hdr_indexes(nslice, -1);
            std::vector<bool> pat_header(nslice, true);
            bool hdrs_good = true;
            int si;
            for (si = 0; si < nslice; si++)
            {
                int hdr_index = PPI.HeaderPinIndex[site][cycle_index][si];
                if (hdr_index <= ~1) // See UTLBurstSupport.cpp's AddHeaderPins, "return ones complement of index indicating pins did not come from pattern"
                {
                    hdr_index = ~hdr_index;
                    pat_header[si] = false;
                }
                if ((hdr_index >= 1) && (hdr_index < PPI.HeaderPins.GetSize()) && PPI.HeaderPins[hdr_index].Valid()) 		// unique signal header pins
                    hdr_indexes[si] = hdr_index;
                else {
                    hdrs_good = false;
                    // If there are no header pins, use the default pin group defined in the pattern,
                    // PPI.HeaderPins will contain PPI.Pins in index 0.
                    hdr_indexes[si] = 0;
                }
            }
            if (hdrs_good)
            {
                std::set<int> hdrs_done;
                for (si = 0; si < nslice; si++)
                {
                    if (hdrs_done.find(hdr_indexes[si]) == hdrs_done.end())
                    {
                        hdrs_done.insert(hdr_indexes[si]);
                        CalculateFTRReturnStateDataHelper(ret, rtnOffs, failOffs, pgmOffs, site, cycle_index, PPI, ret_lu, state_lu, set_fails, set_stat,
                                                          set_prog, hdr_indexes, pat_header, si, DLC, npins, true);
                    }
                }
        	}
        	else
            {
                CalculateFTRReturnStateDataHelper(ret, rtnOffs, failOffs, pgmOffs, site, cycle_index, PPI, ret_lu, state_lu, set_fails, set_stat, set_prog, 
                                                  hdr_indexes, pat_header, 0, DLC, npins, false);
            }
        }

        if (set_stat)
        {
            ret.RTN_STAT.resize((rtnOffs + 1) / 2);
            ret.RTN_ICNT = rtnOffs;
        }
        if (set_prog)
        {
            ret.PGM_STAT.resize((pgmOffs + 1) / 2);
            ret.PGM_ICNT = pgmOffs;
        }
        return ret;
    }
}

bool STDFV4_FTR::
SetFTRInfo(SITE site, int findex, const DigitalPatternInfoStruct &PI, const DigitalPatternPinStruct &PPI, 
           const std::vector<FTR_RetState> &ret_lu, const std::vector<FTR_ProgState> &state_lu,
           bool set_fails, bool set_return, bool set_prog)
{
    FTR_struct &ftr = Ptr -> Get<FTR_struct>();
    if ((findex >= 0) && (findex < PI.NumRecords[site])) {
        SetContext(site);
        SetVector(UnsignedS(PI.Count[site][findex]), UnsignedS(PI.VecOffset[site][findex]));
        StringS ptext = UTL_VOID;
        if (PI.ScanRegister[site][findex] >= 0)
            IO.Print(ptext, "Scan %d, Bit %d", IntS(PI.ScanRegister[site][findex]), IntS(PI.ScanBit[site][findex]));
        SetPatInfo(PI.PatternObject[site][findex].GetName());
        if (findex < PPI.NumRecords[site]) {
            SetFailInfo(PI.Result[site], PPI.FailingPinsCount[site][findex]);

            PinML HPins = UTL_VOID;
            int nslice = PPI.HeaderPinIndex[site].GetSize(1);
            if (nslice == 1) {
                if (PPI.HeaderPinIndex[site][findex][0] >= 0)
                    HPins = PPI.HeaderPins[PPI.HeaderPinIndex[site][findex][0]];
            }
            else if (nslice > 1) {			// MTD support
                for (int si = 0; si < nslice; si++) {
                    if (PPI.HeaderPinIndex[site][findex][si] >= 0)
                        HPins += PPI.HeaderPins[PPI.HeaderPinIndex[site][findex][si]];
                    else {
                        HPins = UTL_VOID;
                        break;
                    }
                }
            }

            FTRReturnStateData ret = CalculateFTRReturnStateData(site, findex, PPI, ret_lu, state_lu, set_fails, set_return, set_prog);
            if (set_return) {
                ftr.RTN_STAT.swap(ret.RTN_STAT);
                ftr.RTN_ICNT = ret.RTN_ICNT;
            }

            // RtnPins is used both by FailStat and RTN_INDX:
            if (set_return || set_fails)
                RtnPins = HPins;
            else
                RtnPins = UTL_VOID;

            if (set_prog) {
                ftr.PGM_STAT.swap(ret.PGM_STAT);
                ftr.PGM_ICNT = ret.PGM_ICNT;
                ProgPins = HPins;
            }
            else
                ProgPins = UTL_VOID;

            ftr.RSLT_TXT = (const char *)StringS(UTL_VOID);
            ftr.PROG_TXT = (const char *)ptext;
            
            FailStat = ret.FailStat;
        }
        else {
            SetFailInfo(PI.Result[site], UTL_VOID);
            ftr.PROG_TXT = (const char *)ptext;
            ftr.RTN_STAT.clear();
            ftr.RTN_ICNT = 0;
            ftr.FAIL_PIN.clear();
            RtnPins = UTL_VOID;
            FailStat = UTL_VOID;
            ftr.PGM_STAT.clear();
            ftr.PGM_ICNT = 0;
            ProgPins = UTL_VOID;
        }
        return true;
    }
    return false;
}


// ******** STR

STDFV4_STR::
STDFV4_STR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_STR), Site(NO_SITES), Pins(), FailingPins()
{
}

STDFV4_STR::
STDFV4_STR(const STDFV4_STR &ot) : STDFV4_BaseRecord(ot), Site(ot.Site), Pins(ot.Pins), FailingPins(ot.FailingPins)
{
}

STDFV4_STR::
~STDFV4_STR()
{
}

STDFV4_STR &STDFV4_STR::
operator = (const STDFV4_STR &ot)
{
    Site = ot.Site;
    Pins = ot.Pins;
    FailingPins = ot.FailingPins;
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_STR::
SetContext(unsigned int testid, SITE site, const StringS &test_text, int head)
{
    Site = site;
    STR_struct &rec = Ptr -> Get<STR_struct>();
    rec.CONT_FLG = 0;
    rec.TEST_NUM = testid;
    rec.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + head;  // SPR 158396
    rec.SITE_NUM = _u1(site & DL_STDF_SITE_GRP);  // SPR 158396
    rec.TEST_TXT = (const char *)test_text;
}

void STDFV4_STR::
SetSTRInfo(int psr_ref, const DigitalScanInfoStruct &info, ScanTestMode mode)
{
    int ii;
    STR_struct &rec = Ptr -> Get<STR_struct>();
    Pins = info.Pins;
    rec.PSR_REF = psr_ref;
    int nrecs = info.NumRecords[Site];
    rec.TEST_FLG = (nrecs > 0) ? 0x80 : 0x0;
    rec.LOG_TYP = "SFP";
    rec.Z_VAL = 3;            // Z = Z
    rec.CYC_CNT = info.BurstCount;
    rec.TOTF_CNT = info.TotalFails[Site];
    rec.TOTL_CNT = info.NumRecords[Site];
    rec.CYC_BASE = 0;
    rec.BIT_BASE = 0;
    rec.COND_CNT = 0;
    rec.LIM_CNT = 0;
    rec.CYC_SIZE = 8;
    rec.PMR_SIZE = 2;
    rec.CHN_SIZE = 4;
    rec.PAT_SIZE = 2;
    rec.BIT_SIZE = 4;
    rec.U1_SIZE = 0;
    rec.U2_SIZE = 0;
    rec.U3_SIZE = 0;
    rec.UTX_SIZE = 0;
    rec.CAP_BGN = 32767;
    rec.FMU_FLG = (rec.TOTF_CNT > rec.TOTL_CNT) ? 5 : 9;          // 5 = both MASK_MAP and FAL_MAP, 9 = just MASK_MAP
        // process data
    FailingPins.clear();
    if ((mode == CycleMode) && (nrecs > 0)) {
        const unsigned int *cycles = NULL, *fpins = NULL, *end = NULL;
        info.FailCount[Site].GetPointers(cycles, end);
        info.FailPin[Site].GetPointers(fpins, end);
        StringS EX = info.ExpectAlias[Site];
        rec.CYCO_CNT = nrecs;
        rec.CYC_OFST.resize(nrecs);
        rec.PMR_CNT = nrecs;
        rec.PMR_INDX.resize(nrecs);
        rec.EXP_CNT = nrecs;
        rec.EXP_DATA.resize(nrecs);
        for (ii = 0; ii < nrecs; ii++) {
            rec.CYC_OFST[ii] = cycles[ii];
            rec.PMR_INDX[ii] = fpins[ii];
            FailingPins.insert(fpins[ii]);
            rec.EXP_DATA[ii] = EX[ii];
        }
    }
    else if ((mode == PatternMode) && (nrecs > 0)) {
        std::vector<unsigned int> patc;
        int npats = info.PatternCounts.GetSize();
        unsigned count = 0;
        for (ii = 0; ii < npats; ii++) {
            count += info.PatternCounts[ii];
            patc.push_back(count);
        }
        const unsigned int *cycles = NULL, *fpins = NULL, *uend = NULL;
        const int *sreg = NULL, *sbit = NULL, *iend = NULL;
        info.FailCount[Site].GetPointers(cycles, uend);
        info.FailPin[Site].GetPointers(fpins, uend);
        info.ScanRegister[Site].GetPointers(sreg, iend);
        info.ScanBit[Site].GetPointers(sbit, iend);
        StringS EX = info.ExpectAlias[Site];
        rec.PMR_CNT = nrecs;
        rec.PMR_INDX.resize(nrecs);
        rec.EXP_CNT = nrecs;
        rec.EXP_DATA.resize(nrecs);
        rec.CHN_CNT = nrecs;
        rec.CHN_NUM.resize(nrecs);
        rec.BPOS_CNT = nrecs;
        rec.BIT_POS.resize(nrecs);
        rec.PAT_CNT = nrecs;
        rec.PAT_NUM.resize(nrecs);
        int pnum = 0;
        for (ii = 0; ii < nrecs; ii++) {
            if (cycles[ii] > patc[pnum]) {
               for (; pnum < patc.size(); pnum++)
                  if (cycles[ii] <= patc[pnum])
                      break;
               if (pnum >= patc.size())
                   pnum = patc.size() - 1;
            }
            rec.PMR_INDX[ii] = fpins[ii];
            FailingPins.insert(fpins[ii]);
            rec.EXP_DATA[ii] = EX[ii];
            rec.PAT_NUM[ii] = pnum;
            rec.CHN_NUM[ii] = (sreg[ii] >= 0) ? sreg[ii] : 0;
            rec.BIT_POS[ii] = (sbit[ii] >= 0) ? sbit[ii] : 0;
        }
    }
}

// ******** DTR

STDFV4_DTR::
STDFV4_DTR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_DTR)
{
    DTR_struct &dtr = Ptr -> Get<DTR_struct>();
    dtr.TEXT_DAT.clear();
}

STDFV4_DTR::
STDFV4_DTR(const STDFV4_DTR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_DTR::
~STDFV4_DTR()
{
}

STDFV4_DTR &STDFV4_DTR::
operator = (const STDFV4_DTR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_DTR::
SetText(const StringS &str)
{
    DTR_struct &dtr = Ptr -> Get<DTR_struct>();
    dtr.TEXT_DAT = (const char *)str;
}


// ******** GDR

STDFV4_GDR::
STDFV4_GDR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_GDR)
{
}

STDFV4_GDR::
STDFV4_GDR(const STDFV4_GDR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_GDR::
~STDFV4_GDR()
{
}

STDFV4_GDR &STDFV4_GDR::
operator = (const STDFV4_GDR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

namespace {
template<class T>
struct stdf_type_map
{
    typedef T type;
};
template<> struct stdf_type_map<int> { typedef _i4 type; };
template<> struct stdf_type_map<unsigned> { typedef _u4 type; };
template<> struct stdf_type_map<double> { typedef _r8 type; };
template<> struct stdf_type_map<bool> { typedef _u1 type; };


template<class T>
void GDR_array::PushP(const T & var, int index)
{
    typedef typename stdf_type_map<T>::type type;
    // If index is -1, write to all sites
    if (index < 0)
    {
        for(GDR_struct & gdr : records)
        {
            gdr.GEN_DATA.push_back(type(var));
        }
    }
    // Otherwise, if the index is valid, write to the record for that site
    else if (index < records.size())
    {
        records[index].GEN_DATA.push_back(type(var));
    }
}

template<>
void GDR_array::PushP(const StringS & var, int index)
{
    std::string str = static_cast<const char *>(var);
    PushP(str, index);
}

template<>
void GDR_array::PushP(const Object & var, int index)
{
    PushP(var.GetName(), index);
}

template<class T>
void GDR_array::PushS(const T & var, int index)
{
    typedef typename sv_traits::external_types<T>::types::data_type DT;
    const DT * start = NULL, * end = NULL;
    if (UTL_SV_Helpers::GetPointers(var,start,end))
    {
        for (; start != end; ++start)
        {
            PushP(*start, index);
        }
    }

}

template<>
void GDR_array::PushS(const BasicVar & var, int index)
{
    PushP(var.GetText(), index);
}

template<>
void GDR_array::PushS(const PinM & var, int index)
{
    PushP(var.GetText(), index);
}

template<>
void GDR_array::PushS(const PinML & var, int index)
{
    PushP(var.GetText(), index);

}

// This version of the function is enabled only if the T::CFG is multisite and T is not PinM/PinML
template<class T>
void GDR_array::PushM(const T & var)
{
    if (!multisite)
    {
        // Resize the vector to the number of sites, copying any current content of the first GDR_struct into the other sites
        // If site count is 1, no need to do any resizing
        if (numSites > 1)
            records.resize(numSites, records[0]);
        multisite = true;
    }
    SiteIter it = sites.Begin();
    int index = 0;
    for (; !it.End(); ++it, ++index)
    {
        SITE site = *it;
        PushS(var[site], index);
    }
}


template<SV_TYPE TYPE, SV_CONFIG CFG>
struct GDR_Dispatch_Impl
{
    enum {
        is_pin = (TYPE == SV_PIN),
        multisite = (!is_pin && sv_traits::cfg_traits::is_multi_site<CFG>::value)
    };
    typedef typename sv_traits::types<TYPE,CFG>::external_type EXT_TYPE;
    GDR_Dispatch_Impl(GDR_array & gdr, const BasicVar & var) : gdr(gdr),bv(var)
    {
    }
    template<bool enabled>
    typename boost::enable_if_c<enabled>::type
    execute()
    {
        const EXT_TYPE & ext_var = static_cast<const EXT_TYPE &>(bv);
        gdr.PushM(ext_var);
    }
    template<bool enabled>
    typename boost::disable_if_c<enabled>::type
    execute()
    {
        const EXT_TYPE & ext_var = static_cast<const EXT_TYPE &>(bv);
        gdr.PushS(ext_var);
    }

    void operator()()
    {
        execute<multisite>();
    }
    GDR_array & gdr;
    const BasicVar & bv;
};

struct GDR_Dispatch
{
    GDR_Dispatch(GDR_array & gdr, const BasicVar & var) : gdr(gdr),bv(var)
    {
    }
    template<SV_TYPE TYPE, SV_CONFIG CFG>
    void operator()()
    {
        GDR_Dispatch_Impl<TYPE,CFG>(gdr,bv)();
    }
    GDR_array & gdr;
    const BasicVar & bv;
};

void PushData(GDR_array & gdr, const ArrayOfBasicVar & data)
{
    size_t count = data.GetSize();
    for (size_t it = 0; it < count; ++it)
    {
        const BasicVar var = data[it];
        GDR_Dispatch handler(gdr, var);

        SV_TYPE type = UTL_SV_Helpers::GetVarType(var);
        // Recursively add ArrayOf's
        if (type == SV_ARRAY_OF)
            PushData(gdr, static_cast<const ArrayOfBasicVar&>(var));
        else
                // Otherwise, figure out the type/config and call the above template code - used for compile-time typed code using runtime type info
            SV_DoubleDispatch(type, UTL_SV_Helpers::GetVarConfig(var), handler);
    }
}
}

BoolM STDFV4_GDR::
SetGenericData(const ArrayOfBasicVar &data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.Clear();
    gdr.Resize(1);
    gdr.SetSites(ActiveSites);
    PushData(gdr, data);
    return gdr.Valid();
}


BoolM STDFV4_GDR::
PushBackGenericData(const BasicVar &data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    
    //forward data to PushData if array
    if(UTL_SV_Helpers::GetVarType(data) == SV_ARRAY_OF) 
    {
        PushData(gdr, static_cast<const ArrayOfBasicVar &>(data));
    }
    else 
    {
        GDR_Dispatch handler(gdr, data);
        SV_DoubleDispatch(UTL_SV_Helpers::GetVarType(data), UTL_SV_Helpers::GetVarConfig(data), handler);
    }
    return gdr.Valid();
}


BoolM STDFV4_GDR::  
PushBackU1(unsigned char data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    gdr.PushP(data);
    return gdr.Valid();
}

BoolM STDFV4_GDR::
PushBackU2(unsigned short data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    gdr.PushP(data);
    return gdr.Valid();
}

BoolM STDFV4_GDR::
PushBackU4(unsigned int data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    gdr.PushP(data);
    return gdr.Valid();
}

BoolM STDFV4_GDR::
PushBackI1(signed char data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    gdr.PushP(char(data));
    return gdr.Valid(); 
}
BoolM STDFV4_GDR::
PushBackI2(signed short data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    gdr.PushP(data);
    return gdr.Valid(); 
}

BoolM STDFV4_GDR::
PushBackI4(signed int data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    gdr.PushP(data);
    return gdr.Valid(); 
}

BoolM STDFV4_GDR::
PushBackR4(float data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    gdr.PushP(data);
    return gdr.Valid();
}

BoolM STDFV4_GDR::
PushBackR8(double data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    gdr.PushP(data);
    return gdr.Valid();
}

BoolM STDFV4_GDR::
PushBackCN(const char * data, unsigned char length)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    std::string str(data, static_cast<size_t>(length));
    gdr.PushP(str);
    return gdr.Valid();
}

BoolM STDFV4_GDR::
PushBackBN(const char * data, unsigned char length)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    std::vector<char> bn(data, data + length);
    gdr.PushP(bn);
    return gdr.Valid(); 
}

BoolM STDFV4_GDR::
PushBackDN(const char * data, unsigned short BitCount)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    int byteCount = ceil(float(BitCount)/8);
    _dn dn { data, data + byteCount};
    dn.resize(BitCount, 0); 
    gdr.PushP(dn);
    return gdr.Valid();
}

BoolM STDFV4_GDR::
PushBackN1(char data)
{
    GDR_array &gdr = Ptr -> Get<GDR_array>();
    gdr.ResizeIfRequired(1);
    gdr.PushP(_n1(data));
    return gdr.Valid();
}


// ******** TSR

STDFV4_TSR::
STDFV4_TSR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_TSR)
{
    Reset();
}

STDFV4_TSR::
STDFV4_TSR(const STDFV4_TSR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_TSR::
~STDFV4_TSR()
{
}

STDFV4_TSR &STDFV4_TSR::
operator = (const STDFV4_TSR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_TSR::
Reset()
{
    TSR_struct &tsr = Ptr -> Get<TSR_struct>();
    tsr.HEAD_NUM = 255;
    tsr.SITE_NUM = 255;
    tsr.TEST_TYP = ' ';
    tsr.TEST_NUM = 0;
    tsr.EXEC_CNT = 0xFFFFFFFF;
    tsr.FAIL_CNT = 0xFFFFFFFF;
    tsr.ALRM_CNT = 0xFFFFFFFF;
    tsr.TEST_NAM = "";
    tsr.SEQ_NAME = "";
    tsr.TEST_LBL = "";
    tsr.OPT_FLAG.set();
    tsr.TEST_TIM = 0.0;
    tsr.TEST_MIN = 0.0;
    tsr.TEST_MAX = 0.0;
    tsr.TST_SUMS = 0.0;
    tsr.TST_SQRS = 0.0;
}

void STDFV4_TSR::
SetContext(unsigned int test_head, SITE site)
{
    TSR_struct &tsr = Ptr -> Get<TSR_struct>();
    tsr.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + test_head;  // SPR 158396
    tsr.SITE_NUM = _u1(site & DL_STDF_SITE_GRP);  // SPR 158396
}

void STDFV4_TSR::
SetInfo(unsigned int testid, char test_type, const StringS &test_text, const StringS &test_name, const StringS &seq_name)
{
    TSR_struct &tsr = Ptr -> Get<TSR_struct>();
    tsr.TEST_TYP = test_type;
    tsr.TEST_NUM = testid;
    tsr.TEST_NAM = (const char *)test_name;
    tsr.SEQ_NAME = (const char *)seq_name;
    tsr.TEST_LBL = (const char *)test_text;
}

void STDFV4_TSR::
SetCounts(const UnsignedS & num_exec, const UnsignedS &num_fail, const UnsignedS &num_alarms)
{
    TSR_struct &tsr = Ptr -> Get<TSR_struct>();
    tsr.EXEC_CNT = (unsigned int)num_exec;
    tsr.FAIL_CNT = (unsigned int)num_fail;
    tsr.ALRM_CNT = (unsigned int)num_alarms;
}

void STDFV4_TSR::
SetTestTime(const FloatS &seconds)
{
    TSR_struct &tsr = Ptr -> Get<TSR_struct>();
    if (seconds != UTL_VOID) {
        tsr.TEST_TIM = (double)seconds;
        tsr.OPT_FLAG.reset(2);
    }
    else {
        tsr.TEST_TIM = 0.0;
        tsr.OPT_FLAG.set(2);
    }
}

void STDFV4_TSR::
SetStats(const FloatS &min, const FloatS &max, const FloatS &sums, const FloatS &squares)
{
    TSR_struct &tsr = Ptr -> Get<TSR_struct>();
    if (min != UTL_VOID) {
        tsr.TEST_MIN = (double)min;
        tsr.OPT_FLAG.reset(0);
    }
    else {
        tsr.TEST_MIN = 0.0;
        tsr.OPT_FLAG.set(0);
    }
    if (min != UTL_VOID) {
        tsr.TEST_MAX = (double)max;
        tsr.OPT_FLAG.reset(1);
    }
    else {
        tsr.TEST_MAX = 0.0;
        tsr.OPT_FLAG.set(1);
    }
    if (min != UTL_VOID) {
        tsr.TST_SUMS = (double)sums;
        tsr.OPT_FLAG.reset(4);
    }
    else {
        tsr.TST_SUMS = 0.0;
        tsr.OPT_FLAG.set(4);
    }
    if (min != UTL_VOID) {
        tsr.TST_SQRS = (double)squares;
        tsr.OPT_FLAG.reset(5);
    }
    else {
        tsr.TST_SQRS = 0.0;
        tsr.OPT_FLAG.set(5);
    }
}

// ******** HBR 

STDFV4_HBR::
STDFV4_HBR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_HBR)
{
    Reset();
}

STDFV4_HBR::
STDFV4_HBR(const STDFV4_HBR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_HBR::
~STDFV4_HBR()
{
}

STDFV4_HBR &STDFV4_HBR::
operator = (const STDFV4_HBR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_HBR::
Reset()
{
    HBR_struct &hbr = Ptr -> Get<HBR_struct>();
    hbr.HEAD_NUM = 255;
    hbr.SITE_NUM = SITE_1;
    hbr.HBIN_NUM = 0;
    hbr.HBIN_CNT = 0;
    hbr.HBIN_PF = ' ';
    hbr.HBIN_NAM = "";
}

void STDFV4_HBR::
SetInfo(const UTL::Bin &bin, SITE site)
{
    HBR_struct &hbr = Ptr -> Get<HBR_struct>();
    Reset();
    hbr.HEAD_NUM = (site == NO_SITES) ? 255 : ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + 1;  // SPR 158396
    hbr.SITE_NUM = (site & DL_STDF_SITE_GRP); // SPR 158396
    if (bin.Valid()) {
        hbr.HBIN_NUM = bin.GetBinNumber();
        hbr.HBIN_CNT = (site == NO_SITES) ? bin.GetTotalCount() : bin.GetBinCount()[site];
        BinStatusS stat = bin.GetBinStatus();
        hbr.HBIN_PF = (stat != UTL_VOID) ? ((stat == PASS_BIN) ? 'P' : 'F') : ' ';
    }
}

void STDFV4_HBR::
SetInfo(const UnsignedS &bin_num, const UnsignedS &bin_count, char pass_fail, const StringS &bin_name, unsigned int test_head, SITE site)
{
    HBR_struct &hbr = Ptr -> Get<HBR_struct>();
    hbr.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + test_head;  // SPR 158396
    hbr.SITE_NUM = (site & DL_STDF_SITE_GRP); // SPR 158396
    hbr.HBIN_NUM = (bin_num != UTL_VOID) ? (unsigned int)bin_num : 0;
    hbr.HBIN_CNT = (bin_count != UTL_VOID) ? (unsigned int)bin_count : 0;
    hbr.HBIN_PF = pass_fail;
    hbr.HBIN_NAM = (const char *)bin_name;
}


// ******** SBR

STDFV4_SBR::
STDFV4_SBR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_SBR)
{
    Reset();
}

STDFV4_SBR::
STDFV4_SBR(const STDFV4_SBR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_SBR::
~STDFV4_SBR()
{
}

STDFV4_SBR &STDFV4_SBR::
operator = (const STDFV4_SBR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}

void STDFV4_SBR::
Reset()
{
    SBR_struct &sbr = Ptr -> Get<SBR_struct>();
    sbr.HEAD_NUM = 255;
    sbr.SITE_NUM = SITE_1;
    sbr.SBIN_NUM = 0;
    sbr.SBIN_CNT = 0;
    sbr.SBIN_PF = ' ';
    sbr.SBIN_NAM = "";
}

void STDFV4_SBR::
SetInfo(const UTL::Bin &bin,
 SITE site)
{
    SBR_struct &sbr = Ptr -> Get<SBR_struct>();
    Reset();
    sbr.HEAD_NUM = (site == NO_SITES) ? 255 : ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + 1;  // SPR 158396
    sbr.SITE_NUM = (site & DL_STDF_SITE_GRP);  // SPR 158396
    if (bin.Valid()) {
        sbr.SBIN_NUM = bin.GetSoftBinNumber();
        sbr.SBIN_CNT = (site == NO_SITES) ? bin.GetTotalCount() : bin.GetBinCount()[site];
        BinStatusS stat = bin.GetBinStatus();
        sbr.SBIN_PF = (stat != UTL_VOID) ? ((stat == PASS_BIN) ? 'P' : 'F') : ' ';
        sbr.SBIN_NAM = (const char *)bin.GetName();
    }
}

void STDFV4_SBR::
SetInfo(const UnsignedS &bin_num, const UnsignedS &bin_count, char pass_fail, const StringS &bin_name, unsigned int test_head, SITE site)
{
    SBR_struct &sbr = Ptr -> Get<SBR_struct>();
    sbr.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + test_head;  // SPR 158396
    sbr.SITE_NUM = (site & DL_STDF_SITE_GRP);  // SPR 158396
    sbr.SBIN_NUM = (bin_num != UTL_VOID) ? (unsigned int)bin_num : std::numeric_limits<_u2>::max();
    sbr.SBIN_CNT = (bin_count != UTL_VOID) ? (unsigned int)bin_count : 0xFFFFFFFF;
    sbr.SBIN_PF = pass_fail;
    sbr.SBIN_NAM = (const char *)bin_name;
}

// ******** PCR

STDFV4_PCR::
STDFV4_PCR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_PCR)
{
    Reset();
}

STDFV4_PCR::
STDFV4_PCR(const STDFV4_PCR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_PCR::
~STDFV4_PCR()
{
}

STDFV4_PCR &STDFV4_PCR::
operator = (const STDFV4_PCR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}


void STDFV4_PCR::
Reset()
{
    PCR_struct &pcr = Ptr -> Get<PCR_struct>();
    pcr.HEAD_NUM = 255;
    pcr.SITE_NUM = SITE_1;
    pcr.PART_CNT = 0;
    pcr.RTST_CNT = 0xFFFFFFFF;
    pcr.ABRT_CNT = 0xFFFFFFFF;
    pcr.GOOD_CNT = 0xFFFFFFFF;
    pcr.FUNC_CNT = 0xFFFFFFFF;
}

void STDFV4_PCR::
SetInfo(const UnsignedS &part_count, const UnsignedS &passing_count, const UnsignedS &funct_count, const UnsignedS &retest_count, 
        const UnsignedS &abort_count, unsigned int test_head, SITE site)
{
    PCR_struct &pcr = Ptr -> Get<PCR_struct>();
    pcr.HEAD_NUM = ((site / DL_STDF_MAX_SITE) * DL_STDF_HEAD_SKIP) + test_head;  // SPR 158396
    pcr.SITE_NUM = (site & DL_STDF_SITE_GRP); // SPR 158396
    pcr.PART_CNT = (part_count != UTL_VOID) ? (unsigned int)part_count : 0;
    pcr.RTST_CNT = (retest_count != UTL_VOID) ? (unsigned int)retest_count : 0xFFFFFFFF;
    pcr.ABRT_CNT = (abort_count != UTL_VOID) ? (unsigned int)abort_count : 0xFFFFFFFF;
    pcr.GOOD_CNT = (passing_count != UTL_VOID) ? (unsigned int)passing_count : 0xFFFFFFFF;
    pcr.FUNC_CNT = (funct_count != UTL_VOID) ? (unsigned int)funct_count : 0xFFFFFFFF;
}

// ******** MRR

STDFV4_MRR::
STDFV4_MRR() : STDFV4_BaseRecord(STDFV4_BaseRecord::V4_MRR)
{
    Reset();
}

STDFV4_MRR::
STDFV4_MRR(const STDFV4_MRR &ot) : STDFV4_BaseRecord(ot)
{
}

STDFV4_MRR::
~STDFV4_MRR()
{
}

STDFV4_MRR &STDFV4_MRR::
operator = (const STDFV4_MRR &ot)
{
    STDFV4_BaseRecord::operator = (ot);
    return *this;
}


void STDFV4_MRR::
Reset()
{
    MRR_struct &mrr = Ptr -> Get<MRR_struct>();
    mrr.FINISH_T = 0;
    mrr.DISP_COD = ' ';
    mrr.USR_DESC = "";
    mrr.EXC_DESC = "";
}

void STDFV4_MRR::
SetInfo(const FloatS &finish_time, char disp_code, const StringS &user_desc, const StringS &exec_desc)
{
    MRR_struct &mrr = Ptr -> Get<MRR_struct>();
    mrr.FINISH_T = Getu4Time(finish_time);
    mrr.DISP_COD = disp_code;
    mrr.USR_DESC = (const char *)user_desc;
    mrr.EXC_DESC = (const char *)exec_desc;
}


// ***************************************************************************** 
// STDFV4Stream class

STDFV4Stream::
STDFV4Stream() : Slot(-1)
{
}

STDFV4Stream::
STDFV4Stream(const STDFV4Stream &ot) : Slot(ot.Slot)
{
}

STDFV4Stream::
~STDFV4Stream()
{
}

STDFV4Stream &STDFV4Stream::
operator=(const STDFV4Stream &ot)
{
    Slot = ot.Slot;
    return *this;
}

bool STDFV4Stream::
Valid() const
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[Slot]);
    if (stm)
        return stm->GetEnable();
    return false;
}

bool STDFV4Stream::
NeedFileSetup() const
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[Slot]);
    if (stm)
        return !stm->GetFileSetup();
    return false;
}

bool STDFV4Stream::
NeedWaferSetup() const
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[Slot]);
    if (stm)
        return !stm->GetWaferSetup();
    return false;
}

bool STDFV4Stream::
PartStarted(SITE site) const
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[Slot]);
    if (stm)
        return stm->GetPartStarted(site);
    return false;
}

bool STDFV4Stream::
NeedSummary() const
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[Slot]);
    if (stm)
        return stm->GetNeedSummary();
    return false;
}

void STDFV4Stream::
SetOptimization(OptimizationLevel opt)
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[Slot]);
    if (stm)
        stm->SetOpt(opt);
}

STDFV4Stream::OptimizationLevel STDFV4Stream::
GetOptimization() const
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[Slot]);
    if (stm)
        return stm->GetOpt();
    return STDFV4Stream::STDFOptimization;
}

bool STDFV4Stream::
Write(const STDFV4_BaseRecord &rec)
{
    int pSlot = Slot;
    lcl_STDFV4Stream *stm(StreamTbl::get()[Slot]);
    if (stm) {
        bool do_write = true;
        switch(rec.GetType()) {
        case STDFV4_BaseRecord::V4_MIR:
            stm->SetFileSetup(true);
            break;
        case STDFV4_BaseRecord::V4_WCR:
            stm->SetWaferSetup(true);
            break;
        case STDFV4_BaseRecord::V4_PIR:
            {
                PIR_struct &pir = rec.Ptr -> Get<PIR_struct>();
                if (stm->GetPartStarted(SITE(((pir.HEAD_NUM / DL_STDF_HEAD_SKIP) * DL_STDF_MAX_SITE) + pir.SITE_NUM)) == true)
                {
                    // The previous PRR wasn't found for this site so add it with invalid result flag.
                    STDFV4_PRR PRR;
                    PRR.SetResult(false, false, STDFV4_PRR::NEW_PART, SITE(((pir.HEAD_NUM / DL_STDF_HEAD_SKIP) * DL_STDF_MAX_SITE) + pir.SITE_NUM));
                    stm->Write(PRR);
                }
                stm->SetPartStarted(SITE(((pir.HEAD_NUM / DL_STDF_HEAD_SKIP) * DL_STDF_MAX_SITE) + pir.SITE_NUM), true);
            }
            break;
        case STDFV4_BaseRecord::V4_PRR:
            {
                PRR_struct &prr = rec.Ptr -> Get<PRR_struct>();
                bool just_return = false;
                if (stm->GetPartStarted(SITE(((prr.HEAD_NUM / DL_STDF_HEAD_SKIP) * DL_STDF_MAX_SITE) + prr.SITE_NUM)) == false)
                {
                    // The PIR wasn't found for this site so don't write this PRR record
                    do_write = false; // don't write the PRR if no PIR record.
                }
                stm->SetPartStarted(SITE(((prr.HEAD_NUM / DL_STDF_HEAD_SKIP) * DL_STDF_MAX_SITE) + prr.SITE_NUM), false);
            }
            break;
        case STDFV4_BaseRecord::V4_MPR:
            {
                stm->SetNeedSummary(true);
                MPR_struct &mpr = rec.Ptr -> Get<MPR_struct>();
                const STDFV4_MPR *MPR = static_cast<const STDFV4_MPR *>(&rec);
                mpr.RTN_INDX.clear();
                if ((MPR != NULL) && (MPR -> Pins.Valid())) {                           // need to program all the PMR index information now that we have a context
                    int npins = stm->GetNumPMRPins();
                    int nindex = mpr.RTN_ICNT;
                    if (npins > nindex)
                        npins = nindex;
                    mpr.RTN_INDX.resize(npins, 0);
                    int cnt = 0;
                    for (PinMLIter pi1 = MPR -> Pins.Begin(); !pi1.End(); ++pi1) {
                        if (cnt >= npins)
                            break;
                        int index = stm->GetPMRIndex(*pi1);
                        mpr.RTN_INDX[cnt++] = index;
                    }
                }
            }
            break;
        case STDFV4_BaseRecord::V4_FTR:
            {
                stm->SetNeedSummary(true);
                FTR_struct &ftr = rec.Ptr -> Get<FTR_struct>();
                const STDFV4_FTR *FTR = static_cast<const STDFV4_FTR *>(&rec);
                ftr.RTN_INDX.clear();
                int num_index = 0;
                if ((FTR != NULL) && (FTR -> RtnPins.Valid())) {                                // need to program all the PMR index information now that we have a context
                    int npins = stm->GetNumPMRPins();
                    int nindex = ftr.RTN_ICNT;
                    if (npins > nindex)
                        npins = nindex;
                    ftr.RTN_INDX.resize(npins, 0);
                    int cnt = 0;
                    for (PinMLIter pi1 = FTR -> RtnPins.Begin(); !pi1.End(); ++pi1) {
                        if (cnt >= npins)
                            break;
                        int index = stm->GetPMRIndex(*pi1);
                        if (index >= num_index)
                            num_index = index + 1;
                        ftr.RTN_INDX[cnt++] = index;
                    }
                }
                if ((FTR != NULL) && (FTR -> ProgPins.Valid())) {                               // need to program all the PMR index information now that we have a context
                    int npins = stm->GetNumPMRPins();
                    int nindex = ftr.PGM_ICNT;
                    if (npins > nindex)
                        npins = nindex;
                    ftr.PGM_INDX.resize(npins, 0);
                    int cnt = 0;
                    for (PinMLIter pi1 = FTR -> ProgPins.Begin(); !pi1.End(); ++pi1) {
                        if (cnt >= npins)
                            break;
                        int index = stm->GetPMRIndex(*pi1);
                        ftr.PGM_INDX[cnt++] = index;
                    }
                }
                if ((FTR != NULL) && (FTR -> FailStat.GetSize() > 0)) {
                    int len = FTR -> FailStat.GetSize();
                    if ((num_index == 0) && (FTR -> RtnPins.GetNumPins() > 0)) {
                        int cnt = 0;
                        for (PinMLIter pi1 = FTR -> RtnPins.Begin(); !pi1.End(); ++pi1) {
                            if (cnt >= len)
                                break;
                            int index = stm->GetPMRIndex(*pi1);
                            if (index >= num_index)
                                num_index = index + 1;
                            cnt++;
                        }
                    }
                    if (num_index > 0) {
                        ftr.FAIL_PIN.resize(num_index, false);
                        int cnt = 0;
                        for (PinMLIter pi1 = FTR -> RtnPins.Begin(); !pi1.End(); ++pi1) {
                            if (cnt >= len)
                                break;
                            int index = stm->GetPMRIndex(*pi1);
                            if ((index > 0) && (FTR -> FailStat[cnt] == true))
                                ftr.FAIL_PIN.set(index, true);
                            cnt++;
                        }
                    }
                }
            }
            break;
        case STDFV4_BaseRecord::V4_PTR:
        case STDFV4_BaseRecord::V4_GDR:
        case STDFV4_BaseRecord::V4_DTR:
            stm->SetNeedSummary(true);
            break;
        case STDFV4_BaseRecord::V4_PMR:
            {
                PMR_struct &pmr = rec.Ptr -> Get<PMR_struct>();
                stm->AddPMRIndex(pmr.PHY_NAM.c_str(), pmr.PMR_INDX, SITE(pmr.SITE_NUM));
            }
            break;
        case STDFV4_BaseRecord::V4_PGR:
            {
                PGR_struct &pgr = rec.Ptr -> Get<PGR_struct>();
                const STDFV4_PGR *PGR = static_cast<const STDFV4_PGR *>(&rec);
                if ((PGR != NULL) && (PGR -> Pins.Valid())) {                           // need to program all the PMR index information now that we have a context
                    int npins = stm->GetNumPMRPins();
                    pgr.PMR_INDX.reserve(npins);
                    for (PinMLIter pi1 = PGR -> Pins.Begin(); !pi1.End(); ++pi1) {
                        int index = stm->GetPMRIndex(*pi1);
                        pgr.PMR_INDX.push_back(index);
                    }
                    pgr.INDX_CNT = pgr.PMR_INDX.size();
                }
            }
            break;
        case STDFV4_BaseRecord::V4_FAR:
            stm->SetLoadedSites(LoadedSites);
            break;
        case STDFV4_BaseRecord::V4_ATR:
        case STDFV4_BaseRecord::V4_MRR:
        case STDFV4_BaseRecord::V4_PCR:
        case STDFV4_BaseRecord::V4_HBR:
        case STDFV4_BaseRecord::V4_SBR:
        case STDFV4_BaseRecord::V4_PLR:
        case STDFV4_BaseRecord::V4_RDR:
        case STDFV4_BaseRecord::V4_SDR:
        case STDFV4_BaseRecord::V4_WIR:
        case STDFV4_BaseRecord::V4_WRR:
        case STDFV4_BaseRecord::V4_TSR:
        case STDFV4_BaseRecord::V4_BPS:
        case STDFV4_BaseRecord::V4_EPS:
        case STDFV4_BaseRecord::V4_VUR:
            break;
        case STDFV4_BaseRecord::V4_PSR:
            {
                PSR_struct &psr = rec.Ptr -> Get<PSR_struct>();
                if (stm->IsPSRNeeded(psr.PSR_INDX) == false)
                    do_write = false;                   // each PSR is written only once per stream     
            }
            break;
        case STDFV4_BaseRecord::V4_STR:
            {
                // The STR has three variables that refer to the PMR index, MASK_MAP, FAL_MAP and PMR_INDX
                int ii;
                stm->SetNeedSummary(true);
                STR_struct &str = rec.Ptr -> Get<STR_struct>();
                const STDFV4_STR *STR = static_cast<const STDFV4_STR *>(&rec);
                int num_index = 0;
                if ((STR != NULL) && (STR -> Pins.Valid())) {
                    int npins = stm->GetNumPMRPins();
                    int num_pmr_index = stm->GetMaxPMRIndex() + 1;
                    if ((str.FMU_FLG & 3) == 1)
                        str.MASK_MAP.resize(num_pmr_index, true);
                    if ((str.FMU_FLG & 0xC) == 4)
                        str.FAL_MAP.resize(num_pmr_index);
                    std::map<int, int> pmr_lu;
                    std::vector<int> index2pmr(npins, 0);
                    SITE site = SITE(((str.HEAD_NUM / DL_STDF_HEAD_SKIP) * DL_STDF_MAX_SITE) + str.SITE_NUM);
                    int cnt = 0, imin = 0xFFFFFFF, imax = 0;
                    for (PinMLIter pi1 = STR -> Pins.Begin(); !pi1.End(); ++pi1) {
                        int index = stm->GetPMRIndex(*pi1, site);
                        index2pmr[cnt] = index;
                        pmr_lu[index - 1] = cnt++;                      // bit 0 equals index 1, etc.
                        if (index < imin)
                            imin = index;
                        if (index > imax)
                            imax = index;
                    }
                    for (ii = imin; ii <= imax; ii++)
                        if (pmr_lu.find(ii) != pmr_lu.end())
                            str.MASK_MAP.set(ii, false);
                    if ((STR -> FailingPins.size() > 0) && (str.FAL_MAP.size() > 0) && (str.TOTF_CNT > str.TOTL_CNT)) {
                        for (ii = imin; ii <= imax; ii++)
                            if (pmr_lu.find(ii) != pmr_lu.end())
                                if ((STR -> FailingPins.find(pmr_lu[ii]) != STR -> FailingPins.end()))
                                    str.FAL_MAP.set(ii, true);
                        
                    }
                    cnt = str.PMR_INDX.size();
                    if (cnt > 0) {
                        for (ii = 0; ii < cnt; ii++) {
                            int pin_index = str.PMR_INDX[ii];
                            if ((pin_index >= 0) && (pin_index < index2pmr.size()) && (index2pmr[pin_index] > 0))
                                str.PMR_INDX[ii] = index2pmr[pin_index];
                        }
                    }
                }
            }
            break;
        default: break;
        }
        if (do_write == true) {
            if (stm->Write(rec) > 0)
                return true;
            return false;  // Write failed.
        }
        else 
            return true; // Don't do the Write
    }
    return false; // Not a valid slot
}

//************************************************************************************************
Datalog::AdapterBrdInfo::PinInfo::PinInfo(int nSites)
    : _resNames(nSites)
{
}

Datalog::AdapterBrdInfo::GroupInfo::GroupInfo(const char *n, int i, const UTL::PinML &p)
    : _grpName(n), _pgid(i), _pinML(p)
{
}

Datalog::AdapterBrdInfo::AdapterBrdInfo(bool isNull)
{
    //Cosmos::CpuTickTime st;
    if (isNull) return; // Null object. Do nothing.
    Loadboard *LB = (Loadboard *)EV_CURTP -> GetActiveLoadboard();
    if (LB == NULL) return; // No adapter, nothing to do.

    ev_SiteIterator SIter (EV_CURTP -> GetLoadedSites());           // HELP - needs to be Overall sites on UIMA
    int NSites = EV_CURTP -> GetLoadedSites().GetMaxSite() + 1;
    int npp = LB -> NumOfPins();
    for (int ii = 0; ii < npp; ii++) {
        PackagePin *PP = LB -> GetPin(ii);
        if ((PP != NULL) && (PP -> GetPinName() != NULL) && (strlen(PP -> GetPinName()))) {
            const std::string pin_name(PP -> GetPinName());
            int nconn = PP -> GetNumConnections();
            for (int zz = 0; zz < nconn; zz++) {
                Connection *CC = PP -> GetConnection(zz);
                if ((CC != NULL) && ((zz == 0) || (CC -> GetName() != NULL))) {
                    _pinTable.push_back(PinInfo(NSites));
                    PinInfo &pInfo(_pinTable.back());
                    pInfo._pinName = pin_name;
                    if (zz > 0) {
                        pInfo._pinName += ".";
                        pInfo._pinName += CC -> GetName();
                    }
                    for (ev_SiteNumber site = SIter.Start(); !SIter.Done(); site = SIter.Next()) {
                        const char *cname = CC -> GetTCStr(site);           
                        if (cname != NULL)
                            pInfo._resNames[site] = cname;
                    }
                }
            }
        }
    }

    int n_pin_groups =  TR_GetNumOfNames(EV_PIN_GROUP);
    if (n_pin_groups) {
        EVO_PinGroup **pin_groups = new EVO_PinGroup *[n_pin_groups];
        EV_GetObjectPtrList((BaseSymbol **)pin_groups, n_pin_groups, EV_PIN_GROUP);
        for (int ii = 0; ii < n_pin_groups; ii++) {
            const char *name = pin_groups[ii] -> GetName();
            int pgid = ((EVO_PinGroup *)pin_groups[ii]) -> GetGroupID();
            if ((name != NULL) && IS_PGID(pgid)) {
                int npins = 0;
                int *flat_pins = EV_Pgid(pgid).GetPinList(npins);                
                bool valid_pg = true;
                for (int pi = 0; pi < npins; pi++) {
                    if (LB -> PinIsInLoadboard(flat_pins[pi]) == false) {
                        valid_pg = false;
                        break;
                    }
                }
                if (valid_pg) {
                    UTL::PinML pins = name;
                    if (pins.Valid()) {
                        utl_IPinML ip(UTL_GetInternalPinML(pins));
                        _grpTable.push_back(GroupInfo(name,ip.GetPgid(),pins));
                    }
                }
            }
        }
        delete[] pin_groups;
    }
    /*Cosmos::CpuTickTime et;
    std::cout<<"     AdapterBrdInfo: NPins: "<<_pinTable.size()
             <<" NSites: "<<NSites
             <<" NGroups: "<<_grpTable.size()
             <<" BuildTime: "<<Cosmos::SecondsValue(et.time(st))
             <<std::endl;
    */
}

Datalog::AdapterBrdInfo::~AdapterBrdInfo()
{
}

int Datalog::AdapterBrdInfo::numPins() const
{
    return _pinTable.size();
}

const Datalog::AdapterBrdInfo::PinInfo &Datalog::AdapterBrdInfo::pin(int i) const {
    static PinInfo nullInfo(0);
    if ((i<0) || (i>=_pinTable.size())) return nullInfo;
    return _pinTable[i];
}

int Datalog::AdapterBrdInfo::numGroups() const
{
    return _grpTable.size();
}

const Datalog::AdapterBrdInfo::GroupInfo &Datalog::AdapterBrdInfo::grp(int i) const {
    static GroupInfo nullInfo("", 0, PinML());
    if ((i<0) || (i>=_grpTable.size())) return nullInfo;
    return _grpTable[i];
}

namespace {
    Cosmos::Mutex                _adpMutex;
    Datalog::AdapterBrdInfo::Ptr _adpCache;
}

Datalog::AdapterBrdInfo::Ptr Datalog::AdapterBrdInfo::Get(bool isCollector)
{
    Cosmos::Mutex::Lock lock(_adpMutex);
    if (isCollector)  
        _adpCache = new AdapterBrdInfo(false);  // Get new object.
    else if (!_adpCache.valid()) {
        static Ptr nullCache(new AdapterBrdInfo(true));  // Stuff with null object.
        _adpCache = nullCache;
    }
    return _adpCache;
}

//************************************************************************************************

void STDFV4Stream::
UnisonPinMap()
{
    Datalog::AdapterBrdInfo::Ptr adp(Datalog::AdapterBrdInfo::Get());
    int NPins(adp->numPins());
    if (NPins <= 0) return;

    STDFV4_PMR PMR;
    for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1)
        for (int ii = 0; ii < NPins; ii++) {
            const Datalog::AdapterBrdInfo::PinInfo &pInfo(adp->pin(ii));
            PMR.SetInfo((NPins * (*s1 - SITE_1)) + ii + 1, 0, StringS(pInfo._resNames.at(int(*s1)).c_str()), StringS(pInfo._pinName.c_str()), UTL_VOID, *s1);
            Write(PMR);
        }
}

void STDFV4Stream::
UnisonPinGroups()
{
    Datalog::AdapterBrdInfo::Ptr adp(Datalog::AdapterBrdInfo::Get());
    int NGrps(adp->numGroups());
    if (NGrps <= 0) return;

    STDFV4_PGR PGR;
    for (int ii = 0; ii < NGrps; ii++) {
        const Datalog::AdapterBrdInfo::GroupInfo &gInfo(adp->grp(ii));
        PGR.SetInfo(gInfo._pgid, gInfo._grpName.c_str(), gInfo._pinML);
        Write(PGR);
    }
}

void STDFV4Stream::
SetSiteConfiguration(const Sites &sites)
{
    int numSiteLoops = (sites.GetLargestSite() / DL_STDF_MAX_SITE);
    if (numSiteLoops > 0) {
        for (int ii=0; ii<=numSiteLoops; ii++) {
            STDFV4_DTR DTR;
            std::stringstream strm;
            strm << "{'TYPE':'ESC','HEAD_NUM':" << ((ii * DL_STDF_HEAD_SKIP) + 1) << ",'SITE_OFFSET':" << (ii * DL_STDF_MAX_SITE) << "}";
            DTR.SetText(strm.str().c_str());
            Write(DTR);    
        }
    }
}

STDFV4Stream STDFV4Stream::
GetSTDFV4Stream(int dlog_slot)
{
    lcl_STDFV4Stream *stm(StreamTbl::get()[dlog_slot]);
    if ((stm != 0) && stm->GetEnable() && !stm->GetLocked()) {
        STDFV4Stream ret;
        ret.Slot = dlog_slot;
        return ret;
    }
    return NullSTDFV4Stream;
}

STDFV4Stream STDFV4Stream::NullSTDFV4Stream;

STDFV4Stream STDFV4Stream::
ObtainSTDFV4Stream(int dlog_slot, bool lock_stream)
{
    STDFV4Stream ret = NullSTDFV4Stream;
    if (LTXC::Datalog::SetDatalogFlags(dlog_slot, lock_stream, LTXC::Datalog::BinaryType::STDF))
        ret.Slot = dlog_slot;
    return ret;
}

// Common API for RITdb and STDF:
namespace LTXC { namespace Datalog {
    bool SetDatalogFlags(int dlog_slot, bool lock_stream, LTXC::Datalog::BinaryType binary_type, bool enabled)
    {
        lcl_STDFV4Stream *stm(StreamTbl::get()[dlog_slot]);
        if (!stm)
            return false;
        stm->SetEnable(enabled);
        stm->SetLocked(lock_stream);
        stm->SetDatalogType(binary_type);
        return true;
    }

    bool IsSlotLocked(int dlog_slot)
    {
        lcl_STDFV4Stream *stm(StreamTbl::get()[dlog_slot]);
        if (stm)
            return stm->GetLocked();
        return false;
    }

    namespace UnitTest
    {
        void SetLocked(int dlog_slot, bool locked)
        {
            lcl_STDFV4Stream *stm(StreamTbl::get()[dlog_slot]);
            if (!stm)
                throw std::runtime_error("Invalid slot");

            stm->SetLocked(locked);
        }
        bool GetLocked(int dlog_slot)
        {
            return IsSlotLocked(dlog_slot);
        }
        size_t GetNumSlots()
        {
            return StreamTbl::get().size();
        }
    }
}}

// ***************************************************************************** 
// STDFV4Interface class

int STDFV4Interface::
GetNumStreams()
{
    return StreamTbl::get().countEnabled(LTXC::Datalog::BinaryType::STDF);
}

int STDFV4Interface::
GetNumWriteableStreams()
{
    return StreamTbl::get().countWritable(LTXC::Datalog::BinaryType::STDF);
}

bool STDFV4Interface::
Write(const STDFV4_BaseRecord &rec)
{
    bool ret = false;
    int tblSize(StreamTbl::get().size());
    for (int ii(0); ii < tblSize; ii++) {
        STDFV4Stream stream = STDFV4Stream::GetSTDFV4Stream(ii);
        if (stream.Valid()) {
            stream.Write(rec);
            ret = true;
        }
    }
    return ret;
}

// RITdbInterface

int RITInterface::GetNumStreams()
{
    return StreamTbl::get().countEnabled(LTXC::Datalog::BinaryType::RITdb);
}

int RITInterface::GetNumWriteableStreams()
{
    return StreamTbl::get().countWritable(LTXC::Datalog::BinaryType::RITdb);
}

void RITInterface::Write(const RITRows & rows)
{
    UTLDatalogMethod::DoCollection("UserRITData", &rows, false, true);
}
