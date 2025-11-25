#include "CSCInstrumentTypes.h"
#include <string>

namespace csc {

const char* getInstrumentName(teInstrumentType type)
{
	const char* name;
	switch (type) {
	  case keInstrumentType_DPS16:      name = "DPS16"; break;
	  case keInstrumentType_DPin96:     name = "DPIN96"; break;
	  case keInstrumentType_THMB:       name = "THMB"; break;
	  case keInstrumentType_BPM:        name = "BPM"; break;
	  case keInstrumentType_VIS16:      name = "VIS16"; break;
	  case keInstrumentType_DIBU:       name = "DIBU"; break;
	  case keInstrumentType_MULTI_WAVE: name = "MULTI_WAVE"; break;	
	  case keInstrumentType_HDVI:       name = "HDVI"; break;
      default:
		name = ""; break;
	}
	return name;
}

} // namespace csc

