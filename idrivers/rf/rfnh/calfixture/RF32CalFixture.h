/*************************************************************************\
* (c) Copyright 2002-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#pragma once 
#include "support_lib/rf_support/rf32_autocal_utils.h"

#ifdef shortVersion
#include "PortsSpF.h"
#include "ENRTable.h"
#include "UTLRFCommon.h"

class CalFixtureClass : public HwgString {
    static bool m_isOpen;
public:

    enum CalFixtureType {
        calFixtureNone,
        calFixture32
    };
    static bool m_printFileInfo;

    static CalFixtureClass* GetCalFixture(CalFixtureType defType = calFixtureNone);

    static void OpenCalFixture(void) { m_isOpen = true; }
    static bool CalFixtureIsOpen(void) { return m_isOpen; }
    static void CloseCalFixture(void);

    static HwgListOf<Dio96IntClass> rf32ConnectionModeToString;
    static HwgString powerSensor1SerialNum;
    static HwgString powerSensor2SerialNum;
    static const char* GetSerialNumber(void);
    static CalFixtureType ReadEepromFixtureType(CalFixtureType defType = calFixtureNone, int* variation = NULL);

    virtual void StartConnections(void) { }
    virtual bool IsValid(UTL::RF_AUTOCAL_CONNECT_MODE mode, unsigned portA, unsigned portB = 0 ) = 0;
    virtual void Connect(UTL::RF_AUTOCAL_CONNECT_MODE mode, unsigned portA, unsigned portB = 0 ) = 0;
    virtual void EndConnections(void) { }

    virtual void WriteFiles(bool printFileInfo) = 0;

    virtual int GetRelayTransitionCount (unsigned int relay) = 0;

    virtual void SetNoisePower(bool noisePowerOn) = 0;
    virtual bool ExternalSourceOn(bool powerOn, int serialNum = -1) { return false; }
    virtual bool ExternalSourceSetFreqAndPower( double freq, double powerDbm, int serialNum = -1 ) { return false; }

    const CSpFarr GetCharacterization ( int RF32AutoCalLoadBoardMode, int *numCharFactors, unsigned porta1to32, unsigned portb1to32 = 0 );
    const CSpFarr GetNoiseDiodeS11 ( int* numNoiseZCharFactors );
    const CENRTable& GetENR(void);

    typedef enum {
        none,
        unableFixtureEeprom,
        unablePidOverUsb,
        noVaunix,
        vaunixInit,
        vaunixExternal,
        vaunixOnOff,
        unableUsbFileSystem,
        unableLbInfoRead,
        unableCharacterizationFiles
    } StartupProblems;

    class StartupErrorStruct {
    public:
        bool            m_startupError;
        StartupProblems m_startupProblemEnum;

        StartupErrorStruct() {
            m_startupError       = false;
            m_startupProblemEnum = CalFixtureClass::none;
        }
    };
    static StartupErrorStruct m_startupErrorStruct;

protected:
    // constructor
    CalFixtureClass(const char* name)
    : HwgString(name) {
    }

};
    
#else

#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "PortsSpF.h"
#include "ENRTable.h"
#include "UTLRFCommon.h"

class Rf32CalFixtureClass;
class Rf16CalFixtureClass;
class ErrorCalFixtureClass;

class CalFixtureClass : public HwgString
{


public:

    typedef enum
    {
        none,
        unableFixtureEeprom,
        unablePidOverUsb,
        noVaunix,
        vaunixInit,
        vaunixExternal,
        vaunixOnOff,
        unableUsbFileSystem,
        unableLbInfoRead,
        unableCharacterizationFiles
    } StartupProblems;


    class StartupErrorStruct
    {

    public:

        bool            m_startupError;
        StartupProblems m_startupProblemEnum;


        StartupErrorStruct()
        {
            m_startupError       = false;
            m_startupProblemEnum = CalFixtureClass::none;
        }

    };


    static StartupErrorStruct m_startupErrorStruct;




private:


    static Rf32CalFixtureClass*  m_rf32CalFixture;
    static Rf16CalFixtureClass*  m_rf16CalFixture;
    static ErrorCalFixtureClass* m_errorCalFixture;
    static CalFixtureClass*      m_fixture;
    static bool GetUsbGoing(void);
    static bool FindUsbPath(void);

    static int m_noiseZindex;
    static int m_numNoiseZCharFactors;
    static void InitNonHidGlobals(void);

    static bool m_isOpen;
    static int  m_characterizationCount;


protected:


    static int  m_fd;
    static bool m_calFixtureIsRf32;


    // constructor
    CalFixtureClass(const char* name)
    : HwgString(name)
    {
    }


    static bool UsbIsStillHealthy(void);
    void MakeBackupLbInfoFile(void);
    void SyncUsbMemStkDir(void);


    static HwgString lbInfoFileName;
    static HwgString lbInfoBakFileName;


    virtual bool ReadLBInfoFile(bool printFileInfo) = 0;



public:


    enum CalFixtureType
    {
        calFixtureNone, 
        calFixture16,
        calFixture32
    };

    static CalFixtureType ReadEepromFixtureType(CalFixtureType defType = calFixtureNone, int* variation = NULL);

    static void OpenCalFixture(void)
    {
        m_isOpen = true;
    }

    static void CloseCalFixture(void);

    static bool CalFixtureIsOpen(void)
    {
        return m_isOpen;
    }

    static CalFixtureClass* GetCalFixture(CalFixtureType defType = calFixtureNone);
    static bool CalFixtureIsRf32(void);
    static const char* GetUsbPath(void);
    static const char* GetSerialNumber(void);
    static bool m_printFileInfo;
    static int GetRf32PowerSensorForPort(int port1to32);
    virtual int GetRelayTransitionCount (unsigned int relay) = 0;
    virtual int GetNumRelayContacts(void) = 0;

    virtual bool ExternalSourceOn(bool powerOn, int serialNum = -1)
    {
        return false;
    }


    virtual bool ExternalSourceSetFreqAndPower
    (
        double freq,
        double powerDbm,
        int serialNum = -1
    )
    {
        return false;
    }


    virtual const int* GetExternalSourceSerialNumbers(int& numSerialNumbers)
    {
        numSerialNumbers = 0;
        return 0;
    }


    // utilities


    static HwgListOf<Dio96IntClass> rf32ConnectionModeToString;
    static HwgListOf<Dio96IntClass> CharacterizationFileTypeToString;
    static HwgListOf<Dio96KeyedSimpleIntList> ConnectModeToFileType;

    static HwgString m_usbPath;
    static HwgString powerSensor1SerialNum;
    static HwgString powerSensor2SerialNum;


    virtual bool IsStillPresent(void)
    {
        return false;
    }


    virtual void StartConnections(void)
    {
    }


    virtual bool IsValid
    (
        UTL::RF_AUTOCAL_CONNECT_MODE mode,
        unsigned portA,
        unsigned portB = 0
    ) = 0;


    virtual void Connect
    (
        UTL::RF_AUTOCAL_CONNECT_MODE mode,
        unsigned portA,
        unsigned portB = 0
    ) = 0;


    virtual void EndConnections(void)
    {
    }


    virtual void SetNoisePower(bool noisePowerOn) = 0;
    virtual bool NoisePowerIsOn(void) = 0;
    virtual void WriteFiles(bool printFileInfo) = 0;


    static bool ReadCharacterizationFiles(int variation);


    const CSpFarr GetCharacterization
    (
        int      RF32AutoCalLoadBoardMode,
        int     *numCharFactors,
        unsigned porta1to32,
        unsigned portb1to32 = 0
    );


    const CSpFarr GetNoiseDiodeS11
    (
        int* numNoiseZCharFactors
    );


    const CENRTable& GetENR(void);

};
#endif
