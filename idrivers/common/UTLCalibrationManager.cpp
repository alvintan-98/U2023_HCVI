/*************************************************************************\
* (c) Copyright 2024-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
///////////////////////////////////////////////////////////////////////////////
//
// UTLCalibrationManager - Manages lists of Calibration Contexts
// Generic layer not dependent of properties is tested in vi/apps/unit_test/TestVi.
// Generic layer dependent on properties is tested in vi/vi100/unit_test/viVi100DmmEUT.
//
///////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "UTLCalibrationManager.h"
#include "testerbus/resource/ResourceCache.h"

using UTL_CALIBRATION_MANAGER = UTL::UTL_CALIBRATION_MANAGER;
using UTL_CALIBRATION = UTL::UTL_CALIBRATION;
using UTL_CALIBRATION_ROW = UTL::UTL_CALIBRATION_ROW;
using Resource = LTXC::Core::Resource;
using PinML = UTL::PinML;
using BoolS = UTL::BoolS;
using FloatS = UTL::FloatS;
using StringS1D = UTL::StringS1D;
using UnsignedS = UTL::UnsignedS;

// Pointers to instrument specific VI instance of Focus Calibration manager
UTL_CALIBRATION_MANAGER *UTL_CALIBRATION_MANAGER::InstanceVI(nullptr);

namespace {
  StringS const StandardCal("StandardCal");
}

//---------------------------------------------------------------------------------------------------------------------
// returns a pointer to the VI Calibration manager instance. Allocates on first invokation, returns pointer to existing instance after that
UTL_CALIBRATION_MANAGER *UTL_CALIBRATION_MANAGER::GetVIInstance()
{
  if (!InstanceVI)
    InstanceVI = new UTL_CALIBRATION_MANAGER();
  return InstanceVI;
}

//---------------------------------------------------------------------------------------------------------------------
UTL_CALIBRATION_MANAGER::UTL_CALIBRATION_MANAGER() :
  Calibrations(), ActiveCalibrationContext(StandardCal)
{
  Calibrations.reserve(4096);
}

UTL_CALIBRATION_MANAGER::~UTL_CALIBRATION_MANAGER()
{
  Calibrations.clear();
}

// adds a Calibration Context object to calibrations.
// caller validated for errors: !isStandardCal() && !find()
// UTL_CALIBRATION_MANAGER takes ownership of UTL_CALIBRATION ptr
void UTL_CALIBRATION_MANAGER::Add(CalibrationUptr Calibration)
{
  if (!Calibration) { // this is dead code if caller constructs CalibrationUptr correctly
    UTL_ReportError(UTL_ERR_INTERNAL, "Null Calibration pointer", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

	// add new Calibration Context if key name does not exist
  Calibrations.try_emplace(Calibration->GetName().operator char const *(), std::move(Calibration));
}

// erases a calibration object from the container and frees the object
// UTL_CALIBRATION_MANAGER owns UTL_CALIBRATION ptr
// caller must call pr UTL_CALIBRATION_DELETE_TASK first
// if calibration object to erase is the active object, set active object to StandardCal
void UTL_CALIBRATION_MANAGER::Erase(UTL_CALIBRATION *Calibration)
{
  if (!Calibration) { // this is dead code if caller uses UTL_CALIBRATION *Find()
    UTL_ReportError(UTL_ERR_INTERNAL, "Null Calibration pointer", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }

  StringS const &name(Calibration->GetName());
  for (SiteIter str(LoadedSites.Begin()); !str.End(); ++str) {
    StringSRef activeCalibrationContext(ActiveCalibrationContext[*str]);
    if (activeCalibrationContext == name)
      activeCalibrationContext = StandardCal;
  }
  Calibrations.erase(name.operator char const *());
}

// finds the given Calibration Context in the list of contexts. Returns nullptr if not successful.
// UTL_CALIBRATION_MANAGER owns UTL_CALIBRATION ptr
UTL_CALIBRATION *UTL_CALIBRATION_MANAGER::Find(char const *const CalibrationContext)
{
  if (!CalibrationContext) { // this is dead code if caller uses UTL_CALIBRATION *Find()
    UTL_ReportError(UTL_ERR_INTERNAL, "Null CalibrationContext pointer", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return nullptr;
  }

  CalibrationMap::iterator itr(Calibrations.find(CalibrationContext));
  return (itr == Calibrations.end()) ? nullptr : itr->second.get();
}

// gets names of all calibration objects stored in the container
StringS1D UTL_CALIBRATION_MANAGER::GetNames() const
{
  StringS1D nameS1D(Calibrations.size());
  int idx(-1);
  for (auto const &calibration : Calibrations)
    nameS1D[++idx] = calibration.second->GetName();
  return nameS1D;
}

// returns true if CalibrationContext name is reserved StandardCal name
bool UTL_CALIBRATION_MANAGER::IsStandardCal(StringS const &CalibrationContext) const
{
  return StandardCal == CalibrationContext;
}

// sets name of the currently active CalibrationContext (UTL_VOID means set to StandardCal)
void UTL_CALIBRATION_MANAGER::SetNameActive(StringS const &CalibrationContext)
{
  ActiveCalibrationContext = (UTL_VOID == CalibrationContext) ? StandardCal : CalibrationContext;
}

//---------------------------------------------------------------------------------------------------------------------
UTL_CALIBRATION::UTL_CALIBRATION(StringS const &CalibrationContext, PinM const &DMMPin) :
  Name(CalibrationContext), DmmPin(DMMPin), Pins(UTL_VOID), IsFullyWellDefined(false), NeedVerify(false),
  ResultRsrc(TM_PARAM_FAIL) // returned focus calibration result resources[{TM_PASS,TM_FAIL,TM_NOTEST}]
{
  // arguments must be pre-validated by caller so that error messages contains caller's information
  Rows.reserve(128);
}

UTL_CALIBRATION::~UTL_CALIBRATION()
{
  Rows.clear();
}

// adds a row to this Calibration Context, UTL_CALIBRATION takes ownership of UTL_CALIBRATION_ROW ptr
void UTL_CALIBRATION::AddRow(CalibrationRowUptr Row)
{
  // arguments must be pre-validated by caller so that error messages contains caller's information
  Row->SetIndex(GetRowCount());
  CalibrationRowUptr const &rowAdded(Rows.emplace_back(std::move(Row)));
  //std::lock_guard<std::recursive_mutex> lock(Mutex);
  Pins += rowAdded->GetPins(); // += does not add duplicates
}

// finalizes this Calibration Context to mark it as fully defined, call after passing validation
void UTL_CALIBRATION::Finalize()
{
  utl_IPinML ipins(UTL_GetInternalPinML(Pins));
  ipins.DisableInvalidPins(); // TODO is this needed? not if GetInternalTesterBusResourceId() always return valid rsrcs
  AllRsrc = ipins.GetInternalTesterBusResourceId();

  IsFullyWellDefined = false;
  NeedVerify = false;
  for (auto const &row : Rows)
    if (row->GetResource(UTL_CALIBRATION_STATUS_INVALID).any()) {
      // not all row resources are fully well-defined: do not update definedPins
      return;
    }
  IsFullyWellDefined = true; // mark as fully well-defined Calibration Context

  for (auto const &row : Rows)
    if (row->GetResource(UTL_CALIBRATION_STATUS_VERIFY).any()) {
      // row requires verify (set by physical idrivers at EndCalibration()
      NeedVerify = true;
      return;
    }
}

// returns the row at the specified index. It reports an error if the index is out of range
UTL_CALIBRATION_ROW &UTL_CALIBRATION::GetRow(int Index)
{
	// arguments must be pre-validated by caller so that error messages contains caller's information
  return *(Rows.at(Index));
}

// returns the row at the specified index (constant version). It reports an error if the index is out of range
UTL_CALIBRATION_ROW const &UTL_CALIBRATION::GetRow(int Index) const
{
	// arguments must be pre-validated by caller so that error messages contains caller's information
  return *(Rows.at(Index));
}

// clears the result status
// this is called by generic drivers prior to calling physical drivers that must return result.
void UTL_CALIBRATION::ClearResult()
{
    ResultRsrc[TM_PASS  ] = LTXC::Core::ResourceCache(AllRsrc); // default result to all resource pass
    ResultRsrc[TM_FAIL  ].clear();
    ResultRsrc[TM_NOTEST].clear();
}

// sets the status for a resource group
// This is called by physical drivers to indicate that the CalibrationRow is fully well-defined for the specified resources.
void UTL_CALIBRATION::SetResult(Resource const &Rsrc, TM_RESULT Result)
{
  LTXC::Core::ResourceCache calRsrc(Rsrc);
  calRsrc &= AllRsrc; // filter to all resources of the row
  switch (Result) {
  case TM_PASS: {
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    ResultRsrc[TM_FAIL  ] -= calRsrc;
    ResultRsrc[TM_NOTEST] -= calRsrc;
    ResultRsrc[Result   ] += calRsrc;
    break;
  }
  case TM_FAIL: {
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    ResultRsrc[TM_PASS  ] -= calRsrc;
    ResultRsrc[TM_NOTEST] -= calRsrc;
    ResultRsrc[Result   ] += calRsrc;
    break;
  }
  case TM_NOTEST: {
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    ResultRsrc[TM_PASS] -= calRsrc;
    ResultRsrc[TM_FAIL] -= calRsrc;
    ResultRsrc[Result ] += calRsrc;
    break;
  }
  default:
    break;
  };
}

// returns true if Result matches the results for all resources
bool UTL_CALIBRATION::IsResultAllEqual(TM_RESULT Result) const
{
  std::lock_guard<std::recursive_mutex> lock(Mutex);
  return LTXC::Core::ResourceCache(ResultRsrc[Result]) == LTXC::Core::ResourceCache(AllRsrc);
}

// returns the resources for a status
Resource const &UTL_CALIBRATION::GetResource(TM_RESULT Result) const
{
  std::lock_guard<std::recursive_mutex> lock(Mutex);
  return (Result >= ResultRsrc.size()) ? AllRsrc : ResultRsrc[Result]; // hack to return AllRsrc
}

//---------------------------------------------------------------------------------------------------------------------
UTL_CALIBRATION_ROW::UTL_CALIBRATION_ROW(PinML const &Pins, PinML const &RefPins,
                                         UTL_CALIBRATION_MODE Mode, FloatS const &ValueMin, FloatS const &ValueMax,
                                         BoolS const &TrigOnLotChange, FloatS const &TrigOnThermalDrift,
                                         UnsignedS const &TrigOnExpirationDuration, FloatS const &TrigOnDeviation,
                                         UnsignedS const &TrigOnCallCount) :
  Pins(Pins), RefPins(RefPins), Mode(Mode), ValueMin(ValueMin), ValueMax(ValueMax),
  TriggerOnLotChange(TrigOnLotChange), TriggerOnThermalDrift(TrigOnThermalDrift),
  TriggerOnExpirationDuration(TrigOnExpirationDuration), TriggerOnDeviation(TrigOnDeviation),
  TriggerOnCallCount(TrigOnCallCount),
  Index(-1), StatusRsrc(UTL_CALIBRATION_STATUS_NUM)
{
  utl_IPinML ipins(UTL_GetInternalPinML(Pins));
  ipins.DisableInvalidPins(); // TODO is this needed? not if GetInternalTesterBusResourceId() always return valid rsrcs
  AllRsrc = ipins.GetInternalTesterBusResourceId();
  StatusRsrc[UTL_CALIBRATION_STATUS_INVALID] = AllRsrc;
}

UTL_CALIBRATION_ROW::~UTL_CALIBRATION_ROW()
{
}

// sets the status for a resource group
// This is called by physical drivers to indicate that the CalibrationRow is fully well-defined for the specified resources.
void UTL_CALIBRATION_ROW::SetStatus(Resource const &Rsrc, UTL_CALIBRATION_STATUS Status)
{
  LTXC::Core::ResourceCache rowRsrc(Rsrc);
  rowRsrc &= AllRsrc; // filter to all resources of the row
  switch (Status) {
  case UTL_CALIBRATION_STATUS_DEFINED: {
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    StatusRsrc[UTL_CALIBRATION_STATUS_INVALID] -= rowRsrc;
    StatusRsrc[Status] += rowRsrc;
    break;
  }
  case UTL_CALIBRATION_STATUS_INVALID: {
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    StatusRsrc[UTL_CALIBRATION_STATUS_DEFINED] -= rowRsrc;
    StatusRsrc[Status] += rowRsrc;
    break;
  }
  case UTL_CALIBRATION_STATUS_VERIFY: {
    std::lock_guard<std::recursive_mutex> lock(Mutex);
    StatusRsrc[Status] += rowRsrc;
    break;
  }
  default:
    break;
  };
}

// returns the resources for a status
Resource const &UTL_CALIBRATION_ROW::GetResource(UTL_CALIBRATION_STATUS Status) const
{
  std::lock_guard<std::recursive_mutex> lock(Mutex);
  return StatusRsrc[Status];
}

namespace UTL {
  std::ostream &operator<<(std::ostream &stm, UTL_CALIBRATION_MANAGER const &self) {
    stm << "CalMgr{activeCalContext," << self.GetNameActive() << ", calibrations[" << self.Calibrations.size() << "],\n";
    int idx(-1);
    for (auto const &calibration : self.Calibrations)
      stm << " [" << (++idx) << "]," << *(calibration.second);
    return stm << "\n}";
  }

  std::ostream &operator<<(std::ostream &stm, UTL_CALIBRATION const &self) {
    stm << "Cal{name," << self.Name << ", dmmPin," << self.DmmPin << ", Pins," << self.Pins << ", isFullyWellDefined," << self.IsFullyWellDefined << ", NeedVerify," << self.NeedVerify
        << ",\n  AllRsrc," << self.AllRsrc
        << ",\n  ResultRsrc[TM_PASS]," << self.ResultRsrc[TM_PASS] << ",\n  ResultRsrc[TM_FAIL]," << self.ResultRsrc[TM_FAIL] << ",\n  ResultRsrc[TM_NOTEST]," << self.ResultRsrc[TM_NOTEST]
        << ",\n  rows[" << self.Rows.size() << "],";
    int idx(-1);
    for (auto const &row : self.Rows)
      stm << "\n    [" << (++idx) << "]," << (*row);
    return stm << "\n }";
  }

  std::ostream &operator<<(std::ostream &stm, UTL_CALIBRATION_ROW const &self) {
    stm << "CalRow{index," << self.Index << ", mode," << self.Mode
        << ", pins," << self.Pins << ", refPins," << self.RefPins
        << ", valMin," << self.ValueMin << ", valMax," << self.ValueMax
        << ",\n               trLot," << self.TriggerOnLotChange << ", trThe," << self.TriggerOnThermalDrift
        << ", trExp," << self.TriggerOnExpirationDuration << ", trDev," << self.TriggerOnDeviation
        << ", trCnt," << self.TriggerOnCallCount
        << ",\n               allRsrc," << self.AllRsrc
        << ", statRsrc[INVALID]," << self.StatusRsrc[UTL_CALIBRATION_STATUS_INVALID]
        << ", statRsrc[DEFINED]," << self.StatusRsrc[UTL_CALIBRATION_STATUS_DEFINED]
        << ", statRsrc[VERIFY]," << self.StatusRsrc[UTL_CALIBRATION_STATUS_VERIFY];
    return stm << '}';
  }

  std::ostream &operator<<(std::ostream &stm, UTL_CALIBRATION_MODE const &self) {
    switch (self) {
    case UTL_CALIBRATION_MODE_FV : stm << "FV"; break;
    case UTL_CALIBRATION_MODE_MV : stm << "MV"; break;
    case UTL_CALIBRATION_MODE_MVD: stm << "MVD"; break;
    default: stm << "CALIBRATION_MODE_INVALID"; break; // should never reach here
    };
    return stm;
  }
}
