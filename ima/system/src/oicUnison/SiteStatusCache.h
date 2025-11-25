#ifndef _SITE_STATUS_CACHE_H_
#define _SITE_STATUS_CACHE_H_

#include <vector>
#include <map>
#include <set>

class SiteStatusCache {
public:

	SiteStatusCache():m_loadedMaxSites(0){};

	void defineLoadedSites(int moduleId, int maxSites, std::vector<int>& sitesList);
	void defineSelectedSites(int moduleId, int maxSites, std::vector<int>& sitesList);

	bool isModuleDefined(int moduleID);
	bool getModuleSites(int moduleID, std::set<int>& moduleSites);
	int getNumberOfLoadedSites(){return m_loadedMaxSites;}
	bool getChangedSites(int moduleId, std::vector<int>& enSites, std::vector<int>& disSites);
	void getSelectedSites(std::vector<unsigned int>& siteNumbers);

private:
	bool getSiteState(int siteNum, std::vector<int>& sites);
private:
	std::map< int, std::vector<int> > m_loadedSites;//map from moduleId to vector of sites
	std::map< int, std::vector<int> > m_selectedSites;//map from moduleId to vector of sites

	std::map< int, std::vector<int> > m_prevSelectedSites;
	int m_loadedMaxSites;

	std::map< int, std::set<int> > m_moduleSites;
};

#endif //_SITE_STATUS_CACHE_H_
