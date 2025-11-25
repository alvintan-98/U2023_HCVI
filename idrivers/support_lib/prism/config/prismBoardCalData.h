#pragma once
/****************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/

// The classes declared here provide access to the calibration data
// for one PRISM board through the Unison XML infrastructure

#include "config/phx_prism/PRISMGlobals.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"

namespace LTXC {
    namespace PHX_PRISM {

        class PRISMBoardCalData : public Core::InstrCal
        {
        public:
            // singleton
            static PRISMBoardCalData &reference(Core::InstrumentInfo const &info, int calMode = Core::InstrCal::PREVIOUS_CALMODE, bool isForceReload = false);

            // The value this returns needs to change with the revision of the structure.
            // The XML nature of the data (eeprom and file) should isolate issues transparently
            //  however if revision mapping is needed at "load" time, the developer can create a
            //  Core::CalData::RevHandler for the associated cal element to provide translation.
            double getCalDataRevision() const;

            // sub-class members are declared as public, so the cal program(s) can
            // refer to them by name.  Their member data is private, however, so data
            // integrity is maintained.

            struct Digitizer : public Core::InstrCal::Branch {
                Digitizer(Core::InstrCal::Characterizer::List&);

                struct DC : public Core::InstrCal::Branch {
                    DC(Core::InstrCal::Characterizer::List&);

                    // The following branch is used to program the DIG_ADC_CAL hydrant
                    struct ADC : public Core::InstrCal::Branch {
                        ADC(Core::InstrCal::Characterizer::List&);

                        Core::InstrCal::DArray hizdiff;  // Addresses 0 - 5
                        Core::InstrCal::DArray hizsep;   // Addresses 6 - 11
                        Core::InstrCal::DArray hizsen;   // Addresses 12 - 17
                        Core::InstrCal::DArray termdiff; // Addresses 18 - 23
                        Core::InstrCal::DArray termsep;  // Addresses 24 - 29
                        Core::InstrCal::DArray termsen;  // Addresses 30 - 35
                    }; // ADC

                    // The following branch is used to program the DIG_VCM_CAL hydrant
                    struct VCM : public Core::InstrCal::Branch {
                        VCM(Core::InstrCal::Characterizer::List&);

                        Core::InstrCal::DArray hizdiff;  // Addresses 0 - 5
                        Core::InstrCal::DArray hizsep;   // Addresses 6 - 11
                        Core::InstrCal::DArray hizsen;   // Addresses 12 - 17
                        Core::InstrCal::DArray termdiff; // Addresses 18 - 23
                        Core::InstrCal::DArray termsep;  // Addresses 24 - 29
                        Core::InstrCal::DArray termsen;  // Addresses 30 - 35
                    }; // VCM

                    ADC adc;
                    VCM vcm;

                }; // DC

                DC dc;

            }; // Digitizer

            struct Source : public Core::InstrCal::Branch {
                Source(Core::InstrCal::Characterizer::List&);

                struct DC : public Core::InstrCal::Branch {
                    DC(Core::InstrCal::Characterizer::List&);

                    // The following branch is used to program the SRC_VOS_CAL hydrant
                    struct VOS : public Core::InstrCal::Branch {
                        VOS(Core::InstrCal::Characterizer::List&);

                        Core::InstrCal::DArray data;
                    }; // VOS

                    // The following branch is used to program the SRC_DDS_ASF_CAL
                    struct ASF : public Core::InstrCal::Branch {
                        ASF(Core::InstrCal::Characterizer::List&);

                        Core::InstrCal::DArray data;
                    }; // ASF

                    // The following branch is used to program the SRC_VCM_CAL hydrant
                    struct VCM : public Core::InstrCal::Branch {
                        VCM(Core::InstrCal::Characterizer::List&);

                        Core::InstrCal::DArray data;
                    }; // VCM


                    VOS vos;
                    ASF asf;
                    VCM vcm;

                }; // DC

                DC dc;

            }; // Source

            Digitizer digitizer;
            Source source;

        private:
            PRISMBoardCalData(const Core::InstrumentInfo&);
            ~PRISMBoardCalData();

            //Disallow copies of any kind.
            PRISMBoardCalData(const PRISMBoardCalData&) = delete;
            PRISMBoardCalData &operator=(const PRISMBoardCalData&) = delete;
        }; // PRISMBoardCalData
    } // PHX_PRISM
} // LTXC
