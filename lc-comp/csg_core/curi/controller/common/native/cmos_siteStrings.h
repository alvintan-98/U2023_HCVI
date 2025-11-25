#ifndef _CMOS_SITE_STRINGS_HEADER_INCLUDED_ // Picket fence

class siteStrings {
	class listElements {
		std::vector<int2Str> m_listItems;
	private:
	public:
		listElements() {}
		virtual ~listElements() {}
		void clear(void) {

		}
		std::vector<int2Str>& getList(void) { return m_listItems; }
	};

	typedef std::map<std::string, listElements, std::less<std::string> > str2listElements;

private:
	int m_site;
	int2Str strs;
	str2listElements m_lists;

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

	siteStrings(int32_t value) {
		m_site = 0;
		if (!strs.empty()) strs.clear();
		char buf[128];
        sprintf(buf, "%d", value);
		strs[0] = buf;
		m_site = strs.size();
	}

	siteStrings(int32_t value, int32_t site) {
		m_site = 0;
		if (!strs.empty()) strs.clear();
		char buf[128];
        sprintf(buf, "%d", value);
        strs[site] = buf;
		m_site = strs.size();
	}

	siteStrings(const std::string& value) {
		m_site = 0;
		if (!strs.empty()) strs.clear();
		strs[0] = value;
		m_site = strs.size();
	}

	siteStrings(const std::string& value, int32_t site) {
		m_site = 0;
		if (!strs.empty()) strs.clear();
		strs[site] = value;
		m_site = strs.size();
	}

	siteStrings(const i2iMap & sites, int32_t value) {
	    int cs = 0;
		m_site = 0;

		i2iMap::const_iterator iter;
        char buf[128];

		for (iter = sites.begin(); (iter != sites.end()); iter++) {
			cs = (*iter).second;
			if (cs > m_site) m_site = cs;
            sprintf(buf, "%d", value);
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

	virtual ~siteStrings() {
		str2listElements::iterator iter;
		for (iter = m_lists.begin(); iter != m_lists.end(); iter++) {
			try { iter->second.clear(); } catch (...) {}
		}
		try { m_lists.clear(); } catch (...) {}
	}


//---------------------------------------------------------------------------

	inline void set(const std::string& value, bool& newToken) {
		newToken = false;
		if (strs.size() < 1) {
			strs[0] = value;
			newToken = true;
		}
		else {
			int2Str::iterator iter;
			for (iter = strs.begin(); iter != strs.end(); iter++) {
				(*iter).second = value;
			}
		}
	}

	inline void set(int site, const std::string& value, bool& newSiteToken) {
		newSiteToken = false;
		int2Str::iterator iter = strs.find(site);
		if (iter == strs.end()) newSiteToken = true;
		strs[site] = value;
	}

	inline void set(const i2iMap & sites, const std::string& value, bool& newSiteToken) {
		int cs = 0;
		int2Str::const_iterator iter;
		i2iMap::const_iterator it2;

		newSiteToken = false;
		for (it2 = sites.begin(); (it2 != sites.end()); it2++) {
			cs = (*it2).second;
			if ((iter = strs.find(cs)) == strs.end()) newSiteToken = true;
			strs[cs] = value;
		}
	}

//---------------------------------------------------------------------------

	inline void set(int32_t value, bool& newToken) {
		newToken = false;
		char buf[128];
		if (strs.size() < 1) {
            sprintf(buf, "%d", value);
            strs[0] = buf;
			newToken = true;
		}
		else {
			int2Str::iterator iter;
		    for (iter = strs.begin(); iter != strs.end(); iter++) {
                sprintf(buf, "%d", value);
                (*iter).second = buf;
			}
		}
	}

	inline void set(int site, int32_t value, bool& newSiteToken) {
		newSiteToken = false;
		int2Str::iterator iter = strs.find(site);
		if (iter == strs.end()) newSiteToken = true;
		char buf[128];
        sprintf(buf, "%d", value);
		strs[site] = buf;
	}

	inline void set(const i2iMap & sites, int32_t value, bool& newSiteToken) {
		newSiteToken = false;
		int cs = 0;
		int2Str::iterator iter;
		i2iMap::const_iterator it2;

		char buf[128];
        sprintf(buf, "%d", value);
		for (it2 = sites.begin(); (it2 != sites.end()); it2++) {
			cs = (*it2).second;
			if ((iter = strs.find(cs)) == strs.end()) newSiteToken = true;
 	        strs[cs] = buf;
		}
	}

//---------------------------------------------------------------------------

	inline const std::string& get(const std::string& failStr, bool& unknownToken) {
		unknownToken = false;
		if (strs.size() < 1) {
			unknownToken = true;
			return failStr;
		}

		int2Str::iterator iter = strs.begin();

		return (*iter).second; // In multisite stuff, need to call get <site>, here we just return the first site.
	}

	inline const std::string& get(int site, const std::string& failStr, bool& unknownToken) {
		unknownToken = false;
		int2Str::iterator iter;
		if ((iter = strs.find(site)) == strs.end()) {
			unknownToken = true;
			return failStr;
		}

		return (*iter).second;
	}

	inline const int2Str& get(const i2iMap & sites, int2Str& strList, const std::string& failStr, bool& unknownToken) {
		unknownToken = true;
		int cs;
		int2Str::iterator iter;
		i2iMap::const_iterator it2;

		if (!strList.empty()) strList.clear();
		for (it2 = sites.begin(); (it2 != sites.end()); it2++) {
			cs = (*it2).second;
			if ((iter = strs.find(cs)) != strs.end()) {
				unknownToken = false;
				strList[cs] = (*iter).second;
			}
		}
		return strList;
	}

	inline const int2Str& getAllSites(const std::string& failStr, bool& unknownToken) { unknownToken = (strs.size() == 0); return strs; }

	bool getListInfo(int32_t& listSize, std::vector<std::string>& listHeaders) {
		if (listHeaders.size() > 0) try { listHeaders.clear(); } catch (...) {}
		listSize = m_lists.size();

		if (listSize > 0) {
			str2listElements::iterator iter;
			
			for (iter = m_lists.begin(); iter != m_lists.end(); iter++) listHeaders.push_back(iter->first);
		}

		return (listSize > 0);
	}

	bool getList(const std::string& header, std::vector<std::string>& listItems) {
		return getList(header, listItems, m_site);
	}

	bool getList(const std::string& header, std::vector<std::string>& listItems, int32_t site) {
		str2listElements::iterator iter = m_lists.find(header);
		int2Str::iterator siteValue;
		if (m_lists.end() == iter) return false;

		if (listItems.size() > 0) try { listItems.clear(); } catch (...) {}

		std::vector<int2Str>& listEntries = iter->second.getList();
		bool foundOneVal = false;
		for (size_t idx = 0; idx < listEntries.size(); idx++) {

			if ((siteValue = listEntries[idx].find(site)) == listEntries[idx].end()) listItems.push_back("");
			else {
				foundOneVal = true;
				listItems.push_back(siteValue->second);
			}
		}
		return foundOneVal;
	}

	bool addListItem(const std::string& header, const std::string& item, int32_t site) {
		str2listElements::iterator iter = m_lists.find(header);
		if (m_lists.end() == iter) {
			m_lists[header] = listElements();
			iter = m_lists.find(header);
			if (m_lists.end() == iter) return false;
		}

		std::vector<int2Str>& listEntries = iter->second.getList();
		listEntries.push_back(int2Str());
		size_t loc = listEntries.size();
		if (loc) {
			listEntries[loc-1][site] = item;
		}
		else return false;

		return true;
	}

	bool addListItem(const std::string& header, const std::string& item) {
		return addListItem(header, item, m_site);
	}

	bool addListItems(const std::string& header, const std::vector<std::string>& items, int32_t site) {
		str2listElements::iterator iter = m_lists.find(header);
		if (m_lists.end() == iter) {
			m_lists[header] = listElements();
			iter = m_lists.find(header);
			if (m_lists.end() == iter) return false;
		}

		std::vector<int2Str>& listEntries = iter->second.getList();
		size_t loc = listEntries.size();

		try {
			for (size_t idx = 0; idx < items.size(); idx++, loc++) {
				listEntries.push_back(int2Str());
				listEntries[loc][site] = items[idx];
			}
			return true;
		} catch (...) {}

		return false;
	}
	bool addListItems(const std::string& header, const std::vector<std::string>& items) {
		return addListItems(header, items, m_site);
	}
};

typedef std::map<std::string, siteStrings*, std::less<std::string> > pStr2SiteString;
	

	
#define _CMOS_SITE_STRINGS_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_SITE_STRINGS_HEADER_INCLUDED_ // Picket fence
