//
// Copyright (c) 2002 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Device Test Object wrapper class
//
// A Device Test Object represents the information used to execute a device 
// test with a test program.  The Device Test Object is a wrapper class for 
// other objects, and it is used to encode the relationships of the other 
// objects to one another.
//
// Several Device Test Object components are used exclusively with 
// Test Program Sequences; both Test Program Sequences and Simple Test Programs 
// use others.
//
// The objects used by all Test Programs are:
// ﾷ	Data Log
// ﾷ	Pin Map
// ﾷ	Sites
//
// The objects used exclusively by Test Program Sequences are:
// ﾷ	Sequence
// ﾷ	Parameters
// ﾷ	Limits
//
// The Device Test Object maintains the "sites" relationship between PinMaps, and DataLog entries.  
// Sites are placeholders for devices that are tested in parallel.  
// Sites can be enabled and disabled.
//
// For Test Program Sequences, the device test object contains a list of test 
// function names (sequence).  For every test function in the sequence, a list of 
// parameter objects, and a list of limit objects exist.  Each function within the 
// sequence can be separately enabled or disabled for execution.
//
// A test functions parameter list is used to pass information through to an 
// instrument driver.  It allows the same test function to be re-used with 
// slightly different conditions.  
//---------------------------------------------------------------------------

//************************************************************************/
//* includes under #ifndef WIN32 //added for porting to ASLX 
//************************************************************************/
#ifndef WIN32 //added for porting to ASLX

#include <stdio.h>
#include <stdarg.h> 
#include <string> 
#include <math.h>

#include <climits>

#else

#include <float.h>

#define isnan _isnan

#endif // WIN32 //added for porting to ASLX

#include "SystemInit.h"
#ifndef   WIN32
#include "InitTester.h"
#endif /* WIN32 */

#define TEST_FUNC_BIT       22  // Bits 0-21 are test number, 22-31 are test function number.
#define TEST_FUNC_MASK      0xFFC00000
#define TEST_NUMBER_MASK    0x003FFFFF

#ifndef  TR_NO_FLOAT
#define  TR_NO_FLOAT        8.589934592e9 //From ltx_mtp/mtplib/evx_typedefs.hxx
#endif

static void MakeFloatString(double value, char * buf)
{
    double absValue = value;
    if (absValue < 0.0)
        absValue = - absValue;
    if (value == NOLIMIT)
        sprintf(buf,"%s", "******");
    else if ((absValue > 1.0e-5 && absValue < 1.0e+6) || value == 0.0)
        sprintf (buf, "%10.5lf", value);
	else
        sprintf (buf, "%10.5le", value);
}

static void MakeValueString(double value, STI_UNITS units, char * valueString)
{
    if (value == NOLIMIT)
        MakeFloatString (value, valueString);
    else
    {
		value = StiUnitConvert::ConvertToUser(value, units);
        double epsilon = 0.005;
	unsigned int ival;
	unsigned short sval;

        if (value < 0)
            epsilon = - 0.005;

        switch (units)
        {
        case U_SEPARATOR:
            sprintf(valueString, "%s", "_____________");
            break;
        case U_INT:
	    ival = (unsigned int)(value + epsilon);
            sprintf(valueString, "%d", ival);
            break;
        case U_HEX16:
	    sval = (unsigned short)(value + epsilon);
            sprintf(valueString, "0x%04X", sval);
            break;
        case U_HEX32:
	    ival = (unsigned int)(value + epsilon);
            sprintf(valueString, "0x%08X", ival);
            break;
        case U_BOOL:
            sprintf(valueString, "%s", "FALSE");
            if (value)
				sprintf(valueString, "%s", "TRUE");
            break;
        case U_OC:
			sprintf(valueString, "%s", "OPENED");
            if (value)
				sprintf(valueString, "%s", "CLOSED");
            break;
        case U_CO:
			sprintf(valueString, "%s", "CLOSED");
            if (value)
                sprintf(valueString, "%s", "OPENED");
            break;
        default:
            MakeFloatString (value,valueString);
            break;
        }
    }
}

//************************************************************************/
//* StiDeviceTestObject class methods definitions under #ifndef WIN32 //added for porting to ASLX
//************************************************************************/

#ifndef   WIN32
// "ExternalDlog" = the Envision datalog pointers have been switched.
// When Enabled, DLog() uses dcv_DlogFunc1, etc., which call DiagCriteria.
// This is not used in Testscape or VisualATE, which do not switch pointers.
void StiDeviceTestObject::EnableExternalDlog (BOOL in) { m_externalDlog = in;}
BOOL StiDeviceTestObject::ExternalDlogEnabled (void) {return m_externalDlog;}
BOOL StiDeviceTestObject::m_externalDlog=FALSE;
#endif /* WIN32 */

void StiDeviceTestObject::EnableFailsOnlyDlog (BOOL in) { m_failsOnlyDlog = in;}

bool StiDeviceTestObject::m_failed = false;
int  StiDeviceTestObject::lastNumber = 1;	
bool StiDeviceTestObject::m_dlogOff=false;
FILE * StiDeviceTestObject::fp = NULL;
BOOL StiDeviceTestObject::m_failsOnlyDlog=FALSE;

#ifndef   WIN32
bool StiDeviceTestObject::m_consoleOut = true;
#endif /* WIN32 */

bool StiDeviceTestObject::m_promptsEnabled=true;
char StiDeviceTestObject::lastTestName[512]="";
StiModeVariableList StiDeviceTestObject::m_modeVarList;  
#ifndef WIN32 /* SysVar's are not used in ASLX */
StiModeVariableList StiDeviceTestObject::m_sysVarList;  
#endif        /* SysVar's are not used in ASLX */
StiModeVariableList StiDeviceTestObject::m_sequenceList;

char StiDeviceTestObject::sysPath[512];
char StiDeviceTestObject::filePath[512];
#if 0 /* obsolete? */
BOOL StiDeviceTestObject::m_isHandlerRunning=FALSE;
#endif /* obsolete? */

void StiDeviceTestObject::DLogSetChansPerSlot (const int channels)
{
	m_failed = false;

        if (m_externalDlog && dcv_DLogSetChansFunc !=NULL)
        {
		(*dcv_DLogSetChansFunc)(channels);
        }
        // This generates runtime message "Limits are not supported under Unix"
        // else
        //         DLogOut(channels);
}

// No slot # parameter.  Does not honor SetFailed()


#if 0 /* obsolete? */
int StiDeviceTestObject::IncTestNumber (void)
{
  if (lastNumber<=0) lastNumber=1; 
  int testINumber = (lastNumber++);
  printf ("Test Number = %d \n", testINumber);
  return testINumber;
}
#endif /* obsolete */

#if 0 /* obsolete? */
const char * StiDeviceTestObject::DLogTestName (const char * testName)
{
  return testName;
/*
  if (*dcv_DlogTitleFunc != NULL) {
  	if (strcmp (testName, lastTestName) != 0) { // New test name write to output and save
  		(*DLogTestTitle)(testName);
  		strcpy (lastTestName, testName);
  	}
  } else {
	return testName;
  }
  return NULL;
*/
}
#endif /* obsolete */

// 20090120 Removed three DLog() overloads with no slot # parameter
// for compatibility with the datalogger slot-summary feature

// dcv_DlogFunc2
// int value and limits, with slot and channel
#ifndef WIN32

BOOL StiDeviceTestObject::DLog (int testINumber, const char * testName, int value, 
			             int min, int max, STI_UNITS units, const char * comment, int slot, int pin, SITES site )
{
    char unitstr[255];
    char pf[4]=" ";
    char maxLimit[255];
    char minLimit[255];
    char valuestr[255];
    char testNumberStr[255];

    MakeValueString(max, units, maxLimit);
    MakeValueString(min, units, minLimit);

    testINumber = SetTestNumber (testINumber);

	if ( min == TR_NO_INT ) {
		sprintf(minLimit, "%s", "*****");
	} else if ( value < min ) {
		pf[0] = 'F';
	}

	if ( max == TR_NO_INT ) {
		sprintf(maxLimit, "%s", "*****");
	}
	else if ( value > max ) {
		pf[0] = 'F';
    }

    if (m_externalDlog && !m_dlogOff && dcv_DlogFunc2)
    {
		bool passed = (*dcv_DlogFunc2)(testINumber, testName, value, min, max, units, comment, pin, slot);
		return passed;
	}

    if (m_externalDlog && !m_dlogOff && wrapper_write_dlog)
	{
		signed int minVal = (min==TR_NO_INT) ?  value-1 : min;
		signed int maxVal = (max==TR_NO_INT) ?  value+1 : max;

		(*wrapper_write_dlog) (value, maxVal, minVal, unitStrings[units], testName, comment, testINumber);
    }
    else
    {
        MakeTestNumberString(testINumber, testNumberStr);
        MakeValueString(value, units, valuestr);
        if (comment == NULL)
            comment = "";  // passing NULL into sprintf cause segmentation fault
        if (value != TR_NO_INT)
            sprintf(unitstr,"%s\t %-45s\t %s %.6s\t %.1s\t %.14s\t%.14s\t%-70.70s\n",
                    testNumberStr ,testName, valuestr, unitStrings[units],pf,minLimit,maxLimit,comment);
        else
            sprintf(unitstr,"%s\t %-45s\t %s\t %.1s\t %.14s\t%.14s\t%-70.70s\n",
                    testNumberStr,testName,"*****",pf,minLimit,maxLimit,comment);
        if (pf[0]=='F' || !m_failsOnlyDlog)
            DLogOut ( unitstr );
    }

    return (pf[0] != 'F');
} // end of long version
#endif

#if 0 /* obsolete? */
void StiDeviceTestObject::SetFailed(SITES site)
{
  m_failed=true;
}
#endif /* obsolete? */

void StiDeviceTestObject::DLogFlush (void)
{
}


#if 0 /* obsolete? */
void StiDeviceTestObject::MultiSiteFunction (MULTI_SERIAL_FUNCTION function, const char* pinMap)
{
}
#endif /* obsolete? */

timeval StiDeviceTestObject::old_time[4]={{0,0},{0,0},{0,0},{0,0}};

double StiDeviceTestObject::GetXTime    (UINT timer)
{

	timeval cb;
	signed int sec,usec;

	double us_passed;

	//cb=clock();
	gettimeofday(&cb, NULL);

	sec=cb.tv_sec-old_time[timer].tv_sec;
	usec=cb.tv_usec-old_time[timer].tv_usec;

	old_time[timer]=cb;
	us_passed=(double)sec+((double)usec)/1000000.0;

	return us_passed;
}

static char QBbuffer[1024];

const char * StiDeviceTestObject::QuestionBox     (const char * message)
{
	cx_write_to_tester(const_cast<char *>(message));
	// SPR 120189:  clear the previous reply from the buffer before asking the
	// next question.
	strcpy(QBbuffer, "");
	cx_read_from_tester(QBbuffer);	
	return QBbuffer;
}

int  StiDeviceTestObject::PromptBox     (const char * message, UINT style)
{
	char buffer[256];
	int returnCode = PBR_YES;
	if (style == PB_OK || style == PB_OKCANCEL)
		returnCode = PBR_OK;
	if (!m_promptsEnabled)
		return returnCode;
	cx_write_to_tester((char *)message);
	switch (style)
	{
	case PB_OK:
		sprintf(buffer, "\n Enter any character to continue:");
//		write_to_tester(buffer);
		cx_read_from_tester(buffer);	
		return  PBR_OK;

	case  PB_YESNO:
		sprintf(buffer, "\n Enter y for YES / n for NO:");
//		write_to_tester(buffer);
		cx_read_from_tester(buffer);
		if (buffer != 0) {
			buffer[0] = tolower(buffer[0]);
		}
		if (strncmp(buffer,"n", 1)==0) return PBR_NO;
		return PBR_YES;

	case PB_OKCANCEL:
		sprintf(buffer, "\n Enter o for OK / c for CANCEL:");
//		write_to_tester(buffer);
		cx_read_from_tester(buffer);
		if (buffer != 0) {
			buffer[0] = tolower(buffer[0]);
		}
		if (strncmp(buffer,"c", 1)==0) return PBR_CANCEL;
		return PBR_OK;

	case PB_YESNOCANCEL:
		sprintf(buffer, "\n Enter y for YES / n for NO / c for CANCEL:");
//		write_to_tester(buffer);
		cx_read_from_tester(buffer);
		if (buffer != 0) {
			buffer[0] = tolower(buffer[0]);
		}
		if (strncmp(buffer,"n", 1)==0) return PBR_NO;
		if (strncmp(buffer,"c", 1)==0) return PBR_CANCEL;
		return PBR_YES;
	}
	return returnCode;
}

void StiDeviceTestObject::EnableTestPrompts (bool in) { m_promptsEnabled = in;}

#ifndef   WIN32
bool StiDeviceTestObject::m_isEmulating = false;
#endif /* WIN32 */
bool StiDeviceTestObject::IsEmulating    (void) {return m_isEmulating;}
void StiDeviceTestObject::SetEmulating   (void) {m_isEmulating = true;}
void StiDeviceTestObject::ResetEmulating (void) {m_isEmulating = false;}

//---------------------------------------------------------------------------
// Test Exec API Mode Variables
//---------------------------------------------------------------------------
// Mode variables:
// For Testscape, these were set in the GUI (or the .chk file)
// For Envision, these are set by the ".var" file.
// For ASLX, these are set directly by the diag from the input parameters.

bool StiDeviceTestObject::ModeVarExists(const char* name)
{
	StiModeVariable *var = m_modeVarList.GetModeVariable(name);
	return (var != NULL);
}


int StiDeviceTestObject::GetModeVarInt(const char* name)
{
	int value;
	StiModeVariable *var = m_modeVarList.GetModeVariable(name);
	if (var && (var->GetType()==MODEV_INT || var->GetType()==MODEV_BOOL))
		value = var->GetIntValue();
	else
		value = 0;
	return value;
}

void StiDeviceTestObject::SetModeVarInt(const char* name, int value)
{
	StiModeVariable *var = m_modeVarList.GetModeVariable(name);
	if (!var) {
		StiModeVariable newVar(name);
		var = m_modeVarList.AddVariable(newVar);
	}
	var->SetIntValue(value);
	var->SetType(MODEV_INT);
}

double StiDeviceTestObject::GetModeVarFloat(const char* name)
{
	double value = INVALID_FLOAT;
	StiModeVariable *var = m_modeVarList.GetModeVariable(name);
	if (var && (var->GetType()==MODEV_FLOAT))
		value = var->GetFloatValue();
	else
		value = INVALID_FLOAT;
	return value;
}

void StiDeviceTestObject::SetModeVarFloat(const char* name, double value)
{
	StiModeVariable *var = m_modeVarList.GetModeVariable(name);
	if (!var) {
		StiModeVariable newVar(name);
		var = m_modeVarList.AddVariable(newVar);
	}
	var->SetFloatValue(value);
	var->SetType(MODEV_FLOAT);
}

const char* StiDeviceTestObject::GetModeVarString(const char* name)
{
	const char *value;
	StiModeVariable *var = m_modeVarList.GetModeVariable(name);
	if (var && (var->GetType()==MODEV_STRING))
		value = var->GetStringValue();
	else
		value = "";
	return value;
}

void StiDeviceTestObject::SetModeVarString(const char* name, const char *value)
{
	StiModeVariable *var = m_modeVarList.GetModeVariable(name);
	if (!var) {
		StiModeVariable newVar(name);
		var = m_modeVarList.AddVariable(newVar);
	}
	var->SetStringValue(value);
	var->SetType(MODEV_STRING);
}

BOOL	StiDeviceTestObject::SetModeVarFile  (const char* name)
{
	return m_modeVarList.LoadList(name);
}

BOOL	StiDeviceTestObject::SetSequenceFile  (const char* name)
{
	return m_sequenceList.LoadList(name,1);
}


BOOL StiDeviceTestObject::TestFunctionEnabled(const char* name) 
{
	StiModeVariable* var;
	var=m_sequenceList.GetModeVariable(name);
	if (var!=NULL)
		if (var->GetType()==MODEV_BOOL)
			return (var->GetIntValue()!=0);
	return FALSE;
}	

void StiDeviceTestObject::SetBin        (int in, SITES site) {}
void StiDeviceTestObject::DisqualifyBin (int in) {}

//---------------------------------------------------------------------------
// Test Exec API Parameters
//---------------------------------------------------------------------------

// Global parameters:
// For Testscape, these were set in the GUI (or the .chk file)
// For Envision and ASLX, Global parameters are another name for ModeVar's

bool        StiDeviceTestObject::GlobalParameterExists   (const char* name) {return ModeVarExists   (name);}
int         StiDeviceTestObject::GetGlobalParameter      (const char* name) {return GetModeVarInt   (name);}
double      StiDeviceTestObject::GetGlobalParameterFloat (const char* name) {return GetModeVarFloat (name);}
const char* StiDeviceTestObject::GetGlobalParameterString(const char* name) {return GetModeVarString(name);}
void        StiDeviceTestObject::SetGlobalParameter      (const char* name, int         value) {return SetModeVarInt   (name, value);}
void        StiDeviceTestObject::SetGlobalParameterFloat (const char* name, double      value) {return SetModeVarFloat (name, value);}
void        StiDeviceTestObject::SetGlobalParameterString(const char* name, const char *value) {return SetModeVarString(name, value);}

// SysVar's
// In Envision, CheckerLoop() reads SysVar's from /opt/ltx_nic/pwrup/user_config
// Examples: SYS_CONFIG_UILB (not used anymore) and MODULATION_SCHEME (??)
#ifndef WIN32 /* SysVar's did not exist in Testscape and are not used in ASLX */
bool        StiDeviceTestObject::SysVarExists   (const char* name) {return ModeVarExists   (name);}
const char* StiDeviceTestObject::GetSysVarString(const char* name) {return GetModeVarString(name);}
bool	    StiDeviceTestObject::SetSysVarFile  (const char* name) {return m_sysVarList.LoadList(name, 0, "CXCFG");}
#endif /* SysVar's are not used in ASLX */

// For Testscape, Parameters were set by the GUI and stored in the ".chk" file.
// For Envision and ASLX, Parameters are another name for ModeVar's
bool        StiDeviceTestObject::ParameterExists   (const char* name) {return ModeVarExists   (name);}
int         StiDeviceTestObject::GetParameter      (const char* name) {return GetModeVarInt   (name);}
const char* StiDeviceTestObject::GetParameterString(const char* name) {return GetModeVarString(name);}


char *StiDeviceTestObject::GetSysPath(const char *fileName, char *buffer)
{
	char dir[512];
	EnvisionGetCalibrationDir(dir);
	sprintf(buffer,"%s%s",dir,fileName);
	return buffer;
}


bool StiDeviceTestObject::UpdateCalibration (UINT slot)
{
	return ::UpdateCalibration(slot);
}


BOOL StiDeviceTestObject::DLog (int testINumber, const char *testName, double value, 
								double min, double max, STI_UNITS units, const char * comment, int slot, int pin, SITES site )
{
	char unitstr[255];
	char pf[4]=" ";
	char maxLimit[255];
	char minLimit[255];
	char valuestr[255];
	char testNumberStr[255];

	MakeValueString(max, units, maxLimit);
	MakeValueString(min, units, minLimit);

	testINumber = SetTestNumber (testINumber);

	if ( min == NOLIMIT )
	{
		sprintf(minLimit,"%s","*****");
		if ( max != NOLIMIT && value > max )
			pf[0] = 'F';
	}
	else if ( max == NOLIMIT )
	{
		sprintf(maxLimit,"%s","*****");
		if ( value < min )
			pf[0] = 'F';
	}
	else if (value > max || value < min || isnan(value)) {
		pf[0]='F';
	}

	if (m_externalDlog && !m_dlogOff && dcv_DlogFunc1)
	{
		double minVal = (min == NOLIMIT) ? TR_NO_FLOAT : min;
		double maxVal = (max == NOLIMIT) ? TR_NO_FLOAT : max;

		bool passed = (*dcv_DlogFunc1)(testINumber, testName, value, minVal, maxVal, units, comment, pin, slot);
		return passed;
	}

	if (m_externalDlog && !m_dlogOff && wrapper_write_dlog)
	{
		double minVal = (min == NOLIMIT) ? value-1 : min;
		double maxVal = (max == NOLIMIT) ? value+1 : max;

		(*wrapper_write_dlog) (value, maxVal, minVal, unitStrings[units], testName, comment, testINumber);
	}
	else
	{
		MakeTestNumberString(testINumber, testNumberStr);
		MakeValueString(value, units, valuestr);
		if (comment == NULL)
			comment = "";  // passing NULL into sprintf cause segmentation fault
		if (value != NOLIMIT)
			sprintf(unitstr,"%s\t %-45s\t %s %.6s\t %.1s\t %.14s\t%.14s\t%-70.70s\n",
			testNumberStr ,testName, valuestr, unitStrings[units],pf,minLimit,maxLimit,comment);
		else
			sprintf(unitstr,"%s\t %-45s\t %s\t %.1s\t %.14s\t%.14s\t%-70.70s\n",
			testNumberStr,testName,"*****",pf,minLimit,maxLimit,comment);
		if (pf[0]=='F' || !m_failsOnlyDlog)
			DLogOut ( unitstr );
	}

	return (pf[0] != 'F');
} 

#if 0 /* obsolete? */
BOOL StiDeviceTestObject::DLog (int testINumber, const char * testName, const char * comment, SITES site )
{
	if (m_externalDlog && (dcv_DLogMessageFunc !=NULL))
	{
		SetTestNumber(testINumber); // Increments but doesn't use it
		DLogTestMessage(1, "%s%s%s",
			(testName                                        ) ? testName : "",
			(testName && testName[0] && comment && comment[0]) ? ":"      : "",
			(                           comment              ) ? comment  : "");
		return TRUE;
	}
	else
	{
		return DLog(testINumber, testName, TR_NO_INT, TR_NO_INT, TR_NO_INT, U_INT, comment, -1, -1, site );
	}
}
#endif /* obsolete */

#if 0 /* obsolete? */
	// DLog(6 parameters) no value, no limits.
BOOL StiDeviceTestObject::DLog (int testINumber, const char * testName, const char * comment, int slot, int pin, SITES site )
{

	char unitstr[255];
	char pf[4]=" "; // default to pass
	bool fail; 
	char testNumberStr[255];

	testINumber = SetTestNumber (testINumber);

	MakeTestNumberString(testINumber, testNumberStr);

	if (m_externalDlog && !m_dlogOff && wrapper_write_dlog)
	{  
		if (dcv_DlogFunc3!=NULL) { 
			(*dcv_DlogFunc3)(testINumber, testName, TR_NO_FLOAT, U_NULL, m_failed, comment, pin, slot);	  
	}else	// do envision dlog
		if (m_failed)
			(*wrapper_write_dlog) (1, 0, 0, NULL, testName, comment, testINumber);
		else
			(*wrapper_write_dlog) (1, 2, 0, NULL, testName, comment, testINumber);
				
	}
	else
	{
		if (comment == NULL)
			comment = "";  // passing NULL into sprintf cause segmentation fault
		if (m_failed)	
			pf[0] = 'F';
		sprintf(unitstr,"%s\t %-45s\t \t \t %s\t\t%-70.70s\n", testNumberStr,testName,pf,comment);
		DLogOut ( unitstr );
	}
	fail=m_failed;
	m_failed=false;

	return !fail;
}
#endif /* obsolete? */

int StiDeviceTestObject::SetTestNumber (int testINumber)
{

	// Here because is some cases checkers using AUTONUM failed to make an initial call to
	// achieve an initial value for lastNumber.
	//  if (lastNumber<=0) lastNumber=1;       //not needed for now, lastnumber init'd to 0 in testtitle

	if (testINumber == TR_NO_INT) {
		; // Test number does not incr
	} else if (testINumber >= 0) {
		lastNumber = testINumber;
		// BJH	lastNumber--;
	} else if (testINumber < 0) {
		lastNumber += abs(testINumber);
	}

	// BJH  lastNumber++;
	//printf ("Test Number = %d \n", lastNumber);
	return lastNumber;
}

char * StiDeviceTestObject::MakeTestNumberString(int testINumber, char * buf)
{
	int test1, test2;
	test1=((testINumber & TEST_FUNC_MASK) >> TEST_FUNC_BIT);
	test2=(testINumber & TEST_NUMBER_MASK);
	if (test1!=0)
		sprintf(buf,"%d.%d",test1,test2);
	else
		sprintf(buf,"%d",test2);
	return buf;
}

void StiDeviceTestObject::DLogOut(const char * out)
{
	if (m_dlogOff) return; 
	if (fp)
	{
		fprintf(fp, out);
		if (m_consoleOut)
			cx_write_to_tester(const_cast<char *>(out));
	}
	else
		cx_write_to_tester(const_cast<char *>(out));
}

void StiDeviceTestObject::DLogMode (DLOG_MODE mode, UINT filter) 
{
	m_dlogOff=(mode==DLOG_MODE_OFF); 
}

void StiDeviceTestObject::SetFile (FILE * file)
{
	fp=file;
}

#if 0 /* obsolete? */
void StiDeviceTestObject::DLog (int testINumber)
{
	SetTestNumber (testINumber);

#endif /* obsolete? */

#if 0 /* obsolete? */
	// DLog(8 parameters) a double, with no limits.
	// Replaced by 10-parameter version (below) with both limits = TR_NO_FLOAT.
BOOL StiDeviceTestObject::DLog (int testINumber, const char *testName, double value, STI_UNITS units, const char * comment, int slot, int pin, SITES site)
{
	char unitstr[255];
	char valuestr[255];
	char pf[4]=" ";
	char maxLimit[32]="*****";
	char minLimit[32]="*****";
	char testNumberStr[255];

	testINumber = SetTestNumber (testINumber);

	if (m_failed)
		pf[0]='F';

	MakeValueString(value, units, valuestr);
	MakeTestNumberString(testINumber, testNumberStr);

	if (m_externalDlog && !m_dlogOff && wrapper_write_dlog)
	{
		double val;
		val = (value==NOLIMIT) ?  0.0 : value;

		if (dcv_DlogFunc1!=NULL)
		{
			if ((value == NOLIMIT) && (dcv_DlogFunc3 != NULL)) {
				(*dcv_DlogFunc3)(testINumber, testName, TR_NO_FLOAT, U_NULL, m_failed, comment, pin, slot);	  
			} else {
				if (m_failed) {
					(*dcv_DlogFunc1)(testINumber, testName, val, val-1, val-1, units, comment, pin, slot);
				} else {
					(*dcv_DlogFunc1)(testINumber, testName, val, val-1, val+1, units, comment, pin, slot);
				}
			}
		}
		else {
			if (m_failed)
				(*wrapper_write_dlog) (val, val-1, val-1, unitStrings[units], testName, comment, testINumber);
			else
				(*wrapper_write_dlog) (val, val+1, val-1, unitStrings[units], testName, comment, testINumber);
		}
	}
	else
	{
		if (comment == NULL)
			comment = "";  // passing NULL into sprintf cause segmentation fault
		if (value != NOLIMIT) {
			sprintf(unitstr,"%s\t %-45s\t %s %.6s\t %.1s\t %.14s\t%.14s\t%-70.70s\n",
				testNumberStr,testName, valuestr, unitStrings[units], pf,minLimit,maxLimit,comment);
		} else {
			sprintf(unitstr,"%s\t %-45s\t %s\t %.1s\t %.14s\t%.14s\t%-70.70s\n",
				testNumberStr,testName,"*****",pf,minLimit,maxLimit,comment);
		}
		if (m_failed || !m_failsOnlyDlog || value == INVALID_FLOAT)
			DLogOut(unitstr);
	}

	m_failed=false;

	return (pf[0] != 'F');
}
#endif /* obsolete */

void StiDeviceTestObject::DLogTestTitle (std::string testName)
{
	m_failed = false;

	if (m_externalDlog && dcv_DlogTitleFunc!=NULL)
	{
		(*dcv_DlogTitleFunc)(testName.c_str());
		lastNumber = 0;
	}
	else 
	{
		char msg [255];
		sprintf (msg, "\nTest  : %s\n", testName.c_str());
		DLogOut (msg);
	}

}

void StiDeviceTestObject::DLogTestSubtitle (const char * testName)
{
	m_failed = false;

	if (m_externalDlog && dcv_DlogSubtitleFunc!=NULL)
	{
		(*dcv_DlogSubtitleFunc)(testName);
	}
	else 
	{
		DLogOut (testName);
	}

}


void StiDeviceTestObject::DLogTestMessage (int verbose, const char* formatString, ... )
{
	va_list         ap;
	const unsigned  BUFSIZE = 1024;
	char            buff[BUFSIZE+1];

	va_start(ap, formatString);
	vsnprintf(buff, BUFSIZE, formatString, ap);
	va_end(ap);

	if (m_externalDlog && dcv_DLogMessageFunc !=NULL)
	{
		(*dcv_DLogMessageFunc)(verbose, buff);
	}
	else 
	{
		DLogOut(buff);
	}
}

void StiDeviceTestObject::DLogInfo (const char* info)
{
	if (m_externalDlog && dcv_DLogInfoFunc !=NULL)
		(*dcv_DLogInfoFunc)(info);
	else
		DLogOut(info);
}

void StiDeviceTestObject::DLogFailMessage (int slot, int channel, int testINumber, const char* name, const char* msg)
{
	m_failed = true;
	if (m_externalDlog && dcv_DLogFailFunc !=NULL)
	{
		int newTestID = SetTestNumber(testINumber);
		(*dcv_DLogFailFunc)(slot, channel, newTestID, name, msg);
	}
	else
	{
		DLogOut(msg);
	}
	m_failed = false;
}

void StiDeviceTestObject::DLogPassMessage (int slot, int channel, int testINumber, const char* name, const char* msg)	// SPR_164040
{
	m_failed = false;
	if (m_externalDlog && dcv_DLogPassFunc !=NULL)
	{
		int newTestID = SetTestNumber(testINumber);
		(*dcv_DLogPassFunc)(slot, channel, newTestID, name, msg); // SPR_166491
	}
	else
	{
		DLogOut(msg);
	}
	m_failed = true;
}
