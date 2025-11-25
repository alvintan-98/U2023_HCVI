#include "StreamCallback.h"
#include <iostream>
#include <sstream>

using namespace std;
using namespace LTXC;


StreamCallback::StreamCallback()
    : manager(nullptr)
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

    case Uxi::StreamType::UserDatalog0: source = "dlog0"; break;
    case Uxi::StreamType::UserDatalog1: source = "dlog1"; break;
    case Uxi::StreamType::UserDatalog2: source = "dlog2"; break;
    case Uxi::StreamType::UserDatalog3: source = "dlog3"; break;
    case Uxi::StreamType::UserDatalog4: source = "dlog4"; break;
    case Uxi::StreamType::UserDatalog5: source = "dlog5"; break;
    case Uxi::StreamType::UserDatalog6: source = "dlog6"; break; 
    case Uxi::StreamType::UserDatalog7: source = "dlog7"; break;
    case Uxi::StreamType::UserDatalog8: source = "dlog8"; break;
    case Uxi::StreamType::UserDatalog9: source = "dlog9"; break;
    case Uxi::StreamType::UserDatalog: source = "dlog"; break;
    default: break;
    }

    // cout << "Module (" << Module << ") [" << source << " " << ResponseNeeded << "] " << copy << endl;

    ostringstream strm;
    strm << "Module (" << Module << ") [" << source << " " << ResponseNeeded << "] " << copy << endl;
    {
        std::lock_guard<std::mutex> lck(mtx);
        log += strm.str();
    }
    messageReceived(move(MessageStr));

    if (ResponseNeeded && manager != nullptr)
    {
        // std::cout << "*************************************************************************************************" << endl;
        // std::cout << __FUNCTION__ << " Module " << Module << " serial " << MessageSerialNumber << " str " << MessageStr << endl;
        manager->streamPublisher().Response("1\n", MessageSerialNumber, Module);
    }
}
