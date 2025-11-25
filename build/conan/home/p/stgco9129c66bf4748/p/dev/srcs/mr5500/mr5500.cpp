/*!
 * \addtogroup mr5500Driver mr5500
 * \ingroup curiEquipModules
 *
 * \section curimr5500Driver mr5500 Module
 * \deprecated Use the \ref fullsitesDriver driver instead.
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping<th>Get Test Sites Command</th><th>Bin Command</th></tr>
 * <TR><TD>\ref curiNiGpibComms <TD>No<td>"FULLSITES ?"</td><td>"BINON 4,3;"</td></tr>
 * </TABLE><br>
 * The mr5500 module does not react to any CURI settings, except \ref curiAllEquipSettings.
 * It does not update any CURI settings.
 *
 * \par Example Configuration File Entry
 *
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip Library="mr5500"
 * \until /Equipment
 *
 */
// Copyright (c) 2000, Credence Systems Corporation, International Applications
//
//  Mirae MR5500.cpp :
//  Supports Kalos Device Interface Library
//
// MR5500.cpp : Defines the initialization routines for the DLL.
//

#ifdef KALOS_KPH_MODE

#include <kph.h>

#else // (!defined(CMOS_PHIF_EXPORTS) && (defined(WIN32) || defined(_WINDOWS)))

#include <kph2curi_helper.h>


#define kph_initialize  theHandler::kph_init
#define kph_start       theHandler::kph_go
#define kph_DevReady    theHandler::kph_isReady
#define kph_SendBinInfo theHandler::kph_binOut

class theHandler : public kph_helper {

public:
    theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev, false) {}
    kph_return kph_init(void);
    kph_return kph_go(void);
    kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
    kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);
};


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    theHandler *handler = new theHandler(ctrl, "MR5500", "4.0");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

#endif // (!defined(CMOS_PHIF_EXPORTS))

#define SRQ_DEVICE_READY 0x47
#define SRQ_ACTIVE_JAM 0x3D

#define _SIMPLE_FLOW_  0

static int skipSpoll = 0;


// ****************************************************************
//  prober/handler Routines
// ****************************************************************

kph_return kph_initialize(void)
{
    // This is called once only and is the very first function called in
    // this driver.
    //
    ctrl().sendCuriMessage("Warning","The mr5500 driver is deprecated and relaced by fullsites driver.");
    ph_gpibTerm(LF_TERM);

    return 1;
}


kph_return kph_start(void)
{
    // This is called each time the start button on front panel is pressed.

    char buf[512];

    clearGPIB_buffer();


    if (phQuery("TESTSET ?", buf, 512)<0) return 0;

    unsigned int numDuts, steps, rows;

    sscanf (buf, "TestSet %d,%d,%x", &numDuts, &steps, &rows);

    skipSpoll = 1;

    ph_set_numSites(numDuts);

    phQuery("VERSION ?", buf, 512);  //We will Grab this in NI spy log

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
*   RETURNS:    pDUT_mask, DUTs available for testing, and return code of K_OKAY or knet error
*
*   REMARKS:    the returned DUT mask indicates which devices are ready to test
*           in most cases, DUT mask will be 0 to indicate no devices ready to test
*           the prober will indicate all DUT sites ready to test after DLSendBinInfo
*           has been sent results for all DUT sites and indexed to next die location
*
*   EXAMPLE:
*
\******************************************************************************/
kph_DevEvent kph_DevReady (int numDuts, int *activeDuts)
{
    static char buf[512], *p, frBuf[32];
    int spoll = 0;
    int doFRcheck = 0;
    static int fullFRcheck = 0;
    #if (_SIMPLE_FLOW_ == 1)
        static int didFRchk = 0;
    #endif
    if (!skipSpoll) { // We skip wait/spoll after the first load of the dll, incase the serial
                      // poll was already sent and we missed it (clearGPIB_buffer would skip it).
       spoll = ph_serial_poll();
       if ((spoll & SRQ_ACTIVE_JAM) == SRQ_ACTIVE_JAM) doFRcheck = 1;
       else if (spoll != SRQ_DEVICE_READY) return DEV_NOT_READY;
    }
    else {
        spoll = ph_directRSP();
        if (spoll != SRQ_DEVICE_READY) doFRcheck = 2;
    }


    if (doFRcheck) {
#if (_SIMPLE_FLOW_ == 1)
        if (didFRchk) return DEV_NOT_READY;
        if (phQuery("FR ?", frBuf, 32) < 0) return DEV_COMM_ERROR;
        didFRchk = 1; // Only allow once per test, let handler do rest.
#else
        if (phQuery("FR ?", frBuf, 32) < 0) return DEV_COMM_ERROR;
#endif
        int started = 0;
        char *p;

        p = buf;
        p += 2;
        sscanf(p, "%d", &started);



#if (_SIMPLE_FLOW_ == 1)
        if (!started) return DEV_NOT_READY;
#else
        if (!started) {
            clearGPIB_buffer(); // Insure the bus is clean for this section.
            if (phQuery("START", buf, 512) < 0) return DEV_COMM_ERROR;

            if (fullFRcheck < 5) {
                fullFRcheck++;
                return DEV_NOT_READY;
            }

            fullFRcheck = 0; // Only do the following check every one in 5 max.

#if 0
            char stat_buf[32], jam_stat[32], jam_que[192];
            static char ret_buf[COMMENT_STR_LEN]; // COMMENT_STR_LEN == 256

            phQuery("STATUS ?", stat_buf, 32);
            phQuery("JAM ?", jam_stat, 32);
            phQuery("JAMQUE ?", jam_que, 192);

            sprintf(ret_buf, "(%s), (%s), (%s)", stat_buf, jam_stat, jam_que);
#endif


            return DEV_NOT_READY;
        }
#endif
    }

    skipSpoll = 0;
    fullFRcheck = 0;


//
// If we get this far, then should be ready to test.
//
// Get the sites to test.
//
    if (phQuery("FULLSITES ?", buf, 512) < 0) {
        return DEV_COMM_ERROR;
    }

//    if (_strnicmp(buf, "fullsites ", strlen("fullsites "))) // This would be better as it ignores case.
    if (strncmp(buf, "FullSites ", strlen("FullSites "))) {
        return DEV_COMM_ERROR;
    }

    // Response: FullSites FFFFFFFF
    // Each hex char is 4 sites
    // 1 = ON, 0 = OFF
    // MSB = Max site, LSB = site 0
    int i,j,k,l, testing = 0;
    unsigned int onsite,site_mask;
    char c;


    // Set up loop variables
    //  p points to the onsite string.
    //  i is the current dut number.
    //  j is the index into the onsite string.
    //      Note: process onsite string from LSB to MSB.
    //  k is the number of hex characters in the onsite string.
    p = buf + strlen("FullSites ");
    k = strlen(p); // Number of times to run mask
    for (i = 0, j = k-1; j >= 0; j--)
    {
        // get the next onsite character and convert to int.
//      onsite = atoi((char *)(p+j));
        c = *(p+j);
        onsite = ((c & 0x40) ? ((0x0F & c) + 9) : (0x0F & c));



        //  l is the loop index for checking the 4 bits in the onsite hex char.
        for (l = 0, site_mask=0x01; ((l < 4) && (i < numDuts)); l++, i++, site_mask<<=1)
        {

            // for each bit set in onsite, set activeDuts[current dut].
            if (onsite & site_mask)
            {
                testing++;
                activeDuts[i] = 1;
            }
        }
    }

    #if (_SIMPLE_FLOW_ == 1)
        didFRchk = 0; // Reset for next test in case needed.
    #endif
    return DEV_READY;
} // end DLDevReady

/******************************************************************************\
*
*   FUNCTION:   DLSendBinInfo
*
*   PURPOSE:    Bin device:  BINON 87654321,87654321,87654321,87654321;CR LF
*                                  ^        ^        ^        ^
*                                  32       24       16       8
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
    static char echo[2048];
    std::string binOut("BINON ");
    int i, retry = 0;

    for (i = nDuts - 1; i >= 0; i--)
    {
        binOut += ((activeDuts[i] == 1) ? ctrl().number2HexStr(hardBin[i]) : "a");
        if (i%8 == 0)
            binOut += ((i > 0) ? ',' : ';');
    }

    while (retry < 2)
    {
        if (phQuery(binOut.c_str(), echo, 2048) < 0)
            return K_DEV_COMM_ERR;

        const char *p1 = binOut.c_str() + sizeof("BINON ");
        const char *p2 = echo + sizeof ("BinOn ");


        if (_STRNICMP_(p1,p2) == 0)
        {
            phWrite ("ECHOOK");
            break;
        }
        else
        {
            phWrite ("ECHONG");
            retry++;
        }
    }

    // Send the version command to sort bins, seems to be needed.

//  quickClearGPIB(); // Poll and clr
//  phQuery("VERSION?", buf, 2048);
    // We ignore the result as per description in the GPIB manual

    return K_OKAY;
} // SendBinInfo
