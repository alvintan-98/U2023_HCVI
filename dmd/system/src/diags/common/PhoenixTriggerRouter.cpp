//
// PhoenixTriggerRouter.cpp
// 
// April 26,2011
// Kurt R. Bunce
// 
// We define a class that resembles the Dib Trigger Router for the Phoenix
// system.  It emulates the bus backplane for a single board so that
// existing diagnostics will run.
// 
#include "PhoenixTriggerRouter.h"
#include "PhxUtils.h"

void PhoenixTriggerRouter::display(const char *heading)
{
#if 0
    std::string str;

    m_fold->getS("Display", str);
    std::cout << heading << "\n" << str;
#endif
}
void PhoenixTriggerRouter::LoopInstTrigger (unsigned int slot)
{
    if (m_dont)
        return;

    m_root = LTXC::Cosmos::CapArea::rootArea("");
    m_fold = m_root->getArea("TesterBus.Event.Folder");

    LTXC::Cosmos::CapArea::Pointer 
        tmsg[8],
        activity = m_root->getArea("TesterBus.Event.Intent");
    char text[50];

    sprintf(text, "TestReflect%d",slot);
    m_fold->cacheS("Create", text) ;
    display("Create");

    sprintf(text, "Slot%d", slot);
    activity->cacheS("HWContext.Resource", text) ;
    m_fold->cacheS("HWContext.Resource", text) ;
    display("HWContext.Resources");

    for (int j = 0; j < 8; ++j)
    {
        sprintf(text, "Trigger%d", j);
        m_fold->cacheS("Select",text);
        tmsg[j] = m_fold->getArea("AddMessage");
        activity->cacheS("Name","HwDirect");
        sprintf(text, "HwEv%d", j);
        activity->setS("Value",text);
        tmsg[j]->setArea("Generation",activity);
        activity->cacheS("Name","HwDirect");
        activity->setS("Value",text);
        tmsg[j]->setArea("Action",activity);
    }
    display ("Add Triggers");

    m_fold->invoke("Allocate");
    display ("Allocate");

    m_fold->invoke("Register");
    display ("Register");
}
void PhoenixTriggerRouter::ReleaseLoop (void)
{
    if (m_dont)
        return;
    display ("Before Release: ");
    m_fold->invoke("Release");
    display ("After Release");
}
PhoenixTriggerRouter::PhoenixTriggerRouter(void)
{
    m_dont = !PhxUtils::isPhoenixSystem();
}
PhoenixTriggerRouter::~PhoenixTriggerRouter(void)
{
}
