#pragma once

namespace LTXC {
  int const MAX_BOARDS_XS(40); // Total of 40 QFVI boards allowed in maximum sized XSeries system
  int const MAX_CHANNELS_PER_BOARD_QFVI_XS(4); // 4 physical channels per QFVI board
  int const MAX_RESOURCES_PER_CHANNEL_QFVI_XS(1);
  int const MAX_RESOURCES_PER_BOARD_QFVI_XS(MAX_CHANNELS_PER_BOARD_QFVI_XS * MAX_RESOURCES_PER_CHANNEL_QFVI_XS);

  int const MAX_BOARDS_PHX(40); // Total of 40 QFVI boards allowed in maximum sized PHX system
  int const MAX_CHANNELS_PER_BOARD_QFVI_PHX(8); // 8 physical channels per QFVI board
  int const MAX_HIGH_RESOURCES_PER_CHANNEL_QFVI_PHX(6); // 6 high resources per QFVI channel
  int const MAX_LOW_RESOURCES_PER_CHANNEL_QFVI_PHX(6);  // 6 low resources  per QFVI channel

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_QFVI[] = "qfvi";

  char const *const UTL_HWTYPE_QFVI = "QFVI"; // original hw type
}

////////////////////////////////////////////////////////////////////////////////
// Globals:

#define QFVI_MAX_CHANNELS_XS 		LTXC::MAX_BOARDS_XS * LTXC::MAX_CHANNELS_PER_BOARD_QFVI_XS
#define QFVI_MAX_CHANNELS_PHX 		LTXC::MAX_BOARDS_PHX * LTXC::MAX_CHANNELS_PER_BOARD_QFVI_PHX

#define QFVI_MIN_VOLTAGE  	    -60.0        // -60V
#define QFVI_MAX_VOLTAGE   		 60.0        //  60V
#define QFVI_POS_MIN_VOLTAGE  	 -1.0        // -1V
#define QFVI_NEG_MAX_VOLTAGE	  1.0        //  1V
#define QFVI_ZERO_MIN_VOLTAGE   -25.0       // -25V
#define QFVI_ZERO_MAX_VOLTAGE    25.0       //  25V

#define QFVI_SAMPLE_PERIOD_RESOLUTION  0.00000003      // 30 nSec
#define QFVI_SAMPLE_PERIOD_MINIMUM_R   0.00000333      // really supported 3.33uSec  110 * 30nS 
//#define QFVI_SAMPLE_PERIOD_MINIMUM   (QFVI_SAMPLE_PERIOD_RESOLUTION * 42)       // 1.26 uSec
#define QFVI_SAMPLE_PERIOD_MAXIMUM   (QFVI_SAMPLE_PERIOD_RESOLUTION * 65565)    // 1.96695 mSec

//	FPVIx can source more current than QFVI for X series
#define FPVIx_MAX_CURRENT_CONT	2.5         //  2.5A

#define QFVI_MIN_CURRENT  		-5.0	    // -5A
#define QFVI_MAX_CURRENT   		 5.0        //  5A
#define QFVI_MIN_CURRENT_CONT	-0.75	    // -0.75A
#define QFVI_MAX_CURRENT_CONT	1.5         //  1.5A

#define QFVI_INIT_VCLAMP_MAX   	 25.0
#define QFVI_INIT_VCLAMP_MIN   	-25.0
#define QFVI_INIT_ICLAMP_MAX   	 5.0	    //  5A
#define QFVI_INIT_ICLAMP_MIN   	-5.0		// -5A
#define QFVI_INIT_VRANGE  	     60.0       //
#define QFVI_INIT_IRANGE         5.0        // 5A
#define QFVI_MAX_SAMPLES   		4096

#define QFVI_MIN_BANDWIDTH_V  5000.0
#define QFVI_MAX_BANDWIDTH_V  160000.0
#define QFVI_MIN_BANDWIDTH_I  5000.0
#define QFVI_MAX_BANDWIDTH_I  640000.0

#define QFVI_MIN_BANDWIDTH    5000.0
#define QFVI_MAX_BANDWIDTH    QFVI_MAX_BANDWIDTH_I
#define QFVI_MAX_BANDWIDTH_GAIN   4

#define QFVI_CURRENT_RANGE 		 0.000005	// 5ua
#define QFVI_VOLTAGE_RANGE 		 60.0	    // 60V
#define QFVI_MESURE_MIN_IRANGE   0.000005	// 5ua
#define QFVI_MESURE_MAX_IRANGE   5.0        // 5A
#define QFVI_MESURE_MIN_VRANGE	 1.0	    // 1V
#define QFVI_MESURE_MAX_VRANGE	 60.0	    // 60V

#define QFVI_MIN_GATE_TIME       0.000001
#define QFVI_MAX_GATE_TIME       0.25420024  // precise

#define FLOAT_TOLLERANCE		1e-12
#define QFVI_RELAY_SETTLING		0.005		// 5mS

