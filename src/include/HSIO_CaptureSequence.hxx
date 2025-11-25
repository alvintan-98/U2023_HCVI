#ifndef HSIO_CAPTURE_SEQUENCE_H
#define HSIO_CAPTURE_SEQUENCE_H

// ***************************************************************************** 
// HSIO_CaptureSequence.hxx
// ***************************************************************************** 

#include <HSIO_Sequence.hxx>
#include "string"
#include "map"
#include "HSIO_Waveform.hxx"

class HSIO_CaptureSeqEntry {
public:
    HSIO_WaveformList _captureWaveforms;
    bool _track;
    bool _sync;
    bool _acquire;
    bool _useSubRate;
    int _matchWordIndex; // 0..3
    unsigned int _symbolCount;
    int _repeatCount;
    int _patMemOffset;
    HSIO_CaptureSeqEntry(bool track, 
			 bool sync, 
			 bool acquire, 
			 bool useSubRate, 
			 int matchWordIndex, 
			 unsigned int symbolCount,
			 int repeatCount):
	_track(track),
	_sync(sync),
	_acquire(acquire),
	_useSubRate(useSubRate),
	_matchWordIndex(matchWordIndex),
	_symbolCount(symbolCount),
	_repeatCount(repeatCount){}
private:
    // no default constructor
    HSIO_CaptureSeqEntry();

    // no copies allowed
    HSIO_CaptureSeqEntry(const HSIO_CaptureSeqEntry &);
    HSIO_CaptureSeqEntry & operator=(const HSIO_CaptureSeqEntry &);
};

//
// This class holds the data from serdes sequence definition
//

typedef std::vector< HSIO_CaptureSeqEntry *>  HSIO_CaptureSeqEntryList;

class HSIO_CaptureSequence : public HSIO_Sequence {

public:
    HSIO_CaptureSequence(const char * name,
			 const EV_Pgid & pins,
			 int symbolLength,
			 ev_RTLS_serdes_disparity disparity);
    virtual ~HSIO_CaptureSequence();
    int addMatchWord(const char *);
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
    // wait for capture to be done.
    virtual bool wait(const char *wavName,
		      tr_float_t timeout,
                      ev_multi_int32 &fail_status);
    virtual int getCaptureWaveformPatMemAddr(const char *wavName);
    virtual void debugDump(FILE* fp = stderr, int indent = 0) const;
    virtual int getSeqMemSize() const { return _captureSeqEntries.size(); }

private:
    // no default constructor
    HSIO_CaptureSequence();

    // no copies allowed
    HSIO_CaptureSequence(const HSIO_CaptureSequence &);
    HSIO_CaptureSequence & operator=(const HSIO_CaptureSequence &);

    // for sequence definition
    int _numMatchWords;
    // converted from user string with character 0, 1, x/X, string is up to 40 charactor long
    unsigned int _matchWordsLower[4];
    unsigned int _matchWordsUpper[4];	
    unsigned int _matchWordMasksLower[4];
    unsigned int _matchWordMasksUpper[4];
    HSIO_CaptureSeqEntryList _captureSeqEntries;
};

#endif // HSIO_CAPTURE_SEQUENCE_H
