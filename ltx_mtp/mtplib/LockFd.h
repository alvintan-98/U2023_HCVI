
class IPC;

class LockFd
{
public:
    LockFd(IPC *ipc);
    LockFd(int fd);
    ~LockFd();

private:
	int fd;
};

