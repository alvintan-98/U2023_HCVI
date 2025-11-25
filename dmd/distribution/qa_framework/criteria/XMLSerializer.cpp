//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   XMLSerializer.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    XML serializer class to serialize objects into XML file.
//
//--------------------------------------------------------------

#include "XMLSerializer.h"
#include "CSCGenericException.h"
#include <xercesc/framework/LocalFileFormatTarget.hpp>
#include <fstream>

XERCES_CPP_NAMESPACE_USE
using namespace std;

bool g_bInitialized = false;

XMLSerializer::XMLSerializer()
{
    m_parser = 0;
    m_doc = 0;
}

XMLSerializer::~XMLSerializer()
{
    clear();
}

void XMLSerializer::clear()
{
    if (m_parser)
    {
        delete m_parser;
        m_parser = 0;
        m_doc = 0;
    }
    else
    {
        if (m_doc)
        {
            delete m_doc;
            m_doc = 0;
        }
    }
}

bool XMLSerializer::init()
{
    if (!g_bInitialized)
    {
	    try
        {
		    XMLPlatformUtils::Initialize();
            g_bInitialized = true;
        }
	    catch(const XMLException&)
	    {
            return false;
	    }
    }
    return true;
}

void XMLSerializer::done()
{
    if (g_bInitialized)
    {
	    XMLPlatformUtils::Terminate();
        g_bInitialized = false;
    }
}

void XMLSerializer::load(const char* fileName)
{
    clear();

    m_parser = new XercesDOMParser();
    m_parser->setIncludeIgnorableWhitespace(false);
    m_parser->setDoNamespaces(true);
    try
    {
        m_parser->parse(fileName);
    }
    catch (const XMLException& e)
    {
	    CSCErrorXMLException ex("CSCResourceManager::loadDB()-parse error.");
	    ex.setFormattedMessage(ex.getFormat(), e.getMessage());
        clear();
	    THROW_FORMAT(ex);
    }
    catch (const DOMException& e)
    {
        clear();
	    CSCErrorXMLException ex("CSCCmdResult::parseXMLFile()-DOM error.");
        const unsigned int maxChars = 2047;
        XMLCh errText[maxChars + 1];
        if (DOMImplementation::loadDOMExceptionMsg(e.code, errText, maxChars))
        {
	        ex.setFormattedMessage(ex.getFormat(), "");
        }
        clear();
	    THROW_FORMAT(ex);
    }
    catch (...)
    {
	    CSCErrorXMLException e("CSCCmdResult::parseXMLFile()-other exceptions");
	    e.setFormattedMessage(e.getFormat(), "Unknown exception");
        clear();
	    THROW_FORMAT(e);
    }
    m_doc = m_parser->getDocument();
	if (m_doc == 0)
    {
		CSCErrorXMLException e("CSCCmdResult::parseXMLFile()-fatal exception.");
        clear();
		THROW_FORMAT(e);
	}
}

void XMLSerializer::createDocument()
{
    clear();
    DOMImplementation *impl = DOMImplementation::getImplementation();
    m_doc = impl->createDocument(0, X("Data"), 0);
}

void XMLSerializer::save(const char* fileName)
{
    DOMImplementation *impl = DOMImplementation::getImplementation();
    DOMWriter* writer = ((DOMImplementationLS*)impl)->createDOMWriter();
    //CR #47176 LocalFileFormatTarget will core dump if the file cannot be opened
    ofstream tstFile(fileName);
    if (!tstFile.is_open())
    {
        CSCErrorFileNotAccessible e("File write error");
        e.setFormattedMessage(e.getFormat(), fileName, "Write");
        THROW_FORMAT(e);
    }
    tstFile.close();
    XMLFormatTarget* file = new LocalFileFormatTarget(fileName);
    writer->setFeature(X("format-pretty-print"), true);
    writer->writeNode(file, *m_doc);
    writer->release();
    delete file;
}

const char* XMLSerializer::getAttr(DOMElement* item, const char* attr, std::string& value)
{
    if (item->hasAttribute(X(attr)))
    {
        char* tmp = XMLString::transcode(item->getAttribute(X(attr)));
        value = tmp;
        XMLString::release(&tmp);
        return value.c_str();
    }
    return 0;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, int& value)
{
    if (item->hasAttribute(X(attr)))
    {
        value = getAttrInt(item, attr);
        return true;
    }
    return false;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, unsigned int& value)
{
    if (item->hasAttribute(X(attr)))
    {
        value = getAttrUInt(item, attr);
        return true;
    }
    return false;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, char& value)
{
    if (item->hasAttribute(X(attr)))
    {
        value = (char)getAttrInt(item, attr);
        return true;
    }
    return false;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, unsigned char& value)
{
    if (item->hasAttribute(X(attr)))
    {
      value = (unsigned char)getAttrUInt(item, attr);
      return true;
    }
    return false;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, long& value)
{
    if (item->hasAttribute(X(attr)))
    {
        value = (long)getAttrInt(item, attr);
        return true;
    }
    return false;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, unsigned long& value)
{
    if (item->hasAttribute(X(attr)))
    {
        value = (unsigned long)getAttrUInt(item, attr);
        return true;
    }
    return false;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, long long& value)
{
    if (item->hasAttribute(X(attr)))
    {
        value = (long long)getAttrLLong(item, attr);
        return true;
    }
    return false;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, unsigned long long& value)
{
    if (item->hasAttribute(X(attr)))
    {
        value = (unsigned long long)getAttrLLong(item, attr);
        return true;
    }
    return false;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, double& value)
{
    if (item->hasAttribute(X(attr)))
    {
        value = (double)getAttrFloat(item, attr);
        return true;
    }
    return false;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, float& value)
{
    if (item->hasAttribute(X(attr)))
    {
        value = getAttrFloat(item, attr);
        return true;
    }
    return false;
}

bool XMLSerializer::getAttr(DOMElement* item, const char* attr, bool& value)
{
    if (item->hasAttribute(X(attr)))
    {
		value = getAttrInt(item, attr) == 1 ? true : false;
        return true;
    }
    return false;
}

DOMElement* XMLSerializer::getChild(DOMElement* parent, const char* tag, const char* name)
{
    DOMNode* child;
    std::string value;
    char* tmp;
    const char* childName;
    DOMElement* result = 0;
    for (child = parent->getFirstChild(); child != 0 && result == 0; child = child->getNextSibling())
    {
        if (child->getNodeType() == DOMNode::ELEMENT_NODE)
        {
            tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
            if (strcmp(tmp, tag) == 0)
            {
                if (name)
                {
                     childName = getAttr((DOMElement*)child, OBJ_NAME_TAG, value);
                    if (childName && strcmp(childName, name) == 0)
                    {
                        result = (DOMElement*)child; 
                    }
                }
                else
                {
                    result = (DOMElement*)child; 
                }
            }
            XMLString::release(&tmp);
        }
    }
    return result;
}

int XMLSerializer::getAttrInt(DOMElement* item, const char* attr)
{
    int result;
    char* tmp = XMLString::transcode(item->getAttribute(X(attr)));
    sscanf(tmp, "%d", &result);
    XMLString::release(&tmp);
    return result;
}

unsigned int XMLSerializer::getAttrUInt(DOMElement* item, const char* attr)
{
    unsigned int result;
    char* tmp = XMLString::transcode(item->getAttribute(X(attr)));
    sscanf(tmp, "%u", &result);
    XMLString::release(&tmp);
    return result;
}

unsigned long long XMLSerializer::getAttrLLong(DOMElement* item, const char* attr)
{
    unsigned long long result;
    unsigned int hi, lo;
    char* tmp = XMLString::transcode(item->getAttribute(X(attr)));
    sscanf(tmp, "%u %u", &hi, &lo);
    XMLString::release(&tmp);
    result = hi;
    result <<= 32;
    result |= lo;
    return result;
}


float XMLSerializer::getAttrFloat(DOMElement* item, const char* attr)

{
    float result;
    char* tmp = XMLString::transcode(item->getAttribute(X(attr)));
    sscanf(tmp, "%g", &result);
    XMLString::release(&tmp);
    return result;
}

#if 0
template <class _Ty, class _TyCast = _Ty >
std::string vectorXmlIO<_Ty>::getStrFromVec(std::vector<_Ty>& vec){
  //just insert a separating character " " between the items
  VEC_VAL_ITER iter;
  std::string StrVec;
  std::ostringstream os(StrVec);
  for (iter = vec.begin(); iter != vec.end(); ++iter){
    if( iter == vec.begin()){
      os << (_TyCast)*iter;
    }else{
      os << " " << (_TyCast)*iter;       
    }
  } 
  return StrVec;
}

template<class _Ty, class _TyCast = _Ty >
void vectorXmlIO<_Ty>::getVecFromStr(const std::string& StrVec,
                                     unsigned long numEntry,
                                     std::vector<_Ty>& vec){
  
  unsigned long i;
  vec.clear();
  _Ty element;
  std::istringstream is(StrVec);
  for(i = 0; i < numEntry; i++){
    is >> element;
    vec.push_back(element);
  }
}

template<class _Ty, class _TyCast = _Ty >
void vectorXmlIO<_Ty>::writeSimpleValue(xercesc::DOMDocument* doc, 
                                        DOMElement* parent, 
                                        const char* name, 
                                        std::vector<_Ty>& vec){
  
  DOMElement* item = doc->createElement(X(OBJ_VEC_TAG));
  XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
  XMLSerializer::setAttr(item, "size", vec.size());
  XMLSerializer::setAttr(item, "Content", getStrFromVec(vec));
  parent->appendChild(item);
}


template<class _Ty, class _TyCast = _Ty >
void vectorXmlIO<_Ty>::readSimpleValue(DOMElement* parent, 
                                       const char* name, 
                                       std::vector<_Ty>& vec){
  DOMElement* item = XMLSerializer::getChild(parent, OBJ_VEC_TAG, name);
  if (item){
    int size;
    std::string content;
    XMLSerializer::getAttr(item, "size", size);
    vec.reserve(size);
    XMLSerializer::getAttr(item, "Content", content);
    getVecFromStr(content, size, vec);
  }
}

#endif
