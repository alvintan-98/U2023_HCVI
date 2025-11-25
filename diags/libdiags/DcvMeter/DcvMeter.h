////////////////////////////////////////////////////////////////////////////////
// File:        DcvMeter.h
//
// Class definition for generic meter base class.  The comments pertaining to
// each member function are in the implementation file (DcvMeter.cpp).  
//
////////////////////////////////////////////////////////////////////////////////

#ifndef INC_DCVMETER
#define INC_DCVMETER

#ifndef WIN32
#define DCVMETER_API   /*nothing*/
#define DCVMETER_DATA  extern "C"
#define DCVMETER_CLASS /*nothing*/
#else /* WIN32 */
#ifdef DCVMETER_DLL
#define DCVMETER_API	__declspec(dllexport)
#define DCVMETER_DATA	extern __declspec(dllexport)
#define DCVMETER_CLASS	__declspec(dllexport)
#else
#define DCVMETER_API	__declspec(dllimport)
#define DCVMETER_DATA	extern __declspec(dllimport)
#define DCVMETER_CLASS	__declspec(dllimport)
#endif
#endif /* WIN32 */

#include <iostream>

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
#include "PinVars.h"

class DCVMETER_CLASS DcvMeter
{
public:
	
typedef enum
{
	DCVM_RELATIVE,
	DCVM_ABSOLUTE
} Reading_Mode;

typedef enum
{
	DCVM_NULL_RANGE,
	DCVM_100_MILLI_V,
	DCVM_1_V,
	DCVM_10_V,
	DCVM_100_V,
	DCVM_1000_V,
	DCVM_10_OHM,
	DCVM_100_OHM,
	DCVM_1K_OHM,
	DCVM_10K_OHM,
	DCVM_100K_OHM,
	DCVM_1M_OHM,
	DCVM_10M_OHM,
	DCVM_100M_OHM,
	DCVM_1G_OHM,
	DCVM_100_NANO_I,
	DCVM_1_MICRO_I,
	DCVM_10_MICRO_I,
	DCVM_100_MICRO_I,
	DCVM_1_MILLI_I,
	DCVM_10_MILLI_I,
	DCVM_100_MILLI_I,
	DCVM_1_I,
	DCVM_10_I,
	DCVM_3_I = DCVM_10_I,
	DCVM_1000_HZ,
	DCVM_10K_HZ,
	DCVM_100K_HZ,
	DCVM_1M_HZ
} Measure_Range;

typedef enum
{
	DCVM_NULL_MEASURE,
	DCVM_VOLTS_DC,
	DCVM_VOLTS_AC,
	DCVM_CURRENT_DC,
	DCVM_CURRENT_AC,
	DCVM_RESISTANCE,
	DCVM_FREQUENCY,
	DCVM_DIODE,
	DCVM_FOUR_RES
} Measure_Type;

typedef enum
{
	DCVM_NULL_RATE,
	DCVM_SLOW_RATE,
	DCVM_MEDIUM_RATE,
	DCVM_FAST_RATE
} Measure_Rate;

public:
					DcvMeter();
					virtual ~DcvMeter();

	virtual	bool 	set_meter_config(Measure_Type measure_type, Measure_Range range, Measure_Rate measure_rate, double resolution);
	virtual	bool	meter_reset(void);
	virtual	bool	set_remote(void);
	virtual	bool	set_local(void);
	virtual	bool	send_meter_command(const char *command);
	virtual	bool 	read_meter_command(char *string, int max_len);
	virtual	bool	make_meter_measurement(double &value, double sim_value=0.0);
	virtual	bool	stable_meter_reading(double &value, double accuracy, Reading_Mode abs_or_rel = DCVM_RELATIVE, double sim_value = 0.0);
	virtual bool	rear_terminals_connected(void);
	virtual bool ConnectDVMCurrent(int slot);
	virtual bool ConnectDVMVoltage(int slot);
	virtual bool ConnectDVMVoltage(int slot, bool viaRelay);
	virtual bool ConnectDVMResistance(int slot, bool fourWire);
	virtual bool DisconnectDVM(int slot);
	virtual int  DVMPresent(int slot, bool DVMrequired, int sim_value=1);

        //
        // SetInputResistance():
        //   Allows the caller to select the input resistance for the meter.
        //   The input value is floating point, and the implementation will
        //   choose the closest resistance which is greater than or equal to
        //   the requested value (see implementation for examples).  Meters
        //   without programmable input R will ignore this call.
        //
        // GetInputResistance():
        //   Reads the selected input resistance from the meter, and 
        virtual bool    SetInputResistance(double resistance);
        virtual double  GetInputResistance(double sim_value=10.0E+06);
        virtual void    setNPLC(double nplc) ;
        virtual void    displayOff(bool b, std::string msg) ;

	virtual double MeasureAverageVoltageDCSafe(unsigned int n, double expected_val = 1000.0);
	virtual double MeasureVoltageDC34401A(double range, double resolution);
	virtual double MeasureCurrentDC34401A(double range, double resolution);
        UTL::PinM   dmmPin;

private:
        int tester_type;
    	Measure_Type	measure_type;
    	Measure_Range	measure_range;
    	Measure_Rate	measure_rate;
    	double			measure_resolution;
    	void			*sba_ptr;
    	int m_nSample;   	                  // number of sample
    	Measure_Range	previous_measure_range;
    	//double          measure_resolution;
    	Measure_Type	previous_measure_type;
    	double          input_resistance;
    	double          previous_input_resistance;

    	virtual bool    SetInputResistance_to_hardware(void);
    	virtual bool    getNPLC(double range_res, double& nplc);
    	int writePort(const char *strCmd);            // write command to the instrument
    	int readPort(char *strReponse,int iMax,bool forceHwRead, const char *simvalue );       // read back response from instrument
       //	int confVoltRng(eVrng Vrng,int sample);      // config voltage range
       	int confVoltRng(int Vrng,int sample);      // config voltage range
       	//int confIRng(eIrng Irng,int sample);           // config current range
    	int confIRng(int Irng,int sample);           // config current range
    	//int confResRng(eRrng Rrng,int sample);         // config resistor range
       	int confResRng(int Rrng,int sample, int w=1 /*four_Wire*/);         // config resistor range

        int dmdVoltConfig();
        int readMeter(double &result);                 // read back meter value
        int setVoltRes(double Vres);                 // set voltage resolution
        int setIRes(double Vres);                      // set current resolution
    	int setLocMode();                              // set local mode
        //int setNPLC(eMode mode, double nplc);           // set number power line cycle
        int setNPLC(int mode, double nplc);           // set number power line cycle
        int setupMathFunc(int sample);    			 // set up math functions
        int setResRes(double Rres);                    // set resistor resolution
        int setRemMode();                              // set remote mode
        //int setWireMode(eWire wire);                   // set wire mode (2wire,4wire)
        int setWireMode(int wire);                   // set wire mode (2wire,4wire)
        int setInputImpedance(double  resistance);
        int getInputImpedance(double& resistance);
        bool isDMMAvailable();                   // get the availablity of the meter (true => meter is available)
};

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
// Global data

// Global DCV Meter used for Calibration, Verify, and Checker
DCVMETER_DATA DcvMeter			*g_dcv_meter;		// ptr to meter object


#endif /* INC_DCVMETER */
