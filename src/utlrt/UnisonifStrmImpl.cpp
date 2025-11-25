#include "UnisonifStrmImpl.h"
#include "rtm.hxx"
#include "mtplib/enVaccessLib_Client.hxx"

using namespace std;
using namespace LTXC;

namespace {
    EV_IO_TYPE convertToEVType(Uii::IOType type)
    {
        switch (type) {
            case Uii::IOType::DataViewer: return EV_IO_TYPE_DATAVIEWER;
            case Uii::IOType::File      : return EV_IO_TYPE_FILE;
            case Uii::IOType::Socket    : return EV_IO_TYPE_SOCKET;
        }
        return EV_IO_TYPE_SOCKET;
    }
}

void UnisonifIoStreamImpl::addClient(string &&clientName, LTXC::Uii::IOType ioType)
{
    EAL_addClient((char*)clientName.c_str(), convertToEVType(ioType));
}


void UnisonifIoStreamImpl::delClient(string &&clientName, LTXC::Uii::IOType ioType)
{
    EAL_delClient((char*)(clientName.c_str()), convertToEVType(ioType));
}
