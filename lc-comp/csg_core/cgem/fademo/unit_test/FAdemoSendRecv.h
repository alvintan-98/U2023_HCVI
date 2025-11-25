#include "NoteSendRecv.h"
#include <string>
#include <vector>
#include <mutex>
#include <condition_variable>

class FAdemoSendRecv : public NoteSendRecv
{
public:
    FAdemoSendRecv();
    ~FAdemoSendRecv();

    void notify(int iHandle, bool bIsSend, const char* pszSMLMessage) override;
    bool waitFor(const std::vector<std::string>& messages, int timeout);
private:
    mutable std::mutex mtx;
    std::condition_variable condVar;
    std::string lastMessage;
};