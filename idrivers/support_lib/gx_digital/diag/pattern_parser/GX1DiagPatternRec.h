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

	  typedef std::map<std::string,unsigned int> LabelMap;
	  typedef std::pair<std::string,unsigned int> LabelMapPair;

	  class GX1DiagPatternRec : public Cosmos::ArrayOfInt {
	  public:
	    GX1DiagPatternRec(const std::string&, const std::string&, int loadAddr, bool kapType = false);
	    ~GX1DiagPatternRec() {};
	    const LabelMap &getLabels() const { return _labels; }
	    bool setLabel(const std::string&, int);
	    unsigned int getTimeSet(void) const { return _timeSet; }
	    unsigned int getPattSelect(void) const { return _pattSelect; }
	    void setSegment(const std::string segments) { _segments = segments; }
	    const Cosmos::BitMask &getSegment(void) const { return _segments; }
	    const int getLoadAddr(void) const { return _loadAddr; }
	    const bool isKap (void) const { return _kapType; }

	  private:
	    LabelMap _labels; // Table of labels
	    unsigned int _timeSet;
	    unsigned int _pattSelect;
	    Cosmos::BitMask _segments;
	    int _loadAddr;
	    bool _kapType;
			  
	  private: // Disallow copies of any kind.
	    GX1DiagPatternRec(const GX1DiagPatternRec&);
	    GX1DiagPatternRec &operator=(const GX1DiagPatternRec&);
	  };
	  typedef std::map<std::string, GX1DiagPatternRec*> PatternMap;
	  typedef std::pair<std::string, GX1DiagPatternRec*> PatternPair;
	  typedef std::vector<GX1DiagPatternRec*> PatternVec;

	  class GX1DiagPaletteChan : public Cosmos::ArrayOfInt {

	  public:
	    static const int datDef[];
	    static const int ioDef[];
	    static const int expDef[];
	    static const int mskDef[];
	    GX1DiagPaletteChan();
	    ~GX1DiagPaletteChan() {};
	    void printPalette(void) const;

	  private: // Disallow copies of any kind.
	    GX1DiagPaletteChan(const GX1DiagPaletteChan&);
	    GX1DiagPaletteChan &operator=(const GX1DiagPaletteChan&);
	  };

	  class GX1DiagPatternPalette {
	    GX1DiagPaletteChan _palette[64]; // Format palettes per channel

	  public:
	    GX1DiagPatternPalette() {};
	    ~GX1DiagPatternPalette() {};
	    void setValue(int chan, int index, int value) { _palette[chan][index] = value; }
	    void printBlock(void);
	    const GX1DiagPaletteChan &getPalette(int chan) const { return _palette[chan]; }
	    void setSegment(const std::string segments) { _segments = segments; }
	    const Cosmos::BitMask &getSegment(void) const { return _segments; }

	  private:
	    Cosmos::BitMask _segments;

	  private: // Disallow copies of any kind.
	    GX1DiagPatternPalette(const GX1DiagPatternPalette&);
	    GX1DiagPatternPalette &operator=(const GX1DiagPatternPalette&);
	  };
	  typedef std::vector<GX1DiagPatternPalette*> PaletteVec;
	}
}
