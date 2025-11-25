#include "TestProg.hxx"
//#include "char_list_xt.hxx"

//#include "xml/XmlParser.h"
#include "wx/xml/xml.h"
#include "wx/filename.h"

//#include "UDIAGS_ControlLayer.h"
#include "UTL_UDSTaskDescription.h"
#include "cap/area/CapArea.h"
#include "SmcHwNameDictionary.h"
#include "SmcTaskSequencer.h"
    #include <assert.h>
    #include <sys/stat.h>
    #include <sys/types.h>

//#define SHOW_DEBUG

using namespace std;

int ResolveCommaSeparatedStrings(const char* szTextWithCommas, wxArrayString& sarrTokens)
{
    sarrTokens.Empty();

    wxString strToken;

    const char* ptrStart = szTextWithCommas;
    const char* ptrEnd = ptrStart;

    while(ptrStart)
    {
        ptrEnd = strchr(ptrStart, ',');
        if(ptrEnd)
        {
            strToken = wxString(ptrStart, ptrEnd - ptrStart);
            ++ptrEnd;
        }
        else
            strToken = ptrStart;

        strToken.Trim(true);
        strToken.Trim(false);

        if(!strToken.IsEmpty())
        {
            sarrTokens.Add(strToken);
        }

        ptrStart = ptrEnd;
    }

    return sarrTokens.GetCount();
}


SmcHwNameDictionary::~SmcHwNameDictionary()
{
}


SmcHwNameDictionary* SmcHwNameDictionary::GetInstance()
{
    static SmcHwNameDictionary dict;
    return &dict;
}


const char* SmcHwNameDictionary::Initialize()
{
    static std::string strErrMsg = "Tester Bus Error: ";

    try
    {
        LTXC::Cosmos::CapArea::Pointer testerBus = LTXC::Cosmos::CapArea::rootArea("TesterBus");

        string sysConfiguratorName;
		testerBus->getS("SysConfigurator", sysConfiguratorName);

        if(0 < GetAllRequestedResources())
        {
            #if RIDICT_UNIT_TEST_MODE
                UT_debugDict.ExtractNotMatchedResources(g_szPath_ExtractNonMatchedTesterBusResources);
            #endif

            LoadInternallHelperFile(sysConfiguratorName);

            #if RIDICT_UNIT_TEST_MODE
                UT_debugDict.ExtractNotMatchedResources(g_szPath_ExtractNonMatched3rdPartyResources);
            #endif

            Scan3rdPartyFiles(sysConfiguratorName);

            #if RIDICT_UNIT_TEST_MODE
                UT_debugDict.ExtractNotMatchedResources(g_szPath_ExtractNonMatchedResources);
                UT_debugDict.DumpMapDataToFile(g_szPath_DumpDictionary);
            #endif

            return NULL;
        }
    }
    catch (LTXC::Cosmos::RuntimeError& err)
    {
        strErrMsg += err.getErrorData().getDetail().c_str();
    }
    catch (std::string& msg)
    {
        strErrMsg += msg;
    }
    catch (...)
    {
        strErrMsg += "unknown";
    }

    return strErrMsg.c_str();
}


size_t SmcHwNameDictionary::GetAllRequestedResources()
{
    size_t nResFound = 0;

    #if RIDICT_UNIT_TEST_MODE
        DebugLogFile* pDbgFileToLogMultiResources = NULL;
        if(g_szPath_ExtractHwTypesWithMultipleResources)
        {
            pDbgFileToLogMultiResources = new DebugLogFile(g_szPath_ExtractHwTypesWithMultipleResources);
        }

        UT_debugDict.ClearA();
    #endif

    SharedMemory::lock shmLock;

    UDS::UTL_UDSGlobalTaskList* globalTaskList = EV_CURTP->GetUDSGlobalTaskList();

    if(globalTaskList)
    {
        wxArrayString sarrHwResources;
        const char* szHwResources;
        UDS::UTL_UDSTaskDesc* pUdsTask;

        int nResources, i, nTasks = globalTaskList->GetNumberOfTaskDescs();

        for(int ndxTask = 0;   ndxTask < nTasks;   ++ndxTask)
        {
            pUdsTask = globalTaskList->GetTaskDesc(ndxTask);

            if(pUdsTask) 
            {
                szHwResources = pUdsTask->GetHardwareTypeStr();
                const char* attributes = pUdsTask->GetAttributes();

                if(szHwResources  &&  *szHwResources)
                {
                    nResources = ::ResolveCommaSeparatedStrings(szHwResources, sarrHwResources);

                    for(i = 0;   i < nResources;   ++i)
                    {
                        #if RIDICT_UNIT_TEST_MODE
                            if(g_szPath_ExtractAllRequestedTaskResourcesFromTaskXML)
                            {
                                UT_debugDict.AddMapAName(sarrHwResources[i].c_str(), sarrHwResources[i].c_str());
                            }

                            if(pDbgFileToLogMultiResources)
                            {
                                if(nResources > 1)
                                {
                                    pDbgFileToLogMultiResources->Write(sarrHwResources[i].c_str());

                                    if(i < nResources - 1)
                                        pDbgFileToLogMultiResources->Write(", ");
                                    else
                                        pDbgFileToLogMultiResources->Write("\n");
                                }
                            }

                        #endif

                        RegisterHwResource(sarrHwResources[i], attributes);
                        ++nResFound;
                    }
                }
            }

        }
    }

    #if RIDICT_UNIT_TEST_MODE
        if(pDbgFileToLogMultiResources)
        {
            delete pDbgFileToLogMultiResources;
        }

        UT_debugDict.DumpMapA(g_szPath_ExtractAllRequestedTaskResourcesFromTaskXML);
    #endif


    return nResFound;
}


bool SmcHwNameDictionary::RegisterHwResource(const char* szHwResourceName, const char* attributes)
{
        assert(szHwResourceName   &&   *szHwResourceName);

    if(m_mapResToInstType.end() == m_mapResToInstType.find(szHwResourceName))
    {
        std::string strInstrName;
        std::vector<std::string> strInstrNames;

        LTXC::Cosmos::CapArea::Pointer testerBus = LTXC::Cosmos::CapArea::rootArea("TesterBus");

        LTXC::Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));

        try
        {
            Resource->setS( "Name", szHwResourceName);

            bool valid;
            LTXC::Cosmos::CapArea::Pointer iterInstrRes(Resource->getArea("InstrTypeRsrcIter"));

            strInstrName.clear();

            for(iterInstrRes->getB("IsValid",valid);   valid;   iterInstrRes->getB("IncNext",valid))
            {
                LTXC::Cosmos::CapArea::Pointer instrType = iterInstrRes->getArea("InstrType");

                //std::cerr<<" Help out:"<< instrType->help("*")<<std::endl;

                #if RIDICT_UNIT_TEST_MODE
                    if(!strInstrName.empty())
                    {
                        std::cerr << "WARNING! SMC: Instrumen type ambiguity problem. "
                                     "The Tester Bus returns more than one type returned for '"
                                  << szHwResourceName << "' resource" << std::endl;
                    }
                #endif

                #if RIDICT_USE_FULL_INSTRUMENT_NAME
                    instrType->getS("FactoryName", strInstrName);
                #else
                    instrType->getS("TypeName", strInstrName);
                #endif

                strInstrNames.push_back(strInstrName);
                // Since the loadboard (e.g. THOR_RF) is not an insturment, need to add instrument
                // name into the instrument name list in order to match the instrument name
                // specified in the unison_config (for sim) or from the Xseries translator from
                // the part number (read from EEPROM).
                if (strInstrName == "LTXC_LoadBoardHandler") {
                    Cosmos::CapArea::Pointer Instrument(Resource->getArea("Instrument"));
                    string strFactoryName;
                    Instrument->getS("FullName" , strFactoryName);

                    if (!strncmp(strFactoryName.c_str(), "LTXC_", 5)) {
                        strInstrNames.push_back(strFactoryName);
#ifdef SHOW_DEBUG
                        cout << __LINE__ << " strInstrNames.push_back " << strFactoryName << endl;
#endif
                    }
                    else {
                        // LTXC_ prefix is needed here, because SmcGuiDataMan is prepending LTXC_
                        // to the instrument names before comparing.  Factory name has the LTXC_
                        // prefix.
                        strInstrNames.push_back(strFactoryName);
#ifdef SHOW_DEBUG
                        cout << __LINE__ << " strInstrNames.push_back " << strFactoryName << endl;
#endif
                    }
                }
            }
        } 
        catch (LTXC::Cosmos::RuntimeError& err)
        {
        }
        catch (std::string& msg)
        {
        }
        catch (...)
        {
        }

        m_mapResToInstType[szHwResourceName] = strInstrNames; // "" for not found resources
    }

    return true;
}


bool SmcHwNameDictionary::GetInstrumentTypes(vector<string>& instrumentTypes, const char* szResourceName)  const
{
    if(szResourceName   &&   *szResourceName)
    {
        auto it = m_mapResToInstType.find(szResourceName);

        if(it != m_mapResToInstType.end() )
		{
			instrumentTypes = it->second;
#ifdef SHOW_DEBUG
			cout << "SmcHwNameDictionary::GetInstrumentTypes for hardware type " << szResourceName << " : ";
			for (int i=0; i<instrumentTypes.size(); ++i) {
				cout << instrumentTypes[i] << ",";
			}
			cout <<endl;
#endif
			return true;
		}
    }
    return false;
}


/*
void SmcHwNameDictionary::RegisterHwResource(const char* szHwResourceName)
{
    if(m_mapRegisteredResources.end() == m_mapRegisteredResources.find(szHwResourceName))
    {
        std::map<std::string, std::string>::const_iterator it = m_mapResToInstType.find(szHwResourceName);

        if(it != m_mapResToInstType.end())
        {
            m_mapRegisteredResources[it->first] = it->second;
        }
    }
}


void SmcHwNameDictionary::Compact()
{
    m_mapResToInstType.swap(m_mapRegisteredResources);

    ClearRegisteredHwResources();
}
*/


bool SmcHwNameDictionary::LoadInternallHelperFile(const std::string& strSysConfiguratorName)
{
    const char* szCutomerDir = getenv("CUSTOMER_DIR");
    if(szCutomerDir == NULL)
    {
        fprintf(stderr, "No $CUSTOMER_DIR environment variable found\n");
        return false;
    }

    wxString strExtFilePath = szCutomerDir;
    if(strExtFilePath.Last() != '/')
    {
        strExtFilePath << '/';
    }
    strExtFilePath << "unison/dcv/hwInstResources.xml";

    return AddFromFile(strExtFilePath.c_str(), strSysConfiguratorName.c_str());
}


int  SmcHwNameDictionary::Scan3rdPartyFiles(const std::string& strSysConfiguratorName)
{
    size_t num3rdPartFillesRead = 0;
    // Get $CUSTOMER_DIR path
    wxString strCustomerDir;

    const char* szCutomerDir = getenv("CUSTOMER_DIR");
    if(szCutomerDir)
    {
        wxFileName fnCustDir(szCutomerDir);
        if(fnCustDir.IsOk())
        {
            fnCustDir.Normalize();
            strCustomerDir = fnCustDir.GetFullPath();
        }

        #if RIDICT_UNIT_TEST_MODE
            if(!fnCustDir.IsOk())
            {
                std::cerr << "Warning! SMC: Problem resolving $CUSTMER_DIR variable: " << szCutomerDir << std::endl;
            }
            else if(fnCustDir.IsDir())
            {
                std::cerr << "Warning! SMC: $CUSTMER_DIR does not point to a valid folder: " << szCutomerDir << std::endl;
            }
        #endif
    }


    // Iterate through all existing instrument types
    //-----------------------------------------------

    LTXC::Cosmos::CapArea::Pointer testerBus = LTXC::Cosmos::CapArea::rootArea("TesterBus");

    LTXC::Cosmos::CapArea::Pointer Resource(testerBus->getArea("Resource"));
    Resource->setS( "Name", "AllSystemResources");

    bool valid;
    std::string strInstrName;
    std::string strInstallDir;
    LTXC::Cosmos::CapArea::Pointer iterInstrRes(Resource->getArea("InstrTypeRsrcIter"));

    strInstrName.clear();

    for(iterInstrRes->getB("IsValid",valid);   valid;   iterInstrRes->getB("IncNext",valid))
    {
        LTXC::Cosmos::CapArea::Pointer instrType = iterInstrRes->getArea("InstrType");

        #if RIDICT_USE_FULL_INSTRUMENT_NAME
            instrType->getS("FactoryName", strInstrName);
        #else
            instrType->getS("TypeName", strInstrName);
        #endif

        // For each instrument find out its installation folder
        //------------------------------------------------------
        instrType->getS("InstallDir", strInstallDir);

        if(strInstallDir.empty())
        {
            continue;
        }

        wxFileName fnInstallDir(strInstallDir);

        if(!fnInstallDir.IsOk())
        {
            std::cerr << "Warning! SMC: InstallDir() returned for '" << strInstrName
                      << "' not a valid path '" << strInstallDir << "'" << std::endl;
        }
        else
        {
            fnInstallDir.Normalize();
    
            // If installation folder does not start with $CUSTOMER_DIR then this is 3rd party instrument
            // (if we failed to get $CUSTOMER_DIR for some reason there is no harm to scan install dirs)
            if(strCustomerDir.IsEmpty()
               ||  0 != strCustomerDir.Cmp(fnInstallDir.GetFullPath().Left(strCustomerDir.Len())))
            {
                wxString strHwInstrResourceFile = fnInstallDir.GetFullPath();
                if(strHwInstrResourceFile.Last() != '/')
                {
                    strHwInstrResourceFile << '/';
                }
                strHwInstrResourceFile << "diagnostics/hwInstResources.xml";

                if(AddFromFile(strHwInstrResourceFile.c_str(), strSysConfiguratorName.c_str()))
                {
                    ++num3rdPartFillesRead;
                }
            }
        }
    }

    return num3rdPartFillesRead;
}


bool SmcHwNameDictionary::AddFromFile(const char* szPath, 
                                       const char* szSysConfiguratorName)
{
    wxFileName file(szPath);

    if(!file.IsOk()   ||   !file.FileExists())
    {
        // it is ok if the file does not exist. Jusy output the message
        return false;
    }

    if(!file.IsFileReadable())
    {
        fprintf(stderr, "Error loading file '%s': Permission denied.\n", szPath);
        return false;
    }

    file.Normalize();

    wxXmlDocument dictDoc;

    if(!dictDoc.Load(file.GetFullPath()))
    {
        fprintf(stderr, "Error loading file '%s'\n", szPath);
        return false;
    }

    wxXmlNode* pRoot = dictDoc.GetRoot();
    if("TesterTypes" != pRoot->GetName())
    {
        fprintf(stderr, "Error loading file '%s': root 'TesterTypes' section not found\n", szPath);
        return false;
    }

    // Find requested tester type node
    wxXmlNode* pTesterType = pRoot->GetChildren();
    while(pTesterType)
    {
        if(szSysConfiguratorName == pTesterType->GetName())
        {
            break;
        }

        pTesterType = pTesterType->GetNext();
    }

    if(pTesterType)
    {
        wxString   strInstType;
        wxString   strResource;
        wxXmlNode* pInstrType = pTesterType->GetChildren();
        wxXmlNode* pResource;

        // Iterate through instrument types
        while(pInstrType)
        {
            strInstType = pInstrType->GetName();

            pResource = pInstrType->GetChildren();

            // Iterate through resources for the instrument
            while(pResource)
            {
                strResource = pResource->GetName();

                // If resource name is already there do not overwrite.
                // The data from file has lower priority than one taken from the tester bus
                auto iter = m_mapResToInstType.find(strResource.c_str());
                if(iter == m_mapResToInstType.end())  
				{
					if (iter->second.empty())
					{
						vector<string> instrumentTypes;
						m_mapResToInstType[strResource.c_str()] = instrumentTypes;
					}
					
                    // Add {resource-to-instrument type} entry to the map
                    iter->second.push_back(strInstType.c_str());
                }
                pResource = pResource->GetNext();
            }

            pInstrType = pInstrType->GetNext();
        }
    }

    return true;
}


bool SmcHwNameDictionary::RegisterInstrumentShortName(const char* szFactoryName, const char* szShortName)
{
    bool bExisted = !(m_mapInstShortName.find(szFactoryName) == m_mapInstShortName.end());

    m_mapInstShortName[szFactoryName] = szShortName;

    return bExisted;
}


const char* SmcHwNameDictionary::GetShortInstrumentName(const char* szFactoryName) const
{
    std::map<std::string, std::string>::const_iterator itFind = m_mapInstShortName.find(szFactoryName);
    if(itFind == m_mapInstShortName.end())
    {
        return NULL;
    }

    return itFind->second.c_str();
}


/////////////////////////////////////////////////////////////////////////////////////
//  Unit Test area

#if RIDICT_UNIT_TEST_MODE

// Assign file paths to enable the feature
const char* g_szPath_ExtractNonMatchedResources = NULL;
const char* g_szPath_ExtractNonMatchedTesterBusResources = NULL; // "/u/aararaty/HwNameTest/NotInTBus.txt";
const char* g_szPath_ExtractNonMatched3rdPartyResources = NULL;
const char* g_szPath_ExtractHwTypesWithMultipleResources = NULL;
const char* g_szPath_ExtractAllRequestedTaskResourcesFromTaskXML = NULL;
const char* g_szPath_DumpDictionary = NULL; // "/u/aararaty/HwNameTest/DumpFinalMap.txt";

UT_SmcHwNameDictionary UT_debugDict;

void UT_SmcHwNameDictionary::DumpMapDataToFile(const char* szFileName)
{
    if(szFileName   &&   *szFileName)
    {
        if(SmcHwNameDictionary::GetInstance())
        {
            DumpX(SmcHwNameDictionary::GetInstance()->m_mapResToInstType, szFileName);
        }
    }
}


void UT_SmcHwNameDictionary::DumpX(const std::map<std::string, std::string>& mapToDump,
                                    const char* szFileName)
{
    if(!(szFileName   &&   *szFileName))
    {
        return;
    }

    std:map<std::string, std::string>::const_iterator it;

    DebugLogFile* pLogFile = NULL;

    if(szFileName)
    {
        pLogFile = new DebugLogFile(szFileName);
        if(!pLogFile->IsReady())
        {
            delete pLogFile;
            pLogFile = NULL;
        }
    }

    char buf[500];

    if(m_bDumtToStdout)
    {
        fprintf(stdout, "\n");
    }

    for(it = mapToDump.begin();   it != mapToDump.end();   ++it)
    {
        sprintf(buf, "%-30s%-30s\n", it->first.c_str(), it->second.c_str() );

        if(m_bDumtToStdout)
        {
            fprintf(stdout, buf);
        }

        if(pLogFile)
        {
            pLogFile->Write(buf);
        }
    }

    if(pLogFile)
    {
        delete pLogFile;
    }
}


void UT_SmcHwNameDictionary::ExtractNotMatchedResources(const char* szFileName)
{
    if(!(szFileName   &&   *szFileName))
    {
        return;
    }

    std:map<std::string, std::string>::const_iterator it;

    DebugLogFile* pLogFile = NULL;

    if(szFileName)
    {
        pLogFile = new DebugLogFile(szFileName);
        if(!pLogFile->IsReady())
        {
            delete pLogFile;
            pLogFile = NULL;
        }
    }

    char buf[500];

    if(m_bDumtToStdout)
    {
        fprintf(stdout, "\n");
    }

    const std::map<std::string, std::string>& mapToDump = SmcHwNameDictionary::GetInstance()->m_mapResToInstType;

    for(it = mapToDump.begin();   it != mapToDump.end();   ++it)
    {
        if(it->second.empty())
        {
            sprintf(buf, "%s\n", it->first.c_str());

            if(m_bDumtToStdout)
            {
                fprintf(stdout, buf);
            }

            if(pLogFile)
            {
                pLogFile->Write(buf);
            }
        }
    }

    if(pLogFile)
    {
        delete pLogFile;
    }
}


int UT_SmcHwNameDictionary::DiffXToData(const std::map<std::string, std::string>& mapToCmp, const char* szFileName)
{
    std::vector<UT_mapDiff> arrDiffs;

    DebugLogFile* pLogFile = NULL;

    if(szFileName)
    {
        pLogFile = new DebugLogFile(szFileName);
        if(!pLogFile->IsReady())
        {
            delete pLogFile;
            pLogFile = NULL;
        }
    }

    char buf[500];

    if(m_bDumtToStdout)
    {
        fprintf(stdout, "\n");
    }

    int n = DiffXToData(mapToCmp, arrDiffs);

    if(n > 0)
    {
        sprintf(buf, "%-30s | %-30s | %-30s |\n"
                     "------------------------------------------------------------------------------\n", 
                "Key", "Dictionary map", "Comparing map");

        if(m_bDumtToStdout)
        {
            fprintf(stdout, buf);
        }

        if(pLogFile)
        {
            pLogFile->Write(buf);
        }
    }

    for(int i = 0;   i < n;   ++i)
    {
        sprintf(buf, "%-30s | %-30s | %-30s |\n", arrDiffs[i].m_key.c_str(), 
                                               arrDiffs[i].m_val1.c_str(),
                                               arrDiffs[i].m_val2.c_str());

        if(m_bDumtToStdout)
        {
            fprintf(stdout, buf);
        }

        if(pLogFile)
        {
            pLogFile->Write(buf);
        }
    }

    if(pLogFile)
    {
        delete pLogFile;
    }

    return n;
}


int UT_SmcHwNameDictionary::DiffXToData(const std::map<std::string, std::string>& mapToCmp, 
                                                std::vector<UT_mapDiff>&  arrOfDiffs)
{
    if(NULL == SmcHwNameDictionary::GetInstance())
    {
        return -1;
    }

    const std::map<std::string, std::string>& mapSrc = SmcHwNameDictionary::GetInstance()->m_mapResToInstType;

    // Iterate through mapSrc
    std::map<std::string, std::string>::const_iterator it;
    std::map<std::string, std::string>::const_iterator itFind;

    for(it = mapSrc.begin();   it != mapSrc.end();   ++it)
    {
        itFind = mapToCmp.find(it->first);
        if(itFind == mapToCmp.end())
        {
            // Found only in main map
            arrOfDiffs.push_back(UT_mapDiff(it->first, it->second, "-"));
        }
        else if(!(it->second == itFind->second))
        {
            // Values are different
            arrOfDiffs.push_back(UT_mapDiff(it->first, it->second, itFind->second));
        }
    }

    // now iterate mapToCmp
    for(it = mapToCmp.begin();   it != mapToCmp.end();   ++it)
    {
        itFind = mapSrc.find(it->first);
        if(itFind == mapSrc.end())
        {
            // Found only in main map
            arrOfDiffs.push_back(UT_mapDiff(it->first, "-", it->second));
        }
    }

    return arrOfDiffs.size();
}


#endif



