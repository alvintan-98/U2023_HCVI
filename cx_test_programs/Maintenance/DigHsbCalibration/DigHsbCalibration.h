/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */  
#pragma once
#include "DigHsb/DigHsbBoard.h"

#define DIGHSBCAL_AUTONUM -10000 // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07

  extern bool        g_passFlag;
  extern bool        g_initPassed;
  extern UINT  g_slot;

  extern UINT g_pmuChan1;
  extern UINT g_pmuChan2;
  extern bool g_sysPhx;

  //
  //procedures
  //
  extern UINT GetSlotNumber();
  int InitializeMeter (void);

  //
  //constants
  //
  const int METER_BOX = 22;
  const unsigned int DIG_HSB_FULL_SCALE_MEASURE_CODE = 0x3FFF;
  const int DIGHSB_CHANS_PER_BOARD = 2;

  const int NUM_RANGES = 13;

  const DIGHSB_RANGE DIGHSB_RANGE_MAP[NUM_RANGES] = {
		DIGHSB_RANGE_75MV,      // 0dB atten X16 gain
		DIGHSB_RANGE_100MV,     // 3dB  X16
		DIGHSB_RANGE_150MV,     // 6dB  X16
		DIGHSB_RANGE_200MV,     // 9dB  X16
		DIGHSB_RANGE_310MV,     // 0dB  X4
		DIGHSB_RANGE_400MV,     // 3dB  X4
		DIGHSB_RANGE_625MV,     // 6dB  X4
		DIGHSB_RANGE_875MV,     // 9dB  X4
		DIGHSB_RANGE_1_25V,     // 0dB  X1
		DIGHSB_RANGE_1_75V,     // 3dB  X1
		DIGHSB_RANGE_2_5V,      // 6dB  X1
		DIGHSB_RANGE_3_5V,      // 9dB  X1
		DIGHSB_RANGE_5V        // 12dB atten X1 Gain
	};

  const double DIGHSB_FLOAT_RANGE_MAP[NUM_RANGES] = {
    0.075,
    0.1,
    0.15,
    0.2,
    0.31,
    0.4,
    0.625,
    0.875,
    1.25,
    1.75,
    2.5,
    3.5,
    5
  };

  const char DIGHSB_RANGE_STRING[NUM_RANGES][512] =
  {
    "75mV",
    "100mV",
    "150mV",
    "200mV",
    "310mV",
    "400mV",
    "625mV",
    "875mV",
    "1.25V",
    "1.75V",
    "2.5V",
    "3.5V",
    "5V"
  };

	const int NUM_FILTERS = 4;
	const DIGHSB_FILTER DIGHSB_FILTER_MAP[NUM_FILTERS] = 
	{	
		DIGHSB_FILTER_40MHZ,
		DIGHSB_FILTER_28MHZ,
		DIGHSB_FILTER_22MHZ,		
		DIGHSB_FILTER_BYPASS
	 };
  const char DIGHSB_FILTER_STRING[NUM_FILTERS][512] =
  {
    "40MHz",
	"28MHz",
    "22MHz",
	"BYPASS"
  };

	const int NUM_CONNECT_TYPES = 3;
	const DIGHSB_CONN_TYPE DIGHSB_CONN_TYPE_MAP[NUM_CONNECT_TYPES] = {
		DIGHSB_CONN_DUT_SE_P_A,             // 01  K1               K13
		DIGHSB_CONN_DUT_SE_N_A,             // 02  K3               K15
		DIGHSB_CONN_DUT_DIFF_A  
	};	
  const char DIGHSB_CONNECT_TYPE_STRING[NUM_CONNECT_TYPES][512] =
  {
    "SE+",
    "SE-",
    "DIFF"
  };

  const int NUM_CALBUS_CONNECT_TYPES = 3;
	const DIGHSB_CONN_TYPE DIGHSB_CALBUS_CONN_TYPE_MAP[NUM_CALBUS_CONNECT_TYPES] = {
    DIGHSB_CONN_CALBUS_SE_P,            // 40  
    DIGHSB_CONN_CALBUS_SE_N,            // 80
    DIGHSB_CONN_CALBUS_DIFF,            // C0
	};
