#ifndef CSCUT_INSTRUMENTMANAGER_H
#define CSCUT_INSTRUMENTMANAGER_H

#include "DPIN128LPGChnsLst.h"

class CSCUT_InstrumentManager
{
public:
    CSCUT_InstrumentManager();
	~CSCUT_InstrumentManager();

	bool execute();
private:

    CSCDPIN128LPGChnLst lpgchnLst;

};



#endif
