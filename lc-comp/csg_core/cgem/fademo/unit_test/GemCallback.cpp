#include "GemCallback.h"

unsigned GemCallback::GetNumberMessages()
{
    std::lock_guard<std::mutex> lock(mtx);
    return receivedMessages.size();
}

std::string GemCallback::GetLastMessage()
{
    std::lock_guard<std::mutex> lock(mtx);
    return receivedMessages.back();
}

void GemCallback::clear()
{
    receivedMessages.clear();
}

bool GemCallback::waitFor(const std::string& expectedMessage, int timeout)
{
    auto start = std::chrono::high_resolution_clock::now();
    std::unique_lock<std::mutex> lock(mtx);
    int remainingTime = timeout;
    bool isMessageFound = false;
    while (remainingTime > 0) {
        // verify if received messages contains expected content in a particular order.
        for (const std::string &receivedMessage : receivedMessages ) {
            // look for exepcted message
            if (receivedMessage.find(expectedMessage, 0) != std::string::npos) {
                isMessageFound = true;
                break;
            }
        }
        if (isMessageFound) {
            break;
        }

        remainingTime = timeout - (std::chrono::duration_cast<std::chrono::seconds>(std::chrono::high_resolution_clock::now() - start).count());
        condVar.wait_for(lock, std::chrono::seconds(remainingTime));
    }
    return (remainingTime > 0) && isMessageFound;
}

void GemCallback::GemTerminalMessage(LTXC::Uxi::TimestampData &&/* Timestamp*/ , std::string && Message , uint32_t /* MessageID*/)
{
    std::lock_guard<std::mutex> lock(mtx);
    receivedMessages.push_back(Message);
    condVar.notify_all();
}
