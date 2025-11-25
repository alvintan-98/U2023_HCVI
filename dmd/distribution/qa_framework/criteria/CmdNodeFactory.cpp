#include <iostream>
#include "CmdNodeFactory.h"
#include "CmdStringCollection.h"
#include "CmdIntCollection.h"
#include "CmdDoubleCollection.h"
#include "CmdLongLongCollection.h"
#include "CmdUintStringMap.h"
#include "CmdStringStringMap.h"
#include "QaCriteriaOptions.h"
#include "QafFilterOptions.h"

using namespace std;
using namespace cscCmdData;

//##ModelId=406207E202AE
CSCCmdNodeFactory * CSCCmdNodeFactory::m_instance = 0;

//##ModelId=404932F500D9
CSCCmdNodeFactory::CSCCmdNodeFactory()
{
    m_cmdResultObjs["CmdStringCollection"] = CmdStringCollection;
    m_cmdResultObjs["CmdIntCollection"] = CmdIntCollection;
    m_cmdResultObjs["CmdLongLongCollection"] = CmdLongLongCollection;
    m_cmdResultObjs["CmdDoubleCollection"] =CmdDoubleCollection;
    m_cmdResultObjs["CmdUintStringMap"] = CmdUintStringMap;
    m_cmdResultObjs["CmdStringStringMap"] = CmdStringStringMap;
    m_cmdResultObjs["QaCriteriaOptions"] = QaCriteriaOptions;
    m_cmdResultObjs["QafFilterOptions"] = QafFilterOptions;
}

//##ModelId=404932F500D1
CSCCmdNodeFactory::~CSCCmdNodeFactory()
{
    m_cmdResultObjs.clear();
}


// this is the factory class to new each result object, it automaticlly to unmarshal sub child.
//##ModelId=404932F500B1
CSCCmdResult * CSCCmdNodeFactory::getObject(const string &name) 
{
    CSCCmdResult *retObj;
    cscCmdData::eXMLObjectType objType;
    map <std::string, cscCmdData::eXMLObjectType>::iterator pos;
    if ((pos = m_cmdResultObjs.find(name)) != m_cmdResultObjs.end()){
        objType = pos->second;
        switch (objType) {
        case CmdStringCollection:
            retObj = new CSCCmdStringCollection;
            break;
        case CmdIntCollection:
            retObj = new CSCCmdIntCollection;
            break;
        case CmdLongLongCollection:
            retObj = new CSCCmdLongLongCollection;
            break;
        case CmdDoubleCollection:
            retObj = new CSCCmdDoubleCollection;
            break;
	case CmdUintStringMap:
		retObj = new CSCCmdUintStringMap;
		break;
	case CmdStringStringMap:
		retObj = new CSCCmdStringStringMap;
		break;
	case QaCriteriaOptions:
   	    retObj = new CSCQaCriteriaOptions;
	    break;
	case QafFilterOptions:
   	    retObj = new CSCQafFilterOptions;
	    break;
      default:
            return 0;
        }
	return retObj;
    }
    return 0;
}
// this is for multiple param share same class.
// Like Vih, Vil... all use ShmooLevel.
//##ModelId=407CA1A100EE
cscCmdData::eXMLObjectType CSCCmdNodeFactory::getObjTypeByName(const std::string &name)
{
    map <std::string, cscCmdData::eXMLObjectType>::iterator pos;
    if ((pos = m_cmdResultObjs.find(name)) != m_cmdResultObjs.end()){
        return ( pos->second );
    }
    return XML_UNKNOWN;
}
//##ModelId=404932F500BC
std::string CSCCmdNodeFactory::getObjName(cscCmdData::eXMLObjectType type) const
{
    switch (type) {
    case CmdStringCollection:
        return ("CmdStringCollection");
    case CmdIntCollection:
        return ("CmdIntCollection");
    case CmdLongLongCollection:
        return ("CmdLongLongCollection");
    case CmdDoubleCollection:
        return ("CmdDoubleCollection");
    case CmdUintStringMap:
        return "CmdUintStringMap";
    case CmdStringStringMap:
        return "CmdStringStringMap";
    case QaCriteriaOptions:
        return ("QaCriteriaOptions");
    case QafFilterOptions:
        return ("QafFilterOptions");
    default:
        return "";
    }
}

CSCCmdNodeFactory * CSCCmdNodeFactory::getInstance()
{
	if ( m_instance == 0 ) {
		m_instance = new CSCCmdNodeFactory;
	}
	return m_instance;
}
