//
// HsioDCVxferCalData.hxx
// Kurt R. Bunce
// November 23, 2009
// 
// The classes declared here provide access to the calibration data
// needed by the Checker and Verification Flows for the HSIO
// 
#ifndef HSIO_DCV_XFER_CAL_DATA_HXX
#define HSIO_DCV_XFER_CAL_DATA_HXX

#include "HsioBoardCalData.hxx"

#define MAX_HSIO_SYS_BOARD_QTY HSIO_MAX_PHYSICAL_INSTRUMENTS_PER_SYSTEM

class HsioDCVxferCalDataBase
{
public:
    typedef HsioBoardCalData::xferCal xferCal;
	virtual void GetCal (xferCal &cal, EV_Pgid pin) = 0;
};
class HsioDCVxferCalDataCheck : public HsioDCVxferCalDataBase
{
public:
	HsioDCVxferCalDataCheck (void);
	virtual void GetCal (xferCal &cal, EV_Pgid pin);
};
class HsioDCVxferCalDataVerify : public HsioDCVxferCalDataBase
{
    static xferCal m_xfer [MAX_HSIO_SYS_BOARD_QTY];
public:
	virtual void GetCal (xferCal &cal, EV_Pgid pin);
	static void Load (void);
	static void setCalLoaded(bool loaded) {m_loadedVrf = loaded; };
	static bool getCalLoaded(void) {return m_loadedVrf;  };

private:
	static bool m_loadedVrf;
};
#endif  // HSIO_DCV_XFER_CAL_DATA_HXX
