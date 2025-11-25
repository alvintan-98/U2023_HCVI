/*************************************************************************\
* (c) Copyright 2010-2016 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "XseriesIdTranslator.h"
#include "testerbus/hwaccess/HWContext.h"
#include <map>                          // for std::map
#include <fstream>

using namespace LTXC;
using namespace LTXC::Xseries;

namespace /*static*/ {

	// These strings must be in an unnamed namespace, (== static)
	// because they are referenced (not copied) by the instrument configurators.

	const std::string _STRING_null;

	// These are required in order to recognize the part number as valid:

	const std::string     _SYSNAME_CX         ( "CX"    );
	const std::string     _SYSNAME_DX         ( "DX"    );
	const std::string     _SYSNAME_RX         ( "RX"    );
	const std::string     _SYSNAME_EX         ( "EX"    );
	const std::string     _SYSNAME_LX         ( "LX"    );
	const std::string     _SYSNAME_MX         ( "MX"    );
	const std::string     _SYSNAME_MX20C      ( "MX20C" );
	const std::string     _SYSNAME_POKY       ( "POKY"  );

	// Simulated eeprom content for Xseries boards adapted to Phoenix
	//
	//                                         vendor  name           var.rev   partNum       serialnum
	//                                        ------  -------------  -------  --------    ---------
	Core::InstrumentId const _sim_AWGHR       ("LTXC", "AWGHR",       "00.AR", "974-0239", "AWGHR"    );
	Core::InstrumentId const _sim_AWGHS       ("LTXC", "AWGHS",       "00.AS", "974-0250", "AWGHS"    );
	Core::InstrumentId const _sim_AWGHSB      ("LTXC", "AWGHSB",      "00.AB", "974-1005", "AWGHSB"   );
	Core::InstrumentId const _sim_SWGHSB      ("LTXC", "SWGHSB",      "00.SB", "974-1157", "SWGHSB"   );
	Core::InstrumentId const _sim_DCTM        ("LTXC", "DCTM",        "00.TM", "974-1123", "DCTM"     );
	Core::InstrumentId const _sim_DIGHR       ("LTXC", "DIGHR",       "00.DR", "974-0240", "DIGHR"    );
	Core::InstrumentId const _sim_DIGHS       ("LTXC", "DIGHS",       "00.DS", "974-0241", "DIGHS"    );
	Core::InstrumentId const _sim_DIGHSB      ("LTXC", "DIGHSB",      "00.DB", "974-1004", "DIGHSB"   );
	Core::InstrumentId const _sim_HCOVI       ("LTXC", "HCOVI",       "00.HO", "974-1014", "HCOVI"    );
	Core::InstrumentId const _sim_PADPS1     ("LTXC", "PADPS1",      "00.PD", "974-1647", "PADPS1"  );
	Core::InstrumentId const _sim_HSIO        ("LTXC", "HSIO",        "00.RB", "974-1253", "HSIO"     );
	Core::InstrumentId const _sim_MMWSLOT     ("LTXC", "MMW_SLOT",    "00.AA", "974-1844", "MMWSLOT"  );
	Core::InstrumentId const _sim_OVI         ("LTXC", "OCTAL_VI",    "00.VO", "974-0122", "OVI"      );
	Core::InstrumentId const _sim_CARDINAL    ("LTXC", "CARDINAL",    "00.AA", "979-1695", "CARDINAL" );
	Core::InstrumentId const _sim_RF32_BRICK  ("LTXC", "RF32_BRICK",  "00.RB", "979-1259", "RF32BRIK" );
	Core::InstrumentId const _sim_RAVEN       ("LTXC", "RAVEN",       "00.RB", "979-1773", "RAVEN"    );
	Core::InstrumentId const _sim_RD_BRICK    ("LTXC", "RED_DRAGON",  "00.RB", "979-1748", "RDBRICK"  );
	Core::InstrumentId const _sim_RD6_BRICK   ("LTXC", "RED_DRAGON_6G","00.RB","979-1764", "RDBRICK"  );
	Core::InstrumentId const _sim_HEX_VI      ("LTXC", "HEX_VI",      "00.VH", "974-0230", "VI16"     );
	Core::InstrumentId const _sim_HEX_VIB     ("LTXC", "HEX_VIB",     "00.VB", "974-1025", "VI16B"    );
	Core::InstrumentId const _sim_QFVI        ("LTXC", "QFVI_VI",     "00.VQ", "974-1073", "QFVI"     );
	Core::InstrumentId const _sim_QTMP        ("LTXC", "QTMP",        "00.TP", "974-1111", "QTMP"     );
	Core::InstrumentId const _sim_QTMU        ("LTXC", "QTMU",        "00.TU", "974-1045", "QTMU"     );

	//--------------------------------------------------------------------------
	// Convert a part number and version into 2 separate strings,
	// where the partNum output is exactly 8 digits (333-4444)
	// and the version is exactly 2 digits (01)
	// Shorter fields are expanded by adding leading zeros,
	// 
	// Example: The inputs, when concatenated with "-" separator,
	// could be any of:
	//   974-12, 974-012-0, 974-12-00-AA, 0000974-000012-00000-99999
	// PartNum output is:
	//   974-0012
	// Version output (the 3rd field) is:
	//   "00"
	void eight_digit_partNum(
		const std::string inPart,
		const std::string inVers,
		std::string &outPart,
		std::string &outVers)
	{
		std::string prefixMainVers(inPart + "-" + inVers);
		const char *p = prefixMainVers.c_str();
		unsigned int partPrefix  = 0;
		unsigned int partNumMain = 0;
		unsigned int versionNum  = 0;
		sscanf(p, "%u-%u-%u", &partPrefix, &partNumMain, &versionNum);

		char partNumBuf[20];
		sprintf(partNumBuf, "%03d-%04d", partPrefix, partNumMain);
		outPart = partNumBuf;

		char versNumBuf[20];
		snprintf(versNumBuf, sizeof(versNumBuf), "%02d", versionNum);
		outVers = versNumBuf;
	}

	// Returns a string "len" bytes or shorter,
	// with no extra characters such as '\0' or junk at the end
	std::string terminate_string(const char *inPtr, size_t len)
	{
		// 32 is enough for the longest field in either Instrument or Chicklet
		char buf[32];
		strncpy(buf, inPtr, len);
		buf[len] = '\0'; // At least one '\0'
		return buf;
	}

	std::ostream &logErr() {
		static std::ofstream ofile("/tmp/XsIdEepromErr.log",std::ios_base::app);
		return ofile;
	}
}; // end namespace ::

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// simId to SystemTypeName (CX, EX, LX, MX ...) converter.
const std::string &XseriesIdTranslator::systemTypeName(const Core::InstrumentId &id, unsigned int cageCount)
{
	// Backplane part numbers may or may not be in the user_config file,
	// but there is usually at least one use of the BACKPLANE name.
	// Look at the name first.
	// Add LTXC_ (if not already present) before comparison
	// to the e.g. "OCTAL_VI", "HCOVI"

	std::string partName(id.partName());
	if (partName.find("LTXC_") != 0) {
		partName = std::string("LTXC_") + id.partName();
	}

	if (partName == "LTXC_CX_BACKPLANE"     ) return _SYSNAME_CX;
	if (partName == "LTXC_DX_BACKPLANE"     ) return _SYSNAME_DX;
	if (partName == "LTXC_POKY_BACKPLANE"   ) return _SYSNAME_POKY;
	if (partName == "LTXC_RX_BACKPLANE"     ) return _SYSNAME_RX;
	if (partName == "LTXC_EX_BACKPLANE"     ) return _SYSNAME_EX;
	if (partName == "LTXC_EX_BACKPLANE"     ) return _SYSNAME_EX;
	if (partName == "LTXC_LX_BACKPLANE"     ) return _SYSNAME_LX;
	if (partName == "LTXC_MX_BACKPLANE"     )
	{
	  if (cageCount == 1)                    return _SYSNAME_LX;
	  else                                   return _SYSNAME_MX;
	}
	if (partName == "LTXC_MX20C_BACKPLANE"  ) return _SYSNAME_MX20C;
	// No match for the testhead name, try the part number

	//--------------------------------------------------------------------------
	std::string partNum;
	std::string versStr;

	eight_digit_partNum(id.partNum(), id.variationId(), partNum, versStr);
	unsigned int versionNum(atoi(versStr.c_str()));

	// Backplane part numbers
	if (partNum == "956-0164") return _SYSNAME_CX;
	if (partNum == "956-0260") return _SYSNAME_DX;
	if (partNum == "956-0192") return _SYSNAME_POKY;

	if (partNum == "956-0249") {
		if (versionNum == 0)   return _SYSNAME_RX;
		else                   return _SYSNAME_EX;
	}

	if (partNum == "956-1030")
	{
		if (versionNum < 20) {
		  if (cageCount == 1)  return _SYSNAME_LX;
		  else                 return _SYSNAME_MX;
		}
		else                   return _SYSNAME_MX20C;
	}

	return _STRING_null;
}

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// Our static simId converter.
std::string XseriesIdTranslator::lookupTypeName(const Core::InstrumentId &id, unsigned int cageCount)
{

	//--------------------------------------------------------------------------
	// Standardize the partNum as "974-1234" and versStr "01"
	std::string partNum;
	std::string versStr;

	eight_digit_partNum(id.partNum(), id.variationId(), partNum, versStr);

	unsigned int versionNum(atoi(versStr.c_str()));
	//--------------------------------------------------------------------------
	// Chicklets:

	if (partNum == "956-0290") return "LTXC_CHICKLET_SBA_SSBA";
	if (partNum == "956-0284") return "LTXC_CHICKLET_GENERIC_VI";
	if (partNum == "956-0287") return "LTXC_CHICKLET_DSP";
	if (partNum == "956-0291") return "LTXC_CHICKLET_DSQ";
	if (partNum == "956-0292")
	{
		if (versionNum == 0)   return "LTXC_CHICKLET_PECFX1_PECHV_DPC";
		else                   return "LTXC_CHICKLET_PECFX2_PECFX1_PECHV_DPC_DVMCHCD";
	}
	if (partNum == "956-1105") return "LTXC_CHICKLET_PPVI_QFVI";
	if (partNum == "956-0289") return "LTXC_CHICKLET_PPVI";
	if (partNum == "956-1067") return "LTXC_CHICKLET_QTMU";
	if (partNum == "956-1022") return "LTXC_CHICKLET_TMBD_DSQ";
	if (partNum == "956-1122") return "LTXC_CHICKLET_TMBD3_DSQ";
	if (partNum == "956-1174") return "LTXC_CHICKLET_DCTM";
	if (partNum == "956-1338") return "LTXC_CHICKLET_ASL_MUX";
	if (partNum == "974-1338") return "LTXC_CHICKLET_ASL_MUX";
	if (partNum == "956-1657") return "LTXC_CHICKLET_PADPS1";

	// Loadboards and Adapters (= Transition Boards)
	// Sorted by part number
	// Custom driver name is derived from first space-separated word e.g. LTXC_EX_UILB.so

	if (partNum == "858-0606") return "LTXC_TB_MBI transition board";
	if (partNum == "858-1137") return "LTXC_TB_PPI transition board";
	if (partNum == "858-1252") return "LTXC_MBI_RFSTD-B Short Loadboard";
	if (partNum == "858-1253") return "LTXC_MBI_RFSTD-A Open Loadboard";
	if (partNum == "865-3047") return "LTXC_PPI_RFSRCNF Loadboard with Noise Filter";
	if (partNum == "865-3048") return "LTXC_PPI_RFMSP Thru Loadboard";
	if (partNum == "865-3049") return "LTXC_PPI_RFSTD-A Open Loadboard";
	if (partNum == "865-3050") return "LTXC_PPI_RFSTD-B Short Loadboard";
	if (partNum == "865-3051") return "LTXC_PPI_RFSTD-C Loadboard";
	if (partNum == "974-0076") return "LTXC_DX_UILB";
	if (partNum == "974-0085") return "LTXC_DX_DDP_AC_CAL Loadboard";
	if (partNum == "974-0209")
	{
		if (versionNum == 0) return "LTXC_CX_RFSRC Loadboard";
		else                 return "LTXC_CX_RFSRCNF Loadboard with Noise Filter";
	}
	if (partNum == "974-0210") return "LTXC_CX_RFMSP Thru Loadboard";
	if (partNum == "974-0211") return "LTXC_CX_RFMSS Aux Measure Loadboard";
	if (partNum == "974-0212") return "LTXC_CX_RFMSC Coupler Loadboard";
	if (partNum == "974-0213") return "LTXC_CX_RFSTD-A Open Loadboard";
	if (partNum == "974-0214") return "LTXC_CX_RFSTD-B Short Loadboard";
	if (partNum == "974-0215") return "LTXC_CX_RFSTD-C Loadboard";
	if (partNum == "974-0219") return "LTXC_CX_DPC_AC_CAL Loadboard";
	if (partNum == "974-0223") return "LTXC_CX_ILB Interconnect Loadboard";
	if (partNum == "974-0246") return "LTXC_DPC Chan JMP Cal Loadboard";
	if (partNum == "974-0247") return "LTXC_CX PPVI Loadboard";
	if (partNum == "974-0248") return "LTXC_CX HVDP Loadboard";
	if (partNum == "974-0272") return "LTXC_DPC Drive PV Cal Loadboard";
	if (partNum == "974-0282") return "LTXC_RX Interconnect Loadboard";
	if (partNum == "974-0295") return "LTXC_EX DDP AC Cal Loadboard";
	if (partNum == "974-0296") return "LTXC_EX_UILB";
	if (partNum == "974-1007") return "LTXC_CX_RFMSA 10db Thru Loadboard";
	if (partNum == "974-1013") return "LTXC_CENTAUR type 1 Probe Adapter";
	if (partNum == "974-1015") return "LTXC_CENTAUR cage 0 UILB";
	if (partNum == "974-1016") return "LTXC_CENTAUR cage 1 UILB";
	if (partNum == "974-1017") return "LTXC_FX_TPCAL2";
	if (partNum == "974-1018") return "LTXC_FX_FVLB";
	if (partNum == "974-1021") return "LTXC_CX_FCS_PPVI Loadboard";
	if (partNum == "974-1029") return "LTXC_FX_TPCAL";
	if (partNum == "974-1034") return "LTXC_EX_RFSRCNF Loadboard with Noise Filter";
	if (partNum == "974-1035") return "LTXC_EX_RFMSP Thru Loadboard";
	if (partNum == "974-1036") return "LTXC_EX_RFSTD-A Open Loadboard";
	if (partNum == "974-1037") return "LTXC_EX_RFSTD-B Short Loadboard";
	if (partNum == "974-1038") return "LTXC_EX_RFSTD-C Loadboard";
	if (partNum == "974-1039") return "LTXC_EX_RFMSA 10db Thru Loadboard";
	if (partNum == "974-1043") return "LTXC_EX_FCS Loadboard";
	if (partNum == "974-1047") return "LTXC_RASP_EX_HF_ADAPTER";
	if (partNum == "974-1048") return "LTXC_BAPS_EX_HF_ADAPTER";
	if (partNum == "974-1049") return "LTXC_USR1_EX_HF_ADAPTER";
	if (partNum == "974-1050") return "LTXC_USR2_EX_HF_ADAPTER";
	if (partNum == "974-1051") return "LTXC_USR3_EX_HF_ADAPTER";
	if (partNum == "974-1052") return "LTXC_USR4_EX_HF_ADAPTER";
	if (partNum == "974-1053") return "LTXC_USR5_EX_HF_ADAPTER";
	if (partNum == "974-1054") return "LTXC_USR6_EX_HF_ADAPTER";
	if (partNum == "974-1055") return "LTXC_USR7_EX_HF_ADAPTER";
	if (partNum == "974-1056") return "LTXC_USR8_EX_HF_ADAPTER";
	if (partNum == "974-1058") return "LTXC_MX20C_TPCAL2";
	if (partNum == "974-1064") return "LTXC_CX_UILB";
	if (partNum == "974-1071") return "LTXC_FX_TPCAL3";
	if (partNum == "974-1075") return "LTXC_FX_FVLB2";
	if (partNum == "974-1112") return "LTXC_CENTAUR type 2 Probe Adapter";
	if (partNum == "974-1155") return "LTXC_EX_DCTM_HVLB Loadboard";
	if (partNum == "974-1164") return "LTXC_EX_UILBII";
//	if (partNum == "974-1173") return "LTXC_EX_RF_AUTO";
	if (partNum == "974-1173") return "LTXC_RF_AUTO_LB";
	if (partNum == "974-1197") return "LTXC_EX_DCTM_HCLB Loadboard";
	if (partNum == "974-1275") return "LTXC_ASLx_UILB";
	if (partNum == "974-1284") return "LTXC_ASLx_DDP_AC_CAL";
	if (partNum == "974-3230") return "LTXC_MSRF_EX_HF_ADAPTER";
	if (partNum == "974-1553") return "LTXC_NIGHTHAWK_LB"; // DMD
	if (partNum == "974-1554") return "LTXC_NIGHTHAWK_LB"; // DMDx
	if (partNum == "974-1674") return "LTXC_STEPBUSIII";
	if (partNum == "979-2030") return "LTXC_PORTEXP_AUTOCAL_LB"; // EX
	if (partNum == "979-1311") return "LTXC_DRAGONRF_AUTOCAL_LB"; // EX
	if (partNum == "979-1629") return "LTXC_DRAGONRF_HMMCAL_LB";  // EX
	if (partNum == "979-1365") return "LTXC_DRAGONRF_AUTOCAL_LB"; // DMDx
	if (partNum == "974-1723" && versionNum == 00) return "LTXC_CARDINAL_SRC_AND_NOISE_CAL_LB"; // DMDx
	if (partNum == "974-1723" && versionNum == 10) return "LTXC_CARDINAL_THRU_1_0DB_LB"; // DMDx
	if (partNum == "974-1723" && versionNum == 20) return "LTXC_CARDINAL_RFSTD_A_OPEN_LB"; // DMDx
	if (partNum == "974-1723" && versionNum == 30) return "LTXC_CARDINAL_RFSTD_B_SHORT_LB"; // DMDx
	if (partNum == "974-1723" && versionNum == 40) return "LTXC_CARDINAL_RFSTD_C_50OHM_LB"; // DMDx
	if (partNum == "974-1723" && versionNum == 50) return "LTXC_CARDINAL_RFSTD_D_75OHM_LB"; // DMDx
	if (partNum == "974-1723" && versionNum == 60) return "LTXC_CARDINAL_THRU_ATTEN_1_10DB_LB"; // DMDx
	if (partNum == "974-1723" && versionNum == 70) return "LTXC_CARDINAL_THRU_2_0DB_LB"; // DMDx
	if (partNum == "974-1723" && versionNum == 80) return "LTXC_CARDINAL_THRU_ATTEN_2_10DB_LB"; // DMDx
	if (partNum == "974-1798") return "LTXC_THOR_RF";       // Used for ThorRF TIB1
	if (partNum == "999-2222") return "LTXC_THOR_RF_TIB2";  // Used for ThorRF TIB2 (QCOM)
	if (partNum == "974-1819") return "LTXC_HPRF_DI";       // Used for ThorRF Direct Interconnect (ThorRF DI)
	if (partNum == "979-1819") return "LTXC_HPRF_DI";       // Used for ThorRF Direct Interconnect (ThorRF DI)
	if (partNum == "974-1822") return "LTXC_UILB_DI";       // Used for ThorRF DI and mmWave for non-RF testing 
	if (partNum == "974-1823") return "LTXC_HPRF_DI_RF_LB"; // Used for ThorRF DI for RF Connect / EVM checker loadboard
	if (partNum == "974-1836") return "LTXC_HPRF_DI_BRKOUT_LB"; // Used for ThorRF DI RF signal integrity breakout loadboard
	if (partNum == "979-1787") return "LTXC_THOR_ENCL";
	if (partNum == "974-1821") return "LTXC_DI_POGO_BD";    // Used for ThorRF DI and mmWave instrument
	if (partNum == "974-1844") return "LTXC_MMW_SLOT";

	// Other boards sorted by part number:

	if (partNum == "118-8258" && versionNum == 0) return "LTXC_RFE_GEN_SGMA_12G";
	if (partNum == "118-8258" && versionNum == 1) return "LTXC_RFE_GEN_SGMA_12G_MOD";
	if (partNum == "118-8422" && versionNum == 0) return "LTXC_RFE_GEN_SGMA_12G_ATN_MOD";
	if (partNum == "650-6343" && versionNum == 1) return "LTXC_RFE_GEN_SGMA_20G_ATN_MOD";
	if (partNum == "650-6484") return "LTXC_RFE_GEN_SGMA_40G_ATN_MOD";
	if (partNum == "118-8259") return "LTXC_RFE_GEN_SGMA_6G";
	if (partNum == "118-8282") return "LTXC_RFE_GEN_SGMA_12G_ATN";
	if (partNum == "119-8834") return "LTXC_RFE_GEN_2408AL";
	if (partNum == "119-8993") return "LTXC_RFE_GEN_2408S";
	if (partNum == "865-2287") return "LTXC_AWGHR_OLD";
	if (partNum == "865-2288") return "LTXC_DIGHR_OLD";
	if (partNum == "874-5193" || partNum == "874-9851") return "LTXC_GPIB_HP3458A";
	if (partNum == "875-0799") return "LTXC_RFE_GEN_SMATE";
	if (partNum == "875-0800") return "LTXC_RFE_GEN_SMA";
	if (partNum == "956-0158") return "LTXC_DSPHR";
	if (partNum == "956-0227") return "LTXC_CX_SBC";
	if (partNum == "956-1011") return "LTXC_TMUFX";
	if (partNum == "956-1012") return "LTXC_REFCLKFX";
	if (partNum == "974-0021") return "LTXC_STEPBUSII_ADAP";
	if (partNum == "974-0026") return "LTXC_STEPBUSII_ADAP_NEW";
	if (partNum == "974-0082") return "LTXC_IQ_MOD_BOX";
	if (partNum == "974-0102") return "LTXC_RF_4PORT_BRICK";
	if (partNum == "974-0103") return "LTXC_DUAL_AWG_BOX";
	if (partNum == "974-0120") return "LTXC_DSP_DIGITIZER";
	if (partNum == "974-0121") return "LTXC_DSP_AWG";
	if (partNum == "974-0122") return "LTXC_OCTAL_VI";
	if (partNum == "974-0145") return "LTXC_RF_3PORT_BRICK";
	if (partNum == "974-0151") return "LTXC_RF_1PORT_BRICK";
	if (partNum == "974-0152") return "LTXC_RF_2PORT_BRICK";
	if (partNum == "974-0158") return "LTXC_RFE_GEN_SMIQ";
	if (partNum == "974-0159") return "LTXC_RFE_GEN_AGILENT";
	if (partNum == "974-0162") return "LTXC_STEP_BUS_ADAP";
	if (partNum == "974-0200") return "LTXC_RFP_GEN_STINGRAY";
	if (partNum == "974-0217") return "LTXC_DYN_DIG_PIN";
	if (partNum == "974-0218") return "LTXC_DSQ";
	if (partNum == "974-0218") return "LTXC_DYN_DIG_SEQ";
	if (partNum == "974-0230") return "LTXC_HEX_VI";
	if (partNum == "974-0234") return "LTXC_RF16A_BRICK";
	if (partNum == "974-0239") return "LTXC_AWGHR";
	if (partNum == "974-0240") return "LTXC_DIGHR";
	if (partNum == "974-0241") return "LTXC_DIGHS";
	if (partNum == "974-0242") return "LTXC_DYN_DIG_HVDP";
	if (partNum == "974-0250") return "LTXC_AWGHS";
	if (partNum == "974-0259") return "LTXC_HVVI";
	if (partNum == "974-0273") return "LTXC_POWER_VI";
	if (partNum == "974-0287") return "LTXC_RF16B_BRICK";
	if (partNum == "974-0293") return "LTXC_DYN_DIG_PIN2";
	if (partNum == "974-0300") return "LTXC_RF16C_BRICK";
	if (partNum == "974-0500") return "LTXC_TH_TMBDFX_TMU_REFCLK";
	if (partNum == "974-1001") return "LTXC_FCS_VI";
	if (partNum == "974-1004") return "LTXC_DIGHSB";
	if (partNum == "974-1005") return "LTXC_AWGHSB";
	if (partNum == "974-1008") return "LTXC_TH_PECFX";
	if (partNum == "974-1009") return "LTXC_TH_FACFX";
	if (partNum == "974-1010") return "LTXC_TH_TMBDFX";
	if (partNum == "974-1011") return "LTXC_TH_TMBDFX_TMU";
	if (partNum == "974-1012") return "LTXC_TH_TMBDFX_REFCLK";
	if (partNum == "974-1014") return "LTXC_HCOVI";
	if (partNum == "974-1025") return "LTXC_HEX_VIB";
	if (partNum == "974-1032") return "LTXC_FEMCON";
	if (partNum == "974-1045") return "LTXC_QTMU";
	if (partNum == "974-1046") return "LTXC_STEPBUSII_ADAP_TERM";
	if (partNum == "974-1060") return "LTXC_TH_PECHS";
	if (partNum == "974-1061") return "LTXC_TH_PECFX2";
	if (partNum == "974-1062") return "LTXC_TH_PECHV";
	if (partNum == "974-1068") return "LTXC_RFS";
	if (partNum == "974-1073") return "LTXC_QFVI_VI";
	if (partNum == "974-1107") return "LTXC_TH_TMBDFX_DIR";
	if (partNum == "974-1108") return "LTXC_TH_TMBDFX_DIR_TMP";
	if (partNum == "974-1109") return "LTXC_TH_TMBDFX_DIR_REFCLK";
	if (partNum == "974-1110") return "LTXC_TH_TMBDFX_DIR_TMP_REFCLK";
	if (partNum == "974-1111") return "LTXC_QTMP";
	if (partNum == "974-1123") return "LTXC_DCTM";
	if (partNum == "974-1138") return "LTXC_RF16D_BRICK";
	if (partNum == "974-1157") return "LTXC_SWGHSB";
	if (partNum == "974-1165") return "LTXC_QFVI_OLD";
	if (partNum == "974-1253") return "LTXC_HSIO";
	if (partNum == "974-1257") return "LTXC_RF32_PORT_MODULE";
	if (partNum == "974-1258") return "LTXC_RF32_MUX_MODULE";
	if (partNum == "974-1773") return "LTXC_RAVEN_PORT_MODULE";
	if (partNum == "974-1774") return "LTXC_RAVEN_MUX_MODULE";
	if (partNum == "974-1764") return "LTXC_RD_PORT_MODULE";
	if (partNum == "974-1779") return "LTXC_RD_MUX_MODULE";
	if (partNum == "974-1695") return "LTXC_CARDINAL_KA_PORT_MODULE";
	if (partNum == "974-1709") return "LTXC_CARDINAL_KU_PORT_MODULE";
	if (partNum == "974-1699") return "LTXC_CARDINAL_MUX_MODULE";
	if (partNum == "974-1272") return "LTXC_AXIA";
	if (partNum == "974-1280") return "LTXC_PMUX";
	if (partNum == "974-1302") return "LTXC_DVM_CHCD";
	if (partNum == "974-1309") return "LTXC_VS1K";
	if (partNum == "974-1363") return "LTXC_HSIO";
	if (partNum == "979-1259") return "LTXC_RF32_BRICK";
	if (partNum == "979-1773") return "LTXC_RAVEN";
	if (partNum == "979-1748") return "LTXC_RED_DRAGON";
	if (partNum == "979-1764") return "LTXC_RED_DRAGON_6G";
	if (partNum == "979-1695") return "LTXC_CARDINAL";
	if (partNum == "974-1603") return "LTXC_QFVI_VI_2";
	if (partNum == "974-1616") return "LTXC_DIGHB";
	if (partNum == "956-1108") return "LTXC_FXTMU_RIDER";
	if (partNum == "974-1166") return "LTXC_ACTM_RIDER";
	if (partNum == "974-1626") return "LTXC_RF_HMM";
	if (partNum == "979-1626") return "LTXC_RF_HMM";
	if (partNum == "974-1627") return "LTXC_HMM_FEM";
	if (partNum == "974-1810") return "LTXC_RF_UDC";
	if (partNum == "974-1804") return "LTXC_UDC_FEM";
	if (partNum == "974-1630") return "LTXC_TH_FACFX";
	if (partNum == "974-1647") return "LTXC_PADPS1";
	if (partNum == "974-1717") return "LTXC_PHX_SQA_FB_VI1x";
	if (partNum == "974-1801") return "LTXC_WDSP_DIG";
	if (partNum == "979-1817") return "LTXC_WDSP";
	if (partNum == "974-2028") return "LTXC_PORTEXP";
	if (partNum == "979-2028") return "LTXC_PORTEXP";
	if (partNum == "974-2026") return "LTXC_PORTEXP_MOD";

	//----------------------------------------------------------------------------
	// Testhead (== backplane) names and part numbers

	// BACKPLANE names in the user_config or unison_config file override the part numbers.
	// Add LTXC_ (if not already present) before comparison
	std::string partName(id.partName());
	if (partName.find("LTXC_") != 0) {
		partName = std::string("LTXC_") + id.partName();
	}

	// Unison (unison_config) files use BACKPLANE names; Envision (user-config) uses TESTHEAD
	if (partName == "LTXC_CX_BACKPLANE"     ) return "LTXC_CX_BACKPLANE";
	if (partName == "LTXC_DX_BACKPLANE"     ) return "LTXC_DX_BACKPLANE";
	if (partName == "LTXC_RX_BACKPLANE"     ) return "LTXC_RX_BACKPLANE";
	if (partName == "LTXC_EX_BACKPLANE"     ) return "LTXC_EX_BACKPLANE";
	if (partName == "LTXC_EX_BACKPLANE_FX1" ) return "LTXC_EX_BACKPLANE";
	if (partName == "LTXC_LX_BACKPLANE"     ) return "LTXC_LX_BACKPLANE";
	if (partName == "LTXC_MX_BACKPLANE"     ) return "LTXC_MX_BACKPLANE";
	if (partName == "LTXC_MX20C_BACKPLANE"  ) return "LTXC_MX20C_BACKPLANE";
	if (partName == "LTXC_POKY_BACKPLANE"   ) return "LTXC_POKY_BACKPLANE";

	//----------------------------------------------------------------------------
	if (partNum == "956-0164" ) return "LTXC_CX_BACKPLANE";
	if (partNum == "956-0260" ) return "LTXC_DX_BACKPLANE";
	if (partNum == "956-0192")  return "LTXC_POKY_BACKPLANE";
	if (partNum == "956-0249")
	{
		if (versionNum == 0)    return "LTXC_RX_BACKPLANE";
		else                    return "LTXC_EX_BACKPLANE";
		// There is no such thing as a "LTXC_EX_BACKPLANE_FX1" (part number 974-0249-02 does not exist)
	}

	if (partNum == "956-1030")
	{
		if (versionNum < 20) {
		  if (cageCount == 1)  return "LTXC_LX_BACKPLANE";
		  else                 return "LTXC_MX_BACKPLANE";
		}
		else                   return "LTXC_MX20C_BACKPLANE";
	}

	//----------------------------------------------------------------------------
	// Default is Vendor="Unrecognized", PartName="6719744", FullName="Unrecognized_6719744"
	// where 671-9744 is the part number from the eeprom
	std::string instrumentName("Unrecognized_");
	size_t posDash = partNum.find_first_of('-');
	instrumentName += partNum.substr(0, posDash);
	if (posDash != std::string::npos) {
		instrumentName += partNum.substr(posDash+1);
	}
	return instrumentName;

} // end XseriesIdTranslator::lookupTypeName()

//--------------------------------------------------------------------------------
//--------------------------------------------------------------------------------
// The simParentId is used in simulation (only),
// to select which fake eeprom contents to provide for the adapted Xseries instrument.
// On real hardware, the content comes from the real Xseries eeprom.
// XseriesIdTranslator constructor
XseriesIdTranslator::XseriesIdTranslator(Core::Eeprom *eeprom, Core::InstrumentId const &simParentId)
	: IdEeprom(eeprom)        // constructor for translator (parent class)
	, _simParentId(simParentId)
{
}

XseriesIdTranslator::~XseriesIdTranslator()
{
}

bool XseriesIdTranslator::parentIdToChildId(Core::InstrumentId const &parentId, Core::InstrumentId &xseriesId)
{
	std::string parentName(parentId.partName());
	if (parentName == "")
		return false;

	if (parentName == "PHX_AWGHR"        ) { xseriesId = _sim_AWGHR;      return true; };
	if (parentName == "PHX_AWGHS"        ) { xseriesId = _sim_AWGHS;      return true; };
	if (parentName == "PHX_AWGHSB"       ) { xseriesId = _sim_AWGHSB;     return true; };
	if (parentName == "PHX_DCTM"         ) { xseriesId = _sim_DCTM;       return true; };
	if (parentName == "PHX_DIGHR"        ) { xseriesId = _sim_DIGHR;      return true; };
	if (parentName == "PHX_DIGHS"        ) { xseriesId = _sim_DIGHS;      return true; };
	if (parentName == "PHX_DIGHSB"       ) { xseriesId = _sim_DIGHSB;     return true; };
	if (parentName == "PHX_HCOVI"        ) { xseriesId = _sim_HCOVI;      return true; };
	if (parentName == "PHX_PADPS1"       ) { xseriesId = _sim_PADPS1;     return true; };
	if (parentName == "PHX_HSIO"         ) { xseriesId = _sim_HSIO;       return true; };
	if (parentName == "PHX_MMW_SLOT"     ) { xseriesId = _sim_MMWSLOT;    return true; };
	if (parentName == "PHX_OVI"          ) { xseriesId = _sim_OVI;        return true; };
	if (parentName == "PHX_RF32_ADAPTER" ) { xseriesId = _sim_RF32_BRICK; return true; };
	if (parentName == "PHX_VIPER" 		 ) { xseriesId = _sim_RF32_BRICK; return true; };
	if (parentName == "PHX_SWGHSB"       ) { xseriesId = _sim_SWGHSB;     return true; };
	if (parentName == "PHX_VI16"         ) { xseriesId = _sim_HEX_VI;     return true; };
	if (parentName == "PHX_VI16B"        ) { xseriesId = _sim_HEX_VIB;    return true; };
	if (parentName == "PHX_QFVI"         ) { xseriesId = _sim_QFVI;       return true; };
	if (parentName == "PHX_QTMP"         ) { xseriesId = _sim_QTMP;       return true; };
	if (parentName == "PHX_QTMU"         ) { xseriesId = _sim_QTMU;       return true; };
	return false;
}; // end parentIdToChildId()

unsigned short XseriesIdTranslator::StiHeaderCore::computeCheckSum() const
{
	// Don't include the old checksum field in the checksum calculation
	int numBytes = sizeof(*this) - sizeof(unsigned short);
	const unsigned char *ptr = (const unsigned char *)(this);

	unsigned short sum = 0;
	for(int i = 0 ; i < numBytes ; i++, ptr++) {
		sum += *ptr;
	}
	sum = ~sum;
	return(sum);
}; // end StiHeaderCore::computeCheckSum()

std::string XseriesIdTranslator::StiHeaderCore::GetCompany() const
{
	return terminate_string(m_key, sizeof(m_key));
}

std::string XseriesIdTranslator::StiHeaderCore::GetSerialNumber (void) const
{
	return terminate_string(m_serialNumber, sizeof(m_serialNumber));
}

std::string XseriesIdTranslator::StiHeaderCore::GetPartNumber (void) const
{
	return terminate_string(m_partNumber, sizeof(m_partNumber));
}

std::string XseriesIdTranslator::StiHeaderCore::GetBoardVersion (void) const
{
	return terminate_string(m_boardVersion, sizeof(m_boardVersion));
}

std::string XseriesIdTranslator::StiHeaderCore::GetBoardRevision (void) const
{
	return terminate_string(m_boardRevision, sizeof(m_boardRevision));
}

std::string XseriesIdTranslator::StiHeaderCore::GetTimeStamp (void) const
{
	return terminate_string(m_timeStamp, sizeof(m_timeStamp));
}

bool XseriesIdTranslator::updateInstrId(Core::HWContext &hwc)
{
	Core::InstrumentId &id(getParentId());

	if (hwc.isSimMode())
	{
		return parentIdToChildId(_simParentId, id);
	}

	Cosmos::ArrayOfOctet buf(sizeof(StiHeaderCore));
	bool badAccess(false);
	try {
		Core::Eeprom &xseries_eeprom(eeprom());
		xseries_eeprom.readArr(hwc, 0, buf);
	}
	catch(Cosmos::BaseException &err) {
		logErr()<< "**IdEeprom read error: "<< err.getErrorData().getDetail() 
				<< ", " << eeprom() << std::endl;
		hwc.getCOut()
			<< "**IdEeprom read error: "<< err.getErrorData().getDetail() 
			<< ", " << eeprom() << std::endl;
		badAccess= true;
	}
	if (badAccess) {
		Cosmos::BaseException::clearException();
		return false; // Inform caller we have a bad ID.
	}
	const unsigned char *dataPtr = buf.getBuffer();

	const StiHeaderCore *stiHeader = (StiHeaderCore *) dataPtr;
	bool checksumOK = stiHeader->CheckSumOk();
#if 0  /* debug */
	if (!checksumOK) {
		std::cout <<"## XseriesIdTranslator: Invalid CheckSum" << std::endl;
	}
#endif /* debug */
	std::string partNum;
	std::string versStr;

	eight_digit_partNum(stiHeader->GetPartNumber(), stiHeader->GetBoardVersion(), partNum, versStr);

	std::string revision = stiHeader->GetBoardRevision();
	std::string serlNum = stiHeader->GetSerialNumber();
	std::string vendor  = stiHeader->GetCompany();
	std::string instrumentName("Unknown");

#if 0  /* debug */
	std::cout 
		<<"## XseriesIdTranslator InstrumentID:"
		<<" PN=" << '"' << partNum << '"'
		<<" Rev="  << '"' << revision << '"'
		<<" Snum=" << '"' << serlNum << '"'
		<<" Vend=" << '"' << vendor  << '"'
		<< std::endl;
#endif /* debug */

	{	// New scope to force Updater to run constructor/destructor
		Core::InstrumentId::Updater updater(id);
		updater.setDefault();

		if (!partNum.empty()) {
			updater.setPartNum  (partNum); // 974-1234-01 PREFIX-NUMBER-VERSION
			updater.setVarId    (versStr);  // InstrumentID variation = version
			updater.setRevId    (revision); // InstrumentID revision
			updater.setSerialNum(serlNum);

			// Lookup the long form of the Instrument name.
			if (checksumOK) {
				instrumentName = lookupTypeName(id);
			} else {
				instrumentName = "InvalidOr_BlankEeprom";
			}

			// Extract the vendor (LTXC)
			size_t pos = instrumentName.find_first_of('_');
			vendor = instrumentName.substr(0, pos);
			updater.setParent   (vendor );

			// Extract the rest of the name, (cut off the vendor)
			instrumentName = instrumentName.substr(pos+1);
			updater.setPartName(instrumentName);
		}
	}

#if 0  /* debug */
	std::cout
		<<"## XseriesIdTranslator"
		<<": Name="   << '"' << instrumentName << '"'
		<<", Vendor=" << '"' << vendor << '"'
		<< std::endl;
#endif /* debug */

#if 0  /* debug */
	std::cout
		<< "## XseriesIdTranslator: ID: " << id <<std::endl;
#endif /* debug */

	return checksumOK;
}

void XseriesIdTranslator::updateEepromInfo(Core::HWContext &hwc, const Core::InstrumentId &id)
{
#if 0
	if (hwc.isSimMode())
	{
		return;
	}
#endif /* 0 */

	// CapConfigurator will allow the ID to be entered as either an:
	// Extended part number with no variation and revision 
	//    -p=974-1234-01 -e=AA
	// Extended part number with redundant variation and separate revision
	//    -p=974-1234-01 -t=01 -u=AA ... (redundant "01" is discarded)
	//    -p=974-1234-01 -t=02 -u=AA ... (incorrect and redundant "02" is discarded)
	// Traditional Xseries part number with variation and revision
	//    -p=974-1234    -t=01 -e=AA
	//
	// This code converts all 3 input formats to the traditional Xseries format

	//--------------------------------------------------------------------------
	std::string partNum;
	std::string versStr;

	eight_digit_partNum(id.partNum(), id.variationId(), partNum, versStr);

	//--------------------------------------------------------------------------

	std::string revision(id.revisionId());    // AA or ""
	if (revision.empty()) {
		// Must have been an extended part number with revision and no subrev
		if (!id.variationId().empty() && isalpha(id.variationId()[0]))
			revision = id.variationId();
	}
	//--------------------------------------------------------------------------

	const std::string serlNum(id.serialNum());
	const std::string vendor("LTXC");

	time_t clks = time(NULL);
	char    tms[16];
	struct tm timeNow;
	strftime(tms, sizeof(tms), "%D", localtime_r(&clks, &timeNow));

#if 0  /* debug */
	std::cout 
		<<"## XseriesIdTranslator Eeprom:"
		<<" PN=" << '"' << partNum << '"'
		<<" Ver=" << '"' << versStr << '"'
		<<" Rev=" << '"' << revision << '"'
		<<" SN="  << '"' << serlNum << '"'
		<<" Vendor="  << '"' << vendor  << '"'
		<<" time="    << '"' << tms     << '"'
		<< std::endl;
#endif /* debug */

	StiHeaderCore theHeader;
	theHeader.SetPartNumber    (partNum.c_str());
	theHeader.SetBoardVersion  (versStr.c_str());
	theHeader.SetBoardRevision (revision.c_str());
	theHeader.SetSerialNumber  (serlNum.c_str());
	theHeader.SetCompany       ( vendor.c_str());
	theHeader.SetTimeStamp     (tms);
	theHeader.SetCheckSum      ();

	// false means the buffer should not be delete []'ed
	bool rflg = false;
	// Construct a Cosmos array which uses theHeader as its buffer space.
	Cosmos::ArrayOfOctet buf((unsigned char *) &theHeader, sizeof(theHeader), rflg);
	Core::Eeprom &xseries_eeprom(eeprom());

	// Write it to the hardware
	try {
		xseries_eeprom.writeArr(hwc, 0, buf);
	}
	catch (Cosmos::BaseException &err) {
		hwc.getCOut()
			<< "IdEeprom write error: "<< err.getErrorData().getDetail() 
			<< ", " << eeprom() << std::endl;
	}
	Cosmos::BaseException::clearException();

	getParentId() = id;

} // end XseriesIdTranslator::updateEepromInfo()


////////////////////////////////////////////////////////////
// ChickletTranslator
////////////////////////////////////////////////////////////

// ChickletTranslator constructor/destructor:
ChickletTranslator::ChickletTranslator(Core::Eeprom *eeprom, Core::InstrumentId const &simParentId)
	: XseriesIdTranslator(eeprom, simParentId)
{};

ChickletTranslator::~ChickletTranslator() {};

std::string  ChickletTranslator::ChickletHeader::GetPartNumber (void) const {
	return terminate_string(m_partNumber, sizeof(m_partNumber));
}

std::string  ChickletTranslator::ChickletHeader::GetBoardVersion (void) const {
	return terminate_string(m_boardVersion, sizeof(m_boardVersion));
}

std::string  ChickletTranslator::ChickletHeader::GetBoardRevision (void) const {
	return terminate_string(m_boardRevision, sizeof(m_boardRevision));
}

void         ChickletTranslator::ChickletHeader::SetPartNumber (std::string in) {
	strncpy(m_partNumber, in.c_str(), CHICKLET_PARTNUMSIZE);
}

void         ChickletTranslator::ChickletHeader::SetBoardVersion (std::string in) {
	strncpy(m_boardVersion, in.c_str(), CHICKLET_VERSIONSIZE);
}

void         ChickletTranslator::ChickletHeader::SetBoardRevision (std::string in) {
	strncpy(m_boardRevision, in.c_str(), CHICKLET_VERSIONSIZE);
}

bool ChickletTranslator::updateInstrId(Core::HWContext &hwc)
{
	Core::InstrumentId &id(getParentId());

	if (hwc.isSimMode())
	{
		return true;
	}

	Cosmos::ArrayOfOctet buf(sizeof(ChickletHeader));
	Core::Eeprom &xseries_eeprom(eeprom());
	xseries_eeprom.readArr(hwc, 0, buf);
	const unsigned char *dataPtr = buf.getBuffer();

	const ChickletHeader *chickletHeader = (ChickletHeader *) dataPtr;
	std::string partNum;
	std::string versStr;

	eight_digit_partNum(
		chickletHeader->GetPartNumber(),
		chickletHeader->GetBoardVersion(),
		partNum, versStr);

	std::string revision = chickletHeader->GetBoardRevision();
	std::string instrumentName;
	std::string vendor;

#if 0  /* debug */
	std::cout 
		<<"## ChickletTranslator InstrumentID:"
		<<" PN=" << '"' << partNum << '"'
		<<" Ver="  << '"' << versStr << '"'
		<<" Rev="  << '"' << revision << '"'
		<< std::endl;
#endif /* debug */

	{	// New scope to force Updater to run constructor/destructor
		Core::InstrumentId::Updater updater(id);

		updater.setDefault();

		if (!partNum.empty()) {
			updater.setPartNum  (partNum); // 974-1234 PREFIX-NUMBER
			updater.setVarId   (versStr); // InstrumentID variation == Xseries version
			updater.setRevId   (revision); // InstrumentID subRev == Xseries revision

			// Lookup the long form of the Instrument name.
			instrumentName = lookupTypeName(id);

			// Extract the vendor (LTXC)
			size_t pos = instrumentName.find_first_of('_');
			vendor = instrumentName.substr(0, pos);
			updater.setParent   (vendor );

			// Extract the rest of the name, (cut off the vendor)
			instrumentName = instrumentName.substr(pos+1);
			updater.setPartName(instrumentName);
		}
	}

#if 0  /* debug */
	std::cout
		<<"## ChickletTranslator"
		<<": Name="   << '"' << instrumentName << '"'
		<<", Vendor=" << '"' << vendor << '"'
		<< std::endl;
#endif /* debug */

#if 0  /* debug */
	std::cout
		<< "## ChickletTranslator: ID: " << id <<std::endl;
#endif /* debug */

	return true;

}; // end ChickletTranslator::updateInstrId()


void ChickletTranslator::updateEepromInfo(Core::HWContext &hwc, const Core::InstrumentId &id)
{
	// Copied from XseriesIdTranslator ; see comments above

	std::string idPartNum(id.partNum());
	idPartNum += "-";
	idPartNum += id.variationId().substr(0,2); // Append (another copy of the) variation (as a string)

	//--------------------------------------------------------------------------
	// idPartNum could be 974-12-01 or 974-0012-01-01 or 974-0012-01-AA
	// The first 3 fields are numeric.

	unsigned int partPrefix  = 0;
	unsigned int partNumMain = 0;
	unsigned int versionNum  = 0;
	const char *idPartNumPtr = idPartNum.c_str();
	sscanf(idPartNumPtr, "%u-%u-%u", &partPrefix, &partNumMain, &versionNum);

	char partNumBuf[20];
	char versNumBuf[20];
	snprintf(partNumBuf, sizeof(partNumBuf), "%03d-%04d", partPrefix, partNumMain);
	snprintf(versNumBuf, sizeof(versNumBuf), "%02d", versionNum);

	//--------------------------------------------------------------------------

	std::string revision(id.revisionId());    // AA or ""
	if (revision.empty())
	{
		// Must have been an extended part number with revision and no variation
		if (!id.variationId().empty() && isalpha(id.variationId()[0]))
			revision = id.variationId();
	}
	//--------------------------------------------------------------------------

#if 1  /* debug */
	std::cout 
		<<"## ChickletTranslator Eeprom:"
		<<" PN=" << '"' << partNumBuf << '"'
		<<" Ver=" << '"' << versNumBuf << '"'
		<<" Rev=" << '"' << revision << '"'
		<< std::endl;
#endif /* debug */

	ChickletHeader theHeader;
	theHeader.SetPartNumber    (partNumBuf);
	theHeader.SetBoardVersion  (versNumBuf);
	theHeader.SetBoardRevision (revision.c_str());

	// false means the buffer should not be delete []'ed
	bool rflg = false;

	// Construct a Cosmos array which uses theHeader as its buffer space.
	Cosmos::ArrayOfOctet buf((unsigned char *) &theHeader, sizeof(theHeader), rflg);
	Core::Eeprom &xseries_eeprom(eeprom());

	// Write it to the hardware
	xseries_eeprom.writeArr(hwc, 0, buf);

	getParentId() = id;

}; // end ChickletTranslator::updateEepromInfo()
