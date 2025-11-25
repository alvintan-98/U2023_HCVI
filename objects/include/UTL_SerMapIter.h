#ifndef UTL_SERMAPITER_H
#define UTL_SERMAPITER_H

#include <UTL_SerMap.h>
#include <utl_SerMap.h>
#include <UTL_SerMapStruct.h>
#include "include/user/UnisonVars.h"
////////////////////////////////////////////////////////////////////////////////

//forward declaration 
namespace UTL { 
    class UTL_INSTANCE;
}

class utl_SerMapIter
{
public:
    utl_SerMapIter(const char *name);
    utl_SerMapIter(const utl_SerMap &ot, bool rev = false);
    utl_SerMapIter(const utl_SerMapIter &ot);
    ~utl_SerMapIter() {};
    utl_SerMapIter &operator ++ ()   { Next(); return *this; }
    utl_SerMapIter &operator ++ (int){ Next(); return *this; }
    utl_SerMapIter &operator -- ()   { Prev(); return *this; }
    utl_SerMapIter &operator -- (int){ Prev(); return *this; }
    utl_SerMapIter &operator = (const utl_SerMapIter &ot);
    int operator*() const { return (reverseMode == true) ? *rloopIter : *loopIter; }

    void Begin();
    void RBegin();
    bool End() const;
    UTL::FloatM GetExpressionFloatMValue (const char *exprName);
    UTL::UnsignedM GetExpressionUnsignedMValue (const char *exprName);
    UTL::IntM GetExpressionIntMValue (const char *exprName);                                         
    void RestoreContext();
    void SetSerMapIter(UTL::SerMapIter *it);
private:
    friend class UTL::UTL_INSTANCE;
    utl_SerMap serMap;
    UTL_SerMap *serMapObj;
    LoopSet::iterator loopIter;
    LoopSet::reverse_iterator  rloopIter;
    bool reverseMode;
    int currentLoopValue;
    UTL::Sites savedActiveSites;
    void Next();
    void Prev();
    bool ActivateIterDataForCurrentLoop();
    UTL_SerMap *GetSerMapObject();
        
};

#endif
