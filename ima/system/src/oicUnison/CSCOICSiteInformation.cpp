#include "CSCOICSiteInformation.h"
#include <string>
#include "CSCOICHelper.h"

#include "CSCDatalog.h"

using namespace CSC;
using namespace CSC::OIC;

SiteInformation *SiteInformation::m_instance = 0;

void SiteInformation::update(
	unsigned int siteNumber, bool bPass, unsigned int uiHardBinNumber,
	unsigned int uiSoftBinNumber)
{
	wxMutexLocker lock(m_lock);

	AddSiteCount(siteNumber, m_totalCounts);

	if (bPass) {
		AddSiteCount(siteNumber, m_passCounts);
	} else
		AddSiteCount(siteNumber, m_failCounts);


	m_hardBinNumber[siteNumber] = uiHardBinNumber;
	m_softBinNumber[siteNumber] = uiSoftBinNumber;

	if (uiHardBinNumber != Datalog::MissingUInt) {
		std::map<unsigned int,std::map<unsigned int,unsigned int> >::
		  iterator sitePos = m_hardBinCount.find(siteNumber);
		if (sitePos == m_hardBinCount.end()) {
			std::map<unsigned int,unsigned int>map;
			map[uiHardBinNumber] = 1;
			m_hardBinCount.insert(std::make_pair(siteNumber, map));
		} else {
			std::map<unsigned int,unsigned int>::iterator binPos =
			  sitePos->second.find(uiHardBinNumber);
			if (binPos == sitePos->second.end()) {
				sitePos->second[uiHardBinNumber] = 1;
			} else {
				++binPos->second;
			}
		}
	}
	if (uiSoftBinNumber != Datalog::MissingUInt) {
		std::map<unsigned int,std::map<unsigned int,unsigned int> >::
		  iterator sitePos = m_softBinCount.find(siteNumber);
		if (sitePos == m_softBinCount.end()) {
			std::map<unsigned int,unsigned int>map;
			map[uiSoftBinNumber] = 1;
			m_softBinCount.insert(std::make_pair(siteNumber, map));
		} else {
			std::map<unsigned int,unsigned int>::iterator binPos =
			  sitePos->second.find(uiSoftBinNumber);
			if (binPos == sitePos->second.end()) {
				sitePos->second[uiSoftBinNumber] = 1;
			} else {
				++binPos->second;
			}
		}
	}
}

void SiteInformation::setBinNames( unsigned int uiHardBinNumber, unsigned int uiSoftBinNumber,
								   std::string sHardBinName, std::string sSoftBinName )
{
	m_hardBinName[uiHardBinNumber] = sHardBinName;
	m_softBinName[uiSoftBinNumber] = sSoftBinName;
}

void SiteInformation::setHardBinName( unsigned int uiHardBinNumber, std::string sHardBinName)
{
	m_hardBinName[uiHardBinNumber] = sHardBinName;
}
void SiteInformation::setSoftBinName( unsigned int uiSoftBinNumber, std::string sSoftBinName )
{
	m_softBinName[uiSoftBinNumber] = sSoftBinName;
}

void SiteInformation::resetPassFailInfo()
{
	wxMutexLocker lock(m_lock);
	m_passCounts.clear();
	m_failCounts.clear();
	m_totalCounts.clear();
	m_hardBinNumber.clear();
	m_softBinNumber.clear();
	m_hardBinCount.clear();
	m_softBinCount.clear();
}

void SiteInformation::resetAll()
{
	wxMutexLocker lock(m_lock);
	m_passCounts.clear();
	m_failCounts.clear();
	m_totalCounts.clear();
	m_hardBinNumber.clear();
	m_hardBinName.clear();
	m_softBinNumber.clear();
	m_softBinName.clear();
	m_hardBinCount.clear();
	m_softBinCount.clear();
}

unsigned int SiteInformation::getCount(unsigned int siteNumber,
				const std::map< unsigned int, std::map<unsigned int,unsigned int> >& mCounts) const
{//mCounts - map<testhead_num, map<sitenumber, count>>

	wxMutexLocker lock(m_lock);
	unsigned int count = 0;
	if (siteNumber == AllSites) {
		for(std::map<unsigned int, std::map<unsigned int,unsigned int> >::const_iterator thIt =
			mCounts.begin(); thIt != mCounts.end(); ++thIt) {

			for (std::map<unsigned int,unsigned int>::const_iterator pos =
			  (thIt->second).begin(); pos != (thIt->second).end(); ++pos) {
				count += pos->second;
			}
		}
	} else

		if (siteNumber >= AllTesthead_N_Sites && siteNumber <= AllTesthead_0_Sites ) {
			unsigned int tsthdNumber = AllTesthead_0_Sites - siteNumber;
			std::map<unsigned int, std::map<unsigned int,unsigned int> >::const_iterator
				thIt = mCounts.find(tsthdNumber);
			if( thIt != mCounts.end() ){

				const std::map<unsigned int,unsigned int>& thCounts = thIt->second;

				for (std::map<unsigned int,unsigned int>::const_iterator pos =
					 thCounts.begin(); pos != thCounts.end(); ++pos) {
						count += pos->second;}
				}
			}
		 else {
			for(std::map<unsigned int, std::map<unsigned int,unsigned int> >::const_iterator thIt =
				mCounts.begin(); thIt != mCounts.end(); ++thIt) {

				std::map<unsigned int,unsigned int>::const_iterator pos = (thIt->second).find(siteNumber);
				if (pos != (thIt->second).end()) {
					count = pos->second;
					break;
				}
			}
	}
	return count;
}

unsigned int SiteInformation::getPassCount(unsigned int siteNumber) const
{
	return getCount( siteNumber, m_passCounts);
}
unsigned int SiteInformation::getFailCount(unsigned int siteNumber) const
{
	return getCount( siteNumber, m_failCounts);
}

unsigned int SiteInformation::getTotalCount(unsigned int siteNumber) const
{
	return getCount( siteNumber, m_totalCounts);
}

float SiteInformation::getPassYield(unsigned int siteNumber) const
{
	float yield = 0;
	unsigned int passCount = getPassCount(siteNumber);
	unsigned int totalCount = getTotalCount(siteNumber);
	if (totalCount > 0) {
		yield = static_cast<float>(passCount) / static_cast<float>(totalCount);
		yield *= 100.0;
	}
	return yield;
}

float SiteInformation::getFailYield(unsigned int siteNumber) const
{
	float yield = 0;
	unsigned int failCount = getFailCount(siteNumber);
	unsigned int totalCount = getTotalCount(siteNumber);
	if (totalCount > 0) {
		yield = static_cast<float>(failCount) / static_cast<float>(totalCount);
		yield *= 100.0;
	}
	return yield;
}

unsigned int SiteInformation::getHardBinNumber(unsigned int siteNumber) const
{
	wxMutexLocker lock(m_lock);
	unsigned int binNumber = Datalog::MissingUInt;
	std::map<unsigned int,unsigned int>::const_iterator pos =
	  m_hardBinNumber.find(siteNumber);
	if (pos != m_hardBinNumber.end()) {
		binNumber = pos->second;
	}
	return binNumber;
}

std::string SiteInformation::getHardBinName(unsigned int siteNumber) const
{
	wxMutexLocker lock(m_lock);

	std::map<unsigned int,unsigned int>::const_iterator pos = m_hardBinNumber.find(siteNumber);

	if (pos != m_hardBinNumber.end()) {
		unsigned int binNumber = pos->second;

		std::map<unsigned int,std::string>::const_iterator itName = m_hardBinName.find(binNumber);

		if (itName != m_hardBinName.end()) {
			return itName->second;
		}
	}

	return "";
}

unsigned int SiteInformation::getSoftBinNumber(unsigned int siteNumber) const
{
	wxMutexLocker lock(m_lock);
	unsigned int binNumber = Datalog::MissingUInt;
	std::map<unsigned int,unsigned int>::const_iterator pos =
	  m_softBinNumber.find(siteNumber);
	if (pos != m_softBinNumber.end()) {
		binNumber = pos->second;
	}
	return binNumber;
}

std::string SiteInformation::getSoftBinName(unsigned int siteNumber) const
{
	wxMutexLocker lock(m_lock);

	std::string binName;

	std::map<unsigned int, unsigned int>::const_iterator pos =
	  m_softBinNumber.find(siteNumber);

	if (pos != m_softBinNumber.end()) {
		unsigned int binNumber = pos->second;

		std::map<unsigned int,std::string>::const_iterator itName = m_softBinName.find(binNumber);

		if (itName != m_softBinName.end()) {
			return itName->second;
		}
	}

	return binName;
}

unsigned int SiteInformation::getBinCount(unsigned int binNumber,
  unsigned int siteNumber,
  const std::map<unsigned int,std::map<unsigned int,unsigned int> >& binCount) const
{
	wxMutexLocker lock(m_lock);
	unsigned int count = 0;
	if (siteNumber == AllSites) {
		std::map<unsigned int,std::map<unsigned int,unsigned int> >::const_iterator sitePos;
		for ( sitePos = binCount.begin(); sitePos != binCount.end(); ++sitePos) {

			std::map<unsigned int,unsigned int>::const_iterator binPos =
			  sitePos->second.find(binNumber);

			if (binPos != sitePos->second.end()) {
				count += binPos->second;
			}
		}
	} else

		if (siteNumber >= AllTesthead_N_Sites && siteNumber <= AllTesthead_0_Sites ) {
			unsigned int tsthdNumber = AllTesthead_0_Sites - siteNumber;

			std::map<unsigned int,std::map<unsigned int,unsigned int> >::const_iterator sitePos;
			for ( sitePos = binCount.begin(); sitePos != binCount.end(); ++sitePos) {

				unsigned int siteTsthdNumber =

				Helper::GetThFromSite(sitePos->first);//AA.

				if(tsthdNumber == siteTsthdNumber) {

					std::map<unsigned int,unsigned int>::const_iterator binPos =
						sitePos->second.find(binNumber);

					if (binPos != sitePos->second.end()) {
						count += binPos->second;
					}
				}
			}

		}
	else {
		std::map<unsigned int,std::map<unsigned int,unsigned int> >::
		  const_iterator sitePos = binCount.find(siteNumber);
		if (sitePos != binCount.end()) {
			std::map<unsigned int,unsigned int>::const_iterator binPos =
			  sitePos->second.find(binNumber);
			if (binPos != sitePos->second.end()) {
				count = binPos->second;
			}
		}
	}
	return count;
}

unsigned int SiteInformation::getHardBinCount(unsigned int binNumber,
  unsigned int siteNumber) const
{
	return getBinCount( binNumber, siteNumber, m_hardBinCount);
}

unsigned int SiteInformation::getSoftBinCount(unsigned int binNumber,
  unsigned int siteNumber) const
{
	return getBinCount( binNumber, siteNumber, m_softBinCount);
}

float SiteInformation::getHardBinYield(unsigned int binNumber,
  unsigned int siteNumber) const
{
	float yield = 0;
	unsigned int count = getHardBinCount(binNumber, siteNumber);
	unsigned int totalCount = getTotalCount(siteNumber);
	if (totalCount > 0) {
		yield = static_cast<float>(count) / static_cast<float>(totalCount);
		yield *= 100.0;
	}
	return yield;
}

float SiteInformation::getSoftBinYield(unsigned int binNumber,
  unsigned int siteNumber) const
{
	float yield = 0;
	unsigned int count = getSoftBinCount(binNumber, siteNumber);
	unsigned int totalCount = getTotalCount(siteNumber);
	if (totalCount > 0) {
		yield = static_cast<float>(count) / static_cast<float>(totalCount);
		yield *= 100.0;
	}
	return yield;
}
void SiteInformation::AddSiteCount(unsigned int siteNumber,
							  std::map< unsigned int, std::map<unsigned int,unsigned int> >& mCounts)
{
	unsigned int tsthdNumber = Helper::GetThFromSite(siteNumber);//AA.

	std::map<unsigned int,unsigned int>::iterator countPos;

	std::map<unsigned int, std::map<unsigned int,unsigned int> >::iterator
	thIt = mCounts.find(tsthdNumber);

	if( thIt != mCounts.end() ){
		countPos = (thIt->second).find(siteNumber);
		if (countPos == (thIt->second).end()) {
			mCounts[tsthdNumber][siteNumber] = 1;
		} else {
		++countPos->second; }
	}else
	{
		std::map<unsigned int,unsigned int> mpTh;
		mpTh[siteNumber] = 1;
		mCounts[tsthdNumber] = mpTh;
	}
}

