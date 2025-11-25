#ifndef EVM_CHANMAPPATTERN_H
#define EVM_CHANMAPPATTERN_H
// This file was created to keep the Pattern library includes out of syntax wrapper
// The functions are implemented in EVm_ChanMap.cpp
// Also, these functions work with patterns that are not current and may even not 
// finished loading. Use caution and check for proper deallocation of Pgids

class EV_Pgid;
class ChannelMap;
class Pattern;
class PinList;

// Convert pin number as used in the pattern file to Pgid
// System-dependent function, implemented in EVm_ChanMapImp.cpp
EV_Pgid MSDPinValueToPgid(unsigned int value, bool replicateAllPecs = false);

// Create a temporary pgid for arbitrary channel map from a pattern
EV_Pgid MSDChanMapPgid(const ChannelMap* chmap, bool replicateAllPecs = false);

// Create a temporary pgid for channel maps listed in .pattern directive in pattern file
EV_Pgid MSDPatternLabelPgid(const Pattern* p, bool replicateAllPecs = false);



#endif // EVM_CHANMAPPATTERN_H
