// Copyright (c) 2000, Credence Systems Corporation, International Applications
// 
//  Simulator.cpp :
//  Supports Kalos Device Interface Library
//
// Simulator.cpp : Defines the initialization routines for the DLL.
//

#ifdef KALOS_KPH_MODE

#include <kph.h>

/* Function Definitions for interactive WMP */
kph_return sim_SetXY(int x, int y);
kph_return sim_ChuckUp(void);
kph_return sim_ChuckDown(void);
kph_return sim_ChuckStatus(void);

unsigned int m_siteRot = 0;


#else // (!defined(KALOS_KPH_MODE) && (defined(WIN32) || defined(_WINDOWS)))

// #define SHOW_DEBUG_BINNING

#include <kph2curi_helper.h>
#include <iostream>


#define kph_initialize  theHandler::kph_init
#define kph_start       theHandler::kph_go
#define kph_DevReady    theHandler::kph_isReady
#define kph_SendBinInfo theHandler::kph_binOut
#define sim_SetXY       theHandler::kph_goto_XY
#define sim_ChuckUp     theHandler::connectDevice
#define sim_ChuckDown   theHandler::disconnectDevice
#define sim_ChuckStatus theHandler::deviceConnected

class theHandler : public kph_helper {
        unsigned int m_siteRot;

public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev) {}
	kph_return kph_init(void);
	kph_return kph_go(void);
	kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
	kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);


	kph_return kph_goto_XY(int x, int y);
    kph_return connectDevice(void);
    kph_return disconnectDevice(void);
    kph_return deviceConnected(void);
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "Simulator", "1.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}


#endif

#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define WAFER_SIZE	(8.0*2.54)



#define CHUCK_DOWN 0
#define CHUCK_UP   1
int chuck_stat = CHUCK_DOWN;

int waferCount = 0;

int curX = 0, curY = 0;
int xOffset = 0, yOffset = 0;
int xStep = 1, yStep = 1;
double xSize = 0.5193, ySize = 0.9377;
//static double xSize = 0.2, ySize = 0.2;

bool newWafer = true;
bool sim_get_on_wafer(int xOff, int yOff);

int nSites = 128;

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

kph_return kph_initialize(void)
{
    m_siteRot = 0;
	return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

kph_return kph_start(void)
{
	xStep = ph_get_num_test_modules();  // Number of modules
	yStep = ph_get_num_test_duts();  // Number of duts per module

	if ((yStep == 1) && (xStep > 18)) {
		while ((xStep > 32) && !(xStep & 0x01)) {
			xStep >>= 1;
			yStep <<= 1;
		}
	}


    curX = 0;
    curY = 0;

    ph_set_waferSize(WAFER_SIZE_8);
	ph_setDieSize((int)(xSize*10000), (int)(ySize*10000));

	xOffset = 0; //11;
	yOffset = 0; //11;

	ph_set_origin(ORIGIN_TOP_LEFT);

//	ph_set_XYorigin(xOffset, xOffset);

	// Setup a simple translation table for 32 mods, 4 duts

    nSites = xStep*yStep;

	ph_set_numSites(nSites);

	int s, m, d;
	
	for (s = 0, m = 0; m < xStep; m++ ) {
		for (d = 0; d < yStep; d++, s++) {
			ph_set_xy_offset(s, m, d);
		}
	}

	newWafer = true;

    return 1;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

/******************************************************************************\
*
*	FUNCTION:	ia_DevReady
*
*	PURPOSE:	wait for device to be ready for testing
*	
*	INPUTS:		numDuts:
*               activeDuts;
*
*	RETURNS:	Device status code
*
*	REMARKS:
*
*	EXAMPLE:	
*
\******************************************************************************/

kph_DevEvent kph_DevReady (int numDuts, int *activeDuts)
{
	DEV_EVENT ret = DEV_NOT_READY;

	int s;


	if (!ph_isProber()) {
                // if (m_siteRot == numDuts) m_siteRot = 0;
                // s = m_siteRot;
                // m_siteRot++;
                // std::cout << "Sites      :";
		for (s = 0; s < nSites; s++) {
                    activeDuts[s] = 1;
                  //   std::cout << " " << s;
		}
                // std::cout << std::endl;
		return DEV_READY;
	}

	if (newWafer) {
		curX = 0;
		curY = 0;
		newWafer = false;
		waferCount++;
//		return DEV_START_OF_WAFER;
		return DEV_READY; // Check start tests
	}


	if ((curX*xSize) > WAFER_SIZE) {
		curY += yStep;
		curX = 0;
		if ((curY*ySize) > WAFER_SIZE) {
			curY = 0;
			newWafer = true;

			if (waferCount > 2) return DEV_END_OF_LOT;
			return DEV_END_OF_WAFER;
		}
	}

	ph_set_xy((curX + xOffset), (curY + yOffset));

    int x, y;

	for (s = 0; s < nSites; s++) {
            ph_get_site_xy(s, &x, &y);
            if ((activeDuts[s] = sim_get_on_wafer(x, y))) ret = DEV_READY;
	}


	curX += xStep; // Inc after the set so the next time can ckeck circle.
	return ret;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool sim_get_on_wafer(int xVal, int yVal)
{
	int x = xVal - xOffset;
	int y = yVal - yOffset;

	// check if inside circle, if not send DEV_NOT_READY
	const double rad = WAFER_SIZE / 2.0;

	double a = (((x+0.5)*xSize) - rad); // Due to zero offset
	double b = (((y+0.5)*ySize) - rad); // Due to zero offset

	double c = sqrt((a*a) + (b*b));

	if (c < rad) return true;
	else return false;
}

/******************************************************************************\
*
*	FUNCTION:	DLSendBinInfo
*
*	PURPOSE:	Bin device:
*	
*	INPUTS:		nDuts:
*               activeDuts:
*               isPass:
*               hardBin:
*               softBin:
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

#ifdef SHOW_DEBUG_BINNING
	int siteCheck = 0;

	for (siteCheck = 0; siteCheck < nDuts; siteCheck++) {

		if (activeDuts[siteCheck] > 0) {
// Let "Show Binning" invoke command display the info.
			 std::cout << "Binning site : " << siteCheck;
			 std::cout << " Hard Bin : " << hardBin[siteCheck];
			 std::cout << " Soft Bin : " << softBin[siteCheck];
			 std::cout << std::endl;
		}
	}

	 std::cout << "----------------- END TESTING ------------" << std::endl;
#endif

//	int siteCheck = 0;
//
//        std::cout << "bin sites  :";
//	for (siteCheck = 0; siteCheck < nDuts; siteCheck++) {
//	   if (activeDuts[siteCheck] > 0) std::cout << " " << siteCheck;
//	}
//        std::cout << std::endl;

   	return K_OKAY;
} // SendBinInfo


// ****************************************************************
//						OPTIONAL Device Library Exported Routines
// ****************************************************************

/******************************************************************************\
*
*	FUNCTION:	sim_ChuckUp
*
*	PURPOSE:	Move the chuck to the up position
*	
*	INPUTS:		None
*
*	RETURNS:	K_OKAY or knet error code
*
*	REMARKS:	K_OKAY = chuck moved to position
*				!(K_OKAY) = chuck failed to move to postion
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_return sim_ChuckUp(void)
{
	//Set chuck up
	
	char buf[1024]="Simulated Prober Chuck Z-Up!";
	
	//check status of chuck  
	
	sprintf(buf,"Simulated Prober Chuck Z-Up!");
	
	chuck_stat = CHUCK_UP;

	return K_OKAY;
    
} // end DLChuckUp


  /******************************************************************************\
  *
  *	FUNCTION:	sim_ChuckDown
  *
  *	PURPOSE:	Move the chuck to the down position
  *	
  *	INPUTS:		None
  *
*	RETURNS:	K_OKAY or knet error code
*
*	REMARKS:	K_OKAY = chuck moved to position
*				!(K_OKAY) = chuck failed to move to postion
*
  *	EXAMPLE:	
  *
\******************************************************************************/
kph_return sim_ChuckDown(void)
{
	//Set chuck down
	
	char buf[1024]="Simulated Prober Chuck Z-Down!";
	
	//check status of chuck  

	sprintf(buf,"Simulated Prober Chuck Z-Down!");

	chuck_stat = CHUCK_DOWN;
	
    return K_OKAY;
	
} // end DLChuckDown

  /******************************************************************************\
  *
  *	FUNCTION:	sim_SetXY
  *
  *	PURPOSE:	Move to X-Y position
  *	
  *	INPUTS:		None
  *
  *	RETURNS:	K_OKAY or knet error code
  *
  *	REMARKS:	
  *
  *	EXAMPLE:	
  *
\******************************************************************************/
kph_return sim_SetXY(int x, int y)
{
	//Set prober XY
	
	char tmp_buf[1024];
    sprintf(tmp_buf,"Set Prober X,Y to (%d, %d) !", x,y);
	
	curX = x;
	curY = y;
	
	ph_set_xy((curX + xOffset), (curY + yOffset));
	
    return K_OKAY;
	
} // end DLSetXY

  /******************************************************************************\
  *
  *	FUNCTION:	sim_ChuckStatus
  *
  *	PURPOSE:	Set Chuck Status
  *	
  *	INPUTS:		None
  *
  *	RETURNS:	chuck_stat
  *
  *	REMARKS:	0 = chuck down
  *				1 = chuck up
  *
  *	EXAMPLE:	
  *
\******************************************************************************/
kph_return sim_ChuckStatus(void)
{
	return ( chuck_stat == CHUCK_UP ? 1 : 0 );
}

