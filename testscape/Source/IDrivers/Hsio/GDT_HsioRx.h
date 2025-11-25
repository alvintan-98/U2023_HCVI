// HSIO gdt interface to the GDT GUI

#ifndef	GDT_HSIORX_H
#define GDT_HSIORX_H

#include <map>
#include "GDT_Hsio.h"


enum {
	HSIO_RX_PN
};

enum {
	HSIO_RX_P=0,
	HSIO_RX_N=1,
	HSIO_RX,
	HSIO_RX_ALL	//should be always at the end
};

//The ENUMs are sorted alphabetically but first comes TX then RX
//KEEP SYNCRONIZED WITH propertyTable[] (after this enum)
enum {
	RX_REL_P,					//?????????????????? Ask Charles
	RX_AC_DC_COUPLING_STATUS_P,	//depend on RX_REL_P
	RX_REL_N,					//?????????????????? Ask Charles
	RX_AC_DC_COUPLING_STATUS_N,	//depend on RX_REL_N

	RX_LOAD,					//serdes_pin_mode( driver_mode, compare_mode, load_mode, vcom_mode)
	
	RX_EQUALIZATION,			//serdes_levels(..., equalization, ...)
	RX_VREF,					//serdes_levels(..., vref, ...)
	RX_VOD,						//serdes_levels(..., vod, ...)

	RX_VCOM_STATUS,				//?????????????????? Ask Charles
	RX_VCOM,					//serdes_levels(..., vcom, ...)

	RX_PPMU_STATUS,				//?????????????????? Ask Charles
	RX_PPMU,					//?????????????????? Ask Charles
	RX_FORCE,					//?????????????????? Ask Charles
	RX_RANGE,					//?????????????????? Ask Charles

	RX_REL_PPMU_P,				//?????????????????? Ask Charles
	RX_PPMU_CLAMP_H_P,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
	RX_PPMU_FORCE_P,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
	RX_PPMU_CLAMP_L_P,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)

	RX_REL_PPMU_N,				//?????????????????? Ask Charles
	RX_PPMU_CLAMP_H_N,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
	RX_PPMU_FORCE_N,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
	RX_PPMU_CLAMP_L_N,			//serdes_voltage_ppmu( value, v_range, i_range, clamp_lo, clamp_hi, state, delay)
	
	RX_MEASURE_MODE,			//?????????????????? Ask Charles
	RX_MEASURE_RANGE,			//?????????????????? Ask Charles
	RX_AVERAGE,					//measure_serdes_voltage_ppmu( v_range, averages, state, delay)
	RX_DELAY,					//measure_serdes_voltage_ppmu( v_range, averages, state, delay)
	
	//RX_MEASURE_BTN				"MEASURE_BTN"		<- this property is handled in InsertAllOperations()
	RX_MEASURE_RESULT_P,		//measure_serdes_voltage_ppmu( v_range, averages, state, delay)
	RX_MEASURE_RESULT_N,		//measure_serdes_voltage_ppmu( v_range, averages, state, delay)
	
	RX_SEQ_NAME,
	RX_EXEC_STATUS,
	
	RX_LAST // This should be the last one
};

enum {
	RX_MEASURE_BTN
};

//The Names are sorted alphabetically but first comes tx then rx
//KEEP SYNCRONIZED WITH ENUM (before propertyTable[])
static hsioPropertyInfo propertyTable [] = 
{
	//RX
	//		ID							hsioType			Name					Type			Unit	Editable	Tip
	/*RX_REL_P*/					HSIO_RX_P,	"REL_P",						PR_BOOL,  		NULL, 	false,		"Coupling Relay (P)",	
	/*RX_AC_DC_COUPLING_STATUS_P*/	HSIO_RX_P,	"AC_DC_COUPLING_STATUS_P",	PR_STRING,		NULL,	true,		"AC/DC Coupling status (P)",
	/*RX_REL_N*/					HSIO_RX_N,	"REL_N",						PR_BOOL,  		NULL, 	false,		"Coupling Relay (N)",	
	/*RX_AC_DC_COUPLING_STATUS_N*/	HSIO_RX_N,	"AC_DC_COUPLING_STATUS_N",	PR_STRING,		NULL,	true,		"AC/DC Coupling status (N)",

	/*RX_LOAD*/						HSIO_RX,	"LOAD",						PR_ENUM,		NULL, 	true,  		"Load",

	/*RX_EQUALIZATION*/				HSIO_RX,	"EQUALIZATION",				PR_STRING,		NULL,	true,		"Equalization",
	/*RX_VREF*/						HSIO_RX,	"VREF",						PR_STRING,  	"V", 	true,		"VREF",			
	/*RX_VOD*/						HSIO_RX,	"VOD",						PR_STRING,  	"V", 	true,		"VOD",			

	/*RX_VCOM_STATUS*/				HSIO_RX,	"VCOM_STATUS",				PR_STRING,  	"V", 	true,		"VCOM Status",		
	/*RX_VCOM*/						HSIO_RX,	"VCOM",						PR_STRING,  	"V", 	true,		"VCOM",		

	/*RX_PPMU_STATUS*/				HSIO_RX,	"PPMU_STATUS",				PR_STRING,  	"V", 	true,		"PPMU Status",
	/*RX_PPMU*/						HSIO_RX,	"PPMU",						PR_ENUM,		NULL,	true,		"PPMU",
	/*RX_FORCE*/					HSIO_RX,	"FORCE",						PR_ENUM,		NULL,	true,		"Force",
	/*RX_RANGE*/					HSIO_RX,	"RANGE",						PR_ENUM,  		"V", 	true,		"Range",

	/*RX_REL_PPMU_P*/				HSIO_RX_P,	"REL_PPMU_P",				PR_BOOL,  		NULL, 	false,		"PPMU Relay (P)",	
	/*RX_PPMU_CLAMP_H_P*/			HSIO_RX_P,	"PPMU_CLAMP_H_P",			PR_STRING,  	"V", 	true,		"Clamp H (P)",
	/*RX_PPMU_FORCE_P*/				HSIO_RX_P,	"PPMU_FORCE_P",				PR_STRING,  	"V", 	true,		"Force (P)",
	/*RX_PPMU_CLAMP_L_P*/			HSIO_RX_P,	"PPMU_CLAMP_L_P",			PR_STRING,  	"V", 	true,		"Clamp L (P)",
	
	/*RX_REL_PPMU_N*/				HSIO_RX_N,	"REL_PPMU_N",				PR_BOOL,  		NULL, 	false,		"PPMU Relay (N)",	
	/*RX_PPMU_CLAMP_H_N*/			HSIO_RX_N,	"PPMU_CLAMP_H_N",			PR_STRING,  	"V", 	true,		"Clamp H (N)",
	/*RX_PPMU_FORCE_N*/				HSIO_RX_N,	"PPMU_FORCE_N",				PR_STRING,  	"V", 	true,		"Force (N)",
	/*RX_PPMU_CLAMP_L_N*/			HSIO_RX_N,	"PPMU_CLAMP_L_N",			PR_STRING,  	"V", 	true,		"Clamp L (N)",
	
	/*RX_MEASURE_MODE*/				HSIO_RX,	"MEASURE_MODE",				PR_ENUM,		NULL,	true,		"Measure Mode",
	/*RX_MEASURE_RANGE*/			HSIO_RX,	"MEASURE_RANGE",				PR_ENUM,		NULL,	true,		"Measure Range",
	/*RX_AVERAGE*/					HSIO_RX,	"AVERAGE",					PR_STRING,  	NULL, 	true,		"Average",
	/*RX_DELAY*/					HSIO_RX,	"DELAY",						PR_STRING,  	"S", 	true,		"Delay",
	
	//RX_MEASURE_BTN				HSIO_RX,	"MEASURE_BTN"		<- this property is handled in InsertAllOperations()
	/*RX_MEASURE_RESULT_P*/			HSIO_RX_P,	"MEASURE_RESULT_P",			PR_STRING,  	"V", 	true,		"Measure Result (P)",	
	/*RX_MEASURE_RESULT_N*/			HSIO_RX_N,	"MEASURE_RESULT_N",			PR_STRING,  	"V", 	true,		"Measure Result (N)",	
	
	/*RX_SEQ_NAME*/					HSIO_RX,	"SeqName",					PR_STRING,  	"NULL", 	true,		"Sequence Name",
	/*RX_EXEC_STATUS*/				HSIO_RX,	"ExecStatus",				PR_STRING,  	"NULL", 	true,		"Execution Status",
	
	// This should be the last one
	/*RX_LAST*/					HSIO_RX_ALL,"",								PR_STRING, 		NULL, 	true,		""	 
};


class XHsioRxInstrument : public XHsioInstrument
{
public :
    XHsioRxInstrument();
    ~XHsioRxInstrument();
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

#endif //GDT_HSIORX_H
