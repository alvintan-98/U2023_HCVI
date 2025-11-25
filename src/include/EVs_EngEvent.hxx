#ifndef EV_HS_EVENT_HXX
#define EV_HS_EVENT_HXX

/*
    Module:  EV_HS_Event.hxx
    Author:  Ed McLaughlin
      Date:  July 1993
   Purpose:
             This class is used with the High Speed pattern simulator.
             It allows the user to specify a set of events that will 
             occure during a pattern simulation run.
             The pattern engine uses the IsAnEvent() to poll for an
             'asynronous' event.
*/

#include <PrimitiveArrays.hxx>
  
enum EVs_Event { Evs_HS_INTR, EVs_xxxx };

class EVs_HS_Event
{

    public:
                    EVs_HS_Event();
                   ~EVs_HS_Event();

    void            OnCycle  (int cycle, EVs_Event);
    boolean         IsEventAt(int cycle);
    EVs_Event       GetEvent ();
    void            MonitorNextEvent();
    void            MonitorEvent(int index);
    void            Reset();

    private:
 
    int             event_ix;
    IntArray        event;
    IntArray        cycle;
};
#endif
