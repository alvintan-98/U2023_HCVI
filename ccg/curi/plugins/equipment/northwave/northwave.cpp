// Copyright (c) 2006, Credence Systems Corporation, Integration Software Group
//
//   northwave.cpp :
//  Supports Kalos Device Interface Library
//
//  Version 3.0
//  Updated by: Andrew Gilligan
//  Last Update: 8/16/06
//

#ifdef KALOS_KPH_MODE

#include <kph.h>
bool useFRcmd = false;
bool newStart = true;

#else

#include <kph2curi_helper.h>
#include <cmos_PrecisionTimer.h> // for _SLEEP_MSEC_


#define kph_initialize  theHandler::kph_init
#define kph_start       theHandler::kph_go
#define kph_DevReady    theHandler::kph_isReady
#define kph_SendBinInfo theHandler::kph_binOut

class theHandler : public kph_helper {
    bool useFRcmd;
    bool newStart;

public:
    theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev, false) { useFRcmd = false; newStart = true;
}
    kph_return kph_init(void);
    kph_return kph_go(void);
    kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
    kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    theHandler *handler = new theHandler(ctrl, "Northwave", "4.0");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}


#endif // (!defined(CMOS_PHIF_EXPORTS))

#define SRQ_READY (SRQ_VALID | 0x01)

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// ****************************************************************
//  prober/handler Routines
// ****************************************************************

kph_return kph_initialize(void)
{
    // This is called once only and is the very first function called in
    // this driver.
    //
    ph_set_numSites(32);

    char buf[256];
    if (ph_get_kpi_string("USE_FR_COMMAND", buf)) {
        if      (_STRNICMP_("true", buf) == 0) useFRcmd = true;
        else if (_STRNICMP_("q", buf) == 0) useFRcmd = true;
    }



    return 1;
}

kph_return kph_start(void)
{
    // This is called each time the start button on front panel is pressed.
    clearGPIB_buffer();
    newStart = true;
    return 1;
}



/******************************************************************************\
*
*   FUNCTION:   kph_DevReady
*
*   PURPOSE:    wait for device to be ready for testing
*
*   INPUTS:
*
*   RETURNS:    Return code of K_OKAY or knet error
*
*   REMARKS:    the returned activeDuts array indicates which
*           devices are ready to test in most cases, DUT mask
*           will be 0 to indicate no devices ready to test
*                   the prober will indicate all DUT sites ready to
*                   test after DLSendBinInfo has been sent results
*                   for all DUT sites and indexed to next die location
*
*   EXAMPLE:
*
\******************************************************************************/
kph_DevEvent kph_DevReady (int numDuts, int *activeDuts)
{
    static char buf[512], *p;
    char *stopstr;

#if 0 // Changed this to do a direct poll instead of ibwait for Northwave handler.
    int spoll = 0;
    spoll = ph_serial_poll();
    if ((spoll & SRQ_VALID) != SRQ_VALID) return DEV_NOT_READY;
#else
    unsigned char dRSP = ph_directRSP();
    if ((dRSP & SRQ_VALID) != SRQ_VALID) {
        _SLEEP_MSEC_(10); // So we do not lock up the CPU
        return DEV_NOT_READY;
    }
#endif



//
// If we get this far, then should be ready to test.
//
// Check if devices in socket.
//
    if (newStart && useFRcmd) {
        if (phQuery("FR?", buf, 512) < 0) {
            return DEV_COMM_ERROR;
        }

        if (_STRNICMP_("FR1", buf) != 0) {
            return DEV_NOT_READY;
        }
        newStart = false;
    }
//    spoll = ph_serial_poll();
//  if (spoll != SRQ_READY) return DEV_NOT_READY;
//
// Get the sites to test.
//
    if (phQuery("FULLSITES?", buf, 512) < 0) {
        return DEV_COMM_ERROR;
    }

    if (_STRNICMP_("Fullsites ", buf) != 0) {
        return DEV_NOT_READY;
    }

    // Response: FullSites FFFFFFFF
    // Each hex char is 4 sites
    // 1 = ON, 0 = OFF
    // MSB = Max site, LSB = site 0
    unsigned long onsite;

    // Set up variables
    //  p points to the onsite string.
    p = buf + strlen("FullSites ");
    onsite = strtoul(p, &stopstr, 16);

    //  i is the loop index for checking the 32 bits in onsite.
    int i;
    for (i=0; i<32; i++)
    {
        if (onsite & (0x01<<i)) {
        // for each bit set in onsite, set activeDuts[current dut].
            activeDuts[i] = 1;
        }
    }

    return DEV_READY;   // indicate device not yet ready to test
} // end DLDevReady

/******************************************************************************\
*
*   FUNCTION:   kph_SendBinInfo
*
*   PURPOSE:    Bin device:
*
*   BINON 87654321,87654321,87654321,87654321;CR LF
*         ^        ^        ^        ^
*             32       24       16       8
*
*   INPUTS:     pResult
*             result struct passed from target
*
*   RETURNS:    K_OKAY or knet error
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{
    static char binOut[2048], echo[2048];
    char *p1, *p2;
    int i, retry = 0;

    sprintf(binOut, "BINON:");
    for (i = nDuts - 1; i >= 0; i--) {
        sprintf(binOut, "%s%x", binOut, (activeDuts[i] == 1 ? hardBin[i] : 0x0));
        if (i%8 == 0)
            sprintf(binOut, "%s%c", binOut, (i > 0 ? ',' : ';'));
    }

    while (retry < 2) {
        if (phQuery(binOut, echo, sizeof(echo)) < 0) return K_DEV_COMM_ERR;
        p1 = binOut + sizeof ("BINON:");
        p2 = echo + sizeof ("ECHO:");
        if (strcmp (p1,p2) == 0) {
            phWrite ("ECHOOK");
            break;
        } else {
            phWrite ("ECHONG");
            retry++;
        }
    }

    return K_OKAY;
} // SendBinInfo
