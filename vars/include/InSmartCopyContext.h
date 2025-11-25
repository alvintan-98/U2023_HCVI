#pragma once

// SPR147029 Smart Copies should not cause errors from assignment, even if the data is size 0
class InSmartCopyContext
{
public:
    InSmartCopyContext() : previousContext(inSmartCopy)
    {
        inSmartCopy = true;
    }

    ~InSmartCopyContext()
    {
        inSmartCopy = previousContext;
    }

    static bool InSmartCopy()
    {
        return inSmartCopy;
    }
private:
    bool previousContext;
    static __thread bool inSmartCopy;
};

