#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include <map>
#include <vector>
#include "cosmos/cosmlib/array/ArrayDefinitions.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"

namespace LTXC {
	namespace GX1DiagPatPsr {
	  typedef enum {MrkrDrive = 0, MrkrStrb = 1, MrkrEna = 2} TimingMarker;

	  class GX1DiagTimingRec : public Cosmos::ArrayOfInt { // Values based on LTSA depth
	  public:
	    GX1DiagTimingRec();
	    ~GX1DiagTimingRec() {};
	    static int parseEngString(const std::string&);
	    static int parseEngString(const char*);
	    void printMarkers(void) const;

	  private: // Disallow copies of any kind.
	    GX1DiagTimingRec(const GX1DiagTimingRec&);
	    GX1DiagTimingRec &operator=(const GX1DiagTimingRec&);
	  };

	  class GX1DiagChanRec {
	    GX1DiagTimingRec _markers[3]; // One each for drive, strobe, enable markers
	  public:
	    GX1DiagChanRec() {};
	    void setValue(int ltsa, int, int, int);
	    void printChan(void) const;
	    const Cosmos::ArrayOfInt &getMarkerArray(TimingMarker mrkr) const { return _markers[mrkr]; }

	  private: // Disallow copies of any kind.
	    GX1DiagChanRec(const GX1DiagChanRec&);
	    GX1DiagChanRec &operator=(const GX1DiagChanRec&);
	  };

	  class GX1DiagTimingBlk {
	    GX1DiagChanRec _channels[64]; // One for each channel in a segment
	    GX1DiagTimingRec _period; // Period, one for each timeset
	    Cosmos::BitMask _segments;

	  public:
	    GX1DiagTimingBlk();
	    void setValue(int, int, int, int, int, int);
	    void setSegment(const std::string segMask);
	    const Cosmos::BitMask &getSegment(void) const { return _segments; }
	    void printBlock(void) const;
	    const Cosmos::ArrayOfInt &getMarkerArray(int, TimingMarker) const;
	    const Cosmos::ArrayOfInt &getPeriodArray(void) const { return _period; }

	  private: // Disallow copies of any kind.
	    GX1DiagTimingBlk(const GX1DiagTimingBlk&);
	    GX1DiagTimingBlk &operator=(const GX1DiagTimingBlk&);
	  };
	  typedef std::vector<GX1DiagTimingBlk *> TimingVec;
	}
}
