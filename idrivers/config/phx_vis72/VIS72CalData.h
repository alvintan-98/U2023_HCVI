/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#pragma once
// The classes declared here provide access to the calibration data
// for one SampleBoard instance through the Unison XML infrastructure
//
#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC
{
    namespace PHX_VIS72
    {
        class VIS72CalData : public LTXC::Core::InstrCal
        {
        public:
            // Singleton Accessor for global access.
            //  Issues exception if instrument is not proper parent type.
            //  In this example this is: SampleCPI_Instrument.h::SampleCPI
            static VIS72CalData &reference(const LTXC::Core::InstrumentInfo&,
                                                int calMode = LTXC::Core::InstrCal::PREVIOUS_CALMODE, 
                                                bool force_reload = false);

            // The value this returns needs to change with the revision of the structure.
            //  The XML nature of the data (eeprom and file) should isolate issues transparently
            //   however if revision mapping is needed at "load" time, the developer can create a
            //   Core::CalData::RevHandler for the associated cal element to provide translation.
            double getCalDataRevision() const;

            //-----------------------------------------------------------------------------
            // Our data is in direct access public elements / structures.
            //  This allows runtime / diag / cal program direct access by name.
            //  The InstrCal objects provide controlled access to maintain data integrity.

            // PerPin calibration structure
            struct VIS72_CAL_BRD : public LTXC::Core::InstrCal::Branch {
                VIS72_CAL_BRD(LTXC::Core::InstrCal::Characterizer::List&);

                LTXC::Core::InstrCal::DArray dmm_used;  // store which DMM was used during cal
                LTXC::Core::InstrCal::DArray resistors; // Resistors

                unsigned int getDayLimit() { return 99; } // PPmu cal needs re-run every 90 days (9 day leaway).
            };
            
            struct VIS72_CAL_DPS : public LTXC::Core::InstrCal::Branch {
                VIS72_CAL_DPS(LTXC::Core::InstrCal::Characterizer::List&);

                LTXC::Core::InstrCal::DArray vForce;    // ForceV:   perPin / CoeffTable
                LTXC::Core::InstrCal::DArray iClamp;    // IClamp low/high: per Irange / perPin / CoeffTable
                LTXC::Core::InstrCal::DArray vComp;     // Comparators: per Vrange / perPin / CoeffTable
                LTXC::Core::InstrCal::DArray iComp;     // Comparators: per Irange / perPin / CoeffTable
                LTXC::Core::InstrCal::DArray vMeas;     // MeasureV: per Vrange / perPin / CoeffTable. Software cal
                LTXC::Core::InstrCal::DArray iMeas;     // MeasureI: per Irange / perPin / CoeffTable. Software cal

                unsigned int getDayLimit() { return 99; } // PPmu cal needs re-run every 90 days (9 day leaway).
            };
            
            struct VIS72_CAL_PCL : public LTXC::Core::InstrCal::Branch {
                VIS72_CAL_PCL(LTXC::Core::InstrCal::Characterizer::List&);

                LTXC::Core::InstrCal::DArray iForce;    // Sink current: perPin / CoeffTable
                LTXC::Core::InstrCal::DArray vOpen;     // Open Voltage calibration: perPin / CoeffTable
                LTXC::Core::InstrCal::DArray vProtect;  // Voltage protection: perPin / CoeffTable
                LTXC::Core::InstrCal::DArray iMeas;    // MeasureI: per Irange / perPin / CoeffTable. Software cal

                unsigned int getDayLimit() { return 99; } // PPmu cal needs re-run every 90 days (9 day leaway).
            };
            
            struct VIS72_CAL_PVM : public LTXC::Core::InstrCal::Branch {
                VIS72_CAL_PVM(LTXC::Core::InstrCal::Characterizer::List&);

                LTXC::Core::InstrCal::DArray vMeas;    // MeasureV: per Vrange / perPin / CoeffTable. Software cal

                unsigned int getDayLimit() { return 99; } // PPmu cal needs re-run every 90 days (9 day leaway).
            };

            VIS72_CAL_BRD vis72_cal_brd; // VIS72 Cal board
            VIS72_CAL_DPS vis72_cal_dps; // VIS72 Cal DPS
            VIS72_CAL_PCL vis72_cal_pcl; // VIS72 Cal PCL
            VIS72_CAL_PVM vis72_cal_pvm; // VIS72 Cal PVM

            // each bit of useDefaults defines whether runtime should use the default cal values or the calibrated cal values (unset).
            // used for diags only
            // enum defines each bit (starting at 0)
            enum {DPS_MV=0, DPS_MI, PVM_MV, PCL_MI};
            Cosmos::BitMask useDefaults;

        private:
            VIS72CalData(const Core::InstrumentInfo&);
            ~VIS72CalData();

            // Disallow copies of any kind.
            VIS72CalData(const VIS72CalData&);
            VIS72CalData &operator=(const VIS72CalData&);
        };
    }
}
