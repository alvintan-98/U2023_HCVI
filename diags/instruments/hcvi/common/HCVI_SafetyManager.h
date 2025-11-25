#pragma once
#include <memory>
#include <mutex>

class SafetyManager
{
public:
    /**
     * @brief Get the singleton instance of SafetyManager
     * @return Reference to the singleton instance
     */
    static SafetyManager& getInstance() {
        std::lock_guard<std::mutex> lock(instanceMutex);
        if (!instance) {
            instance = std::unique_ptr<SafetyManager>(new SafetyManager());
        }
        return *instance;
    }

    /**
     * @brief Check if the singleton instance exists
     * @return true if instance exists, false if it has been destroyed
     */
    static bool instanceExists() {
        std::lock_guard<std::mutex> lock(instanceMutex);
        return instance != nullptr;
    }

    /**
     * @brief Destroy the singleton instance (called by cleanup task)
     * This ensures the next test run starts with a fresh instance
     */
    static void cleanup() {
        std::lock_guard<std::mutex> lock(instanceMutex);
        instance.reset();  // Destroys the instance completely
    }

    /**
     * @brief Get the current state of the safety flag
     * @return true if high power operations are safe, false if they should be disabled
     */
    bool getSafetyFlag() const { return safetyFlag; }
    
    /**
     * @brief Set the safety flag state
     * @param value true to enable high power operations, false to disable them
     */
    void setSafetyFlag(bool value) { safetyFlag = value; }

    // Static convenience methods for easy access
    static bool getSafetyFlagStatic() {
        return getInstance().getSafetyFlag();
    }
    
    static void setSafetyFlagStatic(bool value) {
        getInstance().setSafetyFlag(value);
    }

private:
    /// Private constructor - starts safe by default
    SafetyManager() : safetyFlag(true) {}
    
    /// Safety flag for this test run
    bool safetyFlag;

    // Static members for singleton pattern
    static std::unique_ptr<SafetyManager> instance;
    static std::mutex instanceMutex;

    // Prevent copying
    SafetyManager(const SafetyManager&) = delete;
    SafetyManager& operator=(const SafetyManager&) = delete;
};