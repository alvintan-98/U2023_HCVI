// HSIOTX gdt interface to the GDT GUI

#ifndef	GDT_HSIOTX_H
#define GDT_HSIOTX_H

#include <map>
#include "GDT_Hsio.h"


enum {
	HSIO_TX_PN
};

enum {
	HSIO_TX_P=0,
	HSIO_TX_N=1,
	HSIO_TX,
	HSIO_TX_ALL	//should be always at the end
};

//    serdes_levels				( vil, vih, vob, vcom, emphasis, vod, vref, equalization)
//get_serdes_levels				( vil, vih, vob, vcom, emphasis, vod, vref, equalization)
//    serdes_voltage_ppmu		( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
//get_serdes_voltage_ppmu		( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
//measure_serdes_voltage_ppmu	( v_range, averages, state, delay)
//    serdes_current_ppmu		( value, i_range, v_range, v_lim_lo, v_lim_hi, state, delay)
//get_serdes_current_ppmu		( value, i_range, v_range, v_lim_lo, v_lim_hi, state, delay)
//measure_serdes_current_ppmu	( i_range, averages, state, method, delay)
//    serdes_pin_mode			( driver_mode, compare_mode, load_mode, vcom_mode)
//get_serdes_pin_mode			( driver_mode, compare_mode, load_mode, vcom_mode)
//serdes_connect_pins			( relay_cntl, delay)
//serdes_disconnect_pins		( relay_cntl, delay)


//KEEP SYNCRONIZED WITH propertyTable[] (after this enum)
enum {
	TX_REL_P,					//?????????????????? Ask Charles
	TX_AC_DC_COUPLING_STATUS_P,	//depend on TX_REL_P
	TX_REL_N,					//?????????????????? Ask Charles
	TX_AC_DC_COUPLING_STATUS_N,	//depend on TX_REL_N	
	
	TX_VIH,						//serdes_levels(..., vih, ...)		get_serdes_levels(..., vih, ...)
	TX_VIL,						//serdes_levels(..., vil, ...)		get_serdes_levels(..., vil, ...)
	TX_VOB,						//serdes_levels(..., vob, ...)		get_serdes_levels(..., vob, ...)
	
	TX_COMMONMODE,				//serdes_pin_mode(..., vcom_mode)
	TX_VCOM_STATUS,				//?????????????????? Ask Charles
	TX_VCOM,					//serdes_levels(..., vcom, ...)
	
	TX_PPMU_STATUS,				//?????????????????? Ask Charles
	TX_PPMU,					//?????????????????? Ask Charles
	TX_FORCE,					//?????????????????? Ask Charles					
	TX_RANGE,					//?????????????????? Ask Charles
	
	TX_REL_PPMU_P,				//?????????????????? Ask Charles            get_serdes_voltage_ppmu(..., state, ...)   get_serdes_current_ppmu(..., state, ...)
	TX_PPMU_CLAMP_H_P,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
	TX_PPMU_FORCE_P,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
	TX_PPMU_CLAMP_L_P,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
	
	TX_REL_PPMU_N,				//?????????????????? Ask Charles            get_serdes_voltage_ppmu(..., state, ...)   get_serdes_current_ppmu(..., state, ...)
	TX_PPMU_CLAMP_H_N,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
	TX_PPMU_FORCE_N,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
	TX_PPMU_CLAMP_L_N,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)

	TX_MEASURE_MODE,			//?????????????????? Ask Charles
	TX_MEASURE_RANGE,			//?????????????????? Ask Charles
	TX_AVERAGE,					//measure_serdes_voltage_ppmu( v_range, averages, state, delay)
	TX_DELAY,					//measure_serdes_voltage_ppmu( v_range, averages, state, delay)
	
	//TX_MEASURE_BTN	<- this property is handled in InsertAllOperations()
	TX_MEASURE_RESULT_P,		//measure_serdes_voltage_ppmu( v_range, averages, state, delay)
	TX_MEASURE_RESULT_N,		//measure_serdes_voltage_ppmu( v_range, averages, state, delay)
	
	TX_DRIVER,					//serdes_pin_mode( driver_mode, compare_mode, load_mode, vcom_mode)
	TX_EMPHASIS,				//serdes_levels(..., emphasis, ...)
	
	TX_SEQ_NAME,
	TX_EXEC_STATUS,
	
	TX_LAST // This should be the last one
};

enum {
	TX_MEASURE_BTN
};

//KEEP SYNCRONIZED WITH ENUM (before propertyTable[])
static hsioPropertyInfo propertyTable [] = 
{
	//TX
	//		ID							hsioType			Name					Type			Unit	Editable	Tip
	/*TX_REL_P*/					HSIO_TX_P,	"REL_P",						PR_BOOL,  		NULL, 	false,		"Coupling Relay (P)",	
	/*TX_AC_DC_COUPLING_STATUS_P*/	HSIO_TX_P,	"AC_DC_COUPLING_STATUS_P",	PR_STRING,		NULL,	true,		"AC/DC Coupling status (P)",
	/*TX_REL_N*/					HSIO_TX_N,	"REL_N",						PR_BOOL,  		NULL, 	false,		"Coupling Relay (N)",	
	/*TX_AC_DC_COUPLING_STATUS_N*/	HSIO_TX_N,	"AC_DC_COUPLING_STATUS_N",	PR_STRING,		NULL,	true,		"AC/DC Coupling status (N)",
	
	/*TX_VIH*/						HSIO_TX,	"VIH",						PR_STRING,  	"V", 	true,		"VIH",			
	/*TX_VIL*/						HSIO_TX,	"VIL",						PR_STRING,  	"V", 	true,		"VIL",			
	/*TX_VOB*/						HSIO_TX,	"VOB",						PR_STRING,  	"V", 	true,		"VOB",			

	/*TX_COMMONMODE*/				HSIO_TX,	"CommonMode",				PR_ENUM,		NULL,	true,		"CommonMode",
	/*TX_VCOM_STATUS*/				HSIO_TX,	"VCOM_STATUS",				PR_STRING,  	"V", 	true,		"VCOM Status",		
	/*TX_VCOM*/						HSIO_TX,	"VCOM",						PR_STRING,  	"V", 	true,		"VCOM",		

	/*TX_PPMU_STATUS*/				HSIO_TX,	"PPMU_STATUS",				PR_STRING,  	"V", 	true,		"PPMU Status",
	/*TX_PPMU*/						HSIO_TX,	"PPMU",						PR_ENUM,		NULL,	true,		"PPMU",
	/*TX_FORCE*/					HSIO_TX,	"FORCE",						PR_ENUM,		NULL,	true,		"Force",
	/*TX_RANGE*/					HSIO_TX,	"RANGE",						PR_ENUM,  		"V", 	true,		"Range",

	/*TX_REL_PPMU_P*/				HSIO_TX_P,	"REL_PPMU_P",				PR_BOOL,  		NULL, 	false,		"PPMU Relay (P)",	
	/*TX_PPMU_CLAMP_H_P*/			HSIO_TX_P,	"PPMU_CLAMP_H_P",			PR_STRING,  	"V", 	true,		"Clamp H (P)",
	/*TX_PPMU_FORCE_P*/				HSIO_TX_P,	"PPMU_FORCE_P",				PR_STRING,  	"V", 	true,		"Force (P)",
	/*TX_PPMU_CLAMP_L_P*/			HSIO_TX_P,	"PPMU_CLAMP_L_P",			PR_STRING,  	"V", 	true,		"Clamp L (P)",

	/*TX_REL_PPMU_N*/				HSIO_TX_N,	"REL_PPMU_N",				PR_BOOL,  		NULL, 	false,		"PPMU Relay (N)",	
	/*TX_PPMU_CLAMP_H_N*/			HSIO_TX_N,	"PPMU_CLAMP_H_N",			PR_STRING,  	"V", 	true,		"Clamp H (N)",
	/*TX_PPMU_FORCE_N*/				HSIO_TX_N,	"PPMU_FORCE_N",				PR_STRING,  	"V", 	true,		"Force (N)",
	/*TX_PPMU_CLAMP_L_N*/			HSIO_TX_N,	"PPMU_CLAMP_L_N",			PR_STRING,  	"V", 	true,		"Clamp L (N)",

	/*TX_MEASURE_MODE*/				HSIO_TX,	"MEASURE_MODE",				PR_ENUM,		NULL,	true,		"Measure Mode",
	/*TX_MEASURE_RANGE*/			HSIO_TX,	"MEASURE_RANGE",				PR_ENUM,		NULL,	true,		"Measure Range",
	/*TX_AVERAGE*/					HSIO_TX,	"AVERAGE",					PR_STRING,  	NULL, 	true,		"Average",
	/*TX_DELAY*/					HSIO_TX,	"DELAY",						PR_STRING,  	"S", 	true,		"Delay",
	
	//TX_MEASURE_BTN				HSIO_TX,	"MEASURE_BTN"		<- this property is handled in InsertAllOperations()
	/*TX_MEASURE_RESULT_P*/			HSIO_TX_P,	"MEASURE_RESULT_P",			PR_STRING,  	"V", 	true,		"Measure Result (P)",	
	/*TX_MEASURE_RESULT_N*/			HSIO_TX_N,	"MEASURE_RESULT_N",			PR_STRING,  	"V", 	true,		"Measure Result (N)",	
	
	/*TX_DRIVER*/					HSIO_TX,	"Driver",					PR_ENUM,		NULL,	true,		"Driver",
	/*TX_EMPHASIS*/					HSIO_TX,	"Emphasis",					PR_STRING,  	NULL, 	true,  		"Emphasis",
	
	/*TX_SEQ_NAME*/					HSIO_TX,	"SeqName",					PR_STRING,  	"NULL", 	true,		"Sequence Name",
	/*TX_EXEC_STATUS*/				HSIO_TX,	"ExecStatus",				PR_STRING,  	"NULL", 	true,		"Execution Status",
	
	// This should be the last one
	/*TX_LAST*/					HSIO_TX_ALL,"",								PR_STRING, 		NULL, 	true,		""	 
};

class XHsioTxInstrument : public XHsioInstrument
{
public :
	XHsioTxInstrument();
	~XHsioTxInstrument();
    int	Initialize();                             // create properties, enumerations, operations, links 
    int ApplyProperties(const EVD_GDTPinIdArray&);     // Properties have been updated with new data, do required actions
    int	GetProperties(const EVD_GDTPinIdArray&);     // capture the current state of the instrument
    int	DoOperation(int, const EVD_GDTPinIdArray&);// perform requested operation
    int PropertyCheck(const EVD_GDTPinIdArray&);     // to evaluate apply settings are correct 
    int	OnLoad();
    int	OnUnload();
    int IsPinIdValid(int resource);                 		// report if PinId resolves to a usable instrument

private:

    void InsertAllProperties();
    void InsertAllOperations();
    void InsertAllEnums();
	void Enable(int pinIndex, int propID, bool bEnable=true);
	void RedrawDiagrams(const EVD_GDTPinIdArray& pins);
	void SetProperty_Float(int pinIndex, const char* propName, double value, STI_UNITS units);
	float GetProperty_Float(int pinIndex, const char* propName, STI_UNITS units);
	void SetProperty_Interger  (int pinIndex, const char* propName, int value);
	int GetProperty_Integer(int pinIndex, const char* propName);
	void SetProperty_Boolean(int pinIndex, const char* propName, unsigned32 value);
	void DoMeasue(const EVD_GDTPinIdArray &pins, bool DisplayResult=true); 
	int get_property_enum_int(const EVD_GDTProperty *epropx, int pin_index);
	bool HasNewValues(EVD_GDTProperty* ex, int pinIndex);
	void TiePins(const EVD_GDTPinIdArray &pins);
	EV_Pgid getPgid(const EVD_GDTPinIdArray &pins, int pinIndex);  
	EVD_GDTProperty* GetProperty(int propID); 
	const char* GetPropertyName(int propID); 
	void SetClamps(int pinIndex, int* iPinPairs, int iSite, int hsioType,  bool bForceVoltage);
	
	bool Modified(int propID, int propType, int* iPinPairs, int& iValue, double& fValue, STI_UNITS units, bool getForce=false); 
	void applyClamps(int hsioType, EV_Pgid& pgid, int iSite, int ForceChange, int* iValue, double* fValue);
	int GetPinIdx(const EVD_GDTPinIdArray &pins, int pinIndex); 

};

#endif //GDT_HSIOTX_H
