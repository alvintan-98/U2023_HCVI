#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the HPRF Application Library Support interface.
// Do not change the API without explicit authorization.

/// @file 
/// @brief Defines Hi-Power Radio Frequency (HPRF) application library support interface APIs.
/// 
/// This file contains HPRF application support interfaces for use by application library for creating portable solution across various HPRF solutions.
/// 
/// class HPRF_AppSupport - Support class for making the hardware agnostic application library. Provides access to HPRF_HWAccessDUTBusContext, HPRF_HWAccessI2CBusContext and methods for application library support.

#include <string>

namespace LTXC {
    namespace HPRF_APPSUPPORT {
        /// @brief %HPRF_AppSupport class - HPRF Application Library Support
        /// @par
        /// The %HPRF_AppSupport class provides necessary application library interface support for making
        /// the application library agnostic to underlying HPRF variation (TIB1, TIB2, DI).
        /// 
        /// The variations use OVI CBITs for communicating with various HPRF Rack/Enclosures.
        /// Application library typically defines these CBITS using Pins EEPROM_CTRL_A/B/C/D and ThorEnable.
        /// 
        /// @par Example
        /// @code
        /// void ThorRF::EnableSites(const Sites &sites) const
        /// {
        ///     unsigned int enclosure_mask = 0;
        ///     for (SiteIter siteIter = sites.Begin(); !siteIter.End(); ++siteIter) {
        ///         SITE currSite = siteIter.GetValue();
        ///         enclosure_mask |= ((0x1) << (currSite - SITE_1));
        ///     }
        ///     HPRF_AppSupport::EnclosureSelect(enclosure_mask);
        /// }
        /// @endcode
        class HPRF_AppSupport {
        public:

            /// @brief %HPRF_HWAccessDUTBusContext class - HPRF DUT Bus Context support
            /// @par
            /// The %HPRF_HWAccessDUTBusContext class is sub-object of HPRF_AppSupport class
            /// which provides HPRF DUT Bus context support.
            /// 
            /// Upon setting of the context (by means of an object construction of this class), it switches the default context of DUT bus from user loadboard to the underlying HPRF instrument enclosures.
            /// Upon removal of context (by means of destruction of context object), it would reset the DUT bus back to the user loadboard DUT bus.
            /// Note: Must be called after EnableSites(), which selects the HPRF enclosure to enable/disable using EnclosureSelect() API.
            /// 
            /// @par Example
            /// @code
            /// void ThorRF::Initialize()
            /// {
            ///     ...
            ///     for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            ///         SITE currSite = siteIter.GetValue();
            ///         EnableSites(currSite);
            ///         // Context based switching to DUT bus for enclosure access based on last EnableSites()
            ///         HPRF_AppSupport::HPRF_HWAccessDUTBusContext BBCxt;
            /// 
            ///         UnsignedS ecbitRev = ecbitBus.GetRev();
            ///         ...
            ///     }
            ///     ...
            /// }
            /// @endcode
            class HPRF_HWAccessDUTBusContext {
            public:
                /// Default constructor.
                /// Switches the default context of DUT bus from user loadboard to the underlying HPRF instrument enclosures.
                HPRF_HWAccessDUTBusContext();

                /// Destructor
                /// Reset the DUT bus to the user loadboard (default setting).
                ~HPRF_HWAccessDUTBusContext();
            };

            /// @brief %HPRF_HWAccessI2CBusContext class - HPRF DUT I2C Context support
            /// @par
            /// The %HPRF_HWAccessI2CBusContext class is sub-object of HPRF_AppSupport class
            /// which provides HPRF I2C Bus context support.
            /// 
            /// Upon setting of the context (by means of an object construction of this class), it switches the default context of I2C bus from user loadboard to the underlying HPRF instrument enclosures.
            /// Upon removal of context (by means of destruction of context object), it would reset the I2C bus back to the user loadboard DUT bus.
            /// 
            /// @par Example
            /// @code
            /// StringM ThorRF::ReadThorModuleSerialNumber()
            /// {
            ///     ...
            ///     for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            ///         SITE currSite = siteIter.GetValue();
            ///         // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
            ///         int enclosure_index = (currSite - SITE_1);
            ///         HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
            ///         ...
            ///         BoardInfoStruct boardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1);
            ///     }
            ///     ...
            /// }
            /// @endcode
            class HPRF_HWAccessI2CBusContext {
            public:
                /// Constructor
                /// Switches the default context of I2C bus from user loadboard to the specified "enclosure_index" during its context scope.
                /// The valid enclosure_index value is: 0 <= enclosure_index <= 7 for TIB2, DI
                ///                                     0 <= enclosure_index <= 3 for TIB1
                HPRF_HWAccessI2CBusContext(int enclosure_index);

                /// Destructor
                /// Reset the I2C bus to the user loadboard (default setting).
                ~HPRF_HWAccessI2CBusContext();
            };

            // ---------------------------------------------------------------------------
            // APIs for driver, dcv usage
            // ---------------------------------------------------------------------------
            /// HPRF enclosure selection
            /// enclosureMask is bit-field enumeration. BIT_0 is for 1st enclosure, BIT_1 for 2nd enclosure etc.
            static void EnclosureSelect(unsigned int enclosureMask);

            /// To get installed HPRF instrument part number
            static std::string GetHPRFInstrumentPartNumber();

            /// To get installed HPRF instrument serial number
            static std::string GetHPRFInstrumentSerialNumber();
            
            /// To get installed HPRF instrument Name
            static std::string GetHPRFInstrumentName();

        }; // class HPRF_AppSupport
    } // namespace HPRF
} // namespace LTXC
