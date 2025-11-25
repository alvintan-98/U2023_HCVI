#include <iostream>
#include "SiteStatusCache.h"

void SiteStatusCache::defineLoadedSites(int moduleId, int maxSites, std::vector<int>& sitesList)
{
	if( m_loadedSites[moduleId] == sitesList )
		return;

	m_loadedSites[moduleId] = sitesList;

	m_selectedSites[moduleId] = sitesList;
	m_prevSelectedSites[moduleId] = sitesList;

	m_loadedMaxSites = maxSites;

	getModuleSites(moduleId, m_moduleSites[moduleId]);
}

void SiteStatusCache::defineSelectedSites(int moduleId, int maxSites, std::vector<int>& sitesList)
{
	m_prevSelectedSites[moduleId] = m_selectedSites[moduleId];
	m_selectedSites[moduleId] = sitesList;
}

void SiteStatusCache::getSelectedSites(std::vector<unsigned int>& siteNumbers)
{
	bool siteState;
	std::set<int>::const_iterator it;

	int moduleCount = m_loadedSites.size();
	for(int moduleId = 0; moduleId < moduleCount; ++moduleId) {

		std::set<int>& moduleSites = m_moduleSites[moduleId];
		for(it = moduleSites.begin(); it != moduleSites.end();++it) {

			int iSite = *it;
			siteState = getSiteState(iSite, m_selectedSites[moduleId]);
			if(siteState) {
				siteNumbers.push_back(iSite+1);
			}

		}

	}
}

bool SiteStatusCache::getChangedSites(int moduleId, std::vector<int>& enSites, std::vector<int>& disSites)
{
	enSites.clear();
	disSites.clear();
	std::set<int>& moduleSites = m_moduleSites[moduleId];

	bool statePrev;
	bool stateCurr;
	std::set<int>::const_iterator it;
	for(it = moduleSites.begin(); it != moduleSites.end();++it) {

		statePrev = getSiteState(*it, m_prevSelectedSites[moduleId]);
		stateCurr = getSiteState(*it, m_selectedSites[moduleId]);
		if (!statePrev && stateCurr) {
			enSites.push_back(*it+1);
		} else if (statePrev && !stateCurr) {
			disSites.push_back(*it+1);
		}
	}

	return true;
}

bool SiteStatusCache::isModuleDefined(int moduleID)
{
	return m_loadedSites.find(moduleID) != m_loadedSites.end();
}


bool SiteStatusCache::getSiteState(int siteNum, std::vector<int>& sites)
{
	bool bSelected = sites[siteNum / (sizeof(int) * 8)] & (1 << siteNum % (sizeof(int) * 8));
	return bSelected;
}


bool SiteStatusCache::getModuleSites(int moduleID, std::set<int>& moduleSites)
{
	if(!isModuleDefined(moduleID))
		return false;

	moduleSites.clear();

	std::vector<int>::const_iterator iter = m_loadedSites[moduleID].begin();
	int iPos = 0;
	for (; iter != m_loadedSites[moduleID].end(); ++iter)
	{
		int iMask = 1;
		for (unsigned int i = 0; i < (sizeof(int) * 8); ++i, ++iPos)
		{
			if ((*iter) & iMask)
				moduleSites.insert(iPos);

			iMask <<= 1;
		}
	}
	return true;
}
