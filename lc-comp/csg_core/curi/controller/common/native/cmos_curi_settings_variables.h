#ifndef _CMOS_CURI_SETTINGS_VARIABLES_HEADER_INCLUDED_ // Picket fence

#include "cmos_siteStrings.h"

namespace curi {
	namespace settings {

		class variableAccess {
		private:
			// There is only one global table per instance of curi class
			bool m_ownGlobalLookup;
			pStr2SiteString m_masterGlobalTable;
			pStr2SiteString& m_globalTable;
			// All data is referenced through the lookup table
			pStr2SiteString  m_lookupTable;

			std::string m_accessIdentifier;

			std::string	m_failStr;
			std::map<int, std::string> m_failStrMap;
			Str2Str m_tieMap;

			std::map<std::string, bool, std::less<std::string> > m_localIgnoreList;

			siteStrings* getSiteStrings(const std::string& token, bool createIfNotFound, bool& newToken);
			pStr2SiteString& globalsTable(void) { return m_globalTable; }
			bool showLocalVariables(std::ostream& output, const std::string& indentor);
			bool showGlobalVariables(std::ostream& output, const std::string& indentor);

		public:
			variableAccess();
			variableAccess(variableAccess& ref);
			variableAccess(variableAccess& ref, const std::string& accessIdentifier);
			virtual ~variableAccess();


			void ClearAll(void);
			void clearTies(void);

			bool tie(const std::string& tieFrom, const std::string& tieTo);

			inline const std::string& tieStr(const std::string& tieFrom) {
				Str2Str::iterator findMe = m_tieMap.find(tieFrom);
				if (findMe == m_tieMap.end()) return tieFrom;
				return findMe->second;
			}

			inline bool hasVariable(const std::string& checkThis) {
				return (m_lookupTable.find(checkThis) != m_lookupTable.end());
			}

			inline const std::string& accessIdentifier(const std::string& accessIdentifier) { m_accessIdentifier = accessIdentifier; return m_accessIdentifier; }
			inline const std::string& accessIdentifier(void) const { return m_accessIdentifier; }


			bool set(const std::string& token, int32_t value);
			bool set(const std::string& token, int32_t value, bool& newToken);
			bool set(const std::string& token, int32_t value, int32_t site);
			bool set(const std::string& token, int32_t value, int32_t site, bool& newToken);
			bool set(const std::string& token, int32_t value, const std::map<int, int>& siteMap);
			bool set(const std::string& token, int32_t value, const std::map<int, int>& siteMap, bool& newToken);
			bool set(const std::string& token, const std::string& value);
			bool set(const std::string& token, const std::string& value, bool& newToken);
			bool set(const std::string& token, const std::string& value, int32_t site);
			bool set(const std::string& token, const std::string& value, int32_t site, bool& newToken);
			bool set(const std::string& token, const std::string& value, const std::map<int, int>& siteMap);
			bool set(const std::string& token, const std::string& value, const std::map<int, int>& siteMap, bool& newToken);

			const std::string& get(const std::string& token, bool& unknownToken);
			const std::string& get(const std::string& token, int32_t site, bool& unknownToken);
			const std::map<int, std::string>& get(const std::string& token, const std::map<int, int>& siteMap, int2Str& outStrs, bool& unknownToken);
			const std::map<int, std::string>& getAllSites(const std::string& token, bool& unknownToken);

			bool getVariableList(std::vector<std::string>& localVariables);

			bool showVariables(std::ostream& output, const std::string& indentor);

			bool ignoreInLocal(const std::string& ignoreVariable);
			bool addListItem(const std::string& token, const std::string& header, const std::string& item);
			bool addListItems(const std::string& token, const std::string& header, const std::vector<std::string>& items);

			bool getListInfo(const std::string& token, int32_t& listSize, std::vector<std::string>& listHeaders);
			bool getList(const std::string& token, const std::string& whichList, std::vector<std::string>& listElements);


		}; // End class variableAccess
	}; // End namespace settings
}; // End namespace curi
	
#define _CMOS_CURI_SETTINGS_VARIABLES_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_CURI_SETTINGS_VARIABLES_HEADER_INCLUDED_ // Picket fence
