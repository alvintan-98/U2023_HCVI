#ifndef HSIO_CAPTURE_WAVEFORM_H
#define HSIO_CAPTURE_WAVEFORM_H

// ***************************************************************************** 
// HSIO_CaptureWaveform.hxx
// ***************************************************************************** 

#include <string>
#include <map>
#include <HSIO_Waveform.hxx>

//
// This class holds the data from serdes capture waveform definition
//

class HSIO_CaptureWaveform : public HSIO_Waveform{

public:
    HSIO_CaptureWaveform(const char * name,
		      const EV_Pgid & pins,
		      unsigned int symbolCount);
    virtual ~HSIO_CaptureWaveform();

    virtual void debugDump(FILE* fp = stderr, int indent = 0) const;

private:
    // no default constructor
    HSIO_CaptureWaveform();

    // no copies allowed
    HSIO_CaptureWaveform(const HSIO_CaptureWaveform &);
    HSIO_CaptureWaveform & operator=(const HSIO_CaptureWaveform &);

    // for capture definition
};

#endif // HSIO_CAPTURE_WAVEFORM_H
