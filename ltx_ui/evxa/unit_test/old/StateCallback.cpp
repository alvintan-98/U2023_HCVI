#include "StateCallback.h"
#include <iostream>

using namespace std;
using namespace LTXC;


void StateCallback::clear()
{
    programLoading          = false;
    programLoaded           = false;
    programUnloaded         = false;
    programSaving           = false;
    programSaved            = false;
    programReady            = false;
    programRunning          = false;
    programLoadContinuing   = false;
    programSaveContinuing   = false;
    streamChanged           = false;
}


// Although an operation may have occured, due to multi-threading there may be
// a delay before we get the state notification. So we can't just directly
// check the state to see if something as occured. Instead we need to wait
// until the state notification is received.

void StateCallback::waitFor(bool (StateCallback::*predicate)())
{
    std::unique_lock<std::mutex> lock(mtx);

    while (!(this->*predicate)())
        condVar.wait(lock);
}


bool StateCallback::isProgramLoading()
{
    return programLoading;
}


bool StateCallback::isProgramLoaded()
{
    return programLoaded;
}


bool StateCallback::isProgramUnloaded()
{
    return programUnloaded;
}


bool StateCallback::isProgramSaving()
{
    return programSaving;
}


bool StateCallback::isProgramSaved()
{
    return programSaved;
}


bool StateCallback::isProgramReady()
{
    return programReady;
}


bool StateCallback::isProgramRunning()
{
    return programRunning;
}


bool StateCallback::isProgramLoadContinuing()
{
    return programLoadContinuing;
}


bool StateCallback::isStreamChanged()
{
    return streamChanged;
}

bool StateCallback::isProgramSaveContinuing()
{
    return programSaveContinuing;
}


void StateCallback::ProgramLoading(string &&message)
{
    cout << "ProgramLoading: " << message << endl;

    std::unique_lock<std::mutex> lck(mtx);
    programLoading = true;
    condVar.notify_one();
}


void StateCallback::ProgramLoaded(string &&message)
{
    cout << "ProgramLoaded: " << message << endl;

    std::unique_lock<std::mutex> lck(mtx);
    programLoaded = true;
    condVar.notify_one();
}


void StateCallback::ProgramUnloaded()
{
    cout << "ProgramUnloaded" << endl;

    std::unique_lock<std::mutex> lck(mtx);
    programUnloaded = true;
    condVar.notify_one();
}


void StateCallback::ProgramSaving()
{
    cout << "ProgramSaving" << endl;

    std::unique_lock<std::mutex> lck(mtx);
    programSaving = true;
    condVar.notify_one();
}


void StateCallback::ProgramSaved(string &&message)
{
    cout << "ProgramSaved: " << message << endl;

    std::unique_lock<std::mutex> lck(mtx);
    programSaved = true;
    condVar.notify_one();
}


void StateCallback::ProgramReady()
{
    std::unique_lock<std::mutex> lck(mtx);
    programReady = true;
    condVar.notify_one();
}


void StateCallback::ProgramRunning()
{
    std::unique_lock<std::mutex> lck(mtx);
    programRunning = true;
    condVar.notify_one();
}


void StateCallback::ProgramLoadContinuing(string &&message)
{
    std::unique_lock<std::mutex> lck(mtx);
    programLoadContinuing = true;
    condVar.notify_one();
}


void StateCallback::ProgramSaveContinuing(string &&message)
{
    std::unique_lock<std::mutex> lck(mtx);
    programSaveContinuing = true;
    condVar.notify_one();
}

void StateCallback::StreamChanged()
{
    std::unique_lock<std::mutex> lck(mtx);
    streamChanged = true;
    condVar.notify_one();
}

