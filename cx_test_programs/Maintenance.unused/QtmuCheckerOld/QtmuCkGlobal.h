//---------------------------------------------------------------------------------------------------------------------
// QtmuCkGlobal.h
//---------------------------------------------------------------------------------------------------------------------
// Revision History:
//
// 2006-05-22 cheil Created.
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// GLOBAL VARIABLES
//---------------------------------------------------------------------------------------------------------------------

bool ForceAll = false;

char *qtmu_channel_names[] = { "Invalid chan",
                               "ch 1 - start", 
                               "ch 1 - stop ",
                               "ch 2 - start",
                               "ch 2 - stop ",
                               "ch 3 - start",
                               "ch 3 - stop ",
                               "ch 4 - start",
                               "ch 4 - stop ",
                               "ch 1 - trig ",
                               "ch 2 - trig ",
                               "ch 3 - trig ",
                               "ch 4 - trig " };

char *qtmu_path_names[]   = { "Direct    ",
                              "Indirect  ",
                              "-5V/+25V  ",
                              "-15V/+100V" };
                              

char *qtmu_filter_names[] = { "100 KHz",
                              "1 MHz  ",
                              "10 MHz " };

char slotmsg[64];


BOOL tmu_present[QTMU_RIDER_CARDS_PER_BOARD];

BOOL DirectPathConnectivity[QTMU_TOTAL_INPUTS_PER_BOARD];
BOOL FilteredPathConnectivity[QTMU_TOTAL_INPUTS_PER_BOARD][QTMU_FILTERED_PATHS_PER_CHANNEL][QTMU_FILTERS_PER_CHANNEL];

double FilterPerformanceMinRiseTime[QTMU_FILTERS_PER_CHANNEL] =
  { QTMU_CHECKER_MIN_FILTER_PERFORMANCE_100KHZ,
    QTMU_CHECKER_MIN_FILTER_PERFORMANCE_1MHZ,
    QTMU_CHECKER_MIN_FILTER_PERFORMANCE_10MHZ
  };

double FilterPerformanceMaxRiseTime[QTMU_FILTERS_PER_CHANNEL] =
  { QTMU_CHECKER_MAX_FILTER_PERFORMANCE_100KHZ,
    QTMU_CHECKER_MAX_FILTER_PERFORMANCE_1MHZ,
    QTMU_CHECKER_MAX_FILTER_PERFORMANCE_10MHZ
  };

double FilteredMinRiseTime[QTMU_FILTERED_PATHS_PER_CHANNEL][QTMU_FILTERS_PER_CHANNEL] = 
  {
	{ QTMU_CHECKER_MIN_RISE_TIME_INDIRECT_100KHZ,
      QTMU_CHECKER_MIN_RISE_TIME_INDIRECT_1MHZ,
      QTMU_CHECKER_MIN_RISE_TIME_INDIRECT_10MHZ
	},
    { QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_25V_100KHZ,
      QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_25V_1MHZ,
      QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_25V_10MHZ
	},
    { QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_100V_100KHZ,
      QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_100V_1MHZ,
      QTMU_CHECKER_MIN_RISE_TIME_BUFFERED_100V_10MHZ
	}
  };

double FilteredMaxRiseTime[QTMU_FILTERED_PATHS_PER_CHANNEL][QTMU_FILTERS_PER_CHANNEL] = 
  { 	    
	{ QTMU_CHECKER_MAX_RISE_TIME_INDIRECT_100KHZ,
      QTMU_CHECKER_MAX_RISE_TIME_INDIRECT_1MHZ,
      QTMU_CHECKER_MAX_RISE_TIME_INDIRECT_10MHZ
	},
    { QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_25V_100KHZ,
      QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_25V_1MHZ,
      QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_25V_10MHZ
	},
    { QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_100V_100KHZ,
      QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_100V_1MHZ,
      QTMU_CHECKER_MAX_RISE_TIME_BUFFERED_100V_10MHZ
	}
  };
unsigned int tmu_tumemaddr_offset[QTMU_RIDER_CARDS_PER_BOARD] = { TMUA_TUMEMADDR, TMUB_TUMEMADDR };

unsigned int tmu_tumemdat_offset[QTMU_RIDER_CARDS_PER_BOARD][4] = {
  { TMUA_TUMEMDAT0, TMUA_TUMEMDAT1, TMUA_TUMEMDAT2, TMUA_TUMEMDAT3 },
  { TMUB_TUMEMDAT0, TMUB_TUMEMDAT1, TMUB_TUMEMDAT2, TMUB_TUMEMDAT3 }
};

