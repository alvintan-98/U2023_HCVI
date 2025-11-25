#include "IDrivers.h"
#include "TesterApi.h"

// 20090210 - All StiTesterApi::methods moved here from TesterApi.h
//            to allow the debugger to Step into them.

StiDeviceTestObject* StiTesterApi::p_testExec=NULL;

TESTHEAD_SLOT_TYPE GetBoardType (UINT slot)  {
    return StiIDriver::GetBoardType(slot);
}

BOX_TYPE           GetBoxType   (UINT box) {
    return StiIDriver::GetBoxType(box);
}

////////////////////////////////////////////////////////////////////////////////
// StiTesterApi::
////////////////////////////////////////////////////////////////////////////////

// Test Applications API DLog

#if 0 /* obsolete */
// DLog(6 parameters) no value, no limits, (replaced by DLogTestMessage)
BOOL StiTesterApi::DLog (int testINumber, const char * testName, const char * comment, int slot, int pin, SITES site) {
    return p_testExec->DLog(testINumber, testName, comment, slot, pin, site);
}
#endif /* obsolete */

#if 0 /* obsolete */
	// DLog() a double, with no limits.
	// Replaced by 10-parameter version (below) with both limits = TR_NO_FLOAT.
BOOL StiTesterApi::DLog (int testINumber, const char * testName, double value, STI_UNITS units, const char * comment, int slot, int pin, SITES site) {
    return p_testExec->DLog(testINumber, testName, value, units, comment,  slot, pin, site);
}
#endif /* obsolete */

// DLog(10 parameters) as Double, with limits, slot, channel, using char *
// This overload is necessary for tests which pass NULL in the testName or comment field.
BOOL StiTesterApi::DLog (int testINumber, const char * testName, double value,
    		             double minVal, double maxVal, STI_UNITS units, const char * comment, int slot, int pin, SITES site) {
    return p_testExec->DLog(testINumber, testName, value, minVal, maxVal, units, comment, slot, pin, site);
}

// DLog(10 parameters) as Double, with limits, slot, channel, using std::string
BOOL StiTesterApi::DLog (int testINumber, std::string testName, double value,
    		             double minVal, double maxVal, STI_UNITS units, std::string comment, int slot, int pin, SITES site) {
    return p_testExec->DLog(testINumber, testName.c_str(), value, minVal, maxVal, units, comment.c_str(), slot, pin, site);
}

// DLog(10 parameters) as Int, with limits, slot, channel, using char *
// This overload is necessary for tests which pass NULL in the testName or comment field.
BOOL StiTesterApi::DLog (int testINumber, const char * testName, int value,
    		             int minVal, int maxVal, STI_UNITS units, const char * comment, int slot, int pin, SITES site) {
    return p_testExec->DLog(testINumber, testName, value, minVal, maxVal, units, comment, slot, pin, site);
}

// DLog(10 parameters) as Int, with limits, slot, channel, using std::string
BOOL StiTesterApi::DLog (int testINumber, std::string testName, int value,
    		             int minVal, int maxVal, STI_UNITS units, std::string comment, int slot, int pin, SITES site) {
    return p_testExec->DLog(testINumber, testName.c_str(), value, minVal, maxVal, units, comment.c_str(), slot, pin, site);
}

void StiTesterApi::DLogTestTitle (const char * testTitle) {
    p_testExec->DLogTestTitle(testTitle);
}

void StiTesterApi::DLogTestTitle (string testTitle) {
    p_testExec->DLogTestTitle(testTitle.c_str());
}

void StiTesterApi::DLogTestSubtitle (const char * testSubtitle) {
    p_testExec->DLogTestSubtitle(testSubtitle);
}

// verbose:0 means "The DList setting controls whether to print this"
// verbose:1 means "override the DList setting: always print this message"

void StiTesterApi::DLogTestMessage (int verbose, const char* fmt, ...) {
    va_list         ap;
    const unsigned  BUFSIZE = 1024;
    char            buff[BUFSIZE+1];

    va_start(ap, fmt);
    vsnprintf(buff, BUFSIZE, fmt, ap);
    va_end(ap);
    p_testExec->DLogTestMessage(verbose, buff);
}

void StiTesterApi::DLogInfo (const char* info) {
    p_testExec->DLogInfo(info);
}

void StiTesterApi::DLogTestMessage (int verbose, std::string message) {
    p_testExec->DLogTestMessage(verbose, message.c_str());
}

void StiTesterApi::DLogFailMessage (int slot, int channel, int testid, const char* name, const char* message)
{
    p_testExec->DLogFailMessage(slot, channel, testid, name, message);
}

void StiTesterApi::DLogPassMessage (int slot, int channel, int testid, const char* name, const char* message) // SPR_164040
{
    p_testExec->DLogPassMessage(slot, channel, testid, name, message);
}

void StiTesterApi::DLogSetChansPerSlot (const int channels) {
    p_testExec->DLogSetChansPerSlot(channels);
}


#if 0 /* obsolete */
void         StiTesterApi::SetFailed (SITES site) {
    p_testExec->SetFailed(site);
}
#endif /* obsolete */

void         StiTesterApi::DLogFlush (void) {
    p_testExec->DLogFlush();
}

void         StiTesterApi::DLogMode (DLOG_MODE mode, UINT filter) {
    p_testExec->DLogMode(mode, filter);
}

#if 0  /* obsolete */
void         StiTesterApi::MultiSiteFunction (MULTI_SERIAL_FUNCTION function, const char* pinMap) {
    p_testExec->MultiSiteFunction (function, pinMap);
}
#endif /* obsolete */

double       StiTesterApi::GetXTime    (UINT timer) {
    return p_testExec->GetXTime(timer);
}


int          StiTesterApi::PromptBox     (const char* message, UINT style) {
    return p_testExec->PromptBox(message, style);
}

const char * StiTesterApi::QuestionBox     (const char * message) {
    return p_testExec->QuestionBox(message);
}

void         StiTesterApi::EnableTestPrompts (BOOL in) {
    p_testExec->EnableTestPrompts(in);
}


void         StiTesterApi::EnableFailsOnlyDlog (BOOL in) {
    p_testExec->EnableFailsOnlyDlog(in);
}

BOOL         StiTesterApi::IsEmulating   (void) {
    return p_testExec->IsEmulating();
}

#if 0  /* obsolete */
BOOL         StiTesterApi::IsHandlerRunning (void) {
    return p_testExec->IsHandlerRunning();
}
#endif /* obsolete */

    // Test Applications API Mode Variables
BOOL         StiTesterApi::ModeVarExists   (const char* name) {
    return p_testExec->GlobalParameterExists   (name);
}

BOOL         StiTesterApi::GetModeVarBool  (const char* name) {
    return(p_testExec->GetGlobalParameter      (name) != 0);
}

int          StiTesterApi::GetModeVarInt   (const char* name) {
    return p_testExec->GetGlobalParameter      (name);
}

double       StiTesterApi::GetModeVarFloat (const char* name) {
    return p_testExec->GetGlobalParameterFloat (name);
}

const char*  StiTesterApi::GetModeVarString(const char* name) {
    return p_testExec->GetGlobalParameterString(name);
}

    // Test Applications API Binning

void         StiTesterApi::SetBin        (int in, SITES site) {
    p_testExec->SetBin(in, site);
}

void         StiTesterApi::DisqualifyBin (int in) {
    p_testExec->DisqualifyBin(in);
}

    // Test Applications API Test Sequence
BOOL         StiTesterApi::IsTestFunctionEnabled(const char* name) {
    return p_testExec->TestFunctionEnabled  (name);
}

BOOL         StiTesterApi::IsSequenceEnabled    (const char* name) {
    return p_testExec->TestFunctionEnabled  (name);
}

    // Test Applications API Parameters
BOOL         StiTesterApi::GParmExists   (const char* name) {
    return p_testExec->GlobalParameterExists   (name);
}

BOOL         StiTesterApi::GetGParmBool  (const char* name) {
    return(p_testExec->GetGlobalParameter      (name) != 0);
}

int          StiTesterApi::GetGParmInt   (const char* name) {
    return p_testExec->GetGlobalParameter      (name);
}

double       StiTesterApi::GetGParmFloat (const char* name) {
    return p_testExec->GetGlobalParameterFloat (name);
}

const char*  StiTesterApi::GetGParmString(const char* name) {
    return p_testExec->GetGlobalParameterString(name);
}

BOOL         StiTesterApi::ParmExists    (const char* name) {
    return p_testExec->ParameterExists   (name);
}

int          StiTesterApi::GetParmInt    (const char* name) {
    return p_testExec->GetParameter      (name);
}

const char*  StiTesterApi::GetParmString (const char* name) {
    return p_testExec->GetParameterString(name);
}

#if 0  /* User parameters are obsolete - not used */
BOOL         StiTesterApi::UserParmExists    (const char* name) {
    return p_testExec->UserParameterExists   (name);
}

BOOL         StiTesterApi::GetUserParmBool   (const char* name) {
    return(p_testExec->GetUserParameter      (name) != 0);
}

int          StiTesterApi::GetUserParmInt    (const char* name) {
    return p_testExec->GetUserParameter      (name);
}

double       StiTesterApi::GetUserParmFloat  (const char* name) {
    return p_testExec->GetUserParameterFloat (name);
}

const char*  StiTesterApi::GetUserParmString (const char* name) {
    return p_testExec->GetUserParameterString(name);
}

void         StiTesterApi::SetUserParm     (const char* name, int value) {
    p_testExec->SetUserParameter(name, value);
}

void         StiTesterApi::SetUserParm     (const char* name, double value) {
    p_testExec->SetUserParameter(name, value);
}

void         StiTesterApi::SetUserParm     (const char* name, const char* value) {
    p_testExec->SetUserParameter(name, value);
}
#endif /* User parameters are obsolete - not used */

#ifndef WIN32 /* SysVar's did not exist in Testscape and are not used in ASLX */
BOOL         StiTesterApi::SysVarExists    (const char* name) {
    return p_testExec->SysVarExists   (name);
}

const char*  StiTesterApi::GetSysVarString (const char* name) {
    return p_testExec->GetSysVarString(name);
}
#endif /* SysVar's are not used in ASLX */

    // Sequencer functions
void         StiTesterApi::StartSequenceRecording (const char* sequence) {
    StiIDriver::StartSequenceRecording(sequence);
}

UINT         StiTesterApi::EndSequenceRecording  (void) {
    return StiIDriver::EndSequenceRecording();
}

void         StiTesterApi::ClearSequencer        (void) {
    StiIDriver::ClearSequencer();
}

void         StiTesterApi::SequenceWait          (double time) {
    StiIDriver::SequenceWait(time);
}


BOOL         StiTesterApi::StartSequence         (const char* sequence) {
    return StiIDriver::StartSequence(sequence);
}

UINT         StiTesterApi::WaitForSequencer      (double timeout) {
    return StiIDriver::WaitForSequencer(timeout);
}

BOOL         StiTesterApi::AbortSequence         (void) {
    return StiIDriver::AbortSequence();
}

char*        StiTesterApi::GetSysPath   (const char* fileName, char* buffer) {
    return p_testExec->GetSysPath (fileName, buffer);
}

#if 0  /* obsolete */
const char*  StiTesterApi::GetCondition (void) {
    return p_testExec->GetCondition();
}
#endif /* obsolete */

void         StiTesterApi::UpdateCalibration (UINT slot) {
    p_testExec->UpdateCalibration(slot);
}

void         StiTesterApi::Wait   (double seconds) {
    StiIDriver::Wait(seconds);
}

void         StiTesterApi::WaitmSec(UINT mSeconds) {
    StiIDriver::WaitmSec(mSeconds);
}

STISTATUS    StiTesterApi::TriggerSyncBus      (UINT slot, SYNCBUS_LINE line) {
    return StiSba::SyncBusCPUTrigger    (slot, line);
}

BOOL         StiTesterApi::IsDutSiteOff (void) {
    return StiIDriver::IsDutSiteOff();
}


SYS_TYPE           StiTesterApi::GetSysType   (void) {
    return StiIDriver::GetSysType();
}

TESTHEAD_SLOT_TYPE StiTesterApi::GetBoardType (UINT slot) {
    return StiIDriver::GetBoardType(slot);
}


void         StiTesterApi::SetFile         (FILE * file) {
	p_testExec->SetFile(file);
}


void         StiTesterApi::SetTestExec     (StiDeviceTestObject* pTestExec) {
    p_testExec=pTestExec;
}

StiTesterApi::StiTesterApi (StiDeviceTestObject& refTestExec, StiSba& /* sba */) {
    p_testExec=&refTestExec;
}

StiTesterApi::StiTesterApi () {
    if (p_testExec==NULL)
    	p_testExec=new StiDeviceTestObject; //memory leak here - better then stop the program.
}
