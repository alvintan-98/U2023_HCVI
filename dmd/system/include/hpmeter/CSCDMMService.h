#ifndef __DMM_SERVICE_H__
#define __DMM_SERVICE_H__
/***************************************************************************************  
 **	FILE:		CSCDMMService.h                                                   
 **	DESCRIPTION:	Definition of functionality to the DMM Service
 **	COPYRIGHTS:	(c)2007 www.salland.com                                               
 **
 ***************************************************************************************/

#include <unistd.h>
#include <stdlib.h>
#include <iostream>
#include <vector>

#include "CSCDMMInterface.h"

using namespace std;
class CSCDMMService
{
private:
    static CSCDMMService* m_DMMServiceInstance;
    vector<CSCDMMInterface*> m_DMMInterfaces;

	CSCDMMInterface* m_DMMInterface;
    
    signed int m_NrOfDMMInterfaces;
protected:
    CSCDMMService();
    
public:
    static CSCDMMService* getInstance()
    {
        if(m_DMMServiceInstance == 0)
        {
            m_DMMServiceInstance = new CSCDMMService();
        }
        return m_DMMServiceInstance;
    }
    
    ~CSCDMMService();
	

    CSCDMMInterface* getDMM();
    CSCDMMInterface* getDMM(string dmmInterfaceName);
};

#endif //__DMM_SERVICE_H__
