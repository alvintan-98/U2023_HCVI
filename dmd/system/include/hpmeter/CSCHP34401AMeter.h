//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
//
// Date:   Dec 10, 2003
//
// Author: Todd Nguyen
//
// Description: This header file contain the class functions for using the HP34401A meter.             
//
// Revision
//
//-------------------------------------------------------------------

#ifndef _CSCHP34401AMeter_h_
#define _CSCHP34401AMeter_h_

#include <vector>
#include <string>
  		  
#include "CSCDMMInterface.h"

#if __GNUC__ == 4 and __GNUC_MINOR__ < 6 and !defined(constexpr)
#define constexpr
#endif

//##ModelId=40184C780235
class CSCHP34401AMeter_internal
{
    class InputStack {
    public:
	bool hasData ( ) { return m_inputStrings.size ( ); }
	void flushInputStack ( );
    private:
	std:: vector<std::string>   m_inputStrings;
    };

  private:
    InputStack  m_inputStack;
    static CSCHP34401AMeter_internal* m_instance;

    bool	m_onOutputWaitForEndOfCmd;

    bool        m_useInputStack;

    int        m_timeOut;  //Time-out value in mS

   //##ModelId=40184C7E0381
    int m_nSample;   	                  // number of sample

  private:
   //##ModelId=40184C7E03B4
   
   //##ModelId=40184C7E03DD
    int setupMathFunc(int sample);     // set up math functions
   //##ModelId=40184C7F0008

    int getDoubleValueFromMeter( const char *cmd, double &value );

   //##ModelId=40184C7F0009
   // Constructor for a singleton class must be private.
  private:
    CSCHP34401AMeter_internal(ePort portNum = port0);           // constructor
    // disallow copies of the singleton object, by making the copy constructor
    // and assignment operator private.
    CSCHP34401AMeter_internal(const CSCHP34401AMeter_internal& x) { }
    CSCHP34401AMeter_internal & operator=(CSCHP34401AMeter_internal& x)
        { return *this; }
    CSCHP34401AMeter_internal & operator=(const CSCHP34401AMeter_internal& x)
        { return *this; }

  public:
    static constexpr const double DMM_NO_VALUE = -112345.0;

    static CSCHP34401AMeter_internal* getInstance();
   //##ModelId=40184C7F0014
	~CSCHP34401AMeter_internal();			       // destructor
   //##ModelId=40184C7E03BD
	int writePort(const char *strCmd);            // write command to the instrument

   //##ModelId=40184C7E03C8
	int readPort(char *strReponse,int iMax,
		     bool forceHwRead, const char *simvalue );       // read back response from instrument

	void flushInputStack ( );
	void useInputStack ( bool useInputStack );
	bool isUingInputStack ( );
	bool onOutputWaitForEndOfCmd ( bool waitForEndOfCmd );
	bool isOnOutputWaitForEndOfCmdOn ( );
	int  setReadTimeOut ( int timeOut );
	int  getReadTimeOut (  );
	
	bool isDMMAvailable();                   // get the availablity of the meter (true => meter is available)
	std::string      getDMMInstanceName(){return "HP34401A";};

   //##ModelId=40184C7F001C
	int getMeterID(char *id, int size);       	   // get meter identification
   //##ModelId=40184C7F0030
	int getErrorCode(char *eCode, int size);       // get error code from meter
   //##ModelId=40184C7F004E
	int clrError();								   // clear all error
   //##ModelId=40184C7F0058
	int setLocMode();                              // set local mode
   //##ModelId=40184C7F0059
	int setRemMode();                              // set remote mode
   //##ModelId=40184C7F0062
	int resetMeter();							   // reset meter
	bool reset(){return (bool)resetMeter();};			   // resets the meter

   //##ModelId=40184C7F0063
	int confVoltRng(eVrng Vrng,int sample);        // config voltage range
   //##ModelId=40184C7F0076
	int confResRng(eRrng Rrng,int sample);         // config resistor range
   //##ModelId=40184C7F008A
	int confIRng(eIrng Irng,int sample);           // config current range
   //##ModelId=40184C7F0095
	int readMeter(double &result);                 // read back meter value	
   //##ModelId=40184C7F00A8
	int getMin(double &Min);                       // get min value from aver
   //##ModelId=40184C7F00B3
	int getMax(double &Max);                       // get max value from aver
   //##ModelId=40184C7F00BD
	int getAver(double &Aver);                     // get aver value from aver
   //##ModelId=40184C7F00C7
	int getVoltRng(double &Vrng);				   // get voltage range
   //##ModelId=40184C7F00D1
	int getVoltRes(double &Vres);				   // get voltage resolution
   //##ModelId=40184C7F00DC
	int getResRng(double &Rrng);                   // get resistance range
   //##ModelId=40184C7F00E6
	int getResRes(double &Rres);                   // get resistor resolution
   //##ModelId=40184C7F010D
	int getNPLC(eMode mode, double &nplc);         // get number power line cycle
   //##ModelId=40184C7F0121
	int getTrigDel(double &delay);                 // get trigger delay
   //##ModelId=40184C7F012B
	int setVoltRng(double Vrng);                   // set voltage range
   //##ModelId=40184C7F0135
	int setVoltRes(double Vres);                   // set voltage resolution
    //##ModelId=40184C7F0167
	int setIRes(double Vres);                      // set current resolution
   //##ModelId=40184C7F013F
	int setResRng(double Rrng);                    // set resistor range
   //##ModelId=40184C7F0149
	int setResRes(double Rres);                    // set resistor resolution
   //##ModelId=40184C7F0154
	int setIRng(double Irng){return 0;};                      // set current range
   //##ModelId=40184C7F0171
	int setNPLC(eMode mode, double nplc);           // set number power line cycle
   //##ModelId=40184C7F017D
	int setWireMode(eWire wire);                   // set wire mode (2wire,4wire)
   //##ModelId=40184C7F0190
    int setAutoZero(eAutoZero autoZero);                 // enable/disable Autozero
   //##ModelId=40184C7F019A
	int setTrigDel(double delay);                  // set trigger delay

   //##ModelId=403A4A1F03BE
	bool dmdInit( bool utTest = false );

   //##ModelId=403A4A1F03DD
    int dmdVoltConfig();
   //##ModelId=403A4A200014
    int dmdFResConfig();

   //##ModelId=40184C7F01A4
    double measVoltFH()
   {
       double result;
       readMeter(result);
       return result;
   }
   //##ModelId=40184C7F01A5
    double measRes()
   {
       double result = 0.0;
       readMeter(result);
       return result;
   }
   
   int setInputImpedance(double  resistance);


    // This group of functions as added as part of the DMM GPIB project, SPR 148444.
    void displayOff(bool off, std::string message);
    bool usingRearTerminals();

  protected:

};   // end class CSCHP34401AMeter_internal


// This is the public interface class for the 34401A meter.
// It mainly consists of wrappers that call the internal 34401A class.
// The wrapper class was created to avoid changing the client code when
// CSCHP34401AMeter_internal was converted to a singleton.
//
// Most of the wrappers are implemented as inline functions here in the header
// file (in the class definition), since they're trivial.  To keep things
// sane, wrapper functions have the SAME NAME as the corresponding function in
// the internal meter class.
//
// There are a few functions which are not straightforward wrappers; for
// example, the constructor, because it must handle the translation from
// singleton to ordinary object.
class CSCHP34401AMeter : public CSCDMMInterface
{

  private:
    CSCHP34401AMeter_internal *m_internal_meter;

  public:
    static constexpr const double DMM_NO_VALUE = -112345.0;

    CSCHP34401AMeter(ePort portNum = port0);           // constructor

	~CSCHP34401AMeter() { };			       // destructor
	private:
	int writePort(const char *strCmd)
        { return(m_internal_meter -> writePort(strCmd)); }

	int readPort(char *strReponse,int iMax,
		     bool forceHwRead, const char *simvalue )       // read back response from instrument
        { return(m_internal_meter -> readPort(strReponse, iMax, forceHwRead, simvalue )); }

	public:

	void flushInputStack ( )
        { m_internal_meter -> flushInputStack(); }
	void useInputStack ( bool useIt )
        { m_internal_meter -> useInputStack(useIt); }
	bool isUingInputStack ( )
        { return(m_internal_meter -> isUingInputStack()); }
	bool onOutputWaitForEndOfCmd ( bool waitForEndOfCmd )
        { return(m_internal_meter -> onOutputWaitForEndOfCmd(waitForEndOfCmd)); }
	bool isOnOutputWaitForEndOfCmdOn ( )
        { return(m_internal_meter -> isOnOutputWaitForEndOfCmdOn()); }
	int  setReadTimeOut ( int timeOut )
        { return(m_internal_meter -> setReadTimeOut(timeOut)); }
	int  getReadTimeOut (  )
        { return(m_internal_meter -> getReadTimeOut()); }
	
	bool isDMMAvailable()
        { return(m_internal_meter -> isDMMAvailable()); }
	std::string      getDMMInstanceName()
        { return(m_internal_meter -> getDMMInstanceName()); }

	int getMeterID(char *id, int size)
        { return(m_internal_meter -> getMeterID(id, size)); }
	int getErrorCode(char *eCode, int size)
        { return(m_internal_meter -> getErrorCode(eCode, size)); }
	int clrError()
        { return(m_internal_meter -> clrError()); }
	int setLocMode()
        { return(m_internal_meter -> setLocMode()); }
	int setRemMode()
        { return(m_internal_meter -> setRemMode()); }
	int resetMeter()
        { return(m_internal_meter -> resetMeter()); }
	bool reset()
        { return(m_internal_meter -> resetMeter()); }

	int confVoltRng(eVrng Vrng,int sample)
        { return(m_internal_meter -> confVoltRng(Vrng, sample)); }
	int confResRng(eRrng Rrng,int sample)
        { return(m_internal_meter -> confResRng(Rrng, sample)); }
	int confIRng(eIrng Irng,int sample)
        { return(m_internal_meter -> confIRng(Irng, sample)); }
	int readMeter(double &result)
        { return(m_internal_meter -> readMeter(result)); }
	int getMin(double &Min)
        { return(m_internal_meter -> getMin(Min)); }
	int getMax(double &Max)
        { return(m_internal_meter -> getMax(Max)); }
	int getAver(double &Aver)
        { return(m_internal_meter -> getAver(Aver)); }
	int getVoltRng(double &Vrng)
        { return(m_internal_meter -> getVoltRng(Vrng)); }
	int getVoltRes(double &Vres)
        { return(m_internal_meter -> getVoltRes(Vres)); }
	int getResRng(double &Rrng)
        { return(m_internal_meter -> getResRng(Rrng)); }
	int getResRes(double &Rres)
        { return(m_internal_meter -> getResRes(Rres)); }
	int getNPLC(eMode mode, double &nplc)
        { return(m_internal_meter -> getNPLC(mode, nplc)); }
	int getTrigDel(double &delay)
        { return(m_internal_meter -> getTrigDel(delay)); }
	int setVoltRng(double Vrng)
        { return(m_internal_meter -> setVoltRng(Vrng)); }
	int setVoltRes(double Vres)
        { return(m_internal_meter -> setVoltRes(Vres)); }
	int setResRng(double Rrng)
        { return(m_internal_meter -> setResRng(Rrng)); }
	int setResRes(double Rres)
        { return(m_internal_meter -> setResRes(Rres)); }
	int setIRng(double Irng)
        { return(m_internal_meter -> setIRng(Irng)); }
	int setIRes(double Ires)
        { return(m_internal_meter -> setIRes(Ires)); }
	int setNPLC(eMode mode, double nplc)
        { return(m_internal_meter -> setNPLC(mode, nplc)); }
	int setWireMode(eWire wire)
        { return(m_internal_meter -> setWireMode(wire)); }
    int setAutoZero(eAutoZero autoZero)
        { return(m_internal_meter -> setAutoZero(autoZero)); }
	int setTrigDel(double delay)
        { return(m_internal_meter -> setTrigDel(delay)); }

	bool dmdInit( bool utTest = false )
        { return(m_internal_meter -> dmdInit(utTest)); }

    int dmdVoltConfig()
        { return(m_internal_meter -> dmdVoltConfig()); }
    int dmdFResConfig()
        { return(m_internal_meter -> dmdFResConfig()); }

    double measVoltFH()
        { return(m_internal_meter -> measVoltFH()); }
    double measRes()
        { return(m_internal_meter -> measRes()); }
   
   void connectToBucket(int module)
        { /* no-op, deprecated */ ; }

   int setInputImpedance(double  resistance)
        { return(m_internal_meter -> setInputImpedance(resistance)); }

   
    // This group of functions as added as part of the DMM GPIB project, SPR 148444.
    void displayOff(bool off, std::string message)
        { m_internal_meter -> displayOff(off, message); }
    bool usingRearTerminals()
        { return(m_internal_meter -> usingRearTerminals()); }

  protected:

};   // CSCHP34401AMeter


#endif // _CSCHP34401AMeter_h_
