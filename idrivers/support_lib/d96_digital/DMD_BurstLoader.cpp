// ***************************************************************************** 
// DMD_BurstLoader.cpp
// PatternBurst pattern load executive and pattern allocator
// ***************************************************************************** 

#include <DMD_BurstLoader.h>
#include <DMD_PatternExec.h>
#include <Profiler/Region_Timer.hxx>

#define DP16M_FLAG  1
#define DP32M_FLAG  2
#define DP64M_FLAG  4
#define DP128M_FLAG  8
#define SCAN_PAT_FLAG   0x08000000
#define DSM_PAT_FLAG    0x04000000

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

    // ***************************************************************************** 
    // The DMD_PatLoadInfo class is used to store allocation information for the 
    // patterns in support of incremental changes. The class stores information that 
    // indicates the last set of decisions made for allocation making it simple for 
    // the next BurstLoader to determine what changed.
    struct DMD_PLInfo {
    public:
        DMD_PLInfo() : PatID(0), VMCLoc(0), VMCLen(0), ScanLoc(0), ScanLen(0)
        {
        }
        DMD_PLInfo(const DMD_PLInfo &ot) :  PatID(ot.PatID), VMCLoc(ot.VMCLoc), VMCLen(ot.VMCLen), 
                                            ScanLoc(ot.ScanLoc), ScanLen(ot.ScanLen)
        {
        }
        ~DMD_PLInfo()
        {
        }

        DMD_PLInfo &operator = (const DMD_PLInfo &ot)
        {
            VMCLoc = ot.VMCLoc;
            VMCLen = ot.VMCLen;
            ScanLoc = ot.ScanLoc;
            ScanLen = ot.ScanLen;
            return *this;
        }
        int GetID() const               { return PatID; }
        bool Valid() const              { return ((VMCLoc != 0) || (VMCLen != 0) || (ScanLoc != 0) || (ScanLen != 0)) ? true : false; }
        void Set(unsigned int vmcloc, unsigned int vmclen, unsigned int scanloc = 0, unsigned int scanlen = 0)
        {
            VMCLoc = vmcloc;
            VMCLen = vmclen;
            ScanLoc = scanloc;
            ScanLen = scanlen;
        }
        bool Compare(unsigned int vmcloc, unsigned int vmclen, unsigned int scanloc, unsigned int scanlen) const
        {
            if ((VMCLoc != vmcloc) || (VMCLen != vmclen) || (ScanLoc != scanloc) || (ScanLen != scanlen))
                return false;
            return true;
        }

        bool Compare(unsigned int vmcloc, unsigned int vmclen) const
        {
            if ((VMCLoc != vmcloc) || (VMCLen != vmclen))
                return false;
            return true;
        }

        int GetVMCLoc() const               { return VMCLoc; }
        int GetVMCLen() const               { return VMCLen; }
        int GetScanLoc() const              { return ScanLoc; }
        int GetScanLen() const              { return ScanLen; }

        void DebugDump(FILE* fp, int indent) const
        {
            fprintf(fp, "%sDMD_PLInfo: PatID=%4d, VMCLoc=%8d, VMCLen=%8d, ScanLoc=%10d, ScanLen=%8d\n", Indent(indent), PatID, VMCLoc, VMCLen, ScanLoc, ScanLen);
        }

        friend class DMD_PatLoadInfo;
    private:
        unsigned int VMCLoc;
        unsigned int VMCLen;
        unsigned int ScanLoc;
        unsigned int ScanLen;
        int PatID;

        void SetID(int pid)                 { PatID = pid; }
    };

    class DMD_PatLoadInfo {
    public:
        DMD_PatLoadInfo() : NumPats(0), Pats()
        {
        }
        DMD_PatLoadInfo(const DMD_PatLoadInfo &ot) : NumPats(0), Pats()
        {
            *this = ot;
        }
        ~DMD_PatLoadInfo()
        {
        }
        DMD_PatLoadInfo &operator = (const DMD_PatLoadInfo &ot)
        {
            NumPats = ot.NumPats;
            Pats = ot.Pats;
            return *this;
        }
        void SetNumPats(int pid)
        {
            if ((pid >= NumPats) && (pid > 0)) {
                int last_num = (NumPats > 0) ? NumPats : 1;
                NumPats = pid + 1;
                Pats.resize(NumPats);
                for (int ii = last_num; ii < NumPats; ii++)
                    Pats[ii].SetID(ii);
            }
        }
        int GetNumPats() const              { return NumPats; }
        DMD_PLInfo &GetInfo(int pid)
        {
            SetNumPats(pid);
            if ((pid > 0) && (pid < NumPats))
                return Pats[pid];
            return NIL;
        }
        const DMD_PLInfo &GetInfo(int pid) const
        {
            if ((pid > 0) && (pid < NumPats))
                return Pats[pid];
            return NIL;
        }

        void DebugDump(FILE* fp, int indent) const
        {
            fprintf(fp, "%sStart of DMD_PatLoadInfo::DebugDump()\n", Indent(indent));
            fprintf(fp, "%sNumPats=%d, Pats.size()=%zd\n", Indent(indent+1), NumPats, Pats.size());
            for (int index = 0; index < NumPats; ++index) {
                const DMD_PLInfo &pinfo = GetInfo(index);
                if (pinfo.Valid()) {
                    pinfo.DebugDump(fp, indent+2);
                }
            }
            fprintf(fp, "%sEnd of DMD_PatLoadInfo::DebugDump()\n", Indent(indent));
        }

        static DMD_PLInfo NIL;
    private:
        int NumPats;
        vector<DMD_PLInfo> Pats;

    };

    DMD_PLInfo DMD_PatLoadInfo::NIL;

    static DMD_PatLoadInfo PLInfo;

};

DMD_ScanSupportManager* DMD_ScanSupportManager::m_instance = NULL;

static UTLPatAllocator DMD_PA;

static utl_HWAttr &GetDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32));
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64));
    }
    return DigitalFilter;
}

static int getPatternSize (UTLPatternSupport &patSupport)
{
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLPatternType dmd_pattype(D96_PAT, digital_typeid, 1);
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    int numVecs = 0;
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        UTLInstrPatVarSupport translv = patSupport.GetTranslatedPatternVar(*dsIter, dmd_pattype);
        if (translv.Valid()) {
            DMD_PatternLV* dmd_patlv = DMD_PatternLVManager::Instance()->GetPatternLV(translv.GetID());
            if (dmd_patlv != NULL) {
                int patSize = dmd_patlv->GetPatternSize() * (*dsIter).GetDataRatio();
                if (patSize > numVecs)
                    numVecs = patSize;
            }
        }
    }
    return numVecs;
}

static DMD_PatternLV *getPatternLV(const UTLDigitalSlice& digSlice, UTLPatternSupport &patSupport)
{
    DMD_PatternLV* dmd_patlv = NULL;
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLPatternType dmd_pattype(D96_PAT, digital_typeid, 1);
    UTLInstrPatVarSupport translv = patSupport.GetTranslatedPatternVar(digSlice, dmd_pattype);
    if (translv.Valid()) {
        dmd_patlv = DMD_PatternLVManager::Instance()->GetPatternLV(translv.GetID());
    }

    return dmd_patlv;
}

// ***************************************************************************** 

static int SmallestHWType = -1;
std::set<unsigned int> DMD_PatternAllocator::BoardUsage;

DMD_PatternAllocator *DMD_PatternAllocator::
Instance()
{
    static DMD_PatternAllocator *MyInstance = new DMD_PatternAllocator();
    return MyInstance;
}

unsigned int DMD_PatternAllocator::
GetVMCAddr(int pid)
{
    unsigned int loc, len;
    if (DMD_PA.GetPidInfo(pid, loc, len))
    return loc;
    return 0xFFFFFFFF;
}

unsigned int DMD_PatternAllocator::
GetScanAddr(int pid)
{
    unsigned int loc, len;
    if (DMD_PA.GetPidInfo(pid | SCAN_PAT_FLAG, loc, len))
    return loc;
    return 0xFFFFFFFF;
}

int DMD_PatternAllocator::
GetNumBoards(const PinML &pins)
{
    int nboards = 0;
    int npins = pins.GetNumPins();
    if (npins < 0)
        return 0;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GetDigitalFilter());
    for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
        for (int ii = 0; ii < npins; ii++) {
            utl_PinSRec Rec = ipins.GetFilteredPinRec(*s1, ii);
            if (Rec.GetResource() >= 0) {
                int board = Rec.GetBoardSlot();
		BoardUsage.insert(board);
            }
        }
    }
    return BoardUsage.size();
}

bool DMD_PatternAllocator::
AllocPattern(unsigned int size, int pid, DMD_PATTERN_TYPE type, int pmid)
{
    int modulo = (type == DMD_SCAN_PATTERN) ? (((Flags & DP64M_FLAG) || (Flags & DP32M_FLAG)) ? 16 : 8) : 1;
    bool from_end = (type == DMD_SCAN_PATTERN) ? true : false;
    int rpid = (type == DMD_SCAN_PATTERN) ? pid | SCAN_PAT_FLAG : pid;
    return DMD_PA.AllocPid(size, rpid, (int)type, modulo, from_end, pmid);
}

bool DMD_PatternAllocator::
AllocPatternBlock(unsigned int size, int pmid, DMD_PATTERN_TYPE type)
{
    int modulo = (type == DMD_SCAN_PATTERN) ? (((Flags & DP64M_FLAG) || (Flags & DP32M_FLAG)) ? 16 : 8) : 1;
    bool from_end = (type == DMD_SCAN_PATTERN) ? true : false;
    int rpmid = (type == DMD_SCAN_PATTERN) ? pmid | SCAN_PAT_FLAG : pmid;
    return DMD_PA.AllocPmid(size, rpmid, modulo, from_end);
}

bool DMD_PatternAllocator::
DeallocPattern(int pid)
{
    unsigned int loc, len;
    bool status = true;
    if (DMD_PA.GetPidInfo(pid | SCAN_PAT_FLAG, loc, len)) {
        status = DMD_PA.DeallocPid(pid | SCAN_PAT_FLAG);
    }
    if (status && DMD_PA.GetPidInfo(pid, loc, len)) {
	status = DMD_PA.DeallocPid(pid);
    }
    return status;
}

bool DMD_PatternAllocator::
DeallocPattern(int pid, DMD_PATTERN_TYPE type)
{
    unsigned int loc, len;
    bool status = true;
    if (type == DMD_SCAN_PATTERN) {
        if (DMD_PA.GetPidInfo(pid | SCAN_PAT_FLAG, loc, len)) {
	    status = DMD_PA.DeallocPid(pid | SCAN_PAT_FLAG);
	}
    }
    if (status && DMD_PA.GetPidInfo(pid, loc, len)) {
	status = DMD_PA.DeallocPid(pid);
    }
    return status;
}

bool DMD_PatternAllocator::
DeallocPatternBlock(int pmid)
{
    unsigned int loc, len;
    if (DMD_PA.GetPmidInfo(pmid | SCAN_PAT_FLAG, loc, len))
    DMD_PA.DeallocPmid(pmid | SCAN_PAT_FLAG);
    return DMD_PA.DeallocPmid(pmid);
}

bool DMD_PatternAllocator::
GetPatternInfo(int pid, unsigned int &loc, unsigned int &len, DMD_PATTERN_TYPE type) const
{
    int rpid = (type == DMD_SCAN_PATTERN) ? pid | SCAN_PAT_FLAG : pid;
    return DMD_PA.GetPidInfo(rpid, loc, len);
}

bool DMD_PatternAllocator::
GetPatternBlockInfo(int pmid, unsigned int &loc, unsigned int &len, DMD_PATTERN_TYPE type) const
{
    int rpmid = (type == DMD_SCAN_PATTERN) ? pmid | SCAN_PAT_FLAG : pmid;
    return DMD_PA.GetPmidInfo(rpmid, loc, len);
}

int DMD_PatternAllocator::
FindPid(unsigned int loc, unsigned int &offset) const
{
    int pid = DMD_PA.FindPid(loc, offset);
    if ((pid > 0) && (pid & SCAN_PAT_FLAG))
    return pid & (~SCAN_PAT_FLAG);
    return pid;
}



unsigned int DMD_PatternAllocator::
GetPatternVecsUsed()
{
    return DMD_PA.GetPatternVecsUsed();
}


unsigned int DMD_PatternAllocator::
GetLargestContigBlock() const
{
    return DMD_PA.GetLargestContigBlock();
}

void DMD_PatternAllocator::
Config(int nboards32M, int nboards_64M, int nboards_128M)
{
    if (DMD_PA.GetSize() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        unsigned int size = ((nboards32M > 0) ? (1 << 25) : ((nboards_64M > 0) ? (1 << 26) : ((nboards_128M > 0) ? (1 << 27) : 0)));
        DMD_PA.Config(size);
        SmallestHWType = -1;
        if (nboards32M > 0) {
            Flags |= DP32M_FLAG;
            if ((SmallestHWType == -1) && (PM != NULL)) {
                SmallestHWType = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32);
            }
        }
        if (nboards_64M > 0) {
            Flags |= DP64M_FLAG;
            if ((SmallestHWType == -1) && (PM != NULL)) {
                SmallestHWType = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64);
            }
        }
        if (nboards_128M > 0) {
            Flags |= DP128M_FLAG;
            if ((SmallestHWType == -1) && (PM != NULL)) {
                SmallestHWType = PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64); // Do not have 128M module yet, so use 64M module
            }
        }
        HardwareUsage = size;
    }
}

void DMD_PatternAllocator::
Config(int size)
{
    DMD_PA.Config(size);
}


DMD_PatternAllocator::
DMD_PatternAllocator() : Flags(0),  HardwareUsage(0), MemKeysRequired(0)
{
}

DMD_PatternAllocator::
~DMD_PatternAllocator()
{
}

static vector<int> DSMPidStack;
static int NextDSMPid = 1;

int DMD_PatternAllocator::
AllocateDSMPid()
{
    int size = DSMPidStack.size();
    if (size > 0) {
    int ret = DSMPidStack[size - 1];
    DSMPidStack.pop_back();
    return ret;
    }
    int ret = NextDSMPid++;
    return (ret | DSM_PAT_FLAG);
}

void DMD_PatternAllocator::
DeallocateDSMPid(int pid)
{
    if (pid & DSM_PAT_FLAG)
    DSMPidStack.push_back(pid);
}

bool DMD_PatternAllocator::
CheckLicenseUsage()
{
    //                 0  1  2  3  4
    int keyLookup[] = {0, 1, 2, 4, 4 };


    bool status = true;
    int numBoards = BoardUsage.size();
    unsigned int PatternVecsUsed = DMD_PA.GetPatternVecsUsed();
    int num16MKeys = (PatternVecsUsed < 1<<23) ? 0 : ((PatternVecsUsed -1)/(1<<24) +1);
    int numKeysRequiredPerBoard = (num16MKeys <= 4) ? keyLookup[num16MKeys] : 8;
    int keysRequired = numKeysRequiredPerBoard * numBoards;
    if (keysRequired < MemKeysRequired)
	return status;

    status = UTLRuntimeSupport::TestAndCheckoutLicense("D96-M16M", keysRequired);
    if (status == true && (keysRequired > MemKeysRequired))
	MemKeysRequired = keysRequired;

    if (status == false) {
	ostringstream msg;
	unsigned int patSize = (PatternVecsUsed / (1<<20));
	msg << "Vector memory License violation: unable to checkout " << keysRequired << " D96-M16M " << " license keys. \n";
	msg << "Patterns require " << numBoards << " boards with  " << patSize << "M vectors per board  \n";
	UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, msg.str().c_str());
    }


    return status;

}


void DMD_PatternAllocator::
DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of DMD_PatternAllocator::DebugDump()\n", Indent(indent));

    fprintf(fp, "%sFlags = %d\n", Indent(indent+1), Flags);
    fprintf(fp, "%sHardwareUsage = %d\n", Indent(indent+1), HardwareUsage);
    fprintf(fp, "%sMemKeysRequired = %d\n",Indent(indent+1), MemKeysRequired);

    DMD_PA.DebugDump(fp, indent+1);
    PLInfo.DebugDump(fp, indent+1);

    fprintf(fp, "%sEnd of DMD_PatternAllocator::DebugDump()\n", Indent(indent));
}

// ***************************************************************************** 

DMD_BurstLoader::
DMD_BurstLoader(unsigned int id) : ID(id), _scanPgidToPinTypeDirty(true), _numBoardsUsed(0)
{
}

DMD_BurstLoader::
DMD_BurstLoader(const DMD_BurstLoader &ot) : ID(ot.ID), _scanPgidToPinTypeDirty(ot._scanPgidToPinTypeDirty),  _numBoardsUsed(ot._numBoardsUsed)
{
}

DMD_BurstLoader::
~DMD_BurstLoader()
{
}

DMD_BurstLoader &DMD_BurstLoader::
operator = (const DMD_BurstLoader &ot)
{
    ID = ot.ID;
    return *this;
}


void DMD_BurstLoader::
ExecuteEvent(int event, unsigned int data)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    switch(event) {
    case UTL_BL_CONFIG:
        ConfigureBurst();
        break;
    case UTL_BL_ALLOCATE:
        AllocateBurst();
        break;
    case UTL_BL_DEALLOC_PID: 
        {
        if (data > 0) // data = patId
            DMD_PatternAllocator::Instance() -> DeallocPattern(data);
        }
        break;
    case UTL_BL_DEALLOC_PMID:
        {
        if (data > 0) // data = pmId
            DMD_PatternAllocator::Instance() -> DeallocPatternBlock(data);
        }
        break;
    case UTL_BL_SUBMIT_PATTERN_INFO:
        SubmitPatternInfo();
        break;
    case UTL_BL_SUBMIT_PATTERN_TYPE_SUMMARY:
        SubmitPatternTypeSummary(data); // data = patSetupId
        break;
    case UTL_BL_SUBMIT_PATTERN_RES_SUMMARY:
        SubmitPatternResourceSummary(data); // data = patSetupId
        break;
    case UTL_BL_SUBMIT_BURST_TYPE_SUMMARY:
        SubmitPatternBurstTypeSummary();
        break;
    case UTL_BL_SUBMIT_BURST_RES_SUMMARY:
        SubmitPatternBurstResourceSummary(data); // data = patExecId
        break;
    case UTL_BL_SUBMIT_FREE_USAGE_INFO:
        SubmitPatternFreeInfo();
        break;
    case UTL_BL_DEBUG_DUMP:
        DebugDump(stdout, data); // data = indent
        break;
    default:
        break;
    }
}

void DMD_BurstLoader::
DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of DMD_BurstLoader::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sID = %d\n", Indent(indent+1), ID);
    fprintf(fp, "%s_scanPgidToPinTypeDirty = %d\n", Indent(indent+1), _scanPgidToPinTypeDirty);
    fprintf(fp, "%s _scanPgidToPinType.size() = %zd\n", Indent(indent+1), _scanPgidToPinType.size());
    fprintf(fp, "%s[ ", Indent(indent+2));
    for (auto itr(_scanPgidToPinType.begin()), etr(_scanPgidToPinType.end()); itr != etr; ++itr) {
        fprintf(fp, "%d, ", itr->second);
    }
    fprintf(fp, "]\n");
    fprintf(fp, "%sEnd of DMD_BurstLoader::DebugDump()\n", Indent(indent));
}

// The ConfigureBurst method is called at the beginning of the PSeq_loader Evaluate method. This event is
// used to configure the Pseq_loader with attributes that this tester supports. At present there is only
// two controls that need configuring:
// ContiguousThreadPatternThreshold:
//  This attribute is used to determine contiguous pattern loading. By default the PatternBurst expects
//  the hardware to be capable of seamlessly (no injected cycles) threading the pattern execution. In
//  the case that there is a minimum cycle execution required this setting will determine that threshold
//  for the internal Unison object. In the case that pattern threading is not supported, the value should
//  be set to a negative one (-1) which is the setting that the Diamond requires at present.
// MultisitePatternMode:
//  This attribute is used to determine if multisite pattern load is supported. This feature allows a user
//  to construct a per site pattern execution. The system software requires that each of the per site patterns
//  are constructed with the exact same amount of vectors and cycles and that the micro-instructions match. The
//  feature is used to coordinate a serial multisite match by caring on a single site at a time. The default for
//  this setting is true which is the setting that Diamond requires.
void DMD_BurstLoader::
ConfigureBurst()
{
// TODO - need equivalent for SetContiguousPatternThreshold and SetMultisitePatternMode
//    UTLBurstLoaderSupport Ldr(ID);
//    if (Ldr.Valid()) {
//        Ldr.SetContiguousPatternThreshold(-1);
//        Ldr.SetMultisitePatternMode(true);
//    }
}

void DMD_BurstLoader::
AllocatePattern(DMD_PatternLV *patLV, UTLBurstLoaderSupport &Ldr, UTLSrcPatVarSupport &pat)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    int patternLVId = patLV->GetPatternLVId();
    DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
    unsigned int p_loc, p_len, s_loc, s_len;
    std::string error_str;
    if (_numBoardsUsed == 0) {
	// get the number of boards used by this busrt/patternSetup, accumulate the list
	// of boards used by all the patterns in the flow, this is used to check the number of license keys required.
	PinML pins = pat.GetPins();
	_numBoardsUsed = DMD_PatternAllocator::GetNumBoards(pins);
    }

    bool need_alloc = false, may_need_dealloc = false;
    bool s_need_alloc = false, s_may_need_dealloc = false;
    if (PA -> GetPatternInfo(patternLVId, p_loc, p_len) == false)
        need_alloc = true;
    else
        may_need_dealloc = true;
    if (PA -> GetPatternInfo(patternLVId, s_loc, s_len, DMD_SCAN_PATTERN) == false)
        s_loc = s_len = 0;
    else
        s_may_need_dealloc = true;

    unsigned int nlocal_vecs = patLV->GetPatternSize();
    DMD_PLInfo &pinfo = PLInfo.GetInfo(patternLVId);
    if (pinfo.Compare(p_loc, nlocal_vecs) == false)
        need_alloc = true;
    if (need_alloc) {
        if (may_need_dealloc)
            PA -> DeallocPattern(patternLVId, DMD_VMC_PATTERN);

        if (PA -> AllocPattern(nlocal_vecs, patternLVId, DMD_VMC_PATTERN, 0) == false) {
            char buff[8192];
            sprintf(buff, "Pattern Burst %s: Pattern allocation error for pattern %s! Needed %d vectors, largest remaining contiguous block is %d.",
                            (const char *)Ldr.GetFullName(), pat.GetName().c_str(), nlocal_vecs, PA -> GetLargestContigBlock());
            Ldr.DisplayError(SmallestHWType, UTLBaseWrapper::Critical, buff);
            Ldr.SetErrorStatus(UTL_BL_ERROR_ALLOCATE_CONTIG);
            return;
        }
    }

    int nlocal_s_vecs = 0;
    if (pat.GetPatternSize(UTL_ScanBlk) > 0) {
        int scanMode = 0;
        int scanId = patLV->GetScanConfigId();
        DMD_ScanSetup* scanSetup = DMD_ScanSetup::GetScanSetup(scanId);
        if (scanSetup) {
            scanMode = scanSetup->GetScanMode();
            nlocal_s_vecs = (pat.GetPatternSize(UTL_ScanBlk) + 71)/72 * (1 << scanMode);
            //int modulo =  (Flags & DP32M_FLAG) ? 16 : 8;
            //if (nlocal_s_vecs % modulo)
            //        nlocal_s_vecs += modulo - (nlocal_s_vecs % modulo);
            if (pinfo.Compare(p_loc, p_len, s_loc, nlocal_s_vecs) == false)
                s_need_alloc = true;
            if (s_need_alloc) {
                if (s_may_need_dealloc)
                    PA -> DeallocPattern(patternLVId, DMD_SCAN_PATTERN);
                if (PA -> AllocPattern(nlocal_s_vecs, patternLVId, DMD_SCAN_PATTERN, 0) == false) {
                    char buff[8192];
                    sprintf(buff, "Pattern Burst %s: Scan pattern allocation error for pattern %s! Needed %d vectors, largest remaining contiguous block is %d.",
                                    (const char *)Ldr.GetFullName(), pat.GetName().c_str(), nlocal_s_vecs, PA -> GetLargestContigBlock());
                    Ldr.DisplayError(SmallestHWType, UTLBaseWrapper::Critical, buff);
                    Ldr.SetErrorStatus(UTL_BL_ERROR_ALLOCATE_CONTIG);
                    return;
                }
            }
        }
    }
    if (need_alloc || s_need_alloc) {
       PA -> GetPatternInfo(patternLVId, p_loc, p_len);
       PA -> GetPatternInfo(patternLVId, s_loc, s_len, DMD_SCAN_PATTERN);
       patLV->MarkPatternForReload();
       patLV->SetPhysicalAddress(p_loc);
       DMD_PLInfo &pinfo = PLInfo.GetInfo(patternLVId);
       pinfo.Set(p_loc, p_len, s_loc, nlocal_s_vecs);
   }
}
// The AllocateBurst method is called as the PSeq_loader Allocate method. The software expects that the pattern 
// memory is properly allocated given the contiguous rules and any incremental changes in allocation result in
// properly marking of patterns for reload. Upon a pattern allocation it is expected that a physical address
// is reported back to the Pattern object through the BurstLoader. In the case of an array of contiguous patterns
// it is also expected that the vector offset into the array is reported to the Pattern object through the
// BurstLoader. 
// For the Diamond pattern allocation the software will use a system wide pattern allocator (using the service
// provided through the Model support) that will adapt the size based on the types of boards installed. The
// VMC vectors will be allocated in lower memory ascending upward and the scan portion of any scan pattern will 
// be loaded into upper memory descending downward. The vector modularity will be adjusted based on the types of
// boards installed.
void DMD_BurstLoader::
AllocateBurst()
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    UTLBurstLoaderSupport Ldr(ID);

    if (Ldr.Valid()) {
    DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
    int NumPats = Ldr.GetNumPatterns();
    int ii = 0;

                            // first go check for scan patterns in the burst and setup ScanSetup
        for (ii = 0; ii < NumPats; ii++) {
            UTLPatternSupport patSupport = Ldr.GetPattern(ii);
            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                DMD_PatternLV* patLV = getPatternLV(*dsIter, patSupport);  // will be NULL if this slice has no D96 pins
                if (patLV) {
                    UTLSrcPatVarSupport SrcPatSupport = patSupport.GetSourcePatternVar(*dsIter);
                    if (SrcPatSupport.Valid() && SrcPatSupport.GetPatternSize(UTL_ScanBlk) > 0) {
                        ArrayOfPinML arrayPinML(SrcPatSupport.GetScanPins());
                        int scan_config_id = DMD_ScanSetup::SubmitScanSetup(arrayPinML, ID);
                        patLV->SetScanConfigId(scan_config_id);
                    }
                }
            }
        }
   
        for (ii = 0; ii < NumPats; ii++) {
            // TODO -- why it is called inside this loop ... only need to call once
            UTLPatternSupport patSupport = Ldr.GetPattern(ii);
            if (ProcessContigBlock(patSupport) == false)
                return;             // an error occurred

            UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                DMD_PatternLV* patLV = getPatternLV(*dsIter, patSupport);  // will be NULL if this slice has no D96 pins
                if (patLV) {
                    if (patSupport.GetPMID() < 1) {
                        UTLSrcPatVarSupport SrcPatSupport = patSupport.GetSourcePatternVar(*dsIter);
                        AllocatePattern(patLV, Ldr, SrcPatSupport);
                }
                }
            } // for
        }
    }
}

// The ProcessContigBlock method deals with figuring out the head and tail of the contiguous pattern block, allocating
// a block of memory to deal with each, and updating the patterns accordingly.
bool DMD_BurstLoader::
ProcessContigBlock(UTLPatternSupport &pat)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    std::string error_str;

    UTLBurstLoaderSupport Ldr(ID);
    if (Ldr.Valid() == false)
        return false;
    int pmid = pat.GetPMID();
    if (pmid < 1)
        return true;                   // Not part of a contiguous block

    DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
    if (PA == NULL)
        return false;

    UTLPatternSupport cur = pat.GetFromPattern();
    UTLPatternSupport head = pat;

    int npats = 1;
    bool update_pmid = false;
    unsigned int nvecs = getPatternSize(pat);
    while(cur.Valid()) {                // get the head pattern
        head = cur;
        cur = head.GetFromPattern();
        int nlocal_vecs = getPatternSize(head);
        nvecs += nlocal_vecs;
        npats++;
    }

    cur = pat.GetToPattern();
    UTLPatternSupport tail = pat;
    while(cur.Valid()) {                // get the tail pattern
        tail = cur;
        cur = tail.GetToPattern();
        int nlocal_vecs = getPatternSize(tail);
        nvecs += nlocal_vecs;
        npats++;
    }

    unsigned int b_loc = 0, b_len = 0, p_loc = 0, p_len = 0, s_loc = 0, s_len = 0;
    if (PA -> GetPatternBlockInfo(pmid, b_loc, b_len) == false)
        update_pmid = true;
    if ((nvecs > b_len) || ((b_len > 100) && (nvecs < (b_len - 100))))
        update_pmid = true;

    if (update_pmid == false) {
        unsigned int cur_loc = b_loc;
                            // walk each pattern and see if they have been relocated 
        cur = head;
        for (int ii = 0; ii < npats; ii++) {
            UTLDigitalSliceIter dsIter = cur.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                DMD_PatternLV* patLV = getPatternLV(*dsIter, cur);  // will be NULL if this slice has no D96 pins
                if (patLV) {
                    int pid = patLV->GetPatternLVId();
            if (PA -> GetPatternInfo(pid, p_loc, p_len) == false) {
                update_pmid = true;
                break;
            }
            if (PA -> GetPatternInfo(pid, s_loc, s_len, DMD_SCAN_PATTERN) == false)
                s_loc = s_len = 0;
            DMD_PLInfo &pinfo = PLInfo.GetInfo(pid);
            if (pinfo.Compare(p_loc, p_len, s_loc, s_len) == false) {
                update_pmid = true;
                        ii = npats; // force break out of outer for loop
                break;
                    }
                }
            }
            cur = cur.GetToPattern();
        }
    }

    if (update_pmid) {                  // something changed, nuke it and start again
        cur = head;
        for (int ii = 0; ii < npats; ii++) {
            UTLDigitalSliceIter dsIter = cur.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                DMD_PatternLV* patLV = getPatternLV(*dsIter, cur);  // will be NULL if this slice has no D96 pins
                if (patLV) {
                    PA -> DeallocPattern(patLV->GetPatternLVId());
                }
            }
            cur = cur.GetToPattern();
        }
        PA -> DeallocPatternBlock(pmid);
                            // now allocate new block
				// Due to other PatternBurst objects patterns can be included into this
				// contiguous block allocation that do not belong to this PatternSetup.
				// So the License check is done on the pattern allocation instead of the
				// the pattern block allocation.
        if (PA -> AllocPatternBlock(nvecs, pmid, DMD_VMC_PATTERN) == false) {
            char buff[8192];
            sprintf(buff, "Pattern Burst %s: Pattern block allocation error! Needed %d vectors, largest remaining contiguous block is %d.",
                            (const char *)Ldr.GetFullName(), nvecs, PA -> GetLargestContigBlock());
            Ldr.DisplayError(SmallestHWType, UTLBaseWrapper::Critical, buff);
            Ldr.SetErrorStatus(UTL_BL_ERROR_ALLOCATE_CONTIG);
            return false;
        }
        PA -> GetPatternBlockInfo(pmid, b_loc, b_len);
        cur = head;
        for (int ii = 0; ii < npats; ii++) {
            UTLDigitalSliceIter dsIter = cur.GetDigitalSliceIter();
            for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                DMD_PatternLV* patLV = getPatternLV(*dsIter, cur);  // will be NULL if this slice has no D96 pins
                if (patLV) {
                    UTLSrcPatVarSupport srcPatVar = cur.GetSourcePatternVar(*dsIter);
		    if (_numBoardsUsed == 0) {
			// get the number of boards used by this busrt/patternSetup, accumulate the list
			// of boards used by all the patterns in the flow, this is used to check the number of license keys required.
			PinML pins = srcPatVar.GetPins();
			_numBoardsUsed = DMD_PatternAllocator::GetNumBoards(pins);
		    }

                    bool s_need_alloc = false, s_may_need_dealloc = false;
                    int pid = patLV->GetPatternLVId();
                    PA -> AllocPattern(patLV->GetPatternSize(), pid, DMD_VMC_PATTERN, pmid);
                    PA -> GetPatternInfo(pid, p_loc, p_len);
                    patLV->MarkPatternForReload();
                    patLV->SetPhysicalAddress(p_loc);
                    DMD_PLInfo &pinfo = PLInfo.GetInfo(pid);
                    if (srcPatVar.GetPatternSize(UTL_ScanBlk) > 0) {
                        // TODO - later
                        int scanId = patLV->GetScanConfigId();
                        DMD_ScanSetup* scanSetup = DMD_ScanSetup::GetScanSetup(scanId);
                        if (scanSetup) {
			    int scanMode = scanSetup->GetScanMode();
                            int nlocal_s_vecs = (srcPatVar.GetPatternSize(UTL_ScanBlk) + 71) / 72 * (1 << scanMode);
                            //int modulo =  (Flags & DP32M_FLAG) ? 16 : 8;
                            //if (nlocal_s_vecs % modulo)
                            //        nlocal_s_vecs += modulo - (nlocal_s_vecs % modulo);
                            if (pinfo.Compare(p_loc, p_len, s_loc, nlocal_s_vecs) == false) s_need_alloc = true;
                            if (s_need_alloc) {
                                if (s_may_need_dealloc) PA -> DeallocPattern(pid, DMD_SCAN_PATTERN);
                                if (PA -> AllocPattern(nlocal_s_vecs, pid, DMD_SCAN_PATTERN, 0) == false) {
                                    char buff[8192];
                                    sprintf(buff, "Pattern Burst %s: Scan pattern allocation error for pattern %s! Needed %d vectors, largest remaining contiguous block is %d.", (const char *) Ldr.GetName(), (const char *) cur.GetName(), nlocal_s_vecs,
                                                   PA -> GetLargestContigBlock());
                                    Ldr.DisplayError(SmallestHWType, UTLBaseWrapper::Critical, buff);
                                    Ldr.SetErrorStatus(UTL_BL_ERROR_ALLOCATE_PAT);
                                    return false;
                                }
                            }
                        }
                    }
                    PA -> GetPatternInfo(pid, p_loc, p_len);
                    PA -> GetPatternInfo(pid, s_loc, s_len, DMD_SCAN_PATTERN);
                    pinfo.Set(p_loc, p_len, s_loc, s_len);
                }
            }

            cur = cur.GetToPattern();
        }
    }
    return true;
}

void GetScanChainInfo(UTLSrcPatVarSupport &srcPatSupport, DMD_PatternLV &patLV, 
                              int &scanChainUserCount, int &scanChainNumLocs, int &numScanBus)
{
    scanChainUserCount = scanChainNumLocs = numScanBus = 0;
    DMD_PLInfo &pinfo = PLInfo.GetInfo(patLV.GetPatternLVId());
    scanChainNumLocs = pinfo.GetScanLen();

    int numScanblocks = srcPatSupport.GetNumBlocks(UTL_ScanBlk);
    for ( int i = 0; i < numScanblocks; i++ ) {
        std::vector<int> scanLenBlock = srcPatSupport.GetScanLengthBlockData(i);
        for ( int j = 0; j < scanLenBlock.size(); j++ ) {
            scanChainUserCount += scanLenBlock[j];
        }
    }
    if ( srcPatSupport.GetPatternSize(UTL_ScanBlk) > 0 ) {
        int scanId = patLV.GetScanConfigId();
        DMD_ScanSetup* scanSetup = DMD_ScanSetup::GetScanSetup(scanId);
        if ( scanSetup ) {
            int scanMode = scanSetup->GetScanMode();
            numScanBus = (1 << scanMode);
        }
    }
}

void DMD_BurstLoader::SubmitPatternInfo() const
{
    UTLBurstLoaderSupport Ldr(ID);
    if ( !Ldr.Valid() )
        return;

    UTLBurstLoaderSupport::UTLPatternInfoStruct patternInfo;
    patternInfo.BurstLoaderId = ID;
    patternInfo.DigitalType   = "D96";

    UTLPatternSupport patSupport = Ldr.GetPattern(0);
    UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
    for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
        UTLDigitalSlice slice(*dsIter);
        DMD_PatternLV* patLV = getPatternLV(slice, patSupport);
        if ( patLV == NULL )
            continue;

        patternInfo.Slice = slice;

        UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
        UTLPatternType patType = srcPatSupport.GetPatternType();
        bool isScan = patType.GetPatternContent() == UTL_SCAN_PAT;

        std::ostringstream patternType;
        if(isScan) patternType << "Scan (Broadside)";
        else       patternType << "Logic";

        unsigned int numLocations(patLV->GetPatternSize());
        if(numLocations > 0) {
            patternInfo.PatternType     = patternType.str();
            patternInfo.UserVectorCount = srcPatSupport.GetPatternSize();
            patternInfo.NumLocations    = numLocations;
            patternInfo.Comments        = "Main";
            patternInfo.SortOrder       = 1;
            Ldr.SubmitPatternInfo(patternInfo);
        }

        unsigned int numJmpUsages(patLV->GetNumJumpDestinations());
        if(numJmpUsages > 0) {
            patternInfo.PatternType     = patternType.str();
            patternInfo.UserVectorCount = srcPatSupport.GetPatternSize();
            patternInfo.NumLocations    = numJmpUsages;
            patternInfo.Comments        = "Jump Micro-instruction Table";
            patternInfo.SortOrder       = 2;
            Ldr.SubmitPatternInfo(patternInfo);
        }

        if ( isScan ) {
            int scanChainUserCount(0), scanChainNumLocs(0), numScanBus(0);
            GetScanChainInfo(srcPatSupport, *patLV, scanChainUserCount, scanChainNumLocs, numScanBus);

            if(scanChainNumLocs > 0) {
                patternInfo.PatternType     = "Scan (Chain)";
                patternInfo.UserVectorCount = scanChainUserCount;
                patternInfo.NumLocations    = scanChainNumLocs;
                patternInfo.Comments        = "Main";
                patternInfo.SortOrder       = 3;
                Ldr.SubmitPatternInfo(patternInfo);
            }

            if(numScanBus > 0) {
                patternInfo.PatternType     = "Scan (Chain)";
                patternInfo.UserVectorCount = scanChainUserCount;
                patternInfo.NumLocations    = numScanBus;
                patternInfo.Comments        = "Largest Scan Bus Usage";
                patternInfo.SortOrder       = 4;
                Ldr.SubmitPatternInfo(patternInfo);
            }
        }
    }
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternTypeSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct> PatternTypeSummaryVector;

    // -------------------------------------------------------------------------
    void AddPatternTypeSummary(PatternTypeSummaryVector &patternTypeSummaryVector,
                               const UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct& patternTypeSummary)
    {
        for(int i(0); i < patternTypeSummaryVector.size(); ++i) {
            if( patternTypeSummaryVector[i].Slice       == patternTypeSummary.Slice &&
                patternTypeSummaryVector[i].DigitalType == patternTypeSummary.DigitalType &&
                patternTypeSummaryVector[i].PatternType == patternTypeSummary.PatternType &&
                patternTypeSummaryVector[i].Comments    == patternTypeSummary.Comments) 
                {
                    patternTypeSummaryVector[i].UserVectorCount += patternTypeSummary.UserVectorCount;
                    patternTypeSummaryVector[i].NumLocations    += patternTypeSummary.NumLocations;
                    return;
                }
        }
        patternTypeSummaryVector.push_back(patternTypeSummary); 
    }

}; // end namespace

void DMD_BurstLoader::SubmitPatternTypeSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if(!digitalSetupSupport.Valid())
        return;

    UTLBurstLoaderSupport::UTLPatternTypeSummaryStruct patternTypeSummary;
    patternTypeSummary.DigitalType = "D96";
    patternTypeSummary.Comments    = "Main";

    PatternTypeSummaryVector patternTypeSummaryVector;
    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLPatternSupport patSupport = digitalSetupSupport.GetPattern(patNum);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            DMD_PatternLV* patLV = getPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            patternTypeSummary.Slice = slice;

            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isScan = (patType.GetPatternContent() == UTL_SCAN_PAT);
            bool isLogic = !isScan;

            unsigned int numLocations = patLV->GetPatternSize();
            if (isLogic && numLocations > 0) {
                patternTypeSummary.PatternType     = "Logic";
                patternTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternTypeSummary.NumLocations    = numLocations;
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);
            }

            else if (isScan && numLocations > 0) {
                patternTypeSummary.PatternType     = "Scan (Broadside)";
                patternTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternTypeSummary.NumLocations    = numLocations;
                patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
                AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);

                int scanChainUserCount(0), scanChainNumLocs(0), numScanBus(0);
                GetScanChainInfo(srcPatSupport, *patLV, scanChainUserCount, scanChainNumLocs, numScanBus);
                if(scanChainNumLocs > 0) {
                    patternTypeSummary.PatternType     = "Scan (Chain)";
                    patternTypeSummary.UserVectorCount = scanChainUserCount;
                    patternTypeSummary.NumLocations    = scanChainNumLocs;
                    patternTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
                    AddPatternTypeSummary(patternTypeSummaryVector, patternTypeSummary);
                }
            }
        }
    }

    for(auto itr(patternTypeSummaryVector.begin()), etr(patternTypeSummaryVector.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternTypeSummary(*itr);
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternResourceSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct> PatternResourceSummaryVector;

    // -------------------------------------------------------------------------
    void AddPatternResourceSummarySum(PatternResourceSummaryVector &patternResourceSummaryVector,
                                      const UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct& patternResourceSummary)
    { 
        for(int i(0); i < patternResourceSummaryVector.size(); ++i) {
            if( patternResourceSummaryVector[i].Slice == patternResourceSummary.Slice) {
                patternResourceSummaryVector[i].NumLocations += patternResourceSummary.NumLocations; // sum them
                return;
            }
        }
        patternResourceSummaryVector.push_back(patternResourceSummary); 
    }

    // -------------------------------------------------------------------------
    void AddPatternResourceSummaryMax(PatternResourceSummaryVector &patternResourceSummaryVector,
                                       const UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct& patternResourceSummary)
    { 
        for(int i(0); i < patternResourceSummaryVector.size(); ++i) {
            if( patternResourceSummaryVector[i].Slice == patternResourceSummary.Slice) {
                if( patternResourceSummaryVector[i].NumLocations < patternResourceSummary.NumLocations)
                    patternResourceSummaryVector[i] = patternResourceSummary; // save the max
                return;
            }
        }
        patternResourceSummaryVector.push_back(patternResourceSummary); 
    }

}; // end namespace

void DMD_BurstLoader::SubmitPatternResourceSummary(unsigned int patSetupId) // static API
{
    UTLDigitalSetupSupport digitalSetupSupport(patSetupId);
    if(!digitalSetupSupport.Valid())
        return;

    UTLBurstLoaderSupport::UTLPatternResourceSummaryStruct patternResourceSummary;
    patternResourceSummary.DigitalType = "D96";

    PatternResourceSummaryVector patternResourceSummaryVectorMain;
    PatternResourceSummaryVector patternResourceSummaryVectorJump;
    PatternResourceSummaryVector patternResourceSummaryVectorScanBus;

    int numPatterns(digitalSetupSupport.GetNumPatterns());
    for(int patNum(0); patNum < numPatterns; ++patNum) {
        UTLPatternSupport patSupport = digitalSetupSupport.GetPattern(patNum);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            DMD_PatternLV* patLV = getPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            patternResourceSummary.Slice = slice;

            DMD_PLInfo &pinfo = PLInfo.GetInfo(patLV->GetPatternLVId());
            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isScan = (patType.GetPatternContent() == UTL_SCAN_PAT);

            unsigned int numLocations(pinfo.GetVMCLen());
            int scanChainUserCount(0), scanChainNumLocs(0), numScanBus(0);
            if (isScan) {
                GetScanChainInfo(srcPatSupport, *patLV, scanChainUserCount, scanChainNumLocs, numScanBus);
                numLocations += scanChainNumLocs;
            }

            if(numLocations > 0) {
                patternResourceSummary.NumLocations = numLocations;
                patternResourceSummary.Comments     = "Main";
                patternResourceSummary.SortOrder    = 1;
                AddPatternResourceSummarySum(patternResourceSummaryVectorMain, patternResourceSummary);
            }

            unsigned int numJmpUsages(patLV->GetNumJumpDestinations());
            if(numJmpUsages > 0) {
                std::ostringstream comments;
                comments << "Jump Micro-instruction Table (via pattern: " << patSupport.GetName() << ")";
                patternResourceSummary.NumLocations = numJmpUsages;
                patternResourceSummary.Comments     = comments.str();
                patternResourceSummary.SortOrder    = 2;
                AddPatternResourceSummaryMax(patternResourceSummaryVectorJump, patternResourceSummary);
            }

            if (numScanBus > 0) {
                std::ostringstream comments;
                comments << "Largest Scan Bus Usage (via pattern: " << patSupport.GetName() << ")";
                patternResourceSummary.NumLocations = numScanBus;
                patternResourceSummary.Comments     = comments.str();
                patternResourceSummary.SortOrder    = 3;
                AddPatternResourceSummaryMax(patternResourceSummaryVectorScanBus, patternResourceSummary);
            }
        }
    }

    for(auto itr(patternResourceSummaryVectorMain.begin()), etr(patternResourceSummaryVectorMain.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);

    for(auto itr(patternResourceSummaryVectorJump.begin()), etr(patternResourceSummaryVectorJump.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);

    for(auto itr(patternResourceSummaryVectorScanBus.begin()), etr(patternResourceSummaryVectorScanBus.end()); itr != etr; ++itr)
        UTLBurstLoaderSupport::SubmitPatternResourceSummary(*itr);
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternBurstTypeSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct> PatternBurstTypeSummaryVector;

    // ---------------------------------------------------------------------------
    void AddPatternBurstTypeSummary(PatternBurstTypeSummaryVector &patternBurstTypeSummaryVector,
                                    const UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct& patternBurstTypeSummary)
    { 
        for(int i(0); i < patternBurstTypeSummaryVector.size(); ++i) {
            if( patternBurstTypeSummaryVector[i].Slice       == patternBurstTypeSummary.Slice &&
                patternBurstTypeSummaryVector[i].PatternType == patternBurstTypeSummary.PatternType)
                {
                    patternBurstTypeSummaryVector[i].UserVectorCount += patternBurstTypeSummary.UserVectorCount;
                    patternBurstTypeSummaryVector[i].NumLocations    += patternBurstTypeSummary.NumLocations;
                    return;
                }
        }
        patternBurstTypeSummaryVector.push_back(patternBurstTypeSummary); 
    }

}; // end namespace

void DMD_BurstLoader::SubmitPatternBurstTypeSummary() const
{
    UTLBurstLoaderSupport Ldr(ID);
    if ( !Ldr.Valid() )
        return;

    UTLBurstLoaderSupport::UTLPatternBurstTypeSummaryStruct patternBurstTypeSummary;
    patternBurstTypeSummary.DigitalType = "D96";
    patternBurstTypeSummary.Comments    = "Main";

    PatternBurstTypeSummaryVector patternBurstTypeSummaryVector;

    std::set<DMD_PatternLV*> submittedPatLVs;
    int numPats = Ldr.GetNumPatterns();
    for ( int index = 0; index < numPats; index++ ) {
        UTLPatternSupport patSupport = Ldr.GetPattern(index);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            DMD_PatternLV* patLV = getPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            auto itrSet(submittedPatLVs.find(patLV)); // only submit pattern once
            if(itrSet != submittedPatLVs.end())
                continue;
            submittedPatLVs.insert(patLV);

            patternBurstTypeSummary.Slice = slice;

            DMD_PLInfo &pinfo = PLInfo.GetInfo(patLV->GetPatternLVId());
            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isScan = patType.GetPatternContent() == UTL_SCAN_PAT;
            bool isLogic = !isScan;

            unsigned int numLocations = pinfo.GetVMCLen();
            if(isLogic && numLocations > 0) {
                patternBurstTypeSummary.PatternType     = "Logic";
                patternBurstTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternBurstTypeSummary.NumLocations    = numLocations;
                patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Logic;
                AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
            }

            else if (isScan && numLocations > 0) {
                patternBurstTypeSummary.PatternType     = "Scan (Broadside)";
                patternBurstTypeSummary.UserVectorCount = srcPatSupport.GetPatternSize();
                patternBurstTypeSummary.NumLocations    = numLocations;
                patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
                AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);

                int scanChainUserCount(0), scanChainNumLocs(0), numScanBus(0);
                GetScanChainInfo(srcPatSupport, *patLV, scanChainUserCount, scanChainNumLocs, numScanBus);
                if(scanChainNumLocs > 0) {
                    patternBurstTypeSummary.PatternType     = "Scan (Chain)";
                    patternBurstTypeSummary.UserVectorCount = scanChainUserCount;
                    patternBurstTypeSummary.NumLocations    = scanChainNumLocs;
                    patternBurstTypeSummary.SortOrder       = UTLBurstLoaderSupport::UTL_PatTypeOrder_Scan;
                    AddPatternBurstTypeSummary(patternBurstTypeSummaryVector, patternBurstTypeSummary);
                }
            }
        }
    }

    for(auto itr(patternBurstTypeSummaryVector.begin()), etr(patternBurstTypeSummaryVector.end()); itr != etr; ++itr) 
        Ldr.SubmitPatternBurstTypeSummary(*itr);
}

namespace {

    // ---------------------------------------------------------------------------
    // Helpers for SubmitPatternBurstResourceSummary
    // ---------------------------------------------------------------------------

    typedef std::vector<UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct> PatternBurstResourceSummaryVector;

    // ---------------------------------------------------------------------------
    void AddPatternBurstResourceSummarySum(PatternBurstResourceSummaryVector &patternBurstResourceSummaryVector,
                                           const UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct& patternBurstResourceSummary)
    { 
        for(int i(0); i < patternBurstResourceSummaryVector.size(); ++i) {
            if( patternBurstResourceSummaryVector[i].Slice == patternBurstResourceSummary.Slice) {
                patternBurstResourceSummaryVector[i].NumLocations += patternBurstResourceSummary.NumLocations; // sum them
                return;
            }
        }
        patternBurstResourceSummaryVector.push_back(patternBurstResourceSummary);
    }

    // ---------------------------------------------------------------------------
    void AddPatternBurstResourceSummaryMax(PatternBurstResourceSummaryVector &patternBurstResourceSummaryVector,
                                           const UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct& patternBurstResourceSummary)
    { 
        for(int i(0); i < patternBurstResourceSummaryVector.size(); ++i) {
            if( patternBurstResourceSummaryVector[i].Slice  == patternBurstResourceSummary.Slice) {
                if( patternBurstResourceSummaryVector[i].NumLocations < patternBurstResourceSummary.NumLocations)
                    patternBurstResourceSummaryVector[i] = patternBurstResourceSummary; // save the max
                return;
            }
        }
        patternBurstResourceSummaryVector.push_back(patternBurstResourceSummary);
    }

}; // end namespace

void DMD_BurstLoader::SubmitPatternBurstResourceSummary(unsigned int patExecId) const
{
    UTLBurstLoaderSupport Ldr(ID);
    if ( !Ldr.Valid() )
        return;

    DMD_PatternExec *patExec = DMD_PatExecMgr::Instance()->GetPatternExec(patExecId);
    if(patExec == NULL)
        return;

    UTLBurstLoaderSupport::UTLPatternBurstResourceSummaryStruct patternBurstResourceSummary;
    patternBurstResourceSummary.DigitalType = "D96";

    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorMain;
    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorJump;
    PatternBurstResourceSummaryVector patternBurstResourceSummaryVectorScanBus;

    std::set<DMD_PatternLV*> submittedPatLVs;
    int numPats = Ldr.GetNumPatterns();
    for ( int index = 0; index < numPats; index++ ) {
        UTLPatternSupport patSupport = Ldr.GetPattern(index);
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
            UTLDigitalSlice slice(*dsIter);
            DMD_PatternLV* patLV = getPatternLV(slice, patSupport);
            if ( patLV == NULL )
                continue;

            auto itrSet(submittedPatLVs.find(patLV)); // only submit pattern once
            if(itrSet != submittedPatLVs.end())
                continue;
            submittedPatLVs.insert(patLV);

            patternBurstResourceSummary.Slice = slice;

            DMD_PLInfo &pinfo = PLInfo.GetInfo(patLV->GetPatternLVId());
            UTLSrcPatVarSupport srcPatSupport = patSupport.GetSourcePatternVar(slice);
            UTLPatternType patType = srcPatSupport.GetPatternType();
            bool isScan = (patType.GetPatternContent() == UTL_SCAN_PAT);

            unsigned int numLocations(pinfo.GetVMCLen());
            int scanChainUserCount(0), scanChainNumLocs(0), numScanBus(0);
            if (isScan) {
                GetScanChainInfo(srcPatSupport, *patLV, scanChainUserCount, scanChainNumLocs, numScanBus);
                numLocations += scanChainNumLocs;
            }

            if(numLocations > 0) {
                patternBurstResourceSummary.NumLocations = numLocations;
                patternBurstResourceSummary.Comments     = "Main";
                patternBurstResourceSummary.SortOrder    = 1;
                AddPatternBurstResourceSummarySum(patternBurstResourceSummaryVectorMain, patternBurstResourceSummary);
            }

            unsigned int numJmpUsages(patExec->GetJumpTableSizeForSlice(slice));
            if(numJmpUsages > 0) {
                patternBurstResourceSummary.NumLocations = numJmpUsages;
                patternBurstResourceSummary.Comments     = "Jump Micro-instruction Table (max 4)";
                patternBurstResourceSummary.SortOrder    = 2;
                AddPatternBurstResourceSummaryMax(patternBurstResourceSummaryVectorJump, patternBurstResourceSummary);
            }

            if(numScanBus > 0) {
                patternBurstResourceSummary.NumLocations = numScanBus;
                patternBurstResourceSummary.Comments     = "Largest Scan Bus Usage (max 16)";
                patternBurstResourceSummary.SortOrder    = 3;
                AddPatternBurstResourceSummaryMax(patternBurstResourceSummaryVectorScanBus, patternBurstResourceSummary);
            }
        }
    }

    for(auto itr(patternBurstResourceSummaryVectorMain.begin()), etr(patternBurstResourceSummaryVectorMain.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);

    for(auto itr(patternBurstResourceSummaryVectorJump.begin()), etr(patternBurstResourceSummaryVectorJump.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);

    for(auto itr(patternBurstResourceSummaryVectorScanBus.begin()), etr(patternBurstResourceSummaryVectorScanBus.end()); itr != etr; ++itr)
        Ldr.SubmitPatternBurstResourceSummary(*itr);
}

void DMD_BurstLoader::SubmitPatternFreeInfo() const
{
    UTLBurstLoaderSupport Ldr(ID);
    if ( !Ldr.Valid() )
        return;

    DMD_PatternAllocator *PA = DMD_PatternAllocator::Instance();
    if (PA == NULL)
        return;

    UTLBurstLoaderSupport::UTLPatternFreeInfoStruct patternFreeInfo;
    patternFreeInfo.DigitalType = "D96";

    utl_HWAttr hwType = GetDigitalFilter();
    UTLDigitalSliceIter dsIter = Ldr.GetDigitalSliceIter();
    for ( dsIter.Begin(); !dsIter.End(); dsIter++ ) {
        UTLDigitalSlice slice(*dsIter);
        patternFreeInfo.Slice = slice;

        utl_IPinML iPinML = UTL_GetInternalPinML(Ldr.GetPins(slice));
        iPinML.SetFilter(hwType);
        const LTXC::Core::Resource& sliceFilteredRsrc = iPinML.GetFilteredTesterBusResource();
        if (sliceFilteredRsrc.empty())
            continue;

        uint64_t numLocations(PA->GetLargestContigBlock());
        uint64_t userVectorCount(numLocations / slice.GetDataRatio());

        patternFreeInfo.PatternType     = "Logic, Scan (Broadside)";
        patternFreeInfo.UserVectorCount = userVectorCount;
        patternFreeInfo.NumLocations    = numLocations;
        patternFreeInfo.Comments        = "Largest single contiguous block";
        patternFreeInfo.SortOrder       = 1;
        Ldr.SubmitPatternFreeInfo(patternFreeInfo);

        patternFreeInfo.PatternType     = "Scan (Chain)";
        patternFreeInfo.UserVectorCount = userVectorCount * 72;
        patternFreeInfo.NumLocations    = numLocations;
        patternFreeInfo.Comments        = "For a single scan pin";
        patternFreeInfo.SortOrder       = 2;
        Ldr.SubmitPatternFreeInfo(patternFreeInfo);
    }
}

//===================================================================================
// DMD_ScanSupport
// Support class for Scan Pattern load on DMD/DMDx. Contains cached pin direction
// map per loaderid.
//===================================================================================

DMD_ScanSupport::
DMD_ScanSupport(int ldrid):
ID(ldrid), 
_scanPgidToPinTypeDirty(true)
{
}


DMD_ScanSupport::
~DMD_ScanSupport()
{
}


std::map<int, DMD_WFCellType> & DMD_ScanSupport::
GetScanPinTypeLookup()
{
    if (_scanPgidToPinTypeDirty) {
	
        // rebuild the scan pins to pin type map, first get a list of the scan pin
        _scanPgidToPinType.clear();
        int digitalid = UTLTestProgSupport::GetActiveDigitalID();
        DMD_WFCompiler* dmd_wfc = DMD_WFCManager::Instance()->getWFCompiler(digitalid);
        if (dmd_wfc != NULL) {
	    UTLBurstLoaderSupport Ldr(ID);
	    if (Ldr.Valid()) {
		UTLDigitalSliceIter dsIter = Ldr.GetDigitalSliceIter();
		for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
		    PinML scan_pins = Ldr.GetScanPins(*dsIter);
		    utl_IPinML iPins = UTL_GetInternalPinML(scan_pins);
		    utl_HWAttr hwType = GetDigitalFilter();
		    iPins.SetFilter(hwType);
		    utl_IPinMLIter pinItr = iPins.Begin();
		    for (pinItr = iPins.Begin(NO_SITES); !pinItr.End(); pinItr++) {
			int scan_pgid = (*pinItr).GetPgid();
			std::vector<int> gcellids;
			Ldr.GetScanGcellIds(*dsIter, scan_pgid, gcellids);
			DMD_WFCellType pin_type = dmd_wfc->GetPinDirection(scan_pgid, gcellids);
			((DMD_ScanSupport*)this)->_scanPgidToPinType[scan_pgid] = pin_type;
		    }
		}
		_scanPgidToPinTypeDirty = false;
	    }
	}
    }
    return _scanPgidToPinType;
}
    



//===================================================================================
// DMD_ScanSupportManager
// Manager to get the DMD_ScanSupport class based on the LoaderId of the DMD_BurstLoader.
//===================================================================================


DMD_ScanSupportManager::
DMD_ScanSupportManager()
{
}
    
    
DMD_ScanSupportManager::
~DMD_ScanSupportManager()
{
    for (std::vector<DMD_ScanSupport*>::iterator iter(m_Array.begin()); iter != m_Array.end(); ++iter) {
        if (*iter) {
            delete *iter;
        }
    }
    m_Array.clear();
}
 
// returns singleton instance
DMD_ScanSupportManager* DMD_ScanSupportManager::
Instance()
{
    if (m_instance == NULL)
	m_instance = new DMD_ScanSupportManager();
    return m_instance;
}

	    
// get DMD_ScanSupport instance for plvid, or create one if necessary
DMD_ScanSupport * DMD_ScanSupportManager::
GetDMDScanSuppot(int id)
{
    if (id < 0) return NULL;

    if (id >= m_Array.size())
	m_Array.resize(id+1);

    if (m_Array[id] == NULL)
	m_Array[id] = new DMD_ScanSupport(id);

    return m_Array[id];
}

// *****************************************************************************
// *****************************************************************************
void UTLPatAllocStruct::
DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sUTLPatAllocStruct: Id=%12d, RecType=%4d, Loc=%10d, Length=%10d\n", Indent(indent), Id, RecType, Loc, Length);
}

// *****************************************************************************
#define UTL_HEAP_BLOCK          -3
#define UTL_FREE_BLOCK          -2
#define UTL_PMID_BLOCK          -1
#define UTL_PMID_FLAG           0x10000000
#define UTL_PMID_MASK           0x0FFFFFFF


UTLPatBlock::
UTLPatBlock() : Blocks(), PidLookup(), NumVecs(0)
{
}

UTLPatBlock::
UTLPatBlock(const UTLPatBlock &ot) : Blocks(), PidLookup(), NumVecs()
{
    *this = ot;
}

UTLPatBlock::
~UTLPatBlock()
{
    Reset();
}

UTLPatBlock &UTLPatBlock::
operator = (const UTLPatBlock &ot)
{
    Reset();
    Blocks = ot.Blocks;
    PidLookup = ot.PidLookup;
    NumVecs = ot.NumVecs;
    return *this;
}

bool UTLPatBlock::
Config(unsigned int nvecs)
{
    if (nvecs != NumVecs) {
        NumVecs = nvecs;
        Reset();
        return true;
    }
    return false;
}

void UTLPatBlock::
Reset()
{
    PidLookup.clear();
    Blocks.clear();
    UTLPatAllocStruct temp;
    temp.RecType = UTL_HEAP_BLOCK;
    temp.Id = 0;
    temp.Loc = 0;
    temp.Length = NumVecs;
    Blocks.push_back(temp);
}

int UTLPatBlock::
AllocBlock(unsigned int size, int pid, int type, int modulo, bool from_end)
{
    unsigned int target = size + (modulo - 1);
    bool resync_needed = false;
    if (from_end) {
        for (int ii = Blocks.size() - 1; ii >= 0; ii--) {
            UTLPatAllocStruct &rec = Blocks[ii];
            if ((rec.RecType == UTL_FREE_BLOCK || rec.RecType == UTL_HEAP_BLOCK ) && (rec.Length >= target)) {
                unsigned int rlen = size;
                unsigned int next = rec.Loc + rec.Length;
                unsigned int start = next - rlen;
                if ((modulo > 1) && (start % modulo)) {         // open up size for modulo
                    start -= (start % modulo);
                    rlen = next - start;
                }
                int rem = start - rec.Loc;
                if (rem > 0) {                                  // split record into 2 with free block first
                    UTLPatAllocStruct temp;
                    temp.RecType = rec.RecType;  // free or heap
                    temp.Id = 0;
                    temp.Loc = rec.Loc;
                    temp.Length = rem;
                    rec.RecType = type;
                    rec.Id = pid;
                    rec.Loc = start;
                    rec.Length = rlen;
                    Blocks.insert((Blocks.begin() + ii), temp);
                    Resync();
                    return ii + 1;
                }
                else {
                    rec.RecType = type;
                    rec.Id = pid;
                    PidLookup[pid] = ii;
                }
                return ii;
            }
        }
    }
    else {
        for (int ii = 0; ii < Blocks.size(); ii++) {
            UTLPatAllocStruct *rec = &(Blocks[ii]);
            if ((rec -> RecType == UTL_FREE_BLOCK || rec -> RecType == UTL_HEAP_BLOCK)  && (rec -> Length >= target)) {

                if ((modulo > 1) && (rec -> Loc % modulo)) {            // split out non modulo vectors into a separate block
                    int adjust = modulo - (rec -> Loc % modulo);
                    UTLPatAllocStruct temp;
                    temp.RecType = UTL_FREE_BLOCK;
                    temp.Id = 0;
                    temp.Loc = rec -> Loc;
                    temp.Length = adjust;
                    rec -> Loc += adjust;
                    rec -> Length -= adjust;
                    resync_needed = true;
                    Blocks.insert((Blocks.begin() + ii), temp);
                    ii++;
                    rec = &(Blocks[ii]);
                }
                if ((rec -> Length - size) > 0) {
		    // split block into new block, followed by split free block
                    UTLPatAllocStruct temp;
                    temp.RecType = type;
                    temp.Id = pid;
                    temp.Loc = rec -> Loc;
                    temp.Length = size;
                    rec -> Loc += size;
                    rec -> Length -= size;
                    resync_needed = true;
                    Blocks.insert((Blocks.begin() + ii), temp);
                }
                else {
                    rec -> RecType = type;
                    rec -> Id = pid;
                    if (resync_needed == false)
                        PidLookup[pid] = ii;
                }
                if (resync_needed)
                    Resync();
                return ii;
            }
        }
    }
    return -1;
}

bool UTLPatBlock::
DeallocBlock(int pid)
{
    if (pid > 0) {
        map<int, int>::iterator iter = PidLookup.find(pid);
        if (iter != PidLookup.end()) {
            int loc = iter -> second;
            if ((loc >= 0) && (loc < Blocks.size())) {
                PidLookup.erase(iter);
                UTLPatAllocStruct &rec = Blocks[loc];
                rec.RecType = UTL_FREE_BLOCK;
                rec.Id = 0;
                bool do_resync = false;
                if (loc < (Blocks.size() - 1)) {
                    UTLPatAllocStruct &arec = Blocks[loc + 1];
                    if (arec.RecType == UTL_FREE_BLOCK || arec.RecType == UTL_HEAP_BLOCK) {       // need to merge two free blocks together
			rec.RecType = arec.RecType;
                        rec.Length += arec.Length;
                        vector<UTLPatAllocStruct>::iterator it2 = Blocks.begin() + (loc + 1);
                        Blocks.erase(it2);
                        do_resync = true;
                    }
                }
                if (loc > 0) {
                    UTLPatAllocStruct &prec = Blocks[loc - 1];
                    if (prec.RecType == UTL_FREE_BLOCK || prec.RecType == UTL_HEAP_BLOCK) {       // need to merge two free blocks together
                        prec.Length += rec.Length;
                        vector<UTLPatAllocStruct>::iterator it2 = Blocks.begin() + loc;
                        Blocks.erase(it2);
                        do_resync = true;
                    }
                }
                if (do_resync)
                    Resync();
                return true;
            }
        }
    }
    return false;
}

void UTLPatBlock::
Resync()
{
    PidLookup.clear();
    int size = Blocks.size();
    for (int ii = 0; ii < size; ii++) {
        UTLPatAllocStruct &rec = Blocks[ii];
        if (rec.Id > 0)
           PidLookup[rec.Id] = ii;
    }
}

const UTLPatAllocStruct *UTLPatBlock::
FindBlock(int pid) const
{
    if (pid > 0) {
        map<int, int>::const_iterator iter = PidLookup.find(pid);
        if (iter != PidLookup.end()) {
            int loc = iter -> second;
            if ((loc >= 0) && (loc < Blocks.size()))
                return &(Blocks[loc]);
        }
    }
    return NULL;
}

const UTLPatAllocStruct *UTLPatBlock::
FindBlockByLoc(unsigned int loc) const
{
    int size = Blocks.size();
    for (int ii = 0; ii < size; ii++) {
        const UTLPatAllocStruct &rec = Blocks[ii];
        if ((loc >= rec.Loc) && (loc < (rec.Loc + rec.Length)))
            return &rec;
    }
    return NULL;
}

unsigned int UTLPatBlock::
GetSize() const
{
    return NumVecs;
}

unsigned int UTLPatBlock::
GetFreeSize() const
{
    unsigned int num = NumVecs;
    int size = Blocks.size();
    for (int ii = 0; ii < size; ii++) {
        const UTLPatAllocStruct &rec = Blocks[ii];
        if (rec.RecType >= -1)
           num -= rec.Length;
    }
    return num;
}

unsigned int UTLPatBlock::
GetLargestContigBlock() const
{
    unsigned int num = 0;
    int size = Blocks.size();
    for (int ii = 0; ii < size; ii++) {
        const UTLPatAllocStruct &rec = Blocks[ii];
        if ((rec.RecType == UTL_FREE_BLOCK || rec.RecType == UTL_HEAP_BLOCK) && (rec.Length > num))
           num = rec.Length;
    }
    return num;
}

int UTLPatBlock::
GetNumBlocks() const
{
    return Blocks.size();
}

const UTLPatAllocStruct *UTLPatBlock::
GetBlock(int index) const
{
    if ((index >= 0) && (index < Blocks.size()))
        return &(Blocks[index]);
    return NULL;
}

void UTLPatBlock::
DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of UTLPatBlock::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sNumVecs=%d\n", Indent(indent+1), NumVecs);
    fprintf(fp, "%sBlocks.size()=%zd\n", Indent(indent+1), Blocks.size());
    for (int index = 0; index < Blocks.size(); ++index) {
        const UTLPatAllocStruct *UTLPatBlock = GetBlock(index);
        if(UTLPatBlock != NULL)
            UTLPatBlock->DebugDump(fp, indent+2);
    }
    fprintf(fp, "%sPidLookup.size()=%zd\n", Indent(indent+1), PidLookup.size());
    for (auto itr(PidLookup.begin()), etr(PidLookup.end()); itr != etr; ++itr) {
        fprintf(fp, "%s[%12d] = %d\n", Indent(indent+2), itr->first, itr->second);
    }
    fprintf(fp, "%sEnd of UTLPatBlock::DebugDump()\n", Indent(indent));
}

// *****************************************************************************

UTLPatAllocator::
UTLPatAllocator() : Mem(), Groups(), GroupLookup(), UsedVecsDirty(true), UsedPatternVecs(0)
{
}

UTLPatAllocator::
UTLPatAllocator(const UTLPatAllocator &ot) : Mem(), Groups(), GroupLookup()
{
    *this = ot;
}

UTLPatAllocator::
~UTLPatAllocator()
{
    Reset();
}

UTLPatAllocator &UTLPatAllocator::
operator = (const UTLPatAllocator &ot)
{
    Mem = ot.Mem;
    Groups = ot.Groups;
    GroupLookup = ot.GroupLookup;
    UsedVecsDirty = ot.UsedVecsDirty;
    UsedPatternVecs = ot.UsedPatternVecs;
    return *this;
}

void UTLPatAllocator::
Config(unsigned int nvecs)
{
    if (Mem.Config(nvecs))
        Reset();
}

void UTLPatAllocator::
Reset()
{
    Mem.Reset();
    Groups.clear();
    GroupLookup.clear();
    UsedVecsDirty = true;
    UsedPatternVecs = 0;
}

bool UTLPatAllocator::
AllocPid(unsigned int size, int pid, int type, int modulo, bool from_end, int pmid)
{
    if (pmid > 0) {
        map<int, int>::iterator iter = GroupLookup.find(pmid);
        if (iter == GroupLookup.end())          // block not created yet
            return false;
        int pos = GroupLookup[pmid];
        if ((pos >= 0) && (pos < Groups.size())) {
            int loc = Groups[pos].AllocBlock(size, pid, type, modulo, from_end);
	    if (loc > 0)
		UsedVecsDirty = true;
            return (loc >= 0) ? true : false;
        }
        return false;
    }
    int loc = Mem.AllocBlock(size, pid, type, modulo, from_end);
    if (loc > 0)
	UsedVecsDirty = true;
    return (loc >= 0) ? true : false;
}

bool UTLPatAllocator::
AllocPmid(unsigned int size, int pmid, int modulo, bool from_end)
{
    if (pmid > 0) {                             // part of a group
        map<int, int>::iterator iter = GroupLookup.find(pmid);
        if (iter == GroupLookup.end()) {                // block not created yet
            int loc = Mem.AllocBlock(size, pmid | UTL_PMID_FLAG, UTL_PMID_BLOCK, modulo, from_end);
            if (loc < 0)
                return false;
            UTLPatBlock PBlock;
            PBlock.Config(size);
            int pos = Groups.size();
            Groups.push_back(PBlock);
            GroupLookup[pmid] = pos;
            return true;
        }
    }
    return false;
}

bool UTLPatAllocator::
DeallocPid(int pid)
{

    // delloc the pid, first try the main memory blocks.
    bool pidDellocated = false;
    pidDellocated = Mem.DeallocBlock(pid);
    if (pidDellocated == false) {
	// not found in main memory, deallocate pid from pmid block
	for (int ii = 0; ii < Groups.size() && pidDellocated == false; ii++) {
	   pidDellocated = Groups[ii].DeallocBlock(pid);
	}
    }
    if (pidDellocated)
	UsedVecsDirty = true;
    return pidDellocated;
}

bool UTLPatAllocator::
DeallocPmid(int pmid)
{
    if (Mem.DeallocBlock(pmid | UTL_PMID_FLAG)) {
        map<int, int>::iterator iter = GroupLookup.find(pmid);
        if (iter != GroupLookup.end()) {
            int loc = GroupLookup[pmid];
            if ((loc >= 0) && (loc < Groups.size())) {
                Groups[loc].Reset();
            }
            GroupLookup.erase(iter);
        }
        return true;
    }
    return false;
}

bool UTLPatAllocator::
GetPidInfo(int pid, unsigned int &loc, unsigned int &len) const
{
    const UTLPatAllocStruct *rec = Mem.FindBlock(pid);
    if (rec != NULL) {
        loc = rec -> Loc;
        len = rec -> Length;
        return true;
    }
    for (int ii = 0; ii < Groups.size(); ii++) {
        rec = Groups[ii].FindBlock(pid);
        if (rec != NULL) {
            for (map<int, int>::const_iterator it1 = GroupLookup.begin(); it1 != GroupLookup.end(); ++it1) {
                if (it1 -> second == ii) {
                    const UTLPatAllocStruct *brec = Mem.FindBlock(it1 -> first | UTL_PMID_FLAG);
                    if (brec != NULL) {
                        loc = brec -> Loc + rec -> Loc;
                        len = rec -> Length;
                        return true;
                    }
                }
            }
        }
    }
    loc = 0;
    len = 0;
    return false;
}

bool UTLPatAllocator::
GetPmidInfo(int pmid, unsigned int &loc, unsigned int &len) const
{
    const UTLPatAllocStruct *rec = Mem.FindBlock(pmid | UTL_PMID_FLAG);
    if (rec != NULL) {
        loc = rec -> Loc;
        len = rec -> Length;
        return true;
    }
    loc = 0;
    len = 0;
    return false;
}

int UTLPatAllocator::
FindPid(unsigned int loc, unsigned int &offset) const
{
    const UTLPatAllocStruct *rec = Mem.FindBlockByLoc(loc);
    if (rec != NULL) {
        if (rec -> Id & UTL_PMID_FLAG) {
            map<int, int>::const_iterator iter = GroupLookup.find(rec -> Id & UTL_PMID_MASK);
            if (iter != GroupLookup.end()) {
                int gloc = iter -> second;
                if ((gloc >= 0) && (gloc < Groups.size())) {
                    unsigned loc_in_pmid = loc - rec -> Loc;
                    const UTLPatAllocStruct *rec2 = Groups[gloc].FindBlockByLoc(loc_in_pmid);
                    if (rec2 != NULL) {
                        offset = loc_in_pmid - rec2 -> Loc;
                        return rec2 -> Id;
                    }
                }
            }
            offset = 0;
            return false;
        }
        offset = loc - rec -> Loc;
        return rec -> Id;
    }
    offset = 0;
    return 0;
}

unsigned int  UTLPatAllocator::
GetPatternVecsUsed()
{
    if (UsedVecsDirty ) {
	// determine the number pattern vector used.
	UsedPatternVecs = 0;
	int numMemBlocks = Mem.GetNumBlocks();
	for (int blockNum = 0; blockNum < numMemBlocks; blockNum++){
	    unsigned int decrementSize = 0;
	    const UTLPatAllocStruct* block = Mem.GetBlock(blockNum);
	    unsigned int blockSize = block->Length;
	    if (block->RecType == UTL_PMID_BLOCK) {
		// possbily adjust the size
		int groupLoc = -1;
		if (blockNum ==  0 || blockNum+1 < numMemBlocks || blockNum == numMemBlocks-1) {
		    // get the groupLoc when this pmid block is contained.
		    map<int, int>::const_iterator iter = GroupLookup.find(block->Id & UTL_PMID_MASK);
		    if (iter != GroupLookup.end()) {
			groupLoc = iter -> second;
			if ((groupLoc < 0) && (groupLoc > Groups.size())) 
			    groupLoc = -1;
		    }
		}
			
		if (blockNum == 0 && groupLoc >= 0) {
		    // first block in memory, check first block in pmid to see if it is free
		    const UTLPatAllocStruct* pmid_block = Groups[groupLoc].GetBlock(0);
		    if (pmid_block->RecType == UTL_FREE_BLOCK || pmid_block->RecType == UTL_HEAP_BLOCK)
			decrementSize = pmid_block->Length;
		}

		if (blockNum+1 < numMemBlocks || blockNum == numMemBlocks -1 && groupLoc >= 0) {
		    // check to see if the block is either followed by a head block or is the last block
		    bool checkLastPmidBlock = (blockNum == numMemBlocks -1) ? true : false;
		    if (checkLastPmidBlock == false && blockNum+1 < numMemBlocks) {
			// check to see if block is followed by a heap block.
			const UTLPatAllocStruct* nextBlock = Mem.GetBlock(blockNum+1);
			if (nextBlock->RecType == UTL_HEAP_BLOCK) {
			    checkLastPmidBlock = true;
			}
		    }
		    if (checkLastPmidBlock) {
			//check to see if last block in pmid block is free
			int numPmidBlocks = Groups[groupLoc].GetNumBlocks();
			if (!(groupLoc == 0 && numPmidBlocks ==1)) {
			    const UTLPatAllocStruct* pmid_block = Groups[groupLoc].GetBlock(numPmidBlocks-1);
			    if (pmid_block->RecType == UTL_FREE_BLOCK || pmid_block->RecType == UTL_HEAP_BLOCK)
				decrementSize = pmid_block->Length;
			}
		    }
		}
	    }
	    if (block->RecType == UTL_HEAP_BLOCK)
		continue;

	    UsedPatternVecs += (blockSize - decrementSize);
	}
	UsedVecsDirty =false;
	
    }
    return UsedPatternVecs;
}


unsigned int UTLPatAllocator::
GetSize() const
{
    return Mem.GetSize();
}


unsigned int UTLPatAllocator::
GetFreeSize() const
{
    return Mem.GetFreeSize();
}


unsigned int UTLPatAllocator::
GetLargestContigBlock() const
{
    return Mem.GetLargestContigBlock();
}



void UTLPatAllocator::
DebugDump(FILE* fp, int indent) const
{
    fprintf(fp, "%sStart of UTLPatAllocator::DebugDump()\n", Indent(indent));
    fprintf(fp, "%sMem:\n", Indent(indent+1));
    Mem.DebugDump(fp, indent+2);
    fprintf(fp, "%sGroups.size() = %zd\n", Indent(indent+1), Groups.size());
    for (auto itr(Groups.begin()), etr(Groups.end()); itr != etr; ++itr) {
        itr->DebugDump(fp, indent+2);
    }
    fprintf(fp, "%sGroupLookup.size(): %zd\n", Indent(indent+1), GroupLookup.size());
    for (auto itr(GroupLookup.begin()), etr(GroupLookup.end()); itr != etr; ++itr) {
        fprintf(fp, "%s[%4d] = %d\n", Indent(indent+2), itr->first, itr->second);
    }
    fprintf(fp, "%sEnd of UTLPatAllocator::DebugDump()\n", Indent(indent));
}
