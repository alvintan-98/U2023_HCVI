//
// PhoenixTriggerRouter.h
// 
// April 26,2011
// Kurt R. Bunce
// 
// We define a class Trigger Router for the Phoenix
// system.  It emulates the bus backplane for a single board so that
// existing diagnostics will run.
// 

#if !defined ( __H_PHOENIX_TRIGGER_ROUTER__ )
#define __H_PHOENIX_TRIGGER_ROUTER__ 

#include "cosmos/cap/area/CapArea.h"

class PhoenixTriggerRouter
{
    LTXC::Cosmos::CapArea::Pointer   
        m_root, // = LTXC::Cosmos::CapArea::rootArea(""),
        m_fold; // = root->getArea("TesterBus.Event.Folder");
    bool m_dont;
    void display (const char *heading);
public:
    void LoopInstTrigger (unsigned int slot);
    void ReleaseLoop (void);
    PhoenixTriggerRouter (void);
    virtual ~PhoenixTriggerRouter (void);
};

#endif // __H_PHOENIX_TRIGGER_ROUTER__ 
