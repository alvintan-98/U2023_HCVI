#ifndef _XML_RELEASECONFIG_READER_H
#define _XML_RELEASECINFIG_READER_H

#include <QXmlStreamReader>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>
#include <sys/param.h>


class XmlReleaseConfigReader : public QXmlStreamReader
{
public:
    XmlReleaseConfigReader();
   
    QString getCdbHomeDir() {
    std::string releaseDir = "/usr/dmd/cmi/default_cdb";
    std::string viewDir = getenv("CSC_CMI_HOME");
    viewDir+="/default_cdb";
    QString curDir;
    struct stat fileStat;

    if (stat(viewDir.c_str(), &fileStat) == 0) {
    return QString(viewDir.c_str());
    } else if (stat(releaseDir.c_str(), &fileStat) == 0) {
    return releaseDir.c_str();
    } else {
    char cwd[MAXPATHLEN +1];
    ::getcwd(cwd, sizeof(cwd));
    curDir = cwd;
    return curDir;
    }
    };
    

    // attributes from CdbSoftwareDepends
    struct SoftwareDepends
    {
        QString CuriVer; // from attribute -- CURI
        QString GPIB;     // from GPIB
        QString PciVer;   // from PCI
        QString ThirdParty;   // from THIRDPARTY
        QString version;      // from VERSION
    };

    // attributes from CdbReleaseConfigs
    struct ReleaseCFG
    {
        QString version;   // from attribute VERSION of cdbReleaseConfigs
        SoftwareDepends swDepends; // as above
    };

    bool read(QIODevice *device);

    const QString& getKeyWord() const
    {   
        return keyWord;
    }

    const QString& getDBVersion() const
    {
        return DBVer;
    }

    const QString& getPCI() const
    {
        return pci;
    }

   QVector<ReleaseCFG>& getRelRecs() 
    {
        return relRecs;
    }
   bool isDataValid() {return bValid;};
  void unload() { delete pInstance;};


  ReleaseCFG* findReleaseBySwRelease(QString release);
   ReleaseCFG* findReleaseBySwRelease(std::string release){return findReleaseBySwRelease(QString (release.c_str()));};
   ReleaseCFG* findReleaseByDirName(QString dirName);
   ReleaseCFG* findReleaseByDirName(std::string dirName){return findReleaseBySwRelease(QString (dirName.c_str()));};
   std::string getVersion(ReleaseCFG& relcfg) { return relcfg.version.toStdString();};
   std::string getSWDepVersion(ReleaseCFG& relcfg) { return relcfg.swDepends.version.toStdString();};
   std::string getSWDepCuri(ReleaseCFG& relcfg) { return relcfg.swDepends.CuriVer.toStdString();};
   std::string getSWDepPCI(ReleaseCFG& relcfg) { return relcfg.swDepends.PciVer.toStdString();};
   std::string getSWDepGPIB(ReleaseCFG& relcfg) { return relcfg.swDepends.GPIB.toStdString();};
   std::string getSWDepThirdParty(ReleaseCFG& relcfg) { return relcfg.swDepends.ThirdParty.toStdString();};
private:

    // function need to parse Xml file into relRecs : will be written by you
    void readXMLData();
    void readCdbReleaseConfigs(ReleaseCFG& relCfg);

    // data

private:
    // the release configure data from CdbReleaseConfigs.properties
    QString keyWord;    // from CSCCommandKeyword
    QString DBVer;      // data base version -- from DbVersion
    QString pci;        // numbers   -- frin PCI
    QVector<ReleaseCFG> relRecs;
    static XmlReleaseConfigReader* pInstance;

    // data state
    bool bValid;
    

public:
    static XmlReleaseConfigReader* getInstance();
};

#endif
