#pragma once
#include <BIFGroup.h>
// Bif group support API


// True if we are running in a user BIF thread that needs
// to protect driver/multisite bifs/etc.
extern __thread bool ProtectThreadAPI;

// Simple safe context to set/clear the ProtectThreadAPI variable
// in case of exceptions.
class ProtectThreadAPIContext
{
public:
    ProtectThreadAPIContext()
    {
        ProtectThreadAPI = true;
    }
    ~ProtectThreadAPIContext()
    {
        ProtectThreadAPI = false;
    }
};

void ProduceProtectThreadError();

// Functor to execute for MtStack
// Needed to be declared for MtStack.cpp's timingMeasurements code.

// Predeclare
namespace UTL { class ArrayOfBasicVar; }
class UTL_MT_StackS;

struct ExecuteTaskThread
{
    ExecuteTaskThread(
        BIFGroup * instance, 
        taskPtr task, 
        std::vector<std::pair<bool,UTL::ArrayOfBasicVar*> > & sites) 
    : _instance(instance),_task(task),_sites(sites) {}

    void operator()(UTL_MT_StackS &);

    BIFGroup * _instance;
    taskPtr _task;
    std::vector<std::pair<bool,UTL::ArrayOfBasicVar*> > & _sites;
};
