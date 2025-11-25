#include <cmos_curi_platform.h>
#include "curiConfig.h"
#include "curiConfigClass.h"
#include <qtextstream.h>
#include <qfile.h>
#include <qdir.h>
#include <qfileinfo.h>
#include <iostream>

using namespace cmos::utilities;

const std::string g_emptyStr("");
localSwitches g_emptyArgs;

bool scanContext(const std::string& filename, QDomDocument& doc);

bool cmos::utilities::fileExists(const std::string& file, bool& isLink)
{
	if (!QFileInfo(file.c_str()).exists()) return false;
	isLink = QFileInfo(file.c_str()).isSymLink();
	return true;
}

configCuri::configCuri() : m_args(g_emptyArgs), m_doc("CURI_CONF"), m_defaultCuri(""), m_defaultTester(""), m_curiLink("CURI")
{

	// m_versionList = QDomElement::null;
	m_filename = CURI_INSTALL_PREFIX;
	m_filename += "/releaseConfig.xml";
	m_readRequired = true;
	m_saveRequired = false;
	m_haveVersionList = false;
	setDefaultVersions();
}

configCuri::configCuri(localSwitches& args) : m_args(args), m_doc("CURI_CONF"),  m_defaultCuri(""), m_defaultTester(""), m_curiLink("CURI")
{
        m_filename = args.configFile();
	// m_versionList = QDomElement::null;
	m_readRequired = true;
	m_saveRequired = false;
	m_haveVersionList = false;
	setDefaultVersions();
}



configCuri::~configCuri()
{

}

bool configCuri::setXmlFile(const std::string& filename)
{
	if (m_saveRequired) return false;
	if (m_filename != filename) {
		m_filename = filename;
	}
	return true;
}

bool configCuri::addReferenceEntry(const std::string& testerVersion, const std::string& curiVersion)
{
	// we verify that the CURI version directory exists before adding it as a reference
#if (QT_VERSION > 0x030300)
	if (!QFileInfo(QString("%1/%2").arg(m_curiDir.c_str(), curiVersion.c_str())).exists()) {
		// Not relative to m_curiDir, check if it is a fully qualified path.
		if (!QFileInfo(curiVersion.c_str()).exists()) return false;
	}
#else
	std::string cf(m_curiDir);
	cf += "/";
	cf += curiVersion;
	if (!QFileInfo(cf.c_str()).exists()) {
		if (!QFileInfo(curiVersion.c_str()).exists()) return false;
	}
#endif

	if (m_tester2curi.size() < 1) {
		if (!m_haveVersionList) {
		// Create the VERSION LIST table
		    m_versionList = m_doc.createElement("VERSION_LIST");
		    m_doc.appendChild(m_versionList);
		    m_haveVersionList = true;
		}
	}

	std::string l_testerVersion(testerVersion);
	if (l_testerVersion.length() < 1) l_testerVersion = m_defaultTester;

	str2node::iterator iter = m_tester2curi.find(l_testerVersion);
	if (iter == m_tester2curi.end()) {
		QDomElement e = m_doc.createElement("versionReference");
		m_versionList.appendChild(e);
		m_tester2curi[l_testerVersion] = nodeEntry(m_args.getArg("tester"), l_testerVersion, curiVersion, e);
	}
	else iter->second.curi(curiVersion);

	m_saveRequired = true;

	return true;
}

const std::string& configCuri::getCuriReferenceEntry(const std::string& testerReference)
{
	str2node::iterator iter = m_tester2curi.find(testerReference);

	if (iter == m_tester2curi.end()) return g_emptyStr;

	return iter->second.curi();
}


bool configCuri::displayVersions(std::ostream& os)
{
#if 1
        os << "m_filename      : " << m_filename << std::endl;
        os << "m_curiDir       : " << m_curiDir << std::endl;
        os << "m_testerDir     : " << m_testerDir << std::endl;
        os << "m_defaultCuri   : " << m_defaultCuri << std::endl;
        os << "m_defaultTester : " << m_defaultTester << std::endl;
#endif

	QDomElement root = m_doc.documentElement();
	if (root.tagName() != "VERSION_LIST") return false;

	QDomNode n = root.firstChild();
	while ( !n.isNull() ) {
		QDomElement e = n.toElement();
		if ( !e.isNull() ) {
			if ( e.tagName() == "versionReference" ) {
				os << "versionReference:";
				os << " [" <<  m_args.getArg("tester") << ": " << e.attribute(m_args.getArg("tester").c_str()).toStdString() << "]";
				os << " [CURI: " << e.attribute("CURI").toStdString() << "]";
				os << std::endl;

			}
		}

		n = n.nextSibling();
	}
	return true;
}

bool configCuri::writeToXml(const std::string& file)
{
	if (file.length() > 0) {
		if (m_filename != file) {
			m_saveRequired = true;
			m_filename = file;
		}
	}

	if (!m_saveRequired) return true;

	if (m_filename.length() < 1) return false;


	QFile f(m_filename.c_str());
	if (!f.open(QIODevice::WriteOnly)) {
		return false;
	}

	QTextStream ts (&f);
	ts << m_doc.toString();
	f.close();

	m_saveRequired = false;

	return true;
}

bool scanContext(const std::string& filename, QDomDocument& doc)
{
	QFile f(filename.c_str());

	if (!f.open(QIODevice::ReadOnly)) {
		return false;
	}

        bool failedContext = false;
	if (!doc.setContent(&f)) {
	    f.close();
            QFile outF("/tmp/repairReleaseConfig.xml");
            if (outF.open(QIODevice::WriteOnly | QIODevice::Text)) {
                if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    outF.close();
                    failedContext = true;
                }
                else {
                    QTextStream in(&f);
                    QTextStream out(&outF);
                    out << "<!DOCTYPE CURI_CONF>" << "\n";
                    out << "<VERSION_LIST>" << "\n";
                    while(!in.atEnd()) {
                        QString line = in.readLine();
                        if (line.contains("<versionReference")) out << line << "\n";
                    }
                    out << QString("</VERSION_LIST>") << "\n";
                    outF.close();
                    f.close();
                    failedContext = !doc.setContent(&outF);
                    outF.close();
	            QDir qd("/tmp");
                    qd.remove("repairReleaseConfig.xml");
                }
            }
       	    else failedContext = true;
	}
	else f.close(); // Finished with file now we have the doc.
	return !failedContext;
}

bool configCuri::readFromXml(const std::string& file)
{
	if (file.length() > 0) {
		if (!setXmlFile(file)) return false;
	}

	if (m_filename.length() < 1) return false;

        if (!scanContext(m_filename, m_doc)) return false;

	m_tester2curi.clear();

	// Build the lookup list.

	QString dv, cv;
	m_versionList = m_doc.documentElement();
	if (m_versionList.tagName() != "VERSION_LIST") return false;

        m_haveVersionList = true;


	QDomNode n = m_versionList.firstChild();
	while ( !n.isNull() ) {
		QDomElement e = n.toElement();
		if ( !e.isNull() ) {
			if ( e.tagName() == "versionReference" ) {
				dv = e.attribute(m_args.getArg("tester").c_str(), "ignore");
				if (dv.compare("ignore") != 0) {
				    cv = e.attribute("CURI");
				    m_tester2curi[dv.toStdString()] = nodeEntry(m_args.getArg("tester"), dv.toStdString(), cv.toStdString(), e);
				}
			}
		}

		n = n.nextSibling();
	}

	return true;
}


bool configCuri::createIfMissing(const std::string& file)
{
	if (file.length() > 0) if (!setXmlFile(file)) return false;

        if ((m_args.getArg("tester").compare("DMD") != 0) && (m_args.getArg("tester").compare("enVision") != 0)) m_curiLink = m_args.getArg("tester");

        bool useUnisonLogic = ((m_args.getArg("tester").compare("enVision") == 0) || (m_args.getArg("tester").compare("unison") == 0));
        bool useDmdLogic = (m_args.getArg("tester").compare("DMD") == 0);

	QFileInfo f(m_filename.c_str());

	if (f.isFile()) return readFromXml(file);

	QString releaseDir(m_testerDir.c_str());

	if (useUnisonLogic) releaseDir += "/releases";

	QString l_absRelDir = QFileInfo(releaseDir).canonicalFilePath();

	QDir testerDir(l_absRelDir);

	for (unsigned int i = 0; i < testerDir.count(); i++) {
		if (useDmdLogic) {
			if (testerDir[i][0] == '.') continue;
			if (QFileInfo(QString("%1/%2").arg(m_testerDir.c_str(), testerDir[i])).isSymLink()) continue;
			if (testerDir[i].compare("current") == 0) continue; // if /usr/dmd/current is not a symlink, it is an ima holder, so bypass.
			if (!QFileInfo(QString("%1/%2/system").arg(l_absRelDir, testerDir[i])).exists()) continue;

			std::string testStr = testerDir[i].toStdString().substr(0, 6);
			if (testStr[0] == 'V') testStr[0] = 'v';
			if ((!testerDir[i].startsWith("ima", Qt::CaseInsensitive)) && (testStr.compare("v1.5.0") < 0)) { // Check if the release is less that 1.5.0 and set it to CURI_PRE150_DMD if so.
				// If this is the default verion, add as is.
				if (m_defaultTester.compare(testerDir[i].toStdString()) == 0) addReferenceEntry(testerDir[i].toStdString());
				else {
					// addReferenceEntry fails if the CURI directory does not exist, in that case, just add the default.
					if (!addReferenceEntry(testerDir[i].toStdString(), "CURI_PRE150_DMD")) addReferenceEntry(testerDir[i].toStdString());
				}
			}
			else addReferenceEntry(testerDir[i].toStdString());
		}
		if (useUnisonLogic) {
		// Get better rules later.
		if (testerDir[i][0] == '.') continue;
		QFileInfo l_checkForCommonDir(QString("%1/%2/common").arg(l_absRelDir, testerDir[i]));
		if (l_checkForCommonDir.exists()) addReferenceEntry(testerDir[i].toStdString());
		}
	}

	return true;
}

bool configCuri::setDefaultVersions(const std::string& testerDir, const std::string& curiDir)
{
	if (testerDir.length() < 1) m_testerDir = m_args.testerBaseDir();
	else m_testerDir = testerDir;
	if (curiDir.length() < 1) m_curiDir = m_args.curiBaseDir();
	else m_curiDir = curiDir;

	bool ok = getLinkOrLast(m_defaultCuri, m_curiDir, m_curiLink, "CURI_");
        if (m_args.getArg("tester").compare("DMD") == 0) {
	if (ok) {
		// Check for ima first, then run link or last on dmd release.
		QFileInfo l_dmdFI(QString("%1/%2").arg(m_testerDir.c_str(), "current"));
		QFileInfo l_fi(QString("%1/%2").arg(m_testerDir.c_str(), "ima"));
		if (l_dmdFI.isSymLink()) ok = getLinkOrLast(m_defaultTester, m_testerDir, "current", "v");
		else if (l_fi.isSymLink()) {
			m_defaultTester = QFileInfo(l_fi.readLink()).fileName().toStdString();
		}
	}
        }
        // if (m_args.getArg("tester").compare("DMD") == 0) {
	else { // enVision or unison
	if (ok) ok = getLinkOrLast(m_defaultTester, m_testerDir, "ltx_os", "R");
	// More than likly, the above call is going to return a full directory, in
	// the form /opt/ltx/releases/[release]/<osTarg>
	// So, remove the extra information.
	if (m_defaultTester.find_first_of("/") != std::string::npos) {
		// Ok, we have a directory style, lets clean up.
		std::string::size_type l_last = m_defaultTester.find_last_of("/");
		m_defaultTester = m_defaultTester.substr(0, l_last);
		l_last = m_defaultTester.find_last_of("/");
		if (l_last != std::string::npos) {
			l_last++;
			m_defaultTester = m_defaultTester.substr(l_last, std::string::npos);
		}
	}
	}

	return ok;

}

bool configCuri::getLinkOrLast(std::string& t, const std::string& d, const std::string& l, const std::string& m)
{
	bool setVal = false;
	bool havePre = false;
	std::string tl(d); tl += "/"; tl += l;
	QFileInfo fi(tl.c_str());
	if (fi.isSymLink()) {
		QFileInfo lTarg(fi.readLink());
		if (lTarg.path().compare(d.c_str()) != 0) t = lTarg.absoluteFilePath().toStdString(); // Points to some other directory
		else t = lTarg.fileName().toStdString();
		setVal = true;
	}
	else { // Set to last version
		QDir refDir(d.c_str());

		for (int i = (refDir.count() -1); i > -1; i--) {
#if (QT_VERSION < 0x030300)
// QT 3.1 does not have the case sensitive switch
			if ((m.length() > 0) && (refDir[i].startsWith(m) == false)) continue;
#else
			if ((m.length() > 0) && (refDir[i].startsWith(m.c_str(), Qt::CaseInsensitive) == false)) continue;
#endif
#if (QT_VERSION > 0x030300)
			if ((refDir[i] == ".") || (refDir[i] == "..") || QFileInfo(QString("%1/%2").arg(d.c_str(), refDir[i])).isSymLink()) continue;
#else
			std::string cf(d);
			cf += "/";
			cf += refDir[i];
			if ((refDir[i] == ".") || (refDir[i] == "..") || QFileInfo(cf).isSymLink()) continue;
#endif
			if (refDir[i] == "CURI_PRE150_DMD") {
				havePre = true;
				continue;
			}

			t = refDir[i].toStdString();
			i = -1; // Simple terminiation.
			setVal = true;
		}

		if (t.length() < 1 && havePre) {
			t = "CURI_PRE150_DMD";
			setVal = true;
		}
	}

	return setVal;
}

const std::string& configCuri::getCuriVer(const std::string& testerVer)
{
	str2node::iterator iter = m_tester2curi.end();
	if (testerVer.length() < 1) iter =  m_tester2curi.find(m_defaultTester);
	else iter = m_tester2curi.find(testerVer);

	if (iter == m_tester2curi.end()) return m_defaultCuri;

	return iter->second.curi();
}


bool configCuri::vaidateCuriLink(const std::string& testerVer)
{
	// First check that CURI is a sym link, if not, it needs to be moved.
	QDir qd(m_curiDir.c_str());
	std::string ts(m_curiDir); ts += "/CURI";
	QFileInfo fi(ts.c_str());

	if (fi.exists() && !fi.isSymLink()) {
		std::string rr(m_curiDir); rr += "/CURI_PRE150_DMD";
		qd.rename("CURI", rr.c_str());
		// now set this to the tester version
		addReferenceEntry(testerVer);
		// Rebuild the link
		createSymLink(m_curiDir, "CURI_PRE150_DMD", "CURI");
	}

	std::string checkCuri = getCuriVer(testerVer);

	std::string curCuriVer("");

	if (getLinkOrLast(curCuriVer, m_curiDir, m_curiLink, "CURI_")) {
		if (curCuriVer != checkCuri) { // Need to change the link
			qd.remove(m_curiLink.c_str());
			createSymLink(m_curiDir, checkCuri, m_curiLink);
		} else { // double check that the link exists, just in case.
			if (!fi.exists()) createSymLink(m_curiDir, checkCuri, m_curiLink);
		}
	}

	return true;
}

bool configCuri::makeCuriLinkIfMissing(const std::string& linkFrom, const std::string& linkTo)
{
	QDir qd(m_curiDir.c_str());
	std::string ts(m_curiDir); ts += linkTo;
	QFileInfo fi(ts.c_str());
	if (fi.exists() && !fi.isSymLink()) {
		std::string rr(ts); rr += "_moved";
		qd.rename(linkTo.c_str(), rr.c_str());
        }

	return createSymLink(m_curiDir, linkFrom, linkTo);
}

// Only QT 4 has a QFile::link() function, so we must use the posix commands.
#ifdef Q_OS_UNIX
#include <unistd.h>
#include <cerrno>
#endif

bool configCuri::createSymLink(const std::string& baseDir, const std::string& whichFile, const std::string& linkPtr)
{
#ifdef Q_OS_UNIX
	// std::string oldPath, newPath;
	std::string oldPath(whichFile);
	std::string newPath(baseDir); newPath += "/"; newPath += linkPtr;

	int linkRes = symlink(oldPath.c_str(), newPath.c_str());
	return (linkRes == 0 ? true : false);
#else
	return false; // Cannot set Symbolic links on Windows
#endif
}
