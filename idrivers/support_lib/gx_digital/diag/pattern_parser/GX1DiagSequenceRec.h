#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include <vector>
#include <string>

//#include "cosmos/cosmlib/bitmask/BitMask.h"

namespace LTXC {
	namespace GX1DiagPatPsr {

	  class GX1DiagSequenceSeg {
	  public:
	    typedef enum {Prev, On, Off} initType;

	  private:
	    std::string _startAddr;
	    std::string _endAddr;
	    initType _dc;
	    initType _hc;
	    initType _ignf;
	    unsigned int _rpt;
	    unsigned int _startVec;
	    unsigned int _endVec;

	  public:
	  GX1DiagSequenceSeg() : _dc(Off), _hc(Prev), _ignf(Off), _rpt(1), _startVec(0), _endVec(0) {};
	    ~GX1DiagSequenceSeg() {};
	    initType convInit(const char*);
	    void setStartAddr(const char *addr) { _startAddr = addr; }
	    void setEndAddr(const char *addr) { _endAddr = addr; }
	    void setDC(const char *type) { _dc = convInit(type); }
	    void setHC(const char *type) { _hc = convInit(type); }
	    void setIgnf(const char *type) { _ignf = convInit(type); }
	    void setRpt(unsigned int val) { _rpt = val; }
	    void printSegment(void) const;
	    const unsigned int xlateSeg(void) const;
	    const std::string &getStartAddr() const { return _startAddr; }
	    const std::string &getEndAddr() const { return _endAddr; }
	    void setStartVec(unsigned int vec) { _startVec = vec; }
	    void setEndVec(unsigned int vec) { _endVec = vec; }
	    unsigned int getStartVec(void) const { return _startVec; }
	    unsigned int getEndVec(void) const { return _endVec; }
	  private: // Disallow copies of any kind.
	    GX1DiagSequenceSeg(const GX1DiagSequenceSeg&);
	    GX1DiagSequenceSeg &operator=(const GX1DiagSequenceSeg&);
	  };

	  typedef std::vector<GX1DiagSequenceSeg*> SegVec;

	  class GX1DiagSequenceRec {
	    SegVec _segList;
	    int _loadAddr;
	    unsigned int _trigCount;
	    unsigned int _ignfCount;
	    unsigned int _stopCount;
	    bool _stopFail;

	  public:
	    GX1DiagSequenceRec() : _loadAddr(-1), _trigCount(0), _ignfCount(0), _stopCount(0), _stopFail(false) {};
	    ~GX1DiagSequenceRec();
	    typedef enum {NoType, Parallel, Scan} SeqType;
	    void setStopFail() { _stopFail = true; }
	    void setLoadAddr(unsigned int val) { _loadAddr = val; }
	    int getLoadAddr(void) { return _loadAddr; }
	    void setTrigCount(unsigned int val) { _trigCount = val; }
	    void setIgnfCount(unsigned int val) { _ignfCount = val; }
	    void setStopCount(unsigned int val) { _stopCount = val; }
	    void printSequence(void) const;
	    void addSeg(GX1DiagSequenceSeg *seg) { _segList.push_back(seg); }
	    int numSegs(void) const { return _segList.size(); }
	    const SegVec &getSegList(void) const { return _segList; }

	  private: // Disallow copies of any kind.
	    GX1DiagSequenceRec(const GX1DiagSequenceRec&);
	    GX1DiagSequenceRec &operator=(const GX1DiagSequenceRec&);
	  };

	  typedef std::vector<GX1DiagSequenceRec*> SeqVec;

	  class GX1DiagSequenceBlk {
	    SeqVec _main;
	    SeqVec _scan;
	    const std::string _name;
	    int _memAddr;
	    int _length;

	  public:
	    GX1DiagSequenceBlk(const std::string name) : _name(name), _memAddr(0), _length(0) {};
	    ~GX1DiagSequenceBlk();
	    void addRec(GX1DiagSequenceRec::SeqType, GX1DiagSequenceRec*);
	    void printBlock(void) const;
	    int numMainSeq(void) const { return _main.size(); }
	    const SeqVec &getMainVec(void) const { return _main; }
	    void setMemAddr(int loadAddr, int length) { _memAddr = loadAddr; _length = length; }
	    int getMemAddr(void) const { return _memAddr; }
	    int getLength(void) const { return _length; }
	    const std::string &getName(void) const { return _name; }

	  private: // Disallow copies of any kind.
	    GX1DiagSequenceBlk(const GX1DiagSequenceBlk&);
	    GX1DiagSequenceBlk &operator=(const GX1DiagSequenceBlk&);
	  };

	}
}
