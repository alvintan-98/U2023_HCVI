#include "SMIQGenerator.h"
#include "CommonConst.h"
#include "SMIQgpib.h"
#include <qpixmap.h>
#include <qbitmap.h>
#include <qimage.h>
#include <qtimer.h>
#include <qfileinfo.h>

const char *IBERR_STR_TABLE[22]=
{
/*  0 */	"System Error",	
/*  1 */	"Function Requires GPIB interface to be CIC",
/*  2 */	"No Listeners on the GPIB",						
/*  3 */	"GPIB interface not addressed correctly",
/*  4 */	"Invalid argument to function call",
/*  5 */	"GPIB interface not System Controller as required",
/*  6 */	"I/O operation aborted (timeout)",
/*  7 */	"Nonexistent GPIB interface",
/*  8 */	"DMA error",
/*  9 */	" -- not specified --",
/* 10 */	"Asynchronous I/O in progress",
/* 11 */	"No capability for this operation",
/* 12 */	"File system error",
/* 13 */	" -- not specified --",
/* 14 */	"GPIB bus error",
/* 15 */	"Serial poll status byte queue overflow",
/* 16 */	"SRQ stuck on ON position",
/* 17 */	" -- not specified --",
/* 18 */	" -- not specified --",
/* 19 */	" -- not specified --",
/* 20 */	"Table problem",
/* 21 */	"iberr ERROR CODE NOT VALID"
};

SMIQGenerator::SMIQGenerator (QString genName, int genAddr) 
  : QObject(0, genName), mAddr(genAddr), mHandle(-1), mTimeOutFlag(FALSE), mState(GEN_UNKNOWN)
{
	if (!mGpib0Present)
		InitGPIB();

	if (mGpib0Present) 
		GetHandle();
	
	updateStatus();
}

SMIQGenerator::~SMIQGenerator ()
{
}

void SMIQGenerator::updateStatus()
{
	QString fileName(HOME_DIR);
	char buff[512] = "";

	int sts = -1;
	LoadPixmaps();

	if (!mGpib0Present) {
	    if (mState != GEN_NO_GPIB) {
	        mStatusDisplay = *mNoGPIBPixmap;
		finishStatusUpdate();
		mState = GEN_NO_GPIB;
	    }
	    return;
	}

	if (mHandle < 0) 
		GetHandle();

	if (mHandle < 0) {
	    if (mState != GEN_MISSING) {
		mStatusDisplay = *mNoGeneratorPixmap;
		finishStatusUpdate();
		mState = GEN_MISSING;
	    }
	    return;
	}

	sts = ibwrt(mHandle,(char*) "HCOP:DATA?", 10 );
	if (ErrInIbStatus(sts, "Request status screen")) {
	    if (mState != GEN_MISSING) {
		mStatusDisplay = *mNoGeneratorPixmap;
		finishStatusUpdate();
		mState = GEN_MISSING;
	    }
	    return;
	}

	char tmpDir[256];
	GetTempDir(tmpDir);
	sprintf(buff, "%sGenerator_%d.bmp", tmpDir, mAddr);

	sts = ibrdf(mHandle, buff);
	if (ErrInIbStatus(sts, "Receive status screen")) {
	    if (mState != GEN_OLD) {
		mStatusDisplay = *mOldGeneratorPixmap;
		finishStatusUpdate();
		mState = GEN_OLD;
	    }
	    return;
	}
	
	QFileInfo fi(buff);
	if (fi.exists()) {
		QString s(buff);
		emit (tmpFileCreated(s));
	}

	if (!fi.size()) {
	    if (mState != GEN_OLD) {
		mStatusDisplay = *mOldGeneratorPixmap;
		finishStatusUpdate();
		mState = GEN_OLD;
	    }
	    return;
	}

	mIsValid = TRUE;
	mStatusDisplay.load(buff);
	finishStatusUpdate();
	mState = GEN_OK;
}

void SMIQGenerator::finishStatusUpdate()
{
	QBitmap statusMask(mStatusDisplay.width(), mStatusDisplay.height());
	if (!statusMask.isNull()) {
	  statusMask.fill(Qt::color1);
	  mStatusDisplay.setMask(statusMask);

	  emit statusUpdated(mStatusDisplay);
	}
}

bool SMIQGenerator::isValid()
{
	return mIsValid;
}

QPixmap& SMIQGenerator::statusDisplay()
{
	return mStatusDisplay;
}

int SMIQGenerator::addr()
{
	return mAddr;
}

bool SMIQGenerator::setAddr(int addr)
{
	if (addr < 0 || addr > MAX_GPIB_ADDR)
		return FALSE;

	if (addr == mAddr)
	    return TRUE;

	if (mIsValid) {
		int sts = -1;
		char str[32];

		sprintf(str,"SYST:COMM:GPIB:ADDR %d", addr);
		sts = ibwrt(mHandle, str, strlen(str));
		mHandle = -1;
	}

	mAddr = addr;
	GetHandle();

	QTimer::singleShot(100, this, SLOT(updateStatus()));

	return mHandle >= 0;
}

bool SMIQGenerator::IsGenerator(int addr)
{
	int sts;
	char buf[50] = "";
	bool res = false;
	int lHandle;

	lHandle = ibdev(GPIB0, addr, NO_SAD, T1s, 1, 0);
	if (lHandle < 0) 
		return false;

	sts = ibwrt(lHandle, (char*)"*IDN?", 5);

	if (sts & ERR) 
		return false;

 	sts = ibrd (lHandle, buf, 50);
	if (sts & ERR) 
		return false;

	res = strstr(buf, "Rohde&Schwarz");
	return res;
}

bool SMIQGenerator::IsAvailable(int addr)
{
	int sts;
	int lHandle;

	lHandle = ibdev(GPIB0, addr, NO_SAD, T1s, 1, 0);
	if (lHandle < 0) 
		return TRUE;

	sts = ibwrt(lHandle, (char*)"*IDN?", 5);

	if (sts & ERR)
	    return TRUE;
	else {
		char buf[50] = "";
 		sts = ibrd (lHandle, buf, 50);
	    return FALSE;
	}
}

int SMIQGenerator::GPIB0 = 0;
bool SMIQGenerator::mGpib0Present = FALSE;

void SMIQGenerator::InitGPIB()
{
// code taken from IDrivers/Gpib/GpibIDriver.cpp/InitGpib0
	int						gpibStatus;

	// assume GPIB0 not present
	mGpib0Present = FALSE;

	// reset the GPIB card and place online
	gpibStatus=ibonl(GPIB0,1);
	if (gpibStatus & ERR)
	{
		return ;	
	}

	// have GPIB become controller in charge, assert IFC
	gpibStatus = ibsic(GPIB0);
	if (gpibStatus & ERR)
	{
		return ;
	}

	// tell GPIB0 to clear remote enable line
	gpibStatus = ibsre(GPIB0, 0);
	if (gpibStatus & ERR)
	{
		return ;
	}

	// made it this far, set GPIB0 present TRUE
	mGpib0Present = TRUE;
}

void SMIQGenerator::GetHandle()
{
	mHandle = ibdev(GPIB0, mAddr, NO_SAD, T1s, 1, 0);
	ErrInIbStatus(mHandle, "Get gpib handle");
}

QPixmap* SMIQGenerator::mNoGeneratorPixmap = NULL;
QPixmap* SMIQGenerator::mOldGeneratorPixmap = NULL;
QPixmap* SMIQGenerator::mNoGPIBPixmap = NULL;

const char SMIQGenerator::mNoGeneratorFile[] = "noGenerator.png";
const char SMIQGenerator::mOldGeneratorFile[] = "oldGenerator.png";
const char SMIQGenerator::mNoGPIBFile[] = "noGPIB.png";

void SMIQGenerator::LoadPixmaps()
{
	if (!mNoGeneratorPixmap) {
		mNoGeneratorPixmap = new QPixmap;
		*mNoGeneratorPixmap = QPixmap::fromMimeSource(mNoGeneratorFile);
	}

	if (!mOldGeneratorPixmap) {
		mOldGeneratorPixmap = new QPixmap;
		*mOldGeneratorPixmap = QPixmap::fromMimeSource(mOldGeneratorFile);
	}

	if (!mNoGPIBPixmap) {
		mNoGPIBPixmap = new QPixmap;
		*mNoGPIBPixmap = QPixmap::fromMimeSource(mNoGPIBFile);
	}
}

bool SMIQGenerator::ErrInIbStatus(int ibStatus, const char *subStr)
{
	bool	retVal = FALSE;
	char    buffer[32];
	int iberrValue;
	short	listening = FALSE;
	
	// if the error bit is set
	if (ibStatus & ERR)
	{
		// device or board
		if (mAddr > 0)
			sprintf(buffer,"GPIB Device Addr %d:", mAddr);
		else
			sprintf(buffer,"GPIB Board:  ");

		retVal=TRUE;

		iberrValue = iberr;
		if (iberrValue > 20 || iberrValue < 0)
			iberrValue = 21;

		int gpibStatus = ibln(GPIB0, mAddr, NO_SAD, &listening);

		if (!listening)
		{
			mTimeOutFlag = TRUE;
			sprintf(mStatusMsg,"%s %s; No Device Listening", buffer, subStr);
		}
		// if timeout flag is set
		else if (ibStatus & TIMO)
		{
			sprintf(mStatusMsg,"%s %s; Timeout", buffer, subStr);
			mTimeOutFlag = TRUE;
			retVal = FALSE;
		}
		else
		{
			sprintf(mStatusMsg,"%s %s; GPIB Error: %s", buffer, subStr, IBERR_STR_TABLE[iberrValue]);
		}

		emit statusMsgUpdated(mStatusMsg);
	}
	return retVal;
}
