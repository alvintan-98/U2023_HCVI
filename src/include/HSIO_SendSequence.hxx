#ifndef HSIO_SEND_SEQUENCE_H
#define HSIO_SEND_SEQUENCE_H

// ***************************************************************************** 
// HSIO_SendSequence.hxx
// ***************************************************************************** 

#include <HSIO_Sequence.hxx>
#include "string"
#include "map"
#include "HSIO_Waveform.hxx"

class HSIO_SendSeqEntry {
public:
    HSIO_WaveformList _sendWaveforms;
    bool _outOfBand;
    bool _jitter;
    bool _useSubRate;
    unsigned int _symbolCount;
    int _repeatCount;
    int _patMemOffset;
    HSIO_SendSeqEntry(bool outOfBand, 
		      bool jitter, 
		      bool useSubRate, 
		      unsigned int symbolCount,
		      int repeatCount):
	_outOfBand(outOfBand),
	_jitter(jitter),
	_useSubRate(useSubRate),
	_symbolCount(symbolCount),
	_repeatCount(repeatCount){}
private:
    // no default constructor
    HSIO_SendSeqEntry();

    // no copies allowed
    HSIO_SendSeqEntry(const HSIO_SendSeqEntry &);
    HSIO_SendSeqEntry & operator=(const HSIO_SendSeqEntry &);
};

//
// This class holds the data from serdes sequence definition
//

typedef std::vector< HSIO_SendSeqEntry *>  HSIO_SendSeqEntryList;

class HSIO_SendSequence : public HSIO_Sequence {

public:
    HSIO_SendSequence(const char * name,
		      const EV_Pgid & pins,
		      int symbolLength,
		      ev_RTLS_serdes_disparity disparity);
    virtual ~HSIO_SendSequence();
    virtual bool loadWaveform(const char *wavName, 
			      const char *match_word,
			      bool track, 
			      bool acquire, 
			      bool out_of_band,	
			      bool sync,
			      bool jitter,
			      int repeat_count, 
			      int sub_rate);
    virtual bool endDefinition();
    virtual bool start(bool triggered);
    virtual bool wait(const char *wavName,
		      tr_float_t timeout,
                      ev_multi_int32 &fail_status);
    virtual int getCaptureWaveformPatMemAddr(const char *wavName);
    virtual void debugDump(FILE* fp = stderr, int indent = 0) const;
    virtual int getSeqMemSize() const { return _sendSeqEntries.size(); }

private:
    // no default constructor
    HSIO_SendSequence();

    // no copies allowed
    HSIO_SendSequence(const HSIO_SendSequence &);
    HSIO_SendSequence & operator=(const HSIO_SendSequence &);

    // for sequence definition
    HSIO_SendSeqEntryList _sendSeqEntries;
};

#endif // HSIO_SEND_SEQUENCE_H
