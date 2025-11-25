////////////////////////////////////////////////////////////////////////////////////
//     Copyright (C) Cohu 2025. All rights reserved.
////////////////////////////////////////////////////////////////////////////////////
#pragma once
#include <functional>
// Header file for interfaces into the Ghost server

namespace stgcore {
class GhostCallbacks
{
public:
    static GhostCallbacks& instance()
    {
        static GhostCallbacks _instance;
        return _instance;
    }
    // Register a callback to be called when execution completes and the program is ready
    void registerEndExecutionCallback(std::function<void()> callback);
    // Register a callback to be called when a breakpoint is hit
    void registerOnBreakpointCallback(std::function<void()> callback);
    // Register a callback to be called when a reset finished
    void registerOnResetCallback(std::function<void()> callback);

    // These execute functions are called by the Ghost server
    void executeOnResetCallbacks();
    void executeOnBreakpointCallbacks();
    void executeEndExecutionCallbacks();

private:
    GhostCallbacks() = default;
    ~GhostCallbacks() = default;

    std::vector<std::function<void()>> endExecutionCallbacks;
    std::vector<std::function<void()>> onBreakpointCallbacks;
    std::vector<std::function<void()>> onResetCallbacks;

};
} // namespace stgcore

////////////////////////////////////////////////////////////////////////////////////