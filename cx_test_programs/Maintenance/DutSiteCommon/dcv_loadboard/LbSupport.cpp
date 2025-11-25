/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

#include "UilbDutSiteChecker.h" // DutSiteCommon includes
#include "testerbus/manager/TesterBusIf.h"        // for Core::TesterBusIf
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/ThreadInfo.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"         // for LoadBoard
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "genericDlog.h"

#include <climits>

using namespace LTXC;
using namespace DCV;

namespace /*static*/ {
	const std::string &GetSysTypeName(void)
	{
#ifdef   WIN32
		static std::string retVal("ASLX");
		return retVal;
#else  /* WIN32 */
		return LTXC::Core::TesterBusIf().getSystemTypeName();
#endif /* WIN32 */
	}
	const std::string &GetSysConfiguratorName(void)
	{
#ifdef   WIN32
		static std::string retVal("ASLX");
		return retVal;
#else  /* WIN32 */
		return LTXC::Core::TesterBusIf().getSystemConfiguratorName();
#endif /* WIN32 */
	}
}

//////////////////////////////////////////////////////////////////////
void DcvLoadboardList::AddLoadboard(LB_TYPE lbType)
{
	// Avoid duplicates
	if (isOnList(lbType))
		return; // avoids duplicates
	push_back(lbType);
}

//////////////////////////////////////////////////////////////////////
bool isFingerBoardOK(int slot, const char* fingerBoardName)
{
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    // check for fingerboard match only if running on a PHX system (NOT on Xseries, etc.).
    if (testerType.compare("PHX"))
      return true;

//    Core::Instrument *curLB(NULL);
    Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int modNum;
    int fingerSlotNum(translator.systemSlot2physicalCageSlot(slot, modNum));

    Core::Resource handlerRsrc("LoadBoardHandler");

    Core::Instrument *lbrd(NULL);
//    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

    //Iterate over all LBs to find the one on the same IMA
    for(Core::SlotRsrcIter sltItr(handlerRsrc); !sltItr.atEnd(); ++sltItr)
    {
        CommonSys::LoadBoard *tryLb(dynamic_cast<CommonSys::LoadBoard*> (&sltItr.getInstrument()));
        CommonSys::LoadBoard::HwInterface &lbrdIf (tryLb->getHwInterface());
        int mod;
        translator.systemSlot2physicalCageSlot(lbrdIf.getProvider().getSlotId(), mod);

        if (mod == modNum) {
            lbrd = tryLb;
            break;
        }

    }  //slot iter

    if (!lbrd) {
        std::cout << "No loadboard detected for module " << modNum << std::endl;
        return false;
    }

    std::stringstream fingerName;
    fingerName << "FingerSlot" << fingerSlotNum;
    Core::InstrumentModule *curMod = lbrd->findModule(fingerName.str());
    if (curMod == NULL)
    {
        std::cout << "No fingerboard detected for slot " << slot << std::endl;
        return false;
    }

    if (curMod->getId().getFullName() != fingerBoardName)
    {
        std::cout

            << "Incorrect fingerboard (" << curMod->getId().getFullName()
            << ") detected for slot " << slot
            << " expected " << fingerBoardName << std::endl;
        return false;
    }

    return true;
}

bool DcvLoadboardList::isOnList(LB_TYPE lbType)
{
	DcvLoadboardList::iterator it = begin();
	while (it != end())
	{
		LB_TYPE listedType = (*it++);
		if (lbType == listedType)
			return true;
	}
	return false;
}


//////////////////////////////////////////////////////////////////////
bool DcvLoadboardList::isFirst(LB_TYPE lbType)
{
	int itemCount = size();
	if (itemCount == 0) {
		return false; // No first loadboard
	}
	DcvLoadboardList::iterator it = begin();
	LB_TYPE listedType = (*it);
	if (lbType == listedType) {
		return true;
	}
	return false;
}


//////////////////////////////////////////////////
// all_dutIoLoadboards[]
// Master array of loadboards used for DUT IO Tests
// in all checkers (and connect_ck) on all system types.
//
// Connect_ck will ask for the loadboards in this order
// (after first removing the incompatible ones),
// but the installation ordering is not rigidly enforced,
// and some loadboards may be skipped entirely, since
// customers are not required to own all of them.
//
// Don't put the Centaur loadboards or adapters into this list.
// The two Centaur loadboards are implemented as a special case,
// which does not use this array (and their order is trivial).

static LB_TYPE all_dutIoLoadboards[] =
{
	////////////////////////////////////////////////////////
	// DX loadboards

	LB_DX_DC_UILB    , // DX UILB
	LB_DX_AC_CAL     , // DX DPC cal

	////////////////////////////////////////////////////////
	// CX/Mx20c (round) loadboards

	// LB_CX_ILB is first because customers are familiar
	// with it, and it has good analog/mixed signal coverage.
	LB_CX_ILB        , // CX/Mx20c ILB

	// Digital CAL loadboards are second, to cover digital, which
	// was ignored in the original CX version of connect_ck.
	// Digital customers already own at least 1 of the three.
	// LB_DPC_AC_CAL is before LB_CX_UILB
	// because its ground relay gives extra coverage
	// (measures cable resistance).

	LB_CX_HVDP       , // CX/Mx20c HVDP loadboard
	LB_DPC_AC_CAL    , // CX/Mx20c DPC cal
	LB_CX_TPCAL2     , // CX/Mx20c PECFX, PECHV, DDP. Covers 128 pins.

	// These are redundant if the LB_CX_UILB has the right chicklets,
	// but most of them don't.  Installing these before LB_CX_UILB
	// avoids "missing chicklet" failures. SPR 125397
	LB_AMX_DC_ILB    , // CX/Mx20c DC-only ILB (Ovi,Vi16,Hcovi,Hvvi)

	// LB_CX_UILB is after the digital CAL loadboards
	// because the standard LB_CX_UILB chicklet configurations
	// do not have digital chicklets.
	// It would be silly to ask for LB_CX_UILB and then skip it
	// because of missing, non-standard digital chicklets.
	// LB_CX_UILB is the only loadboard which supports PECFX2 on Mx20c
	LB_CX_UILB       , // CX/Mx20c UILB

	////////////////////////////////////////////////////////
	// EX (square) loadboards are used on LX/MX/EX
	////////////////////////////////////////////////////////

	// Both UILB loadboards are first (before TPCAL loadboards)
	// because the PECFX/DDP chicklet supports testing of ground sense,
	// while the TPCAL loadboards do not.

	// The LB_EX_UILB loadboard is before LB_EX_UILBII,
	// because there are more of them in the field.
	// Being first on the list is more convenient for customers,
	// because the question will be skipped if the first loadboard is already installed.

	LB_EX_UILB       , // EX UILB
	LB_EX_UILBII     , // EX UILBII Loadboard

	// TPCAL3 (32-channel) is before all other TPCAL's
	// because it covers 16-channel as well as 32-channel PEC's.

#ifdef    FX1
	// No need to ask for TPCAL3 on DDP (non-FX1) testers
	LB_EX_TPCAL3     , // EX PECFX2,PECHS,FX,HV. Covers 1024 pins and 256 HS pins.
#endif /* FX1 */

	// Installing a 16-channel TPCAL loadboard should be rare
	// because digital chicklets are standard on LB_EX_UILB.

	LB_EX_AC_CAL     , // EX AC CAL
	LB_EX_TPCAL2     , // EX PEXFX1,PECHV,DDP. Covers 512 pins. 

	// DCTM is covered by UILB, but the HCLB/HVLB are also acceptable.

	LB_DCTM_HCLB,      // EX HCLB
	LB_DCTM_HVLB,      // EX HVLB

	////////////////////////////////////////////////////////
	// ASLX (square) loadboards are used on ASLX
	////////////////////////////////////////////////////////

	LB_ASLX_UILB,      // ASLX loadboard
	LB_ASLX_UCLB,
	LB_ASLX_AC_CAL,
	
	LB_UILB_DI     //Pamola Loadboard

};

////////////////////////////////////////////////////////////
// DcvLoadboardFeatures::CreateLookupTables()
// is called once per test program run,
// when the DcvLoadboardFeatures singleton is created.
//
// See "Steps to add a new Loadboard Type" in Connect_ck_design.sxw,
//   /vobs/src/diags/doc/connect_ck/Connect_ck_design.sxw

void DcvLoadboardFeatures::CreateLookupTables()
{
	DcvLoadboardFeatures *features = create();
	if (this != features) {
		return;
	}

	////////////////////////////////////////////////////////
	// Basic loadboard information:
	//
	// The "part number in eeprom" field is used by DcvLoadboard::Initialize()
	// to identify the loadboard based on the eeprom contents.
	//
	// The "Description" field is used when printing messages, e.g.
	// Please install loadboard 974-0223 (CX Interconnect Loadboard).

	////////////////////////////////////////////////////////////////////////////
	// The "System compatible" field specifies the loadboard shape and usage.
	//   DX     (DMX=DX)            - shape: flat
	//   RX     (AMX=RX)            - shape: ?
	//   CX                         - shape: round
	//   MX20C  (implies CX)        - shape: round
	//   EX     (implies LX and MX) - shape: square
	//   ASLX   (ASLX)              - shape: square (not compatible with EX/MX/LX)
	//   blank = UNKNOWN
	//                              PartNum                                      System
	//               enum           in eeprom          Description               compatible
	//           ------------       ----------  ---------------------------      ----------

	AddLoadboard( LB_CX_ILB       , "974-0223", "CX Interconnect Loadboard"     , "MX20C" );
	AddLoadboard( LB_AMX_DC_ILB   , "974-0282", "RX Interconnect Loadboard"     , "RX"    );
	AddLoadboard( LB_DX_DC_UILB   , "974-0076", "DX UILB Loadboard"             , "DX"    );
	AddLoadboard( LB_DPC_AC_CAL   , "974-0219", "DPC AC Cal Loadboard"          , "MX20C" );
	AddLoadboard( LB_DPC_DRIVE_PV , "974-0272", "DPC Drive PV Cal Loadboard"    , "MX20C" );
	AddLoadboard( LB_DPC_CHAN_JMP , "974-0246", "DPC Chan JMP Cal Loadboard"    , "MX20C" );

	AddLoadboard( LB_CENTAUR_CAGE0, "974-1015", "Centaur cage 0 UILB Loadboard" , "EX"    );
	AddLoadboard( LB_CENTAUR_CAGE1, "974-1016", "Centaur cage 1 UILB Loadboard" , "EX"    );

	AddLoadboard( TB_CENTAUR_ADAPT1,"974-1013", "Centaur probe adapter"         , "EX"    );
	AddLoadboard( TB_CENTAUR_ADAPT2,"974-1112", "Centaur Probe Adapter"         , "EX"    );

	AddLoadboard( TB_EXHF,          "974-3230", "EX-HF Adapter"                 , "EX"    );
	AddLoadboard( TB_EX2RASP,       "974-1047", "Non-system EX2RASP Adapter"    , "EX"    );
	AddLoadboard( TB_EX2BAPS,       "974-1048", "Non-system EX2BAPS Adapter"    , "EX"    );
	AddLoadboard( TB_USR1,          "974-1049", "Non-system USR1 Adapter"       , "UNKNOWN" );
	AddLoadboard( TB_USR2,          "974-1050", "Non-system USR2 Adapter"       , "UNKNOWN" );
	AddLoadboard( TB_USR3,          "974-1051", "Non-system USR3 Adapter"       , "UNKNOWN" );
	AddLoadboard( TB_USR4,          "974-1052", "Non-system USR4 Adapter"       , "UNKNOWN" );
	AddLoadboard( TB_USR5,          "974-1053", "Non-system USR5 Adapter"       , "UNKNOWN" );
	AddLoadboard( TB_USR6,          "974-1054", "Non-system USR6 Adapter"       , "UNKNOWN" );
	AddLoadboard( TB_USR7,          "974-1055", "Non-system USR7 Adapter"       , "UNKNOWN" );
	AddLoadboard( TB_USR8,          "974-1056", "Non-system USR8 Adapter"       , "UNKNOWN" );

	AddLoadboard( TB_MBI           ,"858-0606", "MBI transition board"          , "CX"    );
	AddLoadboard( TB_PPI           ,"858-1137", "PPI transition board"          , "CX"    );

	AddLoadboard( LB_CX_UILB      , "974-1064", "CX UILB Loadboard"             , "MX20C" );
	AddLoadboard( LB_EX_UILB      , "974-0296", "EX UILB Loadboard"             , "EX"    );
	AddLoadboard( LB_EX_UILBII    , "974-1164", "EX UILBII Loadboard"           , "EX"    );
	AddLoadboard( LB_UILB_DI      , "974-1822", "UILB DI Loadboard"             , "EX"    );

	AddLoadboard( LB_EX_TPCAL     , "974-1029", "FX TPCAL Loadboard"            , "EX"    );
	AddLoadboard( LB_EX_TPCAL2    , "974-1017", "FX TPCAL2 Loadboard"           , "EX"    );
	AddLoadboard( LB_EX_TPCAL3    , "974-1071", "FX TPCAL3 Loadboard"           , "EX"    );
	AddLoadboard( LB_EX_FVLB      , "974-1018", "FX FVLB Loadboard"             , "EX"    );
	AddLoadboard( LB_EX_FVLB2     , "974-1075", "FX FVLB2 Loadboard"            , "EX"    );
	AddLoadboard( LB_CX_TPCAL2    , "974-1058", "Mx20c TPCAL2 Loadboard"        , "MX20C" );
	AddLoadboard( LB_EX_AC_CAL    , "974-0295", "EX DDP AC Cal Loadboard"       , "EX"    );
	AddLoadboard( LB_DX_AC_CAL    , "974-0085", "DX DDP AC Cal Loadboard"       , "DX"    );

	AddLoadboard( LB_CX_HVDP      , "974-0248", "CX HVDP Loadboard"             , "MX20C" );
	AddLoadboard( LB_DCTM_HVLB    , "974-1155", "EX DCTM HVLB Loadboard"        , "EX"    );
	AddLoadboard( LB_DCTM_HCLB    , "974-1197", "EX DCTM HCLB Loadboard"        , "EX"    );

	// LB_ASLX_* have 2 part numbers, the second one (979-) is preferred
	AddLoadboard( LB_ASLX_UILB    , "974-1275", "ASLx UILB Loadboard"           , "ASLX"  );
	AddLoadboard( LB_ASLX_UILB    , "979-1275", "ASLx UILB Loadboard"           , "ASLX"  );
	AddLoadboard( LB_ASLX_UCLB    , "974-1276", "ASLx UCLB Loadboard"           , "ASLX"  );
	AddLoadboard( LB_ASLX_AC_CAL  , "974-1284", "ASLx DDP AC CAL"               , "ASLX"  );
	AddLoadboard( LB_ASLX_AC_CAL  , "979-1284", "ASLx DDP AC CAL"               , "ASLX"  );

	// RF loadboards for CX:

	AddLoadboard( LB_CX_RF_SRC    , "974-0209-00", "CX RF SRC Loadboard"                    " - RFSRC"   , "CX");
	AddLoadboard( LB_CX_RF_SRCNF  , "974-0209-01", "CX RF SRC Loadboard with Noise Filter"  " - RFSRCNF" , "CX");
	AddLoadboard( LB_CX_RF_THRU   , "974-0210"   , "CX RF Thru Loadboard"                   " - RFMSP"   , "CX");
	AddLoadboard( LB_CX_RF_10DB   , "974-1007"   , "CX RF 10db Thru Loadboard"              " - RFMSA"   , "CX");
	AddLoadboard( LB_CX_RF_AUXMSR , "974-0211"   , "CX RF Aux Measure Loadboard"            " - RFMSS"   , "CX");
	AddLoadboard( LB_CX_RF_CPLR   , "974-0212"   , "CX RF Coupler Loadboard"                " - RFMSC"   , "CX");
	AddLoadboard( LB_CX_RF_OPEN   , "974-0213"   , "CX RF Open Loadboard"                   " - RFSTD-A" , "CX");
	AddLoadboard( LB_CX_RF_SHORT  , "974-0214"   , "CX RF Short Loadboard"                  " - RFSTD-B" , "CX");
	AddLoadboard( LB_CX_RF_LOAD   , "974-0215"   , "CX RF Load Loadboard"                   " - RFSTD-C" , "CX");

	// RF loadboards for EX/MX:

	AddLoadboard( LB_EX_RF_SRCNF  , "974-1034"   , "EX RF SRC Loadboard with Noise Filter"  " - RFSRCNF" , "EX");
	AddLoadboard( LB_EX_RF_THRU   , "974-1035"   , "EX RF Thru Loadboard"                   " - RFMSP"   , "EX");
	AddLoadboard( LB_EX_RF_10DB   , "974-1039"   , "EX RF 10db Thru Loadboard"              " - RFMSA"   , "EX");
	AddLoadboard( LB_EX_RF_OPEN   , "974-1036"   , "EX RF Open Loadboard"                   " - RFSTD-A" , "EX");
	AddLoadboard( LB_EX_RF_SHORT  , "974-1037"   , "EX RF Short Loadboard"                  " - RFSTD-B" , "EX");
	AddLoadboard( LB_EX_RF_LOAD   , "974-1038"   , "EX RF Load Loadboard"                   " - RFSTD-C" , "EX");
	//AddLoadboard( LB_EX_RF_AUTO   , "974-1173"   , "EX RF AUTO Loadboard"                   " - RFAUTO"  , "EX");
	AddLoadboard( LB_EX_RF_AUTO   , "974-1173"   , "EX RF AUTO Loadboard"                                , "EX");
	AddLoadboard( LB_EX_DRAGONRF_AUTOCAL   , "979-1311"   , "EX DragonRF Autocal LB"                     , "EX");
	AddLoadboard( LB_EX_DRAGONRF_HMMCAL    , "979-1629"   , "EX DragonRF HMM Cal LB"                     , "EX");
	AddLoadboard( LB_EX_PORTEXP_AUTOCAL    , "979-2030"   , "EX PORTEXP Autocal LB"                      , "EX");   

	// RF loadboards for DMDx (= Phoenix)
	AddLoadboard( LB_DMDX_DRAGONRF_AUTOCAL , "979-1365"   , "DMDx DragonRF Autocal LB"                   , "PHX");
	AddLoadboard( LB_DMDX_NIGHTHAWK        , "974-1554"   , "DMDx NIGHTHAWK LB"                          , "PHX");
	AddLoadboard( LB_DMDX_CARDINAL_SRC_AND_NOISE_CAL    , "974-1723-00"   , "DMDx CARDINAL_SRC_AND_NOISE_CAL_LB" , "PHX");
	AddLoadboard( LB_DMDX_CARDINAL_THRU_1_0DB           , "974-1723-10"   , "DMDx CARDINAL_THRU_1_0DB_LB"        , "PHX");
	AddLoadboard( LB_DMDX_CARDINAL_RFSTD_A_OPEN         , "974-1723-20"   , "DMDx CARDINAL_RFSTD_A_OPEN_LB"      , "PHX");
	AddLoadboard( LB_DMDX_CARDINAL_RFSTD_B_SHORT        , "974-1723-30"   , "DMDx CARDINAL_RFSTD_B_SHORT_LB"     , "PHX");
	AddLoadboard( LB_DMDX_CARDINAL_RFSTD_C_50OHM        , "974-1723-40"   , "DMDx CARDINAL_RFSTD_C_50OHM_LB"     , "PHX");
	AddLoadboard( LB_DMDX_CARDINAL_RFSTD_D_75OHM        , "974-1723-50"   , "DMDx CARDINAL_RFSTD_D_75OHM_LB"     , "PHX");
	AddLoadboard( LB_DMDX_CARDINAL_THRU_ATTEN_1_10DB    , "974-1723-60"   , "DMDx CARDINAL_THRU_ATTEN_1_10DB_LB" , "PHX");
	AddLoadboard( LB_DMDX_CARDINAL_THRU_2_0DB           , "974-1723-70"   , "DMDx CARDINAL_THRU_2_0DB_LB"        , "PHX");
	AddLoadboard( LB_DMDX_CARDINAL_THRU_ATTEN_2_10DB    , "974-1723-80"   , "DMDx CARDINAL_THRU_ATTEN_2_10DB_LB" , "PHX");

	// RF loadboards for DMD
	AddLoadboard( LB_DMD_NIGHTHAWK         , "974-1553"   , "DMD  NIGHTHAWK LB"                          , "DMD");

	// RF loadboards for DX:
	// 20090603 - lmullen : I don't think any of these exist, they are implied in the RF16Lib

	AddLoadboard( LB_DX_RF_SRC    , "unknown"    , "DX RF SRC Loadboard"                    " - RFSRC"   , "DX");
	AddLoadboard( LB_DX_RF_THRU   , "unknown"    , "DX RF Thru Loadboard"                   " - RFMSP"   , "DX");
	AddLoadboard( LB_DX_RF_OPEN   , "unknown"    , "DX RF Open Loadboard"                   " - RFSTD-A" , "DX");
	AddLoadboard( LB_DX_RF_SHORT  , "unknown"    , "DX RF Short Loadboard"                  " - RFSTD-B" , "DX");
	AddLoadboard( LB_DX_RF_LOAD   , "unknown"    , "DX RF Load Loadboard"                   " - RFSTD-C" , "DX");

	// RF loadboards for use with MBI and PPI transition boards:
	// These do not have EEprom's (or the EEprom cannot be read),
	// therefore the Rf checker has to trust the operator to install the right one, when asked.

	AddLoadboard( LB_MBI_RF_SRCNF , "unknown"    , "MBI RF SRC with Noise Filter"           " - RFSRCNF" , "UNKNOWN");
	AddLoadboard( LB_MBI_RF_THRU  , "unknown"    , "MBI RF Thru"                            " - RFMSP"   , "UNKNOWN");
	AddLoadboard( LB_MBI_RF_10DB  , "unknown"    , "MBI RF 10db Thru"                       " - RFMSA"   , "UNKNOWN");
	AddLoadboard( LB_MBI_RF_OPEN  , "858-1253"   , "MBI RF Open"                            " - RFSTD-A" , "UNKNOWN");
	AddLoadboard( LB_MBI_RF_SHORT , "858-1252"   , "MBI RF Short"                           " - RFSTD-B" , "UNKNOWN");
	AddLoadboard( LB_MBI_RF_LOAD  , "unknown"    , "MBI RF Load"                            " - RFSTD-C" , "UNKNOWN");

	AddLoadboard( LB_PPI_RF_SRCNF , "865-3047"   , "PPI RF SRC Loadboard with Noise Filter" " - RFSRCNF" , "UNKNOWN");
	AddLoadboard( LB_PPI_RF_THRU  , "865-3048"   , "PPI RF Thru Loadboard"                  " - RFMSP"   , "UNKNOWN");
	AddLoadboard( LB_PPI_RF_10DB  , "unknown"    , "PPI RF 10db Thru Loadboard"             " - RFMSA"   , "UNKNOWN");
	AddLoadboard( LB_PPI_RF_OPEN  , "865-3049"   , "PPI RF Open Loadboard"                  " - RFSTD-A" , "UNKNOWN");
	AddLoadboard( LB_PPI_RF_SHORT , "865-3050"   , "PPI RF Short Loadboard"                 " - RFSTD-B" , "UNKNOWN");
	AddLoadboard( LB_PPI_RF_LOAD  , "865-3051"   , "PPI RF Load Loadboard"                  " - RFSTD-C" , "UNKNOWN");

	// None of the above:

	AddLoadboard( LB_FOREIGN, "Unknown Loadboard", "Loadboard"                                           , "UNKNOWN");
	AddLoadboard( LB_NONE,    "No Loadboard"     , "Remove Loadboard"                                    , "UNKNOWN");


	////////////////////////////////////////////////////////
	// For chicklet-style loadboard, set the number of chicklet slots
	// (implies it is a chicklet-style loadboard, don't set it for non-chicklet loadboards)
	SetChickletSlotsPerCage( LB_DX_DC_UILB    ,  8);
	SetChickletSlotsPerCage( LB_CENTAUR_CAGE0 , 22);
	SetChickletSlotsPerCage( LB_CENTAUR_CAGE1 , 22);
	SetChickletSlotsPerCage( LB_CX_UILB       , 22);
	SetChickletSlotsPerCage( LB_EX_UILB       , 22);
	SetChickletSlotsPerCage( LB_EX_UILBII     , 22);
	SetChickletSlotsPerCage( LB_UILB_DI       , 22);
	SetChickletSlotsPerCage( LB_ASLX_UILB     , 32);
	SetChickletSlotsPerCage( LB_ASLX_UCLB     , 32);

	////////////////////////////////////////////////////////
	// Single-Cage restrictions on multi-cage (EX/MX) system:
	SetCage( LB_CENTAUR_CAGE0, CAGE_1);
	SetCage( LB_CENTAUR_CAGE1, CAGE_2);
	SetCage( LB_ASLX_UILB,     CAGE_1);
	SetCage( LB_ASLX_UCLB,     CAGE_1);


	////////////////////////////////////////////////////////
	// These are the loadboards that have power monitors
	// which are controlled by "Chicklet zero" IO_BITs
	//
	// "Chicklet zero" port bits:               dat       clk       sel
	//                                        --------  --------  --------
	SetPowerMonitorControls(LB_EX_UILB,       IO_BIT_1, IO_BIT_2, IO_BIT_3); // 912-0294 page 15
	SetPowerMonitorControls(LB_CENTAUR_CAGE0, IO_BIT_1, IO_BIT_2, IO_BIT_3); // 912-1015 page 17
	SetPowerMonitorControls(LB_CENTAUR_CAGE1, IO_BIT_1, IO_BIT_2, IO_BIT_3); // 912-1016 page 17
	SetPowerMonitorControls(LB_CX_UILB,       IO_BIT_1, IO_BIT_2, IO_BIT_3); // 912-0294 page 10
	SetPowerMonitorControls(LB_EX_UILBII,     IO_BIT_1, IO_BIT_2, IO_BIT_3); // 912-1164 page 15?
	SetPowerMonitorControls(LB_UILB_DI,       IO_BIT_1, IO_BIT_2, IO_BIT_3); // 912-1822 page 6
	SetPowerMonitorControls(LB_DX_DC_UILB,    IO_BIT_2, IO_BIT_3, IO_BIT_4); // 912-0266 page 6
	// LB_ASLX_UILB doesn't have Chicklet zero, it uses a parallel port on CPLD 2
	SetPowerMonitorControls(LB_ASLX_UILB,     IO_BIT_1, IO_BIT_2, IO_BIT_3); // 912-1275 pages 6 and 8
	SetPowerMonitorControls(LB_ASLX_UCLB,     IO_BIT_1, IO_BIT_2, IO_BIT_3); // 912-1276 pages 6 and 8

	////////////////////////////////////////////////////////
	// Unlisted loadboards default to MinRevision zero (zero = no minimum)

	SetMinRevision( LB_AMX_DC_ILB, 1); // Revision 00 of 974-0282 is unusable

	// POKY (21-slot debug cage) does not use loadboards;
	// it uses a "Paddle board" on the rear of the backplane.

	////////////////////////////////////////////////////////
}
// end DcvLoadboardFeatures::CreateLookupTables()



////////////////////////////////////////////////////////////
// private: DcvLoadboardFeatures::SetPartNumber()
//
// Each call adds one loadboard to the lookup table
// Called on the singleton only.
void DcvLoadboardFeatures::SetPartNumber(LB_TYPE type, string partNum)
{
	if (partNum.empty()) {
		return;
	}

	m_TypeToPartNum[type] = partNum;

	if (partNum.compare("unknown") == 0) {
		return;
	}

	m_PartNumToType[partNum] = type;

} // end DcvLoadboardFeatures::SetPartNumber()


////////////////////////////////////////////////////////////
// private: DcvLoadboardFeatures::SetDescription()
//
// Each call adds one loadboard to the lookup tables
// Called on the singleton only.
void DcvLoadboardFeatures::SetDescription(LB_TYPE type, string descr)
{
	if (!descr.empty() )
	{
		m_TypeToDescription[type] = descr;
	}

} // end DcvLoadboardFeatures::SetDescription()


////////////////////////////////////////////////////////////
// private: DcvLoadboardFeatures::SetMinRevision()
//
// Called on the singleton only.
void DcvLoadboardFeatures::SetMinRevision(LB_TYPE type, unsigned int minRevision)
{
	m_MinimumRev[type] = minRevision;

} // end DcvLoadboardFeatures::SetMinRevision()


////////////////////////////////////////////////////////////
// private: DcvLoadboardFeatures::SetSysCompatible()
//
// Called on the singleton only.

void DcvLoadboardFeatures::SetSysCompatible(LB_TYPE lbType, const std::string sysTypeName)
{
	m_SysTypeToLbType[sysTypeName].insert(lbType);

	if (sysTypeName.compare("EX") == 0)
	{
		SetSysCompatible(lbType, "MX" ); // EX implies MX (PAX is an MX)
	}
	else if (sysTypeName.compare("MX") == 0)
	{
		SetSysCompatible(lbType, "LX" ); // MX implies LX
	}
	else if (sysTypeName.compare("CX") == 0)
	{
		SetSysCompatible(lbType, "RX" ); // CX implies RX
	}
	else if (sysTypeName.compare("MX20C") == 0)
	{
		SetSysCompatible(lbType, "CX" ); // MX20C implies CX
	}

} // end DcvLoadboardFeatures::SetSysCompatible()


////////////////////////////////////////////////////////////
// private: DcvLoadboardFeatures::SetPowerMonitorControls()
//
// Called on the singleton only

void DcvLoadboardFeatures::SetPowerMonitorControls(
	LB_TYPE lbType, IO_BIT dat, IO_BIT clk, IO_BIT sel)
{
	m_PowerMonitorIoBits[lbType].push_back(dat);
	m_PowerMonitorIoBits[lbType].push_back(clk);
	m_PowerMonitorIoBits[lbType].push_back(sel);

} // end DcvLoadboardFeatures::SetPowerMonitorControls()


////////////////////////////////////////////////////////////
// public: DcvLoadboardFeatures::HasPowerMonitors()
//

bool DcvLoadboardFeatures::HasPowerMonitors(LB_TYPE lbType)
{
	map<LB_TYPE, list<IO_BIT> >::iterator it;
	it = m_PowerMonitorIoBits.find(lbType);
	if (it != m_PowerMonitorIoBits.end())
	{
		return true;
	}
	return false;

} // end DcvLoadboardFeatures::HasPowerMonitors()



////////////////////////////////////////////////////////////
// public: DcvLoadboardFeatures::GetPowerMonitorControls()
//

bool DcvLoadboardFeatures::GetPowerMonitorControls(
	LB_TYPE lbType, IO_BIT &dat, IO_BIT &clk, IO_BIT &sel)
{
	map<LB_TYPE, list<IO_BIT> >::iterator type_iter;
	type_iter = m_PowerMonitorIoBits.find(lbType);
	if (type_iter == m_PowerMonitorIoBits.end())
	{
		dat = IO_BIT_0;
		clk = IO_BIT_0;
		sel = IO_BIT_0;
		return false;
	}
	list<IO_BIT> &bitList = (*type_iter).second;
	list<IO_BIT>::iterator bit_iter = bitList.begin();
	dat = (*bit_iter++);
	clk = (*bit_iter++);
	sel = (*bit_iter);
	return true;

} // end DcvLoadboardFeatures::GetPowerMonitorControls()


////////////////////////////////////////////////////////////
// private: DcvLoadboardFeatures::AddLoadboard()
//
// Each call adds the basic information for one loadboard
// to the lookup tables.
// Called on the singleton only

void DcvLoadboardFeatures::AddLoadboard(
	LB_TYPE lbType, string partNum, string descr, std::string sysTypeName)
{
	SetPartNumber(lbType, partNum);
	SetDescription(lbType, descr);
	if (sysTypeName.compare("UNKNOWN") != 0)
	{
		SetSysCompatible(lbType, sysTypeName);
	}

} // end DcvLoadboardFeatures::AddLoadboard()


////////////////////////////////////////////////////////////
// Lookup the board description for the specified lbType.
string DcvLoadboardFeatures::getDescription(LB_TYPE lbType)
{
	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	map<LB_TYPE, string>::iterator it;
	it = features->m_TypeToDescription.find(lbType);
	string desc;
	if (it != features->m_TypeToDescription.end())
	{
		desc = (*it).second;
		return desc;
	}
	printf("Unknown LB_TYPE value (%d) in DcvLoadboardFeatures::getDescription()", lbType);
	desc = string("Unknown LB_TYPE value in DcvLoadboardFeatures::getDescription()");
	return desc;
}

////////////////////////////////////////////////////////////
// Lookup the part number for the specified lbType.
string DcvLoadboardFeatures::getPartNum(LB_TYPE lbType)
{
	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	map<LB_TYPE, string>::iterator it;
	it = features->m_TypeToPartNum.find(lbType);
	string partNum;
	if (it != features->m_TypeToPartNum.end())
	{
		partNum = (*it).second;
		return partNum;
	}
	printf("Unknown LB_TYPE value (%d) in DcvLoadboardFeatures::getPartNum()", lbType);
	partNum = string("Unknown LB_TYPE value in DcvLoadboardFeatures::getPartNum()");
	return partNum;
}

////////////////////////////////////////////////////////////
// DcvLoadboardFeatures::getSystemDutIoLoadboards()
// Generate an ordered list of DutIoloadboards which are compatible
// with the specified system type, i.e. the head shape (square v.s. round).
// This is used by connect_ck to determine the order in which
// to ask for the list of loadboards to be used on the current run.

DcvLoadboardList *DcvLoadboardFeatures::getSystemDutIoLoadboards(const std::string sysTypeName)
{
	DcvLoadboardList *theList = new DcvLoadboardList();
	size_t count = sizeof(all_dutIoLoadboards)/sizeof(all_dutIoLoadboards[0]);
	for (size_t i = 0; i < count; i++)
	{
		LB_TYPE lbType = all_dutIoLoadboards[i];
		if (DcvLoadboardFeatures::IsSystemCompatible(lbType, sysTypeName))
		{
			theList->AddLoadboard(lbType);
		}
	}
	return theList;
}


////////////////////////////////////////////////////////////
// Lookup the LB_TYPE enum value for the specified part number.
LB_TYPE DcvLoadboardFeatures::getLbType(string partNum, string version)
{
	if (partNum.compare("unknown") == 0) {
		return LB_FOREIGN;
	}
    string partNumAndVersion(partNum + "-" + version);

	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	map<string, LB_TYPE>::iterator it;

	// First try part number and version, e.g. "974-0209-01";
	// if not found, try part number by itself, e.g. "974-0209"

	it = features->m_PartNumToType.find(partNumAndVersion);
	if (it == features->m_PartNumToType.end()) {
		it = features->m_PartNumToType.find(partNum);
	}

	LB_TYPE lbType = LB_FOREIGN;
	if (it != features->m_PartNumToType.end()) {
		lbType = (*it).second;
	}
	return lbType;
}


////////////////////////////////////////////////////////////
// Generic logging function for any board (loadboard or instrument),
// to print EEprom information to the DataViewer.
void LbLogHeader(signed int slot, const char *boardName, const StiFlashHeader &eeprom)
{
    char msg[512];
	msg[0] = '\0';
	if (slot != -1)
		sprintf(msg, "Slot %3d ", slot);
	if (boardName)
	{
		char nameMsg[512];
		sprintf(nameMsg, "%-12s ", boardName);
		strcat(msg, nameMsg);
	}

	char partVersRevMsg[512];
	sprintf(partVersRevMsg, "PartNumber: %s Version: %s Revision: %s",
		eeprom.GetPartNumber(),
		eeprom.GetBoardVersion(),
		eeprom.GetBoardRevision());
	strcat(msg, partVersRevMsg);

	// This code avoids printing Serial Numbers
	// which are all blanks(" "), all zeros("0"),
	// non-printable, or NULL
	const char *sn = eeprom.GetSerialNumber();
	if (sn && *sn && isalnum(*sn))
	{
		// Serial Number is non-null, non-empty,
		// and starts with an alphanumeric: a-zA-Z0-9
		// (therefore is not blank)
		BOOL printTheSerialNumber = FALSE;
		while (*sn)
		{
			// Serial Number is not printable: don't try
			if (!isprint(*sn)) {
				printTheSerialNumber = FALSE;
				break;
			}
			if (*sn++ != '0') {
				printTheSerialNumber = TRUE;
			}
		}
		if (printTheSerialNumber)
		{
			strcat(msg, " Serial#: ");
			strcat(msg, eeprom.GetSerialNumber());
		}
	}

    tester->DLogTestMessage(1, msg);

} // end LbLogHeader(slot, boardName, eeprom)


////////////////////////////////////////////////////////////
void LogLoadboardEEprom(const char *prefix, LB_TYPE whichLb, const StiFlashHeader *eeprom)
{
	if ( !eeprom) {
		return;
	}
	string description;
	BOOL printTheSerialNumber = FALSE;
	const char *sn = eeprom->GetSerialNumber();
	switch(whichLb)
	{
		case LB_NONE:
			tester->DLogTestMessage(0, "%-9s : None detected", prefix);
			return;

		default:
			description = DcvLoadboardFeatures::getDescription(whichLb);
#ifdef WIN32 //VKamenet_uclb 
			if (whichLb == LB_ASLX_UCLB && _stricmp(eeprom->GetBoardVersion(), "01") == 0)
				description = string("ASLx HV-UCLB Loadboard");
#endif //WIN32
	

			// This code avoids printing Serial Numbers
			// which are all blanks(" "), all zeros("0"),
			// non-printable, or NULL
			if (sn && *sn && isalnum(*sn))
			{
				// Serial Number is non-null, non-empty,
				// and starts with an alphanumeric: a-zA-Z0-9
				// (therefore is not blank)
				while (*sn)
				{
					// Serial Number is not printable: don't try
					if (!isprint(*sn)) {
						printTheSerialNumber = FALSE;
						break;
					}
					if (*sn++ != '0') {
						printTheSerialNumber = TRUE;
					}
				}
			}

			tester->DLogTestMessage(1, "%-9s : %s (%s) Version: %s Revision: %s%s%s",
				prefix,
				eeprom->GetPartNumber(),
				description.c_str(),
				eeprom->GetBoardVersion(),
				eeprom->GetBoardRevision(),
				(!printTheSerialNumber) ? "" : " Serial#: ",
				(!printTheSerialNumber) ? "" :  eeprom->GetSerialNumber());
			return;
	}
} // end LogLoadboardEEprom(prefix,lb,eeprom)


////////////////////////////////////////////////////////////
static int MX20CSlotToCXSlotTable[22]={0,1,2,3, 6, 7,8,14,15,16,19,20,21, 4,5,9,10,11,12,13,17,18};
//         CXSlotToMX20CSlotTable[22]={0,1,2,3,13,14,4, 5, 6,15,16,17,18,19,7,8, 9,20,21,10,11,12};

int MX20CSlotToCXSlot(int InstSlot)
{
	if ((InstSlot >= 0) && (InstSlot <= 21)) {
		return MX20CSlotToCXSlotTable[InstSlot];
	}
	return InstSlot;
}

int CXSlotToMX20CSlot(int loadboard_slot)
{
	for (int i = 0; i <= 21; i++)
	{
		if (MX20CSlotToCXSlotTable[i] == loadboard_slot)
			return i;	
	}
	return loadboard_slot;
}

// get corresponding Loadboard slot number (any system type)
int instrumentSlotToLbSlot(UINT backplane_slot)
{
	int lb_slot;
	const std::string &sysTypeName(GetSysTypeName());
	if (sysTypeName.compare("MX20C") == 0)
	{
		lb_slot = MX20CSlotToCXSlot(backplane_slot);
	} else {
		lb_slot = backplane_slot;
	}
	return lb_slot;
}

// Convert a loadboard slot to an Instrument slot (any system type)
static int LbSlotToInstrumentSlot(UINT lbSlot)
{
	int InstSlot;
	const std::string &sysTypeName(GetSysTypeName());
	if (sysTypeName.compare("MX20C") == 0)
	{
		InstSlot = CXSlotToMX20CSlot(lbSlot);
	} else {
		InstSlot = lbSlot;
	}
	return InstSlot;
}


////////////////////////////////////////////////////////////
// Generic function for Simple linear regression.
// Commonly used to compute gain and offset
void ComputeLinearRegression(const double *x_array, const double *y_array, const int num_xy, double *gain_result, double *offset_result)
{
    double   sumX = 0.0;                        // sum of x
    double   sumXX = 0.0;                       // sum of x**2
    double   sumXY = 0.0;                       // sum of x * y
    double   sumY = 0.0;                        // sum of y
  //double   sumYY = 0.0;                       // sum of y**2

    int n = num_xy;
    for (int p = 0; p < n; p++)
    {
        double x = x_array [p];
        double y = y_array[p];
        sumX  += x; 
        sumXX += x * x;
        sumXY += x * y;
        sumY  += y;
      //sumYY += y * y;
    }

    if (gain_result)
      *gain_result   = (n*sumXY - sumX*sumY) / (n*sumXX - sumX*sumX);
    if (offset_result)
      *offset_result = (sumY*sumXX - sumX*sumXY) / (n*sumXX - sumX*sumX);

} // end ComputeLinearRegression()


////////////////////////////////////////////////////////////
// Generic function to compute Standard Deviation, aka STDDEV, STDEV, or sigma.
void ComputeMeanAndStddev(double *samples, signed int numSamples, double *mean, double *stdDev)
{
  double average = samples[0];
  double sigma   = 0.0;
  if (numSamples > 1)
  {
    double total = 0.0;
    int x;
    for (x = 0; x < numSamples; x++)
    {
      total += samples[x];
    }
    average = total / numSamples;

    double sumSquareDeviation = 0.0;
    for (x = 0; x < numSamples; x++)
    {
      double deviation = samples[x] - average;
      sumSquareDeviation += (deviation * deviation);
    }
    sumSquareDeviation /= (numSamples-1);
    sigma = sqrt(sumSquareDeviation);
  }
  *mean   = average;
  *stdDev = sigma;

} // end ComputeMeanAndStddev()


////////////////////////////////////////////////////////////
// Generic check for minimum Loadboard revision
//
// Assumes the Loadboard revision string is coded as a decimal number ("06"),
// not an ascii string as used on instruments ("CA")
//
static BOOL LbCheckRevision(const char *lbName, const StiFlashHeader &eeprom, UINT minRevision)
{
	const char *revisionString = eeprom.GetBoardRevision();
	UINT lbRev = atoi(revisionString);
	BOOL validRevision = (lbRev >= minRevision);
	if (!validRevision)
	{
		tester->DLogTestMessage(1, "%s Revision \"%s\" (%u) is not valid, minimum revision is %u",
			lbName, revisionString, lbRev, minRevision);
		return FALSE;
	}
	return TRUE;
}


////////////////////////////////////////////////////////////
// Initialize_CX_ILB() sets the pin selections to "high speed"
// for all DSP-specific slots on the LB_CX_ILB loadboard.
// See schematic 912-0209-00 rev 5, pages 6..11 and 15.
//
// The LB_SUPPORT_HS_SLOT_SEL register controls signals HS_SLOT_6
// through HS_SLOT16, which are outputs of the FPGA on page 15.
//
// These signals control multiple slot-specific switches and mux'es,
// see signal HS_SLOT_6 on schematic page 6.
//
// If the CX_ILB_LB is not installed,
// silently returns FALSE.
//
// If an old-rev LB_CX_ILB is being used on a tester
// with at least one high-speed AWG or Digitizer,
// prints a message and returns FALSE

static BOOL Initialize_CX_ILB(void)
{
	LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
	if (lbType != LB_CX_ILB) {
		return FALSE;
	}

	// loop through the loadboard slots which support Awg's and Dig's,
	// determine which Awg/Dig instruments use the HS pin assignments,
	// and set the bits in muxSelectWord to closed the Hi/Lo relays
	// for each high-speed slot
	const UINT    NUM_DSP_INST = 6;
	const UINT    DSP_SLOTS[NUM_DSP_INST] = {6,7,8,14,15,16};
	STEPREG muxSelectWord = 0;
	for (UINT i=0; i<NUM_DSP_INST; i++)
	{
		int lbSlot = DSP_SLOTS[i];
		int InstSlot = LbSlotToInstrumentSlot(lbSlot);
		TESTHEAD_SLOT_TYPE InstType = StiIDriver::GetBoardType(InstSlot);
		switch (InstType) {
			case TH_SLOT_AWGHSB: // High-speed pin assignments
			case TH_SLOT_DIGHSB:
				muxSelectWord |= (1<<i);
				break;
			case TH_SLOT_AWGHR:  // Low-speed pin assignments
			case TH_SLOT_DIGHR:
				break;
			default:             // All other instruments N/A
				break;
		}
	}

	int revision = DcvLoadboardInterface::GetRevision();
	if ((muxSelectWord != 0) && (revision < LB_SUPPORT_HS_REV))
	{
		// let user know that INTERCONNECT loadboard rev and DIGHS cannot
		// coexist on test system
		string desc    = DcvLoadboardFeatures::getDescription(LB_CX_ILB);
		string partNum = DcvLoadboardFeatures::getPartNum(LB_CX_ILB);
        
		tester->DLogTestMessage(1,
			"Hardware conflict: %s (%s) Revision %d -CANNOT- be used with High Speed DSP",
			partNum.c_str(), desc.c_str(), revision);

		tester->DLogTestMessage(1, "Use %s Revision %d or higher",
			partNum.c_str(), LB_SUPPORT_HS_REV);
		return FALSE;
	}
	if (revision >= LB_SUPPORT_HS_REV)
	{
		// set analog multiplexers according to instruments in slots
		sba->WriteDutBusRegister(LB_SUPPORT_HS_SLOT_SEL, muxSelectWord);
	}
	return TRUE;
}


////////////////////////////////////////////////////////////
// DcvLoadboardInterface::CheckLoadboardCompatibility()
//
// Returns true if the installed loadboard is on the requested list;
// otherwise returns false.
//
// Checkers (except connect_ck) call this with the list
// of loadboards which are compatible with the checker,
// by calling DcvLoadboardInterface::IsInstrumentCompatible(slot);
//
// Diags which insist on LB removal should call "AskForLoadboard()"
// with LB_NONE. LB_NONE means the loadboard should be removed.
//
////////////////////////////////////////////////////////////
//
// Normal usage:
//   * The diag has called DcvLoadboardInterface::Initialize()
//     before calling this function.
//
//   * If one of the requested loadboards is already installed.
//     No messages are displayed. (returns true)
//
//   * If some other, recognized DCV loadboard is installed
//     Prints the Detected: v.s. Expected: list. (returns false)
//
// Abnormal usage:
//   * If the loadboard/eeprom is not already initialized,
//     - Prints a message about missing initialization, and
//     - calls DcvLoadboardInterface::Initialize(), which
//       - reads the loadboard eeprom(s)
//       - prints the loadboard part number and serial number,
//       - prints the loadboard description, including 
//         "Not detected" for LB_NONE, and
//         "Unrecognized Loadboard" for LB_FOREIGN
//       - prints the Centaur adapter (if any) part number,
//         serial number, and description
//       - Initializes the loadboard hardware and chicklets.
//       - and then returns to normal usage.
// Notes:
//  * If this function returns TRUE, the caller can determine
//    which of the DcvLoadboardList is actually installed, by:
//    LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
//
//  * To enforcing order is critical, call this
//    function for one loadboard at a time.
//
//  * Since the loadboard list is filtered for system-compatibility,
//    the acceptableList can include impossible loadboards,
//    such as round loadboards on square heads.
//    Loadboards which are not system-compatible
//    are not included in the list of expected loadboards.
//
////////////////////////////////////////////////////////////


bool DcvLoadboardInterface::CheckLoadboardCompatibility(DcvLoadboardList &acceptableList)
{
	LB_TYPE lbType = GetLoadboardType();
	DcvLoadboardInterface *lb_interface = create();

	bool powerOK = lb_interface->AskForDutSitePower();
	if (!powerOK) {
		return false; // Dut Site Power is still off (request cancelled)
	}

	// Reads the Eeprom's if they have not already been read.
	// Also re-reads the Eeprom's after Dut Site Power interruption
	if ( !lb_interface->m_initialized || (lbType == LB_FOREIGN))
	{
		Initialize(); // Reads the Loadboard and Centaur Adapter Eeprom's
		lbType = GetLoadboardType();
	}

	bool loadboardOK = acceptableList.isOnList(lbType);
	if (loadboardOK) {
		// One of the requested Loadboards is already installed
		return true;
	}

	StiFlashHeader *eeprom = GetLoadboardEEprom();
	tester->DLogTestMessage(0, "Loadboard Compatibility check:");
	LogLoadboardEEprom("Loadboard", lbType, eeprom);

	////////////////////////////////////////////////////////
	// Print the list of optional LB's, as follows:
	// Expected: 974-0001 (CX Interconnect Loadboard)
	//       or: No Loadboard (Remove Loadboard)
	// Incompatible loadboards are not shown

	const std::string &sysTypeName(GetSysTypeName());
	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	DcvLoadboardList::iterator it = acceptableList.begin();
	const char *prefix = "Expected";
	while (it != acceptableList.end())
	{
		LB_TYPE lb = (*it++);
		bool sysCompatible  = features->IsSystemCompatible(lb, sysTypeName);
		if (!sysCompatible) {
			continue;
		}
		string desc    = features->getDescription(lb);
		string partNum = features->getPartNum(lb);

		tester->DLogTestMessage(0, "%9s : %s (%s)", prefix, partNum.c_str(), desc.c_str());
		prefix = "or";
	}
	////////////////////////////////////////////////////////

	return false;

} // end DcvLoadboardInterface::CheckLoadboardCompatibility()


////////////////////////////////////////////////////////////
// DcvLoadboardInterface::AskForLoadboard()
//
// This functions asks the user to install any one of a list
// of loadboards.
// SPR 125652: Installation is interactive on all systems except DX,
// where changing the loadboard requires a system restart.
//
// Loadboards which are not compatible with the current system type
// are silently removed from the list when asking,
// i.e. this function will not ask to put a square loadboard
// on a round head.
//
////////////////////////////////////////////////////////////
// This overload supports the "orderedRequest" feature, which is intended
// for connect_ck only. All other checkers, cals, and verifies should call
// one of the the other overloads, which have only one parameter.
// SPR 125652: "orderedRequest" is ignored on DX
//
// When parameter "orderedRequest" is true, the function
// asks for them to be installed in the order listed,
// and prompts if the first loadboard is not installed.
// Connect_ck uses this to encourage the operator to use
// the loadboards in the same order, every time.
//
// When parameter "orderedRequest" is false, the function
// does not issue any question at all, if any of the loadboards
// has already been already installed.  Cals and verifies use this,
// for cases where the loadboards are equally acceptable.
//
////////////////////////////////////////////////////////////
//
// Notes:
//  a) (SPR 125506) Added parameter orderedRequest and isFirst.
//     so that loadboards can be installed out of order,
//     with no prompt and no complaint.
//  b) After calling this function, the caller can use
//     output parameter "isFirst" to determine if the ordering
//     has been honored, and the caller can determine
//     exactly which loadboard was installed, by calling
//     DcvLoadboardInterface::GetLoadboardType()
//  c) To enforcing order is important, ask for the LB's
//     one at a time (an overload is available, see below).
//  d) If "cancel" is selected, this function returns false,
//     even if one of the requested loadboards has been
//     installed (i.e. while the dialog box was open).
//  e) Initialization occurs for all recognized loadboards,
//     even if the loadboard is not on the requested list,
//     and even if the request is cancelled.
//
////////////////////////////////////////////////////////////

bool DcvLoadboardInterface::AskForLoadboard(DcvLoadboardList &acceptableList, bool orderedRequest, bool &isFirst)
{
	if (tester->IsEmulating()) // for sim always return true so that the test can run in sim.
		return true;

	// For now there is nothing to do on a Phx system. The Lbrd is not yet supported.
	// The loadboard has already been checked by the SMC+ on the Xseries and Phx systems just return true allowing the SMC+ to controll this.
	//
	const std::string &sysTypeName(GetSysTypeName());
	const std::string &sysConfiguratorName(GetSysConfiguratorName());
	if (sysConfiguratorName.compare("PHX") == 0) {
		return true;
	}
	if (sysConfiguratorName.compare("Xseries") == 0) {
		return true;
	}

	// Check for empty acceptableList
	int numAcceptable = acceptableList.size();
	if (numAcceptable == 0) {
		// - can't complain about mismatches
		// - can't prompt for installation
		tester->DLogTestMessage(1, "  Checker Error: AskForLoadboard() has missing parameter");
		return false;
	}

	DcvLoadboardList::iterator it;
	DcvLoadboardFeatures  *features = DcvLoadboardFeatures::create();
	if (sysTypeName.compare("DX") == 0) {
		orderedRequest = false; // SPR 125652
	}

	LB_TYPE lb = LB_NONE;
	DcvLoadboardList askForList;
	for (it = acceptableList.begin(); it != acceptableList.end(); it++)
	{
		lb = (*it);
		bool sysCompatible  = features->IsSystemCompatible(lb, sysTypeName);
		if (sysCompatible) {
			// SPR 128540
			// Don't put LB_EX_UILB on the "ask for" list, if the system has PECHS.
			// (it will be accepted anyway, since it's on the acceptableList)
			if (lb == LB_EX_UILB) {
				// SPR 134617 - Count the HS slots, not the channels per board
				StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
				int num_PECHS = testerConfig->GetInstrumentSet().CountSlotType(TH_SLOT_PECHS);
				if (num_PECHS)
					continue;
				int num_HSIO  = testerConfig->GetInstrumentSet().CountSlotType(TH_SLOT_HSIO);
				if (num_HSIO)
					continue;
			}
			askForList.AddLoadboard(lb);
		}
	}

	// Check the request list for system-compatibility
	int lbCount = askForList.size();
	if (lbCount == 0) {
		// no system-compatible loadboards on the list,
		// can't prompt for installation
		tester->DLogTestMessage(1, "  Warning: AskForLoadboard() has no system-compatible loadboards");
		askForList = acceptableList;
		lbCount = askForList.size();
		return true;		// There are no compatable loadboards so return with a true.
	}

	// Infinite loop until loadboard is installed (break;) or cancelled
	bool cancelled = false;
	bool ignoreOrder = !orderedRequest;
	while (!cancelled)
	{
		// Check the current loadboard without (re-)reading the eeprom.
		DcvLoadboardInterface *lb_interface = create();
		LB_TYPE installedLb = lb_interface->GetLoadboardType();
		if ( !lb_interface->m_initialized || (installedLb == LB_FOREIGN))
		{
			// Read the Loadboard and Centaur Adapter Eeprom's
			// Note: Initialize() asks for Dut Site Power,
			// but gives up if the power-on request is cancelled.
			Initialize();
			if (sba->IsDutSiteOff())
			{
				cancelled = true;
				break; // from "while (!cancelled)"
			}
			installedLb = lb_interface->GetLoadboardType();
		}

		bool isOnTheList = lb_interface->CheckLoadboardCompatibility(acceptableList);
		if (isOnTheList)
		{
			// An acceptable loadboard is already installed, no need to ask for one
			bool firstIsInstalled = askForList.isFirst(installedLb);
			if (installedLb == LB_EX_UILBII) {
				// SPR 134617.  We want to allow looping on connect_ck,
				// with no "install loadboard" prompt,
				// and no "non-standard order" message.
				// on older (non-PECHS) EX's, using the LB_EX_UILBII (UILB2)
				// even though EX_LB_UILB(= UILB1) is the preferred loadboard.
				// Algorithm:
				// No prompt is issued when UILB1 is preferred, and
				// UILB2 is also acceptable, and UILB2 is installed.
				bool UilbIsPreferred = askForList.isFirst(LB_EX_UILB);
				firstIsInstalled |= UilbIsPreferred;
			}
			if (firstIsInstalled || (ignoreOrder))
			{
				// "isFirst" tells Connect_ck to skip the "not in preferred order" message.
				isFirst = firstIsInstalled;
				// This "break" skips the "install loadboard" question.
				break; // from "while (!cancelled)"
			}
		}

		if (sysTypeName.compare("DX") == 0)
		{
			// SPR 125652: Installation is non-interactive on DX,
			// issue a warning and accept any loadboard.
			// The incompatibility message has already been printed.
			tester->DLogTestMessage(0, "Incorrect loadboard: (ignored on DX)");
			isFirst = true;
			break; // from "while (!cancelled)"
		}

		ignoreOrder = true; // SPR 125543 - Tolerate installation order after first query

		char prompt_buff[2048];
		if ((lbCount == 1) && (lb == LB_NONE))
		{
			snprintf(prompt_buff, sizeof(prompt_buff),
				"Please remove the loadboard as follows:\n"
				"  - Turn Dut Site Power Off\n"
				"  - Remove Loadboard\n"
				"  - Turn Dut Site Power On\n"
				"Use (OK) to continue or (Cancel) to abort the diagnostic");
		}
		else
		{
			if (lbCount == 1) {
				strcpy(prompt_buff, "Please install the loadboard as follows:\n");
			}
			else {
				strcpy(prompt_buff, "Please install one of the following loadboards.\n");
				if (orderedRequest) {
					strcat(prompt_buff, "The preferred order is shown below.  ");
				}
				strcat(prompt_buff, "To install:\n");
			}

			strcat(prompt_buff, "  - Turn Dut Site Power Off\n");

			const char *installOr = "- Install";
			for (it = askForList.begin(); it != askForList.end(); it++)
			{
				LB_TYPE lb = (*it);
				string desc    = features->getDescription(lb);
				string partNum = features->getPartNum(lb);
				char line_buff[256];
				snprintf(line_buff, sizeof(line_buff),
					"  %9s: %s (%s)\n", installOr, partNum.c_str(), desc.c_str());
				strcat(prompt_buff, line_buff);
				installOr = "or";
			}

			strcat(prompt_buff,
				"  - Turn Dut Site Power On\n");
			strcat(prompt_buff,
				"Use (OK) to continue or (Cancel) to skip loadboard installation");
		}

		// Ideally, we need to flush the datalog buffers before opening the prompt box,
		// to keep the prompt message from interleaving itself
		// with the DLogTestMessages() which were sent by previous code.
		// Waiting for a few milliseconds seems to fix the problem.
		// (200mS is short compared to reading a dialog box)
		tester->DLogTestMessage(1, "");
		sba->WaitmSec(200);

		int result = tester->PromptBox(prompt_buff, PB_OKCANCEL);
		tester->DLogTestMessage(1, "");

		// Assume the operator turned the Dut site (= loadboard) power off,
		// in which case re-reading the eeprom is necessary.
		lb_interface->m_initialized = false;

		if (sba->IsDutSiteOff())
		{
			bool powerOK = lb_interface->AskForDutSitePower();
			cancelled = !powerOK;
			if (cancelled) {
				break; // from "while (!cancelled)"
			}
		}

		cancelled = (result != PBR_OK);
		if (cancelled) {
			if (!sba->IsDutSiteOff()) {
				lb_interface->Initialize();
			}
			break; // cancelled
		}

	} // end while (!cancelled)

	tester->DLogTestMessage(1, "");
	return !cancelled;

} // end DcvLoadboardInterface::AskForLoadboard()

////////////////////////////////////////////////////////////
// AskForLoadboard()
//
// This is an overload of the above,
// which has the ability to requests one or multiple loadboards,
// but with no option to request a specific installation order.
//
// All cals, and verifies, and checkers (except connect_ck)
// should call this method.

bool DcvLoadboardInterface::AskForLoadboard(DcvLoadboardList &acceptableList)
{
	bool orderedRequest = false;
	bool isFirst        = true;
	return DcvLoadboardInterface::AskForLoadboard(acceptableList, orderedRequest, isFirst);

} // end DcvLoadboardInterface::AskForLoadboard()

////////////////////////////////////////////////////////////
// AskForLoadboard()
//
// This is an overload of the above, which requests exactly
// one loadboard, instead of a list of loadboards.
//
// Diags which insist on LB removal should call this method
// with LB_NONE. LB_NONE means the loadboard should be removed.

bool DcvLoadboardInterface::AskForLoadboard(LB_TYPE requestedLB)
{
	DcvLoadboardList lbList;
	lbList.push_back(requestedLB);
	return DcvLoadboardInterface::AskForLoadboard(lbList);

} // end AskForLoadboard(LB_TYPE)


////////////////////////////////////////////////////////////
// DcvLoadboardInterface::AskForDutSitePower()
//
// This function re-synchronizes the software v.s. hardware state
// after a Dut Site Power loss (e.g. switch has been turned off and on).
//
// Algorithm:
//   If Dut Site Power is on,
//      (a) and there has been an interruption detected by the SBA,
//          - notify the drivers to restore hardware state, and
//          - return -1 (-1 == power has been restored)
//      (b) and there was no interruption detected by the SBA,
//          no re-sync is needed,
//          silently return 1 (1 == power ok)
//
//   If the Dut Site Power is off,
//      (c) and the system does not have a Dut Site Power switch (i.e. DX)
//          - complain that the power is off
//          - return 0 (0 == power off)
//      (d) and the system has a Dut Site Power switch,
//          - ask for power to be restored,
//          - keep asking until either the power is restored
//            or the request is cancelled, or both.
//      (e) if the power has been restored,
//          - notify the drivers to restore hardware state, and
//          - return -1 (-1 == power has been restored)
//      (f) return 0 (0 == power off)
//
// Side effects, if a power off/on cycle is detected:
//   - notify the drivers to restore hardware state, and
//   - clear member "m_initialized" to false (uninitialized)
//     which triggers a re-read of the loadboard eeprom.
//
// Cancelling has no effect if the power has also been restored.
//
// Note: return codes from CheckForDutSitePowerCycle() are:
//   0 = Dut Site or Testhead power is currently off.
//       The 0 return value makes no distinction between
//       systems with no Dut Site Power switch - See (c)
//       and a request cancelled. See (f).
//   1 = No Interruption in power has been detected.  See (b).
//  -1 = Power was off, but is on again, (see side-effects)
//       The -1 return value makes no distinction between
//       a latched, previous power-off/power-on cycle - See (a),
//       vs. restored currently off and restored on request. See (e)
//  -2 = Bus fault ... (restart tester required)
//
////////////////////////////////////////////////////////////

bool DcvLoadboardInterface::AskForDutSitePower(void)
{
	// For now there is nothing to do on a Phx system. The Lbrd is not yet supported.
	const std::string &sysTypeName(GetSysTypeName());
	const std::string &sysConfiguratorName(GetSysConfiguratorName());
	if (sysConfiguratorName.compare("PHX") == 0) {
		return true;
	}
  
	DcvLoadboardInterface *lb_interface = create();

	int powerCycle = 1; // No interruption
	if ( !tester->IsEmulating()) {
		powerCycle = CheckForDutSitePowerCycle();
	}

	if (powerCycle == 1) {
		return true; // No interruption
	}
	lb_interface->m_initialized = false; // This is the "side effect".
	if (powerCycle == -1) {
		return true; // Power was off but was previously restored
	}

	// DX does not have a Dut Site Power switch
	// (can't get here unless a cable is disconnected).
	bool hasPowerSwitch = (sysTypeName.compare("DX") != 0);
	if (!hasPowerSwitch)
	{
		DCV::GenericDlog::DLogAbortMessage(0,0,0, "ABORTING", "Dut Site Power is off");
		return (powerCycle != 0); // See (c)
	}

	// Dut Site Power is off,
	// See (d) the system has a Dut Site Power switch,
	//   - ask for power to be restored,
	//   - keep asking until either the power is restored
	//     or the request is cancelled, or both.

	while (powerCycle == 0)
	{
		tester->DLogTestMessage(1, "");
		sba->WaitmSec(200);

		char prompt_buff[2048];
		snprintf(prompt_buff, sizeof(prompt_buff),
			"Please Turn Dut Site Power On\n"
			"Use (OK) to continue or (Cancel) to abort the diagnostic");
		int result = tester->PromptBox(prompt_buff, PB_OKCANCEL);

		tester->DLogTestMessage(1, "");

		powerCycle = CheckForDutSitePowerCycle();
		if (abs(powerCycle) == 1) {
			return true; // Power was off but has been restored
		}

		if (result != PBR_OK)
		{
			// At this point, possible powerCycle values are:
			//   0 = Dut Site or Testhead power is currently off.
			//  -2 = Bus fault ... (restart tester required)
			return false; // Cancelled and power is still off
		}

	} // end while (powerCycle == 0)
	
	return false;

} // end DcvLoadboardInterface::AskForDutSitePower()


////////////////////////////////////////////////////////////
// LbSupportDspSlotEnable() connects Ovi 2, channels 1..5,
// to the 5 loadboard circuits for the specified DSP slot.
//
// This function is for the LB_CX_ILB only,
// see schematic 912-0209-00 rev 5, page 14 and 15.
//
// The LB_SUPPORT_SLOT_SLOT register is in the FPGA on page 15.
// This register controls the signals labelled SLOT_A0/A1/A2
// and SLOT_EN. These signals connect to U33..U37 on page 14,
// which routes the OVI channel through the "D" pin
// to one of the S1 to S8 connections.
// This function implements S1 to S6 only.
//
// This function also calls Initialize_CX_ILB(),
// see the description of that function, above.

void LbSupportDspSlotEnable(UINT InstSlot)
{
	LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
	if (lbType != LB_CX_ILB) {
		// Don't write to arbitrary registers
		return;
	}

    BOOL cx_ilb_init = Initialize_CX_ILB();
	if (!cx_ilb_init) {
		// high-speed AwgHs/DigHs on old-rev LB_CX_ILB.
		return;
	}

	STEPREG	address =    0;
	STEPREG	enable = 0x08;
	int lbSlot = instrumentSlotToLbSlot(InstSlot);
	switch (lbSlot) {
		case 6:  address = 0; break;
		case 7:  address = 1; break;
		case 8:  address = 2; break;
		case 14: address = 3; break;
		case 15: address = 4; break;
		case 16: address = 5; break;
		default: enable  = 0; break;
	}
	STEPREG muxSelWord = address | enable;
	sba->WriteDutBusRegister(LB_SUPPORT_SLOT_SEL, muxSelWord);
    
}


void LbSupportDspSlotDisable(void)
{
	LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
	if (lbType != LB_CX_ILB) {
		return; // Don't write to arbitrary registers
	}

	// clear enable bit and select S0 on mux
	sba->WriteDutBusRegister(LB_SUPPORT_SLOT_SEL,0x00);
}


// TBD: Needs a comment telling the purpose of this array
//
// Example/Guess:
// hvlb_cpld_reg[] stores a software copy of the last values written
// to the LB_DCTM_HVLB hardware (cpld chip).
// Whenever a register changes, that element of the array is changed first,
// and then the entire array is written to the loadboard.
//
// TBD: This array initialization does not re-occur each time the test is run;
// it needs to be re-initialized in DcvLoadboardInterface::HwInactivate(),
// which should also write the values to the hardware,
// perhaps by some kind of hardware reset

static unsigned short hvlb_cpld_reg[24] =
   { 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// Set all Loadboard relays open.
// This re-establishes software control after uncontrolled exit.
static void dctm_hvlb_init()
{
	unsigned short initValues[24] = 
		{ 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	memcpy(hvlb_cpld_reg, initValues, sizeof(hvlb_cpld_reg));

	// TBD: why is this loop not starting at zero?
	for (HVLB_SWITCHES i = HVLB_EXT_TRIG_J1B; i < HVLB_SWITCHES_END; i++) {
		DcvLoadboardInterface::open_switch(i);
	}
}

static unsigned short hclb_cpld_reg[16] =
   { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// Set all Loadboard relays open.
// This re-establishes software control after uncontrolled exit.
static void dctm_hclb_init()
{
	unsigned short initValues[16] = 
		{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	memcpy(hclb_cpld_reg, initValues, sizeof(hclb_cpld_reg));

	for (HCLB_SWITCHES i = HCLB_SEL_CRB1; i < HCLB_SWITCHES_END; i++) {
		DcvLoadboardInterface::open_switch(i);
	}
}


/////////DcvLoadboardInterface Functions ///////////////////

// This is the static pointer to the singleton.
DcvLoadboardInterface* DcvLoadboardInterface::m_currentLoadboard;

// Constructor calls the constructor for all member objects,
// in each of the multiple instances (including the singleton),
// however the member objects are only used in the singleton.
// Each member method calls create() to access singleton data.
DcvLoadboardInterface::DcvLoadboardInterface()
	: m_initialized(false)
	, m_loadbrdType(LB_FOREIGN)
	, m_loadbrdRevision(0)
	, m_loadbrdEEprom()
	, m_adapterType(LB_NONE)
	, m_adapterEEprom()
	, m_ChickletZero(0)
	, m_Chicklet32(32)              // SPR 132538
{
	// Nothing to do
}

DcvLoadboardInterface::~DcvLoadboardInterface()
{
	// Empty destructor so caller can make multiple instances;
	// destroying them intentionally does not delete the singleton.
}

// Instantiate the singleton
DcvLoadboardInterface* DcvLoadboardInterface::create(void)
{
	if(!m_currentLoadboard)
	{
		m_currentLoadboard = new DcvLoadboardInterface();
	}  
	return m_currentLoadboard;
}


////////////////////////////////////////////////////////////
// Simple function to fill in the fields of an eeprom header.
// Pass NULL or "" for any field to be unchanged.
static void LbSetEeprom(
	StiFlashHeader *eeprom,
	const char *pn,
	const char *vers,
	const char *rev,
	const char *sn)
{
	if (!eeprom) { return; }
	if (pn   && *pn  ) { eeprom->SetPartNumber(pn);     }
	if (vers && *vers) { eeprom->SetBoardVersion(vers); }
	if (rev  && *rev ) { eeprom->SetBoardRevision(rev); }
	if (sn   && *sn  ) { eeprom->SetSerialNumber(sn);   }
}

////////////////////////////////////////////////////////////
// Reads the eeprom, looks up the part number, and saves
// the LB_TYPE in the singleton, for subsequent retrieval
// by DcvLoadboardInterface::GetLoadboardType()
//
// Side effects
//   * reads the loadboard eeprom
//   * initializes the loadboard hardware (if recognized)
//
void DcvLoadboardInterface::Initialize(void)
{
	// For now there is nothing to do on a Phx system. The Lbrd is not yet supported.
	const std::string &sysConfiguratorName(GetSysConfiguratorName());
	if (sysConfiguratorName.compare("PHX") == 0) {
		return;
	}

	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	DcvLoadboardInterface *lb_interface = create();
	lb_interface->m_initialized = false;
	bool powerOK = lb_interface->AskForDutSitePower();
	if ( !powerOK) {
		return;
	}

	////////////////////////////////////////////////////////
	// Centaur adapters:
	//
	// Adapter 974-1013 (912-1013) has no eeprom, and no wiring for FX_TMP/TMBD3.
	// Adapter 974-1112-00 has a main eeprom, and no wiring for FX_TMP/TMBD3.
	// Adapter 974-1112-01 (912-1112-01F02) adds FX_TMP/TMBD3, plus a switch
	// for main/aux eeprom, because some customers built their loadboards
	// with the eeprom on main, and others used aux. The adapter's main/aux switch
	// makes it compatible with both customer loadboards. Running connect_ck
	// should not require changing the adapter's main/aux switch setting.
	////////////////////////////////////////////////////////

	////////////////////////////////////////////////////////
	// Centaur loadboards:
	//
	// Loadboards 974-1015-NN-DA and 974-1016-NN-DA (912-1015-02F04AA1 and 912-1016-02F03AA1)
	// have a switch for aux/main eeprom, which allows them to work with the adapter main/aux
	// switch in either position (loadboard must be set to the opposite of the adapter).
	// Revisions prior to -DA have no wiring for FX_TMP. Version numbers "-NN-" in the
	// loadboard part number denotes chicklet configurations in the BOM, such as "-01-"
	// and "-02-" (version numbers can continue to be disregarded in connect_ck).
	////////////////////////////////////////////////////////

	////////////////////////////////////////////////////////
	// What to do about the missing eeprom on 974-1013?
	// Since Centaur loadboards require an adapter in order to connect, presence of
	// a Centaur adapter can be assumed if reading either one of the loadboard eeproms
	// (main or aux) successfully detects either 974-1015 or 974-1016.
	// So if there is a 974-1015 or 974-1016 eeprom but no adapter eeprom,
	// the code assumes it is a 974-1013, with version, rev, and serial number unknown.
	////////////////////////////////////////////////////////

	////////////////////////////////////////////////////////
	// Valid loadboard/adapter combinations:
	//             Loadboard                      Adapter
	//   ----------------------------   ------------------------------
	//   main = Non-centaur Loadboard   aux  = (not read)
	//   main = no loadboard            aux  = 1112
	//   main = centaur 1015 or 1016    aux  = 1112
	//   main = centaur 1015 or 1016    aux  = no eeprom (assume 1013)
	//
	//   aux  = Non-centaur Loadboard   main = don't care
	//   aux  = centaur 1015 or 1016    main = 1112
	//   aux  = no loadboard            main = 1112
	//   aux  = centaur 1015 or 1016    main = no eeprom (assume 1013)
	////////////////////////////////////////////////////////

	////////////////////////////////////////////////////////
	// Connect_ck should decide whether to run the TMBD3 tests as follows:
	// Adapter 974-1013 (failure to read eeprom) should always skip the TMBD3 tests.
	// Adapter 974-1112-00 (= version 0) should always skip the TMBD3 tests.
	// Adapter 974-1112-01 (= version 1) or higher should make an additional check
	// for the loadboard revision:
	// Loadboard 974-1015 and 974-1016 should skip the TMBD3 tests
	// on revisions lower than -DA
	// All skip conditions should give a message telling why.
	////////////////////////////////////////////////////////

	////////////////////////////////////////////////////////
	// The part numbers and serial numbers are printed
	// for debugging. Also which EEProm (AUX/MAIN).
	
	StiFlashHeader  centaurAdapt1; // Fake eeprom for 974-1013, which doesn't have one.
	LbSetEeprom(&centaurAdapt1, "974-1013", "00", "00", "00000000");

	StiFlashHeader *loadbrdEEprom = NULL;
	StiFlashHeader *adapterEEprom = NULL;
	// Temporary variables to facilitate debugging
	bool foundCentaurLoadbrd = false;
	bool foundCentaurAdapter = false;

	StiFlashHeader  mainEEprom; // Constructor initializes to 000-0000
	STISTATUS mainStatus = STISTATUS_ERROR;
	if ( !tester->IsEmulating())
	{
		Core::Resource lbrdHandlers("LoadBoardHandler");
		// Issue redetection to the loadboard handler.
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);
		{
			// Redetect, in case the loadboard(s) were changed recently
            CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
            CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());
			Core::Instrument *inst(&hwIf.getHandler());
			CommonSys::LoadBoardHandler *handler(dynamic_cast<CommonSys::LoadBoardHandler*>(inst));
			handler->initialize(hwc);
		}

        // Must get new loadboard reference AFTER the redetect.
        CommonSys::LoadBoard &loadBoard = static_cast<CommonSys::LoadBoard &>(lbrdHandlers.getFirstResourceItem().getInstrument());
        CommonSys::LoadBoard::HwInterface &hwIf(loadBoard.getHwInterface());
		if ( hwIf.isLbrdPresent(hwc)) {
			Core::InstrumentId instId(loadBoard.getId());
			mainEEprom.SetPartNumber(instId.partNum().c_str());
			mainEEprom.SetBoardVersion(instId.variationId().c_str());
			mainEEprom.SetBoardRevision(instId.revisionId().c_str());
			mainEEprom.SetSerialNumber(instId.serialNum().c_str());
			mainEEprom.SetSerialAlpha(instId.serialNum().c_str());
			mainEEprom.SetCompany(instId.parentName().c_str());
			mainStatus = STISTATUS_OK;
		}
	}

	lb_interface->m_loadbrdType = LB_NONE;
	lb_interface->m_adapterType = LB_NONE;
	if (mainStatus == STISTATUS_OK)
	{
        string lbPartNum = string(mainEEprom.GetPartNumber());
        string lbVersion = string(mainEEprom.GetBoardVersion());
		LB_TYPE lb = features->getLbType(lbPartNum, lbVersion);
		switch (lb) {

			case LB_DX_DC_UILB      :
			case LB_DX_AC_CAL:
			case LB_DPC_AC_CAL      :
			case LB_CX_ILB          :
			case LB_DPC_CHAN_JMP    :
			case LB_EX_UILB         :
			case LB_DPC_DRIVE_PV    :
			case LB_AMX_DC_ILB      :
			case LB_EX_AC_CAL       :
			case LB_EX_TPCAL        :
			case LB_EX_TPCAL2       :
			case LB_CX_TPCAL2       :
			case LB_EX_TPCAL3       :
			case LB_EX_FVLB         :
			case LB_EX_FVLB2        :
			case LB_CX_HVDP         :
			case LB_CX_UILB         :
			case LB_EX_UILBII       :
			case LB_UILB_DI  :
			case LB_DCTM_HVLB:
			case LB_DCTM_HCLB:

			case LB_ASLX_UILB:
			case LB_ASLX_UCLB:
			case LB_ASLX_AC_CAL:

			// Native RF loadboards
			// Some of these can't happen (no eeprom) but no harm in coding them:

			case LB_EX_RF_AUTO:
            case LB_EX_DRAGONRF_AUTOCAL:
            case LB_EX_DRAGONRF_HMMCAL:
			case LB_DMDX_DRAGONRF_AUTOCAL:
			case LB_DMDX_NIGHTHAWK:
			case LB_DMD_NIGHTHAWK:
			case LB_DMDX_CARDINAL_SRC_AND_NOISE_CAL:
			case LB_DMDX_CARDINAL_THRU_1_0DB:      
			case LB_DMDX_CARDINAL_RFSTD_A_OPEN:      
			case LB_DMDX_CARDINAL_RFSTD_B_SHORT:     
			case LB_DMDX_CARDINAL_RFSTD_C_50OHM:     
			case LB_DMDX_CARDINAL_RFSTD_D_75OHM:     
			case LB_DMDX_CARDINAL_THRU_ATTEN_1_10DB: 
			case LB_DMDX_CARDINAL_THRU_2_0DB:      
			case LB_DMDX_CARDINAL_THRU_ATTEN_2_10DB: 

			case LB_CX_RF_SRC:    case LB_DX_RF_SRC:
			case LB_CX_RF_SRCNF:                        case LB_EX_RF_SRCNF: case LB_RX_RF_SRCNF:
			case LB_CX_RF_THRU:   case LB_DX_RF_THRU:   case LB_EX_RF_THRU:  case LB_RX_RF_THRU:
			case LB_CX_RF_10DB:                         case LB_EX_RF_10DB:
			case LB_CX_RF_AUXMSR:
			case LB_CX_RF_CPLR:
			case LB_CX_RF_OPEN:   case LB_DX_RF_OPEN:   case LB_EX_RF_OPEN:  case LB_RX_RF_OPEN:
			case LB_CX_RF_SHORT:  case LB_DX_RF_SHORT:  case LB_EX_RF_SHORT: case LB_RX_RF_SHORT:
			case LB_CX_RF_LOAD:   case LB_DX_RF_LOAD:   case LB_EX_RF_LOAD:  case LB_RX_RF_LOAD:

			// RF loadboards for use with adapter boards
			// Some of these can't happen (no eeprom) but no harm in coding them:

			case LB_MBI_RF_SRCNF: case LB_PPI_RF_SRCNF:
			case LB_MBI_RF_THRU:  case LB_PPI_RF_THRU:
			case LB_MBI_RF_10DB:  case LB_PPI_RF_10DB:
			case LB_MBI_RF_OPEN:  case LB_PPI_RF_OPEN:
			case LB_MBI_RF_SHORT: case LB_PPI_RF_SHORT:
			case LB_MBI_RF_LOAD:  case LB_PPI_RF_LOAD:

				loadbrdEEprom = &mainEEprom;
				lb_interface->m_loadbrdType = lb;
				break;

			case LB_CENTAUR_RF_SRCNF:
			case LB_CENTAUR_RF_THRU:
			case LB_CENTAUR_RF_10DB:
			case LB_CENTAUR_CAGE0   :
			case LB_CENTAUR_CAGE1   :

				loadbrdEEprom = &mainEEprom;
				lb_interface->m_loadbrdType = lb;
				foundCentaurLoadbrd = true;
				break;

			case LB_FOREIGN         :
				loadbrdEEprom = &mainEEprom;
				lb_interface->m_loadbrdType = lb;
				break;

			case LB_NONE            :
				break;

			case TB_CENTAUR_ADAPT1  :
			case TB_CENTAUR_ADAPT2  :
				adapterEEprom = &mainEEprom;
				lb_interface->m_adapterType = lb;
				foundCentaurAdapter = true;
				break;

			case TB_MBI:
			case TB_PPI:
			case TB_EXHF:
			case TB_EX2RASP:
			case TB_EX2BAPS:
			case TB_USR1:
			case TB_USR2:
			case TB_USR3:
			case TB_USR4:
			case TB_USR5:
			case TB_USR6:
			case TB_USR7:
			case TB_USR8:
				adapterEEprom = &mainEEprom;
				lb_interface->m_adapterType = lb;
				break;

			// Do not put a "default:" on this switch:  we want to see the
			// compiler warning if we are missing any cases.

		} // end switch (lb)
	} // end if (mainStatus == STISTATUS_OK)

	StiFlashHeader  aux_EEprom;
	// SPR 126005:  Always read the Aux EEPROM, in order to handle the case
	// where an adapter and a foreign loadboard are both present.

	//            Combination                    Conclusion
	// ------------------------------------      ----------------
	// Comb  1 main=none        aux=none         no TB or LB
	// Comb  2 main=DCV LB      aux=none         LB only, no TB
	// Comb  3 main=rec TB      aux=none         Non-centaur TB, no LB
	// Comb  4 main=unrecog     aux=none         customer LB only
	// Comb  5 main=Centaur LB  aux=none         Assume aux = Centaur TB 974-1013 (fake eeprom)
	// Comb  6 main=Centaur TB  aux=none         Centaur     TB, no LB
	//
	// Comb 11 main=none        aux=DCV LB       LB only, no TB
	// Comb 12 main=unrecog     aux=DCV LB       New type of TB with LB
	// Comb 13 main=rec TB      aux=DCV LB       Non-centaur TB with LB
	// Comb 14 main=DCV LB      aux=DCV LB       Error: 2 eeproms, ignore aux
	// Comb 15 main=Centaur LB  aux=DCV LB       Error: Centaur LB plus non-Centaur LB, ignore aux
	// Comb 16 main=Centaur TB  aux=DCV LB       Tolerate: Centaur TB with non-Centaur LB
	//
	// Comb 21 main=none        aux=Centaur LB   Centaur     TB with LB, assume main = Centaur TB 974-1013 (fake eeprom)
	// Comb 22 main=Centaur TB  aux=Centaur LB   Centaur     TB with LB
	// Comb 23 main=other LB    aux=Centaur LB   New Centaur TB with LB, assume main is a Centaur TB with a bad eeprom
	//
	// Comb 31 main=DCV LB      aux=rec TB       Non-centaur TB with LB
	// Comb 32 main=Centaur TB  aux=rec TB       Error: Centaur TB plus non-Centaur TB, ignore aux
	// Comb 33 main=rec TB      aux=rec TB       Error: 2 Non-centaur TB's, ignore main (aux = TB by convention)
	// Comb 34 main=unrecog     aux=rec TB       Non-centaur TB with customer LB
	// Comb 35 main=none        aux=rec TB       Non-centaur TB with no LB
	// Comb 36 main=Centaur LB  aux=rec TB       Error: Centaur LB with non-Centaur TB, ignore aux
	//
	// Comb 41 main=DCV LB      aux=unrecog      New type of TB with DCV LB
	// Comb 42 main=Centaur TB  aux=unrecog      Centaur     TB with customer LB
	// Comb 43 main=rec TB      aux=unrecog      Non-centaur TB with customer LB
	// Comb 44 main=unrecog     aux=unrecog      New type of TB with customer LB (aux = TB by convention)
	// Comb 45 main=none        aux=unrecog      Customer LB only, no TB
	// Comb 46 main=Centaur LB  aux=unrecog      New Centaur TB with LB, aux = TB
	//
	// Comb 51 main=DCV LB      aux=Centaur TB   Tolerate: Centaur TB with non-Centaur LB
	// Comb 52 main=Centaur TB  aux=Centaur TB   Error: 2 TB's, Ignore aux
	// Comb 53 main=unrecog     aux=Centaur TB   Centaur     TB with customer LB
	// Comb 54 main=none        aux=Centaur TB   Centaur     TB, no LB
	// Comb 55 main=Centaur LB  aux=Centaur TB   Centaur     TB with LB
	// Comb 56 main=rec TB      aux=Centaur TB   Error: 2 TB's, Ignore main (aux = TB by convention)

	{ // read aux eeprom data
		STISTATUS aux_Status = STISTATUS_ERROR;
		if ( !tester->IsEmulating())
		{
			// Note that mainEEprom (above) code has been updated to support
			// HPRF_DI, and uses the CommonSys::LoadBoard software to read the
			// EEPROM.  aux_EEprom still uses the legacy StiIDriver code, and
			// was verified to work properly with a Centaur type 2 adapter and
			// UILB on 2020-08-19 on npitest1.
			aux_Status = StiIDriver::ReadEEPromHeader(0, aux_EEprom, INV_EEPROM_DUT_AUX);
		}
		else
		{
			LbSetEeprom(&aux_EEprom, "974-1016", "06", "DA", "10160001");
			aux_Status=STISTATUS_OK;
		}

		LB_TYPE lb;
		if (aux_Status == STISTATUS_OK)
		{
			string lbPartNum = string(aux_EEprom.GetPartNumber());
			string lbVersion = string(aux_EEprom.GetBoardVersion());
			lb = features->getLbType(lbPartNum, lbVersion);
		}
		else {
			lb = LB_NONE;
		}

			switch (lb) {

				case LB_DX_DC_UILB      :
				case LB_DX_AC_CAL       :
				case LB_DPC_AC_CAL      :
				case LB_CX_ILB          :
				case LB_DPC_CHAN_JMP    :
				case LB_EX_UILB         :
				case LB_DPC_DRIVE_PV    :
				case LB_AMX_DC_ILB      :
				case LB_EX_AC_CAL       :
				case LB_EX_TPCAL        :
				case LB_EX_TPCAL2       :
				case LB_CX_TPCAL2       :
				case LB_EX_TPCAL3       :
				case LB_EX_FVLB         :
				case LB_EX_FVLB2        :
				case LB_CX_HVDP         :
				case LB_CX_UILB         :
				case LB_EX_UILBII       :
				case LB_UILB_DI  :
				case LB_DCTM_HVLB:
				case LB_DCTM_HCLB:

				case LB_ASLX_UILB:
				case LB_ASLX_UCLB:
				case LB_ASLX_AC_CAL:

				case LB_EX_RF_AUTO:
				case LB_EX_DRAGONRF_AUTOCAL:
                case LB_EX_DRAGONRF_HMMCAL:
				case LB_DMDX_DRAGONRF_AUTOCAL:
				case LB_DMDX_NIGHTHAWK:
				case LB_DMD_NIGHTHAWK:
				case LB_DMDX_CARDINAL_SRC_AND_NOISE_CAL:
				case LB_DMDX_CARDINAL_THRU_1_0DB:      
				case LB_DMDX_CARDINAL_RFSTD_A_OPEN:      
				case LB_DMDX_CARDINAL_RFSTD_B_SHORT:     
				case LB_DMDX_CARDINAL_RFSTD_C_50OHM:     
				case LB_DMDX_CARDINAL_RFSTD_D_75OHM:     
				case LB_DMDX_CARDINAL_THRU_ATTEN_1_10DB: 
				case LB_DMDX_CARDINAL_THRU_2_0DB:      
				case LB_DMDX_CARDINAL_THRU_ATTEN_2_10DB: 

				case LB_CX_RF_SRC:    case LB_DX_RF_SRC:
				case LB_CX_RF_SRCNF:                        case LB_EX_RF_SRCNF: case LB_RX_RF_SRCNF:
				case LB_CX_RF_THRU:   case LB_DX_RF_THRU:   case LB_EX_RF_THRU:  case LB_RX_RF_THRU:
				case LB_CX_RF_10DB:                         case LB_EX_RF_10DB:
				case LB_CX_RF_AUXMSR:
				case LB_CX_RF_CPLR:
				case LB_CX_RF_OPEN:   case LB_DX_RF_OPEN:   case LB_EX_RF_OPEN:  case LB_RX_RF_OPEN:
				case LB_CX_RF_SHORT:  case LB_DX_RF_SHORT:  case LB_EX_RF_SHORT: case LB_RX_RF_SHORT:
				case LB_CX_RF_LOAD:   case LB_DX_RF_LOAD:   case LB_EX_RF_LOAD:  case LB_RX_RF_LOAD:

				case LB_MBI_RF_SRCNF: case LB_PPI_RF_SRCNF:
				case LB_MBI_RF_THRU:  case LB_PPI_RF_THRU:
				case LB_MBI_RF_10DB:  case LB_PPI_RF_10DB:
				case LB_MBI_RF_OPEN:  case LB_PPI_RF_OPEN:
				case LB_MBI_RF_SHORT: case LB_PPI_RF_SHORT:
				case LB_MBI_RF_LOAD:  case LB_PPI_RF_LOAD:

					if ( !loadbrdEEprom)
					{
						// Comb 11 main=none        aux=DCV LB       LB only, no TB
						loadbrdEEprom = &aux_EEprom;
						lb_interface->m_loadbrdType = lb;
					}
					else if (lb_interface->m_loadbrdType == LB_FOREIGN)
					{
						// Comb 12 main=unrecog     aux=DCV LB       New type of TB with LB
						// Promote the loadboard EEprom to an adapter EEprom
						adapterEEprom = loadbrdEEprom;
						lb_interface->m_adapterType = lb_interface->m_loadbrdType;
						loadbrdEEprom = &aux_EEprom;
						lb_interface->m_loadbrdType = lb;
					}
					else if (adapterEEprom)
					{
						// Comb 13 main=rec TB      aux=DCV LB       Non-centaur TB with LB
						// Comb 16 main=Centaur TB  aux=DCV LB       Tolerate: Centaur TB with non-Centaur LB
						loadbrdEEprom = &aux_EEprom;
						lb_interface->m_loadbrdType = lb;
					}
					else {
						// Comb 14 main=DCV LB      aux=DCV LB       Error: 2 eeproms, ignore aux
						// Comb 15 main=Centaur LB  aux=DCV LB       Error: Centaur LB plus non-Centaur LB, ignore aux
						break;
					}
					break;

				case LB_CENTAUR_RF_SRCNF:
				case LB_CENTAUR_RF_THRU:
				case LB_CENTAUR_RF_10DB:
				case LB_CENTAUR_CAGE0:
				case LB_CENTAUR_CAGE1:
					if (!foundCentaurAdapter) {
						if (loadbrdEEprom) {
							// Comb 23 main=other LB    aux=Centaur LB   New Centaur TB with Centaur LB
							// Promote the loadboard EEprom to an adapter EEprom
							adapterEEprom = loadbrdEEprom;
							lb_interface->m_adapterType = lb_interface->m_loadbrdType;
							foundCentaurAdapter = true;
						}
						else {
							// Comb 21 main=none        aux=Centaur LB   Centaur     TB with LB
							// Use the fake 974-1013 eeprom as the main eeprom
							adapterEEprom = &centaurAdapt1;
							lb_interface->m_adapterType = TB_CENTAUR_ADAPT1;
							foundCentaurAdapter = true; // Using the fake 974-1013 eeprom
						}
					}
					// Common to all combinations 21,22,23: aux=Centaur LB
					// Comb 21 main=none        aux=Centaur LB   Centaur     TB with LB
					// Comb 22 main=Centaur TB  aux=Centaur LB   Centaur     TB with LB
					// Comb 23 main=other LB    aux=Centaur LB   New Centaur TB with LB
					loadbrdEEprom = &aux_EEprom;
					lb_interface->m_loadbrdType = lb;
					foundCentaurLoadbrd = true;
					break;

				case LB_FOREIGN:
					if (foundCentaurLoadbrd)
					{
						// Comb 46 main=Centaur LB  aux=unrecog      New Centaur TB with Centaur LB, aux = TB
						foundCentaurAdapter = true;
						adapterEEprom = &aux_EEprom;
						lb_interface->m_adapterType = lb;
					}
					else if ( !loadbrdEEprom) {
						// Comb 45 main=none        aux=unrecog      Customer LB only, no TB
						loadbrdEEprom = &aux_EEprom;
						lb_interface->m_loadbrdType = lb;
					}
					else {
						// Comb 41 main=DCV LB      aux=unrecog      New type of TB with DCV LB
						// Comb 42 main=Centaur TB  aux=unrecog      Centaur     TB with customer LB
						// Comb 43 main=rec TB      aux=unrecog      Non-centaur TB with customer LB
						// Comb 44 main=unrecog     aux=unrecog      New type of TB with customer LB (aux = TB by convention)
						adapterEEprom = &aux_EEprom;
						lb_interface->m_adapterType = lb;
					}
					break;

				case LB_NONE            :
						// Comb  1 main=none        aux=none         no TB or LB
						// Comb  2 main=DCV LB      aux=none         LB only, no TB
						// Comb  3 main=rec TB      aux=none         Non-centaur TB, no LB
						// Comb  4 main=unrecog     aux=none         customer LB only
						// Comb  6 main=Centaur TB  aux=none         Centaur     TB, no LB
						if (foundCentaurLoadbrd) {
							// Comb  5 main=Centaur LB  aux=none         Assume aux = Centaur TB 974-1013 (fake eeprom)
							adapterEEprom = &centaurAdapt1;
							lb_interface->m_adapterType = TB_CENTAUR_ADAPT1;
							foundCentaurAdapter = true;
						}
						// Combinations 1-4 and 6 do nothing
					break;

				case TB_MBI:     case TB_PPI:  case TB_EXHF:
				case TB_EX2RASP: case TB_USR1: case TB_USR2: case TB_USR3: case TB_USR4:
				case TB_EX2BAPS: case TB_USR5: case TB_USR6: case TB_USR7: case TB_USR8:
					if (foundCentaurAdapter) {
						// Comb 32 main=Centaur TB  aux=rec TB       Error: Centaur TB plus non-Centaur TB, ignore aux
						// Comb 36 main=Centaur LB  aux=rec TB       Error: Centaur LB with non-Centaur TB, ignore aux
						break;
					}
					// Comb 31 main=DCV LB      aux=rec TB       Non-centaur TB with LB
					// Comb 33 main=rec TB      aux=rec TB       Error: 2 Non-centaur TB's, ignore main (aux = TB by convention)
					// Comb 34 main=unrecog     aux=rec TB       Non-centaur TB with customer LB
					// Comb 35 main=none        aux=rec TB       Non-centaur TB with no LB
					adapterEEprom = &aux_EEprom;
					lb_interface->m_adapterType = lb;
					break;

				case TB_CENTAUR_ADAPT1  :
				case TB_CENTAUR_ADAPT2  :
					if (adapterEEprom && foundCentaurAdapter) {
						// Comb 52 main=Centaur TB  aux=Centaur TB   Error: 2 TB's, Ignore aux
						break;
					}
					// Comb 51 main=DCV LB      aux=Centaur TB   Tolerate: Centaur TB with non-Centaur LB
					// Comb 53 main=unrecog     aux=Centaur TB   Centaur     TB with customer LB
					// Comb 54 main=none        aux=Centaur TB   Centaur     TB, no LB
					// Comb 55 main=Centaur LB  aux=Centaur TB   Centaur     TB with LB
					// Comb 56 main=rec TB      aux=Centaur TB   Error: 2 TB's, Ignore main
					adapterEEprom = &aux_EEprom;
					lb_interface->m_adapterType = lb;
					foundCentaurAdapter = true;
					break;

				// Do not put a "default:" on this switch

			} // end switch (lb)
	} // end read aux eeprom data

	if (adapterEEprom)
	{
		memcpy(reinterpret_cast<void*>(&lb_interface->m_adapterEEprom), adapterEEprom, sizeof(*adapterEEprom));
		LB_TYPE adapter = lb_interface->m_adapterType;
		LogLoadboardEEprom("Adapter", adapter, &(lb_interface->m_adapterEEprom));
	}

	if ( !loadbrdEEprom) {
		tester->DLogTestMessage(0, "No loadboard detected");
	}
	else /* if (loadbrdEEprom) */
	{
		memcpy(reinterpret_cast<void*>(&lb_interface->m_loadbrdEEprom), loadbrdEEprom, sizeof(*loadbrdEEprom));
		LB_TYPE lb = lb_interface->m_loadbrdType;
		LogLoadboardEEprom("Loadboard", lb, &(lb_interface->m_loadbrdEEprom));

        const char* revString = loadbrdEEprom->GetBoardRevision();
        sscanf(revString, "%02d", &(lb_interface->m_loadbrdRevision)); //SPR 161389
        
		string desc = features->getDescription(lb);
		LbCheckRevision(desc.c_str(), lb_interface->m_loadbrdEEprom, features->getMinRevision(lb));
	}

	lb_interface->m_initialized = true; // The Eeprom has been read
	HwInactivate();

} // end DcvLoadboardInterface::Initialize(void)


////////////////////////////////////////////////////////////
// This is not implemented inline, to facilitate debugging
//
LB_TYPE DcvLoadboardInterface::GetLoadboardType(void)
{
	DcvLoadboardInterface *lb_interface = create();
	LB_TYPE lbType = LB_FOREIGN;
	if (lb_interface->m_initialized) {
		lbType = lb_interface->m_loadbrdType;
	}
	return lbType;
}


////////////////////////////////////////////////////////////
// This is not implemented inline, to facilitate debugging
//
LB_TYPE DcvLoadboardInterface::GetAdapterType(void)
{
	DcvLoadboardInterface *lb_interface = create();
	LB_TYPE adapterType = lb_interface->m_adapterType;
	return adapterType;
}


////////////////////////////////////////////////////////////
// This is not implemented inline, to facilitate debugging
//
bool DcvLoadboardInterface::IsCentaur(void)
{
	LB_TYPE loadbrd = GetLoadboardType();
	LB_TYPE adapter = GetAdapterType();
	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	if (features->IsCentaur(adapter)) {
		return true;
	}
	if (features->IsCentaur(loadbrd)) {
		return true;
	}
	return false;
}


////////////////////////////////////////////////////////////
// Return a pointer to the saved eeprom content
// Note: the returned pointer can never be NULL,
//   but the contents can be bad
StiFlashHeader *DcvLoadboardInterface::GetLoadboardEEprom()
{
	DcvLoadboardInterface *lb_interface = create();
	return &(lb_interface->m_loadbrdEEprom);
}


StiFlashHeader *DcvLoadboardInterface::GetAdapterEEprom()
{
	DcvLoadboardInterface *lb_interface = create();
	return &(lb_interface->m_adapterEEprom);
}

/////////////////////////////////////////////////////////////
// Returns the member variable corresponding to the loadboard
// revision.

int DcvLoadboardInterface::GetRevision()
{
    DcvLoadboardInterface *lb_interface = create();
#ifdef    OLD_DEBUG
	// Debug builds only:
	LB_TYPE lbType = GetLoadboardType();
	if (lbType != LB_CX_ILB)
	{
		DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
		string desc    = features->getDescription(lbType);
		string partNum = features->getPartNum(lbType);
		printf("Error calling DcvLoadboardInterface::GetRevision() "
		       "for loadboard %s (%s): Only the CX_ILB has numeric Revisions",
			   partNum.c_str(), desc);
	}
#endif /* OLD_DEBUG */
    return lb_interface->m_loadbrdRevision;
}

////////////////////////////////////////////////////////////
// Query if the currently-installed loadboard is a chicklet-style loadboard. 

bool DcvLoadboardInterface::IsChickletStyle()
{
	LB_TYPE lbType = GetLoadboardType();
	bool retval = DcvLoadboardFeatures::IsChickletStyle(lbType);
	return retval;
}


#ifdef   WIN32
void printJSlotSet( set<int> &theSet)
{
	if (theSet.empty())
	{
		printf("(none)\n");
		return;
	}
	set<int>::iterator it;
	set<int>::iterator prev = theSet.end();
	int numSequential = 0;
	for (it  = theSet.begin();
	     it != theSet.end();
		 prev = it++)
	{
		int member = (*it);
		if (numSequential == 0)
		{
			printf("J%d", member);
			numSequential = 1;
		}
		else if (member == (*prev + 1))
		{
			numSequential++;
		}
		else
		{
			if (numSequential > 1)
				printf("-J%d", *prev);
			printf(",J%d", member);
			numSequential = 1;
		}
	}
	if (numSequential > 1)
	{
		printf("-J%d", *prev);
	}
	printf("\n");
}
#endif /* WIN32 */


#ifdef   WIN32
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Prints all the chicklets info that are mounted on the loadBoard and that correspond to a slot on the testhead.
void DcvLoadboardInterface::PrintChicklets(void)
{
	bool isUilb = DcvLoadboardInterface::IsChickletStyle();
	if (!isUilb){
		return;
	}
	int maxCharLen=0;

	set<int> NoIlbtmFoundSlots;
	map <string, set<int> >  slotsUsingChicklet;

	StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
	SYS_TYPE sysType = GetSysType();
	int numCages     = testerConfig->GetSysCageCount(sysType);
	int slotsPerCage = 27; //VKamenet    testerConfig->GetSysSlotCount(sysType);

	for (int cage = 0; cage < numCages; cage++)
	{
		int sbaSlot = (cage * OEM_TESTHEAD_SLOTS) + 1;
		if (StiIDriver::GetBoardType(sbaSlot) == TH_SLOT_EMPTY) 
			continue; // Can't talk to the chicklet without an SBA

		for (int slotCount = 1, slot = sbaSlot; slotCount < slotsPerCage; slotCount++, slot++)
		{
			int chickletSlot = instrumentSlotToLbSlot(slot);
			Chicklet Ilbtm(chickletSlot);
	StiFlashHeader headerILBTM;
			STISTATUS ILBTM_NoAck = Ilbtm.ReadId(headerILBTM);
			if (ILBTM_NoAck != STISTATUS_OK) {
				// slot is empty
				NoIlbtmFoundSlots.insert(chickletSlot);
				continue; // to next slot
			}

			if (tester->IsEmulating()) {
				// If running in sim, but some info..
				headerILBTM.SetBoardVersion("00");
				headerILBTM.SetBoardRevision("ZZ");
				if (slot >80)
					headerILBTM.SetPartNumber("956-0291");
				else if (slot >40)
					headerILBTM.SetPartNumber("956-0292");
				else if (slot > 4)
					headerILBTM.SetPartNumber("956-0000");
			}
			CHICKLET_TYPE chickletType = DcvChickletFeatures::getChickletType(headerILBTM);
			string actual_descrip = DcvChickletFeatures::getDescription(chickletType);

			string ChickletString;
			ChickletString = ChickletString
				+ "ILBTM " + headerILBTM.GetPartNumber()
				+ "-"      + headerILBTM.GetBoardVersion()
				+ " rev "  + headerILBTM.GetBoardRevision()
				+ " ("     + DcvChickletFeatures::getDescription(chickletType) + ")";

			slotsUsingChicklet[ChickletString].insert(slot);
			maxCharLen = max(maxCharLen, (int)ChickletString.size());

		}				// for slotCount
	}					// for cage

	////////////////////////////////////////////////////////////////////////
	//////////////////////// DISPLAY the DATA ///////////////////////////////
	////////////////////////////////////////////////////////////////////////

	map <string, set<int> >::iterator chicklet_it = slotsUsingChicklet.begin();
	while (chicklet_it != slotsUsingChicklet.end())
	{
		printf("  %*s Lb-Slots: ", -(maxCharLen+2), (*chicklet_it).first.c_str());
		printSlotSet((*chicklet_it).second);
		chicklet_it++;
	}

	// Display the slots with no chicklet
	if ( !NoIlbtmFoundSlots.empty()){
		printf("No ILBTM found \t Lb-Slots: ");
		printSlotSet(NoIlbtmFoundSlots);
	}

	/////////////////////////////////////////////////////////////////////////////
	//////////////////////////////// HV chicklet stuff - VKamenet
	/////////////////////////////////////////////////////////////////////////////
	slotsUsingChicklet.clear();
	NoIlbtmFoundSlots.clear();
	for (int cage = 0; cage < numCages; cage++)
	{
		int sbaSlot = (cage * OEM_TESTHEAD_SLOTS) + 1;
		if (StiIDriver::GetBoardType(sbaSlot) == TH_SLOT_EMPTY) 
			continue; // Can't talk to the chicklet without an SBA
        
		//.................. HVITM slots are 27-30
		for (int slot=27; slot <= 30; slot++)
		{
			//............... (slot-24) - conversion slot number to J numeration 
			int chickletSlot = slot-24; 
			Chicklet hvitm(slot);
			StiFlashHeader headerHVITM;
			STISTATUS HVITM_NoAck = hvitm.ReadId(headerHVITM);
			if (HVITM_NoAck != STISTATUS_OK) {
				// slot is empty
				NoIlbtmFoundSlots.insert(chickletSlot); 
				continue; // to next slot
			}

			if (tester->IsEmulating()) {
				// If running in sim, but some info..
				headerHVITM.SetBoardVersion("00");
				headerHVITM.SetBoardRevision("ZZ");
				headerHVITM.SetPartNumber("974-1355");
			}
			CHICKLET_TYPE chickletType = DcvChickletFeatures::getChickletType(headerHVITM);
			string actual_descrip = DcvChickletFeatures::getDescription(chickletType);

			string ChickletString;
			ChickletString = ChickletString
				+ "HVITM " + headerHVITM.GetPartNumber()
				+ "-"      + headerHVITM.GetBoardVersion()
				+ " rev "  + headerHVITM.GetBoardRevision()
				+ " (VSX)"; //     + DcvChickletFeatures::getDescription(chickletType) + ")";

			slotsUsingChicklet[ChickletString].insert(chickletSlot);
			maxCharLen = max(maxCharLen, (int)ChickletString.size());

		}				// for slotCount
	}					// for cage

	////////////////////////////////////////////////////////////////////////
	//////////////////////// DISPLAY the DATA ///////////////////////////////
	////////////////////////////////////////////////////////////////////////
	chicklet_it = slotsUsingChicklet.begin();
	while (chicklet_it != slotsUsingChicklet.end())
	{
		printf("  %*s Lb: ", -(maxCharLen+2), (*chicklet_it).first.c_str());

		printJSlotSet((*chicklet_it).second);
		chicklet_it++;
	}

	// Display the slots with no chicklet
	if ( !NoIlbtmFoundSlots.empty()){
		printf("No HVITM found \t Lb: ");
		printJSlotSet(NoIlbtmFoundSlots);
	}
}
#endif /* WIN32 */

////////////////////////////////////////////////////////////
// Generates a list of all Dut IO loadboards which are
// compatible with both the head shape (square v.s. round)
// and the Centaur Transition Board (if installed),
// regardless of the actual installed instruments.
// Used in Connect Check

DcvLoadboardList *DcvLoadboardInterface::getSystemDutIoLoadboards(void)
{
	const std::string &sysTypeName(GetSysTypeName());
	bool usingCentaur = IsCentaur();
	if ( !usingCentaur)
	{
		return DcvLoadboardFeatures::getSystemDutIoLoadboards(sysTypeName);
	}

	DcvLoadboardList *theList = new DcvLoadboardList();
	theList->AddLoadboard( LB_CENTAUR_CAGE0 );
	if (sysTypeName.compare("LX") != 0) {
		theList->AddLoadboard( LB_CENTAUR_CAGE1 );
	}

	return theList;
}


////////////////////////////////////////////////////////////
// Generate an ordered list of DutIoloadboards which are compatible
// with both the current system type and the instrument in the specified slot.
//
// This is used by the Dut IO Test (in checkers), first to validate
// the currently-installed loadboard, and then to print this list
// as the "expected" list when the wrong loadboard is installed.

DcvLoadboardList *DcvLoadboardInterface::getDutIoLoadboards(int InstSlot)
{
	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	TESTHEAD_SLOT_TYPE InstType = StiIDriver::GetBoardType(InstSlot);
	DcvLoadboardList *theList = getSystemDutIoLoadboards();

	DcvLoadboardList::iterator lb_iter = theList->begin();
	while (lb_iter != theList->end())
	{
		LB_TYPE lbType = (*lb_iter);
		bool ok = features->IsInstrumentSlotCompatible(lbType, InstType, InstSlot);
		if (ok) {
			lb_iter++;
		} else {
			lb_iter = theList->erase(lb_iter);
		}
	}
	return theList;
}

////////////////////////////////////////////////////////////
// Query is used in Checker DUT IO Tests
// to determine if currently-installed loadboard is compatible 
// with the instrument in the specified slot.
// For chicklet loadboards, disregards which chicklet is installed.
// (missing/wrong chicklet is detected later).
//

// Returns true if the loadboard is compatible, else false.
// If false:
// - A lower-level function prints the LB it found plus the "Expected" list.
// - The checker should print "  Skipping the %s DUT IO test", and return Skipped_result.
//
// TBD: Probably should re-initialize the loadboard relays and muxes, but not the chicklets.
//
bool DcvLoadboardInterface::IsInstrumentCompatible(int InstSlot)
{
	DcvLoadboardList *LoadboardsForThisSlot = getDutIoLoadboards(InstSlot);
	// CheckLoadboardCompatibility() issues incompatibility messages
	bool retval = CheckLoadboardCompatibility(*LoadboardsForThisSlot);

	if (!retval && !sba->IsDutSiteOff())
	{
		LB_TYPE lbType = GetLoadboardType();
		if (lbType != LB_NONE)
		{
			TESTHEAD_SLOT_TYPE InstType = StiIDriver::GetBoardType(InstSlot);
			StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
			const char *instTypeStr = testerConfig->GetBoardTypeString(InstType);

			tester->DLogTestMessage(0,
				"  The installed loadboard does not support %s in slot %d",
				instTypeStr, InstSlot);
		}
	}

	return retval;

} // end DcvLoadboardInterface::IsInstrumentCompatible()


////////////////////////////////////////////////////////////
// Query used by checker DutIO tests
// to determine if both the currently-installed loadboard and slot-specific chicklet
// are compatible with the instrument in the specified slot.
// Note: Mx20c chicklet slot numbers are not the same as the Instrument slot numbers.
//
// A wrong chicklet is always a failure. This function:
//   - datalogs a failure,
//   - prints a detected v.s. expected chicklet message
//   - returns false.
//
// A missing chicklet is similar to a missing loadboard,
// i.e. skip the Dut IO test with "untested" status.
//   - This function prints a message and returns false.
// In connect check, a missing chicklet is correctable by
// installing a different loadboard, or by
// retrying the same loadboard after installing or moving a chicklet.
//
// For the 32-pin PECFX2 (aka PECHD), a 16-pin chicklet is "wrong".
// If PECFX2's are installed, connect_ck will ask for the TPCAL3
// loadboard first, to avoid unnecessary failures on old UILB loadboards
// with 16-bit chicklets.
//
// If the customer insists on using the UILB loadboard first, the
// PECFX2's will fail if the chicklets have not been upgraded to -01.
//
// If compatible:
//   - Silently returns true.
// If not compatible:
//   - prints a message about the problem,
//   - returns false.
// If this function returns false, the calling code should
// - skip the rest of the DutIO test
// - return fail status (with no additional datalog).
//
// This function intentionally does not datalog a failure, because
// the condition can be corrected by installing a different loadboard,
// (or fixing the chicklet and re-installing the same loadboard),
// but a datalog failure cannot be "undone".

bool DcvLoadboardInterface::IsChickletCompatible(int InstSlot)
{
	bool isCompatible = true;
	TESTHEAD_SLOT_TYPE InstType = StiIDriver::GetBoardType(InstSlot);
	StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
	bool isAXIA = false;

	char instTypeStr[100];
	memset(instTypeStr, 0, 100);
	sprintf(instTypeStr, testerConfig->GetBoardTypeString(InstType));
	if (_stricmp(instTypeStr, "AXIA") == 0)
	{
		isAXIA = true;
		USHORT asl_board_id;
		StiIDriver::ReadRegister(InstSlot, 0x20, &asl_board_id);
		sprintf(instTypeStr, "ASL_Board_ID: %d", asl_board_id & 0x0FF);
	}

	bool usesChicklets = IsChickletStyle();
	if (usesChicklets)
	{
		DcvChickletFeatures *chickletFeatures = DcvChickletFeatures::create();
		set<CHICKLET_TYPE> &compatibleChicklets = chickletFeatures->GetCompatibleChicklets(InstType);
		CHICKLET_TYPE chickletType = CHICKLET_NONE;

		int chickletSlot = instrumentSlotToLbSlot(InstSlot);
		Chicklet ilbtm(chickletSlot);
		StiFlashHeader ilbtmEEprom;
		STISTATUS readStatus = ilbtm.ReadId(ilbtmEEprom);
		if (tester->IsEmulating())
		{
			ilbtmEEprom.SetBoardVersion("00");
			ilbtmEEprom.SetPartNumber("000-0000");
			set<CHICKLET_TYPE>::iterator it = compatibleChicklets.begin();
			readStatus = STISTATUS_ERROR;
			if (it != compatibleChicklets.end())
			{
				// Simulate the first chicklet on the compatibilty list.
				CHICKLET_TYPE simulated_chicklet = (*it);
				string simulated_partNum_Str = chickletFeatures->getPartNum(simulated_chicklet);
				const char *simulated_partNum = simulated_partNum_Str.c_str();
				int sim_length = strlen(simulated_partNum);
				int length_with_version = strlen("000-0000-00");
				if (sim_length >= length_with_version)
				{
					const char *simulated_version = simulated_partNum + 9;
					ilbtmEEprom.SetBoardVersion(simulated_version);
				}
				ilbtmEEprom.SetPartNumber(simulated_partNum);
				readStatus = STISTATUS_OK;
			}
		}

		if (readStatus != STISTATUS_OK)
		{
			tester->DLogTestMessage(0, "Slot %3d %-18s  No chicklet detected in loadboard slot %d",
									   InstSlot, instTypeStr, chickletSlot);
		}
		else
		{
			chickletType = chickletFeatures->getChickletType(ilbtmEEprom);
			isCompatible = chickletFeatures->IsDutIOCompatible(InstType, chickletType);

			const char *partNum = ilbtmEEprom.GetPartNumber();
			const char *version = ilbtmEEprom.GetBoardVersion();
			string actual_descrip = chickletFeatures->getDescription(chickletType);
			const char *descrip = actual_descrip.c_str();

			if (isCompatible)
			{
				if (chickletSlot == InstSlot) {
					tester->DLogTestMessage(0, "Slot %3d %-18s  Using chicklet: %s-%s (%s)",
														 InstSlot, instTypeStr, partNum, version, descrip);
				} else {
					tester->DLogTestMessage(0, "Slot %3d %-18s Using chicklet %s-%s (%s) in UILB slot %d",
						InstSlot, instTypeStr, partNum, version, descrip, chickletSlot);
				}
				return true; // compatible: return true.
			}

			// Not compatible: Print a compatibility message and return false.
			tester->DLogTestMessage(0, "Inst Slot %3d %-18s  Incorrect chicklet in loadboard slot %d",
														 InstSlot, instTypeStr, chickletSlot);
			tester->DLogTestMessage(1, "Lbrd Slot %3d %-18s  Found chicklet %s-%s (%s)", chickletSlot, " ", partNum, version, descrip);
		}

		if (isAXIA)
		{
			tester->DLogTestMessage(1, "              %-18s  Expected  ASL chicklet", " ");
		}
		else
		{
			set<CHICKLET_TYPE>::iterator it = compatibleChicklets.begin();
			while (it != compatibleChicklets.end())
			{
				CHICKLET_TYPE expected_chicklet = (*it);
				string expected_PartNum = chickletFeatures->getPartNum(expected_chicklet);
				string expected_descrip = chickletFeatures->getDescription(expected_chicklet);
				const char *partNum = expected_PartNum.c_str();
				const char *descrip = expected_descrip.c_str();
				if (it++ == compatibleChicklets.begin()) {
					tester->DLogTestMessage(1, "              %-18s  Expected       %-11s (%s)", " ", partNum, descrip);
				} else {
					tester->DLogTestMessage(1, "              %-18s     or          %-11s (%s)", " ", partNum, descrip);
				}
			}
		}
		return false;
	}

	// No checks are needed here for hardwired (non-chicklet) loadboards,
	// because the checker has already called ::IsInstrumentCompatible(InstSlot),
	// which does all the slot-specific checking.

	return isCompatible;

} // end DcvLoadboardInterface::IsChickletCompatible()

#ifdef    WIN32
bool DcvLoadboardInterface::IsHVChickletCompatible(int InstSlot)
{
	bool isCompatible = true;

	bool usesChicklets = IsChickletStyle();
	if (usesChicklets)
	{
		//.......... slot - 24 - conversion slot number to J numeration
		int chickletSlot = InstSlot - 24; 
		Chicklet hvitm(InstSlot);
		StiFlashHeader hvitmEEprom;
		STISTATUS readStatus = hvitm.ReadId(hvitmEEprom);
		if (tester->IsEmulating())
		{
			hvitmEEprom.SetBoardVersion("00");
			hvitmEEprom.SetPartNumber("974-1355");
		}

		if (readStatus != STISTATUS_OK)
		{
			tester->DLogTestMessage(0, "%-21s  No HVITM detected in LB-J%d",  " ", chickletSlot);
		}
		else
		{
			const char *partNum = hvitmEEprom.GetPartNumber();
			const char *version = hvitmEEprom.GetBoardVersion();
			const char *descrip = "VSX"; 

			if (_stricmp(partNum, "974-1355") == 0)
				isCompatible = true;
			else
				isCompatible = false;

			if (isCompatible)
			{
				tester->DLogTestMessage(0, "%-21s  Using HVITM: %s-%s (%s) in LB-J%d",
														 " ", partNum, version, descrip, chickletSlot);
				return true; 
			}
			// Not compatible: Print a compatibility message and return false.
			tester->DLogTestMessage(1, " %-22s  Incorrect chicklet in LB-J%d",  " ",  chickletSlot);
			tester->DLogTestMessage(1, " %-22s  Found HVITM %s-%s (%s)", " ", partNum, version, descrip);
			tester->DLogTestMessage(1, " %-22s  Expected  chicklet   %-11s (%s)", " ", "974-1355", "(VSX)");
		}
	}

	return isCompatible;
} 
#endif /* WIN32 */


void DcvLoadboardInterface::SetHvInterlock(bool enable)
{
	LB_TYPE lb = DcvLoadboardInterface::GetLoadboardType();
	if (lb != LB_ASLX_UILB && lb != LB_ASLX_UCLB) {
		return;
	}

	// DutBus register 11 = High Voltage Interlock relay
	int     hvInterlockCntl = 0xB;
	STEPREG muxVal          = enable ? 1 : 0;
	sba->WriteDutBusRegister(hvInterlockCntl, muxVal);

} // end DcvLoadboardInterface::SetHvInterlock()


void DcvLoadboardInterface::SetGroundOffsetEnable(bool enable)
{
	LB_TYPE lb = DcvLoadboardInterface::GetLoadboardType();
	if (lb != LB_ASLX_UILB && lb != LB_ASLX_UCLB) {
		return;
	}

	// DutBus register 10 = Analog Ground relay
	//   The hardware uses negative logic for this register.
	//   The offset is enabled by setting the register to 0
	//   which opens the "short to ground" FET switch.
	// 0 = open,   enable  the offset
	// 1 = closed, disable the offset
	int     groundOffsetReg = 0xA;
	STEPREG regVal          = enable ? 0 : 1;
	sba->WriteDutBusRegister(groundOffsetReg, regVal);

} // end DcvLoadboardInterface::SetGroundOffsetEnable()


void DcvLoadboardInterface::SelectPowerMux(STEPREG inputNum)
{
	LB_TYPE lb = DcvLoadboardInterface::GetLoadboardType();

	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	if (! features->HasPowerMonitors(lb))
		return;

	if (lb == LB_ASLX_UILB || lb == LB_ASLX_UCLB) {
		// Select the last value (0, and 3.6V) on each MUX, and open the relay.
		int     muxControl = 9; // DutBus register 9 = mux control and relay
		STEPREG muxVal     = static_cast<STEPREG>(inputNum);
		sba->WriteDutBusRegister(muxControl, muxVal);
		return;
	}

	IO_BIT dat;
	IO_BIT clk;
	IO_BIT sel;
	bool hasControlbits = features->GetPowerMonitorControls(lb, dat, clk, sel);
	if (! hasControlbits)
		return;

	// Chicklet zero controls the Power muxes

	Chicklet *Ilbtm = GetChickletZero();
	if (!Ilbtm) {
		// Does not have Chicklet zero; does not use it to control the MUX
		return;
	}

	UCHAR buf[64]; // (4 init) + (3 * 16 data,clk) + (2 update) = 54 used
	UCHAR portval = 0xff;
	UCHAR clk_Bit = (1 << clk);
	UCHAR sel_Bit = (1 << sel);
	UCHAR dat_Bit = (1 << dat);

	int muxBits = 16;
	if (lb == LB_DX_DC_UILB) {
		muxBits = 8;
	}

	int n = 0;
	buf[n++] = (portval  =     0xFF); // All signals high (inactive)
	buf[n++] = (portval &= ~clk_Bit); // Set clk low - ready for rising edge
	buf[n++] = (portval &= ~sel_Bit); // Set chip select (active low)
	buf[n++] = (portval &= ~dat_Bit); // Set data low

	UINT regMask = 1 << muxBits;
	regMask     -= 1; // will be 0xFF or 0xFFFF
	UINT regVal  = 1 << (muxBits-1); // MSB: selects the first input
	regVal >>= inputNum;             // move down to desired position
	regVal &= regMask;

	UINT regBit = 1;
	for( int clkCount = 0; clkCount < muxBits; clkCount++, regBit <<= 1)
	{
		if (regVal & regBit) {
			buf[n++] = (portval |=  dat_Bit);
		} else {
			buf[n++] = (portval &= ~dat_Bit);
		}
		buf[n++] = (portval |=  clk_Bit); // Rising  edge Clocks data in
		buf[n++] = (portval &= ~clk_Bit); // Falling edge Clocks data out
	}

	buf[n++] = (portval |=  sel_Bit); // Set CS=1 Updates switches
	buf[n++] = (portval  =     0xFF); // Set clock and data high (all signals inactive)

	Ilbtm->WriteBytes(buf, IO_EXPANDER, n); // Send the buffer to the chip

	if (lb == LB_DX_DC_UILB)
	{
		// SPR 125833 - The LB_DX_DC_UILB has a flaky "blackout" circuit
		// which is intermittently triggered by writing a 1 multiple times
		// to the "chicklet 0" data port, which occurs immediately above.
		// Wait up to 10 Sec (10000 mS) for the circuit to recover.

		BOOL powerFail = sba->IsDutSiteOff();
		if (powerFail)
		{
			for (int t = 0; powerFail && (t < 10000); t += 100)
			{
				powerFail = sba->IsDutSiteOff();
				sba->WaitmSec(100);
			}
			// Plus an extra 4 seconds to make sure it is stable
			sba->WaitmSec(4000);
		}

	} // if (LB_DX_DC_ILB)

} // end DcvLoadboardInterface::SelectPowerMux()



// Called on the singleton only.
void DcvLoadboardInterface::initializePowerControls()
{
	LB_TYPE lb = DcvLoadboardInterface::GetLoadboardType();
	if (lb == LB_ASLX_UILB || lb == LB_ASLX_UCLB)
	{
		// Select the last value (0, and 3.6V, respectively) on the MUXs,
		// and open the relay which disconnects the output buffer.
		SelectPowerMux(0x0f);

		// Turn on or off the +/-50V and +/-65V supplies base on lb type
		if (lb == LB_ASLX_UILB)
			SetHvInterlock(false);
		else
			SetHvInterlock(true);

		// Short analog ground to LB ground
		SetGroundOffsetEnable(false); // K@
		return;
	}

	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	if (! features->HasPowerMonitors(lb))
		return;

	// Open all MUX inputs:
	SelectPowerMux(17); // Non-existent input

} // end DcvLoadboardInterface::initializePowerControls()


// The actual address of "chicklet zero" isn't always zero.
Chicklet *DcvLoadboardInterface::GetChickletZero(void)
{
	DcvLoadboardInterface *lb_interface = DcvLoadboardInterface::create();
	LB_TYPE lb = DcvLoadboardInterface::GetLoadboardType();
	if (lb == LB_ASLX_UILB || lb == LB_ASLX_UCLB) {
		return NULL; // Does not have Chicklet zero
	}
	if (lb == LB_CENTAUR_CAGE1) {
		return &(lb_interface->m_Chicklet32);
	}
	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	if (features->IsChickletStyle(lb)) {
		return &(lb_interface->m_ChickletZero);
	}
	return NULL;
}


// This function is for Chicklet-style loadboards only.
// It closes (or opens) the FET switches on the loadboard which connect
// OVI channels 1 and 2 for slots 2,34,66,or 98 to its own chicklet.
//
// The default (open) hardware state allows those OVI channels to make other
// measurements on the loadboard without interference from the OVI chicklet,
// which has a "resistor stack" connecting the signals to ground.
//
// Note that OVI channels 1 and 2 (force and sense) are wired on the loadboard
// to pins 1/2 and 37/38 of every chicklet in the cage,
// also to the power muxes.

void DcvLoadboardInterface::ConnectOviChicklet(int InstSlot, bool closed)
{
	int cageSlot = (InstSlot % OEM_TESTHEAD_SLOTS);
	if (cageSlot != 2) {
		return; //  All other slots are already connected
	}

	// Different loadboards use different addresses for "Chicklet Zero"
	DcvLoadboardInterface *lb_interface = DcvLoadboardInterface::create();
	bool isChickletStyle = lb_interface->IsChickletStyle();
	if (!isChickletStyle) {
		return; //  Not Chicklet-style
	}

	// Different loadboards use different IO_BIT's to control the FET's:
	// Signal name on schematic is "cnct_ovi_mods" (aka cnct_ovi_module)
	// For LB_ASLX_UILB signal name is "cnct_dvi_2k_mods"
	IO_BIT  cnct_ovi_mods = IO_BIT_0;
	LB_TYPE lbType = GetLoadboardType();
	switch (lbType)
	{
		case LB_DX_DC_UILB:     // 912-0266 page 6
			cnct_ovi_mods = IO_BIT_6;
			break;
		case LB_CENTAUR_CAGE0:  // 912-1015 page 17
		case LB_CENTAUR_CAGE1:  // 912-1016 page 17
		case LB_CX_UILB:        // 912-1064 page 10
		case LB_EX_UILB:        // 912-0294 page 15
		case LB_EX_UILBII:      // 912-1164 page 15?
		case LB_UILB_DI:        // 912-1822 page 6
			cnct_ovi_mods = IO_BIT_0;
			break;
		case LB_ASLX_UCLB:		// 912-1276 pages 8 and 10
		case LB_ASLX_UILB:		// 912-1275 pages 8 and 10
		{
			int AnalogBusControl = 0xC;
			STEPREG regVal;
			sba->ReadDutBusRegister(AnalogBusControl, &regVal);
			STEPREG cnct_dvi2k_mods = 0x02;
			if (closed) {
				regVal |=  cnct_dvi2k_mods;
			} else {
				regVal &= ~cnct_dvi2k_mods;
			}
			sba->WriteDutBusRegister(AnalogBusControl, regVal);
			return;
		}

		case LB_DPC_CHAN_JMP:   // Non-Chicklet loadboards (covered above)
		case LB_DPC_DRIVE_PV:
		case LB_NONE:
		case LB_FOREIGN:
		case TB_CENTAUR_ADAPT1:
		case TB_CENTAUR_ADAPT2:
		case TB_EXHF:
		case TB_EX2RASP:
		case TB_EX2BAPS:
		case TB_USR1:
		case TB_USR2:
		case TB_USR3:
		case TB_USR4:
		case TB_USR5:
		case TB_USR6:
		case TB_USR7:
		case TB_USR8:
		case LB_AMX_DC_ILB:
		case LB_CX_ILB:
		case LB_DPC_AC_CAL:
		case LB_EX_TPCAL3:
		case LB_EX_TPCAL:
		case LB_EX_TPCAL2:
		case LB_EX_AC_CAL:
		case LB_EX_FVLB:
        case LB_EX_FVLB2:
		case LB_CX_TPCAL2:
		case LB_DX_AC_CAL:
		case LB_CX_HVDP:
		case LB_DCTM_HCLB:
		case LB_DCTM_HVLB:
		case LB_ASLX_AC_CAL:

		case LB_EX_RF_AUTO:
		case LB_EX_DRAGONRF_AUTOCAL:
        case LB_EX_DRAGONRF_HMMCAL:
		case LB_DMDX_DRAGONRF_AUTOCAL:
		case LB_DMDX_NIGHTHAWK:
		case LB_DMD_NIGHTHAWK:
		case LB_DMDX_CARDINAL_SRC_AND_NOISE_CAL:
		case LB_DMDX_CARDINAL_THRU_1_0DB:      
		case LB_DMDX_CARDINAL_RFSTD_A_OPEN:      
		case LB_DMDX_CARDINAL_RFSTD_B_SHORT:     
		case LB_DMDX_CARDINAL_RFSTD_C_50OHM:     
		case LB_DMDX_CARDINAL_RFSTD_D_75OHM:     
		case LB_DMDX_CARDINAL_THRU_ATTEN_1_10DB: 
		case LB_DMDX_CARDINAL_THRU_2_0DB:      
		case LB_DMDX_CARDINAL_THRU_ATTEN_2_10DB: 

		case LB_CX_RF_SRC:    case LB_DX_RF_SRC:
		case LB_CX_RF_SRCNF:                        case LB_EX_RF_SRCNF: case LB_RX_RF_SRCNF:
		case LB_CX_RF_THRU:   case LB_DX_RF_THRU:   case LB_EX_RF_THRU:  case LB_RX_RF_THRU:
		case LB_CX_RF_10DB:                         case LB_EX_RF_10DB:
		case LB_CX_RF_AUXMSR:
		case LB_CX_RF_CPLR:
		case LB_CX_RF_OPEN:   case LB_DX_RF_OPEN:   case LB_EX_RF_OPEN:  case LB_RX_RF_OPEN:
		case LB_CX_RF_SHORT:  case LB_DX_RF_SHORT:  case LB_EX_RF_SHORT: case LB_RX_RF_SHORT:
		case LB_CX_RF_LOAD:   case LB_DX_RF_LOAD:   case LB_EX_RF_LOAD:  case LB_RX_RF_LOAD:

		case LB_MBI_RF_SRCNF: case LB_PPI_RF_SRCNF: case LB_CENTAUR_RF_SRCNF:
		case LB_MBI_RF_THRU:  case LB_PPI_RF_THRU:  case LB_CENTAUR_RF_THRU:
		case LB_MBI_RF_10DB:  case LB_PPI_RF_10DB:  case LB_CENTAUR_RF_10DB:
		case LB_MBI_RF_OPEN:  case LB_PPI_RF_OPEN:
		case LB_MBI_RF_SHORT: case LB_PPI_RF_SHORT:
		case LB_MBI_RF_LOAD:  case LB_PPI_RF_LOAD:

		case TB_MBI:
		case TB_PPI:
			return;

		// Do not put a "default:" on this switch

	} // end switch (lbType)

	Chicklet *Ilbtm = lb_interface->GetChickletZero();
	if (!Ilbtm) {
		return;
	}
	Ilbtm->WritePort(cnct_ovi_mods, (closed) ? OFF : ON);

} // end ConnectOviChicklet()


void DcvLoadboardInterface::DisconnectOviChicklet(void) {
	ConnectOviChicklet(2, false);
}


// Called on the singleton only.
void DcvLoadboardInterface::initializeChicklets()
{
	DcvLoadboardInterface *lb_interface = DcvLoadboardInterface::create();
	bool isChickletStyle = lb_interface->IsChickletStyle();
	if (!isChickletStyle) {
		return; // Not chicklet-style
	}

	Chicklet *ChickletZero = lb_interface->GetChickletZero();
	if (ChickletZero) {
		ChickletZero->WritePort(0xff); // Disconnects Ovi, Analog3, etc
	}

    LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
	SINGLE_CAGE lbMinCage;
	SINGLE_CAGE lbMaxCage;
	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	features->GetCages(lbType, lbMinCage, lbMaxCage);
	unsigned int slotsPerCage = features->GetChickletSlotsPerCage(lbType);

	// Flash the LED's on for one second, to give a visual indication
	// that the CPLD, I2C bus, and chicklets are writeable.
	// ASLX only.
	for (int cage = lbMinCage; cage <= lbMaxCage; cage++)
	{
		int sbaSlot = SbaSlotFromCage(static_cast<SINGLE_CAGE>(cage));
		if (StiIDriver::GetBoardType(sbaSlot) == TH_SLOT_EMPTY) 
			continue; // Can't talk to the chicklet without an SBA

		UINT cageSlotZero = sbaSlot - 1;
		// SlotsPerCage includes "slot zero" e.g. DX has 9 slots (0..8)
		for (UINT slotInCage = 1; slotInCage < slotsPerCage; slotInCage++)
		{  
			int ILBTMSlot = cageSlotZero + slotInCage;
			Chicklet Ilbtm(ILBTMSlot);
			Ilbtm.WritePort(0xFE);
		}
	}
	tester->WaitmSec(1000);

	// SINGLE_CAGE numbers are 1-based
	for (int cage = lbMinCage; cage <= lbMaxCage; cage++)
	{
		int sbaSlot = SbaSlotFromCage(static_cast<SINGLE_CAGE>(cage));
		if (StiIDriver::GetBoardType(sbaSlot) == TH_SLOT_EMPTY) 
			continue; // Can't talk to the chicklet without an SBA

		UINT cageSlotZero = sbaSlot - 1;
		// SlotsPerCage includes "slot zero" e.g. DX has 9 slots (0..8)
		for (UINT slotInCage = 1; slotInCage < slotsPerCage; slotInCage++)
		{  
			int ILBTMSlot = cageSlotZero + slotInCage;
			Chicklet Ilbtm(ILBTMSlot);
			Ilbtm.WritePort(0xFF);
		}
	}

} // end DcvLoadboardInterface::initializeChicklets()


// Establish known inactive state
bool DcvLoadboardInterface::HwInactivate()
{
	DcvLoadboardInterface *lb_interface = DcvLoadboardInterface::create();
	lb_interface->initializePowerControls(); 
	lb_interface->initializeChicklets();
	lb_interface->DisconnectOviChicklet();

	// Do any other additional loadboard-specific initialization
	// in this "switch" statement
	LB_TYPE lb = lb_interface->GetLoadboardType();
	switch (lb) {

		case LB_DX_DC_UILB      : // No additional initialization needed
		case LB_EX_UILB         :
		case LB_CX_UILB         :
		case LB_EX_UILBII       :
		case LB_UILB_DI         :
		case LB_CENTAUR_CAGE0   :
		case LB_CENTAUR_CAGE1   :
		case LB_DPC_CHAN_JMP:
		case LB_CX_HVDP:
		case LB_DPC_DRIVE_PV:
		case LB_EX_TPCAL:
		case LB_AMX_DC_ILB:
		case LB_EX_FVLB:
		case LB_EX_FVLB2:
		case LB_ASLX_AC_CAL:
			break;

		case LB_ASLX_UILB:
		case LB_ASLX_UCLB:
			sba->WriteDutBusRegister(0xC,0); // AnalogBusControl
			break;

		case LB_CX_ILB:
			Initialize_CX_ILB();  // Sets per-slot DSP Hi/Lo switches
			break;

		case LB_DX_AC_CAL:
		case LB_DPC_AC_CAL:
		case LB_EX_AC_CAL:
			sba->WriteDutBusRegister(1,0x00);   // Open the GND relay on the DUT LOAD BOARD
			break;

		case LB_EX_TPCAL2:
			//this board requires to always have one group connected (total of 32grps) to the phase comparator. We choosed group 0. 
			sba->WriteDutBusRegister (0, 0xf2); // Point group 0 to the phase detector.
			sba->WriteDutBusRegister (1, 0x4f); // Point group 0 to the phase detector.
			sba->WriteDutBusRegister (2, 0x10); // Connect to SMA
			break;

		case LB_CX_TPCAL2:
			//this board requires to always have one group connected (total of 8grps) to the phase comparator. We choosed group 0. 
			sba->WriteDutBusRegister (0, 0x06); // Point group 0 to the phase detector.
			sba->WriteDutBusRegister (1, 0x01); // Point group 0 to the phase detector.
			sba->WriteDutBusRegister (2, 0x10); // Connect to SMA 
			break;

		case LB_EX_TPCAL3:
			//this board requires to always have one group connected (total of 32grps) to the phase comparator. We choosed group 0. 
			sba->WriteDutBusRegister (0, 0xFE); // Point group 0 to the phase detector.
			sba->WriteDutBusRegister (1, 0xAF); // Point group 0 to the phase detector.
			sba->WriteDutBusRegister (2, 0x10); // Connect to SMA
			sba->WriteDutBusRegister (3, 0xFF); // Point group 0 to the phase detector.
			sba->WriteDutBusRegister (4, 0xFF); // Point group 0 to the phase detector.
			sba->WriteDutBusRegister (5, 0xFF); // Point group 0 to the phase detector.
			break;

		case LB_DCTM_HVLB:
			dctm_hvlb_init();
			break;

		case LB_DCTM_HCLB:
			dctm_hclb_init();
			break;

		case LB_FOREIGN         : // Can't init unrecognized loadboard
		case LB_NONE            : // Nothing to init
			break;

		case TB_MBI:
		case TB_PPI:
		case TB_EXHF:
		case TB_EX2RASP:
		case TB_EX2BAPS:
		case TB_USR1:
		case TB_USR2:
		case TB_USR3:
		case TB_USR4:
		case TB_USR5:
		case TB_USR6:
		case TB_USR7:
		case TB_USR8:
		case TB_CENTAUR_ADAPT1: // See switch (adapter) below
		case TB_CENTAUR_ADAPT2:
			break;

		case LB_EX_RF_AUTO:
		case LB_EX_DRAGONRF_AUTOCAL:
	    case LB_EX_DRAGONRF_HMMCAL:
		case LB_DMDX_DRAGONRF_AUTOCAL:
		case LB_DMDX_NIGHTHAWK:
		case LB_DMD_NIGHTHAWK:
		case LB_DMDX_CARDINAL_SRC_AND_NOISE_CAL:
		case LB_DMDX_CARDINAL_THRU_1_0DB:      
		case LB_DMDX_CARDINAL_RFSTD_A_OPEN:      
		case LB_DMDX_CARDINAL_RFSTD_B_SHORT:     
		case LB_DMDX_CARDINAL_RFSTD_C_50OHM:     
		case LB_DMDX_CARDINAL_RFSTD_D_75OHM:     
		case LB_DMDX_CARDINAL_THRU_ATTEN_1_10DB: 
		case LB_DMDX_CARDINAL_THRU_2_0DB:      
		case LB_DMDX_CARDINAL_THRU_ATTEN_2_10DB: 

		case LB_CX_RF_SRC:    case LB_DX_RF_SRC:
		case LB_CX_RF_SRCNF:                        case LB_EX_RF_SRCNF: case LB_RX_RF_SRCNF:
		case LB_CX_RF_THRU:   case LB_DX_RF_THRU:   case LB_EX_RF_THRU:  case LB_RX_RF_THRU:
		case LB_CX_RF_10DB:                         case LB_EX_RF_10DB:
		case LB_CX_RF_AUXMSR:
		case LB_CX_RF_CPLR:
		case LB_CX_RF_OPEN:   case LB_DX_RF_OPEN:   case LB_EX_RF_OPEN:  case LB_RX_RF_OPEN:
		case LB_CX_RF_SHORT:  case LB_DX_RF_SHORT:  case LB_EX_RF_SHORT: case LB_RX_RF_SHORT:
		case LB_CX_RF_LOAD:   case LB_DX_RF_LOAD:   case LB_EX_RF_LOAD:  case LB_RX_RF_LOAD:
		case LB_MBI_RF_SRCNF: case LB_PPI_RF_SRCNF: case LB_CENTAUR_RF_SRCNF:
		case LB_MBI_RF_THRU:  case LB_PPI_RF_THRU:  case LB_CENTAUR_RF_THRU:
		case LB_MBI_RF_10DB:  case LB_PPI_RF_10DB:  case LB_CENTAUR_RF_10DB:
		case LB_MBI_RF_OPEN:  case LB_PPI_RF_OPEN:
		case LB_MBI_RF_SHORT: case LB_PPI_RF_SHORT:
		case LB_MBI_RF_LOAD:  case LB_PPI_RF_LOAD:
			// probably should split these cases as they are implemented
			// { int Add_code_here_to_initialize_RF_loadboards; }
			break;

		// Do not put a "default:" on this switch

	} // end switch (lb)


	// Do any other additional adapter-specific initialization
	// in this "switch" statement
	LB_TYPE adapter = lb_interface->GetAdapterType();
	switch (adapter) {

		case TB_CENTAUR_ADAPT1  :
		case TB_CENTAUR_ADAPT2  :
			// Reset the CBits (code copied from UilbUserCbitsTest.cpp)
			// Could make a separate function in this file to do this.
			sba->WriteDutBusRegister(1,0); //Get all control bits back to ground
			sba->WaituSec(5000);           //wait 5ms for discharge
			sba->WriteDutBusRegister(1,4); //set reset bit
			sba->WaituSec(5000);           //wait 5ms for reset
			sba->WriteDutBusRegister(1,6); //turn on clock
			sba->WriteDutBusRegister(1,4); //turn off clock
			sba->WriteDutBusRegister(1,0); //turn off reset
			break;

		case TB_MBI:
		case TB_PPI:
			// probably should split these cases as they are implemented
			// { int Add_code_here_to_initialize_RF_transition_boards; }
			break;

		case TB_EXHF:
			// Nothing to do; this Adapter has already been initialized by Envision
			break;

		case TB_EX2RASP:
		case TB_EX2BAPS:
		case TB_USR1:
		case TB_USR2:
		case TB_USR3:
		case TB_USR4:
		case TB_USR5:
		case TB_USR6:
		case TB_USR7:
		case TB_USR8:
			// probably should split these cases as they are implemented
			// { int Add_code_here_to_initialize_other_transition_boards; }
			break;

		case LB_DX_DC_UILB      : // Not an adapter
		case LB_EX_UILB         :
		case LB_CX_UILB         :
		case LB_ASLX_UILB		:
		case LB_ASLX_UCLB		:
		case LB_ASLX_AC_CAL:
		case LB_EX_UILBII       :
		case LB_UILB_DI         :
		case LB_DX_AC_CAL       :
		case LB_DPC_AC_CAL      :
		case LB_CX_ILB          :
		case LB_DPC_CHAN_JMP    :
		case LB_DPC_DRIVE_PV    :
		case LB_AMX_DC_ILB      :
		case LB_EX_AC_CAL       :
		case LB_EX_TPCAL        :
		case LB_EX_TPCAL2       :
		case LB_CX_TPCAL2       :
		case LB_EX_TPCAL3       :
		case LB_EX_FVLB         :
        case LB_EX_FVLB2        :
		case LB_CX_HVDP         :
		case LB_DCTM_HVLB		:
		case LB_DCTM_HCLB:
		case LB_CENTAUR_CAGE0   :
		case LB_CENTAUR_CAGE1   :
		case LB_FOREIGN         :
		case LB_NONE            :

		// Not an adapter:

		case LB_EX_RF_AUTO:
		case LB_EX_DRAGONRF_AUTOCAL:
        case LB_EX_DRAGONRF_HMMCAL:
		case LB_DMDX_DRAGONRF_AUTOCAL:
		case LB_DMDX_NIGHTHAWK:
		case LB_DMD_NIGHTHAWK:
		case LB_DMDX_CARDINAL_SRC_AND_NOISE_CAL:
		case LB_DMDX_CARDINAL_THRU_1_0DB:      
		case LB_DMDX_CARDINAL_RFSTD_A_OPEN:      
		case LB_DMDX_CARDINAL_RFSTD_B_SHORT:     
		case LB_DMDX_CARDINAL_RFSTD_C_50OHM:     
		case LB_DMDX_CARDINAL_RFSTD_D_75OHM:     
		case LB_DMDX_CARDINAL_THRU_ATTEN_1_10DB: 
		case LB_DMDX_CARDINAL_THRU_2_0DB:      
		case LB_DMDX_CARDINAL_THRU_ATTEN_2_10DB: 

		case LB_CX_RF_SRC:    case LB_DX_RF_SRC:
		case LB_CX_RF_SRCNF:                        case LB_EX_RF_SRCNF: case LB_RX_RF_SRCNF:
		case LB_CX_RF_THRU:   case LB_DX_RF_THRU:   case LB_EX_RF_THRU:  case LB_RX_RF_THRU:
		case LB_CX_RF_10DB:                         case LB_EX_RF_10DB:
		case LB_CX_RF_AUXMSR:
		case LB_CX_RF_CPLR:
		case LB_CX_RF_OPEN:   case LB_DX_RF_OPEN:   case LB_EX_RF_OPEN:  case LB_RX_RF_OPEN:
		case LB_CX_RF_SHORT:  case LB_DX_RF_SHORT:  case LB_EX_RF_SHORT: case LB_RX_RF_SHORT:
		case LB_CX_RF_LOAD:   case LB_DX_RF_LOAD:   case LB_EX_RF_LOAD:  case LB_RX_RF_LOAD:
		case LB_MBI_RF_SRCNF: case LB_PPI_RF_SRCNF: case LB_CENTAUR_RF_SRCNF:
		case LB_MBI_RF_THRU:  case LB_PPI_RF_THRU:  case LB_CENTAUR_RF_THRU:
		case LB_MBI_RF_10DB:  case LB_PPI_RF_10DB:  case LB_CENTAUR_RF_10DB:
		case LB_MBI_RF_OPEN:  case LB_PPI_RF_OPEN:
		case LB_MBI_RF_SHORT: case LB_PPI_RF_SHORT:
		case LB_MBI_RF_LOAD:  case LB_PPI_RF_LOAD:
			break;

		// Do not put a "default:" on this switch

	} // end switch (adapter)

	return true;

} // end DcvLoadboardInterface::HwInactivate()


// Query to get the OVI channel numbers according to loadboard
void DcvLoadboardInterface::SetOVIchannels(
	UINT  *masterVIDut, 
	UINT  *masterVIp, 
	UINT  *masterVIn, 
	UINT  *masterVIref, 
	UINT  *PCLKchan) 
{
	// LB_CX_ILB uses channels 1..5
	// UILB's use channels 1+2 only
	// Other loadboards don't support Awg/Dig

	LB_TYPE currentloadboard = GetLoadboardType();
	bool isCXILB = (currentloadboard == LB_CX_ILB);

	// Caller can pass NULL for uninteresting channels

	if ( masterVIDut ) *masterVIDut = (isCXILB) ? 1 : 1;
	if ( masterVIp   ) *masterVIp   = (isCXILB) ? 2 : 1;
	if ( masterVIn   ) *masterVIn   = (isCXILB) ? 3 : 2;
	if ( masterVIref ) *masterVIref = (isCXILB) ? 5 : 2;
	if ( PCLKchan    ) *PCLKchan    = (isCXILB) ? 4 : 2;
}



// DCTM_HVLB-related -------------------------------------------------
void DcvLoadboardInterface::close_switch(HVLB_SWITCHES switch_num)
{
  int switch_on = switch_num;
  unsigned int reg;
  unsigned char bit;

  reg = (switch_on / 8);
  bit = (switch_on % 8);
  hvlb_cpld_reg[reg] |= (1 << bit);

  if (switch_on < 64)
    sba->WriteDutBusRegister(reg, hvlb_cpld_reg[reg]);

  else if ( (switch_on >= 64) && (switch_on <= 127) )
  {
    hvlb_cpld_reg[0] &= ~(1 << HVLB_CHIP_SELA);
    sba->WriteDutBusRegister(0, hvlb_cpld_reg[0]);
    sba->WriteDutBusRegister(reg, hvlb_cpld_reg[reg]);
    hvlb_cpld_reg[0] |= (1 << HVLB_CHIP_SELA);
    sba->WriteDutBusRegister(0, hvlb_cpld_reg[0]);
  }

  else if ( (switch_on >= 128) && (switch_on <= 191) )
  {
    hvlb_cpld_reg[0] &= ~(1 << HVLB_CHIP_SELB);
    sba->WriteDutBusRegister(0, hvlb_cpld_reg[0]);
    sba->WriteDutBusRegister((reg - 8), hvlb_cpld_reg[reg]);
    hvlb_cpld_reg[0] |= (1 << HVLB_CHIP_SELB);
    sba->WriteDutBusRegister(0, hvlb_cpld_reg[0]);
  }
}

void DcvLoadboardInterface::open_switch(HVLB_SWITCHES switch_num)
{
  int switch_off = switch_num;
  unsigned int reg;
  unsigned char bit;

  reg = (switch_off / 8);
  bit = (switch_off % 8);
  hvlb_cpld_reg[reg] &= ~(1 << bit);

  if (switch_off < 64)
    sba->WriteDutBusRegister(reg, hvlb_cpld_reg[reg]);

  else if ( (switch_off >= 64) && (switch_off <= 127) )
  {
    hvlb_cpld_reg[0] &= ~(1 << HVLB_CHIP_SELA);
    sba->WriteDutBusRegister(0, hvlb_cpld_reg[0]);
    sba->WriteDutBusRegister(reg, hvlb_cpld_reg[reg]);
    hvlb_cpld_reg[0] |= (1 << HVLB_CHIP_SELA);
    sba->WriteDutBusRegister(0, hvlb_cpld_reg[0]);
  }

  else if ( (switch_off >= 128) && (switch_off <= 191) )
  {
    hvlb_cpld_reg[0] &= ~(1 << HVLB_CHIP_SELB);
    sba->WriteDutBusRegister(0, hvlb_cpld_reg[0]);
    sba->WriteDutBusRegister((reg - 8), hvlb_cpld_reg[reg]);
    hvlb_cpld_reg[0] |= (1 << HVLB_CHIP_SELB);
    sba->WriteDutBusRegister(0, hvlb_cpld_reg[0]);
  }
}

void DcvLoadboardInterface::close_switch(HCLB_SWITCHES switch_num)
{ 
    int switch_on = switch_num;
    unsigned int reg;
    unsigned char bit;

    reg = (switch_on / 8);
    bit = (switch_on % 8);
    hclb_cpld_reg[reg] &= ~(1 << bit);

    if(switch_on < 64)
        sba->WriteDutBusRegister(reg, hclb_cpld_reg[reg]);

    else if( (switch_on >= 64) && (switch_on <= 127) )
    {
        hclb_cpld_reg[0] &= ~(1 << HCLB_CHIP_SEL_A);
        sba->WriteDutBusRegister(0, hclb_cpld_reg[0]);
        sba->WriteDutBusRegister(reg, hclb_cpld_reg[reg]);
        hclb_cpld_reg[0] |= (1 << HCLB_CHIP_SEL_A);
        sba->WriteDutBusRegister(0, hclb_cpld_reg[0]);
    }
} 

void DcvLoadboardInterface::open_switch(HCLB_SWITCHES switch_num)
{
    int switch_off = switch_num;
    unsigned int reg;
    unsigned char bit;

    reg = (switch_off / 8);
    bit = (switch_off % 8);
    hclb_cpld_reg[reg] |= (1 << bit);

    if(switch_off < 64)
        sba->WriteDutBusRegister(reg, hclb_cpld_reg[reg]);

    else if( (switch_off >= 64) && (switch_off <= 127) )
    {
        hclb_cpld_reg[0] &= ~(1 << HCLB_CHIP_SEL_A);
        sba->WriteDutBusRegister(0, hclb_cpld_reg[0]);
        sba->WriteDutBusRegister(reg, hclb_cpld_reg[reg]);
        hclb_cpld_reg[0] |= (1 << HCLB_CHIP_SEL_A);
        sba->WriteDutBusRegister(0, hclb_cpld_reg[0]);
    }
}


////////////////////////////////////////////////////////////
// DcvLoadboardFeatures class implementation
////////////////////////////////////////////////////////////

DcvLoadboardFeatures* DcvLoadboardFeatures::m_singleton;

DcvLoadboardFeatures* DcvLoadboardFeatures::create() 
{
	if (!m_singleton)
	{
		m_singleton = new DcvLoadboardFeatures();
		m_singleton->CreateLookupTables();
	}
	return m_singleton;
}

bool DcvLoadboardFeatures::IsSystemCompatible(LB_TYPE m_loadbrdType, const std::string sysTypeName)
{
	if (LB_NONE == m_loadbrdType) {
		return true; // LB_NONE is compatible with all system types.
	}
	DcvLoadboardFeatures *features = DcvLoadboardFeatures::create();
	map<std::string, set<LB_TYPE> >::iterator it;
	it = features->m_SysTypeToLbType.find(sysTypeName);
	if (it != features->m_SysTypeToLbType.end())
	{
		set<LB_TYPE> &compatibleLoadboards((*it).second);
		if (compatibleLoadboards.count(m_loadbrdType))
			return true;
		return false; // Loadboard is not supported on this system.
	}
	return false; // System type is not in the m_SysTypeToLbType lookup table
}


//////////////////////////////////////////////////////////////////////
// Check compatibility between an instrument slot and a loadboard
//
// Used in Connect Check to decide whether it needs that loadboard.
// Other checkers should query the currently-installed loadboard,
// which calls this indirectly.
//   DcvLoadboardInterface::IsChickletCompatible(InstSlot);
//
// For chicklet-style loadboards:
//   * Confirms the loadboard has a chicklet slot corresponding to InstSlot.
//     (Assumes the right chicklet will be installed in the corresponding slot)
//   * Confirms there is at least one chicklet part number available for that instrument.
//
// For hardwired loadboards:
//   * Confirms the loadboard slot circuitry is correct for that instrument.

bool DcvLoadboardFeatures::IsInstrumentSlotCompatible(
	LB_TYPE            lbType, 
	TESTHEAD_SLOT_TYPE InstType,
	int                InstSlot)
{

	// Some instruments are supported by the UILBII with no chicklet.
	if ((lbType == LB_EX_UILBII) || (lbType == LB_UILB_DI))
	{
		if (InstType == TH_SLOT_PECHS) {
			// PECHS uses the UILBII but does not use a chicklet
			return true;
		}
		if (InstType == TH_SLOT_HSIO) {
			// HSIO uses the UILBII but does not use a chicklet
			return true;
		}
	}

	DcvLoadboardFeatures *features = create();
	SINGLE_CAGE lbMinCage;
	SINGLE_CAGE lbMaxCage;
	features->GetCages(lbType, lbMinCage, lbMaxCage);

	// Centaur loadboards (974-1015 and 974-1016) are limited
	// to one slot each.
	int instCage = CageForSlot(InstSlot);
	if (instCage > lbMaxCage) {
		return false; // e.g. Centaur cage 1 LB, Instrument slot 2
	}
	if (instCage < lbMinCage) {
		return false; // e.g. Centaur cage 0 LB, Instrument slot 34
	}

	if (IsChickletStyle(lbType))
	{
		// Confirm there is at least one chicklet part number available
		// for this instrument.

		DcvChickletFeatures *ChickletFeatures = DcvChickletFeatures::create();
		set<CHICKLET_TYPE> &compatibleChicklets = ChickletFeatures->GetCompatibleChicklets(InstType);
		if (compatibleChicklets.size() == 0) {
			return false;
		}
		return true;
	}

	// For hardwired loadboards:
	//   * Confirms the loadboard slot circuitry is correct for that instrument.
	// Do not put a "default:" statement on this switch;
	// let the compiler warn us when the switch does not cover all the enum's
	UINT lbSlot = instrumentSlotToLbSlot(InstSlot);
	int cageSlot = (InstSlot % OEM_TESTHEAD_SLOTS);
	switch (lbType)
	{
		case LB_DX_DC_UILB:      // Chicklet-style loadboards (covered above)
		case LB_CENTAUR_CAGE0:
		case LB_CENTAUR_CAGE1:
		case LB_CX_UILB:
		case LB_EX_UILB:
		case LB_EX_UILBII:
		case LB_UILB_DI:
		case LB_ASLX_UILB:
		case LB_ASLX_UCLB:
			return false;

		case LB_DPC_CHAN_JMP:    // These loadboards are not used by connect_ck
		case LB_DPC_DRIVE_PV:

		case LB_EX_RF_AUTO:
		case LB_EX_DRAGONRF_AUTOCAL:
        case LB_EX_DRAGONRF_HMMCAL:
		case LB_DMDX_DRAGONRF_AUTOCAL:
		case LB_DMDX_NIGHTHAWK:
		case LB_DMD_NIGHTHAWK:
		case LB_DMDX_CARDINAL_SRC_AND_NOISE_CAL:
		case LB_DMDX_CARDINAL_THRU_1_0DB:      
		case LB_DMDX_CARDINAL_RFSTD_A_OPEN:      
		case LB_DMDX_CARDINAL_RFSTD_B_SHORT:     
		case LB_DMDX_CARDINAL_RFSTD_C_50OHM:     
		case LB_DMDX_CARDINAL_RFSTD_D_75OHM:     
		case LB_DMDX_CARDINAL_THRU_ATTEN_1_10DB: 
		case LB_DMDX_CARDINAL_THRU_2_0DB:      
		case LB_DMDX_CARDINAL_THRU_ATTEN_2_10DB: 

		case LB_CX_RF_SRC:    case LB_DX_RF_SRC:
		case LB_CX_RF_SRCNF:                        case LB_EX_RF_SRCNF: case LB_RX_RF_SRCNF:
		case LB_CX_RF_THRU:   case LB_DX_RF_THRU:   case LB_EX_RF_THRU:  case LB_RX_RF_THRU:
		case LB_CX_RF_10DB:                         case LB_EX_RF_10DB:
		case LB_CX_RF_AUXMSR:
		case LB_CX_RF_CPLR:
		case LB_CX_RF_OPEN:   case LB_DX_RF_OPEN:   case LB_EX_RF_OPEN:  case LB_RX_RF_OPEN:
		case LB_CX_RF_SHORT:  case LB_DX_RF_SHORT:  case LB_EX_RF_SHORT: case LB_RX_RF_SHORT:
		case LB_CX_RF_LOAD:   case LB_DX_RF_LOAD:   case LB_EX_RF_LOAD:  case LB_RX_RF_LOAD:
		case LB_MBI_RF_SRCNF: case LB_PPI_RF_SRCNF: case LB_CENTAUR_RF_SRCNF:
		case LB_MBI_RF_THRU:  case LB_PPI_RF_THRU:  case LB_CENTAUR_RF_THRU:
		case LB_MBI_RF_10DB:  case LB_PPI_RF_10DB:  case LB_CENTAUR_RF_10DB:
		case LB_MBI_RF_OPEN:  case LB_PPI_RF_OPEN:
		case LB_MBI_RF_SHORT: case LB_PPI_RF_SHORT:
		case LB_MBI_RF_LOAD:  case LB_PPI_RF_LOAD:
		case LB_EX_FVLB:
		case LB_EX_FVLB2:

		case LB_NONE:
		case LB_FOREIGN:

		case TB_MBI:
		case TB_PPI:
		case TB_EXHF:
		case TB_EX2RASP:
		case TB_EX2BAPS:
		case TB_USR1:
		case TB_USR2:
		case TB_USR3:
		case TB_USR4:
		case TB_USR5:
		case TB_USR6:
		case TB_USR7:
		case TB_USR8:
		case TB_CENTAUR_ADAPT1:
		case TB_CENTAUR_ADAPT2:
			return false;

		case LB_AMX_DC_ILB:
		if (lbSlot == 1) {
			return (InstType == TH_SLOT_SBA  ) ||
			       (InstType == TH_SLOT_SSBA );
		}
		// Slots 2-21 all have the same resistors as OVI 3 (including slot 2)!
		if ((lbSlot >= 2) && (lbSlot <= 21))
		{
			return (InstType == TH_SLOT_HCOVI) ||
			       (InstType == TH_SLOT_HVVI ) ||
			       (InstType == TH_SLOT_OVI  ) ||
			       (InstType == TH_SLOT_VI16 ) ||
			       (InstType == TH_SLOT_VI16B);
		}
		return false; // end case LB_AMX_DC_ILB

		case LB_CX_ILB:
			switch (lbSlot)
			{
				case 1:
					return (InstType == TH_SLOT_SBA  ) ||
					       (InstType == TH_SLOT_SSBA );
				case 2:
					return (InstType == TH_SLOT_OVI);

				case 3: case 4: case 5:
				case 17: case 18: case 19: case 20: case 21:
					return (InstType == TH_SLOT_HCOVI) ||
					       (InstType == TH_SLOT_HVVI ) ||
					       (InstType == TH_SLOT_OVI  ) ||
					       (InstType == TH_SLOT_VI16 ) ||
					       (InstType == TH_SLOT_VI16B);

				case 6: case  7: case 8: case 14: case 15: case 16:
					return (InstType == TH_SLOT_AWGHR ) ||
					       (InstType == TH_SLOT_DIGHR ) ||
					       (InstType == TH_SLOT_AWGHSB) ||
					       (InstType == TH_SLOT_DIGHSB);

				default:
					return false; // All other Instrument vs. Slot combinations
			}
			return false; // end case LB_CX_ILB

		case LB_DCTM_HCLB:
		case LB_DCTM_HVLB:
			switch (lbSlot)
			{
				// HCLB/HVLB hardware is for LX only, slots 5,6,9, and 10
				case 5: case 6: case 9: case 10:
					return (InstType == TH_SLOT_DCTM);
				default:
				return false; // All other Instrument vs. Slot combinations
			}

		case LB_DPC_AC_CAL:
		case LB_ASLX_AC_CAL:
			// No need to check slot numbers, can't put DPC in wrong slots
			return (InstType == TH_SLOT_DPC);

		case LB_EX_TPCAL3:
			if ((InstType == TH_SLOT_DPC   ) ||
			    (InstType == TH_SLOT_PECFX ) ||
			    (InstType == TH_SLOT_PECHD ) ||
			    (InstType == TH_SLOT_PECHV ))
			{
				return true;
			}
			if (InstType != TH_SLOT_PECHS )
				return false;
			// PECHS is limited to the outer slots (away from the TMBD)
			if ((13 == cageSlot) || (14 == cageSlot))
				return true;
			if ((20 == cageSlot) || (21 == cageSlot))
				return true;
			return false;

		case LB_EX_TPCAL:
		case LB_EX_TPCAL2:
		case LB_EX_AC_CAL:
		case LB_CX_TPCAL2:
			return (InstType == TH_SLOT_DPC   ) ||
			       (InstType == TH_SLOT_PECFX ) ||
			       (InstType == TH_SLOT_PECHV );

		case LB_DX_AC_CAL:
			return (InstType == TH_SLOT_DPC   );

		case LB_CX_HVDP:
			return (InstType == TH_SLOT_HVDP  );

		// Do not put a "default:" on this switch

	}

	// No loadboard, or unrecognized loadboard, the DUT IO Test is skipped.
	if ((lbType == LB_NONE) || (lbType == LB_FOREIGN)) {
		return false;
	}
	return true;

} // end DcvLoadboardFeatures::IsInstrumentSlotCompatible()


////////////////////////////////////////////////////////////
// 
bool DcvLoadboardFeatures::IsChickletStyle(LB_TYPE lbType)
{
	DcvLoadboardFeatures *features = create();
	set<LB_TYPE>::iterator it = features->m_ChickletStyle.find(lbType);
	if (it == features->m_ChickletStyle.end()) {
		return false;
	}
	return true;

} // end DcvLoadboardFeatures::IsChickletStyle()

////////////////////////////////////////////////////////////
// 
bool DcvLoadboardFeatures::IsCentaur(LB_TYPE lbType)
{
	// Transition Boards
	if ((lbType == TB_CENTAUR_ADAPT1 ) || // Transition boards
	    (lbType == TB_CENTAUR_ADAPT2 ) ||
	    (lbType == LB_CENTAUR_CAGE0  ) || // Loadboards
	    (lbType == LB_CENTAUR_CAGE1  ))
	{
		return true;
	}
	return false;
} // end DcvLoadboardFeatures::IsCentaur()


////////////////////////////////////////////////////////////
// DcvLoadboardFeatures::SetCage()
// There are only two cage-restricted loadboards,
// and they are each restricted to a single cage,
// so only one cage number is needed to enforce the restriction
// All other loadboards (i.e. not in the m_SingleCage map)
// support the same number of cages as the system.
// 
void DcvLoadboardFeatures::SetCage(LB_TYPE lbType, SINGLE_CAGE theCage)
{

	DcvLoadboardFeatures *features = create();
	features->m_SingleCage[lbType] = theCage;

} // end DcvLoadboardFeatures::SetCage()


////////////////////////////////////////////////////////////
// Note:
//   * SINGLE_CAGE cage numbers are 1-based 1..4 not 0..3

void DcvLoadboardFeatures::GetCages(LB_TYPE lbType, SINGLE_CAGE &firstCage, SINGLE_CAGE &lastCage)
{
	DcvLoadboardFeatures *features = create();
	map<LB_TYPE, SINGLE_CAGE>::iterator it = features->m_SingleCage.find(lbType);
	if (it != features->m_SingleCage.end())
	{
		firstCage = lastCage = (*it).second;
		return;
	}
	// Not in the map means "no cage restrictions";
	// use the maximum cages for this system type
	firstCage = CAGE_1;
	lastCage = CAGE_4;
	if (features->IsSystemCompatible(lbType, "CX"))
		lastCage = CAGE_1;
	else if (features->IsSystemCompatible(lbType, "DX"))
		lastCage = CAGE_1;
	return;

} // end DcvLoadboardFeatures::GetCages()


// slotCount = the maximum Chicklet slot number
void DcvLoadboardFeatures::SetChickletSlotsPerCage(LB_TYPE lbType, int slotCount)
{
	DcvLoadboardFeatures *features = create();
	features->m_ChickletStyle.insert(lbType);
	features->m_ChickletSlotsPerCage[lbType] = slotCount;

} // end DcvLoadboardFeatures::SetChickletSlotsPerCage();


// Only applies to Chicklet-style loadboards; others return 0
unsigned int DcvLoadboardFeatures::GetChickletSlotsPerCage(LB_TYPE lbType)
{
	DcvLoadboardFeatures *features = create();
	map<LB_TYPE, int>::iterator it = features->m_ChickletSlotsPerCage.find(lbType);
	unsigned int retVal = 0; 
	if (it != features->m_ChickletSlotsPerCage.end()) {
		retVal = (*it).second;
	}
	return retVal;
} // end DcvLoadboardFeatures::GetChickletSlotsPerCage();



////////////////////////////////////////////////////////////
unsigned int DcvLoadboardFeatures::getMinRevision(LB_TYPE lbType)
{
	DcvLoadboardFeatures *features = create();
	unsigned int minRev = 0;
	map<LB_TYPE, unsigned int>::iterator it;
	it = features->m_MinimumRev.find(lbType);
	if (it != features->m_MinimumRev.end())
	{
		minRev = (*it).second;
	}
	return minRev;
}

//double PowerMonitorVoltage(LB_TYPE loadboard);  //?????
//////End DcvLoadboardFeatures functions /////////////


////////////////////////////////////////////////////////////
//  ChickletFeatures Class implementation
////////////////////////////////////////////////////////////

DcvChickletFeatures* DcvChickletFeatures::m_chickletFeatures = NULL;

// Adds the basic information (part number, description) about one chicklet
void DcvChickletFeatures::AddChicklet     (CHICKLET_TYPE type, string partnum,  string descr)
{
	SetPartNumber   (type, partnum);
	SetDescription  (type, descr);
}

// Each of these methods add one piece of information about a chicklet
void DcvChickletFeatures::SetPartNumber   (CHICKLET_TYPE type, string partNum)
{
	m_TypeToPartNum[type] = partNum;
	m_PartNumToType[partNum] = type;
}
void DcvChickletFeatures::SetDescription  (CHICKLET_TYPE type, string descr)
{
	m_TypeToDescription[type] = descr;
}

// Singleton only: Mark the chicklet compatible
// with the DutIO test (and connect_ck) for the specified instrument
void DcvChickletFeatures::SetDutIOCompatible(CHICKLET_TYPE type, TESTHEAD_SLOT_TYPE InstType)
{
	m_DutIoCompatible[InstType].insert(type);
}


// Create the lookup tables in the singleton.
// Some chicklets have 956- part numbers, and some have 974- part numbers.
void DcvChickletFeatures::CreateLookupTables()
{
	DcvChickletFeatures *features = create();
	if (this != features)
		return;

	AddChicklet(       CHICKLET_SBA, "956-0290", "Sba,Ssba"         );
	SetDutIOCompatible(CHICKLET_SBA     , TH_SLOT_SBA      );
	SetDutIOCompatible(CHICKLET_SBA     , TH_SLOT_SSBA     );

	AddChicklet(       CHICKLET_OVI, "956-0284", "Generic VI"  );
	SetDutIOCompatible(CHICKLET_OVI     , TH_SLOT_OVI      );
	SetDutIOCompatible(CHICKLET_OVI     , TH_SLOT_VI16     );
	SetDutIOCompatible(CHICKLET_OVI     , TH_SLOT_VI16B    );
	SetDutIOCompatible(CHICKLET_OVI     , TH_SLOT_HVVI     );
	SetDutIOCompatible(CHICKLET_OVI     , TH_SLOT_HCOVI    );
	SetDutIOCompatible(CHICKLET_OVI     , TH_SLOT_VS1K    );
#ifdef    WIN32
	SetDutIOCompatible(CHICKLET_OVI     , TH_SLOT_VSX   );
#endif /* WIN32 */

	AddChicklet(       CHICKLET_PADPS1, "956-1657", "PADPS1 VI");
	SetDutIOCompatible(CHICKLET_PADPS1    , TH_SLOT_PADPS1 );

	AddChicklet(       CHICKLET_DSP, "956-0287", "DSP"         );
	SetDutIOCompatible(CHICKLET_DSP     , TH_SLOT_DIGHSB   );
	SetDutIOCompatible(CHICKLET_DSP     , TH_SLOT_AWGHSB   );
	SetDutIOCompatible(CHICKLET_DSP     , TH_SLOT_DIGHR    );
	SetDutIOCompatible(CHICKLET_DSP     , TH_SLOT_AWGHR    );

	AddChicklet(       CHICKLET_DSQ     , "956-0291",        "DSQ");
	SetDutIOCompatible(CHICKLET_DSQ     , TH_SLOT_DSQ   );

	AddChicklet(       CHICKLET_PECHD   , "956-0292-01",     "PECFX2,PECFX1,PECHV,DPC,DVMCHCD");
	SetDutIOCompatible(CHICKLET_PECHD   , TH_SLOT_PECHD );
    SetDutIOCompatible(CHICKLET_PECHD   , TH_SLOT_DVM_CHCD );

	AddChicklet(       CHICKLET_PEC     , "956-0292-00",     "PECFX1,PECHV,DPC");
	// The 16-pin chicklet works for all 16-pin PEC's
	SetDutIOCompatible(CHICKLET_PEC     , TH_SLOT_DPC   );
	SetDutIOCompatible(CHICKLET_PEC     , TH_SLOT_HVDP  );
	SetDutIOCompatible(CHICKLET_PEC     , TH_SLOT_PECFX );
	SetDutIOCompatible(CHICKLET_PEC     , TH_SLOT_PECHV );
	// The 32-pin chicklet will work for PECFX1,PECHV, and DPC, but not HVDP
	SetDutIOCompatible(CHICKLET_PECHD   , TH_SLOT_DPC   );
	SetDutIOCompatible(CHICKLET_PECHD   , TH_SLOT_PECFX );
	SetDutIOCompatible(CHICKLET_PECHD   , TH_SLOT_PECHV );

	AddChicklet(       CHICKLET_QFVI    , "956-1105",        "QFVI");
	SetDutIOCompatible(CHICKLET_QFVI    , TH_SLOT_QFVI  );

	AddChicklet(       CHICKLET_QTMU    , "956-1067", "QTMU"        );
	SetDutIOCompatible(CHICKLET_QTMU    , TH_SLOT_QTMU);

	AddChicklet(       CHICKLET_TMBD1   , "956-1022", "TMBD,DSQ"        );
	AddChicklet(       CHICKLET_TMBD3   , "956-1122", "TMBD3,DSQ"       );
	// There are 2 chicklets for TH_SLOT_TMBDFX:
	SetDutIOCompatible(CHICKLET_TMBD3   , TH_SLOT_TMBDFX);
	SetDutIOCompatible(CHICKLET_TMBD1   , TH_SLOT_TMBDFX);
	SetDutIOCompatible(CHICKLET_TMBD3   , TH_SLOT_DSQ   );
	SetDutIOCompatible(CHICKLET_TMBD1   , TH_SLOT_DSQ   );

	AddChicklet(       CHICKLET_DCTM    , "956-1174", "DCTM"        );
	SetDutIOCompatible(CHICKLET_DCTM    , TH_SLOT_DCTM);

	AddChicklet(       CHICKLET_ASLMUX  , "974-1338", "ASL MUX" );
	// Can't be marked compatible, because the ASL MUX
	// is not recognized by IDrivers/Inventory (no eeprom).

#ifdef    WIN32
	/////////////////////////////////////////////////////////
	//VKamenet
	AddChicklet(       CHICKLET_DVI    , "974-1345", "ASL DVI"        );
	SetDutIOCompatible(CHICKLET_DVI    , TH_SLOT_AXIA);

	AddChicklet(       CHICKLET_XVI_OVI, "974-1344", "ASL XVI/OVI"    );
	SetDutIOCompatible(CHICKLET_XVI_OVI, TH_SLOT_AXIA);

	AddChicklet(       CHICKLET_TMU    , "974-1347", "ASL TMU"        );
	SetDutIOCompatible(CHICKLET_TMU    , TH_SLOT_AXIA);

	AddChicklet(       CHICKLET_DDD    , "974-1351", "ASL DDD"        );
	SetDutIOCompatible(CHICKLET_DDD    , TH_SLOT_AXIA);

	AddChicklet(       CHICKLET_ACS    , "974-1350", "ASL ACS"        );
	SetDutIOCompatible(CHICKLET_ACS    , TH_SLOT_AXIA);

	AddChicklet(       CHICKLET_PRO_DIG, "974-1343", "ASL PRO Dig"    );
	SetDutIOCompatible(CHICKLET_PRO_DIG, TH_SLOT_AXIA);

	AddChicklet(       CHICKLET_DCC    , "974-1352", "ASL DCC"        );
	SetDutIOCompatible(CHICKLET_DCC    , TH_SLOT_AXIA);

	AddChicklet(       CHICKLET_DOAL   , "974-1349", "ASL DOAL"       );
	SetDutIOCompatible(CHICKLET_DOAL   , TH_SLOT_AXIA);

	AddChicklet(       CHICKLET_PVI    , "974-1348", "ASL PVI"        );
	SetDutIOCompatible(CHICKLET_PVI    , TH_SLOT_AXIA);

	AddChicklet(       CHICKLET_CPRB   , "974-1358", "CPRB"           );
	SetDutIOCompatible(CHICKLET_CPRB   , TH_SLOT_AXIA);

	//////////////////////////////////////////////////////////
#endif /* WIN32 */

	AddChicklet(CHICKLET_UNKNOWN , ""        , "Unrecognized Chicklet" );
	AddChicklet(CHICKLET_NONE    , "Empty"   , "No Chicklet" );

}

DcvChickletFeatures* DcvChickletFeatures::create() 
{
	if (!m_chickletFeatures)
	{
		m_chickletFeatures = new DcvChickletFeatures();
		m_chickletFeatures->CreateLookupTables();
	}
	return m_chickletFeatures;
}



// Lookup the description of the specified CHICKLET_TYPE enum value
string DcvChickletFeatures::getDescription(CHICKLET_TYPE chickletType)
{
	DcvChickletFeatures *features = DcvChickletFeatures::create();
	map<CHICKLET_TYPE, string>::iterator it;
	it = features->m_TypeToDescription.find(chickletType);
	string desc;
	if (it != features->m_TypeToDescription.end())
	{
		desc = (*it).second;
		return desc;
	}
	printf("Unknown chickletType value (%d) in DcvChickletFeatures::getDescription()\n",
		chickletType);
	desc = string("Unknown chickletType value in DcvChickletFeatures::getDescription()");
	return desc;
}

// Lookup the part number of the specified CHICKLET_TYPE enum value
string DcvChickletFeatures::getPartNum(CHICKLET_TYPE chickletType)
{
	DcvChickletFeatures *features = DcvChickletFeatures::create();
	map<CHICKLET_TYPE, string>::iterator it;
	it = features->m_TypeToPartNum.find(chickletType);
	string partNum;
	if (it != features->m_TypeToPartNum.end())
	{
		partNum = (*it).second;
		return partNum;
	}
	printf("Unknown chickletType value (%d) in DcvChickletFeatures::getPartNum()\n",
		chickletType);
	partNum = string("Unknown chickletType value in DcvChickletFeatures::getPartNum()");
	return partNum;
}


// Lookup the CHICKLET_TYPE enum value of the specified part number 
// Used to identify a chicklet after reading the chicklet's eeprom
// Assume that reading the chicklet was successful.
CHICKLET_TYPE DcvChickletFeatures::getChickletType (StiFlashHeader &chickletEEprom)
{
	DcvChickletFeatures *features = DcvChickletFeatures::create();
	map<string, CHICKLET_TYPE>::iterator it;
	const char *partNum = chickletEEprom.GetPartNumber();
	const char *version = chickletEEprom.GetBoardVersion();
	char partNumVers[32];
	snprintf(partNumVers, sizeof(partNumVers), "%s-%s", partNum, version);

	// Lookup the part number and version, e.g. 956-0292-01
	it = features->m_PartNumToType.find(partNumVers);
	if (it == features->m_PartNumToType.end())
	{
		// Not found with the -01
		// Lookup the part number only (without the -01 version), e.g. 956-0292

		it = features->m_PartNumToType.find(partNum);
		if (it == features->m_PartNumToType.end()) {
			return CHICKLET_UNKNOWN;
		}
	}
	CHICKLET_TYPE chickletType = (*it).second;
	return chickletType;
}

// Lookup to see if the specified chicklet and instrument are compatible for DutIO tests.

bool DcvChickletFeatures::IsDutIOCompatible(TESTHEAD_SLOT_TYPE InstType, CHICKLET_TYPE chickletType)
{
	DcvChickletFeatures *features = DcvChickletFeatures::create();
	set<CHICKLET_TYPE> &compatibleChicklets = features->GetCompatibleChicklets(InstType);
	set<CHICKLET_TYPE>::iterator it = compatibleChicklets.find(chickletType);
	if (it != compatibleChicklets.end()) {
		return true;
	}
	return false; // Chicklet does not match the instrument
}

// Get the set of chicklets which are compatible with the specified instrument type
// Returns an empty set if there are no chicklets compatible with the instrument
// Side effect:
//   Creates an empty set in the lookup table,
//   if there are no chicklets compatible with the instrument

set<CHICKLET_TYPE> &DcvChickletFeatures::GetCompatibleChicklets(TESTHEAD_SLOT_TYPE InstType)
{
	DcvChickletFeatures *features = DcvChickletFeatures::create();

	return features->m_DutIoCompatible[InstType];
}

////////////////////////////////////////////////////////////
// end DcvChickletFeatures Class implementation
////////////////////////////////////////////////////////////

