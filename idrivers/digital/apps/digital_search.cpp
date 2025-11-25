#include <dev/UTLDigitalSupport.h>
#include <dev/UTL_ModelSupport.h>
#include <UTL_ModelInterface.h>
#include "digital.h"
#include "Profiler/Region_Timer.hxx"

static bool debugMclCollect = false;
static bool debugMclReplay = false;
static bool debugAllPass = false;
static bool debugLinearSearch = false;
static bool debugBinarySearch = false;

static int debugMclCollectFlag = 0x1;
static int debugMclReplayFlag = 0x2;
static int debugAllPassFlag = 0x4;
static int debugLinearSearchFlag = 0x8;
static int debugBinarySearchFlag = 0x10;

static void setDebugFlags()
{
    char* flagStr = getenv("SearchDebugFlags");
    if (flagStr != NULL) {
        int flags = strtol(flagStr, NULL, 0);
        debugMclCollect = ((flags & debugMclCollectFlag) != 0);
        debugMclReplay = ((flags & debugMclReplayFlag) != 0);
        debugAllPass = ((flags & debugAllPassFlag) != 0);
        debugLinearSearch = ((flags & debugLinearSearchFlag) != 0);
        debugBinarySearch = ((flags & debugBinarySearchFlag) != 0);
    }
}

static int getSection()
{
    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    return (sectionNum < 0) ? 0 : sectionNum;
}

// -----------------------------------------------------------------------------------------
//                                       MclRecorder Class
// -----------------------------------------------------------------------------------------

// This class captures MCL records sent to the drivers and can replay them with different values from the originals.
// Static functions and data are needed to allow registration of callback functions with UTL_ExecHwCell().
class MclRecorder {

    public:
        MclRecorder() {}
        ~MclRecorder() {}

        void getMclStartStopRangeValues(Search& search, const PinML& pins);
        void replayMclAtPercentOfRange(const FloatM1D& percent);

        struct MclRecord {
            bool                _valid;
            int                 _pgid;
            int                 _resource;
            int                 _modifier;
            int                 _hwType;
            int                 _propertyId;
            intptr_t            _driverId;
            unsigned int        _flags;
            FloatM              _startValue;
            FloatM              _stopValue;
            FloatM              _range;
            PinML               _pins;
            std::vector<int>    _pinIdx;

            MclRecord(int pgid, int resource, const FloatM& value, int modifier, int hwType, int propertyId, intptr_t driverId, unsigned int flags) :
                _valid(false), _pgid(pgid), _resource(resource), _modifier(modifier), _hwType(hwType), _propertyId(propertyId), _driverId(driverId), _flags(flags),
                _startValue(value), _stopValue(0), _range(0) {}
        };

        const char* toString(BoolS value) { return ((bool) value) ? "true" : "false"; }

        static void startCallback(int pgid, int resource, const FloatM& value, int modifier, int hwType, int propertyId, intptr_t driverId, unsigned int flags);
        static void stopCallback(int pgid, int resource, const FloatM& value, int modifier, int hwType, int propertyId, intptr_t driverId, unsigned int flags);
};

typedef std::vector<MclRecorder::MclRecord> MclRecordList;

// -----------------------------------------------------------------------------------------
//                                   ParallelSearchEngine Class
// -----------------------------------------------------------------------------------------

class ParallelSearchEngine {
    public:
        ParallelSearchEngine() : _searchSetupValid(false), _searchDataValid(false) { setDebugFlags(); }
        ~ParallelSearchEngine() {}

        // the following implement the corresponding user APIs
        void setupSearch(const PinML& Pins, const Parameter& Param, const FloatS& Minimum, const FloatS& Maximum,
                         const StringS& BurstName);
        void executeSearchStep(UnsignedM1D& Result, const StringS& BurstName, const FloatM1D& Value);
        void restoreSearchParam();
        DigitalSearchStatusM executeSearch(const PinML& Pins, const Axis& AxisObject, const StringS& BurstName,
                                           DigitalSearchAlgorithmS Algorithm);
        void readSearchResult(FloatM1D& Result, const FloatM1D& SimulatedValue);
        void readSearchAllPass(FloatM& Result, const FloatM& SimulatedValue);
        void readSearchLastPass(FloatM& Result, const FloatM& SimulatedValue);

    private:
        typedef enum { passToFail, failToPass, anyTrans } TransitionType;

        DigitalSearchStatusM searchLinear(const PinML& pins, int numSteps, const UnsignedM1D& firstStep,
                                          TransitionType transType);
        DigitalSearchStatusM searchBinary(const PinML& pins, int numSteps);
        DigitalSearchStatusM searchLinearLinear(const PinML& pins, int numSteps);
        DigitalSearchStatusM searchBinaryLinear(const PinML& pins, int numSteps);
        DigitalSearchStatusM searchLinearPassToFail(const PinML& pins, int numSteps);
        DigitalSearchStatusM searchLinearFailToPass(const PinML& pins, int numSteps);

        UTL_PROPERTY_MANAGER *getPropertyManager();
        void executeLastPattern();
        bool readPatternPinFailCounts(const PinML& pins, UnsignedM1D& failCounts);
        void setAllPassLastPassPercent(int numPins);

        const char* toString(BoolS value) { return ((bool) value) ? "true" : "false"; }
        const char* toString(TransitionType value) 
            { return (value == passToFail) ? "passToFail" : ((value == failToPass) ? "failToPass" : "anyTrans"); }
        unsigned min(const UnsignedS& v1, const UnsignedS& v2) { return (unsigned) ((v1 < v2) ? v1 : v2); }
        unsigned max(const UnsignedS& v1, const UnsignedS& v2) { return (unsigned) ((v1 < v2) ? v2 : v1); }
        double min(const FloatS& v1, const FloatS& v2) { return (double) ((v1 < v2) ? v1 : v2); }
        double max(const FloatS& v1, const FloatS& v2) { return (double) ((v1 < v2) ? v2 : v1); }
        int min(int v1, int v2) { return (v1 < v2) ? v1 : v2; }
        int max(int v1, int v2) { return (v1 < v2) ? v2 : v1; }
        double min(double v1, double v2) { return (v1 < v2) ? v1 : v2; }
        double max(double v1, double v2) { return (v1 < v2) ? v2 : v1; }

        // search setup values
        PinML           _searchPins;
        FloatM          _paramStartValue;
        FloatM          _paramStopValue;
        bool            _searchSetupValid;
        bool            _searchDataValid;

        // search results
        FloatM          _siteAllPassPercent;
        FloatM          _siteLastPassPercent;
        FloatM1D        _chanLastPassPercent;
        FloatM1D        _chanTransFoundPercent;

        EnumM1D<TransitionType> _transType;
                                StringS _searchLastExecBurstName;
};

// -----------------------------------------------------------------------------------------
//                                   SearchCache Class
// -----------------------------------------------------------------------------------------

// class to store search engine and MCL recorder data by Concurrent Section
class SearchCache
{
    public:
        SearchCache() : _mclRecIdx(0) {}
        ~SearchCache() {}

        MclRecorder& getMclRecorder() { return _mclRecorder; }
        MclRecordList& getMclRecordList() { return _mclRecordList; }
        int& getMclRecordIndex() { return _mclRecIdx; }
        ParallelSearchEngine& getSearchEngine() { return _searchEngine; }

    private:
        MclRecorder            _mclRecorder;
        MclRecordList          _mclRecordList;
        int                    _mclRecIdx;
        ParallelSearchEngine   _searchEngine;
};

class ConcurrentCache
{
private:
    // Singleton class
    ConcurrentCache() {}
    ~ConcurrentCache();

    typedef std::vector<SearchCache *> SearchCacheBySection;
    SearchCacheBySection searchCacheBySection;

public:
    static ConcurrentCache &Instance() { 
        static ConcurrentCache* concurrentCache = new ConcurrentCache();
        return *concurrentCache;
    }

    SearchCache& GetSearchCache();
};

ConcurrentCache::~ConcurrentCache()
{
   for(auto itr(searchCacheBySection.begin()), etr(searchCacheBySection.end()); itr != etr; ++itr)
       delete *itr;
   searchCacheBySection.clear();
}

SearchCache& ConcurrentCache::GetSearchCache()
{
    int sectionNum(UTLRuntimeSupport::GetActiveSection());
    sectionNum = (sectionNum < 0) ? 0 : sectionNum;
    if (sectionNum >= searchCacheBySection.size()) {
        searchCacheBySection.resize(sectionNum + 1, NULL);
    }
    if (searchCacheBySection[sectionNum] == NULL) {
        searchCacheBySection[sectionNum] = new SearchCache;
    }
    return *searchCacheBySection[sectionNum];
}

// -----------------------------------------------------------------------------------------
//                                       MclRecorder Class
// -----------------------------------------------------------------------------------------

void MclRecorder::startCallback(int pgid, int resource, const FloatM& value, int modifier, int hwType, int propertyId, intptr_t driverId, unsigned int flags)
{
    MclRecordList& recordList = ConcurrentCache::Instance().GetSearchCache().getMclRecordList();
    recordList.push_back(MclRecord(pgid, resource, value, modifier, hwType, propertyId, driverId, flags));
}

void MclRecorder::stopCallback(int pgid, int resource, const FloatM& value, int modifier, int hwType, int propertyId, intptr_t driverId, unsigned int flags)
{
    MclRecordList& recordList = ConcurrentCache::Instance().GetSearchCache().getMclRecordList();
    int& recIdx = ConcurrentCache::Instance().GetSearchCache().getMclRecordIndex();
    recordList[recIdx++]._stopValue = value;
}

// Collect data from the MCL records generated by executing the first and last search step as defined
// by the Search parameter.  These records are later replayed with unique per-site, per-pin values
// defined by a percent of range for each individual pin.  The PinML parameter is used to compute an
// index into the PinML list for each pin in an MCL record, and must match the pin filtering PinML
// passed into the Axis object which is used to execute a search step.  The computed index is used at
// replay time to pick the correct percent of range value from a FloatM1D array, ordered the same as
// the PinML supplied here.
//
// The pin filtering specified in the search Axis takes effect at the bottom of the physical drivers,
// not in generating the MCL records.  So the MCL records recorded will have setup for pins that do not
// really get modified since they are filtered out by the physical drivers before writing to the hardware.
// The computed index for use during replay will be -1 for pins that are outside the filtered pin group,
// and will not be replayed, to give better performance.
void MclRecorder::getMclStartStopRangeValues(Search& search, const PinML& pins)
{
    Region_Timer rt( "getMclStartStopRangeValues", __FILE__, __LINE__, 0 );
    MclRecordList& recordList = ConcurrentCache::Instance().GetSearchCache().getMclRecordList();
    int& recIdx = ConcurrentCache::Instance().GetSearchCache().getMclRecordIndex();
    recordList.clear();
    recIdx = 0;

    // collect MCL records for the search range start
    UTL_SetHwCellCallback((HwCellCallback) startCallback);
    search.ExecuteStep(0);

    // modify MCL records to include the search range stop
    UTL_SetHwCellCallback((HwCellCallback) stopCallback);
    search.ExecuteStep(search.GetNumberOfSteps());
    UTL_SetHwCellCallback(NULL);

    // Annotate the MCL records with the value range and pin indeces into the search pins list.  The pin
    // indeces allow the order of the pins in an MCL record to be different from the order they appear
    // in the search pin list passed to the executeSearch() and setupSearch() user APIs.  If none of the
    // pins in an MCL record is present in the PinML given to this function, then the MCL record is not marked
    // valid, and will not be considered during replay.
    int rec = 0;
    for (std::vector<MclRecord>::iterator riter = recordList.begin(); riter != recordList.end(); riter++, rec++) {
        riter->_range = riter->_stopValue - riter->_startValue;

        riter->_pins = UTL_GetPinMLFromPgid(riter->_pgid);
        for (PinMLIter piter = riter->_pins.Begin(); !piter.End(); ++piter) {
            int idx = pins.Find(*piter);
            riter->_pinIdx.push_back(idx);
            if (idx >= 0) {
                riter->_valid = true;
            }
        }

        if (debugMclCollect) {
            printf("getMclStartStopRangeValues(): [section %d] rec %d: valid = %s, pgid (name) = %d (%s), resource (edge) = %d (%d), modifier (tset) = %d, start[SITE_1] = %g, stop[SITE_1] = %g, range[SITE_1] = %g, pinIdx = ",
                getSection(), rec, toString(riter->_valid), riter->_pgid, UTL_GetPinName(riter->_pgid), riter->_resource, riter->_resource - DIG_TG1 + 1, riter->_modifier,
                (double) riter->_startValue[SITE_1], (double) riter->_stopValue[SITE_1], (double) riter->_range[SITE_1]);
            for (int i = 0; i < riter->_pinIdx.size(); i++) {
                printf("%s%d", ((i == 0) ? "" : ","), riter->_pinIdx[i]);
            }
            printf("\n");
        }
    }
}

// Replay the MCL records collected by getMclStartStopRangeValues() with unique per-site, per-pin values
// defined by a percent of range for each individual pin.  Percentages in the FloatM1D parameter must be
// ordered the same as the PinML pin list passed into getMclStartStopRangeValues().
void MclRecorder::replayMclAtPercentOfRange(const FloatM1D& percent)
{
    Region_Timer rt( "replayMclAtPercentOfRange", __FILE__, __LINE__, 0 );
    int rec = 0;
    FloatS value;
    FloatS multiplier;
    FloatM resourceValue;
    MclRecordList& recordList = ConcurrentCache::Instance().GetSearchCache().getMclRecordList();
    if (percent.GetDataConfig() == SV_SCALAR_S) {

        // for linear searches where the percent is the same for all sites and all pins on each step
        multiplier = percent.GetScalarValue();
        for (std::vector<MclRecord>::iterator riter = recordList.begin(); riter != recordList.end(); riter++, rec++) {
            if (riter->_valid) {
                resourceValue = riter->_startValue + (riter->_range * multiplier);
                UTL_ExecHwCell(riter->_pgid, riter->_resource, resourceValue, riter->_modifier, riter->_hwType, riter->_propertyId, riter->_driverId, riter->_flags);

                if (debugMclReplay) {
                    printf("replayMclAtPercentOfRange(): [section %d] rec %d: pgid (name) = %d (%s), resource (edge) = %d (%d), modifier (tset) = %d, multiplier[ALL_SITES] = %g, value[ALL_SITES][ALL_PINS] = %g\n",
                        getSection(), rec, riter->_pgid, UTL_GetPinName(riter->_pgid), riter->_resource, riter->_resource - DIG_TG1 + 1, riter->_modifier,
                        (double) multiplier, (double) resourceValue[SITE_1]);
                }
            }
        }
    }
    else {

        // for searches where the percent can be unique per-site, per-pin on each step
        for (std::vector<MclRecord>::iterator riter = recordList.begin(); riter != recordList.end(); riter++, rec++) {
            if (riter->_valid) {

                // walk the pins in the MCL record which appear in the PinML passed into getMclStartStopRangeValues()
                int recPinIdx = 0;
                for (PinMLIter piter = riter->_pins.Begin(); !piter.End(); ++piter, ++recPinIdx) {
                    int pinIdx = riter->_pinIdx[recPinIdx];
                    if (pinIdx >= 0) {
                        int pgid = UTL_GetPgidFromPinM(*piter);

                        // compute per-site values for a valid pin
                        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                            multiplier = percent[*siteItr][pinIdx];
                            resourceValue[*siteItr] =
                                riter->_startValue[*siteItr] + (riter->_range[*siteItr] * multiplier);

                            if (debugMclReplay) {
                                printf("replayMclAtPercentOfRange(): [section %d] rec %d: pinRecIdx = %d, pgid (name) = %d (%s), resource (edge) = %d (%d), modifier (tset) = %d, multiplier[SITE_%d][%d] = %g, value[SITE_%d][%d] = %g\n",
                                    getSection(), rec, recPinIdx, pgid, UTL_GetPinName(pgid), riter->_resource, riter->_resource - DIG_TG1 + 1, riter->_modifier,
                                    (int) *siteItr, pinIdx, (double) multiplier,
                                    (int) *siteItr, pinIdx, (double) resourceValue[*siteItr]);
                            }
                        }

                        // program the hardware
                        UTL_ExecHwCell(pgid, riter->_resource, resourceValue, riter->_modifier, riter->_hwType, riter->_propertyId, riter->_driverId, riter->_flags);
                    }
                }
            }
        }
    }
}

// -----------------------------------------------------------------------------------------
//                                   ParallelSearchEngine Class
// -----------------------------------------------------------------------------------------

// implement the corresponding user API
void ParallelSearchEngine::setupSearch(const PinML& Pins, const Parameter& Param,
                                       const FloatS& Minimum, const FloatS& Maximum, const StringS& BurstName)
{
    _searchSetupValid = false;
    _searchPins = Pins;

    // validate parameters
    bool err = false;
    if (!Pins.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to perform \"SetupSearch\" with invalid Pin Group.");
        err = true;
    }
    if (!Param.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to perform \"SetupSearch\" with invalid Parameter.");
        err = true;
    }
    if (!Minimum.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to perform \"SetupSearch\" with invalid Minimum.");
        err = true;
    }
    if (!Maximum.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to perform \"SetupSearch\" with invalid Maximum.");
        err = true;
    }
    if (Minimum.Valid() && Maximum.Valid() && ! (Minimum < Maximum)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to perform \"SetupSearch\" with Maximum <= Minimum.");
        err = true;
    }
    if (err)
        return;
    if (!UTL_PROPERTY_MANAGER::GetProgramRunning())
        return;         // we're doing ParamCheck

    // execute optional burst, if present
    if (BurstName.Valid()) 
        DIGITAL.ExecutePattern(BurstName);

                _searchLastExecBurstName = BurstName;
                
    // create internal search/axis objects based on user-supplied parameters
    Search srch = Search::Find("internalSearch");
    if (!srch.Valid())
        srch = Search::Create("internalSearch");
    Axis axis = Axis::Find("internalAxis");
    if (!axis.Valid())
        axis = Axis::Create("internalAxis");
    axis.SetNumberOfSteps(2);
    axis.SetParameter(Param);
    axis.SetStartValue(FloatM(Minimum));
    axis.SetStopValue(FloatM(Maximum));
    axis.ChangePinFilter(Pins);
    srch.SetAxis(axis);

    // get the range of hardware settings that are affected by the Parameter and corresponding
    // to the supplied Minimum and Maximum values
    MclRecorder& mclRecorder = ConcurrentCache::Instance().GetSearchCache().getMclRecorder();
    mclRecorder.getMclStartStopRangeValues(srch, Pins);

    _paramStartValue = Minimum;
    _paramStopValue = Maximum;
    _searchSetupValid = true;
}

// implement the corresponding user API
// TODO: BurstName is not used.  What was it intended to do?
void ParallelSearchEngine::executeSearchStep(UnsignedM1D& Result, const StringS& BurstName, const FloatM1D& Value)
{
    int numPins = _searchPins.GetNumPins();
    Result.Resize(numPins > 0 ? numPins : 1);
    Result = UTL_VOID;

    // validate parameters
    bool err = false;
    if ( !_searchSetupValid ) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Attempt to perform \"ExecuteSearchStep\" without having called \"SetupSearch\".");
        err = true;
    }
    if (!BurstName.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Attempt to perform \"ExecuteSearchStep\" with invalid Pattern Burst.");
        err = true;
    }
    if (!Value.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Attempt to perform \"ExecuteSearchStep\" with invalid Values.");
        err = true;
    }
    if (err)
        return;         // can't continue
    if (!UTL_PROPERTY_MANAGER::GetProgramRunning())
        return;         // we're doing ParamCheck

                if ( _searchLastExecBurstName != BurstName ) {
                    DIGITAL.ExecutePattern(BurstName);
                                _searchLastExecBurstName = BurstName;
                }

    // validate user values are in range and compute percent-of-range per channel
    FloatM1D channelPercent(numPins, 0);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        double minValue = _paramStartValue[*siteItr];
        double maxValue = _paramStopValue[*siteItr];
        double range = maxValue - minValue;
        for (int pinIdx = 0; pinIdx < numPins; pinIdx++) {
            double val = Value[*siteItr][pinIdx];
            if (val < minValue * 0.9999 || val > maxValue * 1.0001) {        // fuzzy FP compare
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Attempt to perform \"ExecuteSearchStep\" with out-of-range Values.");

                return;
            }
            else
                channelPercent[*siteItr][pinIdx] = (val - minValue) / range;
        }
    }

    // setup hardware with per-of-range per-site, per-pin values
    MclRecorder& mclRecorder = ConcurrentCache::Instance().GetSearchCache().getMclRecorder();
    mclRecorder.replayMclAtPercentOfRange(channelPercent);
    TIME.Wait(5e-6);

    // execute the burst and get the fail counts
    executeLastPattern();
    readPatternPinFailCounts(_searchPins, Result);
}

// implement the corresponding user API
void ParallelSearchEngine::restoreSearchParam()
{
    if ( !_searchSetupValid ) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Attempt to perform \"RestoreSearchParam\" without having called \"SetupSearch\".");
        return;
    }
    if (!UTL_PROPERTY_MANAGER::GetProgramRunning())
        return;         // we're doing ParamCheck

    Search srch = Search::Find("internalSearch");
    if (srch.Valid()) {
        srch.Restore(false);
        srch.GetAxis().RestorePinFilter();
    }
}

// implement the corresponding user API
DigitalSearchStatusM ParallelSearchEngine::executeSearch(const PinML& Pins, const Axis& AxisObject,
                                                   const StringS& BurstName, DigitalSearchAlgorithmS Algorithm)
{
    Region_Timer rt( "executeSearch", __FILE__, __LINE__, 0 );
    _searchDataValid = false;
    _searchPins = Pins;
    DigitalSearchStatusM status(DIGITAL_SEARCH_NO_TRANSITION_PASS);

    // validate parameters
    bool err = false;
    if (!Pins.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to perform \"ExecuteSearch\" with invalid Pin Group.");
        err = true;
    }
    if (!AxisObject.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to perform \"ExecuteSearch\" with invalid Axis.");
        err = true;
    }
    if (!BurstName.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to perform \"ExecuteSearch\" with invalid Pattern Burst.");
        err = true;
    }
    if (err)
        return status;
    if (!UTL_PROPERTY_MANAGER::GetProgramRunning()) {
        if (UTL_ValidateTestPins(Pins))
            _searchDataValid = true;
        return status;         // we're doing ParamCheck
    }

    // Execute the burst once to establish the burst setup in hardware.  The below search algorithms
    // execute "executeLastPattern()" which re-runs the burst with very limited setup overhead.
    DIGITAL.ExecutePattern(BurstName);

    // create internal search object based on user parameters
    Search srch = Search::Find("internalSearch");
    if (!srch.Valid())
        srch = Search::Create("internalSearch");
    Axis& axis = const_cast<Axis &>(AxisObject);        // need a modifiable reference to set PinFilter
    axis.SavePinFilter();
    axis.ChangePinFilter(Pins);
    srch.SetAxis(axis);

    // get the range of hardware settings that are affected by the Axis Parameter and corresponding
    // to the Axis Start and Stop values
    MclRecorder& mclRecorder = ConcurrentCache::Instance().GetSearchCache().getMclRecorder();
    mclRecorder.getMclStartStopRangeValues(srch, Pins);

    // perform actual search
    int numSteps = AxisObject.GetNumberOfSteps();
    int numPins = Pins.GetNumPins();
    switch (Algorithm) {
        case DIGITAL_SEARCH_LINEAR:
            status = searchLinear(Pins, numSteps, UnsignedM1D(numPins, 0), anyTrans);
            break;
        case DIGITAL_SEARCH_BINARY:
            status = searchBinary(Pins, numSteps);
            break;
        case DIGITAL_SEARCH_BINARY_LINEAR:
            status = searchBinaryLinear(Pins, numSteps);
            break;
        case DIGITAL_SEARCH_LINEAR_LINEAR:
            status = searchLinearLinear(Pins, numSteps);
            break;
        case DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL:
            status = searchLinearPassToFail(Pins, numSteps);
            break;
        case DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS:
            status = searchLinearFailToPass(Pins, numSteps);
            break;
    }

    // set the allPass and lastPass percentages per site
    setAllPassLastPassPercent(numPins);

    // restore the hardware setup to pre-search values
    srch.Restore(false);
    axis.RestorePinFilter();

    _paramStartValue = AxisObject.GetStartValue();
    _paramStopValue = AxisObject.GetStopValue();
    _searchDataValid = true;

    if (UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()
        && !getPropertyManager()->IsVirtualTestDriverActive()) {
        status = DIGITAL_SEARCH_SUCCESSFUL;
    }
    return status;
}

// implement the corresponding user API
void ParallelSearchEngine::readSearchResult(FloatM1D& Result, const FloatM1D& SimulatedValue)
{
    FloatS invalidFloat;
    getPropertyManager()->GetProperty(DIGITAL_PR_INVALID_FLOAT, invalidFloat);

    int numPins = _searchPins.GetNumPins();
    Result.Resize(numPins > 0 ? numPins : 1);
    Result = (double) invalidFloat;

    if ( !_searchDataValid ) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
            "Attempt to perform \"ReadSearchResult\" without first doing \"ExecuteSearch\".");
        return;
    }
    if (UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()
        && !getPropertyManager()->IsVirtualTestDriverActive()) {
        Result = SimulatedValue;
        return;
    }
    if (!UTL_PROPERTY_MANAGER::GetProgramRunning())
        return;         // we're doing ParamCheck

    // return results based on the transition percentage applied to the original parameter range
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        FloatS paramStart = _paramStartValue[*siteItr];
        FloatS paramRange = _paramStopValue[*siteItr] - paramStart;
        for (int pin = 0; pin < numPins; pin++) {

            FloatS percent = _chanTransFoundPercent[*siteItr][pin];
            Result[*siteItr][pin] = (percent >= 0.0) ? (paramRange * percent) + paramStart : invalidFloat;

            if (debugLinearSearch || debugBinarySearch) {
                printf("readSearchResult(): [section %d] _chanTransFoundPercent[SITE_%d][%d] = %g, Result[SITE_%d][%d] = %g\n",
                    getSection(), (int) *siteItr, pin, (double) _chanTransFoundPercent[*siteItr][pin],
                    (int) *siteItr, pin, (double) Result[*siteItr][pin]);
            }
        }
    }
}

// implement the corresponding user API
void ParallelSearchEngine::readSearchAllPass(FloatM& Result, const FloatM& SimulatedValue)
{
    FloatS invalidFloat;
    getPropertyManager()->GetProperty(DIGITAL_PR_INVALID_FLOAT, invalidFloat);
    Result = (double) invalidFloat;

    if ( !_searchDataValid ) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
            "Attempt to perform \"ReadSearchAllPass\" without first doing \"ExecuteSearch\".");
        return;
    }
    if (UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()
        && !getPropertyManager()->IsVirtualTestDriverActive()) {
        Result = SimulatedValue;
        return;
    }
    if (!UTL_PROPERTY_MANAGER::GetProgramRunning())
        return;         // we're doing ParamCheck

    // return results based on the transition percentage applied to the original parameter range
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        FloatS paramStart = _paramStartValue[*siteItr];
        FloatS paramRange = _paramStopValue[*siteItr] - paramStart;
        FloatS percent = _siteAllPassPercent[*siteItr];
        Result[*siteItr] = (percent >= 0.0) ? (paramRange * percent) + paramStart : invalidFloat;
    }
}

// implement the corresponding user API
void ParallelSearchEngine::readSearchLastPass(FloatM& Result, const FloatM& SimulatedValue)
{
    FloatS invalidFloat;
    getPropertyManager()->GetProperty(DIGITAL_PR_INVALID_FLOAT, invalidFloat);
    Result = (double) invalidFloat;

    if ( !_searchDataValid ) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
            "Attempt to perform \"ReadSearchLastPass\" without first doing \"ExecuteSearch\".");
        return;
    }
    if (UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()
        && !getPropertyManager()->IsVirtualTestDriverActive()) {
        Result = SimulatedValue;
        return;
    }
    if (!UTL_PROPERTY_MANAGER::GetProgramRunning())
        return;         // we're doing ParamCheck

    // return results based on the transition percentage applied to the original parameter range
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        FloatS paramStart = _paramStartValue[*siteItr];
        FloatS paramRange = _paramStopValue[*siteItr] - paramStart;
        FloatS percent = _siteLastPassPercent[*siteItr];
        Result[*siteItr] = (percent >= 0.0) ? (paramRange * percent) + paramStart : invalidFloat;
    }
}


UTL_PROPERTY_MANAGER *ParallelSearchEngine::getPropertyManager()
{
    static UTL_PROPERTY_MANAGER *PMan = NULL;
    if (PMan == NULL) {
        PMan = digitalPropertyManager;
    }
    return PMan;
}

// re-execute the last burst without changing the levels, timing, or other burst environment
void ParallelSearchEngine::executeLastPattern()
{
    getPropertyManager()->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_EXEC_LAST));
}

// read per-site, per-pin fail counts from the last burst executed
bool ParallelSearchEngine::readPatternPinFailCounts(const PinML& pins, UnsignedM1D& failCounts)
{
    failCounts.Resize(pins.GetNumPins(), 0);
    UTL_PinFailCountStruct propStruct(pins, failCounts);
    getPropertyManager()->WriteProperty(DIGITAL_PR_PB_PAT_PIN_FAILS, propStruct);
    if (failCounts == UTL_VOID) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
            "Pattern execution did not complete normally.  Output search results are invalid.");
        return false;
    }
    return true;
}

// set the _siteAllPass and _siteLastPass percentages based on the search _chanLastPass values
void ParallelSearchEngine::setAllPassLastPassPercent(int numPins)
{
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        // find min and max values of _chanLastPassPercent across all pins on a site
        double siteMin = 1;
        double siteMax = 0;
        bool allPinsNoTrans = true;
        for (int pin = 0; pin < numPins; pin++) {
            double percent = (double) _chanLastPassPercent[*siteItr][pin];
            if (_chanLastPassPercent[*siteItr][pin] >= 0) {
                siteMin = min(siteMin, percent);
                siteMax = max(siteMax, percent);
                allPinsNoTrans = false;
            }
        }

        // If some of the pins on a site were searched for pass-to-fail while others were searched for
        // fail-to-pass, then leave the AllPass and LastPass percentages as -1.  Or, if all of the pins
        // have no transition, then leave the AllPass and LastPass percentages as -1.  Otherwise, set
        // the percent values based on the transition type.
        TransitionType ttype = _transType[*siteItr][0];
        bool transTypeMatch = true;
        for (int pin = 0; pin < numPins; pin++) {
            if (_transType[*siteItr][pin] != ttype) {
                transTypeMatch = false;
                break;
            }
        }
        if (transTypeMatch && !allPinsNoTrans) {

            bool pickMin = (_paramStopValue[*siteItr] < _paramStartValue[*siteItr]) ?
                ((ttype == failToPass) ? true : false) : ((ttype == failToPass) ? false : true);
            _siteAllPassPercent[*siteItr] = pickMin ? siteMin : siteMax;
            _siteLastPassPercent[*siteItr] = pickMin ? siteMax : siteMin;
        }

        if (debugAllPass) {
            printf("setAllPassLastPassPercent(): [section %d] _siteAllPassPercent[SITE_%d] = %g, _siteLastPassPercent[SITE_%d] = %g\n",
                getSection(), (int) *siteItr, (double) _siteAllPassPercent[*siteItr], (int) *siteItr, (double) _siteLastPassPercent[*siteItr]);
        }
    }
}

// perform a linear search for the first transition of type "transType" within the search range
DigitalSearchStatusM ParallelSearchEngine::searchLinear(const PinML& pins, int numSteps, const UnsignedM1D& firstStep, TransitionType transType)
{
    Region_Timer rt( "searchLinear", __FILE__, __LINE__, 0 );
    DigitalSearchStatusM status(DIGITAL_SEARCH_NO_TRANSITION_PASS);

    int numPins = pins.GetNumPins();

    // initalize values used to record search results
    _chanTransFoundPercent.Resize(numPins);
    _chanTransFoundPercent = -1.0;
    _chanLastPassPercent.Resize(numPins);
    _chanLastPassPercent = -1.0;
    _transType.Resize(numPins);
    _transType = transType;
    _siteAllPassPercent = -1.0;
    _siteLastPassPercent = -1.0;

    // maintain a 100 buffer fail count history for searching backward for a statistical edge
    const int numFailBufs = 100;
    UnsignedM2D failHistory(numPins, numFailBufs);

    FloatM1D channelPercent(numPins, 0.0);
    UnsignedM1D failCounts(numPins, 0);
    UnsignedM1D targetCounts(numPins, 0);
    BoolM1D passSeen(numPins, false);
    BoolM1D failSeen(numPins, false);
    BoolM allPassAllPins(true);

    // number of repeating step fail count values required to consider the fail count stable during a pass-to-fail search
    int numDuplicates = 2;

    // compute total tester channels to be searched and the minimum firstStep for all channels
    int remainingChannelsToSearch = 0;
    int minStep = numSteps + 1;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        remainingChannelsToSearch += numPins;
        for (int pin = 0; pin < numPins; pin++) {
            if (firstStep[*siteItr][pin] < minStep) {
                minStep = firstStep[*siteItr][pin];
            }
        }
    }

    // Look for a transition per tester channel.  If the supplied transType is passToFail or failToPass,
    // look specifically for that type of transition.  If the transType is "anyTrans", then use the
    // channel fail count at the first step to determine which transition type to search for on that
    // channel.  (If the fail count is non-zero, search for fail-to-pass, otherwise search for pass-to-fail.)
    MclRecorder& mclRecorder = ConcurrentCache::Instance().GetSearchCache().getMclRecorder();
    for (int step = minStep; step <= numSteps; step++) {

        // stop the search as soon as transitions are found on all channels
        if (remainingChannelsToSearch == 0)
            break;

        double stepPercent = (double) step / numSteps;
        int histIdx = step % numFailBufs;

        // apply percent of range for this step to the MCL records and update the hardware, then
        // execute the burst and get the fail count per channel
        channelPercent = stepPercent;
        mclRecorder.replayMclAtPercentOfRange(channelPercent);
        TIME.Wait(5e-6);
        executeLastPattern();
        if (!readPatternPinFailCounts(pins, failCounts))
            return status;              // pattern execution did not complete normally

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            for (int pin = 0; pin < numPins; pin++) {

                // skip analyzing channels where a transition has already been found
                if (_chanTransFoundPercent[*siteItr][pin] >= 0)
                    continue;

                int chanFirstStep = firstStep[*siteItr][pin];
                if (step < chanFirstStep)
                    continue;

                // maintain fail count history and set pass/fail state flags
                unsigned chanFailCount = (unsigned) failCounts[*siteItr][pin];
                failHistory[*siteItr][pin][histIdx] = chanFailCount;
                if (chanFailCount > 0) {
                    failSeen[*siteItr][pin] = true;
                    allPassAllPins[*siteItr] = false;
                }
                else {
                    passSeen[*siteItr][pin] = true;
                }

                // Nothing else to do on first step except determine transition type and target fail count.
                // Target fail count is 10% of the first step fail count.
                if (step == chanFirstStep) {
                    if (transType == anyTrans) {
                        _transType[*siteItr][pin] = (chanFailCount > 0) ? failToPass : passToFail;
                    }
                    targetCounts[*siteItr][pin] = chanFailCount / 10;
                    continue;
                }

                if (_transType[*siteItr][pin] == failToPass) {
                    // look for fail-to-pass, but skip over pass-to-fail, if present
                    if (failSeen[*siteItr][pin] && chanFailCount <= targetCounts[*siteItr][pin]) {
                        if (_chanLastPassPercent[*siteItr][pin] < 0) {
                            _chanLastPassPercent[*siteItr][pin] = stepPercent;
                        }
                        if (chanFailCount == 0) {
                            remainingChannelsToSearch--;        // transition found
                            _chanTransFoundPercent[*siteItr][pin] = stepPercent;
                        }
                    }
                }
                else {
                    // look for pass-to-fail, but skip over fail-to-pass, if present
                    if (passSeen[*siteItr][pin] && chanFailCount > 0) {
                        if (step - chanFirstStep >= numDuplicates * 2) {

                            // Check the current fail count against the past few fail counts to determine
                            // if the count has reached a stable repeating value, which means we're not in
                            // in the jitter area around a transition.  If the fail count is stable, search
                            // further backward for the statistical transition, defined as 10% of the stable
                            // fail count.
                            bool allSame = true;
                            int minStep2 = step - numDuplicates;
                            for (int i = step - 1; i >= minStep2; i--) {
                                unsigned prevFailCount = (unsigned) failHistory[*siteItr][pin][i % numFailBufs];
                                if (chanFailCount != prevFailCount) {
                                    allSame = false;
                                    break;
                                }
                            }
                            if (allSame) {
                                // stable value found, so search backward for the statistical edge
                                unsigned target = chanFailCount / 10;
                                for (int i = minStep2 - 1; i >= chanFirstStep; i--) {
                                    unsigned prevFailCount = (unsigned) failHistory[*siteItr][pin][i % numFailBufs];
                                    if (prevFailCount <= target) {
                                        remainingChannelsToSearch--;   // transition found
                                        _chanTransFoundPercent[*siteItr][pin] = (double) minStep2 / numSteps;
                                        double passPercent = (double) i / numSteps;
                                        _chanLastPassPercent[*siteItr][pin] = passPercent;
                                        break;
                                    }
                                }
                            }
                        }
                        if (step == numSteps && _chanTransFoundPercent[*siteItr][pin] < 0) {

                            // Handle the special case of a search for pass-to-fail where a non-zero fail
                            // count was seen just before the end of the range, but there were not enough
                            // repeating values to meet the stability criteria.  Search backward for a target
                            // of 50% of the current fail count and use that step as the lastPassPercent.
                            unsigned target = chanFailCount / 2;
                            int minStep2 = max(chanFirstStep, step - (numDuplicates * 2));
                            for (int i = step - 1; i >= minStep2; i--) {
                                unsigned prevFailCount = (unsigned) failHistory[*siteItr][pin][i % numFailBufs];
                                if (prevFailCount <= target) {
                                    _chanTransFoundPercent[*siteItr][pin] = stepPercent;
                                    double passPercent = (double) i / numSteps;
                                    _chanLastPassPercent[*siteItr][pin] = passPercent;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }

        if (debugLinearSearch) {
            for (int j = 0; j < numPins; j++) {
                printf("searchLinear(): [section %d] step %d, failCounts[SITE_1][%d] = %d, _chanTransFoundPercent[SITE_1][%d] = %g, _chanLastPassPercent[SITE_1][%d] = %g\n",
                    getSection(), step, j, (int) failCounts[SITE_1][j], j, (double) _chanTransFoundPercent[SITE_1][j],
                    j, (double) _chanLastPassPercent[SITE_1][j]);
            }
        }
    }

    // set the return status based on the search results
    status = DIGITAL_SEARCH_SUCCESSFUL;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // if there was no edge transition on all pins of this site, set corresponding return code
        if (_chanTransFoundPercent[*siteItr] < 0) {
            if (allPassAllPins[*siteItr])
                status[*siteItr] = DIGITAL_SEARCH_NO_TRANSITION_PASS;
            else
                status[*siteItr] = DIGITAL_SEARCH_NO_TRANSITION_FAIL;
        }
    }

    return status;
}

// perform a binary search for the first pass-to-fail or fail-to-pass transition within a range
DigitalSearchStatusM ParallelSearchEngine::searchBinary(const PinML& pins, int numSteps)
{
    Region_Timer rt( "searchBinary", __FILE__, __LINE__, 0 );
    DigitalSearchStatusM status(DIGITAL_SEARCH_NO_TRANSITION_PASS);

    int numPins = pins.GetNumPins();

    // initalize values used to record search results
    _chanTransFoundPercent.Resize(numPins);
    _chanTransFoundPercent = -1.0;
    _chanLastPassPercent.Resize(numPins);
    _chanLastPassPercent = -1.0;
    _transType.Resize(numPins);
    _transType = anyTrans;
    _siteAllPassPercent = -1.0;
    _siteLastPassPercent = -1.0;

    FloatM1D channelPercent(numPins);
    UnsignedM1D leftFailCounts(numPins);
    UnsignedM1D rightFailCounts(numPins);
    UnsignedM1D targetCounts(numPins, 0);
    UnsignedM1D failCounts(numPins);
    BoolM1D noTrans(numPins, false);
    BoolM allPassAllPins(true);

    MclRecorder& mclRecorder = ConcurrentCache::Instance().GetSearchCache().getMclRecorder();

    // get fail counts at 0% of range
    channelPercent = 0.0;
    mclRecorder.replayMclAtPercentOfRange(channelPercent);
    TIME.Wait(5e-6);
    executeLastPattern();
    if (!readPatternPinFailCounts(pins, leftFailCounts))
        return status;          // pattern execution did not complete normally

    // get fail counts at 100% of range
    channelPercent = 1.0;
    mclRecorder.replayMclAtPercentOfRange(channelPercent);
    TIME.Wait(5e-6);
    executeLastPattern();
    if (!readPatternPinFailCounts(pins, rightFailCounts))
        return status;          // pattern execution did not complete normally

    if (debugBinarySearch) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            for (int pin = 0; pin < numPins; pin++) {
                printf("searchBinary(): leftFailCounts (at 0%%) [section %d][SITE_%d][%d] = %d\n",
                       getSection(), (int) *siteItr, pin, leftFailCounts[*siteItr][pin]);
            }
        }
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            for (int pin = 0; pin < numPins; pin++) {
                printf("searchBinary(): rightFailCounts (at 100%%) [section %d][SITE_%d][%d] = %d\n",
                       getSection(), (int) *siteItr, pin, rightFailCounts[*siteItr][pin]);
            }
        }
    }


    // Look for any transition on a tester channel between 0% and 100% of range.  If none, mark the search
    // done on that channel.  Also determine the target count value for the search as 10% of the fail count.
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int pin = 0; pin < numPins; pin++) {
            if (leftFailCounts[*siteItr][pin] == 0) {
                if (rightFailCounts[*siteItr][pin] == 0) {
                    noTrans[*siteItr][pin] = true;
                }
                else {
                    _transType[*siteItr][pin] = passToFail;
                    targetCounts[*siteItr][pin] = rightFailCounts[*siteItr][pin] / 10;
                    _chanLastPassPercent[*siteItr][pin] = 0;
                    allPassAllPins[*siteItr] = false;
                }
            }
            else {
                allPassAllPins[*siteItr] = false;
                if (rightFailCounts[*siteItr][pin] != 0) {
                    noTrans[*siteItr][pin] = true;
                }
                else {
                    _transType[*siteItr][pin] = failToPass;
                    targetCounts[*siteItr][pin] = leftFailCounts[*siteItr][pin] / 10;
                    _chanLastPassPercent[*siteItr][pin] = 1.0;
                }
            }
            if (debugBinarySearch) {
                printf("searchBinary(): [section %d] targetCounts[SITE_%d][%d] = %d, noTrans[SITE_%d][%d] = %d, transType[SITE_%d][%d] = %s\n",
                    getSection(), (int) *siteItr, pin, (unsigned) targetCounts[*siteItr][pin],
                    (int) *siteItr, pin, (int) noTrans[*siteItr][pin],
                    (int) *siteItr, pin, toString(_transType[*siteItr][pin]));
            }
        }
    }

    // Convert the caller's number of steps (assumed to be a linear number of steps in the range) into the
    // minimum number of binary divisions of the range which achieve equal or slightly greater resolution.
    int i;
    for (i = 0; i < 32; i++) {
        if (numSteps <= (1 << i)) {
            break;
        }
    }
    int numBinSteps = i;

    // search for a transition (pass-to-fail or fail-to-pass) in the search range
    channelPercent = 0.5;
    double percentDelta = 0.5;
    for (int step = 0; step < numBinSteps; step++) {

        // get fail counts for the current step
        mclRecorder.replayMclAtPercentOfRange(channelPercent);
        TIME.Wait(5e-6);
        executeLastPattern();
        if (!readPatternPinFailCounts(pins, failCounts))
            return status;              // pattern execution did not complete normally

        // compute per-channel percentage for the next iteration through the loop
        percentDelta /= 2;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            for (int pin = 0; pin < numPins; pin++) {
                if (debugBinarySearch) {
                    printf("searchBinary(): [section %d] step = %d, cur channelPercent[SITE_%d][%d] = %g, failCounts[SITE_%d][%d] = %d",
                        getSection(), step, (int) *siteItr, pin, (double) channelPercent[*siteItr][pin],
                        (int) *siteItr, pin, (unsigned) failCounts[*siteItr][pin]);
                }
                if ( !noTrans[*siteItr][pin] ) {
                    if (failCounts[*siteItr][pin] > targetCounts[*siteItr][pin]) {      // fail
                        channelPercent[*siteItr][pin] +=
                            (_transType[*siteItr][pin] == failToPass) ? percentDelta : -percentDelta;
                    }
                    else {                                                              // pass
                        _chanLastPassPercent[*siteItr][pin] = channelPercent[*siteItr][pin];
                        channelPercent[*siteItr][pin] +=
                            (_transType[*siteItr][pin] == failToPass) ? -percentDelta : percentDelta;
                    }
                    _chanTransFoundPercent[*siteItr][pin] = channelPercent[*siteItr][pin];
                    if (debugBinarySearch) {
                        printf(", next channelPercent[SITE_%d][%d] = %g",
                            (int) *siteItr, pin, (double) channelPercent[*siteItr][pin]);
                    }
                }
                if (debugBinarySearch)
                    printf("\n");
            }
        }
    }

    // set the return status based on the search results
    status = DIGITAL_SEARCH_SUCCESSFUL;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // if there was no edge transition on all pins of this site, set corresponding return code
        if (_chanTransFoundPercent[*siteItr] < 0) {
            if (allPassAllPins[*siteItr])
                status[*siteItr] = DIGITAL_SEARCH_NO_TRANSITION_PASS;
            else
                status[*siteItr] = DIGITAL_SEARCH_NO_TRANSITION_FAIL;
        }
    }
    return status;
}

// perform a compound search (coarse linear followed by fine linear) for the first pass-to-fail or
// fail-to-pass transition within a range
DigitalSearchStatusM ParallelSearchEngine::searchLinearLinear(const PinML& pins, int numSteps)
{
    Region_Timer rt( "searchLinearLinear", __FILE__, __LINE__, 0 );
    int numPins = pins.GetNumPins();
    UnsignedM1D firstStep(numPins, 0);

    if (numSteps > 32) {
        // first do a coarse linear search using 32 step points to find the edge, then back up to the
        // previous step point and do a fine linear search from that point, using the user's requested
        // number of steps
        (void) searchLinear(pins, 32, firstStep, anyTrans);
        double step32Size = 1.0 / 32;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            for (int pin = 0; pin < numPins; pin++) {
                if (_chanLastPassPercent[*siteItr][pin] < 0) {
                    // no transition was found, so don't bother linear searching this pin again
                    firstStep[*siteItr][pin] = numSteps + 2;
                }
                else {
                    // Compute the linear search starting step per pin that precedes the transition location
                    // found by the coarse linear search.  This aligns the fine search to its linear step
                    // point while insuring that the fine search will begin early enough to find the edge.
                    double foundPercent = (double) _chanLastPassPercent[*siteItr][pin];
                    foundPercent -= (step32Size * ((_transType[*siteItr][pin] == failToPass) ? 1.5 : 0.5));  // fudge
                    int next_step = int(foundPercent * numSteps) - 5;
                    // make sure we are away from the transition no matter resolution
                    firstStep[*siteItr][pin] = (next_step < 0) ? 0 : next_step;
                }
            }
        }
    }

    // do the fine linear search
    return searchLinear(pins, numSteps, firstStep, anyTrans);
}

// perform a compound search (coarse binary followed by fine linear) for the first pass-to-fail or
// fail-to-pass transition within a range
DigitalSearchStatusM ParallelSearchEngine::searchBinaryLinear(const PinML& pins, int numSteps)
{
    Region_Timer rt( "searchBinaryLinear", __FILE__, __LINE__, 0 );
    int numPins = pins.GetNumPins();
    UnsignedM1D firstStep(numPins, 0);

    // first do a coarse binary search using 32 step points to find the edge, then back up to the
    // previous step point and do a fine linear search from that point, using the user's requested
    // number of steps
    (void) searchBinary(pins, 32);
    double step32Size = 1.0 / 32;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int pin = 0; pin < numPins; pin++) {
            if (_chanLastPassPercent[*siteItr][pin] < 0) {
                // no transition was found, so don't bother linear searching this pin again
                firstStep[*siteItr][pin] = numSteps + 2;
            }
            else {
                // Compute the linear search starting step per pin that precedes the transition location
                // found by the coarse binary search.  This aligns the fine search to its linear step point
                // while insuring that the fine search will begin early enough to find the edge.
                double foundPercent = (double) _chanLastPassPercent[*siteItr][pin];
                foundPercent -= (step32Size * ((_transType[*siteItr][pin] == failToPass) ? 1.5 : 0.5));  // fudge
                int next_step = int(foundPercent * numSteps) - 5;
                // make sure we are away from the transition no matter resolution
                firstStep[*siteItr][pin] = (next_step < 0) ? 0 : next_step;
            }
        }
    }

    // do the fine linear search
    return searchLinear(pins, numSteps, firstStep, anyTrans);
}

// perform a linear search for the first pass-to-fail transition within a range
DigitalSearchStatusM ParallelSearchEngine::searchLinearPassToFail(const PinML& pins, int numSteps)
{
    Region_Timer rt( "searchLinearPassToFail", __FILE__, __LINE__, 0 );
    int numPins = pins.GetNumPins();
    UnsignedM1D firstStep(numPins, 0);
    DigitalSearchStatusM status = searchLinear(pins, numSteps, firstStep, passToFail);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        if (status[*siteItr] != DIGITAL_SEARCH_SUCCESSFUL) {
            status[*siteItr] = DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL;
        }
    }
    return status;
}

// perform a linear search for the first fail-to-pass transition within a range
DigitalSearchStatusM ParallelSearchEngine::searchLinearFailToPass(const PinML& pins, int numSteps)
{
    Region_Timer rt( "searchLinearFailToPass", __FILE__, __LINE__, 0 );
    int numPins = pins.GetNumPins();
    UnsignedM1D firstStep(numPins, 0);
    DigitalSearchStatusM status = searchLinear(pins, numSteps, firstStep, failToPass);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        if (status[*siteItr] != DIGITAL_SEARCH_SUCCESSFUL) {
            status[*siteItr] = DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS;
        }
    }
    return status;
}

// -----------------------------------------------------------------------------------------
//                             Functions Implementing DIGITAL APIs
// -----------------------------------------------------------------------------------------

namespace UTL {

void DoSetupSearch(const PinML& Pins, const Parameter& Param,
                   const FloatS& Minimum, const FloatS& Maximum, const StringS& BurstName)
{
    ParallelSearchEngine& searchEngine = ConcurrentCache::Instance().GetSearchCache().getSearchEngine();
    searchEngine.setupSearch(Pins, Param, Minimum, Maximum, BurstName);
}

void DoExecuteSearchStep(UnsignedM1D& Result, const StringS& BurstName, const FloatM1D& Value)
{
    ParallelSearchEngine& searchEngine = ConcurrentCache::Instance().GetSearchCache().getSearchEngine();
    searchEngine.executeSearchStep(Result, BurstName, Value);
}

void DoRestoreSearchParam()
{
    ParallelSearchEngine& searchEngine = ConcurrentCache::Instance().GetSearchCache().getSearchEngine();
    searchEngine.restoreSearchParam();
}

DigitalSearchStatusM DoExecuteSearch(const PinML& Pins, const Axis& AxisObject,
                                    const StringS& BurstName, DigitalSearchAlgorithmS Algorithm)
{
    ParallelSearchEngine& searchEngine = ConcurrentCache::Instance().GetSearchCache().getSearchEngine();
    return searchEngine.executeSearch(Pins, AxisObject, BurstName, Algorithm);
}

void DoReadSearchResult(FloatM1D& Result, const FloatM1D& SimulatedValue)
{
    ParallelSearchEngine& searchEngine = ConcurrentCache::Instance().GetSearchCache().getSearchEngine();
    searchEngine.readSearchResult(Result, SimulatedValue);
}

void DoReadSearchAllPass(FloatM& Result, const FloatM& SimulatedValue)
{
    ParallelSearchEngine& searchEngine = ConcurrentCache::Instance().GetSearchCache().getSearchEngine();
    searchEngine.readSearchAllPass(Result, SimulatedValue);
}

void DoReadSearchLastPass(FloatM& Result, const FloatM& SimulatedValue)
{
    ParallelSearchEngine& searchEngine = ConcurrentCache::Instance().GetSearchCache().getSearchEngine();
    searchEngine.readSearchLastPass(Result, SimulatedValue);
}

}; // end namespace UTL
