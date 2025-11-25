//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCEventTypeUtils.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       07/24/06
//
//  Author:     Suren Baghdasaryan
//
//  Description:    Event type utility functions
//
//--------------------------------------------------------------

#ifdef WIN32
#pragma warning(disable:4786)
#pragma warning(disable:4800)
#endif  //  WIN32

#include "CSCEventTypeUtils.h"
#include "system/include/common/CSCInstrumentTypes.h"
using namespace csc;
using namespace CSC::DMD;

static const char* eventTypeNames[ET_COUNT] = 
{
    //  VIS sources
    "COMP_V_HI",
    "COMP_V_LO",
    "COMP_V_HYST",
    "COMP_I_HI",
    "COMP_I_LO",
    "COMP_I_HYST",
    //  VIS destinations
    "OGT_HI",
    "OGT_LO",
    "V_GATE",
    "I_GATE",
    "M_GATE",
    "GENERATOR",
    "STEP_TRIG",
    "ADC_TRIG",
    "TMU_START",
    "TMU_STOP",
    "TMU_ARM",
    "LOOP_CTRL",
    //  Multiwave sources
    "COMP_ADC_HI",
    "COMP_ADC_LO",
    "COMP_ADC_HYST",
    "SYNC_OUT0",
    "SYNC_OUT1",
    "SYNC_OUT2",
    "SYNC_OUT3",
    //  Multiwave destinations
    "ADC_TRIG",
    "AWG_TRIG",
    "AWG_START",
    "AWG_STOP",
    "PMU_TRIG",
    "PMU_GATE",
    "TMU_START",
    "TMU_STOP",
    "TMU_ARM",
    "LOOP_CTRL",
    //  DPIN sources
    "PTRIG",
    "FTRIG",
    "GFTRIG",
    "COMP_HI",
    "SYNC_OUT0",
    "SYNC_OUT1",
    "SYNC_OUT2",
    "SYNC_OUT3",
    "SYNC_OUT4",
    "SYNC_OUT5",
    "SYNC_OUT6",
    "SYNC_OUT7",
    "TRIG_OUT0",
    "TRIG_OUT1",
    "TRIG_OUT2",
    "TRIG_OUT3",
    "TRIG_OUT4",
    "TRIG_OUT5",
    "TRIG_OUT6",
    "TRIG_OUT7",
    //  DPIN destinations
    "TMU_IN",
    "TMU_ARM",
    "SYNC_IN0",
    "SYNC_IN1",
    "SYNC_IN2",
    "SYNC_IN3",
    "SYNC_IN4",
    "SYNC_IN5",
    "SYNC_IN6",
    "SYNC_IN7",
    //  DIBU sources
    "SYS_TRIG_SRC0",
    "SYS_TRIG_SRC1",
    "SYS_TRIG_SRC2",
    "SYS_TRIG_SRC3",
    "SYS_TRIG_SRC4",
    "SYS_TRIG_SRC5",
    "SYS_TRIG_SRC6",
    "SYS_TRIG_SRC7",
    "SYS_TRIG_SRC8",
    "SYS_TRIG_SRC9",
    //  DIBU destinations
    "SYS_TRIG_MON0",
    "SYS_TRIG_MON1",
    "SYS_TRIG_MON2",
    "SYS_TRIG_MON3",
    "SYS_TRIG_MON4",
    "SYS_TRIG_MON5",
    "SYS_TRIG_MON6",
    "SYS_TRIG_MON7",
    "SYS_TRIG_MON8",
    "SYS_TRIG_MON9",
    // HDVI Destinations
    "HDVI_VIS_ADC_TRIG",
    "HDVI_VIS_STEP_TRIG_INC",
    "HDVI_VIS_STEP_TRIG_DEC",
    "HDVI_PAS_TRIG"
};

static bool arrSrcEventType[ET_COUNT] = 
{
    //  VIS sources
    true,
    true,
    true,
    true,
    true,
    true,
    //  VIS destinations
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    //  Multiwave sources
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    //  Multiwave destinations
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    //  DPIN sources
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    //  DPIN destinations
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    //  DIBU sources
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    //  DIBU destinations
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    // HDVI Destinations
    false,
    false,
    false,
    false
};

static bool arrChanAssocEventType[ET_COUNT] = 
{
    //  VIS sources
    true,
    true,
    true,
    true,
    true,
    true,
    //  VIS destinations
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    //  Multiwave sources
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    //  Multiwave destinations
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    //  DPIN sources
    false,
    false,
    false,
    true,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    //  DPIN destinations
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    false,
    //  DIBU sources
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    //  DIBU destinations
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    // HDVI Destinations
    true,
    true,
    true,
    true
};

const char* CSCEventTypeUtils::getEventTypeName(const CSCEventType eventType)
{
    return eventTypeNames[(int)eventType];
}

bool CSCEventTypeUtils::isSrcEventType(const CSCEventType eventType)
{
    return arrSrcEventType[(int)eventType];
}

bool CSCEventTypeUtils::isChanAssocEventType(const CSCEventType eventType)
{
    return arrChanAssocEventType[(int)eventType];
}















