#pragma once

#include <memory>

class ShmSemaphore
{
public:
    ShmSemaphore();
private:
    class ShmSemaphoreImpl;
    std::shared_ptr<ShmSemaphoreImpl> ptr;
};