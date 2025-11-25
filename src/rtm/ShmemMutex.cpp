#include "ShmemMutex.h"
#include <sstream>
#include "shmem_struct.h"
#include "cosmlib/process/ProcessInfo.h"
#include <atomic>

static std::string GenMutexName()
{
    std::stringstream tcidStr;
    if (!tr_sp)
        throw std::runtime_error("null tr_sp");

    tcidStr << "unison." << LTXC::Cosmos::ProcessInfo::getUserName() << "." << tr_sp->tcid;
    return tcidStr.str();
}

static const char * MutexName()
{
    static std::string * instance = new std::string(GenMutexName());
    static const char * name = instance->c_str();
    return name;
}

namespace
{
    __thread bool MutexLocked = false;
    

}

namespace SharedMemory
{
    std::atomic<bool> & ProcessLocked()
    {
        static std::atomic<bool> * instance = new std::atomic<bool>(false);
        return *instance;
    }

    bipc::named_mutex & BoostMutex()
    {
        static bipc::named_mutex * instance = new bipc::named_mutex(bipc::open_or_create, MutexName());
        return *instance;
    }

    void UnsafelySetProcessLocked()
    {
        Locked() = true;
        ProcessLocked().store(true);
    }

    mutex & Mutex()
    {
        static mutex * instance = new mutex();
        return *instance;
    }

    void RemoveMutex()
    {
        // If we don't have a tr_sp pointer, we're probably exiting before things got started
        if(!tr_sp) return;
        bipc::named_mutex::remove(MutexName());
    }

    bool & Locked()
    {
        return MutexLocked;
    }

    void mutex::lock()
    {
        if (Locked())
            return;

        bool done = false;
        while (!done)
        {
            try
            {
                BoostMutex().lock();
                done = true;
            }
            catch (boost::interprocess::interprocess_exception& e)
            {
                // Keep trying if we got an EINTR (sem_wait was interrupted), otherwise rethrow
                if (e.get_native_error() != EINTR)
                    throw;
            }
        }
        post_lock();
    }

    bool mutex::try_lock()
    {
        if (Locked())
            return true;
        if (!BoostMutex().try_lock())
            return false;
        post_lock();
        return true;
    }

    void mutex::unlock()
    {
        if (!Locked())
            return;
        Locked() = false;
        ProcessLocked().store(false);
        BoostMutex().unlock();
    }

    void mutex::post_lock()
    {
        Locked() = true;
        ProcessLocked().store(true);
        EV_SharedMemory::MapAll();
    }


    lock::lock()
        : _lock(Mutex(), bipc::defer_lock)
    {
        if (Locked())
            return;
        _lock.lock();

    }
    lock::lock(try_to_lock_type)
        : _lock(Mutex(), bipc::defer_lock)
    {
        if (Locked())
            return;
        _lock.try_lock();
    }
    reverse_lock::reverse_lock()
        : _wasLocked(Locked())
    {
        if (!_wasLocked)
        {
            return;
        }

        Mutex().unlock();
    }
    reverse_lock::~reverse_lock()
    {
        if (_wasLocked)
        {
            Mutex().lock();
        }
    }
}
