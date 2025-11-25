#ifndef HSIO_WAVEFORM_H
#define HSIO_WAVEFORM_H

// ***************************************************************************** 
// HSIO_Waveform.hxx
// ***************************************************************************** 

#include <string>
#include <map>
#include <Pgid.hxx>

//
// This class holds the data from serdes waveform definition
//

class HSIO_Waveform {

public:
    HSIO_Waveform(const char * name,
		  const EV_Pgid & pins,
		  unsigned int symbolCount);
    virtual ~HSIO_Waveform();

    const char * getName() const { return _name.c_str(); }
    const EV_Pgid & getPins() const { return _pins; }
    const unsigned int getSymbolCount() const { return _symbolCount; }

    virtual void setWaveformDataPatId(int) {}
    virtual int getWaveformDataPatId() const { return -1; }
    virtual void setWaveformDataAddress(int) {}
    virtual int getWaveformDataAddress() const { return -1; }

    virtual void debugDump(FILE* fp = stderr, int indent = 0)  const = 0;
private:
    // no default constructor
    HSIO_Waveform();

    // no copies allowed
    HSIO_Waveform(const HSIO_Waveform &);
    HSIO_Waveform & operator=(const HSIO_Waveform &);

    // for  definition
    EV_Pgid _pins;
    std::string _name;
    unsigned int _symbolCount;
};

typedef std::vector< HSIO_Waveform *>  HSIO_WaveformList;

//
// This class implements a manager for HSIO_Waveforms.
//

class HSIO_WaveformMgr {
public:
    ~HSIO_WaveformMgr();

    // returns singleton instance
    static HSIO_WaveformMgr * getInstance(); 

    // find the HSIO_Waveform with this name, if any
    HSIO_Waveform * findWaveform(const char * name) const;


    // remove all waveforms
    bool  removeAllWaveforms();


private:
    // singleton
    HSIO_WaveformMgr();

    // no copies allowed
    HSIO_WaveformMgr(const HSIO_WaveformMgr &);
    HSIO_WaveformMgr & operator=(const HSIO_WaveformMgr &);

    typedef std::map<std::string, HSIO_Waveform*> HSIO_WaveformMap;
    HSIO_WaveformMap _waveforms;

    static HSIO_WaveformMgr * _instance;
};

#endif // HSIO_WAVEFORM_H
