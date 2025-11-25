#ifndef	_DSPERROR_H_
#define	_DSPERROR_H_

#include <string>
#include <iostream>

// A macro that determines whether or not the error code returned from a dsp
// function indicates success or not...
#define DSP_SUCCESS(error)	( \
    DspError::getSeverity(error) < DspError::Fatal \
)

class DspError
{
  public:
    // A type definition for an error code...
    typedef unsigned ErrorType;

    // An enumeration defining the various error severities returned from a dsp
    // function call...
    enum ErrorSeverity {
	Success = 0,
	Warn,
	Fatal,
	Crash,
	GraphErr,
	ParamErr
    };

    // An enumeration defining the various message ids that can be return as
    // part of the error code from a dsp function call...
    enum MsgId {
	NullMessage = 0,
	WaveformNull = 193
    };

    // Return just the error severity from an error code...
    static ErrorSeverity getSeverity(ErrorType errorCode);
	
    // Create an error code from a severity and message id...
    static ErrorType makeErrorCode(
	ErrorSeverity severity, MsgId msgId = NullMessage
    );

};

#endif // _DSPERROR_H_

