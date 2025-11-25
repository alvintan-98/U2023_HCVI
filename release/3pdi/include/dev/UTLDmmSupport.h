#pragma once
/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

// @cond INTERNAL

/*
 * dev/UTLDmmSupport.h
 * Structure definitions in /vobs/idrivers/include/dev/dev/UTLDmmSupport.h
 * This file is meant to contain common definitions between the generic
 * and phisical drivers, such as the structures passed down via
 * properties. This file is separate from the DMM.h to reduce the
 * compile time for the user.
 * The file has to be included from the
 * /vobs/idrivers/include/dev/UnisonDriver.h header file.
 */

#include "UTLPropertyManager.h"
static const char * const DMM_NAME     = "dmm";
static const char * const DMM_GDT_NAME = "DMM";

extern int          SaveEosMode[GPIB_MAX_ADDRESS+1];
extern unsigned int SaveEosChar[GPIB_MAX_ADDRESS+1];
extern unsigned int SavePoll[GPIB_MAX_ADDRESS+1];
extern double       SaveTimeout[GPIB_MAX_ADDRESS+1];
extern int          SaveRemoteEnable;
extern std::string  SaveListen[GPIB_MAX_ADDRESS+1];
extern std::string  SaveTalk[GPIB_MAX_ADDRESS+1];
extern unsigned int SaveAddr;
extern UTL_PROPERTY_MANAGER *DmmPropertyManager;

namespace UTL
{
// Enums to identify properties for DMM
// For backwards compatability add new enums to the end of the list!
enum DMM_PR
{
	DMM_PR_INVALID = -1,
	DMM_PR_INITIALIZE,
	DMM_PR_MEASURE_SETUP,
	DMM_PR_READ_MEASURE,
	DMM_PR_MEASURE_RANGE,
	DMM_PR_MEASURE_RESOLUTION,
	DMM_PR_MEASURE_MODE,
	DMM_PR_MEASURE_FREQUENCY,
	DMM_PR_MEASURE_LEVEL,
	DMM_PR_MEASURE_SAMPLES,
	DMM_PR_CONNECT_STATE,
	DMM_PR_DCV_DISPATCH,

	// Diag-specific properties
	DMM_PR_MEASURE_RATE,
	DMM_PR_STATISTICS,
	DMM_PR_AUTO_ZERO,	
	DMM_PR_INPUT_IMPEDANCE,
	DMM_PR_REAR,
	DMM_PR_DISPLAY,
	DMM_PR_FRONT_PANEL,
	DMM_PR_STRING,
	DMM_PR_READ_STRING,
	DMM_PR_NPLC,
	DMM_PR_SERIAL_NUM,
	DMM_PR_CONFIG,
	DMM_PR_TIMEOUT
};

} // namespace UTL


	// DMM GDT properties
enum DMM_GDT_PR
{
	DMM_GDT_PR_DMM_INITIALIZE,	 
	DMM_GDT_PR_DMM_CONNECT_STATE_RELAY,	 
	DMM_GDT_PR_DMM_MEASURE_MODE,	 
	DMM_GDT_PR_DMM_MEASURE_RESOLUTION,
	DMM_GDT_PR_DMM_MEASURE_FREQUENCY,
	DMM_GDT_PR_DMM_MEASURE_LEVEL,	 
	DMM_GDT_PR_DMM_MEASURE_SAMPLES,
	DMM_GDT_PR_DMM_MEASURE_DATA,
	DMM_GDT_PR_DMM_MEASURE_SETUP,
	DMM_GDT_PR_DMM_READ_MEASURE,
	DMM_GDT_PR_DMM_MEASURE_RANGE,
	DMM_GDT_PR_DMM_MEASURE_RANGE_34401A,
	DMM_GDT_PR_DMM_MEASURE_RESULT,

	//	how many GDT properties are there?
	//
	DMM_GDT_PR_NUMBER
};

	// DMM GDT operations
enum DMM_GDT_OP
{
	DMM_GDT_OP_DMM_INITIALIZE,
	DMM_GDT_OP_DMM_MEASURE_IV,
	DMM_GDT_OP_DMM_MEASURE_POWER,
	DMM_GDT_OP_DMM_MEASURE_RANGE,
	DMM_GDT_OP_DMM_MEASURE_SAMPLES,
	DMM_GDT_OP_DMM_MEASURE_SETUP,

	//	how many GDT operations are there
	//
	DMM_GDT_OP_NUMBER
};

enum DMM_GDT_PANEL
{
	DMM_GDT_PANEL,
	DMM_GDT_PANEL_SECONDARY
};

enum DMM_CONNECT_SETUP_TASK
{
	DMM_CONNECT_TASK,
	DMM_DISCONNECT_TASK
};

enum DMM_MEASURE_SETUP_TASK
{
	DMM_MEASURE_TASK,
	DMM_MEASURE_POWER_TASK
};


//struct DMM_CONNECT_SETUP_STRUCT: public UTL_GENERIC_STRUCT
//{
//	DMM_CONNECT_SETUP_TASK Task;
//	const DMMConnectPathS &Path;
//	const DMMMeasureModeS &Mode;
//
//	DMM_CONNECT_SETUP_STRUCT(DMM_CONNECT_SETUP_TASK task) :
//		Task(task), Path(UTL_VOID), Mode(UTL_VOID) {}
//	DMM_CONNECT_SETUP_STRUCT(DMM_CONNECT_SETUP_TASK task,
//			const DMMConnectPathS &path, const DMMMeasureModeS &mode) :
//		Task(task), Path(path), Mode(mode) {}
//};

struct DMM_MEASURE_SETUP_STRUCT: public UTL_GENERIC_STRUCT
{
	DMM_MEASURE_SETUP_TASK Task;
	const FloatS &Range;
	const FloatS &Resolution;
	const FloatS &Frequency;
	const FloatS &Level;

	DMM_MEASURE_SETUP_STRUCT(DMM_MEASURE_SETUP_TASK task, const FloatS &range, const FloatS &resolution) :
		Task(task), Range(range), Resolution(resolution), Frequency(UTL_VOID), Level(UTL_VOID) {}
	DMM_MEASURE_SETUP_STRUCT(DMM_MEASURE_SETUP_TASK task, const FloatS &range, const FloatS &resolution, const FloatS &frequency, const FloatS &level) :
		Task(task), Range(range), Resolution(resolution), Frequency(frequency), Level(level) {}
};

struct DMM_STATISTICS_STRUCT: public UTL_GENERIC_STRUCT
{
	const int    Samples;
	const double Average;
	const double Min;
	const double Max;

	DMM_STATISTICS_STRUCT(const int s, const double avg, const double min, const double max) :
		Samples(s), Average(avg), Min(min), Max(max) {}
};

struct DMM_CONFIG_STRUCT: public UTL_GENERIC_STRUCT
{
	const DMMMeasureModeS   Mode;
	const double            Range;
	const double            Resolution;

	DMM_CONFIG_STRUCT(const DMMMeasureModeS m, const double rng, const double res) :
		Mode(m), Range(rng), Resolution(res) {}
};

struct DMM_DISPLAY_CTL_STRUCT: public UTL_GENERIC_STRUCT
{
	const bool         Enable;   // turn display on (false), or off (true)
	const std::string &Message;

	DMM_DISPLAY_CTL_STRUCT(const bool e, const std::string &msg) :
		Enable(e), Message(msg) {}
};

struct DMM_NPLC_STRUCT: public UTL_GENERIC_STRUCT
{
	// The value of 'mode' corresponds to the legacy DMD enum DMM_MEASURE_MODE.
	// It is undesirable to introduce (more) DMD dependencies in this Unison
	// header file.
  int       Mode;
	double    Nplc;

	DMM_NPLC_STRUCT(const int m, const double n) :
		Mode(m), Nplc(n) {}
};


//-------------------------------------------------------------------------------------------------
// DMM_GDT_Instrument Class
//-------------------------------------------------------------------------------------------------
//
class DMM_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
	public:

		DMM_GDT_Instrument(int hw_type) : UTL_GDT_INSTRUMENT(DMM_GDT_NAME, hw_type)
		{}

		~DMM_GDT_Instrument()
		{}

		int	 OnLoad( void )
		{
			return 0;
		}
		int	 OnUnload( void )
		{
			return 0;
		}

		int	 Initialize 	 (void);
		void GetProperties   (const PinML& pins);
		void CheckProperties (const PinM&  pin);
		void ApplyProperties (const PinM&  pin);
		void DoOperation 	 (const PinML& pins, int operation);

		virtual	void InitializeSpecific(void);
};
// @endcond
