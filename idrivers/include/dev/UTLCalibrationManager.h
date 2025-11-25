#pragma once
/*************************************************************************\
* (c) Copyright 2024-2024, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Focus Calibration classes and manager 
    @ingroup Drivers */

#include "dev/PinSupport.h"
#include "testerbus/resource/Resource.h"
#include <memory>
#include <mutex>
#include <unordered_map>

namespace UTL {

//! Focus Calibration row mode
enum UTL_CALIBRATION_MODE {
  UTL_CALIBRATION_MODE_FV,  /**< Focus Calibration of single-ended DC force voltage mode */
  UTL_CALIBRATION_MODE_MV,  /**< Focus Calibration of single-ended DC measure voltage mode */
  UTL_CALIBRATION_MODE_MVD, /**< Focus Calibration of differential DC measure voltage mode */
};
std::ostream &operator<<(std::ostream &stm, UTL_CALIBRATION_MODE const &self);

//! Focus Calibration status
enum UTL_CALIBRATION_STATUS {
  UTL_CALIBRATION_STATUS_INVALID, //!< Unknown calibration status
  UTL_CALIBRATION_STATUS_DEFINED, //!< The calibration has fully been defined and pass validation at EndCalibration()
  UTL_CALIBRATION_STATUS_VERIFY,  //!< flag resources needing verification, filled in at EndCalibration()
// @cond INTERNAL
  UTL_CALIBRATION_STATUS_NUM
// @endcond
};

/** It implements common behaviors of Calibration Contexts that are not instrument-specific. 
    UTL_CALIBRATION_ROW is defined for a list of pins. */
class UTL_CALIBRATION_ROW
{
  friend std::ostream &operator<<(std::ostream &stm, UTL_CALIBRATION_ROW const &self);

public: // all parameters are const thus safe for public access
  //! constructor - saves row
  UTL_CALIBRATION_ROW(PinML const &Pins, PinML const &Refpins,
                      UTL_CALIBRATION_MODE Mode, FloatS const &ValueMin, FloatS const &ValueMax,
                      BoolS const &TrigOnLotChange, FloatS const &TrigOnThermalDrift,
                      UnsignedS const &TrigOnExpirationDuration, FloatS const &TrigOnDeviation,
                      UnsignedS const &TrigOnCallCount);
  virtual ~UTL_CALIBRATION_ROW(); //!< destructor

  //! returns the pins to focus calibrate
  PinML const &GetPins() const { return Pins; }
  //! returns the reference pins of differential pins to focus calibrate
  PinML const &GetRefPins() const { return RefPins; }
  //! returns the Focus Calibration mode
  UTL_CALIBRATION_MODE const &GetMode() const { return Mode; }
  //! returns the minumun limit of the value to focus calibrate
  FloatS const &GetValueMin() const { return ValueMin; }
  //! returns the maximun limit of the value to focus calibrate
  FloatS const &GetValueMax() const { return ValueMax; }
  //! returns the trigger Focus Calibration on lot number change
  BoolS const &GetTriggerOnLotChange() const { return TriggerOnLotChange; }
  //! returns the trigger Focus Calibration on thermal drift
  FloatS const &GetTriggerOnThermalDrift() const { return TriggerOnThermalDrift; }
  //! returns the trigger Focus Calibration on expiration duration
  UnsignedS const &GetTriggerOnExpirationDuration() const { return TriggerOnExpirationDuration; }
  //! returns the trigger Focus Calibration on value deviation
  FloatS const &GetTriggerOnDeviation() const { return TriggerOnDeviation; }
  //! returns the trigger Focus Calibration on the number of call to the SetActiveCalibration() API
  UnsignedS const &GetTriggerOnCallCount() const { return TriggerOnCallCount; }

  //! sets the status for a resource group
  //! This is called by physical drivers to indicate that the CalibrationRow is fully well-defined for the specified resources.
  void SetStatus(LTXC::Core::Resource const &Rsrc, UTL_CALIBRATION_STATUS Status);

  //! returns the resources for a status
  LTXC::Core::Resource const &GetResource(UTL_CALIBRATION_STATUS Status) const;

// @cond INTERNAL
  void SetIndex(int index) { Index = index; } //!< sets the index
  int const &GetIndex() const { return Index; } //!< returns the index
// @endcond

protected:
// @cond INTERNAL
  mutable std::recursive_mutex Mutex;
// @endcond

private:
  PinML                const Pins;                        //!< Pins to focus calibrate
  PinML                const RefPins;                     //!< Reference Pins of differential pins to focus calibrate
  UTL_CALIBRATION_MODE const Mode;                        //!< Focus Calibration Mode
  FloatS               const ValueMin;                    //!< Minumun limit of the value to focus Calibrate
  FloatS               const ValueMax;                    //!< Maximun limit of the value to focus Calibrate
  BoolS                const TriggerOnLotChange;          //!< Trigger Focus Calibration on Lot number change
  FloatS               const TriggerOnThermalDrift;       //!< Trigger Focus Calibration on Thermal Drift
  UnsignedS            const TriggerOnExpirationDuration; //!< Trigger Focus Calibration on Expiration Duration
  FloatS               const TriggerOnDeviation;          //!< Trigger Focus Calibration on value deviation
  UnsignedS            const TriggerOnCallCount;          //!< Trigger Focus Calibration on the number of call to the SetActiveCalibration API

// @cond INTERNAL
  int Index; // row index as stored in UTL_CALIBRATION
  LTXC::Core::Resource AllRsrc; // tb rsrc equivalent of pins
  std::vector<LTXC::Core::Resource> StatusRsrc; // tb rsrcs by status
// @endcond
};
using CalibrationRowUptr = std::unique_ptr<UTL_CALIBRATION_ROW>;

//! Base class representing Calibration Contexts composed of an array of UTL_CALIBRATION_ROW.
/** It implements common behaviors of Calibration Contexts that are not instrument-specific. 
    UTL_CALIBRATION is defined as pinless.
    It can have multisite parameters, but not per pin values. The latter is calling for multiple Calibration Contexts by concept.
*/
class UTL_CALIBRATION
{
  friend class UTL_CALIBRATION_MANAGER;
  friend std::ostream &operator<<(std::ostream &stm, UTL_CALIBRATION const &self);

public:

  UTL_CALIBRATION(StringS const &CalibrationContext, PinM const &DMMPin);
  virtual ~UTL_CALIBRATION();

  //! adds a row to this Calibration Context, UTL_CALIBRATION takes ownership of UTL_CALIBRATION_ROW ptr
  void AddRow(CalibrationRowUptr Row);

  //! finalize this Calibration Context to mark it as fully defined, call after passing validation
  void Finalize();

  StringS const &GetName() const { return Name; } //! returns the Calibration Context name
  PinM const &GetDmmPin() const { return DmmPin; } //!< returns the system DMM Pin

  //! returns the row at the specified index. It reports an error if the index is out of range
  UTL_CALIBRATION_ROW &GetRow(int Index);
  UTL_CALIBRATION_ROW const &GetRow(int Index) const;

  //! returns the number of rows in the calibration Context
  int GetRowCount() const { return Rows.size(); }

  //! returns the list of pins of all added rows
  PinML const &GetPins() const {
    //std::lock_guard<std::recursive_mutex> lock(Mutex);
    return Pins;
  }

  //! returns the fully well-defined status
  bool IsWellDefined() const {
    //std::lock_guard<std::recursive_mutex> lock(Mutex);
    return IsFullyWellDefined;
  }

  //! returns true if any pins of any row require verify
  bool IsNeedVerify() const {
    //std::lock_guard<std::recursive_mutex> lock(Mutex);
    return NeedVerify;
  }

  //! clears the result status
  //! This is called by generic drivers prior to calling physical drivers that must return result.
  void ClearResult();

  //! sets the result status for a resource group
  //! This is called by physical drivers to indicate that the pass/fail result for the specified resources.
  void SetResult(LTXC::Core::Resource const &Rsrc, TM_RESULT Result);

  //! returns true if Result matches the results for all resources
  bool IsResultAllEqual(TM_RESULT Result) const;

  //! returns the resources for a status
  LTXC::Core::Resource const &GetResource(TM_RESULT Result) const;

protected:
// @cond INTERNAL
  mutable std::recursive_mutex Mutex;
// @endcond

private:
  StringS const Name; //!< Calibration Context name
  PinM const DmmPin; //!< System DMM Pin

// @cond INTERNAL
  // CalibrationRowUptr to allow for specialization, also vector<Uptr> minimizes reallocation memory size
  std::vector<CalibrationRowUptr> Rows;
  PinML Pins; // pins of all added rows
  bool IsFullyWellDefined; // true if fully validated and well-defined, set in finalize()
  bool NeedVerify; // true if any pins of any row require verify, set in finalize()
  LTXC::Core::Resource AllRsrc; // tb rsrc equivalent of pins
  std::vector<LTXC::Core::Resource> ResultRsrc; //!< returned focus calibration result resources[{TM_PASS,TM_FAIL,TM_NOTEST}]
// @endcond
};
using CalibrationUptr = std::unique_ptr<UTL_CALIBRATION>;

/** Focus Calibration manager class
    At this time, there is a single instance (VI). */
class UTL_CALIBRATION_MANAGER {
  friend std::ostream &operator<<(std::ostream &stm, UTL_CALIBRATION_MANAGER const &self);

public:
  static UTL_CALIBRATION_MANAGER *GetVIInstance(); //!< returns the VI instance of the Focus Calibration manager

  UTL_CALIBRATION_MANAGER();//<! Constructor
  virtual ~UTL_CALIBRATION_MANAGER(); //!< destructor - erases all Calibration Contexts

  //! adds a Calibration Context object to the container, UTL_CALIBRATION_MANAGER takes ownership of UTL_CALIBRATION ptr
  void Add(CalibrationUptr Calibration);

  //! erases a calibration object from the container and frees the object, UTL_CALIBRATION_MANAGER owns UTL_CALIBRATION ptr
  void Erase(UTL_CALIBRATION *Calibration);

  //! finds the given Calibration Context in the list of contexts. Returns nullptr if not successful, UTL_CALIBRATION_MANAGER owns UTL_CALIBRATION ptr
  UTL_CALIBRATION *Find(char const *const CalibrationContext);
  // simplification: No need to provide const version as callers are static API functions (thus non const)

  //! returns names of all calibration objects stored in the container
  StringS1D GetNames() const;

  //! returns true if CalibrationContext name is the reserved "StandardCal" name
  bool IsStandardCal(StringS const &CalibrationContext) const;

  //! sets name of the currently active CalibrationContext (UTL_VOID means set to StandardCal)
  void SetNameActive(StringS const &CalibrationContext = UTL_VOID);
  //! gets name of the currently active CalibrationContext
  StringM const GetNameActive() const { return ActiveCalibrationContext; }

  //! returns the systemwide ownership mutex to control the share system connection and DMM
  std::recursive_mutex &GetSystemDmmMutex() const { return SystemDmmMutex; }

private:
  //! Static instance of the Focus Calibration manager for the VI instrument
  static UTL_CALIBRATION_MANAGER *InstanceVI;

  using CalibrationMap = std::unordered_map<std::string, CalibrationUptr>;
  CalibrationMap Calibrations; //!< CalibrationContext storage: [name]=UTL_CALIBRATION ptr
  StringM ActiveCalibrationContext; //!< name of the currently active CalibrationContext
  mutable std::recursive_mutex SystemDmmMutex; //!< mutex for system connection and dmm control shared across the whole system
};
} // namespace UTL
