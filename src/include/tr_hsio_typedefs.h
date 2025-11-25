#ifndef TR_HSIO_TYPEDEFS
#define TR_HSIO_TYPEDEFS

//------------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2010.  All rights reserved.
//
// File: tr_hsio_typedefs.h
//
// Created:  Ted Johns,  March, 2010
//
// Purpose: HSIO specific typedefs
//
// History:
//
//
//------------------------------------------------------------------------------
#include <tester_config.h>

extern int UTL_GetFirstHsioResource ();
extern bool UTL_IsHsioResource (int resource);
extern int UTL_GetNormalizedHsioInstance (int resource);

#define IS_HSIO_CH(a) (UTL_IsHsioResource ((a)))
#define HSIO_MAP_TO_NORMAL_CH(a) (UTL_GetNormalizedHsioInstance ((a)))
#define CONVERT_HSIO_BOARD_INDEX_TO_FIRST_TCH(a) (((a) * EV_HSIO_CHANNELS_PER_BRD) + UTL_GetFirstHsioResource ())
#define CONVERT_HSIO_LAPIS_INDEX_TO_FIRST_TCH(a) (((a) * EV_HSIO_CHANNELS_PER_SD) + UTL_GetFirstHsioResource ())

static const unsigned32 PINS_PER_LAPIS    = EV_HSIO_CHANNELS_PER_SD;  // help for walking pin groups
static const unsigned32 PINS_PER_HSIO     = EV_HSIO_CHANNELS_PER_BRD; // help for walking pin groups
static const unsigned32 EV_HSIO_NUM_LAPIS_PER_HSIO_BOARD = 2;

typedef struct {
    float64 userPeriod;
    unsigned32 N_Count;
    unsigned32 M_Count;
    unsigned32 subDiv;
} lapisSettings;

typedef struct {
  	int pins;
    float64 ddsPeriod;
	bool bistStart ; //when true, launching into HKA is bypassed, mode needed for DCV.
    lapisSettings lapA;
    lapisSettings lapB;
} HsioPeriodSettings;


typedef struct {
    unsigned32 moonRefPeriod;
    unsigned32 moon40_period;
    unsigned32 moon20_period;
    unsigned32 moon16_period;
    unsigned32 moon40_sync_period;
    unsigned32 moon40_sync_offset;
    unsigned32 moon40_txp_phase;
    unsigned32 moon40_tx_latency;
    unsigned32 moon16_tx_offset;
    unsigned32 moon16_tx_phase;
    unsigned32 moon16_rx_offset;
    unsigned32 moon16_rx_phase;
    unsigned32 moon20_rx_offset;
    unsigned32 moon20_rx_phase;
    unsigned32 moon40_rx_latency;
    unsigned32 oob_sysclks;
    unsigned32 track_40eui;
} LapisMoonSettings;

// Struct which identifies each Tx/Rx sequence entry to load to hardware
typedef struct {
    int32 waveform_start_address;  // always in hardware address terms
    int32 waveform_length;         // always in user symbol count terms
    int32 rpt_cnt;                 // defaults to 1, 0 indicates infinite repeat
    //     int32 data_source_select;	   // TX only, selects the data source per channel.
                                           // Another model would be to call load_seq with
	                                   // single pin pgid so data_source could load per tch.
    int32 data_source;		   // Chooses between BRAM, SDRAM, PRBS, toggle....
    bool track;                    // RX attr
    bool sync;                     // RX attr
    bool acquire;                  // RX attr
    bool subrate_used;             // TX replication, RX decimation
    bool oob;                      // TX attr
    char match_key_index;          // RX attr, -1 (invalid), 0 to 3 (valid)
    bool jitter;                      // TX attr
} hsio_seq_attr_struct;

#endif
