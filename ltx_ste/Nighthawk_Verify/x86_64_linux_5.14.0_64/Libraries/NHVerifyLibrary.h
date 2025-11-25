#pragma once

#include <Unison.h>
#include <UnisonDiag.h>
#include <DiagCommonSupport.h> 
#include <RFDiag.h>

FloatS1D NHReadFrequencyFile(StringS Filename);
FloatS2D NHReadCalFile(StringS Filename);

BoolS NHGetBoolOpVar( StringS& opVarName );
FloatS NHGetFloatOpVar( StringS& opVarName );

// NH Variables declared and Initialized in RFTrace.cpp
extern bool APPTrace;
extern bool RFTrace;
extern bool ExpandedDatalog;
extern double DebugMeasDelay;

// Macros
#define APP_TRACE( name , val ) if( APPTrace) std::cout << "APP_TRACE " << __FILE__ << " " << __LINE__ << ": "<< name << " = " << val << std::endl;
#define RF_TRACE_BEGIN if( RFTrace ) RFDIAG.SetDebug( (UTL::RF_DEBUG)(RF_DEBUG_INFO | RF_DEBUG_TRACE) );
#define RF_TRACE_END RFDIAG.SetDebug( RF_DEBUG_OFF );
#define NH_PLOT 0
