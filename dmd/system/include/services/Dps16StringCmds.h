#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

namespace dps16{

static const char * TurnOff = "TurnOff";
static const char * TurnOn = "TurnOn";
static const char * IRange = "CurrentRange";
static const char * MeasSrc = "MeasureSource";
static const char * VForce = "VForce";
static const char * IClamp = "IClamp";
static const char * ILimit = "IClamp";
static const char * AdcDelay=  "ADCDepaly" ;
static const char * SampleInterval=  "ADCSampleInterval" ;
static const char * NumOfSamples = "NumberOfSamples";
static const char * TrigSrc = "TriggerSource";

static const char * SendTrigger = "SendTrigger";
static const char * GoTo= "SetSeqInstructionPointer";
static const char * Wait  = "Wait";   // TODO  Static global object causes valgrind memory leak
static const char * Measure = "StartMeasureMent";
static const char * IddqM = "IddqMeasure";
static const char * NoOp = "NoOp";

static const char * WaitTrigger = "WaitTrigger";
static const char * Halt = "Halt";

static const char * ClampRange = "ClampRangee";
static const char * VRange = "VRange";
static const char * Loc = "LocationIndex";
static const char * AdcCtrl = "ADCCTRL";

}  // end of namespace dps16

