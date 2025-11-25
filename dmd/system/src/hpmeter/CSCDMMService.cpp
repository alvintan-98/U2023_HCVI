
#include "CSCDMMService.h"

/**
 * Steps for adding new DMM Interfaces:
 * Step 1) Add the include to the net interface. The new interface must inherit from CSCDMMInterface
 * Step 2) Add the new object to the DMMInterface array
**/


#include "CSCHP34401AMeter.h"

CSCDMMService* CSCDMMService::m_DMMServiceInstance = 0;

CSCDMMService::CSCDMMService()
{
    m_DMMInterfaces.clear();

	// standard DMM first, will be used if available
	m_DMMInterfaces.push_back(new CSCHP34401AMeter(port0));
    m_NrOfDMMInterfaces = m_DMMInterfaces.size();
	m_DMMInterface = NULL;
}

CSCDMMService::~CSCDMMService()
{
    m_DMMInterface = NULL;
    for(int i = 0; i < m_NrOfDMMInterfaces; ++i)
    {
        delete m_DMMInterfaces[i];
    }
}

CSCDMMInterface* CSCDMMService::getDMM()
{
    if(m_DMMInterface == NULL)
	{
		for(int i = 0; i < m_NrOfDMMInterfaces; ++i)
		{
			if (m_DMMInterfaces[i]->isDMMAvailable())
			{
				m_DMMInterface =  m_DMMInterfaces[i];
				if((m_DMMInterface->getDMMInstanceName() == "HP34401A") ||(m_DMMInterface->getDMMInstanceName() == "HP34461A"))
				{
				    m_DMMInterface->resetMeter();
				    m_DMMInterface->clrError();
				}
				else
				{
				    m_DMMInterface->reset();
				}
				break;
			}
		}
	}
	else
	{
	    if(!m_DMMInterface->isDMMAvailable())
		{
            m_DMMInterface = NULL;
			return getDMM();
		}
	}
    return m_DMMInterface;
}
    
CSCDMMInterface* CSCDMMService::getDMM(string dmmInterfaceName)
{
    for(int i = 0; i < m_NrOfDMMInterfaces; ++i)
    {
        if(m_DMMInterfaces[i]->getDMMInstanceName() == dmmInterfaceName)
            return m_DMMInterfaces[i];
    }
    return NULL;
}
