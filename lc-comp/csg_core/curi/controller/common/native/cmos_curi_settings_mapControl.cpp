#include "cmos_curi_platform.h"
#include "curi_utils_thread.h"
#include "cmos_curi_settings_mapControl.h"

using namespace curi::settings;


mapControl::mapControl() : m_crit(true), m_firstSite(0, 0, 0)
{
	m_isMapping = false;
	m_mapSize = 8.0 * 2.54 * 1e4; // Just default to 8 inch wafer
	m_mapDieSize_x = 1.0; // So no devide by zero errors
	m_mapDieSize_y = 1.0; // So no devide by zero errors
	m_mapDieSize_z = 1.0; // So no devide by zero errors
	m_mapOriginRotation = 0.0; // Origin in standard cartisian plain, lower left corner
	m_mapFlatRotation = 0.0; // Flat at bottom of wafer.
	m_site2offset.clear();
	m_xTrans = 1;
	m_yTrans = 1;
	m_zTrans = 1;

    m_crit.release();
}

mapControl::~mapControl()
{
    curi::utilities::MutexEntryLock l(m_crit);
	m_site2offset.clear();
}

bool mapControl::resetMappingSiteOffsets(int32_t numSites, bool zeroBased)
{
    curi::utilities::MutexEntryLock l(m_crit);
	m_site2offset.clear(); // We dont check the numSites < 1 here as that is already checked in
	                     // the site control class.

	m_xTrans = 1; // clear the translations if offsets have been reset.
	m_yTrans = 1;
	m_zTrans = 1;

	m_firstSite.xOffset = 0;
	m_firstSite.yOffset = 0;
	m_firstSite.zOffset = 0;


	int32_t idx = 0, addMe = 0;
	if (!zeroBased) addMe = 1;

	for (idx = 0;idx < numSites; idx++) {
		m_site2offset[idx + addMe] = _coOrdOffset_(idx, idx);
	}

	return true;
}

bool mapControl::siteOffset(int32_t site, int32_t x, int32_t y, int32_t z)
{
    curi::utilities::MutexEntryLock l(m_crit);
	if (!m_isMapping) return false;

	long2coOrdOffset::iterator iter = m_site2offset.find(site);

	try {
		if (iter == m_site2offset.end()) m_site2offset[site] = _coOrdOffset_(x, y, z);
		else {
			iter->second.xOffset = (x * m_xTrans);
			iter->second.yOffset = (y * m_yTrans);
			iter->second.zOffset = (z * m_zTrans);
		}
	} catch (...) { return false; }
	return true;
}

bool mapControl::setSiteLocation(int32_t site, int32_t x, int32_t y, int32_t z)
{ // Everything is referenced from first site
    curi::utilities::MutexEntryLock l(m_crit);
	if (!m_isMapping) return false;
	long2coOrdOffset::iterator iter = m_site2offset.find(site);
	if (iter == m_site2offset.end()) return false;

	try {
		m_firstSite.xOffset = x - iter->second.xOffset;
		m_firstSite.yOffset = y - iter->second.yOffset;
		m_firstSite.zOffset = z - iter->second.zOffset;
	}
	catch (...) { return false; }

	return true;

}

bool mapControl::setSiteLocation(int32_t x, int32_t y, int32_t z)
{
    curi::utilities::MutexEntryLock l(m_crit);
	if (!m_isMapping) return false;
	m_firstSite.xOffset = x;
	m_firstSite.yOffset = y;
	m_firstSite.zOffset = z;

	return true;
}

bool mapControl::getSiteLocation(int32_t site, int32_t& x, int32_t& y, int32_t& z)
{ // Everything is referenced from first site
    curi::utilities::MutexEntryLock l(m_crit);
	if (!m_isMapping) return false;
	long2coOrdOffset::iterator iter = m_site2offset.find(site);
	if (iter == m_site2offset.end()) return false;

	try {
		x = m_firstSite.xOffset + iter->second.xOffset;
		y = m_firstSite.yOffset + iter->second.yOffset;
		z = m_firstSite.zOffset + iter->second.zOffset;
	}
	catch (...) { return false; }

	return true;

}

bool mapControl::tranlateToSiteZero(int32_t site, int32_t &X, int32_t &Y, int32_t &Z)
{
    curi::utilities::MutexEntryLock l(m_crit);
	if (!m_isMapping) return false;
	if (site == 0) return true; // already site 0

	long2coOrdOffset::iterator iter = m_site2offset.find(site);
	if (iter == m_site2offset.end()) return false;

	try {
		X = (int32_t) ((double)X - iter->second.xOffset);
		Y = (int32_t) ((double)Y - iter->second.yOffset);
		Z = (int32_t) ((double)Z - iter->second.zOffset);
	}
	catch (...) { return false; }

	return true;

}

bool mapControl::mapSiteOffsetTranslation(int32_t x, int32_t y, int32_t z)
{
    curi::utilities::MutexEntryLock l(m_crit);
	if (!m_isMapping) return false;

	// Return true if there was a translation change, else false.
	bool b = ((m_xTrans != x) || (m_yTrans != y) || (m_zTrans != z));
	if (!b) return false; // No translation change, so dont bother.


	long2coOrdOffset::iterator iter;
	
	for (iter = m_site2offset.begin(); iter != m_site2offset.end(); iter++) {
		if (x != m_xTrans) iter->second.xOffset *= x; 
		if (y != m_yTrans) iter->second.yOffset *= y; 
		if (z != m_zTrans) iter->second.zOffset *= z; 
	}

	m_xTrans = x;
	m_yTrans = y;
	m_zTrans = z;

	return true;
}


bool mapControl::getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, int32_t& centerX, int32_t& centerY, bool& upPositive, bool& rightPositive)
{
    curi::utilities::MutexEntryLock l(m_crit);
	if (!m_isMapping) return false;

	units = "Millimeters";
	mapSize = (m_mapSize/1000.0);

	dieHeight = (m_mapDieSize_y/1000.0);
	dieWidth = (m_mapDieSize_x/1000.0);

	int32_t mOr = (int32_t)m_mapOriginRotation % 360;
	if (mOr < 90) {
		upPositive = true;
		rightPositive = true;
	}
	else if (mOr < 180) {
		upPositive = false;
		rightPositive = true;
	}
	else if (mOr < 270) {
		upPositive = false;
		rightPositive = false;
	}
	else {
		upPositive = true;
		rightPositive = false;
	}

	int32_t fOr = (int32_t)m_mapFlatRotation % 360;
	if (fOr < 90) mapOrientation = "Down";
	else if (fOr < 180) mapOrientation = "Left";
	else if (fOr < 270) mapOrientation = "Up";
	else mapOrientation = "Right";

   //  long& centerX, long& centerY // Need to set these...

	return true;
}

