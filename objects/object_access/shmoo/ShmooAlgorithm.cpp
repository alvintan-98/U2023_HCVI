////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "Unison.h"
#include "UTL_ShmooAlgorithm.h"
#include "UTLErrorHandler.hxx"
#include "UTL_TracerExtensions.h"

using namespace std;

// UTL namespace
namespace UTL
{
  //--------------------------------------------------------------------------
  ShmooAlgorithm::ShmooAlgorithm(const StringS& name) : Name(name)
  {
    UTL_TRACE_OBJECTS_NONCONST();
    ShmooAlgorithmManager::AddAlgorithm(this);
  }

  //--------------------------------------------------------------------------
  ShmooAlgorithm::~ShmooAlgorithm()
  {
    UTL_TRACE_OBJECTS_NONCONST();
    ShmooAlgorithmManager::RemoveAlgorithm(this);
  }

  //--------------------------------------------------------------------------
  StringS ShmooAlgorithm::GetName() const
  {
    UTL_TRACE_OBJECTS_CONST();
    return Name;
  }

  //--------------------------------------------------------------------------
  unsigned ShmooAlgorithm::GetMaxSearchTransition() const
  {
    UTL_TRACE_OBJECTS_CONST();
    return 0;
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithm::Cleanup()
  {
    UTL_TRACE_OBJECTS_NONCONST();
  }
}


////////////////////////////////////////////////////////////////////////////////
// Built-in Algorithms
////////////////////////////////////////////////////////////////////////////////

namespace {
  //--------------------------------------------------------------------------
  bool setup(const UTL::Shmoo &shmoo, int &maxX, int &maxY, int &maxZ, const char *algorithm)
  {
    if (!shmoo.Valid()) {
      char buf[1024];
      snprintf(buf, 1024, "Cannot setup Algorithm %s: Invalid shmoo", algorithm);
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buf, 0, __FILE__, __LINE__);
      return false;
    }

    int num = shmoo.GetNumberOfAxes();
    for (int idx = 0; idx < num; ++idx) {
      const UTL::Axis axis  = shmoo.GetAxis(idx);
      int             steps = (axis.Valid() ? axis.GetNumberOfSteps() : -1);
      switch (idx) {
        case 0: maxX = steps; break;
        case 1: maxY = steps; break;
        case 2: maxZ = steps; break;
      }
    }

    return true;
  }

  //--------------------------------------------------------------------------
  // SearchStage struct
  //--------------------------------------------------------------------------
  struct SearchStage {
    SearchStage() : binary(false), delta(1.0), end(0.0) {}

    bool  binary; // true if binary, false if linear
    float delta;  // step size if linear, initial delta value if binary
    float end;    // end condition for binary search
  };

  //--------------------------------------------------------------------------
  // SearchData class
  //--------------------------------------------------------------------------
  class SearchData {
  public:
    SearchData() : done(false),
                   hasTransition(false),
                   firstRes(UTL::TM_NOTEST),
                   lastPass(0),
                   delta(0.0),
                   floatX(0.0),
                   lastX(0.0) {}

    SearchData(const SearchData &sdata) : done(sdata.done),
                                          hasTransition(sdata.hasTransition),
                                          firstRes(sdata.firstRes),
                                          lastPass(sdata.lastPass),
                                          delta(sdata.delta),
                                          floatX(sdata.floatX),
                                          lastX(sdata.lastX) {}

    SearchData &operator=(const SearchData &) = delete;

    bool isFirst() const { return (firstRes == UTL::TM_NOTEST); }

    void Init(float deltaVal, float floatXVal = 0.0) {
      done          = false;
      hasTransition = false;
      firstRes      = UTL::TM_NOTEST;
      lastPass      = 0;
      delta         = deltaVal;
      floatX        = floatXVal;
      lastX         = 0.0;
    }

    bool           done;          // true if search is done for the site
    bool           hasTransition; // true if transition found
    UTL::TM_RESULT firstRes;      // first point test result
    unsigned       lastPass;      // last pass point tested
    float          delta;         // delta keep diving by 2 if binary
    float          floatX;        // current x in float for calculation
    float          lastX;         // last x with the same result as firstRes and
                                  // it's set at the 1st stage of BinLin and LinLin
  };
  typedef std::map<UTL::SITE, SearchData> SearchDataMap;
}


namespace LTXC
{
  //--------------------------------------------------------------------------
  // ShmooAlgorithmScan Class
  //--------------------------------------------------------------------------

  class ShmooAlgorithmScan : public UTL::ShmooAlgorithm
  {
  public:
    ShmooAlgorithmScan() : UTL::ShmooAlgorithm(ShmooAlgorithmName::Scan),
                           _end(true), _maxX(-1), _maxY(-1), _maxZ(-1) {}
    ~ShmooAlgorithmScan() {}

    unsigned   GetMaxSearchTransition() const   { return 0; }
    unsigned   GetNumberOfSupportedAxes() const { return 3; }
    UTL::BoolM End() const                      { return _end; }

    void           Setup(const UTL::Shmoo &shmoo, UTL::ShmooData &shmooData);
    void           Begin();
    void           Next();
    UTL::UnsignedM GetCoordinate (unsigned axisIndex) const;
    void           Cleanup();

  private:
    // changed to non-SV variables so GetCoordinate() always returns a scalar value.
    // active sites change makes SV non scalar.
    int  _x;
    int  _y;
    int  _z;
    bool _end;
    int  _maxX;
    int  _maxY;
    int  _maxZ;
  };

  //--------------------------------------------------------------------------
  void ShmooAlgorithmScan::Setup(const UTL::Shmoo &shmoo, UTL::ShmooData &shmooData)
  {
    Cleanup();
    setup(shmoo, _maxX, _maxY, _maxZ, GetName());
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmScan::Begin()
  {
    _x   = 0;
    _y   = 0;
    _z   = 0;
    _end = (_maxX < 0);
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmScan::Next()
  {
    if (_maxX >= 0 && _x < _maxX)
      ++_x;
    else if (_maxY >= 0 && _y < _maxY) {
      ++_y;
      _x = 0;
    }
    else if (_maxZ >= 0 && _z < _maxZ) {
      ++_z;
      _x = 0;
      _y = 0;
    }
    else
      _end = true;
  }

  //--------------------------------------------------------------------------
  UTL::UnsignedM ShmooAlgorithmScan::GetCoordinate(unsigned axisIndex) const
  {
    switch (axisIndex) {
      case 0: return _x;
      case 1: return _y;
      case 2: return _z;
    }
    return UTL::UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmScan::Cleanup()
  {
    _x    = 0;
    _y    = 0;
    _z    = 0;
    _maxX = -1;
    _maxY = -1;
    _maxZ = -1;
    _end  = true;
  }

  //--------------------------------------------------------------------------
  // ShmooAlgorithmSearch class
  //--------------------------------------------------------------------------

  class ShmooAlgorithmSearch : public UTL::ShmooAlgorithm
  {
  public:
    ShmooAlgorithmSearch(const char *name, bool serial, int numStages);
    virtual ~ShmooAlgorithmSearch() {}

    unsigned   GetMaxSearchTransition() const   { return 1; }
    unsigned   GetNumberOfSupportedAxes() const { return 3; }
    UTL::BoolM End() const                      { return _end; }

    void           Setup(const UTL::Shmoo &shmoo, UTL::ShmooData &shmooData);
    void           Begin();
    void           Next();
    UTL::UnsignedM GetCoordinate (unsigned axisIndex) const;
    void           Cleanup();

  protected:
    virtual void SetupStages() = 0; 
    void SetupStage(int stage, bool binary, float delta, float end = 0.0);
    int  GetMaxX() const { return _maxX; }

  private:
    SearchData &GetSearchData(UTL::SITE site) { return _searchData[site]; }
    int         GetPinIndex() const { return (_shmooData ? _shmooData->GetPinIndex() : -1); }
    bool        LastStage() const   { return (_curStage == _numStages - 1); }

    // use const operator to keep as scalar if possible
    const UTL::UnsignedS GetX(UTL::SITE site) const { return _x[site]; }
    const UTL::UnsignedS GetY(UTL::SITE site) const { return _y[site]; }
    const UTL::UnsignedS GetZ(UTL::SITE site) const { return _z[site]; }

    bool           NextBinary();
    bool           NextLinear();
    UTL::TM_RESULT GetTestResult(UTL::SITE site, int pin, SearchData &sdata);
    void           AddTransition(UTL::SITE site, int pin, SearchData &sdata);
    void           InitSearchData(bool begin = false);
    bool           SetupNextStage();
    bool           SetupNextX();
    void           UpdateGroup(unsigned x, UTL::SITE site);

    UTL::UnsignedM  _x;
    UTL::UnsignedM  _y;
    UTL::UnsignedM  _z;
    UTL::BoolM      _end;
    int             _maxX;
    int             _maxY;
    int             _maxZ;
    UTL::ShmooData *_shmooData;
    SearchDataMap   _searchData; // per site data

    bool            _serial;     // true if serial search
    bool            _first;      // true if first execution of a stage, used for binary
    int             _curStage;
    int             _numStages;  // 2 if binlin or linlin, 1 if binary or linear
    SearchStage     _stages[2];

    // to group sites at the same x for serial search algorithms
    std::map<unsigned, UTL::Sites> _groups;
    UTL::Sites                     _saveActiveSites;

  };

  //--------------------------------------------------------------------------
  ShmooAlgorithmSearch::ShmooAlgorithmSearch(const char *name, bool serial, int numStages)
          : UTL::ShmooAlgorithm(name),
            _end(true),
            _maxX(-1),
            _maxY(-1),
            _maxZ(-1),
            _shmooData(0),
            _serial(serial),
            _first(true),
            _curStage(0),
            _numStages(numStages)
  {
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmSearch::Setup(const UTL::Shmoo &shmoo, UTL::ShmooData &shmooData)
  {
    Cleanup();

    if (setup(shmoo, _maxX, _maxY, _maxZ, GetName())) {
      _shmooData = &shmooData;

      SetupStages(); // setup stages

      // add SearchData
      for (UTL::SiteIter itr = UTL::ActiveSites.Begin(); !itr.End(); ++itr)
        _searchData[*itr];
    }
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmSearch::Begin()
  {
    _x   = 0;
    _y   = 0;
    _z   = 0;
    _end = (_maxX < 0);

    InitSearchData(true);

    // skip the 1st stage of LinLin if delta is less than 1
    if (!LastStage() && !_stages[_curStage].binary && _stages[_curStage].delta < 1.0)
      ++_curStage;
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmSearch::Next()
  {
    // return if not all sites are done
    if (!(_stages[_curStage].binary ? NextBinary() : NextLinear()))
      return;

    // move to the next stage if exists
    if (SetupNextStage())
      return;

    if (_maxY >= 0 && _y < _maxY) {
      InitSearchData();
      ++_y;
      _x = 0;
    }
    else if (_maxZ >= 0 && _z < _maxZ) {
      InitSearchData();
      ++_z;
      _y = 0;
      _x = 0;
    }
    else {
      if (_serial) // restore active sites before setting _end
        UTL::RunTime.SetActiveSites(_saveActiveSites);

      _end = true;
    }
  }

  //--------------------------------------------------------------------------
  bool ShmooAlgorithmSearch::NextBinary()
  {
    int pin = GetPinIndex();

    if (_first) {
      _first = false;

      // save the first test result
      for (auto itr = UTL::ActiveSites.Begin(); !itr.End(); ++itr) {
        UTL::SITE   site  = *itr;
        SearchData &sdata = GetSearchData(site);
        sdata.firstRes = GetTestResult(site, pin, sdata);
        if (sdata.firstRes == UTL::TM_PASS)
          sdata.delta *= -1;

        sdata.floatX = _maxX; // set the next to the last point
      }
      _x = _maxX; // set the next to the last point
      return false;
    }

    for (auto itr = UTL::ActiveSites.Begin(); !itr.End(); ++itr) {
      UTL::SITE   site  = *itr;
      SearchData &sdata = GetSearchData(site);
      if (sdata.done) // search is done for the site
        continue;

      // get test result
      UTL::TM_RESULT res = GetTestResult(site, pin, sdata);

      if (res == sdata.firstRes) { // same result as the first
        if (!LastStage()) // update the last same result point
          sdata.lastX = sdata.floatX;

        // stop search for no transition if first & last have the same result
        if (GetX(site) == _maxX) {
          sdata.done = true;
          continue;
        }
      }

      // set the next point if search is not done, otherwise add a transition
      if (fabs(sdata.delta) > _stages[_curStage].end) { // search not done
        sdata.delta /= 2.0;
        if (res == UTL::TM_PASS) sdata.floatX -= sdata.delta;
        else                     sdata.floatX += sdata.delta;

        unsigned next = (unsigned)sdata.floatX;
        if (next != GetX(site)) { // can be same if stage1 and end is less than 1
          UpdateGroup(next, site); // add x and site to group
          continue;
        }
      }

      // search is done, add lastPass to ShmooData
      AddTransition(site, pin, sdata);
    }

    return SetupNextX(); // setup x for the next execution
  }

  //--------------------------------------------------------------------------
  bool ShmooAlgorithmSearch::NextLinear()
  {
    int pin  = GetPinIndex();

    for (auto itr = UTL::ActiveSites.Begin(); !itr.End(); ++itr) {
      UTL::SITE   site  = *itr;
      SearchData &sdata = GetSearchData(site);
      if (sdata.done)
        continue;

      // get test result
      UTL::TM_RESULT res = GetTestResult(site, pin, sdata);

      if (sdata.isFirst())            // save the test result if first point
        sdata.firstRes = res;
      else if (res != sdata.firstRes) // found transition, add lastPass to ShmooData
        AddTransition(site, pin, sdata);
      else {                          // same result as the first
        if (!LastStage()) // update the last same result point
          sdata.lastX = sdata.floatX;

        if (GetX(site) >= _maxX) // done without transition
          sdata.done = true;
      }

      if (sdata.done)
        continue;

      // increment x
      unsigned next;
      if (LastStage()) // delta is 1
        next = GetX(site) + 1;
      else {
        sdata.floatX += sdata.delta;
        next = (unsigned)sdata.floatX;
      }

      UpdateGroup(next, site); // add x and site to the group
    }

    return SetupNextX(); // setup x for the next execution
  }

  //--------------------------------------------------------------------------
  UTL::UnsignedM ShmooAlgorithmSearch::GetCoordinate(unsigned axisIndex) const
  {
    switch (axisIndex) {
      case 0: return _x;
      case 1: return _y;
      case 2: return _z;
    }
    return UTL::UTL_VOID;
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmSearch::Cleanup()
  {
    _shmooData = 0;
    _x         = 0;
    _y         = 0;
    _z         = 0;
    _maxX      = -1;
    _maxY      = -1;
    _maxZ      = -1;
    _end       = true;
    _searchData.clear();
    _first     = true;
    _curStage  = 0;
    _groups.clear();
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmSearch::SetupStage(int stage, bool isBinary, float deltaVal, float endVal)
  {
    _stages[stage].binary = isBinary;
    _stages[stage].delta  = deltaVal;
    _stages[stage].end    = endVal;
  }

  //--------------------------------------------------------------------------
  UTL::TM_RESULT ShmooAlgorithmSearch::GetTestResult(UTL::SITE site, int pin, SearchData &sdata)
  {
    if (_shmooData &&
        _shmooData->IsValueValid(0, site, GetX(site), GetY(site), GetZ(site), pin)) {
      UTL::TM_RESULT res = _shmooData->GetTestResultValue(0, site,
                                         GetX(site), GetY(site), GetZ(site), pin);

      if (res == UTL::TM_PASS) { // save as last pass
        sdata.lastPass = GetX(site);
        return res;
      }
    }

    // return fail if not pass
    return UTL::TM_FAIL;
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmSearch::AddTransition(UTL::SITE site, int pin, SearchData &sdata)
  {
    if (LastStage() && _shmooData)
      _shmooData->AddTransition(site, sdata.lastPass, GetY(site), GetZ(site), pin);

    sdata.hasTransition = true;
    sdata.done          = true;
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmSearch::InitSearchData(bool begin)
  {
    _curStage = 0;
    _first    = true;

    for (auto itr = _searchData.begin(); itr != _searchData.end(); ++itr)
      itr->second.Init(_stages[_curStage].delta);

    if (_serial) {
      if (begin) // save active sites
        _saveActiveSites = UTL::ActiveSites;
      else       // restore active site
        UTL::RunTime.SetActiveSites(_saveActiveSites);
    }
  }

  //--------------------------------------------------------------------------
  bool ShmooAlgorithmSearch::SetupNextStage()
  {
    if (LastStage()) // no more stages
      return false;

    ++_curStage; // increment stage
    _first = true;

    // if no transition found for all sites, don't move to the next stage
    bool hasTransition = false;
    for (auto itr = _searchData.begin(); itr != _searchData.end(); ++itr) {
      if (itr->second.hasTransition) {
        hasTransition = true;
        break;
      }
    }
    if (!hasTransition)
      return false;

    _groups.clear(); // clear groups

    for (auto itr = _searchData.begin(); itr != _searchData.end(); ++itr) {
      SearchData &sdata = itr->second;
      if (!sdata.hasTransition)
        continue;

      // set the starting x coord of the next stage using the lastX
      // backup seems like for marginal pass/fail
      unsigned x = 0;
      if (sdata.lastX > 3.0) // backup by 3 (or to zero)
        x = sdata.lastX - 3.0;

      UpdateGroup(x, itr->first); // add x and site to group

      // init SearchData
      sdata.Init(_stages[_curStage].delta, (float)x);
    }

    SetupNextX(); // setup x for the next execution
    return true;
  }

  //--------------------------------------------------------------------------
  void ShmooAlgorithmSearch::UpdateGroup(unsigned x, UTL::SITE site)
  {
    // search for the same x
    auto grp = _groups.find(x);

    if (grp == _groups.end()) // add a new group if not found
      _groups[x] = UTL::Sites(site);
    else                      // add the site to the group
      grp->second += site;
  }

  //--------------------------------------------------------------------------
  bool ShmooAlgorithmSearch::SetupNextX()
  {
    if (_groups.empty()) // done all groups
      return true;

    // get the first group
    auto grp = _groups.begin();

    if (_serial) { // set x and active sites using the first group
      UTL::RunTime.SetActiveSites(grp->second);
      _x = grp->first;
      _groups.erase(grp); // erase the first group
    }
    else { // non serial
      // set _x as scalar if all sites have same results so far
      if (_groups.size() == 1 && grp->second == UTL::ActiveSites)
        _x = grp->first;
      else // set per site value
        for ( ; grp != _groups.end(); ++grp) {
          for (auto itr = grp->second.Begin(); !itr.End(); ++itr)
            _x[*itr] = grp->first;
        }

      _groups.clear(); // remove all groups
    }

    return false;
  }


  //--------------------------------------------------------------------------
  // ShmooAlgorithmLinearSearch Class
  //--------------------------------------------------------------------------
  class ShmooAlgorithmLinearSearch : public ShmooAlgorithmSearch
  {
  public:
    ShmooAlgorithmLinearSearch(const char *name, bool serial)
              : ShmooAlgorithmSearch(name, serial, 1) {}
    ~ShmooAlgorithmLinearSearch() {}

    void SetupStages()
    {
      // step size is 1.0 to find the pass point at transition
      SetupStage(0, false, 1.0);
    }
  };

  //--------------------------------------------------------------------------
  // ShmooAlgorithmBinarySearch Class
  //--------------------------------------------------------------------------
  class ShmooAlgorithmBinarySearch : public ShmooAlgorithmSearch
  {
  public:
    ShmooAlgorithmBinarySearch(const char *name, bool serial)
              : ShmooAlgorithmSearch(name, serial, 1) {}
    ~ShmooAlgorithmBinarySearch() {}

    void SetupStages()
    {
      // initial delta is maxX and the end condition is till (delta / 2) is less than 1.0
      // to find the pass point at transition
      SetupStage(0, true, GetMaxX(), 1.0);
    }

  };

  //--------------------------------------------------------------------------
  // ShmooAlgorithmBinLinSearch Class
  //--------------------------------------------------------------------------
  class ShmooAlgorithmBinLinSearch : public ShmooAlgorithmSearch
  {
  public:
    ShmooAlgorithmBinLinSearch(const char *name, bool serial)
              : ShmooAlgorithmSearch(name, serial, 2) {}
    ~ShmooAlgorithmBinLinSearch() {}

    void SetupStages()
    {
      // do rough binary search using a larger end condition
      // (i.e. till (delta / 2) is less than (maxX / 20))
      // to find the last point having the same test result as the 1st point
      SetupStage(0, true, GetMaxX(), GetMaxX() / 20.0); // search to 5% in binary

      // then do linear search from (lastX - 3) to find the pass point at transition
      SetupStage(1, false, 1.0);
    }

  };

  //--------------------------------------------------------------------------
  // ShmooAlgorithmLinLinSearch Class
  //--------------------------------------------------------------------------
  class ShmooAlgorithmLinLinSearch : public ShmooAlgorithmSearch
  {
  public:
    ShmooAlgorithmLinLinSearch(const char *name, bool serial)
              : ShmooAlgorithmSearch(name, serial, 2) {}
    ~ShmooAlgorithmLinLinSearch() {}

    void SetupStages()
    {
      // do rough linear search using a larger step size (maxX / 20)
      // to find the last point having the same test result as the 1st point
      SetupStage(0, false, GetMaxX() / 20.0); // search at 5% delta

      // then do normal linear search from (lastX - 3) to find the pass point at transition
      SetupStage(1, false, 1.0);
    }
  };

  //--------------------------------------------------------------------------
  // register algorithms to the manager.
  // serial search algorithms group sites at the same next x point after each execution
  // to serialize execution for instruments which do not support hardware multi-site.
  ShmooAlgorithmScan         scanAlgorithm;
  ShmooAlgorithmLinearSearch linearAlgorithm(ShmooAlgorithmName::Linear, false);
  ShmooAlgorithmBinarySearch binaryAlgorithm(ShmooAlgorithmName::Binary, false);
  ShmooAlgorithmBinLinSearch binlinAlgorithm(ShmooAlgorithmName::BinLin, false);
  ShmooAlgorithmLinLinSearch linlinAlgorithm(ShmooAlgorithmName::LinLin, false);
  ShmooAlgorithmLinearSearch serialLinearAlgorithm(ShmooAlgorithmName::SerialLinear, true);
  ShmooAlgorithmBinarySearch serialBinaryAlgorithm(ShmooAlgorithmName::SerialBinary, true);
  ShmooAlgorithmBinLinSearch serialBinlinAlgorithm(ShmooAlgorithmName::SerialBinLin, true);
  ShmooAlgorithmLinLinSearch serialLinlinAlgorithm(ShmooAlgorithmName::SerialLinLin, true);
}
