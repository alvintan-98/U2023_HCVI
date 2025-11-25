#pragma once
/////////////////////////////////////////////////////////////////////////////////////////
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:        1.0
//
//   Date:           11/02/03
//
//   Author:         Charles Ko
//
//   Description: WaveSchemeException class contains the definition of all types of
//                exceptions for program waveform and actual waveform tool
//              
/////////////////////////////////////////////////////////////////////////////////////////
#ifndef __CSC_WAVESCHEME_EXCEPTION_H__
#define __CSC_WAVESCHEME_EXCEPTION_H__

#include "CErrorException.h"

//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeNonElementalSigName
//## Description
//##      This is RTOM exception. It is thrown when WaveForm tool passing non
//## elemental signal
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeNonElementalSigName, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeMultibleResourcesFound
//## Description
//##      This is RTOM exception. It is thrown when WaveForm tool passing 
//## elemental signal which contains multiple resource
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeMultibleResourcesFound, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeInvalidSite
//## Description
//##      This is RTOM exception. It is thrown when WaveForm tool passing 
//## elemental signal which contains multiple resource
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeInvalidSite, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeNonFocusFound
//## Description
//##      This is RTOM exception. It is thrown when WaveForm tool tries to
//## get WaveSchemeData without setting Focus method
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeNonFocusFound, CSCErrorException)



//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeInvalidRange
//## Description
//##      This is RTOM exception. It is thrown when WaveForm tool tries to
//## get Wave Scheme Data outsite the setfocus method
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeInvalidRange, CSCErrorException)



//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeInvalidFocusRange
//## Description
//##      This is RTOM exception. It is thrown when WaveForm tool tries to
//## set focus range
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeInvalidFocusRange, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeInvalidEmptyData
//## Description
//##      This exception will be thrown when WaveForm engine has an
//## invalid empty data.
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeInvalidEmptyData, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeSaveVoltage
//## Description
//##      This exception will be thrown when error occurs
//## during saving voltage in actual waveform tool 
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeSaveVoltage, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeRestoreVoltage
//## Description
//##      This exception will be thrown when error occurs during restoring
//## voltage in acutal waveform tool.
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeRestoreVoltage, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeSetVoltage
//## Description
//##      This exception will be thrown when error occurs during
//## setting voltage in actual waveform tool
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeSetVoltage, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeSaveDCM
//## Description
//##      This exception will be thrown when error occurs during saving
//## user's existing DCM data.
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeSaveDCM, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeRestoreDCM
//## Description
//##      This exception will be thrown when error occurs during restoring
//## user existing DCM data in actual waveform tool.
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeRestoreDCM, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrroWaveSchemeSetDCM
//## Description
//##      This exception will be thrown when error occurs during setting 
//## DCM for actual waveform tool
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrroWaveSchemeSetDCM, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeDisableDCM
//## Description
//##      This exception will be thrown when error occurs during disabling DCM
//## in actual waveform tool.
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeDisableDCM, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeStartCycInLoop
//## Description
//##      This exception will be thrown when user specified the start cycle
//## is inside the loop
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeStartCycInLoop, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeEndCycInLoop
//## Description
//##      This exception will be thrown when user specified the end cycle
//## is inside the loop
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeEndCycInLoop, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeStartCycInScan
//## Description
//##      This exception will be thrown when user specified the start cycle
//## is inside the Shift Scan
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeStartCycInScan, CSCErrorException)



//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeEndCycInScan
//## Description
//##      This exception will be thrown when user specified the End cycle
//## is inside the Shift Scan
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeEndCycInScan, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeStartCycInRepeat
//## Description
//##      This exception will be thrown when user specified the start cycle
//## is inside the repeat
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeStartCycInRepeat, CSCErrorException)



//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeEndCycInRepeat
//## Description
//##      This exception will be thrown when user specified the End cycle
//## is inside the repeat
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeEndCycInRepeat, CSCErrorException)



//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeGetSweepableEdge
//## Description
//##      This exception will be thrown when error occurs during getting sweepable 
//## edge error in actual waveform tool
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeGetSweepableEdge, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##       CSCErrorWaveSchemeRestoreEdge
//## Description
//##      This exception will be thrown when error occurs during restoring
//## edge error in actual waveform tool
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeRestoreEdge, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeSetSweepableEdge
//## Description
//##      This exception will be thrown when error occurs during restoring
//## edge error in actual waveform tool
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeSetSweepableEdge, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeSweepableEdgeNonFound
//## Description
//##      This exception will be thrown when Sweepable edge has been found
//## in the actual waveform tool
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeSweepableEdgeNoFound, CSCErrorException)



//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveSchemeTsetNonFound
//## Description
//##      This exception will be thrown when Tset number is not found
//## whithin given range of vector memory address
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeTsetNonFound, CSCErrorException)



//##Documentation
//## *************************************************************************
//## class 
//##      CSCErrorWaveSchemeCaptureMemoryExhausted
//## Description
//##      This exception will be thrown when Capture Memory usage has been
//## exhausted.
//## 
//## *************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeCaptureMemoryExhausted, CSCErrorException)


// CSCErrorWaveSchemeSignalNameNonfound
//##Documentation
//## *************************************************************************
//## class 
//##      CSCErrorWaveSchemeCaptureMemoryExhausted
//## Description
//##      This exception will be thrown when signal name has been found in focus
//## function
//## 
//## *************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeSignalNameNonfound, CSCErrorException)



//##Documentation
//## *************************************************************************
//## class 
//##      CSCErrorWaveSchemUnsupportedOpcode
//## Description
//##      This exception will be thrown when supported opcode has been found
//## in programmed waveform 
//## 
//## *************************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveSchemeUnsupportedOpCode, CSCErrorException)


//## *********************************************************************
//## class
//##      CSCErrorWaveformUnsupportedOpcode
//## Description
//##      This exception will be thrown when getting unknown opcode.
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveformUnsupportedOpcode, CSCErrorException)


//## *********************************************************************
//## class
//##      CSCErrorWaveformInvalidData
//## Description
//##      This exception will be thrown when getting unknown opcode.
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveformInvalidData, CSCErrorException)


//## *********************************************************************
//## class
//##      CSCErrorWaveformInvalidCaptureSize
//## Description
//##      This exception will be thrown when the pattern executed cycle 
//##   less than 64.
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveformInvalidCaptureSize, CSCErrorException)


//## *********************************************************************
//## class
//##      CSCErrorWaveformInvalidCaptureCycles
//## Description
//##      This exception will be thrown when software can not automaticlly
//##   adjusted to 64 boundary and user has to adjust the start/stop cycle.
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveformInvalidCaptureCycles, CSCErrorException)


//## *********************************************************************
//## class
//##      CSCErrorWaveformInvalidStartCycle
//## Description
//##      This exception will be thrown when software can not automaticlly
//##   adjusted to 64 boundary and user has to adjust the start/stop cycle.
//##   This message will give you suggestion for stop cycle.
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveformInvalidStartCycle, CSCErrorException)


//## *********************************************************************
//## class
//##      CSCErrorWaveformInvalidStopCycle
//## Description
//##      This exception will be thrown when software can not automaticlly
//##   adjusted to 64 boundary and user has to adjust the start/stop cycle.
//##   This message will give you suggestion for start cycle.
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveformInvalidStopCycle, CSCErrorException)


//## *********************************************************************
//## class
//##      CSCErrorWaveformInvalidStartStopCycles
//## Description
//##      This exception will be thrown when software can not automaticlly
//##   adjusted to 64 boundary and user has to adjust the start/stop cycle.
//##
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveformInvalidStartStopCycles, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveformInvalidLoopValue
//## Description
//##      This is rtom exception. It is thrown when Waveform tool passing invalid
//## loop value for specified vector address 
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveformInvalidLoopValue, CSCErrorException)

//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveformInvalidScanOffsetValue
//## Description
//##      This is rtom exception. It is thrown when Waveform tool passing invalid
//## offset value for specified vector address 
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveformInvalidScanOffsetValue, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrroWaveSchemeNonDeterministic
//## Description
//##      This is rtom exception. It is thrown when there are NonDeterministic vectors 
//## (MatchLoop,UserCondGoto,UserPause,APGLaunch etc.)which are inside the specified vector address range.
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrroWaveSchemeNonDeterministic, CSCErrorException)



//##Documentation
//## *********************************************************************
//## class 
//##      CSCErrorWaveformInvalidVectorAddress
//## Description
//##      This is rtom exception. It is thrown when Waveform tool passing invalid
//## start or stop vector address 
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorWaveformInvalidVectorAddress, CSCErrorException)


#endif
