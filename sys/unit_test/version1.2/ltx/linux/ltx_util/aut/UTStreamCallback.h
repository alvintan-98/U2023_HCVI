#pragma once
#include "uxi/Uxi.h"
#include <atomic>

class UTStreamCallback : public LTXC::Uxi::StreamCallbackServant
{
public:
    virtual void Message(LTXC::Uxi::TimestampData&& /* Timestamp */,
                         std::string&&              /* MessageStr */,
                         int32_t                    /* MessageSerialNumber */,
                         bool                       /* ResponseNeeded */,
                         int32_t                    /* Module */,
                         LTXC::Uxi::StreamType      /* Source */) override;

    virtual void Response(LTXC::Uxi::TimestampData &&/* Timestamp*/ ,
                         std::string &&/* MessageStr*/ , 
                         int32_t /* SequenceNumber*/ , 
                         int32_t /* Module*/ ) override
    {
    };

    std::mutex mtx;
    static std::atomic<bool> startHardwareReader;
};
