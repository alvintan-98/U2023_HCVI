//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "TestHeadBoard.h"

//#include "StringTranslate.h"

#define TEST_HEAD_BOARD_VERSION 1

StiTestHeadBoard::StiTestHeadBoard ()
{
    m_boardId         = 0;
    m_interfaceFPGARev = 0;
    m_lastCalTemperature = INVALID_FLOAT;
    m_hardwareStatusAddress = NULL;
    m_rs              = NULL;
    m_lastCheckState  = CCV_NOT_RUN;
    m_lastCalState    = CCV_NOT_RUN;
    m_lastVerifyState = CCV_NOT_RUN;
    m_lastCheckTime   = 0; //NULL;
    m_lastCalTime     = 0; //NULL;
    m_lastVerifyTime  = 0; //NULL;
    m_recordingSequence = FALSE;
    memset(&m_registers, 0, sizeof(m_registers));
}

StiTestHeadBoard::StiTestHeadBoard (const StiTestHeadBoard& source)
{
    *this = source;
}

StiTestHeadBoard& StiTestHeadBoard::operator = (const StiTestHeadBoard& source)
{
    memcpy(&m_registers, &source.m_registers, sizeof(m_registers));
    m_eeProm = source.m_eeProm;
    SetBoardId(source.GetBoardId());
    SetInterfaceFPGARev(source.GetInterfaceFPGARev());
    m_lastCalTemperature = source.GetLastCalTemperature();
    m_lastCheckTime = source.GetLastCheckTime();
    m_lastCalTime = source.GetLastCalTime();
    m_lastVerifyTime = source.GetLastVerifyTime();
    m_lastCheckState = source.GetChecked();
    m_lastCalState = source.GetCalibrated();
    m_lastVerifyState = source.GetVerified();
    m_recordingSequence = source.m_recordingSequence;
    return *this;
}

StiTestHeadBoard::~StiTestHeadBoard ()
{
}

void StiTestHeadBoard::SetRegisterShadowAddress(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_rs = (STEPREG *)ptr;
    if (initialize)
    {
        memset(ptr, 0, REGISTER_SHADOW_SIZE);
        memcpy(m_rs, &m_registers, sizeof(m_registers));
    }
}

BOOL StiTestHeadBoard::SetupSequenceRegisterShadow()
{
//---------------------------------------------------------------------------
// use local space as a temporary shadow for sequencer recording.
//---------------------------------------------------------------------------
    if (m_rs)
    {
        memcpy(&m_registers, m_rs, sizeof(m_registers));
        m_recordingSequence = TRUE;
    }
    return (m_rs != NULL);
}

void StiTestHeadBoard::RemoveSequenceRegisterShadow()
{
//---------------------------------------------------------------------------
// use local space as a temporary shadow for sequencer recording.
//---------------------------------------------------------------------------
    m_recordingSequence = FALSE;
}

STEPREG* StiTestHeadBoard::GetRegShadowPtr()
{
    STEPREG* rs = m_registers;
    if (m_rs)
        rs = m_rs;
    return rs;
}

void StiTestHeadBoard::ShadowRegister (UINT regAddress, STEPREG data)
{
	if (regAddress < REGISTER_SIZE)
        if (m_rs && ! m_recordingSequence)
    		m_rs[regAddress] = data;
        else
    		m_registers[regAddress] = data;
}

STEPREG StiTestHeadBoard::GetShadowedRegister (UINT regAddress)
{
	if (regAddress < REGISTER_SIZE)
        if (m_rs && ! m_recordingSequence)
    		return m_rs[regAddress];
        else
    		return m_registers[regAddress];
    return 0;
}

//IMPLEMENT_SERIAL (StiTestHeadBoard, CObject, 0x0001)
void StiTestHeadBoard::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + TEST_HEAD_BOARD_VERSION;
	}
	else
	{
        int version = 0;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > TEST_HEAD_BOARD_VERSION)
            MakeFileError ("Test Head Board", OEMTESTER_VERSION + TEST_HEAD_BOARD_VERSION, version); 
	}
    m_eeProm.Serialize(ar);
	if (ar.IsStoring())
	{
        ar << GetBoardId();
        ar << GetInterfaceFPGARev();
        ar << GetLastCalTemperature();
        ar << GetLastCheckTime();
        ar << GetLastCalTime();
        ar << GetLastVerifyTime();
        ar << GetChecked();
        ar << GetCalibrated();
        ar << GetVerified();
	}
	else
	{
        ar >> m_boardId;
        ar >> m_interfaceFPGARev;
        ar >> m_lastCalTemperature;
        ar >> m_lastCheckTime;
        ar >> m_lastCalTime;
        ar >> m_lastVerifyTime;
        ar >> (int&) m_lastCheckState;
        ar >> (int&) m_lastCalState;
        ar >> (int&) m_lastVerifyState;
	}
    
}

void StiTestHeadBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    SetLastCalTemperature (source->GetLastCalTemperature());
    m_lastCalTime    = source->GetLastCalTime   ();
    SetCalibrated (source->GetCalibrated());
}

void StiTestHeadBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    outFile.WriteString("System Serial#\t\tStatus\tTemperature\tCalibration Date\n");
    char tmp[512];
    const char* status = "NOT_RUN";
    char temperature[32];
    strcpy(temperature, "N/A");
    if (GetCalibrated() == CCV_PASSED)
        status = "PASSED";
    else if (GetCalibrated() == CCV_FAILED)
        status = "FAILED";
    time_t ttime = GetLastCalTime();
    if (GetLastCalTemperature() != INVALID_FLOAT)
        sprintf (temperature, "% 3.0lf", GetLastCalTemperature());

    char timeBuf[32];
    sprintf (tmp, "%s %ld\t%s\t%s\t\t%s\n",
                GetEEProm().GetSerialNumber(),
                GetLastCalTime(),          
                status, 
                temperature,
                ctime_r(&ttime, timeBuf));
    outFile.WriteString(tmp);
//    outFile.WriteString("\n");  // ctime_r puts in extra /n
}

int StiTestHeadBoard::SerializeCalTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/
	char tmp[512];
    char serialNumber[64];
    char status[64];
    char temperature[32];
	inFile.ReadString(tmp, 512);    // Skip header.
	inFile.ReadString(tmp, 512);
    CCV_STATE calibrated = CCV_NOT_RUN;
    time_t lastCalTime;
	if (sscanf(tmp,"%63s %lu %63s %31s",serialNumber, (unsigned long*)&lastCalTime, status, temperature)!=4)  //SPR 161389
	    return 1;
    if (strcmp(status, "PASSED") == 0)
        calibrated = CCV_PASSED;
    else if (strcmp(status, "FAILED") == 0)
        calibrated = CCV_FAILED;
    SetCalibrated(calibrated);
    m_lastCalTime = lastCalTime;
    double lastCalTemp = INVALID_FLOAT;
    if (strcmp(temperature, "N/A") != 0)
        sscanf(temperature, "%lf", &lastCalTemp);
    SetLastCalTemperature(lastCalTemp);
	inFile.ReadString(tmp, 512);    // Skip line
    return 0;
}

void MakeFileError(const char * component, 
                   int programVersion, int fileVersion)
{
    char errorMessage[512];
    sprintf (errorMessage, 
	        "The file is corrupt, or the version of the file is invalid.\nThe required version for subcomponent '%s', is %d-%d.",
             component, OEMTESTER_VERSION >> 16, 
             programVersion & 0x000000FF);

#ifdef WIN32
    StiFileVersionException x;
    x.SetFileFileVersion (fileVersion);
    x.SetProgramFileVersion (programVersion);
    x.SetMessage (errorMessage);
    throw x;
#else
    printf ( errorMessage );
#endif
}



