#ifndef _XML_HWPROPERTY_READER_H
#define _XML_HWPROPERTY_READER_H

#include <string>
#include <map>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/unistd.h>
#include <sys/param.h>
#include <iostream>
#include <fstream>
#include <dirent.h>
#include <QFile>

// Note: the structures down there can be implemented into class. No prefer!
#include <QXmlStreamReader>

class XmlHWPropertyReader : public QXmlStreamReader
{
public:
    XmlHWPropertyReader();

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

    // attributes from CdbInstrumentFwRev
    struct InstFWRev
    {
        QVector<QString> fpga; // it should come back as attribute_name=attribute_value
                               // for example: BI=3.1.9 CI=3.3.4 ...
        QVector<QString> fwinstall_cmd; // from CdbInstrumentFwInstall -- programing loading fw
        QVector<QString> fwinstall_msg; // manually loading fw
        QString minSw;   // from attribute MINSW
        QString maxSw;   // form attribute  MAXSW
        QString type;
        std::map <std::string, std::string> fwinstall_attributes;
    };

    // attributes from CdbInstrumentHwRev
    struct InstHWRev
    {
        QString hwVer_start; // from START
        QString hwVer_end;   // from END
        QVector<InstFWRev> fw;  // as above

    };

    // attributes from CdbInstrumentDepends
    struct InstHWDepends
    {
        QString instName; // from NAME
        QString partNo;   // from PART
        QString type;     // from TYPE
        QVector<InstHWRev> hwRev; // as above
    };

    // give back the pointer of the object
    static XmlHWPropertyReader* getInstance(); 

    bool read(QIODevice *device);
   
    const QString& getKeyword() const
    {
        return keyword;
    };

    const QString& getDbVer() const
    {
        return dbVer;
    };

    QVector<InstHWDepends>& getHardwareInst()
    {
        return hwinst;
    };
    QVector<InstFWRev>& getFwRev(QString  name, QString hwRev, std::string& reason) ;
    QVector<InstFWRev>& getFwRev(std::string name,  std::string hwRev, std::string& reason)
    {
        return getFwRev(QString(name.c_str()), QString(hwRev.c_str()), reason);
    }
    void setFwRevType(InstFWRev& fw, QString _type) { fw.type=_type; };
    bool checkSWValid(InstFWRev& fw, QString _swrev);
    bool checkSWValid(InstFWRev& fw, std::string& _swrev) { return checkSWValid(fw,QString(_swrev.c_str()));};
    bool checkFWValid(InstFWRev& fw, std::map <std::string, std::string>  loadedFw);
    bool checkFwRevVaild(InstFWRev& src, InstFWRev& des);
    std::string getFwRevType(InstFWRev& fw) { return fw.type.toStdString();};

    bool checkValid(const std::string &name, const  std::string &hwRev, 
			        const std::map <std::string, std::string> &attributes,
			       std::string &reason);
    QVector<QString>& getFwCmd(InstFWRev* fw){ return fw->fwinstall_cmd;};
    QVector<QString>& getFwMsg(InstFWRev* fw){ return fw->fwinstall_msg;};
    std::map<std::string, std::string>& getAttributes(InstFWRev* fw){return fw->fwinstall_attributes;};
    bool isDataValid() {return bValid;};
    void unload(){delete pInstance;};
 
private:
    QString keyword; // from CSCCommandKeyword
    QString dbVer;   // from DbVersion
    bool bValid;
    QVector<InstHWDepends> hwinst; //as above
    
    static XmlHWPropertyReader* pInstance;
    QVector<InstFWRev> empty;

    void readXMLData();
    void readCdbInstrumentDepends(InstHWDepends& instHWDepends);
    void readCdbInstrumentHwRev(InstHWRev& instHWRev);
    void readCdbInstrumentFwRev(InstFWRev& InstFWRev);
   

public:
    int getInstPropertySize() {return hwinst.size();
    };
    InstHWDepends* getHardwareInst(QString instname);
    //InstHWDepends* getHardwareInst(int index=0); // default first record
    QString getInstrumetName(int index=0);
    QString getPartNo(QString instname);
    QString getPartNo(int index=0);
    QString getType(QString instname);
    QString getType(int index);
    QVector<InstHWRev>& getHwRev(QString instname);     
    QVector<InstHWRev>& getHwRev(int index);
    QString getHwVerStart(int index);
    QString getHwVerEnd(int index);
    QVector<InstFWRev>& getFwRev(int index);

};

#endif
