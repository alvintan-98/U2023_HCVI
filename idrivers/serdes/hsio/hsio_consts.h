// ---------------------------------------------------------------------------
//
// Copyright (C) LTX-Credence 2010.  All rights reserved.
//
// File: hsio_consts.h
//
// Created:  Niraj Rangwala,  April, 2010
//
// Purpose: Constant / #defines / enums related to HSIO instrument.
//
// History:
//
//
// ---------------------------------------------------------------------------

// defines for keepting track of system level maximum hsio instances
#define HSIO_NUM_SD_PER_INSTRUMENT               (2)
#define HSIO_NUM_LAPIS_PER_INSTRUMENT            (HSIO_NUM_SD_PER_INSTRUMENT)
//      HSIO_MAX_SD_PER_SYSTEM = (60) * (2) = 120
#define HSIO_NUM_LANES_PER_SD                    (4)
#define HSIO_NUM_RESOURCES_PER_LANE              (4)
//      HSIO_NUM_RESOURCES_PER_SD = (4) * (4) = 16
#define HSIO_NUM_RESOURCES_PER_SD                ((HSIO_NUM_LANES_PER_SD) * (HSIO_NUM_RESOURCES_PER_LANE))
#define HSIO_NUM_RESOURCES_PER_LAPIS             (HSIO_NUM_RESOURCES_PER_SD)
//      HSIO_NUM_RESOURCE_PER_INSTRUMENT = (2) * (16) = 32
#define HSIO_NUM_RESOURCE_PER_INSTRUMENT         ((HSIO_NUM_SD_PER_INSTRUMENT) * (HSIO_NUM_RESOURCES_PER_SD))


#define HSIO_MAX_MODULES_PER_SYSTEM              (3)
#define HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_MODULE (20)
//      HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM = (3) * (20) = 60
#define HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM ((HSIO_MAX_MODULES_PER_SYSTEM) * (HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_MODULE))
#define HSIO_MAX_SD_PER_SYSTEM                   ((HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM) * (HSIO_NUM_SD_PER_INSTRUMENT))
#define HSIO_MAX_LAPIS_PER_SYSTEM                (HSIO_MAX_SD_PER_SYSTEM)
//       HSIO_MAX_RESOURCE_PER_SYSTEM = (60) * (32) = 1920
#define HSIO_MAX_RESOURCE_PER_SYSTEM             ((HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM) * (HSIO_NUM_RESOURCE_PER_INSTRUMENT))


#define HSIO_TX_P_NORMALIZED_RES                  0
#define HSIO_TX_N_NORMALIZED_RES                  1
#define HSIO_RX_P_NORMALIZED_RES                  2
#define HSIO_RX_N_NORMALIZED_RES                  3

