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
//  This represents physical Pamola RFDock Xseries Loadboard handler.
//
//   Class hierarchy:
//     RFDI_LoadBoardHandler , this is a loadboard and a loadboard handler.
//       -> CommonSys::LoadboardHandler , The generic loadboard handler is a loadboard.
//       -> CommonSys::Loadboard ,  A loadboard is a Core::Instrument.
//       -> Core::Instrument ,  As a Core instrument, object has
//           full instrument capabilties (AND RESPONSIBILITIES)
//
//   This object is subclassed by both the RD-mmWave and THOR_HD environments.
//    Once created, this object then has the responsibility to detect 
//    and manage User-loadboards that are install on top of the RFDock.
//
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "RFDI_PogoBoard.h"
#include "RFDI_LoadBoard.h"

namespace LTXC {
    namespace RFDirectDock {

        //----------------------------------------------------------------------------
        class LoadBoardHandler : public CommonSys::LoadBoardHandler {
        protected:
            void finalizeConstruction(RFDirectDock::LoadBoard::HwInterface&);
        public:
            LoadBoardHandler(CommonSys::LoadBoard::HwInterface&);
            virtual ~LoadBoardHandler();

            virtual int getLbrdSimSlotId() const = 0;
            virtual void doLbrdPowerInit(Core::HWContext&) = 0;
            virtual RFDirectDock::LoadBoard::HwInterface &getHwInterface() = 0;
            virtual RFDirectDock::PogoBoard::ConfigHelper &getConfigHelper() = 0;

            void print(std::ostream&) const;
            void _setupLoadboard(Core::HWContext&);
            void instantiateDependencies(ConfigMode, Core::InstrumentIDMap const &simInstrIDs);
            void initialize(Core::HWContext&); // Need to stop possible stack dive if SlotBoard not in control.

            LoadBoardHandler(const LoadBoardHandler&)=delete; // No copies
            LoadBoardHandler &operator=(const LoadBoardHandler&)=delete; // No assignment
        };
    } // end namespace RFDirectDock
} // end namespace LTXC 

