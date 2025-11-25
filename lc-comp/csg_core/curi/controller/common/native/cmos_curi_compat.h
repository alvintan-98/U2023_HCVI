#ifndef _CMOS_CURI_COMPAT_HEADER_INCLUDED_ // Picket fence


CMOS_CURI_API const isgInterfaceEntryKey*  isg_getNewInterface(void);
CMOS_CURI_API void isg_ShutdownInterface(const isgInterfaceEntryKey* key);
CMOS_CURI_API void isg_set(const std::string& token, CURI_LONG value, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);
CMOS_CURI_API void isg_set(const std::string& token, CURI_LONG value, CURI_LONG site, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);
CMOS_CURI_API void isg_set(const std::string& token, CURI_LONG value, const i2iMap & siteMap, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);

CMOS_CURI_API void isg_set(const std::string& token, const std::string&  value, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);
CMOS_CURI_API void isg_set(const std::string& token, const std::string&  value, CURI_LONG site, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);
CMOS_CURI_API void isg_set(const std::string& token, const std::string&  value, const i2iMap & siteMap, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);

CMOS_CURI_API const std::string& isg_get(const std::string& token, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);	
CMOS_CURI_API const std::string& isg_get(const std::string& token, int site, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);
CMOS_CURI_API const int2Str& isg_get(const std::string& token, const i2iMap & siteMap, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);	
CMOS_CURI_API const int2Str& isg_get_allSites(const std::string& token, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);

CMOS_CURI_API const strArray& isg_getSarray(const std::string& token, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);
CMOS_CURI_API const strArray& isg_getSarray(const std::string& token, CURI_LONG site, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);
CMOS_CURI_API const strArrayMap& isg_getSarray(const std::string& token, const i2iMap & siteMap, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);
CMOS_CURI_API const strArrayMap& isg_getSarray_allSites(const std::string& token, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);

CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_shutdown);
CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, CURI_LONG site, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_shutdown);
CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, const std::string& param, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_shutdown);
CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, const std::string& param, CURI_LONG site, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_shutdown);
CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, const i2iMap & siteMap, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_shutdown);
CMOS_CURI_API const commandSequence& isg_invoke(const std::string& token, const std::string& param, const i2iMap & siteMap, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_shutdown);

CMOS_CURI_API const commandSequence& isg_get_commandSequence(const isgInterfaceEntryKey *key = NULL);

CMOS_CURI_API const commandSequence& isg_getSitesReady(i2iMap &sitesAvailable, const isgInterfaceEntryKey *key = NULL) throw (CMOS_CURI_exception &);
CMOS_CURI_API const i2iMap& isg_getSitesTesting(const isgInterfaceEntryKey *key = NULL);

CMOS_CURI_API const commandSequence& isg_testingSites(const i2iMap & siteMap, const isgInterfaceEntryKey *key = NULL);
CMOS_CURI_API const commandSequence& isg_testingSite(CURI_LONG site, CURI_LONG serialNumber, const isgInterfaceEntryKey *key = NULL);
CMOS_CURI_API const commandSequence& isg_setEndTest(const binInfoArray & bins, const isgInterfaceEntryKey *key = NULL);
CMOS_CURI_API const commandSequence& isg_setEndTest(CURI_LONG site, endTestStatus status, CURI_LONG softBin, CURI_LONG hardBin, bool retest, const std::string& softBinID, const std::string& hardBinID, const isgInterfaceEntryKey *key = NULL);
CMOS_CURI_API const commandSequence& isg_endActiveTests(const std::string &endType, const isgInterfaceEntryKey *key);

CMOS_CURI_API const mapInfoArray& isg_getMapCoOrdinates(const i2iMap & siteMap, const isgInterfaceEntryKey *key = NULL);
CMOS_CURI_API bool  isg_getMapCoOrdinates(CURI_LONG site, CURI_LONG &X, CURI_LONG &Y, CURI_LONG &Z, const isgInterfaceEntryKey *key = NULL);
CMOS_CURI_API bool  isg_setTesterSiteInfo(const siteInfoArray & info, const isgInterfaceEntryKey *key = NULL);
CMOS_CURI_API const siteInfoArray &  isg_getTesterSiteInfo(const i2iMap & siteMap, const isgInterfaceEntryKey *key = NULL);
CMOS_CURI_API const siteInfoArray &  isg_getSiteInfo(const isgInterfaceEntryKey *key = NULL);
CMOS_CURI_API const siteInfoArray &  isg_getSiteInfo(const i2iMap & siteMap, const isgInterfaceEntryKey *key = NULL);

#define _CMOS_CURI_COMPAT_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_CURI_COMPAT_HEADER_INCLUDED_ // Picket fence
