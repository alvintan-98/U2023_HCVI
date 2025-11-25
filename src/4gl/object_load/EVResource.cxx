/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

        Module:
                EVResource.cxx

        Purpose:
                Centralize any information that could change from one platform to the
                next.

        Coding and Maintenance Information:
                ANY changes to the first field (i.e. the strings) in the tables below
                will affect the loading and saving of objects, and the lookup of
                expressions. Keep this in mind before making any changes.

        History:
          Date      Name         Description

          2/19/91   MDC          Added the tables for EVTypeNames, EVKeyword,
                                 EVPinTypeMode, EVPinTypeDirect, EVPinTypeType,
                                 EVPinTypeCol, aTypeTools
          11/25/92  TT           Comment changes only to facilitate automatic syntax
                                 documentation.
          03/10/93  GLT          Added entry to EVTypeNames table for the TIPattern
                                 object.
           4/16/93  vas          Removed Micromaster/Delta Series #ifdefs for
                                 EVLevels[] and EVPinType[]
           6/8/93   vas          Expanded CBITs for Delta Series
         07/16/93   GLT          Added entry to EVTypeNames table for the
                                 EVO_SignalHeader_ object.
         04/10/95   GLT          Added Power Supply Compensation Capacitance to
                                 EV_PIN_TYPE resource
         05/16/95   Jerry Yeung  Added type for EVO_WaferDescriptor
         06/02/95   Jerry Yeung  Added keyword EVA_SERIALMODE for microflow
         16/08/95   Jerry Yeung  Added keyword EV_CALIBRATION for
                                 calibration object
         09/19/95   Jerry Yeung  Added UsrCal for Flow
         02/23/96   Tony Yee     Added New Keyword EVA_UPDATE_FINAL, EVA_CLEAR_PARTIAL,
                                 EVA_CLEAR_FINAL
         05/21/96   -jmd-        Removed duplicate EVTypeNames MemoryDescriptor entry
         12/18/96   vas          Updated for Delta NT (SPR LTXtr08407)
         05/28/98   jmd          Added PS9-PS44 for DNT
         06/11/98   jmd          Replaced PSx with DPSx and CPSx
         12/03/98   JT           Add ExprObject for EV_EXPR_OBJECT in EVTypeNames
         09/15/99   jhj          LTXun04604: Added Enhanced Test Tool.
         11/16/99   TSM          LTXtr0768: Merged this file with Release 7.0
                                 (branch LTXtr0768) by Prasad of this file to
                                 implement file read/write for hardware
                                 objects.
	    12/23/99    vas          Corrected WBS resource numbering (SPR LTXun08342)
        02/02/00    TSM          LTXun08816: Modified HW object keywords to avoid
	02/28/01    vas          Revised conditional compile for VX4 (SPR LTXun15824)
         02/25/02   jvf          SPR LTXun19945 - Added evDIGHR
         03/01/02   jvf          SPR LTXun19945 - Added evAWGHR
	 01/08/03   vas          Revised size of digital pins in ResNums[] (SPR LTXun25095)
         09/26/02   bkd          added evDPRO
         05/03/15   mrl          Added evDIGHSB
         05/03/15   mrl          Added evHCOVI
         06/01/04   krg          Added evFXTMU
         02/14/2006 cheil        Added evQTMU
         02/20/2007 crk          Added evFXCBIT

**************************************************************************/


#include <string.h>
#include <strings.h>
#include <ctype.h>
#include "PatternLV.hxx"
#include <PatternMap.hxx>


#include "cap/area/CapArea.h"
#include "cap/worker/server/CapServer.h"



extern int tr_sw_test_program;
extern bool LtxSoftwareUnitTest;
extern bool LtxUnitTestProgram;
using namespace LTXC;



namespace { // File local private namespace.

	Cosmos::Mutex _mutex(__FILE__); // The lock for access to the CapArea.

	Cosmos::CapArea::Pointer onAccessInitCap() 
	{
        // In the unit test framework, we don't use the process name, so
        // that the system automatically routes to the correct place.
        // Use try-catch to avoid deadlocks.
        try {
            // For unit-tests, assure we only connect to our local (internal) server.
            //  Others always connect to utlrt. Remember, if we are UTLRT, 
            //  Cap returns a direct interface (no overhead) otherwise it is a socket connection.
            Cosmos::CapArea::Pointer cap;
            Cosmos::Token connectArea((LtxSoftwareUnitTest || LtxUnitTestProgram)
                                      ? "LocalOnly" : "utlrt");

            // Try to connect.  If no connection a non-valid (null) interface is returned.
            //  Do not throw an exception unless it is some other (non-typical) issue.
            //  This acts like the old shrmem interface where empty resources are returned.
            cap = Cosmos::CapArea::rootArea(connectArea,"",false);
			// Enable random thread usage of this area.  We have Mutex locked its usage.
            if (cap.valid()) {
                cap->setB("CapArea.AllowAlternateThreadAccess",1);
                cap->setAreaName("IDriver.RsrcManager"); // Point to ResourceManager.
            }
            return cap;
        }
        catch (Cosmos::BaseException &e) {
            // If we're an ART test and/or some crusty old EnVision thing,
            // fail silently.  Otherwise rethrow the exception.
            if (tr_sw_test_program != 1)
                e.reThrow();
        }
        Cosmos::BaseException::clearException();
		return 0;
    }
}


static Cosmos::CapArea::Pointer getCapArea()
{
	static Cosmos::CapArea::Pointer capArea(onAccessInitCap()); // Compiler assures thread-safe one time init.
    return capArea;
}




static EVResource_struct EVTestLoopDepth[] =
			// referenced by EV_TEST_LOOP_DEPTH
{
    {"Inside",  "", TRUE, EV_NO_RESOURCE},
    {"Middle",  "", TRUE, EV_NO_RESOURCE},
    {"Outside", "", TRUE, EV_NO_RESOURCE}
};


// The EVResource_struct's EVAsciiTypeNames, EVTypeNames and EVKeyWord are in this
// include file which is generated by scripts in $ms/4gl/object_load
#include "ev_resource_kw.hxx"
#include <mtplib/EVResourceEVFlow.hxx>

static EVResource_struct EVTool[] =
			// This is more of an example than anything else. The
			// people in the UI group should modify this list as
			// they see fit. referenced by EV_TOOLS
{
    {"DeviceTool",  "", TRUE, EV_NO_RESOURCE},
    {"LevelsTool",  "", TRUE, EV_NO_RESOURCE},
    {"SpecTool",    "", TRUE, EV_NO_RESOURCE},
    {"TestTool",    "", TRUE, EV_NO_RESOURCE},
    {"WacoTool",    "", TRUE, EV_NO_RESOURCE},
    {"PatternTool", "", TRUE, EV_NO_RESOURCE},
    {"FlowTool",    "", TRUE, EV_NO_RESOURCE},
    {"ShmooTool",   "", TRUE, EV_NO_RESOURCE},
    {"MidTool",     "", TRUE, EV_NO_RESOURCE},
    {"ETestTool",   "", TRUE, EV_NO_RESOURCE}
};

static EVResource_struct EVPinTypeDirect[] =
			// referenced by EV_PIN_TYPE_DIRECT

{
    {"Input",    "", TRUE, EV_NO_RESOURCE},
    {"Output",   "", TRUE, EV_NO_RESOURCE},
    {"Bidirect", "", TRUE, EV_NO_RESOURCE},
};

// Note : EV_STRING_* are defined in EVResource.hxx and also used by aio_pin_type.cxx
static EVResource_struct EVPinTypeMode[] =
			// referenced by EV_PIN_TYPE_MODE
{
    {EV_STRING_NoTermination, "", TRUE, EV_NO_RESOURCE},
    {EV_STRING_ActiveLoad,    "", TRUE, EV_NO_RESOURCE}
};

static EVResource_struct EVPinTypeType[] =
			// referenced by EV_PIN_TYPE_TYPE
{
    {"Digital",     "", TRUE, NORMAL_PIN},
    {"AnalogPin",   "", TRUE, ANALOG_PIN},
    {"Res",         "", TRUE, RESOURCE_PIN},
    {"Pwr",         "", TRUE, POWER_PIN},
    {"CBit",        "", TRUE, CBIT_PIN},
    {"NullPin",     "", TRUE, NULL_PIN},
    {"SerDesPin",   "", TRUE, SERDES_PIN},
    {"ILLEGAL",     "", TRUE, EV_NO_RESOURCE}
};


static EVResource_struct EVPinTypeCol[]	=
			// referenced by EV_PIN_TYPE_COL
{
    {"Min", "", TRUE, EV_NO_RESOURCE},
    {"Max", "", TRUE, EV_NO_RESOURCE}
};

static EVResource_struct EVTestRegion[]	=
			// referenced by EV_TEST_REGIONS
{
    {"Result", "", TRUE, EV_NO_RESOURCE},
    {"Port",   "", TRUE, EV_NO_RESOURCE},
    {"Action", "", TRUE, EV_NO_RESOURCE}
};

static EVResource_struct EVLevels[] =
			// This list describes the different type of LevelsColumn
			// resources created by LevelsTool.
			// referenced by EV_LEVELS
{
    {"__DigitalType",     "",  TRUE, EVResource::LEVELS_COL_DIGITAL_PINS},
    {"__SeqPowerType",    "",  TRUE, EVResource::LEVELS_COL_SEQ_POWER_PINS},
    {"__DCTestType",      "",  TRUE, EVResource::LEVELS_COL_DC_TEST_PINS},
    {"__VIType",          "",  TRUE, EVResource::LEVELS_COL_DC_REF_PINS},
    {"__CalibrationType", "",  TRUE, EVResource::LEVELS_COL_CALIBRATION_PINS},
    {"__SerDesType", 	  "",  TRUE, EVResource::LEVELS_COL_SERDES_PINS}

};

static EVResource_struct EVPinType[] =
			// This list is used by the PinTypeEditor in the Device
			// tool. This editor sets up some user defined limits on
			// the following resources. It should be noted that
			// these limits cannot exceed those that are set by the
			// specs for the hardware. reference by EV_PIN_TYPE
                        // Any changes here need to be made in EVPinTypeNormal and
                        // EVPinTypePower, so that the tool can display the data correctly. 02/18/02 peh
{
    {"PinVoltage",	"V",	TRUE, 	EVp_PIN_VOLTAGE},
    {"PinCurrent",	"A",	TRUE, 	EVp_PIN_CURRENT},
    {"Vil",		"V",	TRUE, 	EVp_VIL},
    {"Vih",		"V",	TRUE,	EVp_VIH},
    {"Vol",		"V",	TRUE,	EVp_VOL},
    {"Voh",		"V",	TRUE,	EVp_VOH},
    {"Iol",		"A",	TRUE,	EVp_IOL},
    {"Ioh",		"A",	TRUE,	EVp_IOH},
    {"Vref",		"V",	TRUE,	EVp_VREF},
    {"Vob",		"V",	TRUE,	EV_NO_RESOURCE},
    {"Vod",		"V",	TRUE,	EV_NO_RESOURCE},
    {"Vcom",		"V",	TRUE,	EV_NO_RESOURCE},
    {"Rlv",		"Ohm",	TRUE,	0},
    {"ClampLo",		"V",	TRUE,	EVp_TCLO},
    {"ClampHi",		"V",	TRUE,	EVp_TCHI},
    {"LoadCapacitance", "F",    TRUE,   EVp_PS_COMP}
};

static EVResource_struct EVPinTypeNormal[] =
                        // This is used by the device tool to display the appropriate information for the Normal Pins.
                        // Any changes here need to also be made in EVPinType.
{
    {"PinVoltage",      "V",    TRUE,   EVp_PIN_VOLTAGE},
    {"PinCurrent",      "A",    TRUE,   EVp_PIN_CURRENT},
    {"Vil",             "V",    TRUE,   EVp_VIL},
    {"Vih",             "V",    TRUE,   EVp_VIH},
    {"Vol",             "V",    TRUE,   EVp_VOL},
    {"Voh",             "V",    TRUE,   EVp_VOH},
    {"Iol",             "A",    TRUE,   EVp_IOL},
    {"Ioh",             "A",    TRUE,   EVp_IOH},
    {"Vref",            "V",    TRUE,   EVp_VREF},
    {"Rlv",		"Ohm",	TRUE,	0},
    {"ClampLo",         "V",    TRUE,   EVp_TCLO},
    {"ClampHi",         "V",    TRUE,   EVp_TCHI}
};

static EVResource_struct EVPinTypePower[] =
                        // This is used by the device tool to display the correct information for the Power Pins.
                        //  Any changes here need to also be made in EVPinType.
{
    {"PinCurrent",       "A",    TRUE,   EVp_PIN_VOLTAGE},
    {"PinVoltage",       "V",    TRUE,   EVp_PIN_CURRENT},
    {"LoadCapacitance",  "F",    TRUE,   EVp_PS_COMP}
};

static EVResource_struct EVPinTypeDCReference[] =
                        // This is used by the device tool to display the correct information for the Power Pins.
                        //  Any changes here need to also be made in EVPinType.
{
    {"PinVoltage",      "V",    TRUE,   EVp_PIN_VOLTAGE},
    {"PinCurrent",      "A",    TRUE,   EVp_PIN_CURRENT},
};

static EVResource_struct EVSpec[] =
			// These define the labels used in the spec tool.
			// Methods of both the EVO_Spec object and EVO_Param
			// object use these reference by EV_SPEC or EV_PARAM
{
    {"Min",    "", TRUE, EV_NO_RESOURCE},
    {"Typ",    "", TRUE, EV_NO_RESOURCE},
    {"Max",    "", TRUE, EV_NO_RESOURCE},
    {"Sel",    "", TRUE, EV_NO_RESOURCE},
    {"Meas",   "", TRUE, EV_NO_RESOURCE},
    {"Actual", "", TRUE, EV_NO_RESOURCE}
};


static EVResource_struct EVLoadboard[] =
			// reference by EV_LOADBOARD
{
    {"PS1",   "",TRUE,DPS1},
    {"PS2",   "",TRUE,DPS2},
    {"PS3",   "",TRUE,DPS3},
    {"PS4",   "",TRUE,DPS4},
    {"PS5",   "",TRUE,DPS5},
    {"PS6",   "",TRUE,DPS6},
    {"PS7",   "",TRUE,DPS7},
    {"PS8",   "",TRUE,DPS8},
    {"CBA00", "",TRUE,CBIT1},
    {"CBA01", "",TRUE,CBIT1},
    {"CBA02", "",TRUE,CBIT1},
    {"CBA03", "",TRUE,CBIT1},
    {"CBA04", "",TRUE,CBIT1},
    {"CBA05", "",TRUE,CBIT1},
    {"CBA06", "",TRUE,CBIT1},
    {"CBA07", "",TRUE,CBIT1},
    {"CBA08", "",TRUE,CBIT1},
    {"CBA09", "",TRUE,CBIT1},
    {"CBA10", "",TRUE,CBIT1},
    {"CBA11", "",TRUE,CBIT1},
    {"CBA12", "",TRUE,CBIT1},
    {"CBA13", "",TRUE,CBIT1},
    {"CBA14", "",TRUE,CBIT1},
    {"CBA15", "",TRUE,CBIT1},
    {"CBB00", "",TRUE,CBIT1},
    {"CBB01", "",TRUE,CBIT1},
    {"CBB02", "",TRUE,CBIT1},
    {"CBB03", "",TRUE,CBIT1},
    {"CBB04", "",TRUE,CBIT1},
    {"CBB05", "",TRUE,CBIT1},
    {"CBB06", "",TRUE,CBIT1},
    {"CBB07", "",TRUE,CBIT1},
    {"CBB08", "",TRUE,CBIT1},
    {"CBB09", "",TRUE,CBIT1},
    {"CBB10", "",TRUE,CBIT1},
    {"CBB11", "",TRUE,CBIT1},
    {"CBB12", "",TRUE,CBIT1},
    {"CBB13", "",TRUE,CBIT1},
    {"CBB14", "",TRUE,CBIT1},
    {"CBB15", "",TRUE,CBIT1},
    {"GND",   "",TRUE,EVr_GND}
};

// Move into /vobs/ltx_mtp/mtplib/eVResource_Struct.cxx, needed for cex

/* 5-16-95 Jerry Yeung add for WaferMapTool */
static EVResource_struct EVWaferDescriptor[] =
{
    {"Diameter",			"",		TRUE,	EV_NO_RESOURCE},
    {"DieXLength",               "",             TRUE,   EV_NO_RESOURCE},
    {"DieYLength",               "",             TRUE,   EV_NO_RESOURCE},
    {"Orientation",              "",             TRUE,   EV_NO_RESOURCE},
    {"Indicator",                "",             TRUE,   EV_NO_RESOURCE},
    {"NumberOfDie",              "",             TRUE,   EV_NO_RESOURCE},
    {"XCoord1stDie",             "",             TRUE,   EV_NO_RESOURCE},
    {"YCoord1stDie",             "",             TRUE,   EV_NO_RESOURCE},
    {"XPosition1stDie",          "",             TRUE,   EV_NO_RESOURCE},
    {"YPosition1stDie",          "",             TRUE,   EV_NO_RESOURCE},
    {"IncreasingXDirection",     "",             TRUE,   EV_NO_RESOURCE},
    {"IncreasingYDirection",     "",             TRUE,   EV_NO_RESOURCE},
    {"AutomaticSaveEnable",      "",             TRUE,   EV_NO_RESOURCE},
    {"SaveDestination",          "",             TRUE,   EV_NO_RESOURCE},
    {"SubstrateType",            "",             TRUE,   EV_NO_RESOURCE},
    {"OriginLocation",           "",             TRUE,   EV_NO_RESOURCE},
    {"NumberOfXDie",             "",             TRUE,   EV_NO_RESOURCE},
    {"NumberOfYDie",             "",             TRUE,   EV_NO_RESOURCE}
};

static EVResource_struct EVWaveformCapture[] =
{
	// reference by EV_WFCAPTURE
    {"Vol",		"",		TRUE,	EV_NO_RESOURCE},
    {"Voh",		"",		TRUE,	EV_NO_RESOURCE},
    {"SimulatePins",	"",		TRUE,	EV_NO_RESOURCE},
    {"CapturePins",	"",		TRUE,	EV_NO_RESOURCE},
    {"Resolution",	"",		TRUE,	EV_NO_RESOURCE},
    {"StartPos",	"",		TRUE,	EV_NO_RESOURCE},
    {"StopPos",		"",		TRUE,	EV_NO_RESOURCE},
 // for ScopeTool...
    {"LevelSteps",	"",		TRUE,	EV_NO_RESOURCE},
    {"ScopePins",	"",		TRUE,	EV_NO_RESOURCE},
    {"HighestLevels",	"",		TRUE,	EV_NO_RESOURCE},
    {"LowestLevels",	"",		TRUE,	EV_NO_RESOURCE},
// for wfcapture II object LTXun23045
    {"ReferenceSegment","",		TRUE,	EV_NO_RESOURCE},
    {"VoltageSteps",   	"",		TRUE,	EV_NO_RESOURCE},
    {"OnContinuous",   	"",		TRUE,	EV_NO_RESOURCE},
    {"ResultWFDatalog", "",		TRUE,	EV_NO_RESOURCE},
    {"RowEnable",	"",		TRUE,	EV_NO_RESOURCE},
    {"RowPins",		"",		TRUE,	EV_NO_RESOURCE},
    {"EnableBus",	"",		TRUE,	EV_NO_RESOURCE},
    {"MergeStreams",	"",		TRUE,	EV_NO_RESOURCE},
    {"DriveEnable",	"",		TRUE,	EV_NO_RESOURCE},
    {"DriveSize",	"",		TRUE,	EV_NO_RESOURCE},
    {"ResponseEnable",	"",		TRUE,	EV_NO_RESOURCE},
    {"ResponseSize",	"",		TRUE,	EV_NO_RESOURCE},
    {"ResponseVOH",	"",		TRUE,	EV_NO_RESOURCE},
    {"ResponseVOL",	"",		TRUE,	EV_NO_RESOURCE},
    {"ScopeEnable",	"",		TRUE,	EV_NO_RESOURCE},
    {"ScopeSize",	"",		TRUE,	EV_NO_RESOURCE},
    {"ScopeHi",		"",		TRUE,	EV_NO_RESOURCE},
    {"ScopeLo",		"",		TRUE,	EV_NO_RESOURCE}
};

static EVResource_struct EVMid[] =
{
			// reference by EV_MID
    {"CalAsUserDefault", "",             TRUE,   EV_NO_RESOURCE},
    {"FocusCalStartup",  "",             TRUE,   EV_NO_RESOURCE},
    {"FocusCalEachTest", "",             TRUE,   EV_NO_RESOURCE},
    {"StandardCal",      "",             TRUE,   EV_NO_RESOURCE},
    {"UseUserDefault",   "",             TRUE,   EV_NO_RESOURCE},
    {"FocusCalExists",   "",             TRUE,   EV_NO_RESOURCE},
    {"LinkingCalTable",  "",             TRUE,   EV_NO_RESOURCE},
    {"DefaultCal",       "",             TRUE,   EV_NO_RESOURCE}
};

static EVResource_struct EVOpVarDirect[] =
			// referenced by EV_OPVAR_DIRECT

{
    {"Input",    "", TRUE, EV_NO_RESOURCE},
    {"Output",   "", TRUE, EV_NO_RESOURCE}
};

static EVResource_struct EVOpVarMode[] =
			// referenced by EV_OPVAR_Mode

{
    {"Production",   "", TRUE, EV_NO_RESOURCE},    // 0 for Production. Changed to be consistent with UI (2/24/01)
    {"Engineering",  "", TRUE, EV_NO_RESOURCE}     // 1 for Engineering
};

static EVResource_struct EVLevelsColumnDigitalType[] =
			// This list describes the resources used by the
			// DigitalType of LevelsColumn in LevelsTool.
			// Note that ExecSeq has a Register of
			// EV_NO_RESOURCE. This means that it is used by
			// enVision only, and has no corresponding tester
			// register.
			// referenced by LEVELS_COL_DIGITAL_PINS
{
    {"ExecSeq",         "",  TRUE, EV_NO_RESOURCE},
    {"Vil",             "V", TRUE, EVp_VIL},
    {"Vih",             "V", TRUE, EVp_VIH},
    {"Vol",             "V", TRUE, EVp_VOL},
    {"Voh",             "V", TRUE, EVp_VOH},
    {"Voc",             "V", TRUE, EVp_PIN_STATE},
    {"Iol",             "A", TRUE, EVp_IOL},
    {"Ioh",             "A", TRUE, EVp_IOH},
    {"Vref",            "V", TRUE, EVp_VREF},
    {"Rlv",		"Ohm",TRUE,0},
    {"ClampLo",         "V", TRUE, EVp_TCLO},
    {"ClampHi",         "V", TRUE, EVp_TCHI},
    {"Delay",           "S", TRUE, EVp_DELAY}
};

static EVResource_struct EVLevelsColumnPowerType[] =
			// This list describes the resources used by the
			// PowerType of LevelsColumn in LevelsTool.
			// Note that ExecSeq has a Register of
			// EV_NO_RESOURCE. This means that it is used by
			// enVision only, and has no corresponding tester
			// register.
			// referenced by LEVELS_COL_POWER_PINS
{
    {"ExecSeq",         "",  TRUE, EV_NO_RESOURCE},
    {"PowerSupply",     "V", TRUE, EVp_VCC},
    {"Delay",           "S", TRUE, EVp_DELAY}
};

static EVResource_struct EVLevelsColumnSeqPowerType[] =
			// This list describes the resources used by the
			// SeqPowerType of LevelsColumn in LevelsTool.
			// Note that ExecSeq has a Register of
			// EV_NO_RESOURCE. This means that it is used by
			// enVision only, and has no corresponding tester
			// register.
			// referenced by LEVELS_COL_SEQ_POWER_PINS
{
    {"ExecSeq",         "",  TRUE, EV_NO_RESOURCE},
    {"PowerSupply",     "V", TRUE, EVp_VCC_SEQ},
    {"StepSize"   ,     "V", TRUE, EVp_SEQ_STEP},
    {"StepDelay",       "S", TRUE, EVp_STEP_DELAY},
    {"Delay",           "S", TRUE, EVp_DELAY}
};

static EVResource_struct EVLevelsColumnDCTestType[] =
			// This list describes the resources used by the
			// DCTestType of LevelsColumn in LevelsTool.
			// Note that ExecSeq has a Register of
			// EV_NO_RESOURCE. This means that it is used by
			// enVision only, and has no corresponding tester
			// register.
			// referenced by LEVELS_COL_DC_TEST_PINS
{
    {"ExecSeq",         "",  TRUE, EV_NO_RESOURCE    },
    {"__ForceValue",    "",  TRUE, EVp_FORCE_VALUE   },
    {"__ForceRange",    "",  TRUE, EVp_FORCE_RANGE   },
    {"__MeasureRange",  "",  TRUE, EVp_MEASURE_RANGE },
    {"__LowClamp",      "",  TRUE, EVp_LOW_CLAMP     },
    {"__HighClamp",     "",  TRUE, EVp_HIGH_CLAMP    },
    {"__LowLimit",      "",  TRUE, EVp_LOW_LIMIT     },
    {"__HighLimit",     "",  TRUE, EVp_HIGH_LIMIT    }
};

static EVResource_struct EVLevelsColumnDCRefType[] =
			// This list describes the resources used by the
			// DCRefType of LevelsColumn in LevelsTool.
			// Note that ExecSeq has a Register of
			// EV_NO_RESOURCE. This means that it is used by
			// enVision only, and has no corresponding tester
			// register.
			// referenced by LEVELS_COL_DC_REF_PINS
{
    {"ExecSeq",         "",  TRUE, EV_NO_RESOURCE },
    {"__ForceValue",    "",  TRUE, EVp_REF_VALUE  },
    {"__ForceRange",    "",  TRUE, EVp_REF_RANGE  },
    {"__MeasureRange",  "",  TRUE, EVp_MEASURE_RANGE },
    {"__LowClamp",      "",  TRUE, EVp_LOW_CLAMP     },
    {"__HighClamp",     "",  TRUE, EVp_HIGH_CLAMP    },
    {"Delay",           "S", TRUE, EVp_DELAY      }
};

static EVResource_struct EVLevelsColumnCalibrationType[] =
			// This list describes the resources used by the
			// CalibrationType of LevelsColumn in LevelsTool.
			// referenced by LEVELS_COL_CALIBRATION_PINS
{
    {"Cal_Vref_Vih",    "V", TRUE, EVp_CP_VREF_VIH},
    {"Cal_Vref_Vil",    "V", TRUE, EVp_CP_VREF_VIL},
    {"Cal_Vih_Vref",    "V", TRUE, EVp_CP_VIH_VREF},
    {"Cal_Vil_Vref",    "V", TRUE, EVp_CP_VIL_VREF},
    {"Cal_Vil_Vih",     "V", TRUE, EVp_CP_VIL_VIH},
    {"Cal_Vih_Vil",     "V", TRUE, EVp_CP_VIH_VIL}
};

static EVResource_struct EVLevelsColumnSerdesType[] =
			// This list describes the resources used by the
			// SerdesType of LevelsColumn in LevelsTool.
			// Note that ExecSeq has a Register of
			// EV_NO_RESOURCE. This means that it is used by
			// enVision only, and has no corresponding tester
			// register.
			// referenced by LEVELS_COL_SERDES_PINS
{
    {"ExecSeq",         "",	TRUE, EV_NO_RESOURCE    },
    {"Vswing",          "V",  	TRUE, 0  }, // 0 for obsolete Register field in unison
    {"Vil",    		"V",  	TRUE, EVp_VIL_HSIO   	},
    {"Vih", 	        "V",  	TRUE, EVp_VIH_HSIO  	},
    {"Vob",  		"V",  	TRUE, EVp_VOB 		},
    {"Vod",  		"V",  	TRUE, EVp_VOD 		},
    {"Vcom",            "V",  	TRUE, EVp_VCOM          },
    {"Vref",      	"V", 	TRUE, EVp_VREF_HSIO     },
    {"Emphasis",     	"%",  	TRUE, EVp_EMPHASIS    	},
    {"Equalization",    "%",  	TRUE, EVp_EQUALIZATION  }
};

static EVResource_struct EVPatternMapType[] =
			// This list describes the resources used by the
			// PatternMapEntry of PatternMap in PatternTool.
{
    {"Name",		"",	TRUE,	PM_NAME},
    {"FileName",	"",	TRUE,	PM_FILE_NAME},
    {"SourcePath",	"",	TRUE,	PM_SOURCE_PATH},
    {"CachePatch",	"",	TRUE,	PM_CACHE_PATH}
};

EVResource::
EVResource (EVResourceTypes type)
			// The constructor takes in an EVResourceTypes (non ev_type).
			// based on this type, a specific table is chosen which holds
			// the resources for that type. it should never happen that
			// a type is passed in to a type for which a table has
			// not been defined.
{
    switch (type) {
	case LEVELS_COL_DIGITAL_PINS:
	    Resource       = EVLevelsColumnDigitalType;
	    NumOfResources = EV_DIM(EVLevelsColumnDigitalType);
	    break;
	case LEVELS_COL_POWER_PINS:
	    Resource       = EVLevelsColumnPowerType;
	    NumOfResources = EV_DIM(EVLevelsColumnPowerType);
	    break;
	case LEVELS_COL_SEQ_POWER_PINS:
	    Resource       = EVLevelsColumnSeqPowerType;
	    NumOfResources = EV_DIM(EVLevelsColumnSeqPowerType);
	    break;
	case LEVELS_COL_DC_TEST_PINS:
	    Resource       = EVLevelsColumnDCTestType;
	    NumOfResources = EV_DIM(EVLevelsColumnDCTestType);
	    break;
	case LEVELS_COL_DC_REF_PINS:
	    Resource       = EVLevelsColumnDCRefType;
	    NumOfResources = EV_DIM(EVLevelsColumnDCRefType);
	    break;
	case LEVELS_COL_CALIBRATION_PINS:
	    Resource       = EVLevelsColumnCalibrationType;
	    NumOfResources = EV_DIM(EVLevelsColumnCalibrationType);
	    break;
	case LEVELS_COL_SERDES_PINS:
	    Resource       = EVLevelsColumnSerdesType;
	    NumOfResources = EV_DIM(EVLevelsColumnSerdesType);
	    break;
	default:
	    Resource       = NULL;
	    NumOfResources = 0;
	    break;
    }
}

EVResource::
EVResource(ev_type type)
			// The constructor takes in an ev_type. based on this
			// type, a specific table is chosen which holds the
			// resources for that type. it should never happen that
			// a type is passed in to a type for which a table has
			// not been defined.
{
    switch(type)
    {
      case EV_TEST_LOOP_DEPTH:
	Resource       = EVTestLoopDepth;
	NumOfResources = EV_DIM(EVTestLoopDepth);
	break;
      case EV_TYPE_NAMES:
	Resource       = EVTypeNames;
	NumOfResources = EV_DIM(EVTypeNames);
	break;
      case EV_ASCII_TYPE_NAMES:
	Resource       = EVAsciiTypeNames;
	NumOfResources = EV_DIM(EVAsciiTypeNames);
	break;
      case EV_KEYWORD:
	Resource       = EVKeyWord;
	NumOfResources = EV_DIM(EVKeyWord);
	break;
      case EV_TOOLS:
	Resource       = EVTool;
	NumOfResources = EV_DIM(EVTool);
	break;
      case EV_PIN_TYPE_DIRECT:
	Resource       = EVPinTypeDirect;
	NumOfResources = EV_DIM(EVPinTypeDirect);
	break;
      case EV_PIN_TYPE_MODE:
	Resource       = EVPinTypeMode;
	NumOfResources = EV_DIM(EVPinTypeMode);
	break;
      case EV_PIN_TYPE_TYPE:
	Resource       = EVPinTypeType;
	NumOfResources = EV_DIM(EVPinTypeType);
	break;
      case EV_PIN_TYPE_NORMAL:
        Resource       = EVPinTypeNormal;
        NumOfResources = EV_DIM(EVPinTypeNormal);
        break;
      case EV_PIN_TYPE_POWER:
        Resource       = EVPinTypePower;
        NumOfResources = EV_DIM(EVPinTypePower);
        break;
       case EV_PIN_TYPE_REFERENCE:
	Resource      = EVPinTypeDCReference;
	NumOfResources = EV_DIM(EVPinTypeDCReference);
	break;
      case EV_PIN_TYPE_COL:
	Resource       = EVPinTypeCol;
	NumOfResources = EV_DIM(EVPinTypeCol);
	break;
      case EV_TEST_REGIONS:
	Resource       = EVTestRegion;
	NumOfResources = EV_DIM(EVTestRegion);
	break;
      case EV_LOADBOARD:
	Resource       = EVLoadboard;
	NumOfResources = EV_DIM(EVLoadboard);
	break;
      case EV_LEVELS:
	Resource       = EVLevels;
	NumOfResources = EV_DIM(EVLevels);
	break;
      case EV_PIN_TYPE:
	Resource       = EVPinType;
	NumOfResources = EV_DIM(EVPinType);
	break;
      case EV_SPEC:
      case EV_PARAM:
	Resource       = EVSpec;
	NumOfResources = EV_DIM(EVSpec);
	break;
      case EV_NEW_FLOW:
      case EV_FLOW:
	Resource       = EVFlow;
	NumOfResources = EV_DIM(EVFlow);
	break;
      case EV_WFCAPTURE:
	Resource       = EVWaveformCapture;
	NumOfResources = EV_DIM(EVWaveformCapture);
	break;
      case EV_WAFER_DESCRIPTOR:  /* 05-16-95 Jerry Yeung for WaferMapTool */
        Resource       = EVWaferDescriptor;
        NumOfResources = EV_DIM(EVWaferDescriptor);
        break;
      case EV_MID_TEST_METHOD:
	Resource       = EVMid;
	NumOfResources = EV_DIM(EVMid);
	break;
      case EV_THREAD:
	//Resource       = EVThread;
	//NumOfResources = EV_DIM(EVThread);
	break;
      case EV_PAT_SEQ:
	//Resource       = EVSequence;
	//NumOfResources = EV_DIM(EVSequence);
	break;
      case EV_OPVAR_DIRECT:
	Resource       = EVOpVarDirect;
	NumOfResources = EV_DIM(EVOpVarDirect);
	break;
      case EV_OPVAR_MODE:
	Resource       = EVOpVarMode;
	NumOfResources = EV_DIM(EVOpVarMode);
	break;
      case EV_PATTERN_MAP:
	Resource       = EVPatternMapType;
	NumOfResources = EV_DIM(EVPatternMapType);
	break;
      default:
	Resource       = NULL;
	NumOfResources = 0;
	break;
    }
}

EVResource::~EVResource()
{
}

ev_param_interchange_t EVResource::
GetResourceReg(int which)
{
    if ((which >= 0) && (which < NumOfResources))
	return ev_param_interchange_t(Resource[which].Register);
    else
	return ev_param_interchange_t(EV_NO_RESOURCE);
}

int EVResource::
GetNumOfResources()
{
    return NumOfResources;
}

const char *EVResource::
GetResourceLabel(int which)
{
    if ((which >= 0) && (which < NumOfResources))
	return Resource[which].Label;
    else
	return NULL;
}

int EVResource::
GetResourceLabelIndex(const char *label)
{
    if (label != NULL)
    {
	for (int ii = 0; ii < NumOfResources; ii++)
	{
	    if (strcmp(label,Resource[ii].Label) == 0)
		return ii;
	}
    }
    return -1;
}


const char *EVResource::
GetResourceType(int which)
{
    if ((which >= 0) && (which < NumOfResources))
	return Resource[which].Unit;
    else
	return NULL;
}


ev_type ev_GetType(const char *typestr)
{
    EVResource evr(EV_TYPE_NAMES);

    return ev_type(evr.GetResourceLabelIndex(typestr));
}

const char *ev_GetTypeStr(ev_type type)
{
    EVResource evr(EV_TYPE_NAMES);

    return evr.GetResourceLabel(type);
}
const char *ev_GetAsciiTypeStr(ev_type type)
{
    EVResource evr(EV_ASCII_TYPE_NAMES);

    return evr.GetResourceLabel(type);
}


// Local Variables:
// mode: c++
// End:

namespace {
    // Predefined cap tokens for fast usage.
    const Cosmos::Token tSelect ("Select");
    const Cosmos::Token tSelect2("Select2");
    const Cosmos::Token tRsrcTyp("RsrcType");
    const Cosmos::Token tHwType ("HwType");
    const Cosmos::Token tHwTypes("HwTypes");
    const Cosmos::Token tPinless("Pinless");
    const Cosmos::Token tResourc("Resource");
    const Cosmos::Token tLegRTyp("LegRsrcType");
    const Cosmos::Token tSlotChan("SlotChannel");
    const Cosmos::Token tAdInstnc("AdapterInstance");
    const Cosmos::Token tSlavRsrc("SlaveResource");
    const Cosmos::Token tMstrRsrc("MasterResource");
    const Cosmos::Token tIsCompat("IsCompatible");
}
/* ***************************************************************************** */
/* Returns an ASCII string representing the resource type (prefix) */
std::string evX_ResourceTypeName (ev_TesterResourceType rtype)
{
    // return desc_mgr->GetResourceTypeName( (int)rtype );
    std::string name;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        rm->cacheI(tRsrcTyp, (int)rtype);
        rm->getS  (tRsrcTyp, name);
    }
    return name;
}

/* ***************************************************************************** */
/* Returns a vector of strings representing all the available resource types */
std::vector< std::string> evX_AllResourceTypeNames ( void )
{
	std::vector< std::string > localStrVector;
	// localStrVector = desc_mgr->GetAllResourceTypeNames();

	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        LTXC::Cosmos::ArrayOfString storedNames;
        rm->getSarray(tRsrcTyp, storedNames, 0, 0);
        for (int i = 0; i < storedNames.size(); i++)
            localStrVector.push_back(storedNames[i]);
    }
	return localStrVector;
}


/* ***************************************************************************** */
/* Returns true if the HW type is pinless */
int evX_HardwareTypePinless ( int hwType)
{
    // return desc_mgr->IsPinless( hwType ) );
    bool pinless = false;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        rm->cacheI(tHwType, hwType);
        rm->getB(tPinless, pinless);
    }
    return ( pinless ? 1 : 0 );
} 
/* ***************************************************************************** */
/* Returns a string for resource given resource enum */
std::string evX_ResourceName (ev_TesterResource InRes)
{
    // return (const char *)( desc_mgr->GetResourceName( (int)InRes ) );
    std::string name;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        rm->cacheI(tResourc, (int)InRes);
        rm->getS(tResourc, name);
    }
    return name;
}

/* ***************************************************************************** */
/* Returns a vector of strings representing all the available resources for a resource type */
std::vector< std::string > evX_AllResourceNames( ev_TesterResourceType rtype )
{
	std::vector< std::string > localStrVector;
	// localStrVector = desc_mgr->GetAllResourceNames( rtype );

	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        LTXC::Cosmos::ArrayOfString storedNames;
        rm->cacheI(tRsrcTyp, (int)rtype);
        rm->getSarray(tResourc, storedNames, 0, 0);
        for (int i = 0; i < storedNames.size(); i++)
            localStrVector.push_back(storedNames[i]);
    }
	return localStrVector;
}

/* ***************************************************************************** */
/* returns resource type given resource */
ev_TesterResourceType evX_ResourceType (ev_TesterResource InRes)
{
   ev_TesterResource Res = evX_UserTesterResource(InRes);
   return evX_GetResourceType(Res);
}


/* ***************************************************************************** */
/* returns resource type given resource */
ev_TesterResourceType evX_GetResourceType (ev_TesterResource Res)
{
    // return (ev_TesterResourceType)desc_mgr->GetResourceType( (int)Res );
    int resource_type = ev_MaxResourceType;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        rm->cacheI(tResourc, (int)Res);
        rm->getI(tRsrcTyp, resource_type);
    }
    return (ev_TesterResourceType)resource_type;
}

/* ***************************************************************************** */
/* returns resource type given resource name */
ev_TesterResourceType evX_ResourceType (const char *Res)
{
    // return (ev_TesterResourceType)desc_mgr->GetResourceType( Res );
    int resource_type = ev_MaxResourceType;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        std::string name(Res);
        rm->cacheS(tRsrcTyp, name);
        rm->getI(tRsrcTyp, resource_type);
    }
    return (ev_TesterResourceType)resource_type;

}
/* ***************************************************************************** */
/* returns resource enum given resource string */
ev_TesterResource evX_GetResource (const char *res_str )
{
    // return (ev_TesterResource)desc_mgr->GetResource( res_str );
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        int resource;
        std::string name(res_str);
        rm->cacheS(tResourc, name);
        rm->getI(tResourc, resource);
        return (ev_TesterResource)resource;
    }
    else
        return ev_TesterResource(UTL_NULL_RESOURCE);
}

/* ******************************************************************************** */
/* returns whether the second instrument is compatible with the first instrument	*/
bool evX_CompatibleInstruments ( std::string instr1, std::string instr2 )
{
	bool compatible = false;
    // UTL_RESOURCE_MANAGER* desc_mgr = UTL_RESOURCE_MANAGER::instance();
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid() && !instr1.empty() && !instr2.empty()) {
        rm->cacheS(tRsrcTyp, instr1);
        auto rdsc = rm->getArea(tRsrcTyp);
        rdsc->cacheS(tSelect, instr2);
        rdsc->getB(tIsCompat, compatible);
    }
    return compatible;
}

/* ******************************************************************************** */
/* returns whether the second instrument is compatible with the first instrument	*/
bool evX_CompatibleInstruments ( int instr1, int instr2 )
{
	bool compatible = false;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        rm->cacheI(tRsrcTyp, instr1);
        auto rdsc = rm->getArea(tRsrcTyp);
        rdsc->cacheI(tSelect, instr2);
        rdsc->getB(tIsCompat, compatible);
    }
    return compatible;
}

/* ***************************************************************************** */
/* returns instance of instrument given resource enum */
int evX_ResourceInstance (int Res)
{
    // return desc_mgr->GetAdapterInstance( Res );
    int instance = 0;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        rm->cacheI(tResourc, Res);
        rm->getI(tAdInstnc, instance);
    }
    return instance;
}

//------------------------------------------------------------------------------
int evX_ActualTesterResource( int the_resource )
{
    //   return desc_mgr->GetSlaveResource( (int)the_resource, 0 );
    int resource = UTL_NULL_RESOURCE;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        rm->cacheI(tResourc, the_resource);
        rm->getI(tSlavRsrc, resource);
    }
    return resource;
}

//------------------------------------------------------------------------------
ev_TesterResource evX_UserTesterResource( int the_instance )
{
    //   UTL_RESOURCE_MANAGER* desc_mgr = UTL_RESOURCE_MANAGER::instance();

	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (!rm.valid()) return (ev_TesterResource)UTL_NULL_RESOURCE;

    int rtypeHS, master_resource;
    std::string hs("HS");
    rm->cacheS(tRsrcTyp, hs);
    rm->getI(tRsrcTyp, rtypeHS);

#if defined(PHASE_EV_LIB)
   // The following change was made, since under EV_LIB for the packageTool the resource
   // descriptor did not have the correct legacy resource type for PECHS board pins.
   if ((0 <= the_instance ) && (the_instance <= FX1_MAX_TESTER_PINS)) {
       evTestChAttr *TestChAttrPtr = EV_CURTP -> GetTesterChannelAttr (the_instance);
       if ((TestChAttrPtr != NULL) && (TestChAttrPtr -> IsAttrFlagSet ( evAttr_PECHS ) == true)) {
           //	   return ev_TesterResource( desc_mgr->GetMasterResource( the_instance, desc_mgr -> GetResourceType("HS")));
           rm->cacheI(tResourc, the_instance);
           rm->cacheI(tSelect2, rtypeHS);
           rm->getI(tMstrRsrc, master_resource);
           return ev_TesterResource( master_resource );
       }
   }
#else
   //evC_PinResourceType ch_type = desc_mgr->GetLegacyResourceType( the_instance );
   int itype;
   rm->cacheI(tResourc, the_instance);
   rm->getI(tLegRTyp, itype);
   evC_PinResourceType ch_type = (evC_PinResourceType)itype;
   if ((0 <= the_instance ) && (the_instance <= FX1_MAX_TESTER_PINS) && (ch_type == EVc_HighSpeedPin)) {
       //       return ev_TesterResource( desc_mgr->GetMasterResource( the_instance, desc_mgr -> GetResourceType ("HS")));
       rm->cacheI(tResourc, the_instance);
       rm->cacheI(tSelect2, rtypeHS);
       rm->getI(tMstrRsrc, master_resource);
       return ev_TesterResource( master_resource );
   }
#endif
   return ev_TesterResource( the_instance );
}

//------------------------------------------------------------------------------
int evX_NumHardwareTypes ()
{
    //  return desc_mgr->GetHardwareTypeNum();
    int num = 0;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        rm->getI(tHwTypes, num);
    }
    return num;
}

/* ***************************************************************************** */
std::string evX_GetHardwareTypeName (int hardwareType)
{
    //  return desc_mgr->GetHardwareTypeName( hw_type );
    std::string name;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        rm->cacheI(tHwType, hardwareType);
        rm->getS(tHwType, name);
    }
    return name;
}

/* ***************************************************************************** */
int evX_GetHardwareType (int resource)
{
    //  return desc_mgr->GetHardwareType( resource );
    int type = UTL_INVALID_HARDWARE_TYPE;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        rm->cacheI(tResourc, resource);
        rm->getI(tHwType, type);
    }
    return type;
}

/* ***************************************************************************** */
bool evX_GetConfigInfo(int resource, int &slot, int &channel)
{
    //  desc_mgr->GetSlotAndChannel( resource, slot, chan );
    bool ret = false;
	Cosmos::Mutex::Lock lockit(_mutex);
    LTXC::Cosmos::CapArea::Pointer rm(getCapArea());
    if (rm.valid()) {
        Cosmos::ArrayOfInt info(2);
        rm->cacheI(tResourc, resource);
        rm->getIarray(tSlotChan, info, 0, 0);
        slot = info[0];
        channel = info[1];
        ret = true;
    }
    return ret;
}

