// ****************************** Unison ***************************************
// Dlog.cpp
// Source for delay and dlog functions
// ****************************** Unison ***************************************
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>

#include <UtlDatalogMethod.h>
#include <UtlDatalogData.h>
#include <utl_LimitStruct.h>
#include <cmath>
#include "RunTimeData.hxx"
#include "UTL_LimitTable.h"
#include "UTL_UTest.h"
#include <boost/typeof/typeof.hpp>
#include <boost/container/flat_map.hpp>
#include <MtStack.h>
#include <array>

#include "ProgramEvents.h"

// TODO: libvars needs to be cleaned up and compilable with -Wall
// currently it is not, so we need to ignore some warnings to use VarInternals.h
// which is needed for GetSiteValue
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wreorder"
#include <VarInternals.h>

// Lines added to support summary BIFs: OutputSummary, SummaryEvent, EndOfLotEvent, EndOfWaferEvent
// Following functions (called from summary BIFs) are defined in /vobs/src/exec/ghost/exec_datalog.cxx
extern void ev_summary_event (ev_summary_param1 summary_opt, bool unload);
extern void ev_end_of_lot_event();
extern void ev_end_of_wafer_event();
extern void ev_end_test_event (const char *);

using namespace UTL;

namespace UTL {
  UTL_DLOG DLOG; // useless since all methods are static be still define for completeness
}

namespace {
    // Converted NumTestsExecuted from straight SV to a cached std::vector<unsigned> with dirty system and update upon read. This
    // reduced the service by a factor of 50.
    UnsignedM NumTestsExecuted;
    static std::array<unsigned, MAX_SUPPORTED_SITES> VNumTestsExecuted;
    static uint64_t VTransactionCountWrite = 1;
    static uint64_t VTransactionCountRead = 0;

    void incNumTestsExecuted()
    {
        int nsites = 0;
        const SITE *sites = utl_Sites::GetActiveSites(nsites);
        for (int si = 0; si < nsites; ++si)
            ++VNumTestsExecuted[sites[si]];
        ++VTransactionCountWrite;
    }
}

UnsignedM UTL_DLOG::GetNumTestsExecuted()
{
    if (VTransactionCountWrite != VTransactionCountRead) {
        int nsites = 0;
        const SITE *sites = utl_Sites::GetSelectedSites(nsites);
        for (int si = 0; si < nsites; ++si)
            NumTestsExecuted[sites[si]] = VNumTestsExecuted[sites[si]];
        VTransactionCountRead = VTransactionCountWrite;
    }
    return NumTestsExecuted;
}

void UTL_ResetDlogNumTestsExecuted() { 
    NumTestsExecuted = 0;
    int nsites = 0;
    const SITE *sites = utl_Sites::GetLoadedSites(nsites);
    for (int si = 0; si < nsites; ++si)
        VNumTestsExecuted[sites[si]] = 0;
    VTransactionCountWrite = 0;
    VTransactionCountRead = 0;
}

// *****************************************************************************

int *UTL_GetInternalMemory(IntS1D &var, int &num_elements);
const int *UTL_GetInternalMemory(const IntS1D &var, int &num_elements);
unsigned *UTL_GetInternalMemory(UnsignedS1D &var, int &num_elements);
const unsigned *UTL_GetInternalMemory(const UnsignedS1D &var, int &num_elements);
double *UTL_GetInternalMemory(FloatS1D &var, int &num_elements);
const double *UTL_GetInternalMemory(const FloatS1D &var, int &num_elements);


// *****************************************************************************
// ev_ProcessPerSiteFails - For performance reasons this routine goes through multiple Value tests per site
// and processes the failing sites (used by FailBin and Datalog) and the ORFail as needed. The caller is
// templated where these are processed as exceptions so the UTL_GetInternalMemory back door could be used.

template<class VPT, class LPT>
TM_RESULT processPerSiteFails(const VPT *VA, const LPT *LL, const LPT *LH,
                              int &nelems, int &dummy1, int &dummy2, SV_TYPE type,
                              BoolS1D &ORFail, const std::vector<int> &nullPinMap,
                              bool ex_pass, EnumS1DRef<TM_RESULT> &DLRes)
{
    if (!VA)
        return TM_NOTEST;

    TM_RESULT ret = TM_PASS;
    int  dummy3 = nelems;
    int  *DR    = UTL_GetInternalMemory(reinterpret_cast<IntS1D &>(DLRes), dummy3);
    if ((dummy1 == 0 || dummy1 == nelems) &&
        (dummy2 == 0 || dummy2 == nelems) && dummy3 == nelems) {
        bool doOR = (ORFail == UTL_VOID) ? false : true;
        bool hasNullPin = !nullPinMap.empty();
        int  notests = 0;
        if (ex_pass) {
            for (int ii = 0; ii < nelems; ii++) {
                if (VA[ii] == UTL_VOID_VALUE ||
                    ((LL == NULL || LL[ii] == UTL_VOID_VALUE) &&
                     (LH == NULL || LH[ii] == UTL_VOID_VALUE)))
                    ++notests;
                else if ((type == SV_FLOAT && (std::isnan(VA[ii]) || VA[ii] == UTL_FAIL_VALUE)) ||
                         (LL != NULL && LL[ii] != UTL_VOID_VALUE && VA[ii] < LL[ii]) ||
                         (LH != NULL && LH[ii] != UTL_VOID_VALUE && VA[ii] > LH[ii])) {
                    DR[ii] = UTL::TM_FAIL;
                    if (doOR)
                        ORFail[hasNullPin ? nullPinMap[ii] : ii] = true;
                    ret = TM_FAIL;
                }
            }
        }
        else {
            for (int ii = 0; ii < nelems; ii++) {
                if (VA[ii] == UTL_VOID_VALUE ||
                    ((LL == NULL || LL[ii] == UTL_VOID_VALUE) &&
                     (LH == NULL || LH[ii] == UTL_VOID_VALUE)))
                    ++notests;
                else if (type == SV_FLOAT && VA[ii] == UTL_FAIL_VALUE)
                    continue;
                else if ((type == SV_FLOAT && std::isnan(VA[ii])) ||
                         ((LL == NULL || LL[ii] == UTL_VOID_VALUE || VA[ii] >= LL[ii]) &&
                          (LH == NULL || LH[ii] == UTL_VOID_VALUE || VA[ii] <= LH[ii]))) {
                    DR[ii] = UTL::TM_FAIL;
                    if (doOR)
                        ORFail[hasNullPin ? nullPinMap[ii] : ii] = true;
                    ret = TM_FAIL;
                }
            }
        }
        if (notests == nelems) { // all results are NOTEST
            for (int ii = 0; ii < nelems; ++ii)
                DR[ii] = TM_NOTEST;
            return TM_NOTEST;
        }
    }

    return ret;
}

template<class VT, class LT>
TM_RESULT ev_ProcessPerSiteFails(const VT &Val, const LT &LoLim, const LT &HiLim,
                                 BoolS1D &ORFail, const std::vector<int> &nullPinMap,
                                 bool ex_pass, EnumS1DRef<TM_RESULT> DLRes)
{
    if (Val == UTL_VOID || (LoLim == UTL_VOID && HiLim == UTL_VOID)) {
        DLRes = TM_NOTEST;
        return TM_NOTEST;
    }

    int nelems, dummy1 = 0, dummy2 = 0;
    return processPerSiteFails(UTL_GetInternalMemory(Val, nelems),
                               (LoLim != UTL_VOID ? UTL_GetInternalMemory(LoLim, dummy1) : 0),
                               (HiLim != UTL_VOID ? UTL_GetInternalMemory(HiLim, dummy2) : 0),
                               nelems, dummy1, dummy2, UTL_SV_Helpers::GetVarType(Val),
                               ORFail, nullPinMap, ex_pass, DLRes);
}

// *****************************************************************************

void AccumResult(TMResultM &Res, const TMResultM &Add)
{
    if ((Add != UTL_VOID) && (Add != UTL::TM_PASS)) { 	// Used to use Add.AnyEqual but that causes an EnumM to be created as the native type is not supported
        int nsites = 0;
        const SITE *sites = utl_Sites::GetActiveSites(nsites);
        for (int si = 0; si < nsites; ++si)
            if (Add[sites[si]] == UTL::TM_FAIL)
                Res[sites[si]] = UTL::TM_FAIL;
    }
}

static inline int          getVal(const IntS      &val) { return (int)val; }
static inline unsigned int getVal(const UnsignedS &val) { return (unsigned int)val; }
static inline double       getVal(const FloatS    &val) { return (double)val; }

static inline utl_LimitStruct *getLimitStruct(const LimitStruct &limits)
{
    return static_cast<utl_LimitStruct *>
                     (utl_ObjectAccessor::instance().GetHdr(limits).LO.Ptr);
}

static inline bool isNullPinType(const PinML &pins)
{
    int numPins = pins.GetNumPins();
    if (numPins > 0) {
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        if (ipins.Valid()) {
            SITE firstSite = utl_Sites::GetFirstActiveSite();
            for (int idx = 0; idx < numPins; ++idx) {
                if (ipins.GetPinRec(firstSite, idx).GetResource() >= 0) // if not NULL_PIN
                    return false;
            }
            return true; // all pin types are NULL_PIN
        }
    }
    return false;

}

static inline int getNullPins(const PinML &pins, std::vector<int> &nullPins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    if (ipins.Valid()) {
        SITE firstSite = utl_Sites::GetFirstActiveSite();
        int  numPins   = pins.GetNumPins();
        for (int idx = 0; idx < numPins; ++idx) {
            if (ipins.GetPinRec(firstSite, idx).GetResource() < 0) // if NULL_PIN
                nullPins.push_back(idx);
        }
    }
    return nullPins.size();
}

template <class VT>
static inline bool isValid(const VT &val)
{
    return (val != UTL_VOID && val != UTL_VOID_VALUE);
}

static inline bool verifyBin(const BaseSymbol *bin)
{
    // if verify bin is required, check that we have a valid fail bin specified
    if (EV_CURTP->GetVerifyBinMode() && !bin) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "A valid bin must be specified when VerifyBin mode is active.");
        return false;
    }
    return true;
}

static inline bool isFailBin(BaseSymbol *bin)
{
    return (static_cast<EVO_Bin *>(bin)->GetBinType() == EVB_FAIL);
}

static inline bool isPassBin(BaseSymbol *bin)
{
    return (static_cast<EVO_Bin *>(bin)->GetBinType() == EVB_PASS);
}

static void executeBin(BaseSymbol *bin, ev_SiteInfo &sites)
{
    ev_SiteInfo savedSites  = EV_CURTP->GetEnabledSites();
    ev_SiteInfo savedActive = EV_CURTP->GetActiveSites();
    EV_CURTP->GetEnabledSites().SetSite(sites);
    bin->Execute();
    EV_CURTP->GetEnabledSites().SetSite(savedSites);
    EV_CURTP->GetActiveSites().SetSite(savedActive); // this has to be done after restoring Enabled sites
}


static Expr* GetLowLimitExpr(const LimitStruct limit, int index)
{
    // local LimitStruct is not supported.

    utl_LimitStruct *utlLimit = getLimitStruct(limit);
    if (utlLimit != NULL) {
        UTL_LimitStruct *UTLLimit = utlLimit->GetLimitStruct();
        if (UTLLimit != NULL) {
            return UTLLimit->GetLowLimit(index);
        }
    }
    return NULL;
}

static Expr* GetHighLimitExpr(const LimitStruct &limit, int index)
{
    // local LimitStruct is not supported.

    utl_LimitStruct *utlLimit = getLimitStruct(limit);
    if (utlLimit != NULL) {
        UTL_LimitStruct *UTLLimit = utlLimit->GetLimitStruct();
        if (UTLLimit != NULL) {
            return UTLLimit->GetHighLimit(index);
        }
    }
    return NULL;
}

static Expr* GetQALowLimitExpr(const LimitStruct &limit)
{
    // local LimitStruct is not supported.

    utl_LimitStruct *utlLimit = getLimitStruct(limit);
    if (utlLimit != NULL) {
        UTL_LimitStruct *UTLLimit = utlLimit->GetLimitStruct();
        if (UTLLimit != NULL) {
            return UTLLimit->GetQALowLimit();
        }
    }
    return NULL;
}

static Expr* GetQAHighLimitExpr(const LimitStruct &limit)
{
    // local LimitStruct is not supported.

    utl_LimitStruct *utlLimit = getLimitStruct(limit);
    if (utlLimit != NULL) {
        UTL_LimitStruct *UTLLimit = utlLimit->GetLimitStruct();
        if (UTLLimit != NULL) {
            return UTLLimit->GetQAHighLimit();
        }
    }
    return NULL;
}

// For type double need the scale if given for expression values.
static bool GetScaleFromUnits(const StringS &units, double &scale)
{
    if (units.Valid()) {
        const char* cstr = static_cast<const char*>(units);
        if (!cstr || (cstr[0] == '\0') || (cstr[0] == '='))
            return false;

        // user defined units
        UTL_UserDefinedUnit *userUnit = EV_CURTP->GetUserDefinedUnit(cstr);
        if (userUnit) {
            scale = userUnit->getScale();
            return (scale != 1.0);
        }
        if (isSystemDefinedUnit(cstr, &scale)) {
            return (scale != 1.0);
        }
    }
    return false;
}


// only works single value epxressions (not EXPR_ARRAY)
static bool limitTypeValid(const ExprFundementalType LimType)
{
    bool res = false;
    switch (LimType) {
    case EXPR_REAL:
    case EXPR_ANY_REAL:
    case EXPR_INTEGER:
    case EXPR_UNSIGNED:
        res = true;
        break;
    default:
        res = false;
        break;
    }
    return res;
}

// only works single value epxressions (not EXPR_ARRAY)
static SV_TYPE translateExprType(const ExprFundementalType &Type)
{
    SV_TYPE sv_type = SV_TYPE_NONE;
    switch (Type) {
    case EXPR_REAL:
    case EXPR_ANY_REAL:
        sv_type = SV_FLOAT;
        break;
    case EXPR_INTEGER:
        sv_type = SV_INT;
        break;
    case EXPR_UNSIGNED:
        sv_type = SV_UINT;
        break;
    default:
        sv_type = SV_TYPE_NONE;
    }
    return sv_type;
}

#if 0
static bool isLocalLimitStruct(const LimitStruct &limits)
{
    utl_LimitStruct *utlLimit = getLimitStruct(limits);
    if (utlLimit != NULL) {
        if (utlLimit->GetLocal() != NULL)
            return true;
    }
    return false;
}
#endif


static bool GetGuardBands(const LimitStruct &limit, double &loGB, double &hiGB)
{
    bool applyGB = false;
    loGB = 0.0;
    hiGB = 0.0;
    UTL_LimitStruct *UTLLimit = NULL;
    utl_LimitStruct *utlLimit = getLimitStruct(limit);
    if (utlLimit != NULL) {
        UTLLimit = utlLimit->GetLimitStruct();
    }
    if (UTLLimit != NULL) {
        const UTL_LimitTable *limitTable = UTLLimit->GetParent();
        if (limitTable != NULL)
            applyGB = limitTable->GuardBandApplied();
    }
    if (applyGB) {
        const FloatArray *loArr = UTLLimit->GetLowGuardBand();
        const FloatArray *hiArr = UTLLimit->GetHighGuardBand();
        if (loArr != NULL) {
            loGB = loArr->GetData(0);
        }
        if (hiArr != NULL) {
             hiGB = hiArr->GetData(0);
        }
    }
    return applyGB;
}

static double GetExprValue(const Expr* expr,
                       const ev_SiteNumber site,
                       const ExprFundementalType limType,
                       const bool gbValid,
                       const bool subtractGB,
                       const double guardband,
                       const bool scaleValid,
                       const double scale)
{
    if (expr == NULL) return TR_NO_FLOAT;

    double val = expr->GetValue(site);
    if (val == TR_NO_FLOAT)  return val;

    if (gbValid && (guardband != 0)) {
        if (subtractGB) val -= guardband;
        else            val += guardband;
    }
    if (scaleValid) {
        if ((limType == EXPR_REAL) || (limType == EXPR_ANY_REAL))
            val *= scale;
    }
    return val;
}

static void DL_RegisterTestNumbers(int TestNum, LimitStruct *Limits)
{
    UUT_Block *block = ev_RunTime.GetActiveTestBlock();
    if (block != NULL) {
        UTL_UTest* utest = block->GetParent();
        if (utest != NULL) {
            int block_index = block->GetBlockNumber();

            utest->RegisterTestNumber(block_index, TestNum, (Limits ? getLimitStruct(*Limits) : 0));
        }
    }
}



static UTL::ShmooData::VALUE_TYPE getShmooDataValueType(SV_TYPE svType, SV_CONFIG svConfig)
{
    UTL::ShmooData::VALUE_TYPE ltype = UTL::ShmooData::VALUE_INVALID;
    switch (svType) {
    case SV_INT:
        if (SV_SCALAR_M == svConfig)
            ltype = UTL::ShmooData::VALUE_IntM;
        else if (SV_ARRAY_M1D == svConfig)
            ltype = UTL::ShmooData::VALUE_IntM1D;
        break;
    case SV_UINT:
        if (SV_SCALAR_M == svConfig)
            ltype = UTL::ShmooData::VALUE_UnsignedM;
        else if (SV_ARRAY_M1D == svConfig)
            ltype = UTL::ShmooData::VALUE_UnsignedM1D;
        break;
    case SV_FLOAT:
        if (SV_SCALAR_M == svConfig)
            ltype = UTL::ShmooData::VALUE_FloatM;
        else if (SV_ARRAY_M1D == svConfig)
            ltype = UTL::ShmooData::VALUE_FloatM1D;
        break;
    case SV_ENUM:
        if (SV_SCALAR_M == svConfig)
            ltype = UTL::ShmooData::VALUE_TMResultM;
        else if (SV_ARRAY_M1D == svConfig)
            ltype = UTL::ShmooData::VALUE_TMResultM1D;
        break;
    default:
        break;
    };

    return ltype;
}

static bool utl_LogCharResults(const PinML& pins, const BasicVar& value, const StringS& units, const StringS& enableName, const StringS& logName)
{
    // std::cout << "enableName: " << enableName << "  logName: " << logName << std::endl;
    bool result = false;
    if (false == RunTimeCache::GetCharacterizationResultEnable(enableName)) return result;
    if (logName.Length() <= 0 ) return result;  // if an empty name is passed in then don't know where to log.
    UTLDatalogMethod::CHARACTERIZATION_MODE mode =  UTLDatalogMethod::GetCharacterizationMode();
    if (UTLDatalogMethod::CHARACTERIZATION_OFF == mode) return result;
    UTL::ShmooData *shmooData = UTLDatalogMethod::GetShmooData();
    if (NULL == shmooData) return result;

    SV_TYPE ltype = UTL_SV_Helpers::GetVarType(value);
    SV_CONFIG lconfig = UTL_SV_Helpers::GetVarConfig(value);
    UTL::ShmooData::VALUE_TYPE stype = getShmooDataValueType(ltype, lconfig);

    unsigned id = std::numeric_limits<unsigned>::max();  // MAX_UNSIGNED Sean said to use exactly like this.
    if (UTLDatalogMethod::CHARACTERIZATION_LEARN == mode) {
        id = shmooData->AddResult(logName, stype);
        shmooData->SetPins(id, pins);
        if (units.Valid() && (ShmooData::VALUE_FloatM == stype))
            shmooData->SetResultUnits(id, units);
    }
    else if (UTLDatalogMethod::CHARACTERIZATION_EXECUTE == mode) {
        id = shmooData->GetResultIndex(logName);
    }

    if (id != std::numeric_limits<unsigned>::max()) {
        shmooData->SetValue(id, value);
        result = true;
    }
    return result;
}

// *****************************************************************************
// Single value with single limit


namespace
{
    template<class T>
    std::pair<bool, typename T::type> GetSiteValue(T const & var, UTL::SITE site)
    {
        std::pair<bool, typename T::type> ret { false, 0 };

        static_assert(T::CFG == UTL::SV_SCALAR_M, "This function only supports M variables currently");
        static_assert(
            T::TYPE == UTL::SV_INT ||
            T::TYPE == UTL::SV_UINT ||
            T::TYPE == UTL::SV_FLOAT,
            "This function only supports Int, Unsigned, and Float variables currently");

        auto mptr = static_cast<const utl_BasicM<T::TYPE>*>(UTL_SV_Helpers::GetPointer(var));
        if (!mptr) return ret;
        auto sptr = reinterpret_cast<const utl_SInHdr<T::TYPE>*>(mptr->GetSiteHdr(site));
        if (!sptr || sptr->IsVoid()) return ret;

        ret.second = sptr->Val();
        ret.first = ret.second != UTL::UTL_VOID_VALUE;

        return ret;
    }
}

enum IDType { MinorIDType, IncMinorIDType, TestNumType };


// *****************************************************************************
template <class VT>
void utl_DoDatalogValue(const PinML &Pins,
                        const VT &Val,
                        const BasicVar &LimLo,
                        const BasicVar &LimHi,
                        const StringS &Units,
                        const StringS &Comment,
                        const BoolS &EnaDL,
                        const int TestNum,
                        const bool HasFails,
                        const TMResultM &Res,
                        int LSId = -1)
{
    // Do the actual single value datalogging.
    StringS TestText = Comment;
    bool need_test_text = true;
    // Use a lambda to reduce copy/paste code
    auto fillTestText = [&](){
        if (!need_test_text)
            return;
        std::string str;
        UTLTsrDatabase::DefaultTestText((const char *)Comment, str);
        TestText = str.c_str();
        need_test_text = false;
    };

    bool uiiEnabled = LTXC::Uxi::isDatalogSubscribed();
    bool datalogEnabled = false;
    if (EnaDL == true)
    {
        incNumTestsExecuted(); // Always increment this if EnaDL is set to true - see DLOG.GetNumTestsExecuted doxygen

        bool is_on = false, is_fail = false;
        UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
        datalogEnabled = is_on || (is_fail && HasFails);
    }

    if (datalogEnabled || uiiEnabled) {                                 // process datalog
        fillTestText();
        // datalog the Dl limits and not the ones used to determine pass/fail.
        // The Dl limits are the 1st set of limits in the limit struct.
        DatalogParametric PData(Pins, Val, LimLo, LimHi, Res, Units, TestText, TestNum, LSId);
        if (datalogEnabled)
            UTLDatalogMethod::DoCollection("ParametricTest", &PData, HasFails);
        if (uiiEnabled)
            LTXC::Uxi::testData(PData);
    }
    if (UTLDatalogMethod::GetTSREnable()) {
        fillTestText();
        StringS PinName = UTLTsrDatabase::GetPinName(Pins);
        UTLTsrDatabase &TSR = UTLTsrDatabase::GetTSR();
        TSR.AddResult(TestNum, TestText, Res, Val, PinName);
    }
}


template <class VT, class LT>
TMResultM utl_DLValue(
        const PinML& Pins,
        const VT &Val,
        const LT &LimLo,
        const LT &LimHi,
        const StringS &Units,
        const StringS &Comment,
        const StringS &FailBin,
        BoolM &ORFail,
        const IntS  &ID, // MinorID or TestNum by IdType
        const ExpectedResultS &EX,
        const BoolS &EnaDL,
        IDType IdType = MinorIDType)
{
    TMResultM Res(TM_PASS);
    BaseSymbol *BinObj = NULL;

    if ((FailBin != UTL_VOID) && (FailBin.Length() > 0))
    {
        BinObj = TR_FindSymbol(FailBin, EV_BIN);
        if (BinObj == NULL)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid bin specified.");
            Res = TM_FAIL;
            return Res;
        }
    }

    if (!verifyBin(BinObj))
        return TM_FAIL;

    bool validVal = isValid(Val);
    bool validLo  = isValid(LimLo);
    bool validHi  = isValid(LimHi);

    // omit datalog if both test value & limits are invalid
    if (!validVal && !validLo && !validHi)
        return TM_NOTEST;

    int  id      = (ID == UTL_VOID ? 0 : (int)ID);
    int TestNum = 0;
    bool HasFails = false;

    // only call GetTestID if we are not in characterization.
    UTLDatalogMethod::CHARACTERIZATION_MODE charMode = UTLDatalogMethod::GetCharacterizationMode();
    bool dlDisable = UTLDatalogMethod::GetMasterControl();
    if (dlDisable == false)
        TestNum = (IdType != TestNumType ? (int)RunTimeCache::GetTestID(id < 0 ? ~ID : ID) : id);

    // Chraracterization shmoo logging
    std::stringstream strm;
    if (charMode != UTLDatalogMethod::CHARACTERIZATION_OFF)
    {
        // concat the result name to use
        std::string temp;
        UTLTsrDatabase::DefaultTestText((const char *)Comment, temp);
        if (temp.size() > 0)
            strm << temp;
        strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
        utl_LogCharResults(Pins, Val, Units, strm.str().c_str(), strm.str().c_str());
    }

   // process datalog if the test value or limits is invalid
    if (!validVal || (!validLo && !validHi))
        Res = TM_NOTEST;
    else { // valid test value & limits
        if (isNullPinType(Pins)) // return if pin type is NULL_PIN
            return Res;

        DL_RegisterTestNumbers(TestNum, NULL);

        if ((EX == UTL_VOID) || (EX != ER_DONT_CARE)) {
            ev_SiteInfo fail_sites;
            bool ex_pass = ((EX == UTL_VOID) || (EX == ER_PASS)) ? true : false;
                                                                // process test against limits
            bool isFloat = (UTL_SV_Helpers::GetVarType(Val) == SV_FLOAT);
            int  nsites;
            const SITE *sites = utl_Sites::GetActiveSites(nsites);
            for (int ii = 0; ii < nsites; ii++) {
                bool   siteFail = false;
                const SITE site = sites[ii];

                const auto valData = GetSiteValue(Val, site);
                const bool validSiteVal = valData.first;
                const auto valSiteVal = valData.second;

                const auto loData = GetSiteValue(LimLo, site);
                const bool validSiteLo = loData.first;
                const auto loSiteVal = loData.second;

                const auto hiData = GetSiteValue(LimHi, site);
                const bool validSiteHi = hiData.first;
                const auto hiSiteVal = hiData.second;

                if (validSiteVal && isFloat &&
                    (std::isnan(valSiteVal) || (valSiteVal == UTL_FAIL_VALUE))) {
                    siteFail = true;
                }
                else if (!validSiteVal || (!validSiteLo && !validSiteHi)) {
                    Res[site] = TM_NOTEST;
                    continue;
                }
                else if (ex_pass) {
                    if ((validSiteLo && (valSiteVal < loSiteVal)) ||
                        (validSiteHi && (valSiteVal > hiSiteVal)))

                        siteFail = true;
                }
                else {
                    if ((!validSiteLo || (valSiteVal >= loSiteVal)) &&
                        (!validSiteHi || (valSiteVal <= hiSiteVal)))

                        siteFail = true;
                }

                if (siteFail) {
                    HasFails  = true;
                    Res[site] = TM_FAIL;
                    if (ORFail != UTL_VOID)                     // process ORFail
                        ORFail[site] = true;
                    fail_sites.AddSite(ev_SiteNumber(site));
                }
            }

            if (HasFails && BinObj) {           // process fail binning
                ev_SiteInfo SavedSites = EV_CURTP -> GetEnabledSites();
                ev_SiteInfo SavedActive = EV_CURTP -> GetActiveSites();
                EV_CURTP -> GetEnabledSites().SetSite(fail_sites);
                BinObj -> Execute();
                EV_CURTP -> GetEnabledSites().SetSite(SavedSites);
                EV_CURTP -> GetActiveSites().SetSite(SavedActive);              // this has to be done after restoring Enabled sites
            }
        }
    }

    // Chraracterization shmoo logging of TMResultM
    if (charMode != UTLDatalogMethod::CHARACTERIZATION_OFF)
    {
        // concat the result name to use
        std::stringstream tmstrm;
        tmstrm << strm.str() << "/PF";
        utl_LogCharResults(Pins, Res, "", tmstrm.str().c_str(), tmstrm.str().c_str());
    }

    // datalog the Val and limits.
    utl_DoDatalogValue(Pins, Val, LimLo, LimHi, Units, Comment, EnaDL, TestNum, HasFails, Res);

    if (EV_CURTP -> GetFailOverRideFilter() == EV_FILTER_ON)
        return TM_PASS;
    return Res;
}

// *****************************************************************************
// Array value with array limits

static inline bool validMinorID(const IntS1D &MinorID, int numVal)
{
    if (MinorID != UTL_VOID && MinorID.GetSize() != numVal) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "DLOG.Value(): MinorID parameter should have a size equal to "
                        "the number of elements in the TestValue parameter.");
        return false;
    }
    return true;
}

static inline bool validMinorID(const IntS1D &MinorID, int numVal, bool &incMinorID)
{
    incMinorID = false;
    if (MinorID != UTL_VOID) {
        if (MinorID.GetSize() == 1 && MinorID[0] < 0) // single negative value
            incMinorID = true;
        else if (MinorID.GetSize() != numVal) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "DLOG.Value(): MinorID parameter should have a size equal to "
                            "the number of elements in the TestValue parameter.");
            return false;
        }
    }
    return true;
}

template <class VTP>
static inline bool invalidValues(const VTP *val, int &size)
{
    if (val) {
        for (int idx = 0; idx < size; ++idx)
            if (val[idx] != UTL_VOID_VALUE)
                return false;
    }
    return true;
}

template <class VT>
static inline bool invalidValues(const VT &val)
{
    for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site) {
        int size;
        if (!invalidValues(UTL_GetInternalMemory(val[*site], size), size))
            return false;
    }
    return true;
}

template <class VT, class LT>
TMResultM utl_DLValue(
        const PinML& Pins,
        VT Val,
        LT LimLo,
        LT LimHi,
        const StringS &Units,
        const StringS &Comment,
        const StringS &FailBin,
        BoolM1D &ORFail,
        const IntS  &ID, // MinorID or TestNum by IdType
        const ExpectedResultS &EX,
        const BoolS &EnaDL,
        IDType IdType = MinorIDType)
{
    TMResultM Res(TM_PASS);

    BaseSymbol *BinObj = NULL;
    if ((FailBin != UTL_VOID) && (FailBin.Length() > 0))
    {
        BinObj = TR_FindSymbol(FailBin, EV_BIN);
        if (BinObj == NULL)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid bin specified.");
            Res = TM_FAIL;
            return Res;
        }
    }

    if (!verifyBin(BinObj))
        return TM_FAIL;

    // used if NULL_PIN is found in Pins for ParametricArray
    PinML            pins(UTL_VOID);
    std::vector<int> nullPinMap;

    // SPR130814 - Do parameter checking:
    int ValSize = Val.Valid() ? Val.GetSize() : -1;     // -1 if val is UTL_VOID, 0 if empty
    int LoSize = LimLo.Valid() ? LimLo.GetSize() : -1;  // -1 if LimLo is UTL_VOID, 0 if empty
    int HiSize = LimHi.Valid() ? LimHi.GetSize() : -1;  // -1 if LimHi is UTL_VOID, 0 if empty

    bool invalidVal = (ValSize == -1 || invalidValues(Val));
    bool invalidLo  = (LoSize  == -1 || invalidValues(LimLo));
    bool invalidHi  = (HiSize  == -1 || invalidValues(LimHi));

    // omit datalog if both test value & limits are invalid
    if (invalidVal && invalidLo && invalidHi)
        return TM_NOTEST;

    // process datalog if the test value or limits is invalid
    bool notest = false;


    // only call GetTestID if we are not in characterization.
    UTLDatalogMethod::CHARACTERIZATION_MODE charMode = UTLDatalogMethod::GetCharacterizationMode();
    bool dlDisable = UTLDatalogMethod::GetMasterControl();

    if (invalidVal || (invalidLo && invalidHi)) {
        Res    = TM_NOTEST;
        notest = true;
    }
    else if (Pins.ValidGroup())
    {
        int PinCount = Pins.GetNumPins();

        // UTL_VOID is allowed for LimLo/LimHi, not for Val

        // If Val is not the size of Pins, not single value, or UTL_VOID
        // or LoLim is not UTL_VOID, not the size of the PinML, and not a single value
        // or HiLim is not UTL_VOID, not the size of the PinML, and not a single value
        // fault with critical error
        if (ValSize != PinCount && ValSize != 1)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"TestValue parameter should have a size equal to the number of pins in the Pins parameter.");
            if (BinObj)
                BinObj -> Execute();
            Res = TM_FAIL;
            return Res;
        }
        if (LoSize != -1 && LoSize != PinCount && LoSize != 1)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"LowLimit parameter should either be UTL_VOID or have a size equal to the number of pins in the Pins parameter.");
            if (BinObj)
                BinObj -> Execute();
            Res = TM_FAIL;
            return Res;
        }
        if (HiSize != -1 && HiSize != PinCount && HiSize != 1)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"HighLimit parameter should either be UTL_VOID or have a size equal to the number of pins in the Pins parameter.");
            if (BinObj)
                BinObj -> Execute();
            Res = TM_FAIL;
            return Res;
        }

        // Resize Val to the size of Pins when single valued
        if (ValSize != PinCount && ValSize == 1)
        {
            // Resize where necessary using the first value from each site as the default value
            Val = VT(PinCount,Val[0]);
            ValSize = PinCount;
        }

        // Resize LimLo to the size of Pins when single valued
        if (LoSize != PinCount && LoSize == 1)
        {
            LimLo = VT(PinCount,LimLo[0]);
            LoSize = PinCount;
        }

        // Resize LimHi to the size of Pins when single valued
        if (HiSize != PinCount && HiSize == 1)
        {
            LimHi = VT(PinCount,LimHi[0]);
            HiSize = PinCount;
        }

        // process NULL_PIN type if ParametricArray case
        if (ID == UTL_VOID || (int)ID >= 0) {
            // get the index array of NULL_PINs
            std::vector<int> nullPins;
            int size = getNullPins(Pins, nullPins);

            // return if all pins are NULL_PIN
            if (size == PinCount) {
                if (IdType != TestNumType) { // update global minor id if necessary
                    // only call GetTestID if we are not in characterization.
                    if (dlDisable == false) {
                  RunTimeCache::GetTestID(ID);
                    }
                }
                return Res;
            }

            // remove NULL_PIN values from the arrays if found
            if (size > 0) {
                ValSize = PinCount - size;
                nullPinMap.reserve(ValSize);
                int nIdx = 0, newIdx = -1;
                for (int idx = 0; idx < PinCount; ++idx) {
                    if (nIdx < size && idx == nullPins[nIdx]) // skip NULL_PIN
                        ++nIdx;
                    else {
                        ++newIdx;
                        nullPinMap.push_back(idx);
                        pins += Pins[idx];
                        if (nIdx == 0) continue;
                        Val.SetValue(newIdx, Val[idx]);
                        if (LoSize > 0) LimLo.SetValue(newIdx, LimLo[idx]);
                        if (HiSize > 0) LimHi.SetValue(newIdx, LimHi[idx]);
                    }
                }
                Val.Resize(ValSize);
                if (LoSize > 0) LimLo.Resize(ValSize);
                if (HiSize > 0) LimHi.Resize(ValSize);
            }
        }
    }
    else
    {
        // When we have no pins, resize Lo and Hi limits to the same size as Val when they are single valued
        // Otherwise fault if they are not the same size as Val

        if (LoSize != -1 && LoSize != ValSize)
        {
            if (LoSize == 1)
            {
                LoSize = ValSize;
                LimLo = VT(ValSize,LimLo[0]);
            }
            else
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"LowLimit parameter should either be UTL_VOID or match the size of the TestValue parameter.");
                if (BinObj)
                    BinObj -> Execute();
                Res = TM_FAIL;
                return Res;
            }
        }

        if (HiSize != -1 && HiSize != ValSize)
        {
            if (HiSize == 1)
            {
                HiSize = ValSize;
                LimHi = VT(ValSize,LimHi[0]);
            }
            else
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"HighLimit parameter should either be UTL_VOID or match the size of the TestValue parameter.");
                if (BinObj)
                    BinObj -> Execute();
                Res = TM_FAIL;
                return Res;
            }
        }
    }

    // Use to avoid need for const_cast when calling operator[]
    // const avoids the need for forcing a full copy when possible
    const VT & ConstVal(Val);
    const VT & ConstLimLo(LimLo);
    const VT & ConstLimHi(LimHi);
    bool shmoo_logged = false;  // Flag to see if utl_DLValue is called below since that routine does shmoo logging.

    int id = (ID == UTL_VOID ? 0 : (int)ID);
    if (id < 0) {               // indicates incrementing TestID, implement as multiple calls to Parametric
        // only call GetTestID if we are not in characterization.
        if (dlDisable == false) {
        // if IncMinorIDType, increment the global MinorID to continue to increment
        id = (IdType == IncMinorIDType) ? (int)RunTimeCache::GetTestID(UTL_VOID) : ~id;
        }
        int num_pins = Pins.Valid() ? Pins.GetNumPins() : 0;
        if ((ORFail != UTL_VOID) && (ORFail.GetSize() < ValSize))
            ORFail.Resize(ValSize, false);
        BoolM HasFails(false);
        IntM  noTests(0);
        for (int ii = 0; ii < ValSize; ii++) {
            BoolM or_fail;
            shmoo_logged = true;
            TMResultM lres = utl_DLValue((ii < num_pins) ? Pins[ii] : PinML(UTL_VOID),
                                        ConstVal[ii],
                                        ConstLimLo.Valid() ? ConstLimLo[ii] : UTL_VOID,
                                        ConstLimHi.Valid() ? ConstLimHi[ii] : UTL_VOID,
                                        Units, Comment, FailBin, or_fail, id + ii, EX, EnaDL, IdType);
            if (notest) continue;
            if (ORFail != UTL_VOID)
                ORFail.SetValue(ii, or_fail);
            if (lres.AnyEqual(TM_FAIL) || lres.AnyEqual(TM_NOTEST))
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
                {
                    if (lres[*s1] == TM_FAIL)
                        Res[*s1] = TM_FAIL;
                    else if (lres[*s1] == TM_NOTEST)
                        ++noTests[*s1];
                }
        }
        if (!notest && noTests.AnyEqual(ValSize)) {
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
                if (noTests[*s1] == ValSize) // all results are TM_NOTEST
                    Res[*s1] = TM_NOTEST;
        }
        return Res;
    }

    // only call GetTestID if we are not in characterization.
    int TestNum = 0;
    if (dlDisable == false)
        TestNum = (IdType != TestNumType ? (int)RunTimeCache::GetTestID(ID)
                                         : (ID == UTL_VOID ? 0 : (int)ID));

    DL_RegisterTestNumbers(TestNum, NULL);


    // Chraracterization shmoo logging
    std::stringstream strm;
    if (false == shmoo_logged)
    {
        if (charMode != UTLDatalogMethod::CHARACTERIZATION_OFF)
        {
            // concat the result name to use
            std::string temp;
            UTLTsrDatabase::DefaultTestText((const char *)Comment, temp);
            if (temp.size() > 0)
                strm << temp;
            strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
            utl_LogCharResults(Pins, Val, Units, strm.str().c_str(), strm.str().c_str());
        }
    }

    bool HasFails = false;
    TMResultM1D DLRes(ValSize, notest ? TM_NOTEST : TM_PASS);
    if (!notest && (EX == UTL_VOID || EX != ER_DONT_CARE)) {
        bool ex_pass = ((EX == UTL_VOID) || (EX == ER_PASS)) ? true : false;
        ev_SiteInfo fail_sites;
                                                            // do a per site fast iteration
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            BoolS1D tmpORFail(UTL_VOID);
            if (ORFail != UTL_VOID)
                tmpORFail = ORFail[*s1];
            switch (ev_ProcessPerSiteFails(ConstVal[*s1],
                                       (ConstLimLo == UTL_VOID) ? UTL_VOID : ConstLimLo[*s1],
                                       (ConstLimHi == UTL_VOID) ? UTL_VOID : ConstLimHi[*s1],
                                       tmpORFail, nullPinMap, ex_pass, DLRes[*s1])) {
            case TM_FAIL:
                HasFails = true;
                Res[*s1] = UTL::TM_FAIL;
                fail_sites.AddSite(ev_SiteNumber(*s1));
                break;

            case TM_NOTEST:
                Res[*s1] = TM_NOTEST;
                break;
            default: break;
            }
            if (ORFail != UTL_VOID)
                ORFail[*s1] = tmpORFail;
        }

        if (HasFails && BinObj) {
            ev_SiteInfo SavedSites = EV_CURTP -> GetEnabledSites();
            ev_SiteInfo SavedActive = EV_CURTP -> GetActiveSites();
            EV_CURTP -> GetEnabledSites().SetSite(fail_sites);
            BinObj -> Execute();
            EV_CURTP -> GetEnabledSites().SetSite(SavedSites);
            EV_CURTP -> GetActiveSites().SetSite(SavedActive);          // this has to be done after restoring Enabled sites
        }
    }

    // Chraracterization shmoo logging of TMResultM1D
    if (false == shmoo_logged)
    {
        if (charMode != UTLDatalogMethod::CHARACTERIZATION_OFF)
        {
            // concat the result name to use
            std::stringstream tmstrm;
            tmstrm << strm.str() << "/PF";
            utl_LogCharResults(Pins, DLRes, "", tmstrm.str().c_str(), tmstrm.str().c_str());
        }
    }

    bool need_test_text = true;
    StringS TestText = Comment;
    // Use a lambda to reduce copy/paste code
    auto fillTestText = [&](){
        if (!need_test_text)
            return;
        std::string str;
        UTLTsrDatabase::DefaultTestText((const char *)Comment, str);
        TestText = str.c_str();
        need_test_text = false;
    };

    bool uiiEnabled = LTXC::Uxi::isDatalogSubscribed();
    bool datalogEnabled = false;
    if (EnaDL == true)
    {
        incNumTestsExecuted(); // Always increment this if EnaDL is set to true - see DLOG.GetNumTestsExecuted doxygen

        bool is_on = false, is_fail = false;
        UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
        datalogEnabled = is_on || (is_fail && HasFails);
    }

    if (datalogEnabled || uiiEnabled) {                                 // process datalog
        fillTestText();

        DatalogParametricArray PData((pins.Valid() ? pins : Pins), ConstVal, ConstLimLo, ConstLimHi, DLRes, Units, TestText, TestNum);
        if (datalogEnabled)
            UTLDatalogMethod::DoCollection("ParametricTestArray", &PData, HasFails);
        if (uiiEnabled)
            LTXC::Uxi::testData(PData);
    }
    if (UTLDatalogMethod::GetTSREnable()) {
        fillTestText();
        UTLTsrDatabase &TSR = UTLTsrDatabase::GetTSR();
        TSR.AddResult(TestNum, TestText, (pins.Valid() ? pins : Pins), DLRes, ConstVal);
    }
    if (EV_CURTP -> GetFailOverRideFilter() == EV_FILTER_ON)
        return TM_PASS;
    return Res;
}

// *****************************************************************************
// Pin based Float Test Value statements
TMResultM UTL_DLOG::Value (const PinML& Pins,                           // Single value using Float
                 const FloatM& TestValue,
                 const FloatM& LowLimit,
                 const FloatM& HighLimit,
                 const StringS& Units,
                 const StringS& Comment,
                 const StringS& FailBin,
                 BoolM& ORFail,
                 const IntS &MinorID,
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    return utl_DLValue(Pins, TestValue, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
}

TMResultM UTL_DLOG::Value (const PinML& Pins,                           // Per pin value using Float
                 const FloatM1D& TestValue,
                 const FloatM1D& LowLimit,                      // Promote single limit to array as needed
                 const FloatM1D& HighLimit,                     // Promote single limit to array as needed
                 const StringS& Units,
                 const StringS& Comment,
                 const StringS& FailBin,
                 BoolM1D& ORFail,
                 const IntS &MinorID,
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    return utl_DLValue(Pins, TestValue, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
}

TMResultM UTL_DLOG::Value (const ArrayOfPinML& Pins,                    // Array of single value using Float
                 const ArrayOfFloatM& TestValue,
                 const ArrayOfFloatM& LowLimit,
                 const ArrayOfFloatM& HighLimit,
                 const StringS1D& Units,                // Promote single to array as needed
                 const StringS1D& Comment,      // Promote single to array as needed
                 const StringS1D& FailBin,      // Promote single to array as needed
                 ArrayOfBoolM& ORFail,
                 const IntS1D& MinorID,         // Promote single to array as needed
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    int num = TestValue.GetSize();

    if (!validMinorID(MinorID, num))
        return TM_FAIL;

    TMResultM Ret(TM_PASS);
    for (int ii = 0; ii < num; ii++)
        if (TestValue[ii] != UTL_VOID)
             AccumResult(Ret, utl_DLValue(
                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                TestValue[ii],
                (LowLimit != UTL_VOID) ? ((LowLimit.GetSize() != num) ? LowLimit[0] : LowLimit[ii]) : UTL_VOID,
                (HighLimit != UTL_VOID) ? ((HighLimit.GetSize() != num) ? HighLimit[0] : HighLimit[ii]) : UTL_VOID,
                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                (ORFail != UTL_VOID) ? ((ORFail.GetSize() != num) ? ORFail[0] : ORFail[ii]) : UTL_VOID,
                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                ExpectedResult, DLOGEnable));
    return Ret;
}

TMResultM UTL_DLOG::Value (const ArrayOfPinML& Pins,                    // Array of per pin value using Float
                 const ArrayOfFloatM1D& TestValue,
                 const ArrayOfFloatM1D& LowLimit,               // Promote single limit to array as needed
                 const ArrayOfFloatM1D& HighLimit,              // Promote single limit to array as needed
                 const StringS1D& Units,                // Promote to array as needed
                 const StringS1D& Comment,      // Promote to array as needed
                 const StringS1D& FailBin,      // Promote to array as needed
                 ArrayOfBoolM1D& ORFail,
                 const IntS1D& MinorID,         // Promote to array as needed
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    int num = TestValue.GetSize();

    bool incMinorID;
    if (!validMinorID(MinorID, num, incMinorID))
        return TM_FAIL;

    TMResultM Ret(TM_PASS);
    for (int ii = 0; ii < num; ii++)
        if (TestValue[ii] != UTL_VOID)
            AccumResult(Ret, utl_DLValue(
                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                TestValue[ii],
                (LowLimit != UTL_VOID) ? ((LowLimit.GetSize() != num) ? LowLimit[0] : LowLimit[ii]) : UTL_VOID,
                (HighLimit != UTL_VOID) ? ((HighLimit.GetSize() != num) ? HighLimit[0] : HighLimit[ii]) : UTL_VOID,
                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                (ORFail != UTL_VOID) ? ((ORFail.GetSize() != num) ? ORFail[0] : ORFail[ii]) : UTL_VOID,
                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                ExpectedResult, DLOGEnable,
                incMinorID && ii > 0 ? IncMinorIDType : MinorIDType));
                      // if single negative MinorID continue to increment MinorID
                      // for each TestValue entry
    return Ret;
}

// *****************************************************************************
// Pin based Unsigned Test Value statements
TMResultM UTL_DLOG::Value (const PinML& Pins,                           // Single value using Unsigned
                 const UnsignedM& TestValue,
                 const UnsignedM& LowLimit,
                 const UnsignedM& HighLimit,
                 const StringS& Units,
                 const StringS& Comment,
                 const StringS& FailBin,
                 BoolM& ORFail,
                 const IntS& MinorID,
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    return utl_DLValue(Pins, TestValue, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
}

TMResultM UTL_DLOG::Value (const PinML& Pins,                           // Per pin value using Unsigned
                 const UnsignedM1D& TestValue,
                 const UnsignedM1D& LowLimit,           // Promote single limit to array as needed
                 const UnsignedM1D& HighLimit,          // Promote single limit to array as needed
                 const StringS& Units,
                 const StringS& Comment,
                 const StringS& FailBin,
                 BoolM1D& ORFail,
                 const IntS& MinorID,
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    return utl_DLValue(Pins, TestValue, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
}

TMResultM UTL_DLOG::Value (const ArrayOfPinML& Pins,                    // Array of single value using Unsigned
                 const ArrayOfUnsignedM& TestValue,
                 const ArrayOfUnsignedM& LowLimit,
                 const ArrayOfUnsignedM& HighLimit,
                 const StringS1D& Units,                // Promote single to array as needed
                 const StringS1D& Comment,      // Promote single to array as needed
                 const StringS1D& FailBin,      // Promote single to array as needed
                 ArrayOfBoolM& ORFail,
                 const IntS1D& MinorID,         // Promote single to array as needed
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    int num = TestValue.GetSize();

    if (!validMinorID(MinorID, num))
        return TM_FAIL;

    TMResultM Ret(TM_PASS);
    for (int ii = 0; ii < num; ii++)
        if (TestValue[ii] != UTL_VOID)
            AccumResult(Ret, utl_DLValue(
                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                TestValue[ii],
                (LowLimit != UTL_VOID) ? ((LowLimit.GetSize() != num) ? LowLimit[0] : LowLimit[ii]) : UTL_VOID,
                (HighLimit != UTL_VOID) ? ((HighLimit.GetSize() != num) ? HighLimit[0] : HighLimit[ii]) : UTL_VOID,
                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                (ORFail != UTL_VOID) ? ((ORFail.GetSize() != num) ? ORFail[0] : ORFail[ii]) : UTL_VOID,
                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                ExpectedResult, DLOGEnable));
    return Ret;
}

TMResultM UTL_DLOG::Value (const ArrayOfPinML& Pins,                    // Array of per pin value using Unsigned
                 const ArrayOfUnsignedM1D& TestValue,
                 const ArrayOfUnsignedM1D& LowLimit,            // Promote single limit to array as needed
                 const ArrayOfUnsignedM1D& HighLimit,   // Promote single limit to array as needed
                 const StringS1D& Units,                // Promote to array as needed
                 const StringS1D& Comment,      // Promote to array as needed
                 const StringS1D& FailBin,      // Promote to array as needed
                 ArrayOfBoolM1D& ORFail,
                 const IntS1D& MinorID,         // Promote to array as needed
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    int num = TestValue.GetSize();

    bool incMinorID;
    if (!validMinorID(MinorID, num, incMinorID))
        return TM_FAIL;

    TMResultM Ret(TM_PASS);
    for (int ii = 0; ii < num; ii++)
        if (TestValue[ii] != UTL_VOID)
            AccumResult(Ret, utl_DLValue(
                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                TestValue[ii],
                (LowLimit != UTL_VOID) ? ((LowLimit.GetSize() != num) ? LowLimit[0] : LowLimit[ii]) : UTL_VOID,
                (HighLimit != UTL_VOID) ? ((HighLimit.GetSize() != num) ? HighLimit[0] : HighLimit[ii]) : UTL_VOID,
                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                (ORFail != UTL_VOID) ? ((ORFail.GetSize() != num) ? ORFail[0] : ORFail[ii]) : UTL_VOID,
                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                ExpectedResult, DLOGEnable,
                incMinorID && ii > 0 ? IncMinorIDType : MinorIDType));
                      // if single negative MinorID continue to increment MinorID
                      // for each TestValue entry
    return Ret;
}

// *****************************************************************************
// Pin based Int Test Value statements
TMResultM UTL_DLOG::Value (const PinML& Pins,                           // Single value using Int
                 const IntM& TestValue,
                 const IntM& LowLimit,
                 const IntM& HighLimit,
                 const StringS& Units,
                 const StringS& Comment,
                 const StringS& FailBin,
                 BoolM& ORFail,
                 const IntS& MinorID,
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    return utl_DLValue(Pins, TestValue, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
}

TMResultM UTL_DLOG::Value (const PinML& Pins,                           // Per pin value using Int
                 const IntM1D& TestValue,
                 const IntM1D& LowLimit,                        // Promote single limit to array as needed
                 const IntM1D& HighLimit,                       // Promote single limit to array as needed
                 const StringS& Units,
                 const StringS& Comment,
                 const StringS& FailBin,
                 BoolM1D& ORFail,
                 const IntS& MinorID,
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    return utl_DLValue(Pins, TestValue, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
}

TMResultM UTL_DLOG::Value (const ArrayOfPinML& Pins,                    // Array of single value using Int
                 const ArrayOfIntM& TestValue,
                 const ArrayOfIntM& LowLimit,
                 const ArrayOfIntM& HighLimit,
                 const StringS1D& Units,                // Promote single to array as needed
                 const StringS1D& Comment,      // Promote single to array as needed
                 const StringS1D& FailBin,      // Promote single to array as needed
                 ArrayOfBoolM& ORFail,
                 const IntS1D& MinorID,         // Promote single to array as needed
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    int num = TestValue.GetSize();

    if (!validMinorID(MinorID, num))
        return TM_FAIL;

    TMResultM Ret(TM_PASS);
    for (int ii = 0; ii < num; ii++)
        if (TestValue[ii] != UTL_VOID)
            AccumResult(Ret, utl_DLValue(
                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                TestValue[ii],
                (LowLimit != UTL_VOID) ? ((LowLimit.GetSize() != num) ? LowLimit[0] : LowLimit[ii]) : UTL_VOID,
                (HighLimit != UTL_VOID) ? ((HighLimit.GetSize() != num) ? HighLimit[0] : HighLimit[ii]) : UTL_VOID,
                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                (ORFail != UTL_VOID) ? ((ORFail.GetSize() != num) ? ORFail[0] : ORFail[ii]) : UTL_VOID,
                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                ExpectedResult, DLOGEnable));
    return Ret;
}

TMResultM UTL_DLOG::Value (const ArrayOfPinML& Pins,                    // Array of per pin value using Int
                 const ArrayOfIntM1D& TestValue,
                 const ArrayOfIntM1D& LowLimit,         // Promote single limit to array as needed
                 const ArrayOfIntM1D& HighLimit,                // Promote single limit to array as needed
                 const StringS1D& Units,                // Promote to array as needed
                 const StringS1D& Comment,      // Promote to array as needed
                 const StringS1D& FailBin,      // Promote to array as needed
                 ArrayOfBoolM1D& ORFail,
                 const IntS1D& MinorID,         // Promote to array as needed
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    int num = TestValue.GetSize();

    bool incMinorID;
    if (!validMinorID(MinorID, num, incMinorID))
        return TM_FAIL;

    TMResultM Ret(TM_PASS);
    for (int ii = 0; ii < num; ii++)
        if (TestValue[ii] != UTL_VOID)
            AccumResult(Ret, utl_DLValue(
                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                TestValue[ii],
                (LowLimit != UTL_VOID) ? ((LowLimit.GetSize() != num) ? LowLimit[0] : LowLimit[ii]) : UTL_VOID,
                (HighLimit != UTL_VOID) ? ((HighLimit.GetSize() != num) ? HighLimit[0] : HighLimit[ii]) : UTL_VOID,
                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                (ORFail != UTL_VOID) ? ((ORFail.GetSize() != num) ? ORFail[0] : ORFail[ii]) : UTL_VOID,
                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                ExpectedResult, DLOGEnable,
                incMinorID && ii > 0 ? IncMinorIDType : MinorIDType));
                      // if single negative MinorID continue to increment MinorID
                      // for each TestValue entry
    return Ret;
}

// *****************************************************************************
// Non-pin based Float Test Value statements
TMResultM UTL_DLOG::Value (const FloatM& TestValue,                     // Single value using Float
                 const FloatM& LowLimit,
                 const FloatM& HighLimit,
                 const StringS& Units,
                 const StringS& Comment,
                 const StringS& FailBin,
                 BoolM& ORFail,
                 const IntS& MinorID,
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    return utl_DLValue(UTL_VOID, TestValue, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
}

TMResultM UTL_DLOG::Value (const ArrayOfFloatM& TestValue,              // Array of single value using Float
                 const ArrayOfFloatM& LowLimit,
                 const ArrayOfFloatM& HighLimit,
                 const StringS1D& Units,                // Promote single to array as needed
                 const StringS1D& Comment,      // Promote single to array as needed
                 const StringS1D& FailBin,      // Promote single to array as needed
                 ArrayOfBoolM& ORFail,
                 const IntS1D& MinorID,         // Promote single to array as needed
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    int num = TestValue.GetSize();

    if (!validMinorID(MinorID, num))
        return TM_FAIL;

    TMResultM Ret(TM_PASS);
    for (int ii = 0; ii < num; ii++)
        if (TestValue[ii] != UTL_VOID)
            AccumResult(Ret, utl_DLValue(
                UTL_VOID,
                TestValue[ii],
                (LowLimit != UTL_VOID) ? ((LowLimit.GetSize() != num) ? LowLimit[0] : LowLimit[ii]) : UTL_VOID,
                (HighLimit != UTL_VOID) ? ((HighLimit.GetSize() != num) ? HighLimit[0] : HighLimit[ii]) : UTL_VOID,
                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                (ORFail != UTL_VOID) ? ((ORFail.GetSize() != num) ? ORFail[0] : ORFail[ii]) : UTL_VOID,
                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                ExpectedResult, DLOGEnable));
    return Ret;
}

// *****************************************************************************
// Non-pin based Unsigned Test Value statements
TMResultM UTL_DLOG::Value (const UnsignedM& TestValue,                  // Single value using Unsigned
                 const UnsignedM& LowLimit,
                 const UnsignedM& HighLimit,
                 const StringS& Units,
                 const StringS& Comment,
                 const StringS& FailBin,
                 BoolM& ORFail,
                 const IntS& MinorID,
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    return utl_DLValue(UTL_VOID, TestValue, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
}

TMResultM UTL_DLOG::Value (const ArrayOfUnsignedM& TestValue,           // Array of single value using Unsigned
                 const ArrayOfUnsignedM& LowLimit,
                 const ArrayOfUnsignedM& HighLimit,
                 const StringS1D& Units,                // Promote single to array as needed
                 const StringS1D& Comment,      // Promote single to array as needed
                 const StringS1D& FailBin,      // Promote single to array as needed
                 ArrayOfBoolM& ORFail,
                 const IntS1D& MinorID,         // Promote single to array as needed
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    int num = TestValue.GetSize();

    if (!validMinorID(MinorID, num))
        return TM_FAIL;

    TMResultM Ret(TM_PASS);
    for (int ii = 0; ii < num; ii++)
        if (TestValue[ii] != UTL_VOID)
            AccumResult(Ret, utl_DLValue(
                UTL_VOID,
                TestValue[ii],
                (LowLimit != UTL_VOID) ? ((LowLimit.GetSize() != num) ? LowLimit[0] : LowLimit[ii]) : UTL_VOID,
                (HighLimit != UTL_VOID) ? ((HighLimit.GetSize() != num) ? HighLimit[0] : HighLimit[ii]) : UTL_VOID,
                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                (ORFail != UTL_VOID) ? ((ORFail.GetSize() != num) ? ORFail[0] : ORFail[ii]) : UTL_VOID,
                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                ExpectedResult, DLOGEnable));
    return Ret;
}

// *****************************************************************************
// Non-pin based Int Test Value statements
TMResultM UTL_DLOG::Value (const IntM& TestValue,                       // Single value using Int
                 const IntM& LowLimit,
                 const IntM& HighLimit,
                 const StringS& Units,
                 const StringS& Comment,
                 const StringS& FailBin,
                 BoolM& ORFail,
                 const IntS& MinorID,
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    return utl_DLValue(UTL_VOID, TestValue, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, DLOGEnable);
}

TMResultM UTL_DLOG::Value (const ArrayOfIntM& TestValue,                // Array of single value using Int
                 const ArrayOfIntM& LowLimit,
                 const ArrayOfIntM& HighLimit,
                 const StringS1D& Units,                // Promote single to array as needed
                 const StringS1D& Comment,      // Promote single to array as needed
                 const StringS1D& FailBin,      // Promote single to array as needed
                 ArrayOfBoolM& ORFail,
                 const IntS1D& MinorID,         // Promote single to array as needed
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    int num = TestValue.GetSize();

    if (!validMinorID(MinorID, num))
        return TM_FAIL;

    TMResultM Ret(TM_PASS);
    for (int ii = 0; ii < num; ii++)
        if (TestValue[ii] != UTL_VOID)
            AccumResult(Ret, utl_DLValue(
                UTL_VOID,
                TestValue[ii],
                (LowLimit != UTL_VOID) ? ((LowLimit.GetSize() != num) ? LowLimit[0] : LowLimit[ii]) : UTL_VOID,
                (HighLimit != UTL_VOID) ? ((HighLimit.GetSize() != num) ? HighLimit[0] : HighLimit[ii]) : UTL_VOID,
                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                (ORFail != UTL_VOID) ? ((ORFail.GetSize() != num) ? ORFail[0] : ORFail[ii]) : UTL_VOID,
                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                ExpectedResult, DLOGEnable));
    return Ret;
}

// *****************************************************************************
// Generic Array based Test Value statement
TMResultM UTL_DLOG::Value (const ArrayOfPinML& Pins,
                 const ArrayOfBasicVar& TestValue,
                 const ArrayOfBasicVar& LowLimit,
                 const ArrayOfBasicVar& HighLimit,
                 const StringS1D& Units,
                 const StringS1D& Comment,
                 const StringS1D& FailBin,
                 ArrayOfBasicVar& ORFail,
                 const IntS1D& MinorID,
                 const ExpectedResultS& ExpectedResult,
                 const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();
    int num = TestValue.GetSize();

    if (!validMinorID(MinorID, num))
        return TM_FAIL;

    TMResultM Ret(TM_PASS);
    for (int ii = 0; ii < num; ii++) {
        if (TestValue[ii] != UTL_VOID) {
            bool good = true;
            SV_TYPE TYP = UTL_SV_Helpers::GetVarType(TestValue[ii]);
            if ((TYP != SV_FLOAT) && (TYP != SV_UINT) && (TYP != SV_INT)) {     // incompatible types
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.Value(Generic) : Incorrect TestValue data type - must be Float, Int, or Unsigned",
                        NO_SITES, TestValue[ii], __FILE__, __LINE__);
                good = false;
            }
            SV_CONFIG CFG = UTL_SV_Helpers::GetVarConfig(TestValue[ii]);
            if ((CFG != SV_SCALAR_M) && (CFG != SV_ARRAY_M1D)) {                // incompatible configs
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.Value(Generic) : Incorrect TestValue data config - must be M or M1D",
                        NO_SITES, TestValue[ii], __FILE__, __LINE__);
                good = false;
            }
            BasicVar LL = (LowLimit != UTL_VOID) ? ((LowLimit.GetSize() != num) ? LowLimit[0] : LowLimit[ii]) : UTL_VOID;
            if ((LL != UTL_VOID) && (UTL_SV_Helpers::GetVarType(LL) != TYP)) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.Value(Generic) : Incompatible parameter type",
                        (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID, NO_SITES,
                        "TestValue", TestValue, "LowLimit", LowLimit, __FILE__, __LINE__);
                good = false;
            }
            if ((LL != UTL_VOID) && (UTL_SV_Helpers::GetVarConfig(LL) != CFG)) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.Value(Generic) : Incompatible parameter config",
                        (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID, NO_SITES,
                        "TestValue", TestValue, "LowLimit", LowLimit, __FILE__, __LINE__);
                good = false;
            }
            BasicVar LH = (HighLimit != UTL_VOID) ? ((HighLimit.GetSize() != num) ? HighLimit[0] : HighLimit[ii]) : UTL_VOID;
            if ((LH != UTL_VOID) && (UTL_SV_Helpers::GetVarType(LH) != TYP)) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.Value(Generic) : Incompatible parameter type",
                        (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID, NO_SITES,
                        "TestValue", TestValue, "HighLimit", LowLimit, __FILE__, __LINE__);
                good = false;
            }
            if ((LH != UTL_VOID) && (UTL_SV_Helpers::GetVarConfig(LH) != CFG)) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.Value(Generic) : Incompatible parameter config",
                        (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID, NO_SITES,
                        "TestValue", TestValue, "HighLimit", LowLimit, __FILE__, __LINE__);
                good = false;
            }
            BasicVar &OF = (ORFail != UTL_VOID) ? ((ORFail.GetSize() != num) ? ORFail[0] : ORFail[ii]) : UTL_VOID;
            if (good) {
                const BasicVar testValueVar( TestValue[ii] );
                switch(TYP) {
                    case SV_FLOAT:
                        if (CFG == SV_SCALAR_M)
                            AccumResult(Ret, utl_DLValue(
                                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                                static_cast<const FloatM &>(testValueVar),
                                static_cast<const FloatM &>(LL),
                                static_cast<const FloatM &>(LH),
                                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                                (BoolM &)OF,
                                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                                ExpectedResult, DLOGEnable));
                        else if (CFG == SV_ARRAY_M1D)
                            AccumResult(Ret, utl_DLValue(
                                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                                static_cast<const FloatM1D &>(testValueVar),
                                static_cast<const FloatM1D &>(LL),
                                static_cast<const FloatM1D &>(LH),
                                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                                (BoolM1D &)OF,
                                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                                ExpectedResult, DLOGEnable));
                        break;
                    case SV_UINT:
                        if (CFG == SV_SCALAR_M)
                            AccumResult(Ret, utl_DLValue(
                                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                                static_cast<const UnsignedM &>(testValueVar),
                                static_cast<const UnsignedM &>(LL),
                                static_cast<const UnsignedM &>(LH),
                                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                                (BoolM &)OF,
                                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                                ExpectedResult, DLOGEnable));
                        else if (CFG == SV_ARRAY_M1D)
                            AccumResult(Ret, utl_DLValue(
                                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                                static_cast<const UnsignedM1D &>(testValueVar),
                                static_cast<const UnsignedM1D &>(LL),
                                static_cast<const UnsignedM1D &>(LH),
                                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                                (BoolM1D &)OF,
                                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                                ExpectedResult, DLOGEnable));
                        break;
                    case SV_INT:
                        if (CFG == SV_SCALAR_M)
                            AccumResult(Ret, utl_DLValue(
                                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                                static_cast<const IntM &>(testValueVar),
                                static_cast<const IntM &>(LL),
                                static_cast<const IntM &>(LH),
                                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                                (BoolM &)OF,
                                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                                ExpectedResult, DLOGEnable));
                        else if (CFG == SV_ARRAY_M1D)
                            AccumResult(Ret, utl_DLValue(
                                (Pins != UTL_VOID) ? ((Pins.GetSize() != num) ? Pins[0] : Pins[ii]) : UTL_VOID,
                                static_cast<const IntM1D &>(testValueVar),
                                static_cast<const IntM1D &>(LL),
                                static_cast<const IntM1D &>(LH),
                                (Units != UTL_VOID) ? ((Units.GetSize() != num) ? Units[0] : Units[ii]) : UTL_VOID,
                                (Comment != UTL_VOID) ? ((Comment.GetSize() != num) ? Comment[0] : Comment[ii]) : UTL_VOID,
                                (FailBin != UTL_VOID) ? ((FailBin.GetSize() != num) ? FailBin[0] : FailBin[ii]) : UTL_VOID,
                                (BoolM1D &)OF,
                                (MinorID != UTL_VOID) ? IntS((MinorID.GetSize() != num) ? MinorID[0] : MinorID[ii]) : UTL_VOID,
                                ExpectedResult, DLOGEnable));
                        break;

                    default: break;
                }
            }
        }
    }
    return Ret;
}

// *****************************************************************************

//------------------------------------------------------------------------------
static void dlogFunctional(bool             HasFails,
                           const PinML&     Pins,
                           const TMResultM& PatternResult,
                           const StringS&   Comment,
                           const BoolS&     DLOGEnable,
                           const IntS&      TestNum,
                           LimitStruct *    Limits)
{
    DL_RegisterTestNumbers(TestNum, Limits);

    // Chraracterization shmoo logging
    if (UTLDatalogMethod::GetCharacterizationMode() != UTLDatalogMethod::CHARACTERIZATION_OFF)
    {
        // concat the result name to use
        std::stringstream strm;
        std::string temp;
        UTLTsrDatabase::DefaultTestText((const char *)Comment, temp);
        if (temp.size() > 0)
            strm << temp;
        strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
        utl_LogCharResults(Pins, PatternResult, UTL_VOID, strm.str().c_str(), strm.str().c_str());
    }

    StringS TestText = Comment;
    bool need_test_text = true;
    // Use a lambda to reduce copy/paste code
    auto fillTestText = [&](){
        if (!need_test_text)
            return;
        std::string str;
        UTLTsrDatabase::DefaultTestText((const char *)Comment, str);
        TestText = str.c_str();
        need_test_text = false;
    };

    bool uiiEnabled = LTXC::Uxi::isDatalogSubscribed();
    bool datalogEnabled = false;
    if (DLOGEnable == true)
    {
        incNumTestsExecuted(); // Always increment this if EnaDL is set to true - see DLOG.GetNumTestsExecuted doxygen

        bool is_on = false, is_fail = false;
        UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
        datalogEnabled = is_on || (is_fail && HasFails);
    }

    if (datalogEnabled || uiiEnabled) {                   // process datalog
        fillTestText();
        int limit_struct_id = (Limits != NULL) ? (int)Limits -> GetTestNumber() : -1;
        DatalogFunctional FData(Pins, PatternResult, TestText, TestNum, limit_struct_id);

        if (datalogEnabled)
        {
            UTLDatalogMethod::DoCollection("FunctionalTest", &FData, HasFails);
            if (EV_CURTP -> GetScanDlogEnable())
                UTLDatalogMethod::DoCollection("ScanTest", &FData, HasFails);
        }
        if (uiiEnabled)
            LTXC::Uxi::testData(FData);
    }
    if (UTLDatalogMethod::GetTSREnable()) {
        fillTestText();
        UTLTsrDatabase &TSR = UTLTsrDatabase::GetTSR();
        TSR.AddResult(TestNum, TestText, PatternResult);
    }
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::Functional (const PinML& Pins,
                           const TMResultM& PatternResult,
                           const StringS& Comment,
                           const StringS& FailBin,
                           BoolM& ORFail,
                           const IntS& MinorID,
                           const ExpectedResultS& ExpectedResult,
                           const BoolS& DLOGEnable)
{
    UTL_TRACE_BIFS_MSITE();

    // if verify bin is required, verify that we have a valid fail bin specified
    if (EV_CURTP->GetVerifyBinMode() &&
        (FailBin == UTL_VOID || !TR_FindSymbol(FailBin, EV_BIN))) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                  "A valid bin must be specified when VerifyBin mode is active.");
        return TM_FAIL;
    }

    TMResultM res(TM_PASS);
    bool HasFails = false;
    if ((ExpectedResult == UTL_VOID) || (ExpectedResult != ER_DONT_CARE)) {
        bool ex_pass = ((ExpectedResult == UTL_VOID) || (ExpectedResult == ER_PASS)) ? true : false;
        HasFails = (ex_pass ? PatternResult.AnyEqual(UTL::TM_FAIL) : PatternResult.AnyEqual(UTL::TM_PASS));
        TM_RESULT fail_state = (ex_pass ? TM_FAIL : TM_PASS);
        if (HasFails && (FailBin != UTL_VOID)) {                // process fail binning
            BaseSymbol *BinObj = TR_FindSymbol(FailBin, EV_BIN);
            if (BinObj != NULL) {
                ev_SiteInfo fail_sites;
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
                    if (PatternResult[*s1] == fail_state)
                        fail_sites.AddSite(ev_SiteNumber(*s1));
                ev_SiteInfo SavedSites = EV_CURTP -> GetEnabledSites();
                ev_SiteInfo SavedActive = EV_CURTP -> GetActiveSites();
                EV_CURTP -> GetEnabledSites().SetSite(fail_sites);
                BinObj -> Execute();
                EV_CURTP -> GetEnabledSites().SetSite(SavedSites);
                EV_CURTP -> GetActiveSites().SetSite(SavedActive);              // this has to be done after restoring Enabled sites
            }
        }
        if (ORFail != UTL_VOID)
            ORFail |= PatternResult.Equal(fail_state);

        if (ex_pass)
            res = PatternResult;
        else {
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1)
                if (PatternResult[*s1] == fail_state)
                    res[*s1] = TM_FAIL;
        }
    }

    // process datalog & TSR
    // only call GetTestID if we are not in characterization.
    int testID = 0;
    bool dlDisable = UTLDatalogMethod::GetMasterControl();
    if (dlDisable == false)
        testID =  RunTimeCache::GetTestID(MinorID);
    dlogFunctional(HasFails, Pins, PatternResult, Comment, DLOGEnable, testID, NULL);

    if (EV_CURTP->GetFailOverRideFilter() == EV_FILTER_ON)
        return TM_PASS;
    return res;
}


// *****************************************************************************
// Pin based Float Characterization statements
void UTL_DLOG::CharacterizationValue (const PinML& Pins,
                           const FloatM& TestValue,
                           const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    if ((false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) ||
        (UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode())) return;

    utl_LogCharResults(Pins, TestValue, UTL_VOID, ResultName, ResultName);
}

void UTL_DLOG::CharacterizationValue (const PinML& Pins,
                            const FloatM1D& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    if ((false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) ||
        (UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode())) return;

    utl_LogCharResults(Pins, TestValue, UTL_VOID, ResultName, ResultName);
}

void UTL_DLOG::CharacterizationValue (const ArrayOfPinML& Pins,
                            const ArrayOfFloatM& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    //  if (false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) return;
    if ((UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode()) ||
        (NULL == UTLDatalogMethod::GetShmooData())) return;

    int numValues = TestValue.GetSize();
    int numPins = (Pins != UTL_VOID ? Pins.GetSize() : 0);
    for (int idx = 0; idx < numValues; ++idx) {
        const FloatM &value = TestValue[idx];
        if (value == UTL_VOID) {
            continue;
        }
        std::stringstream strm;
        strm << ResultName;
        strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
        utl_LogCharResults((idx < numPins ? Pins[idx] :
                            (Pins != UTL_VOID ? Pins[0] : PinML(UTL_VOID))),
                           value, UTL_VOID, ResultName, strm.str().c_str());
    }
}

void UTL_DLOG::CharacterizationValue (const ArrayOfPinML& Pins,
                            const ArrayOfFloatM1D& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    // if (false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) return;
    if ((UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode()) ||
        (NULL == UTLDatalogMethod::GetShmooData())) return;

    int numValues = TestValue.GetSize();
    int numPins = (Pins != UTL_VOID ? Pins.GetSize() : 0);
    for (int idx = 0; idx < numValues; ++idx) {
        const FloatM1D &value = TestValue[idx];
        if (value == UTL_VOID) {
            continue;
        }
        std::stringstream strm;
        strm << ResultName;
        strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
        utl_LogCharResults((idx < numPins ? Pins[idx] :
                            (Pins != UTL_VOID ? Pins[0] : PinML(UTL_VOID))),
                           value, UTL_VOID, ResultName, strm.str().c_str());
    }
}

// *****************************************************************************
// Pin based Unsigned Characterization statements
void UTL_DLOG::CharacterizationValue (const PinML& Pins,
                            const UnsignedM& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    if ((false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) ||
        (UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode())) return;

    utl_LogCharResults(Pins, TestValue, UTL_VOID, ResultName, ResultName);
}

void UTL_DLOG::CharacterizationValue (const PinML& Pins,
                            const UnsignedM1D& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    if ((false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) ||
        (UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode())) return;

    utl_LogCharResults(Pins, TestValue, UTL_VOID, ResultName, ResultName);
}

void UTL_DLOG::CharacterizationValue (const ArrayOfPinML& Pins,
                            const ArrayOfUnsignedM& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    // if (false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) return;
    if ((UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode()) ||
        (NULL == UTLDatalogMethod::GetShmooData())) return;

    int numValues = TestValue.GetSize();
    int numPins = (Pins != UTL_VOID ? Pins.GetSize() : 0);
    for (int idx = 0; idx < numValues; ++idx) {
        const UnsignedM &value = TestValue[idx];
        if (value == UTL_VOID) {
            continue;
        }
        std::stringstream strm;
        strm << ResultName;
        strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
        utl_LogCharResults((idx < numPins ? Pins[idx] :
                            (Pins != UTL_VOID ? Pins[0] : PinML(UTL_VOID))),
                           value, UTL_VOID, ResultName, strm.str().c_str());
    }
}

void UTL_DLOG::CharacterizationValue (const ArrayOfPinML& Pins,
                            const ArrayOfUnsignedM1D& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    // if (false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) return;
    if ((UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode()) ||
        (NULL == UTLDatalogMethod::GetShmooData())) return;

    int numValues = TestValue.GetSize();
    int numPins = (Pins != UTL_VOID ? Pins.GetSize() : 0);
    for (int idx = 0; idx < numValues; ++idx) {
        const UnsignedM1D &value = TestValue[idx];
        if (value == UTL_VOID) {
            continue;
        }
        std::stringstream strm;
        strm << ResultName;
        strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
        utl_LogCharResults((idx < numPins ? Pins[idx] :
                            (Pins != UTL_VOID ? Pins[0] : PinML(UTL_VOID))),
                           value, UTL_VOID, ResultName, strm.str().c_str());
    }
}

// *****************************************************************************
// Pin based Int Characterization statements
void UTL_DLOG::CharacterizationValue (const PinML& Pins,
                            const IntM& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    if ((false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) ||
        (UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode())) return;

    utl_LogCharResults(Pins, TestValue, UTL_VOID, ResultName, ResultName);
}

void UTL_DLOG::CharacterizationValue (const PinML& Pins,
                            const IntM1D& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    if ((false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) ||
        (UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode())) return;

    utl_LogCharResults(Pins, TestValue, UTL_VOID, ResultName, ResultName);
}

void UTL_DLOG::CharacterizationValue (const ArrayOfPinML& Pins,
                            const ArrayOfIntM& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    // if (false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) return;
    if ((UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode()) ||
        (NULL == UTLDatalogMethod::GetShmooData())) return;

    int numValues = TestValue.GetSize();
    int numPins = (Pins != UTL_VOID ? Pins.GetSize() : 0);
    for (int idx = 0; idx < numValues; ++idx) {
        const IntM &value = TestValue[idx];
        if (value == UTL_VOID) {
            continue;
        }
        std::stringstream strm;
        strm << ResultName;
        strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
        utl_LogCharResults((idx < numPins ? Pins[idx] :
                            (Pins != UTL_VOID ? Pins[0] : PinML(UTL_VOID))),
                           value, UTL_VOID, ResultName, strm.str().c_str());
    }
}

void UTL_DLOG::CharacterizationValue (const ArrayOfPinML& Pins,
                            const ArrayOfIntM1D& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    // if (false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) return;
    if ((UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode()) ||
        (NULL == UTLDatalogMethod::GetShmooData())) return;

    int numValues = TestValue.GetSize();
    int numPins = (Pins != UTL_VOID ? Pins.GetSize() : 0);
    for (int idx = 0; idx < numValues; ++idx) {
        const IntM1D &value = TestValue[idx];
        if (value == UTL_VOID) {
            continue;
        }
        std::string name(ResultName);
        std::stringstream strm;
        strm << ResultName;
        strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
        utl_LogCharResults((idx < numPins ? Pins[idx] :
                            (Pins != UTL_VOID ? Pins[0] : PinML(UTL_VOID))),
                           value, UTL_VOID, ResultName, strm.str().c_str());
    }
}

// *****************************************************************************
// Pin based TMResult Characterization statements
void UTL_DLOG::CharacterizationValue (const PinML& Pins,
                            const TMResultM& TestValue,
                            const StringS& ResultName)
{
    UTL_TRACE_BIFS_MSITE();
    if ((false == RunTimeCache::GetCharacterizationResultEnable(ResultName)) ||
        (UTLDatalogMethod::CHARACTERIZATION_OFF == UTLDatalogMethod::GetCharacterizationMode())) return;

    utl_LogCharResults(Pins, TestValue, UTL_VOID, ResultName, ResultName);
}


//------------------------------------------------------------------------------
static TMResultM utl_DLFunctional(const TMResultM       &PatternResult,
                                  const StringS&         Comment,
                                  const IntS&            TestNum,
                                  const BoolS&           DLOGEnable,
                                  BaseSymbol            *FailBin,
                                  BaseSymbol            *PassBin,
                                  const ExpectedResultS &ExpectedResult,
                                  bool                   DowngradingEnabled,
                                  LimitStruct *          Limits)
{
    TMResultM res(TM_PASS);
    bool      hasFails = false;

    if (ExpectedResult == UTL_VOID || ExpectedResult != ER_DONT_CARE) {
        bool      expectPass = (ExpectedResult == UTL_VOID || ExpectedResult == ER_PASS);
        TM_RESULT failRes    = (expectPass ? TM_FAIL : TM_PASS);

        ev_SiteInfo failSites;
        ev_SiteInfo passSites;
        for (SiteIter itr = ActiveSites.Begin(); !itr.End(); ++itr) {
            const SITE site = *itr;
            if (PatternResult[site] == failRes) {
                hasFails  = true;
                res[site] = TM_FAIL;
                failSites.AddSite(ev_SiteNumber(site));
                UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
                if (EV_CURTP->GetSamplingEnable() && limitTable->IsSamplingEnabled()) {
                    utl_LimitStruct *utlLimit = getLimitStruct(*Limits);
                    if (utlLimit != NULL) {
                        UTL_LimitStruct *UTLLimit = utlLimit->GetLimitStruct();
                        if (UTLLimit != NULL) {
                            UTLLimit->SetTestFailPerSite(site);
                            if (UTLLimit->GetSamplingEnable() == false) { // non sampled LS
                                LTXC::GetNonSamplingFails().set(size_t(site));
                            }
                        }
                    }
                }
            }
            else if (DowngradingEnabled)
                passSites.AddSite(ev_SiteNumber(site));
        }

        // process fail binning
        if (hasFails) {
            if (!verifyBin(FailBin))
                return TM_FAIL;
            if (FailBin)
                executeBin(FailBin, failSites);
        }

        // process pass binning if downgrading is enabled
        if (passSites.NumberOfSites() > 0) {
            if (!verifyBin(PassBin))
                return TM_FAIL;
            if (PassBin)
                executeBin(PassBin, passSites);
        }
    }

    // process datalog & TSR
    dlogFunctional(hasFails, UTL_VOID, PatternResult, Comment, DLOGEnable, TestNum, Limits);

    if (EV_CURTP->GetFailOverRideFilter() == EV_FILTER_ON)
        return TM_PASS;

    return res;
}

// *****************************************************************************

void UTL_DLOG::Text       (const StringS& Text)
{
    bool is_on = false, is_fail = false;
    UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
    if (is_on) {
        UTL_TRACE_BIFS_SSITE();
        DatalogText TData(Text, false);
        UTLDatalogMethod::DoCollection("Text", &TData);
    }
}

void UTL_DLOG::DebugText  (const StringS& Text)
{
    bool is_on = false, is_fail = false;
    UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
    if (is_on || is_fail) {
        UTL_TRACE_BIFS_SSITE();
        DatalogText TData(Text, true);
        UTLDatalogMethod::DoCollection("Text", &TData, true);           // indicate a fail so debug text comes out in fail only mode.
    }
}

void UTL_DLOG::Generic   (const ArrayOfBasicVar& Data)
{
    bool is_on = false, is_fail = false;
    UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
    if (is_on) {
        UTL_TRACE_BIFS_SSITE();
        DatalogGeneric GData(Data);
        UTLDatalogMethod::DoCollection("Generic", &GData);
    }
}

namespace
{
    void AccumulateSiteResult (UTL_MT_StackS& stack)
    {
        // Pop pointers to the arguments from the stack:

        // test_result
        TMResultS & oldResult       = static_cast<TMResultS &>(stack.PopEnumS());
        // new_result
        TMResultS const & newResult = static_cast<TMResultS const &>(stack.PopConstEnumS());

        TM_RESULT oldVal = oldResult;
        TM_RESULT newVal = newResult;

        if (oldVal == TM_PASS || oldVal == TM_NOTEST) {
            switch (newVal) {
                case TM_PASS:
                case TM_FAIL:
                case TM_PARAM_FAIL:
                case TM_REPAIRABLE:
                case TM_TIMEOUT: { oldResult = newVal; break; }
                case TM_NOTEST:
                default: { break; }
            }
        }
    }
}


TMResultM UTL_DLOG::AccumulateResults  (TMResultM &test_result, const TMResultM new_result)
{
    UTL_TRACE_BIFS_MSITE();

    // accumulates non-passing site results from new_result into passing sites in test_result

    UTL_MT_Stack stack;
    stack.Push( test_result );
    stack.Push( new_result );
    UTL_MT_Execute( AccumulateSiteResult, stack );

    return test_result;
}


// *****************************************************************************
// Value and Functional interfaces using LimitStruct

namespace {
    enum APIType { ValueLS, ArrayLS_BasicVar, ArrayLS_ArrayOfBasicVar };

    inline const char *getAPIName(APIType apiType) {
        return (apiType == ValueLS ? "ValueLS" : "ArrayLS");
    }

    inline bool incByLimit(const BasicVar &val, const LimitStruct &lim) {
        return (UTL_SV_Helpers::GetVarConfig(val) == SV_ARRAY_M1D && lim.GetIncrement() == INC_BY_LIMITSTRUCT);
    }

    inline int getValueSize(const BasicVar &value) {
        // get value array size
        switch (UTL_SV_Helpers::GetVarType(value)) {
            case SV_INT  : return static_cast<const IntM1D &>(value).GetSize();
            case SV_UINT : return static_cast<const UnsignedM1D &>(value).GetSize();
            case SV_FLOAT: return static_cast<const FloatM1D &>(value).GetSize();
            default: break;
        }
        return 0;
    }

    inline void addNoTest(TMResultM &res, IntM &noTests) {
        if (res.AnyEqual(TM_NOTEST))
            for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
                if (res[*site] == TM_NOTEST)
                    ++noTests[*site];
    }

    inline void setNoTest(TMResultM &res, IntM &noTests, int num) {
        // set result to TM_NOTEST if all results are TM_NOTEST
        if (num > 0 && noTests.AnyEqual(num))
            for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
                if (noTests[*site] == num)
                    res[*site] = TM_NOTEST;
    }

    class LimitTableInfo {
      public:
        LimitTableInfo(const LimitStruct &lim) : first(lim), curLoc(-1), useNext(false) {}
        int         getNumLimits() const    { return numLimits; }
        bool        initialized() const     { return (curLoc >= 0); }
        bool        hasNext() const         { return useNext; }
        LimitStruct getNext()               { return limitTable.GetLimit(++curLoc); }
        LimitStruct getLimit(int idx) const { return (curLoc + idx == firstLoc ? first :
                                                      limitTable.GetLimit(curLoc + idx)); }

        bool init(int numValues = 0)
        {
            // find the start location of limits in the limit table
            utl_LimitStruct *utlLimit = getLimitStruct(first);
            if (utlLimit)
                curLoc = utlLimit->GetLimitStructIndex();
            if (curLoc < 0) {
                UTL_ReportError(UTL_ERR_INTERNAL, "Cannot find the start location of "
                                "LimitStruct in LimitTable", 0, __FILE__, __LINE__);
                return false;
            }
            firstLoc = curLoc;

            // get active limit table
            limitTable = TestProg.GetActiveLimitTable();
            if (!limitTable.Valid()) {
                UTL_ReportError(UTL_ERR_INTERNAL, "No Active LimitTable is defined",
                                0, __FILE__, __LINE__);
                return false;
            }
            tableSize = limitTable.GetNumberOfLimits();

            if (numValues > 0)
                return setNumLimits(numValues, utlLimit->GetTestNumber());
            return true;
        }

        void incCurLoc() { if (curLoc < tableSize - 1) ++curLoc; }
        bool reInit(LimitStruct &lim, const BasicVar &val, bool next) {
            if (next) {
                if (curLoc < tableSize - 1) lim = getNext();
                else ++curLoc;
            }
            return setNumLimits(incByLimit(val, lim) ? getValueSize(val) : 1,
                                lim.GetTestNumber());
        }

        void resetCachedPointers()
        {
            cachedPointers.resize(0);
        }
        void addCachedPointers(utl_LimitStruct *internalLS, UTL_LimitStruct *sharedMemLS)
        {
            cachedPointers.push_back(std::make_pair(internalLS, sharedMemLS));
        }
        int numCachedPointers() const
        {
            return cachedPointers.size();
        }
        utl_LimitStruct *getInternalLS(int index) const
        {
            if ((index >= 0) && (index < cachedPointers.size()))
                return cachedPointers[index].first;
            return nullptr;
        }
        UTL_LimitStruct *getSharedMemLS(int index) const
        {
            if ((index >= 0) && (index < cachedPointers.size()))
                return cachedPointers[index].second;
            return nullptr;
        }

      private:
        LimitTableInfo();
        LimitTableInfo(const LimitTableInfo &);

        bool setNumLimits(int numVals, int testNum) {
            // check if there are enough limits
            if (tableSize - curLoc < numVals) {
                char buf[256];
                snprintf(buf, 256, "DLOG.ArrayLS(): Insufficient LimitStructs in the "
                         "LimitTable from TestNumber '%d' for TestValue", testNum);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
                return false;
            }

            numLimits = numVals;
            useNext   = (numLimits > 1);
            return true;
        }

        const LimitStruct &first;      // limit used for this object creation
        int                firstLoc;   // location of first in the active table
        LimitTable         limitTable; // active limit table
        int                tableSize;  // active limit table size
        int                curLoc;     // current limit location in the active limit table
        int                numLimits;  // # of limits to use
        bool               useNext;    // true if enough limits in the table for value

        std::vector<std::pair<utl_LimitStruct *, UTL_LimitStruct *> > cachedPointers;
    };
}

//------------------------------------------------------------------------------
static void accumulateResult(const TMResultM &result, LimitStruct &limits)
{
    if (result == UTL_VOID)
        return;

    // Send the result to the LimitStruct to be updated.
    //The check is done in the LimitStruct to determine if this result should be used.
    // use utl_LimitStruct because LimitStruct has no SetResult() interface
    utl_LimitStruct *utlLimit = getLimitStruct(limits);
    if (utlLimit)
        utlLimit->UpdateResult(result);
}

//------------------------------------------------------------------------------
static inline bool valid(const IntS &testNum)
{
    return (testNum.Valid() && testNum > 0);
}

//------------------------------------------------------------------------------
static inline bool valid(const LimitStruct &limits)
{
    return (limits.Valid() ? valid(limits.GetTestNumber()) : false);
}

//------------------------------------------------------------------------------
static inline bool validActive(const LimitStruct &limits)
{
    if (limits.Valid()) {
        utl_LimitStruct *utlLimit = getLimitStruct(limits);
        return (utlLimit && utlLimit->Active() && valid(limits));
    }

    return false;
}

//------------------------------------------------------------------------------
static inline const char *getValueName(bool hasSimVal)
{
    return (hasSimVal ? "SimulateValue" : "TestValue");
}

//------------------------------------------------------------------------------
static inline bool validType(SV_TYPE type)
{
    return (type == SV_FLOAT || type == SV_INT || type == SV_UINT);
}

//------------------------------------------------------------------------------
static inline StringS getFailBinName(const LimitStruct &limits)
{
    const Bin bin = limits.GetFailBin();
    return (bin.Valid() ? bin.GetName() : UTL_VOID);
}

//------------------------------------------------------------------------------
static inline StringS getBinName(const LimitStruct &limits, int idx)
{
    const Bin bin = limits.GetBin(idx);
    return (bin.Valid() ? bin.GetName() : UTL_VOID);
}

//------------------------------------------------------------------------------
static inline void convertMtoM1D(BasicVar &val, int size = 1)
{
    switch (UTL_SV_Helpers::GetVarType(val)) {
    case SV_INT  : val = IntM1D     (size, static_cast<IntM &>(val));      break;
    case SV_UINT : val = UnsignedM1D(size, static_cast<UnsignedM &>(val)); break;
    case SV_FLOAT: val = FloatM1D   (size, static_cast<FloatM &>(val));    break;
    default: break;
    }
}

//------------------------------------------------------------------------------
static inline void convertM1DtoM(BasicVar &val)
{
    // use the first value
    switch (UTL_SV_Helpers::GetVarType(val)) {
    case SV_INT  : val = IntM     (static_cast<IntM1D &>(val)[0]);      break;
    case SV_UINT : val = UnsignedM(static_cast<UnsignedM1D &>(val)[0]); break;
    case SV_FLOAT: val = FloatM   (static_cast<FloatM1D &>(val)[0]);    break;
    default: break;
    }
}

//------------------------------------------------------------------------------
static inline void convertToIntUInt(BasicVar &value, SV_TYPE type)
{
    // value type should be FLOAT and from type should be INT/UINT
    if (type == SV_INT) {
        if (UTL_SV_Helpers::GetVarConfig(value) == SV_SCALAR_M)
            value = (IntM)  static_cast<FloatM &>(value);
        else
            value = (IntM1D)static_cast<FloatM1D &>(value);
    }
    else { // SV_UINT
        if (UTL_SV_Helpers::GetVarConfig(value) == SV_SCALAR_M)
            value = (UnsignedM)  static_cast<FloatM &>(value);
        else
            value = (UnsignedM1D)static_cast<FloatM1D &>(value);
    }
}

//------------------------------------------------------------------------------
static bool compatibleParam(BasicVar   &value,
                            BasicVar   &limitVal,
                            const char *name,
                            bool        hasSimVal,
                            APIType     apiType)
{
    // return true if invalid to let utl_DLValue() handle it
    if (!limitVal.Valid())
        return true;

    // invalid parameter type
    SV_TYPE valType      = UTL_SV_Helpers::GetVarType(value);
    SV_TYPE limitValType = UTL_SV_Helpers::GetVarType(limitVal);
    if (!validType(limitValType) || (valType != limitValType &&
        (limitValType != SV_FLOAT || (valType != SV_INT && valType != SV_UINT)))) {
        char buf[256];
        sprintf(buf, "DLOG.%s(): Incompatible parameter type", getAPIName(apiType));
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, UTL_VOID, NO_SITES,
                        getValueName(hasSimVal), value, name, limitVal, __FILE__, __LINE__);
        return false;
    }

    SV_CONFIG valueCfg    = UTL_SV_Helpers::GetVarConfig(value);
    SV_CONFIG limitValCfg = UTL_SV_Helpers::GetVarConfig(limitVal);

    // if value is M,   limitVal should be M
    // if value is M1D, limitVal should be M or M1D
    if (valueCfg != limitValCfg) {
        if ((limitValCfg != SV_SCALAR_M && limitValCfg != SV_ARRAY_M1D) ||
            (valueCfg == SV_SCALAR_M && limitValCfg == SV_ARRAY_M1D)) {
            char buf[256];
            sprintf(buf, "DLOG.%s(): Incompatible parameter config", getAPIName(apiType));
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, UTL_VOID, NO_SITES,
                            getValueName(hasSimVal), value, name, limitVal, __FILE__, __LINE__);
            return false;
        }

        // convert limitVal from M to M1D because value is M1D & limitVal is M
        convertMtoM1D(limitVal, getValueSize(value));
    }

    return true;
}

//------------------------------------------------------------------------------
static bool validVar(BasicVar &var, const char *name, APIType apiType)
{
    if (!var.Valid())
        return true;

    // check data type
    if (!validType(UTL_SV_Helpers::GetVarType(var))) {
        char buf[256];
        sprintf(buf, "DLOG.%s(): Invalid %s data type. Must be Float, Int, or Unsigned.",
                getAPIName(apiType), name);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
        return false;
    }

    // check data config
    SV_CONFIG cfg = UTL_SV_Helpers::GetVarConfig(var);
    if (cfg != SV_SCALAR_M && cfg != SV_ARRAY_M1D) {
        char buf[256];
        sprintf(buf, "DLOG.%s(): Invalid %s data config. Must be M or M1D.",
                getAPIName(apiType), name);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
        return false;
    }

    return true;
}

//------------------------------------------------------------------------------
static bool validValue(BasicVar              &value,
                       BasicVar              &lowLimit,
                       BasicVar              &highLimit,
                       const LimitStructIncS &inc,
                       bool                   hasSimVal,
                       APIType                apiType)
{
    if (!value.Valid()) {
        // check limits type or config
        if (!validVar(lowLimit, "LowLimit", apiType) ||
            !validVar(highLimit, "HighLimit", apiType))
            return false;

        if (lowLimit.Valid() && highLimit.Valid()) {
            if (UTL_SV_Helpers::GetVarType(lowLimit) != UTL_SV_Helpers::GetVarType(highLimit)) {
                char buf[256];
                sprintf(buf, "DLOG.%s(): Different parameter types", getAPIName(apiType));
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, UTL_VOID, NO_SITES,
                          "LowLimit", lowLimit, "HighLimit", highLimit, __FILE__, __LINE__);
                return false;
            }

            SV_CONFIG lowCfg  = UTL_SV_Helpers::GetVarConfig(lowLimit);
            SV_CONFIG highCfg = UTL_SV_Helpers::GetVarConfig(highLimit);
            if (lowCfg != highCfg) {
                // convert from M to M1D
                if (lowCfg == SV_SCALAR_M)
                    convertMtoM1D(lowLimit, getValueSize(highLimit));
                else if (highCfg == SV_SCALAR_M)
                    convertMtoM1D(highLimit, getValueSize(lowLimit));
            }
        }
        return true;
    }

    // check value type & config
    if (!validVar(value, getValueName(hasSimVal), apiType))
        return false;

    // check if INC_BY_LIMITSTRUCT is used for ValueLS
    if (apiType == ValueLS && inc == INC_BY_LIMITSTRUCT && UTL_SV_Helpers::GetVarConfig(value) == SV_ARRAY_M1D) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "DLOG.ValueLS(): Invalid INC_BY_LIMITSTRUCT is set", 0,
                        __FILE__, __LINE__);
        return false;
    }

    // check if value type is compatible with limit's type
    bool valid = compatibleParam(value, lowLimit, "LowLimit", hasSimVal, apiType);
    if (valid)
        valid = compatibleParam(value, highLimit, "HighLimit", hasSimVal, apiType);

    return valid;
}

//------------------------------------------------------------------------------
static bool compatibleArrParam(BasicVar       &value,
                               const Expr     *limitVal,
                               const char     *name,
                               bool            hasSimVal,
                               LimitStruct    &limit)
{
    // This will verify that the limit valuse are compatible with value.
    // That means that either the value type is the same as limit type
    // or the limit type is Float.
    // Will also verify that the limit values are of type M and not M1D.

    // return true if invalid to let utl_LSDLMValue() handle it
    if (limitVal == NULL)
        return true;

    const ExprFundementalType limType = limitVal->GetFundementalType();

    // return true if invalid to let utl_LSDLMValue() handle it
    if (limType == EXPR_NONE)
        return true;

    if (limType == EXPR_ARRAY) {
        BasicVar limitVar = LimitUtil::convExprToBasicVar((Expr*)limitVal, name, limit.GetUnits());
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.ArrayLS(): Incompatible "
                        "parameter config", UTL_VOID, NO_SITES,
                        getValueName(hasSimVal), value, name, limitVar, __FILE__, __LINE__);

        return false;
    }

    // valid parameter types
    // value and limit are the same type.
    // limit is float and value can be int or unit.
    SV_TYPE valType      = UTL_SV_Helpers::GetVarType(value);
    SV_TYPE limitValType =  translateExprType(limType);
    if (!limitTypeValid(limType) || !validType(limitValType) || (valType != limitValType &&
        (limitValType != SV_FLOAT || (valType != SV_INT && valType != SV_UINT)))) {
        BasicVar limitVar = LimitUtil::convExprToBasicVar((Expr*)limitVal, name, limit.GetUnits());
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.ArrayLS(): Incompatible "
                        "parameter type", UTL_VOID, NO_SITES,
                        getValueName(hasSimVal), value, name, limitVar, __FILE__, __LINE__);
        return false;
    }

    return true;
}

//------------------------------------------------------------------------------
static bool compatibleMParam(BasicVar       &value,
                             const Expr     *limitVal,
                             const char     *name,
                             LimitStruct    &limit)
{
    // This will verify that the limit valuse are compatible with value.
    // That means that either the value type is the same as limit type
    // or the limit type is Float.
    // Will also verify that the limit values are of type M and not M1D.
    if (value.Valid()) {
        if (UTL_SV_Helpers::GetVarConfig(value) != SV_SCALAR_M)
            return false;
    }

    // return true if invalid to let utl_LSDLMValue() handle it
    if (limitVal == NULL)
        return true;

    const ExprFundementalType limType = limitVal->GetFundementalType();

    // return true if invalid to let utl_LSDLMValue() handle it
    if (limType == EXPR_NONE)
        return true;

    // If limit is array then return false.
    if (limType == EXPR_ARRAY)
        return false;


    // valid parameter types
    // Both value and limit are the same type.
    // limit is float and value can be int or unit.
    if (value.Valid()) {
        SV_TYPE valType      = UTL_SV_Helpers::GetVarType(value);
        SV_TYPE limitValType =  translateExprType(limType);
        if (!limitTypeValid(limType) || !validType(limitValType) || (valType != limitValType &&
                                                                     (limitValType != SV_FLOAT || (valType != SV_INT && valType != SV_UINT))))
            return false;
    }
    else {
        if (!limitTypeValid(limType)) {
            return false;
        }
    }

    return true;
}

//------------------------------------------------------------------------------

static void utl_StuffVarExprtoM(BasicVar &var, const Expr &ee, const SV_TYPE &vtype, const double &scale)
{
    int nsites = 0;
    const SITE *sites = utl_Sites::GetActiveSites(nsites);
    switch(vtype) {
    case SV_INT: {
            IntM SV;
            if (ee.IsStatusFlagSet(MULTI_VALUED)) {
                for (int si = 0; si < nsites; ++si)
                    SV[sites[si]] = (int)(ee.GetValue(sites[si]) * scale);
            }
            else 
               SV = (int)(ee.GetValue() * scale);
            var = SV;
        }
        break;
    case SV_UINT: {
            UnsignedM SV;
            if (ee.IsStatusFlagSet(MULTI_VALUED)) {
                for (int si = 0; si < nsites; ++si)
                    SV[sites[si]] = (unsigned int)(ee.GetValue(sites[si]) * scale);
            }
            else 
               SV = (unsigned int)(ee.GetValue() * scale);
            var = SV;
        }
        break;
    default: {
            FloatM SV;
            if (ee.IsStatusFlagSet(MULTI_VALUED)) {
                for (int si = 0; si < nsites; ++si)
                    SV[sites[si]] = ee.GetValue(sites[si]) * scale;
            }
            else 
               SV = ee.GetValue() * scale;
            var = SV;
        } 
        break;
    }
}

static bool utl_StuffLimits(const SV_TYPE &type, BasicVar &LowLimit, BasicVar &HighLimit, utl_LimitStruct *intLS, UTL_LimitStruct *shmLS, const LimitStruct &limits, bool isqa = false, int which_var = 0)
{
    if (intLS != nullptr) {
        if (shmLS != NULL) { 	// shared memory object used
            const char *units = shmLS -> GetUnits();
            double scale = 1.0;
            if ((units != nullptr) && (units[0] != '\0'))
                if (GetScaleFromUnits(units, scale) == false)
                    scale = 1.0;
            int nsites = 0;
            const SITE *sites = utl_Sites::GetActiveSites(nsites);
            Expr *low_ee = shmLS -> GetLowLimit(which_var, isqa);
            if (low_ee != nullptr) {
                ExprFundementalType ftype = low_ee -> GetFundementalType();
                if ((ftype != EXPR_ARRAY) && limitTypeValid(ftype)) {
                    utl_StuffVarExprtoM(LowLimit, *low_ee, type, scale);
                }
            }
            else
                LowLimit = UTL_VOID;
            Expr *high_ee = shmLS -> GetHighLimit(which_var, isqa);
            if (high_ee != nullptr) {
                ExprFundementalType ftype = high_ee -> GetFundementalType();
                if ((ftype != EXPR_ARRAY) && limitTypeValid(ftype)) {
                    utl_StuffVarExprtoM(HighLimit, *high_ee, type, scale);
                }
            }
            else
                HighLimit = UTL_VOID;
        }
        else { 			// local object used
            LowLimit = intLS -> GetLowLimit(which_var);
            HighLimit = intLS -> GetHighLimit(which_var);
        }
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
// Need to access simulate value and if valid and val is valid, convert it to
// match val value type and config. This works by directly transferring from the
// Expression and using accelerators to minimize the impact of creating variables.

static int utl_1D_get_array_size(const BasicVar &val, const SV_TYPE &type, const SV_CONFIG &config)
{
    if (config == SV_ARRAY_M1D) {
        switch(type) {
        case SV_INT:   return static_cast<const IntM1D &>(val).GetSize();
        case SV_UINT:  return static_cast<const UnsignedM1D &>(val).GetSize();
        case SV_FLOAT: return static_cast<const FloatM1D &>(val).GetSize();
        default:
            break;
        }
    }
    return 0;
}

static bool utl_StuffSimM1DtoM1D(BasicVar &sim, const BasicVar &val, const ev_ArrayId &arrid, const Expr &sim_ee, const SV_TYPE &vtype, const SV_CONFIG &vconfig, const int ee_arr_size, const double &scale)
{
    int arr_size = utl_1D_get_array_size(val, vtype, vconfig);
    if (arr_size > 0) {
        bool arr_is_multi = arrid.MultiSiteEnabled();
        const ev_ArrayFloat *arr_float_base = arr_is_multi ? nullptr : arrid.GetConstFloatArray();
        int nsites = 0;
        const SITE *sites = utl_Sites::GetActiveSites(nsites);
        int nsites2 = arr_is_multi ? nsites : 1;
        switch(vtype) {
        case SV_INT: {
                IntM1D SV;
                UTL_SV_Helpers::SetupMultisiteVariable(SV, !arr_is_multi);
                SV.Resize(arr_size, arr_is_multi ? SV_CONTENT_LOSE_NO_INIT : SV_CONTENT_LOSE);
                for (int si = 0; si < nsites2; ++si) {
                    const ev_ArrayFloat *arr_float = arr_is_multi ? sim_ee.GetArrayId(sites[si]).GetConstFloatArray(sites[si]) : arr_float_base;
                    int *start = nullptr, *end = nullptr;
                    if (UTL_SV_Helpers::GetPointersForSite(SV, sites[si], start, end)) {
                        for (int ii = 0; ii < arr_size; ++ii) {
                            int from = (ii < ee_arr_size) ? ii : 0;
                            start[ii] = (int)(arr_float[from] * scale);
                        }
                    }
                }
                sim = SV;
            }
            break;
        case SV_UINT: {
                UnsignedM1D SV;
                UTL_SV_Helpers::SetupMultisiteVariable(SV, !arr_is_multi);
                SV.Resize(arr_size, arr_is_multi ? SV_CONTENT_LOSE_NO_INIT : SV_CONTENT_LOSE);
                for (int si = 0; si < nsites2; ++si) {
                    const ev_ArrayFloat *arr_float = arr_is_multi ? sim_ee.GetArrayId(sites[si]).GetConstFloatArray(sites[si]) : arr_float_base;
                    unsigned int *start = nullptr, *end = nullptr;
                    if (UTL_SV_Helpers::GetPointersForSite(SV, sites[si], start, end)) {
                        for (int ii = 0; ii < arr_size; ++ii) {
                            int from = (ii < ee_arr_size) ? ii : 0;
                            start[ii] = (unsigned)(arr_float[from] * scale);
                        }
                    }
                }
                sim = SV;
            }
            break;
        default: {
                FloatM1D SV;
                UTL_SV_Helpers::SetupMultisiteVariable(SV, !arr_is_multi);
                SV.Resize(arr_size, arr_is_multi ? SV_CONTENT_LOSE_NO_INIT : SV_CONTENT_LOSE);
                for (int si = 0; si < nsites2; ++si) {
                    const ev_ArrayFloat *arr_float = arr_is_multi ? sim_ee.GetArrayId(sites[si]).GetConstFloatArray(sites[si]) : arr_float_base;
                    double *start = nullptr, *end = nullptr;
                    if (UTL_SV_Helpers::GetPointersForSite(SV, sites[si], start, end)) {
                        for (int ii = 0; ii < arr_size; ++ii) {
                            int from = (ii < ee_arr_size) ? ii : 0;
                            start[ii] = arr_float[from] * scale;
                        }
                    }
                }
                sim = SV;
            } 
            break;
        }
        return true;
    }
    return false;
}

static bool utl_StuffSimM1DtoM(BasicVar &sim, const ev_ArrayId &arrid, const Expr &sim_ee, const SV_TYPE &vtype, const double &scale)
{
    int nsites = 0;
    const SITE *sites = utl_Sites::GetActiveSites(nsites);
    bool arr_is_multi = arrid.MultiSiteEnabled();
    const ev_ArrayFloat *arr_float_base = arr_is_multi ? nullptr : arrid.GetConstFloatArray();
    switch(vtype) {
    case SV_INT: {
            IntM SV;
            if (arr_is_multi) {
                for (int si = 0; si < nsites; ++si) {
                    const ev_ArrayFloat *arr_float = sim_ee.GetArrayId(sites[si]).GetConstFloatArray(sites[si]);
                    SV[sites[si]] = (int)(arr_float[0] * scale);
                }
            }
            else 
               SV = (int)(arr_float_base[0] * scale);
            sim = SV;
        }
        break;
    case SV_UINT: {
            UnsignedM SV;
            if (arr_is_multi) {
                for (int si = 0; si < nsites; ++si) {
                    const ev_ArrayFloat *arr_float = sim_ee.GetArrayId(sites[si]).GetConstFloatArray(sites[si]);
                    SV[sites[si]] = (unsigned int)(arr_float[0] * scale);
                }
            }
            else 
               SV = (unsigned int)(arr_float_base[0] * scale);
            sim = SV;
        }
        break;
    default: {
            FloatM SV;
            if (arr_is_multi) {
                for (int si = 0; si < nsites; ++si) {
                    const ev_ArrayFloat *arr_float = sim_ee.GetArrayId(sites[si]).GetConstFloatArray(sites[si]);
                    SV[sites[si]] = arr_float[0] * scale;
                }
            }
            else 
               SV = arr_float_base[0] * scale;
            sim = SV;
        } 
        break;
    }
    return true;
}

static bool utl_StuffSimMtoM1D(BasicVar &sim, const BasicVar &val, const Expr &sim_ee, const SV_TYPE &vtype, const SV_CONFIG &vconfig, const double &scale)
{
    int arr_size = utl_1D_get_array_size(val, vtype, vconfig);
    if (arr_size > 0) {
        int nsites = 0;
        const SITE *sites = utl_Sites::GetActiveSites(nsites);
        switch(vtype) {
        case SV_INT: {
                IntM1D SV(arr_size);
                if (sim_ee.IsStatusFlagSet(MULTI_VALUED)) {
                    for (int si = 0; si < nsites; ++si)
                        SV[sites[si]] = (int)(sim_ee.GetValue(sites[si]) * scale);
                }
                else 
                   SV = (int)(sim_ee.GetValue() * scale);
                sim = SV;
            }
            break;
        case SV_UINT: {
                UnsignedM1D SV(arr_size);
                if (sim_ee.IsStatusFlagSet(MULTI_VALUED)) {
                    for (int si = 0; si < nsites; ++si)
                        SV[sites[si]] = (unsigned int)(sim_ee.GetValue(sites[si]) * scale);
                }
                else 
                   SV = (unsigned int)(sim_ee.GetValue() * scale);
                sim = SV;
            }
            break;
        default: {
                FloatM1D SV(arr_size);
                if (sim_ee.IsStatusFlagSet(MULTI_VALUED)) {
                    for (int si = 0; si < nsites; ++si)
                        SV[sites[si]] = sim_ee.GetValue(sites[si]) * scale;
                }
                else 
                   SV = sim_ee.GetValue() * scale;
                sim = SV;
            } 
            break;
        }
        return true;
    }
    return false;
}

// The current implementation of LimitStruct has three levels:
// Customer level (LimitStruct class) - This is a Unison Variable to an Object Access class
// Local level (utl_LimitStruct class) - This provides the ability for the user to dynamically define the LimitStruct
// Shared memory level (UTL_LimitStruct class) - This is a LimitStruct that comes from a .csv or from ASCII syntax
// The LimitStruct class points to the utl_LimitStruct class. The utl_LimitStruct goes to local data if defined, othewise
// looks up the active UTL_LimitStruct (Same test number can point to multiple LimitStructs, one per LimitTable where only
// one of the LimitTables can be active at a time). There is a performance issue in the lookup of UTL_LimitStruct which is
// called for every method and there is a performance issue where the Simulate, LowLimit, and HighLimit values come from
// Expr classes and the UTL_LimitStruct uses the ExprToBasicVar service each time a value is asked for.
// This service is only for the Simulate value when run in simulate mode and it directly converts the data to BasicVar with
// the minimum overhead. The LimitStruct design should be considered for refactor for performance reasons.
bool utl_StuffSimulateValue(BasicVar &sim, const BasicVar &val, utl_LimitStruct *intLS, UTL_LimitStruct *shmLS, const LimitStruct &limits)
{
    if (intLS == nullptr) {
        sim = UTL_VOID;
        return false;
    }
    if ((val.Valid() == false) || (shmLS == nullptr)) {
        sim = intLS -> GetSimulateValue();
        return true;
    }
    if (val.Valid() && (shmLS != nullptr)) {		// shmLS will be NULL if it is a local LimitStruct
        Expr *sim_ee = shmLS -> GetSimValue();
        if (sim_ee != nullptr) {
            ExprFundementalType ftype = sim_ee -> GetFundementalType();
            if ((ftype == EXPR_ARRAY) || limitTypeValid(ftype)) {
                SV_TYPE vtype = UTL_SV_Helpers::GetVarType(val);
                SV_CONFIG vconfig = UTL_SV_Helpers::GetVarConfig(val);
                const char *units = shmLS -> GetUnits();
                double scale = 1.0;
                if ((units != nullptr) && (units[0] != '\0'))
                    if (GetScaleFromUnits(units, scale) == false)
                        scale = 1.0;
                if (ftype == EXPR_ARRAY) {		// This means sim wants to be SV_ARRAY_M1D
                    ev_ArrayId arrid = sim_ee -> GetArrayId();
                    int ee_arr_size = arrid.GetNumPoints();
                    if (ee_arr_size > 0) {
                        if (vconfig == SV_ARRAY_M1D) {	// SV_ARRAY_M1D to SV_ARRAY_M1D
                            if (utl_StuffSimM1DtoM1D(sim, val, arrid, *sim_ee, vtype, vconfig, ee_arr_size, scale))
                                return true;
                        }
                        else {				// SV_ARRAY_M1D to SV_SCALAR_M, first value taken for simulate value
                            if (utl_StuffSimM1DtoM(sim, arrid, *sim_ee, vtype, scale))
                                return true;
                        }
                    }
                }
                else {					// This means sim wants to be SV_SCALAR_M
                    if (vconfig == SV_ARRAY_M1D) {	// SV_SCALAR_M to SV_ARRAY_M1D, same value in all positions of array
                        if (utl_StuffSimMtoM1D(sim, val, *sim_ee, vtype, vconfig, scale))
                            return true;
                    }
                    else {				// SV_SCALAR_M to SV_SCALAR_M
                        utl_StuffVarExprtoM(sim, *sim_ee, vtype, scale);
                        return true;
                    }
                }
            }
        }
    }
    sim = UTL_VOID;
    return false;
}

//------------------------------------------------------------------------------

class limit_seq_sim_value {
public:
    limit_seq_sim_value() : valType(SV_TYPE_NONE), valSize(0), fptr(), iptr(), uptr() { }
    ~limit_seq_sim_value() { }

    bool setValue(BasicVar &value, const SV_TYPE &type);
    SV_TYPE getValueType() const { return valType; }
    int getValueSize() const { return valSize; }
    bool setSimValue(int idx, utl_LimitStruct *intLS, UTL_LimitStruct *shmLS, bool &hasSimVal, const LimitStruct &);
private:
    SV_TYPE valType;
    int valSize;
    std::vector<double *> fptr;
    std::vector<int *> iptr;
    std::vector<unsigned int *> uptr;

    limit_seq_sim_value(const limit_seq_sim_value &);
    limit_seq_sim_value &operator=(const limit_seq_sim_value &);
};

bool limit_seq_sim_value::setValue(BasicVar &value, const SV_TYPE &type)
{
    if (validType(type) && (UTL_SV_Helpers::GetVarConfig(value) == SV_ARRAY_M1D)) {
        valType = type;
        switch(valType) {
        case SV_INT: {
                valSize = UTL_SV_Helpers::GetPointersForActive(value, iptr);
            }
            break;
        case SV_UINT: {
                valSize = UTL_SV_Helpers::GetPointersForActive(value, uptr);
            }
            break;
        default: {
                valSize = UTL_SV_Helpers::GetPointersForActive(value, fptr);
            }
            break;
        }
        return true;
    }
    return false;
}

bool limit_seq_sim_value::setSimValue(int idx, utl_LimitStruct *intLS, UTL_LimitStruct *shmLS, bool &hasSimVal, const LimitStruct &limit)
{
    hasSimVal = false;
    if ((idx >= 0) && (idx < valSize)) {
        int nsites = 0, si = 0;
        const SITE *sites = utl_Sites::GetActiveSites(nsites);
        if (shmLS != nullptr) {	// shared memory based LimitStruct - get simulate from its Expr
            Expr *ee = shmLS -> GetSimValue();
            if (ee != NULL) {
                ExprFundementalType ftype = ee -> GetFundementalType();
                if (ftype == EXPR_ARRAY) {
                    char buf[4096];
                    sprintf(buf, "DLOG.ArrayLS(): Invalid SimulateValue data config in Test Number %d."
                            " Must be M.", static_cast<int>(limit.GetTestNumber()));
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
                    return false;
                }
                if (!limitTypeValid(ftype)) {
                    char buf[4096];
                    sprintf(buf, "DLOG.ArrayLS(): The data type of SimulateValue of Test Number %d "
                            "is incompatible with TestValue", static_cast<int>(limit.GetTestNumber()));
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
                    return false;
                }
                hasSimVal = true;

                // The value should be scaled here
                const char *units = shmLS -> GetUnits();
                double scale = 1.0;
                if ((units != nullptr) && (units[0] != '\0'))
                     if (GetScaleFromUnits(units, scale) == false)
                         scale = 1.0;

                switch(valType) {
                case SV_INT:
                    for (si = 0; si < nsites; ++si)
                        iptr[sites[si]][idx] = (int) ee -> GetValue(sites[si]) * scale;
                    break;
                case SV_UINT:
                    for (si = 0; si < nsites; ++si)
                        uptr[sites[si]][idx] = (unsigned int) ee -> GetValue(sites[si]) * scale;
                    break;
                default:
                    for (si = 0; si < nsites; ++si)
                        fptr[sites[si]][idx] = ee -> GetValue(sites[si]) * scale;
                    break;
                }
            }
        }
        else {
            const BasicVar sim_value = intLS -> GetSimulateValue(); // scaled sim value
            if (sim_value.Valid()) {
                SV_TYPE sim_type = UTL_SV_Helpers::GetVarType(sim_value);
                if (!validType(sim_type)) {
                    char buf[4096];
                    sprintf(buf, "DLOG.ArrayLS(): The data type of SimulateValue of Test Number %d "
                            "is incompatible with TestValue", static_cast<int>(limit.GetTestNumber()));
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
                    return false;
                }
                if (UTL_SV_Helpers::GetVarConfig(sim_value) != SV_SCALAR_M) {
                    char buf[4096];
                    sprintf(buf, "DLOG.ArrayLS(): Invalid SimulateValue data config in Test Number %d."
                            " Must be M.", static_cast<int>(limit.GetTestNumber()));
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
                    return false;
                }
                hasSimVal = true;
                switch(sim_type) {
                case SV_INT: {
                        std::vector<int> vals = UTL_SV_Helpers::GetSiteData(static_cast<const IntM &>(sim_value));
                        switch(valType) {
                        case SV_INT:
                            for (si = 0; si < nsites; ++si)
                                iptr[sites[si]][idx] = vals[sites[si]];
                            break;
                        case SV_UINT:
                            for (si = 0; si < nsites; ++si)
                                uptr[sites[si]][idx] = (unsigned int)vals[sites[si]];
                            break;
                        default:
                            for (si = 0; si < nsites; ++si)
                                fptr[sites[si]][idx] = (double)vals[sites[si]];
                            break;
                        }
                    }
                    break;
                case SV_UINT: {
                        std::vector<unsigned int> vals = UTL_SV_Helpers::GetSiteData(static_cast<const UnsignedM &>(sim_value));
                        switch(valType) {
                        case SV_INT:
                            for (si = 0; si < nsites; ++si)
                                iptr[sites[si]][idx] = (int)vals[sites[si]];
                            break;
                        case SV_UINT:
                            for (si = 0; si < nsites; ++si)
                                uptr[sites[si]][idx] = vals[sites[si]];
                            break;
                        default:
                            for (si = 0; si < nsites; ++si)
                                fptr[sites[si]][idx] = (double)vals[sites[si]];
                            break;
                        }
                    }
                    break;
                default: {
                        std::vector<double> vals = UTL_SV_Helpers::GetSiteData(static_cast<const FloatM &>(sim_value));
                        switch(valType) {
                        case SV_INT:
                            for (si = 0; si < nsites; ++si)
                                iptr[sites[si]][idx] = (int)vals[sites[si]];
                            break;
                        case SV_UINT:
                            for (si = 0; si < nsites; ++si)
                                uptr[sites[si]][idx] = (unsigned int)vals[sites[si]];
                            break;
                        default:
                            for (si = 0; si < nsites; ++si)
                                fptr[sites[si]][idx] = vals[sites[si]];
                            break;
                        }
                    }
                    break;
                }
            }
        }
        return true;
    }
    return false;
}

//------------------------------------------------------------------------------
static bool prepareLimitSeq(BasicVar       &value,
                            LimitTableInfo &limTblInfo)
{
    if (!value.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.ArrayLS(): Invalid TestValue",
                        0, __FILE__, __LINE__);
        return false;
    }

    // check data type
    SV_TYPE type = UTL_SV_Helpers::GetVarType(value);
    if (!validType(type)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.ArrayLS(): Invalid TestValue "
                        "data type. Must be Float, Int, or Unsigned.", 0, __FILE__, __LINE__);
        return false;
    }

    // init limit table info if necessary
    if (!limTblInfo.initialized() && !limTblInfo.init(getValueSize(value)))
        return false;

    // build value list using simulate values if defined
    int  numLimits = limTblInfo.getNumLimits();
    int  lastLimit = numLimits - 1;
    bool hasSimVal = false;
    limit_seq_sim_value seq_sim;
    bool isSim     = !RunTimeCache::ConnectedToTester();
    if (isSim)
        seq_sim.setValue(value, type);
    limTblInfo.resetCachedPointers();
    for (int idx = 0; idx < numLimits; ++idx) {
        // get limit sequentially from the start location
        LimitStruct limit = limTblInfo.getLimit(idx);
        utl_LimitStruct *intLS = getLimitStruct(limit);
        if (intLS == nullptr) {
            UTL_ReportError(UTL_ERR_INTERNAL, "DLOG.ArrayLS(): Invalid LimitStruct"
                            " during Increment By LimitStruct", 0, __FILE__, __LINE__);
            return false;
        }
        UTL_LimitStruct *shmLS = (intLS -> GetLocal() != nullptr) ? nullptr : intLS -> GetLimitStruct(false);
        limTblInfo.addCachedPointers(intLS, shmLS);

        // check ArrayEnd
        if (idx < lastLimit && intLS -> GetArrayEnd()) {
            char buf[256];
            sprintf(buf, "DLOG.ArrayLS(): Invalid ARRAY_END at TestNumber '%d' "
                         "before the end of M1D for Increment by LimitStruct",
                         static_cast<int>(limit.GetTestNumber()));
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
            return false;
        }

        // get sim value if valid
        if (isSim && !seq_sim.setSimValue(idx, intLS, shmLS, hasSimVal, limit))
            return false;
    }

    // verify all limits are compatible with value
    // value should be M1D and limits should be M for now
    for (int idx = 0; idx < numLimits; ++idx) {
        // get limit sequentially from the start location
        LimitStruct limit = limTblInfo.getLimit(idx);

        int nlimits = limit.GetNumberOfLimitSets();
        if (nlimits < 1) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"No Limit Sets in Limit Table.");
            return false;
        }
        for (int ii = 0; ii < nlimits; ii++) {
            // check if limit type is compatible with value type
            if (!compatibleArrParam(value, GetLowLimitExpr(limit, ii), "LowLimit", hasSimVal, limit) ||
                !compatibleArrParam(value, GetHighLimitExpr(limit, ii), "HighLimit", hasSimVal, limit))
                return false;
        }
    }
    return true;
}

//------------------------------------------------------------------------------
static StringS getUnits(const LimitStruct &limits)
{
    StringS     units   = limits.GetUnits();
    StringS     unitStr = units;

    // add prefix "=" if unit is invalid to prevent any scaling
    // in DatalogBaseUserData::CalculateUnitScale()
    if (unitStr.Length() && unitStr[0] != '\0' &&
        !EV_CURTP->GetUserDefinedUnit(unitStr) && !isSystemDefinedUnit(unitStr)) {
        if (EV_CURTP -> get_limit_scale_level() == 0) {
            units  = "=";
            units += unitStr;
        }
        else {
            char buff[8192];
            sprintf(buff, "Unit \"%s\" assigned to LimitStruct \"%s\"is not a recognized unit type or not a scale of a unit type.\n Please define this unit using TestProg.DefineUnitString() or TestProg.DefineBaseUnitString().", (const char *)unitStr, (const char *)limits.GetName());
            UTL_ReportCriticalError(buff);
        }
    }

    return units;
}

//------------------------------------------------------------------------------
static void execFailBin(const StringS &failBin)
{
    BaseSymbol *bin = 0;
    if (failBin != UTL_VOID && failBin.Length() > 0) {
        bin = TR_FindSymbol(failBin, EV_BIN);
        if (!bin) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid bin specified.");
            return;
        }
    }

    // if verify bin is required, verify that we have a valid fail bin specified
    if (EV_CURTP->GetVerifyBinMode() && !bin) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "A valid bin must be specified when VerifyBin mode is active.");
        return;
    }

    if (bin)
        bin->Execute();
}

//------------------------------------------------------------------------------
static bool utl_GetQABin(const LimitStruct &Limits, Bin &bin)
{
    bool result = false;
    bin = UTL_VOID;

    // Use the QA  bin if present.
    // else use the defaultQABin if present,
    // else keep the Fail bin.
    Bin QABin = Limits.GetQABin();
    if (QABin.Valid()) {
        bin = QABin;
        result = true;
    }
    else {
        // How to get defaultQABin
        LimitTable limitTable = TestProg.GetActiveLimitTable();
        if (limitTable.Valid()) {
            FlowControlInfo header = limitTable.GetFlowControlInfo();
            Bin defaultQABin = header.QADefaultBin;
            if (defaultQABin.Valid()) {
                bin = defaultQABin;
                result = true;
            }
        }
    }

    // if didn't find a QA bin then try to find a fail bin and use that.
    if (result == false) {
        int nlimits = Limits.GetNumberOfLimitSets();
        for (int ii=0; ii < nlimits; ii++) {
            Bin tbin = Limits.GetBin(ii);
            if (tbin.Valid()) {
                if (FAIL_BIN == tbin.GetBinStatus()) {
                    result = true;
                    bin = tbin;
                    break;
                }
            }
        }
    }

    return result;
}

//------------------------------------------------------------------------------
template <class LT>
static bool utl_SwitchILQABinAndLimits(const LimitStruct &Limits, LT &LoLimit, LT &HiLimit, Bin &bin)
{
    bool result = false;

    // replace the Fail limits and bin with QA limits and bin if bin is valid.
    if (bin.Valid() && (FAIL_BIN == bin.GetBinStatus())) {
        // Use the QA  bin if present.
        // else use the defaultQABin if present,
        // else keep the Fail bin.
        Bin QABin = Limits.GetQABin();
        if (QABin.Valid()) {
            bin = QABin;
        }
        else {
            // How to get defaultQABin
            LimitTable limitTable = TestProg.GetActiveLimitTable();
            if (limitTable.Valid()) {
                FlowControlInfo header = limitTable.GetFlowControlInfo();
                Bin defaultQABin = header.QADefaultBin;
                if (defaultQABin.Valid()) {
                    bin = defaultQABin;
                }
            }
        }

        // Get the QA limits and if they are valid use them
        BasicVar tempLow = Limits.GetQALowLimit();
        BasicVar tempHigh = Limits.GetQAHighLimit();
        LT &qaLow = static_cast<LT&>(tempLow);
        LT &qaHigh = static_cast<LT&>(tempHigh);
        if (isValid(qaLow)) {
            LoLimit = qaLow;
        }
        if (isValid(qaHigh)) {
            HiLimit = qaHigh;
        }
        result = true;
    }
    return result;
}

//------------------------------------------------------------------------------
static bool utl_SwitchMILQABinAndLimits(const LimitStruct &Limits, Expr *&LoLimit, Expr *&HiLimit, Bin &bin)
{
    bool result = false;

    // replace the Fail limits and bin with QA limits and bin if bin is valid.
    if (bin.Valid() && (FAIL_BIN == bin.GetBinStatus())) {
        // Use the QA  bin if present.
        // else use the defaultQABin if present,
        // else keep the Fail bin.
        Bin QABin = Limits.GetQABin();
        if (QABin.Valid()) {
            bin = QABin;
        }
        else {
            // How to get defaultQABin
            LimitTable limitTable = TestProg.GetActiveLimitTable();
            if (limitTable.Valid()) {
                FlowControlInfo header = limitTable.GetFlowControlInfo();
                Bin defaultQABin = header.QADefaultBin;
                if (defaultQABin.Valid()) {
                    bin = defaultQABin;
                }
            }
        }

        // Get the QA limits and if they are valid use them
        Expr *tempLow = GetQALowLimitExpr(Limits);
        Expr *tempHigh = GetQAHighLimitExpr(Limits);
        if (tempLow) {
            if (limitTypeValid(tempLow->GetFundementalType()))
                LoLimit = tempLow;
        }
        if (tempHigh) {
            if (limitTypeValid(tempHigh->GetFundementalType()))
                HiLimit = tempHigh;
        }

        result = true;
    }
    return result;
}

static StringS utl_GetQABinName(const LimitStruct &Limits)
{
    // Use the QA  bin if present.
    // else use the defaultQABin if present, 
    // else keep the Fail bin.
    Bin QABin = Limits.GetQABin();
    if (QABin.Valid())
        return QABin.GetName();

    LimitTable limitTable = TestProg.GetActiveLimitTable();
    if (limitTable.Valid()) {
        FlowControlInfo header = limitTable.GetFlowControlInfo();
        Bin defaultQABin = header.QADefaultBin;
        if (defaultQABin.Valid())
            return defaultQABin.GetName();
    }

    return UTL_VOID;
}

//------------------------------------------------------------------------------
template <class LT, class VT>
static bool utl_SwitchM1DILQABinAndLimits(const LimitStruct &Limits, VT &Val, LT &LoLimit, LT &HiLimit, Bin &bin, APIType apiType)
{
    typedef typename LT::type limit_primitive_type;

    bool result = false;
    // replace the Fail limits and bin with QA limits and bin if bin is valid..
    if (bin.Valid() && (FAIL_BIN == bin.GetBinStatus())) {
        // Use the QA  bin if present.
        // else use the defaultQABin if present,
        // else keep the Fail bin.
        Bin QABin = Limits.GetQABin();
        if (QABin.Valid()) {
            bin = QABin;
        }
        else {
            // How to get defaultQABin
            LimitTable limitTable = TestProg.GetActiveLimitTable();
            if (limitTable.Valid()) {
                FlowControlInfo header = limitTable.GetFlowControlInfo();
                Bin defaultQABin = header.QADefaultBin;
                if (defaultQABin.Valid()) {
                    bin = defaultQABin;
                }
            }
        }

        // Get the QA limits and if they are valid use them
        BasicVar tempLow = Limits.GetQALowLimit();
        BasicVar tempHigh = Limits.GetQAHighLimit();
        LimitStructIncS inc = Limits.GetIncrement();

        if (validValue(Val, tempLow, tempHigh, inc, false, apiType)) {
            LT &qaLow = static_cast<LT&>(tempLow);
            LT &qaHigh = static_cast<LT&>(tempHigh);
            int qaLoSize = qaLow.Valid() ? qaLow.GetSize() : -1;  // -1 if qaLow is UTL_VOID, 0 if empty
            int qaHiSize = qaHigh.Valid() ? qaHigh.GetSize() : -1;  // -1 if qaHigh is UTL_VOID, 0 if empty
            //int loSize = LoLimit.Valid() ? LoLimit.GetSize() : -1;  // -1 if LimLo is UTL_VOID, 0 if empty
            //int hiSize = HiLimit.Valid() ? HiLimit.GetSize() : -1;  // -1 if LimHi is UTL_VOID, 0 if empty

            bool invalidqaLo  = (qaLoSize  == -1 || invalidValues(qaLow));
            bool invalidqaHi  = (qaHiSize  == -1 || invalidValues(qaHigh));
            bool validQALoLim = isValid(qaLow);
            bool validQAHiLim = isValid(qaHigh);

            // Don't switch if values are invalid.
            if (invalidqaLo && invalidqaHi)
                return result;

            int  nsites;
            const SITE *sites = utl_Sites::GetActiveSites(nsites);
            for (int jj = 0; jj<nsites; jj++)
            {
                const SITE site = sites[jj];
                limit_primitive_type *loStart, *loStop;
                limit_primitive_type *hiStart, *hiStop;
                limit_primitive_type *qaLoStart, *qaLoStop;
                limit_primitive_type *qaHiStart, *qaHiStop;

                bool validQASiteLo = false;
                bool validQASiteHi = false;

                if (validQALoLim) {
                    BOOST_AUTO(loQASite, qaLow[site]);
                    validQASiteLo = isValid(loQASite);
                    if (validQASiteLo) {
                        loQASite.GetPointers(qaLoStart, qaLoStop);
                        if (!qaLoStart || !qaLoStop) {
                            return false;
                        }
                    }
                }
                if (validQAHiLim) {
                    BOOST_AUTO(hiQASite, qaHigh[site]);
                    validQASiteHi = isValid(hiQASite);
                    if (validQASiteHi) {
                        hiQASite.GetPointers(qaHiStart, qaHiStop);
                        if (!qaHiStart || !qaHiStop) {
                            return false;
                        }
                    }
                }
                if (validQALoLim) {
                    if (validQASiteLo) {
                        BOOST_AUTO(loSite, LoLimit[site]);
                        loSite.GetPointers(loStart, loStop);
                        if (!loStart || !loStop) {
                            return false;
                        }
                    }
                }
                if (validQAHiLim) {
                    if (validQASiteHi) {
                        BOOST_AUTO(hiSite, HiLimit[site]);
                        hiSite.GetPointers(hiStart, hiStop);
                        if (!hiStart || !hiStop) {
                            return false;
                        }
                    }
                }

                for(; qaLoStart != qaLoStop; ++qaLoStart, ++qaHiStart, ++loStart, ++hiStart)
                {
                    limit_primitive_type qalo = validQASiteLo ? *qaLoStart : 0;
                    limit_primitive_type qahi = validQASiteHi ? *qaHiStart : 0;
                    limit_primitive_type & lo = *loStart;
                    limit_primitive_type & hi = *hiStart;
                    if (validQASiteLo && (qalo != UTL_VOID_VALUE))
                        lo = qalo;
                    if (validQASiteHi && (qahi != UTL_VOID_VALUE))
                        hi = qahi;

                }
            }
        }
        result = true;
    }
    return result;
}

//------------------------------------------------------------------------------
template <class VT, class LT>
static int utl_expandLimitsToElems(const PinML& Pins,
                                   PinML& NullPins,
                                   std::vector<int> &NullPinMap,
                                   VT &Val,
                                   LT &LimLo,
                                   LT &LimHi,
                                   BaseSymbol *FailBin,
                                   const IntS  &ID, // MinorID or TestNum by IdType
                                   IDType IdType)
{
    // if verify bin is required, verify that we have a valid fail bin specified
    if (verifyBin(FailBin)  == false) {
        return -1;
    }

    // Do parameter checking:
    int ValSize = Val.Valid() ? Val.GetSize() : -1;     // -1 if val is UTL_VOID, 0 if empty
    int LoSize = LimLo.Valid() ? LimLo.GetSize() : -1;  // -1 if LimLo is UTL_VOID, 0 if empty
    int HiSize = LimHi.Valid() ? LimHi.GetSize() : -1;  // -1 if LimHi is UTL_VOID, 0 if empty

    //bool invalidVal = (ValSize == -1 || invalidValues(Val));
    //bool invalidLo  = (LoSize  == -1 || invalidValues(LimLo));
    //bool invalidHi  = (HiSize  == -1 || invalidValues(LimHi));

    if (Pins.ValidGroup())
    {
        int PinCount = Pins.GetNumPins();

        // UTL_VOID is allowed for LimLo/LimHi, not for Val

        // If Val is not the size of Pins, not single value, or UTL_VOID
        // or LoLim is not UTL_VOID, not the size of the PinML, and not a single value
        // or HiLim is not UTL_VOID, not the size of the PinML, and not a single value
        // fault with critical error
        if (ValSize != PinCount && ValSize != 1)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"TestValue parameter should have a size equal to the number of pins in the Pins parameter.");
            if (FailBin) {
                FailBin -> Execute();
            }
            return -1;
        }

        if (LoSize != -1 && LoSize != PinCount && LoSize != 1)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"LowLimit parameter should either be UTL_VOID or have a size equal to the number of pins in the Pins parameter.");
            if (FailBin) {
                FailBin -> Execute();
            }
            return -1;
        }
        if (HiSize != -1 && HiSize != PinCount && HiSize != 1)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"HighLimit parameter should either be UTL_VOID or have a size equal to the number of pins in the Pins parameter.");
            if (FailBin) {
                FailBin -> Execute();
            }
            return -1;
        }

        // Resize Val to the size of Pins when single valued
        if (ValSize != PinCount && ValSize == 1)
        {
            // Resize where necessary using the first value from each site as the default value
            Val = VT(PinCount,Val[0]);
            ValSize = PinCount;
        }

        // Resize LimLo to the size of Pins when single valued
        if (LoSize != PinCount && LoSize == 1)
        {
            LimLo = VT(PinCount,LimLo[0]);
            LoSize = PinCount;
        }

        // Resize LimHi to the size of Pins when single valued
        if (HiSize != PinCount && HiSize == 1)
        {
            LimHi = VT(PinCount,LimHi[0]);
            HiSize = PinCount;
        }

        // process NULL_PIN type if ParametricArray case
        if (ID == UTL_VOID || (int)ID >= 0) {
            // get the index array of NULL_PINs
            std::vector<int> nullPins;
            int size = getNullPins(Pins, nullPins);

            // return if all pins are NULL_PIN
            if (size == PinCount) {
                if (IdType != TestNumType) // update global minor id if necessary
                    RunTimeCache::GetTestID(ID);
                return ValSize;
            }

            // remove NULL_PIN values from the arrays if found
            if (size > 0) {
                ValSize = PinCount - size;
                NullPinMap.reserve(ValSize);
                int nIdx = 0, newIdx = -1;
                for (int idx = 0; idx < PinCount; ++idx) {
                    if (nIdx < size && idx == nullPins[nIdx]) // skip NULL_PIN
                        ++nIdx;
                    else {
                        ++newIdx;
                        NullPinMap.push_back(idx);
                        NullPins += Pins[idx];
                        if (nIdx == 0) continue;
                        Val.SetValue(newIdx, Val[idx]);
                        if (LoSize > 0) LimLo.SetValue(newIdx, LimLo[idx]);
                        if (HiSize > 0) LimHi.SetValue(newIdx, LimHi[idx]);
                    }
                }
                Val.Resize(ValSize);
                if (LoSize > 0) LimLo.Resize(ValSize);
                if (HiSize > 0) LimHi.Resize(ValSize);
            }
        }
    }
    else
    {
        // When we have no pins, resize Lo and Hi limits to the same size as Val when they are single valued
        // Otherwise fault if they are not the same size as Val

        if (LoSize != -1 && LoSize != ValSize)
        {
            if (LoSize == 1)
            {
                LoSize = ValSize;
                LimLo = VT(ValSize,LimLo[0]);
            }
            else
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"LowLimit parameter should either be UTL_VOID or match the size of the TestValue parameter.");
                if (FailBin) {
                    FailBin -> Execute();
                }
                return -1;
            }
        }

        if (HiSize != -1 && HiSize != ValSize)
        {
            if (HiSize == 1)
            {
                HiSize = ValSize;
                LimHi = VT(ValSize,LimHi[0]);
            }
            else
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"HighLimit parameter should either be UTL_VOID or match the size of the TestValue parameter.");
                if (FailBin) {
                    FailBin -> Execute();
                }
                return -1;
            }
        }
    }
    return ValSize;
}

//------------------------------------------------------------------------------
template<class T, class V>
static bool utl_FindM1DDowngradeBin(const PinML& Pins,
                                 const LimitStruct &Limits,
                                 PinML& NullPins,
                                 std::vector<int>& NullPinMap,
                                 V &Val,
                                 T &LoLimit,
                                 T &HiLimit,
                                 StringM &BinName,
                                 const IntS  &ID, // MinorID or TestNum by IdType
                                 IDType IdType,
                                 APIType apiType,
                                 bool isILQA)
{
    typedef typename T::type limit_primitive_type;
    typedef typename V::type value_primitive_type;

    // Walk thru each set of limits for each element.
    // The rule is if any element is fail then mark all fail.
    // else use tightest limits which all elements pass.

    int nlimits = Limits.GetNumberOfLimitSets();

    // find the first failBin since we need to execute that if we have limit issues.
    BaseSymbol *BinObj = NULL;
    for (int ii=0; ii<nlimits; ii++) {
        //bool failbin = false;
        BaseSymbol *BinObj = NULL;
        const Bin bin = Limits.GetBin(ii);
        if (bin.Valid()) {
            if (FAIL_BIN == bin.GetBinStatus()) {
                BinObj = utl_ObjectAccessor::instance().GetSymbol(bin);
                // StringS binname = (bin.Valid() ? bin.GetName() : UTL_VOID);
                // BinObj = TR_FindSymbol(binname, EV_BIN);
                if (BinObj == NULL) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid bin specified.");
                    return false;
                }
                break;
            }
        }
    }

    bool sawValidLow = false;
    bool sawValidHigh = false;
    IntM downgradeBinLoc(-1);
    BoolM siteDone(false);
    BoolM triedFailBin(false);
    BoolM FoundPassBin(false);
    LimitStructIncS inc = Limits.GetIncrement();
    Bin QABin;
    for (int ii=0; ii<nlimits; ii++)
    {
        BasicVar tempLow = Limits.GetLowLimit(ii);
        BasicVar tempHigh = Limits.GetHighLimit(ii);

        if (validValue(Val, tempLow, tempHigh, inc, false, apiType)) {
            T &lowLimit = static_cast<T&>(tempLow);
            T &highLimit = static_cast<T&>(tempHigh);
            int ValSize = Val.Valid() ? Val.GetSize() : -1;     // -1 if val is UTL_VOID, 0 if empty
            int LoSize = lowLimit.Valid() ? lowLimit.GetSize() : -1;  // -1 if LimLo is UTL_VOID, 0 if empty
            int HiSize = highLimit.Valid() ? highLimit.GetSize() : -1;  // -1 if LimHi is UTL_VOID, 0 if empty

            bool invalidVal = (ValSize == -1 || invalidValues(Val));
            bool invalidLo  = (LoSize  == -1 || invalidValues(lowLimit));
            bool invalidHi  = (HiSize  == -1 || invalidValues(highLimit));
            bool validLoLim = isValid(lowLimit);
            bool validHiLim = isValid(highLimit);

            // omit datalog if both test value & limits are invalid
            if (invalidVal && invalidLo && invalidHi) {
                // UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid value and limits.");
                return false;
            }

            // need to find if this is a failbin
            bool failbin = false;
            Bin bin = Limits.GetBin(ii);
            if (bin.Valid()) {
                if (FAIL_BIN == bin.GetBinStatus()) {
                    failbin = true;
                    if (isILQA == true) {
                        QABin = bin; // Need the failbin.
                        utl_SwitchM1DILQABinAndLimits(Limits, Val, lowLimit, highLimit, QABin, apiType);
                    }
                }
            }

            int numElems = utl_expandLimitsToElems(Pins, NullPins, NullPinMap, Val, lowLimit, highLimit, BinObj, ID, IdType);
            if (numElems < 0) {
                return false;
            }

            // size the vars one time here to be used down below.
            if (ii == 0) {
                static_cast<BasicVar&>(LoLimit) = T(numElems);
                static_cast<BasicVar&>(HiLimit) = T(numElems);
            }

            int  nsites;
            const SITE *sites = utl_Sites::GetActiveSites(nsites);
            for (int jj = 0; jj<nsites; jj++)
            {
                const SITE site = sites[jj];
                BOOST_AUTO(gotBinDone, downgradeBinLoc[site]);
                BOOST_AUTO(foundPassBin, FoundPassBin[site]);
                BOOST_AUTO(sitedone, siteDone[site]);
                if (sitedone == false) {
                    BOOST_AUTO(triedfailbin, triedFailBin[site]);
                    value_primitive_type *valStart, *valStop;
                    limit_primitive_type *loValStart, *loValStop;
                    limit_primitive_type *hiValStart, *hiValStop;
                    limit_primitive_type *loStart, *loStop;
                    limit_primitive_type *hiStart, *hiStop;
                    //limit_primitive_type *dlLoStart, *dlLoStop;
                    //limit_primitive_type *dlHiStart, *dlHiStop;

                    bool validSiteLo = false;
                    bool validSiteHi = false;

                    BOOST_AUTO(valSite, Val[site]);
                    valSite.GetPointers(valStart, valStop);
                    if (!valStart || !valStop) {
                        return false;
                    }
                    if (validLoLim) {
                        BOOST_AUTO(loValSite, lowLimit[site]);
                        validSiteLo = isValid(loValSite);
                        if (validSiteLo) {
                            loValSite.GetPointers(loValStart, loValStop);
                            if (!loValStart || !loValStop) {
                                return false;
                            }
                        }
                    }
                    if (validHiLim) {
                        BOOST_AUTO(hiValSite, highLimit[site]);
                        validSiteHi = isValid(hiValSite);
                        if (validSiteHi) {
                            hiValSite.GetPointers(hiValStart, hiValStop);
                            if (!hiValStart || !hiValStop) {
                                return false;
                            }
                        }
                    }
                    BOOST_AUTO(loSite, LoLimit[site]);
                    loSite.GetPointers(loStart, loStop);
                    if (!loStart || !loStop) {
                        return false;
                    }

                    BOOST_AUTO(hiSite, HiLimit[site]);
                    hiSite.GetPointers(hiStart, hiStop);
                    if (!hiStart || !hiStop) {
                        return false;
                    }

                    if (validSiteLo)
                        sawValidLow = true;
                    if (validSiteHi)
                        sawValidHigh = true;

                    bool allElemsPass = true;  // when this becomes false then can skip to next set of bins for this site.
                    gotBinDone = ii;  // Mark this set of bin and limits one time for all elements.
                    for(; valStart != valStop; ++valStart, ++loValStart, ++hiValStart, ++loStart, ++hiStart)
                    {
                        const value_primitive_type val = *valStart;
                        limit_primitive_type loval = validSiteLo ? *loValStart : 0;
                        limit_primitive_type hival = validSiteHi ? *hiValStart : 0;
                        limit_primitive_type & lo = *loStart;
                        limit_primitive_type & hi = *hiStart;

                        // First pass or first fail.
                        // If any element fails then use that fail bin and limit.
                        // Use the first pass bin and limit that all elements pass.

                        if (ii == 0) {
                            if (validSiteLo) {
                                lo = loval;
                            }
                            else {
                                lo = UTL_VOID_VALUE;
                            }

                            if (validSiteHi) {
                                hi = hival;
                            }
                            else {
                                hi = UTL_VOID_VALUE;
                            }
                        }
                        if (failbin == true) {
                            triedfailbin = true;
                            allElemsPass = false;
                            if ((validSiteLo && (val < loval)) || (validSiteHi && (val > hival))) {
                                lo = validSiteLo ? loval : UTL_VOID_VALUE;
                                hi = validSiteHi ? hival : UTL_VOID_VALUE;
                                sitedone = true;
                            }
                        }
                        else if (foundPassBin == false) {
                            if (validSiteLo && validSiteHi) {
                                if (( val >= loval) && (val <= hival)) {
                                    lo = loval;
                                    hi = hival;
                                }
                                else {
                                    allElemsPass = false;
                                }
                            }
                            else if (validSiteLo) {
                                if (val >= loval) {
                                    lo = loval;
                                    hi = UTL_VOID_VALUE;
                                }
                                else {
                                    allElemsPass = false;
                                }
                            }
                            else if (validSiteHi) {
                                if (val <= hival) {
                                    hi = hival;
                                    lo = UTL_VOID_VALUE;
                                }
                                else {
                                    allElemsPass = false;
                                }
                            }
                        }
                        // leave element loop early
                        if ((ii != 0) && (((failbin == false) && (allElemsPass == false)) || (sitedone == true)))
                            break;
                    }
                    // check if all elems in the loop passed.
                    // If so then we are done with that site.
                    if (allElemsPass == true) {
                        sitedone = true;
                    }
                }
            }
        }
    }

    if (!sawValidLow) {
        LoLimit = UTL_VOID;
    }
    if (!sawValidHigh) {
        HiLimit = UTL_VOID;
    }

    // update BinName per site
    int  nsites;
    const SITE *sites = utl_Sites::GetActiveSites(nsites);
    for (int jj = 0; jj<nsites; jj++)
    {
        const SITE site = sites[jj];
        BOOST_AUTO(binLoc, downgradeBinLoc[site]);
        BOOST_AUTO(siteBinName, BinName[site]);

        const Bin bin = Limits.GetBin(binLoc);
        if (bin.Valid()) {
            if ((FAIL_BIN == bin.GetBinStatus()) && (isILQA == true)) {
                siteBinName = (QABin.Valid() ? QABin.GetName() : UTL_VOID);
            }
            else {
                siteBinName = bin.GetName();
            }
        }
        else {
            siteBinName = UTL_VOID;
        }
    }

    return true;
}

//------------------------------------------------------------------------------
template<class VT, class LT>
static void SetIfElseVoid(VT & val, bool _check, const LT & _if)
{
    // This function called for values from BasicVars. If _check if false then set val to UTL_VOID.
    // Otherwise set val to _if.
    if (_check)
        val = _if;
    else
        val = UTL_VOID;
}

//------------------------------------------------------------------------------
template<class VT, class LT>
static void SetIfElseNoFloat(VT & val, bool _check, const LT & _if)
{
    // This function called for values from expressions. If _check if false then set val to TR_NO_FLOAT.
    // Otherwise set val to _if.
    if (_check)
        val = _if;
    else
        val = TR_NO_FLOAT;
}

//------------------------------------------------------------------------------
template<class T, class V>
static bool utl_FindDowngradeBin(const LimitStruct &Limits,
                                 V &Val,
                                 T &LoLimit,
                                 T &HiLimit,
                                 StringM &BinName,
                                 bool isILQA)
{
    typedef typename T::type limit_primitive_type;
    typedef typename V::type value_primitive_type;
    // Walk thru each set of limits.
    // The rule is fist fail or last pass set of limits is the one to use.

    int nlimits = Limits.GetNumberOfLimitSets();
    if (nlimits < 1) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"No Limit Sets in Limit Table.");
        return false;
    }

    // Check the first set of limits to get the type and config.
    BasicVar lowtemp  = Limits.GetLowLimit(0);
    BasicVar hightemp = Limits.GetHighLimit(0);
    if (Val == UTL_VOID && lowtemp == UTL_VOID && hightemp == UTL_VOID) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid value and limits.");
        return false;
    }

    BoolM siteDone(false);
    for (int ii=0; ii<nlimits; ii++) {
        BasicVar tempLow = Limits.GetLowLimit(ii);
        BasicVar tempHi = Limits.GetHighLimit(ii);
        T lowLimit = static_cast<T&>(tempLow);
        T highLimit = static_cast<T&>(tempHi);
        bool validVal = isValid(Val);
        bool validLo  = isValid(lowLimit);
        bool validHi  = isValid(highLimit);

        // omit datalog if both test value & limits are invalid
        if (!validVal && !validLo && !validHi)
            return false;

        if (ii == 0) {
            static_cast<BasicVar&>(LoLimit) = T();
            static_cast<BasicVar&>(HiLimit) = T();
        }

        // need to find if this is a failbin
        bool failbin = false;
        Bin bin = Limits.GetBin(ii);
        if (bin.Valid()) {
            if (FAIL_BIN == bin.GetBinStatus()) {
                failbin = true;
                if (isILQA == true) {
                    utl_SwitchILQABinAndLimits(Limits, lowLimit, highLimit, bin);
                }
            }
        }

        bool isFloat = (UTL_SV_Helpers::GetVarType(Val) == SV_FLOAT);

        int  nsites;
        const SITE *sites = utl_Sites::GetActiveSites(nsites);
        for (int jj = 0; jj < nsites; jj++) {
            const SITE site = sites[jj];
            BOOST_AUTO(sitedone, siteDone[site]);
            if (sitedone == false) {

                value_primitive_type val = 0;
                bool validSiteVal = false;
                BOOST_AUTO(siteVal, validVal ? Val[site] : UTL_VOID);
                if (isValid(siteVal))
                {
                    validSiteVal = true;
                    val = siteVal;
                }
                limit_primitive_type loval = 0;
                bool validSiteLo = false;
                if (validLo)
                {
                    BOOST_AUTO(siteLoVal, lowLimit[site]);
                    if (isValid(siteLoVal))
                    {
                        validSiteLo = true;
                        loval = siteLoVal;
                    }
                }
                limit_primitive_type hival = 0;
                bool validSiteHi = false;
                if (validHi)
                {
                    BOOST_AUTO(siteHiVal, highLimit[site]);
                    if (isValid(siteHiVal))
                    {
                        validSiteHi = true;
                        hival = siteHiVal;
                    }
                }

                BOOST_AUTO(siteLoLimit, LoLimit[site]);
                BOOST_AUTO(siteHiLimit, HiLimit[site]);
                BOOST_AUTO(siteBinName, BinName[site]);


                // process datalog if the test value or limits is invalid
                if (validSiteVal && isFloat &&
                    (std::isnan(val) || siteVal == UTL_FAIL_VALUE)) {
                    // if invalid val then set the Hi and Lo limits and return.
                    // Still want to datalog.
                    SetIfElseVoid(siteLoLimit, validSiteLo, loval);
                    SetIfElseVoid(siteHiLimit, validSiteHi, hival);
                    siteBinName = (bin.Valid() ? bin.GetName() : static_cast<StringS&>(UTL_VOID));

                }
                else if (!validSiteVal) {
                    // if invalid val then set the Hi and Lo limits and return.
                    // Still want to datalog.
                    SetIfElseVoid(siteLoLimit, validSiteLo, loval);
                    SetIfElseVoid(siteHiLimit, validSiteHi, hival);
                    siteBinName = (bin.Valid() ? bin.GetName() : static_cast<StringS&>(UTL_VOID));
                }
                else {
                    if (ii == 0) {
                        SetIfElseVoid(siteLoLimit, validSiteLo, loval);
                        SetIfElseVoid(siteHiLimit, validSiteHi, hival);
                        siteBinName = (bin.Valid() ? bin.GetName() : static_cast<StringS&>(UTL_VOID));
                    }
                    if (failbin == true) {
                        if ((validSiteLo && (val < loval)) || (validSiteHi && (val > hival))) {
                            SetIfElseVoid(siteLoLimit, validSiteLo, loval);
                            SetIfElseVoid(siteHiLimit, validSiteHi, hival);
                            siteBinName = (bin.Valid() ? bin.GetName() : static_cast<StringS&>(UTL_VOID));
                            sitedone = true;
                        }
                    }
                    else {
                        if (validSiteLo && validSiteHi) {
                            if ((val >= loval) && (val <= hival)) {
                                siteLoLimit = loval;
                                siteHiLimit = hival;
                                siteBinName = (bin.Valid() ? bin.GetName() : static_cast<StringS&>(UTL_VOID));
                                sitedone = true;
                            }
                        }
                        else if (validSiteLo) {
                            if (val >= loval) {
                                siteLoLimit = loval;
                                siteHiLimit = UTL_VOID;
                                siteBinName = (bin.Valid() ? bin.GetName() : static_cast<StringS&>(UTL_VOID));
                                sitedone = true;
                            }
                        }
                        else if (validSiteHi) {
                            if (val <= hival) {
                                siteHiLimit = hival;
                                siteLoLimit = UTL_VOID;
                                siteBinName = (bin.Valid() ? bin.GetName() : static_cast<StringS&>(UTL_VOID));
                                sitedone = true;
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}


//------------------------------------------------------------------------------
template<class V>
static bool utl_GetDlogMLimits(const LimitStruct &Limits,
                               V &Val,
                               std::vector<double> &LoLimit,
                               std::vector<double> &HiLimit,
                               std::vector<std::string> &BinName,
                               const bool isILQA, const bool scaleValid, const double &scale)
{
    // Limits is the current LimitStruct.
    // Val is the value to be datalogged.
    // LoLimit is the low limit taken from the LimitStruct that will be used for datalogging.
    // HiLimit is the high limit taken from the LimitStruct that will be used for datalogging.
    // BinName is the name of the bin corresponding to the set of limits being used.
    // isILQA is true when this is a QA test.
    // scaleValid is true if a scale value is needed to be put on the limits.
    // scale is the value needed to scale the limits.

    // This will get the high/low limits from the LimitStruct 1 set at a time and check
    // if Val is within those limits for each site.
    // This will store the limits that it found Val to be within in LoLimit/HiLimit for that site.
    // Will also put the corresponding bin name for that limit set into BinName . The first set of
    // limits are always put into the LoLimit/HiLimit and then overwritten with correct limits if found.
    // This is so there is always a set of limts to test pass/fail against in utl_LSDLMValue.

    typedef typename V::type value_primitive_type;

    // Walk thru each set of limits.
    // The rule is fist fail or first pass set of limits is the one to use.

    int nlimits = Limits.GetNumberOfLimitSets();
    int  nsites;
    const SITE *sites = utl_Sites::GetActiveSites(nsites);

    std::vector<bool> siteDone;
    siteDone.resize(nsites, false);

    BinName.clear();  // clear the contents since filling it in this function.
    BinName.resize(nsites, "UTL_VOID");

    LoLimit.clear();
    LoLimit.resize(nsites, TR_NO_FLOAT);
    HiLimit.clear();
    HiLimit.resize(nsites, TR_NO_FLOAT);

    // Get the guardband if there are any
    double hiGB = 0.0;
    double loGB = 0.0;
    bool applyGB = GetGuardBands(Limits, loGB, hiGB);

    for (int ii=0; ii<nlimits; ii++) {
        Expr* lowLimit = GetLowLimitExpr(Limits, ii);
        Expr* highLimit = GetHighLimitExpr(Limits, ii);
        bool validVal = isValid(Val);
        bool validLo  = false;
        bool validHi  = false;

        ExprFundementalType LoLimType = EXPR_NONE;
        ExprFundementalType HiLimType = EXPR_NONE;
        if (lowLimit)
            LoLimType = lowLimit->GetFundementalType();
        if (highLimit)
            HiLimType = highLimit->GetFundementalType();
        if ((LoLimType != EXPR_NONE) && limitTypeValid(LoLimType))
            validLo = true;
        if ((HiLimType != EXPR_NONE) && limitTypeValid(HiLimType))
            validHi = true;


        // omit datalog if both test value & limits are invalid
        if (!validVal && !validLo && !validHi)
            return false;

        // need to find if this is a failbin and if so switch with ILQA limits if
        // this is a ILQA test.
        bool failbin = false;
        Bin bin = Limits.GetBin(ii);
        if (bin.Valid()) {
            if (FAIL_BIN == bin.GetBinStatus()) {
                failbin = true;
                if (isILQA == true) {
                    utl_SwitchMILQABinAndLimits(Limits, lowLimit, highLimit, bin);
                }
            }
        }

        bool isFloat = (UTL_SV_Helpers::GetVarType(Val) == SV_FLOAT);

        for (int jj = 0; jj < nsites; jj++) {
            const SITE site = sites[jj];

            if (siteDone[jj] == false) {

                // Get per site references to the arrays to store limits into.
                double &siteLoLimit = LoLimit[jj];
                double &siteHiLimit = HiLimit[jj];
                std::string &siteBinName = BinName[jj];
                bool validSiteLo = false;
                bool validSiteHi = false;

                // Get the per site limits if the limits are valid.
                double loval = 0.0;
                double hival = 0.0;
                if (validLo) {
                    loval = GetExprValue(lowLimit, ev_SiteNumber(site), LoLimType, applyGB, false, loGB, scaleValid, scale);  // false to add GB
                    if (loval != TR_NO_FLOAT)
                        validSiteLo = true;
                }
                if (validHi) {
                    hival = GetExprValue(highLimit, ev_SiteNumber(site), HiLimType, applyGB, true, hiGB, scaleValid, scale); // true to subtract GB
                    if (hival != TR_NO_FLOAT)
                        validSiteHi = true;
                }

                //  Get the per site value if Val is valid.
                value_primitive_type val = 0;
                bool validSiteVal = false;
                BOOST_AUTO(siteVal, validVal ? Val[site] : UTL_VOID);
                if (isValid(siteVal))
                {
                    validSiteVal = true;
                    val = siteVal;
                }

                // process datalog if the test value or limits is invalid
                if (validSiteVal && isFloat &&
                    (std::isnan(val) || siteVal == UTL_FAIL_VALUE)) {
                    // if invalid val then set the Hi and Lo limits and return.
                    // Still want to datalog.
                    SetIfElseNoFloat(siteLoLimit, validSiteLo, loval);
                    SetIfElseNoFloat(siteHiLimit, validSiteHi, hival);
                    siteBinName = (bin.Valid() ? bin.GetName() : "UTL_VOID");

                }
                else if (!validSiteVal) {
                    // if invalid val then set the Hi and Lo limits and return.
                    // Still want to datalog.
                    SetIfElseNoFloat(siteLoLimit, validSiteLo, loval);
                    SetIfElseNoFloat(siteHiLimit, validSiteHi, hival);
                    siteBinName = (bin.Valid() ? bin.GetName() : "UTL_VOID");
                }
                else {
                    if (ii == 0) {
                        SetIfElseNoFloat(siteLoLimit, validSiteLo, loval);
                        SetIfElseNoFloat(siteHiLimit, validSiteHi, hival);
                        siteBinName = (bin.Valid() ? bin.GetName() : "UTL_VOID");
                    }
                    if (failbin == true) {
                        if ((validSiteLo && (val < loval)) || (validSiteHi && (val > hival))) {
                            SetIfElseNoFloat(siteLoLimit, validSiteLo, loval);
                            SetIfElseNoFloat(siteHiLimit, validSiteHi, hival);
                            siteBinName = (bin.Valid() ? bin.GetName() : "UTL_VOID");
                            siteDone[jj] = true;
                        }
                    }
                    else {
                        if (validSiteLo && validSiteHi) {
                            if ((val >= loval) && (val <= hival)) {
                                SetIfElseNoFloat(siteLoLimit, validSiteLo, loval);
                                SetIfElseNoFloat(siteHiLimit, validSiteHi, hival);
                                siteBinName = (bin.Valid() ? bin.GetName() : "UTL_VOID");
                                siteDone[jj] = true;
                            }
                        }
                        else if (validSiteLo) {
                            if (val >= loval) {
                                SetIfElseNoFloat(siteLoLimit, validSiteLo, loval);
                                siteHiLimit = TR_NO_FLOAT;
                                siteBinName = (bin.Valid() ? bin.GetName() : "UTL_VOID");
                                siteDone[jj] = true;
                            }
                        }
                        else if (validSiteHi) {
                            if (val <= hival) {
                                SetIfElseNoFloat(siteHiLimit, validSiteHi, hival);
                                siteLoLimit = TR_NO_FLOAT;
                                siteBinName = (bin.Valid() ? bin.GetName() : "UTL_VOID");
                                siteDone[jj] = true;
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}

typedef boost::container::flat_map<StringS, std::vector<SITE> > site_to_bin_map_type;
typedef boost::container::flat_map<std::string, std::vector<SITE> > site_to_bin_map_type2;

template<typename T, typename OT>
static void AddSiteToBinMap(T &Bin2SiteMap, const OT & BinName, SITE site)
{
    typename T::iterator it = Bin2SiteMap.lower_bound(BinName);

    if( it == Bin2SiteMap.end() || it->first != BinName)
    {
        std::vector<SITE> newVector;
        newVector.push_back(site);
        Bin2SiteMap.insert(it, std::make_pair(BinName, newVector));
    }
    else
    {
        it->second.push_back(site);
    }
}


// *****************************************************************************
// Single value with multiple limits

template <class VT, class LT>
TMResultM utl_LSDLValue(
        const PinML& Pins,
        const VT &Val,
        const LT &LimLo,
        const LT &LimHi,
        const LT &DlLimLo,
        const LT &DlLimHi,
        const StringS &Units,
        const StringS &Comment,
        const StringM &BinName,
        BoolM &ORFail,
        const IntS  &ID, // MinorID or TestNum by IdType
        const ExpectedResultS &EX,
        const BoolS &EnaDL,
        bool downgradingEnabled,
        bool QALimitTest,
        bool SingleLimit,
        LimitStruct *Limits,
        IDType IdType = MinorIDType)
{
    TMResultM Res(TM_PASS);
    site_to_bin_map_type Bin2SiteMap;
    Bin2SiteMap.reserve(10);

    bool validVal = isValid(Val);
    bool validLo  = isValid(LimLo);
    bool validHi  = isValid(LimHi);

    // omit datalog if both test value & limits are invalid
    if (!validVal && !validLo && !validHi)
        return TM_NOTEST;

    int  id      = (ID == UTL_VOID ? 0 : (int)ID);
    int  TestNum = 0;
    bool HasFails = false;

    // only call GetTestID if we are not in characterization.
    UTLDatalogMethod::CHARACTERIZATION_MODE charMode = UTLDatalogMethod::GetCharacterizationMode();
    bool dlDisable = UTLDatalogMethod::GetMasterControl();
    if (dlDisable == false)
        TestNum = (IdType != TestNumType ? (int)RunTimeCache::GetTestID(id < 0 ? ~ID : ID) : id);

    // Chraracterization shmoo logging
    std::stringstream strm;
    if (charMode != UTLDatalogMethod::CHARACTERIZATION_OFF)
    {
        // concat the result name to use
        std::string temp;
        UTLTsrDatabase::DefaultTestText((const char *)Comment, temp);
        if (temp.size() > 0)
            strm << temp;
        strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
        utl_LogCharResults(Pins, Val, Units, strm.str().c_str(), strm.str().c_str());
    }

    // process datalog if the test value or limits is invalid
    if (!validVal || (!validLo && !validHi))
        Res = TM_NOTEST;
    else { // valid test value & limits
        if (isNullPinType(Pins)) // return if pin type is NULL_PIN
            return Res;

        DL_RegisterTestNumbers(TestNum, Limits);

        if ((EX == UTL_VOID) || (EX != ER_DONT_CARE)) {
            ev_SiteInfo fail_sites;
            bool ex_pass = ((EX == UTL_VOID) || (EX == ER_PASS)) ? true : false;

            // process test against limits
            bool isFloat = (UTL_SV_Helpers::GetVarType(Val) == SV_FLOAT);
            SITE first_site = NO_SITES;
            int  nsites;
            const SITE *sites = utl_Sites::GetActiveSites(nsites);
            for (int ii = 0; ii < nsites; ii++) {
                bool   siteFail = false;
                const SITE site = sites[ii];
                if (ii == 0) {
                    first_site = site;
                }

                const auto valData = GetSiteValue(Val, site);
                const bool validSiteVal = valData.first;
                const auto valSiteVal = valData.second;

                const auto loData = GetSiteValue(LimLo, site);
                const bool validSiteLo = loData.first;
                const auto loSiteVal = loData.second;

                const auto hiData = GetSiteValue(LimHi, site);
                const bool validSiteHi = hiData.first;
                const auto hiSiteVal = hiData.second;

                if (validSiteVal && isFloat &&
                    (std::isnan(valSiteVal) || (valSiteVal == UTL_FAIL_VALUE))) {
                    siteFail = true;
                }
                else if (!validSiteVal || (!validSiteLo && !validSiteHi)) {
                    Res[site] = TM_NOTEST;
                    continue;
                }
                else if (ex_pass) {
                    if ((validSiteLo && (valSiteVal < loSiteVal)) ||
                        (validSiteHi && (valSiteVal > hiSiteVal)))

                        siteFail = true;
                }
                else {
                    if ((!validSiteLo || (valSiteVal >= loSiteVal)) &&
                        (!validSiteHi || (valSiteVal <= hiSiteVal)))

                        siteFail = true;
                }

                bool locHasFails = false;
                if (siteFail) {
                    locHasFails = true;
                    HasFails  = true;
                    Res[site] = TM_FAIL;
                    if (ORFail != UTL_VOID)                     // process ORFail
                        ORFail[site] = true;
                    fail_sites.AddSite(ev_SiteNumber(site));
                    UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
                    if (EV_CURTP->GetSamplingEnable() && limitTable->IsSamplingEnabled()) {
                        utl_LimitStruct *utlLimit = getLimitStruct(*Limits);
                        if (utlLimit != NULL) {
                            UTL_LimitStruct *UTLLimit = utlLimit->GetLimitStruct();
                            if (UTLLimit != NULL) {
                                UTLLimit->SetTestFailPerSite(site);
                                if (UTLLimit->GetSamplingEnable() == false) { // non sampled LS
                                    LTXC::GetNonSamplingFails().set(size_t(site));
                                }
                            }
                        }
                    }
                }

                if ((downgradingEnabled == true) && (QALimitTest == false)) {
                    BOOST_AUTO(siteBinName, BinName[site]);
                    BaseSymbol *BinObj = NULL;
                    if ((siteBinName != UTL_VOID) && (siteBinName.Length() > 0))
                    {
                        BinObj = TR_FindSymbol(siteBinName, EV_BIN);
                        if (BinObj != NULL) {
                            bool locFailBin = false;
                            const EVO_Bin* obj = ( const EVO_Bin* )BinObj;
                            if (obj->GetBinType() == EVB_FAIL) {
                                locFailBin = true;
                            }
                            if (locFailBin == locHasFails) {
                                AddSiteToBinMap(Bin2SiteMap, siteBinName, site);
                            }
                        }
                        else {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid bin specified.");
                            Res = TM_FAIL;
                            return Res;
                        }
                    }
                    if (!verifyBin(BinObj))
                        return TM_FAIL;
                }
            }

            if ((downgradingEnabled == true) && (QALimitTest == false)) {
                //Iterate thru bins and execute them.
                if (Bin2SiteMap.empty() == false) {
                    BOOST_AUTO(it, Bin2SiteMap.begin());
                    for (; it != Bin2SiteMap.end(); ++it) {
                        ev_SiteInfo cur_sites;
                        std::vector<SITE> &binSites = it->second;
                        int bsize = binSites.size();
                        for (int ii=0; ii <bsize; ++ii) {
                            cur_sites.AddSite(ev_SiteNumber(binSites[ii]));
                        }
                        BaseSymbol *BinObj = TR_FindSymbol(it->first, EV_BIN);
                        if (BinObj != NULL) {
                            ev_SiteInfo SavedSites = EV_CURTP -> GetEnabledSites();
                            ev_SiteInfo SavedActive = EV_CURTP -> GetActiveSites();
                            EV_CURTP -> GetEnabledSites().SetSite(cur_sites);
                            BinObj -> Execute();
                            EV_CURTP -> GetEnabledSites().SetSite(SavedSites);
                            EV_CURTP -> GetActiveSites().SetSite(SavedActive);          // this has to be done after restoring Enabled sites
                        }
                    }
                }
            }
            else {
                // bin only if the test failed
                if (HasFails) {         // process fail binning
                    BaseSymbol *BinObj = NULL;
                    BOOST_AUTO(siteBinName, BinName[first_site]);
                    if ((siteBinName != UTL_VOID) && (siteBinName.Length() > 0))
                    {
                        BinObj = TR_FindSymbol(siteBinName, EV_BIN);
                        if (BinObj == NULL) {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid bin specified.");
                            Res = TM_FAIL;
                            return Res;
                        }
                    }
                    if (!verifyBin(BinObj))
                        return TM_FAIL;

                    if (BinObj) {
                    ev_SiteInfo SavedSites = EV_CURTP -> GetEnabledSites();
                    ev_SiteInfo SavedActive = EV_CURTP -> GetActiveSites();
                    EV_CURTP -> GetEnabledSites().SetSite(fail_sites);
                    BinObj -> Execute();
                    EV_CURTP -> GetEnabledSites().SetSite(SavedSites);
                    EV_CURTP -> GetActiveSites().SetSite(SavedActive);          // this has to be done after restoring Enabled sites
                    }
                }
            }
        }
    }

    // Chraracterization shmoo logging of TMResultM
    if (charMode != UTLDatalogMethod::CHARACTERIZATION_OFF)
    {
        // concat the result name to use
        std::stringstream tmstrm;
        tmstrm << strm.str() << "/PF";
        utl_LogCharResults(Pins, Res, "", tmstrm.str().c_str(), tmstrm.str().c_str());
    }

    // datalog the Val and limits.
    utl_DoDatalogValue(Pins, Val, DlLimLo, DlLimHi, Units, Comment, EnaDL, TestNum, HasFails, Res, Limits != NULL ? (int)Limits -> GetTestNumber() : -1);

    if (EV_CURTP -> GetFailOverRideFilter() == EV_FILTER_ON)
        return TM_PASS;
    return Res;
}

// *****************************************************************************
// Array value with array of multiple limits

template <class VT, class LT>
TMResultM utl_LSDLValue(
        const PinML& Pins,
        PinML& NullPins,
        std::vector<int> &NullPinMap,
        VT Val,
        LT LimLo,
        LT LimHi,
        LT &DlLimLo,
        LT &DlLimHi,
        const StringS &Units,
        const StringS &Comment,
        const StringM &BinName,
        BoolM1D &ORFail,
        const IntS  &ID, // MinorID or TestNum by IdType
        const ExpectedResultS &EX,
        const BoolS &EnaDL,
        bool downgradingEnabled,
        bool QALimitTest,
        bool SingleLimit,
        LimitStruct *Limits,
        IDType IdType = MinorIDType)
{
    TMResultM Res(TM_PASS);

    // SPR130814 - Do parameter checking:
    int ValSize = Val.Valid() ? Val.GetSize() : -1;     // -1 if val is UTL_VOID, 0 if empty
    int LoSize = LimLo.Valid() ? LimLo.GetSize() : -1;  // -1 if LimLo is UTL_VOID, 0 if empty
    int HiSize = LimHi.Valid() ? LimHi.GetSize() : -1;  // -1 if LimHi is UTL_VOID, 0 if empty

    bool invalidVal = (ValSize == -1 || invalidValues(Val));
    bool invalidLo  = (LoSize  == -1 || invalidValues(LimLo));
    bool invalidHi  = (HiSize  == -1 || invalidValues(LimHi));

    // omit datalog if both test value & limits are invalid
    if (invalidVal && invalidLo && invalidHi)
        return TM_NOTEST;

    // process datalog if the test value or limits is invalid
    bool notest = false;

    // only call GetTestID if we are not in characterization.
    UTLDatalogMethod::CHARACTERIZATION_MODE charMode = UTLDatalogMethod::GetCharacterizationMode();
    bool dlDisable = UTLDatalogMethod::GetMasterControl();

    if (invalidVal || (invalidLo && invalidHi)) {
        Res    = TM_NOTEST;
        notest = true;
    }
    else if (SingleLimit) {
        BaseSymbol *BinObj = NULL;
        SiteIter s1 = ActiveSites.Begin();
        SITE site = *s1;
        BOOST_AUTO(siteBinName, BinName[site]);
        if ((siteBinName != UTL_VOID) && (siteBinName.Length() > 0))
        {
            BinObj = TR_FindSymbol(siteBinName, EV_BIN);
        }

        if (Pins.ValidGroup())
        {
            int PinCount = Pins.GetNumPins();

            // UTL_VOID is allowed for LimLo/LimHi, not for Val

            // If Val is not the size of Pins, not single value, or UTL_VOID
            // or LoLim is not UTL_VOID, not the size of the PinML, and not a single value
            // or HiLim is not UTL_VOID, not the size of the PinML, and not a single value
            // fault with critical error
            if (ValSize != PinCount && ValSize != 1)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"TestValue parameter should have a size equal to the number of pins in the Pins parameter.");
                if (BinObj)
                    BinObj -> Execute();
                Res = TM_FAIL;
                return Res;
            }
            if (LoSize != -1 && LoSize != PinCount && LoSize != 1)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"LowLimit parameter should either be UTL_VOID or have a size equal to the number of pins in the Pins parameter.");
                if (BinObj)
                    BinObj -> Execute();
                Res = TM_FAIL;
                return Res;
            }
            if (HiSize != -1 && HiSize != PinCount && HiSize != 1)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"HighLimit parameter should either be UTL_VOID or have a size equal to the number of pins in the Pins parameter.");
                if (BinObj)
                    BinObj -> Execute();
                Res = TM_FAIL;
                return Res;
            }

            // Resize Val to the size of Pins when single valued
            if (ValSize != PinCount && ValSize == 1)
            {
                // Resize where necessary using the first value from each site as the default value
                Val = VT(PinCount,Val[0]);
                ValSize = PinCount;
            }

            // Resize LimLo to the size of Pins when single valued
            if (LoSize != PinCount && LoSize == 1)
            {
                LimLo = VT(PinCount,LimLo[0]);
                LoSize = PinCount;
            }

            // Resize LimHi to the size of Pins when single valued
            if (HiSize != PinCount && HiSize == 1)
            {
                LimHi = VT(PinCount,LimHi[0]);
                HiSize = PinCount;
            }

            // process NULL_PIN type if ParametricArray case
            if (ID == UTL_VOID || (int)ID >= 0) {
                // get the index array of NULL_PINs
                std::vector<int> nullPins;
                int size = getNullPins(Pins, nullPins);

                // return if all pins are NULL_PIN
                if (size == PinCount) {
                    // update global minor id if necessary
                    // only call GetTestID if we are not in characterization.
                    if (IdType != TestNumType && dlDisable == false)
                        RunTimeCache::GetTestID(ID);
                    return Res;
                }

                // remove NULL_PIN values from the arrays if found
                if (size > 0) {
                    ValSize = PinCount - size;
                    NullPinMap.reserve(ValSize);
                    int nIdx = 0, newIdx = -1;
                    for (int idx = 0; idx < PinCount; ++idx) {
                        if (nIdx < size && idx == nullPins[nIdx]) // skip NULL_PIN
                            ++nIdx;
                        else {
                            ++newIdx;
                            NullPinMap.push_back(idx);
                            NullPins += Pins[idx];
                            if (nIdx == 0) continue;
                            Val.SetValue(newIdx, Val[idx]);
                            if (LoSize > 0) LimLo.SetValue(newIdx, LimLo[idx]);
                            if (HiSize > 0) LimHi.SetValue(newIdx, LimHi[idx]);
                        }
                    }
                    Val.Resize(ValSize);
                    if (LoSize > 0) LimLo.Resize(ValSize);
                    if (HiSize > 0) LimHi.Resize(ValSize);
                }
            }
        }
        else
        {
            // When we have no pins, resize Lo and Hi limits to the same size as Val when they are single valued
            // Otherwise fault if they are not the same size as Val

            if (LoSize != -1 && LoSize != ValSize)
            {
                if (LoSize == 1)
                {
                    LoSize = ValSize;
                    LimLo = VT(ValSize,LimLo[0]);
                }
                else
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"LowLimit parameter should either be UTL_VOID or match the size of the TestValue parameter.");
                    if (BinObj)
                        BinObj -> Execute();
                    Res = TM_FAIL;
                    return Res;
                }
            }

            if (HiSize != -1 && HiSize != ValSize)
            {
                if (HiSize == 1)
                {
                    HiSize = ValSize;
                    LimHi = VT(ValSize,LimHi[0]);
                }
                else
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"HighLimit parameter should either be UTL_VOID or match the size of the TestValue parameter.");
                    if (BinObj)
                        BinObj -> Execute();
                    Res = TM_FAIL;
                    return Res;
                }
            }
        }
    }

    // Use to avoid need for const_cast when calling operator[]
    // const avoids the need for forcing a full copy when possible
    const VT & ConstVal(Val);
    const VT & ConstLimLo(LimLo);
    const VT & ConstLimHi(LimHi);
    const VT & ConstDlLimLo(DlLimLo);
    const VT & ConstDlLimHi(DlLimHi);
    bool shmoo_logged = false;  // Flag to see if utl_DLValue is called below since that routine does shmoo logging.

    int id = (ID == UTL_VOID ? 0 : (int)ID);
    if (id < 0) {               // indicates incrementing TestID, implement as multiple calls to Parametric
        // only call GetTestID if we are not in characterization.
        if (dlDisable == false)
            // if IncMinorIDType, increment the global MinorID to continue to increment
            id = (IdType == IncMinorIDType) ? (int)RunTimeCache::GetTestID(UTL_VOID) : ~id;

        int num_pins = Pins.Valid() ? Pins.GetNumPins() : 0;
        if ((ORFail != UTL_VOID) && (ORFail.GetSize() < ValSize))
            ORFail.Resize(ValSize, false);
        BoolM HasFails(false);
        IntM  noTests(0);
        for (int ii = 0; ii < ValSize; ii++) {
            BoolM or_fail;
            shmoo_logged = true;
            TMResultM lres = utl_LSDLValue((ii < num_pins) ? Pins[ii] : PinML(UTL_VOID),
                                           ConstVal[ii],
                                           ConstLimLo.Valid() ? ConstLimLo[ii] : UTL_VOID,
                                           ConstLimHi.Valid() ? ConstLimHi[ii] : UTL_VOID,
                                           ConstDlLimLo.Valid() ? ConstDlLimLo[ii] : UTL_VOID,
                                           ConstDlLimHi.Valid() ? ConstDlLimHi[ii] : UTL_VOID,
                                           Units, Comment, BinName, or_fail, id + ii, EX, EnaDL,
                                           downgradingEnabled, QALimitTest, SingleLimit, Limits, IdType);
            if (notest) continue;
            if (ORFail != UTL_VOID)
                ORFail.SetValue(ii, or_fail);
            if (lres.AnyEqual(TM_FAIL) || lres.AnyEqual(TM_NOTEST))
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SITE site = *s1;
                    if (lres[site] == TM_FAIL)
                        Res[site] = TM_FAIL;
                    else if (lres[site] == TM_NOTEST)
                        ++noTests[site];
                }
        }
        if (!notest && noTests.AnyEqual(ValSize)) {
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                SITE site = *s1;
                if (noTests[site] == ValSize) // all results are TM_NOTEST
                    Res[site] = TM_NOTEST;
            }
        }
        return Res;
    }

    // only call GetTestID if we are not in characterization.
    int TestNum = 0;
    if (dlDisable == false)
        TestNum = (IdType != TestNumType ? (int)RunTimeCache::GetTestID(ID)
                                         : (ID == UTL_VOID ? 0 : (int)ID));

    DL_RegisterTestNumbers(TestNum, Limits);

    // Chraracterization shmoo logging
    std::stringstream strm;
    if (false == shmoo_logged)
    {
        if (charMode != UTLDatalogMethod::CHARACTERIZATION_OFF)
        {
            // concat the result name to use
            std::string temp;
            UTLTsrDatabase::DefaultTestText((const char *)Comment, temp);
            if (temp.size() > 0)
                strm << temp;
            strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
            utl_LogCharResults(Pins, Val, Units, strm.str().c_str(), strm.str().c_str());
        }
    }

    bool HasFails = false;
    TMResultM1D DLRes(ValSize, notest ? TM_NOTEST : TM_PASS);
    if (!notest && (EX == UTL_VOID || EX != ER_DONT_CARE)) {
        site_to_bin_map_type Bin2SiteMap;
        Bin2SiteMap.reserve(10);

        bool ex_pass = ((EX == UTL_VOID) || (EX == ER_PASS)) ? true : false;
        ev_SiteInfo fail_sites;
        SITE first_site = NO_SITES;
        int  nsites;
        const SITE *sites = utl_Sites::GetActiveSites(nsites);
        for (int ii = 0; ii < nsites; ii++) {
            SITE site = sites[ii];
            if (ii == 0) {
                first_site = site;
            }
            bool locHasFails = false;
            BoolS1D tmpORFail(UTL_VOID);
            if (ORFail != UTL_VOID)
                tmpORFail = ORFail[site];
            switch (ev_ProcessPerSiteFails(ConstVal[site],
                                           (ConstLimLo == UTL_VOID) ? UTL_VOID : ConstLimLo[site],
                                           (ConstLimHi == UTL_VOID) ? UTL_VOID : ConstLimHi[site],
                                           tmpORFail, NullPinMap, ex_pass, DLRes[site])) {
            case TM_FAIL:
                {
                HasFails = true;
                locHasFails = true;
                Res[site] = UTL::TM_FAIL;
                fail_sites.AddSite(ev_SiteNumber(site));
                UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
                if (EV_CURTP->GetSamplingEnable() && limitTable->IsSamplingEnabled()) {
                    utl_LimitStruct *utlLimit = getLimitStruct(*Limits);
                    if (utlLimit != NULL) {
                        UTL_LimitStruct *UTLLimit = utlLimit->GetLimitStruct();
                        if (UTLLimit != NULL) {
                            UTLLimit->SetTestFailPerSite(site);
                            if (UTLLimit->GetSamplingEnable() == false) { // non sampled LS
                                LTXC::GetNonSamplingFails().set(size_t(site));
                            }
                        }
                    }
                }
                }
                break;

            case TM_NOTEST:
                Res[site] = TM_NOTEST;
                break;

            default:
                break;
            }

            if (ORFail != UTL_VOID)
                ORFail[site] = tmpORFail;

            if ((downgradingEnabled == true) && (QALimitTest == false)) {
                BOOST_AUTO(siteBinName, BinName[site]);
                BaseSymbol *BinObj = NULL;
                if ((siteBinName != UTL_VOID) && (siteBinName.Length() > 0))
                {
                    BinObj = TR_FindSymbol(siteBinName, EV_BIN);
                    if (BinObj != NULL) {
                        bool locFailBin = false;
                        const EVO_Bin* obj = ( const EVO_Bin* )BinObj;
                        if (obj->GetBinType() == EVB_FAIL) {
                            locFailBin = true;
                        }
                        if (locFailBin == locHasFails) {
                            AddSiteToBinMap(Bin2SiteMap,siteBinName, site);
                        }
                    }
                    else {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid bin specified.");
                        Res = TM_FAIL;
                        return Res;
                    }
                }
                if (!verifyBin(BinObj))
                    return TM_FAIL;
            }
        }

        if ((downgradingEnabled == true) && (QALimitTest == false)) {
            //Iterate thru bins and execute them.
            if (Bin2SiteMap.empty() == false) {
                BOOST_AUTO(it, Bin2SiteMap.begin());
                for (; it != Bin2SiteMap.end(); ++it) {
                    ev_SiteInfo cur_sites;
                    std::vector<SITE> &binSites = it->second;
                    int bsize = binSites.size();
                    for (int ii=0; ii <bsize; ++ii) {
                        cur_sites.AddSite(ev_SiteNumber(binSites[ii]));
                    }
                    BaseSymbol *BinObj = TR_FindSymbol(it->first, EV_BIN);
                    if (BinObj != NULL) {
                        ev_SiteInfo SavedSites = EV_CURTP -> GetEnabledSites();
                        ev_SiteInfo SavedActive = EV_CURTP -> GetActiveSites();
                        EV_CURTP -> GetEnabledSites().SetSite(cur_sites);
                        BinObj -> Execute();
                        EV_CURTP -> GetEnabledSites().SetSite(SavedSites);
                        EV_CURTP -> GetActiveSites().SetSite(SavedActive);              // this has to be done after restoring Enabled sites
                    }
                }
            }
        }
        else {
            // bin only if the test failed
            if (HasFails) {             // process fail binning
                BaseSymbol *BinObj = NULL;
                BOOST_AUTO(siteBinName, BinName[first_site]);
                if ((siteBinName != UTL_VOID) && (siteBinName.Length() > 0))
                {
                    BinObj = TR_FindSymbol(siteBinName, EV_BIN);
                    if (BinObj == NULL) {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid bin specified.");
                        Res = TM_FAIL;
                        return Res;
                    }
                }
                if (!verifyBin(BinObj))
                    return TM_FAIL;

                if (BinObj) {
                ev_SiteInfo SavedSites = EV_CURTP -> GetEnabledSites();
                ev_SiteInfo SavedActive = EV_CURTP -> GetActiveSites();
                EV_CURTP -> GetEnabledSites().SetSite(fail_sites);
                BinObj -> Execute();
                EV_CURTP -> GetEnabledSites().SetSite(SavedSites);
                EV_CURTP -> GetActiveSites().SetSite(SavedActive);              // this has to be done after restoring Enabled sites
                }
            }
        }
    }

    // Chraracterization shmoo logging of TMResultM1D
    if (false == shmoo_logged)
    {
        if (charMode != UTLDatalogMethod::CHARACTERIZATION_OFF)
        {
            // concat the result name to use
            std::stringstream tmstrm;
            tmstrm << strm.str() << "/PF";
            utl_LogCharResults(Pins, DLRes, "", tmstrm.str().c_str(), tmstrm.str().c_str());
        }
    }

    bool need_test_text = true;
    StringS TestText = Comment;
    // Use a lambda to reduce copy/paste code
    auto fillTestText = [&](){
        if (!need_test_text)
            return;
        std::string str;
        UTLTsrDatabase::DefaultTestText((const char *)Comment, str);
        TestText = str.c_str();
        need_test_text = false;
    };

    bool uiiEnabled = LTXC::Uxi::isDatalogSubscribed();
    bool datalogEnabled = false;
    if (EnaDL == true)
    {
        incNumTestsExecuted(); // Always increment this if EnaDL is set to true - see DLOG.GetNumTestsExecuted doxygen

        bool is_on = false, is_fail = false;
        UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
        datalogEnabled = is_on || (is_fail && HasFails);
    }

    if (datalogEnabled || uiiEnabled) {                                 // process datalog
        fillTestText();

        DatalogParametricArray PData((NullPins.Valid() ? NullPins : Pins), ConstVal, (SingleLimit ? ConstLimLo : ConstDlLimLo), (SingleLimit ? ConstLimHi : ConstDlLimHi), DLRes, Units, TestText, TestNum, Limits != NULL ? (int)Limits -> GetTestNumber() : -1);
        if (datalogEnabled)
            UTLDatalogMethod::DoCollection("ParametricTestArray", &PData, HasFails);
        if (uiiEnabled)
            LTXC::Uxi::testData(PData);
    }

    if (UTLDatalogMethod::GetTSREnable()) {
        fillTestText();
        UTLTsrDatabase &TSR = UTLTsrDatabase::GetTSR();
        TSR.AddResult(TestNum, TestText, (NullPins.Valid() ? NullPins : Pins), DLRes, ConstVal);
    }
    if (EV_CURTP -> GetFailOverRideFilter() == EV_FILTER_ON)
        return TM_PASS;
    return Res;
}



// *****************************************************************************
// Single value with multiple limits
template <class VT>
static TMResultM utl_LSDLMValue(
        const PinML& Pins,
        const VT &Val,
        std::vector<double> &LimLo,
        std::vector<double> &LimHi,
        Expr* LimLoExpr,
        Expr* LimHiExpr,
        // Expr* DlLimLo,
        // Expr* DlLimHi,
        BasicVar &DlLimLo,
        BasicVar &DlLimHi,
        const StringS &Units,
        const StringS &Comment,
        const std::vector<std::string> &BinName,
        BoolM &ORFail,
        const IntS  &ID, // MinorID or TestNum by IdType
        const ExpectedResultS &EX,
        const BoolS &EnaDL,
        const bool downgradingEnabled,
        const bool QALimitTest,
        const bool SingleLimitSet,
        LimitStruct *Limits,
        const bool scaleValid,
        const double &scale,
        IDType IdType = MinorIDType)
{
    // Pins are the current set of pins.
    // Val is the current value to be datalogged.
    // LimLo is the array that contains the per site low limit that will be used for pass/fail criteria.
    // LimHi is the array that contains the per site high limit that will be used for pass/fail criteria.
    // LimLoExpr is the expression tht contains the low limit that will be used for pass/fail/criteria.
    // LimHiExpr is the expression tht contains the high limit that will be used for pass/fail/criteria.
    // DlLimLo is the low limit used in the datalog itself. Can be different then the pass/fail value.
    // DlLimHi is the high limit used in the datalog itself. Can be different then the pass/fail value.
    // Units is the string used in datalogs.
    // Comment is the string used in datalogs and characterization.
    // BinName is the array that contains the per site bin to be executed for that site.
    // OrFail is used for per site fails.
    // ID is the test id or minor id.
    // EX is used to switch testing for pass or fail.
    // endDL is true to enable datalogging.
    // downgradingEnabled is true to change binning behavior if downgrading.
    // QALimitTest is true if change binning behavior if forcing QALimits.
    // SingleLimitSet is true to use limits in LimLoExpr/LimHiExpr.  false uses limits in LimLo/LimHi.
    // Limits is the current LimitStruct.
    // scaleValid is true if a scale value is needed to be put on the limits.
    // scale is the value needed to scale the limits.
    // idType is the type of ID.

    // For performance reasons it is desired not to convert limits from expressions to BasicVars and then extract the
    // value out of the BasicVar. This function will use limits from either LimLo/LimHi arrays or LimLoExpr/LimHiExpr
    // depending which ones are valid as determined by the SingleLimitSet flag.


    TMResultM Res(TM_PASS);
    site_to_bin_map_type2 Bin2SiteMap;
    Bin2SiteMap.reserve(10);

    bool validVal = isValid(Val);
    bool validLo = false;
    bool validHi = false;

    // determine if the limits are valid.
    ExprFundementalType LoLimType = EXPR_NONE;
    ExprFundementalType HiLimType = EXPR_NONE;
    double hiGB = 0.0;
    double loGB = 0.0;
    bool applyGB = false;
    if (SingleLimitSet) {
        // low/high expressions should have data in them.
        if (LimLoExpr)
            LoLimType = LimLoExpr->GetFundementalType();
        if (LimHiExpr)
            HiLimType = LimHiExpr->GetFundementalType();
        if ((LoLimType != EXPR_NONE) && limitTypeValid(LoLimType))
            validLo = true;
        if ((HiLimType != EXPR_NONE) && limitTypeValid(HiLimType))
            validHi = true;
        // Get the guardband if there are any
        applyGB = GetGuardBands(*Limits, loGB, hiGB);
    }
    else {
        // The arrays are always valid.
        validLo = true;
        validHi = true;
    }

    // omit datalog if both test value & limits are invalid
    if (!validVal && !validLo && !validHi)
        return TM_NOTEST;

    int  id      = (ID == UTL_VOID ? 0 : (int)ID);
    int  TestNum = 0;
    bool HasFails = false;

    // only call GetTestID if we are not in characterization.
    UTLDatalogMethod::CHARACTERIZATION_MODE charMode = UTLDatalogMethod::GetCharacterizationMode();
    bool dlDisable = UTLDatalogMethod::GetMasterControl();
    if (dlDisable == false)
        TestNum = (IdType != TestNumType ? (int)RunTimeCache::GetTestID(id < 0 ? ~ID : ID) : id);

    // Chraracterization shmoo logging
    std::stringstream strm;
    if (charMode != UTLDatalogMethod::CHARACTERIZATION_OFF)
    {
        // concat the result name to use
        std::string temp;
        UTLTsrDatabase::DefaultTestText((const char *)Comment, temp);
        if (temp.size() > 0)
            strm << temp;
        strm << "/" << UTLDatalogMethod::GetCharacterizationCounter();
        utl_LogCharResults(Pins, Val, Units, strm.str().c_str(), strm.str().c_str());
    }

    // process datalog if the test value or limits is invalid
    if (!validVal || (!validLo && !validHi))
        Res = TM_NOTEST;
    else { // valid test value & limits
        if (isNullPinType(Pins)) // return if pin type is NULL_PIN
            return Res;

        DL_RegisterTestNumbers(TestNum, Limits);

        if ((EX == UTL_VOID) || (EX != ER_DONT_CARE)) {
            ev_SiteInfo fail_sites;
            bool ex_pass = ((EX == UTL_VOID) || (EX == ER_PASS)) ? true : false;

            // process test against limits
            bool isFloat = (UTL_SV_Helpers::GetVarType(Val) == SV_FLOAT);
            int  nsites;
            const SITE *sites = utl_Sites::GetActiveSites(nsites);
            for (int ii = 0; ii < nsites; ii++) {
                bool   siteFail = false;
                const SITE site = sites[ii];

                const auto valData = GetSiteValue(Val, site);
                const bool validSiteVal = valData.first;
                const auto valSiteVal = valData.second;

                bool validSiteLo = false;
                bool validSiteHi = false;

                // The limit values come from expressions using
                //Expr::GetValue(ev_SiteNumber) which always returns double.
                double loval = 0.0;
                double hival = 0.0;

                if (SingleLimitSet == false) {
                    // LimLo/LimHi hold the per site limits to be used for pass/fail criteria.

                    if (validLo) {
                        loval = LimLo[ii];
                        if (loval != TR_NO_FLOAT) {
                            validSiteLo = true;
                        }
                    }
                    if (validHi) {
                        hival = LimHi[ii];;
                        if (hival != TR_NO_FLOAT) {
                            validSiteHi = true;
                        }
                    }
                }
                else {
                    // GetValue[sn] always returns a double.
                    // make sure the expression is valid and the value isn't TR_NO_FLOAT then use it.
                    // It is ok to compare val being any type and limit being double.

                    if (validLo) {
                        loval = GetExprValue(LimLoExpr, ev_SiteNumber(site), LoLimType, applyGB, false, loGB, scaleValid, scale);  // false to add GB
                        if (loval != TR_NO_FLOAT) {
                            validSiteLo = true;
                        }
                    }
                    if (validHi) {
                        hival = GetExprValue(LimHiExpr, ev_SiteNumber(site), HiLimType, applyGB, true, hiGB, scaleValid, scale); // true to subtract GB
                        if (hival != TR_NO_FLOAT)
                            validSiteHi = true;
                    }
                }

                // Now do the comparison of val and limits to determine pass/fail
                if (validSiteVal && isFloat &&
                    (std::isnan(valSiteVal) || (valSiteVal == UTL_FAIL_VALUE))) {
                    siteFail = true;
                }
                else if (!validSiteVal || (!validSiteLo && !validSiteHi)) {
                    Res[site] = TM_NOTEST;
                    continue;
                }
                else if (ex_pass) {
                    if ((validSiteLo && (valSiteVal < loval)) ||
                        (validSiteHi && (valSiteVal > hival)))
                        siteFail = true;
                }
                else {
                    if ((!validSiteLo || (valSiteVal >= loval)) &&
                        (!validSiteHi || (valSiteVal <= hival)))
                        siteFail = true;
                }

                bool locHasFails = false;
                if (siteFail) {
                    locHasFails = true;
                    HasFails  = true;
                    Res[site] = TM_FAIL;
                    if (ORFail != UTL_VOID)                     // process ORFail
                        ORFail[site] = true;
                    fail_sites.AddSite(ev_SiteNumber(site));
                    UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
                    if (EV_CURTP->GetSamplingEnable() && limitTable->IsSamplingEnabled()) {
                        utl_LimitStruct *utlLimit = getLimitStruct(*Limits);
                        if (utlLimit != NULL) {
                            UTL_LimitStruct *UTLLimit = utlLimit->GetLimitStruct();
                            if (UTLLimit != NULL) {
                                UTLLimit->SetTestFailPerSite(site);
                                if (UTLLimit->GetSamplingEnable() == false) { // non sampled LS
                                    LTXC::GetNonSamplingFails().set(size_t(site));
                                }
                            }
                        }
                    }
                }

                // If there could be different bins per site then store
                // which bin is executed for a set of sites.
                if ((downgradingEnabled == true) && (QALimitTest == false)) {
                    // If only 1 set of limits then BinName only has 1 entry in it
                    // since all sites have the same bin.
                    std::string siteBinName("");
                    if (BinName.size() > 0)
                    {
                        if (SingleLimitSet)
                            siteBinName = BinName[0];
                        else
                            siteBinName = BinName[ii];
                    }
                    BaseSymbol *BinObj = NULL;
                    if ((siteBinName.compare("UTL_VOID") != 0) && (siteBinName.size() > 0))
                    {
                        BinObj = TR_FindSymbol(siteBinName.c_str(), EV_BIN);
                        if (BinObj != NULL) {
                            bool locFailBin = false;
                            const EVO_Bin* obj = ( const EVO_Bin* )BinObj;
                            if (obj->GetBinType() == EVB_FAIL) {
                                locFailBin = true;
                            }
                            if (locFailBin == locHasFails) {
                                AddSiteToBinMap(Bin2SiteMap, siteBinName, site);
                            }
                        }
                        else {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid bin specified.");
                            Res = TM_FAIL;
                            return Res;
                        }
                    }
                    if (!verifyBin(BinObj))
                        return TM_FAIL;
                }
            }

            // Now execute the bins per set of sites.
            if ((downgradingEnabled == true) && (QALimitTest == false)) {
                //Iterate thru bins and execute them.
                if (Bin2SiteMap.empty() == false) {
                    BOOST_AUTO(it, Bin2SiteMap.begin());
                    for (; it != Bin2SiteMap.end(); ++it) {
                        ev_SiteInfo cur_sites;
                        std::vector<SITE> &binSites = it->second;
                        int bsize = binSites.size();
                        for (int ii=0; ii <bsize; ++ii) {
                            cur_sites.AddSite(ev_SiteNumber(binSites[ii]));
                        }
                        BaseSymbol *BinObj = TR_FindSymbol(it->first.c_str(), EV_BIN);
                        if (BinObj != NULL) {
                            ev_SiteInfo SavedSites = EV_CURTP -> GetEnabledSites();
                            ev_SiteInfo SavedActive = EV_CURTP -> GetActiveSites();
                            EV_CURTP -> GetEnabledSites().SetSite(cur_sites);
                            BinObj -> Execute();
                            EV_CURTP -> GetEnabledSites().SetSite(SavedSites);
                            EV_CURTP -> GetActiveSites().SetSite(SavedActive);          // this has to be done after restoring Enabled sites
                        }
                    }
                }
            }
            else {
                // bin only if the test failed
                if (HasFails) {         // process fail binning
                    BaseSymbol *BinObj = NULL;
                    std::string siteBinName = BinName[0];
                    if ((siteBinName.compare("UTL_VOID") != 0) && (siteBinName.size() > 0))
                    {
                        BinObj = TR_FindSymbol(siteBinName.c_str(), EV_BIN);
                        if (BinObj == NULL) {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Invalid bin specified.");
                            Res = TM_FAIL;
                            return Res;
                        }
                    }
                    if (!verifyBin(BinObj))
                        return TM_FAIL;

                    if (BinObj) {
                        ev_SiteInfo SavedSites = EV_CURTP -> GetEnabledSites();
                        ev_SiteInfo SavedActive = EV_CURTP -> GetActiveSites();
                        EV_CURTP -> GetEnabledSites().SetSite(fail_sites);
                        BinObj -> Execute();
                        EV_CURTP -> GetEnabledSites().SetSite(SavedSites);
                        EV_CURTP -> GetActiveSites().SetSite(SavedActive);              // this has to be done after restoring Enabled sites
                    }
                }
            }
        }
    }

    // Chraracterization shmoo logging of TMResultM
    if (charMode != UTLDatalogMethod::CHARACTERIZATION_OFF)
    {
        // concat the result name to use
        std::stringstream tmstrm;
        tmstrm << strm.str() << "/PF";
        utl_LogCharResults(Pins, Res, "", tmstrm.str().c_str(), tmstrm.str().c_str());
    }

    // datalog the Val and limits.
    utl_DoDatalogValue(Pins, Val, DlLimLo, DlLimHi, Units, Comment, EnaDL, TestNum, HasFails, Res, Limits != NULL ? (int)Limits -> GetTestNumber() : -1);

    if (EV_CURTP -> GetFailOverRideFilter() == EV_FILTER_ON)
        return TM_PASS;
    return Res;
}

//------------------------------------------------------------------------------
static void makeCompatible(BasicVar const & val,
                    BasicVar & other)
{
    if (UTL_SV_Helpers::GetVarConfig(val) == UTL_SV_Helpers::GetVarConfig(other))
        return;
    if (UTL_SV_Helpers::GetVarConfig(val) == SV_SCALAR_M)
        convertM1DtoM(other);
    else
        convertMtoM1D(other, getValueSize(val));
}

//------------------------------------------------------------------------------
static bool dlogValueLSM(BasicVar           &value,
                         const PinML        &pins,
                         LimitStruct        &limits,
                         const BoolS        &enaDlog,
                         TMResultM          &res,
                         utl_LimitStruct    *intLS,
                         UTL_LimitStruct    *shmLS)
{
    // This function datalogs val of config M.
    // The LimitStruct limits are config M.
    // There's checks at the beginning of this function to verify the config is correct.
    // For performance improvement if the number of limit sets in a LimitStruct is 1
    // then the expressions containing the low/high limits will be passed directly
    // to utl_LSDLMValue and the limit values will be taken from the exprssion in that function.
    // If more than 1 limit set then the low/high limits to be used per site will be stored in
    // a vector as found in utl_GetDlogMLimits and passed to utl_LSDLMValue.

    if (value.Valid()) {
        // check value type
        if (!validType(UTL_SV_Helpers::GetVarType(value))) {
            return false;
        }

        // Check that value is SCALAR_M
        if (UTL_SV_Helpers::GetVarConfig(value) != SV_SCALAR_M)
            return false;
    }

    // If this is a LocalLimitStruct then return.
    // LocalLimitStruct stores limits as BasicVars so other way is better
    if (shmLS == nullptr)
        return false;

    // Check as soon as possible that value is config SCALAR_M and limits are compatible with value.
    // verify value is compatible with limits.
    int nlimits = shmLS -> GetNumberOfLimitSets();
    for (int ii = 0; ii < nlimits; ii++) {
        if (!compatibleMParam(value, GetLowLimitExpr(limits, ii), "LowLimit", limits) ||
            !compatibleMParam(value, GetHighLimitExpr(limits, ii), "HighLimit", limits))
            return false;
    }

    // If made it this far then value is config SCALAR_M and limits are config SCALAR_M and they have
    // compatible types.  Now this code can be similar to dlogArray without iterating thru elements and limits.

    UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
    bool            downgradingEnabled = (limitTable ? limitTable->GetDowngradingEnable() : false);
    bool            QAlimitsRequired = (limitTable ? limitTable->GetQALimitsRequired() : false);

    const ExpectedResultS exp;
    BoolM     orFail(UTL_VOID);

    bool isILQA = IsILQARunning || Is100PCQARunning;
    bool result = false;

    std::vector<std::string> binName; // Should be sized to number of activeSites.
    Expr *lowLimitExpr = NULL;
    Expr *highLimitExpr = NULL;

    // Store the original low/high limits of the first column
    // used to print the limits in datalog
    BasicVar dlLowLimit, dlHighLimit;
    if (utl_StuffLimits(UTL_SV_Helpers::GetVarType(value), dlLowLimit, dlHighLimit, intLS, shmLS, limits) == false)
        return false;

    bool QALimitTest = false;

    if (isILQA && QAlimitsRequired)
    {
        // If this is a ILQA test and QALimits required then do not need to go thru the
        // different limit sets of this LimitStruct. Only use the QA Limits for comparing
        // and datalogging.

        bool qalimit_lo_error = false;
        lowLimitExpr = GetQALowLimitExpr(limits);
        if (lowLimitExpr) {
            if (!limitTypeValid(lowLimitExpr->GetFundementalType()))
                qalimit_lo_error = true;
        }

        bool qalimit_hi_error = false;
        highLimitExpr = GetQAHighLimitExpr(limits);
        if (highLimitExpr) {
            if (!limitTypeValid(highLimitExpr->GetFundementalType()))
                qalimit_hi_error = true;
        }

        if (qalimit_lo_error && qalimit_hi_error)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Valid QA Limits must be specified when QALimitsRequired mode is active.");

            res = TM_FAIL;
            return true;
        }

        // get the limits as BasicVar for datalogging results.
        dlLowLimit = limits.GetQALowLimit();
        dlHighLimit = limits.GetQAHighLimit();

        // Get the QA bin if it exists
        Bin bin = limits.GetBin(0);
        utl_GetQABin(limits, bin);
        // bin.GetName() returns a StringS so only 1 value for all sites.
        binName.push_back((bin.Valid() ? (const char*)bin.GetName() : "UTL_VOID"));

        // Set flags so we can go straight to datalogging without finding downgrade limits.
        result = true;
        QALimitTest =  true;
    }
    else if (isILQA)
    {
        // If this is a ILQA test then use QA Limits for datalogging
        // if the first bin is a fail bin.
        // If the QA limits are not valid then use the orig set of limits
        // for datalogging.

        Bin bin = limits.GetBin(0);
        if (bin.Valid() && bin.GetBinStatus() == FAIL_BIN)
        {
            BasicVar QALowLimit = limits.GetQALowLimit();
            if (isValid(QALowLimit))
                dlLowLimit = QALowLimit;
            BasicVar QAHighLimit = limits.GetQAHighLimit();
            if (isValid(QAHighLimit))
                dlHighLimit = QAHighLimit;
        }
    }

    bool singleLimit = (nlimits == 1);
    std::vector<double> lowLimit;
    std::vector<double> highLimit;
    const StringS Units = getUnits(limits);
    double scale = 0.0;
    bool scale_valid = GetScaleFromUnits(Units, scale);

    // Get the information for singleLimit one time.
    // no need to get it inside of switch statement.
    // If QALimitTest then DO NOT get the limits again since we got them above.
    if (singleLimit && (QALimitTest == false)) {
        Bin bin = limits.GetBin(0);
        lowLimitExpr = GetLowLimitExpr(limits, 0);
        highLimitExpr = GetHighLimitExpr(limits, 0);
        if (isILQA) {
            // switch QA limits and bin for the single limit and bin
            utl_SwitchMILQABinAndLimits(limits, lowLimitExpr, highLimitExpr, bin);
        }
        // push the bin name after ILQA switch in case the bin got switched.
        // bin.GetName() returns a StringS so only 1 value for all sites.
        binName.push_back((bin.Valid() ? (const char*)bin.GetName() : "UTL_VOID"));
        result = true;
    }

    // Set a flag if we got expressions for limits to use.
    // Otherwise need to go thru the LimitStruct and find which limits to use.
    bool SingleLimitSet = false;
    if (singleLimit || QALimitTest)
        SingleLimitSet = true;

    switch (UTL_SV_Helpers::GetVarType(value)) {
    case SV_INT:
        if (SingleLimitSet == false)
        {
            result = utl_GetDlogMLimits(limits,
                                        static_cast<const IntM &>(value),
                                        lowLimit,
                                        highLimit,
                                        binName, isILQA, scale_valid, scale);
        }
        if (result == true)
        {
            res = utl_LSDLMValue(pins,
                                    static_cast<const IntM &>(value),
                                    lowLimit,
                                    highLimit,
                                    lowLimitExpr,
                                    highLimitExpr,
                                    dlLowLimit,
                                    dlHighLimit,
                                    Units, limits.GetDlogText(),
                                    binName, orFail,
                                    limits.GetTestNumber(), exp, enaDlog, downgradingEnabled,
                                    QALimitTest, SingleLimitSet, &limits, scale_valid, scale, TestNumType);
        }
        break;

    case SV_UINT:
        if (SingleLimitSet == false)
        {
            result = utl_GetDlogMLimits(limits,
                                        static_cast<const UnsignedM &>(value),
                                        lowLimit,
                                        highLimit,
                                        binName, isILQA, scale_valid, scale);
        }
        if (result == true)
        {
            res = utl_LSDLMValue(pins,
                                    static_cast<const UnsignedM &>(value),
                                    lowLimit,
                                    highLimit,
                                    lowLimitExpr,
                                    highLimitExpr,
                                    dlLowLimit,
                                    dlHighLimit,
                                    Units, limits.GetDlogText(),
                                    binName, orFail,
                                    limits.GetTestNumber(), exp, enaDlog, downgradingEnabled,
                                    QALimitTest, SingleLimitSet, &limits, scale_valid, scale, TestNumType);
        }
        break;

    default:
        // SV_FLOAT
        if (SingleLimitSet == false)
        {
            result = utl_GetDlogMLimits(limits,
                                        static_cast<const FloatM &>(value),
                                        lowLimit,
                                        highLimit,
                                        binName, isILQA, scale_valid, scale);
        }
        if (result == true)
        {
            res = utl_LSDLMValue(pins,
                                    static_cast<const FloatM &>(value),
                                    lowLimit,
                                    highLimit,
                                    lowLimitExpr,
                                    highLimitExpr,
                                    dlLowLimit,
                                    dlHighLimit,
                                    Units, limits.GetDlogText(),
                                    binName, orFail,
                                    limits.GetTestNumber(), exp, enaDlog, downgradingEnabled,
                                    QALimitTest, SingleLimitSet, &limits, scale_valid, scale, TestNumType);
        }
        break;
    }

    // accumulate result to LimitStruct test result
    accumulateResult(res, limits);

    return true;
}

//------------------------------------------------------------------------------
static TMResultM dlogValueLS(const BasicVar &val,
                             const PinML    &pins,
                             LimitStruct    &limits,
                             const BoolS    &enaDlog,
                             APIType         apiType = ValueLS)
{
    TMResultM res(TM_FAIL);

    utl_LimitStruct *intLS = getLimitStruct(limits);
    if (intLS == nullptr)
        return res;
    UTL_LimitStruct *shmLS = (intLS -> GetLocal() != nullptr) ? nullptr : intLS -> GetLimitStruct(false);       // This will be null if there is a local LimitStruct in limits

    // if in simulation and the sim value is defined use it
    // convert sim value config & type to match the test value if different
    BasicVar sim;
    if (!RunTimeCache::ConnectedToTester()) {
        if (utl_StuffSimulateValue(sim, val, intLS, shmLS, limits) == false) {
            if (sim.Valid() && val != UTL_VOID && validType(UTL_SV_Helpers::GetVarType(sim))) {
                if (UTL_SV_Helpers::GetVarConfig(sim) == SV_SCALAR_M && UTL_SV_Helpers::GetVarConfig(val) == SV_ARRAY_M1D)
                    convertMtoM1D(sim, getValueSize(val));
                else if (UTL_SV_Helpers::GetVarConfig(sim) == SV_ARRAY_M1D && UTL_SV_Helpers::GetVarConfig(val) == SV_SCALAR_M)
                    convertM1DtoM(sim);
    
                if (UTL_SV_Helpers::GetVarType(val) != UTL_SV_Helpers::GetVarType(sim) && UTL_SV_Helpers::GetVarType(sim) == SV_FLOAT &&
                    (UTL_SV_Helpers::GetVarType(val) == SV_INT || UTL_SV_Helpers::GetVarType(val) == SV_UINT))
                    convertToIntUInt(sim, UTL_SV_Helpers::GetVarType(val));
            }
        }
    }
    BasicVar value = (sim.Valid() ? sim : val);


    // For performance improvement pass the LimitStruct and value into this
    // function and check if expressions can be used for getting the low/high limits.
    // If expressions can be used  and we have the correct config and type
    // then the work will be done in dlogValueLSM and will return TMResultM.
    // If expressions cannot be used then continue on below.

    if (dlogValueLSM(value, pins, limits, enaDlog, res, intLS, shmLS)) {
        return res;
    }

    UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
    bool            downgradingEnabled = (limitTable ? limitTable->GetDowngradingEnable() : false);
    bool            QAlimitsRequired = (limitTable ? limitTable->GetQALimitsRequired() : false);

    PinML nullPins(UTL_VOID);
    std::vector<int> nullPinMap;
    BasicVar lowLimit = limits.GetLowLimit(0);
    BasicVar highLimit = limits.GetHighLimit(0);
    bool singleLimit = false;
    bool isILQA = IsILQARunning || Is100PCQARunning;
    bool result = false;

    StringM binName;
    Bin bin = limits.GetBin(0);
    // binName = (bin.Valid() ? bin.GetName() : UTL_VOID);

    // if value is valid and compatible with limits' type
    // value is converted to float if its type is int/unsigned and limits are float
    LimitStructIncS inc       = limits.GetIncrement();
    if (value == UTL_VOID && lowLimit == UTL_VOID && highLimit == UTL_VOID)
        res = TM_NOTEST;
    else if (validValue(value, lowLimit, highLimit, inc, sim.Valid(), apiType)) {
        SV_TYPE   type;
        SV_CONFIG config;
        if (value.Valid()) {
            type   = UTL_SV_Helpers::GetVarType(value);
            config = UTL_SV_Helpers::GetVarConfig(value);
        }
        else if (lowLimit != UTL_VOID) {
            type   = UTL_SV_Helpers::GetVarType(lowLimit);
            config = UTL_SV_Helpers::GetVarConfig(lowLimit);
        }
        else {
            type   = UTL_SV_Helpers::GetVarType(highLimit);
            config = UTL_SV_Helpers::GetVarConfig(highLimit);
        }
        SV_TYPE limitType = (lowLimit != UTL_VOID ? UTL_SV_Helpers::GetVarType(lowLimit) :
                             (highLimit != UTL_VOID ? UTL_SV_Helpers::GetVarType(highLimit) : UTL_SV_Helpers::GetVarType(value)));
        const ExpectedResultS exp;
        StringS units = getUnits(limits);

        int nlimits = limits.GetNumberOfLimitSets();
        if (nlimits == 1) {
            singleLimit = true;
            result = true;
        }
        // Store the original low/high limits of the first column
        // used to print the limits in datalog
        BasicVar dlLowLimit = lowLimit;
        BasicVar dlHighLimit = highLimit;
        bool QALimitTest = false;
        if (isILQA && QAlimitsRequired)
        {
            bool qalimit_lo_error = false;
            BasicVar QALowLimit = limits.GetQALowLimit();
            if (!isValid(QALowLimit))
                qalimit_lo_error = true;
            dlLowLimit = QALowLimit;

            bool qalimit_hi_error = false;
            BasicVar QAHighLimit = limits.GetQAHighLimit();
            if (!isValid(QAHighLimit))
                qalimit_hi_error = true;
            dlHighLimit = QAHighLimit;

            // only report an error if both qa limits are missing.
            if (qalimit_lo_error && qalimit_hi_error)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Valid QA Limits must be specified when QA Limits Required mode is active.");
                return res;
            }

            if (isValid(lowLimit)) {
                makeCompatible(lowLimit, dlLowLimit);
                makeCompatible(lowLimit, dlHighLimit);
            }
            else if (isValid(highLimit)) {
                makeCompatible(highLimit, dlLowLimit);
                makeCompatible(highLimit, dlHighLimit);
            }
            else{
                makeCompatible(value, dlLowLimit);
                makeCompatible(value, dlHighLimit);
            }

            utl_GetQABin(limits, bin);
            lowLimit = dlLowLimit;
            highLimit = dlHighLimit;
            result = true;
            QALimitTest =  true;
            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
        }
        else if (isILQA && bin.Valid() && bin.GetBinStatus() == FAIL_BIN)
        {
            BasicVar QALowLimit = limits.GetQALowLimit();
            if (isValid(QALowLimit))
                dlLowLimit = QALowLimit;
            BasicVar QAHighLimit = limits.GetQAHighLimit();
            if (isValid(QAHighLimit))
                dlHighLimit = QAHighLimit;

            if (isValid(lowLimit)) {
                makeCompatible(lowLimit, dlLowLimit);
                makeCompatible(lowLimit, dlHighLimit);
            }
            else if (isValid(highLimit)) {
                makeCompatible(highLimit, dlLowLimit);
                makeCompatible(highLimit, dlHighLimit);
            }
            else{
                makeCompatible(value, dlLowLimit);
                makeCompatible(value, dlHighLimit);
            }
        }

        if (config == SV_SCALAR_M)
        {
            BoolM orFail(UTL_VOID);
            switch (type) {
            case SV_INT:
                if (limitType == SV_FLOAT)
                {
                    if (QALimitTest == false)
                    {
                        if (singleLimit == true)
                        {
                            if (isILQA == true)
                            {
                                utl_SwitchILQABinAndLimits(limits,
                                                           static_cast<FloatM &>(lowLimit),
                                                           static_cast<FloatM &>(highLimit),
                                                           bin);
                            }
                            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
                        }
                        else
                        {
                            result = utl_FindDowngradeBin(limits,
                                                          static_cast<const IntM &>(value),
                                                          static_cast<FloatM &>(lowLimit),
                                                          static_cast<FloatM &>(highLimit),
                                                          binName, isILQA);
                        }
                    }
                    if (result == true)
                    {
                        res = utl_LSDLValue(pins, static_cast<const IntM &>(value),
                                            static_cast<FloatM &>(lowLimit),
                                            static_cast<FloatM &>(highLimit),
                                            static_cast<FloatM &>(dlLowLimit),
                                            static_cast<FloatM &>(dlHighLimit),
                                            units, limits.GetDlogText(), binName,
                                            orFail, limits.GetTestNumber(), exp, enaDlog, downgradingEnabled,
                                            QALimitTest, singleLimit, &limits, TestNumType);
                    }
                }
                else
                {
                    if (QALimitTest == false)
                    {
                        if (singleLimit == true)
                        {
                            if (isILQA == true)
                            {
                                utl_SwitchILQABinAndLimits(limits,
                                                           static_cast<IntM &>(lowLimit),
                                                           static_cast<IntM &>(highLimit),
                                                           bin);
                            }
                            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
                        }
                        else
                        {
                            result = utl_FindDowngradeBin(limits,
                                                          static_cast<const IntM &>(value),
                                                          static_cast<IntM &>(lowLimit),
                                                          static_cast<IntM &>(highLimit),
                                                          binName, isILQA);
                        }
                    }
                    if (result == true)
                    {
                        res = utl_LSDLValue(pins, static_cast<const IntM &>(value),
                                            static_cast<const IntM &>(lowLimit),
                                            static_cast<IntM &>(highLimit),
                                            static_cast<IntM &>(dlLowLimit),
                                            static_cast<IntM &>(dlHighLimit),
                                            units, limits.GetDlogText(), binName,
                                            orFail, limits.GetTestNumber(), exp, enaDlog, downgradingEnabled,
                                            QALimitTest, singleLimit, &limits, TestNumType);
                    }
                }
                break;

            case SV_UINT:
                if (limitType == SV_FLOAT)
                {
                    if (QALimitTest == false)
                    {
                        if (singleLimit == true)
                        {
                            if (isILQA == true)
                            {
                                utl_SwitchILQABinAndLimits(limits,
                                                           static_cast<FloatM &>(lowLimit),
                                                           static_cast<FloatM &>(highLimit),
                                                           bin);
                            }
                            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
                        }
                        else
                        {
                            result = utl_FindDowngradeBin(limits,
                                                          static_cast<const UnsignedM &>(value),
                                                          static_cast<FloatM &>(lowLimit),
                                                          static_cast<FloatM &>(highLimit),
                                                          binName, isILQA);
                        }
                    }
                    if (result == true) {
                        res = utl_LSDLValue(pins, static_cast<const UnsignedM &>(value),
                                            static_cast<FloatM &>(lowLimit),
                                            static_cast<FloatM &>(highLimit),
                                            static_cast<FloatM &>(dlLowLimit),
                                            static_cast<FloatM &>(dlHighLimit),
                                            units, limits.GetDlogText(), binName,
                                            orFail, limits.GetTestNumber(), exp, enaDlog, downgradingEnabled,
                                            QALimitTest, singleLimit, &limits, TestNumType);
                    }
                }
                else
                {
                    if (QALimitTest == false)
                    {
                        if (singleLimit == true)
                        {
                            if (isILQA == true)
                            {
                                utl_SwitchILQABinAndLimits(limits,
                                                           static_cast<UnsignedM &>(lowLimit),
                                                           static_cast<UnsignedM &>(highLimit),
                                                           bin);
                            }
                            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
                        }
                        else
                        {
                            result = utl_FindDowngradeBin(limits,
                                                          static_cast<const UnsignedM &>(value),
                                                          static_cast<UnsignedM &>(lowLimit),
                                                          static_cast<UnsignedM &>(highLimit),
                                                          binName, isILQA);
                        }
                    }
                    if (result == true)
                    {
                        res = utl_LSDLValue(pins, static_cast<const UnsignedM &>(value),
                                            static_cast<UnsignedM &>(lowLimit),
                                            static_cast<UnsignedM &>(highLimit),
                                            static_cast<UnsignedM &>(dlLowLimit),
                                            static_cast<UnsignedM &>(dlHighLimit),
                                            units, limits.GetDlogText(), binName,
                                            orFail, limits.GetTestNumber(), exp, enaDlog, downgradingEnabled,
                                            QALimitTest, singleLimit, &limits, TestNumType);
                    }
                }
                break;

            default: // SV_FLOAT
                {
                    if (QALimitTest == false)
                    {
                        if (singleLimit == true)
                        {
                            if (isILQA == true)
                            {
                                utl_SwitchILQABinAndLimits(limits,
                                                           static_cast<FloatM &>(lowLimit),
                                                           static_cast<FloatM &>(highLimit),
                                                           bin);
                            }
                            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
                        }
                        else
                        {
                            result = utl_FindDowngradeBin(limits,
                                                          static_cast<const FloatM &>(value),
                                                          static_cast<FloatM &>(lowLimit),
                                                          static_cast<FloatM &>(highLimit),
                                                          binName, isILQA);
                        }
                    }
                    if (result == true)
                    {
                        res = utl_LSDLValue(pins, static_cast<const FloatM &>(value),
                                            static_cast<FloatM &>(lowLimit),
                                            static_cast<FloatM &>(highLimit),
                                            static_cast<FloatM &>(dlLowLimit),
                                            static_cast<FloatM &>(dlHighLimit),
                                            units, limits.GetDlogText(), binName,
                                            orFail, limits.GetTestNumber(), exp, enaDlog, downgradingEnabled,
                                            QALimitTest, singleLimit, &limits, TestNumType);
                    }
                }
                break;
            }
        }
        else
        { // SV_ARRAY_M1D
            BoolM1D orFail(UTL_VOID);
            int testNum = limits.GetTestNumber();
            int invtestNum = testNum;
            // convert testNum to one's complement to increment it per pin
            if (inc == INC_BY_TESTNUMBER) {
                invtestNum = ~testNum;
            }

            switch (type) {
            case SV_INT:
                if (limitType == SV_FLOAT)
                {
                    if (QALimitTest == false)
                    {
                        if (singleLimit == true)
                        {
                            if (isILQA == true)
                            {
                                utl_SwitchM1DILQABinAndLimits(limits,
                                                              static_cast<IntM1D &>(value),
                                                              static_cast<FloatM1D &>(lowLimit),
                                                              static_cast<FloatM1D &>(highLimit),
                                                              bin, apiType);
                            }
                            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
                        }
                        else
                        {
                            result = utl_FindM1DDowngradeBin(pins, limits, nullPins, nullPinMap,
                                                             static_cast<IntM1D &>(value),
                                                             static_cast<FloatM1D &>(lowLimit),
                                                             static_cast<FloatM1D &>(highLimit),
                                                             binName, testNum, TestNumType, apiType, isILQA);
                        }
                    }
                    if (result == true)
                    {
                        res = utl_LSDLValue(pins, nullPins, nullPinMap,
                                            static_cast<const IntM1D &>(value),
                                            static_cast<FloatM1D &>(lowLimit),
                                            static_cast<FloatM1D &>(highLimit),
                                            static_cast<FloatM1D &>(dlLowLimit),
                                            static_cast<FloatM1D &>(dlHighLimit),
                                            units, limits.GetDlogText(), binName,
                                            orFail, invtestNum, exp, enaDlog, downgradingEnabled,
                                            QALimitTest, singleLimit, &limits, TestNumType);
                    }
                }
                else
                {
                    if (QALimitTest == false)
                    {
                        if (singleLimit == true)
                        {
                            if (isILQA == true)
                            {
                                utl_SwitchM1DILQABinAndLimits(limits,
                                                              static_cast<IntM1D &>(value),
                                                              static_cast<IntM1D &>(lowLimit),
                                                              static_cast<IntM1D &>(highLimit),
                                                              bin, apiType);
                            }
                            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
                        }
                        else
                        {
                            result = utl_FindM1DDowngradeBin(pins, limits, nullPins, nullPinMap,
                                                             static_cast<IntM1D &>(value),
                                                             static_cast<IntM1D &>(lowLimit),
                                                             static_cast<IntM1D &>(highLimit),
                                                             binName, testNum, TestNumType, apiType, isILQA);
                        }
                    }
                    if (result == true)
                    {
                        res = utl_LSDLValue(pins, nullPins, nullPinMap,
                                            static_cast<const IntM1D &>(value),
                                            static_cast<IntM1D &>(lowLimit),
                                            static_cast<IntM1D &>(highLimit),
                                            static_cast<IntM1D &>(dlLowLimit),
                                            static_cast<IntM1D &>(dlHighLimit),
                                            units, limits.GetDlogText(), binName,
                                            orFail, invtestNum, exp, enaDlog, downgradingEnabled,
                                            QALimitTest, singleLimit, &limits, TestNumType);
                    }
                }
                break;

            case SV_UINT:
                if (limitType == SV_FLOAT)
                {
                    if (QALimitTest == false)
                    {
                        if (singleLimit == true)
                        {
                            if (isILQA == true)
                            {
                                utl_SwitchM1DILQABinAndLimits(limits,
                                                              static_cast<UnsignedM1D &>(value),
                                                              static_cast<FloatM1D &>(lowLimit),
                                                              static_cast<FloatM1D &>(highLimit),
                                                              bin, apiType);
                            }
                            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
                        }
                        else
                        {
                            result = utl_FindM1DDowngradeBin(pins, limits, nullPins, nullPinMap,
                                                             static_cast<UnsignedM1D &>(value),
                                                             static_cast<FloatM1D &>(lowLimit),
                                                             static_cast<FloatM1D &>(highLimit),
                                                             binName, testNum, TestNumType, apiType, isILQA);
                        }
                    }
                    if (result == true)
                    {
                        res = utl_LSDLValue(pins, nullPins, nullPinMap,
                                            static_cast<const UnsignedM1D &>(value),
                                            static_cast<FloatM1D &>(lowLimit),
                                            static_cast<FloatM1D &>(highLimit),
                                            static_cast<FloatM1D &>(dlLowLimit),
                                            static_cast<FloatM1D &>(dlHighLimit),
                                            units, limits.GetDlogText(), binName,
                                            orFail, invtestNum, exp, enaDlog, downgradingEnabled,
                                            QALimitTest, singleLimit, &limits, TestNumType);
                    }
                }
                else
                {
                    if (QALimitTest == false)
                    {
                        if (singleLimit == true)
                        {
                            if (isILQA == true)
                            {
                                utl_SwitchM1DILQABinAndLimits(limits,
                                                              static_cast<UnsignedM1D &>(value),
                                                              static_cast<UnsignedM1D &>(lowLimit),
                                                              static_cast<UnsignedM1D &>(highLimit),
                                                              bin, apiType);
                            }
                            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
                        }
                        else
                        {
                            result = utl_FindM1DDowngradeBin(pins, limits, nullPins, nullPinMap,
                                                             static_cast<UnsignedM1D &>(value),
                                                             static_cast<UnsignedM1D &>(lowLimit),
                                                             static_cast<UnsignedM1D &>(highLimit),
                                                             binName, testNum, TestNumType, apiType, isILQA);
                        }
                    }
                    if (result == true)
                    {
                        res = utl_LSDLValue(pins, nullPins, nullPinMap,
                                            static_cast<const UnsignedM1D &>(value),
                                            static_cast<UnsignedM1D &>(lowLimit),
                                            static_cast<UnsignedM1D &>(highLimit),
                                            static_cast<UnsignedM1D &>(dlLowLimit),
                                            static_cast<UnsignedM1D &>(dlHighLimit),
                                            units, limits.GetDlogText(), binName,
                                            orFail, invtestNum, exp, enaDlog, downgradingEnabled,
                                            QALimitTest, singleLimit, &limits, TestNumType);
                    }
                }
                break;

            default: // SV_FLOAT
                    if (QALimitTest == false)
                    {
                        if (singleLimit == true)
                        {
                            if (isILQA == true)
                            {
                                utl_SwitchM1DILQABinAndLimits(limits,
                                                              static_cast<FloatM1D &>(value),
                                                              static_cast<FloatM1D &>(lowLimit),
                                                              static_cast<FloatM1D &>(highLimit),
                                                              bin, apiType);
                            }
                            binName = (bin.Valid() ? bin.GetName() : UTL_VOID);
                        }
                        else
                        {
                            result = utl_FindM1DDowngradeBin(pins, limits, nullPins, nullPinMap,
                                                             static_cast<FloatM1D &>(value),
                                                             static_cast<FloatM1D &>(lowLimit),
                                                             static_cast<FloatM1D &>(highLimit),
                                                             binName, testNum, TestNumType, apiType, isILQA);
                        }
                    }
                if (result == true)
                {
                    res = utl_LSDLValue(pins, nullPins, nullPinMap,
                                        static_cast<const FloatM1D &>(value),
                                        static_cast<FloatM1D &>(lowLimit),
                                        static_cast<FloatM1D &>(highLimit),
                                        static_cast<FloatM1D &>(dlLowLimit),
                                        static_cast<FloatM1D &>(dlHighLimit),
                                        units, limits.GetDlogText(), binName,
                                        orFail, invtestNum, exp, enaDlog, downgradingEnabled,
                                        QALimitTest, singleLimit, &limits, TestNumType);
                }
                break;
            }
        }
    }
    else if (apiType == ArrayLS_ArrayOfBasicVar)
        // return pass to be consistent with Value(ArrayOfBasicVar)
        res = TM_PASS;
    else { // execute fail bin if value is invalid
        res = TM_FAIL;
        execFailBin(getFailBinName(limits));
    }

    // accumulate result to LimitStruct test result
    accumulateResult(res, limits);

    return res;
}

//------------------------------------------------------------------------------

template<class VT, class MT>
static TMResultM dlogArrayImpl(const VT       &value,
                        MT             &valM,
                        const PinML    &pins,
                        LimitStruct    &limits,
                        const BoolS    &enaDlog,
                        LimitTableInfo &limTblInfo)
{
    // This function datalogs val of config M1D and has a LimitStruct for each element of val.
    // The LimitStruct limits are config M.
    // For performance improvement if the number of limit sets in a LimitStruct is 1
    // then the expressions containing the low/high limits will be passed directly
    // to utl_LSDLMValue and the limit values will be taken from the exprssion in that fucntion.
    // If more than 1 limit set then the low/high limits to be used per site will be stored in
    // a vector as found in utl_GetDlogMLimits and passed to utl_LSDLMValue.

    // prepare to use limit structs in the active limit table sequentially starting
    // from the given limits. also build sim value list if defined in simulation
    // and save it to value.
    // Also check that the limitstruct limits are compatible with val.
    typedef typename VT::type limit_primitive_type;
 
    UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
    bool            downgradingEnabled = (limitTable ? limitTable->GetDowngradingEnable() : false);
    bool            QAlimitsRequired = (limitTable ? limitTable->GetQALimitsRequired() : false);

    TMResultM   res(TM_PASS);
    IntM        noTests(0);
    int *pgids = nullptr;
    int numpins = 0;
    if (pins.Valid()) {
        EV_Pgid pgid  = EV_Pgid(UTL_GetPgidFromPinML(pins));
        if (pgid.Valid())
            pgids = pgid.GetPinList(numpins);
    }

    std::vector<const limit_primitive_type *> valInfo;
    int numValues = UTL_SV_Helpers::GetPointersForActive(value, valInfo);

    int nsites = 0, si = 0;
    const SITE *sites = utl_Sites::GetActiveSites(nsites);
    
    LimitStruct lim       = limits;
    BasicVar dlLowLimit, dlHighLimit;

    for (int idx = 0; idx < numValues; ++idx) {
        // get the next limit in the limit table if there are enough limits
        if (idx > 0 && limTblInfo.hasNext())
            lim = limTblInfo.getNext();

        int nlimits = lim.GetNumberOfLimitSets();
        if (nlimits == 0)
            continue;

        utl_LimitStruct *intLS = limTblInfo.getInternalLS(idx);
        UTL_LimitStruct *shmLS = limTblInfo.getSharedMemLS(idx);

        const ExpectedResultS exp;
        BoolM     orFail(UTL_VOID);
        TMResultM curRes(TM_PASS);

        bool isILQA = IsILQARunning || Is100PCQARunning;
        bool result = false;

        std::vector<std::string> binName; // Should be sized to number of activeSites.
        Expr *lowLimitExpr = NULL;
        Expr *highLimitExpr = NULL;

        // Store the original low/high limits of the first column
        // used to print the limits in datalog
        utl_StuffLimits(UTL_SV_Helpers::GetVarType(valM), dlLowLimit, dlHighLimit, intLS, shmLS, lim);

        bool QALimitTest = false;

        if (isILQA && QAlimitsRequired)
        {
            // If this is a ILQA test and QALimits required then do not need to go thru the
            // different limit sets of this LimitStruct. Only use the QA Limits for comparing
            // and datalogging.

            bool qalimit_lo_error = false;
            lowLimitExpr = GetQALowLimitExpr(lim);
            if (lowLimitExpr) {
                if (!limitTypeValid(lowLimitExpr->GetFundementalType()))
                qalimit_lo_error = true;
            }

            bool qalimit_hi_error = false;
            highLimitExpr = GetQAHighLimitExpr(lim);
            if (highLimitExpr) {
                if (!limitTypeValid(highLimitExpr->GetFundementalType()))
                    qalimit_hi_error = true;
            }

            if (qalimit_lo_error && qalimit_hi_error) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Valid QA Limits must be specified when QALimitsRequired mode is active.");
                return res;
            }

            // get the limits as BasicVar for datalogging results.
            dlLowLimit = lim.GetQALowLimit();
            dlHighLimit = lim.GetQAHighLimit();
            // Get the QA bin if it exists
            Bin bin = lim.GetBin(0);
            utl_GetQABin(lim, bin);
            // bin.GetName() returns a StringS so only 1 value for all sites.
            binName.push_back((bin.Valid() ? (const char*)bin.GetName() : "UTL_VOID"));
            // Set flags so we can go straight to datalogging without finding downgrade limits.
            result = true;
            QALimitTest =  true;
        }
        else if (isILQA)
        {
            // If this is a ILQA test then use QA Limits for datalogging
            // if the first bin is a fail bin.
            // If the QA limits are not valid then use the orig set of limits
            // for datalogging.

            Bin bin = lim.GetBin(0);
            if (bin.Valid() && bin.GetBinStatus() == FAIL_BIN)
            {
                BasicVar QALowLimit = lim.GetQALowLimit();
                if (isValid(QALowLimit))
                    dlLowLimit = QALowLimit;
                BasicVar QAHighLimit = lim.GetQAHighLimit();
                if (isValid(QAHighLimit))
                    dlHighLimit = QAHighLimit;
            }
        }

        bool singleLimit = (nlimits == 1);
        std::vector<double> lowLimit;
        std::vector<double> highLimit;
        const StringS Units = getUnits(lim);
        double scale = 0.0;
        bool scale_valid = GetScaleFromUnits(Units, scale);

        // Get the information for singleLimit one time.
        // no need to get it inside of switch statement.
        // If QALimitTest then DO NOT get the limits again since we got them above.
        if (singleLimit && (QALimitTest == false)) {
            Bin bin = lim.GetBin(0);
            lowLimitExpr = GetLowLimitExpr(lim, 0);
            highLimitExpr = GetHighLimitExpr(lim, 0);
            if (isILQA) {
                // switch QA limits and bin for the single limit and bin
                utl_SwitchMILQABinAndLimits(lim, lowLimitExpr, highLimitExpr, bin);
            }
            // push the bin name after ILQA switch in case the bin got switched.
            // bin.GetName() returns a StringS so only 1 value for all sites.
            binName.push_back((bin.Valid() ? (const char*)bin.GetName() : "UTL_VOID"));
            result = true;
        }

        // Set a flag if we got expressions for limits to use.
        // Otherwise need to go thru the LimitStruct and find which limits to use.
        bool SingleLimitSet = false;
        if (singleLimit || QALimitTest)
            SingleLimitSet = true;

        for (si = 0; si < nsites; si++)
            valM[sites[si]] = valInfo[sites[si]][idx];
        if (SingleLimitSet == false)
            result = utl_GetDlogMLimits(lim, static_cast<const MT &>(valM), lowLimit, highLimit, binName, isILQA, scale_valid, scale);
        if (result == true)
            curRes = utl_LSDLMValue((numpins > 0 ? UTL_GetPinMLFromPgid(idx < numpins ? pgids[idx] : pgids[0]) : PinML(UTL_VOID)), valM, lowLimit, highLimit,
                                        lowLimitExpr, highLimitExpr, dlLowLimit, dlHighLimit, Units, lim.GetDlogText(), binName, orFail,
                                        lim.GetTestNumber(), exp, enaDlog, downgradingEnabled, QALimitTest, SingleLimitSet, &lim, scale_valid, scale, TestNumType);

        // accumulate result to LimitStruct test result
        accumulateResult(curRes, lim);
        // accumulate result to res
        AccumResult(res, curRes);
        // save notest results
        addNoTest(curRes, noTests);
    }
    // set result to TM_NOTEST if all results are TM_NOTEST
    setNoTest(res, noTests, numValues);

    return res;
}

static TMResultM dlogArray(const BasicVar &val,
                           const PinML    &pins,
                           LimitStruct    &limits,
                           const BoolS    &enaDlog,
                           LimitTableInfo &limTblInfo)
{
    BasicVar value(val);
    if (!prepareLimitSeq(value, limTblInfo)) {
        // execute fail bin if preparation fails
        execFailBin(getFailBinName(limits));

        // accumulate result to LimitStruct test result
        TMResultM res = TM_FAIL;
        accumulateResult(res, limits);
        return res;
    }

    switch (UTL_SV_Helpers::GetVarType(val)) {
        case SV_INT: {
            IntM valM;
            return dlogArrayImpl(static_cast<const IntM1D &>(value), valM, pins, limits, enaDlog, limTblInfo);
        }
        case SV_UINT: {
            UnsignedM valM;
            return dlogArrayImpl(static_cast<const UnsignedM1D &>(value), valM, pins, limits, enaDlog, limTblInfo);
        }
        default: {
	    FloatM valM;
            return dlogArrayImpl(static_cast<const FloatM1D &>(value), valM, pins, limits, enaDlog, limTblInfo);
        }
    }
}

//------------------------------------------------------------------------------
static inline TMResultM dlogArrayLS(const BasicVar &val,
                                    const PinML    &pins,
                                    LimitStruct    &limits,
                                    const BoolS    &enaDlog)
{
    if (incByLimit(val, limits)) {
        LimitTableInfo limTblInfo(limits);
        return dlogArray(val, pins, limits, enaDlog, limTblInfo);
    }

    return dlogValueLS(val, pins, limits, enaDlog, ArrayLS_BasicVar);
}

//------------------------------------------------------------------------------
static TMResultM dlogArrayLS(const ArrayOfBasicVar &val,
                             const ArrayOfPinML    &pins,
                             LimitStruct           &limits,
                             const BoolS           &enaDlog)
{
    int            numValues = val.GetSize(); // value array size
    LimitTableInfo limTblInfo(limits);

    // prepare to use limit structs in the active limit table sequentially
    // starting from the given limits
    if (numValues < 1 || !limTblInfo.init())
        return TM_PASS; // return pass to be consistent with Value(ArrayOfBasicVar)

    TMResultM   res(TM_PASS);
    IntM        noTests(0);
    int         numPins = (pins != UTL_VOID ? pins.GetSize() : 0);
    LimitStruct lim     = limits;

    for (int idx = 0; idx < numValues; ++idx) {
        const BasicVar &value = val[idx];
        if (value == UTL_VOID) {
            if (idx > 0) limTblInfo.incCurLoc();
            continue;
        }

        // reinitialize limit table info and lim using the current array element
        if (!limTblInfo.reInit(lim, value, idx > 0))
            return TM_FAIL;

        // get the next limit in the limit table if there are enough limits
        if (!lim.Valid()) {
            UTL_ReportError(UTL_ERR_INTERNAL, "DLOG.ArrayLS(): Invalid LimitStruct in "
                            "limit sequencing", 0, __FILE__, __LINE__);
            continue;
        }

        // do datalog
        TMResultM curRes;
        if (incByLimit(value, lim))
            curRes = dlogArray(value, (idx < numPins ? pins[idx] :
                                      (pins != UTL_VOID ? pins[0] : PinML(UTL_VOID))),
                               lim, enaDlog, limTblInfo);
        else
            curRes = dlogValueLS(value, (idx < numPins ? pins[idx] :
                                        (pins != UTL_VOID ? pins[0] : PinML(UTL_VOID))),
                                 lim, enaDlog, ArrayLS_ArrayOfBasicVar);

        // accumulate result to res
        AccumResult(res, curRes);

        // save notest results
        addNoTest(curRes, noTests);
    }

    // set result to TM_NOTEST if all results are TM_NOTEST
    setNoTest(res, noTests, numValues);

    return res;
}

//------------------------------------------------------------------------------
static bool getSimValue(TMResultM &sim, bool &valid, BasicVar simVar)
{
    if (!simVar.Valid())
        return false;

    SV_TYPE type = UTL_SV_Helpers::GetVarType(simVar);
    if ((type != SV_BOOL && type != SV_ENUM) ||
        (type == SV_ENUM && simVar.GetEnumM().GetEnumName() != "TM_RESULT")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DLOG.FunctionalLS(): Invalid SimulateValue"
                        " data type. Must be Bool or TMResult.", 0, __FILE__, __LINE__);
        valid = false;
        return false;
    }

    if (UTL_SV_Helpers::GetVarConfig(simVar) != SV_SCALAR_M) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "DLOG.FunctionalLS(): Invalid SimulateValue data config. Must be M.",
                        0, __FILE__, __LINE__);
        valid = false;
        return false;
    }

    if (type == SV_ENUM)
        sim = static_cast<TMResultM &>(simVar);
    else { // SV_BOOL
        BoolM &bvar = static_cast<BoolM &>(simVar);
        for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr)
            sim[*sItr] = (bvar[*sItr] ? TM_PASS : TM_FAIL);
    }

    return true;
}

//------------------------------------------------------------------------------
static TMResultM dlogFunctionalLS(const TMResultM       &resVal,
                                  LimitStruct           &limits,
                                  const BoolS           &enaDlog,
                                  const ExpectedResultS &expectedRes = UTL_VOID)
{
    // if in simulation and the sim value is defined use it
    TMResultM sim;
    bool      valid = true;
    const TMResultM &res = (!RunTimeCache::ConnectedToTester() &&
                            getSimValue(sim, valid, limits.GetSimulateValue())
                           ? sim : resVal);

    // no valid sim or resVal
    TMResultM result = TM_FAIL;
    if (!valid || res == UTL_VOID) {
        accumulateResult(result, limits); // accumulate result to LimitStruct test result
        return result;
    }

    UTL_LimitTable *limitTable = static_cast<UTL_LimitTable *>(EV_CURTP->GetActiveLimitTable());
    bool            downgradingEnabled = (limitTable ? limitTable->GetDowngradingEnable() : false);

    BaseSymbol *failBin = 0;
    BaseSymbol *passBin = 0;
    int         num     = limits.GetNumberOfLimitSets();

    if (downgradingEnabled) { // always execute bin
        // find the first fail bin and pass bin
        for (int idx = 0; idx < num && !(failBin && passBin); ++idx) {
            BaseSymbol *bin = TR_FindSymbol(getBinName(limits, idx), EV_BIN);
            if (!bin)
                continue;

            if (!failBin && isFailBin(bin))
                failBin = bin;
            else if (!passBin && isPassBin(bin))
                passBin = bin;
        }
    }
    else if (num == 1) // execute bin only if fail
        failBin = TR_FindSymbol(getBinName(limits, 0), EV_BIN);

    // use the QA bin if isILQA and bin type is fail
    bool isILQA = IsILQARunning || Is100PCQARunning;
    if (isILQA && failBin && !isPassBin(failBin)) {    
        StringS binName = utl_GetQABinName(limits);
        if (binName.Valid())
            failBin = TR_FindSymbol(binName, EV_BIN);
    }

    result = utl_DLFunctional(res, limits.GetDlogText(), limits.GetTestNumber(),
                              enaDlog, failBin, passBin, expectedRes, downgradingEnabled, &limits);

    // accumulate result to LimitStruct test result
    accumulateResult(result, limits);

    return result;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ValueLS(const BasicVar &Value,
                            LimitStruct    &Limits,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_SSITE();
    if (valid(Limits))
        return dlogValueLS(Value, UTL_VOID, Limits, EnaDlog);

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limits",
                    0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ValueLS(const BasicVar &Value,
                            const IntS     &TestNum,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_SSITE();
    if (valid(TestNum)) {
        LimitStruct Limits(TestNum);
        if (Limits.Valid())
            return dlogValueLS(Value, UTL_VOID, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ValueLS(const BasicVar &Value,
                            const StringS  &Name,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_SSITE();
    if (Name.Length() > 0) {
        LimitStruct Limits(Name);
        if (Limits.Valid())
            return dlogValueLS(Value, UTL_VOID, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Name",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}


//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ValueLS(const PinML    &Pins,
                            const BasicVar &Value,
                            LimitStruct    &Limits,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (valid(Limits))
        return dlogValueLS(Value, Pins, Limits, EnaDlog);

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limits",
                    0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ValueLS(const PinML    &Pins,
                            const BasicVar &Value,
                            const IntS     &TestNum,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (valid(TestNum)) {
        LimitStruct Limits(TestNum);
        if (Limits.Valid())
            return dlogValueLS(Value, Pins, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ValueLS(const PinML    &Pins,
                            const BasicVar &Value,
                            const StringS  &Name,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (Name.Length() > 0) {
        LimitStruct Limits(Name);
        if (Limits.Valid())
            return dlogValueLS(Value, Pins, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Name",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const BasicVar &Value,
                            LimitStruct    &Limits,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_SSITE();
    if (validActive(Limits))
        return dlogArrayLS(Value, UTL_VOID, Limits, EnaDlog);

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limits. "
                    "Should be valid LimitStruct in the active LimitTable.",
                    0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const BasicVar &Value,
                            const IntS     &TestNum,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_SSITE();
    if (valid(TestNum)) {
        LimitStruct Limits(TestNum);
        if (Limits.Valid())
            return dlogArrayLS(Value, UTL_VOID, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const BasicVar &Value,
                            const StringS  &Name,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_SSITE();
    if (Name.Length() > 0) {
        LimitStruct Limits(Name);
        if (Limits.Valid())
            return dlogArrayLS(Value, UTL_VOID, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Name",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const PinML    &Pins,
                            const BasicVar &Value,
                            LimitStruct    &Limits,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (validActive(Limits))
        return dlogArrayLS(Value, Pins, Limits, EnaDlog);

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limits. "
                    "Should be valid LimitStruct in the active LimitTable.",
                    0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const PinML    &Pins,
                            const BasicVar &Value,
                            const IntS     &TestNum,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (valid(TestNum)) {
        LimitStruct Limits(TestNum);
        if (Limits.Valid())
            return dlogArrayLS(Value, Pins, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const PinML    &Pins,
                            const BasicVar &Value,
                            const StringS  &Name,
                            const BoolS    &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (Name.Length() > 0) {
        LimitStruct Limits(Name);
        if (Limits.Valid())
            return dlogArrayLS(Value, Pins, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Name",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const ArrayOfBasicVar &Value,
                            LimitStruct           &Limits,
                            const BoolS           &EnaDlog)
{
    UTL_TRACE_BIFS_SSITE();
    if (validActive(Limits))
        return dlogArrayLS(Value, UTL_VOID, Limits, EnaDlog);

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limits. "
                    "Should be valid LimitStruct in the active LimitTable.",
                    0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const ArrayOfBasicVar &Value,
                            const IntS            &TestNum,
                            const BoolS           &EnaDlog)
{
    UTL_TRACE_BIFS_SSITE();
    if (valid(TestNum)) {
        LimitStruct Limits(TestNum);
        if (Limits.Valid())
            return dlogArrayLS(Value, UTL_VOID, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const ArrayOfBasicVar &Value,
                            const StringS         &Name,
                            const BoolS           &EnaDlog)
{
    UTL_TRACE_BIFS_SSITE();
    if (Name.Length() > 0) {
        LimitStruct Limits(Name);
        if (Limits.Valid())
            return dlogArrayLS(Value, UTL_VOID, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Name",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const ArrayOfPinML    &Pins,
                            const ArrayOfBasicVar &Value,
                            LimitStruct           &Limits,
                            const BoolS           &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (validActive(Limits))
        return dlogArrayLS(Value, Pins, Limits, EnaDlog);

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limits. "
                    "Should be valid LimitStruct in the active LimitTable.",
                    0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const ArrayOfPinML    &Pins,
                            const ArrayOfBasicVar &Value,
                            const IntS            &TestNum,
                            const BoolS           &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (valid(TestNum)) {
        LimitStruct Limits(TestNum);
        if (Limits.Valid())
            return dlogArrayLS(Value, Pins, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::ArrayLS(const ArrayOfPinML    &Pins,
                            const ArrayOfBasicVar &Value,
                            const StringS         &Name,
                            const BoolS           &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (Name.Length() > 0) {
        LimitStruct Limits(Name);
        if (Limits.Valid())
            return dlogArrayLS(Value, Pins, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Name",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::FunctionalLS(const TMResultM &Res,
                                 LimitStruct     &Limits,
                                 const BoolS     &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (valid(Limits))
        return dlogFunctionalLS(Res, Limits, EnaDlog);

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limits",
                    0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::FunctionalLS(const TMResultM &Res,
                                 const IntS      &TestNum,
                                 const BoolS     &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (valid(TestNum)) {
        LimitStruct Limits(TestNum);
        if (Limits.Valid())
            return dlogFunctionalLS(Res, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::FunctionalLS(const TMResultM &Res,
                                 const StringS   &Name,
                                 const BoolS     &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (Name.Length() > 0) {
        LimitStruct Limits(Name);
        if (Limits.Valid())
            return dlogFunctionalLS(Res, Limits, EnaDlog);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Name",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::FunctionalLS(const TMResultM       &Res,
                                 LimitStruct           &Limits,
                                 const ExpectedResultS &ExpectedResult,
                                 const BoolS           &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (valid(Limits))
        return dlogFunctionalLS(Res, Limits, EnaDlog, ExpectedResult);

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limits",
                    0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::FunctionalLS(const TMResultM       &Res,
                                 const IntS            &TestNum,
                                 const ExpectedResultS &ExpectedResult,
                                 const BoolS           &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (valid(TestNum)) {
        LimitStruct Limits(TestNum);
        if (Limits.Valid())
            return dlogFunctionalLS(Res, Limits, EnaDlog, ExpectedResult);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::FunctionalLS(const TMResultM       &Res,
                                 const StringS         &Name,
                                 const ExpectedResultS &ExpectedResult,
                                 const BoolS           &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (Name.Length() > 0) {
        LimitStruct Limits(Name);
        if (Limits.Valid())
            return dlogFunctionalLS(Res, Limits, EnaDlog, ExpectedResult);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Name",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::FunctionalLS(const TMResultM &Res,
                                 LimitStruct     &Limits,
                                 EXPECTED_RESULT  ExpectedResult,
                                 const BoolS     &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (valid(Limits))
        return dlogFunctionalLS(Res, Limits, EnaDlog, ExpectedResult);

    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Limits",
                    0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::FunctionalLS(const TMResultM &Res,
                                 const IntS      &TestNum,
                                 EXPECTED_RESULT  ExpectedResult,
                                 const BoolS     &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (valid(TestNum)) {
        LimitStruct Limits(TestNum);
        if (Limits.Valid())
            return dlogFunctionalLS(Res, Limits, EnaDlog, ExpectedResult);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter TestNum",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}

//------------------------------------------------------------------------------
TMResultM UTL_DLOG::FunctionalLS(const TMResultM &Res,
                                 const StringS   &Name,
                                 EXPECTED_RESULT  ExpectedResult,
                                 const BoolS     &EnaDlog)
{
    UTL_TRACE_BIFS_MSITE();
    if (Name.Length() > 0) {
        LimitStruct Limits(Name);
        if (Limits.Valid())
            return dlogFunctionalLS(Res, Limits, EnaDlog, ExpectedResult);
    }
    else
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid parameter Name",
                        0, __FILE__, __LINE__);
    return TM_FAIL;
}




/*
    These four BIFs are used to allow user to dump summaries from
    inside the test program.

    OutputSummary() function causes a partial or final, lot or sublot summary to be issued.
    SummaryEvent() function causes a full lot summary to be issued
    EndOfLotEvent() function causes an end-of-lot event to be issued.
    EndOfWaferEvent() function causes an end-of-wafer event to be issued

    The functions returns true if the call is successfull, false otherwise.

    Note:
     In the cadence ERR_ADVISORY are used for error reporting.
     In the Unison the ERR_GENERIC_ADVISORY
     does not show message info in the ErrorTool.
     That is why is used UTL_ERR_GENERIC_WARNING.
*/

//  The function causes a partial or final, lot or sublot summary to be issued.
//  Parameters:
//    lotOrSublot - SummaryLotTypeS: lot or sublot summary to be issued (see Dlog.h)
//    partialOrFinal - SummaryModeS: final or partial summary to be issued (see Dlog.h)
BoolS UTL_DLOG::OutputSummary(SummaryLotTypeS lotOrSublot, SummaryModeS partialOrFinal)
{
    UTL_TRACE_BIFS_SSITE();
    BaseSymbol  *base = EV_CURTP -> GetActiveNewFlow ();
    if (base == NULL)
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING , "No active new Flow found",
                        0, __FILE__, __LINE__);
        return BoolS(false);
    }

    if (RunTimeCache::DuringTestExecution() == true)
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING , "OutputSummary should not be called in between StartOfTest and EndOfTest",
                        0, __FILE__, __LINE__);
        return BoolS(false);
    }

    // Log all test information before we call summary
    ev_end_test_event (base -> GetName ());

    ev_summary_param1 option = (lotOrSublot == SUMMARY_LOT) ? EV_OUTPUT_FINAL : EV_OUTPUT_PARTIAL;
    if (partialOrFinal == SUMMARY_PARTIAL )
    {
        // Set summary switches
        EV_CURTP->SetUpdateFinal(FALSE);  // Do not update lot count by adding sublot count to it
        EV_CURTP->SetClearPartial(FALSE); // Don't clear sublot count
        EV_CURTP->SetClearFinal(FALSE);   // Don't clear lot count
    }
    else // partialOrFinal == OUTPUT_SUMMARY_FINAL
    {
        // Set summary switches
        EV_CURTP->SetUpdateFinal(TRUE);  // Update lot count by adding sublot count to it
        EV_CURTP->SetClearPartial(TRUE); // Clear sublot count
        EV_CURTP->SetClearFinal(lotOrSublot == SUMMARY_LOT ? TRUE : FALSE);   // Clear lot count in case of lot, don't clear other wise
        if (lotOrSublot == SUMMARY_LOT)
            EV_CURTP->SetNextSerial(1);  //SPR 127229/120723
    }

    // Save current summary type and restore it after summary_event if
    // it differs from what is asked for.
    EVX_LOT_TYPE_SUMMARY currType = EV_CURTP->getLotTypeSummary();
    bool summaryTypeChanged = false;
    if (currType != EVX_LOT_SUMMARY && lotOrSublot == SUMMARY_LOT)
    {
        EV_CURTP->setLotTypeSummary( EVX_LOT_SUMMARY );
        summaryTypeChanged = true;
    }
    else if (currType != EVX_SUBLOT_SUMMARY && lotOrSublot == SUMMARY_SUBLOT)
    {
        EV_CURTP->setLotTypeSummary( EVX_SUBLOT_SUMMARY );
        summaryTypeChanged = true;
    }
    ev_summary_event(option, false);
    if (summaryTypeChanged == true)
        EV_CURTP->setLotTypeSummary( currType );

    return BoolS(true);
}

//  The function causes a full lot summary to be issued
BoolS UTL_DLOG::SummaryEvent()
{
    UTL_TRACE_BIFS_SSITE();
    BaseSymbol  *base = EV_CURTP -> GetActiveNewFlow ();
    if (base == NULL)
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING , "No active new Flow found",
                        0, __FILE__, __LINE__);
        return BoolS(false);
    }

    if (RunTimeCache::DuringTestExecution() == true)
    {
        UTL_ReportError( UTL_ERR_GENERIC_WARNING, "SummaryEvent should not be called in between StartOfTest and EndOfTest",
                        0, __FILE__, __LINE__);
        return BoolS(false);
    }

    // Log all test information before we call summary
    ev_end_test_event (base -> GetName ());

    // Set summary switches
    EV_CURTP->SetUpdateFinal(TRUE);  // Update lot count by adding sublot count to it
    EV_CURTP->SetClearPartial(TRUE); // Clear sublot count
    EV_CURTP->SetClearFinal(TRUE);   // Clear lot count

    ev_summary_event(EV_OUTPUT_FINAL, false);

    return BoolS(true);
}

//  The function causes an end-of-lot event to be issued.
BoolS UTL_DLOG::EndOfLotEvent()
{
    UTL_TRACE_BIFS_SSITE();
    BaseSymbol  *base = EV_CURTP -> GetActiveNewFlow ();
    if (base == NULL)
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING , "No active new Flow found",
                        0, __FILE__, __LINE__);
        return BoolS(false);
    }

    if (RunTimeCache::DuringTestExecution() == true)
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING , "EndOfLotEvent should not be called in between StartOfTest and EndOfTest",
                        0, __FILE__, __LINE__);
        return BoolS(false);
    }

    // Log all test information before we call summary
    ev_end_test_event (base -> GetName ());
    ev_end_of_lot_event();
    return BoolS(true);
}

//  The function causes an end-of-wafer event to be issued
BoolS UTL_DLOG::EndOfWaferEvent()
{
    UTL_TRACE_BIFS_SSITE();
    BaseSymbol  *base = EV_CURTP -> GetActiveNewFlow ();
    if (base == NULL)
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING , "No active new Flow found",
                        0, __FILE__, __LINE__);
        return BoolS(false);
    }

    if (RunTimeCache::DuringTestExecution() == true)
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING , "EndOfWaferEvent should not be called in between StartOfTest and EndOfTest",
                        0, __FILE__, __LINE__);
        return BoolS(false);
    }

    // Log all test information before we call summary
    ev_end_test_event (base -> GetName ());
    ev_end_of_wafer_event();
    return BoolS(true);
}
