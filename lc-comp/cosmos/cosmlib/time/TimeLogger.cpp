/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "TimeLogger.h" // Assure can build standalone
#include "cosmlib/numeric/EngValue.h"
#include <sstream>
#include <iostream>

using namespace LTXC;
using Cosmos::TimeLogger;

//-----------------------------------------------------------------------------
TimeLogger::TimeLogger(const Cosmos::PooledString &name, unsigned id):
    _name(name), _id(id), _startTag(CpuTickTime::readCpuClockCount())
{
}

TimeLogger::~TimeLogger() 
{
    Manager &mgr(Manager::get());
    if (mgr.isEnabled()) {
        CpuTickTime::RawTickVal tagTime(CpuTickTime::readCpuClockCount());
        tagTime -= _startTag;
        double dtime(tagTime);
        dtime /= CpuTickTime::getTickRate();
        mgr.doAccum(_name, _id, dtime);
    }
}

bool TimeLogger::isEnabled()
{
    return Manager::get().isEnabled();
}

void TimeLogger::enable(bool doClear)
{
    Manager::get().setState(true, doClear);
}

void TimeLogger::disable()
{
    Manager::get().setState(false, false);
}

void TimeLogger::dumpActivity(std::ostream &ost)
{
    Manager::get().dumpActivity(ost);
}

//----------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
TimeLogger::Manager::Manager()
{
}

TimeLogger::Manager::~Manager()
{
}

TimeLogger::Manager &TimeLogger::Manager::get()
{
    static Manager *self(new Manager); // Compiler assures one time thread safe activation.
    return *self;
}

void TimeLogger::Manager::setState(bool act, bool clr)
{
    Mutex::Lock lock(_mu);
    if (act && clr && !_isActive) 
        for(auto &x : _logTable) { // Clear table content data without removing elements.
            x.second._time  = 0;
            x.second._count = 0;
            for(auto &y : x.second._idCounts)
                y.second = 0;
        }

    _isActive = act;
}

void TimeLogger::Manager::doAccum(const Cosmos::PooledString &name, unsigned id, double time)
{
    static LogData nullData;
    Mutex::Lock lock(_mu);
    auto itr(_logTable.emplace(name, nullData).first);
    itr->second._time += time;
    itr->second._count++;
    if (id != 0) {
        auto dtr(itr->second._idCounts.emplace(id, 0).first);
        dtr->second++;        
    }
}

void TimeLogger::Manager::dumpActivity(std::ostream &ost) 
{
    std::stringstream activeElems, nullElems;
    int pcnt(0), numNull(0);
    Mutex::Lock lock(_mu);
    for(auto const &x : _logTable)
        if (x.second._count != 0) {
            activeElems<<(((pcnt++ % 10) != 0)?", ":"\n  ")<<x.first<<"="<<x.second._count<<":"<<SecondsValue(x.second._time);
            if (x.second._idCounts.size() > 1) {
                const char *sep=" (";
                for(const auto &y : x.second._idCounts) 
                    if (y.second != 0) {
                        activeElems<<sep<<std::hex<<y.first<<std::dec<<"="<<y.second;
                        sep=",";
                    }
                if (sep[0] == ',') 
                    activeElems<<")";                    
            }
        }
        else
            nullElems<<(((numNull++ % 20) != 0)?",":"\n  ")<<x.first;

    std::cout<<" TimeLogger:"<<(_isActive?" isActive":" notActive")
             <<" tableSize="<<_logTable.size()
             <<" nullElems="<<numNull
             <<activeElems.str()
             <<nullElems.str()
             <<std::endl;
}
