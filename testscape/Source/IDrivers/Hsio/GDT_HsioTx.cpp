// HSIOTX gdt interface to the GDT GUI

//#define HSIO_TX_GDT_DEBUG
//#define HSIO_TX_GDT_DEBUG_GET_PROP
	//#define HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_LEVELS
	//#define HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_PIN_MODE
	//#define HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_VOLTAGE_PPMU
	//#define HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_CURRENT_PPMU
	//#define HSIO_TX_GDT_DEBUG_GET_PROP____SERDES_GET_CONNECT
	//#define HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_PPMU_STATUS
	//#define HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_CONNECT_STATE
//#define HSIO_TX_GDT_DEBUG_APPLY_PROP
//#define HSIO_TX_GDT_DEBUG_DO_MEASUE
//#define HSIO_TX_GDT_DEBUG_PROP_CHECK
//#define HSIO_TX_GDT_DEBUG_TIE_PINS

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
#include "GDT_HsioTx.h"

//int XHsioTxInstrument::Initialize()
//int XHsioTxInstrument::PropertyCheck ( const EVD_GDTPinIdArray &pins) // to evaluate apply settings are correct 
//int XHsioTxInstrument::ApplyProperties(const EVD_GDTPinIdArray &pins) 
//int XHsioTxInstrument::GetProperties(const EVD_GDTPinIdArray &pins)
//int XHsioTxInstrument::DoOperation( int operationIndex, const EVD_GDTPinIdArray &pins ) 
//void XHsioTxInstrument::DoMeasue(const EVD_GDTPinIdArray &pins) 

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
XHsioTxInstrument::XHsioTxInstrument() 
{
	delayTX = 0.0;
	averageTX = 1;
}

XHsioTxInstrument::~XHsioTxInstrument()
{
	mapPinPair.clear();
	mapPinIdPair.clear();
}

int XHsioTxInstrument::OnLoad ()
{
#ifdef HSIO_TX_GDT_DEBUG
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " XHsioTxInstrument::OnLoad ??????????????????????\n");
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
    //ClearAndDestroy();
    return TRUE;
}

int XHsioTxInstrument::OnUnload ()
{
#ifdef HSIO_TX_GDT_DEBUG
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " XHsioTxInstrument::OnUnload ??????????????????????\n");
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
    //ClearAndDestroy();
    return TRUE;
}

int XHsioTxInstrument::IsPinIdValid(int pinid)
{
    return 1;
}
void XHsioTxInstrument::InsertAllProperties()
{
#ifdef HSIO_TX_GDT_DEBUG
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " XHsioTxInstrument::InsertAllProperties -----------------------------\n");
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
//#ifdef HSIO_TX_GDT_DEBUG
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
#ifdef HSIO_TX_GDT_DEBUG
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
}

void XHsioTxInstrument::InsertAllEnums()
{
	EVD_GDTProperty* propx;
	
//TX only -----------------------------------------------------------

	propx = GetProperty(TX_DRIVER); //ev_RTLS_serdes_drv_mode
	if (propx) 
	{
		propx->change_enum_int ( 0, "PATTERN",	0x00);
		propx->change_enum_int ( 1, "LOW",		0x01); 
		propx->change_enum_int ( 2, "HIGH",		0x02);
	}
	
	propx = GetProperty(TX_COMMONMODE); //ev_RTLS_serdes_vcom_mode
	if (propx) 
	{
		propx->change_enum_int ( 0, "OFF",	0x00 );
		propx->change_enum_int ( 1, "ON",	0x01 ); 
	}

//TX & RX common ----------------------------------------------------

//--------------
	propx = GetProperty(TX_PPMU);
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
	propx = GetProperty(TX_FORCE);
	if (propx) 
	{
		propx->change_enum_int ( 0, "VOLTAGE",	0x00 );
		propx->change_enum_int ( 1, "CURRENT",	0x01 ); 
		propx->change_enum_int ( 2, "HiZ MODE",	0x02 ); 
	}
	
//--------------
	propx = GetProperty(TX_RANGE);
	if (propx) 
	{
		propx->change_enum_int ( 0, "-1.5 V - 6.5 V",	0x00 );
//		propx->change_enum_int ( 1, "8 mA",	0x01 ); 
//		propx->change_enum_int ( 2, "32 mA",	0x02 ); 
	}
	
//--------------
	propx = GetProperty(TX_MEASURE_MODE);
	if (propx) 
	{
		propx->change_enum_int ( 0, "VOLTAGE",	0x00 );
		propx->change_enum_int ( 1, "CURRENT",	0x01 ); 
	}
	
//--------------

	propx = GetProperty(TX_MEASURE_RANGE);
	if (propx) 
	{
		propx->change_enum_int ( 0, "A",	0x00 );
		propx->change_enum_int ( 1, "B",	0x01 ); 
		propx->change_enum_int ( 2, "C",	0x02 ); 
	}
	
}

void XHsioTxInstrument::InsertAllOperations()
{
    insert_operation( TX_MEASURE_BTN, new EVD_GDTOperation ("MEASURE") );
}

int XHsioTxInstrument::Initialize()
{   
#ifdef HSIO_TX_GDT_DEBUG
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " XHsioTxInstrument::Initialize !!!!!!!!!!!!!!!!!!\n");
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
    insert_link ( 0, new EVD_GDTLink( "GDT_HSIOTX_LINK",  "hsio_tx.xml", "HSIO TX") );

    return 1;
}

bool XHsioTxInstrument::Modified(int propID, int propType, int* iPinPairs, int& iValue, double& fValue, STI_UNITS units, bool getForce) 
{
	bool bFound;
	EVD_GDTProperty* propx;			// declare a property object
	propx = GetProperty(propID);	// find property by name
	
	bFound=true;
	
	int iPinType = propertyTable[propID].hsioType;
	bool PinType[2];
	PinType[HSIO_TX_P] = ((iPinType == HSIO_TX_P) || (iPinType == HSIO_TX)) ? true : false;
	PinType[HSIO_TX_N] = ((iPinType == HSIO_TX_N) || (iPinType == HSIO_TX)) ? true : false;
	
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
//FILE* out=fopen("/u/amovsisy/dbg", "a");
//fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
//fprintf(out, " propertyName = %s\n", propertyTable[propID].propertyName);
//fprintf(out, " propID = %d    iPinType = %d    PinType[HSIO_TX_P] = %d     PinType[HSIO_TX_N] = %d    PinType[HSIO_RX_P] = %d    PinType[HSIO_RX_N] = %d\n", propID, iPinType, PinType[HSIO_TX_P], PinType[HSIO_TX_N], PinType[HSIO_RX_P], PinType[HSIO_RX_N]);
//fprintf(out, " iPinPairs[HSIO_TX_P] = %d     iPinPairs[HSIO_TX_N] = %d    iPinPairs[HSIO_RX_P] = %d    iPinPairs[HSIO_RX_N] = %d\n", iPinPairs[HSIO_TX_P], iPinPairs[HSIO_TX_N], iPinPairs[HSIO_RX_P], iPinPairs[HSIO_RX_N]);
//fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
	
	if((iPinPairs[HSIO_TX_P] != -1) && PinType[HSIO_TX_P] && (HasNewValues(propx, iPinPairs[HSIO_TX_P]) || getForce))
	{
		if(propType == PR_ENUM)
			iValue = get_property_enum_int(propx, iPinPairs[HSIO_TX_P]);
		else if(propType == PR_DOUBLE)
			fValue = GetProperty_Float(iPinPairs[HSIO_TX_P], GetPropertyName(propID), units);
		else if(propType == PR_INT)
			iValue = GetProperty_Integer(iPinPairs[HSIO_TX_P], GetPropertyName(propID));
		else 
			bFound=false;
	}
	else if((iPinPairs[HSIO_TX_N] != -1) && PinType[HSIO_TX_N] && (HasNewValues(propx, iPinPairs[HSIO_TX_N]) || getForce))
	{
		if(propType == PR_ENUM)
			iValue = get_property_enum_int(propx, iPinPairs[HSIO_TX_N]);
		else if(propType == PR_DOUBLE)
			fValue = GetProperty_Float(iPinPairs[HSIO_TX_N], GetPropertyName(propID), units);
		else if(propType == PR_INT)
			iValue = GetProperty_Integer(iPinPairs[HSIO_TX_N], GetPropertyName(propID));
		else 
			bFound=false;
	}
	else
		bFound=false;
		
	return bFound;
}

EVD_GDTProperty* XHsioTxInstrument::GetProperty(int propID) 
{
	return get_property(GetPropertyName(propID));
}

const char* XHsioTxInstrument::GetPropertyName(int propID) 
{
	return propertyTable[propID].propertyName;
}

int XHsioTxInstrument::PropertyCheck ( const EVD_GDTPinIdArray &pins) // to evaluate apply settings are correct 
{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_PROP_CHECK)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " XHsioTxInstrument::PropertyCheck ??????????????????????\n");
//fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif

	//TiePins(pins);
	
	bool b_TX;
	bool b_RX;
	
	int iPinPairs[2];
	EVD_GDTProperty* propx[TX_LAST];			// declare a property object
	bool bNewValue[TX_LAST];
	int iValue[TX_LAST];
	double fValue[TX_LAST];
	
	bool bForceVoltage;
	bool bMeasureMode_Voltage;

	int i;
	int j;
	
    for(i = 0 ; i < TX_LAST ; i++)
	{
		bNewValue[i]=false;
		propx[i]=GetProperty(i);
	}

	int size = mapPinPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		iPinPairs[HSIO_TX_P] = mapPinPair[i++];
		iPinPairs[HSIO_TX_N] = mapPinPair[i];

		int iSiteP = GetSite(pins, iPinPairs[HSIO_TX_P]);
		int iSiteN = GetSite(pins, iPinPairs[HSIO_TX_N]);
		
		//int i_txDriver_mode;
		//bNewValue[TX_DRIVER]=Modified(TX_DRIVER, PR_ENUM, iPinPairs, iValue, fValue);
		//propx[TX_DRIVER] = GetProperty(TX_DRIVER);	// find property by name
		//break;
		
		Modified(TX_FORCE, PR_ENUM, 			iPinPairs, iValue[TX_FORCE], fValue[TX_FORCE], U_NULL, true);
		Modified(TX_MEASURE_MODE, PR_ENUM,		iPinPairs, iValue[TX_MEASURE_MODE], fValue[TX_MEASURE_MODE], U_NULL, true);

		bForceVoltage = iValue[TX_FORCE] ? false : true;
		bMeasureMode_Voltage = iValue[TX_MEASURE_MODE] == 1 ? false : true;

//TX Check
		bNewValue[TX_DRIVER]=			Modified(TX_DRIVER, PR_ENUM, 			iPinPairs, iValue[TX_DRIVER], fValue[TX_DRIVER], U_NULL);
		bNewValue[TX_COMMONMODE]=		Modified(TX_COMMONMODE, PR_ENUM, 		iPinPairs, iValue[TX_COMMONMODE], fValue[TX_COMMONMODE], U_NULL);
		bNewValue[TX_PPMU]=				Modified(TX_PPMU, PR_ENUM, 				iPinPairs, iValue[TX_PPMU], fValue[TX_PPMU], U_NULL);
		bNewValue[TX_FORCE]=			Modified(TX_FORCE, PR_ENUM, 			iPinPairs, iValue[TX_FORCE], fValue[TX_FORCE], U_NULL);
		bNewValue[TX_RANGE]=			Modified(TX_RANGE, PR_ENUM, 			iPinPairs, iValue[TX_RANGE], fValue[TX_RANGE], U_NULL);
		bNewValue[TX_MEASURE_MODE]=		Modified(TX_MEASURE_MODE, PR_ENUM, 		iPinPairs, iValue[TX_MEASURE_MODE], fValue[TX_MEASURE_MODE], U_NULL);
		bNewValue[TX_MEASURE_RANGE]=	Modified(TX_MEASURE_RANGE, PR_ENUM,		iPinPairs, iValue[TX_MEASURE_RANGE], fValue[TX_MEASURE_RANGE], U_NULL);
		bNewValue[TX_EMPHASIS]=			Modified(TX_EMPHASIS, PR_DOUBLE, 		iPinPairs, iValue[TX_EMPHASIS], fValue[TX_EMPHASIS], U_NULL);
		bNewValue[TX_VOB]=				Modified(TX_VOB, PR_DOUBLE, 			iPinPairs, iValue[TX_VOB], fValue[TX_VOB], U_V);
		bNewValue[TX_VIH]=				Modified(TX_VIH, PR_DOUBLE, 			iPinPairs, iValue[TX_VIH], fValue[TX_VIH], U_V);
		bNewValue[TX_VIL]=				Modified(TX_VIL, PR_DOUBLE, 			iPinPairs, iValue[TX_VIL], fValue[TX_VIL], U_V);
		bNewValue[TX_VCOM]=				Modified(TX_VCOM, PR_DOUBLE, 			iPinPairs, iValue[TX_VCOM], fValue[TX_VCOM], U_V);
		bNewValue[TX_PPMU_CLAMP_H_P]=	Modified(TX_PPMU_CLAMP_H_P, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_CLAMP_H_P], fValue[TX_PPMU_CLAMP_H_P], U_V);
		bNewValue[TX_PPMU_FORCE_P]=		Modified(TX_PPMU_FORCE_P, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_FORCE_P], fValue[TX_PPMU_FORCE_P], U_V);
		bNewValue[TX_PPMU_CLAMP_L_P]=	Modified(TX_PPMU_CLAMP_L_P, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_CLAMP_L_P], fValue[TX_PPMU_CLAMP_L_P], U_V);
		bNewValue[TX_PPMU_CLAMP_H_N]=	Modified(TX_PPMU_CLAMP_H_N, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_CLAMP_H_N], fValue[TX_PPMU_CLAMP_H_N], U_V);
		bNewValue[TX_PPMU_FORCE_N]=		Modified(TX_PPMU_FORCE_N, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_FORCE_N], fValue[TX_PPMU_FORCE_N], U_V);
		bNewValue[TX_PPMU_CLAMP_L_N]=	Modified(TX_PPMU_CLAMP_L_N, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_CLAMP_L_N], fValue[TX_PPMU_CLAMP_L_N], U_V);
		bNewValue[TX_AVERAGE]=			Modified(TX_AVERAGE, PR_INT, 			iPinPairs, iValue[TX_AVERAGE], fValue[TX_AVERAGE], U_NULL);
		bNewValue[TX_DELAY]=			Modified(TX_DELAY, PR_DOUBLE, 			iPinPairs, iValue[TX_DELAY], fValue[TX_DELAY], U_s);
		
		if(iValue[TX_FORCE] == 0) //VOLTAGE
		{
			value_V[HSIO_TX_P][iSiteP] = fValue[TX_PPMU_FORCE_P];
			value_V[HSIO_TX_N][iSiteN] = fValue[TX_PPMU_FORCE_N];
		}
		else
		{
			value_A[HSIO_TX_P][iSiteP] = fValue[TX_PPMU_FORCE_P];
			value_A[HSIO_TX_N][iSiteN] = fValue[TX_PPMU_FORCE_N];
			v_clamp_lo_A[HSIO_TX_P] = fValue[TX_PPMU_CLAMP_L_P];
			v_clamp_hi_A[HSIO_TX_P] = fValue[TX_PPMU_CLAMP_H_P];
		}
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_PROP_CHECK)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fprintf(out, " TX---------------------------------------\n");
fprintf(out, " TX_DRIVER =           %d\n", iValue[TX_DRIVER]);
fprintf(out, " TX_COMMONMODE =       %d\n", iValue[TX_COMMONMODE]);
fprintf(out, " TX_PPMU =             %d\n", iValue[TX_PPMU]);
fprintf(out, " TX_FORCE =            %d\n", iValue[TX_FORCE]);
fprintf(out, " TX_RANGE =            %d\n", iValue[TX_RANGE]);
fprintf(out, " TX_MEASURE_MODE =     %d\n", iValue[TX_MEASURE_MODE]);
fprintf(out, " TX_MEASURE_RANGE =    %d\n", iValue[TX_MEASURE_RANGE]);
fprintf(out, " TX_EMPHASIS =         %f\n", fValue[TX_EMPHASIS]);
fprintf(out, " TX_VOB =              %f\n", fValue[TX_VOB]);
fprintf(out, " TX_VIH =              %f\n", fValue[TX_VIH]);
fprintf(out, " TX_VIL =              %f\n", fValue[TX_VIL]);
fprintf(out, " TX_VCOM =             %f\n", fValue[TX_VCOM]);
fprintf(out, " TX_PPMU_CLAMP_H_P =   %f\n", fValue[TX_PPMU_CLAMP_H_P]);
fprintf(out, " TX_PPMU_FORCE_P =     %f\n", fValue[TX_PPMU_FORCE_P]);
fprintf(out, " TX_PPMU_CLAMP_L_P =   %f\n", fValue[TX_PPMU_CLAMP_L_P]);
fprintf(out, " TX_PPMU_CLAMP_H_N =   %f\n", fValue[TX_PPMU_CLAMP_H_N]);
fprintf(out, " TX_PPMU_FORCE_N =     %f\n", fValue[TX_PPMU_FORCE_N]);
fprintf(out, " TX_PPMU_CLAMP_L_N =   %f\n", fValue[TX_PPMU_CLAMP_L_N]);
fprintf(out, "\n");
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
		
		for(j = 0 ; j < 2 ; j++) //TxP,TxN,RxP,RxN
		{
//fprintf(out, " j = %d  iPinPairs[j] = %d\n", j, iPinPairs[j]);
			if(iPinPairs[j] < 0)
				continue;
//TX -----------------------------------------------------------------------	
			if(bNewValue[TX_DRIVER])
			{
//fprintf(out, " iValue = %d\n", iValue);
				switch (iValue[TX_DRIVER]) 
				{
					case EV_SERDES_DM_PATTERN:		propx[TX_DRIVER]->change_property_enum(iPinPairs[j], "PATTERN"   );  break;
					case EV_SERDES_DM_LOW:			propx[TX_DRIVER]->change_property_enum(iPinPairs[j], "LOW"   );  break;
					case EV_SERDES_DM_HIGH:			propx[TX_DRIVER]->change_property_enum(iPinPairs[j], "HIGH"   );  break;
					default:						propx[TX_DRIVER]->change_property_enum(iPinPairs[j], "PATTERN"          );  break;
				}
			}
			if(bNewValue[TX_COMMONMODE])
			{
				switch (iValue[TX_COMMONMODE]) 
				{
					case 0:		propx[TX_COMMONMODE]->change_property_enum(iPinPairs[j], "OFF"   );  break;
					case 1:		propx[TX_COMMONMODE]->change_property_enum(iPinPairs[j], "ON"   );  break;
					default:	propx[TX_COMMONMODE]->change_property_enum(iPinPairs[j], "OFF"          );  break;
				}
			}
			if(bNewValue[TX_PPMU])
			{
				switch (iValue[TX_PPMU]) 
				{
					case 1:		propx[TX_PPMU]->change_property_enum(iPinPairs[j], "CONNECT"   );  break;
					case 2:		propx[TX_PPMU]->change_property_enum(iPinPairs[j], "CONNECT P"   );  break;
					case 3:		propx[TX_PPMU]->change_property_enum(iPinPairs[j], "CONNECT N"   );  break;
					case 4:		propx[TX_PPMU]->change_property_enum(iPinPairs[j], "DISCONNECT"   );  break;
					case 5:		propx[TX_PPMU]->change_property_enum(iPinPairs[j], "DISCONNECT P"   );  break;
					case 6:		propx[TX_PPMU]->change_property_enum(iPinPairs[j], "DISCONNECT N"   );  break;
					default:	propx[TX_PPMU]->change_property_enum(iPinPairs[j], " "          );  break;
				}
				switch (iValue[TX_PPMU]) //Update PPMU Relays
				{
					case 1:	//CONNECT	
							SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_P),true);	
							SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_N),true); 
							break;	
					case 2:	//CONNECT P
					case 6:	//DISCONNECT N
							SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_P),true);	
							SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_N),false); 
							break;	
					case 4:	//DISCONNECT
							SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_P),false);	
							SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_N),false); 
							break;	
					case 3:	//CONNECT N
					case 5:	//DISCONNECT P
							SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_P),false);	
							SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_N),true); 
							break;	
					default:
							break;	
				}
			}
			
			if(bNewValue[TX_FORCE])
			{
				switch (iValue[TX_FORCE]) 
				{
					case 0:		propx[TX_FORCE]->change_property_enum(iPinPairs[j], "VOLTAGE"   );  break;
					case 1:		propx[TX_FORCE]->change_property_enum(iPinPairs[j], "CURRENT"   );  break;
					case 2:		propx[TX_FORCE]->change_property_enum(iPinPairs[j], "HiZ MODE"          );  break;
					default:	propx[TX_FORCE]->change_property_enum(iPinPairs[j], "VOLTAGE"          );  break;
				}
					//bForceVoltage = iValue[TX_FORCE] ? false : true;
					
				if (propx[TX_RANGE]) 
				{
					if(bForceVoltage)
					{
						propx[TX_RANGE]->enum_zap();
						propx[TX_RANGE]->change_enum_int ( 0, "-1.5 V - 6.5 V",	0x00 );
						propx[TX_RANGE]->change_property_enum(iPinPairs[j], "-1.5 V - 6.5 V"   );
					}
					else
					{
						propx[TX_RANGE]->enum_zap();
						propx[TX_RANGE]->change_enum_int ( 0, "8 mA",	0x00 ); 
						propx[TX_RANGE]->change_enum_int ( 1, "32 mA",	0x01 );
						
						if(iCurrentRangeA[j] == 0)
							propx[TX_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
						else if(iCurrentRangeA[j] == 1)
							propx[TX_RANGE]->change_property_enum(iPinPairs[j], "32 mA"   );
						else
							propx[TX_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					}
				}
				propx[TX_RANGE]->set_editable(!bForceVoltage);
				
				int iSite = GetSite(pins, iPinPairs[j]);
				
				SetClamps(iPinPairs[j], iPinPairs, iSite, HSIO_TX_P, bForceVoltage);
				SetClamps(iPinPairs[j], iPinPairs, iSite, HSIO_TX_N, bForceVoltage);
																		
				propx[TX_RANGE]->set_editable(!bForceVoltage);
			}
			
			bRangeChanged = false;
			if(bNewValue[TX_RANGE])
			{
				if(!bForceVoltage)
				{
					if(iCurrentRangeA[j] != iValue[TX_RANGE])
					{
						iCurrentRangeA[j] = iValue[TX_RANGE];
						bRangeChanged = true;
					}
				}
			}
			
			if(bNewValue[TX_MEASURE_MODE])
			{
				switch (iValue[TX_MEASURE_MODE]) 
				{
					case 0:		propx[TX_MEASURE_MODE]->change_property_enum(iPinPairs[j], "VOLTAGE"   );  break;
					case 1:		propx[TX_MEASURE_MODE]->change_property_enum(iPinPairs[j], "CURRENT"   );  break;
					default:	propx[TX_MEASURE_MODE]->change_property_enum(iPinPairs[j], "VOLTAGE"          );  break;
				}
				
				//bMeasureMode_Voltage = iValue[TX_MEASURE_MODE] == 1 ? false : true;

				if (propx[TX_MEASURE_RANGE]) 
				{
					if(bMeasureMode_Voltage)
					{
						propx[TX_MEASURE_RANGE]->enum_zap();
						propx[TX_MEASURE_RANGE]->change_enum_int ( 0, "-1.5 V - 6.5 V",	0x00 );
						propx[TX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "-1.5 V - 6.5 V"   );
					}
					else
					{
						propx[TX_MEASURE_RANGE]->enum_zap();
						propx[TX_MEASURE_RANGE]->change_enum_int ( 0, "8 mA",	0x00 ); 
						propx[TX_MEASURE_RANGE]->change_enum_int ( 1, "32 mA",	0x01 ); 
						
						if(iCurrentMeasRangeA[j] == 0)
							propx[TX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
						else if(iCurrentMeasRangeA[j] == 1)
							propx[TX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "32 mA"   );
						else
							propx[TX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					}
				}
				propx[TX_MEASURE_RANGE]->set_editable(!bMeasureMode_Voltage);
			}
			
			bMeasRangeChanged = false;
			if(bNewValue[TX_MEASURE_RANGE])
			{
				if(!bMeasureMode_Voltage)
				{
					if(iCurrentMeasRangeA[j] != iValue[TX_MEASURE_RANGE])
					{
						iCurrentMeasRangeA[j] = iValue[TX_MEASURE_RANGE];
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
						propx[TX_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					if(!bMeasureMode_Voltage)
						propx[TX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					
					fCurrentRange = 0.008;
				}
				else if(iCurrentRange == 1)
				{
					if(!bForceVoltage)
						propx[TX_RANGE]->change_property_enum(iPinPairs[j], "32 mA"   );
					if(!bMeasureMode_Voltage)
						propx[TX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "32 mA"   );
					
					fCurrentRange = 0.032;
				}
				else
				{
					if(!bForceVoltage)
						propx[TX_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					if(!bMeasureMode_Voltage)
						propx[TX_MEASURE_RANGE]->change_property_enum(iPinPairs[j], "8 mA"   );
					
					iCurrentRange = 0;
					fCurrentRange = 0.008;
				}
				
				iCurrentRangeA[j] = iCurrentRange;
				iCurrentMeasRangeA[j] = iCurrentRange;
				bRangeChanged = false;
				bMeasRangeChanged = false;
				
				i_range_A[HSIO_TX_P] = fCurrentRange;
				i_range_A[HSIO_TX_N] = fCurrentRange;
				i_range_V[HSIO_TX_P] = fCurrentRange;
				i_range_V[HSIO_TX_N] = fCurrentRange;
			}
				
			if(bNewValue[TX_EMPHASIS])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_EMPHASIS), fValue[TX_EMPHASIS], U_NULL);
			}
			if(bNewValue[TX_VOB])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_VOB), fValue[TX_VOB], U_V);
			}
			if(bNewValue[TX_VIH])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_VIH), fValue[TX_VIH], U_V);
			}
			if(bNewValue[TX_VIL])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_VIL), fValue[TX_VIL], U_V);
			}
			if(bNewValue[TX_VCOM])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_VCOM), fValue[TX_VCOM], U_V);
			}
			if(bNewValue[TX_DELAY])
			{
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_DELAY), fValue[TX_DELAY], U_s);
				delayTX = fValue[TX_DELAY];
			}
			if(bNewValue[TX_AVERAGE])
			{
				SetProperty_Interger(iPinPairs[j], GetPropertyName(TX_AVERAGE), iValue[TX_AVERAGE]);
				averageTX = iValue[TX_AVERAGE];
			}
		}
	}			
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_PROP_CHECK)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif

    return 0;
}

void XHsioTxInstrument::applyClamps(int hsioType, EV_Pgid& pgid, int iSite, int ForceChange, int* iValue, double* fValue)
{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_APPLY_PROP)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, " XHsioTxInstrument::applyClamps <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n");
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
	int idxClampH = TX_PPMU_CLAMP_H_P;
	int idxClampL = TX_PPMU_CLAMP_L_P;
	int idxValue = TX_PPMU_FORCE_P;
	int idxForceRange = TX_RANGE;
	ev_RTLS_on_off state = OO_NC;
	
	if( (hsioType == HSIO_TX_P) || (hsioType == HSIO_TX_N) )
		state = (iValue[TX_PPMU] == 1) ? APPLY : (iValue[TX_PPMU] == 2) ? REMOVE : OO_NC;
	
	if(hsioType == HSIO_TX_P)
	{
		idxClampH = TX_PPMU_CLAMP_H_P;
		idxClampL = TX_PPMU_CLAMP_L_P;
		idxValue = TX_PPMU_FORCE_P;
		
		if( (iValue[TX_PPMU] == PPMU_CONNECT) || (iValue[TX_PPMU] == PPMU_CONNECT_P) || (iValue[TX_PPMU] == PPMU_DISCONNECT_N) )
			state = APPLY;
		else
			state = REMOVE;
	}
	else if(hsioType == HSIO_TX_N)
	{
		idxClampH = TX_PPMU_CLAMP_H_N;
		idxClampL = TX_PPMU_CLAMP_L_N;
		idxValue = TX_PPMU_FORCE_N;
		
		if( (iValue[TX_PPMU] == PPMU_CONNECT) || (iValue[TX_PPMU] == PPMU_CONNECT_N) || (iValue[TX_PPMU] == PPMU_DISCONNECT_P) )
			state = APPLY;
		else
			state = REMOVE;
	}
	else
		return; //ERROR  -   SHOULD NOT GET HERE
	
	if(ForceChange == 2) //FV -> FI
	{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_APPLY_PROP)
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
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_APPLY_PROP)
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
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_APPLY_PROP)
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
		if(iValue[TX_RANGE] == 0)
			i_range_A[hsioType] = 0.008;
		else if(iValue[TX_RANGE] == 1)
			i_range_A[hsioType] = 0.032;

#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_APPLY_PROP)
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
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_APPLY_PROP)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
}
		
// Properties have been updated with new data, do required actions
int XHsioTxInstrument::ApplyProperties(const EVD_GDTPinIdArray &pins) 
{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_APPLY_PROP)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " XHsioTxInstrument::ApplyProperties ??????????????????????\n");
fprintf(out, "pins number = %d \n", pins.get_num());
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif

	TiePins(pins);
	
	EVD_GDTProperty* propx[TX_LAST];			// declare a property object
	bool bNewValue[TX_LAST];
	int iValue[TX_LAST];
	double fValue[TX_LAST];
	
	EVD_GDTProperty* propxxx;			// declare a property object

	int i_pinTxP;
	int i_pinTxN;
	
	bool b_TX;
	bool b_RX;
	
	int i;

    for(i = 0 ; i < TX_LAST ; i++)
	{
		bNewValue[i]=false;
		propx[i]=GetProperty(i);
	}
	
	int size = mapPinPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		i_pinTxP = mapPinPair[i++];
		i_pinTxN = mapPinPair[i];

		//propx = GetProperty(TX_DRIVER);	// find property by name
        //if ( !HasNewValues(propx, i_pinTxP) && !HasNewValues(propx, i_pinTxN) && !HasNewValues(propx, i_pinRxP) && !HasNewValues(propx, i_pinRxN))
		//	continue;
		
		b_TX = ( (i_pinTxP != -1) || (i_pinTxN != -1) ) ? true : false;
		
		EV_Pgid pinId_Tx  = getPgid(pins, (i_pinTxP != -1) ? i_pinTxP : (i_pinTxN != -1) ? i_pinTxN : 0);
		EV_Pgid pinId_TxP = getPgid(pins, (i_pinTxP != -1) ? i_pinTxP : 0);
		EV_Pgid pinId_TxN = getPgid(pins, (i_pinTxN != -1) ? i_pinTxN : 0);

		int iPinPairs[2];

		iPinPairs[HSIO_TX_P] = i_pinTxP;
		iPinPairs[HSIO_TX_N] = i_pinTxN;
		int j;
		
		if(b_TX)
		{
			bNewValue[TX_DRIVER]=			Modified(TX_DRIVER, PR_ENUM, 			iPinPairs, iValue[TX_DRIVER], fValue[TX_DRIVER], U_NULL, true);
			bNewValue[TX_COMMONMODE]=		Modified(TX_COMMONMODE, PR_ENUM, 		iPinPairs, iValue[TX_COMMONMODE], fValue[TX_COMMONMODE], U_NULL, true);
			bNewValue[TX_PPMU]=				Modified(TX_PPMU, PR_ENUM, 				iPinPairs, iValue[TX_PPMU], fValue[TX_PPMU], U_NULL, true);
			bNewValue[TX_FORCE]=			Modified(TX_FORCE, PR_ENUM, 			iPinPairs, iValue[TX_FORCE], fValue[TX_FORCE], U_NULL, true);
			bNewValue[TX_RANGE]=			Modified(TX_RANGE, PR_ENUM,				iPinPairs, iValue[TX_RANGE], fValue[TX_RANGE], U_NULL, true);
			bNewValue[TX_MEASURE_MODE]=		Modified(TX_MEASURE_MODE, PR_ENUM, 		iPinPairs, iValue[TX_MEASURE_MODE], fValue[TX_MEASURE_MODE], U_NULL, true);
			bNewValue[TX_MEASURE_RANGE]=	Modified(TX_MEASURE_RANGE, PR_ENUM,		iPinPairs, iValue[TX_MEASURE_RANGE], fValue[TX_MEASURE_RANGE], U_NULL, true);
			bNewValue[TX_EMPHASIS]=			Modified(TX_EMPHASIS, PR_DOUBLE, 		iPinPairs, iValue[TX_EMPHASIS], fValue[TX_EMPHASIS], U_NULL, true);
			bNewValue[TX_VOB]=				Modified(TX_VOB, PR_DOUBLE, 			iPinPairs, iValue[TX_VOB], fValue[TX_VOB], U_V, true);
			bNewValue[TX_VIH]=				Modified(TX_VIH, PR_DOUBLE, 			iPinPairs, iValue[TX_VIH], fValue[TX_VIH], U_V, true);
			bNewValue[TX_VIL]=				Modified(TX_VIL, PR_DOUBLE, 			iPinPairs, iValue[TX_VIL], fValue[TX_VIL], U_V, true);
			bNewValue[TX_VCOM]=				Modified(TX_VCOM, PR_DOUBLE, 			iPinPairs, iValue[TX_VCOM], fValue[TX_VCOM], U_V, true);
			bNewValue[TX_PPMU_CLAMP_H_P]=	Modified(TX_PPMU_CLAMP_H_P, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_CLAMP_H_P], fValue[TX_PPMU_CLAMP_H_P], U_V, true);
			bNewValue[TX_PPMU_FORCE_P]=		Modified(TX_PPMU_FORCE_P, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_FORCE_P], fValue[TX_PPMU_FORCE_P], U_V, true);
			bNewValue[TX_PPMU_CLAMP_L_P]=	Modified(TX_PPMU_CLAMP_L_P, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_CLAMP_L_P], fValue[TX_PPMU_CLAMP_L_P], U_V, true);
			bNewValue[TX_PPMU_CLAMP_H_N]=	Modified(TX_PPMU_CLAMP_H_N, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_CLAMP_H_N], fValue[TX_PPMU_CLAMP_H_N], U_V, true);
			bNewValue[TX_PPMU_FORCE_N]=		Modified(TX_PPMU_FORCE_N, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_FORCE_N], fValue[TX_PPMU_FORCE_N], U_V, true);
			bNewValue[TX_PPMU_CLAMP_L_N]=	Modified(TX_PPMU_CLAMP_L_N, PR_DOUBLE, 	iPinPairs, iValue[TX_PPMU_CLAMP_L_N], fValue[TX_PPMU_CLAMP_L_N], U_V, true);
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_APPLY_PROP)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, " TX_DRIVER =           %d\n", iValue[TX_DRIVER]);
fprintf(out, " TX_COMMONMODE =       %d\n", iValue[TX_COMMONMODE]);
fprintf(out, " TX_PPMU =             %d\n", iValue[TX_PPMU]);
fprintf(out, " TX_FORCE =            %d\n", iValue[TX_FORCE]);
fprintf(out, " TX_RANGE =            %d\n", iValue[TX_RANGE]);
fprintf(out, " TX_MEASURE_MODE =     %d\n", iValue[TX_MEASURE_MODE]);
fprintf(out, " TX_MEASURE_RANGE =    %d\n", iValue[TX_MEASURE_RANGE]);
fprintf(out, " TX_EMPHASIS =         %f\n", fValue[TX_EMPHASIS]);
fprintf(out, " TX_VOB =              %f\n", fValue[TX_VOB]);
fprintf(out, " TX_VIH =              %f\n", fValue[TX_VIH]);
fprintf(out, " TX_VIL =              %f\n", fValue[TX_VIL]);
fprintf(out, " TX_VCOM =             %f\n", fValue[TX_VCOM]);
fprintf(out, " TX_PPMU_CLAMP_H_P =   %f\n", fValue[TX_PPMU_CLAMP_H_P]);
fprintf(out, " TX_PPMU_FORCE_P =     %f\n", fValue[TX_PPMU_FORCE_P]);
fprintf(out, " TX_PPMU_CLAMP_L_P =   %f\n", fValue[TX_PPMU_CLAMP_L_P]);
fprintf(out, " TX_PPMU_CLAMP_H_N =   %f\n", fValue[TX_PPMU_CLAMP_H_N]);
fprintf(out, " TX_PPMU_FORCE_N =     %f\n", fValue[TX_PPMU_FORCE_N]);
fprintf(out, " TX_PPMU_CLAMP_L_N =   %f\n", fValue[TX_PPMU_CLAMP_L_N]);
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
		int txForceChange = 0;
		ev_RTLS_serdes_ppmu_mode ppmuNewModeTX;
		
		ppmuNewModeTX = GetPPMUMode(iValue[TX_FORCE], iValue[TX_MEASURE_MODE]);
		
		txForceChange = GetPPMUForceChange(ppmu_mode[HSIO_TX_PN], ppmuNewModeTX);

#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_APPLY_PROP)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, " current ppmu_mode[HSIO_TX_PN] = %d    new ppmuNewModeTX = %d   txForceChange = %d\n", ppmu_mode[HSIO_TX_PN], ppmuNewModeTX, txForceChange);
switch(txForceChange & 3)
{
	case 0:
		fprintf(out, " txForceChange = FI -> FI\n"); break;
	case 1:
		fprintf(out, " txForceChange = FI -> FV\n"); break;
	case 2:
		fprintf(out, " txForceChange = FV -> FI\n"); break;
	case 3:
		fprintf(out, " txForceChange = FV -> FV\n"); break;
	default:
		fprintf(out, " txForceChange = ?????????\n"); break;
}
fprintf(out, "\n");
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
//---------------------------------------------------------------	
		DoMeasue(pins, false);
		if(b_TX)
		{
			//serdes_pin_mode(pinId_Tx, (ev_RTLS_serdes_drv_mode)iValue[TX_DRIVER], compare_mode[HSIO_TX_PN], (ev_RTLS_serdes_load_mode)load_mode[1], (ev_RTLS_serdes_vcom_mode)iValue[TX_COMMONMODE]);
			//serdes_levels(pinId_Tx, fValue[TX_VIL], fValue[TX_VIH], fValue[TX_VOB], fValue[TX_VCOM], fValue[TX_EMPHASIS], 
			//						vod, vref, equalization);
									
									
					
			if(i_pinTxP != -1)
			{
				int iSiteP = GetSite(pins, i_pinTxP);
				
				//serdes_pin_mode(pinId_TxP, (ev_RTLS_serdes_drv_mode)iValue[TX_DRIVER], compare_mode[HSIO_TX_PN], (ev_RTLS_serdes_load_mode)load_mode[iSiteP], (ev_RTLS_serdes_vcom_mode)iValue[TX_COMMONMODE], EV_SERDES_JITTER_PATTERN);
				//serdes_levels(pinId_TxP, fValue[TX_VIL], fValue[TX_VIH], fValue[TX_VOB], fValue[TX_VCOM], fValue[TX_EMPHASIS], 
				//										vod, vref, equalization);
				applyClamps(HSIO_TX_P, pinId_TxP, iSiteP, txForceChange, iValue, fValue);
			}
			if(i_pinTxN != -1)
			{
				int iSiteN = GetSite(pins, i_pinTxN);
				
				//serdes_pin_mode(pinId_TxN, (ev_RTLS_serdes_drv_mode)iValue[TX_DRIVER], compare_mode[HSIO_TX_PN], (ev_RTLS_serdes_load_mode)load_mode[iSiteN], (ev_RTLS_serdes_vcom_mode)iValue[TX_COMMONMODE], EV_SERDES_JITTER_PATTERN);
				//serdes_levels(pinId_TxN, fValue[TX_VIL], fValue[TX_VIH], fValue[TX_VOB], fValue[TX_VCOM], fValue[TX_EMPHASIS], 
				//							  vod, vref, equalization);
				applyClamps(HSIO_TX_N, pinId_TxN, iSiteN, txForceChange, iValue, fValue);
			}


			for(j = 0 ; j < 2 ; j++) //TxP,TxN,RxP,RxN
			{
				if(iPinPairs[j] < 0)
					continue;
					
				if(i_pinTxP != -1)
				{
				}
				if(i_pinTxN != -1)
				{
				}
			}
		}

	}
    return 0;
}

bool XHsioTxInstrument::HasNewValues(EVD_GDTProperty* propx, int pinIndex)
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
void XHsioTxInstrument::TiePins(const EVD_GDTPinIdArray &pins)
{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_TIE_PINS)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " XHsioTxInstrument::TiePins ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif

	std::map<int, int> mapPinSkip;
	
	const EVD_GDTPinId* pinx;

	bool bRX;
	bool bN;
	int inst;
	int inst1;
	
	int i_pinTxP;
	int i_pinTxN;
	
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
		i_pinTxP = -1;
		i_pinTxN = -1;
		
		pinx = pins.get_pin(pinIndex);
		
		hsio_chan = pinx->get_resource() - HSIOTX1P;
		bRX = hsio_chan & 2; //bRX=true if RX, bRX=false if TX
		bN = hsio_chan & 1; //bN=true if N, bN=false if P
		inst = (hsio_chan >> 2)+1; // hsio instance. For example if HSIORX7N then inst = 7
		
		if(bN)
			i_pinTxN = pinIndex;
		else
			i_pinTxP = pinIndex;
		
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
				if(bN)
					i_pinTxN = pinIndex1;
				else
					i_pinTxP = pinIndex1;
			}
		}
		mapPinPair[iInstances++]=i_pinTxP;
		mapPinPair[iInstances++]=i_pinTxN;
		iInstances-=2;
		
        //const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        //EV_Pgid pinId = pinx->get_pgid();
		//int pidx = pinId;
        //EV_Pgid pinId_1 = EV_Pgid(pidx);
		
		int pidx;
		pidx = -1; if(i_pinTxP != -1) 	pidx = getPgid(pins, i_pinTxP);
		mapPinIdPair[iInstances++]=pidx;
		pidx = -1; if(i_pinTxN != -1) 	pidx = getPgid(pins, i_pinTxN);
		mapPinIdPair[iInstances++]=pidx;
		
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_TIE_PINS)
		fprintf(out, "inst = %d\n", inst);
#endif
	}
	
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_TIE_PINS)
	int i;
	int size = mapPinPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		i_pinTxP = mapPinPair[i++];
		i_pinTxN = mapPinPair[i];
		
		fprintf(out, " TxP = %d    TxN = %d\n", i_pinTxP, i_pinTxN);
	}
	size = mapPinIdPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		i_pinTxP = mapPinIdPair[i++];
		i_pinTxN = mapPinIdPair[i];
		
		fprintf(out, " TxP(id) = %d    TxN(id) = %d\n", i_pinTxP, i_pinTxN);
	}
fclose(out);
#endif
		
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		
}

EV_Pgid XHsioTxInstrument::getPgid(const EVD_GDTPinIdArray &pins, int pinIndex)  
{
	const EVD_GDTPinId* pinx = NULL;
	pinx = pins.get_pin(pinIndex);
	EV_Pgid pinId = pinx->get_pgid();
	return pinId;
}

void XHsioTxInstrument::SetClamps(int pinIndex, int* iPinPairs, int iSite, int hsioType, bool bForceVoltage)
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
	
	if((iPinPairs[HSIO_TX_P]!=-1) && (hsioType == HSIO_TX_P))
	{
		SetProperty_Float(pinIndex, GetPropertyName(TX_PPMU_CLAMP_H_P),	clamp_hi,	clampUnit);
		SetProperty_Float(pinIndex, GetPropertyName(TX_PPMU_CLAMP_L_P),	clamp_lo,	clampUnit);
		SetProperty_Float(pinIndex, GetPropertyName(TX_PPMU_FORCE_P),	value,	forceUnit);
		
		GetProperty(TX_PPMU_CLAMP_H_P)->set_editable(!bForceVoltage);
		GetProperty(TX_PPMU_CLAMP_L_P)->set_editable(!bForceVoltage);
	}
	else if((iPinPairs[HSIO_TX_N]!=-1) && (hsioType == HSIO_TX_N))
	{
		SetProperty_Float(pinIndex, GetPropertyName(TX_PPMU_CLAMP_H_N),	clamp_hi,	clampUnit);
		SetProperty_Float(pinIndex, GetPropertyName(TX_PPMU_CLAMP_L_N),	clamp_lo, 	clampUnit);
		SetProperty_Float(pinIndex, GetPropertyName(TX_PPMU_FORCE_N),	value,	forceUnit);
		
		GetProperty(TX_PPMU_CLAMP_H_N)->set_editable(!bForceVoltage);
		GetProperty(TX_PPMU_CLAMP_L_N)->set_editable(!bForceVoltage);
	}
}

// method to capture the current state of the instrument
int XHsioTxInstrument::GetProperties(const EVD_GDTPinIdArray &pins)  
{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_GET_PROP)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " XHsioTxInstrument::GetProperties ??????????????????????\n");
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
						
	int i_pinTxP;
	int i_pinTxN;
	
	int iSiteP=0;
	int iSiteN=0;
	
	bool b_TX;
	
	bool bSeqState;
	char seq_name[256];
	ev_multi_int seq_state;
	int iSite=0;
	
	int i;
	int size = mapPinPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		i_pinTxP = mapPinPair[i++];
		i_pinTxN = mapPinPair[i];
		
		b_TX = ( (i_pinTxP != -1) || (i_pinTxN != -1) ) ? true : false;
		
		EV_Pgid pinId_Tx  = getPgid(pins, (i_pinTxP != -1) ? i_pinTxP : (i_pinTxN != -1) ? i_pinTxN : 0);
		EV_Pgid pinId_TxP = getPgid(pins, (i_pinTxP != -1) ? i_pinTxP : 0);
		EV_Pgid pinId_TxN = getPgid(pins, (i_pinTxN != -1) ? i_pinTxN : 0);

		int iPinPairs[2];

		iPinPairs[0] = i_pinTxP;
		iPinPairs[1] = i_pinTxN;
		int j;
		
		if(b_TX)
		{
		//Get values for TX common properties 
			get_serdes_ppmu_status (pinId_Tx, ppmu_mode[HSIO_TX_PN], measure_rng[HSIO_TX_PN]);
			ev_RTLS_serdes_jitter_mode dummy_jitter;			
			get_serdes_pin_mode(pinId_Tx,driver_mode[HSIO_TX_PN], compare_mode[HSIO_TX_PN], load_mode[HSIO_TX_PN], vcom_mode[HSIO_TX_PN], dummy_jitter);
			get_serdes_levels(pinId_Tx, vil, vih, vob, vcom[HSIO_TX_PN], emphasis, vod, vref, equalization);
//			bool ev_get_serdes_sequence_state(const EV_Pgid &pgid, char *seq_name, ev_multi_int &state)
			bSeqState = ev_get_serdes_sequence_state(pinId_Tx, seq_name, seq_state);
			
		//Get values for TX-P properties
			if(i_pinTxP != -1)
			{
				iSiteP = GetSite(pins, i_pinTxP);
				get_serdes_voltage_ppmu(pinId_TxP, value_V[HSIO_TX_P], v_range_V[HSIO_TX_P], i_range_V[HSIO_TX_P], a_clamp_lo_V[HSIO_TX_P], a_clamp_hi_V[HSIO_TX_P], state_V[HSIO_TX_P], delay_V[HSIO_TX_P]);
				get_serdes_current_ppmu(pinId_TxP, value_A[HSIO_TX_P], i_range_A[HSIO_TX_P], v_range_A[HSIO_TX_P], v_clamp_lo_A[HSIO_TX_P], v_clamp_hi_A[HSIO_TX_P], state_A[HSIO_TX_P], delay_A[HSIO_TX_P]);
				serdes_get_connect(pinId_TxP, relay_cntl[HSIO_TX_P], delay_connect[HSIO_TX_P]);
				get_serdes_connect_state(pinId_TxP, safe_state[HSIO_TX_P], ppmu_active[HSIO_TX_P], vcom_active[HSIO_TX_P], rly_couple[HSIO_TX_P]);
			}
			
		//Get values for TX-N properties
			if(i_pinTxN != -1)
			{
				iSiteN = GetSite(pins, i_pinTxP);
				get_serdes_voltage_ppmu(pinId_TxN, value_V[HSIO_TX_N], v_range_V[HSIO_TX_N], i_range_V[HSIO_TX_N], a_clamp_lo_V[HSIO_TX_N], a_clamp_hi_V[HSIO_TX_N], state_V[HSIO_TX_N], delay_V[HSIO_TX_N]);
				get_serdes_current_ppmu(pinId_TxN, value_A[HSIO_TX_N], i_range_A[HSIO_TX_N], v_range_A[HSIO_TX_N], v_clamp_lo_A[HSIO_TX_N], v_clamp_hi_A[HSIO_TX_N], state_A[HSIO_TX_N], delay_A[HSIO_TX_N]);
				serdes_get_connect(pinId_TxN, relay_cntl[HSIO_TX_N], delay_connect[HSIO_TX_N]);
				get_serdes_connect_state(pinId_TxN, safe_state[HSIO_TX_N], ppmu_active[HSIO_TX_N], vcom_active[HSIO_TX_N], rly_couple[HSIO_TX_N]);
			}
							
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_GET_PROP)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
//FILE* out=fopen("/u/amovsisy/dbg", "a");
string str;
fprintf(out, "################### TX #############################\n");
#if defined(HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_LEVELS)
	fprintf(out, "get_serdes_levels ----------------------------------\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_Tx.GetName());
	fprintf(out, " vil =           %f\n", vil);
	fprintf(out, " vih =           %f\n", vih);
	fprintf(out, " vob =           %f\n", vob);
	fprintf(out, " vcom tx =       %f\n", vcom[HSIO_TX_PN]);
	fprintf(out, " emphasis =      %f\n", emphasis);
	fprintf(out, " vod =           %f\n", vod);
	fprintf(out, " vref =          %f\n", vref);
	fprintf(out, " equalization =  %f\n", equalization);
	fprintf(out, "\n");
#endif
#if defined(HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_PIN_MODE)
	fprintf(out, "get_serdes_pin_mode ----------------------------------\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_Tx.GetName());
	fprintf(out, " driver_mode[HSIO_TX_PN] 	= %d\n", driver_mode[HSIO_TX_PN]);
	fprintf(out, " compare_mode[HSIO_TX_PN]	= %d\n", compare_mode[HSIO_TX_PN]);
	fprintf(out, " load_mode[HSIO_TX_PN]		= %d\n", load_mode[HSIO_TX_PN]);
	fprintf(out, " vcom_mode[HSIO_TX_PN]		= %d\n", vcom_mode[HSIO_TX_PN]);
	fprintf(out, "\n");
#endif
#if defined(HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_VOLTAGE_PPMU)
	fprintf(out, "get_serdes_voltage_ppmu ----------------------------------\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s    site = %d\n", pinId_TxP.GetName(), iSiteP);
	fprintf(out, " value_V[HSIO_TX_P][site] = %f\n", value_V[HSIO_TX_P][iSiteP]);
	fprintf(out, " v_range_V[HSIO_TX_P]     = %f\n", v_range_V[HSIO_TX_P]);
	fprintf(out, " i_range_V[HSIO_TX_P]     = %f\n", i_range_V[HSIO_TX_P]);
	fprintf(out, " a_clamp_lo_V[HSIO_TX_P]  = %f\n", a_clamp_lo_V[HSIO_TX_P]);
	fprintf(out, " a_clamp_hi_V[HSIO_TX_P]  = %f\n", a_clamp_hi_V[HSIO_TX_P]);
	fprintf(out, " state_V[HSIO_TX_P]       = %d\n", state_V[HSIO_TX_P]);
	fprintf(out, " delay_V[HSIO_TX_P]       = %f\n", delay_V[HSIO_TX_P]);
	fprintf(out, "\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s    site = %d\n", pinId_TxN.GetName(), iSiteN);
	fprintf(out, " value_V[HSIO_TX_N][site] = %f\n", value_V[HSIO_TX_N][iSiteN]);
	fprintf(out, " v_range_V[HSIO_TX_N]     = %f\n", v_range_V[HSIO_TX_N]);
	fprintf(out, " i_range_V[HSIO_TX_N]     = %f\n", i_range_V[HSIO_TX_N]);
	fprintf(out, " a_clamp_lo_V[HSIO_TX_N]  = %f\n", a_clamp_lo_V[HSIO_TX_N]);
	fprintf(out, " a_clamp_hi_V[HSIO_TX_N]  = %f\n", a_clamp_hi_V[HSIO_TX_N]);
	fprintf(out, " state_V[HSIO_TX_N]       = %d\n", state_V[HSIO_TX_N]);
	fprintf(out, " delay_V[HSIO_TX_N]       = %f\n", delay_V[HSIO_TX_N]);
	fprintf(out, "\n");
#endif
#if defined(HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_CURRENT_PPMU)
	fprintf(out, "get_serdes_current_ppmu ----------------------------------\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s    site = %d\n", pinId_TxP.GetName(), iSiteP);
	fprintf(out, " value_A[HSIO_TX_P][site] = %f\n", value_A[HSIO_TX_P][iSiteP]);
	fprintf(out, " v_range_A[HSIO_TX_P]     = %f\n", v_range_A[HSIO_TX_P]);
	fprintf(out, " i_range_A[HSIO_TX_P]     = %f\n", i_range_A[HSIO_TX_P]);
	fprintf(out, " v_clamp_lo_A[HSIO_TX_P]  = %f\n", v_clamp_lo_A[HSIO_TX_P]);
	fprintf(out, " v_clamp_hi_A[HSIO_TX_P]  = %f\n", v_clamp_hi_A[HSIO_TX_P]);
	fprintf(out, " state_A[HSIO_TX_P]       = %d\n", state_A[HSIO_TX_P]);
	fprintf(out, " delay_A[HSIO_TX_P]       = %f\n", delay_A[HSIO_TX_P]);
	fprintf(out, "\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s    site = %d\n", pinId_TxN.GetName(), iSiteN);
	fprintf(out, " value_A[HSIO_TX_N][site] = %f\n", value_A[HSIO_TX_N][iSiteN]);
	fprintf(out, " v_range_A[HSIO_TX_N]     = %f\n", v_range_A[HSIO_TX_N]);
	fprintf(out, " i_range_A[HSIO_TX_N]     = %f\n", i_range_A[HSIO_TX_N]);
	fprintf(out, " v_clamp_lo_A[HSIO_TX_N]  = %f\n", v_clamp_lo_A[HSIO_TX_N]);
	fprintf(out, " v_clamp_hi_A[HSIO_TX_N]  = %f\n", v_clamp_hi_A[HSIO_TX_N]);
	fprintf(out, " state_A[HSIO_TX_N]       = %d\n", state_A[HSIO_TX_N]);
	fprintf(out, " delay_A[HSIO_TX_N]       = %f\n", delay_A[HSIO_TX_N]);
	fprintf(out, "\n");
#endif
#if defined(HSIO_TX_GDT_DEBUG_GET_PROP____SERDES_GET_CONNECT)
	fprintf(out, "serdes_get_connect ----------------------------------\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_TxP.GetName());
	fprintf(out, " relay_cntl[HSIO_TX_P]    = %d\n", relay_cntl[HSIO_TX_P]);
	fprintf(out, " delay_connect[HSIO_TX_P] = %f\n", delay_connect[HSIO_TX_P]);
	fprintf(out, "\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_TxN.GetName());
	fprintf(out, " relay_cntl[HSIO_TX_N]    = %d\n", relay_cntl[HSIO_TX_N]);
	fprintf(out, " delay_connect[HSIO_TX_N] = %f\n", delay_connect[HSIO_TX_N]);
	fprintf(out, "\n");
#endif
#if defined(HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_PPMU_STATUS)
	fprintf(out, "get_serdes_ppmu_status ----------------------------------\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_Tx.GetName());
	//------------------------------------------
	//enum ev_RTLS_serdes_ppmu_mode 
	//    EV_SERDES_FVMV      = 0x00,                 /* force v measure i    */
	//    EV_SERDES_FVMI      = 0x01,                 /* force v measure v    */
	//    EV_SERDES_FIMV      = 0x02,                 /* force i measure v    */
	//    EV_SERDES_FIMI      = 0x03,                 /* force i measure v    */
	//    EV_SERDES_FNMV      = 0x04,                 /* force nothing measure v */
	//    EV_SERDES_NO_PPMU_MODE = TR_NO_INT          /* NOP the parameter      */
		
	switch (ppmu_mode[HSIO_TX_PN]) 
	{
		case EV_SERDES_FVMV:	str="EV_SERDES_FVMV";	break;		
		case EV_SERDES_FIMV:	str="EV_SERDES_FIMV";	break;		
		case EV_SERDES_FNMV:	str="EV_SERDES_FNMV";	break;
		case EV_SERDES_FVMI:	str="EV_SERDES_FVMI";	break;		
		case EV_SERDES_FIMI:	str="EV_SERDES_FIMI";	break;
		default:				str="????";	break;
	}
	fprintf(out, " ppmu_mode[HSIO_TX_PN]     = %s\n", str.c_str());			
	//------------------------------------------
	fprintf(out, " measure_rng[HSIO_TX_PN]   = %f\n", measure_rng[HSIO_TX_PN]);			
	fprintf(out, "\n");
#endif
#if defined(HSIO_TX_GDT_DEBUG_GET_PROP____GET_SERDES_CONNECT_STATE)
	fprintf(out, "get_serdes_connect_state ----------------------------------\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_TxP.GetName());
	fprintf(out, " safe_state[HSIO_TX_P]    = %d\n", safe_state[HSIO_TX_P]);
	fprintf(out, " ppmu_active[HSIO_TX_P]   = %d\n", ppmu_active[HSIO_TX_P]);
	fprintf(out, " vcom_active[HSIO_TX_P]   = %d\n", vcom_active[HSIO_TX_P]);
	//------------------------------------------
	//enum ev_RTLS_serdes_couple
	//    EV_SERDES_DC_COUPLE,                        /* DC Couple */
	//    EV_SERDES_AC_COUPLE,                        /* AC Couple */
	//    EV_SERDES_INVALID_COUPLE = TR_NO_INT        /* NOP the parameter */
	switch(rly_couple[HSIO_TX_P])
	{
		case EV_SERDES_DC_COUPLE:	str="EV_SERDES_DC_COUPLE";	break;
		case EV_SERDES_AC_COUPLE:	str="EV_SERDES_AC_COUPLE";	break;
		default:					str="????";	break;
	}
	fprintf(out, " rly_couple[HSIO_TX_P])   = %s\n", str.c_str());
	//------------------------------------------
	fprintf(out, "\n");
	fprintf(out, "----------------------------------------------------------  PIN = %s\n", pinId_TxN.GetName());
	fprintf(out, " safe_state[HSIO_TX_N]    = %d\n", safe_state[HSIO_TX_N]);
	fprintf(out, " ppmu_active[HSIO_TX_N]   = %d\n", ppmu_active[HSIO_TX_N]);
	fprintf(out, " vcom_active[HSIO_TX_N]   = %d\n", vcom_active[HSIO_TX_N]);
	//------------------------------------------
	//enum ev_RTLS_serdes_couple
	//    EV_SERDES_DC_COUPLE,                        /* DC Couple */
	//    EV_SERDES_AC_COUPLE,                        /* AC Couple */
	//    EV_SERDES_INVALID_COUPLE = TR_NO_INT        /* NOP the parameter */
	switch(rly_couple[HSIO_TX_N])
	{
		case EV_SERDES_DC_COUPLE:	str="EV_SERDES_DC_COUPLE";	break;
		case EV_SERDES_AC_COUPLE:	str="EV_SERDES_AC_COUPLE";	break;
		default:					str="????";	break;
	}
	fprintf(out, " rly_couple[HSIO_TX_N])   = %s\n", str.c_str());
	//------------------------------------------
	//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
#endif
#endif

									
			//Update properties	- TX		
			for(j = 0 ; j < 2 ; j++) //TxP,TxN,RxP,RxN
			{
				if(iPinPairs[j] < 0)
					continue;
					
		//Update values for TX common properties 
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_VIL), 			vil, 			U_V);
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_VIH), 			vih, 			U_V);
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_VOB), 			vob, 			U_V);
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_VCOM), 			vcom[HSIO_TX_PN],U_V);
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_EMPHASIS), 		emphasis, 		U_NULL);
				SetProperty_Float(iPinPairs[j], GetPropertyName(TX_DELAY),			delayTX,			U_s);
				SetProperty_Interger(iPinPairs[j], GetPropertyName(TX_AVERAGE),		averageTX);

				propx = GetProperty(TX_DRIVER);	// find property by name
				switch (driver_mode[HSIO_TX_PN]) 
				{
					case EV_SERDES_DM_PATTERN:		propx->change_property_enum(iPinPairs[j], "PATTERN"   );  break;
					case EV_SERDES_DM_LOW:			propx->change_property_enum(iPinPairs[j], "LOW"   );  break;
					case EV_SERDES_DM_HIGH:			propx->change_property_enum(iPinPairs[j], "HIGH"   );  break;
					default:						propx->change_property_enum(iPinPairs[j], "PATTERN"          );  break;
				}
				
				propx = GetProperty(TX_COMMONMODE);	// find property by name
				switch (vcom_mode[HSIO_TX_PN]) 
				{
					case EV_SERDES_VCOM_OFF:		propx->change_property_enum(iPinPairs[j], "OFF"	);  break;
					case EV_SERDES_VCOM_ON:			propx->change_property_enum(iPinPairs[j], "ON"	);  break;
					default:						propx->change_property_enum(iPinPairs[j], "OFF"	);  break;
				}
				
				propx = GetProperty(TX_MEASURE_MODE);
				b_PPMUMeasureMode_Voltage=true;
				switch (ppmu_mode[HSIO_TX_PN]) 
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
			
				propx = GetProperty(TX_FORCE);
				b_PPMUForceVoltage=false;
				switch (ppmu_mode[HSIO_TX_PN]) 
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
				
				propx = GetProperty(TX_PPMU);
				ev_RTLS_on_off rtls_on_off_P;
				ev_RTLS_on_off rtls_on_off_N;
				if(b_PPMUForceVoltage)
				{
					rtls_on_off_P = state_V[HSIO_TX_P];
					rtls_on_off_N = state_V[HSIO_TX_N];
				}
				else
				{
					rtls_on_off_P = state_A[HSIO_TX_P];
					rtls_on_off_N = state_A[HSIO_TX_N];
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
			
				propx = GetProperty(TX_RANGE);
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
						if(fabs(i_range_A[HSIO_TX_P] - 0.008) < 0.001)
						{
							propx->change_property_enum(iPinPairs[j], "8 mA"   );
							iCurrentRangeA[j]=0; //8 mA
						}
						else if(fabs(i_range_A[HSIO_TX_P] - 0.032) < 0.001)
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
			
				propx = GetProperty(TX_MEASURE_RANGE);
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
						if(fabs(measure_rng[HSIO_TX_PN] - 0.008) < 0.001)
						{
							propx->change_property_enum(iPinPairs[j], "8 mA"   );
							iCurrentMeasRangeA[j]=0; //8 mA
						}
						else if(fabs(measure_rng[HSIO_TX_PN] - 0.032) < 0.001)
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
				
				propx = GetProperty(TX_PPMU_STATUS);	// find property by name
                propx->change_property_string (iPinPairs[j], ppmu_active[HSIO_TX_P] ? "Active" : "Passive");

				propx = GetProperty(TX_VCOM_STATUS);	// find property by name
                propx->change_property_string (iPinPairs[j], vcom_active[HSIO_TX_P] ? "Active" : "Passive");
				
				propx = GetProperty(TX_SEQ_NAME);	// find property by name
				if(bSeqState)
					propx->change_property_string (iPinPairs[j], seq_name);
				else
					propx->change_property_string (iPinPairs[j], "");
				
				iSite = 0;
				if(i_pinTxP != -1)
					iSite = GetSite(pins, i_pinTxP);
				else if(i_pinTxN != -1)
					iSite = GetSite(pins, i_pinTxN);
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
				
				propx = GetProperty(TX_EXEC_STATUS);	// find property by name
                propx->change_property_string (iPinPairs[j], strExecStatus.c_str());

				//Update values for TX-P properties
				if(i_pinTxP != -1)
				{
					iSite = GetSite(pins, i_pinTxP);
					
					SetClamps(iPinPairs[j], iPinPairs, iSite, HSIO_TX_P, b_PPMUForceVoltage);
					//SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_P), (relay_cntl[HSIO_TX_P] && EV_SERDES_PPMU_LOCAL));
				ev_RTLS_on_off rtls_on_off;
				if(b_PPMUForceVoltage)
					rtls_on_off = state_V[HSIO_TX_P];
				else
					rtls_on_off = state_A[HSIO_TX_P];
					
					SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_P), 
														(rtls_on_off == REMOVE || rtls_on_off == DISCONN) ? false : true);
					
					SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_P), rly_couple[HSIO_TX_P] == EV_SERDES_DC_COUPLE ? 1 : 0);
					propx = GetProperty(TX_AC_DC_COUPLING_STATUS_P);	// find property by name
					propx->change_property_string (iPinPairs[j], rly_couple[HSIO_TX_P] == EV_SERDES_DC_COUPLE ? "DC Coupled" : "AC Coupled");
				
				}
		//Update values for TX-N properties
				if(i_pinTxN != -1)
				{
					iSite = GetSite(pins, i_pinTxN);
					
					SetClamps(iPinPairs[j], iPinPairs, iSite, HSIO_TX_N, b_PPMUForceVoltage);
					//SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_N), (relay_cntl[HSIO_TX_N] && EV_SERDES_PPMU_LOCAL));
				ev_RTLS_on_off rtls_on_off;
				if(b_PPMUForceVoltage)
					rtls_on_off = state_V[HSIO_TX_N];
				else
					rtls_on_off = state_A[HSIO_TX_N];
					
					SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_PPMU_N), 
														(rtls_on_off == REMOVE || rtls_on_off == DISCONN) ? false : true);
					
					SetProperty_Boolean(iPinPairs[j], GetPropertyName(TX_REL_N), rly_couple[HSIO_TX_N] == EV_SERDES_DC_COUPLE ? 1 : 0);
					propx = GetProperty(TX_AC_DC_COUPLING_STATUS_N);	// find property by name
					propx->change_property_string (iPinPairs[j], rly_couple[HSIO_TX_N] == EV_SERDES_DC_COUPLE ? "DC Coupled" : "AC Coupled");
				}
			}
		}
		
	}			
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_GET_PROP)
fclose(out);
#endif
    return 0;
}

//Temp solution. Should be fixed
int XHsioTxInstrument::GetPinIdx(const EVD_GDTPinIdArray &pins, int pinIndex) 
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

void XHsioTxInstrument::DoMeasue(const EVD_GDTPinIdArray &pins, bool DisplayResult) 
{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " XHsioTxInstrument::DoMeasue xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n");
//fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
	
	int pinIndex;	
	
	int PinIdPair[2];
	int iPinPairs[2];
	int i;
	bool bFound;
	
	//tr_float_t delay;
	//int32 averages;
	
	ev_multi_float measval;
	
	
	EVD_GDTProperty* propx;			// declare a property object
	propx = GetProperty(TX_MEASURE_MODE);	// find property by name
	
    for (pinIndex = 0; pinIndex < pins.get_num(); pinIndex++ )
    {
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fprintf(out, " pinIndex = %d  pinRealIndex = %d\n", pinIndex, GetPinIdx(pins, pinIndex));
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
		
        const EVD_GDTPinId *pinx = pins.get_pin(pinIndex);
        EV_Pgid pinId = pinx->get_pgid();
		int pidx = pinId;
        //EV_Pgid pinId_1 = EV_Pgid(pidx);
		
		int site = GetSite(pins, pinIndex);
		if(site < 0)
			continue; 
		
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fprintf(out, " pidx = %d   name = %s  pinx->get_name() = %s  site = %d\n", pidx, pinId.GetName(), pinx->get_name(), site);
fprintf(out, " pidx = %d = %d, %d\n", pidx, PinIdPair[0], PinIdPair[1]);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif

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
		
	
		//delay = GetProperty_Float(pinIndex, GetPropertyName(TX_DELAY), U_s);
		//averages = GetProperty_Integer(pinIndex, GetPropertyName(TX_AVERAGE));

		EV_Pgid pinId_TX_P = (PinIdPair[0] == -1) ? EV_Pgid() : EV_Pgid(PinIdPair[0]);
		EV_Pgid pinId_TX_N = (PinIdPair[1] == -1) ? EV_Pgid() : EV_Pgid(PinIdPair[1]);

		//float delay = GetProperty_Float(pinIndex, GetPropertyName(TX_DELAY), U_s);
		//int32 averages = GetProperty_Integer(pinIndex, GetPropertyName(TX_AVERAGE));
		int measure_mode = get_property_enum_int(propx, pinIndex);
		ev_RTLS_meas_method meas_method = PARALLEL;
		
		
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
		fprintf(out, " delay = %f   averages = %d\n", delayTX, averageTX);
fprintf(out, " measure_mode = %d\n", measure_mode);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif

		if ( measure_mode == 0x00 )  //VOLTAGE
		{
			if(1)
			{
				if(PinIdPair[HSIO_TX_P] != -1)
				{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fprintf(out, " measure_serdes_voltage_ppmu(\n");
fprintf(out, "                              pin = %s\n", pinId_TX_P.GetName());
fprintf(out, "                              v_range = %f\n", v_range_V[HSIO_TX_P]);
fprintf(out, "                              averages = %d\n", averageTX);
fprintf(out, "                              state = %d (0 = REMOVE  1 = APPLY  2 = CONNECT  3 = DISCONNECT)\n", state_V[HSIO_TX_P]);
fprintf(out, "                              delay = %f\n", delayTX);
fprintf(out, "                             )\n");
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
//measval= 
//				measure_serdes_voltage_ppmu(pinId_TX_P,
//									v_range_V[HSIO_TX_P],
//									averageTX,
//									state_V[HSIO_TX_P],
//									delayTX);
											
					if(DisplayResult)
						SetProperty_Float(GetPinIdx(pins, pinIndex), GetPropertyName(TX_MEASURE_RESULT_P), measval[site], U_V);
				}
				if(PinIdPair[HSIO_TX_N] != -1)
				{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fprintf(out, " measure_serdes_voltage_ppmu(\n");
fprintf(out, "                              pin = %s\n", pinId_TX_N.GetName());
fprintf(out, "                              v_range = %f\n", v_range_V[HSIO_TX_N]);
fprintf(out, "                              averages = %d\n", averageTX);
fprintf(out, "                              state = %d (0 = REMOVE  1 = APPLY  2 = CONNECT  3 = DISCONNECT)\n", state_V[HSIO_TX_N]);
fprintf(out, "                              delay = %f\n", delayTX);
fprintf(out, "                             )\n");
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
//					measval= 
//				measure_serdes_voltage_ppmu(pinId_TX_N,
//									v_range_V[HSIO_TX_N],
//									averageTX,
//									state_V[HSIO_TX_N],
//									delayTX);
											
					if(DisplayResult)
						SetProperty_Float(GetPinIdx(pins, pinIndex), GetPropertyName(TX_MEASURE_RESULT_N), measval[site], U_V);
				}
			}
		}
		else //CURRENT
		{
			if(1)
			{
				if(PinIdPair[HSIO_TX_P] != -1)
				{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fprintf(out, " measure_serdes_current_ppmu(\n");
fprintf(out, "                              pin = %s\n", pinId_TX_P.GetName());
fprintf(out, "                              i_range_A = %f\n", i_range_A[HSIO_TX_P]);
fprintf(out, "                              averages = %d\n", averageTX);
fprintf(out, "                              state = %d\n", state_A[HSIO_TX_P]);
fprintf(out, "                              meas_method = %d (0 = PARALLEL)\n", meas_method);
fprintf(out, "                              delay = %f\n", delayTX);
fprintf(out, "                             )\n");
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
//					measval= 
//					measure_serdes_current_ppmu(pinId_TX_P,
//										i_range_A[HSIO_TX_P],
//										averageTX,
//										state_A[HSIO_TX_P],
//										meas_method,
//										delayTX);
											
					if(DisplayResult)
						SetProperty_Float(GetPinIdx(pins, pinIndex), GetPropertyName(TX_MEASURE_RESULT_P), measval[site], U_A);
				}
				if(PinIdPair[HSIO_TX_N] != -1)
				{
#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fprintf(out, " measure_serdes_current_ppmu(\n");
fprintf(out, "                              pin = %s\n", pinId_TX_N.GetName());
fprintf(out, "                              i_range_A = %f\n", i_range_A[HSIO_TX_N]);
fprintf(out, "                              averages = %d\n", averageTX);
fprintf(out, "                              state = %d\n", state_A[HSIO_TX_N]);
fprintf(out, "                              meas_method = %d (0 = PARALLEL)\n", meas_method);
fprintf(out, "                              delay = %f\n", delayTX);
fprintf(out, "                             )\n");
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
//					measval= 
//					measure_serdes_current_ppmu(pinId_TX_N,
//										i_range_A[HSIO_TX_N],
//										averageTX,
//										state_A[HSIO_TX_N],
//										meas_method,
//										delayTX);
											
					if(DisplayResult)
						SetProperty_Float(GetPinIdx(pins, pinIndex), GetPropertyName(TX_MEASURE_RESULT_N), measval[site], U_A);
				}
			}
		}
	}

#if defined(HSIO_TX_GDT_DEBUG) && defined(HSIO_TX_GDT_DEBUG_DO_MEASUE)
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
}

 // perform requested operation
int XHsioTxInstrument::DoOperation( int operationIndex, const EVD_GDTPinIdArray &pins ) 
{
#ifdef HSIO_TX_GDT_DEBUG
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " XHsioTxInstrument::DoOperation ??????????????????????\n");
fprintf(out, " operationIndex = %d\n", operationIndex);
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
	switch(operationIndex)
	{
		case TX_MEASURE_BTN: //Measure button is pressed in HSIO TX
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
 
 void XHsioTxInstrument::RedrawDiagrams(const EVD_GDTPinIdArray& pins)
{
	int iPinPairs[2];
	bool bEnLogic[HSIO_TX_ALL];
	
	int i;
	int size = mapPinPair.size();
    for(i = 0 ; i < size ; i++) 
    { 
		iPinPairs[HSIO_TX_P] = mapPinPair[i++];
		iPinPairs[HSIO_TX_N] = mapPinPair[i];
		
		bEnLogic[HSIO_TX]	= ( (iPinPairs[HSIO_TX_P] != -1) || (iPinPairs[HSIO_TX_N] != -1) ) ? true : false;
		bEnLogic[HSIO_TX_P] = ( iPinPairs[HSIO_TX_P] != -1 ) ? true : false;
		bEnLogic[HSIO_TX_N] = ( iPinPairs[HSIO_TX_N] != -1 ) ? true : false;
		
		int j;
		for(j = 0 ; j < 2 ; j++) //TxP,TxN
		{
			int pin = iPinPairs[j];

			int prop = 0;
			//while(propertyTable[prop].hsioType != HSIO_TX_ALL)
			while (strlen(GetPropertyName(prop)) > 0)
			{
				Enable(	pin, prop, bEnLogic[propertyTable[prop].hsioType]);	
				prop++;
				
			}
		}
	}
}

void XHsioTxInstrument::Enable(int pinIndex, int propID, bool bEnable)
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

void XHsioTxInstrument::SetProperty_Float(int pinIndex, const char* propName, double value, STI_UNITS units)
{
    char text[40];
    CXProperty::MakeFloatString (text, value, units, 1, 1);  /////	

    EVD_GDTProperty *propx = get_property(propName);
    if (propx)
		propx->change_property_string(pinIndex, text);
}

float XHsioTxInstrument::GetProperty_Float(int pinIndex, const char* propName, STI_UNITS units)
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

void XHsioTxInstrument::SetProperty_Interger(int pinIndex, const char* propName, int value)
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

int XHsioTxInstrument::GetProperty_Integer(int pinIndex, const char* propName)
{
	EVD_GDTProperty *propx = get_property (propName);
	const char* strValue = propx->get_property_string(pinIndex);
	int result = CXProperty::ConvertIntString(strValue, U_NULL);
	
	return result;
}

void XHsioTxInstrument::SetProperty_Boolean(int pinIndex, const char* propName, unsigned32 value)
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
int XHsioTxInstrument::get_property_enum_int(const EVD_GDTProperty *epropx, int pin_index)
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


C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* hsiotx_gdt_instance()
{
#ifdef HSIO_TX_GDT_DEBUG
//ASH %%%%%%%%%%%%%%%%%%%%%%%%% DEBUG %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%	
FILE* out=fopen("/u/amovsisy/dbg", "a");
fprintf(out, "\n@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n");
fprintf(out, " hsioTX_gdt_instance !!!!!!!!!!!!!!!!!!!!\n");
fclose(out);
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
#endif
	EVD_GDTInstrument* propertySet = new XHsioTxInstrument;
    return propertySet;
}

