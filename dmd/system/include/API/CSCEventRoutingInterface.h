#ifndef __CSCEVENTROUTINGINTERFACE_H__
#define __CSCEVENTROUTINGINTERFACE_H__

#include <string>
#ifndef STANDALONE
#endif
#include "CSCEventRouteInterface.h"

/**
   The Event Routing interface class defines the interfaces allowing the user to setup event routes.
*/
class CSCEventRoutingInterface {
public:
    virtual ~CSCEventRoutingInterface() {}

    /**
    Creates an event route with given name. Newly created route is enabled by default. 
    Routes can be REGISTERED or UNREGISTERED. Events traveling over REGISTERED routes are clocked and synchronized. 
    Events over UNREGISTERED routes are not clocked and therefore asynchronous.
    Routing type can be set to allow local in-board routing (ALLOW_LOCAL flag) or disallow it. If local routing
    is not enabled, even if source and destination of the event are on the same board, the event will
    get out into backplane and come back. Local routes do not consume event lines between board and backplane,
    but if the destination is changed to another board, the delay of the event will change. Not allowing local routing
    consumes event lines between board and backplane, but guarantees the same delay whether source and destination
    are in the same board or not. Note that setting ALLOW_LOCAL flag does not guarantee that route will be established
    locally inside the board because some instruments do not support local routing.
    \par Synopsis cscTester->EventRouting()->createRoute(const std::string& routeName, const CSC::DMD::CSCRouteType routeType, const CSC::DMD::CSCRoutingType routingType)
    \param [in] routeName Route name
    \param [in] routeType Route type. Can be REGISTERED or UNREGISTERED
    \param [in] routingType Routing type. Can be ALLOW_LOCAL or DISALLOW_LOCAL
    \return CSCEventRouteInterface* - Object to access the route
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute->addDestination("sig01", TMU_STOP);
    cscTester->EventRouting()->apply();
    \endcode
    */
    virtual CSCEventRouteInterface* createRoute(const std::string& routeName, 
        const CSC::DMD::CSCRouteType routeType, const CSC::DMD::CSCRoutingType routingType) = 0;

    /**
    Clears all event routes.
    \par Synopsis cscTester->EventRouting()->clearRoutes()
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
    virtual void clearRoutes() = 0;

    /**
    Returns event route names.
    \par Synopsis cscTester->EventRouting()->getRouteNames(std::vector<std::string>& nameList)
    \param [out] nameList List of route names
    \return void
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute->addDestination("sig01", TMU_STOP);
    vector<string> listRouteNames;
    cscTester->EventRouting()->getRouteNames(listRouteNames)
    \endcode
    */
    virtual void getRouteNames(std::vector<std::string>& nameList) = 0;

    /**
    Applies defined event routes. 
    \par Synopsis cscTester->EventRouting()->apply()
    \return void
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute->addDestination("sig01", TMU_STOP);
    cscTester->EventRouting()->apply();
    */
    virtual void apply() = 0;

    /**
    Prints event routing information on the screen.
    \par Synopsis cscTester->EventRouting()->print()
    \return void
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    pRoute->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute->addDestination("sig01", TMU_STOP);
    cscTester->EventRouting()->apply();
    cscTester->EventRouting()->print();
    \endcode
    */
    virtual void print() = 0;

    /**
    Returns an event route by its name. 
    \par Synopsis cscTester->EventRouting()->Route(const std::string& routeName)
    \param [in] routeName Route name
    \return CSCEventRouteInterface* - Object to access the route
    \par Example 
    \code
    cscTester->EventRouting()->clearRoutes();
    cscTester->EventRouting()->createRoute("route0", REGISTERED, DISALLOW_LOCAL);
    CSCEventRouteInterface* pRoute = cscTester->EventRouting()->Route("route0");
    pRoute->setSource("sig00", EVTTYPE_COMP_HI);
    pRoute->addDestination("sig01", TMU_STOP);
    cscTester->EventRouting()->apply();
    \endcode
    */
    virtual CSCEventRouteInterface* Route(const std::string& routeName) = 0;
};

#endif
