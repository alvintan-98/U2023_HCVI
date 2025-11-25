//
// HsioLevelsCal.hxx
// Kurt R. Bunce
// January 28, 2010
// 
// We need a little bit of stuff in the Calibrain Directory.  Most Levels code
// is in hsoiCommon because it is shared between the Checker, Verifier and
// Calibrator.
// 
// This is the code that needs to know about the cal structures.
// 
#ifndef   HSIO_LEVEL_CAL_HXX
#define   HSIO_LEVEL_CAL_HXX

#include "HsioLevels.hxx"

class HsioTrueLevelCalSaver : public HsioLevelCalSaver
{
public:
    virtual void save(EV_Pgid pin, HsioBoardCalData::levelBase &adj);
    virtual void get (EV_Pgid pin, HsioBoardCalData::levelBase &adj);
    virtual ~HsioTrueLevelCalSaver(void) {};
};

#endif // HSIO_LEVEL_CAL_HXX
