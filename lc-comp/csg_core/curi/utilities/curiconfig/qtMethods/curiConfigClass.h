#ifndef _CONFIG_CURI_HEADER_INCLUDED_

#include <qdom.h>
#include <map>

#define CMOS_CORP_COPYRIGHT "Copyright (c) 2008 Credence Systems Corporation"

// #ifndef Q_OS_UNIX
// #define DEFAULT_CURI_DIR "c:\\cred_apps"
// #define DEFAULT_CONFIG_FILE "c:\\cred_apps\\releaseConfig.xml"
// #define DEFAULT_TESTER_DIR "ASL_NT"
// #define TESTER_KEY "VATE"
// #else
// #ifdef _DMD_TESTER_
// #define DEFAULT_CURI_DIR "/usr/local/credence"
// #define DEFAULT_CONFIG_FILE "/usr/local/credence/releaseConfig.xml"
// #define DEFAULT_TESTER_DIR "/usr/dmd"
// #define TESTER_KEY "DMD"
// #endif
// #ifdef _ENVISION_TESTER_
// #define DEFAULT_CURI_DIR "/opt/curi"
// #define DEFAULT_CONFIG_FILE "/opt/curi/releaseConfig.xml"
// #define DEFAULT_TESTER_DIR "/opt/ltx"
// #define TESTER_KEY "enVision"
// #endif
// #endif

namespace cmos {
    namespace utilities {
	bool fileExists(const std::string& file, bool& isLink);

class configCuri {
	class nodeEntry {
	private:
		std::string m_testerKey;
		std::string m_testerRelease;
		std::string m_curi;
		QDomElement m_elem;
	public:
		nodeEntry() : m_testerKey(""), m_testerRelease(""), m_curi("") {};
		nodeEntry(const QDomElement & e) : m_testerKey(""), m_testerRelease(""), m_curi(""), m_elem(e) {};
		nodeEntry(const std::string& testerKey, const std::string& testerV, const std::string& curiV, const QDomElement & e) : m_testerKey(testerKey), m_testerRelease(testerV), m_curi(curiV), m_elem(e) {
			m_elem.setAttribute("CURI", m_curi.c_str());
			m_elem.setAttribute(m_testerKey.c_str(), m_testerRelease.c_str());
		}

		virtual ~nodeEntry() {}

		const std::string& tester(void) { return m_testerRelease; }
		const std::string& curi(void) { return m_curi; }

		const std::string& tester(const std::string& qs) {
			m_testerRelease = qs;
			m_elem.setAttribute(m_testerKey.c_str(), m_testerRelease.c_str());
			return m_testerRelease;
		}

		const std::string& curi(const std::string& qs) {
			m_curi = qs;
			m_elem.setAttribute("CURI", m_curi.c_str());
			return m_curi;
		}

	};

	typedef std::map<std::string, nodeEntry, std::less<std::string> > str2node;
	private:
		localSwitches& m_args;
		str2node m_tester2curi;
		QDomDocument m_doc;
		QDomElement m_versionList;
		std::string m_filename;

		std::string m_curiDir;
		std::string m_testerDir;
		std::string m_defaultCuri;
		std::string m_defaultTester;
		std::string m_curiLink;

		bool m_readRequired;
		bool m_saveRequired;
		bool m_haveVersionList;

public:
	configCuri();
	configCuri(localSwitches& args);
	virtual ~configCuri();

	bool setXmlFile(const std::string& filename);
	bool setDefaultVersions(const std::string& testerDir = "", const std::string& curiDir = "");

	const std::string& setDefaultCuriVersion(const std::string& curiVersion) { m_defaultCuri = curiVersion; return m_defaultCuri; }
	bool addReferenceEntry(const std::string& testerVersion, const std::string& curiVersion);
	bool addReferenceEntry(const std::string& testerVersion) {
		if (m_defaultCuri.length() < 1) return false;
		return addReferenceEntry(testerVersion, m_defaultCuri);
	}
	bool setTesterReference(const std::string& curiVersion) {
		if (m_defaultTester.length() < 1) return false;
		return addReferenceEntry(m_defaultTester, curiVersion);
	}

	const std::string& getCuriReferenceEntry(const std::string& testerReference);


	bool saveRequired(void) { return m_saveRequired; }
	bool displayVersions(std::ostream& os);
	bool writeToXml(const std::string& file = "");
	bool readFromXml(const std::string& file = "");
	bool createIfMissing(const std::string& file = "");
	const std::string& getCuriVer(const std::string& testerVer);

	const std::string& getDefaultCuriVersion(void) { return m_defaultCuri; }
	const std::string& getDefaultTesterVersion(void) { return m_defaultTester; }

	bool vaidateCuriLink(const std::string& testerVer);
        bool makeCuriLinkIfMissing(const std::string& linkFrom, const std::string& linkTo);



private:
	bool getLinkOrLast(std::string& t, const std::string& d, const std::string& l, const std::string& m = "");
	bool createSymLink(const std::string& baseDir, const std::string& whichFile, const std::string& linkPtr);
};


    }
}

#define _CONFIG_CURI_HEADER_INCLUDED_
#endif //  _CONFIG_CURI_HEADER_INCLUDED_

