#include <QtGui>
#include <iostream>
#include <sstream>
#include <QFile>
#include <QDomDocument>
#include <QXmlStreamWriter>
#include "QAFMainWindow.h"
#include "QfcFileParser.h"


class XmlStreamLint;

QfcFileParser::
QfcFileParser() 
                :
                m_strArsen("9223372036854775807"),
                m_strFileName(""),
                m_strTestName(""),
                m_strTestDescription(""),
                m_strMinSWVersion(""),
                m_strMaxSWVersion(""),
                m_strTestStatus(""),
                m_strTestType(""),
                m_strMaxTestTime(""),
                m_strTesterMode(""),
                m_strTesterType(""),
                m_strTestResultType(""),
                m_strFixtureType(""),
                m_strProgramType(""),
                m_strCommandScript(""),
                m_strUseLogForCompare("")
{
       m_strListAllTagNames << "TEST_NAME" << "TEST_DESCRIPTION" 
                            << "TEST_STATUS" << "TEST_TYPE" 
                            << "TESTER_MODE" << "TESTER_TYPE"
                            << "TEST_RESULT_TYPE" << "PROGRAM_TYPE"
                            << "FIXTURE_TYPE" << "COMMAND_SCRIPT"
                            << "USE_LOG_FOR_COMPARE" << "MAX_TEST_TIME"
                            << "MIN_SW_VERSION" << "MAX_SW_VERSION";
        
       InitQfcOptionsMaps(); 
}

int QfcFileParser::
ReadQfcFile(const std::string &a_strQfcFile)
{
    
    m_strFileName = a_strQfcFile;
     
    
        QDomDocument doc("mydocument");
        QFile file(m_strFileName.c_str());
        if (!file.open(QIODevice::ReadOnly))
            return 1;
        if (!doc.setContent(&file)) {
            file.close();
            return 1;
        }
        file.close();
        
        // print out the element names of all elements that are direct children
        // of the outermost element.
    QDomElement docElem = doc.documentElement();
//     std::cout << docElem.nodeName().toStdString() << std::endl;
    QDomNode n = docElem.firstChild();
    while(!n.isNull()) {
        QDomElement e = n.toElement(); // try to convert the node to an element.
        if(!e.isNull()) {
//             std::cout << qPrintable(e.tagName()) << std::endl; // the node really is an element.
        }
        QDomNode ne = e.firstChild();
        while (!ne.isNull()) {
            QDomElement e_of_e = ne.toElement(); // try to convert the node to an element.
//             std::cout << "\t" ;
            if(!e.isNull()) {
            //std::cout << e_of_e.tagName().toStdString() << e_of_e.text().toStdString()  << std::endl;
                InitQfcFileAttribute(e_of_e.tagName().toStdString(), e_of_e.text().toStdString() );
        m_strListTagName << e_of_e.tagName();
            }
            ne = ne.nextSibling();
            
        }
        n = n.nextSibling();
    }
       
    std::vector<int> vec;
    for (int i = 0; i < 14 ; ++i) {
        vec.push_back(0);
    }
    m_strListAllTagNames.removeDuplicates();
    m_strListTagName.removeDuplicates();
    for (int i = 0; i < m_strListAllTagNames.size(); ++i ) {
        for (int j = 0; j < m_strListTagName.size(); ++j) {
            if (m_strListTagName[j] == m_strListAllTagNames[i]) {
                vec[i] = 1;
            }
        }
    }
     
    for (unsigned i = 0; i != vec.size(); ++i) {
        if (vec[i] == 0) {
            m_strListMissingFields << m_strListAllTagNames[i];
        }
    }
   return 0;
}

void QfcFileParser::
InitQfcFileAttribute(const std::string &a_strTagName, const std::string &a_strTagText)
{
    if (a_strTagName == "TEST_NAME")  {
        m_strTestName  = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strTestName << std::endl;
    }
    else if (a_strTagName == "TEST_DESCRIPTION") {
        m_strTestDescription = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strTestDescription << std::endl;
    }
    else if (a_strTagName == "MIN_SW_VERSION") {
        m_strMinSWVersion = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strMinSWVersion << std::endl;
    }
    else if (a_strTagName == "MAX_SW_VERSION") {
        m_strMaxSWVersion = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strMaxSWVersion << std::endl;
    }
    else if (a_strTagName == "TEST_STATUS") {
        m_strTestStatus = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strTestStatus << std::endl;
    }
    else if (a_strTagName == "TEST_TYPE") {
        m_strTestType = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strTestType << std::endl;
    }
    else if (a_strTagName == "MAX_TEST_TIME") {
        m_strMaxTestTime = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strMaxTestTime << std::endl;
    }
    else if (a_strTagName == "TESTER_MODE") {
        m_strTesterMode = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strTesterMode << std::endl;
    }
    else if (a_strTagName == "TESTER_TYPE") {
        m_strTesterType = a_strTagText;
         //std::cout << a_strTagName << "\t" << m_strTesterType << std::endl;
    }
    else if (a_strTagName == "TEST_RESULT_TYPE") {
        m_strTestResultType = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strTestResultType << std::endl;
    }
    else if (a_strTagName == "FIXTURE_TYPE") {
        m_strFixtureType = a_strTagText;
//        std::cout << a_strTagName << "\t" << m_strFixtureType << std::endl;
    }
    else if (a_strTagName == "PROGRAM_TYPE") {
        m_strProgramType = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strProgramType << std::endl;
    }
    else if (a_strTagName == "COMMAND_SCRIPT") {
        m_strCommandScript = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strCommandScript << std::endl;
    }
    else if (a_strTagName == "USE_LOG_FOR_COMPARE") {
        m_strUseLogForCompare = a_strTagText;
//         std::cout << a_strTagName << "\t" << m_strUseLogForCompare << std::endl;
    }
    else {
        std::cout << a_strTagName << "is unknown tag name !!!" <<  std::endl;
    }

}
    
bool QfcFileParser::
operator == (const QfcFileParser &a_obLeft) const 
{
    return ( this->CmpTestType(a_obLeft) && this->CmpTesterMode(a_obLeft) && 
            this->CmpFixtureType(a_obLeft) && this->CmpProgramType(a_obLeft) && 
        this->CmpTesterType(a_obLeft)
       );     
}

void  QfcFileParser::
SetTesterModeOptions(int a_iTesterMode, const std::string &a_strTesterModeName)
{ 
    
    if (a_iTesterMode == 0) {
            m_mapTesterModeOptions[0] = a_strTesterModeName;            // QA_TESTER_NONE
            m_mapTesterModeOptions[1] = a_strTesterModeName;
            m_mapTesterModeOptions[2] = a_strTesterModeName;
            // m_mapTesterModeOptions[3] = a_strTesterModeName;
            m_mapTesterModeOptions[4] = a_strTesterModeName;
    } 
    else {
            m_mapTesterModeOptions[a_iTesterMode] = a_strTesterModeName;
    }
}

void  QfcFileParser::
SetTesterTypeOptions(int a_iTesterType, const std::string &a_strTesterTypeName)
{ 
    
    if (a_iTesterType == 0) {
            m_mapTesterTypeOptions[0] = a_strTesterTypeName;            // QA_TESTER_NONE
            m_mapTesterTypeOptions[1] = a_strTesterTypeName;
            m_mapTesterTypeOptions[2] = a_strTesterTypeName;
            // m_mapTesterTypeOptions[3] = a_strTesterTypeName;
            m_mapTesterTypeOptions[4] = a_strTesterTypeName;
    } 
    else {
            m_mapTesterTypeOptions[a_iTesterType] = a_strTesterTypeName;
    }
}
//void  QfcFileParser::
//SetTesterTypeOptions(int a_iTesterType)
//{
//   switch (a_iTesterType)
//   {
//        case  0:
//            m_mapTesterTypeOptions[0] = "0";
//            m_mapTesterTypeOptions[1] = "0";
//            m_mapTesterTypeOptions[2] = "0";
//            m_mapTesterTypeOptions[3] = "0";
//            m_mapTesterTypeOptions[4] = "0";
//            break;
//        case  1:
//            m_mapTesterTypeOptions[1] = "1";
//            break;
//        case  2:
//            m_mapTesterTypeOptions[2] = "2";
//            break;
//        case  4:
//            m_mapTesterTypeOptions[3] = "4";
//            break;
//        case  0xFFFF:
//            m_mapTesterTypeOptions[4] = "0xFFFF";
//            break;
//         default :
//            std::cout << a_iTesterType <<"  is Unknown Tester Type !!!" << std::endl;  
//   }
//}

void  QfcFileParser::
SetTestResultTypeOptions(int a_iTestResultType)
{
   switch (a_iTestResultType)
   {
        case  0:
            m_mapTestResultTypeOptions[0] = "0";
            m_mapTestResultTypeOptions[1] = "0";
            m_mapTestResultTypeOptions[2] = "0";
            m_mapTestResultTypeOptions[3] = "0";
            m_mapTestResultTypeOptions[4] = "0";
            m_mapTestResultTypeOptions[5] = "0";
            m_mapTestResultTypeOptions[6] = "0";   
            break;
        case  1:
            m_mapTestResultTypeOptions[1] = "1";
            break;
        case  2:
            m_mapTestResultTypeOptions[2] = "2";
            break;
        case  4:
            m_mapTestResultTypeOptions[3] = "4";
            break;
        case  6:
            m_mapTestResultTypeOptions[4] = "6";
            break;
        case  8:
            m_mapTestResultTypeOptions[5] = "8";
            break;
        case  0xFFFF:
            m_mapTestResultTypeOptions[6] = "0xFFFF";
            break;
        default :
            std::cout << a_iTestResultType <<"  is Unknown Test Result Type !!!" << std::endl;  
   }
}

void  QfcFileParser::
SetProgramTypeOptions(int a_iProgramType, const std::string &a_strProgramType)
{
    if (a_iProgramType == 0) {
        for (int i = 0; i <= 12; ++i) {
            m_mapProgramTypeOptions[i] = "0";
        }
    }
    else if  (a_iProgramType == 0xFFFF ) {
        m_mapProgramTypeOptions[12] = "0xFFFF";
    }
    else {
        m_mapProgramTypeOptions[a_iProgramType] = a_strProgramType;                               
    }
}

void  QfcFileParser::SetOptions(int a_iTestType)
{
  a_iTestType = 0;
}

void QfcFileParser::
SetTestTypeOptions(int a_iTestType, const std::string &a_strTypeName)
{
   switch (a_iTestType)
   {
        case  0:
            m_mapTestTypeOptions[0] = a_strTypeName;
            m_mapTestTypeOptions[1] = a_strTypeName;
            m_mapTestTypeOptions[2] = a_strTypeName;
            m_mapTestTypeOptions[3] = a_strTypeName;
            m_mapTestTypeOptions[4] = a_strTypeName;
            break;
        case  1:
            m_mapTestTypeOptions[1] = a_strTypeName;
            break;
        case  2:
            m_mapTestTypeOptions[2] = a_strTypeName;
            break;
        case  3:
            m_mapTestTypeOptions[3] = a_strTypeName;
            break;
        case  4:
            m_mapTestTypeOptions[4] = "0xFFFF";
            break;
         default :
            std::cout << a_iTestType <<"  is unknown Test Type!!" << std::endl;  
   }
}

// void QfcFileParser::
// SetFixtureTypeOptions(int a_iFixtureType, const std::string &a_strFixtureType)
// {
//     if (a_iFixtureType == 0) {
//         for (int i = 0; i <= 14; ++i) {
//             m_mapFixtureTypeOptions[i] = a_strFixtureType;
//         }
//     } 
//     else {
//         m_mapFixtureTypeOptions[a_iFixtureType] =a_strFixtureType;
//     }
// }

void QfcFileParser::
SetFixtureTypeOptions(const std::string &a_strFixtureType)  //TODO
{
         m_strArsen = a_strFixtureType;
         //std::cout << "m_strArsen  = " << m_strArsen << std::endl;
}

bool QfcFileParser::
CmpFixtureType(const QfcFileParser &a_obLeft) const 
{
//	std::cout << a_obLeft.m_strArsen << " = ";
//	std::cout << atoll(a_obLeft.m_strArsen.c_str()) << " | ";
//	std::cout << m_strFixtureType << " = ";
//	std::cout << atoll(m_strFixtureType.c_str()) << " :\n";
	if ((atoll(m_strFixtureType.c_str())) & atoll((a_obLeft.m_strFixtureType).c_str())) {
		return true;
	} else {
	}
	return false;
    
/*    typedef std::map<int, std::string>::const_iterator ITER;
    for (ITER it = a_obLeft.m_mapFixtureTypeOptions.begin(); it != a_obLeft.m_mapFixtureTypeOptions.end(); ++it)
    {
        if ( (*it).second  == "9223372036854775807"  ||  m_strFixtureType == (*it).second) {
           return true;
        } 
    }
    return false;*/
    
}

bool QfcFileParser::
CmpTestType(const QfcFileParser &a_obLeft) const
 {
    typedef std::map<int, std::string>::const_iterator ITER;
    for (ITER it = a_obLeft.m_mapTestTypeOptions.begin(); it != a_obLeft.m_mapTestTypeOptions.end(); ++it)
    {
        if ( (atoi(m_strTestType.c_str()) & atoi((*it).second.c_str())) &  atoi((*it).second.c_str()) )
        {
            //std::cout << "m_strTestType   = " << m_strTestType <<"\t" << (*it).first << " => " << (*it).second << std::endl; 
            return true;
        }
    }
   
     return false;
}
bool QfcFileParser::
CmpTesterMode(const QfcFileParser &a_obLeft) const 
{
    typedef std::map<int, std::string>::const_iterator ITER;
    for (ITER it = a_obLeft.m_mapTesterModeOptions.begin(); it != a_obLeft.m_mapTesterModeOptions.end(); ++it)
    {
        if (( m_strTesterMode  == "3" && ((*it).second == "1" || (*it).second == "2")) || ( m_strTesterMode == (*it).second)) {
       
           return true;
        } 
    }
    return false;
    
}
bool QfcFileParser::
CmpTesterType(const QfcFileParser &a_obLeft) const 
{
    typedef std::map<int, std::string>::const_iterator ITER;
    for (ITER it = a_obLeft.m_mapTesterTypeOptions.begin(); it != a_obLeft.m_mapTesterTypeOptions.end(); ++it)
    {
        if ( (atoi(m_strTesterType.c_str()) & atoi((*it).second.c_str())) &  atoi((*it).second.c_str()) )
        {
            //std::cout << "m_strTesterType   = " << m_strTesterType <<"\t" << (*it).first << " => " << (*it).second << "m_strTestName"  << m_strTestName <<std::endl; 
            return true;
        }
    }
    return false;
    
}

bool QfcFileParser::
CmpProgramType(const QfcFileParser &a_obLeft) const
{
    
    typedef std::map<int, std::string>::const_iterator ITER;
    for (ITER it = a_obLeft.m_mapProgramTypeOptions.begin(); it != a_obLeft.m_mapProgramTypeOptions.end(); ++it)
    {
        if ( (atoi(m_strProgramType.c_str()) & atoi((*it).second.c_str())) &  atoi((*it).second.c_str()) ) {
            return true;
        }
    }
   
     return false;
}

long long QfcFileParser::GetLoadBoardNumber() const
{
	long long LoadBoardNumber = 0; 
	typedef std::map<const std::string,const std::string>::const_iterator IT;
	for (IT it = g_mapLoadBoard.begin(); it != g_mapLoadBoard.end(); ++it) {
		if ((atoll(((*it).first).c_str()) &  atoll(m_strFixtureType.c_str())) & atoll(((*it).first).c_str())) {
			//std::cout << (*it).first << " ==>> " << (*it).second << std::endl;
			if ((*it).second != "Any") {
				LoadBoardNumber = LoadBoardNumber | atoll(((*it).first).c_str());
//				std::cout << LoadBoardNumber << " = " << ((*it).first).c_str() << "\n";
			}
		}
	}
	return LoadBoardNumber;  
}

std::string QfcFileParser::
GetLoadBoardName() const
{
    std::string strLoadBoardList  = ""; 
    typedef std::map<const std::string,const std::string>::const_iterator ITER;
    for (ITER it = g_mapLoadBoard.begin(); it != g_mapLoadBoard.end(); ++it)
    {
        if ( ( atoll((((*it).first)).c_str()) &  atoll(m_strFixtureType.c_str()) ) & atoll(((*it).first).c_str()) ) {
            //std::cout << (*it).first << " ==>> " << (*it).second << std::endl;
        if ((*it).second != "Any") {
            strLoadBoardList.append((*it).second);
            strLoadBoardList.append(",");
        }
    }
    }
    strLoadBoardList = strLoadBoardList.substr(0, strLoadBoardList.find_last_of(','));
    //std::cout << "availabale LoadBoards are " << strLoadBoardList << std::endl;
    //return g_mapLoadBoard[m_strFixtureType];  
    return strLoadBoardList;  
}

std::map<const std::string, const std::string> QfcFileParser::
GetLoadBoardNameMap() const 
{
    return g_mapLoadBoard;
}
std::string QfcFileParser::
GetTestResultTypeName() const
{

    std::string strStatusNameList  = ""; 
    if ( m_strTestResultType == "0") {
    //strStatusNameList  = "None";  
    return strStatusNameList;  
        
    }
    typedef std::map<std::string, std::string>::const_iterator ITER;
    for (ITER it = m_mapTestResultTypes.begin(); it != m_mapTestResultTypes.end(); ++it)
    {
        if ( ( atoi((((*it).first)).c_str()) &  atoi(m_strTestResultType.c_str()) ) & atoi(((*it).first).c_str()) ) {
            strStatusNameList.append((*it).second);
            strStatusNameList.append(",");
    }
    }
    strStatusNameList = strStatusNameList.substr(0, strStatusNameList.find_last_of(','));
    return strStatusNameList;  
}
std::string QfcFileParser::
GetTestTypeName() const
{

    std::string strTestTypeNameList  = ""; 
    if ( m_strTestType == "0") {
    //strTestTypeNameList  = "None";  
    return strTestTypeNameList;  
        
    }
    typedef std::map<std::string,std::string>::const_iterator ITER;
    for (ITER it = m_mapTestTypes.begin(); it != m_mapTestTypes.end(); ++it)
    {
        if ( ( atoi((((*it).first)).c_str()) &  atoi(m_strTestType.c_str()) ) & atoi(((*it).first).c_str()) ) {
            strTestTypeNameList.append((*it).second);
            strTestTypeNameList.append(",");
    } 
    }
    strTestTypeNameList = strTestTypeNameList.substr(0, strTestTypeNameList.find_last_of(','));
    return strTestTypeNameList;  
}
std::string QfcFileParser::
GetTesterModeName() const
{
    std::string strTesterModeNameList  = ""; 
    if ( m_strTesterMode == "0") {
        //strTesterModeNameList  = "None";  
        return strTesterModeNameList;  
    }
    typedef std::map<std::string,std::string>::const_iterator ITER;
    for (ITER it = m_mapTesterModes.begin(); it != m_mapTesterModes.end(); ++it)
    {
        if ( ( atoi((((*it).first)).c_str()) &  atoi(m_strTesterMode.c_str()) ) & atoi(((*it).first).c_str()) ) {
            strTesterModeNameList.append((*it).second);
            strTesterModeNameList.append(",");
        }
    }
    strTesterModeNameList = strTesterModeNameList.substr(0, strTesterModeNameList.find_last_of(','));
    return strTesterModeNameList;  
}
std::string QfcFileParser::
GetProgramTypeName() const
{
    std::string strProgramTypeNameList  = ""; 
    if ( m_strProgramType == "0") {
        //strProgramTypeNameList  = "None";  
        return strProgramTypeNameList;  
    }
    typedef std::map<std::string,std::string>::const_iterator ITER;
    for (ITER it = m_mapProgramTypes.begin(); it != m_mapProgramTypes.end(); ++it)
    {
        if ( ( atoi((((*it).first)).c_str()) &  atoi(m_strProgramType.c_str()) ) & atoi(((*it).first).c_str()) ) {
            strProgramTypeNameList.append((*it).second);
            strProgramTypeNameList.append(",");
        }
    }
    strProgramTypeNameList = strProgramTypeNameList.substr(0, strProgramTypeNameList.find_last_of(','));
    return strProgramTypeNameList;  
}
std::string QfcFileParser::
GetTesterTypeName() const
{

    std::string strTesterTypeNameList  = ""; 
    if ( m_strTesterType == "0") {
    //strTesterTypeNameList  = "None";  
    return strTesterTypeNameList;  
        
    }
    typedef std::map<std::string, std::string>::const_iterator ITER;
    for (ITER it = m_mapTesterTypes.begin(); it != m_mapTesterTypes.end(); ++it)
    {
        if ( ( atoi((((*it).first)).c_str()) &  atoi(m_strTesterType.c_str()) ) & atoi(((*it).first).c_str()) ) {
            strTesterTypeNameList.append((*it).second);
            strTesterTypeNameList.append(",");
    }
    }
    strTesterTypeNameList = strTesterTypeNameList.substr(0, strTesterTypeNameList.find_last_of(','));
    return strTesterTypeNameList;  
}

void QfcFileParser::
InitQfcOptionsMaps()
{
    //m_mapTestTypes["0"] = "None";
    m_mapTestTypes["1"] = "Functional";
    m_mapTestTypes["2"] = "Regression";
    m_mapTestTypes["4"] = "Performance";

    //m_mapTesterModes["0"] = "None";
    m_mapTesterModes["1"] = "Offline";
    m_mapTesterModes["2"] = "Online";
    //m_mapTesterModes["3"] = "Online and Offline";
    
    //m_mapTesterTypes["0"] = "None";
    m_mapTesterTypes["1"] = "Diamond";
    m_mapTesterTypes["2"] = "X-Series";
    m_mapTesterTypes["4"] = "Diamondx";
    
    //m_mapTestResultTypes["0"]  = "None";
    m_mapTestResultTypes["1"]  = "Pass";
    m_mapTestResultTypes["2"]  = "Fail";
    m_mapTestResultTypes["4"]  = "Don't Care";
    m_mapTestResultTypes["8"]  = "Cmp File";
    m_mapTestResultTypes["16"]  = "Cmp STDF";
    
    //m_mapProgramTypes["0"] = "None";
    m_mapProgramTypes["1"] = "Dmd_exe";
    m_mapProgramTypes["2"] = "Dsc";
    m_mapProgramTypes["4"] = "Apgc";
    m_mapProgramTypes["8"] = "Link";
    m_mapProgramTypes["16"] = "Script";
    m_mapProgramTypes["32"] = "HUT";
    m_mapProgramTypes["64"] = "AUT";
    m_mapProgramTypes["128"] = "FUT";
    m_mapProgramTypes["256"] = "DUT";
    m_mapProgramTypes["512"] = "PUT";
    m_mapProgramTypes["1024"] = "VUT";
}

int QfcFileParser::
WriteQfcFile(const std::string &a_strQfcFile)
{
// opening qfc file for reading    
    QDomDocument doc("mydocument");
    QString fileName = a_strQfcFile.c_str();
    // if (fileName.isEmpty()) {
    //   std::cout << "Empty" << std::endl;
    //     return 1;
    // }    
    QFile file(fileName);
    if (!file.open(QIODevice::ReadWrite | QFile::Text)) {
        QMessageBox msgBox;
        msgBox.setIcon( QMessageBox::Warning);
        std::string str = "Can't write file " + fileName.toStdString() + "\n" + file.errorString().toStdString();
        msgBox.setText(str.c_str());
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
        return 2;
    }
    if (!doc.setContent(&file)) {
        QMessageBox msgBox;
        msgBox.setIcon( QMessageBox::Warning);
        std::string str = "Can't setContent file" + fileName.toStdString() + "\n" + file.errorString().toStdString();
        msgBox.setText(str.c_str());
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
        file.close();
        ///std::cout << "Incha  ?" << std::endl;
        return 1;
    }

    // dreating new qfc temporary file
    QString FileName = "/tmp/new.qfc";
    system("touch /tmp/new.qfc");

    if (FileName.isEmpty()) {
        std::cout << "Empty" << std::endl;
        return 1;
    }   
    QFile File(FileName);
    if (!File.open(QIODevice::ReadWrite | QFile::Text)) {
        QMessageBox msgBox;
        msgBox.setIcon( QMessageBox::Warning);
        std::string str = "Can't write file" + FileName.toStdString() + "\n" + File.errorString().toStdString();
        msgBox.setText(str.c_str());
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.exec();
        return 1;
    }
//
    QXmlStreamWriter xmlWriter(&File);
    xmlWriter.setAutoFormatting(true);
    xmlWriter.writeStartDocument();

    QDomElement docElem = doc.documentElement();
    xmlWriter.writeStartElement(docElem.tagName());
    QDomNode n = docElem.firstChild();
    while(!n.isNull()) {
    QDomElement e = n.toElement(); 
    if(!e.isNull()) {
        xmlWriter.writeStartElement(e.tagName());
    }
    QDomNode ne = e.firstChild();
    while (!ne.isNull()) {
        QDomElement e_of_e = ne.toElement(); 
        if(!e.isNull()) {
        std::string strNewText = GetElementText(e_of_e.tagName().toStdString());
        //std::cout << e_of_e.tagName().toStdString() << strNewText << std::endl; 
        xmlWriter.writeTextElement(e_of_e.tagName(), strNewText.c_str());
        }
        ne = ne.nextSibling();
        
    }
    n = n.nextSibling();
    }
    for (int i = 0; i < m_strListMissingFields.size(); ++i) {
        std::string strNewText = GetElementText(m_strListMissingFields[i].toStdString());
        xmlWriter.writeTextElement(m_strListMissingFields[i], strNewText.c_str());
    }
    xmlWriter.writeEndDocument();
    file.close();
    File.close();

    std::string mvFiles = "mv /tmp/new.qfc " + a_strQfcFile;
    //std::cout << a_strQfcFile << std::endl;
    system(mvFiles.c_str());
    return 0;

}
std::string QfcFileParser::
GetElementText(const std::string &a_strTagName)
{

    if (a_strTagName == "TEST_NAME")  {
         return m_strTestName;
    }
    else if (a_strTagName == "TEST_DESCRIPTION") {
        return m_strTestDescription;
    }
    else if (a_strTagName == "MIN_SW_VERSION") {
        return m_strMinSWVersion;
    }
    else if (a_strTagName == "MAX_SW_VERSION") {
        return m_strMaxSWVersion;
    }
    else if (a_strTagName == "TEST_STATUS") {
        return m_strTestStatus;
    }
    else if (a_strTagName == "TEST_TYPE") {
        QString str = m_strTestType.c_str();
    //std::cout << "Test Type s " << m_strTestType << std::endl;
    QStringList strTestTypeList = str.split(",", QString::SkipEmptyParts);
        typedef std::map<std::string, std::string>::const_iterator ITER;
    int mask = 0;
    for (int i = 0; i < strTestTypeList.size(); ++i) { 
        for (ITER it = m_mapTestTypes.begin(); it != m_mapTestTypes.end(); ++it)
        {
            if ( (*it).second == strTestTypeList.at(i).toLocal8Bit().constData() ) {
                //std::cout << (*it).first << std::endl;
                mask = atoi((*it).first.c_str()) | mask ;
                //std::cout << mask << std::endl;
                //return (*it).first;
            }
        }
    }
    std::ostringstream oss(std::ostringstream::out);
    oss << mask;
    m_strTestType = oss.str();
    //std::cout << "Test Type s  afterMasking" << m_strTestType << std::endl;
        return m_strTestType;
    }
    else if (a_strTagName == "MAX_TEST_TIME") {
        return m_strMaxTestTime;
    }
    else if (a_strTagName == "TESTER_MODE") {
        QString str = m_strTesterMode.c_str();
    QStringList strTesterModeList = str.split(",", QString::SkipEmptyParts);
        typedef std::map<std::string, std::string>::const_iterator ITER;
    int mask = 0;
    for (int i = 0; i < strTesterModeList.size(); ++i) { 
        for (ITER it = m_mapTesterModes.begin(); it != m_mapTesterModes.end(); ++it)
        {
            if ( (*it).second == strTesterModeList.at(i).toLocal8Bit().constData() ) {
                //std::cout << (*it).first << std::endl;
                mask = atoi((*it).first.c_str()) | mask ;
                //std::cout << mask << std::endl;
                //return (*it).first;
            }
        }
    }
    std::ostringstream oss(std::ostringstream::out);
    oss << mask;
    m_strTesterMode = oss.str();
        return m_strTesterMode;
    }
    else if (a_strTagName == "TESTER_TYPE") {
        QString str = m_strTesterType.c_str();
    QStringList strTesterTypeList = str.split(",", QString::SkipEmptyParts);
        typedef std::map<std::string, std::string>::const_iterator ITER;
    int mask = 0;
    for (int i = 0; i < strTesterTypeList.size(); ++i) { 
        for (ITER it = m_mapTesterTypes.begin(); it != m_mapTesterTypes.end(); ++it)
        {
            if ( (*it).second == strTesterTypeList.at(i).toLocal8Bit().constData() ) {
                //std::cout << (*it).first << std::endl;
                mask = atoi((*it).first.c_str()) | mask ;
                //std::cout << mask << std::endl;
                //return (*it).first;
            }
        }
    }
    std::ostringstream oss(std::ostringstream::out);
    oss << mask;
    m_strTesterType = oss.str();
        return m_strTesterType;
    }
    else if (a_strTagName == "TEST_RESULT_TYPE") {
        QString str = m_strTestResultType.c_str();
    QStringList strTestResultList = str.split(",", QString::SkipEmptyParts);
        typedef std::map<std::string, std::string>::const_iterator ITER;
    int mask = 0;
    for (int i = 0; i < strTestResultList.size(); ++i) { 
        for (ITER it = m_mapTestResultTypes.begin(); it != m_mapTestResultTypes.end(); ++it)
        {
            if ( (*it).second == strTestResultList.at(i).toLocal8Bit().constData() ) {
                //std::cout << (*it).first << std::endl;
                mask = atoi((*it).first.c_str()) | mask ;
                //std::cout << mask << std::endl;
                //return (*it).first;
            }
        }
    }
    std::ostringstream oss(std::ostringstream::out);
    oss << mask;
    m_strTestResultType = oss.str();
        return m_strTestResultType;
    }
    else if (a_strTagName == "FIXTURE_TYPE") {
	QString str = m_strFixtureType.c_str();
	QStringList strLoadBoardList = str.split(",", QString::SkipEmptyParts);
	typedef std::map<const std::string,const std::string>::const_iterator ITER;
	long long mask = 0;
	for (int i = 0; i < strLoadBoardList.size(); ++i) {
		for (ITER it = g_mapLoadBoard.begin(); it != g_mapLoadBoard.end(); ++it) {
			if ((*it).second == strLoadBoardList.at(i).toLocal8Bit().constData()) {
				mask = atoll((*it).first.c_str()) | mask;
				//std::cout << (*it).first.c_str() << " = " << mask <<  "||\n";
			}
		}
	}
	std::ostringstream oss(std::ostringstream::out);
	oss << mask;
	m_strFixtureType = oss.str();
	return m_strFixtureType;
    }
    else if (a_strTagName == "PROGRAM_TYPE") {
        //return    m_mapProgramTypes[m_strProgramType];
        QString str = m_strProgramType.c_str();
    QStringList strProgramTypeList = str.split(",", QString::SkipEmptyParts);
        typedef std::map<std::string, std::string>::const_iterator ITER;
    int mask = 0;
    for (int i = 0; i < strProgramTypeList.size(); ++i) { 
        for (ITER it = m_mapProgramTypes.begin(); it != m_mapProgramTypes.end(); ++it)
        {
            if ( (*it).second == strProgramTypeList.at(i).toLocal8Bit().constData() ) {
                //std::cout << (*it).first << std::endl;
                mask = atoi((*it).first.c_str()) | mask ;
                //std::cout << mask << std::endl;
                //return (*it).first;
            }
        }
    }
    std::ostringstream oss(std::ostringstream::out);
    oss << mask;
    m_strProgramType = oss.str();
    return m_strProgramType;

    }
    else if (a_strTagName == "COMMAND_SCRIPT") {
        return m_strCommandScript;
    }
    else if (a_strTagName == "USE_LOG_FOR_COMPARE") {
        return m_strUseLogForCompare;
    }
    else {
        std::cout << a_strTagName << "is unknown tag name !!!" <<  std::endl;
    }
    return "is unknown tag name !";
}

void QfcFileParser::
SetFileName(const std::string &a_strFileName)                 
{ 
    m_strFileName = a_strFileName;
}
void QfcFileParser::
SetTestName(const std::string &a_strTestName)                
{ 
    m_strTestName = a_strTestName;
}
void QfcFileParser::
SetTestDescription(const std::string &a_strTestDescription)   
{ 
    m_strTestDescription = a_strTestDescription;
}
void QfcFileParser::
SetMinSWVersion(const std::string &a_strMinSWVersion)         
{ 
    m_strMinSWVersion = a_strMinSWVersion;
}
void QfcFileParser::
SetMaxSWVersion(const std::string &a_strMaxSWVersion)         
{ 
    m_strMaxSWVersion = a_strMaxSWVersion;
}
void QfcFileParser::
SetTestStatus(const std::string &a_strTestStatus)             
{ 
    m_strTestStatus = a_strTestStatus;
}
void QfcFileParser::
SetTestType(const std::string &a_strTestType)              
{ 
    m_strTestType = a_strTestType;
}
void QfcFileParser::
SetMaxTestTime(const std::string &a_strMaxTestTime)           
{ 
    m_strMaxTestTime = a_strMaxTestTime;
}
void QfcFileParser::
SetTesterMode(const std::string &a_strTesterMode)             
{ 
    m_strTesterMode = a_strTesterMode;
}
void QfcFileParser::
SetTesterType(const std::string &a_strTesterType)             
{ 
    m_strTesterType = a_strTesterType;
}
void QfcFileParser::
SetTestResultType(const std::string &a_strTestResultType)     
{ 
    m_strTestResultType = a_strTestResultType;
}
void QfcFileParser::
SetFixtureType(const std::string &a_strFixtureType)           
{ 
    m_strFixtureType = a_strFixtureType;
}
void QfcFileParser::
SetProgramType(const std::string &a_strProgramType)           
{ 
    m_strProgramType = a_strProgramType;
}
void QfcFileParser::
SetCommandScript(const std::string &a_strCommandScript)       
{ 
    m_strCommandScript = a_strCommandScript;
}
void QfcFileParser::
SetUseLogForCompare(const std::string &a_strUseLogForCompare)
{
    m_strUseLogForCompare = a_strUseLogForCompare;
}

/// testing were test case vslid or not
bool QfcFileParser::
isInvalidTestCase() const
{
     std::cout << "m_strTestDescription " << m_strTestDescription << "\t" << m_strTestDescription .size() << std::endl;
    if (  m_strUseLogForCompare == "" || m_strCommandScript == "" || 
        m_strProgramType == "" || m_strFixtureType == "" || 
        m_strTestType == "" || m_strTesterType == "" || 
        m_strTestResultType == "" || m_strTestStatus == "" ||
        m_strTesterMode == "" || m_strTestName == "" //||
        //m_strTestDescription == ""
        ) {
            return true;
        } else if ( m_strProgramType == "0" || m_strFixtureType == "0" ||
                m_strTesterType == "0" || m_strTesterMode == "0" ||
            m_strTestResultType == "0" || m_strTestType == "0"
        ) {
            return true;
        }
        return false;
}


