// DutEEPromDlg.cpp : implementation file
//

#include "CDutEEProm.h"

#include "MSVSDefs.h"
#include "FlashHeader.h"
#include "IDriver.h"

CDutEEProm::CDutEEProm()
{
}


CDutEEProm::~CDutEEProm()
{
}



void CDutEEProm::OnReadDut()
{
    StiFlashHeader eeprom;
    //m_company1 = "STEPTECH";
    m_company1 = "LTX     ";
    m_partNumber1 = "000-0000-00";
    m_serialNumber1 = "000-0000";
    m_revision1 = "00";
    m_version1 = "00";
    m_programTime1 = "";
    m_status1 = "Not Programmed";
    //m_company2 = "STEPTECH";
    m_company2 = "LTX     ";
    m_partNumber2 = "000-0000-00";
    m_serialNumber2 = "000-0000";
    m_revision2 = "00";
    m_version2 = "00";
    m_programTime2 = "";
    m_status2 = "Not Programmed";
    if (StiIDriver::ReadEEPromHeader(0, eeprom, INV_EEPROM_DUT_MAIN + 0)==STISTATUS_OK)
        {
        m_company1 = eeprom.GetCompany();
        m_partNumber1 = eeprom.GetPartNumber();
	m_version1 = eeprom.GetBoardVersion();
        m_partNumber1 += "-";
        m_partNumber1 += m_version1;
        m_serialNumber1 = eeprom.GetSerialNumber();
        m_revision1 = eeprom.GetBoardRevision();
        m_programTime1 = eeprom.GetTimeStamp();
        m_status1 = "Programmed";
     }
     eeprom.Init();
     if (StiIDriver::ReadEEPromHeader(0, eeprom, INV_EEPROM_DUT_MAIN + 1)==STISTATUS_OK)
        {
        m_company2 = eeprom.GetCompany();
        m_partNumber2 = eeprom.GetPartNumber();
	m_version2 = eeprom.GetBoardVersion();
        m_partNumber2 += "-";
        m_partNumber2 += m_version2;
        m_serialNumber2 = eeprom.GetSerialNumber();
        m_revision2 = eeprom.GetBoardRevision();
        m_programTime2 = eeprom.GetTimeStamp();
            m_status2 = "Programmed";
        }
}

int CDutEEProm::ChangeDutEEProm(int dutEEProm)
{
        StiFlashHeader eeprom;
        UINT eePromAddress = INV_EEPROM_DUT_MAIN + dutEEProm;
        if (StiIDriver::ReadEEPromHeader  (0, eeprom, eePromAddress) == STISTATUS_ERROR)
                eeprom.Init();

        eeprom.SetCompany      (m_company     );
        eeprom.SetPartNumber   (m_partNumber  );
        eeprom.SetBoardVersion (m_version     );
        eeprom.SetSerialNumber (m_serialNumber);
        eeprom.SetBoardRevision(m_revision    );
        eeprom.SetTimeStamp    (m_programTime);

        StiIDriver::WriteEEPromHeader (0, eeprom, eePromAddress);
        eeprom.Init();

        eeprom.Init();
        if (StiIDriver::ReadEEPromHeader (0, eeprom, eePromAddress)==STISTATUS_ERROR)
        {
		return 1;	// write failed
        }
	return 0;		// write was OK

}

void CDutEEProm::OnChange1()
{
        ChangeDutEEProm(0);
}

void CDutEEProm::OnChange2()
{
        ChangeDutEEProm(1);
}


