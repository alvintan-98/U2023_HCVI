#pragma once
/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/
//
//  This represents physical ThorDockMechanical assembly as an Xseries Loadboard.
//   This is the top-level object created by the Xseries Loadboard handler when 
//   the HPRF (ThorDock) loadboard ID is read from the Xseries loadboard ID-I2c interface.
// 
//   This object then triggers the instantiation of all the HPRF SW elements.
//   Once all these elements are created, this object then has the responsibility
//   to detect User-loadboards that are install on top of the ThorDock.
//
//   Class hierarchy:
//     HPRF_DI_LoadBoardHandler , this is a loadboard and a loadboard handler.
//       -> RFDirectDock::LoadboardHandler , The RFDirectDock loadboard handler.
//       -> CommonSys::LoadboardHandler , The generic loadboard handler is a loadboard.
//       -> CommonSys::Loadboard ,  A loadboard is a Core::Instrument.
//       -> Core::Instrument ,  As a Core instrument, object has
//           full instrument capabilties (AND RESPONSIBILITIES)
//
//    As part of start-up the ThorLoadboard Handler instantiates the 
//     HPRF_DI_Instrument as a separate Instrument Object. 
//     This is done because unlike a loadboard, a loadboard handler 
//     becomes transparent when a loadboard is installed on the system.  
//     The HPRF Instrument must always maintain visibility in the system
//     because it contains system level capabilities. 
//     IE. it implements ThorResources for the ThorEnclosure DUT signals (24 per enclosure).
//
//  **** Caveat:: The HPRF startup sequence only works when the HPRF 
//       is installed on the TestHead prior to Unison Startup.  
//   If HPRF is installed after Unison Startup it will simply act like a user 
//     loadboard and simply report a name.  No Thor functionality will exist. 
//     Nor will a loadboard installed on HPRF be detected.
//   **** This is all by design of the Unsion / Config area startup sequence.
//   Thor has resources these are only configurable in the Unison system startup sequence.

#include "config/infrastructures/XseriesInfrastruc/pamola_dock/RFDI_LoadBoardHandler.h"
#include "HPRF_DI_Instrument.h"

namespace LTXC {
    namespace HPRF_DI {

        //----------------------------------------------------------------------------
        class HPRF_DI_LoadBoardHandler : public RFDirectDock::LoadBoardHandler {
            HPRF_DI_Instrument *_hprf_di; // HPRF owns the HwInterface and ConfigHelper.
        public:
            HPRF_DI_LoadBoardHandler(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&);
            ~HPRF_DI_LoadBoardHandler();

            int getLbrdSimSlotId() const;
            void doLbrdPowerInit(Core::HWContext&);
            RFDirectDock::LoadBoard::HwInterface &getHwInterface();
            RFDirectDock::PogoBoard::ConfigHelper &getConfigHelper();

            const std::string &getMarketingName() const;
            const std::string &getFactoryName() const;
            const std::string &getInstallDir() const;

            HPRF_DI_LoadBoardHandler(const HPRF_DI_LoadBoardHandler&)=delete; // No copies
            HPRF_DI_LoadBoardHandler &operator=(const HPRF_DI_LoadBoardHandler&)=delete; // No assignment
        };
    } // end namespace HPRF_DI
} // end namespace LTXC 

