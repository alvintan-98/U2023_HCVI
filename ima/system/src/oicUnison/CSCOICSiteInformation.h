#ifndef  _CSC_OIC_SITE_INFORMATION_H_

#include <map>
#include <string>
#include <wx/thread.h>
#include "CSCOICDefs.h"

namespace CSC {
namespace OIC {

class SiteInformation
{
public:
	static SiteInformation *getInstance() {
		if (m_instance == 0) {
			m_instance = new SiteInformation;
		}
		return m_instance;
	}

	static void unload() {
		delete m_instance;
		m_instance = 0;
	}

	void update(
	unsigned int siteNumber, bool bPass, unsigned int uiHardBinNumber, unsigned int uiSoftBinNumber);

	void setBinNames(unsigned int uiHardBinNumber, unsigned int uiSoftBinNumber,
					 std::string sHardBinName, std::string sSoftBinName );
	void setHardBinName( unsigned int uiHardBinNumber, std::string sHardBinName);
	void setSoftBinName( unsigned int uiSoftBinNumber, std::string sSoftBinName);


	void resetAll();
	void resetPassFailInfo();

	unsigned int getPassCount(unsigned int siteNumber = AllSites)
	  const;
	unsigned int getFailCount(unsigned int siteNumber = AllSites)
	  const;
	unsigned int getTotalCount(unsigned int siteNumber = AllSites)
	  const;
	float getPassYield(unsigned int siteNumber = AllSites) const;
	float getFailYield(unsigned int siteNumber = AllSites) const;

	unsigned int getHardBinNumber(unsigned int siteNumber) const;
	std::string getHardBinName(unsigned int siteNumber) const;

	unsigned int getSoftBinNumber(unsigned int siteNumber) const;
	std::string getSoftBinName(unsigned int siteNumber) const;

	unsigned int getHardBinCount(unsigned int binNumber,
	  unsigned int siteNumber = AllSites) const;
	unsigned int getSoftBinCount(unsigned int binNumber,
	  unsigned int siteNumber = AllSites) const;

	float getHardBinYield(unsigned int binNumber,
	  unsigned int siteNumber = AllSites) const;
	float getSoftBinYield(unsigned int binNumber,
	  unsigned int siteNumber = AllSites) const;

private:
	SiteInformation() {}
	~SiteInformation() {}
	SiteInformation(const SiteInformation& source);
	SiteInformation& operator=(const SiteInformation& source);

	unsigned int getCount(unsigned int siteNumber,
									const std::map< unsigned int, std::map<unsigned int,unsigned int> >& vCounts) const;

	void AddSiteCount(unsigned int siteNumber,
							  std::map<unsigned int, std::map<unsigned int,unsigned int> >& vCounts);

	unsigned int getBinCount(unsigned int binNumber, unsigned int siteNumber,
	const std::map<unsigned int,std::map<unsigned int,unsigned int> >& binCount) const;


	static SiteInformation *m_instance;

	mutable wxMutex m_lock;

	std::map< unsigned int,std::map<unsigned int,unsigned int> > m_passCounts;
	std::map< unsigned int,std::map<unsigned int,unsigned int> >m_failCounts;
	std::map< unsigned int,std::map<unsigned int,unsigned int> >m_totalCounts;

	std::map<unsigned int,unsigned int>m_hardBinNumber;
	std::map<unsigned int,std::string>m_hardBinName;//map from hardBinNumber to hardBinName
	std::map<unsigned int,unsigned int>m_softBinNumber;//map from softBinNumber to softBinName
	std::map<unsigned int,std::string>m_softBinName;
	std::map<unsigned int,std::map<unsigned int,unsigned int> >m_hardBinCount;
	std::map<unsigned int,std::map<unsigned int,unsigned int> >m_softBinCount;
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_SITE_INFORMATION_H_
#endif //_CSC_OIC_SITE_INFORMATION_H_
