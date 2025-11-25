#ifndef __CSCEVENTROUTEINTERFACE_H__
#define __CSCEVENTROUTEINTERFACE_H__

#include <string>
#ifndef STANDALONE
#endif
#include "CSCEventSource.h"

/**
   The Event Route interface class defines the interfaces allowing the user to setup event routes.
*/
class CSCEventRouteInterface {
public:
    virtual ~CSCEventRouteInterface() {}

    /**
    Sets source for the route. Use this function if source contains logical operations.
    \par Synopsis cscTester->EventRouting()->Route()->setSource()
    \param [in] src Event route source
    \return void
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    CSCEventSource src("sig00", EVTTYPE_COMP_HI);
    src |= CSCEventSource("sig02", EVTTYPE_COMP_HI);
    pRoute->setSource(src);
    pRoute->addDestination("sig01", TMU_STOP);
    cscTester->EventRouting()->apply();
    \endcode
    */
    virtual void setSource(const CSCEventSource& src) = 0;

    /**
    Sets event route source for all sites. Use this function if source is one connection.
    \par Synopsis cscTester->EventRouting()->Route()->setSource()
    \param [in] signalName Event source signal name
    \param [in] eventType Event type
    \return void
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute->addDestination("sig01", TMU_STOP);
    cscTester->EventRouting()->apply();
    \endcode
    */
    virtual void setSource(const std::string& signalName, const CSC::DMD::CSCEventType eventType) = 0;

    /**
    Sets event route source for a specific site. Use this function if source is one connection.
    \par Synopsis cscTester->EventRouting()->Route()->setSourceBySite()
    \param [in] siteNum Site number
    \param [in] signalName Event source signal name
    \param [in] eventType Event type
    \return void
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSourceBySite(0, "sig00", EVTTYPE_COMP_HI);
    pRoute->addDestination("sig01", TMU_STOP);
    cscTester->EventRouting()->apply();
    \endcode
    */
    virtual void setSourceBySite(const unsigned long siteNum, const std::string& signalName, 
        const CSC::DMD::CSCEventType eventType) = 0;

    /**
    Adds event route destination for all sites.
    \par Synopsis cscTester->EventRouting()->Route()->addDestination()
    \param [in] signalName Event destination signal name
    \param [in] eventType Event type
    \return void
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute->addDestination("sig01", TMU_STOP);
    cscTester->EventRouting()->apply();
    \endcode
    */
    virtual void addDestination(const std::string& signalName, const CSC::DMD::CSCEventType eventType) = 0;

    /**
    Adds event route destination for a specific site.
    \par Synopsis cscTester->EventRouting()->Route()->addDestinationBySite()
    \param [in] siteNum Site number
    \param [in] signalName Event destination signal name
    \param [in] eventType Event type
    \return void
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute->addDestinationBySite(0, "sig01", TMU_STOP);
    cscTester->EventRouting()->apply();
    \endcode
    */
    virtual void addDestinationBySite(const unsigned long siteNum, const std::string& signalName, 
        const CSC::DMD::CSCEventType eventType) = 0;

    /**
    Enables the route.
    \par Synopsis cscTester->EventRouting()->Route()->enable()
    \return void
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute0 = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute0->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute0->addDestinationBySite(0, "sig01", TMU_STOP);
    CSCEventRouteInterface* pRoute1 = cscTester->EventRouting()->createRoute("route1", REGISTERED, DISALLOW_LOCAL);
    pRoute1->setSource("sig02", EVTTYPE_COMP_HI);
    pRoute1->addDestinationBySite(0, "sig03", TMU_STOP);
    pRoute1->disable();
    cscTester->EventRouting()->apply();
    pRoute1->enable();
    cscTester->EventRouting()->apply();
    \endcode
    */
    virtual void enable() = 0;

    /**
    Disables the route.
    \par Synopsis cscTester->EventRouting()->Route()->enable()
    \return void
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute0 = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute0->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute0->addDestinationBySite(0, "sig01", TMU_STOP);
    CSCEventRouteInterface* pRoute1 = cscTester->EventRouting()->createRoute("route1", REGISTERED, DISALLOW_LOCAL);
    pRoute1->setSource("sig02", EVTTYPE_COMP_HI);
    pRoute1->addDestinationBySite(0, "sig03", TMU_STOP);
    pRoute1->disable();
    cscTester->EventRouting()->apply();
    pRoute1->enable();
    cscTester->EventRouting()->apply();
    \endcode
    */
    virtual void disable() = 0;

    /**
    Returns event route status. 
    \par Synopsis cscTester->EventRouting()->Route()->getStatus()
    \return CSCEventStatus - Status of the event
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute->addDestinationBySite(0, "sig01", TMU_STOP);
    pRoute->disable();
    if (pRoute->getStatus() == EVTSTAT_ENABLE)
    {
        cout << "Event route route0 is enabled!" << endl;
    }
    else
    {
        cout << "Event route route0 is disabled!" << endl;
    }
    pRoute1->enable();
    if (pRoute->getStatus() == EVTSTAT_ENABLE)
    {
        cout << "Event route route0 is enabled!" << endl;
    }
    else
    {
        cout << "Event route route0 is disabled!" << endl;
    }
    \endcode
    */
    virtual CSC::DMD::CSCEventStatus getStatus() = 0;

};

#endif
