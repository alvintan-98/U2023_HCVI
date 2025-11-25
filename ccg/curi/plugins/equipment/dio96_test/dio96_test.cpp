// Copyright (c) 2005, Credence Systems Corporation, International Applications
// 
//   dio96_test.cpp :
//

#if (defined(WIN32) || defined(_WINDOWS))
#include "stdafx.h"
#endif

#define TTL_MAX_SITES	8
#define EOT_SITE1	0x01
#define EOT_SITE2	0x04
#define EOT_SITE3	0x10
#define EOT_SITE4	0x40
#define EOT_SITE5	0x02
#define EOT_SITE6	0x08
#define EOT_SITE7	0x20
#define EOT_SITE8	0x80
static unsigned long eotLines[] = { EOT_SITE1, EOT_SITE2, EOT_SITE3, EOT_SITE4, EOT_SITE5, EOT_SITE6, EOT_SITE7, EOT_SITE8 }; 

#ifdef KALOS_KPH_MODE

#include <kph.h>

#else // (!defined(CMOS_PHIF_EXPORTS) && (defined(WIN32) || defined(_WINDOWS)))

#include <kph2curi_helper.h>
#include <cmos_PrecisionTimer.h>


#define kph_initialize  theHandler::kph_init
#define kph_start       theHandler::kph_go
#define kph_DevReady    theHandler::kph_isReady
#define kph_SendBinInfo theHandler::kph_binOut

class theHandler : public kph_helper {
public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev, (long) TTL_MAX_SITES) {}
	kph_return kph_init(void);
	kph_return kph_go(void);
	kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
	kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "dio_96_test", "2.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}


#endif // (!defined(CMOS_PHIF_EXPORTS))

#include <iostream>
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

long g_maxBin = 8;
long g_binTime = 90;

enum TTL_BinType {
		BIN_HEX,
		BIN_BCD,
		BIN_PARALLEL,
		BIN_BINARY
};

TTL_BinType g_binType = BIN_PARALLEL;

unsigned long convertBin(unsigned long& bin, TTL_BinType binType = BIN_PARALLEL);

// ****************************************************************
//	handler Routines
// ****************************************************************

kph_return kph_initialize(void)
{
	// This is called once only and is the very first function called in
	// this driver.
	//

   long nSites = TTL_MAX_SITES;

    char buf[1024];

    if (ph_get_kpi_string("Sites Supported", buf)) {
        long val = TTL_MAX_SITES;
        if (sscanf(buf, "%ld", &val) == 1) {
            if (val < TTL_MAX_SITES) nSites = val;
        }
    }
    ph_set_numSites(nSites);

    if (ph_get_kpi_string("Binning Mode", buf)) {
        if (_STRNICMP_("Parallel", buf) == 0)    { g_binType = BIN_PARALLEL; g_maxBin = 8; }
        else if (_STRNICMP_("HEX", buf) == 0)    { g_binType = BIN_HEX;      g_maxBin = 0xFF; }
        else if (_STRNICMP_("BCD", buf) == 0)    { g_binType = BIN_BCD;      g_maxBin = 99; }
        else if (_STRNICMP_("Binary", buf) == 0) { g_binType = BIN_BINARY;   g_maxBin = 0xFFFF; }
    }

   if (!ctrl().getL("Binning Pulse Width", g_binTime)) g_binTime = 90;

	return 1;
}

kph_return kph_start(void)
{
	return 1;
}



/******************************************************************************\
*
*	FUNCTION:	kph_DevReady
*
*	PURPOSE:	wait for device to be ready for testing
*	
*	INPUTS:		
*
*	RETURNS:	Return code of K_OKAY or knet error
*
*	REMARKS:	the returned activeDuts array indicates which
*			devices are ready to test in most cases, DUT mask
*			will be 0 to indicate no devices ready to test
*           		the prober will indicate all DUT sites ready to
*           		test after DLSendBinInfo has been sent results
*           		for all DUT sites and indexed to next die location
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_DevEvent kph_DevReady (int numDuts, int *activeDuts)
{
	std::string readVal;
    kph_DevEvent retVal = DEV_NOT_READY;

	if (!ctrl().curiRead(readVal)) return retVal;


    unsigned int toInt;
    toInt = (unsigned int) strtoul(readVal.c_str(), NULL, 16);

    // Each of the sites ready are on 8 bit boundaries, four sites ready would be:
    // 0x01010101
    // As this is a toInt with max sites of 4, we do a check and only allow for four sites.

    if (numDuts > TTL_MAX_SITES) numDuts = TTL_MAX_SITES; // Local numDuts modification, does not affect value outside this function.

    int i;

    for (i = 0; i < 4; i++) { // Small loop, just check them all
        if (toInt & (0x01 << (8*i))) {
            if (i < numDuts) {
                activeDuts[i] = 1;
                retVal = DEV_READY;
            }
        }
        if (toInt & (0x02 << (8*i))) {
            if ((i+4) < numDuts) {
                activeDuts[(i+4)] = 1;
                retVal = DEV_READY;
            }
        }
    }

	return retVal;   // indicate device not yet ready to test
} // end DLDevReady

/******************************************************************************\
*
*	FUNCTION:	kph_SendBinInfo
*
*	PURPOSE:	Bin device:
*
*	BINON 87654321,87654321,87654321,87654321;CR LF
* 	      ^        ^        ^        ^
*             32       24       16       8
*	
*	INPUTS:		pResult
*             result struct passed from target
*
*	RETURNS:	K_OKAY or knet error
*
*	REMARKS:	
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{   
    int i;
    unsigned long nextBin = 0;

    unsigned int binOut[2] = { 0, 0};
    unsigned int eotOut = 0;

    for (i = 0; i < nDuts; i++) {
        nextBin = 0;
        if (activeDuts[i]) {
            if ((hardBin[i] > 0) && (hardBin[i] <= g_maxBin))
                nextBin = hardBin[i];
            convertBin(nextBin, g_binType);
            binOut[(i/4)] |= (nextBin << ((i%4)*8));
            eotOut |= eotLines[i];
        }
    }

    char buf[32];
    sprintf(buf, "0x%X 0x%X", binOut[0], binOut[1]);
    std::string binStr = buf;
    unsigned char chReply;

    sprintf(buf, "EOT_CTRL 0x%X", eotOut);
    std::string eotStr = buf;

    ctrl().curiWrite(binStr);
    _SLEEP_MSEC_(1);
    ctrl().directCommand(eotStr, chReply);
    _SLEEP_MSEC_(g_binTime);

    ctrl().directCommand("EOT_CTRL 0x00", chReply);
    _SLEEP_MSEC_(1);

    // Clear all lines
    ctrl().curiWrite("0x00 0x00");

    return K_OKAY;
} 



unsigned long convertBin(unsigned long& bin, TTL_BinType binType)
{
	bool ok = true;
	char bcdBuf[32];
	size_t i = 0, len = 0;
	static size_t bcdSize = sizeof(unsigned short) * 2; // Nibbles, not bytes.

	switch (binType) {
		case BIN_HEX: // Normal index, no need to change anything.
			break;
		case BIN_BCD:
			if (bin > (pow(10.0, (int)bcdSize)-1)) ok = false;
			else {
				// Lets just use string manulipation to get the 4 chars.
				sprintf(bcdBuf, "%ld", bin);
				len = strlen(bcdBuf); // Should never be larger than bcdSize due to check above.
				for (i = 0, bin = 0; i < len; i++) bin |= ((bcdBuf[(len - i - 1)] -'0') << (4*i));
			}
			break;
		case BIN_PARALLEL:
			if (bin < (sizeof(bin)*8)) bin = 0x01 << (bin - 1);
			break;
		case BIN_BINARY:
			if (bin) bin = 0x01; // First line in hex mode.
			else bin = 0;
			break;
	}

	return bin;
}

