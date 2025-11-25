#include "FAdemoSendRecv.h"
#include <iostream>
#include <unistd.h>
#include <chrono>

FAdemoSendRecv::FAdemoSendRecv() : NoteSendRecv(), condVar(), lastMessage(), mtx()
{

}

FAdemoSendRecv::~FAdemoSendRecv() 
{

}

void FAdemoSendRecv::notify(int iHandle, bool bIsSend, const char* pszSMLMessage) 
{
    std::unique_lock<std::mutex> lock(mtx);
    lastMessage = pszSMLMessage;
    condVar.notify_one();
}

bool FAdemoSendRecv::waitFor(const std::vector<std::string>& messages, int timeout) 
{
    auto start = std::chrono::high_resolution_clock::now();
    std::unique_lock<std::mutex> lock(mtx);
    int remainingTime = timeout;
    bool isMessageFound = false;
    while (!isMessageFound && remainingTime > 0) {
        size_t searchStart = 0;
        isMessageFound = true;
        for (const auto& sub : messages) {
            size_t pos = lastMessage.find(sub, searchStart);
            if (pos == std::string::npos) {
                isMessageFound = false;
                lastMessage.insert(searchStart, "*");
                break;
            }
            searchStart = pos + sub.length();
        }
        remainingTime = timeout - (std::chrono::duration_cast<std::chrono::seconds>(std::chrono::high_resolution_clock::now() - start).count());
        condVar.wait_for(lock, std::chrono::seconds(remainingTime));
    }
    return (remainingTime > 0) && isMessageFound;
}