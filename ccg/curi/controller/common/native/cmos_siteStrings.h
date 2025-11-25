#ifndef _CMOS_SITE_STRINGS_HEADER_INCLUDED_ // Picket fence

class siteStrings {
private:
	int m_site;
	int2Str strs;
	int2Str m_getStrs;
	CMOS_CURI_exception e;

public:

	siteStrings() { // Needed for maps.
		m_site = 0;
	}

	siteStrings(int numSites, const std::string& value) {
		m_site = 0;
		if (numSites < 0) {
			if (!strs.empty()) strs.clear();
			strs[0] = value;
		}
		else {
			int i;
			for (i = 0; i < numSites; i++) strs[i] = value;
		}
		m_site = strs.size();
	}

	siteStrings(long value) {
		m_site = 0;
		if (!strs.empty()) strs.clear();
		char buf[128];
        sprintf(buf, "%d", (int) value);
		strs[0] = buf;
		m_site = strs.size();
	}

	siteStrings(long value, long site) {
		m_site = 0;
		if (!strs.empty()) strs.clear();
		char buf[128];
        sprintf(buf, "%d",  (int) value);
        strs[site] = buf;
		m_site = strs.size();
	}

	siteStrings(const std::string& value) {
		m_site = 0;
		if (!strs.empty()) strs.clear();
		strs[0] = value;
		m_site = strs.size();
	}

	siteStrings(const std::string& value, long site) {
		m_site = 0;
		if (!strs.empty()) strs.clear();
		strs[site] = value;
		m_site = strs.size();
	}

	siteStrings(const i2iMap & sites, long value) {
	    int cs = 0;
		m_site = 0;

		i2iMap::const_iterator iter;
        char buf[128];

		for (iter = sites.begin(); (iter != sites.end()); iter++) {
			cs = (*iter).second;
			if (cs > m_site) m_site = cs;
            sprintf(buf, "%d",  (int)  value);
            strs[cs] = buf;
		}
	}

	siteStrings(const i2iMap & sites, const std::string& value) {
		int cs = 0;
		m_site = 0;
		i2iMap::const_iterator iter;

		for (iter = sites.begin(); (iter != sites.end()); iter++) {
			cs = (*iter).second;
			if (cs > m_site) m_site = cs;
			strs[cs] = value;
		}
	}

	virtual ~siteStrings() {}


//---------------------------------------------------------------------------

	inline void set(const std::string& value) {
		if (strs.size() < 1) {
			strs[0] = value;
			e.errorType(false, NEW_TOKEN, __LINE__); throw (CMOS_CURI_exception &) e;
		}
		int2Str::iterator iter;
		for (iter = strs.begin(); iter != strs.end(); iter++) {
			(*iter).second = value;
		}
	}

	inline void set(int site, const std::string& value) {
		bool newSite = false;
		int2Str::iterator iter = strs.find(site);
		if (iter == strs.end()) newSite = true;
		strs[site] = value;

		if (newSite) { e.errorType(false, NEW_SITE, __LINE__); throw (CMOS_CURI_exception &) e;}
	}

	inline void set(const i2iMap & sites, const std::string& value) {
		bool newSite = false;
		int cs = 0;
		int2Str::const_iterator iter;
		i2iMap::const_iterator it2;

		for (it2 = sites.begin(); (it2 != sites.end()); it2++) {
			cs = (*it2).second;
			if ((iter = strs.find(cs)) == strs.end()) newSite = true;
			strs[cs] = value;
		}

		if (newSite) { e.errorType(false, NEW_SITE, __LINE__); throw (CMOS_CURI_exception &) e;}
	}

//---------------------------------------------------------------------------

	inline void set(long value) {
		char buf[128];
		if (strs.size() < 1) {
            sprintf(buf, "%d",  (int) value);
            strs[0] = buf;
		   //  strs[0].Format("%d", value);
			e.errorType(false, NEW_TOKEN, __LINE__); throw (CMOS_CURI_exception &) e;
		}
		int2Str::iterator iter;
		for (iter = strs.begin(); iter != strs.end(); iter++) {
            sprintf(buf, "%d",  (int)  value);
            (*iter).second = buf;
		}
	}

	inline void set(int site, long value) {
		bool newSite = false;
		int2Str::iterator iter = strs.find(site);
		if (iter == strs.end()) newSite = true;
		char buf[128];
        sprintf(buf, "%d", (int)  value);
		strs[site] = buf;

		if (newSite) { e.errorType(false, NEW_SITE, __LINE__); throw (CMOS_CURI_exception &) e;}
	}

	inline void set(const i2iMap & sites, long value) {
		bool newSite = false;
		int cs = 0;
		int2Str::iterator iter;
		i2iMap::const_iterator it2;

		char buf[128];
		for (it2 = sites.begin(); (it2 != sites.end()); it2++) {
			cs = (*it2).second;
			if ((iter = strs.find(cs)) == strs.end()) newSite = true;
            sprintf(buf, "%d",  (int) value);
			strs[cs] = buf;
		}

		if (newSite) { e.errorType(false, NEW_SITE, __LINE__); throw (CMOS_CURI_exception &) e;}
	}

//---------------------------------------------------------------------------

	inline const std::string& get() {
		if (strs.size() < 1) {
			e.errorType(false, UNKNOWN_TOKEN, __LINE__); throw (CMOS_CURI_exception &) e;
		}

		int2Str::iterator iter = strs.begin();

		return (*iter).second; // In multisite stuff, need to call get <site>, here we just return the first site.
	}

	inline const std::string& get(int site) {
		int2Str::iterator iter;
		if ((iter = strs.find(site)) == strs.end()) {e.errorType(false, BAD_SITE, __LINE__); throw (CMOS_CURI_exception &) e;}

		return (*iter).second;
	}

	inline const int2Str& get(const i2iMap & sites) {
		int cs;
		int2Str::iterator iter;
		i2iMap::const_iterator it2;

		if (!m_getStrs.empty()) m_getStrs.clear();
		for (it2 = sites.begin(); (it2 != sites.end()); it2++) {
			cs = (*it2).second;
			if ((iter = strs.find(cs)) != strs.end())
				m_getStrs[cs] = (*iter).second;
		}
		return m_getStrs;
	}

	inline const int2Str& getAllSites() { return strs; }
};


typedef std::map<std::string, siteStrings*, std::less<std::string> > pStr2SiteString;
	

	
#define _CMOS_SITE_STRINGS_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_SITE_STRINGS_HEADER_INCLUDED_ // Picket fence
