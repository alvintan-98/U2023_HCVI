// CMOS_CURI.cpp : Defines the entry point for the DLL application.
//
// for epee usage use the define: __USING_EPEE__
//

#include "cmos_curi_internal.h"
#include "cmos_curi_interface.h"
#include "cmos_curi_compat.h"

//-------------- Trick the old corba interface into thinking it still has direct access
//----------------- to functions.

isgInterfaceEntryKey *internalKey = NULL;

isgInterfaceEntryKey *cmos_internal_which_key(const isgInterfaceEntryKey *inKey); 


isgInterfaceEntryKey *cmos_internal_which_key(const isgInterfaceEntryKey *inKey)
{
	if (inKey) return (isgInterfaceEntryKey *)inKey;

	if (internalKey) {
		internalKey->getEvtMgr().clear();
		return internalKey;
	}

	internalKey = new isgInterfaceEntryKey();
	try {
		internalKey->postCreateInit();
	} catch (...) { delete internalKey; internalKey = NULL; return NULL; }

	return internalKey;
}

//-------------------------------------------------------------------

CMOS_CURI_API const isgInterfaceEntryKey *isg_getNewInterface(void)
{
	return new isgInterfaceEntryKey();
}
//-------------------------------------------------------------------


CMOS_CURI_API void isg_set(const std::string& token, CURI_LONG value, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("void isg_set(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " value)", __FILE__, __LINE__);

	cmos_internal_which_key(key)->set(token, value);
}

CMOS_CURI_API void isg_set(const std::string& token, CURI_LONG value, CURI_LONG site, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("void isg_set(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " value, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)", __FILE__, __LINE__);

	cmos_internal_which_key(key)->set(token, value, site);
}

CMOS_CURI_API void isg_set(const std::string& token, CURI_LONG value, const i2iMap & siteMap, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("void isg_set(const std::string& token, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " value, i2iMap & siteMap)", __FILE__, __LINE__);

	cmos_internal_which_key(key)->set(token, value, siteMap);
}


CMOS_CURI_API void isg_set(const std::string& token, const std::string&  value, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("void isg_set(const std::string& token, const std::string&  value)", __FILE__, __LINE__);

	cmos_internal_which_key(key)->set(token, value);
}

CMOS_CURI_API void isg_set(const std::string& token, const std::string&  value, CURI_LONG site, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("isg_set(const std::string& token, const std::string&  value, " _CURI_STRINGIFY_(_CURI_LONG_FS_) " site)", __FILE__, __LINE__);

	cmos_internal_which_key(key)->set(token, value, site);
}


CMOS_CURI_API void isg_set(const std::string& token, const std::string&  value, const i2iMap & siteMap, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("void isg_set(const std::string& token, const std::string&  value, i2iMap & siteMap)", __FILE__, __LINE__);

	cmos_internal_which_key(key)->set(token, value, siteMap);
}

//-------------------------------------------------------------------

CMOS_CURI_API const std::string& isg_get(const std::string& token, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("const std::string& isg_get(const std::string& token)", __FILE__, __LINE__);

	return cmos_internal_which_key(key)->get(token);
}

CMOS_CURI_API const std::string& isg_get(const std::string& token, int site, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("const std::string& isg_get(const std::string& token, int site)", __FILE__, __LINE__);

	return cmos_internal_which_key(key)->get(token, site);
}

CMOS_CURI_API const int2Str& isg_get(const std::string& token, const i2iMap & siteMap, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("const int2Str& isg_get_array(const std::string& token, const i2iMap & siteMap)", __FILE__, __LINE__);

	return cmos_internal_which_key(key)->get(token, siteMap);
}

CMOS_CURI_API const int2Str& isg_get_allSites(const std::string& token, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("const int2Str& isg_get_array(const std::string& token)", __FILE__, __LINE__);

	return cmos_internal_which_key(key)->get_allSites(token);
}

//-------------------------------------------------------------------

CMOS_CURI_API const strArray& isg_getSarray(const std::string& token, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	return cmos_internal_which_key(key)->getSarray(token);
}

CMOS_CURI_API const strArray& isg_getSarray(const std::string& token, CURI_LONG site, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	return cmos_internal_which_key(key)->getSarray(token, site);
}

strArrayMap sam;

CMOS_CURI_API const strArrayMap& isg_getSarray(const std::string& token, const i2iMap & siteMap, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	return cmos_internal_which_key(key)->getSarray(token, siteMap);
}

CMOS_CURI_API const strArrayMap& isg_getSarray_allSites(const std::string& token, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	return cmos_internal_which_key(key)->getSarray_allSites(token);
}

//-------------------------------------------------------------------

CMOS_CURI_API const commandSequence& isg_get_commandSequence(const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->getEvtMgr().getCommandSequence();
}

//-------------------------------------------------------------------

CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, const isgInterfaceEntryKey *key) throw (CMOS_CURI_shutdown)
{
	static CMOS_CURI_exception e("const commandSequence& isg_invoke(const std::string& token)", __FILE__, __LINE__);

	bool ivkStatus = true;
	return cmos_internal_which_key(key)->invoke(ivkStatus, token);
}

CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, CURI_LONG site, const isgInterfaceEntryKey *key) throw (CMOS_CURI_shutdown)
{
	bool ivkStatus = true;
	return cmos_internal_which_key(key)->invoke(ivkStatus, token, site);
}


CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, const std::string& param, const isgInterfaceEntryKey *key) throw (CMOS_CURI_shutdown)
{
	bool ivkStatus = true;
	return cmos_internal_which_key(key)->invoke(ivkStatus, token, param);
}


CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, const std::string& param, CURI_LONG site, const isgInterfaceEntryKey *key) throw (CMOS_CURI_shutdown)
{
	bool ivkStatus = true;
	return cmos_internal_which_key(key)->invoke(ivkStatus, token, param, site);
}

CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, const i2iMap & siteMap, const isgInterfaceEntryKey *key) throw (CMOS_CURI_shutdown)
{
	bool ivkStatus = true;
	return cmos_internal_which_key(key)->invoke(ivkStatus, token, siteMap);
}

CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, const std::string& param, const i2iMap & siteMap, const isgInterfaceEntryKey *key) throw (CMOS_CURI_shutdown)
{
	bool ivkStatus = true;
	return cmos_internal_which_key(key)->invoke(ivkStatus, token, param, siteMap);
}

//-------------------------------------------------------------------

CMOS_CURI_API const commandSequence& isg_getSitesReady(i2iMap &sitesAvailable, const isgInterfaceEntryKey *key) throw (CMOS_CURI_exception &)
{
	static CMOS_CURI_exception e("isg_getSitesReady", __FILE__, __LINE__);

	return cmos_internal_which_key(key)->getSitesReady(sitesAvailable);
}

CMOS_CURI_API const i2iMap& isg_getSitesTesting(const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->getSitesTesting();
}


CMOS_CURI_API const commandSequence& isg_testingSites(const i2iMap & siteMap, const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->testingSites(siteMap);
}

CMOS_CURI_API const commandSequence& isg_testingSite(CURI_LONG site, CURI_LONG serialNumber, const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->testingSite(site, serialNumber);
}

CMOS_CURI_API const commandSequence& isg_setEndTest(const binInfoArray & bins, const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->setEndTest(bins);
}

CMOS_CURI_API const commandSequence& isg_setEndTest(CURI_LONG site, endTestStatus status, CURI_LONG softBin, CURI_LONG hardBin, bool retest, const std::string& softBinID, const std::string& hardBinID, const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->setEndTest(site, status, softBin, hardBin, retest, softBinID, hardBinID);
}

CMOS_CURI_API const commandSequence& isg_endActiveTests(const std::string &endType, const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->endActiveTests(endType);
}

//-------------------------------------------------------------------

CMOS_CURI_API const mapInfoArray& isg_getMapCoOrdinates(const i2iMap & siteMap, const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->getMapCoOrdinates(siteMap);
}

CMOS_CURI_API bool isg_getMapCoOrdinates(CURI_LONG site, CURI_LONG &X, CURI_LONG &Y, CURI_LONG &Z, const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->getMapCoOrdinates(site, X, Y, Z);
}

//-------------------------------------------------------------------

CMOS_CURI_API bool isg_setTesterSiteInfo(const siteInfoArray & info, const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->setTesterSiteInfo(info);
}

CMOS_CURI_API const siteInfoArray&  isg_getTesterSiteInfo(const i2iMap& siteMap, const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->getTesterSiteInfo(siteMap);
}

CMOS_CURI_API const siteInfoArray&  isg_getTesterSiteInfo(const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->getTesterSiteInfo();
}

CMOS_CURI_API const siteInfoArray&  isg_getSiteInfo(const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->getSiteInfo();
}

CMOS_CURI_API const siteInfoArray&  isg_getSiteInfo(const i2iMap& siteMap, const isgInterfaceEntryKey *key)
{
	return cmos_internal_which_key(key)->getSiteInfo(siteMap);
}
