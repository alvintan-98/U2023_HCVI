//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Author: Lew Mullen
// Module: TestIDRegistry.hxx
// Created: 20081030
// Description: Test ID registry for Connect_ck
//
// 20081030 - Lew Mullen
//   For connect_ck, the test ID's for each instrument type
//   are based on the enum value of the instrument.
//   See comments
//
// 20071105 - Lew Mullen
//   The 2nd (start) column is the first ID to be used.
//   The 3rd (end) column is the last legal value + 1,
//   e.g. to use IDs 1000 to 1129, use "1000, 1130", (not "1000, 1129")
//

#ifndef WIN32

#include "diagRegistryClass.hxx"

// The CONNECT_CK_REGISTRY macro computes Test ID's based on TH_SLOT enum value.
// This allows TH_SLOT enum values up to 213, without exceeding max int (2147483647).
// This allows 1000 tests per instrument type,
// assuming AUTONUM is set to 10000.
#define CONNECT_CK_REGISTRY(title, slotType) \
	title, (slotType)*10000000, ((slotType)+1)*10000000

// The REGISTRY_RANGE macro derives titles for each instrument type
// from the name of the instrument plus " DUT IO Test" appended.
// (Note: The compiler treats "x" "y" as "xy")

#define REGISTRY_RANGE(instrumentName, slotType) \
	{ CONNECT_CK_REGISTRY(instrumentName " DUT IO Test", slotType) }

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

// Instrument names must match (including upper/lower case) with file:
//  /vobs/testscape/Source/IDrivers/Inventory/InstrumentConfig.cpp)

// These are in the same order as the above file, for convenience only,
// there is no "order" requirement.

  REGISTRY_RANGE("Sbb"      , TH_SLOT_SBB       ),
  REGISTRY_RANGE("Sba"      , TH_SLOT_SBA       ),
  REGISTRY_RANGE("Ssba"     , TH_SLOT_SSBA      ),
  REGISTRY_RANGE("Ovi"      , TH_SLOT_OVI       ),
  REGISTRY_RANGE("Dpc2"     , TH_SLOT_DPC2      ),
  REGISTRY_RANGE("Dpc"      , TH_SLOT_DPC       ),
  REGISTRY_RANGE("Dsq"      , TH_SLOT_DSQ       ),
  REGISTRY_RANGE("Ddp"      , TH_SLOT_DDP       ),
  REGISTRY_RANGE("Rft"      , TH_SLOT_RFTRAY    ),
  REGISTRY_RANGE("Tmu"      , TH_SLOT_TMU_RIDER ), // Impossible
  REGISTRY_RANGE("Vi16"     , TH_SLOT_VI16      ),
  REGISTRY_RANGE("Hvdp"     , TH_SLOT_HVDP      ),
  REGISTRY_RANGE("DigHR"    , TH_SLOT_DIGHR     ),
  REGISTRY_RANGE("AwgHR"    , TH_SLOT_AWGHR     ),
  REGISTRY_RANGE("SBC"      , TH_SLOT_SBC       ),
  REGISTRY_RANGE("RF16"     , TH_SLOT_RF16      ),
  REGISTRY_RANGE("DspHR"    , TH_SLOT_DSPHR     ),
  REGISTRY_RANGE("HvVi"     , TH_SLOT_HVVI      ),
  REGISTRY_RANGE("PecFx"    , TH_SLOT_PECFX     ),
  REGISTRY_RANGE("TmbdFx"   , TH_SLOT_TMBDFX    ),
  REGISTRY_RANGE("FacFx"    , TH_SLOT_FACFX     ),
  REGISTRY_RANGE("RefClkFx" , TH_SLOT_REFCLKFX  ),
  REGISTRY_RANGE("TmuFx"    , TH_SLOT_TMUFX     ), // Impossible
  REGISTRY_RANGE("Fx"       , TH_SLOT_LTXFX     ),
  REGISTRY_RANGE("HcOvi"    , TH_SLOT_HCOVI     ),
  REGISTRY_RANGE("DigHsb"   , TH_SLOT_DIGHSB    ),
  REGISTRY_RANGE("Vi16B"    , TH_SLOT_VI16B     ),
  REGISTRY_RANGE("AwgHsb"   , TH_SLOT_AWGHSB    ),
  REGISTRY_RANGE("FEMCON"   , TH_SLOT_FEMCON    ),
  REGISTRY_RANGE("Qtmu"     , TH_SLOT_QTMU      ),
  REGISTRY_RANGE("RFSE"     , TH_SLOT_RFEXP     ),
  REGISTRY_RANGE("PecHv"    , TH_SLOT_PECHV     ),
  REGISTRY_RANGE("PecHs"    , TH_SLOT_PECHS     ),
  REGISTRY_RANGE("Qfvi"     , TH_SLOT_QFVI      ),
  REGISTRY_RANGE("PecHd"    , TH_SLOT_PECHD     ),
  REGISTRY_RANGE("Dctm"     , TH_SLOT_DCTM      ),
  REGISTRY_RANGE("Dvm_CHCD" , TH_SLOT_DVM_CHCD  ),
  REGISTRY_RANGE("Hsio"     , TH_SLOT_HSIO      ),
  REGISTRY_RANGE("PaDps1"   , TH_SLOT_PADPS1    ),

  REGISTRY_RANGE("Centaur Transition Board",        TH_SLOT_TMU_RIDER),

  // This section uses the test ID range from TH_SLOT_UNKNOWN
  // for connect_ck test titles which appear in the summary.
  // (they are all integers, no analysis required)

{ "Connect_ck: Instrument is disabled",        (TH_SLOT_UNKNOWN)*10000000+10000, (TH_SLOT_UNKNOWN)*10000000+20000 },
{ "Connect_ck: Instrument is not Implemented", (TH_SLOT_UNKNOWN)*10000000+20000, (TH_SLOT_UNKNOWN)*10000000+30000 },
{ "Connect_ck: Untested slots",                (TH_SLOT_UNKNOWN)*10000000+30000, (TH_SLOT_UNKNOWN)*10000000+40000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

#else  /* WIN32 (Testscape doesn't use the registry) */
void *localRegistry = 0;
#endif /* WIN32 */
