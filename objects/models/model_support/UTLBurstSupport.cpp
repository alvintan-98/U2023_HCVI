// ***************************************************************************** 
// UTLBurstSupport.cpp
// Model support library functions and classes
// ***************************************************************************** 
#include "RunTimeData.hxx"
#include "TIPattern.hxx"
#include "utl_ObjHdr.h"
#include "WFTData.hxx"
#include "UTL_GenBurstExec.h"
#include "PatternGroup.hxx"
#include "ExternalVarSupport.h"
#include "UTLPropertyManager.h"
#include "UTLWaveformManager.h"

#include <map>
#include <vector>
#include <stdio.h>
#include <algorithm>

using namespace UTL; 
using namespace std;

namespace {

    // DebugDump() output assistant
    const char* Indent(int indent)
    {
        int spaces(indent < 0 ? 0 : indent*4);
        static char buffer[257];
        if (spaces > 256) spaces = 256;
        memset(buffer, ' ', spaces);
        buffer[spaces] = '\0';
        return buffer;
    }

    //                 0  1  2  3  4  5  6  7  8   9  10  11  12  13  14  15  16
    int keyLookup[] = {0, 1, 2, 4, 4, 8, 8, 8, 8, 16, 16, 16, 16, 16, 16, 16, 16,

    //                 17  18  19  20  21  22  23  24  25  26  27  28  29  30  31  32
                       32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,

    //                 33  34  35  36  37  38  39  40  41  42  43  44  45  46  47  48
                       64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,

    //                 49  50  51  52  53  54  55  56  57  58  59  60  61  62  63  64
                       64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64};


}

// ***************************************************************************** 
// *****************************************************************************

UTLDigitalDlogMTDCache::
UTLDigitalDlogMTDCache() : CycleCount(), VecOffset(), SourceOffset(), HdrPgids()
{
}

UTLDigitalDlogMTDCache::
UTLDigitalDlogMTDCache(const UTLDigitalDlogMTDCache &ot) : CycleCount(ot.CycleCount), VecOffset(ot.VecOffset), SourceOffset(ot.SourceOffset), HdrPgids(ot.HdrPgids)
{
}

UTLDigitalDlogMTDCache::
~UTLDigitalDlogMTDCache()
{
}

UTLDigitalDlogMTDCache &UTLDigitalDlogMTDCache::
operator=(const UTLDigitalDlogMTDCache &ot)
{
    CycleCount = ot.CycleCount;
    VecOffset = ot.VecOffset;
    SourceOffset = ot.SourceOffset;
    HdrPgids = ot.HdrPgids;
    return *this;
}

void UTLDigitalDlogMTDCache::
Resize(int num_slices)
{
    CycleCount.clear();
    VecOffset.clear();
    SourceOffset.clear();
    HdrPgids.clear();
    if (num_slices > 0) {
        CycleCount.resize(num_slices, 0);
        VecOffset.resize(num_slices, 0);
        SourceOffset.resize(num_slices, 0);
        HdrPgids.resize(num_slices, -1);
    }
}

void UTLDigitalDlogMTDCache::
SetValues(int slice_index, unsigned int cycle, unsigned int vec, unsigned int source, int hdr_pgid)
{
    if (slice_index >= CycleCount.size()) {
        CycleCount.resize(slice_index + 1, 0);
        VecOffset.resize(slice_index + 1, 0);
        SourceOffset.resize(slice_index + 1, 0);
        HdrPgids.resize(slice_index + 1, -1);
    }
    CycleCount[slice_index] = cycle;
    VecOffset[slice_index] = vec;
    SourceOffset[slice_index] = source;
    HdrPgids[slice_index] = hdr_pgid;
}

const std::vector<unsigned int> &UTLDigitalDlogMTDCache::
GetCycleCount() const
{
    return CycleCount;
}

const std::vector<unsigned int> &UTLDigitalDlogMTDCache::
GetVectorOffset() const
{
    return VecOffset;
}

const std::vector<unsigned int> &UTLDigitalDlogMTDCache::
GetSourceOffset() const
{
    return SourceOffset;
}

const std::vector<int> &UTLDigitalDlogMTDCache::
GetHdrPgids() const
{
    return HdrPgids;
}

// *****************************************************************************

UTLDigitalDlogSiteCache::
UTLDigitalDlogSiteCache() :
				ValidRec(false), Site(NO_SITES), RecNum(-1), Pins(), CycleCount(0), PatternObj(),
				VecOffset(0), SourceFile(), SourceLine(0), ScanReg(-1), ScanBit(-1),
                                PinStatus(), DatalogChar(), NumPins(0), Parent(NULL), HdrPgid(-1), IsPassing(true)
{
}

UTLDigitalDlogSiteCache::
UTLDigitalDlogSiteCache(const UTLDigitalDlogSiteCache &ot) : 
				ValidRec(false), Site(NO_SITES), RecNum(-1), Pins(), CycleCount(0), PatternObj(),
				VecOffset(0), SourceFile(), SourceLine(0), ScanReg(-1), ScanBit(-1),
                                PinStatus(), DatalogChar(), NumPins(0), Parent(NULL), HdrPgid(ot.HdrPgid), IsPassing(ot.IsPassing)
{
    *this = ot;
}

UTLDigitalDlogSiteCache::
~UTLDigitalDlogSiteCache()
{
}

UTLDigitalDlogSiteCache &UTLDigitalDlogSiteCache::
operator = (const UTLDigitalDlogSiteCache &ot)
{
    ValidRec = ot.ValidRec;
    IsPassing = ot.IsPassing;
    Pins = ot.Pins;
    CycleCount = ot.CycleCount;
    PatternObj = ot.PatternObj;
    VecOffset = ot.VecOffset;
    SourceFile = ot.SourceFile;
    SourceLine = ot.SourceLine;
    ScanReg = ot.ScanReg;
    ScanBit = ot.ScanBit;
    PinStatus = ot.PinStatus;
    DatalogChar = ot.DatalogChar;
    NumPins = ot.NumPins;
    HdrPgid = ot.HdrPgid;
    return *this;
}

bool UTLDigitalDlogSiteCache::
Valid() const
{
    return ValidRec;
}

const PinML &UTLDigitalDlogSiteCache::
GetPins() const
{
    return Pins;
}

SITE UTLDigitalDlogSiteCache::
GetSite() const
{
    return Site;
}

int UTLDigitalDlogSiteCache::
GetRecNum() const
{
    return RecNum;
}

void UTLDigitalDlogSiteCache::
SetPatternInfo(bool is_passing, unsigned int cycle, const UTL::Pattern &pat, unsigned int source_vec, int dataRatio)
{ 
    if (Parent != NULL) {
        if (is_passing) {
            if (Parent -> Result[Site] != UTL::TM_FAIL)
                Parent -> Result[Site] = UTL::TM_PASS;
        }
        else
            Parent -> Result[Site] = UTL::TM_FAIL;
    }
    IsPassing = is_passing;
    CycleCount = cycle;
    PatternObj = pat;

    VecOffset = source_vec;
    ValidRec = true;
    ScanReg = -1;
    ScanBit = -1;
    if (NumPins) {
	DatalogChar.clear();
	DatalogChar.resize(NumPins, '.');
	PinStatus.Resize(NumPins, SV_CONTENT_LOSE);
	PinStatus = true;
    }
    bool evo_found = false;
    if (pat.Valid()) {
	int tipat_id = pat.GetIdentifier();
	if (tipat_id >= 0) {
	    EVO_TIPattern *tipat = EV_CURTP -> GetTIPattern(tipat_id);
	    if (tipat != NULL) {
		int domain_id = (Parent != NULL) ? Parent -> GetSlice().GetDomainId() : 0;
		PatternLV *patlv = (domain_id >= 0) ? tipat -> GetGenericPatternLV(domain_id) : tipat -> GetGenericPatternLV(0);
                source_vec /= dataRatio;
		if ((patlv != NULL) && (source_vec >= 0) && (source_vec < patlv -> GetPatternSize())) {
		    int fline = 0;
	            if (patlv -> GetEVOLineNumber(source_vec, fline, 0)) {
			SourceLine = (fline >= 0) ? fline : 0;
			SourceFile = tipat -> GetFileName();
			evo_found = true;
                    }
		    EV_HeaderId hid = patlv -> GetHeaderId(source_vec);
		    EVO_SignalHeader *sh = hid.Valid() ? hid.GetHeader() : NULL;
		    if (sh != NULL)
			HdrPgid = sh -> GetSignalPins();
		}
	    }
	}
    }
    if (evo_found == false) {
	SourceFile = "";
	SourceLine = 0;
    }
}

void UTLDigitalDlogSiteCache::
SetPatternInfo(bool is_passing, unsigned int cycle, const UTL::Pattern &pat, unsigned int source_vec, unsigned int source_line, int dataRatio)
{
    if (Parent != NULL) {
        if (is_passing) {
            if (Parent -> Result[Site] != UTL::TM_FAIL)
                Parent -> Result[Site] = UTL::TM_PASS;
        }
        else
            Parent -> Result[Site] = UTL::TM_FAIL;
    }
    IsPassing = is_passing;
    CycleCount = cycle;
    PatternObj = pat;

    VecOffset = source_vec;
    ValidRec = true;
    ScanReg = -1;
    ScanBit = -1;
    if (NumPins) {
        DatalogChar.clear();
        DatalogChar.resize(NumPins, '.');
        PinStatus.Resize(NumPins, SV_CONTENT_LOSE);
        PinStatus = true;
    }
    SourceLine = source_line;

    bool evo_found = false;
    if (pat.Valid()) {
        int tipat_id = pat.GetIdentifier();
        if (tipat_id >= 0) {
	    EVO_TIPattern *tipat = EV_CURTP -> GetTIPattern(tipat_id);
	    if (tipat != NULL) {
		int domain_id = (Parent != NULL) ? Parent -> GetSlice().GetDomainId() : 0;
		PatternLV *patlv = (domain_id >= 0) ? tipat -> GetGenericPatternLV(domain_id) : tipat -> GetGenericPatternLV(0);
                source_vec /= dataRatio;
		if ((patlv != NULL) && (source_vec >= 0) && (source_vec < patlv -> GetPatternSize())) {
		    int fline = 0;
	            if (patlv -> GetEVOLineNumber(source_vec, fline, 0)) {
			SourceLine = (fline >= 0) ? fline : 0;
			SourceFile = tipat -> GetFileName();
			evo_found = true;
                    }
		    EV_HeaderId hid = patlv -> GetHeaderId(source_vec);
		    EVO_SignalHeader *sh = hid.Valid() ? hid.GetHeader() : NULL;
		    if (sh != NULL)
			HdrPgid = sh -> GetSignalPins();
                }
            }
        }
    }
    if (evo_found == false) {
        SourceFile = "";
    }
}

void UTLDigitalDlogSiteCache::
SetPatternInfo(bool is_passing, unsigned int cycle, const UTL::Pattern &pat, unsigned int source_vec, UTL::StringS sourceFile, unsigned int source_line, int dataRatio)
{
    if (Parent != NULL) {
        if (is_passing) {
            if (Parent -> Result[Site] != UTL::TM_FAIL)
                Parent -> Result[Site] = UTL::TM_PASS;
        }
        else
            Parent -> Result[Site] = UTL::TM_FAIL;
    }
    IsPassing = is_passing;
    CycleCount = cycle;
    PatternObj = pat;

    VecOffset = source_vec;
    ValidRec = true;
    ScanReg = -1;
    ScanBit = -1;
    if (NumPins) {
        DatalogChar.clear();
        DatalogChar.resize(NumPins, '.');
        PinStatus.Resize(NumPins, SV_CONTENT_LOSE);
        PinStatus = true;
    }
    SourceLine = source_line;
    SourceFile = sourceFile;
    if (pat.Valid()) {
        int tipat_id = pat.GetIdentifier();
        if (tipat_id >= 0) {
	    EVO_TIPattern *tipat = EV_CURTP -> GetTIPattern(tipat_id);
	    if (tipat != NULL) {
		int domain_id = (Parent != NULL) ? Parent -> GetSlice().GetDomainId() : 0;
		PatternLV *patlv = (domain_id >= 0) ? tipat -> GetGenericPatternLV(domain_id) : tipat -> GetGenericPatternLV(0);
                source_vec /= dataRatio;
		if ((patlv != NULL) && (source_vec >= 0) && (source_vec < patlv -> GetPatternSize())) {
		    EV_HeaderId hid = patlv -> GetHeaderId(source_vec);
		    EVO_SignalHeader *sh = hid.Valid() ? hid.GetHeader() : NULL;
		    if (sh != NULL)
			HdrPgid = sh -> GetSignalPins();
                }
            }
        }
    }
}

void UTLDigitalDlogSiteCache::
SetScanInfo(int scan_reg, int scan_bit)
{
     ScanReg = scan_reg;
     ScanBit = scan_bit;
}

void UTLDigitalDlogSiteCache::
SetPinFail(int pgid, char dlog_character)
{
    std::map<int, int>::iterator it1 = Parent -> PinIndexLU.find(pgid);
    int pin_index = (it1 != Parent -> PinIndexLU.end()) ? it1 -> second : -1;
    if ((pin_index >= 0) && (pin_index < NumPins)) {
	if (PinStatus[pin_index]) {
	    PinStatus[pin_index] = false;
            if (Parent != NULL) {
		Parent -> SetFail(Site, RecNum);
	}
        }
	DatalogChar[pin_index] = dlog_character;
    }
}

void UTLDigitalDlogSiteCache::
SetPinStatus(int pgid, bool status, char dlog_character)
{
    std::map<int, int>::iterator it1 = Parent -> PinIndexLU.find(pgid);
    int pin_index = (it1 != Parent -> PinIndexLU.end()) ? it1 -> second : -1;
    if ((pin_index >= 0) && (pin_index < NumPins)) {
	if ((status == false) && (Parent != NULL))
		Parent -> SetFail(Site, RecNum);
	PinStatus[pin_index] = status;
	DatalogChar[pin_index] = dlog_character;
    }
}

void UTLDigitalDlogSiteCache::
Initialize(SITE site, int rec_num, const PinML &pins, UTLDigitalDlogSliceCache *parent)
{
    Site = site;
    RecNum = rec_num;
    NumPins = 0;
    Pins = PinML();
    ValidRec = false;
    IsPassing = true;
    ScanReg = -1;
    ScanBit = -1;
    Parent = parent;
    if (pins.Valid()) {
	Pins = pins;
	NumPins = pins.GetNumPins();
    }
}

void UTLDigitalDlogSiteCache::
FullCopy(const UTLDigitalDlogSiteCache &ot)
{
    *this = ot;
    Site = ot.Site;
    RecNum = ot.RecNum;
}

void UTLDigitalDlogSiteCache::
Merge(const std::vector<UTLDigitalDlogSiteCache *> &types)
{
    if (types.size() > 0) {
        bool hdr_done = IsPassing ? false : true;
        *this = *(types[0]);                            // Get all the stuff that should be the same
        int ii;
        for (ii = 1; ii < types.size(); ii++) {         // Merge the combined fields
            if ((hdr_done == false) && (types[ii] -> IsPassing == false) && (types[ii] -> HdrPgid >= 0)) {
                HdrPgid = types[ii] -> HdrPgid;
                hdr_done = true;
            }
            if ((ScanReg < 0) && (types[ii] -> ScanReg >= 0))
                ScanReg = types[ii] -> ScanReg;         // take the first valid one
            if ((ScanBit < 0) && (types[ii] -> ScanBit >= 0))
                ScanBit = types[ii] -> ScanBit;         // take the first valid one
            for (int pi = 0; pi < NumPins; pi++) {
                if (types[ii] -> PinStatus[pi] == false)
                    PinStatus[pi] = false;
                if (types[ii] -> DatalogChar[pi] != '.')                // Each pin should be in a single digital type
                    DatalogChar[pi] = types[ii] -> DatalogChar[pi];
            }
        }
        bool has_fail = false;
        for (int pi = 0; pi < NumPins; pi++) {
            if (PinStatus[pi] == false) {
                Parent -> SetFail(Site, RecNum);        // retotal the FailPin count
                has_fail = true;
            }
        }
        if (has_fail)
            Parent -> Result[Site] = UTL::TM_FAIL;      // Insure failure is set in Slice cache
    }
}

void UTLDigitalDlogSiteCache::
MergeMTD(const std::vector<UTLDigitalDlogSiteCache *> &SliceData, const std::vector<std::vector<int> > &PinLU)
{
                // Caller will stuff all the common fields since they have been translated. This routine needs
                // to deal with Scan and Pin based fields. The SliceData will be sparse, sorted by Slice
                // index so it can be related to the PinLU variable.
    if (SliceData.size() > 0) {
        if (NumPins > 0) {                                      // Will be 0 if pin information was not collected
            DatalogChar.clear();
            DatalogChar.resize(NumPins, '.');
            PinStatus.Resize(NumPins, SV_CONTENT_LOSE);
            PinStatus = true;
        }
        for (int ii = 0; ii < SliceData.size(); ii++) {         // Merge the combined fields
            if (SliceData[ii] != NULL) {
                if ((ScanReg < 0) && (SliceData[ii] -> ScanReg >= 0))
                    ScanReg = SliceData[ii] -> ScanReg;         // take the first valid one
                if ((ScanBit < 0) && (SliceData[ii] -> ScanBit >= 0))
                    ScanBit = SliceData[ii] -> ScanBit;         // take the first valid one
                for (int pi = 0; pi < SliceData[ii] -> NumPins; pi++) {
                    if (SliceData[ii] -> PinStatus[pi] == false)
                        PinStatus[PinLU[ii][pi]] = false;
                    if (SliceData[ii] -> DatalogChar[pi] != '.')
                        DatalogChar[PinLU[ii][pi]] = SliceData[ii] -> DatalogChar[pi];
                }
            }
        }
        bool has_fail = false;
        for (int pi = 0; pi < NumPins; pi++) {
            if (PinStatus[pi] == false) {
                Parent -> SetFail(Site, RecNum);        // retotal the FailPin count
                has_fail = true;
            }
        }
        if (has_fail) {
            Parent -> Result[Site] = UTL::TM_FAIL;      // Insure failure is set in Slice cache
            IsPassing = false;
        }
        ValidRec = true;
    }
}

// ***************************************************************************** 

UTLDigitalDlogSliceCache::
UTLDigitalDlogSliceCache(int hw_type, const UTLDigitalSlice &slice) :
                NumRecs(0), NumAlloc(0), NumSites(0), Pins(), BurstName(), Burst(), Setup(), Result(UTL::TM_NOTEST), Mode(),
                SiteCache(), ValidTotals(false), RecTotals(-1), NumActualRecs(-1), RefSliceIndex(-1),  NFailingPins(), DriverTC(-100), HWType(hw_type), Slice(slice),
                MTDSlice(), MTDCache(), FailOverflow(false), PinIndexLU()
{
}

UTLDigitalDlogSliceCache::
~UTLDigitalDlogSliceCache()
{
    for (int ii = 0; ii < NumAlloc; ii++) {
	if (SiteCache[ii] != NULL) {
	    delete SiteCache[ii];
	    SiteCache[ii] = NULL;
	}
    }
}

void UTLDigitalDlogSliceCache::
Initialize(bool is_result_cache)
{
    UTL_BurstManager *bman = UTL_BurstManager::instance();
    UTL_PSBurstRTV &rtv = bman -> GetRTVCache();
    NumRecs = rtv.GetDlogCollectionSize();
    if (NumRecs > 0) 			// this will be true if datalog is enabled
        NumRecs = (rtv.GetDlogMode() == DIGITAL_COLLECT_SCAN) ? is_result_cache ? EV_CURTP -> GetDlgFuncFails() : 0 : NumRecs;
    FailOverflow = false;
    MTDSlice.clear();                   // always clear the MTD fields because they are optional
    MTDCache.clear();                   // always clear the MTD fields because they are optional
    PinIndexLU.clear();
    if (NumRecs > 0) {
        NumSites = LoadedSites.GetLargestSite();
        Realloc(NumRecs * NumSites);
        ValidTotals = false;
        Mode = rtv.GetDlogMode();
        Setup = UTL_VOID;
        Burst = UTL_VOID;
        BurstName = "";
        Pins = PinML();
        UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
        if (psman != NULL) {
            Setup = UTL::PatternSetup(psman -> GetName());
            UTL_PatternBurstExec *exec = psman -> GetActiveExec();
            if (exec != NULL) {
                BurstName = exec -> GetExecStr();
                if (exec -> GetExecType() == UTL_PatternBurstExec::BurstType) {
                    std::string bname = psman -> GetName();
                    bname += ".";
                    bname += BurstName;
                    Burst = UTL::PatternBurst(bname.c_str());
                }
            }
            if (Mode > UTL::DIGITAL_COLLECT_PATTERN) {
                const EVO_PatSetup *psetup = psman -> GetPatSetup();
                if (psetup != NULL) {
                    if ((HWType >= 0) && (Slice.GetDomainId() >= 0) && (Slice.GetDataRatio() > 0)) {
                        EVP_PatternGroup *pg = EV_Cpgid::GetPatternGroup(psetup -> GetCpgid());
                        if (pg != NULL) {
                            int dindex = pg -> GetDomainIndex(Slice.GetDomainId());
                            Pins = pg -> GetDataRatioPinML(dindex, Slice.GetDataRatio());
                        }
                    }
                    else
                        Pins = UTL_GetPinMLFromPgid(psetup -> GetPatSetupPgid());       // ResultCache pins are for the complete PatSetup
                    if (Pins.GetNumPins() > 0) {
                        EV_Pgid pgid(UTL_GetPgidFromPinML(Pins));
                        if (pgid.Valid()) {
                            int npins = 0;
                            int *pins = pgid.GetPinList(npins);
                            for (int pi = 0; pi < npins; pi++)
                                PinIndexLU[pins[pi]] = pi;
                        }
                    }
                }
            }
        }
        Result = UTL::TM_NOTEST;
        NFailingPins.Resize(NumRecs, 0, SV_CONTENT_LOSE);
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            int offs = (*s1 - 1) * NumRecs;
            for (int ii = 0; ii < NumRecs; ii++)
                if (SiteCache[offs + ii] != NULL)
                    SiteCache[offs + ii] -> Initialize(*s1, ii, Pins, this);
        }
    }
    else {              // reset the cache
        ValidTotals = false;
        Setup = UTL_VOID;
        BurstName = UTL_VOID;
        Burst = UTL_VOID;
        Pins = UTL_VOID;
        Result = UTL::TM_NOTEST;
        PinIndexLU.clear();
    }
}

bool UTLDigitalDlogSliceCache::
Valid() const
{
    return (NumRecs > 0) ? true : false;
}

int UTLDigitalDlogSliceCache::
GetMaxRecords() const
{
    return NumRecs;
}

int UTLDigitalDlogSliceCache::
GetHardwareType() const
{
    return HWType;
}

const UTLDigitalSlice &UTLDigitalDlogSliceCache::
GetSlice() const
{
    return Slice;
}

void UTLDigitalDlogSliceCache::
SetFailOverflow(UTL::SITE site)
{
    FailOverflow[site] = true;
}

const BoolM &UTLDigitalDlogSliceCache::
GetFailOverflow() const
{
    return FailOverflow;
}

const UTL::PatternSetup UTLDigitalDlogSliceCache::
GetPatternSetup() const
{
    return Setup;
}

const UTL::PatternBurst UTLDigitalDlogSliceCache::
GetPatternBurst() const
{
    return Burst;
}

const UTL::StringS UTLDigitalDlogSliceCache::
GetPatternBurstString() const
{
    return BurstName;
}

const PinML UTLDigitalDlogSliceCache::
GetPatternPins() const
{
    return Pins;
}

const UTL::DIGITAL_COLLECT_MODE UTLDigitalDlogSliceCache::
GetCollectMode() const
{
    return Mode;
}

const UTL::TMResultM UTLDigitalDlogSliceCache::
GetResult() const
{
    return Result;
}

UTLDigitalDlogSiteCache *UTLDigitalDlogSliceCache::
GetSiteRecord(SITE site, int rec_number)
{
    if ((site >= SITE_1) && (site <= NumSites) && (rec_number >= 0) && (rec_number < NumRecs)) {
        int rnum = ((site - 1) * NumRecs) + rec_number;
        if (rnum < NumAlloc) {
            DriverTC = UTL_BurstManager::instance() -> GetRTVCache().GetTransactionCount();
            return SiteCache[rnum];
        }
    }
    return NULL;
}

const std::vector<UTLDigitalSlice> &UTLDigitalDlogSliceCache::
GetMTDSetup() const
{
    return MTDSlice;
}

const UTL::StringS UTLDigitalDlogSliceCache::
GetDomainName(int slice_index) const
{
    if ((slice_index >= 0) && (slice_index < MTDSlice.size())) {
        int domain_id = MTDSlice[slice_index].GetDomainId();
        if (domain_id >= 0) {
            EVP_DomainId domainId(domain_id);
            return UTL::StringS(domainId.GetDomainName());
        }
    }
    return UTL_VOID;
}

static UTLDigitalDlogMTDCache utl_NIL_DlogMTDCache;

const UTLDigitalDlogMTDCache &UTLDigitalDlogSliceCache::
GetMTDRecord(UTL::SITE site, int rec_number)
{
    int offs = ((site - 1) * NumRecs) + rec_number;
    if ((offs >= 0) && (offs < MTDCache.size()))
        return MTDCache[offs];
    return utl_NIL_DlogMTDCache;
}

const std::map<int, int> &UTLDigitalDlogSliceCache::
GetPinLookup() const
{
    return PinIndexLU;
}

void UTLDigitalDlogSliceCache::
CalculateTotals()
{
    if (ValidTotals == false) {
        RecTotals = 0;
        NumActualRecs = 0;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            int offset = (*s1 - 1) * NumRecs;   // moves us through the info in chunks, depending on site 
            int nrecs = 0;
            for (int ii = 0; ii < NumRecs; ii++) {
                if ((SiteCache[ii+offset] != NULL) && SiteCache[ii+offset] -> Valid())
                    nrecs = ii + 1;
                else
                    break;
            }
            if (nrecs > NumActualRecs)
                NumActualRecs = nrecs;
            RecTotals[*s1] = nrecs;
        }
        ValidTotals = true;
    }
}

void UTLDigitalDlogSliceCache::
StuffPatternInfo(UTL::DigitalPatternInfoStruct &rec)
{
    rec.NumRecords = RecTotals;
    if (NumRecs < 1) {
        rec.FailOverflow = false;
	rec.Burst = UTL_VOID;
	rec.Setup = UTL_VOID;
	rec.BurstName = UTL_VOID;
	rec.Result = TM_NOTEST;
	rec.Mode = UTL_VOID;
	rec.Count = UTL_VOID;
	rec.VecOffset = UTL_VOID;
	rec.SourceFile = UTL_VOID;
	rec.SourceLine = UTL_VOID;
	rec.ScanRegister = UTL_VOID;
	rec.ScanBit = UTL_VOID;
        rec.DomainName = UTL_VOID;
        rec.DataRatio = UTL_VOID;
        rec.MTDCount = UTL_VOID;
        rec.MTDVecOffset = UTL_VOID;
        rec.MTDSourceLine = UTL_VOID;
	return;
    }

    rec.BurstName = BurstName;
    rec.Setup = Setup;
    rec.Burst = Burst;
    rec.Result = Result;
    rec.Mode = Mode;
    rec.FailOverflow = FailOverflow;

    UTL_SV_Helpers::SetupMultisiteVariable(rec.Count);		// This will make it a multisite variable before the Resize
    rec.Count.Resize(NumActualRecs, SV_CONTENT_LOSE_NO_INIT);
    std::vector<unsigned int *> rec_count;
    int count_size = UTL_SV_Helpers::GetPointersForActive(rec.Count, rec_count);

    rec.PatternObject.Resize(NumActualRecs, SV_CONTENT_LOSE_NO_INIT);

    UTL_SV_Helpers::SetupMultisiteVariable(rec.VecOffset);	// This will make it a multisite variable before the Resize
    rec.VecOffset.Resize(NumActualRecs, SV_CONTENT_LOSE_NO_INIT);
    std::vector<unsigned int *> rec_vec_offset;
    int vec_offset__size = UTL_SV_Helpers::GetPointersForActive(rec.VecOffset, rec_vec_offset);

    rec.SourceFile.Resize(NumActualRecs, SV_CONTENT_LOSE_NO_INIT);

    UTL_SV_Helpers::SetupMultisiteVariable(rec.SourceLine);	// This will make it a multisite variable before the Resize
    rec.SourceLine.Resize(NumActualRecs, SV_CONTENT_LOSE_NO_INIT);
    std::vector<unsigned int *> rec_source_line;
    int source_line_size = UTL_SV_Helpers::GetPointersForActive(rec.SourceLine, rec_source_line);

    UTL_SV_Helpers::SetupMultisiteVariable(rec.ScanRegister);	// This will make it a multisite variable before the Resize
    rec.ScanRegister.Resize(NumActualRecs, SV_CONTENT_LOSE_NO_INIT);
    std::vector<int *> rec_scan_register;
    int scan_reg_size = UTL_SV_Helpers::GetPointersForActive(rec.ScanRegister, rec_scan_register);

    UTL_SV_Helpers::SetupMultisiteVariable(rec.ScanBit);	// This will make it a multisite variable before the Resize
    rec.ScanBit.Resize(NumActualRecs, SV_CONTENT_LOSE_NO_INIT);
    std::vector<int *> rec_scan_bit;
    int scan_bit_size = UTL_SV_Helpers::GetPointersForActive(rec.ScanBit, rec_scan_bit);

    int dataRatio = 1;;
    int nslice = MTDSlice.size();
    if (Slice.GetDataRatio() > 0)
        dataRatio = Slice.GetDataRatio();
    else if (nslice > 0 && RefSliceIndex >= 0 && RefSliceIndex < nslice)
        dataRatio =  MTDSlice[RefSliceIndex].GetDataRatio();
        
    int nsites = 0, si = 0;
    const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);

    for (si = 0; si < nsites; ++si) {
        SITE site = sites[si];
	int nrecs = rec.NumRecords[site];
	for (int ii = 0; ii < nrecs; ii++) {
	    UTLDigitalDlogSiteCache &SCache = *(GetSiteRecord(site, ii));
	    rec_count[site][ii] = SCache.CycleCount;
	    rec.PatternObject[site][ii] = SCache.PatternObj;
	    rec_vec_offset[site][ii] = SCache.VecOffset / dataRatio;
	    rec.SourceFile[site][ii] = SCache.SourceFile;
	    rec_source_line[site][ii] = SCache.SourceLine;
	    rec_scan_register[site][ii] = SCache.ScanReg;
	    rec_scan_bit[site][ii] = SCache.ScanBit;
	}
    }
    if (nslice > 0) {                           // Configured for MTD
        rec.DomainName.Resize(nslice, SV_CONTENT_LOSE);
        rec.DataRatio.Resize(nslice, SV_CONTENT_LOSE);
        int sl = 0;
        for (sl = 0; sl < nslice; sl++) {
            rec.DomainName[sl] = GetDomainName(sl);
            rec.DataRatio[sl] = MTDSlice[sl].GetDataRatio();
        }
        rec.MTDCount.Resize(NumActualRecs, SV_CONTENT_LOSE);
        rec.MTDVecOffset.Resize(NumActualRecs, SV_CONTENT_LOSE);
        rec.MTDSourceLine.Resize(NumActualRecs, SV_CONTENT_LOSE);
        for (int ii = 0; ii < NumActualRecs; ii++) {
            UnsignedM1D MTDCount(nslice, 0);
            UnsignedM1D MTDVecOffset(nslice, 0);
            UnsignedM1D MTDSourceLine(nslice, 0);
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                SITE site = s1.GetValue();
                if (ii < rec.NumRecords[site]) {
                    const UTLDigitalDlogMTDCache &MTDCache = GetMTDRecord(site, ii);
                    const std::vector<unsigned int> &MTDCycle = MTDCache.GetCycleCount();
                    const std::vector<unsigned int> &MTDVec = MTDCache.GetVectorOffset();
                    const std::vector<unsigned int> &MTDSrc = MTDCache.GetSourceOffset();
                    for (sl = 0; sl < nslice; sl++) {
                        int dataRatio = rec.DataRatio[sl];
                        MTDCount[site][sl] = (sl < MTDCycle.size()) ? MTDCycle[sl]  : 0;
                        MTDVecOffset[site][sl] = (sl < MTDVec.size()) ? (MTDVec[sl]/dataRatio) : 0;
                        MTDSourceLine[site][sl] = (sl < MTDSrc.size()) ? MTDSrc[sl] : 0;
                    }
                }
            }
            rec.MTDCount[ii] = MTDCount;
            rec.MTDVecOffset[ii] = MTDVecOffset;
            rec.MTDSourceLine[ii] = MTDSourceLine;
        }
    }
    else {
        rec.DomainName = UTL_VOID;
        rec.DataRatio = UTL_VOID;
        rec.MTDCount = UTL_VOID;
        rec.MTDVecOffset = UTL_VOID;
        rec.MTDSourceLine = UTL_VOID;
    }
}

static int AddHeaderPins(ArrayOfPinML &Arr, const PinML &Pins, bool pattern_pins = true)
{
    if (Pins.Valid()) {
    	int len = Arr.GetSize();
    	for (int ii = 0; ii < len; ii++) {
	    if (Pins.HasSameOrderAndPins(Arr[ii]))
                return pattern_pins ? ii : ~ii;		// return ones complement of index indicating pins did not come from pattern
	}
	Arr.Resize(len + 1, Pins);
        return pattern_pins ? len : ~len;		// return ones complement of index indicating pins did not come from pattern
    }
    return 0;
}

void UTLDigitalDlogSliceCache::
StuffPatternPinInfo(UTL::DigitalPatternPinStruct &rec)
{
    rec.NumRecords = 0;
    rec.FailingPinsCount = UTL_VOID;
    if (NumRecs < 1) {
	rec.Pins = UTL_VOID;
	rec.PinStatus = UTL_VOID;
	rec.DatalogChar = UTL_VOID;
	rec.HeaderPinIndex = UTL_VOID;
	rec.HeaderPins = UTL_VOID;
	return;
    }
    rec.Pins = Pins;
    if (Pins.Valid() && (Pins.GetNumPins() > 0)) {
	int npins = Pins.GetNumPins();
        int nslice = MTDSlice.size();
        if (nslice < 1)
            nslice = 1;
    	rec.NumRecords = RecTotals;
	rec.FailingPinsCount = NFailingPins;
	rec.PinStatus.Resize(NumActualRecs, npins, SV_CONTENT_LOSE);
	rec.DatalogChar.Resize(NumActualRecs, SV_CONTENT_LOSE);
        rec.HeaderPinIndex.Resize(NumActualRecs, nslice, 0, SV_CONTENT_LOSE);
	rec.HeaderPins.Resize(1, SV_CONTENT_LOSE);
	rec.HeaderPins[0] = Pins;
	int n_header_pins = 0;
        int site_offs = NumRecs;
    	for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
	    SITE site = *s1;
	    int nrecs = rec.NumRecords[site];
	    for (int ii = 0; ii < nrecs; ii++) {
	    	UTLDigitalDlogSiteCache &SCache = *(GetSiteRecord(site, ii));
		rec.PinStatus[site][ii] = SCache.PinStatus;
		rec.DatalogChar[site][ii] = SCache.DatalogChar.c_str();
                if (nslice == 1) {
                    if (SCache.HdrPgid >= 0) {
                        PinML pins = UTL_GetPinMLFromPgid(SCache.HdrPgid);
                        rec.HeaderPinIndex[site][ii][0] = AddHeaderPins(rec.HeaderPins, pins);
                    }
                }
                else if (nslice > 1) {
                    const UTLDigitalDlogMTDCache &MTDCache = GetMTDRecord(site, ii);
                    const std::vector<int> &hdr_pgids = MTDCache.GetHdrPgids();
                    if (hdr_pgids.size() == nslice) {
                        for (int si = 0; si < nslice; si++) {
                            if (hdr_pgids[si] >= 0) {
                                PinML pins = UTL_GetPinMLFromPgid(hdr_pgids[si]);
                                rec.HeaderPinIndex[site][ii][si] = AddHeaderPins(rec.HeaderPins, pins);
                            }
                            else {
                                unsigned int burstId = UTLBurstExecSupport::GetActiveBurstId();
                                if (burstId != UTLBaseWrapper::InvalidID) {
                                    UTLBurstExecSupport burst(burstId);
                                    PinML pins = burst.GetPins(MTDSlice[si]);
                                    rec.HeaderPinIndex[site][ii][si] = AddHeaderPins(rec.HeaderPins, pins, false);
                                }
                                else {
                                    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
                                    PinML pins = setup.GetPins(MTDSlice[si]);
                                    rec.HeaderPinIndex[site][ii][si] = AddHeaderPins(rec.HeaderPins, pins, false);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


void UTLDigitalDlogSliceCache::
SetFail(SITE site, int rec_num)
{
    if ((rec_num >= 0) && (rec_num < NumRecs))
        NFailingPins[site][rec_num]++;
}

int UTLDigitalDlogSliceCache::
GetTransactionCount() const
{
    return DriverTC;
}

void UTLDigitalDlogSliceCache::
Realloc(int new_num_recs)
{
    if (new_num_recs > NumAlloc) {
        SiteCache.resize(new_num_recs);
        NumAlloc = new_num_recs;
        for (int ii = 0; ii < NumAlloc; ii++) {
            if (SiteCache[ii] == NULL) {
                SiteCache[ii] = new UTLDigitalDlogSiteCache();
            }
        }
    }
}

void UTLDigitalDlogSliceCache::
FullCopy(const UTLDigitalDlogSliceCache &ot)
{
    Slice = ot.Slice;
    NumRecs = ot.NumRecs;
    FailOverflow = ot.FailOverflow;
    NumSites = ot.NumSites;
    Realloc(NumRecs * NumSites);
    ValidTotals = ot.ValidTotals;
    RecTotals = ot.RecTotals;
    Pins = ot.Pins;
    PinIndexLU = ot.PinIndexLU;
    Setup = ot.Setup;
    Result = ot.Result;
    Mode = ot.Mode;
    NFailingPins = ot.NFailingPins;
    DriverTC = ot.DriverTC;
    int nrecs = NumRecs * NumSites;
    for (int ii = 0; ii < nrecs; ii++) {
        if ((SiteCache[ii] != NULL) && (ot.SiteCache[ii] != NULL))
	    SiteCache[ii] -> FullCopy(*(ot.SiteCache[ii]));
    }
}

void UTLDigitalDlogSliceCache::
Merge(const std::vector<UTLDigitalDlogSliceCache *> &types)
{
    int ii;
    for (ii = 0; ii < types.size(); ii++) {
        if ((types[ii] != NULL) && (types[ii] -> Pins.Valid())) {
            Pins = types[ii] -> Pins;
            PinIndexLU = types[ii] -> PinIndexLU;
            break;
        }
    }
    FailOverflow = false;
    for (ii = 0; ii < types.size(); ii++)
        FailOverflow |= types[ii] -> FailOverflow;
    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
        SITE site = s1.GetValue();
        bool isPassing = true;
        Result[site] = TM_PASS;
        for (int zz = 0; zz < types.size(); zz++) {
            if (types[zz] -> Result[site] == UTL::TM_FAIL) {
                Result[site] = UTL::TM_FAIL;
                isPassing = false;
            }
        }
        NFailingPins[site] = 0;
        int offs = (site - 1) * NumRecs;
        int offs_end = site * NumRecs;
        std::vector<int> recoff(types.size(), offs);
                                                        // sort by ascending cycle count up to NumRecs
        int ndone = 0;
        bool not_done = true;
        while(not_done) {
                                                        // find next group
            int ref = -1;
            unsigned int refcount = 0;
            for (ii = 0; ii < types.size(); ii++) {
                if (recoff[ii] < offs_end) {
                    if ((types[ii] -> SiteCache[recoff[ii]] -> ValidRec) && (types[ii] -> SiteCache[recoff[ii]] -> IsPassing == isPassing)) {
                        if (ref < 0) {
                            ref = ii;
                            refcount = types[ii] -> SiteCache[recoff[ii]] -> CycleCount;
                        }
                        else {
                            if (types[ii] -> SiteCache[recoff[ii]] -> CycleCount < refcount) {
                                ref = ii;
                                refcount = types[ii] -> SiteCache[recoff[ii]] -> CycleCount;
                            }
                        }
                    }
                }
            }
            if (ref >= 0) {
                std::vector<UTLDigitalDlogSiteCache *> recs(1, types[ref] -> SiteCache[recoff[ref]]);
                recoff[ref]++;
                for (ii = ref+1; ii < types.size(); ii++) {     // collect all records for the same cycle
                    if ((recoff[ii] < offs_end) && (types[ii] -> SiteCache[recoff[ii]] -> CycleCount == refcount)) {
                        recs.push_back(types[ii] -> SiteCache[recoff[ii]]);
                        recoff[ii]++;
                    }
                }
                if (recs.size() > 0)
                    SiteCache[offs] -> Merge(recs);
                offs++;
                ndone++;
                if (types[ref] -> FailOverflow[site] && ((recoff[ref] >= offs_end) || (types[ref] -> SiteCache[recoff[ref]] -> ValidRec == false))) {
                    // terminate on last record if fail overflow is set
                    RecTotals[site] = ndone;
                    not_done = false;
                }
            }
            else {                                      // sorted all the records
                RecTotals[site] = ndone;
                not_done = false;
            }
            if (ndone >= NumRecs) {                     // Got all the allocated records
                RecTotals[site] = ndone;
                not_done = false;
            }
        }
    }
}

void UTLDigitalDlogSliceCache::
MergeMTD(const std::vector<UTLDigitalDlogSliceCache *> &SliceData)
{
    for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
        SITE site = s1.GetValue();
        Result[site] = TM_PASS;
        FailOverflow = false;
        for (int zz = 0; zz < SliceData.size(); zz++) {
            FailOverflow |= SliceData[zz] -> FailOverflow;
            if (SliceData[zz] -> Result[site] == UTL::TM_FAIL)
                Result[site] = UTL::TM_FAIL;
        }
    }
                                                // Collect the time based information for each valid record for each slice
    std::vector<std::map<unsigned int, std::vector<int> > > Sort(SliceData.size());     // slice index array, map of cycle counts, array of site indexes
    std::vector<std::vector<UTLCycleInfo> > SortInfo(SliceData.size());                 // slice index array, by sorted list of cycle counts
    int num_sortable = 0;
    int nrecs = NumRecs * NumSites;
    UTL_PSBurstManager *psman = UTL_BurstManager::instance() -> GetActivePatSetup();
    UTL_PatternBurstExec *exec = (psman != NULL) ? psman -> GetActiveExec() : NULL;
    int si = 0, ii = 0;
    if (exec != NULL) {
        for (si = 0; si < SliceData.size(); si++) {
            if (SliceData[si] != NULL) {
                for (ii = 0; ii < nrecs; ii++) {
                    if (SliceData[si] -> SiteCache[ii] -> ValidRec) {
                        std::map<unsigned int, std::vector<int> >::iterator it3 = Sort[si].find(SliceData[si] -> SiteCache[ii] -> CycleCount);
                        if (it3 == Sort[si].end()) {
                            std::vector<int> temp(1, ii);
                            Sort[si][SliceData[si] -> SiteCache[ii] -> CycleCount] = temp;
                        }
                        else
                            it3 -> second.push_back(ii);
                    }
                }
            }
            std::vector<unsigned int> Cycles(Sort[si].size());
            ii = 0;
            for (std::map<unsigned int, std::vector<int> >::iterator it3 = Sort[si].begin(); it3 != Sort[si].end(); ++it3)
                Cycles[ii++] = it3 -> first;
            if (exec -> GetMTDInfo(SliceData[si] -> Slice, Cycles, SortInfo[si]))
                num_sortable++;
        }
    }
    MTDSlice.resize(SliceData.size());
    MTDCache.resize(nrecs);
                                                                        // build pin lookup from slice to PatSetup for performance reasons
    std::vector<std::vector<int> > PinLU(SliceData.size());             // lookup from Slice pin index to PatSetup pin index
    for (si = 0; si < SliceData.size(); si++) {
        int npins = SliceData[si] -> Pins.GetNumPins();
        if (npins > 0) {
            PinLU[si].resize(npins, -1);
            for (ii = 0; ii < npins; ii++)
                PinLU[si][ii] = Pins.Find(SliceData[si] -> Pins[ii]);
        }
        MTDSlice[si] = SliceData[si] -> Slice;
    }
	// Reference SliceIndex is largest DataRatio on the first Domain
    int ref_si = 0;
    for (si = 1; si < SliceData.size(); si++)
        if ((MTDSlice[si].GetDomainId() == MTDSlice[ref_si].GetDomainId()) && (MTDSlice[si].GetDataRatio() > MTDSlice[ref_si].GetDataRatio()))
            ref_si = si;
    RefSliceIndex = ref_si;
    
    if (num_sortable == SliceData.size()) {             // got all the sorting information, go do it
        // Sort and SortInfo contain per Slice information all the start and end times for all cycles within the DlogSiteCache
        // objects. The objective is to use this data to sort all the DlogSiteCache objects per site and merge all that coincide
        // by time together.
                                                        // Build a fast lookup from Cycle count to Sort and SortInfo
        std::vector<std::map<unsigned int, int> > SortLU(SliceData.size());
        for (si = 0; si < SliceData.size(); si++)
            for (ii = 0; ii < SortInfo[si].size(); ii++)
                if (SortInfo[si][ii].Cycle > 0)
                    SortLU[si][SortInfo[si][ii].Cycle] = ii;

                                                        // Work through records, sort by relative cycle fails, discard additionals
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            SITE site = s1.GetValue();
            Result[site] = TM_PASS;                     // initialize
            bool all_passing = true;
            for (ii = 0; ii < SliceData.size(); ii++) {
                if (SliceData[ii] -> Result[site] == UTL::TM_FAIL) {
                    Result[site] = UTL::TM_FAIL;
                    all_passing = false;
                }
            }
            int64_t overflow_time = 9223372036854775807LL;
            if (FailOverflow[site]) {
                for (si = 0; si < SliceData.size(); si++) {
                    if ((SliceData[si] -> FailOverflow[site]) && (SliceData[si] -> Result[site] == UTL::TM_FAIL)) {
                        int last_fail_ii = SortLU[si].rbegin() -> second;
                        if ((last_fail_ii >= 0) && (last_fail_ii < SortInfo[si].size()))
                            if (overflow_time > SortInfo[si][last_fail_ii].CycleEnd)
                               overflow_time = SortInfo[si][last_fail_ii].CycleEnd;
                    }
                }
            }
            NFailingPins[site] = 0;                     // initialize
            int offs = (site - 1) * NumRecs;
            int offs_start = offs;
            int offs_end = site * NumRecs;
            std::vector<int> recoff(SliceData.size(), offs);
                                                        // sort by ascending cycle count up to NumRecs
            int ndone = 0;
            bool not_done = true;
            bool is_passing = true;
            while(not_done) {
                                                        // find next group
                int ref = -1;
                bool ref_passing = false;
                int64_t reftime = 0, endtime;
                for (si = 0; si < SliceData.size(); si++) {
                    if (recoff[si] < offs_end) {
                        if ((ref < 0) && (SliceData[si] -> SiteCache[recoff[si]] -> ValidRec)) {
                            ref = si;
                            unsigned int refcount = SiteCache[recoff[si]] -> CycleCount;
                            std::map<unsigned int, int>::iterator it1 = SortLU[si].find(SliceData[si] -> SiteCache[recoff[si]] -> CycleCount);
                            if (it1 != SortLU[si].end()) {
                                reftime = SortInfo[si][it1 -> second].CycleStart;
                                endtime = SortInfo[si][it1 -> second].CycleEnd;
                                ref_passing = SliceData[si] -> SiteCache[recoff[si]] -> IsPassing;
                            }
                        }
                        else if (SliceData[si] -> SiteCache[recoff[si]] -> ValidRec) {
                            std::map<unsigned int, int>::iterator it1 = SortLU[si].find(SliceData[si] -> SiteCache[recoff[si]] -> CycleCount);
                            if (it1 != SortLU[si].end()) {
                                int64_t ttime = SortInfo[si][it1 -> second].CycleStart;
                                if ((ttime < reftime) || (ref_passing && (SliceData[si] -> SiteCache[recoff[si]] -> IsPassing == false) && (ttime < endtime))) {
                                    ref = si;
                                    reftime = ttime;
                                    endtime = SortInfo[si][it1 -> second].CycleEnd;
                                    ref_passing = SliceData[si] -> SiteCache[recoff[si]] -> IsPassing;
                                }
                            }
                        }
                    }
                }
                if ((ref >= 0) && (reftime < overflow_time)) {
                    std::vector<UTLDigitalDlogSiteCache *> recs(SliceData.size(), NULL);
                    std::map<unsigned int, int>::iterator it1 = SortLU[ref].find(SliceData[ref] -> SiteCache[recoff[ref]] -> CycleCount);
                    if ((is_passing == false) && (SliceData[ref] -> SiteCache[recoff[ref]] -> IsPassing == true)) {
                        recoff[ref]++;
                        continue;
                    }
                    recs[ref] = SliceData[ref] -> SiteCache[recoff[ref]];
                    if (SliceData[ref] -> SiteCache[recoff[ref]] -> IsPassing == false)
                        is_passing = false;
                    recoff[ref]++;
                     
                    for (si = 0; si < SliceData.size(); si++) { // collect all records for the same cycle
                        if ((si != ref) && (recoff[si] < offs_end)) {
                            it1 = SortLU[si].find(SliceData[si] -> SiteCache[recoff[si]] -> CycleCount);
                            bool found = false;
                            if (it1 != SortLU[si].end()) {
                                int64_t tstart = SortInfo[si][it1 -> second].CycleStart;
                                int64_t tend = SortInfo[si][it1 -> second].CycleEnd;
                                if (((reftime >= tstart) && (reftime < tend)) || (all_passing && (endtime == tend))) {
                                    recs[si] = SliceData[si] -> SiteCache[recoff[si]];
                                    recoff[si]++;
                                    found = true;
                                }
                            }
                            if ((found == false) && (recoff[si] > offs_start)) {                
                                        // with MTD it's possible this domain matches multiple fails in faster domains
                                it1 = SortLU[si].find(SliceData[si] -> SiteCache[recoff[si] - 1] -> CycleCount);
                                if (it1 != SortLU[si].end()) {
                                    int64_t tstart = SortInfo[si][it1 -> second].CycleStart;
                                    int64_t tend = SortInfo[si][it1 -> second].CycleEnd;
                                    if ((reftime >= tstart) && (reftime < tend))
                                        recs[si] = SliceData[si] -> SiteCache[recoff[si] - 1];
                                }
                            }
                        }
                    }
                    MTDCache[offs].Resize(SliceData.size());
                    for (si = 0; si < SliceData.size(); si++) {
                        if (recs[si] != NULL)
                             MTDCache[offs].SetValues(si, recs[si] -> CycleCount, recs[si] -> VecOffset, recs[si] -> SourceLine, recs[si] -> HdrPgid);
                        else if (exec != NULL) {        // Fill in the gap - exec should not be NULL because of above logic but don't want crashing code
                             EV_VSegData sinfo;
                             int domainId = SliceData[si] -> Slice.GetDomainId();
                             int dataRatio = SliceData[si] -> Slice.GetDataRatio();
                             if (exec -> GetSegmentInfo(SliceData[si] -> Slice, reftime, sinfo)) {
                                PatternLV *patlv = EV_CURTP -> GetPatternLV(sinfo.Pid);
                                int fline = 0;
                                int wft_offset = sinfo.GetWFTVectorOffset();
				int hdr_pgid = -1;
                                if (patlv != NULL) {
                                    EVO_TIPattern *tipat = patlv -> GetParentObj();
                                    if (tipat != NULL) {
                                        PatternLV *gen_patlv = (domainId >= 0) ? tipat -> GetGenericPatternLV(domainId) : tipat -> GetGenericPatternLV(0);
                                        if ((gen_patlv != NULL) && (wft_offset >= 0) && (wft_offset < gen_patlv -> GetPatternSize())) {
                                            gen_patlv -> GetEVOLineNumber(wft_offset, fline, 0);
                                            EV_HeaderId hid = gen_patlv -> GetHeaderId(wft_offset);
                                            EVO_SignalHeader *sh = hid.Valid() ? hid.GetHeader() : NULL;
                                            if (sh != NULL)
                                                hdr_pgid = sh -> GetSignalPins();
                                        }
                                    }
                                }
                                MTDCache[offs].SetValues(si, sinfo.GetCount(), sinfo.Offset, (fline > 0) ? fline : 0, hdr_pgid);
                            }
                        }
                    }
                    
                    SiteCache[offs] -> CycleCount = MTDCache[offs].GetCycleCount()[ref_si];
                    SiteCache[offs] -> PatternObj = recs[ref] -> PatternObj;
                    SiteCache[offs] -> VecOffset =  MTDCache[offs].GetVectorOffset()[ref_si];
                    SiteCache[offs] -> SourceFile = recs[ref] -> SourceFile;
                    SiteCache[offs] -> SourceLine =  MTDCache[offs].GetSourceOffset()[ref_si];
                    SiteCache[offs] -> MergeMTD(recs, PinLU);
                    offs++;
                    ndone++;
                }
                else {                                  // sorted all the records
                    RecTotals[site] = ndone;
                    not_done = false;
                }
                if (ndone >= NumRecs) {                 // Got all the allocated records
                     RecTotals[site] = ndone;
                     not_done = false;
                }
            }
        }

        return;
    }

        // default rule, sort by arbitrary cycle rule using MTD ratios as multiplier. This is different in behavior than sorted rule 
        // because it will not combine fails on slices where the cycle intersect at the same duration in time.
    const EVO_PatSetup *setup = (psman != NULL) ? psman -> GetPatSetup() : NULL;
    EVP_PatternGroup *pg = (setup != NULL) ? setup -> GetCpgid().GetPatternGroup() : NULL;
    if (pg != NULL) {
        // Use MTDRatio to increase cycle counts on slower domains, use DataRatio to reduce it back. Should normalize all the cycle  counts
        // at the point of compare. Update truncate counts to be relative to reference slice after dividing with that slice's multiplier.
        // Example: MTDRatio:DataRatios:        2:1,    3:1,    8:1,    8:2 
        // With fails at:                        50,    40,     30,     20.
        // Computed Multi:                       2.0,   3.0,    8.0,    4.0
        // Relative cycle fails:                100.0,  120.0,  240.0,  80.0
        // Normalized counts to 1st slice:      50,     60,     120,    40
        std::vector<double> Multi(SliceData.size(), 1.0);
        for (si = 0; si < SliceData.size(); si++)
             Multi[si] = double(pg -> GetDomainRatio(pg -> GetDomainIndex(SliceData[si] -> Slice.GetDomainId()))) / double(SliceData[si] -> Slice.GetDataRatio());
                                                        // Work through records, sort by relative cycle fails, discard additionals
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            SITE site = s1.GetValue();
            Result[site] = TM_PASS;                     // initialize
            for (ii = 0; ii < SliceData.size(); ii++)
                if (SliceData[ii] -> Result[site] == UTL::TM_FAIL)
                    Result[site] = UTL::TM_FAIL;
            NFailingPins[site] = 0;                     // initialize
            int offs = (site - 1) * NumRecs;
            int offs_start = offs;
            int offs_end = site * NumRecs;
            std::vector<int> recoff(SliceData.size(), offs);
                                                        // sort by ascending cycle count up to NumRecs
            int ndone = 0;
            bool not_done = true;
            while(not_done) {
                                                        // find next group
                int ref = -1;
                double refcount = 0.0;
                for (si = 0; si < SliceData.size(); si++) {
                    if (recoff[si] < offs_end) {
                        if ((ref < 0) && (SliceData[si] -> SiteCache[recoff[si]] -> ValidRec)) {
                             ref = si;
                             refcount = SliceData[si] -> SiteCache[recoff[si]] -> CycleCount * Multi[si];
                        }
                        else if ((recoff[si] < offs_end) && SliceData[si] -> SiteCache[recoff[si]] -> ValidRec) {
                            double rel_count = SliceData[si] -> SiteCache[recoff[si]] -> CycleCount * Multi[si];
                            if (rel_count < refcount) {
                                ref = si;
                                refcount = rel_count;
                            }
                        }
                    }
                }
                if (ref >= 0) {
                    double next_count = refcount + Multi[ref];          // next cycle for this slice
                    std::vector<UTLDigitalDlogSiteCache *> recs(SliceData.size(), NULL);
                    recs[ref] = SliceData[ref] -> SiteCache[recoff[ref]];
                    bool has_overflow = SliceData[ref] -> FailOverflow[site];
                    recoff[ref]++;
                    for (si = 0; si < SliceData.size(); si++) { // collect all records for the same cycle
                        if ((si != ref) && (recoff[si] < offs_end)) {
                            bool found = false;
                            double rel_count = SliceData[si] -> SiteCache[recoff[si]] -> CycleCount * Multi[si];
                            if ((rel_count >= refcount) && (rel_count < next_count)) {
                                recs[si] = SliceData[si] -> SiteCache[recoff[si]];
                                recoff[si]++;
                                found = true;
                            }
                            if ((found == false) && (recoff[si] > offs_start)) {
                                        // with MTD it's possible this domain matches multiple fails in faster domains
                                rel_count = SliceData[si] -> SiteCache[recoff[si] - 1] -> CycleCount * Multi[si];
                                if ((rel_count >= refcount) && (rel_count < next_count))
                                    recs[si] = SliceData[si] -> SiteCache[recoff[si] - 1];
                            }
                        }
                    }
                    MTDCache[offs].Resize(SliceData.size());
                    SiteCache[offs] -> CycleCount = (unsigned int)((refcount + (Multi[ref_si] - 1)) / Multi[ref_si]);
                    SiteCache[offs] -> PatternObj = recs[ref] -> PatternObj;
                    SiteCache[offs] -> VecOffset = recs[ref] -> VecOffset;     		// HELP! - this is not correct unless ref is reference slice
                    SiteCache[offs] -> SourceFile = recs[ref] -> SourceFile;
                    SiteCache[offs] -> SourceLine = recs[ref] -> SourceLine;   		// HELP! - this is not correct unless ref is reference slice
                    for (si = 0; si < SliceData.size(); si++) {
                        if (recs[si] != NULL)
                             MTDCache[offs].SetValues(si, recs[si] -> CycleCount, recs[si] -> VecOffset, recs[si] -> SourceLine, recs[si] -> HdrPgid);
                        else {
                            double count = refcount / Multi[si];
                            int hdrpgid = -1;
                            if ((exec != NULL) && (SliceData[si] != NULL)) {
                                PinML hpins = exec -> GetPins(SliceData[si] -> Slice);
                                if (hpins.GetNumPins() > 0)
                                    hdrpgid = UTL_GetPgidFromPinML(hpins);
                            }
                            MTDCache[offs].SetValues(si, (unsigned int)count, 0, 0, hdrpgid);	// HELP! the vec offset and source line are incorrect
                        }
                    }
                    SiteCache[offs] -> MergeMTD(recs, PinLU);
                    offs++;
                    ndone++;
                    if (has_overflow && ((recoff[ref] >= offs_end) || (SliceData[ref] -> SiteCache[recoff[ref]] -> ValidRec == false))) {	// terminate on last record if fail overflow is set
                        RecTotals[site] = ndone;
                        not_done = false;
                    }
                }
                else {                                  // sorted all the records
                    RecTotals[site] = ndone;
                    not_done = false;
                }
                if (ndone >= NumRecs) {                 // Got all the allocated records
                     RecTotals[site] = ndone;
                     not_done = false;
                }
            }
        }
    }
}

struct utl_back_info {
    char Alias;					// Alias that is looked up from pattern
    int Index;					// Index in Datalog string
    std::set<std::pair<int, UTL::SITE> > Rec;	// rec number and site of record to update
    utl_back_info() : Alias('\0'), Index(-1), Rec() { }
};

void UTLDigitalDlogSliceCache::
ProcessEnhancedChars()
{
    if (Result == TM_RESULT::TM_PASS)
        return;				// should not be any fail characters because all sites are passing
    UTL_BurstManager *bman = UTL_BurstManager::instance();
    UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
    const EVO_PatSetup *psetup = psman -> GetPatSetup();
    const EV_Clocking *clock = (psetup != NULL) ? psetup -> GetClockingControl() : NULL;
    if (clock == NULL)
        return;
    int nslice = clock -> GetNumSlices();
    int nsites = 0, si, ri, ii;
    const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
    std::map<int, int> slice_lu;
    int def_domain = clock -> GetDomainId(0);
    if (MTDCache.size() > 0) {		// MTD configuration
        EV_Pgid pat_pgid = psetup -> GetPatSetupPatternPgid();
        int npins = 0;
        int *pins = pat_pgid.GetPinList(npins);
        for (ii = 0; ii < npins; ii++)
            slice_lu[pins[ii]] = clock -> GetSliceIndexForPin(pins[ii]);
    }
//           Pattern               Vec                    Pgid  Bit   everything else
    std::map<PatternLV *, std::map<int, std::map<std::pair<int, int>, struct utl_back_info> > > Info;

	// find the fail characters
    for (si = 0; si < nsites; si++) {
        UTL::SITE site = sites[si];
        int nrecs = RecTotals[site];
        for (ri = 0; ri < nrecs; ri++) {
            UTLDigitalDlogSiteCache *site_rec = GetSiteRecord(site, ri);
            if ((site_rec != NULL) && (site_rec -> IsPassing == false) && site_rec -> PatternObj.Valid()) {
                int vec = site_rec -> VecOffset;
                EVO_TIPattern *tipat = EV_CURTP -> GetTIPattern(site_rec -> PatternObj.GetIdentifier());
                if (tipat != NULL) {
                    PatternLV *patlv = tipat -> GetGenericPatternLV(def_domain);
                    EV_Pgid pgid(UTL_GetPgidFromPinML(site_rec -> Pins));
                    if (pgid.Valid()) {
                        int npins = 0;
                        int *pins = pgid.GetPinList(npins);
                        for (ii = 0; ii < npins; ii++) {
                            if (site_rec -> DatalogChar[ii] == 'F') {
                                int dataRatio = 1;
                                if (MTDCache.size() > 0) {
                                    const UTLDigitalDlogMTDCache &mtd_rec = GetMTDRecord(site, ri);
                                    int sliceIndex = slice_lu[pins[ii]];
                                    vec = mtd_rec.GetVectorOffset()[sliceIndex];
                                    patlv = tipat -> GetGenericPatternLV(clock -> GetDomainId(sliceIndex));
                                    dataRatio = MTDSlice[sliceIndex].GetDataRatio();
                                }
                                if ((patlv != NULL) && (vec >= 0) && (vec/dataRatio < patlv -> GetPatternSize())) {
                                    utl_back_info &binfo = Info[patlv][vec][std::pair<int, int>(pins[ii], site_rec -> ScanBit)];
                                    binfo.Index = ii;
                                    binfo.Rec.insert(std::pair<int, SITE>(ri, site));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
	// lookup the alias characters
//           Pgid          From  To
    std::map<int, std::map<char, char> > AliasInfo;
    for (auto it1 = Info.begin(); it1 != Info.end(); ++it1) {		// for each pattern domain
        PatternLV *pat = it1 -> first;
        if (pat != NULL) {
            for (auto it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2) {		// for each vector (blocks next)
                for (auto it3 = it2 -> second.begin(); it3 != it2 -> second.end(); ++it3) {	// for each pgid / scanbit pair
                    char alias = pat -> GetPinAlias(it2 -> first, it3 -> first.first, (it3 -> first.second > 0) ? it3 -> first.second - 1 : -1);
                    AliasInfo[it3 -> first.first][alias] = '\0';
                    it3 -> second.Alias = alias;
                }
            }
        }
    }

	// process the characters to L,H,M,V
    for (auto it4 = AliasInfo.begin(); it4 != AliasInfo.end(); ++it4) {		// for each pgid
        const UNO_AliasMap *aliasmap = psetup -> GetAliasMap(it4 -> first);
        if (aliasmap != NULL) {
            for (auto it5 = it4 -> second.begin(); it5 != it4 -> second.end(); ++it5) {
                UNAM_SOURCE alias_source;
                UNAM_DIR alias_dir;
                int adata;
                char ref_alias;
                if ((aliasmap -> GetAliasData(it5 -> first, alias_source, alias_dir, adata, ref_alias)) && ((alias_dir == UNAM_DIR_OUTPUT) || (alias_dir == UNAM_DIR_BOTH))) {
                    switch(adata) {
                        case 0:
                            it5 -> second = 'L';
                            break;
                        case 1:
                            it5 -> second = 'H';
                            break;
                        case 256:
                            it5 -> second = 'M';
                            break;
                        case 257:
                            it5 -> second = 'V';
                            break;
                        default:
                            break;
                    }
                }
            }
        }
    }

	// update the fail characters
    for (auto it6 = Info.begin(); it6 != Info.end(); ++it6) {		// for each pattern domain
        PatternLV *pat = it6 -> first;
        if (pat != NULL) {
            for (auto it7 = it6 -> second.begin(); it7 != it6 -> second.end(); ++it7) {		// for each vector (blocks next)
                for (auto it8 = it7 -> second.begin(); it8 != it7 -> second.end(); ++it8) {	// for each pgid / scanbit pair
                    if (AliasInfo.find(it8 -> first.first) != AliasInfo.end()) {
                        auto it9 = AliasInfo[it8 -> first.first].find(it8 -> second.Alias);
                        if ((it9 != AliasInfo[it8 -> first.first].end()) && (it9 -> second != '\0')) {
                            for (auto ita = it8 -> second.Rec.begin(); ita != it8 -> second.Rec.end(); ++ita) {
                                UTLDigitalDlogSiteCache *site_rec = GetSiteRecord(ita -> second, ita -> first);
                                if ((site_rec != NULL) && (it8 -> second.Index >= 0))
                                    site_rec -> DatalogChar[it8 -> second.Index] = it9 -> second;
                            }
                        }
                    }
                }
            }
        }
    }
}

// ***************************************************************************** 

class DlogCacheGlobals
{
public:
    DlogCacheGlobals() : Sections() { };
    ~DlogCacheGlobals();

    std::vector<UTLDigitalDlogCache *> Sections;                 // Multiple instances for ConcurrentTest support
};

static DlogCacheGlobals DlogCachePtrs;

DlogCacheGlobals::~DlogCacheGlobals()
{
    for (int ii = 0; ii < Sections.size(); ii++)
        if (Sections[ii] != NULL)
            delete Sections[ii];
    Sections.clear();
}

UTLDigitalDlogCache::
UTLDigitalDlogCache() : ResultTC(-1), Caches(), ResultCache(NULL)
{
}

UTLDigitalDlogCache::
~UTLDigitalDlogCache()
{
    for (std::map<int, std::map<UTLDigitalSlice, UTLDigitalDlogSliceCache *> >::iterator it1 = Caches.begin(); it1 != Caches.end(); ++it1) 
        for (std::map<UTLDigitalSlice, UTLDigitalDlogSliceCache *>::iterator it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2)
            if (it2 -> second != NULL)
                delete it2 -> second;
    Caches.clear();
    if (ResultCache != NULL)
        delete ResultCache;
}

UTLDigitalDlogCache *UTLDigitalDlogCache::
instance()
{
    int section = ev_RunTime.GetActiveSection();                // Concurrent Test support
    if (section < 0)
        section = 0;
    if (section >= DlogCachePtrs.Sections.size())
        DlogCachePtrs.Sections.resize(section + 1, NULL);
    if (DlogCachePtrs.Sections[section] == NULL)
        DlogCachePtrs.Sections[section] = new UTLDigitalDlogCache();
    return DlogCachePtrs.Sections[section];
}

UTLDigitalDlogSliceCache *UTLDigitalDlogCache::
GetDriverCache(int hw_type, const UTLDigitalSlice &slice)
{
    int tc = UTL_BurstManager::instance() -> GetRTVCache().GetTransactionCount();
    std::map<UTLDigitalSlice, UTLDigitalDlogSliceCache *> &rec = Caches[hw_type];
    std::map<UTLDigitalSlice, UTLDigitalDlogSliceCache *>::iterator it1 = rec.find(slice);
    if (it1 == rec.end()) {
        UTLDigitalDlogSliceCache *ptr = new UTLDigitalDlogSliceCache(hw_type, slice);
        rec[slice] = ptr;
        return ptr;
    }
    return it1 -> second;
}

UTLDigitalDlogSliceCache *UTLDigitalDlogCache::
GetResultCache()
{
    if (ResultCache == NULL)
        ResultCache = new UTLDigitalDlogSliceCache(-1, UTLDigitalSlice(0, 0));
    int tc = UTL_BurstManager::instance() -> GetRTVCache().GetTransactionCount();
    if (tc != ResultTC) {                       // rebuild the ResultCache
        UTL_BurstManager *bman = UTL_BurstManager::instance();
        UTL_PSBurstRTV &rtv = bman -> GetRTVCache();
        if (rtv.GetDlogMode() == DIGITAL_COLLECT_SCAN) {	// transfer data from Scan
            UTLDigitalScanFailCache *scan_cache = UTLDigitalScanFailCache::instance();
            UTL::DigitalScanInfoStruct scanrec;
            int burstid = UTL_BurstManager::instance() -> GetRTVCache().GetBurstId();
            if (scan_cache -> StuffScanFails(scanrec)) {		// build local setup based on scan information
                const UTL::DigitalScanInfoStruct &srec = (const UTL::DigitalScanInfoStruct &)scanrec;
                ResultCache -> Initialize(true);
                DatalogFilterS Ena = TestProg.GetDatalogEnable();
                DigitalCollectModeS dlog_mode = UTLTestProgSupport::GetFuncDlogPinsEnable() ? (Ena == DATALOG_FILTER_FAIL) ? DIGITAL_COLLECT_PIN_FAILS : DIGITAL_COLLECT_ALL_PINS : DIGITAL_COLLECT_PATTERN;
                ResultCache -> Mode = dlog_mode;
                UTLBurstExecSupport burst(burstid);
                int func_fails = ResultCache -> NumRecs;
                for (auto its2 = scan_cache -> SliceCache.begin(); its2 != scan_cache -> SliceCache.end(); ++its2) { 	// for each slice
                    for (auto ith = its2 -> second.begin(); ith != its2 -> second.end(); ++ith) {				// for each hw_type
                        UTLDigitalDlogSliceCache *drcache = GetDriverCache(ith -> first, its2 -> first);
                        if ((drcache != NULL) && (ith -> second != NULL)) {
                            drcache -> Initialize(true);
                            drcache -> Mode = dlog_mode;
                        }
                    }
                }
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SITE site = *s1;
                    int nrecs = srec.NumRecords[site];
                    const unsigned int *cycles = NULL, *fpin = NULL, *uend = NULL;
                    srec.FailCount[site].GetPointers(cycles, uend);
                    srec.FailPin[site].GetPointers(fpin, uend);
                    for (auto its = scan_cache -> SliceCache.begin(); its != scan_cache -> SliceCache.end(); ++its) { 	// for each slice
                        PinML slice_pins = burst.GetPins(its -> first);
                        for (auto ith = its -> second.begin(); ith != its -> second.end(); ++ith) {				// for each hw_type
                            UTLDigitalDlogSliceCache *drcache = GetDriverCache(ith -> first, its -> first);
                            if ((drcache != NULL) && (ith -> second != NULL)) {
                                if (ith -> second -> NumFails[site] > 0) {		// failing site
					// Build a lookup of indexes into srec.Pins for this slice and hw_type
                                    utl_IPinML islice_pins = UTL_GetInternalPinML(slice_pins);
                                    islice_pins.SetFilter(ith -> second -> GetHWTypes());
                                    std::set<int> pi_used;
                                    std::map<int, int> pgid_lu;
                                    for (utl_IPinMLIter ip1 = islice_pins.Begin(SITE(site)); !ip1.End(); ++ip1) {
                                        int loc = srec.Pins.Find(slice_pins[(*ip1).GetPinIndex()]);
                                        if (loc >= 0) {
                                            pi_used.insert(loc);
                                            pgid_lu[loc] = UTL_GetPgidFromPinM(srec.Pins[loc]);
                                        }
                                    }
                                        // Get the first nfails cycle counts for this slice and hw_type 
                                    std::set<unsigned int> fcycles;
                                    int nfails = (ith -> second -> NumFails[site] > func_fails) ? func_fails : ith -> second -> NumFails[site];
                                    for (auto itf = ith -> second -> Fails[site].begin(); itf != ith -> second -> Fails[site].end(); ++itf) {
                                        fcycles.insert(itf -> first);
                                        if (fcycles.size() >= nfails)
                                            break;
                                    }
					// Find starting records in srec fails representing my pins and cycles
                                    std::map<unsigned int, int> fail_start;
                                    int ii;
            				// Find up to func_fails of fail cycles
                                    for (ii = 0; ii < nrecs; ii++) {
                                        if ((fcycles.find(cycles[ii]) != fcycles.end()) && (fail_start.find(cycles[ii]) == fail_start.end()) && (pi_used.find(fpin[ii]) != pi_used.end())) {
                                            fail_start[cycles[ii]] = ii;
                                            if (fail_start.size() >= func_fails)
                                                break;
                                        }
                                    }
					// Stuff the input for the DlogSiteCache from srec data
                                    std::map<unsigned int, UTLDigitalDlogSiteCache *> fail_scache;
                                    int cnt = 0;
            				// program the pattern information
                                    const int *iend = NULL, *patis = NULL, *vecs = NULL, *sreg = NULL, *sbit = NULL;
                                    srec.PatternIndex[site].GetPointers(patis, iend);
                                    srec.PatternVec[site].GetPointers(vecs, iend);
                                    srec.ScanRegister[site].GetPointers(sreg, iend);
                                    srec.ScanBit[site].GetPointers(sbit, iend);
                                    for (std::map<unsigned int, int>::iterator it1 = fail_start.begin(); it1 != fail_start.end(); ++it1) {
                                        fail_scache[it1 -> first] = drcache -> GetSiteRecord(site, cnt++);
                                        fail_scache[it1 -> first] -> SetPatternInfo(false, it1 -> first, srec.Patterns[patis[it1 -> second]], vecs[it1 -> second], 1);
                                        if (sreg[it1 -> second] >= 0)
                                            fail_scache[it1 -> first] -> SetScanInfo(sreg[it1 -> second], sbit[it1 -> second]);
                                    }
                                        
            				// Always put the pin information in since collect mode comes from datalog system
                                    for (ii = 0; ii < nrecs; ii++) {
                                        if ((fail_start.find(cycles[ii]) != fail_start.end()) && (pi_used.find(fpin[ii]) != pi_used.end())) {
                                            if (pgid_lu.find(fpin[ii]) != pgid_lu.end())
                                                fail_scache[cycles[ii]] -> SetPinFail(pgid_lu[fpin[ii]], 'F');
                                        }
                                    }
                                }
                                else {			// passing site
                                    UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(burstid);
                                    if (gen_exec != NULL) {
                                        unsigned int cycles = 0;
                                        UTL::Pattern pat;
                                        unsigned int vec; 
                                        gen_exec -> GetFullExecutionInfo(its -> first, cycles, pat, vec);
                                        UTLDigitalDlogSiteCache *site_cache = drcache -> GetSiteRecord(site, 0);
                                        site_cache -> SetPatternInfo(true, cycles, pat, vec, 1);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        else
            ResultCache -> Initialize();
        bool valid_results = false;
        if (ResultCache -> GetMaxRecords() > 0) {
            ResultCache -> Result = UTL::TM_PASS;
                                                // find all applicable SliceCaches and sort them
            std::vector<UTLDigitalSlice> SliceIndex;
            std::vector<std::vector<UTLDigitalDlogSliceCache *> > BySlice;
            int num = 0;
            for (std::map<int, std::map<UTLDigitalSlice, UTLDigitalDlogSliceCache *> >::iterator it1 = Caches.begin(); it1 != Caches.end(); ++it1) {
                for (std::map<UTLDigitalSlice, UTLDigitalDlogSliceCache *>::iterator it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2) {
                    if ((it2 -> second != NULL) && (it2 -> second -> GetTransactionCount() == tc)) {    // filter out anything that does not belong to our run
                        const UTLDigitalSlice &slice = it2 -> second -> GetSlice();
                        bool found = false;
                        for (int si = 0; si < SliceIndex.size(); si++) {
                            if (SliceIndex[si] == slice) {
                                BySlice[si].push_back(it2 -> second);
                                found = true;
                                num++;
                                break;
                            }
                        }
                        if (found == false) {
                            SliceIndex.push_back(slice);
                            std::vector<UTLDigitalDlogSliceCache *> arr(1, it2 -> second);
                            BySlice.push_back(arr);
                            num++;
                        }
                    }
                }
            }
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
            for (int si = 0; si < BySlice.size(); si++) {
                std::vector<UTLDigitalDlogSiteCache *> pass_recs;
                UTLDigitalSlice slice;
                for (int di = 0; di < BySlice[si].size(); di++) {
                    if ((BySlice[si][di] != NULL) && (BySlice[si][di] -> GetResult().AnyEqual(TM_PASS))) {
                        slice = BySlice[si][di] -> GetSlice();
                        TMResultM res = BySlice[si][di] -> GetResult();
                        int num_rec = BySlice[si][di] -> GetMaxRecords();
                        for (int ii = 0; ii < nsites; ii++) {
                            if (res[sites[ii]] == TM_PASS) { 
                                UTLDigitalDlogSiteCache *site_rec = BySlice[si][di] -> GetSiteRecord(sites[ii], 0);
                                if ((site_rec != NULL) && (site_rec -> VecOffset == 0))
                                    pass_recs.push_back(site_rec);
                            }
                        }
                    }
                }
                if (pass_recs.size() > 0) {
                    UTL_PSBurstManager *psman = UTL_BurstManager::instance() -> GetActivePatSetup();
                    UTL_PatternBurstExec *exec = (psman != NULL) ? psman -> GetActiveExec() : NULL;
                    if (exec != NULL) {
                        unsigned int num_cycles, vec;
                        UTL::Pattern upat;
                        if (exec -> GetFullExecutionInfo(slice, num_cycles, upat, vec)) {
                            if (num_cycles == 0)
                                num_cycles = 0xFFFFFFFF;		// causes unknown in datalogger
                            std::string src_file;
                            int line_num = -1;
                            bool file_good = false;
                            int hdr_pgid = -1;
                            EVO_TIPattern *tipat = EV_CURTP -> GetTIPattern(upat.GetIdentifier());
                            if (tipat != NULL) {
                                int domain_id = slice.GetDomainId();
                                PatternLV *patlv = (domain_id >= 0) ? tipat -> GetGenericPatternLV(domain_id) : tipat -> GetGenericPatternLV(0);
                                if ((patlv != NULL) && (vec >= 0) && (vec < patlv -> GetPatternSize())) {
                                    EV_HeaderId hid = patlv -> GetHeaderId(vec);
                                    EVO_SignalHeader *sh = hid.Valid() ? hid.GetHeader() : NULL;
                                    if (sh != NULL)
                                        hdr_pgid = sh -> GetSignalPins();
                                }
                            }
                            UTLPatternSupport pat(upat.GetIdentifier());
                            if (pat.Valid()) {
                                UTLSrcPatVarSupport patsrc = pat.GetSourcePatternVar(slice);
                                if (patsrc.Valid()) {
                                    file_good = patsrc.GetFileAndLine(vec, src_file, line_num);
                                    PinML src_pins = patsrc.GetPins();
                                }
                            }
                            const EVO_PatSetup *setup = (psman != NULL) ? psman -> GetPatSetup() : NULL;
                            if (setup != NULL) {
                                int slice_index = setup -> GetSliceIndex(slice.GetDomainId(), slice.GetDataRatio());
                                unsigned int stop_count = UTL_BurstManager::instance() -> GetRTVCache().GetStopCount(slice_index);
                                if ((stop_count != TR_NO_INT) && (stop_count > 0) && (stop_count < num_cycles))
                                   num_cycles = stop_count;
                            }
                            for (int ii = 0; ii < pass_recs.size(); ii++) {
                                if ((pass_recs[ii] -> CycleCount == 0) || (pass_recs[ii] -> PatternObj == UTL_VOID) || (pass_recs[ii] -> PatternObj.GetName().Length() == 0) || (pass_recs[ii] -> VecOffset < 0)) {
                                    pass_recs[ii] -> PatternObj = upat;
                                    pass_recs[ii] -> VecOffset = vec;
                                    pass_recs[ii] -> SourceLine = 0;
                                }
                                if (pass_recs[ii] -> HdrPgid < 0)
                                    pass_recs[ii] -> HdrPgid = hdr_pgid;
                                if (pass_recs[ii] -> CycleCount == 0)
                                    pass_recs[ii] -> CycleCount = num_cycles;
                                if (file_good && ((pass_recs[ii] -> SourceFile.Length() == 0) || (pass_recs[ii] -> SourceLine < 1))) {
                                    pass_recs[ii] -> SourceFile = src_file.c_str();
                                    pass_recs[ii] -> SourceLine = line_num;
                                }
                            }
                        }
                    }
                }
            }
            if (num == 1) {                     // This is the typical case, single slice, single digital type
                ResultCache -> FullCopy(*(BySlice[0][0]));
                valid_results = true;
            }
            else if (num > 1) {
                if (SliceIndex.size() > 1) {    // MTD configuration
                                                // BySlice can contain more than one digital type per Slice, each needs to be sorted together
                    std::vector<bool> NewSlice(SliceIndex.size(), false);               // indicates that an intermediate DlogSliceCache was created
                    std::vector<UTLDigitalDlogSliceCache *> FlatSlices(SliceIndex.size(), NULL);        // Single Slice per Slice when done
                    int si;
                    for (si = 0; si < BySlice.size(); si++) {
                        if (BySlice[si].size() == 1)
                            FlatSlices[si] = BySlice[si][0];
                        else if (BySlice[si].size() > 1) {              // Merged Digital, combine them
                            FlatSlices[si] = new UTLDigitalDlogSliceCache(0, SliceIndex[si]);
                            FlatSlices[si] -> Initialize();
                            FlatSlices[si] -> Merge(BySlice[si]);
                            NewSlice[si] = true;
                        }
                    }
 						// Sort FlatSlices to match PatternSetup Slice order
                    UTL_PSBurstManager *psman = UTL_BurstManager::instance() -> GetActivePatSetup();
                    const EVO_PatSetup *setup = (psman != NULL) ? psman -> GetPatSetup() : NULL;
                    std::vector<UTLDigitalDlogSliceCache *> SortedFlatSlices(SliceIndex.size(), NULL);
                    for (si = 0; si < SliceIndex.size(); si++) {
                        int slice_index = (setup != NULL) ? setup -> GetSliceIndex(SliceIndex[si].GetDomainId(), SliceIndex[si].GetDataRatio()) : si;
                        if ((slice_index >= 0) && (slice_index < SliceIndex.size()))
                            SortedFlatSlices[slice_index] = FlatSlices[si];
                    }
                    ResultCache -> MergeMTD(SortedFlatSlices);

                    for (si = 0; si < BySlice.size(); si++)             // clean up our memory
                        if (NewSlice[si])
                            delete FlatSlices[si];
                }
                else {                          // Single slice, multiple digital types
                     ResultCache -> Slice = SliceIndex[0];
                     ResultCache -> Merge(BySlice[0]);
                }
                                                // Slices need to be sorted together into the ResultCache
                
                valid_results = true;
            }
            else {
                ResultCache -> NumRecs = 0;             // reset the Cache like the datalogger was off
                ResultCache -> Setup = UTL_VOID;
                ResultCache -> BurstName = UTL_VOID;
                ResultCache -> Burst = UTL_VOID;
                ResultCache -> Pins = UTL_VOID;
                ResultCache -> Result = UTL::TM_NOTEST;
                ResultCache -> RecTotals = 0;
                ResultCache -> ValidTotals = true;
                ResultCache -> PinIndexLU.clear();
            }
        }
        if (valid_results) {
            ResultTC = tc;
            ResultCache -> DriverTC = tc;
            ResultCache -> CalculateTotals();
            if (EV_CURTP -> GetEnableEnhancedChars())
                ResultCache -> ProcessEnhancedChars();		// convert 'F' to enhanced chars ('L', 'H', 'M', 'V')
        }
    }
    return ResultCache;
}


UTLDigitalScanFailSliceCache::
UTLDigitalScanFailSliceCache(UTLDigitalScanFailCache &parent) : Parent(parent), NumFails(parent.TotalFails.size()), Fails(parent.TotalFails.size()), HWTypes()
{
}

UTLDigitalScanFailSliceCache::
~UTLDigitalScanFailSliceCache()
{
    NumFails.clear();
    Fails.clear();
}

void UTLDigitalScanFailSliceCache::
AddTotalFails(UTL::SITE site, unsigned int fails)
{
    if ((site > 0) && (site < Parent.TotalFails.size())) {
        Parent.TotalFails[site] += fails;
        Parent.ValidData = true;
    }
}

bool UTLDigitalScanFailSliceCache::
AddFail(UTL::SITE site, unsigned int cycle, int pgid)
{
    if ((pgid >= 0) && (site > 0) && (site < NumFails.size())) {
        Fails[site][cycle].insert(pgid);
        Parent.AllFailPgids.insert(pgid);
        Parent.ValidData = true;
        NumFails[site]++;
        return (Fails[site].size() <= Parent.MaxFailCycles) ? true : false;
    }
    return false;
}

void UTLDigitalScanFailSliceCache::
SetHWTypes(const utl_HWAttr &types)
{
    HWTypes = types;
}

const utl_HWAttr &UTLDigitalScanFailSliceCache::
GetHWTypes() const
{
    return HWTypes;
}

void UTLDigitalScanFailSliceCache::
Initialize()
{
    NumFails.clear();
    Fails.clear();
    int nsites = LoadedSites.GetLargestSite() + 1;
    NumFails.resize(nsites, 0);
    Fails.resize(nsites);
}

// ***************************************************************************** 
// ***************************************************************************** 

class ScanCacheGlobals
{
public:
    ScanCacheGlobals() : Sections(), RecCache() { };
    ~ScanCacheGlobals();

    std::vector<UTLDigitalScanFailCache *> Sections;            // Multiple instances for ConcurrentTest support
    std::vector<DigitalScanInfoStruct> RecCache;
};

static ScanCacheGlobals ScanCachePtrs;


ScanCacheGlobals::~ScanCacheGlobals()
{
    for (int ii = 0; ii < Sections.size(); ii++)
        if (Sections[ii] != NULL)
            delete Sections[ii];
    Sections.clear();
    RecCache.clear();
}

UTLDigitalScanFailCache::
UTLDigitalScanFailCache(int section) : TransactionCount(-400), MaxFailCycles(0), ValidTotals(false), ValidData(false), Section(section), TotalFails(), SliceCache(), AllFailPgids()
{
}

UTLDigitalScanFailCache::
~UTLDigitalScanFailCache()
{
    ClearCaches();
}

UTLDigitalScanFailCache *UTLDigitalScanFailCache::
instance()
{
    int section = ev_RunTime.GetActiveSection();                // Concurrent Test support
    if (section < 0)
        section = 0;
    if (section >= ScanCachePtrs.Sections.size()) {
        ScanCachePtrs.Sections.resize(section + 1, NULL);
        ScanCachePtrs.RecCache.resize(section + 1);
    }
    if (ScanCachePtrs.Sections[section] == NULL)
        ScanCachePtrs.Sections[section] = new UTLDigitalScanFailCache(section);
    return ScanCachePtrs.Sections[section];
}

void UTLDigitalScanFailCache::
ClearCaches()
{
	// These data structures can use tons of memory and each execution can bring
	// different UTLDigitalSlice combinations. So we should clear this memory
	// regularly.
    for (auto it1 = SliceCache.begin(); it1 != SliceCache.end(); ++it1) {
        for (auto it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2) {
            if (it2 -> second != NULL)
                delete it2 -> second;
        }
        it1 -> second.clear();
    }
    SliceCache.clear();
}

UTLDigitalScanFailSliceCache *UTLDigitalScanFailCache::
GetDriverCache(int hw_type, const UTLDigitalSlice &slice)
{
    if (SliceCache[slice][hw_type] == NULL)
        SliceCache[slice][hw_type] = new UTLDigitalScanFailSliceCache(*this);
    return SliceCache[slice][hw_type];
}

const unsigned int UTLDigitalScanFailCache::
GetMaxFailCycles() const
{
    return MaxFailCycles;
}

const unsigned int UTLDigitalScanFailCache::
GetNumFails(UTL::SITE site) const
{
    if ((site > 0) && (site < TotalFails.size())) {
        unsigned int nfails = 0;
        for (auto it1 = SliceCache.begin(); it1 != SliceCache.end(); ++it1)
            for (auto it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2)
                if (site < it2 -> second -> NumFails.size())
                    nfails += it2 -> second -> NumFails[site];
        return nfails;
    }
    return 0;
}

bool UTLDigitalScanFailCache::
ScanFailsAvailable() const
{
   return ValidData ? (UTL_BurstManager::instance() -> GetRTVCache().GetTransactionCount() == TransactionCount) ? true : false : false;
}

bool UTLDigitalScanFailCache::
StuffNumFails(UTL::IntM &nfails)
{
    nfails = 0;
    for (auto it1 = SliceCache.begin(); it1 != SliceCache.end(); ++it1)
        for (auto it2 = it1 -> second.begin(); it2 != it1 -> second.end(); ++it2)
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End() && *s1 < it2 -> second -> NumFails.size(); ++s1) // int site = 1; site < it2 -> second -> NumFails.size(); site++)
                nfails[*s1] += it2 -> second -> NumFails[*s1];
    return true;
}

bool UTLDigitalScanFailCache::
GenerateScanRec(UTL::DigitalScanInfoStruct &rec)
{
    int burstid = UTL_BurstManager::instance() -> GetRTVCache().GetBurstId();   
    UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(burstid);
    if (gen_exec != NULL) {
        ValidTotals = gen_exec -> ProcessScanFails(*this, rec);
        return ValidTotals;
    }
    return false;
}

bool UTLDigitalScanFailCache::
StuffScanFails(UTL::DigitalScanInfoStruct &rec)
{
    rec.NumRecords = 0;
    if ((ValidData == true) && (ValidTotals == false))
        ValidTotals = GenerateScanRec(ScanCachePtrs.RecCache[Section]);
    if (ValidTotals && ValidData) {
        rec.BurstName = ScanCachePtrs.RecCache[Section].BurstName;
        rec.Burst = ScanCachePtrs.RecCache[Section].Burst;
        rec.Setup = ScanCachePtrs.RecCache[Section].Setup;
        rec.TestName = ScanCachePtrs.RecCache[Section].TestName;
        rec.BurstCount = ScanCachePtrs.RecCache[Section].BurstCount;
        rec.Patterns = ScanCachePtrs.RecCache[Section].Patterns;
        rec.PatternCounts = ScanCachePtrs.RecCache[Section].PatternCounts;
        rec.Pins = ScanCachePtrs.RecCache[Section].Pins;
        rec.TotalFails = ScanCachePtrs.RecCache[Section].TotalFails;
        rec.NumRecords = ScanCachePtrs.RecCache[Section].NumRecords;
        rec.FailCount = ScanCachePtrs.RecCache[Section].FailCount;
        rec.FailPin = ScanCachePtrs.RecCache[Section].FailPin;
        rec.ExpectAlias = ScanCachePtrs.RecCache[Section].ExpectAlias;
        rec.PatternIndex = ScanCachePtrs.RecCache[Section].PatternIndex;
        rec.PatternVec = ScanCachePtrs.RecCache[Section].PatternVec;
        rec.ScanRegister = ScanCachePtrs.RecCache[Section].ScanRegister;
        rec.ScanBit = ScanCachePtrs.RecCache[Section].ScanBit;
        return true;
    }
    rec.BurstName = UTL_VOID;
    rec.Burst = UTL_VOID;
    rec.Setup = UTL_VOID;
    rec.TestName = UTL_VOID;
    rec.BurstCount = UTL_VOID;
    rec.Patterns = UTL_VOID;
    rec.PatternCounts = UTL_VOID;
    rec.Pins = UTL_VOID;
    rec.TotalFails = UTL_VOID;
    rec.FailCount = UTL_VOID;
    rec.FailPin = UTL_VOID;
    rec.ExpectAlias = UTL_VOID;
    rec.PatternIndex = UTL_VOID;
    rec.PatternVec = UTL_VOID;
    rec.ScanRegister = UTL_VOID;
    rec.ScanBit = UTL_VOID;
    return false;
}

void UTLDigitalScanFailCache::
Initialize(unsigned int max_fails)
{
    ClearCaches();
    ValidData = false;
    ValidTotals = false;
    MaxFailCycles = max_fails;
    TotalFails.clear();
    int nsites = LoadedSites.GetLargestSite() + 1;
    if (max_fails > 0)
        TotalFails.resize(nsites, 0);
    AllFailPgids.clear();
    TransactionCount = UTL_BurstManager::instance() -> GetRTVCache().GetTransactionCount();
}

// ***************************************************************************** 
// ---------------------------------------------------------------------------
// Burst loader support: General object construction services
// ---------------------------------------------------------------------------

/// @par
/// Default constructor.
/// Useful for creating array of digital burst loader support objects.
/// For normal usage, use the constructor with burst identifiers.
UTLBurstLoaderSupport::
UTLBurstLoaderSupport() : UTLBaseWrapper(UTLBaseWrapper::BURST_LDR)
{
}

/// @par
/// Creates new digital burst loader support object given burst identifier.
/// Burst identifier is used to scope the support operation.
UTLBurstLoaderSupport::
UTLBurstLoaderSupport(const unsigned int burstId) : UTLBaseWrapper(UTLBaseWrapper::BURST_LDR, burstId)
{
}

/// @par
/// Copy constructor
UTLBurstLoaderSupport::
UTLBurstLoaderSupport(const UTLBurstLoaderSupport& ot) : UTLBaseWrapper(ot)
{
}

/// @par
/// Assignment operator
UTLBurstLoaderSupport& UTLBurstLoaderSupport::
operator=(const UTLBurstLoaderSupport& ot)
{
    SetID(ot.GetID());
    return *this;
}

/// @par
/// Destructor
UTLBurstLoaderSupport::
~UTLBurstLoaderSupport()
{
}

// ---------------------------------------------------------------------------
// Burst loader support: General services
// ---------------------------------------------------------------------------

/// @par
/// This method is used to return the parent burst object name.
/// Returns UTL_VOID for invalid burst object.
UTL::StringS UTLBurstLoaderSupport::
GetName() const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    UTL::StringS rval = ldr ? ldr->GetName() : "unknown";
    return rval;
}

/// @par
/// This method is used to return the parent PatternSetup object name.
/// Returns UTL_VOID for invalid burst object.
UTL::StringS UTLBurstLoaderSupport::
GetParentName() const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    UTL::StringS rval = ldr ? ldr->GetPatSetup()->GetName() : "unknown";
    return rval;
}

/// @par
/// This method is used to return the parent burst object name in <PatNameName>.<BurstName> format.
/// Returns UTL_VOID for invalid burst object.
UTL::StringS UTLBurstLoaderSupport::
GetFullName() const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    UTL::StringS rval;
    if (ldr) {
        rval = ldr->GetPatSetup()->GetName() + UTL::StringS(".") + ldr->GetName();
    }
    else {
        rval = "unknown";
    }
    return rval;
}

// ---------------------------------------------------------------------------
// Burst loader support: Context services
// ---------------------------------------------------------------------------

/// @par
/// This method return a UTLDigitalSliceIter representing the burst object.
UTLDigitalSliceIter UTLBurstLoaderSupport::
GetDigitalSliceIter() const
{
    return (UTLDigitalSliceIter(*this));
}

/// @par
/// This method return information about how many digital slices the burst loader object contains.
/// Return value is valid (>= 1), for valid multi-time-domain burst loader object.
/// Return value is invalid (= 0), for non multi-time-domain or for invalid burst loader object.
int UTLBurstLoaderSupport::
GetNumDigitalSlices() const
{
//     const UTLPatternNamespaceSupport nsSupport = GetPatternNameSpace();
//     return nsSupport.GetNumDigitalSlices();
    // PAR UDIG TBD - call API on TIPattern for return value;
    return 0;
}

/// @par
/// This method return the number of domains within the burst object.
/// Return value = 1, for valid non multi-time-domain burst object.
/// Return value >= 1, for valid multi-time-domain burst object.
/// Return value = 0, for invalid burst object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLBurstLoaderSupport::
GetNumDomains() const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_TIPattern *pat = ldr ? ldr->GetFirstPattern() : NULL;
    // PAR UDIG TBD - call API on TIPattern for return value;
    return -1;
}

/// @par
/// This method return the domainIdx domain identifier within the burst object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 0, for valid non multi-time-domain burst object.
/// Return value > 0, for valid multi-time-domain burst object.
/// Return value = -1, for invalid domainIdx or invalid burst object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLBurstLoaderSupport::
GetDomainId(int domainIdx) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_TIPattern *pat = ldr ? ldr->GetFirstPattern() : NULL;
    // PAR UDIG TBD - call API on TIPattern for return value;
    return -1;
}

/// @par
/// This method return the domainIdx domain name within the burst object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid burst object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
UTL::StringS UTLBurstLoaderSupport::
GetDomainName(int domainIdx) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_TIPattern *pat = ldr ? ldr->GetFirstPattern() : NULL;
    // PAR UDIG TBD - call API on TIPattern for return value;
    return UTL::StringS("");
}

/// @par
/// This method return the domain group name of the domainIdx domain within the burst object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return UTL_VOID, for non multi-time-domain (DomainId = 0) or invalid burst object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
UTL::StringS UTLBurstLoaderSupport::
GetDomainGroupName(int domainIdx) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_TIPattern *pat = ldr ? ldr->GetFirstPattern() : NULL;
    // PAR UDIG TBD - call API on TIPattern for return value;
    return UTL::StringS("");
}

/// @par
/// This method return period ratio for the domainIdx domain within the burst object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 1, for valid non multi-time-domain burst object.
/// Return value >= 1, for valid multi-time-domain burst object.
/// Return value = -1, for invalid domainIdx or invalid burst object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLBurstLoaderSupport::
GetPeriodRatio(int domainIdx) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_TIPattern *pat = ldr ? ldr->GetFirstPattern() : NULL;
    // PAR UDIG TBD - call API on TIPattern for return value;
    return -1;
}

/// @par
/// This method return domain ratio for the domainIdx domain within the burst object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value = 1, for valid non multi-time-domain burst object.
/// Return value >= 1, for valid multi-time-domain burst object.
/// Return value = -1, for invalid domainIdx or invalid burst object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLBurstLoaderSupport::
GetDomainRatio(int domainIdx) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_TIPattern *pat = ldr ? ldr->GetFirstPattern() : NULL;
    // PAR UDIG TBD - call API on TIPattern for return value;
    return -1;
}

/// @par
/// This method return the number of data ratio variation within the domainIdx domain of the burst object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// Return value >= 1, for valid non multi-time-domain burst object.
/// Return value >= 1, for valid multi-time-domain burst object.
/// Return value = -1, for invalid domainIdx or invalid burst object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLBurstLoaderSupport::
GetNumDataRatio(int domainIdx) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_TIPattern *pat = ldr ? ldr->GetFirstPattern() : NULL;
    // PAR UDIG TBD - call API on TIPattern for return value;
    return -1;
}

/// @par
/// This method return the data ratio of the dataRatioIdx ratio within the domainIdx domain of the burst object.
/// The valid domainIdx value is: 0 <= domainIdx < GetNumDomains()
/// The valid dataRatioIdx value is: 0 <= dataRatioIdx < GetNumDataRatio(domainIdx)
/// Return value >= 1, for valid non multi-time-domain burst object.
/// Return value >= 1, for valid multi-time-domain burst object.
/// Return value = -1, for invalid domainIdx or invalid dataRatioIdx or invalid burst object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
int UTLBurstLoaderSupport::
GetDataRatio(int domainIdx, int dataRatioIdx) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_TIPattern *pat = ldr ? ldr->GetFirstPattern() : NULL;
    // PAR UDIG TBD - call API on TIPattern for return value;
    return -1;
}

// ---------------------------------------------------------------------------
// Burst support: Pin services
// ---------------------------------------------------------------------------


/// @par
/// This method return all the Pins of the burst object (includes all domains and all their data ratios).
/// Return value is valid pins, for valid burst object.
/// Return value is invalid/empty pins, for invalid burst object.
/// Note: Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLBurstLoaderSupport::
GetPins() const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    EVO_TIPattern *pat = ldr ? (EVO_TIPattern *)ldr->GetFirstPattern() : NULL;
    if (pat != NULL) {
	return pat->GetPatternPins();
    }
    return UTL_VOID;
}

/// @par
/// This method return Pins of the given digital slice of the burst object.
/// Return value is valid pins, for valid digSlice context.
/// Return value is invalid/empty pins, for invalid digSlice context or for invalid burst object.
/// Note: For normal usage use UTLDigitalSliceIter to iterate over domains and data ratios.
///       Not all pins will be valid/installed for the physical driver.
///       The physical driver needs to filter the pins usage based on its hwtype and functional requirement.
const UTL::PinML UTLBurstLoaderSupport::
GetPins(const UTLDigitalSlice& digSlice) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    EVO_TIPattern *pat = ldr ? (EVO_TIPattern *)ldr->GetFirstPattern() : NULL;
    if (pat != NULL) {
        EV_Cpgid cpgid = pat->GetCpgid();
        EVP_PatternGroup* pattern_group = cpgid.GetPatternGroup();
        if (pattern_group != NULL) {
            int domain_id = digSlice.GetDomainId();
            int data_ratio = digSlice.GetDataRatio();
            int domain_index = pattern_group->GetDomainIndex(domain_id);
            return (pattern_group->GetDataRatioPinML(domain_index, data_ratio));
        }
    }
    return UTL::PinML();
}

const UTL::PinML  UTLBurstLoaderSupport::
GetScanPins(const UTLDigitalSlice& digSlice) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    if (ldr != NULL) {
	int num_pats = ldr->GetNumPatterns();
	for (int pindex = 0;  pindex < num_pats; pindex++) {
	    EVO_TIPattern* tipat = ldr->GetPattern(pindex);
	    if (tipat !=  NULL) {
		PatternLV* srclv  = tipat->GetGenericPatternLV(digSlice.GetDomainId());
		if (srclv  != NULL) {
		    if (srclv->IsScanPattern()) {
			return UTL_GetPinMLFromPgid((int)(srclv -> GetScanPinList()));
		    }
		}
	    }
	}
    }
	    
    return UTL::PinML();
}


/// @par
/// Returns a list of the scan gcellids that are used by the specified scan pin for the given slice. This list is used by
/// ScanResolve to determine if the aliases are being used for input or output data. This is needed to
/// see if the data for input and output only pins can be merged.
void UTLBurstLoaderSupport::
GetScanGcellIds(const UTLDigitalSlice &digitalSlice, int scan_pgid, std::vector<int>& scan_gcellids) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_PatSetup* PatSetup = NULL;
    if (ldr != NULL)
	PatSetup = ldr->GetPatSetup();
    
    if (PatSetup != NULL) {
        int domain_id(digitalSlice.GetDomainId());
        int data_ratio(digitalSlice.GetDataRatio());
 
	std::vector<EV_WFTid> wftids = PatSetup->GetWFTIds(domain_id, data_ratio);
	std::vector <EV_WFTid>::iterator wftid_iter;
	for (wftid_iter = wftids.begin(); wftid_iter != wftids.end(); wftid_iter++) {
	    EV_WFTid wftid = *wftid_iter;
	    EV_WFTData*  wftdata =  wftid.GetData();
	    if (wftdata != NULL) {
	        int num_gcellids = 0;
		int* gcellids = wftdata->GetCellIDList (scan_pgid, num_gcellids);
		for (int gcellid_index =0; gcellid_index < num_gcellids; gcellid_index++) {
		    EVP_GCellID gcellid (gcellids[gcellid_index]);
		    int cellid = 0;
		    EV_Cpgid patgroupid;
		    EVP_GCellType gcell_type;
		    gcellid.GetData(cellid, patgroupid, gcell_type);
		    if (gcell_type.GetTypeContent() == EVP_ScanId) {
			int gcellidv = gcellid.GetID();
			scan_gcellids.push_back(gcellidv);
		    }
		}
	    }
	}
    }
}

/// @par
/// This method return the digital slice context of the burst object which contains the given pin.
/// Returns invalid digital slice, if burst support object or pin is invalid.
UTLDigitalSlice UTLBurstLoaderSupport::
GetPinContext(int pin) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_TIPattern *pat = ldr ? ldr->GetFirstPattern() : NULL;
    EVP_PatternGroup *pg = (pat != NULL) ? (pat -> GetCpgid()).GetPatternGroup() : NULL;
    if (pg != NULL) {
        int domain_id, data_ratio;
        if (pg -> GetPinContext(pin, domain_id, data_ratio))
            return UTLDigitalSlice(domain_id, data_ratio);
    }
    return UTLDigitalSlice();
}

// ---------------------------------------------------------------------------
// Burst loader support: Definition services
// ---------------------------------------------------------------------------

/// @par
/// This method return the number of pattern to load for the burst definition.
int UTLBurstLoaderSupport::
GetNumPatterns() const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    return (ldr ? ldr->GetNumPatterns() : 0);
}

/// @par
/// This method is used to return the index Pattern support object to load.
/// The valid index value is: 0 <= index < GetNumPatterns()
/// Returns invalid Pattern support object, if burst or index identifier is not valid.
UTLPatternSupport UTLBurstLoaderSupport::
GetPattern(int index) const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_TIPattern *pat = ldr ? ldr->GetPattern(index) : NULL;
    unsigned int patId = pat ? pat->GetTIPatternID() : 0;
    return UTLPatternSupport(patId);
}

/// @par
/// This method is used to return the status flags for the burst definition.
/// Example of flag: UTL_PB_HAS_PER_SITE_EXECUTE
UTL_PB_STATUS_FLAGS UTLBurstLoaderSupport::GetBurstStatus() const
{
    UTL_PB_STATUS_FLAGS rval = UTL_PB_INVALID;
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    if (ldr)
    {
        if (ldr->GetHardwareMultisiteFlag())
            rval = UTL_PB_HAS_PER_SITE_EXECUTE;
    }
    return rval;
}

/// @par
/// This method returns a vector of PatternId/SyncReferenceId pairs used by the burst definition.
std::vector<UTLBurstLoaderSupport::PatSyncRefIdPair> UTLBurstLoaderSupport::GetSyncReferences () const
{
    std::vector<PatSyncRefIdPair> default_rval;
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    if (ldr)
        return ldr->GetSyncReferences();
    return default_rval;
}


/// @par
/// This method returns a vector of DSPControlRefNames used by the burst definition.
const std::vector<UTL::StringS> &UTLBurstLoaderSupport::GetDSPControlRefNames(UTL_ReferenceType type) const
{
    static std::vector<UTL::StringS> default_rval;
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    if (ldr)
        return ldr->GetDSPControlRefNames(type);
    return default_rval;
}

/// @par
/// This method returns a vector of DSPControlRefPins used by the burst definition.
const std::vector<UTL::PinML> &UTLBurstLoaderSupport::GetDSPControlRefPins(UTL_ReferenceType type) const
{
    static std::vector<UTL::PinML> default_rval;
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    if (ldr)
        return ldr->GetDSPControlRefPins(type);
    return default_rval;
}


// ---------------------------------------------------------------------------
// Burst loader support: Other services
// ---------------------------------------------------------------------------

/// @par
/// This method is used to return the status flags for the current burst loader definition.
/// Example of flags: UTL_BL_HAS_EVALUATE_ERROR
UTL_BL_STATUS_FLAGS UTLBurstLoaderSupport::
GetBurstLoaderStatus() const
{
    int rval = 0;
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    int ldrStatus = ldr ? ldr->GetStatus() : 0;
    rval |= (ldrStatus & UNS_EvaluateHasError) ? UTL_BL_HAS_EVALUATE_ERROR : 0;
    rval |= (ldrStatus & UNS_AllocateHasError) ? UTL_BL_HAS_ALLOCATION_ERROR : 0;
    return (UTL_BL_STATUS_FLAGS)rval;
}

/// @par
/// This method is used to set the error status for the model interface burst loader.
/// Note: Reset of error flag happens before the model interface property call is made
///       allowing the physical driver to report the error state.
void UTLBurstLoaderSupport::
SetErrorStatus(UTL_BL_ErrorStatus error)
{
    UTL_BurstLoader::SetDriverError (error);
}

/// @par
/// These methods are used to submit pattern and burst information for the tester resource report.
void UTLBurstLoaderSupport::
SubmitPatternInfo(const UTLPatternInfoStruct& patternInfo)
{
    UTLPatternUsageCache::instance().AddPatternInfo(patternInfo);
}

/// Use this method to submit instrument specific serdes burst information for the tester resource report
void UTLBurstLoaderSupport::
SubmitSerdesBurstInfo(const UTLSerdesBurstStruct& serdesInfo)
{
    UTLPatternUsageCache::instance().AddSerdesBurstInfo(serdesInfo);
}

/// Use this method to submit instrument specific serdes burst information for the tester resource report
void UTLBurstLoaderSupport::
SubmitSerdesBurstSummary(const UTLSerdesBurstStruct& serdesInfo)
{
    UTLPatternUsageCache::instance().AddSerdesBurstSummary(serdesInfo);
}


void UTLBurstLoaderSupport::
SubmitPatternTypeSummary(const UTLPatternTypeSummaryStruct& patternTypeSummary)
{
    UTLPatternUsageCache::instance().AddPatternTypeSummary(patternTypeSummary);
}

void UTLBurstLoaderSupport::
SubmitPatternResourceSummary(const UTLPatternResourceSummaryStruct& patternResourceSummary)
{
    UTLPatternUsageCache::instance().AddPatternResourceSummary(patternResourceSummary);
}

void UTLBurstLoaderSupport::
SubmitPatternBurstTypeSummary(const UTLPatternBurstTypeSummaryStruct& patternBurstTypeSummary)
{
    UTLPatternUsageCache::instance().AddPatternBurstTypeSummary(patternBurstTypeSummary);
}

void UTLBurstLoaderSupport::
SubmitPatternBurstResourceSummary(const UTLPatternBurstResourceSummaryStruct& patternBurstResourceSummary)
{
    UTLPatternUsageCache::instance().AddPatternBurstResourceSummary(patternBurstResourceSummary);
}

void UTLBurstLoaderSupport::
SubmitPatternFreeInfo(const UTLPatternFreeInfoStruct& patternFreeInfo)
{
    UTLPatternUsageCache::instance().AddPatternFreeInfo(patternFreeInfo);
}

/// @par
/// This method return the namespace for the parent burst object.
/// Returns invalid UTLPatternNameSpace, for invalid burst object.
const UTLPatternNamespaceSupport UTLBurstLoaderSupport::
GetPatternNameSpace() const
{
    UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(GetID());
    const EVO_PatSetup* PatSetup = NULL;
    if (ldr != NULL) {
	PatSetup = ldr->GetPatSetup();
	EV_Cpgid namespaceid;
	if (PatSetup  != NULL)
	    namespaceid  =  PatSetup->GetCpgid();
	return UTLPatternNamespaceSupport((int)namespaceid);
    }


    UTLPatternNamespaceSupport name_space;
    return name_space;
}

// ---------------------------------------------------------------------------
namespace {

    // Helpers for UTLPatternUsageCache
    const unsigned int _PatternNameMaxWidth     = 40;
    const unsigned int _DomainNameMaxWidth      = 8;
    const unsigned int _DataRatioMaxWidth       = 5;
    const unsigned int _DigitalTypeMaxWidth     = 7;
    const unsigned int _PatTypeMaxWidthPat      = 16;
    const unsigned int _PatTypeMaxWidthFree     = 58;
    const unsigned int _UserVectorcountMaxWidth = 13;
    const unsigned int _NumLocationsMaxWidth    = 11;
    const unsigned int _CommentsMaxWidth        = 34;

    const unsigned int _WaveformNameMaxWidth     = 40;
    const unsigned int _InstrumentNameWidth      = 7;
    const unsigned int _SymbolSizeWidthMaxWidth  = 10;
    const unsigned int _NumOfBitsMaxWidth        = 16;


    std::map <UTLDigitalSlice, int> SliceDisplayOrderMap;

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternInfoStruct> PatternInfoVector;
    std::map<std::string, PatternInfoVector > PatNameInfoStructsMap;

    std::vector<UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct>          PatternTypeSummaryVector;
    std::vector<UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct>      PatternResourceSummaryVector;
    std::vector<UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct>     PatternBurstTypeSummaryVector;
    std::vector<UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct> PatternBurstResourceSummaryVector;
    std::vector<UTLBurstLoaderSupport::UTLPatternFreeInfoStruct>             PatternFreeInfoVector;
    std::vector<UTLBurstLoaderSupport::UTLSerdesBurstStruct>                 PatternSerdesBurstVector;
    std::vector<UTLBurstLoaderSupport::UTLSerdesBurstStruct>                 PatternSerdesBurstSummaryVector;

    // ---------------------------------------------------------------------------
    bool GetPatternNameFromLoaderId(unsigned int loaderId, std::string &patternName)
    {
        patternName.clear();
        UTL_BurstLoader *ldr = UTL_BurstLoader::GetLoaderByThreadID(loaderId);
        if(ldr == NULL) {
            ostringstream msg;
            msg << "GetPatternNameFromLoaderId: Internal error: Invalid loaderId " << loaderId;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
            return false;
        }
        if(ldr->GetNumPatterns() != 1) {
            ostringstream msg;
            msg << "GetPatternNameFromLoaderId: Internal error: Invalid UTL_BurstLoader using loaderId " << loaderId;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
            return false;
        }
        const EVO_TIPattern *tiPattern(ldr->GetFirstPattern());
        if(tiPattern == NULL) {
            ostringstream msg;
            msg << "GetPatternNameFromLoaderId: Internal error: NULL EVO_TIPattern returned from UTL_BurstLoader using loaderId " << loaderId;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
            return false;
        }
        patternName = tiPattern->GetName();
        return true;
    }

    // -------------------------------------------------------------------------
    std::string ConvertLongToString(uint64_t l)
    {
        static bool printFullValue(getenv("RESOURCE_REPORT_PRINT_FULL_VALUE") != NULL);

        if(printFullValue || l < 1048576) { // less than 1M (mega)
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(0) << l;
            return oss.str();
        }
        long double d(l);
        d /= 1048576.0;
        if (d < 1024.0) { // less than 1G (giga)
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(3) << d << "M";
            return oss.str();
        }
        d /= 1024.0;
        if (d < 1024.0) { // less than 1T (tera)
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(3) << d << "G";
            return oss.str();
        }
        d /= 1024.0; // display anything larger as T (tera)
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(3) << d << "T";
        return oss.str();
    }

    // -------------------------------------------------------------------------
    void PrintTitle(const std::string &type, const std::string &name)
    {
        ostringstream headerStr;
        headerStr << endl
                  << type << ": " << name
                  << endl << endl;
        std::cout << headerStr.str().c_str();
    }

    // -------------------------------------------------------------------------
    void PrintPatternColumnNames()
    {
        ostringstream headerStr;
        headerStr << setfill(' ')
                  << left
                  << setw(4)                        << " "
                  << setw(_PatternNameMaxWidth)     << " "
                  << setw(2)                        << " "
                  << setw(_DomainNameMaxWidth)      << "Domain"
                  << setw(2)                        << " "
                  << setw(_DataRatioMaxWidth)       << "Data"
                  << setw(2)                        << " "
                  << setw(_DigitalTypeMaxWidth)     << "Digital"
                  << setw(2)                        << " "
                  << setw(_PatTypeMaxWidthPat)      << "Pattern"
                  << setw(2)                        << " "
                  << right
                  << setw(_UserVectorcountMaxWidth) << "User Vector"
                  << setw(2)                        << " "
                  << setw(_NumLocationsMaxWidth)    << "Number of"
                  << setw(2)                        << " "
                  << left
                  << setw(_CommentsMaxWidth)        << " "
                  << endl
                  << left
                  << setw(4)                        << " "
                  << setw(_PatternNameMaxWidth)     << "Pattern Name"
                  << setw(2)                        << " "
                  << setw(_DomainNameMaxWidth)      << "Name"
                  << setw(2)                        << " "
                  << setw(_DataRatioMaxWidth)       << "Ratio"
                  << setw(2)                        << " "
                  << setw(_DigitalTypeMaxWidth)     << "Type"
                  << setw(2)                        << " "
                  << setw(_PatTypeMaxWidthPat)      << "Type"
                  << setw(2)                        << " "
                  << right
                  << setw(_UserVectorcountMaxWidth) << "Count"
                  << setw(2)                        << " "
                  << setw(_NumLocationsMaxWidth)    << "Locations"
                  << setw(2)                        << " "
                  << left
                  << setw(_CommentsMaxWidth)        << "Instrument resource" 
                  << endl;
        std::cout << headerStr.str().c_str();
    }

    // -------------------------------------------------------------------------
    void PrintPatternDivider()
    {
        ostringstream headerStr;
        headerStr << left
                  << setfill(' ') << setw(4)                        << " "
                  << setfill('-') << setw(_PatternNameMaxWidth)     << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_DomainNameMaxWidth)      << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_DataRatioMaxWidth)       << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_DigitalTypeMaxWidth)     << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_PatTypeMaxWidthPat)      << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_UserVectorcountMaxWidth) << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_NumLocationsMaxWidth)    << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_CommentsMaxWidth)        << "-"  
                  << setfill(' ')
                  << endl;
        std::cout << headerStr.str().c_str();
    }

    // -------------------------------------------------------------------------
    void PrintFreeUsageColumnNames()
    {
        ostringstream headerStr;
        headerStr << setfill(' ')
                  << left
                  << setw(4)                         << " "
                  << setw(_DomainNameMaxWidth)       << "Domain"
                  << setw(2)                         << " "
                  << setw(_DataRatioMaxWidth)        << "Data"
                  << setw(2)                         << " "
                  << setw(_DigitalTypeMaxWidth)      << "Digital"
                  << setw(2)                         << " "
                  << setw(_PatTypeMaxWidthFree)      << "Pattern"
                  << setw(2)                         << " "
                  << right
                  << setw(_UserVectorcountMaxWidth)  << "User Vector"
                  << setw(2)                         << " "
                  << setw(_NumLocationsMaxWidth)     << "Number of"
                  << setw(2)                         << " "
                  << left
                  << setw(_CommentsMaxWidth)         << " "
                  << endl
                  << left
                  << setw(4)                         << " "
                  << setw(_DomainNameMaxWidth)       << "Name"
                  << setw(2)                         << " "
                  << setw(_DataRatioMaxWidth)        << "Ratio"
                  << setw(2)                         << " "
                  << setw(_DigitalTypeMaxWidth)      << "Type"
                  << setw(2)                         << " "
                  << setw(_PatTypeMaxWidthFree)      << "Type"
                  << setw(2)                         << " "
                  << right
                  << setw(_UserVectorcountMaxWidth)  << "Count"
                  << setw(2)                         << " "
                  << setw(_NumLocationsMaxWidth)     << "Locations"
                  << setw(2)                         << " "
                  << left
                  << setw(_CommentsMaxWidth)         << "Instrument resource" 
                  << endl;
        std::cout << headerStr.str().c_str();
    }

    // -------------------------------------------------------------------------
    void PrintFreeUsageDivider()
    {
        ostringstream headerStr;
        headerStr << left
                  << setfill(' ') << setw(4)                        << " "
                  << setfill('-') << setw(_DomainNameMaxWidth)      << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_DataRatioMaxWidth)       << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_DigitalTypeMaxWidth)     << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_PatTypeMaxWidthFree)     << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_UserVectorcountMaxWidth) << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_NumLocationsMaxWidth)    << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_CommentsMaxWidth)        << "-"  
                  << setfill(' ')
                  << endl;
        std::cout << headerStr.str().c_str();
    }


    void PrintSerdesColumnNames()
    {
        ostringstream headerStr;
        headerStr << setfill(' ')
                  << left
                  << setw(4)                        << " "
                  << setw(_WaveformNameMaxWidth)     << " "
                  << setw(2)                        << " "
                  << setw(_InstrumentNameWidth)     << " "
                  << setw(2)                        << " "
                  << right
                  << setw(_SymbolSizeWidthMaxWidth) << " "
                  << setw(2)                        << " "
                  << setw(_NumOfBitsMaxWidth)       << "Number of"
                  << setw(2)                        << " "
                  << left
                  << setw(_CommentsMaxWidth)        << " "
                  << endl
                  << left
                  << setw(4)                        << " "
                  << setw(_WaveformNameMaxWidth)     << "Waveform Name"
                  << setw(2)                        << " "
                  << setw(_InstrumentNameWidth)     << "Type"
                  << setw(2)                        << " "
                  << right
                  << setw(_SymbolSizeWidthMaxWidth) << "Word Size"
                  << setw(2)                        << " "
                  << setw(_NumOfBitsMaxWidth)       << "Bits"
                  << setw(2)                        << " "
                  << left
                  << setw(_CommentsMaxWidth)        << "Instrument resource" 
                  << endl;
        std::cout << headerStr.str().c_str();
    }

    void PrintSerdesDivider()
    {
        ostringstream headerStr;
        headerStr << left
                  << setfill(' ') << setw(4)                        << " "
                  << setfill('-') << setw(_WaveformNameMaxWidth)     << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_InstrumentNameWidth)     << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_SymbolSizeWidthMaxWidth) << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_NumOfBitsMaxWidth)    << "-"
                  << setfill(' ') << setw(2)                        << " "
                  << setfill('-') << setw(_CommentsMaxWidth)        << "-"  
                  << setfill(' ')
                  << endl;
        std::cout << headerStr.str().c_str();
    }


    // -------------------------------------------------------------------------
    std::string GetConstrainedDomainName(const std::string &domainName)
    {
        std::string domainNameCopy(domainName);
        domainNameCopy.resize((size_t)_DomainNameMaxWidth, ' ');
        if ( domainName.length() > _DomainNameMaxWidth )
            domainNameCopy.replace(_DomainNameMaxWidth-3, 3, "...");
        return domainNameCopy;
    }

    // ---------------------------------------------------------------------------
    bool ComparePatternInfoStructs(const UTLBurstLoaderSupport::UTLPatternInfoStruct &s1,
                                   const UTLBurstLoaderSupport::UTLPatternInfoStruct &s2)
    {
        // Compare the 1st sort key
        int s1_slice_order = SliceDisplayOrderMap[s1.Slice];
        int s2_slice_order = SliceDisplayOrderMap[s2.Slice];
        if (s1_slice_order < s2_slice_order) return true; 
        else if (s1_slice_order > s2_slice_order) return false; 

        // Compare the 2nd sort key
        if (s1.DigitalType.compare(s2.DigitalType) < 0) return true;
        else if (s1.DigitalType.compare(s2.DigitalType) > 0) return false;

        // Compare the 3rd sort key
        if (s1.PatternType.compare(s2.PatternType) < 0) return true;
        else if (s1.PatternType.compare(s2.PatternType) > 0) return false;

        // Compare the 4th sort key
        return (s1.SortOrder < s2.SortOrder);
    }

#if 0
    bool CompareSerdesBurstInfoStructs(const UTLBurstLoaderSupport::UTLSerdesBurstStruct &s1,
                                   const UTLBurstLoaderSupport::UTLSerdesBurstStruct &s2)
    {
        // Compare the 2nd sort key
        if (s1.WaveformName.compare(s2.WaveformName) < 0) return true;
        else if (s1.WaveformName.compare(s2.WaveformName) > 0) return false;

        return (s1.SortOrder < s2.SortOrder);
    }
#endif

    // ---------------------------------------------------------------------------
    bool ComparePatternTypeSummaryStructs(const UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct &s1,
                                          const UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct &s2)
    {
        // Compare the 1st sort key
        // - Based on UTLPatternTypeSummaryOrder in physical driver. 
        // - Logic = 1, Kap = 2, USeq = 3, Scan = 4 (both BroadSide, Chain)
        if (s1.SortOrder < s2.SortOrder) return true;
        else if (s1.SortOrder > s2.SortOrder) return false;

        // Compare the 2nd sort key
        int s1_slice_order = SliceDisplayOrderMap[s1.Slice];
        int s2_slice_order = SliceDisplayOrderMap[s2.Slice];
        if (s1_slice_order < s2_slice_order) return true; 
        else if (s1_slice_order > s2_slice_order) return false; 

        // Compare the 3rd sort key
        if (s1.DigitalType.compare(s2.DigitalType) < 0) return true;
        else if (s1.DigitalType.compare(s2.DigitalType) > 0) return false;

        // Compare the 4th sort key (for X-Series cpm/dpm)
        return (s1.Comments.compare(s2.Comments) < 0);
    }

    // ---------------------------------------------------------------------------
    bool ComparePatternResourceSummaryStructs(const UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct &s1,
                                              const UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct &s2)
    {
        // Compare the 1st sort key
        int s1_slice_order = SliceDisplayOrderMap[s1.Slice];
        int s2_slice_order = SliceDisplayOrderMap[s2.Slice];
        if (s1_slice_order < s2_slice_order) return true; 
        else if (s1_slice_order > s2_slice_order) return false; 

        // Compare the 2nd sort key
        if (s1.DigitalType.compare(s2.DigitalType) < 0) return true;
        else if (s1.DigitalType.compare(s2.DigitalType) > 0) return false;

        // Compare the 3rd sort key
        return (s1.SortOrder < s2.SortOrder);
    }

    // ---------------------------------------------------------------------------
    bool ComparePatternBurstTypeSummaryStructs(const UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct &s1,
                                               const UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct &s2)
    {
        // Compare the 1st sort key
        // - Based on UTLPatternTypeSummaryOrder in physical driver. 
        // - Logic = 1, Kap = 2, USeq = 3, Scan = 4 (both BroadSide, Chain)
        if (s1.SortOrder < s2.SortOrder) return true;
        else if (s1.SortOrder > s2.SortOrder) return false;

        // Compare the 2nd sort key
        int s1_slice_order = SliceDisplayOrderMap[s1.Slice];
        int s2_slice_order = SliceDisplayOrderMap[s2.Slice];
        if (s1_slice_order < s2_slice_order) return true; 
        else if (s1_slice_order > s2_slice_order) return false; 

        // Compare the 3rd sort key
        if (s1.DigitalType.compare(s2.DigitalType) < 0) return true;
        else if (s1.DigitalType.compare(s2.DigitalType) > 0) return false;

        // Compare the 4th sort key (for X-Series cpm/dpm)
        return (s1.Comments.compare(s2.Comments) < 0);
    }

    // ---------------------------------------------------------------------------
    bool ComparePatternBurstResourceSummaryStructs(const UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct &s1,
                                                   const UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct &s2)
    {
        // Compare the 1st sort key
        int s1_slice_order = SliceDisplayOrderMap[s1.Slice];
        int s2_slice_order = SliceDisplayOrderMap[s2.Slice];
        if (s1_slice_order < s2_slice_order) return true; 
        else if (s1_slice_order > s2_slice_order) return false; 

        // Compare the 2nd sort key
        if (s1.DigitalType.compare(s2.DigitalType) < 0) return true;
        else if (s1.DigitalType.compare(s2.DigitalType) > 0) return false;

        // Compare the 3rd sort key
        return (s1.SortOrder < s2.SortOrder);
    }

    // ---------------------------------------------------------------------------
    bool ComparePatternFreeInfoStructs(const UTLBurstLoaderSupport::UTLPatternFreeInfoStruct &s1,
                                       const UTLBurstLoaderSupport::UTLPatternFreeInfoStruct &s2)
    {
        // Compare the 1st sort key
        int s1_slice_order = SliceDisplayOrderMap[s1.Slice];
        int s2_slice_order = SliceDisplayOrderMap[s2.Slice];
        if (s1_slice_order < s2_slice_order) return true; 
        else if (s1_slice_order > s2_slice_order) return false; 

        // Compare the 2nd sort key
        if (s1.DigitalType.compare(s2.DigitalType) < 0) return true;
        else if (s1.DigitalType.compare(s2.DigitalType) > 0) return false;

        // Compare the 3rd sort key
        if (s1.PatternType.compare(s2.PatternType) < 0) return true;
        else if (s1.PatternType.compare(s2.PatternType) > 0) return false;

        // Compare the 4th sort key
        return (s1.SortOrder < s2.SortOrder);
    }

    // ---------------------------------------------------------------------------
    void PrintPatternInfoVector(const std::string &patName, const PatternInfoVector &patternInfoVector)
    {
    bool patNamePrinted = false;
        int prevDomainId(-1);
        int prevDataRatio(-1);
        std::string prevDigType;
        std::string prevPatType;

        for(auto itr(patternInfoVector.begin()), etr(patternInfoVector.end()); itr != etr; ++itr ) {
            const UTLBurstLoaderSupport::UTLPatternInfoStruct &patternInfo(*itr);

            ostringstream detailStr;
            detailStr << setfill(' '); // sticky
        detailStr << setw(4) << " "
                  << left;

        if ( !patNamePrinted ) {
            std::string patNameCopy(patName);
            if ( patName.length() > _PatternNameMaxWidth ) {
                // PatternNameTruncatedAt32FrmStart...Last5
                std::string patName1(patName.substr(0, _PatternNameMaxWidth-8));
                std::string patName2("...");
                std::string patName3(patName.substr(patName.length()-5, 5));
                patNameCopy = patName1 + patName2 + patName3;
            }
            else 
                patNameCopy.resize((size_t)_PatternNameMaxWidth, ' ');

            detailStr << setw(_PatternNameMaxWidth) << patNameCopy;
            patNamePrinted = true;
        } 
        else {
            detailStr << setw(_PatternNameMaxWidth) << " ";
        }

            if (prevDomainId != patternInfo.Slice.GetDomainId()) {
                prevDomainId  = patternInfo.Slice.GetDomainId();
                prevDataRatio = -1;
                prevDigType.clear();
                prevPatType.clear();

            std::string domainName((const char *)patternInfo.Slice.GetDomainName());
            std::string domainNameCopy(GetConstrainedDomainName(domainName));

            detailStr << setw(2) << " "
                          << setw(_DomainNameMaxWidth) << domainNameCopy;
            }
            else {
                detailStr << setw(2) << " "
                          << setw(_DomainNameMaxWidth) << " ";
            }

            if ((prevDataRatio != patternInfo.Slice.GetDataRatio()) || 
                (prevDigType   != patternInfo.DigitalType)) {
                   
                prevDataRatio = patternInfo.Slice.GetDataRatio();
                prevDigType   = patternInfo.DigitalType;
                prevPatType.clear();

                detailStr << setw(2) << " "
                      << right
                      << setw(_DataRatioMaxWidth) << patternInfo.Slice.GetDataRatio()
                      << setw(2) << " "
                      << left
                          << setw(_DigitalTypeMaxWidth) << patternInfo.DigitalType;
            }
            else {
                detailStr << setw(2) << " "
                          << right
                          << setw(_DataRatioMaxWidth) << " "
                          << setw(2) << " "
                          << left
                          << setw(_DigitalTypeMaxWidth) << " ";
            }

            if (prevPatType != patternInfo.PatternType) {
                prevPatType  = patternInfo.PatternType;

                detailStr << setw(2) << " "
                          << setw(_PatTypeMaxWidthPat) << patternInfo.PatternType
                          << setw(2) << " "
                          << right
                          << setw(_UserVectorcountMaxWidth) << ConvertLongToString(patternInfo.UserVectorCount);
            }
            else {
                detailStr << setw(2) << " "
                          << setw(_PatTypeMaxWidthPat) << " "
                          << setw(2) << " "
                          << right
                          << setw(_UserVectorcountMaxWidth) << " ";
        }

        detailStr << setw(2) << " "
                  << setw(_NumLocationsMaxWidth) << ConvertLongToString(patternInfo.NumLocations)
                  << setw(2) << " "
                  << left
                  << setw(_CommentsMaxWidth) << patternInfo.Comments
                  << endl;

            std::cout << detailStr.str().c_str();
        }
    }
};

// ---------------------------------------------------------------------------
UTLPatternUsageCache &UTLPatternUsageCache::
instance()
{
    static UTLPatternUsageCache *instance = new UTLPatternUsageCache;
    return *instance;
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
PrintPatternInfoHeader(const std::string &patSetupName)
{
    PrintTitle("Pattern usage report for pattern setup", patSetupName);
    PrintPatternColumnNames();
    PrintPatternDivider();
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
PrintPatternBurstTypeSummaryHeader(const std::string &burstName)
{
    PrintTitle("Burst usage report for burst", burstName);
    PrintPatternColumnNames();
    PrintPatternDivider();
}

void UTLPatternUsageCache::
PrintSerdesBurstHeader(const std::string &burstName)
{
    PrintTitle("Burst usage report for Serdes sequecnce", burstName);
    PrintSerdesColumnNames();
    PrintSerdesDivider();
}

void UTLPatternUsageCache::
PrintSerdesBurstInfo(unsigned int loaderId)
{
    if(PatternSerdesBurstVector.size() == 0)
        return;

    //    std::stable_sort (PatternSerdesBurstVector.begin(), PatternSerdesBurstVector.end(), CompareSerdesBurstInfoStructs); 

    bool titlePrinted(false);
    int prevDomainId(-1);
    int prevDataRatio(-1);
    std::string prevWaveformName;

    for(auto itr(PatternSerdesBurstVector.begin()), etr(PatternSerdesBurstVector.end()); itr != etr; ++itr) {
        UTLBurstLoaderSupport::UTLSerdesBurstStruct  &serdesBurstInfo(*itr);

        ostringstream detailStr;
        detailStr << setfill(' '); // sticky
        detailStr << setw(4) << " "
                  << left;

        if (prevWaveformName.empty() == true || prevWaveformName != serdesBurstInfo.WaveformName) {
            detailStr << setw(_WaveformNameMaxWidth) << serdesBurstInfo.WaveformName;
            detailStr << setw(2) << " " << setw(_InstrumentNameWidth) << serdesBurstInfo.Instrument;
            detailStr << setw(2) << " " << right << setw(_SymbolSizeWidthMaxWidth) << serdesBurstInfo.SymbolSize;
            prevWaveformName = serdesBurstInfo.WaveformName;
        }
        else {
            detailStr << setw(_WaveformNameMaxWidth)     << " "
                      << setfill(' ') << setw(2)                        << " "
                      << setfill(' ') << setw(_InstrumentNameWidth)     << " "
                      << setfill(' ') << setw(2)                        << " "
                      << setfill(' ') << setw(_SymbolSizeWidthMaxWidth) << " ";
        }

        detailStr << setw(2) << " " << right << setw(_NumOfBitsMaxWidth) << serdesBurstInfo.NumBits;
        detailStr << setw(2) << " " << left  << setw(_CommentsMaxWidth) << serdesBurstInfo.Comments << endl;

        std::cout << detailStr.str().c_str();
    }

}


void UTLPatternUsageCache::
PrintSerdesBurstSummary(unsigned int loaderId)
{
    if(PatternSerdesBurstSummaryVector.size() == 0)
        return;

    PrintSerdesDivider();

    std::string prevWaveformName;

    for(auto itr(PatternSerdesBurstSummaryVector.begin()), etr(PatternSerdesBurstSummaryVector.end()); itr != etr; ++itr) {
        UTLBurstLoaderSupport::UTLSerdesBurstStruct  &serdesBurstInfo(*itr);

        ostringstream detailStr;
        detailStr << setfill(' '); // sticky
        detailStr << setw(4) << " "
                  << left;

        if (prevWaveformName.empty() == true || prevWaveformName != serdesBurstInfo.WaveformName) {
            detailStr << setw(_WaveformNameMaxWidth) << serdesBurstInfo.WaveformName;
            detailStr << setw(2) << " " << setw(_InstrumentNameWidth) << serdesBurstInfo.Instrument;
            detailStr << setw(2) << " " << right << setw(_SymbolSizeWidthMaxWidth) << " ";
            prevWaveformName = serdesBurstInfo.WaveformName;
        }
        else {
            detailStr << setw(_WaveformNameMaxWidth)     << " "
                      << setfill(' ') << setw(2)                        << " "
                      << setfill(' ') << setw(_InstrumentNameWidth)     << " "
                      << setfill(' ') << setw(2)                        << " "
                      << setfill(' ') << setw(_SymbolSizeWidthMaxWidth) << " ";
        }

        detailStr << setw(2) << " " << right << setw(_NumOfBitsMaxWidth) << serdesBurstInfo.NumBits;
        detailStr << setw(2) << " " << left  << setw(_CommentsMaxWidth) << serdesBurstInfo.Comments << endl;

        std::cout << detailStr.str().c_str();
    }
}


// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
PrintPatternFreeInfoHeader(const std::string &patSetupName)
{
    PrintTitle("Free resource report for pattern setup", patSetupName);
    PrintFreeUsageColumnNames();
    PrintFreeUsageDivider();
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
PrintPatternInfo(unsigned int loaderId)
{
    std::string patternName;
    if(!GetPatternNameFromLoaderId(loaderId, patternName))
        return;
    
    auto itrMap(PatNameInfoStructsMap.find(patternName));
    if(itrMap == PatNameInfoStructsMap.end()) {
        ostringstream msg;
        msg << "UTLPatternUsageCache::PrintPatternInfo: Internal error: pattern name \"" << patternName << "\" not found in PatNameInfoStructsMap";
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
        return;
    }

    std::stable_sort (itrMap->second.begin(), itrMap->second.end(), ComparePatternInfoStructs);
    PrintPatternInfoVector(patternName, itrMap->second);
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
PrintPatternTypeSummary()
{
    PrintPatternDivider();

    if(PatternTypeSummaryVector.size() == 0)
        return;

    std::stable_sort (PatternTypeSummaryVector.begin(), PatternTypeSummaryVector.end(), ComparePatternTypeSummaryStructs); 
    
    bool titlePrinted(false);
    int prevDomainId(-1);
    int prevDataRatio(-1);
    std::string prevDigType;
    std::string prevPatType;

    for(auto itr(PatternTypeSummaryVector.begin()), etr(PatternTypeSummaryVector.end()); itr != etr; ++itr) {
        UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct &patternTypeSummary(*itr);

        ostringstream detailStr;
        detailStr << setfill(' '); // sticky
        detailStr << setw(4) << " "
                  << left;

        if(!titlePrinted) {
            detailStr << setw(_PatternNameMaxWidth) << "Summary by Pattern Type";
            titlePrinted = true;
        }
        else
            detailStr << setw(_PatternNameMaxWidth) << " ";

        if (prevDomainId != patternTypeSummary.Slice.GetDomainId()) {
            prevDomainId  = patternTypeSummary.Slice.GetDomainId();
            prevDataRatio = -1;
            prevDigType.clear();
            prevPatType.clear();

            std::string domainName((const char *)patternTypeSummary.Slice.GetDomainName());
            std::string domainNameCopy(GetConstrainedDomainName(domainName));

            detailStr << setw(2) << " "
                      << setw(_DomainNameMaxWidth) << domainNameCopy;
        }
        else {
            detailStr << setw(2) << " "
                      << setw(_DomainNameMaxWidth) << " ";
        }

        if ((prevDataRatio != patternTypeSummary.Slice.GetDataRatio()) || 
            (prevDigType   != patternTypeSummary.DigitalType)) {
                   
            prevDataRatio = patternTypeSummary.Slice.GetDataRatio();
            prevDigType   = patternTypeSummary.DigitalType;
            prevPatType.clear();

            detailStr << setw(2) << " "
                      << right
                      << setw(_DataRatioMaxWidth) << patternTypeSummary.Slice.GetDataRatio()
                      << setw(2) << " "
                      << left
                      << setw(_DigitalTypeMaxWidth) << patternTypeSummary.DigitalType;
        }
        else {
            detailStr << setw(2) << " "
                      << right
                      << setw(_DataRatioMaxWidth) << " "
                      << setw(2) << " "
                      << left
                      << setw(_DigitalTypeMaxWidth) << " ";
        }

        if (prevPatType != patternTypeSummary.PatternType) {
            prevPatType  = patternTypeSummary.PatternType;

            detailStr << setw(2) << " "
                      << setw(_PatTypeMaxWidthPat) << patternTypeSummary.PatternType
                      << setw(2) << " "
                      << right
                      << setw(_UserVectorcountMaxWidth) << ConvertLongToString(patternTypeSummary.UserVectorCount);
        }
        else {
            detailStr << setw(2) << " "
                      << setw(_PatTypeMaxWidthPat) << " "
                      << setw(2) << " "
                      << right
                      << setw(_UserVectorcountMaxWidth) << " ";
        }

        detailStr << setw(2) << " "
                  << setw(_NumLocationsMaxWidth) << ConvertLongToString(patternTypeSummary.NumLocations)
                  << setw(2) << " "
                  << left
                  << setw(_CommentsMaxWidth) << patternTypeSummary.Comments
                  << endl;

        std::cout << detailStr.str().c_str();
    }
    PatternTypeSummaryVector.clear();
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
PrintPatternResourceSummary()
{
    PrintPatternDivider();

    if(PatternResourceSummaryVector.size() == 0)
        return;

    std::stable_sort(PatternResourceSummaryVector.begin(), PatternResourceSummaryVector.end(), ComparePatternResourceSummaryStructs);

    bool titlePrinted(false);
    int prevDomainId(-1);
    int prevDataRatio(-1);
    std::string prevDigType;

    for(auto itr(PatternResourceSummaryVector.begin()), etr(PatternResourceSummaryVector.end()); itr != etr; ++itr) {
        UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct &patternResourceSummary(*itr);

        ostringstream detailStr;
        detailStr << setfill(' '); // sticky
        detailStr << setw(4) << " "
                  << left;

        if(!titlePrinted) {
            detailStr << setw(_PatternNameMaxWidth) << "Summary by Instrument Resources";
            titlePrinted = true;
        }
        else
            detailStr << setw(_PatternNameMaxWidth) << " ";

        if (prevDomainId != patternResourceSummary.Slice.GetDomainId()) {
            prevDomainId  = patternResourceSummary.Slice.GetDomainId();
            prevDataRatio = -1;
            prevDigType.clear();

            std::string domainName((const char *)patternResourceSummary.Slice.GetDomainName());
            std::string domainNameCopy(GetConstrainedDomainName(domainName));

            detailStr << setw(2) << " "
                      << setw(_DomainNameMaxWidth) << domainNameCopy;
        }
        else {
            detailStr << setw(2) << " "
                      << setw(_DomainNameMaxWidth) << " ";
        }

        if ((prevDataRatio != patternResourceSummary.Slice.GetDataRatio()) || 
            (prevDigType   != patternResourceSummary.DigitalType)) {
                   
            prevDataRatio = patternResourceSummary.Slice.GetDataRatio();
            prevDigType   = patternResourceSummary.DigitalType;

            detailStr << setw(2) << " "
                      << right
                      << setw(_DataRatioMaxWidth) << patternResourceSummary.Slice.GetDataRatio()
                      << setw(2) << " "
                      << left
                      << setw(_DigitalTypeMaxWidth) << patternResourceSummary.DigitalType;
        }
        else {
            detailStr << setw(2) << " "
                      << right
                      << setw(_DataRatioMaxWidth) << " "
                      << setw(2) << " "
                      << left
                      << setw(_DigitalTypeMaxWidth) << " ";
        }

        detailStr << setw(2) << " "
                  << setw(_PatTypeMaxWidthPat) << " "
                  << setw(2) << " "
                  << right
                  << setw(_UserVectorcountMaxWidth) << " "
                  << setw(2) << " "
                  << setw(_NumLocationsMaxWidth) << ConvertLongToString(patternResourceSummary.NumLocations)
                  << setw(2) << " "
                  << left
                  << setw(_CommentsMaxWidth) << patternResourceSummary.Comments
                  << endl;

        std::cout << detailStr.str().c_str();
    }
    PatternResourceSummaryVector.clear();
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
PrintPatternBurstPatternInfo(unsigned int loaderId)
{
    UTLBurstLoaderSupport Ldr(loaderId);
    if (!Ldr.Valid())
        return;

    int numPats(Ldr.GetNumPatterns());
    std::set<std::string> printedPatternsSet; // only print each pattern one time
    for ( int patIndex = 0; patIndex < numPats; ++patIndex ) {

        UTLPatternSupport patSupport = Ldr.GetPattern(patIndex);
        std::string patName((const char *)patSupport.GetName());

        auto itrMap(PatNameInfoStructsMap.find(patName));
        if(itrMap == PatNameInfoStructsMap.end())
            continue;

        auto itrSet(printedPatternsSet.find(patName));
        if(itrSet != printedPatternsSet.end())
            continue;

        printedPatternsSet.insert(patName);
        PrintPatternInfoVector(patName, itrMap->second);
    }
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
PrintPatternBurstTypeSummary()
{
    if(PatternBurstTypeSummaryVector.size() == 0)
        return;

    std::stable_sort(PatternBurstTypeSummaryVector.begin(), PatternBurstTypeSummaryVector.end(), ComparePatternBurstTypeSummaryStructs);

    bool titlePrinted(false);
    int prevDomainId(-1);
    int prevDataRatio(-1);
    std::string prevDigType;
    std::string prevPatType;

    for(auto itr(PatternBurstTypeSummaryVector.begin()), etr(PatternBurstTypeSummaryVector.end()); itr != etr; ++itr) {
        UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct &patternBurstTypeSummary(*itr);

        ostringstream detailStr;
        detailStr << setfill(' '); // sticky
        detailStr << setw(4) << " "
                  << left;

        if(!titlePrinted) {
            PrintPatternDivider();
            detailStr << setw(_PatternNameMaxWidth) << "Summary by Pattern Type";
            titlePrinted = true;
        }
        else
            detailStr << setw(_PatternNameMaxWidth) << " ";

        if (prevDomainId != patternBurstTypeSummary.Slice.GetDomainId()) {
            prevDomainId  = patternBurstTypeSummary.Slice.GetDomainId();
            prevDataRatio = -1;
            prevDigType.clear();
            prevPatType.clear();

            std::string domainName((const char *)patternBurstTypeSummary.Slice.GetDomainName());
            std::string domainNameCopy(GetConstrainedDomainName(domainName));

            detailStr << setw(2) << " "
                      << setw(_DomainNameMaxWidth) << domainNameCopy;
        }
        else {
            detailStr << setw(2) << " "
                      << setw(_DomainNameMaxWidth) << " ";
        }

        if ((prevDataRatio != patternBurstTypeSummary.Slice.GetDataRatio()) || 
            (prevDigType   != patternBurstTypeSummary.DigitalType)) {
                   
            prevDataRatio = patternBurstTypeSummary.Slice.GetDataRatio();
            prevDigType   = patternBurstTypeSummary.DigitalType;
            prevPatType.clear();

            detailStr << setw(2) << " "
                      << right
                      << setw(_DataRatioMaxWidth) << patternBurstTypeSummary.Slice.GetDataRatio()
                      << setw(2) << " "
                      << left
                      << setw(_DigitalTypeMaxWidth) << patternBurstTypeSummary.DigitalType;
        }
        else {
            detailStr << setw(2) << " "
                      << right
                      << setw(_DataRatioMaxWidth) << " "
                      << setw(2) << " "
                      << left
                      << setw(_DigitalTypeMaxWidth) << " ";
        }

        if (prevPatType != patternBurstTypeSummary.PatternType) {
            prevPatType  = patternBurstTypeSummary.PatternType;

            detailStr << setw(2) << " "
                      << setw(_PatTypeMaxWidthPat) << patternBurstTypeSummary.PatternType
                      << setw(2) << " "
                      << right
                      << setw(_UserVectorcountMaxWidth) << ConvertLongToString(patternBurstTypeSummary.UserVectorCount);
        }
        else {
            detailStr << setw(2) << " "
                      << setw(_PatTypeMaxWidthPat) << " "
                      << setw(2) << " "
                      << right
                      << setw(_UserVectorcountMaxWidth) << " ";
        }

        detailStr << setw(2) << " "
                  << setw(_NumLocationsMaxWidth) << ConvertLongToString(patternBurstTypeSummary.NumLocations)
                  << setw(2) << " "
                  << left
                  << setw(_CommentsMaxWidth) << patternBurstTypeSummary.Comments
                  << endl;

        std::cout << detailStr.str().c_str();
    }
    PatternBurstTypeSummaryVector.clear();
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
PrintPatternBurstResourceSummary()
{
    PrintPatternDivider();

    if(PatternBurstResourceSummaryVector.size() == 0)
        return;

    std::stable_sort(PatternBurstResourceSummaryVector.begin(), PatternBurstResourceSummaryVector.end(), ComparePatternBurstResourceSummaryStructs);

    bool titlePrinted(false);
    int prevDomainId(-1);
    int prevDataRatio(-1);
    std::string prevDigType;

    for(auto itr(PatternBurstResourceSummaryVector.begin()), etr(PatternBurstResourceSummaryVector.end()); itr != etr; ++itr) {
        UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct &patternBurstResourceSummary(*itr);

        ostringstream detailStr;
        detailStr << setfill(' '); // sticky
        detailStr << setw(4) << " "
                  << left;

        if(!titlePrinted) {
            detailStr << setw(_PatternNameMaxWidth) << "Summary by Instrument Resources";
            titlePrinted = true;
        }
        else
            detailStr << setw(_PatternNameMaxWidth) << " ";

        if (prevDomainId != patternBurstResourceSummary.Slice.GetDomainId()) {
            prevDomainId  = patternBurstResourceSummary.Slice.GetDomainId();
            prevDataRatio = -1;
            prevDigType.clear();

            std::string domainName((const char *)patternBurstResourceSummary.Slice.GetDomainName());
            std::string domainNameCopy(GetConstrainedDomainName(domainName));

            detailStr << setw(2)                    << " "
                      << setw(_DomainNameMaxWidth)  << domainNameCopy;
        }
        else {
            detailStr << setw(2)                    << " "
                      << setw(_DomainNameMaxWidth)  << " ";
        }

        if ((prevDataRatio != patternBurstResourceSummary.Slice.GetDataRatio()) || 
            (prevDigType   != patternBurstResourceSummary.DigitalType)) {

            prevDataRatio = patternBurstResourceSummary.Slice.GetDataRatio();
            prevDigType   = patternBurstResourceSummary.DigitalType;

            detailStr << setw(2)                    << " "
                      << right
                      << setw(_DataRatioMaxWidth)   << patternBurstResourceSummary.Slice.GetDataRatio()
                      << setw(2)                    << " "
                      << left
                      << setw(_DigitalTypeMaxWidth) << patternBurstResourceSummary.DigitalType;
        }
        else {
            detailStr << setw(2)                    << " "
                      << right
                      << setw(_DataRatioMaxWidth)   << " "
                      << setw(2)                    << " "
                      << left
                      << setw(_DigitalTypeMaxWidth) << " ";
        }

        detailStr << setw(2)                        << " "
                  << setw(_PatTypeMaxWidthPat)      << " "
                  << setw(2)                        << " "
                  << right
                  << setw(_UserVectorcountMaxWidth) << " "
                  << setw(2)                        << " "
                  << setw(_NumLocationsMaxWidth)    << ConvertLongToString(patternBurstResourceSummary.NumLocations)
                  << setw(2)                        << " "
                  << left
                  << setw(_CommentsMaxWidth)        << patternBurstResourceSummary.Comments
                  << endl;

        std::cout << detailStr.str().c_str();
    }
    PatternBurstResourceSummaryVector.clear();
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
PrintPatternFreeInfo()
{
    if(PatternFreeInfoVector.size() == 0)
        return;

    std::stable_sort(PatternFreeInfoVector.begin(), PatternFreeInfoVector.end(), ComparePatternFreeInfoStructs);

    int prevDomainId(-1);

    for(auto itr(PatternFreeInfoVector.begin()), etr(PatternFreeInfoVector.end()); itr != etr; ++itr) {
        UTLBurstLoaderSupport::UTLPatternFreeInfoStruct &patternFreeInfo(*itr);

        ostringstream detailStr;
        detailStr << setfill(' '); // sticky

        if (prevDomainId != patternFreeInfo.Slice.GetDomainId()) {
            prevDomainId  = patternFreeInfo.Slice.GetDomainId();

        std::string domainName((const char *)patternFreeInfo.Slice.GetDomainName());
        std::string domainNameCopy(GetConstrainedDomainName(domainName));

        detailStr << left
                  << setw(4)                         << " "
                      << setw(_DomainNameMaxWidth)       << domainNameCopy;
        }
        else {
            detailStr << left
                      << setw(4)                         << " "
                      << setw(_DomainNameMaxWidth)       << " ";
        }

        detailStr << right
                  << setw(2)                         << " "
                  << setw(_DataRatioMaxWidth)        << patternFreeInfo.Slice.GetDataRatio()
                  << left
                  << setw(2)                         << " "
                  << setw(_DigitalTypeMaxWidth)      << patternFreeInfo.DigitalType
                  << setw(2)                         << " "
                  << setw(_PatTypeMaxWidthFree)      << patternFreeInfo.PatternType
                  << setw(2)                         << " "
                  << right
                  << setw(_UserVectorcountMaxWidth)  << ConvertLongToString(patternFreeInfo.UserVectorCount)
                  << setw(2)                         << " "
                  << setw(_NumLocationsMaxWidth)     << ConvertLongToString(patternFreeInfo.NumLocations)
                  << setw(2)                         << " "
                  << left
                  << setw(_CommentsMaxWidth)         << patternFreeInfo.Comments
                  << endl;

        std::cout << detailStr.str().c_str();
    }
    std::cout << std::endl;
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
AddPatternInfo(const UTLBurstLoaderSupport::UTLPatternInfoStruct& patternInfo)
{ 
    std::string patternName;
    if(GetPatternNameFromLoaderId(patternInfo.BurstLoaderId, patternName))
       PatNameInfoStructsMap[patternName].push_back(patternInfo); 
}

void UTLPatternUsageCache::
AddSerdesBurstInfo(const UTLBurstLoaderSupport::UTLSerdesBurstStruct& serdesInfo)
{
    PatternSerdesBurstVector.push_back(serdesInfo);
}

void UTLPatternUsageCache::
AddSerdesBurstSummary(const UTLBurstLoaderSupport::UTLSerdesBurstStruct& serdesInfo)
{
    PatternSerdesBurstSummaryVector.push_back(serdesInfo);
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
AddPatternTypeSummary(const UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct& patternTypeSummary)
{
    PatternTypeSummaryVector.push_back(patternTypeSummary); 
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
AddPatternResourceSummary(const UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct& patternResourceSummary)
{ 
    PatternResourceSummaryVector.push_back(patternResourceSummary); 
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
AddPatternBurstTypeSummary(const UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct& patternBurstTypeSummary)
{ 
    PatternBurstTypeSummaryVector.push_back(patternBurstTypeSummary); 
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
AddPatternBurstResourceSummary(const UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct& patternBurstResourceSummary)
{ 
    PatternBurstResourceSummaryVector.push_back(patternBurstResourceSummary);
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
AddPatternFreeInfo(const UTLBurstLoaderSupport::UTLPatternFreeInfoStruct& patternFreeInfo)
{ 
    PatternFreeInfoVector.push_back(patternFreeInfo);
}

// ---------------------------------------------------------------------------
void UTLPatternUsageCache::
Clear()
{
    SliceDisplayOrderMap.clear();
    PatNameInfoStructsMap.clear();
    PatternSerdesBurstVector.clear();
    PatternSerdesBurstSummaryVector.clear();
    PatternTypeSummaryVector.clear();
    PatternResourceSummaryVector.clear();
    PatternBurstTypeSummaryVector.clear();
    PatternBurstResourceSummaryVector.clear();
    PatternFreeInfoVector.clear();
}

// ---------------------------------------------------------------------------
bool UTLPatternUsageCache::CreateSliceDisplayLookup(int cpgid)
{
    EVP_PatternGroup *pg(EV_Cpgid(cpgid).GetPatternGroup());
    if(pg == NULL) {
        ostringstream msg;
        msg << "UTLPatternUsageCache::CreateSliceDisplayLookup: Internal error: Invalid EVP_PatternGroup ";
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
        return false;
    }

    int numDomains(pg->GetNumDomains());
    for(int domainIndex(0); domainIndex<numDomains; ++domainIndex) {
        int domainId(pg->GetDomainId(domainIndex));
        if(domainId < 0) {
            ostringstream msg;
            msg << "UTLPatternUsageCache::CreateSliceDisplayLookup: Internal error: Invalid domainId " << domainId;
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
            return false;
        }
        int numDataRatios(pg->GetNumDataRatios(domainIndex));
        for(int dataRatioIndex(0); dataRatioIndex<numDataRatios; ++dataRatioIndex) {
            int dataRatio(pg->GetDataRatio(domainIndex, dataRatioIndex));
            UTLDigitalSlice slice(domainId, dataRatio);
            int order = (domainIndex + 1) * 1000 - dataRatio;
            SliceDisplayOrderMap[slice] = order;
        }
    }
    return true;
}

// *****************************************************************************

UTLBurstExecSupport::UTLBurstExecSupport() : UTLBaseWrapper(UTLBaseWrapper::BURST_EXEC)
{
}

UTLBurstExecSupport::UTLBurstExecSupport(const unsigned int burstId) : UTLBaseWrapper(UTLBaseWrapper::BURST_EXEC, burstId)
{
}

UTLBurstExecSupport::UTLBurstExecSupport(const UTLBurstExecSupport& ot) : UTLBaseWrapper(ot)
{
}

UTLBurstExecSupport& UTLBurstExecSupport::operator=(const UTLBurstExecSupport& ot)
{
        SetID(ot.GetID());
        return *this;
}

UTLBurstExecSupport::~UTLBurstExecSupport()
{
}

UTL::StringS UTLBurstExecSupport::GetName() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetExecStr();
        return "";
}

UTL::StringS UTLBurstExecSupport::GetParentName() const
{
    UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
    UTL::StringS rval = gen_exec ? gen_exec->GetPatSetup()->GetName() : "unknown";
    return rval;
}

UTL::StringS UTLBurstExecSupport::GetFullName() const
{
    UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
    UTL::StringS rval;
    if (gen_exec != NULL)
        rval = gen_exec->GetPatSetup()->GetName() + UTL::StringS(".") + gen_exec -> GetExecStr();
    else
        rval = "unknown";
    return rval;
}

const UTLPatternNamespaceSupport UTLBurstExecSupport::
GetPatternNameSpace() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return UTLPatternNamespaceSupport(gen_exec -> GetNameSpace());
        return UTLPatternNamespaceSupport();
}

const UTLBurstLoaderSupport UTLBurstExecSupport::GetLoader() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return UTLBurstLoaderSupport(gen_exec -> GetLoader());
        return UTLBurstLoaderSupport();
}

UTL_PB_BurstMode UTLBurstExecSupport::GetBurstMode() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL) {
                switch(gen_exec -> GetExecType()) {
                        case UTL_PatternBurstExec::BurstType:           return UTL_PB_BURST_OBJ;
                        case UTL_PatternBurstExec::PatternType:         return UTL_PB_PAT_OBJ;
                        case UTL_PatternBurstExec::LabelType:           return UTL_PB_PAT_LABEL;
                        default:                                        return UTL_PB_BURST_ERR;
                }
        }
        return UTL_PB_BURST_INVALID;
}

UTLDigitalSliceIter UTLBurstExecSupport::GetDigitalSliceIter() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetDigitalSliceIter();
        return UTLDigitalSliceIter();
}

int UTLBurstExecSupport::GetNumDigitalSlices() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetNumDigitalSlices();
        return 0;
}

int UTLBurstExecSupport::GetNumDomains() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetNumDomains();
        return 0;
}

int UTLBurstExecSupport::GetDomainId(int domainIdx) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetDomainId(domainIdx);
        return 0;
}

UTL::StringS UTLBurstExecSupport::GetDomainName(int domainIdx) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetDomainName(domainIdx);
        return "";
}

UTL::StringS UTLBurstExecSupport::GetDomainGroupName(int domainIdx) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetDomainGroupName(domainIdx);
        return "";
}

int UTLBurstExecSupport::GetPeriodRatio(int domainIdx) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetPeriodRatio(domainIdx);
        return 1;
}

int UTLBurstExecSupport::GetDomainRatio(int domainIdx) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetDomainRatio(domainIdx);
        return 1;
}

int UTLBurstExecSupport::GetNumDataRatio(int domainIdx) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetNumDataRatio(domainIdx);
        return 1;
}

int UTLBurstExecSupport::GetDataRatio(int domainIdx, int dataRatioIdx) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetDataRatio(domainIdx, dataRatioIdx);
        return 1;
}

UTLDigitalSlice UTLBurstExecSupport::GetReferenceSlice() const
{
        UTL_PSBurstManager *gen_setup = UTL_BurstManager::instance() -> GetActivePatSetup();
	const EVO_PatSetup *setup = (gen_setup != NULL) ? gen_setup -> GetPatSetup() : NULL;
	const EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
	if (clock != NULL) {
		int slice_index = clock -> GetReferenceSliceIndex();
		return UTLDigitalSlice(clock -> GetDomainId(slice_index), clock -> GetDataRatio(slice_index));
        }
	return UTLDigitalSlice(0, 0);
}

bool UTLBurstExecSupport::HasHardwareMultisite() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return (gen_exec -> GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE) ? true : false;
	return false;
}

int UTLBurstExecSupport::GetReferenceSliceIndex() const
{
        UTL_PSBurstManager *gen_setup = UTL_BurstManager::instance() -> GetActivePatSetup();
	const EVO_PatSetup *setup = (gen_setup != NULL) ? gen_setup -> GetPatSetup() : NULL;
	const EV_Clocking *clock = (setup != NULL) ? setup -> GetClockingControl() : NULL;
	if (clock != NULL)
		return clock -> GetReferenceSliceIndex();
	return -1;
}

const UTL::PinML UTLBurstExecSupport::GetPins() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetPins();
        return UTL::UTL_VOID;
}

const UTL::PinML UTLBurstExecSupport::GetPins(const UTLDigitalSlice& digSlice) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetPins(digSlice);
        return UTL::UTL_VOID;
}

const UTL::PinML UTLBurstExecSupport::GetScanPins(const UTLDigitalSlice& digSlice) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetScanPins(digSlice);
        return UTL::UTL_VOID;
}


const UTL::PinML UTLBurstExecSupport::GetDspPins(const UTLDigitalSlice& digSlice, const UTL_DSP_TYPE dsp_type) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetDspPins(digSlice, dsp_type);
        return UTL::UTL_VOID;
}

UTLDigitalSlice UTLBurstExecSupport::GetPinContext(int pin) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetPinContext(pin);
        return UTLDigitalSlice();
}

int UTLBurstExecSupport::GetNumRows() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetNumRows();
        return 0;
}

UTLPatternSupport UTLBurstExecSupport::GetPattern(int row) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetPattern(row);
        return 0;
}

UTL_PB_ROW_STATUS_FLAGS UTLBurstExecSupport::GetFlags(int row) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetFlags(row);
        return UTL_PB_ROW_HAS_ERROR;
}

UTLPatLabelSupport UTLBurstExecSupport::GetEntryLabel(int row) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetEntryLabel(row);
        return 0;
}

UTLPatLabelSupport UTLBurstExecSupport::GetExitLabel(int row) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetExitLabel(row);
        return 0;
}

int UTLBurstExecSupport::GetReferenceDomainId() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetReferenceDomainId();
        return 0;
}

int UTLBurstExecSupport::GetNumPatternRow() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetNumPatternRow();
        return 0;
}

int UTLBurstExecSupport::GetPatternRow() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetPatternRow();
        return -1;
}

int UTLBurstExecSupport::GetIgnoreCount(const UTLDigitalSlice& digSlice) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetIgnoreCount(digSlice);
        return -1;
}

int UTLBurstExecSupport::GetStopOnCount(const UTLDigitalSlice& digSlice) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetStopOnCount(digSlice);
        return -1;
}

bool UTLBurstExecSupport::HasKeepAliveReference() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> HasKeepAliveReference();
        return false;
}

UTLPatternSupport UTLBurstExecSupport::GetKeepAlivePattern() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetKeepAlivePattern();
        return 0;
}

bool UTLBurstExecSupport::GetUserInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, UTLPatternSupport& Pat, unsigned int& vec, double& time, int& scanBit, int& scanRegister) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
	scanBit = -1;
	scanRegister = -1;
        if (gen_exec != NULL) {
                unsigned int pat_id = 0;
                bool res = gen_exec -> GetUserInfo(digSlice, cycle, pat_id, vec, time, scanBit, scanRegister);
                Pat = UTLPatternSupport(pat_id);
                return res;
        }
        return false;
}

bool UTLBurstExecSupport::GetUserInfo(const UTLDigitalSlice& digSlice, const double time, UTLPatternSupport& Pat, unsigned int& vec, unsigned int& cycle) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL) {
                unsigned int pat_id = 0;
                bool res = gen_exec -> GetUserInfo(digSlice, time, pat_id, vec, cycle);
                Pat = UTLPatternSupport(pat_id);
                return res;
        }
        return false;
}

bool UTLBurstExecSupport::GetScanInfo(const UTLDigitalSlice& digSlice, unsigned int cycle, int& scanBit, int& scanRegister) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
	scanBit = -1;
	scanRegister = -1;
        if (gen_exec != NULL)
	        return gen_exec -> GetScanInfo(digSlice, cycle, scanBit, scanRegister);
        return false;
}

bool UTLBurstExecSupport::GetFullExecutionInfo(unsigned int& numCycles, UTL::Pattern& pat, unsigned int& vec) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetFullExecutionInfo(numCycles, pat, vec);
        return false;
}

bool UTLBurstExecSupport::SimulateExecution(const UTLDigitalSlice &digSlice, int pat_row, unsigned int &numCycles, UTL::Pattern& pat, int &vec) const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
		return gen_exec -> SimulateExecution(digSlice, pat_row, numCycles, pat, vec);
        return false;
}

void UTLBurstExecSupport::SetLastBurstCycleCount(UTL::SITE site, unsigned int count)
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                gen_exec -> SetLastBurstCycleCount(site, count);
}

unsigned int UTLBurstExecSupport::GetLastBurstCycleCount(UTL::SITE site) const
{
	unsigned int return_value(0);
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return_value = gen_exec -> GetLastBurstCycleCount(site);
	return (return_value);
}

const UTL::Sites &UTLBurstExecSupport::GetBurstActiveSites() const
{
   return UTL_BurstManager::instance() -> GetRTVCache().GetBurstActiveSites();
}

UTL_PB_STATUS_FLAGS UTLBurstExecSupport::GetBurstStatus() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetBurstStatus();
        return UTL_PB_HAS_RESOLVE_ERROR;
}

void UTLBurstExecSupport::SetErrorStatus(UTL_PB_EventType event)
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                gen_exec -> SetErrorStatus(event);
}

int UTLBurstExecSupport::GetResolveTransactionCount() const
{
        UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
        if (gen_exec != NULL)
                return gen_exec -> GetTransactionCount();
        return 0;
}

UTL_PB_RTVFlags UTLBurstExecSupport::GetRTVFlags()
{
        return UTL_BurstManager::instance() -> GetRTVCache().GetFlags();
}

unsigned int UTLBurstExecSupport::GetActiveBurstId()
{
        return UTL_BurstManager::instance() -> GetRTVCache().GetBurstId();
}

int UTLBurstExecSupport::GetActiveTask()
{
        return UTL_BurstManager::instance() -> GetRTVCache().GetTask();
}

UTL::DIGITAL_COLLECT_MODE UTLBurstExecSupport::GetActiveDatalogMode()
{
        return UTL_BurstManager::instance() -> GetRTVCache().GetDlogMode();
}

int UTLBurstExecSupport::GetActiveDatalogSize()
{
        return UTL_BurstManager::instance() -> GetRTVCache().GetDlogCollectionSize();
}

bool UTLBurstExecSupport::GetCaptFirstFailCycle()
{
        return UTL_BurstManager::instance() -> GetRTVCache().GetCaptFirstFailCycle();
}

void UTLBurstExecSupport::SetCaptFirstFailCycle(bool flag)
{
    UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
    if (bman != NULL)
	bman -> SetCaptFirstFailCycle(flag);
    else {
	EV_String errorStr;
	errorStr.sprintf ("Attempt to change the CaptFirstFailCycle flag without a valid PatternSetup activated.");
	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
    }
}

unsigned int UTLBurstExecSupport::ActivateBurst(const UTL::StringS& BurstName, const UTL::StringS& MethodName, int task, bool dlog_enable)
{
        UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
        if (bman != NULL)
                return bman -> Activate((const char *)BurstName, (const char *)MethodName, task, dlog_enable);
        EV_String errorStr;
        errorStr.sprintf ("Attempt to execute %s using a burst string of %s without a valid PatternSetup activated.", 
                        (const char *)MethodName, (const char *)BurstName);
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return UTLBaseWrapper::InvalidID;
}

unsigned int UTLBurstExecSupport::ActivateBurst(const UTL::StringS& BurstName, const UTL::StringS& MethodName, int task, bool dlog_enable,
                        unsigned int ignore_count, UTL::DIGITAL_COLLECT_MODE dlog_mode, int dlog_size)
{
        UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
        if (bman != NULL)
                return bman -> Activate((const char *)BurstName, (const char *)MethodName, task, dlog_enable, ignore_count, dlog_mode, dlog_size);
        EV_String errorStr;
        errorStr.sprintf ("Attempt to execute %s using a burst string of %s without a valid PatternSetup activated.", 
                        (const char *)MethodName, (const char *)BurstName);
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return UTLBaseWrapper::InvalidID;
}

unsigned int UTLBurstExecSupport::ValidateBurst(const UTL::StringS& BurstName, const UTL::StringS& MethodName)
{
        UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
        if (bman != NULL)
                return bman -> Validate((const char *)BurstName, (const char *)MethodName);
        EV_String errorStr;
        errorStr.sprintf ("Attempt to execute %s using a burst string of %s without a valid PatternSetup activated.", 
                        (const char *)MethodName, (const char *)BurstName);
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return UTLBaseWrapper::InvalidID;
}

unsigned int UTLBurstExecSupport::SetActiveKAP(const UTL::Pattern &pattern)
{
        UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
        if (bman != NULL) {
                return bman -> SetKeepAlivePat(pattern);
        }
        EV_String errorStr;
        errorStr.sprintf ("Attempt to change active KeepAlive pattern %s without a valid PatternSetup activated.", (const char *)(pattern.GetName()));
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return UTLBaseWrapper::InvalidID;
}

UTL::Pattern UTLBurstExecSupport::GetActiveKAP()
{
        UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
        if (bman != NULL)
                return bman -> GetKeepAlivePat();
        EV_String errorStr;
        errorStr.sprintf ("Attempt to get active KeepAlive pattern without a valid PatternSetup activated.");
        UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
        return UTL::Pattern();
}

bool UTLBurstExecSupport::ValidatePattern(const UTL::StringS& PatName, const UTL::StringS& MethodName, int& PatternId)
{
        return false;
}

// ***************************************************************************** 

UTL_DigitalFailRecord &UTL_DigitalFailRecord::
operator = (const UTL_DigitalFailRecord &ot)
{
    FailCount = ot.FailCount;
    PinIndex = ot.PinIndex;
    return *this;
}

UTL_DigitalFailRecord &UTL_DigitalFailRecord::
operator |= (const UTL_DigitalFailRecord &ot)
{
    if ((ot.FailCount == FailCount) && (ot.PinIndex.size() == PinIndex.size())) {
        for (int ii = 0; ii < PinIndex.size(); ii++)
            PinIndex[ii] |= ot.PinIndex[ii];
    }
    return *this;
}

// ***************************************************************************** 

UTLDigitalFailsCache::
UTLDigitalFailsCache() : Fails(), Task(InvalidFailTask), NumFails(0), ValidSlice(), StartCycle(), SliceMulti(), NumPins(0), WFComp(0), TotalCycles()
{
}

UTLDigitalFailsCache::
UTLDigitalFailsCache(DigitalFailTask task, const UTL::PinML &pins, unsigned int nfails, unsigned int start_cycle) : 
                                Task(task), NumFails(nfails), ValidSlice(), StartCycle(), Fails(), SliceMulti(), NumPins(0), WFComp(0), TotalCycles()
{
    Configure(task, pins, nfails, start_cycle);
}

UTLDigitalFailsCache::
~UTLDigitalFailsCache()
{
    for (std::map<UTL_DRIVER *, std::vector<UTLDigitalFailArray *> >::iterator it1 = Fails.begin(); it1 != Fails.end(); ++it1) {
        for (int ii = 0; ii < it1 -> second.size(); ii++)
            if (it1 -> second[ii] != NULL)
                delete it1 -> second[ii];
        it1 -> second.clear();
    }
}

UTLDigitalFailArray *UTLDigitalFailsCache::
GetArray(UTL_DRIVER &drv, int phase)
{
    if (phase > 0) {
        int size = Fails[&drv].size();
        if (phase >= size)
            Fails[&drv].resize(phase + 1);
        if (Fails[&drv][phase] == NULL)
            Fails[&drv][phase] = new UTLDigitalFailArray();
        return Fails[&drv][phase];
    }
    return NULL;
}

bool UTLDigitalFailsCache::
Configure(DigitalFailTask task, const UTL::PinML &pins, unsigned int nfails, unsigned int start_cycle)
{
    Task = task;
    NumFails = nfails;
    NumPins = pins.GetNumPins();
    Slices.clear();
    ValidSlice.clear();
    StartCycle.clear();
    StartCycle.push_back(start_cycle);
    SliceMulti.clear();
    SliceMulti.push_back(1.0);
    SliceIndex.clear();
        // Figure out how many Slices are involved in the execution
    PatternSetup PSetup = RunTime.GetActivePatternSetup();
    if (PSetup.Valid() == false)
        return false;                                           // out of context
    WFComp = PSetup.GetIdentifier();
    UTLWFCompilerSupport wfcomp(WFComp);
    if (wfcomp.Valid() == false)
        return false;                                           // out of context

    EVO_PatSetup* psetup = EV_CURTP->GetActivePatSetup();
    if (!psetup) return false;
    EV_Clocking* clocking = psetup->GetClockingControl();
    ReferenceSliceIndex = clocking->GetReferenceSliceIndex();
    ReferenceMulti = (double)clocking->GetDomainRatio(ReferenceSliceIndex) / (double)clocking->GetReferenceDataRatio();
    
    int nslices = 0, ii = 0; 
    UTLDigitalSliceIter siter = wfcomp.GetDigitalSliceIter();
    for (siter.Begin(); !siter.End(); ++siter) {
        Slices.push_back(*siter);
        if (pins.HasIntersection(wfcomp.GetPins(*siter))) {
            ValidSlice.push_back(true);
            SliceIndex.push_back(nslices);
        }
        else
            ValidSlice.push_back(false);
        if (nslices > 0) {
            SliceMulti.push_back(double(wfcomp.GetDomainRatio(nslices))/double(Slices[nslices].GetDataRatio()));
            if (start_cycle == 1) {  // For start_cycle of 1, do not do any computation
                StartCycle.push_back(start_cycle);
            }
            else {
                double sval = ((start_cycle - 1) * ReferenceMulti) / SliceMulti[nslices];
                StartCycle.push_back((unsigned int)(sval + 1.0));
            }
        }
        nslices++;
    }
    TotalCycles.clear();
    TotalCycles.resize(nslices, 0);
    return true;
}

void UTLDigitalFailsCache::
SetTotalCycles(const std::vector<unsigned int> &cycles)
{
    int len1 = cycles.size();
    int len2 = TotalCycles.size();
    int len = (len2 > 0) ? (len2 > len1) ? len1 : len2 : len1;
    if (len2 < len)
        TotalCycles.resize(len);
    for (int ii = 0; ii < len; ii++)
        if (cycles[ii] > 0)
            TotalCycles[ii] = cycles[ii];
}

UTLDigitalFailsCache::DigitalFailTask UTLDigitalFailsCache::
GetTask() const
{
     return Task;
}

const unsigned int UTLDigitalFailsCache::
GetNumFails() const
{
    return NumFails;
}

const std::vector<UTLDigitalSlice> &UTLDigitalFailsCache::
GetSlices() const
{
    return Slices;
}

const std::vector<bool> &UTLDigitalFailsCache::
GetValidSlice() const
{
    return ValidSlice;
}

const std::vector<unsigned int> &UTLDigitalFailsCache::
GetStartCycle() const
{
    return StartCycle;
}

const std::vector<double> &UTLDigitalFailsCache::
GetSliceMulti() const
{
    return SliceMulti;
}

double UTLDigitalFailsCache::
GetReferenceMulti() const
{
    return ReferenceMulti;
}

// Fails is a multi-dimensional array. The DigitalType drivers stuff it for all participating UTLDigitalSlice
// indexes and Active sites for each pass (re-execution) of the CaptureFails driver. Once the information is
// collected it is the responsiblity of this method to transfer the data into the user data structure.
bool UTLDigitalFailsCache::
ProcessFails(DigitalFailPack pack, UTL::DigitalPackedFailsStructArray &results) const
{
    results.Data = UTL_VOID;

    if ((Fails.size() > 0) && (NumPins > 0) && (Slices.size() > 0)) {
        SiteIter s1;
        std::vector<const std::vector<UTLDigitalFailArray *> *> DTs;
        for (std::map<UTL_DRIVER *, std::vector<UTLDigitalFailArray *> >::const_iterator it1 = Fails.begin(); it1 != Fails.end(); ++it1)
            if (it1 -> second.size() > 0)
                DTs.push_back(&(it1 -> second));
        if (DTs.size() > 1) {                                   // Merged Digital
            int nsites = ActiveSites.GetLargestSite() + 1;
                // Need to sort all DigitalTypes together before processing the data. This is done by grabbing a pointer to all the
                // data and setting it into a std::map for sorting by cycle count. The merging of same cycle is done in line using
                // a local variable called Pool to keep track of allocated records with the merged data. After all fails on all slices, 
                // on all sites have been merged in the data is passed into the formatting routines to build the user data. The formatting
                // routines should not understand that the source came from merged digital or was pointers into the original driver data.
            std::vector<UTLDigitalFailArray *> MFArr(2);
            MFArr[1] = new UTLDigitalFailArray();                       // must be phase 1 or greater
            UTLDigitalFailArray &MF = *(MFArr[1]);
            MF.resize(Slices.size());
            for (int si = 0; si < Slices.size(); si++) {
                if (ValidSlice[si]) {
                    MF[si].resize(nsites);
                    for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                        int site = s1.GetValue();
                        int dt = 0, ii = 0;
                        std::vector<UTL_DigitalFailRecord *> Pool;
                        std::map<unsigned int, const UTL_DigitalFailRecord *> MapFails;
                        std::map<unsigned int, const UTL_DigitalFailRecord *>::iterator it2;
                                // Build a map with pointers to all the fails for this slice and site
                        for (dt = 0; dt < DTs.size(); dt++) {
                            if (DTs[dt] != NULL) {
                                for (int phase = 1; phase < DTs[dt] -> size(); phase++) {
                                    if (((*DTs[dt])[phase] != NULL) && (si < (*(*DTs[dt])[phase]).size()) && (site < (*(*DTs[dt])[phase])[si].size())) {
                                        int len = (*(*DTs[dt])[phase])[si][site].size();
                                        for (ii = 0; ii < len; ii++) {
                                            unsigned int cycle = (*(*DTs[dt])[phase])[si][site][ii].FailCount;
                                            it2 = MapFails.find(cycle);
                                            if (it2 == MapFails.end())
                                                MapFails[cycle] = &((*(*DTs[dt])[phase])[si][site][ii]);        // grab the pointer
                                            else {
                                                        // Merged record, create a temporary variable and merge them
                                                UTL_DigitalFailRecord *rec = new UTL_DigitalFailRecord(*(it2 -> second));
                                                (*rec) |= (*(*DTs[dt])[phase])[si][site][ii];
                                                Pool.push_back(rec);
                                                MapFails[cycle] = rec;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                                // Transfer the pointers and Pool variables into a new structure, sorted by cycle count
                        MF[si][site].resize(MapFails.size());
                        ii = 0;
                        for (it2 = MapFails.begin(); it2 != MapFails.end(); ++it2)
                            MF[si][site][ii++] = *(it2 -> second);
                                // Remove the Pool variables
                        for (ii = 0; ii < Pool.size(); ii++)
                            if (Pool[ii] != NULL)
                                delete Pool[ii];
                        Pool.clear();
                    }
                }
            }
            bool result = false;
            if (Task == FailCycles) {
                if (pack == PackByPins)
                {
                    result = ProcessFailsByPin(MFArr, results);
                    delete MFArr[1];
                    return result;
                }
                else if (pack == PackByCycle)
                {
                    result = ProcessFailsByCycle(MFArr, results);
                    delete MFArr[1];
                    return result;
                }
            }
            else if (Task == AllCycles) {
                if (pack == PackByPins)
                {
                    result = ProcessAllByPin(MFArr, results);
                    delete MFArr[1];
                    return result;
                }
                else if (pack == PackByCycle)
                {
                    result = ProcessAllByCycle(MFArr, results);
                    delete MFArr[1];
                    return result;
                }
            }
            delete MFArr[0];
            delete MFArr[1];
        }
        else if (DTs.size() == 1) {                             // standard Digital
            if (Task == FailCycles) {
                if (pack == PackByPins)
                    return ProcessFailsByPin(*(DTs[0]), results);
                else if (pack == PackByCycle)
                    return ProcessFailsByCycle(*(DTs[0]), results);
             }
            else if (Task == AllCycles) {
                if (pack == PackByPins)
                    return ProcessAllByPin(*(DTs[0]), results);
                else if (pack == PackByCycle)
                    return ProcessAllByCycle(*(DTs[0]), results);
            }
        }
    }
    return false;
}

int UTLDigitalFailsCache::
SetSizes(UTL::DigitalPackedFailsStructArray &results) const
{
        // Common routine used to initialize the return result variable and process any contextual data
    UTLWFCompilerSupport wfcomp(WFComp);
    if (wfcomp.Valid()) {
        int nslice = SliceIndex.size();
        int pin_words = (NumPins + ((sizeof(int) * 8) - 1)) / (sizeof(int) * 8);
        results.Data = UTL_VOID;
        results.Data.Resize(nslice);
        results.DataWordSize = UTL_VOID;
        results.DataWordSize.Resize(nslice);
        results.CycleCount = UTL_VOID;
        results.CycleCount.Resize(nslice);
        results.DomainNames = UTL_VOID;
        results.DomainNames.Resize(nslice);
        results.DataRatio = UTL_VOID;
        results.DataRatio.Resize(nslice);
        results.FailCycles = UTL_VOID;
        results.FailCycles.Resize(nslice);
        for (int si = 0; si < nslice; si++) {
            for (int di = 0; di < wfcomp.GetNumDomains(); di++) {
                if (wfcomp.GetDomainId(di) == Slices[SliceIndex[si]].GetDomainId()) {
                    results.DomainNames[si] = wfcomp.GetDomainName(di);
                    break;
                }
            }
            results.DataRatio[si] = Slices[SliceIndex[si]].GetDataRatio();
        }
        return pin_words;
    }
    return 0;
}

const uint32_t NUBITS(sizeof(unsigned int) * 8);              // 8 bits per byte
#define NUMASK  (NUBITS - 1)

bool UTLDigitalFailsCache::
ProcessFailsByPin(const std::vector<UTLDigitalFailArray *> &data, UTL::DigitalPackedFailsStructArray &results) const
{
    try
    {
            // Data variable : Per slice, per site - pin index on outer loop, fail index on the inner loop. 
            // DataWordSize variable: Per slice, per site - number of 32 bit words representing of failing cycles, rounded up.
            // CycleCount variable: Per slice, per site - number of failing cycles.
            // FailCycles varable: Per slice, per site - failing cycle counts
        int pin_words = SetSizes(results);
        if ((pin_words > 0) && (SliceIndex.size() > 0)) {
            std::vector<std::vector<unsigned int> > num_fails(SliceIndex.size());
            int si;
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                    // Figure out the lengths of our input data which can span multiple groups
            for (si = 0; si < SliceIndex.size(); si++) {
                unsigned max_len = 0;
                num_fails[si].resize(nsites, 0);
                int sitei = 0;
                for (sitei = 0; sitei < nsites; sitei++) {
                    for (int phase = 1; phase < data.size(); phase++) {
                        if (!data[phase] || 
                            (*data[phase]).size() <= SliceIndex[si] ||
                            (*data[phase])[SliceIndex[si]].size() <= sites[sitei])
                            continue;

                            int len = (*data[phase])[SliceIndex[si]][sites[sitei]].size();
                            num_fails[si][sitei] += len;
                            if (num_fails[si][sitei] > max_len)
                                max_len = num_fails[si][sitei];
                    }
                }
                if (max_len > 0) {                  // Configure the variables
                    if (max_len > NumFails)
                        max_len = NumFails;
                    results.Data[si].Resize(((max_len + NUMASK) / NUBITS) * NumPins);
                    results.FailCycles[si].Resize(max_len);
                    for (sitei = 0; sitei < nsites; sitei++) {
                        results.CycleCount[si][sites[sitei]] = num_fails[si][sitei];
                        results.DataWordSize[si][sites[sitei]] = (num_fails[si][sitei] + NUMASK) / NUBITS;
                    }
                }
            }
                    // Now fill in the Data and FailCycles variables
            for (si = 0; si < SliceIndex.size(); si++) {
                for (int sitei = 0; sitei < nsites; sitei++) {
                    unsigned int *dstart, *dend, *fstart, *fend;
                    results.Data[si][sites[sitei]].GetPointers(dstart, dend);
                    results.FailCycles[si][sites[sitei]].GetPointers(fstart, fend);
                    if ((dstart != NULL) && (fstart != NULL)) {
                        int nfail_words = (num_fails[si][sitei] + NUMASK) / NUBITS;
                        int max_len = 0, fail_index = 0;
                        for (int phase = 1; phase < data.size(); phase++) {
                            if (max_len < NumFails) {
                                if (!data[phase] || 
                                    (*data[phase]).size() <= SliceIndex[si] ||
                                    (*data[phase])[SliceIndex[si]].size() <= sites[sitei])
                                    continue;

                                int len = (*data[phase])[SliceIndex[si]][sites[sitei]].size();
                                if ((max_len + len) > NumFails)
                                    len = NumFails - max_len;
                                max_len += len;
                                for (int ii = 0; ii < len; ii++) {
                                    const UTL_DigitalFailRecord &rec = (*data[phase])[SliceIndex[si]][sites[sitei]][ii];
                                    *fstart++ = rec.FailCount;
                                    int fail_off = fail_index / NUBITS;
                                    unsigned int fail_bit = 0x80000000 >> (fail_index & NUMASK);
                                    for (int pw = 0; pw < pin_words; pw++) {
                                        if (rec.PinIndex[pw] != 0) {
                                            for (int zz = 0; zz < NUBITS; zz++)
                                                if (rec.PinIndex[pw] & (0x80000000 >> (zz & NUMASK)))
                                                    dstart[(((pw * NUBITS) + zz) * nfail_words) + fail_off] |= fail_bit;
                                        }
                                    }
                                    fail_index++;
                                }
                            }
                        }
                    }
                }
            }
            return true;
        }
    }
    catch (std::exception &e)
    {
        EV_String errorStr;
        errorStr.sprintf ("Unknown exception in %s: %s.", __PRETTY_FUNCTION__, e.what());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString ());
    }
    return false;
}

bool UTLDigitalFailsCache::
ProcessFailsByCycle(const std::vector<UTLDigitalFailArray *> &data, UTL::DigitalPackedFailsStructArray &results) const
{
    try
    {
        // Data variable : Per slice, per site - fail index on the outer loop, pin index on the inner loop. 
            // DataWordSize variable: Per slice, per site - number of 32 bit words representing number of pins, rounded up.
            // CycleCount variable: Per slice, per site - number of failing cycles.
            // FailCycles varable: Per slice, per site - failing cycle counts
        int pin_words = SetSizes(results);
        if ((pin_words > 0) && (SliceIndex.size() > 0)) {
            std::vector<std::vector<unsigned int> > num_fails(SliceIndex.size());
            int si;
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                    // Figure out the lengths of our input data which can span multiple groups
            for (si = 0; si < SliceIndex.size(); si++) {
                unsigned max_len = 0;
                num_fails[si].resize(nsites, 0);
                int sitei = 0;
                for (sitei = 0; sitei < nsites; sitei++) {
                    for (int phase = 1; phase < data.size(); phase++) {
                        if (!data[phase] || 
                            (*data[phase]).size() <= SliceIndex[si] ||
                            (*data[phase])[SliceIndex[si]].size() <= sites[sitei])
                            continue;

                        int len = (*data[phase])[SliceIndex[si]][sites[sitei]].size();
                        num_fails[si][sitei] += len;
                        if (num_fails[si][sitei] > max_len)
                            max_len = num_fails[si][sitei];
                    }
                }
                if (max_len > 0) {                  // Configure the variables
                    if (max_len > NumFails)
                        max_len = NumFails;
                    results.Data[si].Resize(max_len * pin_words);
                    results.DataWordSize[si] = pin_words;
                    results.FailCycles[si].Resize(max_len);
                    for (sitei = 0; sitei < nsites; sitei++)
                        results.CycleCount[si][sites[sitei]] = num_fails[si][sitei];
                }
            }
                    // Now fill in the Data and FailCycles variables
            for (si = 0; si < SliceIndex.size(); si++) {
                for (int sitei = 0; sitei < nsites; sitei++) {
                    unsigned int *dstart, *dend, *fstart, *fend;
                    results.Data[si][sites[sitei]].GetPointers(dstart, dend);
                    results.FailCycles[si][sites[sitei]].GetPointers(fstart, fend);
                    if ((dstart != NULL) && (fstart != NULL)) {
                        int max_len = 0;
                        for (int phase = 1; phase < data.size(); phase++) {
                            if (!data[phase] || 
                                (*data[phase]).size() <= SliceIndex[si] ||
                                (*data[phase])[SliceIndex[si]].size() <= sites[sitei])
                                continue;

                                if (max_len < NumFails) {
                                int len = (*data[phase])[SliceIndex[si]][sites[sitei]].size();
                                if ((max_len + len) > NumFails)
                                    len = NumFails - max_len;
                                max_len += len;
                                for (int ii = 0; ii < len; ii++) {
                                    const UTL_DigitalFailRecord &rec = (*data[phase])[SliceIndex[si]][sites[sitei]][ii];
                                    *fstart++ = rec.FailCount;
                                    for (int pi = 0; pi < pin_words; pi++)
                                        *dstart++ = rec.PinIndex[pi];
                                }
                            }
                        }
                    }
                }
            }
            return true;
        }
    }
    catch (std::exception &e)
    {
        EV_String errorStr;
        errorStr.sprintf ("Unknown exception in %s: %s.", __PRETTY_FUNCTION__, e.what());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString ());
    }
    return false;
}

bool UTLDigitalFailsCache::
ProcessAllByPin(const std::vector<UTLDigitalFailArray *> &data, UTL::DigitalPackedFailsStructArray &results) const
{
    try
    {
            // Data variable : Per slice, per site - pin index on outer loop, fail index on the inner loop. 
            // DataWordSize variable: Per slice, per site - number of 32 bit words representing of failing cycles, rounded up.
            // CycleCount variable: Per slice, per site - number of cycles.
            // FailCycles varable: Per slice - empty.
        int pin_words = SetSizes(results);
        if ((pin_words > 0) && (SliceIndex.size() > 0)) {
            std::vector<std::vector<std::vector<const UTL_DigitalFailRecord *> > > fails(SliceIndex.size());
            std::vector<unsigned int> slice_start(SliceIndex.size());
            std::vector<unsigned int> slice_end(SliceIndex.size());
            std::vector<unsigned int> slice_len(SliceIndex.size());
            int si;
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                    // Figure out the valid fail cycles of our input data which can span multiple groups
            for (si = 0; si < SliceIndex.size(); si++) {
                unsigned max_len = 0;
                int slice_index = SliceIndex[si];
                slice_len[si] = (slice_index == ReferenceSliceIndex) ? NumFails : (unsigned int)((((double)NumFails * ReferenceMulti) + (SliceMulti[slice_index]-1e-9)) / SliceMulti[slice_index]);
                unsigned int alt_cycles = (TotalCycles[si] - StartCycle[si]) + 1;
                if ((TotalCycles[si] > 0) && (slice_len[si] > alt_cycles))
                    slice_len[si] = alt_cycles;             // Actual execution can be less than requested number of cycles
                slice_start[si] = StartCycle[slice_index];
                slice_end[si] = slice_start[si] + slice_len[si];
                            // initialize the user variables
                unsigned int fail_words = (slice_len[si] + NUMASK) / NUBITS;
                results.DataWordSize[si] = fail_words;
                results.CycleCount[si] = slice_len[si];
                results.Data[si].Resize(NumPins * fail_words, 0);
                fails[si].resize(nsites);
                for (int sitei = 0; sitei < nsites; sitei++) {
                    SITE site = sites[sitei];
                    std::vector<const UTL_DigitalFailRecord *> &fail_rec = fails[si][sitei];
                    for (int phase = 1; phase < data.size(); phase++) {
                        if (!data[phase] || 
                            (*data[phase]).size() <= SliceIndex[si] ||
                            (*data[phase])[SliceIndex[si]].size() <= sites[sitei])
                            continue;
                        int len = (*data[phase])[slice_index][site].size();
                        for (int ii = 0; ii < len; ii++) {
                            unsigned int cycle = (*data[phase])[slice_index][site][ii].FailCount;
                            if ((cycle >= slice_start[si]) && (cycle < slice_end[si]))              // only cycles that fall in the range of interest are taken
                                fail_rec.push_back(&((*data[phase])[slice_index][site][ii]));
                        }
                    }
                }
            }
                    // Now fill in the Data variable
            for (si = 0; si < SliceIndex.size(); si++) {
                unsigned int nfail_words = (slice_len[si] + NUMASK) / NUBITS;
                for (int sitei = 0; sitei < nsites; sitei++) {
                    unsigned int *dstart, *dend;
                    SITE site = sites[sitei];
                    results.Data[si][site].GetPointers(dstart, dend);
                    if (dstart != NULL) {
                        std::vector<const UTL_DigitalFailRecord *> &fail_rec = fails[si][sitei];
                        for (int ii = 0; ii < fail_rec.size(); ii++) {
                            unsigned int cycle_index = fail_rec[ii] -> FailCount - slice_start[si];
                            int fail_off = cycle_index / NUBITS;
                            unsigned int fail_bit = 0x80000000 >> (cycle_index & NUMASK);
                            for (int pw = 0; pw < pin_words; pw++) {
                                unsigned int failw = fail_rec[ii] -> PinIndex[pw];
                                if (failw != 0) {
                                    for (int zz = 0; zz < NUBITS; zz++)
                                        if (failw & (0x80000000 >> zz))
                                            dstart[(((pw * NUBITS) + zz) * nfail_words) + fail_off] |= fail_bit;
                                }
                            }
                        }
                    }
                }
            }
            return true;
        }
    }
    catch (std::exception &e)
    {
        EV_String errorStr;
        errorStr.sprintf ("Unknown exception in %s: %s.", __PRETTY_FUNCTION__, e.what());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString ());
    }
    return false;
}

bool UTLDigitalFailsCache::
ProcessAllByCycle(const std::vector<UTLDigitalFailArray *> &data, UTL::DigitalPackedFailsStructArray &results) const
{
    try
    {
            // Data variable : Per slice, per site - cycle index on the outer loop, pin index on the inner loop. 
            // DataWordSize variable: Per slice, per site - number of 32 bit words representing number of pins, rounded up.
            // CycleCount variable: Per slice, per site - number of cycles.
            // FailCycles varable: Per slice - empty.
        int pin_words = SetSizes(results);
        if ((pin_words > 0) && (SliceIndex.size() > 0)) {
            std::vector<std::vector<std::vector<const UTL_DigitalFailRecord *> > > fails(SliceIndex.size());
            std::vector<unsigned int> slice_start(SliceIndex.size());
            std::vector<unsigned int> slice_end(SliceIndex.size());
            std::vector<unsigned int> slice_len(SliceIndex.size());
            int si;
            int nsites = 0;
            const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
                    // Figure out the valid fail cycles of our input data which can span multiple groups
            for (si = 0; si < SliceIndex.size(); si++) {
                unsigned max_len = 0;
                int slice_index = SliceIndex[si];
                slice_len[si] = (slice_index == ReferenceSliceIndex) ? NumFails : (unsigned int)((((double)NumFails * ReferenceMulti) + (SliceMulti[slice_index]-1e-9)) / SliceMulti[slice_index]);
                unsigned int alt_cycles = (TotalCycles[si] - StartCycle[si]) + 1;
                if ((TotalCycles[si] > 0) && (slice_len[si] > alt_cycles))
                    slice_len[si] = alt_cycles;             // Actual execution can be less than requested number of cycles
                slice_start[si] = StartCycle[slice_index];
                slice_end[si] = slice_start[si] + slice_len[si];
                            // initialize the user variables
                results.DataWordSize[si] = pin_words;
                results.CycleCount[si] = slice_len[si];
                results.Data[si].Resize(slice_len[si] * pin_words);
                fails[si].resize(nsites);
                for (int sitei = 0; sitei < nsites; sitei++) {
                    std::vector<const UTL_DigitalFailRecord *> &fail_rec = fails[si][sitei];
                    SITE site = sites[sitei];
                    for (int phase = 1; phase < data.size(); phase++) {
                        if (!data[phase] || 
                            (*data[phase]).size() <= SliceIndex[si] ||
                            (*data[phase])[SliceIndex[si]].size() <= sites[sitei])
                            continue;
                        int len = (*data[phase])[slice_index][site].size();
                        for (int ii = 0; ii < len; ii++) {
                            unsigned int cycle = (*data[phase])[slice_index][site][ii].FailCount;
                            if ((cycle >= slice_start[si]) && (cycle < slice_end[si]))              // only cycles that fall in the range of interest are taken
                                fail_rec.push_back(&((*data[phase])[slice_index][site][ii]));
                        }
                    }
                }
            }
                    // Now fill in the Data variable
            for (si = 0; si < SliceIndex.size(); si++) {
                for (int sitei = 0; sitei < nsites; sitei++) {
                    unsigned int *dstart, *dend;
                    SITE site = sites[sitei];
                    results.Data[si][site].GetPointers(dstart, dend);
                    if (dstart != NULL) {
                        std::vector<const UTL_DigitalFailRecord *> &fail_rec = fails[si][sitei];
                        for (int ii = 0; ii < fail_rec.size(); ii++) {
                            int offs = (fail_rec[ii] -> FailCount - slice_start[si]) * pin_words;
                            for (int pw = 0; pw < pin_words; pw++)
                                dstart[offs + pw] |= fail_rec[ii] -> PinIndex[pw];
                        }
                    }
                }
            }
            return true;
        }
    }
    catch (std::exception &e)
    {
        EV_String errorStr;
        errorStr.sprintf ("Unknown exception in %s: %s.", __PRETTY_FUNCTION__, e.what());
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errorStr.getString ());
    }
    return false;
}

//------------------------------------------------------------------------------------------------
//                                      UTLGlobalMemMgr class
// allocates memory across a group of segments, maintaining the same region location across the group
//------------------------------------------------------------------------------------------------

class UTLGlobalMemMgr
{
private:

    struct SegmentMemRegion
    {
        SegmentMemRegion(unsigned int startAddr, unsigned int length, int regionId, bool isFree, bool isHeap) :
            _startAddr(startAddr), _length(length), _regionId(regionId), _isFree(isFree), _isHeap(isHeap) {}

        void DebugDump(FILE* fp, int indent) const;

        unsigned int        _startAddr;
        unsigned int        _length;
        int                 _regionId;
        bool                _isFree;
        bool                _isHeap;
    };

    //---------------------------------------------------------------------------------------------
    //                                 SegmentMemMgr class
    //                     allocates memory for a single hardware segment 
    //---------------------------------------------------------------------------------------------

    class SegmentMemMgr {
    
    public:

        SegmentMemMgr(unsigned int segmentId, unsigned int maxSize);
        ~SegmentMemMgr();

        // allocate a segment memory region
        bool AllocateRegion(int globalRegionId, int regionId, unsigned int startAddr, unsigned int length, bool fromTop, int pmid);

        // deallocate a segment memory region
        bool DeallocateRegion(int regionId);

        // Search the region list for the n-th (instance) free region with at least length in size when the region
        // start address is adjusted to fall on a modulo-N boundary.  Returns a pointer to the found region, or NULL
        // if nothing is found.  Also returns the modulo-adjusted start address for the found region, which is not
        // necessarily the region start address.
        SegmentMemRegion* FindFreeRegionInstance(unsigned int length, int modulo, bool fromTop, int instance,
                                                 unsigned int& startAddr) const;

        // Search the region list for a free region that can contain the area defined by startAddr and length.
        // Returns a pointer to the found region, or NULL if nothing is found.
        SegmentMemRegion* FindFreeRegion(unsigned int startAddr, unsigned int length) const;

        // return a region given the regionId
        UTLGlobalMemMgr::SegmentMemRegion* GetRegion(int regionId);

        // Return the globalRegionId that contains the given addr.  Also returns the offset of the addr
        // from the beginning of the region.  Returns -1 if unsuccessful.
        int FindRegionId(unsigned int addr, unsigned int& offset) const;

        // Return memory size
        unsigned int GetSize() const    { return _maxSize; }

        // Return total available free space, including embedded free areas between allocated regions
        unsigned int GetFreeSize() const;

        // Return largest available free space
        unsigned int GetLargestFreeSize() const;

        // Return total used space, including free regions, but not the heap
        unsigned int GetUsedSize() const        { return _usedSize; }

        void DebugDump(FILE* fp, int indent) const;

    private:

        // no default constructor
        SegmentMemMgr();

        // no copies allowed
        SegmentMemMgr(const SegmentMemMgr &);
        SegmentMemMgr & operator=(const SegmentMemMgr &);

        typedef std::map<unsigned int /*startAddr*/, SegmentMemRegion*>        AddrToRegionMap;
        typedef std::map<unsigned int /*startAddr*/, SegmentMemRegion*>        AddrToFreeRegionMap;
        typedef std::map<int /*regionId*/, SegmentMemRegion*>                  RegionIdToRegionMap;
        typedef std::map<int /*regionId*/, int /*globalRegionId*/>             RegionIdToGlobalRegionIdMap;

        // Using a map instead of a vector of pairs because the map keeps the region order sorted by increasing address.
        // Regions in the ordered list may be either used on free.  This makes it easy to merge regions that have
        // just been freed with adjacent free regions on either side.
        // The ordered map is also iterated through to find the first free region that can contain the requested size.
        // The heap area is always the last region in the ordered list, so it is allocated from only if no other free
        // region is available.
        AddrToRegionMap                 _addrToRegionMap;
        AddrToFreeRegionMap             _addrToFreeRegionMap;

        RegionIdToRegionMap             _regionIdToRegionMap;
        RegionIdToGlobalRegionIdMap     _regionIdToGlobalRegionIdMap;

        unsigned int                    _segmentId;
        unsigned int                    _maxSize;
        unsigned int                    _usedSize;
        int                             _nextRegionId;
    };

    //---------------------------------------------------------------------------------------------

public:

    UTLGlobalMemMgr() {}
    ~UTLGlobalMemMgr();

    // Create segment memory managers for a group of segments, with a given maximum memory size for each segment.
    // Must be called before any allocation requests.  The segmentIds must be those for all managed hardware
    // segments, not just those for a particular allocation request.
    void CreateSegmentMgrs(std::vector<unsigned int> segmentIds, std::vector<unsigned int> maxSize);

    // Allocate a memory region of length in size, across a set of segments.  Use the supplied globalRegionId
    // as the region identifier.  Returns true if successful, otherwise false.
    bool AllocateRegion(int globalRegionId, const std::vector<unsigned int>& segmentIds, unsigned int length,
                        int modulo, bool fromTop, int pmid);

    // Deallocate a memory region across a set of segments
    bool DeallocateRegion(int globalRegionId);

    // Get the startAddr, length, and segmentIds for a given globalRegionId (pid), which is maintained
    // the same across all segments in a global region.  Returns true if successful, otherwise false.
    bool GetRegionInfo(int globalRegionId, unsigned int &startAddr, unsigned int &length,
                       std::vector<unsigned int>& segmentIds) const;

    // Return the globalRegionId that contains the given addr for the given segmentId.  Also returns the offset of the addr
    // from the beginning of the region.  Returns -1 if unsuccessful.
    int FindRegionId(unsigned int segmentId, unsigned int addr, unsigned int& offset) const;

    // Return memory size for a given segment
    unsigned int GetSize(unsigned int segmentId) const;

    // Return total available free space for a given segment
    unsigned int GetFreeSize(unsigned int segmentId) const;

    // Return largest available free space
    unsigned int GetLargestFreeSize(unsigned int segmentId) const;

    // returns the largest free block across the segmentIds passed in. This is a block
    // which has the same startAddr and length on all the segments contained in the
    // segmentIds list.
    unsigned int GetLargestFreeBlock(std::vector<unsigned int> segmentIds, int modulo, bool fromTop);

    // Return total used space, including free regions, but not the heap
    unsigned int GetUsedSize(unsigned int segmentId) const;

    void DebugDump(FILE* fp, int indent) const;

    typedef std::map< unsigned int /* segmentId */, SegmentMemMgr* >      SegmentIdToMgrMap;

private:

    // no copies allowed
    UTLGlobalMemMgr(const UTLGlobalMemMgr &);
    UTLGlobalMemMgr & operator=(const UTLGlobalMemMgr &);

    // Clear all allocation and start over.
    void Clear();

    // get pointer to SegmentMemMgr for a segmentId, but returns NULL if no such segment
    SegmentMemMgr* FindSegmentMemMgr(unsigned int segmentId) const;


    // Find a free region on each segment in segmentIds which has the same start address and at least length in size.
    // Returns true if found and the regionIds contain the found regions.  Otherwise, returns false.
    bool FindSameFreeRegion(const std::vector<unsigned int>& segmentIds, unsigned int length, int modulo, bool fromTop,
                            std::vector<int>& regionIds, unsigned int& startAddr);

    struct GlobalMemRegion {

        GlobalMemRegion(int globalRegionId, unsigned int startAddr, unsigned int length,
            const std::vector<int>& segmentRegionIds, const std::vector<unsigned int>& segmentIds) :
                _globalRegionId(globalRegionId), _startAddr(startAddr), _length(length),
                _segmentRegionIds(segmentRegionIds), _segmentIds(segmentIds) {}

        void DebugDump(FILE* fp, int indent) const;

        int                             _globalRegionId;
        unsigned int                    _startAddr;
        unsigned int                    _length;
        std::vector<int>                _segmentRegionIds;
        std::vector<unsigned int>       _segmentIds;
    };


    friend class UTLMTDPatAllocator;
    typedef std::map< int /* globalRegionId */, GlobalMemRegion* >        GlobalIdToGlobalRegionMap;

	UTLGlobalMemMgr::SegmentIdToMgrMap& GetSegmentIdToMgrMap() { return _segmentIdToMgrMap; }

    SegmentIdToMgrMap                   _segmentIdToMgrMap;
    GlobalIdToGlobalRegionMap           _globalIdToGlobalRegionMap;     // fast lookup of region by regionId
};

// help functions for UTLMTDPatAllocator / UTLGlobalMemMgr / UTLSegmentMemMgr
namespace {
}

//------------------------------------------------------------------------------------------------
//                                      UTLGlobalMemMgr class
//------------------------------------------------------------------------------------------------

UTLGlobalMemMgr::
~UTLGlobalMemMgr()
{
    Clear();
}

void UTLGlobalMemMgr::
Clear()
{
    for (SegmentIdToMgrMap::iterator iter = _segmentIdToMgrMap.begin(); iter != _segmentIdToMgrMap.end(); ++iter) {
        delete iter->second;
    }
    _segmentIdToMgrMap.clear();

    for (GlobalIdToGlobalRegionMap::iterator iter = _globalIdToGlobalRegionMap.begin(); iter != _globalIdToGlobalRegionMap.end(); ++iter) {
        delete iter->second;
    }
    _globalIdToGlobalRegionMap.clear();
}

// Create Segment memory managers for a group of segments, with a given maximum memory size for each segment
void UTLGlobalMemMgr::
CreateSegmentMgrs(std::vector<unsigned int> segmentIds, std::vector<unsigned int> maxSizePerSegment)
{
    int numSegs = segmentIds.size();
    for (int i = 0; i < numSegs; i++) {
        //
        // theoretically this only happens once, but I need to be able to override the sizes for a unit test.
        SegmentMemMgr* segmentMgr = new SegmentMemMgr(segmentIds[i], maxSizePerSegment[i]);
        SegmentIdToMgrMap::iterator itr = _segmentIdToMgrMap.lower_bound(segmentIds[i]);
        if ((itr != _segmentIdToMgrMap.end()) && (itr->first == segmentIds[i]))
        {
            delete itr->second;
            itr->second = segmentMgr;
        }
        else
            _segmentIdToMgrMap.insert (itr, make_pair(segmentIds[i], segmentMgr));
    }
}

UTLGlobalMemMgr::SegmentMemMgr* UTLGlobalMemMgr::
FindSegmentMemMgr(unsigned int segmentId) const
{
    SegmentIdToMgrMap::const_iterator iter = _segmentIdToMgrMap.find(segmentId);
    if (iter != _segmentIdToMgrMap.end()) {
        return iter->second;
    }
    return NULL;
}

// Allocate a memory region of length, across a set of segments.  Use the supplied globalRegionId
// as the region identifier.  Returns true if successful, otherwise false.
bool UTLGlobalMemMgr::
AllocateRegion(int globalRegionId, const std::vector<unsigned int>& segmentIds, unsigned int length, int modulo, bool fromTop, int pmid)
{
    bool status = false;
    int numSegs = segmentIds.size();
    if (numSegs < 1) {
        return false;
    }
    unsigned int startAddr;
    std::vector<int> segmentRegionIds;
    // Search for free regions across all segmentIds that can contain "length" at the same address location
    // and obtain the selected "startAddr" and regionIds for those regions.
    if (FindSameFreeRegion(segmentIds, length, modulo, fromTop, segmentRegionIds, startAddr)) {
        // Found needed segment regions.  Now actually allocate them.
        status = true;
        // double startTime = getTime();
        for (int i = 0; i < numSegs; i++) {
            SegmentMemMgr* segmentMgr = FindSegmentMemMgr(segmentIds[i]);
            if (segmentMgr != NULL) {
                status &= segmentMgr->AllocateRegion(globalRegionId, segmentRegionIds[i], startAddr, length, fromTop, pmid);
            }
            else {
                status = false;
            }
        }
        // printf("UTLSegmentMemMgr::AllocateRegion() elapsed time = %gus for %d segments\n", (getTime() - startTime) * 1e6, numSegs);
        if (status == true) {
            GlobalMemRegion* globalRegion =
                new GlobalMemRegion(globalRegionId, startAddr, length, segmentRegionIds, segmentIds);
            _globalIdToGlobalRegionMap[globalRegionId] = globalRegion;
        }
    }
    return status;
}

// Deallocate a global memory region across a set of segments
bool UTLGlobalMemMgr::
DeallocateRegion(int globalRegionId)
{
    // Use the globalRegionId to find the global region descriptor, which contains a list of per-segment
    // regionIds for the global region.  Iterate through the per-segment regionIds and deallocate each one.
    GlobalIdToGlobalRegionMap::iterator iter = _globalIdToGlobalRegionMap.find(globalRegionId);
    if (iter != _globalIdToGlobalRegionMap.end()) {
        GlobalMemRegion* globalRegion = iter->second;
        if (globalRegion != NULL) {

            // deallocate this global region from all associated segments
            bool status = true;
            int numSegs = globalRegion->_segmentRegionIds.size();
            for (int i = 0; i < numSegs; i++) {
                int segmentId = globalRegion->_segmentIds[i];
                SegmentMemMgr* segmentMgr = FindSegmentMemMgr(segmentId);
                if (segmentMgr != NULL) {
                    int segmentRegionId = globalRegion->_segmentRegionIds[i];
                    status &= segmentMgr->DeallocateRegion(segmentRegionId);
                }
                else {
                    status = false;
                }
            }

            if (status == true) {
                _globalIdToGlobalRegionMap.erase(iter);
                delete globalRegion;
            }
            return status;
        }
    }
    return false;
}

// Find a free region on each segment in segmentIds which has the same start address and at least length in size.
// Returns true if found and the regionIds contain Ids of the found regions.  Otherwise, returns false.
bool UTLGlobalMemMgr::
FindSameFreeRegion(const std::vector<unsigned int>& segmentIds, unsigned int length, int modulo, bool fromTop,
                   std::vector<int>& regionIds, unsigned int& startAddr)
{
    // double startTime = getTime();
    regionIds.clear();
    int numSegs = segmentIds.size();
    if (numSegs < 1)
        return false;
    regionIds.resize(numSegs);

    SegmentMemMgr* segmentMgrs[numSegs];
    for (int i = 0; i < numSegs; i++) {
        SegmentMemMgr* segmentMgr = FindSegmentMemMgr(segmentIds[i]);
        if (segmentMgr == NULL) {
            return false;               // no configured SegmentMemMgr for the given segmentId
        }
        segmentMgrs[i] = segmentMgr;
    }

    for (int segIdx = 0; segIdx < numSegs; segIdx++) {
        if (segmentMgrs[segIdx] != NULL) {
            // Iterate through all the free regions on a given segment with at least length in size.  For
            // each such free region, search for a large enough free region at the same address on all
            // segments in the list.  The "fromTop" parameter determines whether the search is from the
            // bottom of memory (lowest address) upward or from the top of memory (highest address) downward.
            SegmentMemRegion* region = NULL;
            int instance = 0;
            while ((region = segmentMgrs[segIdx]->FindFreeRegionInstance(length, modulo, fromTop, instance++, startAddr)) != NULL) {
                // Found available region on the reference segment; look for the same region on all remaining segmentIds
                bool found = true;
                // double startTime2 = getTime();
                for (int i = 0; i < numSegs; i++) {
                    SegmentMemRegion* region2 = segmentMgrs[i]->FindFreeRegion(startAddr, length);
                    if (region2 != NULL) {
                        regionIds[i] = region2->_regionId;
                    }
                    else {
                        found = false;
                        break;
                    }
                }
                // printf("SegmentMemMgr::FindFreeRegion(): elapsed time = %gus\n", (getTime() - startTime2) * 1e6);
        
                if (found) {
                    // printf("UTLGlobalMemMgr::FindSameFreeRegion(): elapsed time = %gus\n", (getTime() - startTime) * 1e6);
                    return true;
                }
            }
        }
    }
    // printf("UTLGlobalMemMgr::FindSameFreeRegion(): elapsed time = %gus\n", (getTime() - startTime) * 1e6);
    return false;
}

// Get the startAddr and length for a given globalRegionId (pid).  Returns true if successful, otherwise false.
bool UTLGlobalMemMgr::
GetRegionInfo(int globalRegionId, unsigned int &startAddr, unsigned int &length, std::vector<unsigned int>& segmentIds) const
{
    GlobalIdToGlobalRegionMap::const_iterator iter = _globalIdToGlobalRegionMap.find(globalRegionId);
    if (iter != _globalIdToGlobalRegionMap.end()) {
        GlobalMemRegion* globalRegion = iter->second;
        if (globalRegion != NULL) {
            startAddr = globalRegion->_startAddr;
            length = globalRegion->_length;
            segmentIds = globalRegion->_segmentIds;
            return true;
        }
    }
    startAddr = length = 0;
    segmentIds.clear();
    return false;
}

// Return the globalRegionId that contains the given addr.  Also returns the offset of the addr
// from the beginning of the region.  Returns -1 if unsuccessful.
int UTLGlobalMemMgr::
FindRegionId(unsigned int segmentId, unsigned int addr, unsigned int& offset) const
{
    SegmentMemMgr* segmentMemMgr(FindSegmentMemMgr(segmentId));
    if(segmentMemMgr != NULL)
        return segmentMemMgr->FindRegionId(addr, offset);
    offset = 0;
    return -1;
}

// Return memory size for a given segment
unsigned int UTLGlobalMemMgr::
GetSize(unsigned int segmentId) const
{
    SegmentMemMgr* segmentMgr = FindSegmentMemMgr(segmentId);
    if (segmentMgr != NULL) {
        return segmentMgr->GetSize();
    }
    return 0;
}

// Return total available free space for a given segment
unsigned int UTLGlobalMemMgr::
GetFreeSize(unsigned int segmentId) const
{
    SegmentMemMgr* segmentMgr = FindSegmentMemMgr(segmentId);
    if (segmentMgr != NULL) {
        return segmentMgr->GetFreeSize();
    }
    return 0;
}

// Return largest available free space for a given segment
unsigned int UTLGlobalMemMgr::
GetLargestFreeSize(unsigned int segmentId) const
{
    SegmentMemMgr* segmentMgr = FindSegmentMemMgr(segmentId);
    if (segmentMgr != NULL) {
        return segmentMgr->GetLargestFreeSize();
    }
    return 0;
}

// returns the largest free block across the segmentIds passed in. This is a block
// which has the same startAddr and length on all the segments contained in the
// segmentIds list.
unsigned int UTLGlobalMemMgr::GetLargestFreeBlock(std::vector <unsigned int> segmentIds, int modulo, bool fromTop)
{
    unsigned int targetSize = 8;  // start out looking for a block with at least 8 bytes.
    unsigned int largetBlockSize = 0;
    bool status = true;

    do {
        std::vector<int> regionIds;
        unsigned int startAddr = 0;
        status = FindSameFreeRegion(segmentIds, targetSize, modulo, fromTop, regionIds, startAddr);
        if (status == true) {
            // get the size of the region that was found
            SegmentMemMgr* segmentMgr = FindSegmentMemMgr(segmentIds[0]);
            if (segmentMgr) {
                SegmentMemRegion* region = segmentMgr->GetRegion(regionIds[0]);
                if (region != NULL) {
                    largetBlockSize = region->_length;
                    targetSize = largetBlockSize+1;
                }
            }
        }
    } while (status == true);

    return largetBlockSize;
}


// Return total used space, including free regions, but not the heap
unsigned int UTLGlobalMemMgr::
GetUsedSize(unsigned int segmentId) const
{
    SegmentMemMgr* segmentMgr = FindSegmentMemMgr(segmentId);
    if (segmentMgr != NULL) {
        return segmentMgr->GetUsedSize();
    }
    return 0;
}

void UTLGlobalMemMgr::
DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sDump of UTLGlobalMemMgr\n", Indent(indent));

    fprintf(fp, "%sDump of GlobalIdToGlobalRegionMap:\n", Indent(indent+1));
    {
        GlobalIdToGlobalRegionMap::const_iterator itr(_globalIdToGlobalRegionMap.begin()), etr(_globalIdToGlobalRegionMap.end());
        for ( ; itr != etr; ++itr) {
            fprintf(fp, "%sGlobalId %4d: ", Indent(indent+2), itr->first);
            GlobalMemRegion* globalRegion = itr->second;
            if (globalRegion != NULL) {
                globalRegion->DebugDump(fp, 0);
            }
        }
    }
    fprintf(fp, "%sEnd Dump of GlobalIdToGlobalRegionMap:\n", Indent(indent+1));

    fprintf(fp, "%sDump of SegmentIdToMgrMap:\n", Indent(indent+1));
    {
        SegmentIdToMgrMap::const_iterator itr(_segmentIdToMgrMap.begin()), etr(_segmentIdToMgrMap.end());
        for ( ; itr != etr; ++itr) {
            SegmentMemMgr* segmentMgr = itr->second;
            if (segmentMgr != NULL) {
                segmentMgr->DebugDump(fp, indent+2);
            }
        }
    }
    fprintf(fp, "%sEnd Dump of SegmentIdToMgrMap:\n", Indent(indent+1));

    fprintf(fp, "%sEnd dump of UTLGlobalMemMgr\n", Indent(indent));
}

void UTLGlobalMemMgr::GlobalMemRegion::
DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStartAddr 0x%08x (%010u), Length %010u", Indent(indent), _startAddr, _startAddr, _length);

    fprintf(fp, ", SegmentRegionIds:");
    for (int i = 0; i < _segmentRegionIds.size(); i++)
        fprintf(fp, " %2d", _segmentRegionIds[i]);

    fprintf(fp, ", SegmentIds:");
    for (int i = 0; i < _segmentIds.size(); i++)
        fprintf(fp, " %2d", _segmentIds[i]);

    fprintf(fp, "\n");
}

void UTLGlobalMemMgr::SegmentMemRegion::
DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sSegmentMemRegion: StartAddr = 0x%08x (%010u), Length = %010u, RegionId = %03d, IsFree = %s, IsHeap = %s\n",
            Indent(indent), 
            _startAddr, _startAddr, 
            _length,
            _regionId,
            _isFree ? "true " : "false", 
            _isHeap ? "true " : "false");
}

//------------------------------------------------------------------------------------------------
//                                      SegmentMemMgr class
//------------------------------------------------------------------------------------------------

UTLGlobalMemMgr::SegmentMemMgr::
SegmentMemMgr(unsigned int segmentId, unsigned int maxSize) : _segmentId(segmentId), _maxSize(maxSize), _usedSize(0), _nextRegionId(0)
{
    // put entire memory space on the free list and in the regionId map
    int regionId = _nextRegionId++;
    SegmentMemRegion* region = new SegmentMemRegion(0, maxSize, regionId, true, true);
    _addrToRegionMap[0] = region;
    _addrToFreeRegionMap[0] = region;
    _regionIdToRegionMap[regionId] = region;
}

UTLGlobalMemMgr::SegmentMemMgr::
~SegmentMemMgr()
{
    // only delete regions pointed to by _addrToRegionMap, not the same memory pointed to by _regionIdToRegionMap
    for (AddrToRegionMap::iterator iter = _addrToRegionMap.begin(); iter != _addrToRegionMap.end(); ++iter)
        delete iter->second;
}

// allocate a segment memory region
bool UTLGlobalMemMgr::SegmentMemMgr::
AllocateRegion(int globalRegionId, int regionId, unsigned int startAddr, unsigned int length, bool fromTop, int pmid)
{
    // FindSameFreeRegion() has already located a set of free regions across a group of segments that can
    // contain an allocation starting at the same "startAddr" and extending for "length".  The located "regionId"
    // for the current segment memory manager is passed into this function.  The purpose of this function is
    // to perform the actual allocation.
    //
    // Get the region descriptor from the regionId, then the region start address from the region descriptor.
    // Then find the region start address in the AddrToRegionMap, which is sorted by region starting address.
    // The AddrToRegionMap contains all memory regions, both those that are marked "free" and those that are not.
    // The regionId passed in will be for a previously located free region.  Mark it not free.  If the required
    // "length" is less than the free region size, split off smaller free regions before and/or after the
    // memory defined by "startAddr" and "length".
    unsigned int endAddr = (startAddr + length) - 1;
    RegionIdToRegionMap::iterator regionIter = _regionIdToRegionMap.find(regionId);
    if (regionIter != _regionIdToRegionMap.end()) {
        SegmentMemRegion* region = regionIter->second;
        if (region != NULL) {
            AddrToRegionMap::iterator addrIter = _addrToRegionMap.find(region->_startAddr);
            if (addrIter != _addrToRegionMap.end()) {
                unsigned int regionStartAddr = region->_startAddr;
                unsigned int regionEndAddr = (regionStartAddr + region->_length) - 1;
                if (startAddr >= regionStartAddr && endAddr <= regionEndAddr) {
                    bool isHeap = region->_isHeap;
                    if (isHeap) {
                        if (!fromTop) {
                            _usedSize += (startAddr - regionStartAddr) + length;
                        }
                        else {
                            _usedSize += region->_length - (startAddr - regionStartAddr);
                        }
                    }
                    // mark the free region "used" and set its start and length
                    region->_startAddr = startAddr;
                    region->_length = length;
                    region->_isFree = false;
                    // Remove the region from _addrToFreeRegionMap, as its no longer free
                    AddrToFreeRegionMap::iterator freeAddrIter = _addrToFreeRegionMap.find(regionStartAddr);
                    if (freeAddrIter != _addrToFreeRegionMap.end()) {
                        _addrToFreeRegionMap.erase(freeAddrIter);
                    }
                    region->_isHeap = false;
                    if (startAddr != regionStartAddr) {
                        _addrToRegionMap.erase(addrIter);
                        _addrToRegionMap[startAddr] = region;
                    }
                    // add the globalRegionId to RegionIdToGlobalRegionIdMap. It is an error if one already exists.
                    RegionIdToGlobalRegionIdMap::iterator regionIdItr = _regionIdToGlobalRegionIdMap.find(regionId);
                    if(regionIdItr == _regionIdToGlobalRegionIdMap.end())
                        _regionIdToGlobalRegionIdMap.insert(RegionIdToGlobalRegionIdMap::value_type(regionId, globalRegionId));
                    else {
                        std::stringstream msg;
                        msg << "UTLGlobalMemMgr::SegmentMemMgr::AllocateRegion: attempt to replace existing RegionIdToGlobalRegionIdMap entry "
                            << "(" << regionId << ", " << regionIdItr->second << ") with " 
                            << "(" << regionId << ", " << globalRegionId      << ")";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
                        return false;
                    }
                    // split off any lower address area as a new free region
                    if (startAddr > regionStartAddr) {
                        int newId = _nextRegionId++;
                        SegmentMemRegion* newRegion =
                            new SegmentMemRegion(regionStartAddr, startAddr - regionStartAddr, newId, true, fromTop && isHeap);
                        _regionIdToRegionMap[newId] = newRegion;
                        _addrToRegionMap[regionStartAddr] = newRegion;
                        _addrToFreeRegionMap[regionStartAddr] = newRegion;
                    }
                    // split off any higher address area as a new free region
                    if (endAddr < regionEndAddr) {
                        int newId = _nextRegionId++;
                        SegmentMemRegion* newRegion =
                            new SegmentMemRegion(endAddr + 1, regionEndAddr - endAddr, newId, true, !fromTop && isHeap);
                        _regionIdToRegionMap[newId] = newRegion;
                        _addrToRegionMap[endAddr + 1] = newRegion;
                        _addrToFreeRegionMap[endAddr + 1] = newRegion;
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

// return a region given the regionId
UTLGlobalMemMgr::SegmentMemRegion* UTLGlobalMemMgr::SegmentMemMgr::GetRegion(int regionId)
{
    SegmentMemRegion* region = NULL;
    RegionIdToRegionMap::iterator iter = _regionIdToRegionMap.find(regionId);
    if (iter != _regionIdToRegionMap.end()) {
       region = iter->second;
    }
    return region;
}

// deallocate a segment memory region
bool UTLGlobalMemMgr::SegmentMemMgr::
DeallocateRegion(int regionId)
{
    // Get the memory region descriptor from the regionId and mark the region free.  Then attempt to merge
    // the new free region with those immediately adjacent to it, either before or after.  When AddrToRegionMap
    // is iterated, entries appear sorted by region start address so the adjacent regions are at the previous and
    // next iterator positions.
    bool deletedNextRegion = false;
    RegionIdToRegionMap::iterator iter = _regionIdToRegionMap.find(regionId);
    if (iter != _regionIdToRegionMap.end()) {
        SegmentMemRegion* region = iter->second;
        if (region != NULL) {
            region->_isFree = true;
            _addrToFreeRegionMap[region->_startAddr] = region; // Add the region to _addrToFreeRegionMap, as its free
            region->_isHeap = false;

            // remove the globalRegionId from RegionIdToGlobalRegionIdMap
            RegionIdToGlobalRegionIdMap::iterator regionIdItr = _regionIdToGlobalRegionIdMap.find(regionId);
            if(regionIdItr != _regionIdToGlobalRegionIdMap.end())
                _regionIdToGlobalRegionIdMap.erase(regionIdItr);

            // Merge with adjacent higher free region, if possible.
            AddrToRegionMap::iterator addrIter = _addrToRegionMap.find(region->_startAddr);
            if (addrIter != _addrToRegionMap.end()) {
                AddrToRegionMap::iterator addrIter2 = addrIter;
                if (++addrIter2 != _addrToRegionMap.end()) {
                    SegmentMemRegion* next = addrIter2->second;
                    if (next != NULL) {
                        if (next->_isFree) {
                            deletedNextRegion = true;
                            if (next->_isHeap) {
                                _usedSize -= region->_length;    // merging with heap; only time usedSize is reduced
                            }
                            region->_length += next->_length;
                            region->_isHeap |= next->_isHeap;
                            RegionIdToRegionMap::iterator nextIter = _regionIdToRegionMap.find(next->_regionId);
                            if (nextIter != _regionIdToRegionMap.end()) {
                                _regionIdToRegionMap.erase(nextIter);
                            }
                            // Remove it from _addrToFreeRegionMap, as its no longer available
                            AddrToFreeRegionMap::iterator freeAddrIter = _addrToFreeRegionMap.find(next->_startAddr);
                            if (freeAddrIter != _addrToFreeRegionMap.end()) {
                                _addrToFreeRegionMap.erase(freeAddrIter);
                            }
                            delete next;
                            _addrToRegionMap.erase(addrIter2);
                        }
                    }
                }
            }
        }
    }

    // we have to reacquire the iterator position if we deleted an item from the container
    if (deletedNextRegion) {
        iter = _regionIdToRegionMap.find(regionId);
    }

    // Merge with adjacent lower free region, if possible.
    if (iter != _regionIdToRegionMap.end()) {
        SegmentMemRegion* region = iter->second;
        if (region != NULL) {

            AddrToRegionMap::iterator addrIter = _addrToRegionMap.find(region->_startAddr);
            if (addrIter != _addrToRegionMap.end()) {
                AddrToRegionMap::iterator addrIter2 = addrIter;
                if (addrIter != _addrToRegionMap.begin()) {
                    addrIter2 = addrIter;
                    SegmentMemRegion* prev = (--addrIter2)->second;
                    if (prev != NULL) {
                        if (prev->_isFree) {
                            if (region->_isHeap) {
                                _usedSize -= prev->_length;     // merging with heap; only time usedSize is reduced
                            }
                            else if (prev->_isHeap) {
                                _usedSize -= region->_length;   // merging with heap; only time usedSize is reduced
                            }
                            prev->_length += region->_length;
                            prev->_isHeap |= region->_isHeap;
                            _regionIdToRegionMap.erase(iter);
                            // Remove it from _addrToFreeRegionMap, as its no longer available
                            AddrToFreeRegionMap::iterator freeAddrIter = _addrToFreeRegionMap.find(region->_startAddr);
                            if (freeAddrIter != _addrToFreeRegionMap.end()) {
                                _addrToFreeRegionMap.erase(freeAddrIter);
                            }
                            delete region;
                            _addrToRegionMap.erase(addrIter);
                        }
                    }
                }
            }
        }
    }
    return true;
}

// Search the region list for the n-th (instance) free region with at least length in size when the region
// start address is adjusted to fall on a modulo-N boundary.  Returns a pointer to the found region, or NULL
// if nothing is found.  Also returns the modulo-adjusted start address for the found region, which is not
// necessarily the region start address.
UTLGlobalMemMgr::SegmentMemRegion* UTLGlobalMemMgr::SegmentMemMgr::
FindFreeRegionInstance(unsigned int length, int modulo, bool fromTop, int instance, unsigned int& startAddr) const
{
    // double startTime = getTime();
    if (modulo < 1) modulo = 1;

    int cnt = 0;
    if (!fromTop) {
        // Search the regions (map iterator orders them by increasing address) for one that can contain the
        // requested "length".
        for (AddrToFreeRegionMap::const_iterator iter = _addrToFreeRegionMap.begin(); iter != _addrToFreeRegionMap.end(); ++iter) {
            SegmentMemRegion* region = iter->second;
            if (region != NULL) {
                if (region->_isFree) {
                    // if start address is not on a modulo-N boundary, round it up to the next modulo-N boundary location
                    startAddr = ((region->_startAddr + modulo - 1) / modulo) * modulo;
                    unsigned int totalLength = length + (startAddr - region->_startAddr);

                    if (totalLength <= region->_length) {
                        // region can hold size and modulo offset, but is it the n-th such region that can hold it?
                        if (cnt == instance) {
                            // printf("SegmentMemMgr::FindFreeRegionInstance(): elapsed time = %gus\n", (getTime() - startTime) * 1e6);
                            return region;
                        }
                        if (++cnt > instance) {
                            return NULL;
                        }
                    }
                }
            }
        }
    }
    else {
        // Search the regions (map reverse iterator orders them by decreasing address) for one that can contain the
        // requested "length".
        for (AddrToFreeRegionMap::const_reverse_iterator iter = _addrToFreeRegionMap.rbegin(); iter != _addrToFreeRegionMap.rend(); ++iter) {
            SegmentMemRegion* region = iter->second;
            if (region != NULL) {
                if (region->_isFree) {
                    // if start address is not on a modulo-N boundary, round it up to the next modulo-N boundary location
                    startAddr = ((region->_startAddr + modulo - 1) / modulo) * modulo;
                    unsigned int totalLength = length + (startAddr - region->_startAddr);

                    if (totalLength <= region->_length) {
                        // region can hold size and modulo offset, but is it the n-th such region that can hold it?
                        if (cnt == instance) {
                            // align start address to place allocation at top of available region
                            unsigned int offset = ((region->_length - totalLength) / modulo) * modulo;
                            startAddr += offset;
                            // printf("SegmentMemMgr::FindFreeRegionInstance(): elapsed time = %gus\n", (getTime() - startTime) * 1e6);
                            return region;
                        }
                        if (++cnt > instance) {
                            return NULL;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

// Search the region list for a free region that can contain the area defined by startAddr and length.
// Returns a pointer to the found region, or NULL if nothing is found.
UTLGlobalMemMgr::SegmentMemRegion* UTLGlobalMemMgr::SegmentMemMgr::
FindFreeRegion(unsigned int startAddr, unsigned int length) const
{
    unsigned int endAddr = (startAddr + length) - 1;
    // Search the regions (map iterator orders them by increasing address) for one that contains the
    // requested "startAddr".  The std::map upper_bound() function performs a non-linear search
    // (for better performance) for a map entry where the map key is greater than the upper_bound()
    // parameter.  The found iterator position is then backed up to to region which must contain
    // the desired startAddr.
    AddrToFreeRegionMap::const_iterator iter = _addrToFreeRegionMap.upper_bound(startAddr);
    if (iter != _addrToFreeRegionMap.begin()) {
        --iter;
    }
    SegmentMemRegion* region = iter->second;
    if (region != NULL) {
        if (region->_isFree) {
            unsigned int regionEndAddr = region->_startAddr + region->_length - 1;
            if (startAddr >= region->_startAddr && endAddr <= regionEndAddr) {
                // found free region that can contain the requested location/size
                return region;
            }
        }
    }
    return NULL;
}

// Return the globalRegionId that contains the given addr.  Also returns the offset of the addr
// from the beginning of the region.  Returns -1 if unsuccessful.
int UTLGlobalMemMgr::SegmentMemMgr::
FindRegionId(unsigned int addr, unsigned int& offset) const
{
    // Search the regions (map iterator orders them by increasing address) for one that contains the
    // requested "addr".  The std::map upper_bound() function performs a non-linear search (for better performance)
    // for a map entry where the map key is greater than the upper_bound() parameter.  The found iterator position
    // is then backed up to the region which must contain the desired address.
    AddrToRegionMap::const_iterator iter = _addrToRegionMap.upper_bound(addr);
    if (iter != _addrToRegionMap.begin()) {
        --iter;
    }
    SegmentMemRegion* segmentMemRegion = iter->second;
    if(segmentMemRegion != NULL) {
        unsigned int regionStartAddr = segmentMemRegion->_startAddr;
        unsigned int regionEndAddr = (segmentMemRegion->_startAddr + segmentMemRegion->_length) - 1;
        if (addr >= regionStartAddr && addr <= regionEndAddr) {
            offset = addr - regionStartAddr;
            RegionIdToGlobalRegionIdMap::const_iterator globalIdItr = _regionIdToGlobalRegionIdMap.find(segmentMemRegion->_regionId);
            if(globalIdItr != _regionIdToGlobalRegionIdMap.end())
               return globalIdItr->second;
        }
    }
    offset = 0;
    return -1;
}

// Return total available free space
unsigned int UTLGlobalMemMgr::SegmentMemMgr::
GetFreeSize() const
{
    // Walk the regions and sum the size of those that are marked free.
    unsigned int freeSize = 0;
    for (AddrToFreeRegionMap::const_iterator iter = _addrToFreeRegionMap.begin(); iter != _addrToFreeRegionMap.end(); ++iter) {
        SegmentMemRegion* region = iter->second;
        if (region != NULL && region->_isFree) {
            freeSize += region->_length;
        }
    }
    return freeSize;
}

// Return largest available free space
unsigned int UTLGlobalMemMgr::SegmentMemMgr::
GetLargestFreeSize() const
{
    // Walk the regions and return the largest size of free block.
    unsigned int largestFreeSize = 0;
    for (AddrToFreeRegionMap::const_iterator iter = _addrToFreeRegionMap.begin(); iter != _addrToFreeRegionMap.end(); ++iter) {
        SegmentMemRegion* region = iter->second;
        if ((region != NULL) && (region->_isFree) && (largestFreeSize < region->_length)) {
            largestFreeSize = region->_length;
        }
    }
    return largestFreeSize;
}

void UTLGlobalMemMgr::SegmentMemMgr::
DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sDump of SegmentMemMgr\n", Indent(indent));
    fprintf(fp, "%sSegmentId:    %u\n", Indent(indent+1), _segmentId);
    fprintf(fp, "%sMaxSize:      %u\n", Indent(indent+1), _maxSize);
    fprintf(fp, "%sUsedSize:     %u\n", Indent(indent+1), _usedSize);
    fprintf(fp, "%sNextRegionId: %d\n", Indent(indent+1), _nextRegionId);

    fprintf(fp, "%sDump of RegionIdToRegionMap:\n", Indent(indent+1));
    for (RegionIdToRegionMap::const_iterator iter = _regionIdToRegionMap.begin(); iter != _regionIdToRegionMap.end(); ++iter){
        fprintf(fp, "%sRegionId %03d: ", Indent(indent+2), iter->first);
        SegmentMemRegion* region = iter->second;
        if (region != NULL) {
            region->DebugDump(fp, 0);
        }
    }
    fprintf(fp, "%sEnd Dump of RegionIdToRegionMap:\n", Indent(indent+1));

    fprintf(fp, "%sDump of AddrToRegionMap:\n", Indent(indent+1));
    for (AddrToRegionMap::const_iterator iter = _addrToRegionMap.begin(); iter != _addrToRegionMap.end(); ++iter){
        fprintf(fp, "%sAddr 0x%08x (%010u): ", Indent(indent+2), iter->first, iter->first);
        SegmentMemRegion* region = iter->second;
        if (region != NULL) {
            region->DebugDump(fp, 0);
        }
    }
    fprintf(fp, "%sEnd Dump of AddrToRegionMap:\n", Indent(indent+1));

    fprintf(fp, "%sDump of AddrToFreeRegionMap:\n", Indent(indent+1));
    for (AddrToFreeRegionMap::const_iterator iter = _addrToFreeRegionMap.begin(); iter != _addrToFreeRegionMap.end(); ++iter){
        fprintf(fp, "%sAddr 0x%08x (%010u): ", Indent(indent+2), iter->first, iter->first);
        SegmentMemRegion* region = iter->second;
        if (region != NULL) {
            region->DebugDump(fp, 0);
        }
    }
    fprintf(fp, "%sEnd Dump of AddrToFreeRegionMap:\n", Indent(indent+1));

    fprintf(fp, "%sDump of RegionIdToGlobalRegionIdMap:\n", Indent(indent+1));
    for (RegionIdToGlobalRegionIdMap::const_iterator iter = _regionIdToGlobalRegionIdMap.begin(); iter != _regionIdToGlobalRegionIdMap.end(); ++iter){
        fprintf(fp, "%s(%03d, %03d)\n", Indent(indent+2), iter->first, iter->second);
    }
    fprintf(fp, "%sEnd Dump of RegionIdToGlobalRegionIdMap:\n", Indent(indent+1));

    fprintf(fp, "%sEnd dump of SegmentMemMgr\n", Indent(indent));
}

// -------------------------------------------------------------------------------------------
//                                 UTLMTDPatAllocator Class
// -------------------------------------------------------------------------------------------

UTLMTDPatAllocator::
UTLMTDPatAllocator() :
		   _isSim(false), 
		   errBuf(NULL), 
		   _globalMemMgr(NULL),
		   _segmentsPerBoard(1),
		   _memKeysRequired(0),
		   _keyDenominationSize(0),
		   _vecLicenseName()		   
{
    _globalMemMgr = new UTLGlobalMemMgr();
}



UTLMTDPatAllocator::
UTLMTDPatAllocator(std::string keyName, unsigned int vecKeySize) :
		   _isSim(false), 
		   errBuf(NULL), 
		   _globalMemMgr(NULL),
		   _segmentsPerBoard(1),
		   _memKeysRequired(0),
		   _keyDenominationSize(vecKeySize),
		   _vecLicenseName(keyName)		   
{
    _globalMemMgr = new UTLGlobalMemMgr();
}

UTLMTDPatAllocator::
~UTLMTDPatAllocator()
{
    delete _globalMemMgr;
}

// Allocate a memory region that's located in the same place across a group of hardware
// segments (boards) given a vector of segmentIds, a required size, a pattern id (pid) to be used later
// as a handle, any modulo alignment required for a start address, and whether the allocation is
// to be performed upward from the bottom of memory (lowest address) or downward from the top of
// memory (highest address).  A mix of both upward and downward allocation can be performed, with the
// allocation request failing if there is no room between the two reserved areas for another
// memory region of the requested size.
//
// For D96 instruments parallel memory is allocated from the bottom and scan memory from the top.
// This is not a requirement for instruments with Segment Order Tables.  However, to avoid memory
// fragmentation when using multi-time-domain patterns (including data ratio patterns), it is
// recommended that non-MTD patterns be allocated from the bottom of memory and MTD patterns
// be allocated from the top of memory.  This will keep non-MTD patterns tightly packed for best
// use of available memory.
//
// The optional pmid allows for pattern region allocation within a previously reserved pattern
// block which will contain contiguous patterns as required by D96, but not GX or MP instruments.
//
// Note: to build segmentId vector from a pin list
//
//    void GetSegmentIds(const PinML& Pins, int hwType, std::vector<unsigned int>& segmentIds)
//    {
//        segmentIds.clear();
//    
//        utl_IPinML iPins = UTL_GetInternalPinML(pins);
//        iPins.SetFilter(utl_HWAttr(hwType));
//        for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
//            unsigned int segmentId = (*pinItr).GetTesterBusResourceItem().getRegisterBus().getUid();
//            bool found = false;
//            int size = segmentIds.size();
//            for (int i = 0; i < size; i++) {
//                if (segmentId == segmentIds[i]) {
//                    found = true;
//                    break;
//                }
//            }
//            if (!found) {
//                segmentIds.push_back(segmentId);
//            }
//        }
//    }
// 
bool UTLMTDPatAllocator::
AllocPattern(const std::vector<unsigned int>& segmentIds, unsigned int size, int pid, int modulo, bool fromTop, int pmid)
{
    errBuf = NULL;
    int numSegs = segmentIds.size();
    if (numSegs < 1) {
        errBuf = "requested set of board/segment Ids is empty, so no allocation is possible";
        return false;
    }
    if (_globalMemMgr->AllocateRegion(pid, segmentIds, size, modulo, fromTop, pmid) == true) {
	return true;
    }
    // Insufficient memory, return false and let the caller report an error.
    errBuf = "insufficient memory";
    return false;
}

// deallocate a previously allocated memory region for a pattern id (pid)
bool UTLMTDPatAllocator::
DeallocPattern(int pid)
{
    return _globalMemMgr->DeallocateRegion(pid);
}

// Get location and length for a specified pattern id (pid).  Also returns the segmentIds supplied
// when the pattern region was allocated.
bool UTLMTDPatAllocator::
GetPatternInfo(int pid, unsigned int &location, unsigned int &length, std::vector<unsigned int>& segmentIds) const
{
    return _globalMemMgr->GetRegionInfo(pid, location, length, segmentIds);
}

// Find a pattern id for a given physical location in a given hardware segment.
// Also returns the address offset into the pattern region containing the given location.
// In an MTD application, the same location address may be contained within different
// regions on different hardware segments, so the segmentId differentiates between them.
int UTLMTDPatAllocator::
FindPid(unsigned int segmentId, unsigned int location, unsigned int &offset) const
{
    return _globalMemMgr->FindRegionId(segmentId, location, offset);
}

// get overall size of pattern memory for a given segment
unsigned int UTLMTDPatAllocator::
GetSize(unsigned int segmentId) const
{
    return _globalMemMgr->GetSize(segmentId);
}

// get total number of free vectors for a given segment
unsigned int UTLMTDPatAllocator::
GetFreeSize(unsigned int segmentId) const
{
    return _globalMemMgr->GetFreeSize(segmentId);
}

// get largest of free vectors for a given segment
unsigned int UTLMTDPatAllocator::
GetLargestFreeSize(unsigned int segmentId) const
{
    return _globalMemMgr->GetLargestFreeSize(segmentId);
}

// returns the largest free block across the segmentIds passed in. This is a block
// which has the same startAddr and length on all the segments contained in the
// segmentIds list.
unsigned int UTLMTDPatAllocator::
GetLargestFreeBlock(std::vector<unsigned int> segmentIds, int modulo, bool fromTop)
{
    return _globalMemMgr->GetLargestFreeBlock(segmentIds, modulo, fromTop);
}

// Return total used space, including free regions, but not the heap
unsigned int UTLMTDPatAllocator::
GetUsedSize(unsigned int segmentId) const
{
    return _globalMemMgr->GetUsedSize(segmentId);
}

/// Convert allocated size to vectors (default: return value = size)
unsigned int UTLMTDPatAllocator::
ConvertAllocatedSizeToVectors(unsigned int size) const
{
    return size;
}


void UTLMTDPatAllocator::
DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of UTLMTDPatAllocator::DebugDump()\n", Indent(indent));
    _globalMemMgr->DebugDump(fp, indent+1);
    fprintf(fp, "%s_segmentIdToBoardId.size(): %zd\n", Indent(indent+1), _segmentIdToBoardId.size());
    for (auto itr(_segmentIdToBoardId.begin()), etr(_segmentIdToBoardId.end()); itr != etr; ++itr) {
        fprintf(fp, "%s[%4d] = %d\n", Indent(indent+2), itr->first, itr->second);
    }
    fprintf(fp, "%s_segmentIdToPhysSize.size(): %zd\n", Indent(indent+1), _segmentIdToPhysSize.size());
    for (auto itr(_segmentIdToPhysSize.begin()), etr(_segmentIdToPhysSize.end()); itr != etr; ++itr) {
        fprintf(fp, "%s[%4d] = %d\n", Indent(indent+2), itr->first, itr->second);
    }
    fprintf(fp, "%s_lastBoardKeyIdx.size(): %zd\n", Indent(indent+1), _lastBoardKeyIdx.size());
    for (auto itr(_lastBoardKeyIdx.begin()), etr(_lastBoardKeyIdx.end()); itr != etr; ++itr) {
        fprintf(fp, "%s[%4d] = %d\n", Indent(indent+2), itr->first, itr->second);
    }
    fprintf(fp, "%s_isSim: %s\n", Indent(indent+1), (_isSim ? "true" : "false"));
    fprintf(fp, "%s_segmentsPerBoard: %d\n", Indent(indent+1), _segmentsPerBoard);
    fprintf(fp, "%s_memKeysRequired: %d\n", Indent(indent+1), _memKeysRequired);
    fprintf(fp, "%sEnd of UTLMTDPatAllocator::DebugDump()\n", Indent(indent));
}


int UTLMTDPatAllocator::
GetNumVecKeysRequired()
{       

    UTLGlobalMemMgr::SegmentIdToMgrMap& segidToMgrMap = _globalMemMgr->GetSegmentIdToMgrMap();
    UTLGlobalMemMgr::SegmentIdToMgrMap::const_iterator itr(segidToMgrMap.begin()), etr(segidToMgrMap.end());
    int numKeysRequired = 0;
    for ( ; itr != etr; ++itr) {
	UTLGlobalMemMgr::SegmentMemMgr* segmentMgr = itr->second;
	if (segmentMgr != NULL) {
	    unsigned int usedSize = segmentMgr->GetUsedSize();
            unsigned int numVecs = ConvertAllocatedSizeToVectors(usedSize);
            int numKeysSeg = (numVecs > 1<<23) ? (((numVecs -1)/_keyDenominationSize) +1) : 0;
            int numKeysRequiredSeg = (numKeysSeg <= 64) ? keyLookup[numKeysSeg] : 128;
            numKeysRequired += numKeysRequiredSeg;
	}
    }
    return numKeysRequired;
}

// Configure licensing with hardware-specific info for a given board type driver.  Also loads licensed
// number of boards per memory size from the license data file.  Must be called before requesting
// a memory allocation.  The segmentIds must contain the full set of segmentIds managed by the
// type driver.  The boardIds are those for a segmentId at the same std::vector location.  Similarly,
// the physSizes are those for the corresponding segments at the same std::vector location.
bool UTLMTDPatAllocator::
ConfigureLicensing(bool isSim, const std::vector<unsigned int>& segmentIds,
                   const std::vector<unsigned int>& boardIdPerSegment, const std::vector<unsigned int>& physSizePerSegment, int nSegsPerBoard)
{

    // Build lookup maps based on segmentIds
    _isSim = isSim;

    // create segment memory managers and set the maximum physical memory (not the licensed memory)
    _globalMemMgr->CreateSegmentMgrs(segmentIds, physSizePerSegment);

    return true;
}



bool UTLMTDPatAllocator::
CheckLicenseUsage()
{
    bool status = true;

    if (licenseCheckEnable())
    {
	UTLGlobalMemMgr::SegmentIdToMgrMap& segidToMgrMap = _globalMemMgr->GetSegmentIdToMgrMap();
        UTLGlobalMemMgr::SegmentIdToMgrMap::const_iterator itr(segidToMgrMap.begin()), etr(segidToMgrMap.end());
	int numKeysRequired = GetNumVecKeysRequired();
	if (numKeysRequired < _memKeysRequired)
	    // already have checked out the required number of licenses
	    return status;
	
	status = UTLRuntimeSupport::TestAndCheckoutLicense(_vecLicenseName, numKeysRequired);
	if (status == true && (numKeysRequired > _memKeysRequired))
	    _memKeysRequired = numKeysRequired;

	if (status == false) {
	    std::map<unsigned int, int> segsUsedPerSize;
	    for ( ; itr != etr; ++itr) {
		UTLGlobalMemMgr::SegmentMemMgr* segmentMgr = itr->second;
		if (segmentMgr != NULL) {
		    unsigned int usedSize = segmentMgr->GetUsedSize();
                    unsigned int numVecs = ConvertAllocatedSizeToVectors(usedSize);
		    unsigned int segmentSize = ((numVecs-1) / (1 << 20)) +1;
		    if (segsUsedPerSize.find(segmentSize) != segsUsedPerSize.end()) {
			segsUsedPerSize[segmentSize] += 1;
		    }
		    else
			segsUsedPerSize[segmentSize] = 1;
		    
		}
	    }

            ostringstream msg;
            msg << "Vector memory License violation: unable to checkout " << numKeysRequired << " " << _vecLicenseName << " license keys. \n";
	    
	    std::map<unsigned int, int>::iterator segsUsedSizeItr;
	    for (segsUsedSizeItr = segsUsedPerSize.begin(); segsUsedSizeItr != segsUsedPerSize.end(); segsUsedSizeItr++) {
		int numSegments = segsUsedSizeItr->second;
		unsigned int segmentSize = segsUsedSizeItr->first;
		unsigned int keyDenom = (_keyDenominationSize / (1<<20));
		int numDenominationKeys = (segmentSize >= 8) ? (((segmentSize -1)/keyDenom) +1) : 0;
		if (numDenominationKeys > 0) {
                    int numKeys = (numDenominationKeys <= 64) ? keyLookup[numDenominationKeys] : 128;
		    msg << " " << numSegments << " board segments required " << segmentSize << "M vectors ( " << numSegments*numKeys << " " << _vecLicenseName << " keys) \n";
                }
	    }
            UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, msg.str().c_str());
	    status = false;
	}
    }
    return status;
}

// ----------------------------------------------------------------------------------
//                   Future APIs if required for D96 support
// ----------------------------------------------------------------------------------

// allocate space for an array of patterns in a contiguous block (pmid)
bool UTLMTDPatAllocator::
AllocPatternBlock(const std::vector<unsigned int>& segmentIds, unsigned int size, int pmid, int modulo, bool fromTop)
{
    // TODO:
    return true;
}

// deallocate a previously allocated array of patterns (pmid)
bool UTLMTDPatAllocator::
DeallocPatternBlock(int pmid)
{
    // TODO:
    return true;
}

// get information from specified pattern array id (pmid)
bool UTLMTDPatAllocator::
GetPatternBlockInfo(int pmid, unsigned int &location, unsigned int &length, std::vector<unsigned int>& segmentIds) const
{
    // TODO:
    location = 0;
    length = 0;
    segmentIds.clear();
    return true;
}

bool UTLMTDPatAllocator::
licenseCheckEnable()
{
    return false;
}

const char * UTLMTDPatAllocator::
GetErrorString() const
{
    return errBuf;
}

// -----------------------------------------------------------------------------
bool UTLBurstExecSupport::HasJSRIUsage() const
{
    UTL_PatternBurstExec *gen_exec = UTL_BurstManager::instance() -> GetBurstExec(GetID());
    if (gen_exec != NULL)
        return gen_exec -> HasJSRIUsage();
    return false;
}

// -----------------------------------------------------------------------------
void UTLBurstExecSupport::SetJSRIAddressAndLabelId(const UTL::StringM& labelM, const UTL::IntM &labelIdM)
{
    UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
    if (bman != NULL)
        return bman->SetJSRIAddressAndLabelId(labelM, labelIdM);

    EV_String errorStr;
    errorStr.sprintf ("Attempt to set active JSRI address \"%s\" without a valid PatternSetup activated.", 
                      (const char *)(labelM[*(ActiveSites.Begin())]));
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
}

// -----------------------------------------------------------------------------
UTL::StringM UTLBurstExecSupport::GetJSRIAddress()
{
    UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
    if (bman != NULL)
        return bman->GetJSRIAddress();

    EV_String errorStr;
    errorStr.sprintf ("Attempt to get active JSRI address without a valid PatternSetup activated.");
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
    return StringM();
}

// -----------------------------------------------------------------------------
bool UTLBurstExecSupport::IsSingleValueJSRI()
{
    UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
    if (bman != NULL)
        return bman->IsSingleValueJSRI();

    EV_String errorStr;
    errorStr.sprintf ("Attempt to get active JSRI single value without a valid PatternSetup activated.");
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
    return true;
}

// -----------------------------------------------------------------------------
UTL::StringS UTLBurstExecSupport::GetJSRILabel()
{
    UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
    if (bman != NULL)
        return bman->GetJSRILabel();

    EV_String errorStr;
    errorStr.sprintf ("Attempt to get active JSRI label without a valid PatternSetup activated.");
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
    return StringS();
}

// -----------------------------------------------------------------------------
UTL::StringS UTLBurstExecSupport::GetJSRILabel(UTL::SITE site)
{
    UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
    if (bman != NULL)
        return bman->GetJSRILabel(site);

    EV_String errorStr;
    errorStr.sprintf ("Attempt to get active JSRI label without a valid PatternSetup activated.");
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
    return StringS();
}

// -----------------------------------------------------------------------------
UTL::IntS UTLBurstExecSupport::GetJSRILabelId()
{
    UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
    if (bman != NULL)
        return bman->GetJSRILabelId();

    EV_String errorStr;
    errorStr.sprintf ("Attempt to get active JSRI label ID without a valid PatternSetup activated.");
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
    return IntS();
}

// -----------------------------------------------------------------------------
UTL::IntS UTLBurstExecSupport::GetJSRILabelId(UTL::SITE site)
{
    UTL_PSBurstManager *bman = UTL_BurstManager::instance() -> GetActivePatSetup();
    if (bman != NULL)
        return bman->GetJSRILabelId(site);

    EV_String errorStr;
    errorStr.sprintf ("Attempt to get active JSRI label ID without a valid PatternSetup activated.");
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString ());
    return IntS();
}

// -----------------------------------------------------------------------------
void UTLBurstExecSupport::ValidateConnectedSyncRef(const UTL::StringS &Name, int task, unsigned int &burstId)
{
    if((task >= 0) && (burstId != UTLBaseWrapper::InvalidID)) {
        int connectedLoaderId(UTLRuntimeSupport::GetConnectedSyncRefLoaderId());
        if(connectedLoaderId != -1) { // -1 means that pattern based sync refs are not connected
            UTLBurstExecSupport exec_obj(burstId);
            UTLBurstLoaderSupport loader(exec_obj.GetLoader());
            if(loader.Valid()) {
                int loaderId(loader.GetID());
                if(loaderId != connectedLoaderId) {
                    UTLBurstLoaderSupport connectedLoader(connectedLoaderId);
                    char buff[1024];
                    sprintf(buff, "Failed to execute burst \"%s\". Detected active sync reference connections from burst \"%s\". Use DIGITAL.DisconnectSyncRefs() to disconnect previous sync references before executing new burst.",
                                    (const char *)Name, (const char *)connectedLoader.GetFullName());
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
                    burstId = UTLBaseWrapper::InvalidID; // prevent further action by caller
                }
            }
        }
    }
}

// -----------------------------------------------------------------------------
void UTLBurstExecSupport::ValidateAndActivateStartedDspControlRefs(unsigned int &burstId, UTL_ReferenceType type)
{
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER *sendMgr = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance();
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *captureMgr = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();

    // if no started DSP control of this type, return;
    if (type == UTL_PAT_REF_RegSend) {
        if (!sendMgr->HasStartedRegSend()) {
            sendMgr->ClearActiveRegSend();
            return;
        }
    }
    else if (type == UTL_PAT_REF_DSPSend) {
        if (!sendMgr->HasStartedDSPSend()) {
            sendMgr->ClearActiveDSPSends();
            return;
        }
    }
    else if (type == UTL_PAT_REF_Capture) {
        if (!captureMgr->HasStartedDigitalCapture()) {
            captureMgr->ClearActiveDigitalCaptures();
            return;
        }
    }

    // make sure the started reference names can be found in the pattern burst to be executed.
    // We already know that the reference names are in the domain, now we check that they are in the burst.
    if (burstId != UTLBaseWrapper::InvalidID) {
        UTLBurstExecSupport exec_obj(burstId);
        UTLBurstLoaderSupport loader(exec_obj.GetLoader());
        if (loader.Valid()) {
            const std::vector<StringS> &loaderDSPControlRefNames = loader.GetDSPControlRefNames(type);

            if (type == UTL_PAT_REF_RegSend) {
                if(!sendMgr->ValidateAndActivateStartedRegSend(loaderDSPControlRefNames)) {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP, "Can not find all the started register send(s) references in the pattern burst.", NO_SITES, exec_obj.GetName(), __FILE__, __LINE__);
                }
            }
            else if (type == UTL_PAT_REF_DSPSend) {
                if (!sendMgr->ValidateAndActivateStartedDSPSends(loaderDSPControlRefNames)) {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP, "Can not find all the started DSP send(s) references in the pattern burst.", NO_SITES, exec_obj.GetName(), __FILE__, __LINE__);
                }
            }
            else if (type == UTL_PAT_REF_Capture) {
                if (!captureMgr->ValidateAndActivateStartedCaptures(loaderDSPControlRefNames)) {
                    UTL_ReportError(UTL_ERR_INVALID_SETUP, "Can not find all the started DSP capture(s) references in the pattern burst.", NO_SITES, exec_obj.GetName(), __FILE__, __LINE__);
                }
            }
        }
    }
}

// -----------------------------------------------------------------------------
unsigned int UTLBurstExecSupport::CalculateBurst(const UTL::StringS &Name, const UTL::StringS &MethodName, int task, bool enable_dlog)
{
    IntS name_length = Name.Length ();
    unsigned int burstId = ((task >= 0) && UTL_PROPERTY_MANAGER::GetProgramRunning()) ? UTLBurstExecSupport::ActivateBurst(Name, MethodName, task, enable_dlog) : UTLBurstExecSupport::ValidateBurst(Name, MethodName);
    UTLBurstExecSupport::ValidateConnectedSyncRef(Name, task, burstId);
    if (task >=0 && UTL_PROPERTY_MANAGER::GetProgramRunning()) {
        UTLBurstExecSupport::ValidateAndActivateStartedDspControlRefs(burstId, UTL_PAT_REF_RegSend);
        UTLBurstExecSupport::ValidateAndActivateStartedDspControlRefs(burstId, UTL_PAT_REF_DSPSend);
        UTLBurstExecSupport::ValidateAndActivateStartedDspControlRefs(burstId, UTL_PAT_REF_Capture);
    }
    return burstId;
} // CalculateBurst ()

// -----------------------------------------------------------------------------
unsigned int UTLBurstExecSupport::CalculateBurst(const UTL::StringS &Name, const UTL::StringS &MethodName, int task, bool enable_dlog, const UTL::DigitalBurstModes& Modes)
{
    IntS name_length = Name.Length ();
    unsigned int ignore_count = (Modes.IgnoreCount.Valid()) ? (((int)Modes.IgnoreCount > 0) ? (int)Modes.IgnoreCount : 0) : 0;
    DIGITAL_COLLECT_MODE dlog_mode = (Modes.CollectMode.Valid()) ? (DIGITAL_COLLECT_MODE)Modes.CollectMode : DIGITAL_COLLECT_PATTERN;
    int dlog_size = (Modes.CollectSize.Valid()) ? (int)Modes.CollectSize : 0;
    unsigned int burstId = ((task >= 0) && UTL_PROPERTY_MANAGER::GetProgramRunning()) ? UTLBurstExecSupport::ActivateBurst(Name, MethodName, task, enable_dlog, ignore_count, dlog_mode, dlog_size) : UTLBurstExecSupport::ValidateBurst(Name, MethodName);
    UTLBurstExecSupport::ValidateConnectedSyncRef(Name, task, burstId);
    if (task >=0 && UTL_PROPERTY_MANAGER::GetProgramRunning()) {
        UTLBurstExecSupport::ValidateAndActivateStartedDspControlRefs(burstId, UTL_PAT_REF_RegSend);
        UTLBurstExecSupport::ValidateAndActivateStartedDspControlRefs(burstId, UTL_PAT_REF_DSPSend);
        UTLBurstExecSupport::ValidateAndActivateStartedDspControlRefs(burstId, UTL_PAT_REF_Capture);
    }
    return burstId;
} // CalculateBurst ()

