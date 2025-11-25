//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm_driver.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-02-27 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#pragma once


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UTLDriver.h"
#include "UTLDspSupport.h"
// dctm
#include "dctm_dvm_driver.h"

enum INSTR_TYPE_t {INSTR_TYPE_XS, INSTR_TYPE_PHX_AC, INSTR_TYPE_PHX_DC};

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCTM_DRIVER 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class DCTM_DRIVER : public UTL_DRIVER
{
	public:

		// hardware type
		int HWTypeDCTM;
		int HWTypeDCTMACMTX;
		int HWTypeDCTMDCMTX;

		// constructor creates single object
		DCTM_DRIVER();

		// destructor
		~DCTM_DRIVER();

		// create and register resource and properties
		void Initialize (UTL_DRIVER_MODE driver_mode);

		// handle each event accordingly
		void ProcessEvent (UTL_DRIVER_EVENT driver_event);

		// initialize properties cache
		void InitializeEntirePropertyCache (const int instance = -1);

		// set board IDs
		void SetBoardIDs (UTL_BOARD_ENTRY_LIST &crate_board_info, bool &ok_to_unload);

		// Has smartMatrix capabilitiy
		static bool HasSmartMatrixCap();
		
		// tester type
		bool IsX() { return isX; }
		bool IsPHX() { return !isX; }
		bool NoTester() { return noTester; }

	private:

		// dvm driver
		DVM_CHCD_DRIVER* m_dvm;

		int maxResources;

		enum { HasMatrix = 0x4, HasParaCap = 0x2 };
		int modeFlags;

		bool isX;
		bool noTester;
}; 

extern	DCTM_DRIVER  *DCTMDRV;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Channel mapping
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
inline int mapToDctmInstance(const utl_IPinMLIter& ipin)
{
    return (*ipin).GetInstance();
}

inline UINT mapToDctmBoardChannel(const utl_IPinMLIter& ipin)
{
    return (*ipin).GetBoardChannel();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEBUG
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
inline void DCTM_DBG(const char *format, ...)
{
	// format message
	va_list args;
	va_start(args, format);
	char str[1000];
	vsprintf(str, format, args);
	va_end(args);

	// show message
	if (getenv("DCTM_DEBUG_FILE"))
	{
		char name[100];
		snprintf(name, 100, "%s/dctm.log", getenv("HOME"));
		FILE* log = fopen(name, "a+"); 
		//if (RF32Spaces)
		//	fprintf(log, "%*c%s\n", RF32Spaces, ' ', str);
		//else
			fprintf(log, "%s\n", str); 
		fclose(log);
	}
	else
		//if (RF32Spaces)
		//	printf("%*c%s\n", RF32Spaces, ' ', str);
		//else
			printf("%s\n", str);

	// apply identation
	//RF32Spaces += 2;
}




//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DCTM_GDT_Instrument
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class DCTM_GDT_Instrument: public UTL::DSP_DCTM_GDT_Instrument
{

public:

    DCTM_GDT_Instrument(int hw_type, INSTR_TYPE_t instr_type ) : DSP_DCTM_GDT_Instrument(hw_type)
    , _instr_type(instr_type)
        {
#if 0
        printf( "\n *****     Created DCTM_GDT_Instrument : hardware type %d\n", hw_type );
#endif
        }

    ~DCTM_GDT_Instrument()
        { }

    virtual void InitializeSpecific(void);

private:
    INSTR_TYPE_t _instr_type;
};

