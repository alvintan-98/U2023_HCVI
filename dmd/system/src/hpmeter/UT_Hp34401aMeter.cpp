#include <iostream>
#include <string>

#include "CSCHP34401AMeter.h"
#if defined (INCLUDE_AGILENTMETER)	// is defined in makefile if USE_AGILENTMETER=1
#include "CSC34410AMeter.h"
#endif
#include <math.h>

using namespace std;

struct DmmCmd {
    char *cmdStr;
    char *expectedResponse;
};


class StrCmd {
public :
    StrCmd ( const std::string& cmd ) : m_strCmd ( cmd ) {

	size_t index = m_strCmd.find ( '\n' );
	if ( index != std::string::npos ) {
	    m_strCmd.erase ( index, 1 );
	}
    }

    friend std::ostream& operator<<( std::ostream& os, 
				     const StrCmd& cmd );
private:
    StrCmd ( );
    std::string m_strCmd;
};

std::ostream& operator<<( std::ostream& os, const StrCmd& cmd )
{
    os << cmd.m_strCmd;
    return os;
}

template<typename T1, typename T2>
void displayError ( const std::string& cmd,
		    const T1&  expect, 
		    const T2& actual)
{
    
    cout << "*** Fail " << StrCmd ( cmd  )
	 << " expected " << expect << " read " << actual << endl;
}

template<typename T1, typename T2>
void displayPass ( const std::string& cmd,
		    const T1&  expect, 
		    const T2& actual)
{
    
    cout << "Pass " << StrCmd ( cmd  )
	 << " expected " << expect << " read " << actual << endl;
}

void checkResult ( const std::string cmd,
		   double expect, 
		   double actual, 
		   double delta,
		   bool& testPassed )
{
    if ( fabs ( expect - actual ) > delta ) {
	displayError ( cmd, expect, actual );
	testPassed = false;
    } else {
	displayPass ( cmd, expect, actual );
    }
}

bool writeCmd ( char* strCmd, 
		CSCHP34401AMeter& ut_Meter,
		bool& testPassed )
{
    if ( ut_Meter.writePort (strCmd ) <= 0 ) {
	testPassed = false;
	cout << "*** Fail writting commnad " 
	     << StrCmd ( strCmd ) << " timed out " << endl;
	return false;
    }

    return true;
}

void checkResult ( const std::string cmd,
		   std::string expect, 
		   std::string actual, 
		   bool& testPassed )
{
    if ( expect != actual ) {
	displayError ( cmd, expect, actual );
	testPassed = false;
    } else {
	displayPass ( cmd, expect, actual );
    }
}

bool checkDmmId ( CSCHP34401AMeter& ut_Meter )
{
    bool testPassed = true;

    const static int imax = 100;
    char readBuf[100];
    char *idn = "HEWLETT-PACKARD,34401A";

    ut_Meter.getMeterID(readBuf,imax);

    readBuf[ strlen ( idn ) ] = '\0';
    if ( strcmp(idn, readBuf ) != 0 ) {
	cout << "Dmm Id failed. Expected " << idn 
	     << "Read " << readBuf << endl;
    } else {
	cout << "Meter id = " << readBuf << endl;
    }

    return testPassed;
}

void checkFunctionCalls (  CSCHP34401AMeter& ut_Meter,
			   bool& testPassed)
{
    const static int imax = 100;
    char readBuf[100];

    double dValue;
    eMode mode;
    double nplc;

    double epsilon = 1e-8;

    if ( ut_Meter.clrError() <= 0 ) testPassed = false;
    
    if ( ut_Meter.setLocMode() <= 0 ) testPassed = false;
    if ( ut_Meter.setRemMode() <= 0 ) testPassed = false;
    if ( ut_Meter.resetMeter() <= 0 ) testPassed = false;

    ut_Meter.confVoltRng( hundredMiliVolt, 5);   
    ut_Meter.getMeterConf( readBuf, imax );
    checkResult ( "getMeterConf", "\"VOLT +1.000000E-01,+1.000000E-07\"",
		  readBuf, testPassed );

    ut_Meter.getVoltRng(dValue);
    checkResult ( "getVoltRng", 1e-1, dValue, epsilon, testPassed );
    ut_Meter.getVoltRes(dValue);   
    checkResult ( "getVoltRes", 1e-7, dValue, epsilon, testPassed );

    ut_Meter.confResRng( tenOhm, 10 );   
    ut_Meter.getMeterConf( readBuf, imax );
    checkResult ( "getMeterConf", "\"FRES +1.000000E+02,+1.000000E-04\"",
		  readBuf, testPassed );

    ut_Meter.getResRng(dValue);   
    checkResult ( "getVoltRes", 1e2, dValue, epsilon, testPassed );
    ut_Meter.getResRes(dValue);   
    checkResult ( "getVoltRes", 1e-4, dValue, epsilon, testPassed );

    ut_Meter.confIRng( tenMiliAmp, 1);   
    ut_Meter.getMeterConf( readBuf, imax );
    checkResult ( "getMeterConf", "\"CURR +1.000000E-02,+1.000000E-08\"",
		  readBuf, testPassed );

    ut_Meter.getIRng(dValue);   
    checkResult ( "getVoltRes", 1e-2, dValue, epsilon, testPassed );
    ut_Meter.getIRes(dValue);   
    checkResult ( "getVoltRes", 1e-8, dValue, epsilon, testPassed );

    ut_Meter.getMin(dValue);   
    checkResult ( "getMin", 0, dValue, epsilon, testPassed );
    ut_Meter.getMax(dValue);   
    checkResult ( "getMax", 0, dValue, epsilon, testPassed );
    ut_Meter.getAver(dValue);   
    checkResult ( "getAver", 0, dValue, epsilon, testPassed );
    ut_Meter.getNPLC( mode, nplc);   

    if ( ut_Meter.setVoltRng(5.0) <= 0 ) testPassed = false;   
    if ( ut_Meter.setVoltRes(0.003) <= 0 ) testPassed = false;
    if ( ut_Meter.setResRng(1000) <= 0 ) testPassed = false;
    if ( ut_Meter.setResRes(0.003) <= 0 ) testPassed = false;

    if ( ut_Meter.setWireMode(two_Wire) <= 0 ) testPassed = false;
    if  ( ut_Meter.setAutoZero(AUTO_ZERO_OFF) <= 0 ) testPassed = false;
    if ( ut_Meter.setAutoZero(AUTO_ZERO_ON) <= 0 ) testPassed = false;
    if ( ut_Meter.setAutoZero(AUTO_ZERO_ONCE) <= 0 ) testPassed = false;

    if ( ut_Meter.setTrigDel( 3e-3) <= 0 ) testPassed = false;
    ut_Meter.getTrigDel(dValue);   
    checkResult ( "getTrigDel", 3e-3, dValue, epsilon, testPassed );
   
    bool inUtTest = true;
    if ( false == ut_Meter.dmdInit( inUtTest ) ) testPassed = false;

    ut_Meter.dmdVoltConfig();   
    ut_Meter.getMeterConf( readBuf, imax );
    checkResult ( "getMeterConf", "\"VOLT +1.000000E+01,+1.000000E-05\"",
		  readBuf, testPassed );

    dValue = ut_Meter.measVoltFH ( );

    ut_Meter.dmdFResConfig();
    ut_Meter.getMeterConf( readBuf, imax );
    checkResult ( "getMeterConf", "\"FRES +1.000000E+07,+3.000000E+00\"",
		  readBuf, testPassed );
   
    ut_Meter.dmdFResConfig_DPS_HiLoad();
    ut_Meter.getMeterConf( readBuf, imax );
    checkResult ( "getMeterConf", "\"FRES +1.000000E+05,+3.000000E-02\"",
		  readBuf, testPassed );

    ut_Meter.dmdFResConfig_DPS_LowLoad();
    ut_Meter.getMeterConf( readBuf, imax );
    checkResult ( "getMeterConf", "\"FRES +1.000000E+02,+1.000000E-02\"",
		  readBuf, testPassed );

    ut_Meter.getErrorCode( readBuf, imax );
    checkResult ( "getMeterConf", "+0,\"No error\"",
		  readBuf, testPassed );
    
}

bool checkCmds ( CSCHP34401AMeter& ut_Meter,
		 DmmCmd* dmmCmd,
		 bool testPassed,
		 bool testConfig = false)
{
    const static int imax = 100;
    char readBuf[100];

    for ( ; dmmCmd->cmdStr ; ++dmmCmd ) {

	if ( writeCmd ( dmmCmd->cmdStr, ut_Meter, testPassed  ) == false ) {
	    continue;
	}

	if ( dmmCmd->expectedResponse != 0 ) {

	    if ( testConfig && 
		 ( writeCmd ( "CONF?\n", ut_Meter, testPassed ) == false ) ) {

		ut_Meter.readPort( readBuf,  imax, false, "" );
		checkResult ( dmmCmd->cmdStr, dmmCmd->expectedResponse, 
			      readBuf, testPassed );
	    }
	}
    }
    return true;
}


void checkMeasureCmds ( CSCHP34401AMeter& ut_Meter,
			bool& testPassed)
{
    const static int imax = 100;
    char readBuf[100];

    char* measureCmds[ ] = {
	"MEAS:VOLT:DC? MAX, DEF\n",
	"MEAS:VOLT:DC:RAT? MIN, MAX\n",
	"MEAS:VOLT:AC? MAX, MIN\n",
	"MEAS:CURRENT:DC? MAX, MIN\n",
	"MEAS:CURRENT:AC? MAX, MIN\n",
	"MEAS:RES? MAX, MIN\n",
	"MEAS:FRES? MAX, MIN\n",
	"MEAS:FREQ? MAX, MIN\n",
	"MEAS:PER? MAX, MIN\n",
	"MEAS:CONT?\n",
	"MEAS:DIOD?\n",
	0
    };

    for ( char** cmd = &measureCmds[ 0 ]; *cmd; ++cmd ) {

	if ( writeCmd ( *cmd, ut_Meter, testPassed ) == false ) {
	    continue;
	}

	readBuf[ 0 ] = 0;
	int result = ut_Meter.readPort( readBuf,  imax, false, "" );

	if ( result <= 0 ) { 
	    displayError ( *cmd, "", readBuf );
	    testPassed = false;
	} else {
	    displayPass ( *cmd, "" , readBuf );
	}
    }
}

void checkSysCmds ( CSCHP34401AMeter& ut_Meter, 
		    bool& testPassed)
{
    DmmCmd systemCmds[ ] = {
	{ "*RST\n", 0 },
	{ "DISP OFF\n", 0 },
	{ "DISP?\n", "0" },
	{ "DISP ON\n", 0 },
	{ "DISP?\n", "1" },
	{ "DISP:TEXT:CLE\n", 0 },
	{ "SYST:BEEP\n", 0 },
	{ "SYST:BEEP:STAT OFF\n", 0 },
	{ "SYST:BEEP:STAT?\n", "0" },
	{ "SYST:BEEP:STAT ON\n", 0 },
	{ "SYST:ERR?\n", "+0,\"No error\"" },
	{ "SYST:VERS?\n", "1991.0" },
	{ "DATA:POIN?\n", "+0" },
	{ "*ESE?\n", "+0" },
	{ "*ESR?\n", "+0" },
	{ "*OPC?\n", "1" },
	{ "*PSC?\n", "1" },
	{ "*SRE?\n", "+0" },
	{ "*STB?\n", "+0" },
	{ 0, 0 }
    };

    checkCmds ( ut_Meter, &systemCmds[ 0 ], testPassed );

}



void checkConfigCmds ( CSCHP34401AMeter& ut_Meter,
		       bool& testPassed)
{

    DmmCmd cnfgCmds[ ] = {
	{"CONF:VOLT:DC MAX, DEF\n", "\"VOLT +1.000000E+03,+1.000000E-03\""},
	{"CONF:VOLT:DC:RAT MIN, MAX\n", "\"VOLT:RAT +1.000000E-01,+1.000000E-05\""},
	{"CONF:VOLT:AC MAX, MIN\n", "\"VOLT:AC +1.000000E+03,+1.000000E-03\""},
	{"CONF:CURRENT:DC MAX, MIN\n", "\"CURR +3.000000E+00,+9.000000E-07\""},
	{"CONF:CURRENT:AC MAX, MIN\n", "\"CURR:AC +3.000000E+00,+3.000000E-06\""},
	{"CONF:RES MAX, MIN\n", "\"RES +1.000000E+08,+3.000000E+01\""},
	{"CONF:FRES MAX, MIN\n", "\"FRES +1.000000E+08,+3.000000E+01\""},
	{"CONF:FREQ MAX, MIN\n", "\"FREQ +3.000000E+00,+3.000000E-06\""},
	{"CONF:PER MAX, MIN\n", "\"PER +3.333330E-01,+3.333330E-07\""},
	{"CONF:CONT\n", "\"CONT\""},
	{"CONF:DIOD\n", "\"DIOD\""},
	{0, 0}
    };


    checkCmds ( ut_Meter, &cnfgCmds[ 0 ], testPassed, true );

}

void checkSenseCmds ( CSCHP34401AMeter& ut_Meter,
		      bool& testPassed)
{

    DmmCmd senseCmds[ ] = {
	{"SENS:VOLT:DC:RANG MIN\n", 0},
	{"SENS:VOLT:DC:RANG?\n", "+1.00000000E-01"},
	{"SENS:VOLT:AC:RANG MAX\n", 0},
	{"SENS:VOLT:AC:RANG?\n", "+1.00000000E+03"},
	{"SENS:CURR:DC:RANG MIN\n", 0},
	{"SENS:CURR:DC:RANG?\n", "+1.00000000E-02"},
	{"SENS:CURR:AC:RANG MIN\n", 0},
	{"SENS:CURR:AC:RANG? MAX\n", "+3.00000000E+00"},
	{"SENS:RES:RANG MIN\n", 0},
	{"SENS:RES:RANG? MIN\n", "+1.00000000E+02"},
	{"SENS:FRES:RANG MAX\n", 0},
	{"SENS:FRES:RANG? MAX\n", "+1.00000000E+08"},
	{"SENS:FREQ:VOLT:RANG MIN\n", 0},
	{"SENS:FREQ:VOLT:RANG? MAX\n", "+1.00000000E+03"},
	{"SENS:PER:VOLT:RANG MAX\n", 0},
	{"SENS:PER:VOLT:RANG? MIN\n", "+1.00000000E-01"},

	{"SENS:VOLT:DC:RANG:AUTO OFF\n", 0},
	{"SENS:VOLT:DC:RANG:AUTO?\n", "0"},
	{"SENS:VOLT:AC:RANG:AUTO OFF\n", 0},
	{"SENS:VOLT:AC:RANG:AUTO?\n", "0"},
	{"SENS:CURR:DC:RANG:AUTO ON\n", 0},
	{"SENS:CURR:DC:RANG:AUTO?\n", "1"},
	{"SENS:CURR:AC:RANG:AUTO OFF\n", 0},
	{"SENS:CURR:AC:RANG:AUTO?\n", "0"},
	{"SENS:RES:RANG:AUTO ON\n", 0},
	{"SENS:RES:RANG:AUTO?\n", "1"},
	{"SENS:FRES:RANG:AUTO ON\n", 0},
	{"SENS:FRES:RANG:AUTO?\n", "1"},
	{"SENS:FREQ:VOLT:RANG:AUTO ON\n", 0},
	{"SENS:FREQ:VOLT:RANG:AUTO?\n", "1"},
	{"SENS:PER:VOLT:RANG:AUTO OFF\n", 0},
	{"SENS:PER:VOLT:RANG:AUTO?\n", "0"},

	{"SENS:VOLT:DC:RES MIN\n", 0},
	{"SENS:VOLT:DC:RES?\n", "+3.00000000E-08"},
	{"SENS:VOLT:AC:RES MAX\n", 0},
	{"SENS:VOLT:AC:RES?\n", "+9.99999900E-02"},
	{"SENS:CURR:DC:RES MIN\n", 0},
	{"SENS:CURR:DC:RES?\n", "+3.00000000E-09"},
	{"SENS:CURR:AC:RES MIN\n", 0},
	{"SENS:CURR:AC:RES? MAX\n", "+1.00000000E-04"},
	{"SENS:RES:RES MIN\n", 0},
	{"SENS:RES:RES? MIN\n", "+3.00000000E+01"},
	{"SENS:FRES:RES MIN\n", 0},
	{"SENS:FRES:RES? MAX\n", "+1.00000000E+04"},

	{"SENS:VOLT:DC:NPLC 0.02\n", 0},
	{"SENS:VOLT:DC:NPLC?\n", "+2.00000000E-02"},
	{"SENS:CURR:DC:NPLC 0.2\n", 0},
	{"SENS:CURR:DC:NPLC?\n", "+2.00000000E-01"},
	{"SENS:RES:NPLC 1\n", 0},
	{"SENS:RES:NPLC? MIN\n", "+2.00000000E-02"},
	{"SENS:FRES:NPLC 100\n", 0},
	{"SENS:FRES:NPLC?\n", "+1.00000000E+02"},

	{"SENS:FREQ:APER 1\n", 0},
	{"SENS:FREQ:APER?\n", "+1.00000000E+00"},
	{"SENS:PER:APER MAX\n", 0},
	{"SENS:PER:APER?\n", "+1.00000000E+00"},

	{"SENS:DET:BAND 200\n", 0},
	{"SENS:DET:BAND?\n", "+2.00000000E+02"},

	{"SENS:ZERO:AUTO OFF\n", 0},
	{"SENS:ZERO:AUTO?\n", "0"},

	{"INP:IMP:AUTO OFF\n", 0},
	{"INP:IMP:AUTO?\n", "0"},

	{ 0, 0}
    };


    checkCmds ( ut_Meter, &senseCmds[ 0 ], testPassed );

}

void checkTestCmd (  CSCHP34401AMeter& ut_Meter,
		      bool& testPassed)
{
    const int imax = 100;
    char readBuf[imax];

    char* strCmd = "*TST?\n";

    int oldTimeOut = ut_Meter.setReadTimeOut ( 1000000 );

    if ( writeCmd ( strCmd, ut_Meter, testPassed ) ) {
	ut_Meter.readPort( readBuf,  imax, false, "" );
	checkResult ( strCmd, "+0", readBuf, testPassed );
    }

    ut_Meter.setReadTimeOut ( oldTimeOut );
}

int main (int argc, char *argv[])
{
    /*
    ViStatus retStatus;
    int retValue;
    char strRst[100];
    int imax = 100 ;
    bool usbConn = true; 
   */

    char *testerMode;


    bool testPassed = true;


    testerMode = getenv("DMD_TESTER_MODE");
    if (testerMode == NULL)
	{
	    cerr << "Please set up your DMD_TESTER_MODE.\n";
	    exit(0);
	} 
    cout << "env var DMM_TESTR_MODE= " << testerMode << endl;

    if (strcmp(testerMode,"online") == 0) {

  /*  Temporary commented out for usb device ...  
    
      CSC34410AMeter *usb_Meter = new CSC34410AMeter;
      retStatus = usb_Meter->openPort();
      if (retStatus < VI_SUCCESS)
      {
        cout << "USB meter connection not detected!!!\n";
        delete usb_Meter;
        usbConn = false; 
      }
     
      if (usbConn) // USB connection
      {
       usb_Meter->getMeterID(strRst);
       cout << "Meter ID = " << strRst << endl; 
       usb_Meter->closePort();
       delete usb_Meter;
      }
      else
      {
        CSCHP34401AMeter *rs232_Meter = new CSCHP34401AMeter;
        retValue =   rs232_Meter->getMeterID(strRst,imax);
        if (retValue == -1)
        {
         cout << "RS232 meter connection not detected!!!\n";
         delete rs232_Meter;
         exit(0);
        }
        rs232_Meter->getMeterID(strRst,imax);
        cout << "Meter ID = " << strRst << endl;
        delete rs232_Meter;
      }

  */
	CSCHP34401AMeter ut_Meter;

	checkDmmId ( ut_Meter );

	checkFunctionCalls ( ut_Meter, testPassed );

	checkSysCmds ( ut_Meter, testPassed );

	checkConfigCmds ( ut_Meter, testPassed );

	checkSenseCmds ( ut_Meter, testPassed );

	checkMeasureCmds ( ut_Meter, testPassed );

	checkTestCmd ( ut_Meter, testPassed );

	ut_Meter.dmdInit ( );
    }

    cout << " test HP34401A meter  " 
	 << ( testPassed ? "***PASS***" : "***Fail***" ) 
	 << endl;

    return( testPassed ? 0 : 1);
}
