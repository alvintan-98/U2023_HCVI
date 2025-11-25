#ifndef HSIO_SEND_WAVEFORM_H
#define HSIO_SEND_WAVEFORM_H

// ***************************************************************************** 
// HSIO_SendWaveform.hxx
// ***************************************************************************** 

#include <string>
#include <map>
#include <HSIO_Waveform.hxx>

//
// This class holds the data from serdes send waveform definition
//

class HSIO_SendWaveform : public HSIO_Waveform {

public:
    HSIO_SendWaveform(const char * name,
		      const EV_Pgid & pins,
		      unsigned int symbolCount);
    virtual ~HSIO_SendWaveform();

    virtual void setWaveformDataPatId(int patId) { _waveformDataPatId = patId; }
    virtual int getWaveformDataPatId() const { return _waveformDataPatId; }
    virtual void setWaveformDataAddress(int addr) { _waveformDataAddr = addr; }
    virtual int getWaveformDataAddress() const { return _waveformDataAddr; }

    virtual void debugDump(FILE* fp = stderr, int indent = 0) const;

private:
    // no default constructor
    HSIO_SendWaveform();

    // no copies allowed
    HSIO_SendWaveform(const HSIO_SendWaveform &);
    HSIO_SendWaveform & operator=(const HSIO_SendWaveform &);

    // for send definition
    int _waveformDataPatId;
    int _waveformDataAddr;
};

#endif // HSIO_SEND_WAVEFORM_H
