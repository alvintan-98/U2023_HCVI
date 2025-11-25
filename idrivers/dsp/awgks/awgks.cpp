#include <target_name.h>
#include <UnisonDriver.h>
#include <dev/UTLDelayManager.h>
#include <dev/UTLDriverSupport.h>
#include <dev/UTLRFDiagSupport.h>
#include "dev/UTL_ModelSupport.h"
#include <dev/UnisonResourceManager.h>

#include "ExternalVarSupport.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/hwaccess/HWContext.h"

#include <boost/lexical_cast.hpp>
#include <boost/regex.hpp>

#include "awgks.h"
#include "M9336A_globals.h"
#include "scpi/SCPI.h"
#include "scpi/M9336A_socket.h"
#include <string>
#include <algorithm>
#include <cmath>
#include <set>
#include <iomanip>

#include "/vobs/lc-comp/cosmos/cap/area/CapArea.h"

using namespace LTXC;
using namespace UTL;
using namespace std;
using namespace SCPI;

///////////////////////////////////////////////////////////////////////////////
//
namespace AWGKS {

int checkStatus(Cosmos::EnvAccess::getInt("AWGKS_CHECK_STATUS", 0));

#define dout  if (1) cout
#define derr  if (0) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
#define dwarn if (0) cout<<__FILE__ << ":" << __LINE__ << ": warning: "
#define dtrace if (1) cout<<__FILE__ << ":" << __LINE__ <<": info: " << endl

// ****************************************************************************
// *                                                                          *
// *                     Factory (instantiate driver)                         *
// *                                                                          *
// ****************************************************************************
class AWGKSFactory: public UTL_DRIVER_MANAGER::PluginFactory<AWG_DRIVER>
{
    public:
        AWGKSFactory() :
                UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<AWG_DRIVER>("awgks")
        {
        }
        ~AWGKSFactory()
        {
        }
} myFac;

// ****************************************************************************
// *                                                                          *
// *                          miscellaneous                                   *
// *                                                                          *
// ****************************************************************************

static const int maxChannel = 3;
UTL_PROPERTY_MANAGER *propertyManager;    // pointer to DSP property manager object
double const SKIP_VOID_VALUE(UTL_VOID_VALUE);

// ****************************************************************************
// *                                                                          *
// *                          Support Functions                               *
// *                                                                          *
// ****************************************************************************

///////////////////////////////////////////////////////////////////////////////
//
string rtrim(string s, vector<string> suffixes)
{
    for (auto it = suffixes.begin(); it != suffixes.end(); ++it)
    {
        if (s.find(*it) != std::string::npos)
        {
            s = s.substr(0, s.size() - it->size());
            break;
        }
    }
    // The Keysight translator do not accept waveform names started with digit or
    // containing special characters< so we add 'W' symbol to the waveform name at the beginning
    // and replace non alpha numerical symbols with their decimal representation.
    string temp = "W";
    for (size_t i = 0; i < s.size(); i++)
    {
        if (isalnum(s[i])) temp += s[i];
        else temp += to_string((unsigned char) s[i]);
    }
    return temp;
}
}

///////////////////////////////////////////////////////////////////////////////
//
namespace AWGKS {

// ***********************************************************************************************************
// * Trigger Board Cap Service. Used to connect MArekers and Triggers to SyncBus                             *
// ***********************************************************************************************************

const Cosmos::Token actToken("Destination");
const Cosmos::Token genToken("Generator");
const Cosmos::Token rsrcToken("Hwcontext.Resource");
const Cosmos::Token syncToken("ITA.Connect.Sync");
Cosmos::CapArea::Pointer cap;

Core::Resource rfRsrc;
// ****************************************************************************
// *                                                                          *
// *                          Properties                                      *
// *                                                                          *
// ****************************************************************************

///////////////////////////////////////////////////////////////////////////////
// DSP.GetTimeout(), DSP.SetTimeout()
DSP_PR_TIMEOUT::DSP_PR_TIMEOUT() :
        UTL_PROPERTY_FLOAT_S(UTL_DSP_PR_TIMEOUT, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), 1.0)
{
}

///////////////////////////////////////////////////////////////////////////////
// DSP.GetTimeout(), DSP.SetTimeout()
void DSP_PR_TIMEOUT::GetConstraints(double &minValue, double &maxValue) const    //
{
    minValue = 0.0;
    maxValue = 600.0;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.GetConstraints(UTL_DSP_PR_LOOP_COUNT)
DSP_PR_LOOP_COUNT *DSP_PR_LOOP_COUNT::ptr;

DSP_PR_LOOP_COUNT::DSP_PR_LOOP_COUNT(int cacheSize) :
        UTL_PROPERTY_UNSIGNED_PM1D(UTL_DSP_PR_LOOP_COUNT, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), cacheSize, 1)

{
    ptr = this;
}

void DSP_PR_LOOP_COUNT::Write(const utl_IPinML& pins, const UnsignedM1D& value)
{

    UTL_GENERIC_STRUCT dummy;
    DSP_PR_STOP::ptr->Write(pins, dummy);

    for(auto& cacheElem : DSP_PR_PREPARE::ptr->channelMap) 
    {

        const auto channel  = cacheElem.first;
        const auto instance = cacheElem.second.first;
        const auto sysSlot  = cacheElem.second.second;
        const auto& params   =  DSP_PR_PREPARE::ptr->waveformParams.at(instance);
        const auto waveName = std::get<0>(params);
        const auto loops    = std::get<2>(params);

        utl_IPinMLIter pinItr;
        utl_IRUnsignedM1DIter valItr(value, pinItr);
        pinItr = pins.Begin();
        unsigned loopCount = *valItr;

        std::string operationMode;
        if (loopCount == 0)
        {
            operationMode = "CONTinuous";
            loopCount = 1;
        }
        else operationMode = "BURSt";
        if(loopCount != loops) 
        {
            double analogGain = DSP_PR_ANALOG_GAIN::ptr->GetCache(instance);
            double digitalGain = DSP_PR_DIGITAL_GAIN::ptr->GetCache(instance);
            double offset = DSP_PR_OFFSET::ptr->GetCache(instance);

            // If autoGain is not negative, we are using it.  (gets
            // set to zero when analog or digital gain is programmed)
            double autoGain = DSP_PR_AUTO_GAIN::ptr->GetCache(instance);
            double sampleRate = std::get<1>(DSP_PR_PREPARE::ptr->waveformParams[instance]);

            if (digitalGain == 1) digitalGain -= std::numeric_limits<float>::epsilon();

            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

            if (scpiSocket)
            {
                

                    ostringstream scmd;
                    streamsize ss = scmd.precision();
                    scmd << setprecision(16) << scientific;
                    scmd << "AWG:ARBitrary:WAVeform:SELect \"Channel" << channel << "\", \"" << waveName << channel << "\"" << endl;
                    scmd << "AWG:ARBitrary:CONFigure " << "\"Channel" << channel << "\", ";

                    if (autoGain > 0.0) scmd << autoGain << ", " << 1.0 - std::numeric_limits<float>::epsilon() << ", " << "INDependent" << ", ";
                    else scmd << analogGain << ", " << digitalGain << ", " << "INDependent" << ", ";

                    scmd << offset << ", " << sampleRate << ", 0, " << loopCount << ", " << operationMode;
                    scmd << setprecision(ss) << fixed;

                    std::string cmd = scmd.str();
                    //std::cout << cmd << std::endl;
                    scpiSocket->WriteString(cmd);
                    if (checkStatus)
                    {
                        scpiSocket->WriteStringFmt("SYST:ERR?");
                        scpiSocket->ReadString();
                    }
                
            }
        }
        


    }

    this->SetCache(pins, value);

  
}

///////////////////////////////////////////////////////////////////////////////
// DSP.GetConstraints(UTL_DSP_PR_LOOP_COUNT)
void DSP_PR_LOOP_COUNT::GetConstraints(unsigned int &min, unsigned int &max) const    //
{
    min = 0;
    max = 1022;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.GetConstraints(UTL_DSP_PR_POINTS)
DSP_PR_POINTS *DSP_PR_POINTS::ptr;

DSP_PR_POINTS::DSP_PR_POINTS(int cacheSize) :
        UTL_PROPERTY_UNSIGNED_PM1D(UTL_DSP_PR_POINTS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), cacheSize, 1)

{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.GetConstraints(UTL_DSP_PR_POINTS)
void DSP_PR_POINTS::GetConstraints(unsigned int &min, unsigned int &max) const    //
{
    min = 0;    //1; qqq correct value 1 doesn't work for some reason
    max = 2145370112;    //From AWG operation guide
}

///////////////////////////////////////////////////////////////////////////////
// DSP.GetConstraints(UTL_DSP_PR_SAMPLE_RATE)

DSP_PR_SAMPLE_RATE *DSP_PR_SAMPLE_RATE::ptr;

DSP_PR_SAMPLE_RATE::DSP_PR_SAMPLE_RATE(int cacheSize) :
        UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_SAMPLE_RATE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), cacheSize, 1.28e9)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.GetConstraints(UTL_DSP_PR_SAMPLE_RATE)
void DSP_PR_SAMPLE_RATE::GetConstraints(double &min, double &max) const    //
{
    min = 1.0;
    max = 1.28e9;
}

///////////////////////////////////////////////////////////////////////////////
//
DSP_PR_MARKER_DELAY *DSP_PR_MARKER_DELAY::ptr;

DSP_PR_MARKER_DELAY::DSP_PR_MARKER_DELAY(int cacheSize) :
        UTL_PROPERTY_FLOAT_PM1D(0, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), cacheSize, -1.0)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//
DSP_PR_MARKER_STATE *DSP_PR_MARKER_STATE::ptr;

DSP_PR_MARKER_STATE::DSP_PR_MARKER_STATE(int cacheSize) :
        UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_MARKER_STATE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), cacheSize, false)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//
DSP_PR_MARKER1_STATE *DSP_PR_MARKER1_STATE::ptr;

DSP_PR_MARKER1_STATE::DSP_PR_MARKER1_STATE(int cacheSize) :
        UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_MARKER_STATE_1, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), cacheSize, false)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//
DSP_PR_MARKER2_STATE *DSP_PR_MARKER2_STATE::ptr;

DSP_PR_MARKER2_STATE::DSP_PR_MARKER2_STATE(int cacheSize) :
        UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_MARKER_STATE_2, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), cacheSize, false)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.LoadMarkers()
DSP_PR_MARKER *DSP_PR_MARKER::ptr;

DSP_PR_MARKER::DSP_PR_MARKER(int cacheSize) :
        UTL_PROPERTY_STRUCT_PINML(UTL_DSP_PR_MARKER, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY))
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.LoadMarkers()
bool DSP_PR_MARKER::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const    //
{
    const UTL_DSP_MARKER_STRUCT &st = (const UTL_DSP_MARKER_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_DSP_MARKER_ENABLE_TASK:    //
        case UTL_DSP_MARKER_DISABLE_TASK:    //
        case UTL_DSP_MARKER_LOAD_TASK:    //
        case UTL_DSP_MARKER_CLEAR_TASK:

            switch (st.Marker)
            {
                case UTL::DSP_MARKER_1:    //
                case UTL::DSP_MARKER_2:    //
                case UTL::DSP_MARKER_ALL:    //
                    break;

                default:    //
                {
                    std::ostringstream s;
                    s << DRIVER_NAME << ": Marker '" << strstr(st.Marker.GetText(), "::") + 2 << "' is not supported in DSP.EnableMarker(), DSP.DisableMarker(), DSP.ReadMarkers(), DSP.LoadMarkers(), and DSP.ClearMarker() APIs.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    return false;
                }
                    break;

            }
            break;

        case UTL_DSP_MARKER_GET_STATE_TASK:
            switch (st.Marker)
            {
                case UTL::DSP_MARKER_1:    //
                case UTL::DSP_MARKER_2:
                    break;

                default:    //
                {
                    std::ostringstream s;
                    s << DRIVER_NAME << ": Marker '" << strstr(st.Marker.GetText(), "::") + 2 << "' is not supported in DSP.GetMarkerState() API.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    return false;
                }
                    break;
            }
            break;

        default:    //
        {
            std::ostringstream s;
            s << DRIVER_NAME << "Property: " << this->GetName() << ", Task: " << IntS(st.Task) << " is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
            break;

    }

    return true;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.LoadMarkers(), DSP.ReadMarkers()
void DSP_PR_MARKER::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{

    const UTL_DSP_MARKER_STRUCT &st = (const UTL_DSP_MARKER_STRUCT&) value;

    DSP_PR_STOP::ptr->Write(pins, st);

    std::set<int> uniqueChannels;

    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        int sysSlot = piter->GetBoardSlot();
        int pxiSlot = GetPxiSlot(sysSlot);
        int channel = piter->GetBoardChannel();
        SITE site = piter->GetSite();
        int pinIndex = piter->GetPinIndex();

        if (uniqueChannels.find(instance) == uniqueChannels.end())
        {
            uniqueChannels.insert(instance);

            SCPI::M9336A_SOCKET *scpiSocket = (M9336A_SOCKET*) SCPI::GetSocket(sysSlot);

            switch (st.Task)
            {
                case UTL_DSP_MARKER_ENABLE_TASK:
                    if (st.Marker == UTL::DSP_MARKER_1 or st.Marker == UTL::DSP_MARKER_ALL) DSP_PR_MARKER1_STATE::ptr->SetCache(instance, true);
                    if (st.Marker == UTL::DSP_MARKER_2 or st.Marker == UTL::DSP_MARKER_ALL) DSP_PR_MARKER2_STATE::ptr->SetCache(instance, true);
                    break;

                case UTL_DSP_MARKER_DISABLE_TASK:
                    if (st.Marker == UTL::DSP_MARKER_1 or st.Marker == UTL::DSP_MARKER_ALL) DSP_PR_MARKER1_STATE::ptr->SetCache(instance, false);
                    if (st.Marker == UTL::DSP_MARKER_2 or st.Marker == UTL::DSP_MARKER_ALL) DSP_PR_MARKER2_STATE::ptr->SetCache(instance, false);
                    break;

                case UTL_DSP_MARKER_LOAD_TASK:    //
                {
                    const unsigned int zeroMarker = 0;
                    const unsigned int *pMarkers;
                    const unsigned int *pEnd;
                    unsigned int numMarkers = st.Data.GetSize(1);
                    st.Data[site].GetPointers(pMarkers, pEnd);

                    std::string waveName = rtrim(st.Waveform->GetName(), { "__I", "__Q" });

                    if (st.Marker == UTL::DSP_MARKER_1 or st.Marker == UTL::DSP_MARKER_ALL)
                    {
                        if (scpiSocket)
                        {
                            //if (markerLocation.find(waveName) == markerLocation.end())
                            if (DSP_PR_MARKER::ptr->markerLocation[waveName].find(instance) == DSP_PR_MARKER::ptr->markerLocation[waveName].end())
                            {
                                scpiSocket->WriteFmt("AWG:ARBitrary:WAVeform:MARKer:SET  \"Channel%d\", \"%s%d\", 0", channel, waveName.c_str(), channel);
                                scpiSocket->LoadMarkers(&zeroMarker, 1);
                            }
                            markerLocation[waveName][instance] = (pMarkers + pinIndex * numMarkers)[0];    // first marker

                            if (checkStatus)
                            {
                                scpiSocket->WriteStringFmt("SYST:ERR?");
                                scpiSocket->ReadString();
                            }

                        }
                    }

                    if (st.Marker == UTL::DSP_MARKER_2 or st.Marker == UTL::DSP_MARKER_ALL)
                    {
                        if (scpiSocket)
                        {
                            //if (markerLocation.find(waveName) == markerLocation.end())
                            if (DSP_PR_MARKER::ptr->markerLocation[waveName].find(instance) == DSP_PR_MARKER::ptr->markerLocation[waveName].end())
                            {
                                scpiSocket->WriteFmt("AWG:ARBitrary:WAVeform:MARKer:SET  \"Channel%d\", \"%s%d\", 0", channel, waveName.c_str(), channel);
                                scpiSocket->LoadMarkers(&zeroMarker, 1);
                            }
                            markerLocation[waveName][instance] = (pMarkers + pinIndex * numMarkers)[0];    // first marker

                            if (checkStatus)
                            {
                                scpiSocket->WriteStringFmt("SYST:ERR?");
                                scpiSocket->ReadString();
                            }
                        }
                    }
                }

                    break;

                case UTL_DSP_MARKER_GET_STATE_TASK:
                    {
                    BoolM1D value(pins.GetNumPins());
                    if (st.Marker == UTL::DSP_MARKER_1) DSP_PR_MARKER1_STATE::ptr->Get(pins, value);
                    if (st.Marker == UTL::DSP_MARKER_2) DSP_PR_MARKER2_STATE::ptr->Get(pins, value);

                    DSP_PR_MARKER_STATE::ptr->SetCache(pins, value);
                }
                    break;
                default:
                    break;
            }
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
// DSP.GetTriggerConnectState(); DSP.ConnectDUTTrigger(); DSP.DisconnectTrigger();
DSP_PR_TRIGGER_STATUS_MARKER_1 *DSP_PR_TRIGGER_STATUS_MARKER_1::ptr;

// DSP.GetTriggerConnectState(); DSP.ConnectDUTTrigger(); DSP.DisconnectTrigger();
DSP_PR_TRIGGER_STATUS_MARKER_1::DSP_PR_TRIGGER_STATUS_MARKER_1(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(UTL_DSP_PR_TRIGGER_STATUS_MARKER_1, UTL_PROPERTY_CACHE_ONLY, cacheSize, CONNECT_OFF)
{
    AddConstraint (CONNECT_ON);
    AddConstraint (CONNECT_OFF);

    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.GetTriggerConnectState(); DSP.ConnectDUTTrigger(); DSP.DisconnectTrigger();
DSP_PR_TRIGGER_STATUS_MARKER_2 *DSP_PR_TRIGGER_STATUS_MARKER_2::ptr;

DSP_PR_TRIGGER_STATUS_MARKER_2::DSP_PR_TRIGGER_STATUS_MARKER_2(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(UTL_DSP_PR_TRIGGER_STATUS_MARKER_2, UTL_PROPERTY_CACHE_ONLY, cacheSize, CONNECT_OFF)
{
    AddConstraint (CONNECT_ON);
    AddConstraint (CONNECT_OFF);

    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.GetTriggerConnectState(); DSP.ConnectDUTTrigger(); DSP.DisconnectTrigger();
DSP_PR_TRIGGER_STATUS_START *DSP_PR_TRIGGER_STATUS_START::ptr;

DSP_PR_TRIGGER_STATUS_START::DSP_PR_TRIGGER_STATUS_START(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(UTL_DSP_PR_TRIGGER_STATUS_START, UTL_PROPERTY_CACHE_ONLY, cacheSize, CONNECT_OFF)
{
    AddConstraint (CONNECT_ON);
    AddConstraint (CONNECT_OFF);
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//  support
DSP_PR_TRIG_SYNCLINE *DSP_PR_TRIG_SYNCLINE::ptr;
DSP_PR_TRIG_SYNCLINE::DSP_PR_TRIG_SYNCLINE(int cacheSize) :
        UTL_PROPERTY_INT_PM1D(0, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE), cacheSize, -1)
{
    ptr = this;
}

DSP_PR_MARKER_SYNCLINE *DSP_PR_MARKER_SYNCLINE::ptr;
DSP_PR_MARKER_SYNCLINE::DSP_PR_MARKER_SYNCLINE(int cacheSize) :
        UTL_PROPERTY_INT_PM1D(0, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE), cacheSize, -1)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.ConnectDUTTrigger(); DSP.DisconnectTrigger();
DSP_PR_TRIGGER_CONNECT *DSP_PR_TRIGGER_CONNECT::ptr;

DSP_PR_TRIGGER_CONNECT::DSP_PR_TRIGGER_CONNECT(int cacheSize) :
        UTL_PROPERTY_STRUCT_PINML(UTL_DSP_PR_TRIGGER_CONNECT, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY))
{
    markerChannel.clear();
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.ConnectDUTTrigger(); DSP.DisconnectTrigger();
bool DSP_PR_TRIGGER_CONNECT::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const    //
{
    const UTL_DSP_TRIGGER_CONNECT_STRUCT &st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
    switch (st.Task)
    {

        case UTL_DSP_TRIGGER_CONNECT_DUT_TASK:    //
        case UTL_DSP_TRIGGER_DISCONNECT_TASK:
            case UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK:

            switch (st.Type)
            {
                case DSP_TRIGGER_START:    //
                case DSP_TRIGGER_MARKER_1:    //
                case DSP_TRIGGER_MARKER_2:    //
                    break;

                default:    //
                {
                    std::ostringstream s;
                    s << DRIVER_NAME << ": Trigger type '" << strstr(st.Type.GetText(), "::") + 2 << "' is not supported in DSP.ConnectDUTTrigger() and DSP.DisconnectTrigger() APIs.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    return false;
                }
                    break;
            }
            break;

        case UTL_DSP_TRIGGER_CONNECT_TASK:    //
        case UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK:    //
        {
            std::ostringstream s;
            s << DRIVER_NAME << ": DSP.ConnectTrigger() is not supported";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }

        case UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK:    //
        {
            std::ostringstream s;
            s << DRIVER_NAME << ": DSP.SetEnvelopeTriggerLevel() API is not supported";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }

        default:    //
        {
            std::ostringstream s;
            s << DRIVER_NAME << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
    }

    return true;
}

void DSP_PR_TRIGGER_CONNECT::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTL_DSP_TRIGGER_CONNECT_STRUCT &st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

    if (st.Task == UTL_DSP_TRIGGER_CONNECT_DUT_TASK)
    {
        for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
        {

            int instance = piter->GetInstance();
            int sysSlot = piter->GetBoardSlot();
            int pxiSlot = GetPxiSlot(sysSlot);
            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(piter->GetBoardSlot());
            int channel = piter->GetBoardChannel();

            switch (st.Type)
            {
                case DSP_TRIGGER_START:
                    if (DSP_PR_TRIGGER_STATUS_START::ptr->GetCache(instance) != CONNECT_ON)
                    {
                        DSP_PR_TRIGGER_STATUS_START::ptr->SetCache(instance, CONNECT_ON);
                        if (scpiSocket) scpiSocket->WriteStringFmt("AWG:TRIGger:CONFigure \"Channel%d\", \"External1\"", channel);
                    }
                    break;
                case DSP_TRIGGER_MARKER_1:
                    if (DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->GetCache(instance) != CONNECT_ON)
                    {
                        DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->SetCache(instance, CONNECT_ON);
                        if (scpiSocket) scpiSocket->WriteStringFmt("AWG:MARKer:CONFigure \"Channel%d\", 16, \"External1\"", channel);
                    }
                    break;
                case DSP_TRIGGER_MARKER_2:
                    if (DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->GetCache(instance) != CONNECT_ON)
                    {
                        DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->SetCache(instance, CONNECT_ON);
                        if (scpiSocket) scpiSocket->WriteStringFmt("AWG:MARKer:CONFigure \"Channel%d\", 16, \"External2\"", channel);
                    }
                    break;
                default:
                    break;
            }
        }
    }

    else if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
    {
        utl_IPinMLIter piter;
        utl_IRIntM1DIter viter(st.SyncLine, piter);
        for (piter = pins.Begin(); !piter.End(); ++piter)
        {

            int instance = piter->GetInstance();
            int sysSlot = piter->GetBoardSlot();
            int pxiSlot = GetPxiSlot(sysSlot);
            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(piter->GetBoardSlot());
            int channel = piter->GetBoardChannel();

            switch (st.Type)
            {
                case DSP_TRIGGER_START:
                    if (DSP_PR_TRIGGER_STATUS_START::ptr->GetCache(instance) != CONNECT_ON)
                    {
                        DSP_PR_STOP::ptr->Write(pins, st);
                        if (scpiSocket)
                        {
                            scpiSocket->WriteStringFmt("AWG:TRIGger:CONFigure \"Channel%d\", \"External1\"", channel);
                            if (checkStatus)
                            {
                                scpiSocket->WriteStringFmt("SYST:ERR?");
                                scpiSocket->ReadString();
                            }
                        }

                        if (cap.valid())
                        {
                            cap->setS(rsrcToken, std::string("KSAWG" + std::to_string(sysSlot) + "_EXT1"));
                            cap->setI(actToken, *viter);
                        }
                        DSP_PR_TRIGGER_STATUS_START::ptr->SetCache(instance, CONNECT_ON);
                        DSP_PR_TRIG_SYNCLINE::ptr->SetCache(instance, *viter);
                    }
                    break;

                case DSP_TRIGGER_MARKER_1:

                    if (DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->GetCache(instance) != CONNECT_ON or markerChannel[sysSlot] != channel)
                    {
                        DSP_PR_STOP::ptr->Write(pins, st);

                        if (scpiSocket)
                        {
                            if (markerChannel[sysSlot] and markerChannel[sysSlot] != channel)
                            {
                                scpiSocket->WriteStringFmt("AWG:MARKer:CONFigure:REMove \"Channel%d\"", markerChannel[sysSlot]);
                                if (checkStatus)
                                {
                                    scpiSocket->WriteStringFmt("SYST:ERR?");
                                    scpiSocket->ReadString();
                                }
                            }

                            if (markerChannel[sysSlot] != channel)
                                scpiSocket->WriteStringFmt("AWG:MARKer:CONFigure \"Channel%d\", 16, \"External2\"", channel);
                            markerChannel[sysSlot] = channel;

                            if (checkStatus)
                            {
                                scpiSocket->WriteStringFmt("SYST:ERR?");
                                scpiSocket->ReadString();
                            }
                        }
                        if (cap.valid())
                        {
                            cap->setS(rsrcToken, "KSAWG" + std::to_string(sysSlot) + "_EXT2");
                            cap->setI(genToken, *viter);
                        }

                        DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->SetCache(instance, CONNECT_ON);
                        DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->SetCache(instance, CONNECT_ON);
                        DSP_PR_MARKER_SYNCLINE::ptr->SetCache(instance, *viter);
                    }
                    break;

                case DSP_TRIGGER_MARKER_2:
                    if (DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->GetCache(instance) != CONNECT_ON or markerChannel[sysSlot] != channel)
                    {
                        DSP_PR_STOP::ptr->Write(pins, st);

                        if (scpiSocket)
                        {
                            if (markerChannel[sysSlot] and markerChannel[sysSlot] != channel)
                            {
                                scpiSocket->WriteStringFmt("AWG:MARKer:CONFigure:REMove \"Channel%d\"", markerChannel[sysSlot]);
                                if (checkStatus)
                                {
                                    scpiSocket->WriteStringFmt("SYST:ERR?");
                                    scpiSocket->ReadString();
                                }
                            }

                            if (markerChannel[sysSlot] != channel)
                                scpiSocket->WriteStringFmt("AWG:MARKer:CONFigure \"Channel%d\", 16, \"External2\"", channel);

                            markerChannel[sysSlot] = channel;
                            if (checkStatus)
                            {
                                scpiSocket->WriteStringFmt("SYST:ERR?");
                                scpiSocket->ReadString();
                            }
                        }
                        if (cap.valid())
                        {
                            cap->setS(rsrcToken, std::string("KSAWG" + std::to_string(sysSlot) + "_EXT2"));
                            cap->setI(genToken, *viter);
                        }

                        DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->SetCache(instance, CONNECT_ON);
                        DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->SetCache(instance, CONNECT_ON);
                        DSP_PR_MARKER_SYNCLINE::ptr->SetCache(instance, *viter);
                    }
                    break;
                default:
                    break;
            }
        }
    }
    else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
    {
        for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
        {

            int instance = piter->GetInstance();
            int sysSlot = piter->GetBoardSlot();
            int pxiSlot = GetPxiSlot(sysSlot);
            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(piter->GetBoardSlot());
            int channel = piter->GetBoardChannel();

            switch (st.Type)
            {
                case DSP_TRIGGER_START:
                    if (DSP_PR_TRIGGER_STATUS_START::ptr->GetCache(instance) != CONNECT_OFF)
                    {
                        DSP_PR_STOP::ptr->Write(pins, st);

                        if (scpiSocket)
                        {
                            scpiSocket->WriteStringFmt("AWG:TRIGger:CONFigure \"Channel%d\", \"Immediate\"", channel);
                            if (checkStatus)
                            {
                                scpiSocket->WriteStringFmt("SYST:ERR?");
                                scpiSocket->ReadString();
                            }
                        }

                        int syncLine = DSP_PR_TRIG_SYNCLINE::ptr->GetCache(instance);
                        if (cap.valid() and syncLine >= 0)
                        {

                            cap->setS(rsrcToken, std::string("KSAWG" + std::to_string(sysSlot) + "_EXT1"));
                            cap->setI(actToken, ~syncLine);
                        }
                        DSP_PR_TRIGGER_STATUS_START::ptr->SetCache(instance, CONNECT_OFF);
                        DSP_PR_TRIG_SYNCLINE::ptr->SetCache(instance, -1);
                    }
                    break;
                case DSP_TRIGGER_MARKER_1:
                    if (DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->GetCache(instance) != CONNECT_OFF)
                    {
                        int syncLine = DSP_PR_MARKER_SYNCLINE::ptr->GetCache(instance);
                        if (cap.valid() and syncLine >= 0)
                        {
                            cap->setS(rsrcToken, std::string("KSAWG" + std::to_string(sysSlot) + "_EXT2"));
                            cap->setI(genToken, ~syncLine);
                            DSP_PR_MARKER_SYNCLINE::ptr->SetCache(instance, -1);
                        }
                        DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->SetCache(instance, CONNECT_OFF);
                        DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->SetCache(instance, CONNECT_OFF);

                    }
                    break;
                case DSP_TRIGGER_MARKER_2:
                    if (DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->GetCache(instance) != CONNECT_OFF)
                    {
                        int syncLine = DSP_PR_MARKER_SYNCLINE::ptr->GetCache(instance);
                        if (cap.valid() and syncLine >= 0)
                        {
                            cap->setS(rsrcToken, std::string("KSAWG" + std::to_string(sysSlot) + "_EXT2"));
                            cap->setI(genToken, ~syncLine);
                            DSP_PR_MARKER_SYNCLINE::ptr->SetCache(instance, -1);
                        }
                        DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->SetCache(instance, CONNECT_OFF);
                        DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->SetCache(instance, CONNECT_OFF);
                    }
                    break;
                default:
                    break;
            }
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//  DSP.Initialize();
DSP_PR_INITIALIZE *DSP_PR_INITIALIZE::ptr;

DSP_PR_INITIALIZE::DSP_PR_INITIALIZE(int cacheSize) :
        UTL_PROPERTY_INT_PINML(UTL_DSP_PR_INITIALIZE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//  DSP.Initialize();
void DSP_PR_INITIALIZE::Write(const utl_IPinML &pins, const int &value)
{
    bool resourcesAreVaid;
    Core::Resource resources("AWGKS", &resourcesAreVaid);
    if (resourcesAreVaid)
    {
        for (Core::SlotRsrcIter slotIter(resources); !slotIter.atEnd(); ++slotIter)
        {
            int sysSlot = GetPxiSlot(slotIter.getSlotId());
            int pxiSlot = GetPxiSlot(sysSlot);
            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

            if (scpiSocket)
            {

                scpiSocket->WriteStringFmt("AWG:GEN:STOP 1, \"Channel1\", \"Channel2\", \"Channel3\"");

                for (int channel = 1; channel <= maxChannel; channel++)
                {
                    scpiSocket->WriteStringFmt("AWG:TRIGger:CONFigure \"Channel%d\", \"Immediate\"", channel);
                    if (checkStatus)
                    {
                        scpiSocket->WriteStringFmt("SYST:ERR?");
                        scpiSocket->ReadString();
                    }
                }

                scpiSocket->WriteStringFmt("AWG:STATus?");
                string state = scpiSocket->ReadString();
                if (state != "\"Configuration,Configuration,Configuration\"")
                {
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, (string(DRIVER_NAME) + ": Instrument in Slot" + to_string(slotIter->getSlotId()) + " is in unexpected state \"" + state + "\"").c_str());
                }
            }
        }
    }

    AWG_DRIVER::ptr->InitializeEntirePropertyCache();
    propertyManager->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(1.0));
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Prepare()
DSP_PR_PREPARE *DSP_PR_PREPARE::ptr;

DSP_PR_PREPARE::DSP_PR_PREPARE(int cacheSize) :
        UTL_PROPERTY_INT_PINML(UTL_DSP_PR_PREPARE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY))
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Prepare()
bool DSP_PR_PREPARE::Validate(const utl_IPinML &pins, const int &value) const    //
{
    // Iterate through selected waveforms
    UTL_CONST_WAVEFORM_ITERATOR waveformIter;
    UTL_DSP_WAVEFORM *waveform = (UTL_DSP_WAVEFORM*) (UTL_WAVEFORM_MANAGER::GetDSPInstance()->GetFirstSelectedWaveform(waveformIter));

    do
    {

        utl_IPinML awgPins = UTL_GetInternalPinML(waveform->GetSelectedPins());
        utl_HWAttr attr = awgPins.GetHWTypes();

        //Only validate our waveforms
        if (attr.Contains(AWG_DRIVER::ptr->hwType))
        {
            FloatM1D sampleRate(awgPins.GetNumPins(), waveform->GetSampleRate());

            if (!propertyManager->ValidateProperty(UTL_DSP_PR_SAMPLE_RATE, awgPins, sampleRate))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Sample Rate", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                return false;
            }

            UnsignedM1D points(awgPins.GetNumPins(), waveform->GetPoints());
            if (!propertyManager->ValidateProperty(UTL_DSP_PR_POINTS, awgPins, points))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Points", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                return false;
            }
        }

        // get next waveform
        waveform = (UTL_DSP_WAVEFORM*) (UTL_WAVEFORM_MANAGER::GetDSPInstance()->GetNextSelectedWaveform(waveformIter));
    } while (waveform);

    // If we get here, all is valid
    return true;

}

///////////////////////////////////////////////////////////////////////////////
// DSP.Prepare()
void DSP_PR_PREPARE::Write(const utl_IPinML &pins, const int &value)
{
    UTL_CONST_WAVEFORM_ITERATOR waveformIter;
    UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(UTL_WAVEFORM_MANAGER::GetDSPInstance()->GetFirstSelectedWaveform(waveformIter));

    UTL_GENERIC_STRUCT dummy;
    DSP_PR_STOP::ptr->Write(pins, dummy);

    while (waveform)
    {
        utl_IPinML waveformPins = UTL_GetInternalPinML(waveform->GetSelectedPins());
        unsigned short numPins = waveformPins.GetNumPins();

        std::string waveName = rtrim(waveform->GetName(), { "__I", "__Q" });

        utl_HWAttr attr = waveformPins.GetHWTypes();
        if (attr.Contains(AWG_DRIVER::ptr->hwType))
        {
            std::set<int> uniqueChannels;

            for (utl_IPinMLIter piter = waveformPins.RBegin(); !piter.End(); --piter)
            {
                SITE site = piter->GetSite();
                unsigned int instance = piter->GetInstance();
                unsigned int sysSlot = piter->GetBoardSlot();
                unsigned int pxiSlot = GetPxiSlot(sysSlot);
                unsigned int channel = piter->GetBoardChannel();

                if (uniqueChannels.find(instance) == uniqueChannels.end())
                {
                    uniqueChannels.insert(instance);

                    unsigned loopCount = waveform->GetLoopCount()[site];
                    std::string operationMode;
                    if (loopCount == 0)
                    {
                        operationMode = "CONTinuous";
                        loopCount = 1;
                    }
                    else operationMode = "BURSt";

                    double analogGain = DSP_PR_ANALOG_GAIN::ptr->GetCache(instance);
                    double digitalGain = DSP_PR_DIGITAL_GAIN::ptr->GetCache(instance);
                    double offset = DSP_PR_OFFSET::ptr->GetCache(instance);

                    // If autoGain is not negative, we are using it.  (gets
                    // set to zero when analog or digital gain is programmed)
                    double autoGain = DSP_PR_AUTO_GAIN::ptr->GetCache(instance);
                    double sampleRate = waveform->GetSampleRate()[site];

                    if (waveform->GetType() == UTL_WAVEFORM_TYPE_SINE)
                    {
                        UnsignedM numPoints = waveform->GetPoints();
                        FloatM frequency = dynamic_cast<UTL_DSP_SINE_WAVEFORM*>(waveform)->GetFrequency();
                        sampleRate = frequency[site] * numPoints[site];
                        double minSampleRate;
                        double maxSampleRate;
                        DSP_PR_SAMPLE_RATE::ptr->GetConstraints(minSampleRate, maxSampleRate);
                        if (sampleRate < minSampleRate or sampleRate > maxSampleRate)
                        {
                            std::ostringstream s;
                            s << DRIVER_NAME << ": The '" << waveform->GetName() << "' waveform sample rate = " << sampleRate
                                    << "Hz, derived from specified number of points = " << numPoints
                                    << " and frequency = " << frequency[site]
                                    << "Hz, is out of range = [ min = " << minSampleRate << "Hz, max = " << maxSampleRate << "Hz ].";
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                        }
                    }
                    DSP_PR_SAMPLE_RATE::ptr->SetCache(instance, sampleRate);

                    if (digitalGain == 1) digitalGain -= std::numeric_limits<float>::epsilon();

                    SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

                    if (scpiSocket)
                    {
                        auto waveformParams = make_tuple(waveName, sampleRate, loopCount);
                        if (waveformParams!= this->waveformParams[instance])
                        {
                            this->waveformParams[instance] = waveformParams;
                            this->channelMap[channel] = make_pair(instance, sysSlot);

                            ostringstream scmd;
                            streamsize ss = scmd.precision();
                            scmd << setprecision(16) << scientific;
                            scmd << "AWG:ARBitrary:WAVeform:SELect \"Channel" << channel << "\", \"" << waveName << channel << "\"" << endl;
                            scmd << "AWG:ARBitrary:CONFigure " << "\"Channel" << channel << "\", ";

                            if (autoGain > 0.0) scmd << autoGain << ", " << 1.0 - std::numeric_limits<float>::epsilon() << ", " << "INDependent" << ", ";
                            else scmd << analogGain << ", " << digitalGain << ", " << "INDependent" << ", ";

                            scmd << offset << ", " << sampleRate << ", 0, " << loopCount << ", " << operationMode;
                            scmd << setprecision(ss) << fixed;

                            std::string cmd = scmd.str();
                            scpiSocket->WriteString(cmd);
                            if (checkStatus)
                            {
                                scpiSocket->WriteStringFmt("SYST:ERR?");
                                scpiSocket->ReadString();
                            }
                        }

                        if (DSP_PR_MARKER::ptr->markerLocation[waveName].find(instance) != DSP_PR_MARKER::ptr->markerLocation[waveName].end())
                        {
                            double delay = (double) DSP_PR_MARKER::ptr->markerLocation[waveName][instance] / sampleRate * 1000;
                            markerDelay[instance] = delay;
                        }
                    }
                }

                // mark wave as prepared
                waveform->SetStatus(piter->GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);
            }
        }
        waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(UTL_WAVEFORM_MANAGER::GetDSPInstance()->GetNextSelectedWaveform(waveformIter));    // next waveform
    }    // while (waveform)...
}

///////////////////////////////////////////////////////////////////////////////
// Local Status Cache
DSP_PR_STATUS *DSP_PR_STATUS::ptr;

DSP_PR_STATUS::DSP_PR_STATUS(int cacheSize) :
        UTL_PROPERTY_INT_PM1D(0, (UTL_PROPERTY_CACHE_ONLY), cacheSize, 1)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Stop()
DSP_PR_STOP *DSP_PR_STOP::ptr;

DSP_PR_STOP::DSP_PR_STOP(int cacheSize) :
        UTL_PROPERTY_STRUCT_PINML(UTL_DSP_PR_STOP, (UTL_PROPERTY_WRITE_ONLY))
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Stop()
bool DSP_PR_STOP::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const    //
{
    DSP_PR_STATUS::ptr->InitializeCache();
    return true;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Stop()
void DSP_PR_STOP::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
    {
        int sysSlot = slotIter->getSlotId();
        int pxiSlot = GetPxiSlot(sysSlot);

        utl_IPinML spins(pins);
        spins.FilterToTesterBusRsrc(*slotIter);

        std::ostringstream cmd;
        cmd << "AWG:GEN:STOP 0";
        std::set<int> uniqueChannels;
        for (utl_IPinMLIter piter = spins.Begin(); !piter.End(); ++piter)
        {
            if (DSP_PR_STATUS::ptr->GetCache(piter->GetInstance()))
            {
                int channel = piter->GetBoardChannel();
                if (uniqueChannels.find(channel) == uniqueChannels.end())
                {
                    uniqueChannels.insert(channel);
                    cmd << ", \"Channel" << channel << "\"";
                }
                DSP_PR_STATUS::ptr->SetCache(piter->GetInstance(), 0);
            }
        }

        if (uniqueChannels.size())
        {
            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);
            if (scpiSocket)
            {
                scpiSocket->WriteString(cmd.str());
                if (checkStatus)    // waits for stop confirmation
                {
                    scpiSocket->WriteStringFmt("AWG:STATus?");
                    scpiSocket->ReadString();
                }
            }
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
// UTL_DSP_PR_CLEANUP_RF_AWGS
// The property is used for very special purposes in RF environment and instantiated only by awghsb and awgks drivers.
// Depending on selected RF setup, upon  RF.ConnectAWG() RF multiplexer connects one or another type of instrument to RF generator.
// To prolong lifetime of multiplexer both drivers must stop waveform generation on channels that correspond resources configured for
// usage in RF applications.
// Another purpose is disconnect at the same time any source marker triggers that could driven either by SWG or K/S AWG.
// Depending on selected RF setup, RF.ConnectTrigger(.., DSP_TRIGGER_MARKER) sends request to connect marker either to SWG or to K/S AWG.
// Customers often omit calling RF.DisconectTrigger(.., DSP_TRIGGER_MARKER) at the end of test. That leaves SWG/AWG instrument connected to sync line.
// Then, when a different RF setup, which toggles usage of SWG and K/S AWG, is selected, another instrument gets connected to the same sync line.
// That causes electrical conflict on the sync line (only one source is allowed to drive it), thus causing failure of other instruments being triggered from AWG markers.
// To solve this problem  both drivers, in Write method of this property must disconnect all marker sources from sync lines.
///////////////////////////////////////////////////////////////////////////////

DSP_PR_CLEANUP_RF_AWGS *DSP_PR_CLEANUP_RF_AWGS::ptr;

DSP_PR_CLEANUP_RF_AWGS::DSP_PR_CLEANUP_RF_AWGS() :
        UTL_PROPERTY_INT_S(UTL_DSP_PR_CLEANUP_RF_AWGS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE), 1)
{
    DSP_PR_CLEANUP_RF_AWGS::ptr = this;
}

void DSP_PR_CLEANUP_RF_AWGS::Write(const IntS &value)
{
    //stops channels assotiated with rfRsrc resource list.
    for (Core::SlotRsrcIter slotItr(rfRsrc); !slotItr.atEnd(); ++slotItr)
    {
        int sysSlot = slotItr.getSlotId();
        SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

        std::ostringstream cmd;
        cmd << "AWG:GEN:STOP 0";
        std::set<int> uniqueChannels;

        for (Core::RsrcItemIter rsrcItr(*slotItr); !rsrcItr.atEnd(); ++rsrcItr)
        {
            int instance = rsrcItr->currInstrInfo()->getInstanceIndex() * MAX_RESOURCES_PER_M9336A + rsrcItr->getInstrRelativeId();

            if (DSP_PR_STATUS::ptr->GetCache(instance))
            {

                int channel = (instance % MAX_RESOURCES_PER_M9336A) / 2 + 1;
                if (uniqueChannels.find(channel) == uniqueChannels.end())
                {
                    uniqueChannels.insert(channel);
                    cmd << ", \"Channel" << channel << "\"";
                }
                DSP_PR_STATUS::ptr->SetCache(instance, 0);
            }

            if (uniqueChannels.size())
            {
                if (scpiSocket)
                {
                    scpiSocket->WriteString(cmd.str());
                    if (checkStatus) scpiSocket->WriteStringFmt("AWG:STATus?");    // sends request  for stop confirmation
                }
            }

            if (DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->GetCache(instance) == CONNECT_ON or DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->GetCache(instance) == CONNECT_ON)
            {
                int syncLine = DSP_PR_MARKER_SYNCLINE::ptr->GetCache(instance);

                if (syncLine != -1)
                {
                    if (cap.valid())
                    {
                        cap->setS(rsrcToken, std::string("KSAWG" + std::to_string(sysSlot) + "_EXT2"));
                        cap->setI(genToken, ~syncLine);
                    }

                    DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->SetCache(instance, CONNECT_OFF);
                    DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->SetCache(instance, CONNECT_OFF);
                    DSP_PR_MARKER_SYNCLINE::ptr->SetCache(instance, -1);
                }
            }

            if (uniqueChannels.size())
            {
                if (scpiSocket)
                {
                    if (checkStatus) scpiSocket->ReadString();    // awaits for stop confirmation
                }
            }
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Start()
DSP_PR_START *DSP_PR_START::ptr;

DSP_PR_START::DSP_PR_START(int cachSize) :
        UTL_PROPERTY_INT_PINML(UTL_DSP_PR_START, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Start()
bool DSP_PR_START::Validate(const utl_IPinML &pins, const int &value) const    //
{
    return true;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Start()
void DSP_PR_START::Write(const utl_IPinML &pins, const int &value)
{
    UTL_GENERIC_STRUCT dummy;
    DSP_PR_STOP::ptr->Write(pins, dummy);

    std::set<int> uniqueChannels;
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {

        int instance = piter->GetInstance();
        int sysSlot = piter->GetBoardSlot();
        int pxiSlot = GetPxiSlot(sysSlot);

        if (uniqueChannels.find(instance) == uniqueChannels.end())
        {
            uniqueChannels.insert(instance);
            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(piter->GetBoardSlot());
            int channel = piter->GetBoardChannel();

            if (DSP_PR_TRIGGER_CONNECT::ptr->markerChannel[sysSlot] == channel)
            {
                if (DSP_PR_TRIGGER_STATUS_MARKER_1::ptr->GetCache(instance) == CONNECT_ON or DSP_PR_TRIGGER_STATUS_MARKER_2::ptr->GetCache(instance) == CONNECT_ON)
                {
                    double delay = DSP_PR_PREPARE::ptr->markerDelay[instance];
                    if (delay != DSP_PR_MARKER_DELAY::ptr->GetCache(instance))
                    {
                        if (scpiSocket)
                        {

                            scpiSocket->WriteStringFmt("AWG:MARKer:DELay \"Channel%d\",%fms", channel, delay);

                            if (checkStatus)
                            {
                                scpiSocket->WriteStringFmt("SYST:ERR?");
                                scpiSocket->ReadString();
                            }
                        }
                        DSP_PR_MARKER_DELAY::ptr->SetCache(instance, delay);
                    }
                }
            }
        }
    }

    for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
    {
        int sysSlot = slotIter->getSlotId();
        int pxiSlot = GetPxiSlot(sysSlot);
        SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(slotIter.getSlotId());

        utl_IPinML spins(pins);
        spins.FilterToTesterBusRsrc(*slotIter);

        std::ostringstream cmd;
        cmd << "AWG:GEN:START 1";

        std::set<int> uniqueChannels;

        for (utl_IPinMLIter piter = spins.Begin(); !piter.End(); ++piter)
        {
            int instance = piter->GetInstance();
            int channel = piter->GetBoardChannel();

            if (uniqueChannels.find(channel) == uniqueChannels.end())
            {
                uniqueChannels.insert(channel);
                DSP_PR_STATUS::ptr->SetCache(piter->GetInstance(), 1);
                cmd << ", \"Channel" << channel << "\"";
            }
        }

        if (scpiSocket)
        {
            scpiSocket->WriteString(cmd.str());
        }
    }

    // Check "AWG:STATus?". The check will ensure that all commands have been processed and instrument is in sync with driver now.
    for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
    {
        int sysSlot = slotIter->getSlotId();
        int pxiSlot = GetPxiSlot(sysSlot);
        SCPI_SOCKET *scpiSocket = GetSocket(sysSlot);

        if (scpiSocket)
        {
            scpiSocket->WriteStringFmt("AWG:STATus?");
        }
    }
    for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
    {
        int sysSlot = slotIter->getSlotId();
        int pxiSlot = GetPxiSlot(sysSlot);
        SCPI_SOCKET *scpiSocket = GetSocket(sysSlot);

        if (scpiSocket)
        {
            scpiSocket->ReadString();
        }
    }
    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
}

///////////////////////////////////////////////////////////////////////////////
//
DSP_PR_CONNECT_STATE_COAX1 *DSP_PR_CONNECT_STATE_COAX1::ptr;

DSP_PR_CONNECT_STATE_COAX1::DSP_PR_CONNECT_STATE_COAX1(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>(UTL_DSP_PR_CONNECT_STATE_COAX1, UTL_PROPERTY_CACHE_ONLY, cacheSize, CONNECT_OFF)
{
    AddConstraint (CONNECT_ON);
    AddConstraint (CONNECT_OFF);
    ptr = this;
}

//////////////////////////////////////////////////////////////////////////////
//
DSP_PR_CONNECT_MODE_COAX1 *DSP_PR_CONNECT_MODE_COAX1::ptr;

DSP_PR_CONNECT_MODE_COAX1::DSP_PR_CONNECT_MODE_COAX1(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>(UTL_DSP_PR_CONNECT_MODE_COAX1, UTL_PROPERTY_CACHE_ONLY, cacheSize, DSP_MODE_SE)
{
    AddConstraint (DSP_MODE_SE);
    AddConstraint (DSP_MODE_DIFF);
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//
DSP_PR_CONNECT_STATE_COAX2 *DSP_PR_CONNECT_STATE_COAX2::ptr;

DSP_PR_CONNECT_STATE_COAX2::DSP_PR_CONNECT_STATE_COAX2(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>(UTL_DSP_PR_CONNECT_STATE_COAX2, UTL_PROPERTY_CACHE_ONLY, cacheSize, CONNECT_OFF)
{
    AddConstraint (CONNECT_ON);
    AddConstraint (CONNECT_OFF);
    ptr = this;
}

//////////////////////////////////////////////////////////////////////////////
//
DSP_PR_CONNECT_MODE_COAX2 *DSP_PR_CONNECT_MODE_COAX2::ptr;

DSP_PR_CONNECT_MODE_COAX2::DSP_PR_CONNECT_MODE_COAX2(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>(UTL_DSP_PR_CONNECT_MODE_COAX2, UTL_PROPERTY_CACHE_ONLY, cacheSize, DSP_MODE_SE)
{
    AddConstraint (DSP_MODE_SE);
    AddConstraint (DSP_MODE_DIFF);
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//
DSP_PR_CONNECT_STATE_COAX3 *DSP_PR_CONNECT_STATE_COAX3::ptr;

DSP_PR_CONNECT_STATE_COAX3::DSP_PR_CONNECT_STATE_COAX3(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>(UTL_DSP_PR_CONNECT_STATE_COAX3, UTL_PROPERTY_CACHE_ONLY, cacheSize, CONNECT_OFF)
{
    AddConstraint (CONNECT_ON);
    AddConstraint (CONNECT_OFF);
    ptr = this;
}
//////////////////////////////////////////////////////////////////////////////
//
DSP_PR_CONNECT_MODE_COAX3 *DSP_PR_CONNECT_MODE_COAX3::ptr;

DSP_PR_CONNECT_MODE_COAX3::DSP_PR_CONNECT_MODE_COAX3(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>(UTL_DSP_PR_CONNECT_MODE_COAX3, UTL_PROPERTY_CACHE_ONLY, cacheSize, DSP_MODE_SE)
{
    AddConstraint (DSP_MODE_SE);
    AddConstraint (DSP_MODE_DIFF);
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//
DSP_PR_CONNECT_STATE_COAX4 *DSP_PR_CONNECT_STATE_COAX4::ptr;

DSP_PR_CONNECT_STATE_COAX4::DSP_PR_CONNECT_STATE_COAX4(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>(UTL_DSP_PR_CONNECT_STATE_COAX4, UTL_PROPERTY_CACHE_ONLY, cacheSize, CONNECT_OFF)
{
    AddConstraint (CONNECT_ON);
    AddConstraint (CONNECT_OFF);
    ptr = this;
}

//////////////////////////////////////////////////////////////////////////////
//
DSP_PR_CONNECT_MODE_COAX4 *DSP_PR_CONNECT_MODE_COAX4::ptr;

DSP_PR_CONNECT_MODE_COAX4::DSP_PR_CONNECT_MODE_COAX4(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CONNECT_MODE>(UTL_DSP_PR_CONNECT_MODE_COAX4, UTL_PROPERTY_CACHE_ONLY, cacheSize, DSP_MODE_SE)
{
    AddConstraint (DSP_MODE_SE);
    AddConstraint (DSP_MODE_DIFF);
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
DSP_PR_ANALOG_GAIN *DSP_PR_ANALOG_GAIN::ptr;

DSP_PR_ANALOG_GAIN::DSP_PR_ANALOG_GAIN(int cacheSize) :
        UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_ANALOG_GAIN, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), cacheSize, 0.5)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
bool DSP_PR_ANALOG_GAIN::Validate(const utl_IPinML &pins, const FloatM1D &value) const    //
{
    bool const isCompatible(UTLRuntimeSupport::GetCompatibilityLevel() > 1);
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter viter(value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        double gain = *viter;
        if (isCompatible && gain == SKIP_VOID_VALUE)
            continue;    // skip unset gain (due to not selected waveform modulation and tone)

        int channel = piter->GetBoardChannel();
        int instance = piter->GetInstance();

        double min, max;

        // Channel 3 has different gain.
        if (channel == 3)
        {
            //single ended
            min = 0.18;
            max = 1.05;
            //diff
            if (DSP_PR_CONNECT_MODE_COAX1::ptr->GetCache(instance) == DSP_MODE_DIFF ||
                DSP_PR_CONNECT_MODE_COAX2::ptr->GetCache(instance) == DSP_MODE_DIFF ||
                DSP_PR_CONNECT_MODE_COAX3::ptr->GetCache(instance) == DSP_MODE_DIFF ||
                DSP_PR_CONNECT_MODE_COAX4::ptr->GetCache(instance) == DSP_MODE_DIFF ){
                min = 0.36;
                max = 2.10;
            }
        }
        else
        {
            // Limits are 0.22 - 1.32 if differential,
            // 0.11 - 0.66 if single ended
            min = 0.11;
            max = 0.66;
        }

        if (gain < min || gain > max)
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Analog Gain out of range", *piter, "InvalidValue", FloatS(gain), "Min constraint", FloatS(min), "Max constraint", FloatS(max), __FILE__, __LINE__);
            return false;
        }
    }

    return true;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
DSP_PR_AUTO_GAIN *DSP_PR_AUTO_GAIN::ptr;

DSP_PR_AUTO_GAIN::DSP_PR_AUTO_GAIN(int cacheSize) :
        UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_AUTO_GAIN, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), cacheSize, 0.5)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
bool DSP_PR_AUTO_GAIN::Validate(const utl_IPinML &pins, const FloatM1D &value) const    //
{
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter viter(value, piter);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int channel = piter->GetBoardChannel();
        int instance = piter->GetInstance();

        double gain = *viter;
        double min, max;

        // Channel 3 has different gain.
        if (channel == 3)
        {
            //single ended
            min = 0.18;
            max = 0.6291;
            //diff
            if (DSP_PR_CONNECT_MODE_COAX1::ptr->GetCache(instance) == DSP_MODE_DIFF ||
                DSP_PR_CONNECT_MODE_COAX2::ptr->GetCache(instance) == DSP_MODE_DIFF ||
                DSP_PR_CONNECT_MODE_COAX3::ptr->GetCache(instance) == DSP_MODE_DIFF ||
                DSP_PR_CONNECT_MODE_COAX4::ptr->GetCache(instance) == DSP_MODE_DIFF ){
                min = 0.36;
                max = 1.2581;
            }
        }
        else
        {
            // Limits are 0.22 - 1.32 if differential,
            // 0.11 - 0.66 if single ended
            min = 0.11;
            max = 0.66;
        }

        if (gain < min || gain > max)
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Auto Gain out of range", *piter, "InvalidValue", FloatS(gain), "Min constraint", FloatS(min), "Max constraint", FloatS(max), __FILE__, __LINE__);
            return false;
        }
    }

    return true;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
DSP_PR_DIGITAL_GAIN *DSP_PR_DIGITAL_GAIN::ptr;

DSP_PR_DIGITAL_GAIN::DSP_PR_DIGITAL_GAIN(int cacheSize) :
        UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_DIGITAL_GAIN, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), cacheSize, 1.0)
{
    ptr = this;
}

bool DSP_PR_DIGITAL_GAIN::Validate(const utl_IPinML &pins, const FloatM1D &value) const    //
{
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter viter(value, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int channel = piter->GetBoardChannel();

        double gain = *viter;
        double min = 0.0, max = 1.0;

        if (gain < min || gain > max)
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Digital Gain out of range", *piter, "InvalidValue", FloatS(gain), "Min constraint", FloatS(min), "Max constraint", FloatS(max), __FILE__, __LINE__);
            return false;
        }
    }

    return true;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
DSP_PR_GAIN *DSP_PR_GAIN::ptr;

DSP_PR_GAIN::DSP_PR_GAIN(int cacheSize) :
        UTL_PROPERTY_STRUCT_PINML(UTL_DSP_PR_GAIN, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE))
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
bool DSP_PR_GAIN::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const    //
{

    bool status = false;

    const UTL_DSP_GAIN_STRUCT &st = (const UTL_DSP_GAIN_STRUCT&) value;

    if (UTL_DSP_GAIN_DIGITAL_TASK == st.Task or UTL_DSP_GAIN_NO_TYPE_TASK == st.Task)
    {
        if (!propertyManager->ValidateProperty(UTL_DSP_PR_DIGITAL_GAIN, pins, st.Gain))
        {
            return false;
        }
    }
    else if (UTL_DSP_GAIN_ANALOG_TASK == st.Task)
    {
        if (!propertyManager->ValidateProperty(UTL_DSP_PR_ANALOG_GAIN, pins, st.Gain))
        {
            return false;
        }
    }
    else if (UTL_DSP_GAIN_AUTO_TASK == st.Task)
    {
        if (!propertyManager->ValidateProperty(UTL_DSP_PR_AUTO_GAIN, pins, st.Gain))
        {
            return false;
        }
    }
    else
    {
        std::ostringstream s;
        s << DRIVER_NAME << "Property: " << this->GetName() << ", Task: " << IntS(st.Task) << " is not supported.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        return false;
    }

    return true;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.SetGain(); DSP.GetGain()
void DSP_PR_GAIN::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTL_DSP_GAIN_STRUCT &st = (const UTL_DSP_GAIN_STRUCT&) value;

    bool const isCompatible(UTLRuntimeSupport::GetCompatibilityLevel() > 1);
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter gainItr(st.Gain, piter);
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance = piter->GetInstance();
        SITE site = piter->GetSite();
        int pinIndex = piter->GetPinIndex();
        unsigned int sysSlot = piter->GetBoardSlot();
        unsigned int pxiSlot = GetPxiSlot(sysSlot);
        unsigned int channel = piter->GetBoardChannel();

        double const gain(*gainItr);
        bool isRedundunt = true;

        if (UTL_DSP_GAIN_DIGITAL_TASK == st.Task ||
                UTL_DSP_GAIN_NO_TYPE_TASK == st.Task)
        {
            if (DSP_PR_DIGITAL_GAIN::ptr->GetCache(instance) != gain or DSP_PR_AUTO_GAIN::ptr->GetCache(instance) != 0)
            {
                DSP_PR_DIGITAL_GAIN::ptr->SetCache(instance, gain);
                DSP_PR_AUTO_GAIN::ptr->SetCache(instance, 0.0);    // zero out auto gain
                isRedundunt = false;
            }

        }
        else if (UTL_DSP_GAIN_ANALOG_TASK == st.Task)
        {
            if (isCompatible && gain == SKIP_VOID_VALUE)
                continue;    // skip unset gain (due to not selected waveform modulation and tone)
            if (DSP_PR_ANALOG_GAIN::ptr->GetCache(instance) != gain or DSP_PR_AUTO_GAIN::ptr->GetCache(instance) != 0)
            {
                DSP_PR_ANALOG_GAIN::ptr->SetCache(instance, gain);
                DSP_PR_AUTO_GAIN::ptr->SetCache(instance, 0.0);    // zero out auto gain
                isRedundunt = false;
            }
        }
        else if (UTL_DSP_GAIN_AUTO_TASK == st.Task)
        {
            if (DSP_PR_AUTO_GAIN::ptr->GetCache(instance) != gain)
            {
                DSP_PR_AUTO_GAIN::ptr->SetCache(instance, gain);
                isRedundunt = false;
            }
        }

        if (!isRedundunt)
        {
            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

            if (scpiSocket)
            {
                double analogGain = DSP_PR_ANALOG_GAIN::ptr->GetCache(instance);
                double digitalGain = DSP_PR_DIGITAL_GAIN::ptr->GetCache(instance);
                double autoGain = DSP_PR_AUTO_GAIN::ptr->GetCache(instance);

                if (digitalGain == 1)
                    digitalGain -= std::numeric_limits<float>::epsilon();

                if (autoGain > 0.0) scpiSocket->WriteStringFmt("AWG:GAIN:CONFigure \"Channel%d\", %e, %e, COMPosite", channel, autoGain, 1.0 - std::numeric_limits<float>::epsilon());
                else scpiSocket->WriteStringFmt("AWG:GAIN:CONFigure \"Channel%d\", %e, %e, INDependent", channel, analogGain, digitalGain);

                if (checkStatus)
                {
                    scpiSocket->WriteStringFmt("SYST:ERR?");
                    scpiSocket->ReadString();
                }
            }

        }
    }
}

///////////////////////////////////////////////////////////////////////////////
// DSP.SetCommonModeOffset(); DSP.GetCommonModeOffset(); DSP_CONSTR_OFFSET
DSP_PR_OFFSET *DSP_PR_OFFSET::ptr;

DSP_PR_OFFSET::DSP_PR_OFFSET(int cacheSize) :
        UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_OFFSET, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), cacheSize, 0.0)
{
    ptr = this;
}

void DSP_PR_OFFSET::GetConstraints(double &min, double &max) const    //
{
    min = -0.5;
    max = 0.5;
}

bool DSP_PR_OFFSET::Validate(const utl_IPinML &pins, const FloatM1D &value) const
{
    bool const isCompatible(UTLRuntimeSupport::GetCompatibilityLevel() > 1);
    // Test against pin type constraints if available:
    if (!LtxSoftwareUnitTest && this->GetValueType() == UTL_PROPERTY_VALUE_FLOAT_PM1D)
    {
        UTL_PROPERTY_MANAGER *propman = this->GetDriver()->GetPropertyManager();
        UTL::PINTYPE_CONSTRAINT_TYPE cs_type = propman->GetPropertyConstraintType(this->GetID());
        if (cs_type >= 0)
        {    // i.e. if a constraint type has been registered
            UTL::FloatM cs_min, cs_max;
            if (propman->GetCurrentPins()->GetConstraints(cs_type, cs_min, cs_max))
            {
                // Test for scalar value:
                if (value.GetDataConfig() == UTL::SV_SCALAR_S)
                {
                    double single_value = value.GetScalarValue();
                    // Test for scalar constraints:
                    if (cs_min.GetDataConfig() == UTL::SV_SCALAR_S &&
                            cs_max.GetDataConfig() == UTL::SV_SCALAR_S)
                    {
                        if ((!isCompatible || (isCompatible && single_value != SKIP_VOID_VALUE)) &&
                                (single_value < cs_min.GetScalarValue() || single_value > cs_max.GetScalarValue()))
                        {
                            this->SetUnitsIfUndefined((FloatM1D&) value, this->GetUnits());
                            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range", *(propman->GetCurrentPins()), UTL::NO_SITES,
                                    "Property", this->GetName(), "Value", value, "Min", cs_min, "Max", cs_max,
                                    __FILE__, __LINE__);
                            return false;
                        }
                    }
                    else if ((!isCompatible || (isCompatible && single_value != SKIP_VOID_VALUE)) &&
                            (cs_min > single_value || cs_max < single_value))
                    {    // constraints not scalar
                        this->SetUnitsIfUndefined((FloatM1D&) value, this->GetUnits());
                        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range", *(propman->GetCurrentPins()), UTL::NO_SITES,
                                "Property", this->GetName(), "Value", value, "Min", cs_min, "Max", cs_max,
                                __FILE__, __LINE__);
                        return false;
                    }
                }
                else
                {    // If not scalars
                    FloatM pvalue(UTL_VOID);
                    int pindex = 0;
                    for (PinMLIter piter = propman->GetCurrentPins()->Begin(); !piter.End(); ++piter, ++pindex)
                        if ((*piter).GetConstraints(cs_type, cs_min, cs_max))
                        {
                            pvalue = value[pindex];
                            if ((!isCompatible || (isCompatible && pvalue != SKIP_VOID_VALUE)) &&
                                    (pvalue < cs_min || pvalue > cs_max))
                            {
                                this->SetUnitsIfUndefined((FloatM1D&) value, this->GetUnits());
                                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of pin type constraints range", (*piter), UTL::NO_SITES,
                                        "Property", this->GetName(), "Value", value, "Min", cs_min, "Max", cs_max,
                                        __FILE__, __LINE__);
                                return false;
                            }
                        }
                }
                // Testing against the pin type constraints is sufficient if the property doesn't have mode-dependent constraints:
                if (this->HasConstantConstraints())
                    return true;
            }
        }
    }

    if (this->HasConstantConstraints())
    {    // if has constant constraints
         // get constraints as fundamental variables
        double mini, maxi;
        GetConstraints(mini, maxi);

        if (value.GetDataConfig() == UTL::SV_SCALAR_S)
        {    // if single value
            double single_value = value.GetScalarValue();

            // check value against constraints and return false if not valid
            if ((!isCompatible || (isCompatible && single_value != SKIP_VOID_VALUE)) &&
                    (single_value < mini || single_value > maxi))
            {
                this->SetUnitsIfUndefined((FloatM1D&) value, this->GetUnits());
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
                        *(UTL_PROPERTY::GetDriver()->GetPropertyManager()->GetCurrentPins()),
                        UTL::NO_SITES, "Property", this->GetName(), "Value", value,
                        "Min", (FloatM) mini, "Max", (FloatM) maxi, __FILE__, __LINE__);
                return false;
            }
        }
        else
        {    // if not single value
             // check value against constraints and return false if not valid
            utl_IPinMLIter ipin;
            utl_IRFloatM1DIter ivalue(value, ipin);
            for (ipin = pins.Begin(); !ipin.End(); ipin++)
                if ((!isCompatible || (isCompatible && *ivalue != SKIP_VOID_VALUE)) &&
                        (*ivalue < mini || *ivalue > maxi))
                {
                    this->SetUnitsIfUndefined((FloatM1D&) value, this->GetUnits());
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
                            (*ipin), "Property", this->GetName(), "Value", value, "Min", (FloatM) mini, "Max", (FloatM) maxi,
                            __FILE__, __LINE__);
                    return false;
                }
        }
    }
    return true;    // good value
}

void DSP_PR_OFFSET::Write(const utl_IPinML &pins, const FloatM1D &value)
{
    bool const isCompatible(UTLRuntimeSupport::GetCompatibilityLevel() > 1);
    utl_IPinMLIter piter;
    utl_IRFloatM1DIter viter(value, piter);

    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        double offset = *viter;
        if (isCompatible && offset == SKIP_VOID_VALUE)
            continue;    // skip unset offset (due to not selected waveform modulation and tone)

        unsigned int instance = piter->GetInstance();

        if (!IsRedundant(instance, offset))
        {
            unsigned int sysSlot = piter->GetBoardSlot();
            unsigned int pxiSlot = GetPxiSlot(sysSlot);
            unsigned int channel = piter->GetBoardChannel();

            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);
            if (scpiSocket)
            {
                scpiSocket->WriteStringFmt("AWG:OFFSet:VOLTage:CONFigure \"Channel%d\", %e", channel, offset);

                if (checkStatus)
                {
                    scpiSocket->WriteStringFmt("SYST:ERR?");
                    scpiSocket->ReadString();
                }

            }
            SetCache(instance, offset);
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
// DSP.SetOffsetMode(); DSP.GetOffsetMode()
DSP_PR_OFFSET_MODE *DSP_PR_OFFSET_MODE::ptr;
DSP_PR_OFFSET_MODE::DSP_PR_OFFSET_MODE(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_OFFSET_MODE>(UTL_DSP_PR_OFFSET_MODE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), cacheSize, DSP_OFFSET_GROUND)
{
    // Only GROUND is supported
    AddConstraint (DSP_OFFSET_GROUND);
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
//
DSP_PR_DUT_IMPEDANCE *DSP_PR_DUT_IMPEDANCE::ptr;

DSP_PR_DUT_IMPEDANCE::DSP_PR_DUT_IMPEDANCE(int cacheSize) :
        UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_DUT_IMPEDANCE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), cacheSize, 50.0)
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Connect()
DSP_PR_CONNECT *DSP_PR_CONNECT::ptr;

DSP_PR_CONNECT::DSP_PR_CONNECT(int cacheSize) :
        UTL_PROPERTY_STRUCT_PINML(UTL_DSP_PR_CONNECT, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY))
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Connect(); DSP.Disconnect()
bool DSP_PR_CONNECT::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const    //
{
    const UTL_DSP_CONNECT_STRUCT &st = (const UTL_DSP_CONNECT_STRUCT&) value;

    utl_IPinMLIter piter;
    utl_IREnumM1DIter pathIter(st.Path, piter);

    switch (st.Task)
    {
        case UTL_DSP_CONNECT_TASK:    //
        case UTL_DSP_DISCONNECT_TASK:

            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                switch (*pathIter)
                {
                    case DSP_TO_COAX1:    //
                    case DSP_TO_COAX2:    //
                    case DSP_TO_COAX3:    //
                    case DSP_TO_COAX4:    //
                        break;
                    default:

                    {
                        std::ostringstream s;
                        s << DRIVER_NAME << ": Path '" << strstr(DSPConnectPathS(*pathIter).GetText(), "::") + 2 << "'is not supported in DSP.Connect() and DSP.Disconnect() APIs.";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                        return false;
                    }
                        break;
                }
            }

            switch (st.Mode)
            {
                case DSP_MODE_SE:    //
                case DSP_MODE_DIFF:    //
                    break;
                default:    //
                {
                    std::ostringstream s;
                    s << DRIVER_NAME << ": Mode '" << strstr(st.Mode.GetText(), "::") + 2 << "' is not supported in DSP.Connect() and DSP.Disconnect() APIs. Only DSP_MODE_SE or DSP_MODE_DIFF modes are allowed.";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    return false;
                }
                    break;
            }

            switch (st.Method)
            {
                case CONNECT_REPLACE:    //
                    break;

                default:    //
                {
                    std::ostringstream s;
                    s << DRIVER_NAME << ": Method '" << strstr(st.Method.GetText(), "::") + 2 << "' is not supported. in DSP.Connect() and DSP.Disconnect() APIs. Only CONNECT_REPLACE is allowed";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                    return false;
                }
                    break;

            }

            break;

        default:    //
        {
            std::ostringstream s;
            s << DRIVER_NAME << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
    }
    return true;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.Connect()
void DSP_PR_CONNECT::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTL_DSP_CONNECT_STRUCT &st = (const UTL_DSP_CONNECT_STRUCT&) value;

    DSP_PR_STOP::ptr->Write(pins, st);

    utl_IPinMLIter piter;
    utl_IREnumM1DIter pathIter(st.Path, piter);

    // loop thru pins

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int sysSlot = piter->GetBoardSlot();
        int pxiSlot = GetPxiSlot(sysSlot);
        int channel = piter->GetBoardChannel();
        int instance = piter->GetInstance();

        const char *mode = NULL;
        int impedance = 50; //default impedance for both connect and disconnect
        DSP_PR_DUT_IMPEDANCE::ptr->SetCache(instance, impedance); //set local cache
        
        SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(piter->GetBoardSlot());
        
        switch (st.Task)
        {
            case UTL_DSP_CONNECT_TASK:
                if(st.Mode == DSP_MODE_DIFF){ 
                    impedance = 100;
                    DSP_PR_DUT_IMPEDANCE::ptr->SetCache(instance, impedance); //set local cache
                }
                mode = (st.Mode == DSP_MODE_SE) ? "SingleEnded" : "Differential";
                switch (*pathIter)
                {
                    case DSP_TO_COAX1:    //
                        if (!DSP_PR_CONNECT_STATE_COAX1::ptr->IsRedundant(instance, CONNECT_ON))
                        {
                            if (scpiSocket)
                            {
                                scpiSocket->WriteStringFmt("AWG:OUTPut:CONFigure \"Channel%d\", %s, %d, ON", channel, mode, impedance);

                                if (checkStatus)
                                {
                                    scpiSocket->WriteStringFmt("SYST:ERR?");
                                    scpiSocket->ReadString();
                                }
                            }
                            DSP_PR_CONNECT_STATE_COAX1::ptr->SetCache(instance, CONNECT_ON);
                            DSP_PR_CONNECT_MODE_COAX1::ptr->SetCache(instance, st.Mode);
                        }
                        break;
                    case DSP_TO_COAX2:    //
                        if (!DSP_PR_CONNECT_STATE_COAX2::ptr->IsRedundant(instance, CONNECT_ON))
                        {
                            if (scpiSocket)
                            {
                                scpiSocket->WriteStringFmt("AWG:OUTPut:CONFigure \"Channel%d\", %s, %d, ON", channel, mode, impedance);

                                if (checkStatus)
                                {
                                    scpiSocket->WriteStringFmt("SYST:ERR?");
                                    scpiSocket->ReadString();
                                }

                            }
                            DSP_PR_CONNECT_STATE_COAX2::ptr->SetCache(instance, CONNECT_ON);
                            DSP_PR_CONNECT_MODE_COAX2::ptr->SetCache(instance, st.Mode);
                        }
                        break;
                    case DSP_TO_COAX3:    //
                        if (!DSP_PR_CONNECT_STATE_COAX3::ptr->IsRedundant(instance, CONNECT_ON))
                        {
                            if (scpiSocket)
                            {
                                scpiSocket->WriteStringFmt("AWG:OUTPut:CONFigure \"Channel%d\", %s, %d, ON", channel, mode, impedance);
                            }
                            DSP_PR_CONNECT_STATE_COAX3::ptr->SetCache(instance, CONNECT_ON);
                            DSP_PR_CONNECT_MODE_COAX3::ptr->SetCache(instance, st.Mode);
                        }
                        break;
                    case DSP_TO_COAX4:    //
                        if (!DSP_PR_CONNECT_STATE_COAX4::ptr->IsRedundant(instance, CONNECT_ON))
                        {
                            if (scpiSocket)
                            {
                                scpiSocket->WriteStringFmt("AWG:OUTPut:CONFigure \"Channel%d\", %s, %d, ON", channel, mode, impedance);
                            }
                            DSP_PR_CONNECT_STATE_COAX4::ptr->SetCache(instance, CONNECT_ON);
                            DSP_PR_CONNECT_MODE_COAX4::ptr->SetCache(instance, st.Mode);
                        }
                        break;
                    default:
                        break;
                }
                break;

            case UTL_DSP_DISCONNECT_TASK:
                mode = (DSP_PR_CONNECT_MODE_COAX1::ptr->GetCache(instance) == DSP_MODE_SE) ? "SingleEnded" : "Differential";

                switch (*pathIter)
                {
                    case DSP_TO_COAX1:    //
                        if (!DSP_PR_CONNECT_STATE_COAX1::ptr->IsRedundant(instance, CONNECT_OFF))
                        {
                            if (scpiSocket)
                            {
                                scpiSocket->WriteStringFmt("AWG:OUTPut:CONFigure \"Channel%d\", %s, %d, OFF", channel, mode, impedance);

                                if (checkStatus)
                                {
                                    scpiSocket->WriteStringFmt("SYST:ERR?");
                                    scpiSocket->ReadString();
                                }

                            }
                            DSP_PR_CONNECT_STATE_COAX1::ptr->SetCache(instance, CONNECT_OFF);
                        }
                        break;
                    case DSP_TO_COAX2:    //
                        if (!DSP_PR_CONNECT_STATE_COAX2::ptr->IsRedundant(instance, CONNECT_OFF))
                        {
                            if (scpiSocket)
                            {
                                scpiSocket->WriteStringFmt("AWG:OUTPut:CONFigure \"Channel%d\", %s, %d, OFF", channel, mode, impedance);

                                if (checkStatus)
                                {
                                    scpiSocket->WriteStringFmt("SYST:ERR?");
                                    scpiSocket->ReadString();
                                }
                            }
                            DSP_PR_CONNECT_STATE_COAX2::ptr->SetCache(instance, CONNECT_OFF);
                        }
                        break;
                    case DSP_TO_COAX3:    //
                        if (!DSP_PR_CONNECT_STATE_COAX3::ptr->IsRedundant(instance, CONNECT_OFF))
                        {
                            if (scpiSocket)
                            {
                                scpiSocket->WriteStringFmt("AWG:OUTPut:CONFigure \"Channel%d\", %s, %d, OFF", channel, mode, impedance);
                            }
                            DSP_PR_CONNECT_STATE_COAX3::ptr->SetCache(instance, CONNECT_OFF);
                        }
                        break;
                    case DSP_TO_COAX4:    //
                        if (!DSP_PR_CONNECT_STATE_COAX4::ptr->IsRedundant(instance, CONNECT_OFF))
                        {
                            if (scpiSocket)
                            {
                                scpiSocket->WriteStringFmt("AWG:OUTPut:CONFigure \"Channel%d\", %s, %d, OFF", channel, mode, impedance);
                            }
                            DSP_PR_CONNECT_STATE_COAX4::ptr->SetCache(instance, CONNECT_OFF);
                        }
                        break;
                    default:
                        break;
                }
                break;

            default:
                break;
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DSP_PR_WAVEFORM_SETUP_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
DSP_PR_WAVEFORM_SETUP_READ *DSP_PR_WAVEFORM_SETUP_READ::ptr;

DSP_PR_WAVEFORM_SETUP_READ::DSP_PR_WAVEFORM_SETUP_READ(int cacheSize) :
        UTL_PROPERTY_STRUCT_PINML(UTL_DSP_PR_WAVEFORM_SETUP_READ, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE))
{
    ptr = this;
}

void DSP_PR_WAVEFORM_SETUP_READ::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value)
{
    utl_IPinMLIter piter;
    UTL_DSP_WAVEFORM_SETUP_READ_STRUCT &val = static_cast<UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&>(value);
    UTL_DSP_WAVEFORM *Waveform = val.Waveform;

    switch (val.Task)
    {
        case UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK:
            if (Waveform)
            {
                FloatM sampleRate = Waveform->GetSampleRate();
                utl_IRWFloatM1DIter sampleRateItr(val.SampleRate, piter);
                for (piter = pins.Begin(); !piter.End(); ++piter)
                {
                    *sampleRateItr = sampleRate[piter->GetSite()];
                    Waveform->SetStatus((*piter).GetPgid(), (*piter).GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
                }
            }
            break;

        default:
            {
            std::ostringstream s;
            s << DRIVER_NAME << ": Property: " << this->GetName() << ", Task: " << IntS(val.Task) << " is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return;
        }
    }
}

/////////////////////////////////////////////////////////////////////////////////////////
// DeleteWaveform(); DeleteAllWaveforms()

DSP_PR_WAVEFORM *DSP_PR_WAVEFORM::ptr;

DSP_PR_WAVEFORM::DSP_PR_WAVEFORM(int cacheSize) :
        UTL_PROPERTY_STRUCT(UTL_DSP_PR_WAVEFORM, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    ptr = this;
}

/////////////////////////////////////////////////////////////////////////////////////////
// DeleteWaveform(); DeleteAllWaveforms()
void DSP_PR_WAVEFORM::Write(const UTL_GENERIC_STRUCT &value)
{
    const UTL_DSP_WAVEFORM_STRUCT &st = (const UTL_DSP_WAVEFORM_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_DSP_WAVEFORM_DELETE_TASK:    //
        {
            // get selected pins, convert to internal and filter by hardware type
            utl_IPinML pins = UTL_GetInternalPinML(st.Waveform->GetPins());

            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); piter++)
            {

                int sysSlot = piter->GetBoardSlot();
                int pxiSlot = GetPxiSlot(sysSlot);
                int channel = piter->GetBoardChannel();
                int instance = piter->GetInstance();
                SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

                std::string waveName = rtrim(st.Waveform->GetName(), { "__I", "__Q" });

                if (scpiSocket)
                {
                    utl_HWAttr attr = pins.GetHWTypes();

                    if (attr.Contains(AWG_DRIVER::ptr->hwType))
                    {
                        std::ostringstream scmd;
                        scmd << "AWG:ARBitrary:WAVeform:CLEar \"" << waveName << channel << "\"";
                        scpiSocket->WriteString(scmd.str());
                        DSP_PR_PREPARE::ptr->waveformParams.erase(instance);

                        if (checkStatus)
                        {
                            scpiSocket->WriteStringFmt("SYST:ERR?");
                            scpiSocket->ReadString();
                        }

                    }
                }
                DSP_PR_MARKER::ptr->markerLocation.erase(waveName);
            }
            break;
        }

        case UTL_DSP_WAVEFORM_DELETE_ALL_TASK:    //
        {
            UTL_CONST_WAVEFORM_MAP_ITERATOR waveformIter;
            UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(UTL_WAVEFORM_MANAGER::GetDSPInstance()->GetFirstWaveform(waveformIter));

            while (waveform)
            {
                std::string waveName = rtrim(waveform->GetName(), { "__I", "__Q" });

                utl_IPinML pins = UTL_GetInternalPinML(waveform->GetPins());

                for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
                {
                    if (piter->GetHardwareType() == AWG_DRIVER::ptr->hwType)
                    {
                        unsigned int sysSlot = piter->GetBoardSlot();
                        unsigned int pxiSlot = GetPxiSlot(sysSlot);
                        unsigned int channel = piter->GetBoardChannel();

                        UTL_WAVEFORM_STATUS waveformStatus = waveform->GetStatus(piter->GetPgid(), piter->GetSite());

                        if (waveformStatus == UTL_WAVEFORM_STATUS_LOADED or waveformStatus == UTL_WAVEFORM_STATUS_PREPARED)
                        {
                            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);
                            if (scpiSocket)
                            {
                                std::ostringstream scmd;
                                scmd << "AWG:ARBitrary:WAVeform:CLEar \"" << waveName << channel << "\"";
                                scpiSocket->WriteString(scmd.str());

                                if (checkStatus)
                                {
                                    scpiSocket->WriteStringFmt("SYST:ERR?");
                                    scpiSocket->ReadString();
                                }
                            }
                        }
                    }
                }
                waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(UTL_WAVEFORM_MANAGER::GetDSPInstance()->GetNextWaveform(waveformIter));
            }
            DSP_PR_PREPARE::ptr->waveformParams.clear();
            DSP_PR_MARKER::ptr->markerLocation.clear();
        }
            break;

        default:    //
        {
            std::ostringstream s;
            s << DRIVER_NAME << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
            break;

    }
}

///////////////////////////////////////////////////////////////////////////////
// DSP.LoadWaveform(); DSP.LoadWaveformFromFile()
DSP_PR_WAVEFORM_LOAD *DSP_PR_WAVEFORM_LOAD::ptr;

DSP_PR_WAVEFORM_LOAD::DSP_PR_WAVEFORM_LOAD(int cacheSize) :
        UTL_PROPERTY_STRUCT_PINML(UTL_DSP_PR_WAVEFORM_LOAD, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE))
{
    ptr = this;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.LoadWaveform()
template<class DATA, class RANGE>
DATA DSP_PR_WAVEFORM_LOAD::normalize(const DATA &data, const RANGE &range)
{
    // if (data != UTL_VOID)
    {
        if (range != UTL_VOID)
        if (RANGE(1) != range)
        return data / range;
        else
        return data;
        else
        return data / MATH.Max(MATH.Abs(data));
    }
    //return data;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.LoadWaveform()
bool DSP_PR_WAVEFORM_LOAD::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const    //
{
    const UTL_DSP_WAVEFORM_LOAD_STRUCT &st = (const UTL_DSP_WAVEFORM_LOAD_STRUCT&) value;

    switch (st.Task)
    {
        case UTL_DSP_WAVEFORM_LOAD_TASK:    // Task for the LoadWaveform statement without data

            break;

        case UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK:    // Task for the LoadWaveform statement with data
        {
            IntS dataSize = st.Data.GetSize();

            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); piter++)
            {
                SITE site = piter->GetSite();
                IntS numPoints = st.Waveform->GetPoints()[site];

                if (numPoints > dataSize)
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Waveform number of points exceeds data size.", *piter, "Waveform", StringS(st.Waveform->GetName()), "Data size", dataSize, "Number of points", numPoints, __FILE__, __LINE__);
                    return false;
                }

            }
            break;
        }
        case UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK:    // Task for the LoadNormalizedWaveform statement
        {
            for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); piter++)
            {
                FloatS1D data = st.Data[piter->GetSite()];

                if (MATH.Max(data) > FloatS(1.0) or MATH.Min(data) < FloatS(-1.0))
                {
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, (string(DRIVER_NAME) + ": Waveform is out of range. Min constraint = " + to_string(-1.0) + ", max constraint = " + to_string(1.0)).c_str());
                    return false;
                }
            }
        }

            break;

        case UTL_DSP_WAVEFORM_LOAD_PINS_WITH_DATA_TASK:    // Task for the LoadWaveform statement with Individual Pin data
            break;

        case UTL_DSP_WAVEFORM_LOAD_PINS_NORMALIZED_TASK:    // Task for the LoadNormalizedWaveform statement
            break;

        case UTL_DSP_WAVEFORM_LOAD_FROM_FILE_TASK:    // Task for loading from a file
            break;

        default:    //
        {
            std::ostringstream s;
            s << DRIVER_NAME << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
            return false;
        }
            break;
    }

    return true;
}

///////////////////////////////////////////////////////////////////////////////
// DSP.LoadWaveform()
void DSP_PR_WAVEFORM_LOAD::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTL_DSP_WAVEFORM_LOAD_STRUCT &st = (const UTL_DSP_WAVEFORM_LOAD_STRUCT&) value;

    DSP_PR_STOP::ptr->Write(pins, st);

    std::string waveName = rtrim(st.Waveform->GetName(), { "__I", "__Q" });

    UTL_DSP_WAVEFORM *waveform = st.Waveform;
    UTL_DSP_WAVEFORM *waveformQ = st.WaveformQ;

    FloatM sampleRate = waveform->GetSampleRate();
    const PinML waveformPins = st.Waveform->GetPins();

    const double *startPtr;
    const double *endPtr;

    BoolM1D holdLastValue(pins.GetNumPins(), false);
    DSP_PR_STOP::ptr->Write(pins, UTL_DSP_STOP_STRUCT(UTL_DSP_STOP_TASK, holdLastValue));

    switch (st.Task)
    {
        case UTL_DSP_WAVEFORM_LOAD_TASK:    // Task for the LoadWaveform statement without data
        {

            FloatM1D IdataM1D = normalize(waveform->GenerateData(), waveform->GetRange());
            FloatM1D QdataM1D = UTL_VOID;

            if (waveformQ)
            {
                QdataM1D = normalize(waveformQ->GenerateData(), waveformQ->GetRange());
            }

            for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
            {
                utl_IPinML spins(pins);
                spins.FilterToTesterBusRsrc(*slotIter);

                std::set<int> uniqueChannels;

                for (utl_IPinMLIter piter = spins.RBegin(); !piter.End(); --piter)
                {
                    int instance = piter->GetInstance();
                    SITE site = piter->GetSite();
                    int sysSlot = piter->GetBoardSlot();
                    int pxiSlot = GetPxiSlot(sysSlot);
                    int pinChannel = piter->GetBoardChannel();
                    if (uniqueChannels.find(instance) == uniqueChannels.end())
                    {
                        uniqueChannels.insert(instance);

                        if (pinChannel % 2 == 0 and QdataM1D != UTL_VOID)
                        {
                            const FloatS1D &dataS1D = QdataM1D[piter->GetSite()];
                            dataS1D.GetPointers(startPtr, endPtr);
                        }
                        else
                        {
                            const FloatS1D &dataS1D = IdataM1D[piter->GetSite()];
                            dataS1D.GetPointers(startPtr, endPtr);
                        }

                        SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

                        if (scpiSocket)
                        {
                            DSP_PR_MARKER::ptr->markerLocation.erase(waveName);
                            scpiSocket->WriteFmt("AWG:ARBitrary:WAVeform:CREate \"Channel%d\", \"%s%d\"", pinChannel, waveName.c_str(), pinChannel);
                            scpiSocket->WriteDouble(TRANSFER_TYPE_IORQ_LOAD, st.Waveform->GetPoints()[site], startPtr);

                            if (checkStatus)
                            {
                                scpiSocket->WriteStringFmt("SYST:ERR?");
                                scpiSocket->ReadString();
                            }

                        }
                        DSP_PR_PREPARE::ptr->waveformParams.erase(instance);
                    }
                    waveform->SetStatus(piter->GetPgid(), site, UTL_WAVEFORM_STATUS_LOADED);
                }
            }
        }
            break;

        case UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK:    // Task for the LoadWaveform statement with data
        {
            const FloatM1D IdataM1D = normalize(st.Data, waveform->GetRange());
            const FloatM1D QdataM1D = normalize(st.DataQ, waveform->GetRange());

            for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
            {
                utl_IPinML spins(pins);
                spins.FilterToTesterBusRsrc(*slotIter);

                for (utl_IPinMLIter piter = spins.Begin(); !piter.End(); ++piter)
                {
                    SITE site = piter->GetSite();
                    int sysSlot = piter->GetBoardSlot();
                    int pxiSlot = GetPxiSlot(sysSlot);
                    int instance = piter->GetInstance();
                    int pinChannel = piter->GetBoardChannel();

                    if (pinChannel % 2 == 0 and QdataM1D != UTL_VOID)
                    {
                        const FloatS1D &dataS1D = QdataM1D[piter->GetSite()];
                        dataS1D.GetPointers(startPtr, endPtr);
                    }
                    else
                    {
                        const FloatS1D &dataS1D = IdataM1D[piter->GetSite()];
                        dataS1D.GetPointers(startPtr, endPtr);
                    }

                    SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

                    if (scpiSocket)
                    {
                        DSP_PR_MARKER::ptr->markerLocation.erase(waveName);
                        scpiSocket->WriteFmt("AWG:ARBitrary:WAVeform:CREate \"Channel%d\", \"%s%d\"", pinChannel, waveName.c_str(), pinChannel);
                        scpiSocket->WriteDouble(TRANSFER_TYPE_IORQ_LOAD, st.Waveform->GetPoints()[site], startPtr);

                        if (checkStatus)
                        {
                            scpiSocket->WriteStringFmt("SYST:ERR?");
                            scpiSocket->ReadString();
                        }
                    }
                    DSP_PR_PREPARE::ptr->waveformParams.erase(instance);
                    waveform->SetStatus(piter->GetPgid(), site, UTL_WAVEFORM_STATUS_LOADED);
                }
            }
        }

            break;

        case UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK:    // Task for the LoadNormalizedWaveform statement
        {
            const FloatM1D &IdataM1D = st.Data;
            const FloatM1D &QdataM1D = st.DataQ;

            for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
            {
                utl_IPinML spins(pins);
                spins.FilterToTesterBusRsrc(*slotIter);

                std::set<int> uniqueChannels;

                for (utl_IPinMLIter piter = spins.Begin(); !piter.End(); ++piter)
                {
                    int instance = piter->GetInstance();
                    SITE site = piter->GetSite();
                    int sysSlot = piter->GetBoardSlot();
                    int pxiSlot = GetPxiSlot(sysSlot);
                    int pinChannel = piter->GetBoardChannel();

                    if (uniqueChannels.find(instance) == uniqueChannels.end())
                    {
                        uniqueChannels.insert(instance);

                        if (pinChannel % 2 == 0 and QdataM1D != UTL_VOID)
                        {
                            const FloatS1D &dataS1D = QdataM1D[piter->GetSite()];
                            dataS1D.GetPointers(startPtr, endPtr);
                        }
                        else
                        {
                            const FloatS1D &dataS1D = IdataM1D[piter->GetSite()];
                            dataS1D.GetPointers(startPtr, endPtr);
                        }

                        SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);
                        if (scpiSocket)
                        {
                            DSP_PR_MARKER::ptr->markerLocation.erase(waveName);
                            scpiSocket->WriteFmt("AWG:ARBitrary:WAVeform:CREate \"Channel%d\", \"%s%d\"", pinChannel, waveName.c_str(), pinChannel);
                            scpiSocket->WriteDouble(TRANSFER_TYPE_IORQ_LOAD, st.Waveform->GetPoints()[site], startPtr);

                            if (checkStatus)
                            {
                                scpiSocket->WriteStringFmt("SYST:ERR?");
                                scpiSocket->ReadString();
                            }

                        }
                        DSP_PR_PREPARE::ptr->waveformParams.erase(instance);
                    }
                    waveform->SetStatus(piter->GetPgid(), site, UTL_WAVEFORM_STATUS_LOADED);
                }
            }
        }
            break;

        case UTL_DSP_WAVEFORM_LOAD_PINS_WITH_DATA_TASK:    // Task for the LoadWaveform statement with Individual Pin data
        {
            const FloatM2D pinData = normalize(st.PinData, waveform->GetRange());
            const int size = pinData.GetSize(1);
            utl_IPinML pins = UTL_GetInternalPinML(st.Pins);
            for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
            {
                utl_IPinML spins(pins);
                spins.FilterToTesterBusRsrc(*slotIter);

                for (utl_IPinMLIter piter = spins.Begin(); !piter.End(); ++piter)
                {
                    SITE site = piter->GetSite();
                    int sysSlot = piter->GetBoardSlot();
                    int pxiSlot = GetPxiSlot(sysSlot);
                    int instance = piter->GetInstance();
                    int pinChannel = piter->GetBoardChannel();
                    int pinIndex = piter->GetPinIndex();

                    const FloatS2D &data = pinData[piter->GetSite()];

                    data.GetPointers(startPtr, endPtr);

                    SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

                    if (scpiSocket)
                    {
                        DSP_PR_MARKER::ptr->markerLocation.erase(waveName);
                        scpiSocket->WriteFmt("AWG:ARBitrary:WAVeform:CREate \"Channel%d\", \"%s%d\"", pinChannel, waveName.c_str(), pinChannel);
                        scpiSocket->WriteDouble(TRANSFER_TYPE_IORQ_LOAD, st.Waveform->GetPoints()[site], startPtr + size * pinIndex);

                        if (checkStatus)
                        {
                            scpiSocket->WriteStringFmt("SYST:ERR?");
                            scpiSocket->ReadString();
                        }

                    }
                    DSP_PR_PREPARE::ptr->waveformParams.erase(instance);
                    waveform->SetStatus(piter->GetPgid(), site, UTL_WAVEFORM_STATUS_LOADED);
                }
            }
        }
            break;

        case UTL_DSP_WAVEFORM_LOAD_PINS_NORMALIZED_TASK:    // Task for the LoadNormalizedWaveform statement
        {
            const FloatM2D &pinData = st.PinData;
            const int size = pinData.GetSize(1);
            utl_IPinML pins = UTL_GetInternalPinML(st.Pins);
            for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
            {
                utl_IPinML spins(pins);
                spins.FilterToTesterBusRsrc(*slotIter);

                for (utl_IPinMLIter piter = spins.Begin(); !piter.End(); ++piter)
                {
                    SITE site = piter->GetSite();
                    int sysSlot = piter->GetBoardSlot();
                    int pxiSlot = GetPxiSlot(sysSlot);
                    int instance = piter->GetInstance();
                    int pinChannel = piter->GetBoardChannel();
                    int pinIndex = piter->GetPinIndex();

                    const FloatS2D &data = pinData[piter->GetSite()];

                    data.GetPointers(startPtr, endPtr);

                    SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

                    if (scpiSocket)
                    {
                        DSP_PR_MARKER::ptr->markerLocation.erase(waveName);
                        scpiSocket->WriteFmt("AWG:ARBitrary:WAVeform:CREate \"Channel%d\", \"%s%d\"", pinChannel, waveName.c_str(), pinChannel);
                        scpiSocket->WriteDouble(TRANSFER_TYPE_IORQ_LOAD, st.Waveform->GetPoints()[site], startPtr + size * pinIndex);

                        if (checkStatus)
                        {
                            scpiSocket->WriteStringFmt("SYST:ERR?");
                            scpiSocket->ReadString();
                        }

                    }
                    DSP_PR_PREPARE::ptr->waveformParams.erase(instance);
                    waveform->SetStatus(piter->GetPgid(), site, UTL_WAVEFORM_STATUS_LOADED);
                }
            }
        }
            break;

        case UTL_DSP_WAVEFORM_LOAD_FROM_FILE_TASK:    // Task for loading from a file
        {
            std::string filename = (std::string) st.Filename;

            for (Core::SlotRsrcIter slotIter(pins.GetFilteredTesterBusResource()); !slotIter.atEnd(); ++slotIter)
            {
                FILE *file = fopen(filename.c_str(), "r");

                if (!file)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, (string(DRIVER_NAME) + ": LoadWaveformFromFile() call filed. Cannot open \"" + filename + "\" file.").c_str());
                    return;
                }

                int sysSlot = slotIter->getSlotId();
                int pxiSlot = GetPxiSlot(sysSlot);
                SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(sysSlot);

                unsigned int numPoints = 0;
                double sampleRate = 0;
                double peakToAvg = 0;
                double dutyCycle = 0;
                int numParams = 4;
                std::string info;

                if (scpiSocket)
                {
                    //////////////////////////////////////////////////////////////////////////
                    // Send command and data
                    scpiSocket->WriteStringFmt("AWG:ARBitrary:WAVeform:WFMFile:LOAD %d, \"%s\"", pxiSlot, waveName.c_str());
                    scpiSocket->WriteWFMData(file);

                    //////////////////////////////////////////////////////////////////////////
                    // Retrieving waveform info
                    scpiSocket->WriteStringFmt("AWG:ARBitrary:WAVeform:WFMFile:INFO? %d", pxiSlot);
                    info = scpiSocket->ReadString();

                    numParams = sscanf(info.c_str(), "%u,%lg,%lg,%lg", &numPoints, &sampleRate, &peakToAvg, &dutyCycle);
                }

                //////////////////////////////////////////////////////////////////////////
                // updating waveform
                waveform->SetPoints(numPoints);
                waveform->SetSampleRate(numPoints);

                fclose(file);

                if (numParams != 4)
                {
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, (std::string("Wrong response received on \"AWG:ARBitrary:WAVeform:WFMFile:INFO?\": \"") + info + "\"").c_str());
                }
            }
        }
            break;

        default:

            break;
    };
}

////////////////////////////////////////////////////////////////////////////////
// RF GDT property.
DSP_PR_FILTER::DSP_PR_FILTER(int cacheSize) :
        UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>(UTL_DSP_PR_FILTER, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), cacheSize, DSP_FILTER_LOW_PASS)
{
    AddConstraint (DSP_FILTER_LOW_PASS);
}

////////////////////////////////////////////////////////////////////////////////
// RF GDT property.
DSP_PR_FILTER_FREQUENCY::DSP_PR_FILTER_FREQUENCY(int cacheSize) :
        UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), cacheSize, 5.040e8)
{
}

///////////////////////////////////////////////////////////////////////////////
void DSP_PR_FILTER_FREQUENCY::GetConstraints(double &minValue, double &maxValue) const    //
{
    minValue = 5.040e8;
    maxValue = 5.040e8;
}

////////////////////////////////////////////////////////////////////////////////
// RF GDT property. Set only by rf specific driver. Get only by RF generic GDT.
DSP_PR_OUTPUT_CLOCK_FREQUENCY::DSP_PR_OUTPUT_CLOCK_FREQUENCY(int cacheSize) :
        UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), cacheSize, 1.080e9)
{
}

///////////////////////////////////////////////////////////////////////////////
void DSP_PR_OUTPUT_CLOCK_FREQUENCY::GetConstraints(double &minValue, double &maxValue) const    //
{
    minValue = 1.080e9;
    maxValue = 1.080e9;
}

////////////////////////////////////////////////////////////////////////////////
// RF GDT property.
DSP_PR_INTERPOLATION_RATIO_SW::DSP_PR_INTERPOLATION_RATIO_SW(int cacheSize) :
        UTL_PROPERTY_UNSIGNED_PM1D(UTL_DSP_PR_INTERPOLATION_RATIO_SW, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), cacheSize, 1)
{
}

///////////////////////////////////////////////////////////////////////////////
void DSP_PR_INTERPOLATION_RATIO_SW::GetConstraints(double &minValue, double &maxValue) const    //
{
    minValue = 1;
    maxValue = 1;
}

////////////////////////////////////////////////////////////////////////////////
// RF GDT property.
DSP_PR_INTERPOLATION_RATIO_HW::DSP_PR_INTERPOLATION_RATIO_HW(int cacheSize) :
        UTL_PROPERTY_UNSIGNED_PM1D(UTL_DSP_PR_INTERPOLATION_RATIO, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), cacheSize, 1)
{
}

///////////////////////////////////////////////////////////////////////////////
void DSP_PR_INTERPOLATION_RATIO_HW::GetConstraints(double &minValue, double &maxValue) const    //
{
    minValue = 1;
    maxValue = 1;
}

///////////////////////////////////////////////////////////////////////////////
// RF GDT property. Set only by rf specific driver. Get only by RF generic GDT.
DSP_PR_CARRIER::DSP_PR_CARRIER(int cacheSize) :
        UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_CARRIER, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), cacheSize, 0)
{
}

///////////////////////////////////////////////////////////////////////////////
void DSP_PR_CARRIER::GetConstraints(double &minValue, double &maxValue) const    //
{
    minValue = 0;
    maxValue = 0;
}

////////////////////////////////////////////////////////////////////////////////
// RF GDT property. Set only by rf specific driver. Get only by RF generic GDT.
DSP_PR_SELECTED_PATTERN_NAME::DSP_PR_SELECTED_PATTERN_NAME(int cacheSize) :
        UTL_PROPERTY_STRING_PM1D(UTL_DSP_PR_SELECTED_PATTERN_NAME, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), cacheSize, "")
{
}

////////////////////////////////////////////////////////////////////////////////
//
DSP_PR_INTERPOLATION_MODE *DSP_PR_INTERPOLATION_MODE::ptr;
DSP_PR_INTERPOLATION_MODE::DSP_PR_INTERPOLATION_MODE(int cacheSize) :
        UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_INTERPOLATION_MODE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), cacheSize, false)
{
    ptr = this;
}
bool DSP_PR_INTERPOLATION_MODE::Validate(const utl_IPinML &pins, const BoolM1D &value) const
{
    return true;
}
void DSP_PR_INTERPOLATION_MODE::Write(const utl_IPinML &pins, const BoolM1D &value)
{

}

////////////////////////////////////////////////////////////////////////////////
//
DSP_PR_LOW_SAMPLING_MODE *DSP_PR_LOW_SAMPLING_MODE::ptr;
DSP_PR_LOW_SAMPLING_MODE::DSP_PR_LOW_SAMPLING_MODE(int cacheSize) :
        UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_LOW_SAMPLING_MODE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), cacheSize, false)
{
    ptr = this;
}
bool DSP_PR_LOW_SAMPLING_MODE::Validate(const utl_IPinML &pins, const BoolM1D &value) const    //
{
    return true;
}
void DSP_PR_LOW_SAMPLING_MODE::Write(const utl_IPinML &pins, const BoolM1D &value)
{

}

////////////////////////////////////////////////////////////////////////////////
//
DSP_PR_UPCONVERSION_STATUS *DSP_PR_UPCONVERSION_STATUS::ptr;
DSP_PR_UPCONVERSION_STATUS::DSP_PR_UPCONVERSION_STATUS(int cacheSize) :
        UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_UPCONVERSION_STATUS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ), cacheSize, false)
{
    ptr = this;
}
bool DSP_PR_UPCONVERSION_STATUS::Validate(const utl_IPinML &pins, const BoolM1D &value) const    //
{
    return true;
}
void DSP_PR_UPCONVERSION_STATUS::Write(const utl_IPinML &pins, const BoolM1D &value)
{

}

////////////////////////////////////////////////////////////////////////////////
//
DSP_PR_UPCONVERSION *DSP_PR_UPCONVERSION::ptr;
DSP_PR_UPCONVERSION::DSP_PR_UPCONVERSION() :
        UTL_PROPERTY_STRUCT_PINML(UTL_DSP_PR_UPCONVERSION, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ))
{
    ptr = this;
}

bool DSP_PR_UPCONVERSION::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const    //
{
    return true;
}
void DSP_PR_UPCONVERSION::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{

}

///////////////////////////////////////////////////////////////////////////////
// AWGKS_DRIVER
AWG_DRIVER *AWG_DRIVER::ptr;    // pointer to driver object

AWG_DRIVER::AWG_DRIVER() :
        UTL_DRIVER("awgks", "dsp", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    AWG_DRIVER::ptr = this;
    hwType = RegisterHardwareType(HWTYPE);
}

///////////////////////////////////////////////////////////////////////////////
//
AWG_DRIVER::~AWG_DRIVER()
{
}

///////////////////////////////////////////////////////////////////////////////
// CUSTOMIZED RESOURCE_DESCRIPTOR  What it is for?
class RESOURCE_DESCRIPTOR: public UTL_RESOURCE_DESCRIPTOR
{
    public:
        RESOURCE_DESCRIPTOR(std::string const &resource_type_name, int num_channels_per_board, int num_resources_per_channel, int instance_offset, evC_PinResourceType legacy_resource_type);
        virtual bool GetIndirectTriggerFlag();    // trigger flag
};

RESOURCE_DESCRIPTOR::RESOURCE_DESCRIPTOR(std::string const &resource_type_name, int num_channels_per_board, int num_resources_per_channel, int instance_offset, evC_PinResourceType legacy_resource_type) :
        UTL_RESOURCE_DESCRIPTOR(resource_type_name, num_channels_per_board, num_resources_per_channel, instance_offset, legacy_resource_type, UTL::PINTYPE_DSP_PIN)
{
    /* Intentionally left Blank */
}

bool RESOURCE_DESCRIPTOR::GetIndirectTriggerFlag()
{
    return true;
}

void AWG_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{

    // Determine tester type. Must be done only after board inventory in UTLDriverManager::bootTP()
    if (Core::TesterBusIf().getSystemConfiguratorName().empty()) return;    // no tester type found (when no user_config)
    UTL_RESOURCE_DESCRIPTOR *rsrcDesc = NULL;

    // if runtime
    if (UTL_DRIVER_MODE_RUNTIME == driver_mode)
    {
        // create new resource descriptor
        rsrcDesc = new RESOURCE_DESCRIPTOR(HWTYPE, 3, 2, 1, EVc_AnalogPin);

        // add hardware types
        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = hwType;
        boardInfo.BoardName = BOARD_NAME;
        boardInfo.PartNumber = "118-8431";
        boardInfo.Revision = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;

        rsrcDesc->AddHardwareType(hwType, boardInfo);
        rsrcDesc->SetPrefix("AWG");
        rsrcDesc->SetSuffixes( { "P", "N" });

        RegisterResource(rsrcDesc);
    }

    int cacheSize = MAX_RESOURCES_PER_M9336A * 16;    // MAX_RESOURCES_PER_M9336A * MAX_PXI_BOARDS

    RegisterProperty(new DSP_PR_TIMEOUT());

    // Initialize
    RegisterProperty(new DSP_PR_INITIALIZE(cacheSize));

    // Constraints
    RegisterProperty(new DSP_PR_LOOP_COUNT(cacheSize));
    RegisterProperty(new DSP_PR_POINTS(cacheSize));
    RegisterProperty(new DSP_PR_SAMPLE_RATE(cacheSize));

    // Triggers
    RegisterProperty(new DSP_PR_TRIGGER_STATUS_MARKER_1(cacheSize));
    RegisterProperty(new DSP_PR_TRIGGER_STATUS_MARKER_2(cacheSize));
    RegisterProperty(new DSP_PR_TRIGGER_STATUS_START(cacheSize));
    new DSP_PR_TRIG_SYNCLINE(cacheSize);
    new DSP_PR_MARKER_SYNCLINE(cacheSize);
    RegisterProperty(new DSP_PR_TRIGGER_CONNECT(cacheSize));

    // Markers
    RegisterProperty(new DSP_PR_MARKER_STATE(cacheSize));
    RegisterProperty(new DSP_PR_MARKER1_STATE(cacheSize));
    RegisterProperty(new DSP_PR_MARKER2_STATE(cacheSize));
    RegisterProperty(new DSP_PR_MARKER(cacheSize));

    // DSP.SetGain(); DSP.GetGain()
    RegisterProperty(new DSP_PR_ANALOG_GAIN(cacheSize));
    RegisterProperty(new DSP_PR_AUTO_GAIN(cacheSize));
    RegisterProperty(new DSP_PR_DIGITAL_GAIN(cacheSize));
    RegisterProperty(new DSP_PR_GAIN(cacheSize));

    RegisterProperty(new DSP_PR_OFFSET(cacheSize));
    RegisterProperty(new DSP_PR_OFFSET_MODE(cacheSize));

    // DSP.Conenct(); DSP.Disconnect()
    RegisterProperty(new DSP_PR_CONNECT_STATE_COAX1(cacheSize));
    RegisterProperty(new DSP_PR_CONNECT_MODE_COAX1(cacheSize));
    RegisterProperty(new DSP_PR_CONNECT_STATE_COAX2(cacheSize));
    RegisterProperty(new DSP_PR_CONNECT_MODE_COAX2(cacheSize));
    RegisterProperty(new DSP_PR_CONNECT_STATE_COAX3(cacheSize));
    RegisterProperty(new DSP_PR_CONNECT_MODE_COAX3(cacheSize));
    RegisterProperty(new DSP_PR_CONNECT_STATE_COAX4(cacheSize));
    RegisterProperty(new DSP_PR_CONNECT_MODE_COAX4(cacheSize));
    RegisterProperty(new DSP_PR_DUT_IMPEDANCE(cacheSize));
    RegisterProperty(new DSP_PR_CONNECT(cacheSize));

    RegisterProperty(new DSP_PR_PREPARE(cacheSize));
    RegisterProperty(new DSP_PR_START(cacheSize));
    new DSP_PR_STATUS(cacheSize);
    new DSP_PR_MARKER_DELAY(cacheSize);
    RegisterProperty(new DSP_PR_STOP(cacheSize));

    // Waveforms
    RegisterProperty(new DSP_PR_WAVEFORM(cacheSize));
    RegisterProperty(new DSP_PR_WAVEFORM_LOAD(cacheSize));
    RegisterProperty(new DSP_PR_WAVEFORM_SETUP_READ(cacheSize));

    RegisterProperty(new DSP_PR_INTERPOLATION_RATIO_SW(cacheSize));
    RegisterProperty(new DSP_PR_INTERPOLATION_RATIO_HW(cacheSize));
    RegisterProperty(new DSP_PR_CARRIER(cacheSize));
    RegisterProperty(new DSP_PR_FILTER(cacheSize));
    RegisterProperty(new DSP_PR_FILTER_FREQUENCY(cacheSize));
    RegisterProperty(new DSP_PR_OUTPUT_CLOCK_FREQUENCY(cacheSize));
    RegisterProperty(new DSP_PR_SELECTED_PATTERN_NAME(cacheSize));

    RegisterProperty(new DSP_PR_INTERPOLATION_MODE(cacheSize));
    RegisterProperty(new DSP_PR_LOW_SAMPLING_MODE(cacheSize));

    RegisterProperty(new DSP_PR_UPCONVERSION());
    RegisterProperty(new DSP_PR_UPCONVERSION_STATUS(cacheSize));
    RegisterProperty(new DSP_PR_CLEANUP_RF_AWGS());
    
    for (LTXC::Core::RsrcItemIter rsrcItr(Core::Resource("AWGKS")); !rsrcItr.atEnd(); ++rsrcItr)
    {
        int relativeId = rsrcItr->getInstrRelativeId();
        if (relativeId % 2 == 0 and relativeId % 6 < 4)    // elimimnates pins 1N, 2N, 3P and 3N, leaving only  1P and 2P, which are used by RF APIs.
        {
            rfRsrc += rsrcItr.getResourceItem();
        }
    }

    propertyManager = GetPropertyManager();
}

///////////////////////////////////////////////////////////////////////////////
//
void AWG_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
    // process events
    switch (driver_event)
    {
        case UTL_DRIVER_EVENT_POWER_CYCLED:    //
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:    //
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    //
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:    //
            InitializeAllBoards();
            break;

        default:
            break;
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void AWG_DRIVER::InitializeAllBoards()
{
    bool resourcesAreVaid;
    Core::Resource resources("AWGKS", &resourcesAreVaid);
    
    if (resourcesAreVaid)
    {
        std::string ksSlot(std::to_string(resources.getFirstResourceItem().getInstrInfo().getSlotId()));
        Core::Resource ksRsrcExt1("KSAWG" + ksSlot + "_EXT1");
        Core::Resource ksRsrcExt2("KSAWG" + ksSlot + "_EXT2");
        if (ksRsrcExt1.any() or ksRsrcExt2.any())
        {
            cap = Cosmos::CapArea::rootArea("");    // Re-create with current process cap each time. Prior cap will auto destroy
            cap->setAreaName(syncToken);    // Set to the syncToken area
        }

        for (Core::SlotRsrcIter slotIter(resources); !slotIter.atEnd(); ++slotIter)
        {
            SCPI::SCPI_SOCKET *scpiSocket = SCPI::GetSocket(slotIter.getSlotId());
            if (scpiSocket)
            {
                int pxiSlot = GetPxiSlot(slotIter.getSlotId());

                scpiSocket->WriteStringFmt("AWG:STATus?");
                string state = scpiSocket->ReadString();

                if (state != "\"Configuration,Configuration,Configuration\"")
                {
                    scpiSocket->WriteStringFmt("AWG:GEN:STOP 1, \"Channel1\", \"Channel2\", \"Channel3\"");
                    scpiSocket->WriteStringFmt("AWG:STATus?");
                    state = scpiSocket->ReadString();
                }

                if (state != "\"Configuration,Configuration,Configuration\"")
                {
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, (string(DRIVER_NAME) + ": Instrument in Slot" + to_string(slotIter->getSlotId()) + " is in unexpected state \"" + state + "\"").c_str());
                }

                scpiSocket->WriteStringFmt("AWG:ARBitrary:WAVeform:ENDian LITTle");

                for (int channel = 1; channel <= maxChannel; channel++)
                {
                    scpiSocket->WriteStringFmt("AWG:TRIGger:CONFigure \"Channel%d\", \"Immediate\"", channel);

                    if (checkStatus)
                    {
                        scpiSocket->WriteStringFmt("SYST:ERR?");
                        scpiSocket->ReadString();
                    }

                    scpiSocket->WriteStringFmt("AWG:MARKer:CONFigure:REMove \"Channel%d\"", channel);

                    if (checkStatus)
                    {
                        scpiSocket->WriteStringFmt("SYST:ERR?");
                        scpiSocket->ReadString();
                    }

                    scpiSocket->WriteStringFmt("AWG:TRIGger:THReshold:CONFigure  \"External1\", 1.0");

                    if (checkStatus)
                    {
                        scpiSocket->WriteStringFmt("SYST:ERR?");
                        scpiSocket->ReadString();
                    }
                }
            }
        }
        InitializeEntirePropertyCache();

        DSP_PR_MARKER::ptr->markerLocation.clear();
        DSP_PR_TRIGGER_CONNECT::ptr->markerChannel.clear();
        DSP_PR_PREPARE::ptr->waveformParams.clear();
        DSP_PR_TRIG_SYNCLINE::ptr->InitializeCache();
        DSP_PR_MARKER_SYNCLINE::ptr->InitializeCache();
        DSP_PR_STATUS::ptr->InitializeCache();
        DSP_PR_MARKER_DELAY::ptr->InitializeCache();
    }
}

///////////////////////////////////////////////////////////////////////////////
//
void AWG_DRIVER::InitializeEntirePropertyCache()
{
    for (int id = 0; id < GetPropertiesNum(); id++)
        if (GetProperty(id)) GetProperty(id)->InitializeCache();
}

///////////////////////////////////////////////////////////////////////////////
//
void AWG_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &ok_to_unload)
{
    ok_to_unload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, ok_to_unload, BoardIDs, HWTYPE);
}

///////////////////////////////////////////////////////////////////////////////
// returns true if diag program
bool AWG_DRIVER::IsDiag()
{
    return UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG;
}

}
