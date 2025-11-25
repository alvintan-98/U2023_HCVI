//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#include <stdio.h>
#include <sys/types.h>
#include <string>

class VncServer
{
public:
	VncServer();
	~VncServer();

private:
    bool startVnc(int display);
    void killPid(pid_t pid);

    pid_t vncPid;
    std::string displayStr;
    FILE *vncPipe;
};

