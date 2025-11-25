//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UnisonRFCommon.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-10-18 klevis
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef UNISON_RF_COMMON_H
#define UNISON_RF_COMMON_H

#include "BasicEnumVars.h"
#include "BasicEnumRefVars.h"
#include "BoolVars.h"
#include "IntVars.h"
#include "StringVars.h"
#include "typeinfo"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ENUMERATIONS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace UTL
{
/** @file
@brief Defines @ref RF_ENUMS "RF API Enums" */
/** @addtogroup RF_ENUMS
    @ingroup RFAPIs
    @{
    */
  /** source tone */
	enum RF_TONE
	{
		RF_TONE_1    = 0x0000,
		RF_TONE_2    = 0x0001,
		RF_TONE_BOTH = 0x0002
	};

	typedef EnumS<RF_TONE>   RFToneS;
	typedef EnumM<RF_TONE>   RFToneM;
	typedef EnumM1D<RF_TONE> RFToneM1D;


	// resource mode
	enum RF_RESOURCE_MODE
	{
		RF_DEFAULT_MODE         = 0x001,                                ///< #RF_GEN_PER_PORT
		RF_GEN_PER_PORT         = 0x001,                                ///< One generator is allocated for each RF port
		RF_GEN_SPLIT            = 0x002,                                ///< One generator is allocated to up to 4 RF ports (all must be in the same brick)
		RF_GEN_RESERVED         = 0x004,                                ///< Same as #RF_GEN_PER_PORT, but it will be the first one resolved in the setup.
		RF_GEN_SPLIT_RESERVED   = RF_GEN_SPLIT | RF_GEN_RESERVED,      ///< Same as #RF_GEN_RESERVED, but one generator is allocated to up to 4 RF ports (all must be in the same brick)
		RF_GEN_SHARED           = 0x008,                                ///< Do not use
		RF_DIG_SAME_BOARD       = 0x010,                                ///< When 2 digitizers are required, they are guaranteed to be on the same Dig-HSB board and share the same clock.
		RF_DIG_DISTINCT_BOARD   = 0x020,                                ///< When 2 digitizers are required, they are guaranteed to be on different Dig-HSB boards.
		RF_GEN_SPLIT_VECTOR     = RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD, ///< For 2Port vector measurements where one generator is used for all Ports (all must be on the same brick)
        // @cond INTERNAL
		RF_AWG_EXTERNAL         = 0x040,                                // Utilze external AWG data source for DCV/Characterization support.
		RF_DIG_EXTERNAL         = 0x080,                                // Utilze external Digitizer for measurement for DCV/Characterization support.
        // @endcond
		RF_EXTERNAL             = RF_AWG_EXTERNAL | RF_DIG_EXTERNAL,   ///< Utilze external AWG and external Digitizer for measurement.
		RF_GEN_SPLIT_EXTERNAL   = RF_GEN_SPLIT | RF_AWG_EXTERNAL,      ///< Utilize one RF generator and external AWG data source for upto 4 RF ports.
		RF_PORTEXP_SPLIT        = 0x100,                               ///< used with Port Mux Expander to distinguish between split or mux path (uses default RF_GEN_PER_PORT in source RF system)
        RF_PORTEXP_GEN_SPLIT    = RF_PORTEXP_SPLIT | RF_GEN_SPLIT,     ///< used with Port Mux Expander to distinguish between split or mux path (uses RF_GEN_SPLIT mode in source RF system)
        RF_PORTEXP_GEN_SPLIT_EXTERNAL = RF_PORTEXP_GEN_SPLIT | RF_AWG_EXTERNAL, ///< Same as RF_GEN_SPLIT_EXTERNAL, but with added Port Mux Expander split path configuration
        RF_PORTEXP_SPLIT_EXTERNAL = RF_PORTEXP_SPLIT | RF_AWG_EXTERNAL ////< For source, same as RF_EXTERNAL, with added Port Mux Expander split path configuration
	};

	typedef EnumS<RF_RESOURCE_MODE>   RFResourceModeS;
	typedef EnumM<RF_RESOURCE_MODE>   RFResourceModeM;
	typedef EnumM1D<RF_RESOURCE_MODE> RFResourceModeM1D;


	// setup mode bits
	static const unsigned short RF_SETUP_NONE     = 0x0000;
	static const unsigned short RF_SETUP_SOURCE   = 0x0001;
	static const unsigned short RF_SETUP_MEASURE  = 0x0002;
	static const unsigned short RF_SETUP_VECTOR   = 0x0004;
	static const unsigned short RF_SETUP_GEN      = 0x0008;
	static const unsigned short RF_SETUP_2ND_GEN  = 0x0010;
	static const unsigned short RF_SETUP_AWG      = 0x0020;
	static const unsigned short RF_SETUP_2ND_AWG  = 0x0040;
	static const unsigned short RF_SETUP_DIG      = 0x0080;
	static const unsigned short RF_SETUP_LOG_AMP  = 0x0100;
	static const unsigned short RF_SETUP_EXTENDED = 0x0200;
	static const unsigned short RF_SETUP_ALL      = (RF_SETUP_SOURCE | RF_SETUP_MEASURE | RF_SETUP_VECTOR | RF_SETUP_GEN | RF_SETUP_2ND_GEN | RF_SETUP_AWG | RF_SETUP_2ND_AWG | RF_SETUP_DIG | 
																									 RF_SETUP_LOG_AMP | RF_SETUP_EXTENDED);

	// setup mode (order is relevant)
	enum RF_SETUP_MODE
	{
		RF_AWG_RESERVED         = RF_SETUP_AWG,																				///< awg reserved
		RF_DIG_RESERVED         = RF_SETUP_DIG,																				///< dig reserved
		RF_SOURCE_CW            = RF_SETUP_SOURCE | RF_SETUP_GEN,											///< source 1 tone
		RF_SOURCE_MOD           = RF_SOURCE_CW | RF_SETUP_AWG,												///< source 1 modulated tone
		RF_SOURCE_2TONE         = RF_SOURCE_CW | RF_SETUP_2ND_GEN,										///< source 2 tones
		RF_SOURCE_2TONE_MOD     = RF_SOURCE_2TONE | RF_SETUP_AWG | RF_SETUP_2ND_AWG,	///< source 2 modulated tones
		RF_SOURCE_2TONE_CW_MOD  = RF_SOURCE_2TONE | RF_SETUP_AWG,											///< source 2 tones (1 modulated)
		RF_SOURCE_NOISE         = RF_SETUP_SOURCE,																		///< source noise
		RF_MEASURE              = RF_SETUP_MEASURE | RF_SETUP_DIG,										///< measure with digitizer
		RF_MEASURE_LOG_AMP      = RF_SETUP_MEASURE | RF_SETUP_LOG_AMP,								///< measure with IF detector
		RF_MEASURE_VECTOR       = RF_SOURCE_CW | RF_MEASURE | RF_SETUP_VECTOR,				///< measure 1 or 2 port vector
		RF_MEASURE_SWEPT        = RF_MEASURE_VECTOR | RF_SETUP_AWG,				        ///< measure 1 or 2 port swept S-Parameter
		RF_MEASURE_EXTENDED     = RF_MEASURE | RF_SETUP_EXTENDED								///< measure RF extended range
	};

	typedef EnumS<RF_SETUP_MODE>   RFSetupModeS;
	typedef EnumM<RF_SETUP_MODE>   RFSetupModeM;
	typedef EnumS1D<RF_SETUP_MODE> RFSetupModeS1D;
	typedef EnumS2D<RF_SETUP_MODE> RFSetupModeS2D;
	typedef EnumM1D<RF_SETUP_MODE> RFSetupModeM1D;


	// setup type
	enum RF_SETUP_TYPE
	{
		RF_SETUP_SRC = 1,
		RF_SETUP_MSR = 2
	};

	typedef EnumS<RF_SETUP_TYPE> RFSetupTypeS;


	// log amp connection
	enum RF_LOG_AMP
	{
		RF_LOG_AMP_DIGITIZER,
		RF_LOG_AMP_ABUS1,
		RF_LOG_AMP_ABUS3
	};

	typedef EnumS<RF_LOG_AMP>     RFLogAmpS;;
	typedef EnumM<RF_LOG_AMP>     RFLogAmpM;
	typedef EnumM1D<RF_LOG_AMP>   RFLogAmpM1D;



	/** measure filter */
	enum RF_FILTER_TYPE
	{
		RF_FILTER_BAND_PASS,
		RF_FILTER_LOW_PASS,
		RF_FILTER_HIGH_PASS,
		RF_FILTER_NONE
	};

	typedef EnumS<RF_FILTER_TYPE>   RFFilterTypeS;
	typedef EnumM<RF_FILTER_TYPE>   RFFilterTypeM;
	typedef EnumM1D<RF_FILTER_TYPE> RFFilterTypeM1D;



	// modulation I/Q
	enum RF_MODULATION_MODE
	{
		RF_MODULATION_I,
		RF_MODULATION_Q,
		RF_MODULATION_I_Q
	};

	typedef EnumS<RF_MODULATION_MODE>   RFModulationModeS;
	typedef EnumM<RF_MODULATION_MODE>   RFModulationModeM;
	typedef EnumM1D<RF_MODULATION_MODE> RFModulationModeM1D;

	/** autocal loadboard */
	enum RF_AUTOCAL_CONNECT_MODE
	{
		RF_AUTOCAL_DISCONNECTED,
		RF_AUTOCAL_OPEN,
		RF_AUTOCAL_SHORT,
		RF_AUTOCAL_50OHM,
		RF_AUTOCAL_75OHM,
		RF_AUTOCAL_THRU,
		RF_AUTOCAL_THRU_10DB,
		RF_AUTOCAL_POWER_SENSOR,
		RF_AUTOCAL_NOISE_SOURCE,
		RF_AUTOCAL_EXTERNAL_SOURCE,
		RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR,
		RF_AUTOCAL_CLOCK_TO_POWER_SENSOR
	};

	typedef EnumS<RF_AUTOCAL_CONNECT_MODE>   RFAutoCalConnectModeS;
	typedef EnumM<RF_AUTOCAL_CONNECT_MODE>   RFAutoCalConnectModeM;
	typedef EnumM1D<RF_AUTOCAL_CONNECT_MODE> RFAutoCalConnectModeM1D;
  /** @} */


}//namespace



#endif
