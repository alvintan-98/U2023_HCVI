// CDutEEProm.h : header file
//

#ifndef CDUTEEPROM_H 
#define CDUTEEPROM_H

#include <qstring.h>

class CDutEEProm 
{
// Construction
public:
        CDutEEProm();
        ~CDutEEProm();

// Implementation
protected:

        void OnReadDut();
        void OnChange1();
        void OnChange2();
        int ChangeDutEEProm(int dutEEProm);
public:
// EEprom Data

	QString m_company;
	QString m_partNumber;
	QString m_revision;
	QString m_serialNumber;
	QString m_version;
	QString m_programTime;


// Dialog Data
        QString m_company1;
        QString m_partNumber1;
        QString m_programTime1;
        QString m_revision1;
        QString m_version1;
        QString m_serialNumber1;
        QString m_status1;

        QString m_company2;
        QString m_partNumber2;
        QString m_serialNumber2;
        QString m_programTime2;
        QString m_revision2;
        QString m_version2;
        QString m_status2;
private:
};

#endif // DUTEEPROM_H 


