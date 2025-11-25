#include "LockFd.h"
#include <mutex>
#include <sys/select.h>
#include "include/ipc.hxx"

using namespace std;

static recursive_mutex fdMutex[FD_SETSIZE];

extern void recordLockedFd(int fd);
extern void recordUnlockedFd(int fd);


LockFd::LockFd(IPC *ipc)
{
	if (ipc)
	{
		fd = ipc->sid();
		fdMutex[fd].lock();
        recordLockedFd(fd);
	}
	else
		fd = -1;
}

LockFd::LockFd(int fd) : fd(fd)
{
	if (fd >= 0)
    {
		fdMutex[fd].lock();
        recordLockedFd(fd);
    }
}


LockFd::~LockFd()
{
	if (fd >= 0)
    {
        recordUnlockedFd(fd);
		fdMutex[fd].unlock();
    }
}

