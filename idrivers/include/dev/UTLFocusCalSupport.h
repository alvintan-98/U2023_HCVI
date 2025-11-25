#pragma once

/*************************************************************************\
* (c) Copyright 2019, Cohu Corporation                                    *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu Inc.  Unless otherwise agreed to in     *
*   writing by Cohu Inc. you have no license to use or exploit this       *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu Inc.               *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/** @file 
    @brief Definitions shared between generic and physical drivers related to user defined calibration (fixture cal and timing cal). */

#include "dev/UTLProperty.h"

/** A structure used by the DIGITAL_PR_CAL_FIXTURE & UTL_SERDES_PR_CAL_FIXTURE properties. */
struct UTL_CalibrateFixtureStruct : public UTL_GENERIC_STRUCT {

	/** Default constructor. */
    UTL_CalibrateFixtureStruct() :
				Values(UTL::UTL_VOID),
				PinStats(UTL::UTL_VOID)	{ }

    /** Constructor for initializing the data members. The PinStates is set to true. */
    UTL_CalibrateFixtureStruct(const UTL::PinML &pins, double init_value = UTL::UTL_VOID_VALUE) :
				Values(pins.GetNumPins(), init_value),
				PinStats(pins.GetNumPins(), true)	{ }

    /** Fixture calibration data. */
    UTL::FloatM1D Values;
    /** Fixture calibration pins states. */
    UTL::BoolM1D PinStats;
};

// Fixture calibration is done is stages. This enum describes the stages that are
// available to the drivers. For example a driver could require the following stages
// to do the fixture calibration ( FixtureCalRemoveDUT, FixtureCalExecuteTDR, 
// FixtureCalLoadToHW, FixtureCalCheckErrors, FixtureCalReplaceDUT) The driver will
// specify their requirements by passing std::vector<fixutureCalRequirements> when
// the FIXTURE_CAL_REQUIREMENTS task is called.

enum fixutureCalRequirements {
    
    FixtureCalNoTask,
    FixtureCalRemoveDUT,        // Prompt the user to remove the DUT
    FixtureCalPreTDR,           // Execute code before doing the TDR measurement
    FixtureCalExecuteTDR,       // Execute the TDR measurement
    FixtureCalPostTDR,          // Execute code after the TDR measurement is complete
    FixtureCalLoadToHW,         // Load the calibration values to the hardware
    FixtureCalCheckErrors,      // Check for calibration errors (pins which have not be calibrated)
    FixtureCalReplaceDUT,       // Prompt the user to relplace the DUT
    FixtureCalPreTDRNoLB,       // Execute code before doing the TDR without the loadboard
    FixtureCalRemoveLB,         // Prompt the user to remove the loadboard
    FixtureCalExecuteTDRNoLB,   // Execute TDR measurements without the loadboard 
    FixtureCalReplaceLB,        // Prompt the user to put the loadboard back on
    FixtureCalPostTDRNoLB       // Execute code after the loadboard has been put back on
};

enum PHASED_FIXTURE_CAL_TASKS  {
    FIXTURE_CAL_REQUIREMENTS,
    FIXTURE_CAL_PRE_TDR_NOLB,
    FIXTURE_CAL_TDR_NOLB,
    FIXTURE_CAL_POST_TDR_NOLB,
    FIXTURE_CAL_PRE_TDR,
    FIXTURE_CAL_TDR,
    FIXTURE_CAL_POST_TDR,
    FIXTURE_CAL_LOAD_HW,
};

// A structure used by the DIGITAL_PR_PHASED_FIXTURE_CAL & UTL_SERDES_PR_PHASED_FIXTURE_CAL properties. 
struct UTL_PhasedFixtureCalStruct : public UTL_GENERIC_STRUCT {

    // Phased Fixture calibration data.
    PHASED_FIXTURE_CAL_TASKS Task;
    std::map<std::string, std::vector<fixutureCalRequirements>> RequiredPhases;
    UTL::FloatM1D& Values;      // calibration values
    UTL::BoolM1D& PinStats;     // Fixture calibration pins states.

    // FIXTURE_CAL_REQUIREMENTS task
    // FIXTURE_CAL_PRE_TDR task
    // FIXTURE_CAL_POST_TDR task
    // FIXTURE_CAL_PRE_TDR_NOLB
    // FIXTURE_CAL_TDR_NOLB
    UTL_PhasedFixtureCalStruct(PHASED_FIXTURE_CAL_TASKS task) :
    Task(task), RequiredPhases(), Values(UTL::UTL_VOID),	PinStats(UTL::UTL_VOID)	{ }

    
    // FIXTURE_CAL_TDR task
    // FIXTURE_CAL_POST_TDR_NOLB
    // FIXTURE_CAL_LOAD_HW
    // FIXTURE_CAL_LOAD_HW
    UTL_PhasedFixtureCalStruct(PHASED_FIXTURE_CAL_TASKS task, UTL::FloatM1D& values, UTL::BoolM1D& pinStats) :
    Task(task), RequiredPhases(), Values(values), PinStats(pinStats)	{ }
    
};






/** A structure used by the DIGITAL_PR_CAL_TIMING property. */
struct UTL_CalibrateTimingStruct : public UTL_GENERIC_STRUCT {

	/** Constructor for initializing the data members. The Res is set to TM_PASS. */
    UTL_CalibrateTimingStruct(const UTL::PinML &pins, unsigned int cal_object_id, bool load_from_file, const UTL::StringS &file_name) : 
				CalObjID(cal_object_id), 
				LoadFromFile(load_from_file), 
				Res(pins.GetNumPins(), UTL::TM_PASS),
                                FileName(file_name) { }

    /** Timing calibration object ID. */
    unsigned int CalObjID;
    /** Flag to load from file. */
    bool LoadFromFile;
    /** Timing calibration result. */
    UTL::TMResultM1D Res;
    /** Timing calibration file name. */
    const UTL::StringS &FileName;
};

/** A structure used by the DIGITAL_PR_CALFILE_STATUS and UTL_SERDES_PR_CALFILE_STATUS properties. */
struct UTL_CalFileStatusStruct : public UTL_GENERIC_STRUCT {

	/** Constructor for initializing the data members. */
    UTL_CalFileStatusStruct(const UTL::StringS &file_name, bool fixture_cal, bool result) : 
                                FileName(file_name),
				FixtureCal(fixture_cal),
				Result(result) { }

    /** Calibration file name. */
    const UTL::StringS &FileName;
    /** Flag to determine fixture or timing calibration. */
    bool FixtureCal;
    /** Calibration result. */
    bool Result;
};
