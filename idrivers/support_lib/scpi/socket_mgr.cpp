/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
////////////////////////////////////////////////////////////////////////////////////////////////
// SCPI_SOCKET
////////////////////////////////////////////////////////////////////////////////////////////////
#include "SCPI.h" // First include to assure compiles standalone
#include "ks_socket.h"
#include "M9336A_socket.h"
#include "std_socket.h"

#include <instrument_generic/generic/Instrument.h>
#include <testerbus/manager/InstrumentTable.h>
#include <cosmlib/exception/Exceptions.h>

#include <cstdarg>
#include <boost/regex.hpp>
#include <tuple>
#include <string>

using namespace std;
using namespace LTXC;

////////////////////////////////////////////////////////////////////////////////
// Management of SCPI sockets and debug
namespace SCPI {

class SCPI_SOCKET_INFO
{
public:
    std::string name;        // Instrument name;
    int slotNo = 0;     // Slot the PXI instrument is installed
    std::string host = "";   // IP or host name of PXI instrument/box
    int portNo = 0;     // Port which SCPI server of PXI instrument/box is listening
    SCPI_SOCKET* scpiSocket = NULL;
};

///////////////////////////////////////////////////////////////////////////////
//
class PXI_INFO
{
private:
    PXI_INFO();
    virtual ~PXI_INFO();

public:
    map<int, SCPI_SOCKET_INFO> instrumentInfo;
    map<tuple<string, int>, SCPI_SOCKET*> socketByAuthority;
    map<string, vector<int>> slotByInstrument;

    static PXI_INFO* getInstance();
};

///////////////////////////////////////////////////////////////////////////////
//
PXI_INFO::PXI_INFO()
{
    Core::TesterBus::InstrumentTable &itbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    for (int slotNo = 128; slotNo < 144; ++slotNo)
    {
        const Core::Instrument* instrument(itbl.getInstrument(slotNo));
        if (instrument)
        {
            std::string name = instrument->getInstrInfo().getId().getName();
            boost::regex ex("(SCPI)://([^/ :]+):(\\d*)/(SLOT)?(\\d+).*", boost::regex::perl | boost::regex::icase);
            boost::cmatch what;

            SCPI_SOCKET_INFO pxiInstrumenInfo;
            instrumentInfo[slotNo].name = name;
            if (regex_match(instrument->getInstrInfo().getId().comment().c_str(), what, ex))
            {
                instrumentInfo[slotNo].host = std::string(what[2].first, what[2].second);
                instrumentInfo[slotNo].portNo = stoi(std::string(what[3].first, what[3].second));
                instrumentInfo[slotNo].slotNo = stoi(std::string(what[5].first, what[5].second));
            }
            else
            {
                instrumentInfo[slotNo].slotNo = slotNo - 128;
            }

            slotByInstrument[name].push_back(slotNo);
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
PXI_INFO::~PXI_INFO()
{
    for (auto it = socketByAuthority.begin(); it != socketByAuthority.end(); ++it)
    {
        delete it->second;
    }
}

///////////////////////////////////////////////////////////////////////////////
//
PXI_INFO* PXI_INFO::getInstance()
{
    static PXI_INFO instance;
    return &instance;
}

///////////////////////////////////////////////////////////////////////////////
//
SCPI_SOCKET* GetSocket(int slot)
{

    PXI_INFO* pxiInfo = PXI_INFO::getInstance();
    SCPI_SOCKET_INFO& instrumentInfo = pxiInfo->instrumentInfo[slot];

    if (!instrumentInfo.scpiSocket and instrumentInfo.portNo)
    {
        int portNo = instrumentInfo.portNo;

        tuple<string, int> authority(instrumentInfo.host, portNo);

        if (pxiInfo->socketByAuthority[authority] == 0)
        {
            /***/if (instrumentInfo.name == "PXI_X40872") pxiInfo->socketByAuthority[authority] = new STD_SOCKET(instrumentInfo.host, portNo);
            else if (instrumentInfo.name == "PXI_M9336A") pxiInfo->socketByAuthority[authority] = new M9336A_SOCKET(instrumentInfo.host,portNo);

        }

        instrumentInfo.scpiSocket = pxiInfo->socketByAuthority[authority];
    }
    return instrumentInfo.scpiSocket;
}

///////////////////////////////////////////////////////////////////////////////
//
SCPI_SOCKET* GetSocket(const std::string& instrument, int instance)
{
    PXI_INFO* pxiInfo = PXI_INFO::getInstance();
    auto it = pxiInfo->slotByInstrument.find(instrument);
    if (it != pxiInfo->slotByInstrument.end())
    {
        const vector<int> & instanceToSlot = pxiInfo->slotByInstrument[instrument];
        if ((unsigned int )instance < instanceToSlot.size()) return GetSocket(instanceToSlot[instance]);
    }
    return NULL;
}

///////////////////////////////////////////////////////////////////////////////
//
int GetPxiSlot(int sysSlot)
{
    return PXI_INFO::getInstance()->instrumentInfo[sysSlot].slotNo;
}

///////////////////////////////////////////////////////////////////////////////
// Returns PXI slot associated with instrument
int GetSysSlot(const std::string& instrument, int instance)
{
    PXI_INFO* pxiInfo = PXI_INFO::getInstance();
    auto it = pxiInfo->slotByInstrument.find(instrument);
    if (it != pxiInfo->slotByInstrument.end())
    {
        const vector<int> & instanceToSlot = pxiInfo->slotByInstrument[instrument];
        if ((unsigned int ) instance < instanceToSlot.size())
            return instanceToSlot[instance];
    }
    return 0;
}


///////////////////////////////////////////////////////////////////////////////
// Returns pointer to SCPI socket associated with instrument
const SCPI_SOCKET_INFO* GetSocketInfo(const std::string& instrument, int instance)
{
    PXI_INFO* pxiInfo = PXI_INFO::getInstance();
    auto it = pxiInfo->slotByInstrument.find(instrument);
    if (it != pxiInfo->slotByInstrument.end())
    {
        const vector<int> & instanceToSlot = pxiInfo->slotByInstrument[instrument];
        if ((unsigned int ) instance <= instanceToSlot.size())
            return &pxiInfo->instrumentInfo[instanceToSlot[instance]];
    }
    return NULL;
}

///////////////////////////////////////////////////////////////////////////////
// Function for debugging purpose.
// Displays information associated with instruments installed in PXI box
void DisplayPxiInfo()
{
    PXI_INFO* pxiInfo = PXI_INFO::getInstance();
    int nameLen = 11;
    int hostLen = 11;
    for (auto it = pxiInfo->instrumentInfo.begin(); it != pxiInfo->instrumentInfo.end(); ++it)
    {
        nameLen = std::max(nameLen, (int) it->second.name.size());
        hostLen = std::max(nameLen, (int) it->second.host.size());
    }
    nameLen += 1;
    hostLen += 1;

    std::string dashes(80, '-');
    printf("    %*s%5s %*s%5s\n", -nameLen, "Instrument", "Slot", -hostLen, "Host", "Port");
    printf("    %*s%5s %*s%5s\n", nameLen, std::string(nameLen, '-').c_str(), "----", hostLen, std::string(hostLen, '-').c_str(), "----");

    for (auto it = pxiInfo->instrumentInfo.begin(); it != pxiInfo->instrumentInfo.end(); ++it)
    {
        printf("    %*s%5d %*s%5d\n", -nameLen, it->second.name.c_str(), it->second.slotNo, -hostLen, it->second.host.c_str(), it->second.portNo);
    }
}

}
