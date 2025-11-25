#pragma once

#include <memory>
#include <mutex>

template <typename T>
class Singleton {
public:
    template <typename... Args>
     static T& init(Args&&... args) {
        std::call_once(initFlag, [&]() {
            instance.reset(new T(std::forward<Args>(args)...));
        });
        return *instance;
    }

    // Access without arguments (after init)
    static T& getInstance() {
        if (!instance) {
            throw std::runtime_error("Singleton not initialized. Call init(...) first.");
        }
        return *instance;
    }

    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

private:
    Singleton() = default;
    ~Singleton() = default;

    static std::unique_ptr<T> instance;
    static std::once_flag initFlag;
};

// Static member definitions
template <typename T>
std::unique_ptr<T> Singleton<T>::instance;

template <typename T>
std::once_flag Singleton<T>::initFlag;
