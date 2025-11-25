//
// HsioLevelInteraction.hxx
// Kurt R. Bunce
// July 12, 2010
// 
// Code to verify combinatins of different values for Vih and Vswing
// in the Hsio Levels System
// 
#ifndef DCV_HSIO_LEVEL_INTERACT_HXX
#define DCV_HSIO_LEVEL_INTERACT_HXX

#include "HsioLevels.hxx"

class HsioLevelInteraction : public HsioLevelUtility
{
protected:
    virtual void setup();
    virtual DcvStatus Test();
public:
    HsioLevelInteraction (dcvTaskSetup &set);
    virtual ~HsioLevelInteraction ();
};

#endif // DCV_HSIO_LEVEL_INTERACT_HXX
