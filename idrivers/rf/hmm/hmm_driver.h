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
//  Xseries HMM  RF Driver.
//   Driver implemented as a natural RF-Driver utilizing 
//    all the system plug-in-play capabilities.
//
//    It implments all the required RF-APIs.
//      It is a overlay driver in many respects.
//       Modifing the user parameters based on the HmmHw capabilities 
//       before passing the modified parameter onto the overlaid RF-Port.
//
//    The HMM HW and IDriver is expected to overlay any existing RF-port.
//     The config driver registers as an overlay instrument to the RFSystem::HwConfigTable
//     It maps the Hw implemented modules based on what modules are in the HMM brick.
//     This driver utilizes this information for how it registers UTL_Resources
//     and how it maps value to the underlying drivers.
//
#include "dev/UnisonDriver.h"
#include "UTLXferProperty.h"

namespace mmWave_HMM
{
	class HMM_DIAG;

	class HMM_DRIVER : public UTL_DRIVER {
	public:
		static int GetHardwareType();
		static UTL_PROPERTY_MANAGER *GetRFPropManager();
		static UTL_DRIVER *GetBaseRFPinDriver();

		static HMM_DRIVER &get();

		static const UTL_PROPERTY_PINBASE_INDEXER &PerBrickIndexer();
		static const UTL_PROPERTY_PINBASE_INDEXER &PerPortModIndexer();
		static const UTL_PROPERTY_PINBASE_INDEXER &PerChannelIndexer();
                static const int channelToInstance(const RF_PORT chan);

		static bool IsDebugActive(int f=0xffff);
		static void SetDebugActive(const int f=0xffff);
		static std::ostream &GetDebugLog();

		HMM_DRIVER();
		virtual ~HMM_DRIVER();

		bool IsDiagMode() const;

		void Initialize(UTL_DRIVER_MODE driver_mode);
		void ProcessEvent(UTL_DRIVER_EVENT driver_event);
		void InitializeEntirePropertyCache(); // initialize properties cache
		void SetBoardIDs(UTL_BOARD_ENTRY_LIST& crate_board_info, bool& OkayToUnload);

		void RegisterDiagProperties();

		HMM_DRIVER(const HMM_DRIVER&) = delete; // No copies;
		HMM_DRIVER &operator=(const HMM_DRIVER&) = delete; // No assignment;
	private:
		HMM_DIAG *hmmDiag;
		friend class HMM_DIAG; // so HMM_DIAG can use protected RegisterProperty
	};

	enum HMM_DEBUG
	{
		HMM_DEBUG_OFF = 0x0,
		HMM_DEBUG_TRACE = 0x1,
		HMM_DEBUG_HARDWARE = 0x2,
		HMM_DEBUG_INFO = 0x4,
		HMM_DEBUG_REGISTERS = 0x8,
		HMM_DEBUG_GENERATORS = 0x10,
		HMM_DEBUG_AUTOCAL = 0x20,
		HMM_DEBUG_FILE = 0x40,
		HMM_DEBUG_DUMP = 0x80,
		HMM_DEBUG_MODULE = 0x100
	};

}
