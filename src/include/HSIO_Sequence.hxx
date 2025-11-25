#ifndef HSIO_SEQUENCE_H
#define HSIO_SEQUENCE_H

// ***************************************************************************** 
// HSIO_Sequence.hxx
// ***************************************************************************** 

#include <string>
#include <map>
#include <Pgid.hxx>
#include <Multi_Boolean.hxx>
//
// This class holds the data from serdes sequence definition
//

class HSIO_Sequence {

public:
    enum HSIO_SequenceType {
	HSIO_SendSequence,
	HSIO_CaptureSequence
    };

    HSIO_Sequence(HSIO_SequenceType seqType,
		  const char * name,
		  const EV_Pgid & pins,
		  int symbolLength,
		  ev_RTLS_serdes_disparity disparity);
    virtual ~HSIO_Sequence();

    HSIO_SequenceType getSequenceType () const { return _seqType; }
    const std::string & getName() const { return _name; }
    const EV_Pgid & getPins() const { return _pins; }
    int getSymbolLength() const { return _symbolLength; }
    const EV_Pgid & getLoadedPins() const { return _loadedPins; }
    void addLoadedPins(const EV_Pgid &pins) { _loadedPins += pins; }
    ev_RTLS_serdes_disparity getDisparity() const { return _disparity; }
    bool isSubRateOK(int sub_rate);
    int getSubRate () const { return _subRate; }

    void setSeqMemPatId(int patId) { _seqMemPatId = patId; }
    int getSeqMemPatId() { return _seqMemPatId; }
    void setSeqMemAddr(int addr) { _seqMemAddr = addr; }
    int getSeqMemAddr() { return _seqMemAddr; }
    virtual int getSeqMemSize() const = 0;

    void setPatMemPatId(int patId) { _patMemPatId = patId; }
    int getPatMemPatId() { return _patMemPatId; }
    void setPatMemAddr(int addr) { _patMemAddr = addr; }
    int getPatMemAddr() { return _patMemAddr; }
    void setPatMemSize(int size) { _patMemSize = size; }
    int getPatMemSize() { return _patMemSize; }

    virtual bool loadWaveform(const char *wavName, 
			      const char *match_word,
			      bool track, 
			      bool acquire, 
			      bool out_of_band,	
			      bool sync,
			      bool jitter,
			      int repeat_count, 
			      int sub_rate) = 0;
    virtual bool endDefinition() = 0;
    virtual bool start(bool triggered) = 0;
    // wait for capture to be done. It is not implemented for SendSequence
    virtual bool wait(const char *wavName,
		      tr_float_t timeout,
                      ev_multi_int32 &fail_status) = 0;
    virtual int getCaptureWaveformPatMemAddr(const char *wavName) = 0;
    virtual void debugDump(FILE* fpi = stderr, int indent = 0) const = 0;

    void setSeqDefCompleted(bool comp) { _seqDefCompleted = comp; }
    bool getSeqDefCompleted() { return _seqDefCompleted; }

private:
    // no default constructor
    HSIO_Sequence();

    // no copies allowed
    HSIO_Sequence(const HSIO_Sequence &);
    HSIO_Sequence & operator=(const HSIO_Sequence &);

    // for sequence definition
    HSIO_SequenceType _seqType;
    std::string _name;
    EV_Pgid _pins;
    int _symbolLength; // for example: 10
    ev_RTLS_serdes_disparity _disparity;
    int _subRate; // 0 is illegal; 1 or larger is legal

    int _seqMemPatId;
    int _seqMemAddr;

    int _patMemPatId;
    int _patMemAddr;
    int _patMemSize;

    EV_Pgid _loadedPins;

    bool _seqDefCompleted;
};

//
// This class implements a manager for HSIO_Sequences.
//

class HSIO_SequenceMgr {
public:
    ~HSIO_SequenceMgr();

    // returns singleton instance
    static HSIO_SequenceMgr * getInstance(); 


    // remove all sequences in the map.
    bool  removeAllSequences();


    void setSeqBeingDefined(HSIO_Sequence *seq) { _seqBeingDefined = seq; }
    const HSIO_Sequence *getSeqBeingDefined() { return _seqBeingDefined; }

    int getNumSequences() const { return _sequences.size(); }

    const HSIO_Sequence *getSequence( const int index ) const;
   
    const HSIO_Sequence *findSeqWithPgidAndSeqAddr(const EV_Pgid & pgid, int32 seq_addr);
private:
    // singleton
    HSIO_SequenceMgr();

    // no copies allowed
    HSIO_SequenceMgr(const HSIO_SequenceMgr &);
    HSIO_SequenceMgr & operator=(const HSIO_SequenceMgr &);

    typedef std::map<std::string, HSIO_Sequence*> HSIO_SequenceMap;
    HSIO_SequenceMap _sequences;

    // we have seen the "define" statement for this sequence, but not "end" statement for it
    HSIO_Sequence *_seqBeingDefined;

    static HSIO_SequenceMgr * _instance;
};

#endif // HSIO_SEQUENCE_H
