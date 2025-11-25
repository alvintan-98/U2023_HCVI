/*
** Copyright (C) Trillium A Division of LTX 2000
**               ALL RIGHTS RESERVED
**
** Author: Gary Tellgren
** Module: sac_types.h
** Created: Jan 17, 2000
** Description:
**
**     This file contains the object types that are used for the stand
**     alone pattern compiler. This list is a subset of the ev_types list
**     for enVision. These types replace the corresponding enVision ev_types
**     in the stand alone pattern compiler.
*/

#ifndef SAC_TYPES_H
#define SAC_TYPES_H

enum  sac_type {
    SAC_ANY_TYPE        = -2,
    SAC_NOTHING         = -1,
    SAC_BEGIN_TYPES     = 0,
    SAC_LOADBOARD,			/* Loadboard object */
    SAC_PIN_GROUP,			/* PinGroup object */
    SAC_PATTERN_GROUP,			/* PatternGroup */
    SAC_PIN,				/* EVO_Pin object */
    SAC_TI_PATTERN,			/* pattern object.  */
    SAC_PATTERN_LV,			/* pattern load variation */
    SAC_WAVEFORM_TABLE,			/* EVO_WFTable object */
    SAC_SIGNAL_HEADER,			/* EVO_SignalHeader class */
    SAC_MEMORY_DESCRIPTOR,
    SAC_PAT_INCLUDE_OBJECT,
    SAC_DMSD_ALIAS_MAP,
    SAC_END_TYPES
};


/*
** Local Variables:
** c-file-style: "Ellemtel"
** mode: c
** End:
*/
#endif
