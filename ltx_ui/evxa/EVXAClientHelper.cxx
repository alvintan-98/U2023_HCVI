// EVXA CLient Helper Class.
// This stuff is to help clients in the IMA environment.


#include "EVXAClientHelper.hxx"
#include <sys/types.h>
#include <fcntl.h>
#include "EVXAHelper.hxx"
#include "ProgramControl.hxx"
#include "ProgramControlSingle.hxx"



// Implementation of EVXAClientHelper class

const int EVXAClientHelper::SITES_PER_WORD = 32;
int  EVXAClientHelper::m_numModules = 0;
bool EVXAClientHelper::m_loadedProgram = false;
ProgramControl* EVXAClientHelper::m_program = NULL; // pointer to this procces ProgramControl. 
int EVXAClientHelper::m_loadedSiteArrSize = 0;
int * EVXAClientHelper::m_loadedSiteArr = NULL;
std::map<int, std::vector<int> > EVXAClientHelper::m_overallLoadedSites;
std::map<int, ProgramControlSingle* > EVXAClientHelper::m_programControlSingle;


bool EVXAClientHelper::ILoadedProgram()
{
    return m_loadedProgram;
}


void EVXAClientHelper::SetLoadedProgram(bool ld_prg, ProgramControl* program)
{
    m_loadedProgram = ld_prg;
    m_program = program;
}


void EVXAClientHelper::StoreLoadedSites(int max_site, std::vector<int> site_arr)
{
    if (ILoadedProgram() == true) 
    {
	if (m_loadedSiteArr != NULL) 
	{
	    DeleteLoadedSiteArr();
	}
	int msize =  site_arr.size();
	m_loadedSiteArrSize = max_site + 1;
	m_loadedSiteArr = new int[m_loadedSiteArrSize];
	m_loadedSiteArr[0] = 0;  // this index is not used so mark it 0;
	int count = 1;
	  
	for (int ii=0; ii<msize; ii++) 
	{
	    for (int jj=0; jj<SITES_PER_WORD; jj++) 
	    {
		if (count >= m_loadedSiteArrSize)
		{
		    ii = msize; // break from ii for loop
		    break;  // break from jj for loop
		}		    
		m_loadedSiteArr[count++] = (site_arr[ii] & (1 << jj)) ? 1 : 0;
	    }	
	}
    }
}


void EVXAClientHelper::StoreLoadedSitesPerModule(std::vector<int> moduleSiteList, int iModule)
{
    int num_mod = GetNumModules();;
    if (iModule < num_mod)
    {
	m_overallLoadedSites[iModule] = moduleSiteList;
    }
}


void EVXAClientHelper::StoreProgramControlSingle(int iModule, ProgramControlSingle* pSingle)
{
    int num_mod = GetNumModules();
    if (iModule < num_mod)
    {
	m_programControlSingle[iModule] = pSingle;
    }

}


void EVXAClientHelper::SendLoadedSites()
{
    if ((m_loadedProgram == true) && (m_program != NULL) && (m_loadedSiteArr != NULL) && (m_loadedSiteArrSize > 0)) 
    {
	m_program->setLoadedSites(m_loadedSiteArrSize, m_loadedSiteArr);
    }
}


void EVXAClientHelper::DeleteLoadedSiteArr()
{
    if (m_loadedSiteArr != NULL)
    {
	delete []m_loadedSiteArr;
	m_loadedSiteArr = NULL;
	m_loadedSiteArrSize = 0;
    }
}


int EVXAClientHelper::GetModuleForSite(int siteNum)
{
    static bool mapInitialized = false;
    int num_mod = GetNumModules();
    if (mapInitialized == false)
    {
	if ((int)m_overallLoadedSites.size() == num_mod)
	{
	    mapInitialized = true;
	}
	else
	{
	    // Need to get LoadedSites per module   
	    bool result = UpdateLoadedSitesPerModule();
	    if (result)
		mapInitialized = true;
	}
    }
    int result = -1;
    int xsite = siteNum - 1;  // bit0 is site 1
    int base_site = xsite % SITES_PER_WORD;
    int base_vector = xsite / SITES_PER_WORD;
    if (mapInitialized == true)
    {
	for(int ii = 0; ii < num_mod; ii++)
	{
	    // check if base vector is within the map
	    if (base_vector < (int)m_overallLoadedSites[ii].size())
	    {
		if (m_overallLoadedSites[ii][base_vector] & (1 << base_site))
		{
		    result = ii;
		    break; // get out of for loop
		}
	    }		
	}
    }
    return result;
}


bool EVXAClientHelper::UpdateLoadedSitesPerModule()
{
    bool result = false;
    int num_mod = GetNumModules();
    for (int ii = 0; ii < num_mod; ++ii)
    {
	ProgramControlSingle *i_program = m_programControlSingle[ii];
	if (i_program != NULL)
	{
	    result = true;
	    int num_sites = i_program->getNumberOfLoadedSitesModule();
	    int *site_array = i_program->getLoadedSitesModule();
	    int num_words = (num_sites / SITES_PER_WORD) + 1;
	    std::vector<int> wordList;
	    for (int zz = 0; zz < num_words; zz++)
	    {
		int vec_word = 0;
		for (int jj = 0; jj < SITES_PER_WORD; jj++)
		{
		    int cur_site = (SITES_PER_WORD*zz)+jj+1;
		    if (cur_site < num_sites)
		    {
			if (site_array[cur_site] == 1)
			{
			    vec_word |= (1 << jj);
			}
		    }
		    else
		    {
			break;  // break from for loop
		    }	
		}
		wordList.push_back(vec_word);
	    }
	    m_overallLoadedSites[ii] = wordList;
	}
    }
    return result;
}

int EVXAClientHelper::GetNumModules()
{
    static bool initialized = false;
    if (initialized == false)
    {
	initialized = true;
	m_numModules = EVXAHelper::getInstance().getNumberOfModules();
    }
    return m_numModules;
}
