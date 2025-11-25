// HSIO gdt interface to the GDT GUI

//#define HSIO_GDT_DEBUG
//#define HSIO_GDT_DEBUG_GET_PROP
//#define HSIO_GDT_DEBUG_GET_PROP____GET_SERDES_LEVELS
//#define HSIO_GDT_DEBUG_GET_PROP____GET_SERDES_PIN_MODE
//#define HSIO_GDT_DEBUG_GET_PROP____GET_SERDES_VOLTAGE_PPMU
//#define HSIO_GDT_DEBUG_GET_PROP____GET_SERDES_CURRENT_PPMU
//#define HSIO_GDT_DEBUG_GET_PROP____SERDES_GET_CONNECT
//#define HSIO_GDT_DEBUG_GET_PROP____GET_SERDES_PPMU_STATUS
//#define HSIO_GDT_DEBUG_GET_PROP____GET_SERDES_CONNECT_STATE
//#define HSIO_GDT_DEBUG_APPLY_PROP
//#define HSIO_GDT_DEBUG_DO_MEASUE
//#define HSIO_GDT_DEBUG_PROP_CHECK
//#define HSIO_GDT_DEBUG_TIE_PINS

#include <time.h>
#include <unistd.h>

#include "IDrivers.h"

#include <string>
#include <vector>

#include <etic/EVe_SerdesLevels.hxx>
#include "GDT_Hsio.h"

//int XHsioInstrument::Initialize()
//int XHsioInstrument::PropertyCheck ( const EVD_GDTPinIdArray &pins) // to evaluate apply settings are correct 
//int XHsioInstrument::ApplyProperties(const EVD_GDTPinIdArray &pins) 
//int XHsioInstrument::GetProperties(const EVD_GDTPinIdArray &pins)
//int XHsioInstrument::DoOperation( int operationIndex, const EVD_GDTPinIdArray &pins ) 
//void XHsioInstrument::DoMeasue(const EVD_GDTPinIdArray &pins) 


XHsioInstrument::XHsioInstrument() : EVD_GDTInstrument() 
{
}

XHsioInstrument::~XHsioInstrument()
{
	mapPinPair.clear();
	mapPinIdPair.clear();
}

ev_RTLS_serdes_ppmu_mode XHsioInstrument::GetPPMUMode(int iForce, int iMeasureMode)
{
	if( (iForce==0) && (iMeasureMode==0) ) //FVMV
		return EV_SERDES_FVMV;
	else if( (iForce==1) && (iMeasureMode==0) ) //FIMV
		return EV_SERDES_FIMV;
	else if( (iForce==0) && (iMeasureMode==1) ) //FVMI
		return EV_SERDES_FVMI;
	else if( (iForce==1) && (iMeasureMode==1) ) //FIMI
		return EV_SERDES_FIMI;
	//else
	return EV_SERDES_FNMV;
}

int XHsioInstrument::GetPPMUForceChange(ev_RTLS_serdes_ppmu_mode ppmuForceCurrent, ev_RTLS_serdes_ppmu_mode ppmuForceNew)
{
	int ForceChange = 0;
	
	//VOLTAGE = 1    CURRENT = 0
	switch(ppmuForceCurrent) //current Force
	{
		case EV_SERDES_FVMV:		
		case EV_SERDES_FVMI:
			ForceChange |= 2; break; // xx1X
			//case EV_SERDES_FIMV:		
			//case EV_SERDES_FIMI:				
			//case EV_SERDES_FNMV:			
		default:						
			ForceChange &= 1; break; // xx0X
	}
	
	switch(ppmuForceNew) //new Force
	{
		case EV_SERDES_FVMV:		
		case EV_SERDES_FVMI:
			ForceChange |= 1; break; // xxX1
			//case EV_SERDES_FIMV:		
			//case EV_SERDES_FIMI:				
			//case EV_SERDES_FNMV:			
		default:						
			ForceChange &= 2; break; // xxX0
	}
	//at this point:
	//	ForceChange = xx00	FI -> FI
	//	ForceChange = xx11	FV -> FV
	//	ForceChange = xx01	FI -> FV
	//	ForceChange = xx10	FV -> FI
	
	return ForceChange;
}


int XHsioInstrument::GetSite(const EVD_GDTPinIdArray &pins, int pinIndex) 
{
	if(pinIndex == -1)
		return 0;
	
	const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
	int iSite = pinx->get_site();
	
	return iSite;
}


