#ifndef EV_ENGINE_TASKS_HXX
#define EV_ENGINE_TASKS_HXX

/*
    Module:  EngineTasks.hxx
    Author:  Ed McLaughlin
*/

#ifndef TIPATTERN_HXX
#include <TIPattern.hxx>
#endif

class HighSpeedSS;

class base_task
{
  public:

    base_task():hss(NULL), users_pins(EV_NullPgid){};
    virtual ~base_task(){};

    /*  Each simulation task module can have these 6 methods defined.  */

    /*  Called once at start of pseq simulation run  */

    virtual void TaskInit (HighSpeedSS* h){ hss = h; };

    /*  Called before the first vector of pattern.  */

    virtual void NextPattern (EV_PatternType, EV_PWTBase*){};

    /*  Called at each new pattern vector.  */

    virtual void NextVector (){};

    /*  Called at each cycle of a pattern vector.  */

    virtual void NextCycle (){};

    /*  Called once at end of pseq simulation run  */

    virtual void TaskDone (){};

    virtual void DebugDump(FILE* = stderr,int = 0){};
 
    protected:

    HighSpeedSS*         hss;  // Provides access to high speed subsystem.
    EV_Pgid              users_pins; // Users pins of interest.
};
#endif
