#include "StreamCallback.h"
#include <iostream>
#include <sstream>

using namespace std;
using namespace LTXC;


StreamCallback::StreamCallback(LTXC::Uxi::UxiManager& manager)
    : manager(manager)
{
}

void StreamCallback::Message(LTXC::Uxi::TimestampData&&, string&& MessageStr, int32_t MessageSerialNumber, bool ResponseNeeded, int32_t Module, Uxi::StreamType Source)
{
    string copy = MessageStr;
    for (auto it = copy.begin(); it != copy.end(); ++it)
    {
        if (*it == '\n')
            *it = ' ';
    }

    string source = "other";
    switch (Source)
    {
    case Uxi::StreamType::Stdin: source = "stdin"; break;
    case Uxi::StreamType::Stdout: source = "stdout"; break;
    case Uxi::StreamType::Stderr: source = "stderr"; break;
    case Uxi::StreamType::Bootup: source = "bootup"; break;
    case Uxi::StreamType::Summary: source = "summary"; break;
    case Uxi::StreamType::Wafermap: source = "wafermap"; break;
    case Uxi::StreamType::Characterization: source = "char"; break;
    case Uxi::StreamType::ExtValidation: source = "extvalidation"; break;
    case Uxi::StreamType::HardwareTool: source = "hardwaretool"; break;
    case Uxi::StreamType::Datalog: source = "datalog"; break;

    // uxi native releases come with a specific datalog stream attached
    case Uxi::StreamType::UserDatalog0:
    case Uxi::StreamType::UserDatalog1:
    case Uxi::StreamType::UserDatalog2:
    case Uxi::StreamType::UserDatalog3:
    case Uxi::StreamType::UserDatalog4:
    case Uxi::StreamType::UserDatalog5:
    case Uxi::StreamType::UserDatalog6:
    case Uxi::StreamType::UserDatalog7:
    case Uxi::StreamType::UserDatalog8:
    case Uxi::StreamType::UserDatalog9: source = "dlog0"; break;
    // note: all datalog streams come from uxi2evx with a generic datalog type
    case Uxi::StreamType::UserDatalog: source = "dlog"; break;
    default: break;
    }

    cout << "[" << source << " " << ResponseNeeded << "] " << copy << endl;

    ostringstream strm;
    strm << "[" << source << " " << ResponseNeeded << "] " << copy << endl;
    {
        std::lock_guard<std::mutex> lck(mtx);
        log += strm.str();
    }
    messageReceived(move(MessageStr));

    if (ResponseNeeded)
        manager.streamPublisher().Response("1\n", MessageSerialNumber, Module);
}

void StreamCallback::Response(LTXC::Uxi::TimestampData &&/* Timestamp*/ ,
                         std::string &&MessageStr , 
                         int32_t SequenceNumber , 
                         int32_t Module ) 
{
    ostringstream strm;
    strm << "[" << SequenceNumber << " " << Module << "] Response: " << MessageStr << endl;
    {
        std::lock_guard<std::mutex> lck(mtx);
        log += strm.str();
    }
    messageReceived(move(MessageStr));
}
