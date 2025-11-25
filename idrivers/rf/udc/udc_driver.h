#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
//
//  Xseries UpDownConvert  RF Driver.
//   Driver implemented as a natural RF-Driver utilizing 
//    all the system plug-in-play capabilities.
//
//    It implments all the required RF-APIs.
//      If is a overlay driver in many respects.
//       Modifing the user parameters based on the UdcHw capabilities 
//       before passing the modified parameter onto the overlaid RF-Port.
//
//    The UpDownConverter HW and IDriver is expected to overlay any existing RF-port.
//     The config driver registers as an overlay instrument to the RFSystem::HwConfigTable
//     It maps the Hw implemented modules based on what modules are in the UDC brick.
//     This driver utilizes this information for how it registers UTL_Resources
//     and how it maps value to the underlying drivers.
//
#include "dev/UnisonDriver.h"

namespace mmWave_UpDownConverter
{
	class UDC_DRIVER : public UTL_DRIVER {
	public:
		static int GetHardwareType();
		static UTL_PROPERTY_MANAGER *GetRFPropManager();
		static UTL_DRIVER *GetBaseRFPinDriver();

		static UDC_DRIVER &get();

		static const UTL_PROPERTY_PINBASE_INDEXER &PerBrickIndexer();
		static const UTL_PROPERTY_PINBASE_INDEXER &PerPortModIndexer();
		static const UTL_PROPERTY_PINBASE_INDEXER &PerChannelIndexer();

		static bool IsDebugActive(int f=0xffff);
		static std::ostream &GetDebugLog();

		UDC_DRIVER();
		virtual ~UDC_DRIVER();

		bool IsDiagMode() const;

		void Initialize(UTL_DRIVER_MODE driver_mode);
		void ProcessEvent(UTL_DRIVER_EVENT driver_event);
		void SetBoardIDs(UTL_BOARD_ENTRY_LIST& crate_board_info, bool& OkayToUnload);

		void RegisterDiagProperties();

		UDC_DRIVER(const UDC_DRIVER&) = delete; // No copies;
		UDC_DRIVER &operator=(const UDC_DRIVER&) = delete; // No assignment;
	};
}

