#ifndef _PHSERVER_IMPL_INCLUDED_

#include "robotInterface.h" // The auto generated class.
#include <fstream>


#define NS_IF com::credence::apps::isg::interfaceControl::robots




class robotIF : 
		public POA_com::credence::apps::isg::interfaceControl::robots,
			public PortableServer::RefCountServantBase
{

private:
	void terminate_curi_server(int timeToShutdown);
	std::ofstream& m_dbgStream;

public:
	robotIF(std::ofstream& dbgStream) : m_dbgStream(dbgStream) {}
	virtual ~robotIF();


	void setL(const char *token, CORBA::Long value);
	void setL_site(const char *token, CORBA::Long value, CORBA::Long site);
	void setL_siteList(const char *token, CORBA::Long value, const NS_IF::siteArray& siteList);

	NS_IF::commandSequence* invoke(const char* token);
	NS_IF::commandSequence* invoke_site(const char* token, CORBA::Long site);
	NS_IF::commandSequence* invoke_siteList(const char* token, const NS_IF::siteArray& siteList);

    NS_IF::commandSequence* invoke_param(const char* token, const char* param);
    NS_IF::commandSequence* invoke_site_param(const char* token, const char* param, CORBA::Long site);
    NS_IF::commandSequence* invoke_siteList_param(const char* token, const char* param, const NS_IF::siteArray& siteList);


	void setS(const char *token, const char *value);
	void setS_site(const char *token, const char *value, CORBA::Long site);
	void setS_siteList(const char *token, const char *value, const NS_IF::siteArray& siteList);

	char* getS(const char *token);
	char* getS_site(const char *token, CORBA::Long site);
	NS_IF::siteStrArray* getS_siteList(const char *token, const NS_IF::siteArray& siteList);
	NS_IF::siteStrArray* robotIF::getS_allSites(const char *token);

	NS_IF::strArray* getSarray(const char* token);
	NS_IF::strArray* getSarray_site(const char* token,  CORBA::Long site);
	NS_IF::siteStrsArray* getSarray_siteList(const char* token, const NS_IF::siteArray& siteList);
	NS_IF::siteStrsArray* getSarray_allSites(const char* token);

		
    NS_IF::sitesReady* getSitesReady();
    NS_IF::commandSequence* testingSites(const NS_IF::siteArray& siteList);
	NS_IF::commandSequence* testingSite(CORBA::Long site, CORBA::Long serialNumber);

    NS_IF::commandSequence* setEndTest(const NS_IF::binInfoArray& bins);
    NS_IF::commandSequence* setEndTestSite(CORBA::Long site, CORBA::Long status, CORBA::Long softBin, CORBA::Long hardBin, CORBA::Boolean retest, const char* softBinName, const char* hardBinName);
    NS_IF::mapInfoArray* getMapInfo(const NS_IF::siteArray& siteList);

    void setTesterSiteInfo(const NS_IF::siteInfoArray& testerSiteInfo);
    NS_IF::siteInfoArray* getSiteInfo(const NS_IF::siteArray& siteList);
		
};



#define _PHSERVER_IMPL_INCLUDED_
#endif // _PHSERVER_IMPL_INCLUDED_
