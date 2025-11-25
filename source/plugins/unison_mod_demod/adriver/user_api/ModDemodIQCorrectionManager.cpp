

#include "UTL_ModDemodIQCorrectionManager.h"
#include "UTL_ModDemodIQCorrection.h"
#include <stdio.h>


namespace UTL {
    namespace APPS {

IqCorrectorManager *IqCorrectorManager::m_iqmInstance = NULL;

IqCorrectorManager *IqCorrectorManager::getInstance()
{
    if (!m_iqmInstance)
        m_iqmInstance = new IqCorrectorManager;

    return (m_iqmInstance);
}
bool IqCorrectorManager::isDirty(const int &libIndex)
{
    if (libIndex > m_IqCorrectorEntries.size() - 1)
        return (true);
    else
    {
        std::list<IqCorrectorEntry>::iterator iqi = m_IqCorrectorEntries.begin();
        std::advance(iqi, libIndex);
        return ((*iqi).dirtyLibrary);
    }
}
void IqCorrectorManager::MarkDirty(std::string implementationName)
{
    //    printf("Cleanup %s\n", implementationName.c_str());
    std::list<IqCorrectorEntry>::iterator iqi = m_IqCorrectorEntries.begin();

    int i = 0;
    for (iqi = m_IqCorrectorEntries.begin(); iqi != m_IqCorrectorEntries.end(); ++iqi)
    {
        // printf("Entry %i\n", i);
        if ((*iqi).implementationName == implementationName)
        {
            (*iqi).dirtyLibrary = true;
        }
        i++;
    }
}
void IqCorrectorManager::MarkClean(std::string implementationName, const int &libIndex)
{
    if (libIndex > m_IqCorrectorEntries.size() - 1)
        return;
    else
    {
        std::list<IqCorrectorEntry>::iterator iqi = m_IqCorrectorEntries.begin();
        std::advance(iqi, libIndex);
        (*iqi).dirtyLibrary       = false;
        (*iqi).implementationName = implementationName;
    }
}
int IqCorrectorManager::RequestIqCorrectorStorage()
{

    // printf("RequestIqCorrectorStorage\n");
    IqCorrectorEntry entry;
    entry.implementationName = "";
    entry.dirtyLibrary       = true;

    // printf("    entries size = %i\n", m_IqCorrectorEntries.size());

    m_IqCorrectorEntries.push_back(entry);
    // printf("    entries size after = %i\n", m_IqCorrectorEntries.size());
    return (m_IqCorrectorEntries.size() - 1);
}

    }; // namespace APPS
};     // namespace UTL         
