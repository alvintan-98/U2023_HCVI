#include "reddragon.h"
#include "reddragon_external_mux.h"
#include "support_lib/scpi/SCPI.h"
#include "config/pxi_X40872/X40872_globals.h"
using namespace std;

using namespace SCPI;

namespace REDDRAGON {

///////////////////////////////////////////////////////////////////////////////
//
UTL_REDDRAGON_PR_AWG_EXTERNAL::UTL_REDDRAGON_PR_AWG_EXTERNAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
        UTL_PROPERTY_BOOL_S(property_id, description, -1)
{
    Write(false);
}

///////////////////////////////////////////////////////////////////////////////
//
UTL_REDDRAGON_PR_AWG_EXTERNAL::~UTL_REDDRAGON_PR_AWG_EXTERNAL()
{
}

//////////////////////////////////////////////////////////////////////////////
//
void UTL_REDDRAGON_PR_AWG_EXTERNAL::Write(const BoolS& value)
{
    if (!IsRedundant(value))
    {
        // Calls SWG (awghsb.cpp) and K/S AWG (awgks.cpp) to stop wavefrom generation (get into idle state) and diconnect markers from sync lines
        // for channels connected to multiplexer.
        // That is needed to prevent hot switching and potential conflicts on sync lines
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CLEANUP_RF_AWGS, IntS(0));

        // Switching of multiplexer(s)
        for (int instance = 0; instance<2 ; instance++)
        {
            SCPI_SOCKET* socket = GetSocket(LTXC::UTL_X40872_NAME, instance);

            if (socket)
            {
                int sysSlotNo = GetSysSlot(LTXC::UTL_X40872_NAME, instance);
                int pxiSlotNo = GetPxiSlot(sysSlotNo);
                if (value == false)
                    socket->WriteStringFmt("ROUTE:CLOSE(@%1d104,%1d204,%1d301,%1d401)", pxiSlotNo, pxiSlotNo, pxiSlotNo, pxiSlotNo);
                else
                    socket->WriteStringFmt("ROUTE:CLOSE(@%1d101,%1d201,%1d304,%1d404)", pxiSlotNo, pxiSlotNo, pxiSlotNo, pxiSlotNo);
                string result = socket->ReadString();
                if (result != "OK, OK, OK, OK")
                {
                    if (0) //debug
                    {
                        socket->WriteString("--info");
                        for (int i = 0; i < 6; i++)
                            cout << "-- " << socket->ReadString() << endl;
                    }
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, (string(__PRETTY_FUNCTION__) + ": " + LTXC::UTL_X40872_NAME + " responded with \"" + result + "\".").c_str());
                    return;
                }

            }
        }
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(EXTERNAL_RF_MULTIPLEXER_DELAY);
        SetCache(value);
    }
}

} //namespace
