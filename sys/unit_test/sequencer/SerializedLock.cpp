#include "SerializedLock.h"
#include <iostream>
#include <stdexcept>
#include <unistd.h>
#include <sys/file.h>


using namespace std;


SerializedLock::SerializedLock(bool enable)
{
    fd = -1;

    if (enable)
    {
        cerr << "ut_sequencer: waiting for serialization lock" << endl;

        fd = open("/vobs/sys/unit_test/sequencer/serialization.lock", O_RDONLY|O_CLOEXEC);
        if (fd == -1)
            throw runtime_error("Cannot open serialization lock file");

        if (flock(fd, LOCK_EX) == -1)
            throw runtime_error("Cannot lock serialization file");

        cerr << "ut_sequencer: serialization lock acquired" << endl;
    }
}


SerializedLock::~SerializedLock()
{
	if (fd != -1)
        close(fd);
}

