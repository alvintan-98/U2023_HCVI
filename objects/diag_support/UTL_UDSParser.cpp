#include "UTL_UDSTaskDescription.h"

#include <TestProg.hxx>
#include <QtXml/qdom.h>
#include <QtCore/qfile.h>
#include <QtCore/QString>
#include "UTL_ModelInterface.h"
#include <UTLErrorHandlerSA.hxx>
#include <sys/stat.h>
// third party instruments support
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "UnisonPlugin.h"
#include "UnisonRelease.h"
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include <linux/limits.h>

#include "dev/UTL_ModelSupport.h"

using namespace UDS;
using namespace UTL;
using namespace LTXC;
using namespace std;
static const char *currentParsingXMLFile = NULL;
bool validatePhase = false;

// return true if is is a space of any form
bool isspace( char c )
{
    return( c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f');
}

// return the size of the modified string after removing all trailing whithe space including tab, cr, formfeed, linefeed
string removeSpace( char *str)
{
    int i,           // general loop index
        first,       // index of first non-whitespace character
        last,        // index of last non-whitespace character
        found_space; // boolean: true if at least one whitespace was found
    int len = strlen(str) + 1;
    char *s = new char[len];
    strncpy(s, str, len);

    // Find the first non-whitespace character.
    for( first = 0; s[first]; ++first )
        if( !isspace( s[first] ))
            break;

    // Find the last non-whitespace character.
    for( last = strlen(s) - 1; last > first; --last )
        if( !isspace( s[last] ))
            break;

    // Move characters in string 's' between 'first' & 'last' to the
    // beginning of string 's', converting one or more whitespace
    // characters to a single space.
    for( i = 0, found_space = 0; first <= last; ++i, ++first )
    {
        // While whitespace is found, skip past it.
        while( isspace( s[first] ))
        {
            ++first;
            found_space = 1;
        }
        // If whitespace was found, write one space to 's'
        if( found_space )
        {
            s[i++] = ' ';
            found_space = 0;
        }
        // Copy next character
        s[i] = s[first];
    }
    s[i] = '\0'; // Terminate the string

    // Return the modified string 's'.
    string retStr(s);
    delete []s;
    return retStr;
}

static const char *TaskDescKeyword = "TaskDescription";
static const char *SetupListKeyword = "SetupList";
static const char *CustomActionKeyword = "CustomActions";
static const char *RoleAttributeKeyword = "RoleDefaults";
static bool foundSetupListFile = false;
#define XML_FIND_TASKDESC   0
#define XML_FIND_SETUPLIST  1
#define XML_FIND_BOTH       2

// Char params are represented by the same data structure as task params.
struct TaskParameter {
    string paramName;
    UDS::DataType type;
    string value;

    TaskParameter(const string &name, const DataType &t, const string &val) : paramName(name), type(t), value(val) {}
    ~TaskParameter() { }
};


struct TaskLimits {
    string limitName;
    DataType type;
    string exp;
    string lo;
    string hi;
    string cond;
    TaskLimits(const string &name, const DataType &t, const string &e, const string &l, const string &h, const string &c):
        limitName(name), type(t), exp(e), lo(l), hi(h), cond(c) {}
	   
    ~TaskLimits() { }
};


struct TaskAction {
    string actionName;
    string libraryName;
    string functionName;
    TaskAction(const string &name, const string &lib, const string &func) :
        actionName(name), libraryName(lib), functionName(func) {};
    ~TaskAction() { }
};


DataType GetDataType(QString typeStr)
{
    UDS::DataType type=UDS::TYPE_UNDEFINED; // default
    if (typeStr == "Float")
        type = UDS::TYPE_FLOAT;
    else if (typeStr == "Int")
        type = UDS::TYPE_INT;
    else if (typeStr == "Unsigned")
        type = UDS::TYPE_UINT;
    else if (typeStr == "Bool")
        type = UDS::TYPE_BOOL;
    else if (typeStr == "String")
        type = UDS::TYPE_STRING;
    return type;
}


// Parse a task parameter from the XML input.  Example:
//      <Parameter Name="MyInt">  <Type>Int</Type>  <Value>99</Value>  </Parameter>
TaskParameter *ParseTaskParam(QDomElement &paramElement)
{
    TaskParameter *param = NULL;
    char buff[BUFSIZ];
    int len = 0;

    if (paramElement.attribute("Name") != "")
    {
        // 1. Get Parameter name
        QByteArray bytes = paramElement.attribute("Name").toLatin1();
        string name(removeSpace(bytes.data()));
        DataType type;
        string val;
        // 2. Parse through the task parameter info
        for (QDomElement paramInfo = paramElement.firstChildElement(); !paramInfo.isNull(); paramInfo = paramInfo.nextSiblingElement())
        {
            if (paramInfo.tagName() == "Type") {
                type = GetDataType(paramInfo.text());
                if (type == UDS::TYPE_UNDEFINED) {
                    sprintf(buff, "Error !!! ParseTaskParam(): Invalid data type for param name \'%s\' in file \'%s\'", name.c_str(), currentParsingXMLFile);
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                }
            } else if (paramInfo.tagName() == "Value") {
                bytes = paramInfo.text().toLatin1();
                val = removeSpace(bytes.data());
            } else {
                sprintf(buff, "Error !!! ParseTaskParam(): Invalid keyword \'%s\' for task param name \'%s\' in file \'%s\'", paramInfo.tagName().toLatin1().data(), name.c_str(), currentParsingXMLFile);  
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);                                 
            }                                                                                                            
        }
        if (!name.empty() && (type != UDS::TYPE_UNDEFINED))
            param = new TaskParameter(name, type, val);
    } else {
        sprintf(buff, "Error !!! ParseTaskParam(): Empty task param name in file \'%s\'", currentParsingXMLFile);
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
    }
    return param;
}

// Similar to ParseTaskParam, but this does not expect to find <Type> in the
// input.
// Return Value:  a filled-in TaskParameter struct, where "type" is not
// defined.
TaskParameter *ParseCharParam(QDomElement &paramElement)
{
    TaskParameter *param = NULL;
    char buff[BUFSIZ];
    int len = 0;

    if (paramElement.attribute("Name") != "") {
        // 1. Get Parameter name
        QByteArray bytes = paramElement.attribute("Name").toLatin1();
        string name(removeSpace(bytes.data()));
        DataType type = UDS::TYPE_STRING;
        string val;
        // 2. Parse through the task parameter info
        for (QDomElement paramInfo = paramElement.firstChildElement(); !paramInfo.isNull(); paramInfo = paramInfo.nextSiblingElement())
        {
            if (paramInfo.tagName() == "Value") {
                bytes = paramInfo.text().toLatin1();
                val = removeSpace(bytes.data());
            } else {
                sprintf(buff, "Error !!! ParseCharParam(): Invalid keyword \'%s\' for task param name \'%s\' in file \'%s\'", paramInfo.tagName().toLatin1().data(), name.c_str(), currentParsingXMLFile);  
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);                                 
            }                                                                                                            
        }
        if (!name.empty())
            param = new TaskParameter(name, type, val);
    } else {
        sprintf(buff, "Error !!! ParseCharParam(): Empty task param name in file \'%s\'", currentParsingXMLFile);
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
    }
    return param;
}

TaskLimits *ParseTaskLimits(QDomElement &limitElement)
{
    TaskLimits *limit = NULL;
    char buff[BUFSIZ];
    //int len = 0;

    if (limitElement.attribute("Name") != "")
    {
        // 1. Get Limit name
        QByteArray bytes = limitElement.attribute("Name").toLatin1();
        //len = bytes.size() + 1;
        string name(removeSpace(bytes.data()));
        DataType type = UDS::TYPE_UNDEFINED;
        string exp;
        string lo;
        string hi;
        string cond("0");
        // 2. Parse through the task limit info
        for (QDomElement limInfo = limitElement.firstChildElement(); !limInfo.isNull(); limInfo = limInfo.nextSiblingElement())
        {
            bytes = limInfo.text().toLatin1();
            if (limInfo.tagName() == "Type") {
                type = GetDataType(limInfo.text());
                if (type == UDS::TYPE_UNDEFINED) {
                    sprintf(buff, "Error !!! ParseTaskLimits(): Invalid data type for limit name \'%s\' in file \'%s\'", name.c_str(), currentParsingXMLFile);
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                }
            } else if (limInfo.tagName() == "Expect") {
                exp = removeSpace(bytes.data());
            } else if (limInfo.tagName() == "LowLimit") {
                lo = removeSpace(bytes.data());
            } else if (limInfo.tagName() == "HighLimit") {
                hi = removeSpace( bytes.data());
            } else if (limInfo.tagName() == "Condition") {
                cond = removeSpace(bytes.data());
            } else {
                sprintf(buff, "Error !!! ParseTaskLimits(): Invalid keyword \'%s\' for task limit name \'%s\' in file \'%s\'", limInfo.tagName().toLatin1().data(), name.c_str(), currentParsingXMLFile);
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
            }
        }
        if (!name.empty() && (type != UDS::TYPE_UNDEFINED) )
            limit = new TaskLimits(name, type, exp, lo, hi, cond);
    } else {
        sprintf(buff, "Error !!! ParseTaskLimits(): Empty task limit name in file \'%s\'", currentParsingXMLFile);
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
    }

    return limit;

}


bool ParseUDSTaskDescElements(QDomElement &element, bool ignoreDuplicate)
{
    bool status = true;  // assuming everything is good
    char buff[BUFSIZ];
    int len = 0;
    
    UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
    if (!pGlobalTask) {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Error!!! ParseUDSTaskDescElements(): Invalid pGlobalTask pointer", NULL,__FILE__, __LINE__);
        return false;
    }

    for (QDomElement task = element.firstChildElement(); (!task.isNull()) && status ; task= task.nextSiblingElement())
    {
        string intName, extName, parent, desc, classN, stdf, lib, instrName, HWType, AssocHwType, order, Attr, testTyp, lb;
        bool isGrp = false;
        bool firstHW = true;
        bool firstAssocHW = true;
        bool firstAttr = true;
        bool firstLB = true;
        bool firstInstrName = true;
        QByteArray bytes;
	    // is new hwtype, loadboard or instrumentName defined
        bool newLoadboard = false;
        bool newHW = false;
        bool newAssocHW = false;
        bool newInstrName = false;
        // for list of delimeter string
        QString hwType("");
        QString assocHwType("");
        QString attr("");
        QString loadboards("");
        QString instr_name("");
        if ((task.tagName() == "Group") || (task.tagName() == "Task"))
        {            
            if (task.tagName() == "Group") 
                isGrp = true;
            
            TaskParameter **taskParArr;
            TaskLimits **taskLimArr;
            if (task.attribute("Name") != "")
            {
                // 1. Get internal name
                bytes = task.attribute("Name").toLatin1();
                intName = removeSpace(bytes.data());
                // 2. Parse through the task/group desc
                QDomNodeList parList = task.elementsByTagName("Parameter");
                int numParams = parList.count();
                taskParArr = new TaskParameter*[numParams];
                QDomNodeList limList = task.elementsByTagName("Limits");
                int numLim = limList.count();
                taskLimArr = new TaskLimits*[numLim];
                numParams = numLim = 0;
                for (QDomElement taskInfo = task.firstChildElement(); (!taskInfo.isNull()) && status; taskInfo = taskInfo.nextSiblingElement())
                {
                    bytes = taskInfo.text().toLatin1();
                    if (taskInfo.tagName() == "ExtName")  {
                        extName = removeSpace(bytes.data());
                    } else if (taskInfo.tagName() == "Parent") {
                        parent = removeSpace(bytes.data());
                    } else if (taskInfo.tagName() == "Description") {
                        desc = removeSpace(bytes.data());
                    } else if (taskInfo.tagName() == "STDF") {
                        stdf = removeSpace(bytes.data());
                    } else if (taskInfo.tagName() == "Library") {
                        lib = removeSpace(bytes.data());
                    } else if (taskInfo.tagName() == "Class") {
                        classN = removeSpace(bytes.data());
                    } else if (taskInfo.tagName() == "InstrumentName") {
                    	newInstrName = true;
                        if (firstInstrName == false) 
                        	instr_name += ", ";
                        else
                        	firstInstrName = false;
                        instr_name += taskInfo.text();
                    } else if (taskInfo.tagName() == "HWType")  {
                        newHW = true;
                        if (firstHW == false) 
                            hwType += ", ";
                        else
                            firstHW = false;
                        hwType += taskInfo.text();
                    } else if (taskInfo.tagName() == "AssociatedHwType")  {
                        newAssocHW = true;
                        if (firstAssocHW == false) 
                            assocHwType += ", ";
                        else
                            firstAssocHW = false;
                        assocHwType += taskInfo.text();
                    } else if (taskInfo.tagName() == "Attribute") {
                        if (firstAttr == false) 
                            attr += ", ";
                        else
                            firstAttr = false;
                        attr += taskInfo.text();
                    } else if (taskInfo.tagName() == "Loadboard") {
                        newLoadboard = true;
                        if (firstLB == false)
                            loadboards += ",";
                        else 
                            firstLB = false;
                        loadboards += taskInfo.text();
                    } else if (taskInfo.tagName() == "TesterType") {
                        testTyp = removeSpace(bytes.data());
                    } else if (taskInfo.tagName() == "Order") {
                        order = removeSpace(bytes.data());
                    } else if (taskInfo.tagName() == "Parameter") {
                        taskParArr[numParams++] = ParseTaskParam(taskInfo);
                    } else if (taskInfo.tagName() == "Limits") {
                        taskLimArr[numLim++] = ParseTaskLimits(taskInfo);
                    } else {
                        sprintf(buff, "Error !!! ParseUDSTaskDescElements(): Invalid keyword: \'%s\' for task \'%s\' in file \'%s\'", taskInfo.tagName().toLatin1().data(), intName.c_str(), currentParsingXMLFile);
                        UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                        status = false;
                    }
                }
                if (status) {
                    if (newInstrName) {  // do this check to allow "" override
                        bytes = instr_name.toLatin1();
                        instrName = removeSpace(bytes.data());
                    }
                    if (newHW) {  // do this check to allow "" override
                        bytes = hwType.toLatin1();
                        HWType = removeSpace(bytes.data());
                    }
                    if (newAssocHW) {  // do this check to allow "" override
                        bytes = assocHwType.toLatin1();
                        AssocHwType = removeSpace(bytes.data());
                    }
                    if (attr !=  "") {
                        bytes = attr.toLatin1();
                        Attr = removeSpace(bytes.data());
                    }
                    if (newLoadboard) { // do this to allow "" override
                        bytes = loadboards.toLatin1();
                        lb = removeSpace(bytes.data());
                    }

                    // 3. Build task Desc with the above information
                    if (!intName.empty() && !parent.empty()) 
                    {
                        bool existed = false;
                        // Check if task already exists and fully loaded
                        UTL_UDSTaskDesc *task = pGlobalTask->GetTaskDesc(intName.c_str());
                        if (task) {
                            if (!task->doNeedUpdate()) {
                                if (!validatePhase)
                                {
                                    // If found duplicate, just ignore per Mark and Diana's decision dated 10/28/2010 SPR130721
                                    // However; for unit test, print out error if there are any duplicate and force fail
                                    if (ignoreDuplicate == false)
                                    {
                                        status = false;
                                        printf("Warning !!! ParseUDSTaskDescElements(): Task \'%s\' in file \'%s\' already existed\n", intName.c_str(), currentParsingXMLFile);           
                                    }
                                }
                                existed = true;
                            }
                        }
                        
                        if ((existed == false) && (pGlobalTask->AddTaskDesc(isGrp, intName.c_str(), parent.c_str(), lib.c_str(), classN.c_str()) == true))
                        {                        
                            UTL_UDSTaskDesc* pDesc = pGlobalTask->GetTaskDesc(intName.c_str());
                            if (!extName.empty()) pDesc->SetExternalName(extName.c_str());
                            if (!desc.empty()) pDesc->SetDescription(desc.c_str());
                            if (!order.empty()) pDesc->SetOrder(atoi(order.c_str()));
                            if (!instrName.empty()) pDesc->SetInstrumentName(instrName.c_str());
                            if (!HWType.empty()) pDesc->SetHardwareTypeStr(HWType.c_str());
                            if (!AssocHwType.empty()) pDesc->SetAssociatedHwTypeStr(AssocHwType.c_str());
                            if (!Attr.empty()) pDesc->SetAttributes(Attr.c_str());
                            if (!stdf.empty()) pDesc->SetStdfName(stdf.c_str()); 
                            if (!lb.empty()) pDesc->SetLoadboards(lb.c_str());
                            if (!testTyp.empty()) pDesc->SetTesterType(testTyp.c_str());
                      
                            if( getenv("LTXC_DIAG_TRACE_LOAD") != NULL )
                                printf( "\tTask Desc : %s\n", intName.c_str() ); // debug trace

                            for (int i = 0; i < numParams; i++) {
                                if (taskParArr[i]) {
                                    switch (taskParArr[i]->type) {
                                    case UDS::TYPE_INT: pDesc->AddTaskParameter(taskParArr[i]->paramName.c_str(), (int)atoi(taskParArr[i]->value.c_str()));
                                        break;
                                    case UDS::TYPE_UINT: pDesc->AddTaskParameter(taskParArr[i]->paramName.c_str(), (unsigned int)strtoul(taskParArr[i]->value.c_str(), NULL, 0));
                                        break;
                                    case UDS::TYPE_FLOAT: pDesc->AddTaskParameter(taskParArr[i]->paramName.c_str(), (double)atof(taskParArr[i]->value.c_str()));
                                        break;
                                    case UDS::TYPE_STRING: pDesc->AddTaskParameter(taskParArr[i]->paramName.c_str(), taskParArr[i]->value.c_str());
                                        break;
                                    case UDS::TYPE_BOOL: 
                                        if (strncasecmp(taskParArr[i]->value.c_str(), "true", 4) == 0)
                                            pDesc->AddTaskParameter(taskParArr[i]->paramName.c_str(), true);
                                        else
                                            pDesc->AddTaskParameter(taskParArr[i]->paramName.c_str(), false);
                                        break;
                                    default: break;
                                    }
                                }
                            }
                            for (int i = 0; i < numLim; i++) {
                                if (taskLimArr[i]) {
                                    switch (taskLimArr[i]->type) {
                                        case UDS::TYPE_INT: pDesc->AddTaskLimits(taskLimArr[i]->limitName.c_str(), atoi(taskLimArr[i]->exp.c_str()),atoi(taskLimArr[i]->lo.c_str()), atoi(taskLimArr[i]->hi.c_str()), atoi(taskLimArr[i]->cond.c_str()));
                                            break;
                                        case UDS::TYPE_UINT: pDesc->AddTaskLimits(taskLimArr[i]->limitName.c_str(), (unsigned int)strtoul(taskLimArr[i]->exp.c_str(), NULL, 0),(unsigned int)strtoul(taskLimArr[i]->lo.c_str(), NULL, 0), (unsigned int)strtoul(taskLimArr[i]->hi.c_str(), NULL, 0), (unsigned int)strtoul(taskLimArr[i]->cond.c_str(), NULL, 0) );
                                            break;
                                        case UDS::TYPE_FLOAT: pDesc->AddTaskLimits(taskLimArr[i]->limitName.c_str(), (double)atof(taskLimArr[i]->exp.c_str()), (double)atof(taskLimArr[i]->lo.c_str()), (double)atof(taskLimArr[i]->hi.c_str()), (double)atof(taskLimArr[i]->cond.c_str()) );
                                            break;
                                        case UDS::TYPE_STRING: pDesc->AddTaskLimits(taskLimArr[i]->limitName.c_str(), taskLimArr[i]->exp.c_str(), taskLimArr[i]->lo.c_str(), taskLimArr[i]->hi.c_str(), taskLimArr[i]->cond.c_str() );
                                            break;
                                        default: break;
                                    }
                                }
                            }
                        }
                    } else {
                        if (intName.empty()) {
                            sprintf(buff, "Error!!! ParseUDSTaskDescElements(): Missing internal task name in file \'%s\'", currentParsingXMLFile);
                            UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                            status = false;
                        }
                        if (parent.empty()) {
                            sprintf(buff, "Error!!! ParseUDSTaskDescElements(): Missing parent task name in file \'%s\'", currentParsingXMLFile);
                            UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                            status = false;
                        }
                    }
                }
                for (int i = numParams-1; i >= 0; i--) {
                    if (taskParArr[i]) 
                        delete taskParArr[i]; taskParArr[i] = NULL;
                }
                delete []taskParArr; taskParArr = NULL;
                for (int i = numLim-1; i >= 0; i--) {
                    if (taskLimArr[i]) 
                        delete taskLimArr[i]; taskLimArr[i] = NULL;
                }
                delete []taskLimArr; taskLimArr = NULL;

                
            }
        } else {                          
            sprintf(buff, "Error!!! ParseUDSTaskDescElement(): Invalid keyword \'%s\' in file \'%s\'", task.tagName().toLatin1().data(), currentParsingXMLFile);
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
            status = false;
        }
    }
	return status;
}

// Update a char param value, or create one if it doesn't already exist.
// Args:
//   taskName  - task to which this char param belongs (e.g. "Gen to Mux Chk")
//   paramName - char param name (e.g. "Frequency")
//   value     - value represented as a string (e.g. "6.0e+6")
void UDS_UpdateCharParam(const std::string & taskName, const std::string & paramName,
    const std::string & value)
{
    UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
    if (!pGlobalTask) {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Error!!! UDS_UpdateCharParam(): Invalid pGlobalTask pointer", NULL, __FILE__, __LINE__);
        return ;
    }

    UTL_UDSTaskDesc* pDesc = pGlobalTask->GetTaskDesc(taskName.c_str());
    if (pDesc == NULL) {
        ostringstream buff;
        buff << "Error!!! UDS_UpdateCharParam(): No task description found for " << taskName;
        UTL_ReportError(UTL_ERR_GENERIC_WARNING,
        buff.str().c_str(), NULL, __FILE__, __LINE__);
        return ;
    }

    char cbuff[1024];  // TODO:  finite buffer size is an overflow risk.
    const char *cval = cbuff;

    // 2021-07-12:  Every char param that is read from a setup.xml will be created with
    // type == string and pending == true.  The real data type will be determined at
    // "GetCharParameter" time.
    if (pDesc->GetTaskCharacterization(paramName.c_str(), cval) == true)
        pDesc->SetTaskCharacterization(paramName.c_str(), (value.c_str()));
    else
        pDesc->AddTaskCharacterization(paramName.c_str(), (value.c_str()),
            0/*description*/, true/*typePending*/);
}

bool ParseUDSTaskSetupElement(QDomElement &element)
{
    bool status = true;
    char buff[BUFSIZ];

    UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
    if (!pGlobalTask) {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Error!!! ParseUDSTaskSetupElements(): Invalid pGlobalTask pointer", NULL,__FILE__, __LINE__);
        return false;
    }
    for (QDomElement task = element.firstChildElement(); (!task.isNull()) && status; task= task.nextSiblingElement())
    {
        string taskName;
        bool enable = true;
        QByteArray bytes;                                                                  
        int len = 0;
        if (task.tagName() == "Task")
        {            
            if (task.attribute("Name") != "")
            {
                // 1. Get task name
                bytes = task.attribute("Name").toLatin1();
                taskName = removeSpace(bytes.data());
                
                // 2. Check if task is set enable or disable
                for (QDomElement taskInfo = task.firstChildElement(); (!taskInfo.isNull()) && status; taskInfo = taskInfo.nextSiblingElement())
                {
                    // Look for child elements here.  The expected children (if any) are <Enable> or <Parameter>.
                    bytes = taskInfo.text().toLatin1();
                    if (taskInfo.tagName() == "Parameter")  {
                        TaskParameter *parm = ParseCharParam(taskInfo);
#if 0
                    cout << " Parameter name: " << parm->paramName;
                    cout << " value: " << parm->value;
                    cout << endl;
#endif
                        UDS_UpdateCharParam(taskName, parm->paramName, parm->value);
                        delete parm;
                    }
                    else if (taskInfo.tagName() == "Enable")  {
                        if (bytes == "false") 
                            enable = false;
                    } else {
                        sprintf(buff, "Error!!! ParseUDSTaskSetupElement(): Invaid keyword \'%s\' in file \'%s\'", taskInfo.tagName().toLatin1().data(), currentParsingXMLFile);
                        UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                        status = false;
                    }
                }

                //3. Add to setupList
                pGlobalTask->AddSetupTask(taskName.c_str(), enable);
            } else {
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Error!!! ParseUDSTaskSetupElement(): Missing task name", NULL, __FILE__, __LINE__);
                status = false;
            }
        } else {
            sprintf(buff, "Error!!! ParseUDSTaskSetupElement(): Invaid keyword \'%s\' in file \'%s\'", task.tagName().toLatin1().data(), currentParsingXMLFile);
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
            status = false;
        }
    }
    return status;
}


bool ParseUDSCustomActions(QDomElement &element, const char *userRoleStr)
{
    bool status = true;
    bool foundMatch = false;
    int len = 0;

    UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
    if (!pGlobalTask) {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Error!!! ParseUDSCustomActions(): Invalid pGlobalTask pointer", NULL, __FILE__, __LINE__);
        return false;
    }
    for (QDomElement userRole = element.firstChildElement(); !foundMatch && !userRole.isNull(); userRole= userRole.nextSiblingElement())
    {
        char buff[BUFSIZ];
        QByteArray bytes;                                                                  
        if (userRole.tagName() == "UserRole")
        {            
            if (userRole.attribute("Name") != "")
            {
                // 1. Get user role  name
                bytes = userRole.attribute("Name").toLatin1();
                if (strcmp(userRoleStr, bytes.data()) == 0)  // found match
                {
                    foundMatch = true;
                    pGlobalTask->CleanupCustomActions();  // Cleanup whatever there for old user role
                    // 2. Query custom action information for the userRole
                    for (QDomElement action = userRole.firstChildElement(); !action.isNull(); action = action.nextSiblingElement())
                    {
                        if (action.tagName() == "Action")  {
                            string actionName, library, function;
                            if (action.attribute("Name") != "") {
                                // 1. Get Parameter name
                                bytes = action.attribute("Name").toLatin1();
                                actionName = removeSpace(bytes.data());
                                // 2. Parse through the action info
                                for (QDomElement  actionInfo = action.firstChildElement(); !actionInfo.isNull(); actionInfo = actionInfo.nextSiblingElement())
                                {
                                    bytes = actionInfo.text().toLatin1();
                                    if (actionInfo.tagName() == "Library") {
                                        library = removeSpace(bytes.data());
                                    } else if (actionInfo.tagName() == "Function") {
                                        function = removeSpace(bytes.data());
                                    } else {
                                        sprintf(buff, "Error !!! ParseUDSCustomAction(): Invalid keyword \'%s\' for action name \'%s\', user role \'%s\' in file \'%s\'", actionInfo.tagName().toLatin1().data(), actionName.c_str(), userRoleStr, currentParsingXMLFile);
                                        UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                                        status = false;
                                    }
                                }
                                if (!actionName.empty() && !library.empty() && !function.empty())
                                {
                                     pGlobalTask->AddCustomAction(actionName.c_str(), library.c_str(), function.c_str());
                                } else {
                                     sprintf(buff, "Error !!! ParseUDSCustomAction(): Missing parameter(s) for actionName %s in userRole %s", actionName.c_str(), userRoleStr);
                                     UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                                     status = false;
                                }
                            } else {
                                sprintf(buff, "Error !!! ParseUDSCustomAction(): Missing action name for user role \'%s\' in file \'%s\'", userRoleStr, currentParsingXMLFile);
                                UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                                status = false;
                            }
                        } else {
                            sprintf(buff, "Error!!! ParseUDSCustomAction(): Invaid keyword \'%s\' found for user role \'%s\' in file \'%s\'", action.tagName().toLatin1().data(), userRoleStr, currentParsingXMLFile);
                            UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                            status = false;
                        }
                    }
                }
            } else {
                sprintf(buff, "Error!!! ParseUDSCustomAction(): Empty user role found in file \'%s\'", currentParsingXMLFile);
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                status = false;
            }
        } else {
            sprintf(buff, "Error!!! ParseUDSCustomAction(): Invalid keyword \'%s\' found in file \'%s\'", userRole.tagName().toLatin1().data(), currentParsingXMLFile);
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
            status = false;
        }
    }
    return status;
}




bool ParseUDSRoleAttributes(QDomElement &element, const char *userRoleStr)

{
    bool status = true;
    bool foundMatch = false;

    UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
    if (!pGlobalTask) {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Error!!! ParseUDSRoleAttributes(): Invalid pGlobalTask pointer", NULL, __FILE__, __LINE__);
        return false;
    }
    for (QDomElement userRole = element.firstChildElement(); status && !foundMatch && !userRole.isNull(); userRole= userRole.nextSiblingElement())
    {
        char buff[BUFSIZ];
        QByteArray bytes;                                                                  
        int len = 0;
        if (userRole.tagName() == "UserRole")
        {            
            if (userRole.attribute("Name") != "")
            {
                // 1. Get user role  name
                bytes = userRole.attribute("Name").toLatin1();
                if (strcmp(userRoleStr, bytes.data()) == 0)  // found match
                {
                    foundMatch = true;
                    string attribute, setupList;
                    // 2. Parse through the roleAttribute info
                    for (QDomElement  roleAttr = userRole.firstChildElement(); !roleAttr.isNull(); roleAttr = roleAttr.nextSiblingElement())
                    {
                        bytes = roleAttr.text().toLatin1();
                        if (roleAttr.tagName() == "Attributes") {
                            attribute = removeSpace(bytes.data());
                        } else if (roleAttr.tagName() == "SetupList") {
                            setupList = removeSpace(bytes.data());
                        } else {
                            sprintf(buff, "Error !!! ParseUDSRoleAttributes(): Invalid keyword \'%s\' for userRole \'%s\' in file \'%s\'", roleAttr.tagName().toLatin1().data(), userRoleStr, currentParsingXMLFile);
                            UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                            status = false;
                        }
                    }
                    // SetRoleAttribute() will clear up the pointer and update new data
                    if (!attribute.empty() && !setupList.empty()) {
                        pGlobalTask->SetRoleAttribute(attribute.c_str(), setupList.c_str());
                    } else {
                        sprintf(buff, "Error !!! ParseUDSRoleAttributes(): Missing parameter for userRole \'%s\' in file \'%s\'", userRoleStr, currentParsingXMLFile);
                        UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                        status = false;
                    }
                }
            } else {
                sprintf(buff, "Error!!! ParseUDSRoleAttributes(): Empty name found for userRole \'%s\' in file \'%s\'", userRoleStr, currentParsingXMLFile);
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
                status = false;
            }
        } else {
            sprintf(buff, "Error!!! ParseUDSRoleAttributes(): Invalid keyword \'%s\' found for userRole \'%s\' in file \'%s\'", userRole.tagName().toLatin1().data(), userRoleStr, currentParsingXMLFile);
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, buff, NULL, __FILE__, __LINE__);
            status = false;
        }
    }
    return status;
}
                    

// Use to check whether or not a specific XML file is of this
// type: matching file keyword; use this for CustomActions and SetupList file
// since there should be at most 1 file each in the system.  So as long as we
// find it, we load and stop seaching
bool ValidateXMLFileFormat(const char *fileName, QDomDocument &doc, const char *xmlFileKeyword)
{
    bool status = false;
    if (fileName && (fileName[0] != '\0')) {    
        QFile file(fileName);
        if (file.open(QFile::ReadOnly|QFile::Text) == true) {
            doc.setContent(&file);
            QDomElement root = doc.documentElement();
            if (root.tagName() == xmlFileKeyword)
                status = true;
            file.close();
        }
    }
    return status;
}



bool UTLLoadUDSSetupListFile(const char *fileName)
{
    QDomDocument doc;
    if (ValidateXMLFileFormat(fileName, doc, SetupListKeyword))
    {
        currentParsingXMLFile = fileName;
        QDomElement root = doc.documentElement();
        return (ParseUDSTaskSetupElement(root));

    }
    return false;
}

#include <dirent.h>
// Scan through the diagDir and parsing all validate XML taskDesc file and if found setupList then save it name
// This API will blindly search thougth the directory and its sub-dir to search for all
// XML file then check whether or not the XML file contain the correct file information
// then parse one by one.
// This API is used mainly for searching TaskDescription XML file.  However; if the
// XML file is not taskDesc file, then check if it is a setupList, then save the name 
// for later used.  However; the extra parameter is used to indicate whether we search for
// only TaskDesc, or only setupList, or both.  If search setupList only, search will stop when 
// found the very first file
// Args:
//   diagDir         - directory(s) to search
//   searchOption    - XML_FIND_TASKDESC, XML_FIND_SETUPLIST, XML_FIND_BOTH
//   ignoreDuplicate - 
bool UTLSearchUDSXMLFilesInPath(const char *diagDir, int searchOption, bool ignoreDuplicate)
{
    bool status = true;
    bool done = false;
    static std::string archName = Cosmos::FileUtil::getArchName();

    if (diagDir && diagDir[0] != '\0')
    {
        DIR *dir = opendir (diagDir);
        if (dir != NULL) {    
            errno = 0;
            struct dirent *dent = NULL;
            while (!done && (status == true))
            {
                dent = readdir(dir);
                if (dent == NULL)
                    break;

                if (errno == EINTR) 
                {                
                    errno = 0;
                    continue;
                }
                else if (errno != 0)
                     break;

                std::string fullPath = diagDir;
                const char *fileName = dent->d_name;	/* a short-cut name */
                if (fileName != NULL) {
                    int extensionOffset = strlen(fileName)-4;
                    if ((strcmp (fileName, ".") == 0) ||
                        (strcmp (fileName, "..") == 0)) 
                        continue;
                    else if (strncmp (fileName+extensionOffset, ".xml", 4))
                    {
                        // Stat the entry to find out more about it 
                        // (is it a file or a directory) 
                        struct stat stat_struct;
                        char source_entry[PATH_MAX+1];
                        sprintf (source_entry, "%s/%s", diagDir, fileName);
                        int result = lstat (source_entry, &stat_struct);

                        if (S_ISDIR (stat_struct.st_mode)) {	// Is a directory 
                            // recursively call this routine on its sub-directory 
                            status = UTLSearchUDSXMLFilesInPath(source_entry, searchOption, ignoreDuplicate);	
                        } else
                            continue;
                    }
                    else
                    {
                        if (strcasestr(fullPath.c_str(), archName.c_str()) == 0) {
                          // SPR 158062:  Skip directories that do not contain the current
                          // arch name (e.g. x86_64_linux_2.6.32) in the path name.  This
                          // is necessary to avoid reading the same XML file twice from a
                          // 3rd party development dir.
                          // SPR 160051 avoid memory leak
                          closedir(dir);
                          return true;
                        }
                        fullPath += "/";
                        fullPath += fileName;
                        QDomDocument doc;
                        if (searchOption == XML_FIND_TASKDESC || searchOption == XML_FIND_BOTH) 
                        {
                            if (ValidateXMLFileFormat(fullPath.c_str(), doc, TaskDescKeyword)) {
                                currentParsingXMLFile = fullPath.c_str();
                                if( getenv("LTXC_DIAG_TRACE_LOAD") != NULL )
                                    printf( "\tParsing XML File: %s\n", currentParsingXMLFile ); // dlia 5/11/2010 debug trace
                                QDomElement root = doc.documentElement();
                                status = ParseUDSTaskDescElements(root, ignoreDuplicate);
                            } else if ((searchOption == XML_FIND_BOTH) && !foundSetupListFile) {
                                if (ValidateXMLFileFormat(fullPath.c_str(), doc, SetupListKeyword)) {
                                    UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
                                    if (pGlobalTask) {
                                        pGlobalTask->SetSetupListFileName(fullPath.c_str());
                                        foundSetupListFile = true;
                                    }
                                }
                            }
                        } else {
                            if (!foundSetupListFile && ValidateXMLFileFormat(fullPath.c_str(), doc, SetupListKeyword)) {
                                UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
                                if (pGlobalTask)  
                                    pGlobalTask->SetSetupListFileName(fullPath.c_str());
                                foundSetupListFile = true;
                                done = true;
                            }
                        }
                    }
                }
            }
            closedir(dir);
        }
    } 
    return status;
}


bool UTLSearchUDSSetupListFile()
{
    if (!foundSetupListFile) {
        std::string setupDir = Cosmos::FileUtil::getArchPath();
        setupDir += "/unison/dcv/setups";

        return UTLSearchUDSXMLFilesInPath(setupDir.c_str(), XML_FIND_SETUPLIST, true);  // shared search b/w setupTask and taskDesc
    }
    return foundSetupListFile;

}

/*================================================================================================================== */
/* Please note that tasks will be read in the specified order.  Tasks read first will take over the precedence.      */
/* If there is any duplicate tasks found, error will be displayed and false status will be returned from the parser  */    
/* *function.  When task is read, it will be created.  At this time, it will first inherit all information from its  */
/* parent if exists, (if parent doesn't exist,  parent will be created as a dummy node)  then parser will fill up or */
/* override the data as needed when reading in the data.  After finish parsing all xml files, if there are any       */
/* dependent tasks that has not been completely resolved, then 2 pass of parser will be happen just to update those  */
/* incomplete tasks (this time, only missing info in the task will be filled from its dependent task)                */
/*================================================================================================================== */
bool UTLLoadUDSTasks(bool ignoreDuplicate)
{
    bool status = true;
    
    foundSetupListFile = false;

    // Start loading by scanning all files, cleanup what's there before
    UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
    if (pGlobalTask && !(pGlobalTask->NeedValidate())) 
	{
		pGlobalTask->CleanupTaskDesc();
		bool intTestFlag = UTLRuntimeSupport::TestAndCheckoutLicense("UDS");
		pGlobalTask->SetInternalTester(intTestFlag);
	}

    std::vector<std::string> paths = UTL::Plugin::GetDiagnosticTaskPaths();
    for (auto itr = paths.begin(); itr != paths.end(); ++itr) {
            status = UTLSearchUDSXMLFilesInPath((*itr).c_str(), XML_FIND_BOTH, ignoreDuplicate);  // load all task description files under diagDir directory
    }

    // Then load from target dir; 
    // NOTE: if the task is already loaded, then ignore
    if (status) 
    {  
        const char *cdEnv = getenv("CUSTOMER_DIR");
        std::string dcv_path = "/unison/dcv/tasks";
        if (cdEnv)
        {
            std::string customer_dir = cdEnv;
            customer_dir += dcv_path;
            status = UTLSearchUDSXMLFilesInPath(customer_dir.c_str(), XML_FIND_TASKDESC, ignoreDuplicate);
        }
    }

    // Check if need to reload again to satisfy some missing parent tasks
    if (!validatePhase && pGlobalTask->NeedValidate()) {
        validatePhase = true;
        UTLLoadUDSTasks(ignoreDuplicate);
    }
    validatePhase = false;
    pGlobalTask->DisableValidateTasks();
    UTLSearchUDSSetupListFile();

    return status;
}
                                       

// Search for specified fileName in the provided path
std::string FindSetupXMLFileInPath (std::string path, std::string fileName)
{
    std::string delimiters = ":";
    //
    // tokenize the path string

    // skip delimiters at beginning.
    string::size_type lastPos = path.find_first_not_of(delimiters, 0);

    // find first "non-delimiter".
    string::size_type pos = path.find_first_of(delimiters, lastPos);

    while (string::npos != pos || string::npos != lastPos)    // loop over individual directories
    {
        std::string subPath = path.substr(lastPos, pos - lastPos); // one directory from path
        std::string fullPath = subPath + "/" + fileName;           // directory + filename is the full path to check for the file
        if (access(fullPath.c_str(), R_OK) == 0)                   // check for if file is ok to read
        {
             return fullPath;         // found it
        }

        //
        // File wasn't in this directory, so we are going to recursively search its subdirectories
        struct dirent *dp;
        DIR *dir = opendir(subPath.c_str());
        if (dir)
        {
            //
            // build a path out of subdirectories
            std::string subdirPath;
            errno = 0;
            while (true)
            {
                dp = readdir(dir);
                if (dp == NULL || errno != 0) 
                    break;

                if (!strcmp(dp->d_name, ".") || !strcmp(dp->d_name, ".."))
                    continue;
                std::string subDir = subPath + "/" + dp->d_name;
                struct stat statbuf;
                stat (subDir.c_str(), &statbuf);
                if (S_ISDIR(statbuf.st_mode))
                    subdirPath += ":" + subDir;
            }
/*			if (errno != 0)
			{
				char szError[1024];
				strerror_r(errno, szError, 1024);
				fprintf(stderr, "FindSetupXMLFileInPath() : readdir_r error: errno #%d, %s\n", errno, szError);
            }
*/
            closedir (dir);
            //
            // recursively call this function on subdirPath
            if (!subdirPath.empty())
            {
                std::string subdirFile = FindSetupXMLFileInPath (subdirPath, fileName);
                if (!subdirFile.empty())
                    return subdirFile; // found it
            }
        }

        // skip delimiters.  Note the "not_of"
        lastPos = path.find_first_not_of(delimiters, pos);

        // find next "non-delimiter"
        pos = path.find_first_of(delimiters, lastPos);
    }
    return std::string(); // failed, return empty string
}

// 
// find indicate setup file (can be CustomActions.xml, RoleAttributes.xml in the standard locations.
// Return an empty string if file is not found
std::string FindSetupXMLFile(std::string fileName)
{
    std::string diagPath;

    char *ltxc_diag_path = getenv("LTXC_DIAG_PATH");
    if (ltxc_diag_path)
        diagPath += ltxc_diag_path;

    diagPath += ":";
    diagPath += Cosmos::FileUtil::getArchPath();
    diagPath += "/unison/dcv/setups";

    return FindSetupXMLFileInPath (diagPath, fileName);
}



bool UTLLoadUDSCustomActions(const char *userRoleStr)
{
    std::string fileName = "CustomActions.xml";
    std::string fileNameWithPath = FindSetupXMLFile(fileName);
    if (!fileNameWithPath.empty()) {
        QDomDocument doc;
        if (ValidateXMLFileFormat(fileNameWithPath.c_str(), doc, CustomActionKeyword))
        {
            currentParsingXMLFile = fileNameWithPath.c_str();
            QDomElement root = doc.documentElement();
            return (ParseUDSCustomActions(root, userRoleStr));
        }
    }
    return false;
}


bool UTLLoadUDSRoleAttributes(const char *userRoleStr)
{
    std::string fileName = "RoleAttributes.xml";
    std::string fileNameWithPath = FindSetupXMLFile(fileName);
    if (!fileNameWithPath.empty()) {
        QDomDocument doc;
        if (ValidateXMLFileFormat(fileNameWithPath.c_str(), doc, RoleAttributeKeyword))
        {
            currentParsingXMLFile = fileNameWithPath.c_str();
            QDomElement root = doc.documentElement();
            return (ParseUDSRoleAttributes(root, userRoleStr));
        }
    }
    return false;
}

bool UTLLoadUDSSetupXML(const char *userRole)
{
    UTLLoadUDSCustomActions(userRole);
    UTLLoadUDSRoleAttributes(userRole);
    UTL_UDSGlobalTaskList *pGlobalTask = EV_CURTP->GetUDSGlobalTaskList();
    if (pGlobalTask)   {
        if (pGlobalTask->GetSetupListFileName() != NULL) {
            std::string setupList = pGlobalTask->GetSetupListFileName();
            std::string setupListWithPath = setupList;
            if (!strchr(setupList.c_str(), '/')) // check if setupList has path
                setupListWithPath = FindSetupXMLFile(setupList);
            pGlobalTask->CleanupSetupList();
            UTLLoadUDSSetupListFile(setupListWithPath.c_str());
        }
    }
    return true;
}


