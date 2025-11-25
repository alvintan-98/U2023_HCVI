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
    @brief Definitions shared between generic and physical drivers related to user focus calibration. 
    @ingroup Drivers */

#include "dev/UTLProperty.h"

namespace UTL {
  class UTL_CALIBRATION; // fwd decl

/// Task list for the pin-aware UTL_CALIBRATION_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_CALIBRATION_TASK_ENUM
{
  UTL_CALIBRATION_DEFINE_TASK,    //!< task to fully define CalibrationContext
  UTL_CALIBRATION_CALIBRATE_TASK, //!< task to perform calibration if needed
  UTL_CALIBRATION_VERIFY_TASK,    //!< task to verify the calibration
  UTL_CALIBRATION_REVERT_TASK,    //!< task to revert back to active CalibrationContext
// @cond INTERNAL
  UTL_CALIBRATION_TASK_NUM
// @endcond
};

/// A structure template for passing to the pin-aware XXX_PR_CALIBRATION property
template <typename CalibrationTypeS>
struct UTL_CALIBRATION_STRUCT : public UTL_GENERIC_STRUCT
{
  UTL_CALIBRATION_TASK_ENUM Task; //!< task to execute
  UTL_CALIBRATION *const Calibration; //!< pointer to CalibrationContext
  CalibrationTypeS const CalType; //!< calType to execute

  /// Constructor for UTL_CALIBRATION_STRUCT
  UTL_CALIBRATION_STRUCT(UTL_CALIBRATION_TASK_ENUM Task, UTL_CALIBRATION *Calibration, CalibrationTypeS const &CalType = UTL_VOID) :
    Task(Task), Calibration(Calibration), CalType(CalType) {
  }
};

/// Task list for the pinless UTL_CALIBRATION_NO_PIN_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_CALIBRATION_NO_PIN_TASK_ENUM
{
  UTL_CALIBRATION_DELETE_TASK,       //!< task to delete a CalibrationContext
  UTL_CALIBRATION_APPLY_TASK,        //!< task to apply calfactors of the user CalibrationContext
  UTL_CALIBRATION_STANDARD_CAL_TASK, //!< task to apply calfactors of the StandardCal
// @cond INTERNAL
  UTL_CALIBRATION_NO_PIN_TASK_NUM
// @endcond
};

/// A structure template for passing to the XXX_PR_CALIBRATION_NO_PIN property
struct UTL_CALIBRATION_NO_PIN_STRUCT : public UTL_GENERIC_STRUCT
{
  UTL_CALIBRATION_NO_PIN_TASK_ENUM const Task; //!< task to execute
  UTL_CALIBRATION *const Calibration; //!< pointer to CalibrationContext

  /// Constructor for UTL_CALIBRATION_NO_PIN_STRUCT
  UTL_CALIBRATION_NO_PIN_STRUCT(UTL_CALIBRATION_NO_PIN_TASK_ENUM Task, UTL_CALIBRATION *Calibration) :
    Task(Task), Calibration(Calibration) {
  }
};
}
