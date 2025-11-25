#include <string>                       // for std::string
#include <iostream>                     // for std::cout
#include <iomanip>                      // for std::setw
#include <sys/wait.h>                   // for waitpid()
#include <sys/types.h>                  // for kill()
#include <signal.h>                     // for kill()
#include <errno.h>                      // for errno()
#include <stdlib.h>                     // for on_exit()
#include <unistd.h>                     // for sleep/fork/execv

#include "testerbus/instrument/InstrumentId.h"    // for InstrumentID
#include "cosmlib/string_util/EnvAccess.h"
#include "CapArea.h"            // For CapArea::Pointer

// Lookup table for known part numbers
// Used to convert "partNumber-version" to board_name

struct lut {
	const char *partNumber;
	const char *board_name;
} name_lookup[] =
{
	//partNumber  board_name

	// Chicklets:

	// SPR167337:  Chicklet names have been changed to match
	// /vobs/idrivers/config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.cpp
	{ "956-0290",    "LTXC_CHICKLET_SBA_SSBA" },
	{ "956-0284",    "LTXC_CHICKLET_GENERIC_VI" },
	{ "956-0287",    "LTXC_CHICKLET_DSP" },
	{ "956-0291",    "LTXC_CHICKLET_DSQ" },
	{ "956-0292-00", "LTXC_CHICKLET_PECFX1_PECHV_DPC" },
	{ "956-0292",    "LTXC_CHICKLET_PECFX2_PECFX1_PECHV_DPC_DVMCHCD" },
	{ "956-1105",    "LTXC_CHICKLET_PPVI_QFVI" },
	{ "956-0289",    "LTXC_CHICKLET_PPVI" },
	{ "956-1067",    "LTXC_CHICKLET_QTMU" },
	{ "956-1022",    "LTXC_CHICKLET_TMBD_DSQ" },
	{ "956-1122",    "LTXC_CHICKLET_TMBD3_DSQ" },
	{ "956-1174",    "LTXC_CHICKLET_DCTM" },
	{ "956-1338",    "LTXC_CHICKLET_ASL_MUX" },
	{ "974-1338",    "LTXC_CHICKLET_ASL_MUX" },
	{ "956-1657",    "LTXC_CHICKLET_PADPS1" },
	{ "974-1410",    "LTXC_PHX_SDU_FB_PROTO" }, // Not actually a chicklet
	{ "974-1717",    "LTXC_PHX_SQA_FB_VI1x"   }, // Not actually a chicklet, but is seen 
  // as one because it has two associated eeproms. This is the VI1x sharkfin loadboard for DMDx. 
	{ "974-1736",    "LTXC_PHX_PROTO_FB" }, // Not actually a chicklet, but is seen 
  // as one because it has two associated eeproms. This is a fingerboard used to host the VI1x and VI100 sharkfin loadboard for DMDx.
	{ "974-1856",    "LTXC_PHX_SQA_FB_VI100" }, // Not actually a chicklet, but is seen 
  // as one because it has two associated eeproms. This is the VI100 sharkfin loadboard for DMDx.

	// These fingerboards will be recognized by their respective instrument factories:
	{ "974-1391",    "LTXC_PHX_FINGER_SDU"    },
	{ "974-1392",    "LTXC_PHX_FINGER_VISDPS" },
	{ "974-1393",    "LTXC_PHX_FINGER_DPIN96" },
	{ "974-1394",    "LTXC_PHX_FINGER_MWAVE"  },
	{ "974-1395",    "LTXC_PHX_FINGER_HDVI"   },
	{ "974-1402",    "LTXC_PHX_FINGER_HSIO"   },
	{ "974-1721",    "LTXC_PHX_FINGER_HSI1x"  },
	{ "974-1540",    "LTXC_FB_PMVIx"          },
	{ "974-1545",    "LTXC_FB_MP1"            },
	{ "974-1563",    "LTXC_PHX_FINGER_QFVIX"  },
	{ "974-1566",    "LTXC_PHX_FINGER_HVVIX"  },
	{ "974-1569",    "LTXC_PHX_FINGER_QTMPX"  },
	{ "974-1572",    "LTXC_PHX_FINGER_DCTMX"  },
	{ "974-1577",    "LTXC_FB_GX1"            },
	{ "974-1580",    "LTXC_FB_GX1_ODDEVEN"    },
	{ "974-1635",    "LTXC_FB_PD1x"           },
	{ "974-1645",    "LTXC_FB_DPS1x"          },
	{ "974-1646",    "LTXC_FB_DPS1x_PROTO"    },
	{ "974-1688",    "LTXC_FB_SDU3"           },
	{ "974-1725",    "LTXC_FB_AT1x"           },
	{ "974-1745",    "LTXC_AT1X_SQA_FB"       },
	{ "974-1746",    "LTXC_SQA_DIGITAL_IO_FB" },
	{ "974-1711",    "LTXC_FB_VI1x"           },
	{ "974-1782",    "LTXC_FB_PRISM"          }, // PRISM DUT IO / Continuity finger board
	{ "974-1783",    "LTXC_FB_PRISM_PROTO"    }, // PRISM Blank / Loopback capable finger board
	{ "974-1792",    "LTXC_FB_PRISM_ACCAL"    }, // PRISM AC Calibration finger board
	{ "974-1841",    "LTXC_FB_PD3x_SQA"       }, // PD3x SQA finger board
	{ "974-1869",    "LTXC_FB_VI100"          }, // VI100 DUT IO / Continuity finger board
	{ "974-2051",    "LTXC_FB_HCVI"           }, // HCVI DUT IO / Continuity finger board

	// RF Loadboards:
	{ "974-1553",    "LTXC_NIGHTHAWK_LB"        }, // DMD
	{ "974-1554",    "LTXC_NIGHTHAWK_LB"        }, // DMDx
	{ "974-1798",    "LTXC_THOR_RF"             }, // Xseries (TIB1 based ThorRF)
	{ "999-2222",    "LTXC_THOR_RF_TIB2"        }, // Xseries (TIB2 based ThorRF)
	{ "974-1822",    "LTXC_UILB_DI"             }, // Xseries (ThorRF DI and mmWave Non-RF testing loadboard)
	{ "974-1823",    "LTXC_HPRF_DI_RF_LB"       }, // Xseries (ThorRF DI RF Connect/EVM testing loadboard)
	{ "974-1836",    "LTXC_HPRF_DI_BRKOUT_LB"   }, // Xseries (ThorRF DI signal integrity breakout loadboard)
	{ "979-2030",    "LTXC_PORTEXP_AUTOCAL_LB"  }, // Xseries (PORTEXP Autocal Loadboard)
	{ "979-1311",    "LTXC_DRAGONRF_AUTOCAL_LB" }, // EX
	{ "979-1629",    "LTXC_DRAGONRF_HMMCAL_LB"  },  // EX
	{ "979-1365",    "LTXC_DRAGONRF_AUTOCAL_LB" }, // DMDx

	{ "974-1723-00",    "LTXC_CARDINAL_SRC_AND_NOISE_CAL_LB" }, // DMDx
	{ "974-1723-10",    "LTXC_CARDINAL_THRU_1_0DB_LB"        }, // DMDx
	{ "974-1723-20",    "LTXC_CARDINAL_RFSTD_A_OPEN_LB"      }, // DMDx
	{ "974-1723-30",    "LTXC_CARDINAL_RFSTD_B_SHORT_LB"     }, // DMDx
	{ "974-1723-40",    "LTXC_CARDINAL_RFSTD_C_50OHM_LB"     }, // DMDx
	{ "974-1723-50",    "LTXC_CARDINAL_RFSTD_D_75OHM_LB"     }, // DMDx
	{ "974-1723-60",    "LTXC_CARDINAL_THRU_ATTEN_1_10DB_LB" }, // DMDx
	{ "974-1723-70",    "LTXC_CARDINAL_THRU_2_0DB_LB"        }, // DMDx
	{ "974-1723-80",    "LTXC_CARDINAL_THRU_ATTEN_2_10DB_LB" }, // DMDx

	// Phoenix Instruments:
	{ "969-1642",    "LTXC_PHX_UCST"            },
	{ "969-1660",    "LTXC_PHX_PSM1"            },
	{ "974-1799",    "LTXC_PHX_PSM5"            },
	{ "969-2015",    "LTXC_PHX_PSM7"            },
	{ "969-2016",    "LTXC_PHX_PSM8"            },
	{ "974-1297",    "LTXC_PHX_THCTL"           },
	{ "979-1297",    "LTXC_PHX_THCTL"           },
	{ "974-1300",    "LTXC_PHX_SDU"             },
	{ "979-1300",    "LTXC_PHX_SDU"             },
	{ "974-1363",    "LTXC_PHX_HSIO"            },
	{ "969-1720",    "LTXC_PHX_HSI1x"           },
	{ "979-1760",    "LTXC_PHX_HSI2x"           },
	{ "979-1363",    "LTXC_PHX_HSIO"            },
	{ "979-1597-00", "LTXC_PHX_GX1"             },
	{ "979-1597-10", "LTXC_PHX_GX1_256"         },
	{ "974-7419-00", "LTXC_PHX_DD1096_32"       },
	{ "982-7419-00", "LTXC_PHX_DD1096_32"       },
	{ "979-1259",    "LTXC_RF32_BRICK"          },
	{ "982-1104",    "LTXC_PHX_DIGHSB"          },
	{ "982-1157",    "LTXC_PHX_SWGHSB"          },
	{ "982-6136",    "LTXC_PHX_DPS16"           },
	{ "982-6194",    "LTXC_PHX_VIS16"           },
	{ "982-7419-50", "LTXC_PHX_DD1096_64"       },
	{ "982-7540",    "LTXC_PHX_MULTIWAVE"       },
	{ "982-7642",    "LTXC_PHX_HDVI"            },
	{ "979-1652",    "LTXC_PHX_DPS1x"           },
	{ "979-1534",    "LTXC_PHX_PMVIx"           },
	{ "979-1633",    "LTXC_PHX_PD1x"            },
	{ "979-1654",    "LTXC_PHX_PD2x"            },
	{ "979-1697",    "LTXC_PHX_AT1x"            },
	{ "979-1708",    "LTXC_PHX_VI1x"            },
	{ "979-1777",    "LTXC_PHX_PRISM"           },
	{ "979-1816",    "LTXC_PHX_PD3x"            },
	{ "979-1854-03", "LTXC_PHX_VI100_32"        },
	{ "979-1855-06", "LTXC_PHX_VI100_16"        },
	{ "979-1562",    "LTXC_PHX_QFVI"            },
	{ "979-2034",    "LTXC_PHX_FPVI"            },
	{ "979-2046",    "LTXC_PHX_HCVI"            },
	// VTAP Backplane/controller
	{ "974-1675",    "LTXC_PHX_VBP"             },
	{ "974-1676",    "LTXC_PHX_VTREF"           },

	// Phoenix Loadboards:
	{ "974-1337",    "LTXC_PHX_MAINSTREET" },
	{ "979-1337",    "LTXC_PHX_MAINSTREET" },
	{ "974-1396",    "LTXC_D2P_CONVERTER" },
	{ "974-2000",    "LTXC_PHX_DDIF_NATIVE_VALIDATION_LB" },
	{ "979-1677",    "LTXC_PHX_MAINSTREET_VTAP5" },

	// Diamond instruments
	{ "671-7419-5",  "LTXC_DMD_DD1096_64"  },
	{ "671-7419",    "LTXC_DMD_DD1096_32"  },
	{ "671-5450",    "LTXC_DMD_DD1096_16"  },
	{ "671-7045",    "LTXC_DMD_DIBU"       },
	{ "672-6136",    "LTXC_DMD_DPS16"      },
	{ "671-7642",    "LTXC_DMD_HDVI"       },
	{ "671-7540",    "LTXC_DMD_MULTIWAVE"  },
	{ "672-6194",    "LTXC_DMD_VIS16"      },

	// Xseries instruments
	{ "956-0249-01", "LTXC_EX_BACKPLANE"   },
	{ "974-0122",    "LTXC_OCTAL_VI"       },
	{ "974-1801",    "LTXC_WDSP_DIG"       },
	{ "974-1800",    "LTXC_WDSP_CLOCK_MODULE" },
	{ "979-1817",    "LTXC_WDSP"           },  // PAx  version of WDSP digitizer, Reduced cost WDSP (small footprint Sailboat FPGA)
	{ "979-1847",    "LTXC_PHX_WDSP"       },  // DMDx version of WDSP digitizer
	{ "974-1819",    "LTXC_HPRF_DI"        },  // Used for ThorRF Direct Interconnect (ThorRF DI) Motherboard
	{ "979-1819",    "LTXC_HPRF_DI"        },  // Used for ThorRF Direct Interconnect (ThorRF DI) Top Level Assembly
	{ "979-1787",    "LTXC_THOR_ENCL"      },  // Used for ThorRF Enclosure
	{ "974-1821",    "LTXC_DI_POGO_BD"     },  // Used for ThorRF DI and mmWave instrument
	{ "974-1073",    "LTXC_QFVI_VI"        },

        // Phoenix Modules
	{ "974-1761",    "LTXC_PHX_HSI2x_PMU_MEZZANINE" },
	{ "974-1859",    "LTXC_PHX_VI100_32_MEZZANINE" },

	{ NULL,          "" } // terminator
};

bool lookup_boardName(
	std::string number,
	char *vendor,
	char *boardName)
{
	struct lut *p = &name_lookup[0];
	for (p = &(name_lookup[0]); p->partNumber; p++)
	{
		std::string match_string(number.substr(0,strlen(p->partNumber)));
		if (match_string.compare(p->partNumber)) {
			continue; // to next p
		}
		// e.g. "LTXC_DSP_CHICKLET"
		std::string board_lookup(p->board_name);
		size_t pos_underscore = board_lookup.find_first_of('_'); // vendor_
		if (pos_underscore != std::string::npos)
		{
			// Split into "LTXC" and "DSP_CHICKLET"
			strcpy(vendor,    board_lookup.substr(0,pos_underscore).c_str());
			strcpy(boardName, board_lookup.substr(pos_underscore+1).c_str());
			return true;
		}
	}
	return false;
}


/////////////////////////////////////////////////////////////////////////////////////
//   For Phoenix:
//   - A space constraint is not enforced here.
//
//   For Xseries:
//   - Field lengths for both customers and internal (diag) loadboards
//     are limited by the eeprom format, to:
//       company[8], SN[8], PN[8], version[2], revision[2],
//     not including null terminators
//
//   - The "date programmed" is stored in the eeprom but is not editable.
//   - A checksum is stored in the eeprom (for backward compatiblity only) but not checked or displayed.
//   - The Xseries board_name is not stored in the eeprom.
//
//                           -------- InstrumentId examples -------
//                           Xseries      Phoenix          Customer
//                           -----------  ---------------  --------


char part_number   [128] = { 0 }; // 974-0001[8]  999-1234         <alphaNumeric:128>
char version       [128] = { 0 }; // 00      [2]  00               <alphaNumeric:128>
char revision      [128] = { 0 }; // AA      [2]  AA               <alphaNumeric:128>
char serial_number [128] = { 0 }; // ABCD5678[8]  12345678         <alphaNumeric:128>
char company       [128] = { 0 }; // LTXC    [8]  LTXC             <alphaNumeric>     
char board_name    [128] = { 0 }; // LTXC_AWGHSB  LTXC_MAINSTREET  <alphaNumeric:128>
char eepromComment [128] = { 0 }; // arbitrary text (DMDx only)    <alphaNumeric:128>
char answer        [128] = { 0 };

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;

std::string            ConfiguratorName;
CapArea::Pointer       capAdpBrd;
CapArea::Pointer       capInstr;
CapArea::Pointer       testerBus;
std::string            progName;
int                    xtermPID = 0;
bool                   debug_enabled = false;
int                    minSlot(0);
int                    maxSlot(255);

////////////////////////////////////////////////////////////
// BackgroundEnd()
//   Send SIGTERM to the xterm child process and wait a few seconds for it to die
// This is only used when re-programming an -adapter.
void BackgroundEnd()
{
	if (xtermPID <= 0) {
		return;
	}

	// Tell the xterm (and cmiService) to exit
	if (debug_enabled) {
		std::cout << "Stopping cmiService" << std::endl;
	}
	kill(xtermPID, SIGTERM);

	// wait 10 seconds max for cmiService to exit
	int status = 0;
	int running = waitpid(xtermPID, &status, WNOHANG);

	for (int i = 0, timeout = 10; (running > 0) && (i < timeout); i++)
	{
		sleep(1);
		running = waitpid(xtermPID, &status, WNOHANG);
	}

	int  rv = 0;
	if( WIFEXITED(status) )
	{
		rv = WEXITSTATUS( status );
	}
	else if( WIFSIGNALED(status) )
	{
		rv = WTERMSIG( status );
		std::cout << "Note: " << '"' << "xterm -e cmiService" << '"' << " pid=" << xtermPID
			<< " crashed with signal " << rv << std::endl;
		return;
	}
	if (debug_enabled) {
		std::cout << "Note: xterm -e cmiService exited with status " << rv << std::endl;
	}

}; // end BackgroundEnd()


////////////////////////////////////////////////////////////
// kill_cmiService()
//   This function is called automatically at program exit() or return from main(),
//   to kill the instance of cmiService created by BackgroundStart().
//   Signature is required by the atexit() function.  See "man atexit"

void kill_cmiService(void)
{
	if (debug_enabled) {
		std::cout << progName << ": exit" << std::endl;
	}
	BackgroundEnd();
}


////////////////////////////////////////////////////////////
// BackgroundStart()
//   Start an xterm window running cmiService.
// This is only used when re-programming an -adapter.
// Returns the PID of the child process (negative number on fail)
// The PID can be used later to kill the process,
// followed by wait(pid) to clear the zombie.

pid_t BackgroundStart(const char *file, const char **argv)
{
	pid_t pid = fork();
	if( pid < 0 )
	{
		std::cout << "Error: Cannot fork() for " << '"' << file << '"' << std::endl;
		return pid;
	}

	if( pid == 0 ) // Child process; exec the command
	{
		if( execv( file, (char * const *) argv ) == -1 ) {
            char szError[1024];
			std::cout << "Error: " << strerror_r(errno, szError, 1024)
				<< ": " << '"' << file << '"' << std::endl;
		}
		exit(-1);
	}
	atexit(kill_cmiService);
	return pid; // Parent

}; // end BackgroundStart()


////////////////////////////////////////////////////////////
// start_cmiService()
//   Starts a child process running xterm, with cmiService in it.
// This is only used when re-programming an -adapter.
// Stores the PID of the child process in global xtermPID

void start_cmiService(bool noload)
{
	static char env_capport[32] = "COSMOS_CAPPORT=5552"; // My old telephone number
	putenv(env_capport);

	const char *cmd = "/usr/bin/xterm";
	const char *args[9] =
	{
		/* [0]   */ "xterm",
		/* [1,2] */ "-geom", "130x30",
		/* [3,4] */ "-e",    "cmiService",
		/* [5]   */ "-server",
		/* [6]   */ 0,
		/* [7,8] */ 0, 0
	};

	if (noload) {
		args[6] = "-noload";
	} else {
		args[6] = 0;
	}
	xtermPID = BackgroundStart(cmd, args);

	for (int i = 0; i < 12; i++) {
		std::cout << '.';
		std::cout.flush();
		sleep(1);
	}
	std::cout << std::endl;

	std::cout
		<< progName << ": "
		<< "Hit return when cmiService is ready (Waiting for CAP)"
		<< std::endl;
	char buf[128];
	std::cin.getline(buf, 128);

}; // end start_cmiService()


////////////////////////////////////////////////////////////
// connects to cmiService, if it is already running
// Returns true if successful connection
// With mustConnect = true, a failure prints a message and exit's the program.
bool connect_to_cmiService(bool mustConnect)
{
	bool connected(false);
	for (int i = 0, timeout = 10; (i < timeout) && !connected; i++)
	{
		sleep(1);

		try {
			testerBus = CapArea::rootArea("TesterBus", "#5552", /*mustExist*/ true);
			capInstr = CapArea::rootArea("InstrGeneric.IdUpdater", "#5552", /*mustExist*/ true);
			capAdpBrd = CapArea::rootArea("AdapterBoard", "#5552", /*mustExist*/ true);
			connected = true;
			break;
		}
		catch (...) {
			connected = false;
			if (debug_enabled) {
				std::cout << '.';
				std::cout.flush();
			}
		}

		try {
			testerBus = CapArea::rootArea("TesterBus"); // any port number
			capInstr = CapArea::rootArea("InstrGeneric.IdUpdater");
			capAdpBrd = CapArea::rootArea("AdapterBoard");
			connected = true;
			break;
		}
		catch (...) {
			connected = false;
			if (debug_enabled) {
				std::cout << '.';
				std::cout.flush();
			}
		}

		if (i == 0) {
			std::cout << progName << ": " << "Connecting to cmiService" << std::endl;
		}
	}
	if (debug_enabled) {
		std::cout << std::endl;
	}

	if (!connected)
	{
		if (!mustConnect) {
			return false;
		}
		std::cout << "Error in " << progName << ": "
			<< "Cannot connect to cmiService" << std::endl;
		exit(9);
	}

	if (debug_enabled) {
		std::cout << progName << ": " << "Connected to cmiService" << std::endl;
	}

	if (!capInstr) {
		std::cout << "Error in " << progName << ": "
			<< "Cannot connect to capInstr" << std::endl;
		exit(9);
	}
	if (!testerBus) {
		std::cout << "Error in " << progName << ": "
			<< "Cannot connect to TesterBus" << std::endl;
		exit(9);
	}
	if (!capAdpBrd) {
		std::cout << "Error in " << progName << ": "
			<< "Cannot connect to AdapterBoard" << std::endl;
		exit(9);
	}

	if (debug_enabled) {
		std::string debugMessage;
		std::cout << debugMessage << std::endl;
		testerBus->getS("CAP.RootNavigator.Display", debugMessage);
		std::cout << debugMessage << std::endl;
	}
	return connected;

}; // end connect_to_cmiService()


void restart_cmiService(bool noload)
{
	std::cout << "restarting cmiService ..." << std::endl;
	BackgroundEnd();
	sleep(1);

	// Cleanup the old connection
	testerBus = 0; // Caveat: operator is overloaded
	capInstr = 0;

	// If the server actually closes, this should close the socket connection (false == no exception)
	testerBus = CapArea::rootArea("TesterBus", "#5552", /*mustExist*/ false);
	capInstr = CapArea::rootArea("InstrGeneric.IdUpdater", "#5552", /*mustExist*/ false);
	sleep(1);

	start_cmiService(/*noload*/ true);
	connect_to_cmiService(/*mustConnect*/ true);

} // end restart_cmiService()


void makeUppercase(std::string &str)
{
	size_t len = str.length();
	for (size_t i = 0; i < len; i++)
	{
		char ch = str[i];
		if (islower(ch)) {
			str[i] = toupper(ch);
		}
	}
} // end makeUppercase()


Cosmos::ArrayOfString getModuleNames(int slot)
{
	Cosmos::ArrayOfString slotModules;
	if (slot < 0) {
		return slotModules;
	}
	try {
		capInstr->setI("slot", slot);
		capInstr->getSarray("module", slotModules, 0, 0);
	}
	catch (...) {
		// Ignore missing slots
		return slotModules;
	}

	size_t numMods = slotModules.size();
	if ((numMods == 0) || (slotModules[0] != "Instr"))
	{
		if (debug_enabled) {
			std::cout << "getModuleNames(): Adding Instr to list" << std::endl;
		}
		slotModules.resize(numMods + 1);
		for (int i = numMods; i; i--)
		{
			slotModules[i] = slotModules[i-1];
		}
		slotModules[0] = "Instr";
	}
	return slotModules;
}


////////////////////////////////////////////////////////////
// promptForValue()
//   Asks for one field of the eeprom (actually asks for anything that fits in the string)
// Output is in value, which must be char[128].
// The other parameters are used to enforce restrictions:
//   minLen, maxLen, uppercaseOnly, numericOnly
void promptForValue(
	const std::string &prompt,
	char value[128],
	size_t minLen,
	size_t maxLen,
	bool uppercaseOnly,
	bool numericOnly     // numbers and dash(-)
)
{
	std::string orig(value);
	std::string newValue;
	while (1) {
		std::cout << prompt;
		if (!orig.empty()) {
			std::cout << "previous content is: " << orig;
		}
		std::cout << std::endl;
		char buf[128];

		std::cin.getline(buf, 128);

		newValue = buf;
		if (newValue.empty())
		{
			newValue = orig;               // Default: restore the original
		} 
		else if (newValue[0] == ' ')
		{
			newValue.clear();              // Space: erase the field
		}
		if (uppercaseOnly) {
			makeUppercase(newValue);
		}
		size_t len = newValue.length();
		if (numericOnly)
		{
			std::string legalChars("0123456789-");
			size_t i;
			for (i = 0; i < len; i++) {
				if (legalChars.find_first_of(newValue[i]) == std::string::npos) {
					std::cout << prompt
						<< '"' << newValue << '"'
						<< " is invalid; a numeric field cannot contain '" << newValue[i] << "'"
						<< std::endl;
					i = std::string::npos;
					break;
				}
			}
			if (i == std::string::npos) {
				continue;
			}
		}
		if (len < minLen)
		{
			std::cout << prompt
				<< '"' << newValue << '"'
				<< " (length " << newValue.length()
				<< ") is invalid; minimum length is " << minLen << std::endl;
			continue;
		}
		if (len > maxLen)
		{
			std::string longValue(newValue);
			newValue = newValue.substr(0, maxLen);
			std::cout << prompt
				<< '"' << longValue << '"'
				<< " length (" << len << ") exceeds maximum (" << maxLen << ")."
				<< " Truncated to " << '"' << newValue << '"' << '.'
				<< std::endl;
			break;
		}
		break;
	}
	if (orig.empty() && !newValue.empty())
	{
		std::cout << prompt << '"' << newValue << '"' << std::endl;
	}
	else if (orig.compare(newValue))
	{
		std::cout << prompt << "changed to " << '"' << newValue << '"' << std::endl;
	}
	else
	{
		// std::cout << "not changed" << std::endl;
	}
	strcpy(value, newValue.c_str());

}; // end promptForValue()


////////////////////////////////////////////////////////////
// matchList()
//   Returns true if inStr matches any of the legalValues.
// Side effect: corrects the capitalization of inStr.

bool matchList(char *inStr, const Cosmos::ArrayOfString& legalValues)
{
	for (int i = 0; i < legalValues.size(); i++)
	{
		const char *thisName = (const char *) legalValues[i].c_str();
		if (!strcasecmp(thisName, inStr)) {
			strcpy(inStr, thisName); // Fixes Capitalization errors
			return true;
		}
	}
	return false;

}; // end matchList()


////////////////////////////////////////////////////////////
// printList()
//   Prints listName, followed by theList,
// as a comma-separated list.
//   
void printList(const std::string listName, const Cosmos::ArrayOfString& theList)
{
	std::cout << listName;
	int theSize = theList.size();
	if (theSize == 0) {
		std::cout << " (empty)" << std::endl;
		return;
	}
	int i = 0;
	std::cout << std::endl << "  ";
	while (i < theSize)
	{
		std::cout << theList[i++];
		if (i < theSize) {
			std::cout << ", ";
		} else {
			std::cout << std::endl;
		}
	}
} // end printList


void printValidModules(int slot, const Cosmos::ArrayOfString &moduleNames)
{
	if (moduleNames.size() == 0) {
		return;
	}
	char buf[1024];
	sprintf(buf, "Module names for slot %d are:", slot);
	printList(buf, moduleNames);
	std::cout << std::endl;
}

void Usage()
{
	std::cout
		<< "\nUsage:" << std::endl
		<< "   " << progName << std::endl;

	if (progName == "ewrite") {
		if (ConfiguratorName == "PHX") {
			std::cout
				<< "or " << progName << " -adapter (to reprogram a board and its adapter)" << std::endl;
		}
	}
}


////////////////////////////////////////////////////////////
// getInstrField()
//   Parses the instrument-info array returned by CAP.
// Each array element contains one pair of NAME=VALUE
// Finds the array element where NAME = name,
// Returns the VALUE for the selected name (or the empty string(""))
const std::string getInstrField(const Cosmos::ArrayOfString &instrInfo, std::string name)
{
	int capSize = instrInfo.size();
	for (int i = 0; i < capSize; i++)
	{
		size_t pos_equal = instrInfo[i].find_first_of('=');
		std::string thisName = instrInfo[i].substr(0,pos_equal);
		if (thisName == name) {
			return instrInfo[i].substr(pos_equal+1);
		}
	}
	if (debug_enabled) {
		std::cout << "No match in getInstrField("
			<< '"' << name << '"' << ")" << std::endl;
		printList("info: ", instrInfo);
		std::cout << " ... returning " << '"' << '"' << std::endl;
	}
	return std::string("");
}


////////////////////////////////////////////////////////////
// Pick out one field from a dash-separated string such as 974-1234-01-AA
// The first field is 0.
// e.g. getField(3, "974-1234-01-AA") returns "AA"
const std::string getField(unsigned int fieldNumber, const std::string &str)
{
	size_t pos_dash = str.find_first_of('-');
	if (pos_dash == std::string::npos)
	{
		return (fieldNumber == 0) ? str : "";
	}
	if (fieldNumber == 0)
	{
		return str.substr(0, pos_dash);
	}
	if (str.size() == pos_dash+1)
	{
		return "";
	}
	return getField(fieldNumber-1, str.substr(pos_dash+1));
} // end getField()


////////////////////////////////////////////////////////////
// readID()
// Read the InstrumentID from cmiService.
// Outputs are in global variables part_number, etc.
void readID(int slot, std::string module)
{
	Cosmos::ArrayOfString instrInfo;
	capInstr->setI("slot", slot);
	capInstr->setS("module", module);
	capInstr->getSarray("info", instrInfo, 0, 0);

	std::string PartNum  (getInstrField(instrInfo, "PartNum"   ));
	std::string Version  (getInstrField(instrInfo, "Variation" ));
	std::string Revision (getInstrField(instrInfo, "Revision"  ));

	// Convert the InstrumentID into char PartNum[8], Version[2], Revision[2]

	// All of these:
	// 1) InstrumentID PartNum "974-0122"    Version="00" Revision="AA"
	// 2) InstrumentID PartNum "974-0122-04" Version="00" Revision="AA"
	// 3) InstrumentID PartNum "974-0122-00" Version="AA" Revision=""
	// Become          PartNum "974-0122"    Version="00" Revision="AA" (same as (1))

	// field2 contains "04" for (2) or "00" for (3)
	std::string field2 = getField(2, PartNum);
	if (Revision.empty() && !field2.empty()) {
		// Case (3) move Version to Revision, and the "00" at the end of the PartNum to Version
		Revision = Version;
		Version = getField(2, PartNum);
	}
	if (!field2.empty()) {
		// Case (2 and 3) - Cut off the -04 or -00
		PartNum = getField(0,PartNum) + "-" + getField(1,PartNum);
	}

	// Set the defaults to match the old content
	strcpy(part_number,   PartNum.c_str());
	strcpy(version,       Version.c_str());
	strcpy(revision,      Revision.c_str());
	strcpy(serial_number, getInstrField(instrInfo, "SerialNum" ).c_str());
	strcpy(company,       getInstrField(instrInfo, "Parent"    ).c_str());
	strcpy(board_name,    getInstrField(instrInfo, "PartName"  ).c_str());
	strcpy(eepromComment, getInstrField(instrInfo, "Info"      ).c_str());

	if (part_number[0]   == '*') part_number[0]   = '\0';
	if (version[0]       == '*') version[0]       = '\0';
	if (revision[0]      == '*') revision[0]      = '\0';
	if (serial_number[0] == '*') serial_number[0] = '\0';
	if (company[0]       == '*') company[0]       = '\0';
	if ( !strcmp("Id**",board_name)) {
		board_name[0] = '\0';
	}
	if (eepromComment[0] == '*') eepromComment[0] = '\0';
}


////////////////////////////////////////////////////////
// Display the InstrumentID
// Inputs are in global variables part_number, etc.

bool useSerialNum(true); // All except Chicklets
bool useComment(false);  // DiamondX only
bool useName(false);     // DiamondX only

void displayID(const char *header, bool hasSerialNum, bool hasName)
{
	std::cout
		<< '\n'
		<< header              << '\n'
		<< "  Part Number  : " << part_number   << '\n'
		<< "  Version      : " << version       << '\n'
		<< "  Revision     : " << revision      << '\n';
	if (hasSerialNum) {
		std::cout
		<< "  Serial Number: " << serial_number << '\n';
	}
	if (hasName) {
		std::cout
		<< "  Company      : " << company       << '\n'
		<< "  Board Name   : " << board_name    << '\n';
	}

	if ( useComment && eepromComment[0]) {
		std::cout
		<< "  Comment      : " << eepromComment << '\n';
	}

	std::cout
		<< std::endl;
}

// This displays the Module ID's, one line per module
void printModuleIDs(int slot, const Cosmos::ArrayOfString &moduleNames)
{
	int numModules = moduleNames.size();
	if (numModules == 0) {
		return;
	}
	std::cout << "\nModules for slot " << slot << ":" << std::endl;
	int module = 0;
	// This arranges the ID info in 7 columns
	// All of the data is in this list
	int lineNum;
	Cosmos::ArrayOfString &headerDetails = *(new Cosmos::ArrayOfString(7));

	// Column headers:
	int columnWidth[7];
	int i(0);
	headerDetails[i] = "Module";    columnWidth[i] = headerDetails[i].length(); i++;
	headerDetails[i] = "PartNum";   columnWidth[i] = headerDetails[i].length(); i++;
	headerDetails[i] = "Ver";       columnWidth[i] = headerDetails[i].length(); i++;
	headerDetails[i] = "Rev";       columnWidth[i] = headerDetails[i].length(); i++;
	headerDetails[i] = "SN";        columnWidth[i] = headerDetails[i].length(); i++;
	headerDetails[i] = "Name";      columnWidth[i] = headerDetails[i].length(); i++;
	headerDetails[i] = "Comment";   columnWidth[i] = headerDetails[i].length(); i++;
	int numColumns = i;
	std::list<Cosmos::ArrayOfString*> moduleLines;
	moduleLines.push_back(&headerDetails);

	for (int moduleNum = 0; moduleNum < numModules; moduleNum++)
	{
		std::string moduleName = moduleNames[moduleNum];

		bool hasSerialNum(true);
		bool hasComment(useComment);
		bool hasName(true);
		if ((moduleName == "PHX_DAdapter")) {
			// DMD subModules use Diamond format (no name or comment)
			hasComment = false;
			hasName = false;
		}
		else if ((moduleName == "PHX_XAdapter") || (moduleName == "PHX_RF32_ADAPTER")) {
			// X and RF32 subModules use Xseries format (no name or comment)
			hasComment = false;
		}
		if (moduleName.substr(0,8) == "Chicklet") {
			// Chicklets use X-series format (no name, comment, or serial number)
			hasSerialNum = false;
			hasComment = false;
		}

		readID(slot, moduleName);
		hasName &= (board_name[0] != 0);
		hasComment &= (eepromComment[0] != 0);
		i = 0;
		Cosmos::ArrayOfString &moduleDetails = *(new Cosmos::ArrayOfString(7));
		moduleDetails[i++] = moduleName;
		moduleDetails[i++] = part_number;
		moduleDetails[i++] = version;
		moduleDetails[i++] = revision;
		moduleDetails[i++] = (hasSerialNum) ? serial_number : "";
		moduleDetails[i++] = (hasName) ? (std::string(company) + "_" + std::string(board_name)) : "";
		moduleDetails[i++] = (hasComment) ? eepromComment : "";
		moduleLines.push_back(&moduleDetails);
	}

	std::list<Cosmos::ArrayOfString*> ::iterator itr, etr;
	for (itr = moduleLines.begin(), etr = moduleLines.end(); itr != etr; itr++)
	{
		Cosmos::ArrayOfString &moduleDetails = *(*itr);
		for (int columnNum = 0; columnNum < numColumns; columnNum++)
		{
			int w = moduleDetails[columnNum].length();
			if (w > columnWidth[columnNum]) {
				columnWidth[columnNum] = w;
			}
		}
	}

	Cosmos::ArrayOfString &underlines = *(new Cosmos::ArrayOfString(7));
	for (int columnNum = 0; columnNum < numColumns; columnNum++)
	{
		underlines[columnNum] = std::string(columnWidth[columnNum], '-');
	}
	itr = moduleLines.begin(); itr++;
	moduleLines.insert(itr, &underlines);

	for (itr = moduleLines.begin(), etr = moduleLines.end(); itr != etr; itr++)
	{
		Cosmos::ArrayOfString &moduleDetails = *(*itr);
		for (int columnNum = 0; columnNum < numColumns; columnNum++) {
			std::cout << "  " << std::setw(columnWidth[columnNum]) << std::left << moduleDetails[columnNum];
		}
		std::cout << std::endl;
	}
	std::cout << std::right << std::endl;

} // end printModuleIDs()

////////////////////////////////////////////////////////
// Package the InstrumentID and send to cmiService
// Inputs are in global variables part_number, etc.

void writeID(int slot, std::string module)
{
	Cosmos::ArrayOfString instrInfo(7);
	int i = 0;
	instrInfo[i++] = std::string("Parent="   ) + company;
	instrInfo[i++] = std::string("PartName=" ) + board_name;
	instrInfo[i++] = std::string("PartNum="  ) + part_number;
	instrInfo[i++] = std::string("SerialNum=") + serial_number;
	instrInfo[i++] = std::string("Variation=") + version;
	instrInfo[i++] = std::string("Revision=" ) + revision;
	instrInfo[i++] = std::string("Info="     ) + eepromComment;

	capInstr->setI("slot", slot);
	capInstr->setS("module", module);
	capInstr->setSarray("info", 0, instrInfo);
}

size_t maxPartNumLen(8);
size_t maxSerialLen(128);
size_t minRevisionLen(2);

void programOneModule(int slot, std::string module, std::string reason)
{
	bool askForSerialNum(useSerialNum);
	bool askForComment(useComment);
	bool askForName(useName);
	if ((module == "PHX_DAdapter")) {
		// DMD subModules use Diamond format (no name or comment)
		askForComment = false;
		askForName = false;
	}
	else if ((module == "PHX_XAdapter") || (module == "PHX_RF32_ADAPTER")) {
		// X and RF32 subModules use Xseries format (no name or comment)
		askForComment = false;
		askForName = false;
	}
	if (module.substr(0,8) == "Chicklet") {
		// Chicklets use X-series format (no name, comment, or serial number)
		askForSerialNum = false;
		askForComment = false;
		askForName = false;
	}

	////////////////////////////////////////////////////////
	// Display the old content

	readID(slot, module);
	displayID(reason.c_str(), askForSerialNum, askForName);

	////////////////////////////////////////////////////////
	// Ask for input, and get confirmation

	bool done = false;
	while (!done)
	{
		std::cout
			<< "Enter the new content for each ID field."
			<< std::endl
			<< "Hit return/Enter key to preserve the previous content."
			<< std::endl
			<< "Use space to erase the field, control-C to abort"
			<< std::endl << std::endl;

		//              field              variable      min      max       upper  numeric
		//              -----              -----------   --- -------------  -----  -----
		promptForValue("Part Number    ",  part_number,   8, maxPartNumLen, false,  false);
		promptForValue("Version        ",  version,       2,             2, false,  true);

		////////////////////////////////////////////////////
		// Lookup the company and board_name, based on the part number
		// (only works for the entries that are in the lookup table)
		std::string match_string(part_number);
		match_string += "-";
		match_string += version;

		// Try the combined Part Numbers plus version (956-0123-01)
		bool nameIsKnown = lookup_boardName(match_string, company, board_name);
		// Then try just the Part Number (956-0123)
		if (!nameIsKnown) {
			match_string = part_number;
			nameIsKnown = lookup_boardName(match_string, company, board_name);
		}

		if (nameIsKnown)
		{
			std::cout
				<< '\n'
				<< match_string << " is recognized as " << company
				<< " Board name: " << board_name
				<< '\n'
				<< std::endl;
		}

		//                  field              variable      min      max       upper  numeric
		//                  -----              -----------   --- -------------  -----  -----
		promptForValue(    "Revision       ",  revision, minRevisionLen,     2,  true, false);
		if (askForSerialNum) {
			promptForValue("Serial Number  ",  serial_number, 0,  maxSerialLen,  true, false);
		}

		if (askForName && !nameIsKnown)
		{
			//              field              variable      min      max       upper  numeric
			//              -----              -----------   --- -------------  -----  -----
			// SPR 160854:  force the company name to be 'LTXC' because, believe it or
			// not, somebody entered the wrong data, and caused a lot of wasted time
			// in the lab trying to figure out the problem.
			strncpy(company, "LTXC", sizeof(company));
			promptForValue("Board Name     ",  board_name,    0,           128, false, false);
		}
		if (askForComment)
		{
			promptForValue("Comment        ",  eepromComment, 0,           128, false, false);
		}

		displayID("Confirm entries:", askForSerialNum, askForName);

		//              field               variab min max upper numeric
		//              ---------------     ------  -- --  ----- -----
		promptForValue("OK? yes/no (Y/N)  ", answer, 0, 1, true, false);
		switch (answer[0])
		{
			case 'Y': done = true;  break;
			case 'R': done = false; break;
			default:
				printf ("Aborted.\n");
				exit(1);
		} // end the_answer

	} // end while(!done)

	writeID(slot, module);

}; // end programOneModule


int main(int argc, char* argv[], char* envp[])
{
  try {
	char subModule[128];
	strcpy(subModule, "");

	progName = argv[0];
	size_t lastSlash = progName.find_last_of('/');
	if (lastSlash != std::string::npos) {
		progName = progName.substr(lastSlash+1);
	}

	bool fix_adapter = false;
	for (int arg = 1; arg < argc; arg++)
	{
		// std::cout << "argv[" << arg << "] = "
		// 	<< '"' << argv[arg] << '"' << std::endl;
		if ( !strncasecmp("-d", argv[arg], 2))
		{
			// -d or -debug
			debug_enabled = true;
		}
		else if ( !strncasecmp("-a", argv[arg], 2))
		{
			// -a or -adapter
			fix_adapter = true;
		}
	}

	// Try connecting to an existing cmiService, if any
	if (!connect_to_cmiService(/*mustConnect*/ false))
	{
		// Start cmiService now, and connect to it.
		// This could be the first time since changing software versions; don't use -noload
		start_cmiService(/*noload*/ false);
		connect_to_cmiService(/*mustConnect*/ true);
	}

	std::cout
		<< std::endl
		<< progName << " is used to program "
		<< ((progName == "ewrite") ? "Instrument" : "Loadboard")
		<< " Identification (ID) eeproms."
		<< std::endl;

	bool simMode;
	testerBus->getB("IsSimMode", simMode);
	if (simMode && !Cosmos::EnvAccess::getStr("CORE_EEPROM_SIM_DIR").empty())
		simMode = false; // Set for simulation access eeprom data.
	if (simMode) {
		std::cerr
			<< argv[0]
			<< " does not support simulation mode." << std::endl;
		exit(7);
	}

	// Get the system Configurator type, to invoke configurator-specific restrictions
	// Possible values are "PHX", "DMD", and "Xseries"
	if (debug_enabled) {
		std::cout << progName << ":" << "Getting SysConfigurator" << std::endl;
	}
	testerBus->getS("SysConfigurator", ConfiguratorName);
	if (debug_enabled) {
		std::cout << "SysConfigurator Name is: " << '"' << ConfiguratorName << '"' << std::endl;
	}

	if (progName == "dutwrite") {
		testerBus->getS("SysConfigurator", ConfiguratorName);
	}

	if (ConfiguratorName == "PHX")
	{
		useComment = true;
		useName = true;
	}
	else if (ConfiguratorName == "DMD")
	{
		useComment = false;
		useName = false;
		minRevisionLen = 1;
	}
	else if (ConfiguratorName == "Xseries")
	{
		useComment = false;
		useName = false;
		maxSerialLen = 8;
	}
	else
	{
		std::cerr
			<< argv[0]
			<< ": is not compatible with system configuration " << '"' << ConfiguratorName << '"' << std::endl;
		exit(9);
	}

	for (int arg = 1; arg < argc; arg++)
	{
		// std::cout << "argv[" << arg << "] = "
		// 	<< '"' << argv[arg] << '"' << std::endl;
		if ( !strncasecmp("-d", argv[arg], 2))
		{
			// -d or -debug
		}
		else if ( !strncasecmp("-a", argv[arg], 2))
		{
			// -a or -adapter
		}
		else {
			Usage();
			return 1;
		}
	}

	///////////////////////////////////////////////////////////

	bool lbChanged(false); // dummy variable for ReDetect
	capAdpBrd->getB("ReDetect", lbChanged);

	if (progName == "dutwrite")
	{
		// Which loadboard slots are occupied?
		minSlot = 256;
		maxSlot = 0;

		CapArea::Pointer Resource(testerBus->getArea("Resource"));
		Resource->setS("Name", "LoadBoardHandler");
		int numRsrcs;
		Resource->getI("NumItems", numRsrcs);
		if (debug_enabled) {
			std::cout << "\n" << numRsrcs << " LoadBoardHandler" << ((numRsrcs > 1) ? "s" : "");
		}
		if (numRsrcs == 0) {
			std::cerr << "\nError: No LoadBoardHandler" << std::endl;
			exit(8);
		}

		Resource->setS("Name", "LoadBoard");
		Resource->getI("NumItems", numRsrcs);
		std::cout << "\n";
		if (numRsrcs == 0) {
			std::cout << "No Loadboard detected: abort" << std::endl;
			exit(9);
		}
		if (numRsrcs != 1) {
			std::cout << numRsrcs << " ";
		}
		std::cout << "Loadboard" << ((numRsrcs > 1) ? "s" : "") << ":" << std::endl;

		Cosmos::ArrayOfString listSlots;
		Resource->getSarray("ListSlots", listSlots, 0, 0);
		for (int i = 0; i < listSlots.size();i++)
		{
			Resource->setS("Name" , listSlots[i]);
			int iLbSlot;
			Resource->getI("SlotId", iLbSlot);
			if (iLbSlot > maxSlot)
				maxSlot = iLbSlot;
			if (iLbSlot < minSlot)
				minSlot = iLbSlot;
			readID(iLbSlot, "Instr");

			std::cout << "  " << listSlots[i];
			if (part_number[0] && (part_number[0] != -1)) {
				std::cout << ": " << part_number;
				if (version[0]) {
					std::cout << "-" << version;
					if (revision[0]) {
						std::cout << "-" << revision;
					}
					if (useSerialNum && serial_number[0]) {
						std::cout << " SN# " << serial_number;
					}
					if (useName && board_name[0]) {
						std::cout << " ";
						if (company[0]) {
							std::cout << company << "_";
						}
						std::cout << board_name;
						if (eepromComment[0]) {
							std::cout << eepromComment;
						}
					}
				}
			}
			std::cout << std::endl;
		} // for (i)
	} // if ("dutwrite")

	if (fix_adapter) {
		if ((ConfiguratorName == "PHX") && (progName == "ewrite"))
		{
			char *env = getenv("DISPLAY");
			if (!env) {
				std::cerr << "\nError: Must setenv DISPLAY to reprogram an -adapter\n" << std::endl;
				return 3;
			}
		}
		else {
			fix_adapter = false; // ignore -a
		}
	}

	int slot(-1);
	if (minSlot == maxSlot) {
		slot = minSlot;
	}
	Cosmos::ArrayOfString moduleNames(getModuleNames(slot));
	size_t len = moduleNames.size();
	while (len == 0)
	{
		if (slot != -1) {
			std::cout << '\n' << "Slot " << slot
				<< " has no programmable modules." << '\n' << std::endl;
			slot = -1;
		}
		char slotStr[128];
		slotStr[0] = '\0';
		//              prompt             variable   min  maxLen   upper   numeric
		//              ---------------    -------    ---  ------   -----   -----
		promptForValue("Slot Number?   ",  slotStr,    0,   127,    false,  true);

		if (isdigit(slotStr[0])) {
			slot = atoi(slotStr);
			Cosmos::ArrayOfString moduleNames(getModuleNames(slot));
			len = moduleNames.size();
		}
	}
	if ((slot < minSlot) || (slot > maxSlot))
	{
		Usage();
		return 1;
	}

	///////////////////////////////////////////////////////////
	// Make a list of legal module names for this slot

	if (debug_enabled) {
		std::cout << "Getting list of module names for slot " << slot << std::endl;
	}
	moduleNames = getModuleNames(slot);
	if (debug_enabled) {
		printList("moduleNames from capInstr: ", moduleNames);
	}

	///////////////////////////////////////////////////////////
	// Special case for re-programming an -adapter

	if (fix_adapter)
	{
		readID(slot, "Instr");
		displayID("Adapter Id:", useSerialNum, useName);

		std::cout
			<< "This program will reprogram the adapter and the subModule, in 3 steps:" << std::endl
			<< "  1) Temporarily program the assembly name as an adapter." << std::endl
			<< "     (Restart cmiService)" << std::endl
			<< "  2) Update the subModule Information, if needed" << std::endl
			<< "  3) Re-program the assembly with the correct assembly name." << std::endl
			<< std::endl
			<< "Step 1) Temporarily program the assembly as an adapter" << std::endl
			<< "Which adapter is it? (control-C to abort)" << std::endl;

		Cosmos::ArrayOfString adapters(3);
		adapters[0] = "PHX_XAdapter";
		adapters[1] = "PHX_DAdapter";
		adapters[2] = "PHX_RF32_ADAPTER";

		size_t theSize = adapters.size();
		size_t i = 0;
		while (i < theSize) {
			std::cout << "  " << adapters[i++] << std::endl;
		}

		char adapter[128];
		bool validAdapter(false);
		while (!validAdapter)
		{
			//              field              variable  min  max  upper   numeric
			//              ---------------    --------  ---  ---  -----   -------
			adapter[0] = '\0';
			promptForValue("Adapter Type?  ",  adapter,   0,  127, false,  false);
			validAdapter = matchList(adapter, adapters);
		}

		strcpy(board_name, adapter);
		strcpy(company, "LTXC");
		displayID("Confirm step 1 Adapter name:", useSerialNum, useName);

		promptForValue("OK? yes/no (Y/N)  ", answer, 0, 1, true, false);
		if (answer[0] != 'Y') {
			exit(2);
		}
		writeID(slot, "Instr");

		restart_cmiService(/*noload*/true);

		////////////////////////////////////////////
		// Step 2) Fix the subModule ID

		moduleNames = getModuleNames(slot);
		std::cout << std::endl
			<< "Step 2) Fix the subModule ID" << std::endl
			<< std::endl;
		printValidModules(slot, moduleNames);

		// Set the default to the last module
		size_t len = moduleNames.size();
		if (len > 0) {
			strcpy(subModule, moduleNames[len-1].c_str());
		}

		bool selectedModule(false);
		while (!selectedModule)
		{
			promptForValue("Module to be programmed?     ", subModule, 1, 127, false, false);
			selectedModule = matchList(subModule, moduleNames);
		}

		programOneModule(slot, subModule, "Fix errors in the subModule Id:");

		// .. no restart needed here

		////////////////////////////////////////////
		// Step 3) Re-program the assembly name
		// .. display, prompt, confirm, write final Assembly name
		// .. restart to confirm ID is accepted by cmiService

		std::cout << std::endl
			<< "Step 3) Re-program the assembly (fix the Board Name)" << std::endl;
		strcpy(subModule, "Instr");
	}

	///////////////////////////////////////////////////////////
	// See if the requested module matchers the slot's module names.

	if (moduleNames.size() == 0) {
		std::cout << '\n' << "Slot " << slot << " has no programmable modules." << '\n' << std::endl;
		return 4;
	}
	if ((moduleNames.size() == 1) && !subModule[0]) {
		// If there is only one module name, use it as the default
		strcpy(subModule, moduleNames[0].c_str());
	}
	bool validModule = matchList(subModule, moduleNames);
	if (!validModule)
	{
		printModuleIDs(slot, moduleNames);
	}
	while (!validModule)
	{
		//              field                           variab    min max  upper  numeric
		//              ---------------                 --------  --- ---  -----  -----
		promptForValue("Module to be programmed?     ", subModule, 1, 127, false, false);
		validModule = matchList(subModule, moduleNames);
		if (!validModule) {
			printValidModules(slot, moduleNames);
		}
	}

	programOneModule(slot, subModule, "Old Id");

	readID(slot, subModule);

	bool isChicklet = !strncmp(subModule, "Chicklet", 8);
	displayID("New ID:", (useSerialNum && !isChicklet), (useName && !isChicklet));

	capAdpBrd->getB("ReDetect", lbChanged);

  }
  catch (std::exception &e) {
    std::cout<<"TopLevel error::"<< e.what()<<std::endl;
  }
	return 0;
}
