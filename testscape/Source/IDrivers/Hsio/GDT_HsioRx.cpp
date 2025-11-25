// HSIORX gdt interface to the GDT GUI

//#define HSIO_RX_GDT_DEBUG
//#define HSIO_RX_GDT_DEBUG_GET_PROP
	//#define HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_LEVELS
	//#define HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_PIN_MODE
	//#define HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_VOLTAGE_PPMU
	//#define HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_CURRENT_PPMU
	//#define HSIO_RX_GDT_DEBUG_GET_PROP____SERDES_GET_CONNECT
	//#define HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_PPMU_STATUS
	//#define HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_CONNECT_STATE
//#define HSIO_RX_GDT_DEBUG_APPLY_PROP
//#define HSIO_RX_GDT_DEBUG_DO_MEASUE
//#define HSIO_RX_GDT_DEBUG_PROP_CHECK
//#define HSIO_RX_GDT_DEBUG_TIE_PINS

#include <time.h>
#include <unistd.h>

#include "IDrivers.h"

#include <string>
#include <vector>

#include <etic/EVe_SerdesLevels.hxx>
#include <etic/EVe_SerdesVoltagePpmu.hxx>
#include <etic/EVe_SerdesCurrentPpmu.hxx>
#include <etic/EVe_SerdesPinMode.hxx>
#include <etic/EVe_SerdesConnect.hxx>
#include <etic/EVe_SerdesSequencer.hxx>
#include "GDT_HsioRx.h"

//int XHsioRxInstrument::Initialize()
//int XHsioRxInstrument::PropertyCheck ( const EVD_GDTPinIdArray &pins) // to evaluate apply settings are correct 
//int XHsioRxInstrument::ApplyProperties(const EVD_GDTPinIdArray &pins) 
//int XHsioRxInstrument::GetProperties(const EVD_GDTPinIdArray &pins)
//int XHsioRxInstrument::DoOperation( int operationIndex, const EVD_GDTPinIdArray &pins ) 
//void XHsioRxInstrument::DoMeasue(const EVD_GDTPinIdArray &pins) 

// envtouni - remove this etic from this file
/*
extern void serdes_levels(	const EV_Pgid &pin_def,
							tr_float_t vil,
							tr_float_t vih,
							tr_float_t vob	,
							tr_float_t vcom,
							tr_float_t emphasis,
							tr_float_t vod,
							tr_float_t vref,
							tr_float_t equalization);
*/
XHsioRxInstrument::XHsioRxInstrument() 
{
	delayRX = 0.0;
	averageRX = 1;
}

XHsioRxInstrument::~XHsioRxInstrument()
{
	mapPinPair.clear();
	mapPinIdPair.clear();
}

int XHsioRxInstrument::OnLoad ()
{
#ifdef HSIO_RX_GDT_DEBUG
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " XHsioRxInstrument::OnLoad ??????????????????????\n");
	fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
    //ClearAndDestroy();
    return TRUE;
}

int XHsioRxInstrument::OnUnload ()
{
#ifdef HSIO_RX_GDT_DEBUG
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " XHsioRxInstrument::OnUnload ??????????????????????\n");
	fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
    //ClearAndDestroy();
    return TRUE;
}

int XHsioRxInstrument::IsPinIdValid(int pinid)
{
    return 1;
}
void XHsioRxInstrument::InsertAllProperties()
{
#ifdef HSIO_RX_GDT_DEBUG
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " XHsioRxInstrument::InsertAllProperties -----------------------------\n");
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
    int i = 0;
    while (strlen(GetPropertyName(i)) > 0)
    {
		insert_property ( i, new EVD_GDTProperty(	GetPropertyName(i),
												 propertyTable[i].type,
												 propertyTable[i].unit,
												 propertyTable[i].editable,  
												 propertyTable[i].tip,
												 1));
		//#ifdef HSIO_RX_GDT_DEBUG
		////ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		//fprintf(out, "               hsioType = %i  propertyName = %s  type = %i  unit = %s  editable = %i  tip = %s\n", 
		//							propertyTable[i].hsioType,
		//							GetPropertyName(i),
		//							propertyTable[i].type,
		//							propertyTable[i].unit,
		//							propertyTable[i].editable,
		//							propertyTable[i].tip
		//							);
		////%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		//#endif
		i++;
    }
#ifdef HSIO_RX_GDT_DEBUG
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
}

void XHsioRxInstrument::InsertAllEnums()
{
	EVD_GDTProperty* propx;
	
	//RX only -----------------------------------------------------------
	
	propx = GetProperty(RX_LOAD); //ev_RTLS_serdes_load_mode
	if (propx) 
	{
		propx->change_enum_int ( 0, "OFF",	0x00 );
		propx->change_enum_int ( 1, "VTERM",	0x01 ); 
	}
	
	
	//TX & RX common ----------------------------------------------------
	
	//--------------
	propx = GetProperty(RX_PPMU);
	if (propx) 
	{
		propx->change_enum_int ( 0, " ",				0x00 );
		propx->change_enum_int ( 1, "CONNECT",			0x01 );
		propx->change_enum_int ( 2, "CONNECT P",		0x02 );
		propx->change_enum_int ( 3, "CONNECT N",		0x03 );
		propx->change_enum_int ( 4, "DISCONNECT",		0x04 ); 
		propx->change_enum_int ( 5, "DISCONNECT P",		0x05 );
		propx->change_enum_int ( 6, "DISCONNECT N",		0x06 );
	}
	
	//--------------
	propx = GetProperty(RX_FORCE);
	if (propx) 
	{
		propx->change_enum_int ( 0, "VOLTAGE",	0x00 );
		propx->change_enum_int ( 1, "CURRENT",	0x01 ); 
		propx->change_enum_int ( 2, "HiZ MODE",	0x02 ); 
	}
	
	//--------------
	propx = GetProperty(RX_RANGE);
	if (propx) 
	{
		propx->change_enum_int ( 0, "-1.5 V - 6.5 V",	0x00 );
		//		propx->change_enum_int ( 1, "8 mA",	0x01 ); 
		//		propx->change_enum_int ( 2, "32 mA",	0x02 ); 
	}
	
	//--------------
	propx = GetProperty(RX_MEASURE_MODE);
	if (propx) 
	{
		propx->change_enum_int ( 0, "VOLTAGE",	0x00 );
		propx->change_enum_int ( 1, "CURRENT",	0x01 ); 
	}
	
	//--------------
	propx = GetProperty(RX_MEASURE_RANGE);
	if (propx) 
	{
		propx->change_enum_int ( 0, "A",	0x00 );
		propx->change_enum_int ( 1, "B",	0x01 ); 
		propx->change_enum_int ( 2, "C",	0x02 ); 
	}
	
}

void XHsioRxInstrument::InsertAllOperations()
{
    insert_operation( RX_MEASURE_BTN, new EVD_GDTOperation ("MEASURE") );
}

int XHsioRxInstrument::Initialize()
{   
#ifdef HSIO_RX_GDT_DEBUG
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " XHsioRxInstrument::Initialize !!!!!!!!!!!!!!!!!!\n");
	fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
	
	//properties
    InsertAllProperties();
	
	//enums
	InsertAllEnums();
	
	//operations
	InsertAllOperations();
	
	//link 
    insert_link ( 0, new EVD_GDTLink( "GDT_HSIORX_LINK",  "hsio_rx.xml", "HSIO RX") );
	
    return 1;
}

bool XHsioRxInstrument::Modified(int propID, int propType, int* iPinPairs, int& iValue, double& fValue, STI_UNITS units, bool getForce) 
{
	bool bFound;
	EVD_GDTProperty* propx;			// declare a property object
	propx = GetProperty(propID);	// find property by name
	
	bFound=true;
	
	int iPinType = propertyTable[propID].hsioType;
	bool PinType[2];
	PinType[HSIO_RX_P] = ((iPinType == HSIO_RX_P) || (iPinType == HSIO_RX)) ? true : false;
	PinType[HSIO_RX_N] = ((iPinType == HSIO_RX_N) || (iPinType == HSIO_RX)) ? true : false;
	
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	//FILE* out=fopen("/u/amovsisy/dbg", "a");
	//fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	//fprintf(out, " propertyName = %s\n", propertyTable[propID].propertyName);
	//fprintf(out, " propID = %d    iPinType = %d    PinType[HSIO_TX_P] = %d     PinType[HSIO_TX_N] = %d    PinType[HSIO_RX_P] = %d    PinType[HSIO_RX_N] = %d\n", propID, iPinType, PinType[HSIO_TX_P], PinType[HSIO_TX_N], PinType[HSIO_RX_P], PinType[HSIO_RX_N]);
	//fprintf(out, " iPinPairs[HSIO_TX_P] = %d     iPinPairs[HSIO_TX_N] = %d    iPinPairs[HSIO_RX_P] = %d    iPinPairs[HSIO_RX_N] = %d\n", iPinPairs[HSIO_TX_P], iPinPairs[HSIO_TX_N], iPinPairs[HSIO_RX_P], iPinPairs[HSIO_RX_N]);
	//fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	
	if((iPinPairs[HSIO_RX_P] != -1) && PinType[HSIO_RX_P] && (HasNewValues(propx, iPinPairs[HSIO_RX_P]) || getForce))
	{
		if(propType == PR_ENUM)
			iValue = get_property_enum_int(propx, iPinPairs[HSIO_RX_P]);
		else if(propType == PR_DOUBLE)
			fValue = GetProperty_Float(iPinPairs[HSIO_RX_P], GetPropertyName(propID), units);
		else if(propType == PR_INT)
			iValue = GetProperty_Integer(iPinPairs[HSIO_RX_P], GetPropertyName(propID));
		else 
			bFound=false;
	}
	else if((iPinPairs[HSIO_RX_N] != -1) && PinType[HSIO_RX_N] && (HasNewValues(propx, iPinPairs[HSIO_RX_N]) || getForce))
	{
		if(propType == PR_ENUM)
			iValue = get_property_enum_int(propx, iPinPairs[HSIO_RX_N]);
		else if(propType == PR_DOUBLE)
			fValue = GetProperty_Float(iPinPairs[HSIO_RX_N], GetPropertyName(propID), units);
		else if(propType == PR_INT)
			iValue = GetProperty_Integer(iPinPairs[HSIO_RX_N], GetPropertyName(propID));
		else 
			bFound=false;
	}
	else
		bFound=false;
	
	return bFound;
}

EVD_GDTProperty* XHsioRxInstrument::GetProperty(int propID) 
{
	return get_property(GetPropertyName(propID));
}

const char* XHsioRxInstrument::GetPropertyName(int propID) 
{
	return propertyTable[propID].propertyName;
}

int XHsioRxInstrument::PropertyCheck ( const EVD_GDTPinIdArray &pins) // to evaluate apply settings are correct 
{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_PROP_CHECK)
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " XHsioRxInstrument::PropertyCheck ??????????????????????\n");
	//fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
	
	//TiePins(pins);
	
	bool b_RX;
	
	int iPinPairs[2];
	EVD_GDTProperty* propx[RX_LAST];			// declare a property object
	bool bNewValue[RX_LAST];
	int iValue[RX_LAST];
	double fValue[RX_LAST];
	
	bool bForceVoltage;
	bool bMeasureMode_Voltage;
	
	int i;
	int j;
	
    for(i = 0 ; i < RX_LAST ; i++)
	{
		bNewValue[i]=false;
		propx[i]=GetProperty(i);
	}
	
	int size = mapPinPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		iPinPairs[HSIO_RX_P] = mapPinPair[i++];
		iPinPairs[HSIO_RX_N] = mapPinPair[i];
		
		//int i_txDriver_mode;
		//bNewValue[TX_DRIVER]=Modified(TX_DRIVER, PR_ENUM, iPinPairs, iValue, fValue);
		//propx[TX_DRIVER] = GetProperty(TX_DRIVER);	// find property by name
		//break;
		
		Modified(RX_FORCE, PR_ENUM, 			iPinPairs, iValue[RX_FORCE], fValue[RX_FORCE], U_NULL, true);
		Modified(RX_MEASURE_MODE, PR_ENUM,		iPinPairs, iValue[RX_MEASURE_MODE], fValue[RX_MEASURE_MODE], U_NULL, true);
		
		bForceVoltage = iValue[RX_FORCE] ? false : true;
		bMeasureMode_Voltage = iValue[RX_MEASURE_MODE] == 1 ? false : true;
		
		//RX Check
		bNewValue[RX_LOAD]=				Modified(RX_LOAD, PR_ENUM,	 			iPinPairs, iValue[RX_LOAD], fValue[RX_LOAD], U_NULL);
		bNewValue[RX_EQUALIZATION]=		Modified(RX_EQUALIZATION, PR_DOUBLE,	iPinPairs, iValue[RX_EQUALIZATION], fValue[RX_EQUALIZATION], U_NULL);
		bNewValue[RX_PPMU]=				Modified(RX_PPMU, PR_ENUM, 				iPinPairs, iValue[RX_PPMU], fValue[RX_PPMU], U_NULL);
		bNewValue[RX_FORCE]=			Modified(RX_FORCE, PR_ENUM, 			iPinPairs, iValue[RX_FORCE], fValue[RX_FORCE], U_NULL);
		bNewValue[RX_RANGE]=			Modified(RX_RANGE, PR_ENUM, 			iPinPairs, iValue[RX_RANGE], fValue[RX_RANGE], U_NULL);
		bNewValue[RX_MEASURE_MODE]=		Modified(RX_MEASURE_MODE, PR_ENUM, 		iPinPairs, iValue[RX_MEASURE_MODE], fValue[RX_MEASURE_MODE], U_NULL);
		bNewValue[RX_MEASURE_RANGE]=	Modified(RX_MEASURE_RANGE, PR_ENUM,		iPinPairs, iValue[RX_MEASURE_RANGE], fValue[RX_MEASURE_RANGE], U_NULL);
		bNewValue[RX_PPMU_CLAMP_H_P]=	Modified(RX_PPMU_CLAMP_H_P, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_CLAMP_H_P], fValue[RX_PPMU_CLAMP_H_P], U_V);
		bNewValue[RX_PPMU_FORCE_P]=		Modified(RX_PPMU_FORCE_P, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_FORCE_P], fValue[RX_PPMU_FORCE_P], U_V);
		bNewValue[RX_PPMU_CLAMP_L_P]=	Modified(RX_PPMU_CLAMP_L_P, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_CLAMP_L_P], fValue[RX_PPMU_CLAMP_L_P], U_V);
		bNewValue[RX_PPMU_CLAMP_H_N]=	Modified(RX_PPMU_CLAMP_H_N, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_CLAMP_H_N], fValue[RX_PPMU_CLAMP_H_N], U_V);
		bNewValue[RX_PPMU_FORCE_N]=		Modified(RX_PPMU_FORCE_N, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_FORCE_N], fValue[RX_PPMU_FORCE_N], U_V);
		bNewValue[RX_PPMU_CLAMP_L_N]=	Modified(RX_PPMU_CLAMP_L_N, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_CLAMP_L_N], fValue[RX_PPMU_CLAMP_L_N], U_V);
		bNewValue[RX_VREF]=				Modified(RX_VREF, PR_DOUBLE, 			iPinPairs, iValue[RX_VREF], fValue[RX_VREF], U_V);
		bNewValue[RX_VOD]=				Modified(RX_VOD, PR_DOUBLE, 			iPinPairs, iValue[RX_VOD], fValue[RX_VOD], U_V);
		bNewValue[RX_VCOM]=				Modified(RX_VCOM, PR_DOUBLE, 			iPinPairs, iValue[RX_VCOM], fValue[RX_VCOM], U_V);
		bNewValue[RX_AVERAGE]=			Modified(RX_AVERAGE, PR_INT, 			iPinPairs, iValue[RX_AVERAGE], fValue[RX_AVERAGE], U_NULL);
		bNewValue[RX_DELAY]=			Modified(RX_DELAY, PR_DOUBLE, 			iPinPairs, iValue[RX_DELAY], fValue[RX_DELAY], U_s);
		
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_PROP_CHECK)
		//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		//fprintf(out, " TX---------------------------------------\n");
		//fprintf(out, " TX_DRIVER =           %d\n", iValue[TX_DRIVER]);
		//fprintf(out, " TX_COMMONMODE =       %d\n", iValue[TX_COMMONMODE]);
		//fprintf(out, " TX_PPMU =             %d\n", iValue[TX_PPMU]);
		//fprintf(out, " TX_FORCE =            %d\n", iValue[TX_FORCE]);
		//fprintf(out, " TX_RANGE =            %d\n", iValue[TX_RANGE]);
		//fprintf(out, " TX_MEASURE_MODE =     %d\n", iValue[TX_MEASURE_MODE]);
		//fprintf(out, " TX_EMPHASIS =         %f\n", fValue[TX_EMPHASIS]);
		//fprintf(out, " TX_VOB =              %f\n", fValue[TX_VOB]);
		//fprintf(out, " TX_VIH =              %f\n", fValue[TX_VIH]);
		//fprintf(out, " TX_VIL =              %f\n", fValue[TX_VIL]);
		//fprintf(out, " TX_VCOM =             %f\n", fValue[TX_VCOM]);
		//fprintf(out, " TX_PPMU_CLAMP_H_P =   %f\n", fValue[TX_PPMU_CLAMP_H_P]);
		//fprintf(out, " TX_PPMU_FORCE_P =     %f\n", fValue[TX_PPMU_FORCE_P]);
		//fprintf(out, " TX_PPMU_CLAMP_L_P =   %f\n", fValue[TX_PPMU_CLAMP_L_P]);
		//fprintf(out, " TX_PPMU_CLAMP_H_N =   %f\n", fValue[TX_PPMU_CLAMP_H_N]);
		//fprintf(out, " TX_PPMU_FORCE_N =     %f\n", fValue[TX_PPMU_FORCE_N]);
		//fprintf(out, " TX_PPMU_CLAMP_L_N =   %f\n", fValue[TX_PPMU_CLAMP_L_N]);
		//fprintf(out, "\n");
		fprintf(out, " RX---------------------------------------\n");
		fprintf(out, " RX_PPMU =             %d\n", iValue[RX_PPMU]);
		fprintf(out, " RX_FORCE =            %d\n", iValue[RX_FORCE]);
		fprintf(out, "\n");
		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
		
		for(j = 0 ; j < 2 ; j++) //TxP,TxN,RxP,RxN
		{
			//fprintf(out, " j = %d  iPinPairs[j] = %d\n", j, iPinPairs[j]);
			if(iPinPairs[j] < 0)
				continue;
			
			//RX -----------------------------------------------------------------------	
			if(bNewValue[RX_LOAD])
			{
				//fprintf(out, " iValue = %d\n", iValue);
				switch (iValue[RX_LOAD]) 
				{
					case EV_SERDES_LM_OFF:		propx[RX_LOAD]->change_property_enum(iPinPairs[j], "OFF"   );  break;
					case EV_SERDES_LM_VTT:		propx[RX_LOAD]->change_property_enum(iPinPairs[j], "VTERM"   );  break;
					default:					propx[RX_LOAD]->change_property_enum(iPinPairs[j], "OFF"          );  break;
				}
			}
			if(bNewValue[RX_PPMU])
			{
				switch (iValue[RX_PPMU]) 
				{
					case 1:		propx[RX_PPMU]->change_property_enum(iPinPairs[j], "CONNECT"   );  break;
					case 2:		propx[RX_PPMU]->change_property_enum(iPinPairs[j], "CONNECT P"   );  break;
					case 3:		propx[RX_PPMU]->change_property_enum(iPinPairs[j], "CONNECT N"   );  break;
					case 4:		propx[RX_PPMU]->change_property_enum(iPinPairs[j], "DISCONNECT"   );  break;
					case 5:		propx[RX_PPMU]->change_property_enum(iPinPairs[j], "DISCONNECT P"   );  break;
					case 6:		propx[RX_PPMU]->change_property_enum(iPinPairs[j], "DISCONNECT N"   );  break;
					default:	propx[RX_PPMU]->change_property_enum(iPinPairs[j], " "          );  break;
				}
				switch (iValue[RX_PPMU]) //Update PPMU Relays
				{
					case 1:	//CONNECT	
						SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_P),true);	
						SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_N),true); 
						break;	
					case 2:	//CONNECT P
					case 6:	//DISCONNECT N
						SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_P),true);	
						SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_N),false); 
						break;	
					case 4:	//DISCONNECT
						SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_P),false);	
						SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_N),false); 
						break;	
					case 3:	//CONNECT N
					case 5:	//DISCONNECT P
						SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_P),false);	
						SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_N),true); 
						break;	
					default:
						break;	
				}
			}
			if(bNewValue[RX_FORCE])
			{
				switch (iValue[RX_FORCE]) 
				{
					case 0:		propx[RX_FORCE]->change_property_enum(iPinPairs[j], "VOLTAGE"   );  break;
					case 1:		propx[RX_FORCE]->change_property_enum(iPinPairs[j], "CURRENT"   );  break;
					case 2:		propx[RX_FORCE]->change_property_enum(iPinPairs[j], "HiZ MODE"          );  break;
					default:	propx[RX_FORCE]->change_property_enum(iPinPairs[j], "VOLTAGE"          );  break;
				}
				bForceVoltage = iValue[RX_FORCE] ? false : true;
				
				if (propx[RX_RANGE]) 
				{
					if(bForceVoltage)
					{
						propx[RX_RANGE]->enum_zap();
						propx[RX_RANGE]->change_enum_int ( 0, "-1.5 V - 6.5 V",	0x00 );
						
						propx[RX_RANGE]->change_property_enum(iPinPairs[j], "-1.5 V - 6.5 V"   );
					}
					else
					{
						propx[RX_RANGE]->enum_zap();
						propx[RX_RANGE]->change_enum_int ( 0, "8 mA",	0x00 ); 
						propx[RX_RANGE]->change_enum_int ( 1, "32 mA",	0x01 ); 
						
						if(iCurrentRangeA[j] == 0)
							propx[RX_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
						else if(iCurrentRangeA[j] == 1)
							propx[RX_RANGE]->change_property_enum(iPinPairs[j], "32 mA"   );
						else
							propx[RX_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					}
				}
				propx[RX_RANGE]->set_editable(!bForceVoltage);
				
				int iSite = GetSite(pins, iPinPairs[j]);
				
				SetClamps(iPinPairs[j], iPinPairs, iSite, HSIO_RX_P, bForceVoltage);
				SetClamps(iPinPairs[j], iPinPairs, iSite, HSIO_RX_N, bForceVoltage);
				
				propx[RX_RANGE]->set_editable(!bForceVoltage);
			}
			
			bRangeChanged = false;
			if(bNewValue[RX_RANGE])
			{
				if(!bForceVoltage)
				{
					if(iCurrentRangeA[j] != iValue[RX_RANGE])
					{
						iCurrentRangeA[j] = iValue[RX_RANGE];
						bRangeChanged = true;
					}
				}
			}
			
			if(bNewValue[RX_MEASURE_MODE])
			{
				switch (iValue[RX_MEASURE_MODE]) 
				{
					case 0:		propx[RX_MEASURE_MODE]->change_property_enum(iPinPairs[j], "VOLTAGE"   );  break;
					case 1:		propx[RX_MEASURE_MODE]->change_property_enum(iPinPairs[j], "CURRENT"   );  break;
					default:	propx[RX_MEASURE_MODE]->change_property_enum(iPinPairs[j], "VOLTAGE"          );  break;
				}
				
				bMeasureMode_Voltage = iValue[RX_MEASURE_MODE] == 1 ? false : true;
				
				if (propx[RX_MEASURE_RANGE]) 
				{
					if(bMeasureMode_Voltage)
					{
						propx[RX_MEASURE_RANGE]->enum_zap();
						propx[RX_MEASURE_RANGE]->change_enum_int ( 0, "-1.5 V - 6.5 V",	0x00 );
						propx[RX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "-1.5 V - 6.5 V"   );
					}
					else
					{
						propx[RX_MEASURE_RANGE]->enum_zap();
						propx[RX_MEASURE_RANGE]->change_enum_int ( 0, "8 mA",	0x00 ); 
						propx[RX_MEASURE_RANGE]->change_enum_int ( 1, "32 mA",	0x01 ); 
						
						if(iCurrentMeasRangeA[j] == 0)
							propx[RX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
						else if(iCurrentMeasRangeA[j] == 1)
							propx[RX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "32 mA"   );
						else
							propx[RX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					}
				}
				propx[RX_MEASURE_RANGE]->set_editable(!bMeasureMode_Voltage);
			}
			
			bMeasRangeChanged = false;
			if(bNewValue[RX_MEASURE_RANGE])
			{
				if(!bMeasureMode_Voltage)
				{
					if(iCurrentMeasRangeA[j] != iValue[RX_MEASURE_RANGE])
					{
						iCurrentMeasRangeA[j] = iValue[RX_MEASURE_RANGE];
						bMeasRangeChanged = true;
					}
				}
			}
			
			int iCurrentRange;
			float fCurrentRange;
			if(bRangeChanged || bMeasRangeChanged)
			{
				if(bRangeChanged)
					iCurrentRange = iCurrentRangeA[j];
				else// if(bMeasRangeChanged)
					iCurrentRange = iCurrentMeasRangeA[j];
				
				if(iCurrentRange == 0)
				{
					if(!bForceVoltage)
						propx[RX_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					if(!bMeasureMode_Voltage)
						propx[RX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					
					fCurrentRange = 0.008;
				}
				else if(iCurrentRange == 1)
				{
					if(!bForceVoltage)
						propx[RX_RANGE]->change_property_enum(iPinPairs[j], "32 mA"   );
					if(!bMeasureMode_Voltage)
						propx[RX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "32 mA"   );
					
					fCurrentRange = 0.032;
				}
				else
				{
					if(!bForceVoltage)
						propx[RX_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					if(!bMeasureMode_Voltage)
						propx[RX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					
					iCurrentRange = 0;
					fCurrentRange = 0.008;
				}
				
				iCurrentRangeA[j] = iCurrentRange;
				iCurrentMeasRangeA[j] = iCurrentRange;
				bRangeChanged = false;
				bMeasRangeChanged = false;
				
				i_range_A[HSIO_RX_P] = fCurrentRange;
				i_range_A[HSIO_RX_N] = fCurrentRange;
				i_range_V[HSIO_RX_P] = fCurrentRange;
				i_range_V[HSIO_RX_N] = fCurrentRange;
			}
			
			
			if(bNewValue[RX_EQUALIZATION])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(RX_EQUALIZATION), fValue[RX_EQUALIZATION], U_NULL);
			}
			if(bNewValue[RX_VREF])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(RX_VREF), fValue[RX_VREF], U_V);
			}
			if(bNewValue[RX_VOD])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(RX_VOD), fValue[RX_VOD], U_V);
			}
			if(bNewValue[RX_VCOM])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(RX_VCOM), fValue[RX_VCOM], U_V);
			}
			if(bNewValue[RX_DELAY])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(RX_DELAY), fValue[RX_DELAY], U_s);
				delayRX = fValue[RX_DELAY];
			}
			if(bNewValue[RX_AVERAGE])
			{
				SetProperty_Interger(iPinPairs[j], GetPropertyName(RX_AVERAGE), iValue[RX_AVERAGE]);
				averageRX = iValue[RX_AVERAGE];
			}
		}
	}			
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_PROP_CHECK)
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
	
    return 0;
}

void XHsioRxInstrument::applyClamps(int hsioType, EV_Pgid& pgid, int iSite, int ForceChange, int* iValue, double* fValue)
{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_APPLY_PROP)
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, " XHsioRxInstrument::applyClamps <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n");
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
	int idxClampH = RX_PPMU_CLAMP_H_P;
	int idxClampL = RX_PPMU_CLAMP_L_P;
	int idxValue = RX_PPMU_FORCE_P;
	int idxForceRange = RX_RANGE;
	ev_RTLS_on_off state = OO_NC;
	
	if(hsioType == HSIO_RX_P)
	{
		idxClampH = RX_PPMU_CLAMP_H_P;
		idxClampL = RX_PPMU_CLAMP_L_P;
		idxValue = RX_PPMU_FORCE_P;
		
		if( (iValue[RX_PPMU] == PPMU_CONNECT) || (iValue[RX_PPMU] == PPMU_CONNECT_P) || (iValue[RX_PPMU] == PPMU_DISCONNECT_N) )
			state = APPLY;
		else
			state = REMOVE;
	}
	else if(hsioType == HSIO_RX_N)
	{
		idxClampH = RX_PPMU_CLAMP_H_N;
		idxClampL = RX_PPMU_CLAMP_L_N;
		idxValue = RX_PPMU_FORCE_N;
		
		if( (iValue[RX_PPMU] == PPMU_CONNECT) || (iValue[RX_PPMU] == PPMU_CONNECT_N) || (iValue[RX_PPMU] == PPMU_DISCONNECT_P) )
			state = APPLY;
		else
			state = REMOVE;
	}
	else
		return; //ERROR
	
	if(ForceChange == 2) //FV -> FI
	{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_APPLY_PROP)
		//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		fprintf(out, " serdes_voltage_ppmu (\n");
		fprintf(out, " pin = %s\n", pgid.GetName());
		fprintf(out, " value = %f\n", value_V[hsioType][iSite]);
		fprintf(out, " v_range = %f\n", v_range_V[hsioType]);
		fprintf(out, " i_range = %f\n", i_range_V[hsioType]);
		fprintf(out, " a_clamp_lo = %f\n", a_clamp_lo_V[hsioType]);
		fprintf(out, " a_clamp_hi = %f\n", a_clamp_hi_V[hsioType]);
		fprintf(out, " state = REMOVE\n");
		fprintf(out, " delay = 0 )\n");
		fprintf(out, "\n");
		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
/*		serdes_voltage_ppmu(pgid,
							value_V[hsioType][iSite],
							v_range_V[hsioType],
							i_range_V[hsioType],
							a_clamp_lo_V[hsioType],
							a_clamp_hi_V[hsioType],
							REMOVE, //state_V[hsioType],
							0 //delay_V[hsioType]
							);
*/
	}
	
	if(ForceChange == 1) //FI -> FV
	{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_APPLY_PROP)
		//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		fprintf(out, " serdes_current_ppmu (\n");
		fprintf(out, " pin = %s\n", pgid.GetName());
		fprintf(out, " value = %f\n", value_A[hsioType][iSite]);
		fprintf(out, " i_range = %f\n", i_range_A[hsioType]);
		fprintf(out, " v_range = %f\n", v_range_A[hsioType]);
		fprintf(out, " v_clamp_lo = %f\n", v_clamp_lo_A[hsioType]);
		fprintf(out, " v_clamp_hi = %f\n", v_clamp_hi_A[hsioType]);
		fprintf(out, " state = REMOVE\n");
		fprintf(out, " delay = 0 )\n");
		fprintf(out, "\n");
		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
		/*		serdes_current_ppmu(pgid,
							value_A[hsioType][iSite],
							i_range_A[hsioType],
							v_range_A[hsioType],
							v_clamp_lo_A[hsioType],	//v_lim_lo
							v_clamp_hi_A[hsioType],	//v_lim_hi
							REMOVE, //state_V[hsioType],
							0 //delay_A[hsioType]
							);
		*/
	}
	
	if(ForceChange & 1) //X -> FV
	{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_APPLY_PROP)
		//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		fprintf(out, " serdes_voltage_ppmu (\n");
		fprintf(out, " pin = %s\n", pgid.GetName());
		fprintf(out, " value = %f\n", fValue[idxValue]);
		fprintf(out, " v_range = %f\n", v_range_V[hsioType]);
		fprintf(out, " i_range = %f\n", i_range_V[hsioType]);
		fprintf(out, " a_clamp_lo = %f\n", fValue[idxClampL]);
		fprintf(out, " a_clamp_hi = %f\n", fValue[idxClampH]);
		fprintf(out, " state = %d\n", state);
		fprintf(out, " delay = 0 )\n");
		fprintf(out, "\n");
		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
		/*		serdes_voltage_ppmu(pgid,
							fValue[idxValue],
							v_range_V[hsioType],
							i_range_V[hsioType],
							fValue[idxClampL],
							fValue[idxClampH],
							state,
							0 //delay_V[hsioType]
							);
		*/
	}
	
	if(~ForceChange & 1) //X -> FI
	{
		if(iValue[RX_RANGE] == 0)
			i_range_A[hsioType] = 0.008;
		else if(iValue[RX_RANGE] == 1)
			i_range_A[hsioType] = 0.032;
		
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_APPLY_PROP)
		//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		fprintf(out, " serdes_current_ppmu (\n");
		fprintf(out, " pin = %s\n", pgid.GetName());
		fprintf(out, " value = %f\n", fValue[idxValue]);
		fprintf(out, " i_range = %f\n", i_range_A[hsioType]);
		fprintf(out, " v_range = %f\n", v_range_A[hsioType]);
		fprintf(out, " v_clamp_lo = %f\n", fValue[idxClampL]);
		fprintf(out, " v_clamp_hi = %f\n", fValue[idxClampH]);
		fprintf(out, " state = %d\n", state);
		fprintf(out, " delay = 0 )\n");
		fprintf(out, "\n");
		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
		/*		serdes_current_ppmu(pgid,
							fValue[idxValue],
							i_range_A[hsioType],
							v_range_A[hsioType],
							fValue[idxClampL],
							fValue[idxClampH],
							state,
							0 //delay_A[hsioType]
							);
		*/
	}
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_APPLY_PROP)
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
}

// Properties have been updated with new data, do required actions
int XHsioRxInstrument::ApplyProperties(const EVD_GDTPinIdArray &pins) 
{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_APPLY_PROP)
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " XHsioRxInstrument::ApplyProperties ??????????????????????\n");
	fprintf(out, "pins number = %d \n", pins.get_num());
	fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
	
	TiePins(pins);
	
	EVD_GDTProperty* propx[RX_LAST];			// declare a property object
	bool bNewValue[RX_LAST];
	int iValue[RX_LAST];
	double fValue[RX_LAST];
	
	//initalize iValue
	for(int i = 0 ; i < RX_LAST ; ++i)
		iValue[i] = 0;
	
	
	EVD_GDTProperty* propxxx;			// declare a property object
	
	int i_pinRxP;
	int i_pinRxN;
	
	bool b_RX;
	
	int i;
	
    for(i = 0 ; i < RX_LAST ; i++)
	{
		bNewValue[i]=false;
		propx[i]=GetProperty(i);
	}
	
	int size = mapPinPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		i_pinRxP = mapPinPair[i++];
		i_pinRxN = mapPinPair[i];
		
		//propx = GetProperty(TX_DRIVER);	// find property by name
        //if ( !HasNewValues(propx, i_pinTxP) && !HasNewValues(propx, i_pinTxN) && !HasNewValues(propx, i_pinRxP) && !HasNewValues(propx, i_pinRxN))
		//	continue;
		
		b_RX = ( (i_pinRxP != -1) || (i_pinRxN != -1) ) ? true : false;
		
		EV_Pgid pinId_Rx  = getPgid(pins, (i_pinRxP != -1) ? i_pinRxP : (i_pinRxN != -1) ? i_pinRxN : 0);
		EV_Pgid pinId_RxP = getPgid(pins, (i_pinRxP != -1) ? i_pinRxP : 0);
		EV_Pgid pinId_RxN = getPgid(pins, (i_pinRxN != -1) ? i_pinRxN : 0);
		
		int iPinPairs[2];
		
		iPinPairs[HSIO_RX_P] = i_pinRxP;
		iPinPairs[HSIO_RX_N] = i_pinRxN;
		int j;
		
		//RX
		
		if(b_RX)
		{
			bNewValue[RX_LOAD]=				Modified(RX_LOAD, PR_ENUM,	 			iPinPairs, iValue[RX_LOAD], fValue[RX_LOAD], U_NULL, true);
			bNewValue[RX_EQUALIZATION]=		Modified(RX_EQUALIZATION, PR_DOUBLE,	iPinPairs, iValue[RX_EQUALIZATION], fValue[RX_EQUALIZATION], U_NULL, true);
			bNewValue[RX_PPMU]=				Modified(RX_PPMU, PR_ENUM, 				iPinPairs, iValue[RX_PPMU], fValue[RX_PPMU], U_NULL, true);
			bNewValue[RX_FORCE]=			Modified(RX_FORCE, PR_ENUM, 			iPinPairs, iValue[RX_FORCE], fValue[RX_FORCE], U_NULL, true);
			bNewValue[RX_RANGE]=			Modified(RX_RANGE, PR_ENUM,				iPinPairs, iValue[RX_RANGE], fValue[RX_RANGE], U_NULL, true);
			bNewValue[RX_MEASURE_MODE]=		Modified(RX_MEASURE_MODE, PR_ENUM, 		iPinPairs, iValue[RX_MEASURE_MODE], fValue[RX_MEASURE_MODE], U_NULL, true);
			bNewValue[RX_MEASURE_RANGE]=	Modified(RX_MEASURE_RANGE, PR_ENUM,		iPinPairs, iValue[RX_MEASURE_RANGE], fValue[RX_MEASURE_RANGE], U_NULL, true);
			bNewValue[RX_PPMU_CLAMP_H_P]=	Modified(RX_PPMU_CLAMP_H_P, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_CLAMP_H_P], fValue[RX_PPMU_CLAMP_H_P], U_V, true);
			bNewValue[RX_PPMU_FORCE_P]=		Modified(RX_PPMU_FORCE_P, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_FORCE_P], fValue[RX_PPMU_FORCE_P], U_V, true);
			bNewValue[RX_PPMU_CLAMP_L_P]=	Modified(RX_PPMU_CLAMP_L_P, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_CLAMP_L_P], fValue[RX_PPMU_CLAMP_L_P], U_V, true);
			bNewValue[RX_PPMU_CLAMP_H_N]=	Modified(RX_PPMU_CLAMP_H_N, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_CLAMP_H_N], fValue[RX_PPMU_CLAMP_H_N], U_V, true);
			bNewValue[RX_PPMU_FORCE_N]=		Modified(RX_PPMU_FORCE_N, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_FORCE_N], fValue[RX_PPMU_FORCE_N], U_V, true);
			bNewValue[RX_PPMU_CLAMP_L_N]=	Modified(RX_PPMU_CLAMP_L_N, PR_DOUBLE, 	iPinPairs, iValue[RX_PPMU_CLAMP_L_N], fValue[RX_PPMU_CLAMP_L_N], U_V, true);
			bNewValue[RX_VREF]=				Modified(RX_VREF, PR_DOUBLE, 			iPinPairs, iValue[RX_VREF], fValue[RX_VREF], U_V, true);
			bNewValue[RX_VOD]=				Modified(RX_VOD, PR_DOUBLE, 			iPinPairs, iValue[RX_VOD], fValue[RX_VOD], U_V, true);
			bNewValue[RX_VCOM]=				Modified(RX_VCOM, PR_DOUBLE, 			iPinPairs, iValue[RX_VCOM], fValue[RX_VCOM], U_V, true);
			
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_APPLY_PROP)
			//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
			FILE* out=fopen("/u/amovsisy/dbg", "a");
			fprintf(out, " RX_LOAD =             %d\n", iValue[RX_LOAD]);
			fprintf(out, " RX_EQUALIZATION =     %f\n", fValue[RX_EQUALIZATION]);
			fprintf(out, " RX_PPMU =             %d\n", iValue[RX_PPMU]);
			fprintf(out, " RX_FORCE =            %d\n", iValue[RX_FORCE]);
			fprintf(out, " RX_RANGE =            %d\n", iValue[RX_RANGE]);
			fprintf(out, " RX_MEASURE_MODE =     %d\n", iValue[RX_MEASURE_MODE]);
			fprintf(out, " RX_MEASURE_RANGE =    %d\n", iValue[RX_MEASURE_RANGE]);
			fprintf(out, " RX_VREF =             %f\n", fValue[RX_VREF]);
			fprintf(out, " RX_VOD =              %f\n", fValue[RX_VOD]);
			fprintf(out, " RX_VCOM =             %f\n", fValue[RX_VCOM]);
			fprintf(out, " RX_PPMU_CLAMP_H_P =   %f\n", fValue[RX_PPMU_CLAMP_H_P]);
			fprintf(out, " RX_PPMU_FORCE_P =     %f\n", fValue[RX_PPMU_FORCE_P]);
			fprintf(out, " RX_PPMU_CLAMP_L_P =   %f\n", fValue[RX_PPMU_CLAMP_L_P]);
			fprintf(out, " RX_PPMU_CLAMP_H_N =   %f\n", fValue[RX_PPMU_CLAMP_H_N]);
			fprintf(out, " RX_PPMU_FORCE_N =     %f\n", fValue[RX_PPMU_FORCE_N]);
			fprintf(out, " RX_PPMU_CLAMP_L_N =   %f\n", fValue[RX_PPMU_CLAMP_L_N]);
			fclose(out);
			//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
		}
		
		//get_serdes_pin_mode(pinId_TxP, driver_mode, compare_mode, load_mode, vcom_mode);
		
		//propxxx = GetProperty(TX_DRIVER);	// find property by name
		//driver_mode = (ev_RTLS_serdes_drv_mode)get_property_enum_int(propxxx, iPinPairs[HSIO_TX_P]);
		//serdes_pin_mode(pinId_TxP, driver_mode, compare_mode, load_mode, vcom_mode);
		//serdes_levels(pinId_TxP, vil, vih, vob, vcom, emphasis, vod, vref, equalization);
		//get_serdes_pin_mode(pinId_Tx,driver_mode[HSIO_TX_PN], compare_mode[HSIO_TX_PN], load_mode[HSIO_TX_PN], vcom_mode[HSIO_TX_PN]);
		
		//Set FORCE change mask			
		int rxForceChange = 0;
		ev_RTLS_serdes_ppmu_mode ppmuNewModeRX;
		
		ppmuNewModeRX = GetPPMUMode(iValue[RX_FORCE], iValue[RX_MEASURE_MODE]);
		
		rxForceChange = GetPPMUForceChange(ppmu_mode[HSIO_RX_PN], ppmuNewModeRX);
		
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_APPLY_PROP)
		//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		FILE* out=fopen("/u/amovsisy/dbg", "a");
		fprintf(out, " current ppmu_mode[HSIO_RX_PN] = %d    new ppmuNewModeRX = %d   rxForceChange = %d\n", ppmu_mode[HSIO_RX_PN], ppmuNewModeRX, rxForceChange);
		switch(rxForceChange & 3)
		{
			case 0:
				fprintf(out, " rxForceChange = FI -> FI\n"); break;
			case 1:
				fprintf(out, " rxForceChange = FI -> FV\n"); break;
			case 2:
				fprintf(out, " rxForceChange = FV -> FI\n"); break;
			case 3:
				fprintf(out, " rxForceChange = FV -> FV\n"); break;
			default:
				fprintf(out, " rxForceChange = ?????????\n"); break;
		}
		fclose(out);
		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
		//---------------------------------------------------------------		
		DoMeasue(pins, false);
		if(b_RX)
		{
			//serdes_pin_mode(pinId_Rx, (ev_RTLS_serdes_drv_mode)driver_mode[0], compare_mode[0], (ev_RTLS_serdes_load_mode)iValue[RX_LOAD], (ev_RTLS_serdes_vcom_mode)vcom_mode[0]);
			//serdes_levels(pinId_Rx, vil, vih, vob, fValue[RX_VCOM], emphasis, 
			//			  fValue[RX_VOD], fValue[RX_VREF], fValue[RX_EQUALIZATION]);
			
			if(i_pinRxP != -1)
			{
				int iSiteP = GetSite(pins, i_pinRxP);
				
				//serdes_pin_mode(pinId_RxP, (ev_RTLS_serdes_drv_mode)driver_mode[iSiteP], compare_mode[iSiteP], (ev_RTLS_serdes_load_mode)iValue[RX_LOAD], (ev_RTLS_serdes_vcom_mode)vcom_mode[iSiteP], EV_SERDES_NO_JM);
				//serdes_levels(pinId_RxP, vil, vih, vob, fValue[RX_VCOM], emphasis, 
				//							  fValue[RX_VOD], fValue[RX_VREF], fValue[RX_EQUALIZATION]);
				
				applyClamps(HSIO_RX_P, pinId_RxP, iSiteP, rxForceChange, iValue, fValue);
			}
			if(i_pinRxN != -1)
			{
				int iSiteN = GetSite(pins, i_pinRxN);
				
				//serdes_pin_mode(pinId_RxN, (ev_RTLS_serdes_drv_mode)driver_mode[iSiteN], compare_mode[iSiteN], (ev_RTLS_serdes_load_mode)iValue[RX_LOAD], (ev_RTLS_serdes_vcom_mode)vcom_mode[iSiteN], EV_SERDES_NO_JM);
				//serdes_levels(pinId_RxN, vil, vih, vob, fValue[RX_VCOM], emphasis, 
				//			  fValue[RX_VOD], fValue[RX_VREF], fValue[RX_EQUALIZATION]);
				
				applyClamps(HSIO_RX_N, pinId_RxN, iSiteN, rxForceChange, iValue, fValue);
			}
			
			
			for(j = 0 ; j < 2 ; j++) //TxP,TxN,RxP,RxN
			{
				if(iPinPairs[j] < 0)
					continue;
				
				if(i_pinRxP != -1)
				{
				}
				if(i_pinRxN != -1)
				{
				}
			}
		}
	}
    return 0;
}

bool XHsioRxInstrument::HasNewValues(EVD_GDTProperty* propx, int pinIndex)
{
	if(pinIndex < 0)
		return false;
	return propx->has_new_values(pinIndex);
}

// TiePins() fills the mapPinPair array where each 4 records define one HSIO instance (line).
//mapPinPair[0]-mapPinPair[3] the pinIndexes connected to the same HSIO instance
//mapPinPair[4]-mapPinPair[7] the pinIndexes connected to the another HSIO instance
//etc.
//For example:
//mapPinPair[0] = 0		//HSIO_1 TxP	pinIndex = 0 connected to TxP channel of HSIO_1 (for example HSIOTX3P)
//mapPinPair[1] = -1	//HSIO_1 TxN	there is no connection to TxN channel of HSIO_1 
//mapPinPair[2] = 1		//HSIO_1 RxP	pinIndex = 1 connected to RxP channel of HSIO_1 (for example HSIORX3P)
//mapPinPair[3] = 2		//HSIO_1 RxN	pinIndex = 2 connected to RxN channel of HSIO_1 (for example HSIORX3N)
//mapPinPair[4] = -1	//HSIO_2 TxP	there is no connection to TxP channel of HSIO_2
//mapPinPair[5] = -1	//HSIO_2 TxN	there is no connection to TxN channel of HSIO_2
//mapPinPair[6] = 3		//HSIO_2 RxP	pinIndex = 3 connected to RxP channel of HSIO_2 (for example HSIOTX5P)
//mapPinPair[7] = 4		//HSIO_2 RxN	pinIndex = 4 connected to RxN channel of HSIO_2 (for example HSIOTX5P)
void XHsioRxInstrument::TiePins(const EVD_GDTPinIdArray &pins)
{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_TIE_PINS)
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " XHsioRxInstrument::TiePins ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
	
	std::map<int, int> mapPinSkip;
	
	const EVD_GDTPinId* pinx;
	
	bool bRX;
	bool bN;
	int inst;
	int inst1;
	
	int i_pinRxP;
	int i_pinRxN;
	
	int hsio_chan;
	int hsio_chan1;
	int pinIndex = 0;
	int pinIndex1 = 0;
	int pinmax = pins.get_num(); 
	int iInstances = 0;
	
	mapPinPair.clear();
	mapPinIdPair.clear();
	
	for ( pinIndex = 0 ; pinIndex < pinmax ; pinIndex++)
		mapPinSkip[pinIndex]=0; //mark all pins as not analysed
	
	for ( pinIndex = 0 ; pinIndex < pinmax ; pinIndex++)
	{
		if(mapPinSkip[pinIndex]) //the pin is already analysed. Don't do it again
			continue;
		
		//at the end of each for loop cycle the foolowing 4 int-s 
		//will contain the pinIndex-es	connected to the same HSIO 
		i_pinRxP = -1;
		i_pinRxN = -1;
		
		pinx = pins.get_pin(pinIndex);
		
		hsio_chan = pinx->get_resource() - HSIOTX1P;
		bRX = hsio_chan & 2; //bRX=true if RX, bRX=false if TX
		bN = hsio_chan & 1; //bN=true if N, bN=false if P
		inst = (hsio_chan >> 2)+1; // hsio instance. For example if HSIORX7N then inst = 7
		
		if(bRX)
		{
			if(bN)
				i_pinRxN = pinIndex;
			else
				i_pinRxP = pinIndex;
		}
		
		mapPinSkip[pinIndex]=1; //the pin is analysed, skip it in next loops
		
		for ( pinIndex1 = pinIndex ; pinIndex1 < pinmax ; pinIndex1++)
		{
			if(mapPinSkip[pinIndex1]) //the pin is already analysed. Don't do it again
				continue;
			
			pinx = pins.get_pin(pinIndex1);
			
			hsio_chan = pinx->get_resource() - HSIOTX1P;
			bRX = hsio_chan & 2; //bRX=true if RX, bRX=false if TX
			bN = hsio_chan & 1; //bN=true if N, bN=false if P
			inst1 = (hsio_chan >> 2)+1; // hsio instance. For example if HSIORX7N then inst = 7
			
			if(inst==inst1)
			{
				mapPinSkip[pinIndex1]=1; //the pin is analysed, skip it in next loops
				if(bRX)
				{
					if(bN)
						i_pinRxN = pinIndex1;
					else
						i_pinRxP = pinIndex1;
				}
			}
		}
		mapPinPair[iInstances++]=i_pinRxP;
		mapPinPair[iInstances++]=i_pinRxN;
		iInstances-=2;
		
        //const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        //EV_Pgid pinId = pinx->get_pgid();
		//int pidx = pinId;
        //EV_Pgid pinId_1 = EV_Pgid(pidx);
		
		int pidx;
		pidx = -1; if(i_pinRxP != -1) 	pidx = getPgid(pins, i_pinRxP);
		mapPinIdPair[iInstances++]=pidx;
		pidx = -1; if(i_pinRxN != -1) 	pidx = getPgid(pins, i_pinRxN);
		mapPinIdPair[iInstances++]=pidx;
		
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_TIE_PINS)
		fprintf(out, "inst = %d\n", inst);
#endif
	}
	
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_TIE_PINS)
	int i;
	int size = mapPinPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		i_pinRxP = mapPinPair[i++];
		i_pinRxN = mapPinPair[i];
		
		fprintf(out, " RxP = %d    RxN = %d\n", i_pinRxP, i_pinRxN);
	}
	size = mapPinIdPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		i_pinRxP = mapPinIdPair[i++];
		i_pinRxN = mapPinIdPair[i];
		
		fprintf(out, " RxP(id) = %d    RxN(id) = %d\n", i_pinRxP, i_pinRxN);
	}
	fclose(out);
#endif
	
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	
}

EV_Pgid XHsioRxInstrument::getPgid(const EVD_GDTPinIdArray &pins, int pinIndex)  
{
	const EVD_GDTPinId* pinx = NULL;
	pinx = pins.get_pin(pinIndex);
	EV_Pgid pinId = pinx->get_pgid();
	return pinId;
}

void XHsioRxInstrument::SetClamps(int pinIndex, int* iPinPairs, int iSite, int hsioType, bool bForceVoltage)
{
	STI_UNITS clampUnit;
	STI_UNITS forceUnit;
	double clamp_hi, clamp_lo, value;
	
	if(bForceVoltage)
	{
		clampUnit = U_A;
		forceUnit = U_V;
		
		value = value_V[hsioType][iSite];
		clamp_hi = a_clamp_hi_V[hsioType];
		clamp_lo = a_clamp_lo_V[hsioType];
		
	}
	else
	{
		clampUnit = U_V;
		forceUnit = U_A;
		
		value = value_A[hsioType][iSite];
		clamp_hi = v_clamp_hi_A[hsioType];
		clamp_lo = v_clamp_lo_A[hsioType];
	}
	
	if((iPinPairs[HSIO_RX_N]!=-1) && (hsioType == HSIO_RX_P))
	{
		SetProperty_Float(pinIndex, GetPropertyName(RX_PPMU_CLAMP_H_P),	clamp_hi,	clampUnit);
		SetProperty_Float(pinIndex, GetPropertyName(RX_PPMU_CLAMP_L_P),	clamp_lo,	clampUnit);
		SetProperty_Float(pinIndex, GetPropertyName(RX_PPMU_FORCE_P),	value,	forceUnit);
		
		GetProperty(RX_PPMU_CLAMP_H_P)->set_editable(!bForceVoltage);
		GetProperty(RX_PPMU_CLAMP_L_P)->set_editable(!bForceVoltage);
	}
	else if((iPinPairs[HSIO_RX_N]!=-1) && (hsioType == HSIO_RX_N))
	{
		SetProperty_Float(pinIndex, GetPropertyName(RX_PPMU_CLAMP_H_N),	clamp_hi,	clampUnit);
		SetProperty_Float(pinIndex, GetPropertyName(RX_PPMU_CLAMP_L_N),	clamp_lo, 	clampUnit);
		SetProperty_Float(pinIndex, GetPropertyName(RX_PPMU_FORCE_N),	value,	forceUnit);
		
		GetProperty(RX_PPMU_CLAMP_H_N)->set_editable(!bForceVoltage);
		GetProperty(RX_PPMU_CLAMP_L_N)->set_editable(!bForceVoltage);
	}
}

// method to capture the current state of the instrument
int XHsioRxInstrument::GetProperties(const EVD_GDTPinIdArray &pins)  
{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_GET_PROP)
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " XHsioRxInstrument::GetProperties ??????????????????????\n");
	//fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
	
	TiePins(pins);
	RedrawDiagrams(pins);
	
	const EVD_GDTPinId *pinx = NULL;
	int pinIndex = 0, pinmax = pins.get_num();
	EVD_GDTProperty* propx;			// declare a property object
	int idx;
	
	bool b_PPMUForceVoltage=false;
	bool b_PPMUMeasureMode_Voltage=false;
	
	int i_pinRxP;
	int i_pinRxN;
	
	int iSiteP=0;
	int iSiteN=0;
	
	bool b_RX;

	bool bSeqState;
	char seq_name[256];
	ev_multi_int seq_state;
	int iSite=0;

	int i;
	int size = mapPinPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		i_pinRxP = mapPinPair[i++];
		i_pinRxN = mapPinPair[i];
		
		b_RX = ( (i_pinRxP != -1) || (i_pinRxN != -1) ) ? true : false;
		
		EV_Pgid pinId_Rx  = getPgid(pins, (i_pinRxP != -1) ? i_pinRxP : (i_pinRxN != -1) ? i_pinRxN : 0);
		EV_Pgid pinId_RxP = getPgid(pins, (i_pinRxP != -1) ? i_pinRxP : 0);
		EV_Pgid pinId_RxN = getPgid(pins, (i_pinRxN != -1) ? i_pinRxN : 0);
		
		int iPinPairs[2];
		
		iPinPairs[0] = i_pinRxP;
		iPinPairs[1] = i_pinRxN;
		int j;
		
		if(b_RX)
		{
			//Get values for RX common properties 
			ev_RTLS_serdes_jitter_mode dummy_jitter;
			get_serdes_pin_mode(pinId_Rx,driver_mode[HSIO_RX_PN], compare_mode[HSIO_RX_PN], load_mode[HSIO_RX_PN], vcom_mode[HSIO_RX_PN], dummy_jitter);
			get_serdes_levels(pinId_Rx, vil, vih, vob, vcom[HSIO_RX_PN], emphasis, vod, vref, equalization);
			get_serdes_ppmu_status (pinId_Rx, ppmu_mode[HSIO_RX_PN], measure_rng[HSIO_RX_PN]);			
//			bool ev_get_serdes_sequence_state(const EV_Pgid &pgid, char *seq_name, ev_multi_int &state)
			bSeqState = ev_get_serdes_sequence_state(pinId_Rx, seq_name, seq_state);
			
			//Get values for RX-P properties
			if(i_pinRxP != -1)
			{
				iSiteP = GetSite(pins, i_pinRxP);
				get_serdes_voltage_ppmu(pinId_RxP, value_V[HSIO_RX_P], v_range_V[HSIO_RX_P], i_range_V[HSIO_RX_P], a_clamp_lo_V[HSIO_RX_P], a_clamp_hi_V[HSIO_RX_P], state_V[HSIO_RX_P], delay_V[HSIO_RX_P]);
				get_serdes_current_ppmu(pinId_RxP, value_A[HSIO_RX_P], i_range_A[HSIO_RX_P], v_range_A[HSIO_RX_P], v_clamp_lo_A[HSIO_RX_P], v_clamp_hi_A[HSIO_RX_P], state_A[HSIO_RX_P], delay_A[HSIO_RX_P]);
				serdes_get_connect(pinId_RxP, relay_cntl[HSIO_RX_P], delay_connect[HSIO_RX_P]);
				get_serdes_connect_state(pinId_RxP, safe_state[HSIO_RX_P], ppmu_active[HSIO_RX_P], vcom_active[HSIO_RX_P], rly_couple[HSIO_RX_P]);
			}
			//Get values for RX-N properties
			if(i_pinRxN != -1)
			{
				iSiteN = GetSite(pins, i_pinRxN);
				get_serdes_voltage_ppmu(pinId_RxN, value_V[HSIO_RX_N], v_range_V[HSIO_RX_N], i_range_V[HSIO_RX_N], a_clamp_lo_V[HSIO_RX_N], a_clamp_hi_V[HSIO_RX_N], state_V[HSIO_RX_N], delay_V[HSIO_RX_N]);
				get_serdes_current_ppmu(pinId_RxN, value_A[HSIO_RX_N], i_range_A[HSIO_RX_N], v_range_A[HSIO_RX_N], v_clamp_lo_A[HSIO_RX_N], v_clamp_hi_A[HSIO_RX_N], state_A[HSIO_RX_N], delay_A[HSIO_RX_N]);
				serdes_get_connect(pinId_RxP, relay_cntl[HSIO_RX_N], delay_connect[HSIO_RX_N]);
				get_serdes_connect_state(pinId_RxN, safe_state[HSIO_RX_N], ppmu_active[HSIO_RX_N], vcom_active[HSIO_RX_N], rly_couple[HSIO_RX_N]);
			}
			
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_GET_PROP)
			//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
			//FILE* out=fopen("/u/amovsisy/dbg", "a");
			string str;
			fprintf(out, "################### RX #############################\n");
#if defined(HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_LEVELS)
			fprintf(out, "get_serdes_levels ----------------------------------\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_Rx.GetName());
			fprintf(out, " vil =           %f\n", vil);
			fprintf(out, " vih =           %f\n", vih);
			fprintf(out, " vob =           %f\n", vob);
			fprintf(out, " vcom tx =       %f\n", vcom[HSIO_RX_PN]);
			fprintf(out, " emphasis =      %f\n", emphasis);
			fprintf(out, " vod =           %f\n", vod);
			fprintf(out, " vref =          %f\n", vref);
			fprintf(out, " equalization =  %f\n", equalization);
			fprintf(out, "\n");
#endif
#if defined(HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_PIN_MODE)
			fprintf(out, "get_serdes_pin_mode ----------------------------------\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_Rx.GetName());
			fprintf(out, " driver_mode[HSIO_RX_PN] 	= %d\n", driver_mode[HSIO_RX_PN]);
			fprintf(out, " compare_mode[HSIO_RX_PN]	= %d\n", compare_mode[HSIO_RX_PN]);
			fprintf(out, " load_mode[HSIO_RX_PN]		= %d\n", load_mode[HSIO_RX_PN]);
			fprintf(out, " vcom_mode[HSIO_RX_PN]		= %d\n", vcom_mode[HSIO_RX_PN]);
			fprintf(out, "\n");
#endif
#if defined(HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_VOLTAGE_PPMU)
			fprintf(out, "get_serdes_voltage_ppmu ----------------------------------\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s    site = %d\n", pinId_RxP.GetName(), iSiteP);
			fprintf(out, " value_V[HSIO_RX_P]       = %f\n", value_V[HSIO_RX_P][iSiteP]);
			fprintf(out, " v_range_V[HSIO_RX_P]     = %f\n", v_range_V[HSIO_RX_P]);
			fprintf(out, " i_range_V[HSIO_RX_P]     = %f\n", i_range_V[HSIO_RX_P]);
			fprintf(out, " a_clamp_lo_V[HSIO_RX_P]  = %f\n", a_clamp_lo_V[HSIO_RX_P]);
			fprintf(out, " a_clamp_hi_V[HSIO_RX_P]  = %f\n", a_clamp_hi_V[HSIO_RX_P]);
			fprintf(out, " state_V[HSIO_RX_P]       = %d\n", state_V[HSIO_RX_P]);
			fprintf(out, " delay_V[HSIO_RX_P]       = %f\n", delay_V[HSIO_RX_P]);
			fprintf(out, "\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s    site = %d\n", pinId_RxN.GetName(), iSiteN);
			fprintf(out, " value_V[HSIO_RX_N]       = %f\n", value_V[HSIO_RX_N][iSiteN]);
			fprintf(out, " v_range_V[HSIO_RX_N]     = %f\n", v_range_V[HSIO_RX_N]);
			fprintf(out, " i_range_V[HSIO_RX_N]     = %f\n", i_range_V[HSIO_RX_N]);
			fprintf(out, " a_clamp_lo_V[HSIO_RX_N]  = %f\n", a_clamp_lo_V[HSIO_RX_N]);
			fprintf(out, " a_clamp_hi_V[HSIO_RX_N]  = %f\n", a_clamp_hi_V[HSIO_RX_N]);
			fprintf(out, " state_V[HSIO_RX_N]       = %d\n", state_V[HSIO_RX_N]);
			fprintf(out, " delay_V[HSIO_RX_N]       = %f\n", delay_V[HSIO_RX_N]);
			fprintf(out, "\n");
#endif
#if defined(HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_CURRENT_PPMU)
			fprintf(out, "get_serdes_current_ppmu ----------------------------------\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s    site = %d\n", pinId_RxP.GetName(), iSiteP);
			fprintf(out, " value_A[HSIO_RX_P]       = %f\n", value_A[HSIO_RX_P][iSiteP]);
			fprintf(out, " v_range_A[HSIO_RX_P]     = %f\n", v_range_A[HSIO_RX_P]);
			fprintf(out, " i_range_A[HSIO_RX_P]     = %f\n", i_range_A[HSIO_RX_P]);
			fprintf(out, " v_clamp_lo_A[HSIO_RX_P]  = %f\n", v_clamp_lo_A[HSIO_RX_P]);
			fprintf(out, " v_clamp_hi_A[HSIO_RX_P]  = %f\n", v_clamp_hi_A[HSIO_RX_P]);
			fprintf(out, " state_A[HSIO_RX_P]       = %d\n", state_A[HSIO_RX_P]);
			fprintf(out, " delay_A[HSIO_RX_P]       = %f\n", delay_A[HSIO_RX_P]);
			fprintf(out, "\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s    site = %d\n", pinId_RxN.GetName(), iSiteN);
			fprintf(out, " value_A[HSIO_RX_N]       = %f\n", value_A[HSIO_RX_N][iSiteN]);
			fprintf(out, " v_range_A[HSIO_RX_N]     = %f\n", v_range_A[HSIO_RX_N]);
			fprintf(out, " i_range_A[HSIO_RX_N]     = %f\n", i_range_A[HSIO_RX_N]);
			fprintf(out, " v_clamp_lo_A[HSIO_RX_N]  = %f\n", v_clamp_lo_A[HSIO_RX_N]);
			fprintf(out, " v_clamp_hi_A[HSIO_RX_N]  = %f\n", v_clamp_hi_A[HSIO_RX_N]);
			fprintf(out, " state_A[HSIO_RX_N]       = %d\n", state_A[HSIO_RX_N]);
			fprintf(out, " delay_A[HSIO_RX_N]       = %f\n", delay_A[HSIO_RX_N]);
			fprintf(out, "\n");
#endif
#if defined(HSIO_RX_GDT_DEBUG_GET_PROP____SERDES_GET_CONNECT)
			fprintf(out, "serdes_get_connect ----------------------------------\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_RxP.GetName());
			fprintf(out, " relay_cntl[HSIO_RX_P]       = %d\n", relay_cntl[HSIO_RX_P]);
			fprintf(out, " delay_connect[HSIO_RX_P]       = %f\n", delay_connect[HSIO_RX_P]);
			fprintf(out, "\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_RxN.GetName());
			fprintf(out, " relay_cntl[HSIO_RX_N]    = %d\n", relay_cntl[HSIO_RX_N]);
			fprintf(out, " delay_connect[HSIO_RX_N] = %f\n", delay_connect[HSIO_RX_N]);
			fprintf(out, "\n");
#endif
#if defined(HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_PPMU_STATUS)
			fprintf(out, "get_serdes_ppmu_status ----------------------------------\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_Rx.GetName());
			//------------------------------------------
			//enum ev_RTLS_serdes_ppmu_mode 
			//    EV_SERDES_FVMV      = 0x00,                 /* force v measure i    */
			//    EV_SERDES_FVMI      = 0x01,                 /* force v measure v    */
			//    EV_SERDES_FIMV      = 0x02,                 /* force i measure v    */
			//    EV_SERDES_FIMI      = 0x03,                 /* force i measure v    */
			//    EV_SERDES_FNMV      = 0x04,                 /* force nothing measure v */
			//    EV_SERDES_NO_PPMU_MODE = TR_NO_INT          /* NOP the parameter      */
			
			switch (ppmu_mode[HSIO_RX_PN]) 
			{
				case EV_SERDES_FVMV:	str="EV_SERDES_FVMV";	break;		
				case EV_SERDES_FIMV:	str="EV_SERDES_FIMV";	break;		
				case EV_SERDES_FNMV:	str="EV_SERDES_FNMV";	break;
				case EV_SERDES_FVMI:	str="EV_SERDES_FVMI";	break;		
				case EV_SERDES_FIMI:	str="EV_SERDES_FIMI";	break;
				default:				str="????";	break;
			}
			fprintf(out, " ppmu_mode[HSIO_RX_PN]     = %s\n", str.c_str());			
			//------------------------------------------
			fprintf(out, " measure_rng[HSIO_RX_PN]   = %f\n", measure_rng[HSIO_RX_PN]);			
			fprintf(out, "\n");
#endif
#if defined(HSIO_RX_GDT_DEBUG_GET_PROP____GET_SERDES_CONNECT_STATE)
			fprintf(out, "get_serdes_connect_state ----------------------------------\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_RxP.GetName());
			fprintf(out, " safe_state[HSIO_RX_P]    = %d\n", safe_state[HSIO_RX_P]);
			fprintf(out, " ppmu_active[HSIO_RX_P]   = %d\n", ppmu_active[HSIO_RX_P]);
			fprintf(out, " vcom_active[HSIO_RX_P]   = %d\n", vcom_active[HSIO_RX_P]);
			//------------------------------------------
			//enum ev_RTLS_serdes_couple
			//    EV_SERDES_DC_COUPLE,                        /* DC Couple */
			//    EV_SERDES_AC_COUPLE,                        /* AC Couple */
			//    EV_SERDES_INVALID_COUPLE = TR_NO_INT        /* NOP the parameter */
			switch(rly_couple[HSIO_RX_P])
			{
				case EV_SERDES_DC_COUPLE:	str="EV_SERDES_DC_COUPLE";	break;
				case EV_SERDES_AC_COUPLE:	str="EV_SERDES_AC_COUPLE";	break;
				default:					str="????";	break;
			}
			fprintf(out, " rly_couple[HSIO_RX_P])   = %s\n", str.c_str());
			//------------------------------------------
			fprintf(out, "\n");
			fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_RxN.GetName());
			fprintf(out, " safe_state[HSIO_RX_N]    = %d\n", safe_state[HSIO_RX_N]);
			fprintf(out, " ppmu_active[HSIO_RX_N]   = %d\n", ppmu_active[HSIO_RX_N]);
			fprintf(out, " vcom_active[HSIO_RX_N]   = %d\n", vcom_active[HSIO_RX_N]);
			//------------------------------------------
			//enum ev_RTLS_serdes_couple
			//    EV_SERDES_DC_COUPLE,                        /* DC Couple */
			//    EV_SERDES_AC_COUPLE,                        /* AC Couple */
			//    EV_SERDES_INVALID_COUPLE = TR_NO_INT        /* NOP the parameter */
			switch(rly_couple[HSIO_RX_N])
			{
				case EV_SERDES_DC_COUPLE:	str="EV_SERDES_DC_COUPLE";	break;
				case EV_SERDES_AC_COUPLE:	str="EV_SERDES_AC_COUPLE";	break;
				default:					str="????";	break;
			}
			fprintf(out, " rly_couple[HSIO_RX_N])   = %s\n", str.c_str());
			//------------------------------------------
			//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
#endif
			//Update properties	- RX		
			for(j = 0 ; j < 2 ; j++) //TxP,TxN,RxP,RxN
			{
				if(iPinPairs[j] < 0)
					continue;
				
				//Update values for RX common properties 
				SetProperty_Float(iPinPairs[j], GetPropertyName(RX_VOD), 			vod, 			U_V);
				SetProperty_Float(iPinPairs[j], GetPropertyName(RX_VREF), 			vref, 			U_V);
				SetProperty_Float(iPinPairs[j], GetPropertyName(RX_VCOM), 			vcom[HSIO_RX_PN],U_V);
				SetProperty_Float(iPinPairs[j], GetPropertyName(RX_EQUALIZATION), 	equalization, 	U_NULL);
				SetProperty_Float(iPinPairs[j], GetPropertyName(RX_DELAY),			delayRX,			U_s);
				SetProperty_Interger(iPinPairs[j], GetPropertyName(RX_AVERAGE),		averageRX);
				
				propx = GetProperty(RX_LOAD);	// find property by name
				switch (load_mode[HSIO_RX_PN]) 
				{
					case EV_SERDES_LM_OFF:		propx->change_property_enum(iPinPairs[j], "OFF"   );  break;
					case EV_SERDES_LM_VTT:		propx->change_property_enum(iPinPairs[j], "VTERM"   );  break;
					default:					propx->change_property_enum(iPinPairs[j], "OFF"          );  break;
				}
				
				propx = GetProperty(RX_MEASURE_MODE);
				b_PPMUMeasureMode_Voltage=true;
				switch (ppmu_mode[HSIO_RX_PN]) 
				{
					case EV_SERDES_FVMV:		
					case EV_SERDES_FIMV:		
						case EV_SERDES_FNMV:			propx->change_property_enum(iPinPairs[j], "VOLTAGE"	);	break;
					case EV_SERDES_FVMI:		
						case EV_SERDES_FIMI:			propx->change_property_enum(iPinPairs[j], "CURRENT"	);	
						b_PPMUMeasureMode_Voltage=false;
						break;
						default:						propx->change_property_enum(iPinPairs[j], "VOLTAGE");	break;
				}
				
				propx = GetProperty(RX_FORCE);
				b_PPMUForceVoltage=false;
				switch (ppmu_mode[HSIO_RX_PN]) 
				{
					case EV_SERDES_FVMV:		
						case EV_SERDES_FVMI:			propx->change_property_enum(iPinPairs[j], "VOLTAGE"	);  
						b_PPMUForceVoltage=true;
						break;
					case EV_SERDES_FIMV:		
						case EV_SERDES_FIMI:			propx->change_property_enum(iPinPairs[j], "CURRENT"	);	break;
						case EV_SERDES_FNMV:			propx->change_property_enum(iPinPairs[j], "HiZ MODE");	break;
						default:						propx->change_property_enum(iPinPairs[j], "HiZ MODE");	break;
				}
				
				propx = GetProperty(RX_PPMU);
				ev_RTLS_on_off rtls_on_off_P;
				ev_RTLS_on_off rtls_on_off_N;
				if(b_PPMUForceVoltage)
				{
					rtls_on_off_P = state_V[HSIO_RX_P];
					rtls_on_off_N = state_V[HSIO_RX_N];
				}
				else
				{
					rtls_on_off_P = state_A[HSIO_RX_P];
					rtls_on_off_N = state_A[HSIO_RX_N];
				}
				BYTE ConDisconMask = 0; //xxxx xEPN    E=ERROR  P=POS  N=NEG
				if( (rtls_on_off_P == REMOVE) || (rtls_on_off_P == DISCONN) )
					ConDisconMask = 0; //xxxx xx0X
				else if( (rtls_on_off_P == APPLY) || (rtls_on_off_P == CONN) )
					ConDisconMask = 2; //xxxx xx1X
				else
					ConDisconMask = 4; //xxxx x100
				
				if( (rtls_on_off_N == REMOVE) || (rtls_on_off_N == DISCONN) )
					ConDisconMask &= 2; //xxxx xxX0
				else if( (rtls_on_off_N == APPLY) || (rtls_on_off_N == CONN) )
					ConDisconMask |= 1; //xxxx xxX1
				else
					ConDisconMask = 4; //xxxx x100
				
				switch(ConDisconMask)
				{
					case 0:			propx->change_property_enum(iPinPairs[j], "DISCONNECT"	);	break;
					case 1:			propx->change_property_enum(iPinPairs[j], "CONNECT N"	);	break;
					case 2:			propx->change_property_enum(iPinPairs[j], "CONNECT P"	);	break;
					case 3:			propx->change_property_enum(iPinPairs[j], "CONNECT"	);	break;
					default:		propx->change_property_enum(iPinPairs[j], " "	);	break;
				}
				
				propx = GetProperty(RX_RANGE);
				if (propx) 
				{
					if(b_PPMUForceVoltage)
					{
						propx->enum_zap();
						propx->change_enum_int ( 0, "-1.5 V - 6.5 V",	0x00 );
						propx->change_property_enum(iPinPairs[j], "-1.5 V - 6.5 V"   );
					}
					else
					{
						propx->enum_zap();
						propx->change_enum_int ( 0, "8 mA",	0x00 ); 
						propx->change_enum_int ( 1, "32 mA",	0x01 ); 
						if(fabs(i_range_A[HSIO_RX_P] - 0.008) < 0.001)
						{
							propx->change_property_enum(iPinPairs[j], "8 mA"   );
							iCurrentRangeA[j]=0; //8 mA
						}
						else if(fabs(i_range_A[HSIO_RX_P] - 0.032) < 0.001)
						{
							propx->change_property_enum(iPinPairs[j], "32 mA"   );
							iCurrentRangeA[j]=1; //32 mA
						}
						else
						{
							propx->change_property_enum(iPinPairs[j], "8 mA"   );
							iCurrentRangeA[j]=0; //8 mA
						}
					}
					bRangeChanged = false;
					
					propx->set_editable(!b_PPMUForceVoltage);
				}
				
				propx = GetProperty(RX_MEASURE_RANGE);
				if (propx) 
				{
					if(b_PPMUMeasureMode_Voltage)
					{
						propx->enum_zap();
						propx->change_enum_int ( 0, "-1.5 V - 6.5 V",	0x00 );
						propx->change_property_enum(iPinPairs[j], "-1.5 V - 6.5 V"   );
					}
					else
					{
						propx->enum_zap();
						propx->change_enum_int ( 0, "8 mA",	0x00 ); 
						propx->change_enum_int ( 1, "32 mA",	0x01 ); 
						if(fabs(measure_rng[HSIO_RX_PN] - 0.008) < 0.001)
						{
							propx->change_property_enum(iPinPairs[j], "8 mA"   );
							iCurrentMeasRangeA[j]=0; //8 mA
						}
						else if(fabs(measure_rng[HSIO_RX_PN] - 0.032) < 0.001)
						{
							propx->change_property_enum(iPinPairs[j], "32 mA"   );
							iCurrentMeasRangeA[j]=1; //32 mA
						}
						else
						{
							propx->change_property_enum(iPinPairs[j], "8 mA"   );
							iCurrentMeasRangeA[j]=0; //8 mA
						}
					}
					bMeasRangeChanged = false;
					
					propx->set_editable(!b_PPMUMeasureMode_Voltage);
				}
				
				propx = GetProperty(RX_PPMU_STATUS);	// find property by name
                propx->change_property_string (iPinPairs[j], ppmu_active[HSIO_RX_P] ? "Active" : "Passive");
				
				propx = GetProperty(RX_VCOM_STATUS);	// find property by name
                propx->change_property_string (iPinPairs[j], vcom_active[HSIO_RX_P] ? "Active" : "Passive");
				
				propx = GetProperty(RX_SEQ_NAME);	// find property by name
				if(bSeqState)
					propx->change_property_string (iPinPairs[j], seq_name);
				else
					propx->change_property_string (iPinPairs[j], "");
				
				iSite = 0;
				if(i_pinRxP != -1)
					iSite = GetSite(pins, i_pinRxP);
				else if(i_pinRxN != -1)
					iSite = GetSite(pins, i_pinRxN);
				std::string strExecStatus = "";
				if(bSeqState)
				{
					switch(seq_state[iSite])
					{
						case 0:
							strExecStatus = "Idle";
							break;
						case 1:
							strExecStatus = "User Keep Alive";
							break;
						case 5:
							strExecStatus = "Run";
							break;
						case 6:
							strExecStatus = "Home Keep Alive";
							break;
						case 7:
							strExecStatus = "Infinite Repeat";
							break;
						default:
							strExecStatus = "Unknown";
							break;
					}
				}

				propx = GetProperty(RX_EXEC_STATUS);	// find property by name
                propx->change_property_string (iPinPairs[j], strExecStatus.c_str());
				
				//Update values for RX-P properties
				if(i_pinRxP != -1)
				{
					iSite = GetSite(pins, i_pinRxP);
					
					SetClamps(iPinPairs[j], iPinPairs, iSite, HSIO_RX_P, b_PPMUForceVoltage);
					//SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_P), (relay_cntl[HSIO_RX_P] && EV_SERDES_PPMU_LOCAL));
					ev_RTLS_on_off rtls_on_off;
					if(b_PPMUForceVoltage)
						rtls_on_off = state_V[HSIO_RX_P];
					else
						rtls_on_off = state_A[HSIO_RX_P];
					
					SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_P), 
										(rtls_on_off == REMOVE || rtls_on_off == DISCONN) ? false : true);
					
					SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_P), rly_couple[HSIO_RX_P] == EV_SERDES_DC_COUPLE ? 1 : 0);
					propx = GetProperty(RX_AC_DC_COUPLING_STATUS_P);	// find property by name
					propx->change_property_string (iPinPairs[j], rly_couple[HSIO_RX_P] == EV_SERDES_DC_COUPLE ? "DC Coupled" : "AC Coupled");
				}
				//Update values for RX-N properties
				if(i_pinRxN != -1)
				{
					iSite = GetSite(pins, i_pinRxN);
					
					SetClamps(iPinPairs[j], iPinPairs, iSite, HSIO_RX_N, b_PPMUForceVoltage);
					//SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_N), (relay_cntl[HSIO_RX_N] && EV_SERDES_PPMU_LOCAL));
					ev_RTLS_on_off rtls_on_off;
					if(b_PPMUForceVoltage)
						rtls_on_off = state_V[HSIO_RX_N];
					else
						rtls_on_off = state_A[HSIO_RX_N];
					
					SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_PPMU_N), 
										(rtls_on_off == REMOVE || rtls_on_off == DISCONN) ? false : true);
					
					SetProperty_Boolean(iPinPairs[j], GetPropertyName(RX_REL_N), rly_couple[HSIO_RX_N] == EV_SERDES_DC_COUPLE ? 1 : 0);
					propx = GetProperty(RX_AC_DC_COUPLING_STATUS_N);	// find property by name
					propx->change_property_string (iPinPairs[j], rly_couple[HSIO_RX_N] == EV_SERDES_DC_COUPLE ? "DC Coupled" : "AC Coupled");
				}
			}
		}
	}			
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_GET_PROP)
	fclose(out);
#endif
    return 0;
}

//Temp solution. Should be fixed
int XHsioRxInstrument::GetPinIdx(const EVD_GDTPinIdArray &pins, int pinIndex) 
{
	string pName = (pins.get_pin(pinIndex))->get_name();
	
	int i=0;
	int size = mapPinIdPair.size();
	for(i = 0 ; i < size ; i++) 
	{ 
		if(mapPinIdPair[i]==-1)
			continue;
		if(EV_Pgid(mapPinIdPair[i]).GetName() == pName)
			break;
	}
	return mapPinPair[i];
}

void XHsioRxInstrument::DoMeasue(const EVD_GDTPinIdArray &pins, bool DisplayResult) 
{
	
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_DO_MEASUE)
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " XHsioRxInstrument::DoMeasue xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n");
	//fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
	
	int pinIndex;	
	
	int PinIdPair[2];
	int iPinPairs[2];
	int i;
	bool bFound;
	
	ev_multi_float measval;
	
	
	EVD_GDTProperty* propx;			// declare a property object
	propx = GetProperty(RX_MEASURE_MODE);	// find property by name
	
    for (pinIndex = 0; pinIndex < pins.get_num(); pinIndex++ )
    {
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fprintf(out, " pinRealIndex = %d\n", GetPinIdx(pins, pinIndex));
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
		
        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        EV_Pgid pinId = pinx->get_pgid();
		int pidx = pinId;
        //EV_Pgid pinId_1 = EV_Pgid(pidx);
		
		int site = GetSite(pins, pinIndex);
		if(site < 0)
			continue;
		
		int size = mapPinIdPair.size();
		bFound = false;
		for(i = 0 ; i < size ; i++) 
		{ 
			PinIdPair[0] = mapPinIdPair[i++];
			PinIdPair[1] = mapPinIdPair[i];
			
			if( (pidx == PinIdPair[0]) || (pidx == PinIdPair[1]) )
			{
				bFound = true;
				break;
			}
		}
		if(!bFound)
			continue; //ERROR we should never get here
		
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fprintf(out, " pidx = %d   name = %s  pinx->get_name() = %s\n", pidx, pinId.GetName(), pinx->get_name());
fprintf(out, " pidx = %d = %d, %d\n", pidx, PinIdPair[0], PinIdPair[1]);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
		
		//delay = GetProperty_Float(pinIndex, GetPropertyName(RX_DELAY), U_s);
		//averages = GetProperty_Integer(pinIndex, GetPropertyName(RX_AVERAGE));
		
		EV_Pgid pinId_RX_P = (PinIdPair[0] == -1) ? EV_Pgid() : EV_Pgid(PinIdPair[0]);
		EV_Pgid pinId_RX_N = (PinIdPair[1] == -1) ? EV_Pgid() : EV_Pgid(PinIdPair[1]);
		
		//float delay = GetProperty_Float(pinIndex, GetPropertyName(RX_DELAY), U_s);
		//int32 averages = GetProperty_Integer(pinIndex, GetPropertyName(RX_AVERAGE));
		int measure_mode = get_property_enum_int(propx, pinIndex);
		ev_RTLS_meas_method meas_method = PARALLEL;
		
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_DO_MEASUE)
		//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		fprintf(out, " delay = %f   averages = %d\n", delayRX, averageRX);
		fprintf(out, " measure_mode = %d\n", measure_mode);
		//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
		
		if ( measure_mode == 0x00 )  //VOLTAGE
		{
			if(1)
			{
				if(PinIdPair[HSIO_RX_P] != -1)
				{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_DO_MEASUE)
					//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
					fprintf(out, " measure_serdes_voltage_ppmu(\n");
					fprintf(out, "                              pin = %s\n", pinId_RX_P.GetName());
					fprintf(out, "                              v_range = %f\n", v_range_V[HSIO_RX_P]);
					fprintf(out, "                              averages = %d\n", averageRX);
					fprintf(out, "                              state = %d (0 = REMOVE  1 = APPLY  2 = CONNECT  3 = DISCONNECT)\n", state_V[HSIO_RX_P]);
					fprintf(out, "                              delay = %f\n", delayRX);
					fprintf(out, "                             )\n");
					//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
					//measval= 
					//	measure_serdes_voltage_ppmu(pinId_RX_P,
					//								v_range_V[HSIO_RX_P],
					//								averageRX,
					//								state_V[HSIO_RX_P],
					//								delayRX);
					
					if(DisplayResult)
						SetProperty_Float(GetPinIdx(pins, pinIndex), GetPropertyName(RX_MEASURE_RESULT_P), measval[site], U_V);
				}
				if(PinIdPair[HSIO_RX_N] != -1)
				{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_DO_MEASUE)
					//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
					fprintf(out, " measure_serdes_voltage_ppmu(\n");
					fprintf(out, "                              pin = %s\n", pinId_RX_N.GetName());
					fprintf(out, "                              v_range = %f\n", v_range_V[HSIO_RX_N]);
					fprintf(out, "                              averages = %d\n", averageRX);
					fprintf(out, "                              state = %d (0 = REMOVE  1 = APPLY  2 = CONNECT  3 = DISCONNECT)\n", state_V[HSIO_RX_N]);
					fprintf(out, "                              delay = %f\n", delayRX);
					fprintf(out, "                             )\n");
					//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
					//measval= 
					//	measure_serdes_voltage_ppmu(pinId_RX_N,
					//								v_range_V[HSIO_RX_N],
					//								averageRX,
					//								state_V[HSIO_RX_N],
					//								delayRX);
					
					if(DisplayResult)
						SetProperty_Float(GetPinIdx(pins, pinIndex), GetPropertyName(RX_MEASURE_RESULT_N), measval[site], U_V);
				}
			}
		}
		else //CURRENT
		{
			if(1)
			{
				if(PinIdPair[HSIO_RX_P] != -1)
				{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_DO_MEASUE)
					//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
					fprintf(out, " measure_serdes_current_ppmu(\n");
					fprintf(out, "                              pin = %s\n", pinId_RX_P.GetName());
					fprintf(out, "                              v_range = %f\n", v_range_A[HSIO_RX_P]);
					fprintf(out, "                              averages = %d\n", averageRX);
					fprintf(out, "                              state = %d\n", state_A[HSIO_RX_P]);
					fprintf(out, "                              meas_method = %d (0 = PARALLEL)\n", meas_method);
					fprintf(out, "                              delay = %f\n", delayRX);
					fprintf(out, "                             )\n");
					//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
					//					measval= 
					//measure_serdes_current_ppmu(pinId_RX_P,
					//								v_range_A[HSIO_RX_P],
					//								averageRX,
					//								state_A[HSIO_RX_P],
					//								meas_method,
					//								delayRX);
					
					if(DisplayResult)
						SetProperty_Float(GetPinIdx(pins, pinIndex), GetPropertyName(RX_MEASURE_RESULT_P), measval[site], U_A);
				}
				if(PinIdPair[HSIO_RX_N] != -1)
				{
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_DO_MEASUE)
					//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
					fprintf(out, " measure_serdes_current_ppmu(\n");
					fprintf(out, "                              pin = %s\n", pinId_RX_N.GetName());
					fprintf(out, "                              v_range = %f\n", v_range_A[HSIO_RX_N]);
					fprintf(out, "                              averages = %d\n", averageRX);
					fprintf(out, "                              state = %d\n", state_A[HSIO_RX_N]);
					fprintf(out, "                              meas_method = %d (0 = PARALLEL)\n", meas_method);
					fprintf(out, "                              delay = %f\n", delayRX);
					fprintf(out, "                             )\n");
					//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
					//measval= 
					//	measure_serdes_current_ppmu(pinId_RX_N,
					//								v_range_A[HSIO_RX_N],
					//								averageRX,
					//								state_A[HSIO_RX_N],
					//								meas_method,
					//								delayRX);
					
					if(DisplayResult)
						SetProperty_Float(GetPinIdx(pins, pinIndex), GetPropertyName(RX_MEASURE_RESULT_N), measval[site], U_A);
				}
			}
		}
	}
	
#if defined(HSIO_RX_GDT_DEBUG) && defined(HSIO_RX_GDT_DEBUG_DO_MEASUE)
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
}

// perform requested operation
int XHsioRxInstrument::DoOperation( int operationIndex, const EVD_GDTPinIdArray &pins ) 
{
#ifdef HSIO_RX_GDT_DEBUG
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " XHsioRxInstrument::DoOperation ??????????????????????\n");
	fprintf(out, " operationIndex = %d\n", operationIndex);
	fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
	switch(operationIndex)
	{
		case RX_MEASURE_BTN: //Measure button is pressed in HSIO RX
			DoMeasue(pins);
			break;
		default:
			break;
	}
	
    return 0;
} 

// RedrawDiagrams() uses the mapPinPair to set a correct states of the properties in diagrams.
//The GDT will only show properties for the pins entered  by the user. 
//For example if the user only enters a RXN pin, the TXP/TXN panel will contain no properties (i.e. blank fields), 
//the RXP/RXN panel will only show properties that are 
//a) shared between RXN and RXP 
//b) properties specific to the RXN pin. 
//Properties specific to the RXP pin will not be shown (i.e. blank fields).

void XHsioRxInstrument::RedrawDiagrams(const EVD_GDTPinIdArray& pins)
{
	int iPinPairs[2];
	bool bEnLogic[HSIO_RX_ALL];
	
	int i;
	int size = mapPinPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		iPinPairs[HSIO_RX_P] = mapPinPair[i++];
		iPinPairs[HSIO_RX_N] = mapPinPair[i];
		
		bEnLogic[HSIO_RX]	= ( (iPinPairs[HSIO_RX_P] != -1) || (iPinPairs[HSIO_RX_N] != -1) ) ? true : false;
		bEnLogic[HSIO_RX_P] = ( iPinPairs[HSIO_RX_P] != -1 ) ? true : false;
		bEnLogic[HSIO_RX_N] = ( iPinPairs[HSIO_RX_N] != -1 ) ? true : false;
		
		int j;
		for(j = 0 ; j < 2 ; j++) //TxP,TxN,RxP,RxN
		{
			int pin = iPinPairs[j];
			
			int prop = 0;
			//while(propertyTable[prop].hsioType != HSIO_RX_ALL)
			while (strlen(GetPropertyName(prop)) > 0)
			{
				Enable(	pin, prop, bEnLogic[propertyTable[prop].hsioType]);	
				prop++;
				
			}
		}
	}
}

void XHsioRxInstrument::Enable(int pinIndex, int propID, bool bEnable)
{
	if(propertyTable[propID].editable == false) //if the property should always be in disable state then do nothing
		return;
	
	EVD_GDTProperty* propx = GetProperty(propID);	// find property by name
    if(!propx)
		return;
	propx->set_editable(bEnable);
	if(bEnable)
		return;
	//if(propertyTable[idx].type == PR_STRING)
	//	propx->change_property_string( pinIndex, "----" );
}

void XHsioRxInstrument::SetProperty_Float(int pinIndex, const char* propName, double value, STI_UNITS units)
{
    char text[40];
    CXProperty::MakeFloatString (text, value, units, 1, 1);  /////	
	
    EVD_GDTProperty *propx = get_property(propName);
    if (propx)
		propx->change_property_string(pinIndex, text);
}

float XHsioRxInstrument::GetProperty_Float(int pinIndex, const char* propName, STI_UNITS units)
{
    float result = TR_NO_FLOAT;
    EVD_GDTProperty *propx = get_property (propName);
    if (propx)
    {
		const char* strValue = propx->get_property_string(pinIndex);
		result = CXProperty::ConvertFloatString(strValue, units);
    }
    return result;
}

void XHsioRxInstrument::SetProperty_Interger(int pinIndex, const char* propName, int value)
{
	char text[40];
	CXProperty::MakeIntString(text, value );
	EVD_GDTProperty *propx = get_property(propName);
	if(propx)
	{
		propx->change_property_string(pinIndex, text);
		propx->change_property_applied(pinIndex, 1);
	}
}

int XHsioRxInstrument::GetProperty_Integer(int pinIndex, const char* propName)
{
	EVD_GDTProperty *propx = get_property (propName);
	const char* strValue = propx->get_property_string(pinIndex);
	int result = CXProperty::ConvertIntString(strValue, U_NULL);
	
	return result;
}

void XHsioRxInstrument::SetProperty_Boolean(int pinIndex, const char* propName, unsigned32 value)
{
	EVD_GDTProperty *propx = get_property(propName);
	if(propx)
	{
		propx->change_property_boolean(pinIndex, value);
		propx->change_property_applied(pinIndex, 1);
	}
}

// Read the value out of a property's enum as the integer value programmed 
// with that enum. This should really be part of the EVD_GDTProperty class.
int XHsioRxInstrument::get_property_enum_int(const EVD_GDTProperty *epropx, int pin_index)
{
    if (epropx) {
        const char *enum_value = epropx->get_property_enum (pin_index);
        const EVD_GDTEnumeration* enumeration = epropx->read_enumeration();
        if (enumeration) {
            int index = enumeration->element_to_index(enum_value);
            if (index >= 0) {
                return enumeration->get_element_int(index);
            }
        }
    }
    return -1;
}


C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* hsiorx_gdt_instance()
{
#ifdef HSIO_RX_GDT_DEBUG
	//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	FILE* out=fopen("/u/amovsisy/dbg", "a");
	fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
	fprintf(out, " hsioRX_gdt_instance !!!!!!!!!!!!!!!!!!!!\n");
	fclose(out);
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
    EVD_GDTInstrument* propertySet = new XHsioRxInstrument;
    return propertySet;
}

