#ifndef HW_BUS_SEMAPHORE_H
#define HW_BUS_SEMAPHORE_H
//////////////////////////////////////////////////////////////////////
//             Copyright 2006, LTX Corporation, Westwood, MA
//
// Author: Mark Deome
// HWBusSemaphore.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <stdlib.h>

class HWBusReleaseSemaphore;				// forward reference

// ***************************************************************************** 
// Any additional static variables to this class should be added to the file:
// /vobs/testscape/Source/Test/StandAlone.cpp

#define EV_HWBUS_SEM_OFFSET	13
#define EV_ENABLE_HWBUS_SEM	0		// disabled as part of TPA removal project 

class HWBusSemaphore {
    public:
 	HWBusSemaphore(int level = 1) : Stat(0)
	{
#if EV_ENABLE_HWBUS_SEM
            if (Active(level)) {                        // test the level
                if (NestLevel <= 0) {                   // if not recursive
                    if (pthread_mutex_trylock(MT) == EBUSY) {
			pthread_mutex_lock(MT);
                    }
                    Stat = 2;                           // active and I locked it
                }
                else
                    Stat = 1;                           // active but recursive
                NestLevel++;
            }
#endif
	}
					// conditionally get semaphore based off equation that
					// resolves to bool
 	HWBusSemaphore(bool condition, int level = 1) : Stat(0)
	{
#if EV_ENABLE_HWBUS_SEM
            if (Active(level) && condition) {           // test the level
                if (NestLevel <= 0) {                   // if not recursive
                    if (pthread_mutex_trylock(MT) == EBUSY) {
			pthread_mutex_lock(MT);
                    }
                    Stat = 2;                           // active and I locked it
                }
                else
                    Stat = 1;                           // active but recursive
                NestLevel++;
            }
#endif
	}
	~HWBusSemaphore()
	{
#if EV_ENABLE_HWBUS_SEM
            if (Stat > 0) {                             // is semaphore enabled?
                if (Stat > 1) {                         // did I lock it?
                    pthread_mutex_unlock(MT);
                    NestLevel = 0;
                }
                else
                    NestLevel--;
            }
#endif
	}
	static bool Active(int level = 1)
	{
#if EV_ENABLE_HWBUS_SEM
            if (Enable >= level) {
                if (MT == NULL)
                    return Init(level);                 // first time, go initialize it
                return true;
            }
#endif
            return false;
	}
						// static access
	static void LockSem()
	{
#if EV_ENABLE_HWBUS_SEM
            if (Active() && (NestLevel <= 0)) {
                if (pthread_mutex_trylock(MT) == EBUSY) {
		    pthread_mutex_lock(MT);
                }
		NestLevel = 1;
                StaticLocked = true;
            }
#endif
	}
	static void UnlockSem()
	{
#if EV_ENABLE_HWBUS_SEM
            if (StaticLocked) {
                pthread_mutex_unlock(MT);
                NestLevel = 0; 
                StaticLocked = false;
            }
#endif
	}
	static int GetCounter()
	{
	    return Counter;
	}
	static void Reset();
	static void SetTCID(int tcid)
	{
	    if ((Tcid < 0) && (tcid >= 0))
	    	Tcid = (tcid << 8) + EV_HWBUS_SEM_OFFSET;
	}
	friend class HWBusReleaseSemaphore;
    private:
	char Stat;
	static pthread_mutex_t *MT;
	static int Counter;
	static int Enable;
	static int NestLevel;
	static bool StaticLocked;
	static int Tcid;

	static int ReleaseSem()
	{
#if EV_ENABLE_HWBUS_SEM
	    if (NestLevel > 0) {
		int ret = NestLevel;
		NestLevel = 0;
		pthread_mutex_unlock(MT);
		return ret;
	    }
#endif
	    return 0;
	}
	static void RestoreSem(int nest_level)
	{
#if EV_ENABLE_HWBUS_SEM
	    if (nest_level > 0) {
                if (pthread_mutex_trylock(MT) == EBUSY) {
                    pthread_mutex_lock(MT);
		}
		NestLevel = nest_level;
            }
#endif
	}
	HWBusSemaphore(const HWBusSemaphore &);
	HWBusSemaphore &operator = (const HWBusSemaphore &);
};

// ***************************************************************************** 

class HWBusReleaseSemaphore {
    public:
	HWBusReleaseSemaphore() : NestLevel(HWBusSemaphore::ReleaseSem())
	{
	}
	~HWBusReleaseSemaphore()
	{
	    HWBusSemaphore::RestoreSem(NestLevel);
	}
    private:
	int NestLevel;
	HWBusReleaseSemaphore(const HWBusReleaseSemaphore &);
	HWBusReleaseSemaphore &operator = (const HWBusReleaseSemaphore &);
};

// ***************************************************************************** 

#endif			/* #ifndef HW_BUS_SEMAPHORE_H */
