#ifndef XMLSERIALIZER_INCLUDED
#define XMLSERIALIZER_INCLUDED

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
//  $Workfile:   XMLSerializer.h $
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

#if defined(WIN32)
#pragma warning(disable:4786)                //    disable STL warnings in map.h
#pragma warning(disable:4290)
#pragma warning(disable:4671)
#pragma warning(disable:4673)
#endif
#include <vector>                            //    STL vector class
#include <map>                               //    STL map class
#include <set>                               //    STL set class
#include <xercesc/dom/DOMElement.hpp>
#include <xercesc/dom/DOMDocument.hpp>
#include <xercesc/parsers/XercesDOMParser.hpp>
#include "XStrUtil.h"
#include "CException.h"
#include <sstream>

XERCES_CPP_NAMESPACE_USE

#define OBJ_NAME_TAG    "_name"
#define OBJ_ITEM_TAG    "_item"
#define OBJ_ARR_TAG     "_array"
#define OBJ_SET_TAG     "_set"
#define OBJ_VEC_TAG     "_list"
#define OBJ_MAP_TAG     "_map"
#define OBJ_MMAP_TAG    "_multimap"
#define OBJ_KEY_TAG     "_key"
#define OBJ_VAL_TAG     "_value"
#define OBJ_NUL_TAG     "_null"
#define FILE_VER_TAG    "_fileVersion"

static const int BUF_SZ = 64;
static char buf[BUF_SZ];

//##Documentation
//## XML serializer class.
class XMLSerializer
{
public:
    //##Documentation
    //## Constructor.
    XMLSerializer();

    //##Documentation
    //## Destructor.
    virtual ~XMLSerializer();

    static bool init();

    static void done();

    //##Documentation
    //## Clears the contents of the document.
    void clear();

    //##Documentation
    //## Loads XML document.
    void load(const char* fileName);

    //##Documentation
    //## Creates XML document.
    void createDocument();

    //##Documentation
    //## Saves XML document.
    void save(const char* fileName);

    //##Documentation
    //## Returns XML document or NULL if not initialized.
	inline xercesc::DOMDocument* getDocument()
    {
        return m_doc;
    }

    //##Documentation
    //## Attribute setter for std::string.
    inline static void setAttr(DOMElement* item, const char* attr, const std::string& value)
    {
        item->setAttribute(X(attr), X(value.c_str()));
    }

    //##Documentation
    //## Attribute setter for char*.
    inline static void setAttr(DOMElement* item, const char* attr, const char* value)
    {
        item->setAttribute(X(attr), X(value));
    }

    //##Documentation
    //## Attribute setter for integer.
    inline static void setAttr(DOMElement* item, const char* attr, int value)
    {
        sprintf(buf, "%d", value);
        item->setAttribute(X(attr), X(buf));
    }

    //##Documentation
    //## Attribute setter for unsigned integer.
    inline static void setAttr(DOMElement* item, const char* attr, unsigned int value)
    {
        sprintf(buf, "%u", value);
        item->setAttribute(X(attr), X(buf));
    }

    //##Documentation
    //## Attribute setter for long.
    inline static void setAttr(DOMElement* item, const char* attr, char value)
    {
        setAttr(item, attr, (int)value);
    }

    //##Documentation
    //## Attribute setter for long.
    inline static void setAttr(DOMElement* item, const char* attr, unsigned char value)
    {
        setAttr(item, attr, (unsigned long)value);
    }

    //##Documentation
    //## Attribute setter for long.
    inline static void setAttr(DOMElement* item, const char* attr, long value)
    {
        setAttr(item, attr, (int)value);
    }

    //##Documentation
    //## Attribute setter for unsigned long.
    inline static void setAttr(DOMElement* item, const char* attr, unsigned long value)
    {
        setAttr(item, attr, (unsigned int)value);
    }

    //##Documentation
    //## Attribute setter for long long.
    inline static void setAttr(DOMElement* item, const char* attr, long long value)
    {
        setAttr(item, attr, (unsigned long long)value);
    }

    //##Documentation
    //## Attribute setter for unsigned long long.
    inline static void setAttr(DOMElement* item, const char* attr, unsigned long long value)
    {
        sprintf(buf, "%u %u", (unsigned int)(value >> 32), (unsigned int)(value & 0xFFFFFFFF));
        item->setAttribute(X(attr), X(buf));
    }

    //##Documentation
    //## Attribute setter for double.
    inline static void setAttr(DOMElement* item, const char* attr, double value)
    {
        sprintf(buf, "%g", value);
        item->setAttribute(X(attr), X(buf));
    }

    //##Documentation
    //## Attribute setter for float.
    inline static void setAttr(DOMElement* item, const char* attr, float value)
    {
        setAttr(item, attr, (double)value);
    }

    //##Documentation
    //## Attribute setter for boolean.
    inline static void setAttr(DOMElement* item, const char* attr, bool value)
    {
        setAttr(item, attr, (int)value);
    }

    //##Documentation
    //## Attribute getter for std::string
    static const char* getAttr(DOMElement* item, const char* attr, std::string& value);

    //##Documentation
    //## Attribute getter for integer
    static bool getAttr(DOMElement* item, const char* attr, int& value);

    //##Documentation
    //## Attribute getter for unsigned int
    static bool getAttr(DOMElement* item, const char* attr, unsigned int& value);

    //##Documentation
    //## Attribute getter for char
    static bool getAttr(DOMElement* item, const char* attr, char& value);

    //##Documentation
    //## Attribute getter for unsigned char
    static bool getAttr(DOMElement* item, const char* attr, unsigned char& value);

    //##Documentation
    //## Attribute getter for long
    static bool getAttr(DOMElement* item, const char* attr, long& value);

    //##Documentation
    //## Attribute getter for unsigned long
    static bool getAttr(DOMElement* item, const char* attr, unsigned long& value);

    //##Documentation
    //## Attribute getter for long long
    static bool getAttr(DOMElement* item, const char* attr, long long& value);


    //##Documentation
    //## Attribute getter for double
    static bool getAttr(DOMElement* item, const char* attr, double& value);

    //##Documentation
    //## Attribute getter for float
    static bool getAttr(DOMElement* item, const char* attr, float& value);

    //##Documentation
    //## Attribute getter for float
    static bool getAttr(DOMElement* item, const char* attr, bool& value);

    //##Documentation
    //## Returns XML child node using tag name and name of the object.
    static DOMElement* getChild(DOMElement* parent, const char* tagName, const char* name);

protected:
    //##Documentation
    //## Attribute getter for integer.
    static int getAttrInt(DOMElement* item, const char* attr);

    //##Documentation
    //## Attribute getter for unsigned integer.
    static unsigned int getAttrUInt(DOMElement* item, const char* attr);


    //##Documentation
    //## Attribute getter for float.
    static float getAttrFloat(DOMElement* item, const char* attr);

    //##Documentation
    //## XML parser.
    XercesDOMParser* m_parser;

    //##Documentation
    //## XML document.
	xercesc::DOMDocument* m_doc;
};

///////////////////////////////////
//    STL vector stream I/O operations
//

//    vector IO class
template<class _Ty, class _TyCast = _Ty>
class arrayXmlIO {

public:
    //    write / read array of values
	static void writeValue(xercesc::DOMDocument* doc, DOMElement* parent, const char* name, 
        _Ty* arr, int size)
    {
       	DOMElement* item = doc->createElement(X(OBJ_ARR_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        XMLSerializer::setAttr(item, "size", size);
        for (int i = 0; i < size; ++i)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            XMLSerializer::setAttr(subitem, OBJ_VAL_TAG, (_TyCast)arr[i]);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readValue(DOMElement* parent, const char* name, _Ty*& arr)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_ARR_TAG, name);
        if (item)
        {
            int size;
            XMLSerializer::getAttr(item, "size", size);
            arr = new _Ty[size];
            DOMNode* child;
            char* tmp;
            _TyCast value;
            int i = 0;
            for (child = item->getFirstChild(); child != 0 && i < size; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_VAL_TAG, value))
                        {
                            arr[i] = (_Ty)value;
                            ++i;
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

    //    write / read array of objects
	static void writeRef(xercesc::DOMDocument* doc, DOMElement* parent, const char* name, 
        _Ty** arr, int size, void* pParam)
    {
       	DOMElement* item = doc->createElement(X(OBJ_ARR_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        XMLSerializer::setAttr(item, "size", size);
        for (int i = 0; i < size; ++i)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            if (arr[i])
            {
                arr[i]->marshal(doc, subitem, pParam);
            }
            else
            {
                XMLSerializer::setAttr(subitem, OBJ_NUL_TAG, true);                
            }
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readRef(DOMElement* parent, const char* name, _Ty**& arr, float fileVer, void* pParam)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_ARR_TAG, name);
        if (item)
        {
            int size;
            XMLSerializer::getAttr(item, "size", size);
            arr = new _Ty*[size];
            DOMNode* child;
            char* tmp;
            _Ty* value;
            bool bNull;
            int i = 0;
            for (child = item->getFirstChild(); child != 0 && i < size; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_NUL_TAG, bNull) && bNull)
                        {
                            value = NULL;
                        }
                        else
                        {
                            value = new _Ty();
                            value->unmarshal((DOMElement*)child, fileVer, pParam);
                        }
                        arr[i] = value;
                        ++i;
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

};

///////////////////////////////////
//    STL set stream I/O operations
//

//    set IO class
template<class _Ty, class _TyCast = _Ty >
class setXmlIO {
//  this declarations are needed to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper
    typedef typename std::set<_Ty>::iterator SET_VAL_ITER;
    typedef typename std::set<_Ty*>::iterator SET_REF_ITER;

public:
    //    write / read set of values
	static void writeValue(xercesc::DOMDocument* doc, DOMElement* parent, const char* name, std::set<_Ty>& theSet)
   {
       	DOMElement* item = doc->createElement(X(OBJ_SET_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        SET_VAL_ITER    iter;
        for (iter = theSet.begin(); iter != theSet.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            XMLSerializer::setAttr(subitem, OBJ_VAL_TAG, (_TyCast)*iter);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readValue(DOMElement* parent, const char* name, std::set<_Ty>& theSet)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_SET_TAG, name);
        if (item)
        {
            DOMNode* child;
            char* tmp;
            _TyCast value;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_VAL_TAG, value))
                        {
                            theSet.insert((_Ty)value);
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }
};

///////////////////////////////////
//    STL vector stream I/O operations
//

//    vector IO class
template<class _Ty, class _TyCast = _Ty >
class vectorXmlIO {
public:
//  this declarations are needed to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper
    typedef typename std::vector<_Ty>::iterator VEC_VAL_ITER;
    typedef typename std::vector<_Ty*>::iterator VEC_REF_ITER;

public:
  
    static void getStrFromVec(std::vector<_Ty>& vec, std::string& value)
    {
        //just insert a separating character " " between the items
        std::ostringstream os;
        VEC_VAL_ITER iter;
        for (iter = vec.begin(); iter != vec.end(); ++iter)
        {
            if (iter == vec.begin())
            {
                os << (_TyCast)*iter;
            }
            else
            {
                os << " " << (_TyCast)*iter;       
            }
        }
        value = os.str();
    }
    
    static void getVecFromStr(const std::string& strVec, unsigned long numEntry,
        std::vector<_Ty>& vec)
    {
        vec.clear();
        _Ty element;
        std::istringstream is(strVec);
        for (unsigned long i = 0; i < numEntry; i++)
        {
            is >> element;
            vec.push_back(element);
        }
    }
    
    static void writeSimpleValue(xercesc::DOMDocument* doc, DOMElement* parent, 
        const char* name, std::vector<_Ty>& vec)
    {        
        DOMElement* item = doc->createElement(X(OBJ_VEC_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        XMLSerializer::setAttr(item, "size", vec.size());
        std::string vecValue;
        getStrFromVec(vec, vecValue);
        XMLSerializer::setAttr(item, "Content", vecValue);
        parent->appendChild(item);
    }
    
    static void readSimpleValue(DOMElement* parent, const char* name, std::vector<_Ty>& vec)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_VEC_TAG, name);
        if (item)
        {
            int size;
            std::string content;
            XMLSerializer::getAttr(item, "size", size);
            vec.reserve(size);
            XMLSerializer::getAttr(item, "Content", content);
            getVecFromStr(content, size, vec);
        }
    }
    
    //    write / read vector of values
	static void writeValue(xercesc::DOMDocument* doc, DOMElement* parent, const char* name, 
        std::vector<_Ty>& vec)
    {
       	DOMElement* item = doc->createElement(X(OBJ_VEC_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        XMLSerializer::setAttr(item, "size", vec.size());
        VEC_VAL_ITER    iter;
        for (iter = vec.begin(); iter != vec.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            XMLSerializer::setAttr(subitem, OBJ_VAL_TAG, (_TyCast)*iter);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readValue(DOMElement* parent, const char* name, std::vector<_Ty>& vec)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_VEC_TAG, name);
        if (item)
        {
            int size;
            XMLSerializer::getAttr(item, "size", size);
            vec.reserve(size);
            DOMNode* child;
            char* tmp;
            _TyCast value;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_VAL_TAG, value))
                        {
                            vec.push_back((_Ty)value);
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

    //    write/read vector of object pointers
    static void writeRef(xercesc::DOMDocument* doc, DOMElement* parent, const char* name, 
        std::vector<_Ty*>& vec, void* pParam)
    {
       	DOMElement* item = doc->createElement(X(OBJ_VEC_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        XMLSerializer::setAttr(item, "size", vec.size());
        VEC_REF_ITER    iter;
        for (iter = vec.begin(); iter != vec.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            ((_TyCast*)(*iter))->marshal(doc, subitem, pParam);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    //    write/read vector of object pointers that may be NULL pointers
    static void writeRefOrNull(xercesc::DOMDocument* doc, DOMElement* parent, const char* name, 
        std::vector<_Ty*>& vec, void* pParam)
    {
       	DOMElement* item = doc->createElement(X(OBJ_VEC_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        XMLSerializer::setAttr(item, "size", vec.size());
        VEC_REF_ITER    iter;
        for (iter = vec.begin(); iter != vec.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            if(((_TyCast*)(*iter)) == 0){
              XMLSerializer::setAttr(subitem, OBJ_VAL_TAG, 0);
            }else{
              ((_TyCast*)(*iter))->marshal(doc, subitem, pParam);
            }
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readRef(DOMElement* parent, const char* name, 
        std::vector<_Ty*>& vec, float fileVer, void* pParam)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_VEC_TAG, name);
        if (item)
        {
            int size;
            XMLSerializer::getAttr(item, "size", size);
            vec.reserve(size);
            DOMNode* child;
            char* tmp;
            _TyCast* value;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        value = new _TyCast();
                        value->unmarshal((DOMElement*)child, fileVer, pParam);
                        vec.push_back((_Ty*)value);
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

    //Read in a vector of object pointers, which could be NULL pointers
    static void readRefOrNull(DOMElement* parent, const char* name, 
        std::vector<_Ty*>& vec, float fileVer, void* pParam)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_VEC_TAG, name);
        if (item)
        {
            int size;
            XMLSerializer::getAttr(item, "size", size);
            vec.reserve(size);
            DOMNode* child;
            char* tmp;
            _TyCast* value;
            unsigned long nullPointer;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_VAL_TAG, nullPointer)){
                          //If a value is read then, add this value to the list
                          vec.push_back((_Ty*)nullPointer);
                        }else{
                          //If there is not a value, but there is ht
                          value = new _TyCast();
                          value->unmarshal((DOMElement*)child, fileVer, pParam);
                          vec.push_back((_Ty*)value);
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

};

///////////////////////////////////
//    STL map stream I/O operations
//

//    map IO class
template<class _Key, class _Value, class _Pr = std::less<_Key>, class _ValCast = _Value >
class mapXmlIO {
//  this declarations are needed to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper
    typedef typename std::map<_Key, _Value, _Pr>::iterator MAP_VAL_ITER;
    typedef typename std::map<_Key, _Value*, _Pr>::iterator MAP_REF_ITER;

public:

    //    write / read map of value to value
	static void writeValueToValue(xercesc::DOMDocument* doc, DOMElement* parent, 
        const char* name, std::map<_Key, _Value, _Pr>& theMap)
    {
       	DOMElement* item = doc->createElement(X(OBJ_MAP_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        MAP_VAL_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            XMLSerializer::setAttr(subitem, OBJ_KEY_TAG, iter->first);
            XMLSerializer::setAttr(subitem, OBJ_VAL_TAG, (_ValCast)iter->second);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readValueToValue(DOMElement* parent, const char* name, 
        std::map<_Key, _Value, _Pr>& theMap)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_MAP_TAG, name);
        if (item)
        {
            DOMNode* child;
            char* tmp;
            _Key key;
            _Value    value;
            _ValCast tpValue;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_KEY_TAG, key) &&
                            XMLSerializer::getAttr((DOMElement*)child, OBJ_VAL_TAG, tpValue))
                        {
                            value = (_Value)tpValue;
                            theMap[key] = value;
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

    //    write / read map of value to object pointer
	static void writeValueToRef(xercesc::DOMDocument* doc, DOMElement* parent, 
        const char* name, std::map<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
       	DOMElement* item = doc->createElement(X(OBJ_MAP_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        MAP_REF_ITER iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            XMLSerializer::setAttr(subitem, OBJ_KEY_TAG, iter->first);
            iter->second->marshal(doc, subitem, pParam);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readValueToRef(DOMElement* parent, const char* name, 
        std::map<_Key, _Value*, _Pr>& theMap, float fileVer, void* pParam)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_MAP_TAG, name);
        if (item)
        {
            DOMNode* child;
            char* tmp;
            _Key key;
            _Value* value;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_KEY_TAG, key))
                        {
                            value = new _Value();
                            value->unmarshal((DOMElement*)child, fileVer, pParam);
                            theMap[key] = value;
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

    //    write / read map of object to value
	static void writeObjToValue(xercesc::DOMDocument* doc, DOMElement* parent, 
        const char* name, std::map<_Key, _Value, _Pr>& theMap, void* pParam)
    {
       	DOMElement* item = doc->createElement(X(OBJ_MAP_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        MAP_VAL_ITER    iter;
        _Key key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            XMLSerializer::setAttr(subitem, OBJ_VAL_TAG, (_ValCast)iter->second);
            key = iter->first;
            key.marshal(doc, subitem, pParam);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readObjToValue(DOMElement* parent, const char* name, 
        std::map<_Key, _Value, _Pr>& theMap, float fileVer, void* pParam)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_MAP_TAG, name);
        if (item)
        {
            DOMNode* child;
            char* tmp;
            _Key key;
            _Value    value;
            _ValCast tpValue;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_VAL_TAG, tpValue))
                        {
                            key.unmarshal((DOMElement*)child, fileVer, pParam);
                            value = (_Value)tpValue;
                            theMap[key] = value;
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

    //    write / read map of object to object pointer
	static void writeObjToRef(xercesc::DOMDocument* doc, DOMElement* parent, 
        const char* name, std::map<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
       	DOMElement* item = doc->createElement(X(OBJ_MAP_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        MAP_REF_ITER    iter;
        _Key key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            DOMElement* keyItem = doc->createElement(X(OBJ_KEY_TAG));
            DOMElement* valItem = doc->createElement(X(OBJ_VAL_TAG));
            key = iter->first;
            key.marshal(doc, keyItem, pKeyParam);
            iter->second->marshal(doc, valItem, pValParam);
            subitem->appendChild(keyItem);
            subitem->appendChild(valItem);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readObjToRef(DOMElement* parent, const char* name, 
        std::map<_Key, _Value*, _Pr>& theMap, float fileVer, void* pKeyParam, void* pValParam)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_MAP_TAG, name);
        if (item)
        {
            DOMNode* child;
            char* tmp;
            _Key key;
            _Value* value;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        DOMNode* keyItem = XMLSerializer::getChild((DOMElement*)child, OBJ_KEY_TAG, 0);
                        DOMNode* valItem = XMLSerializer::getChild((DOMElement*)child, OBJ_VAL_TAG, 0);
                        if (keyItem && valItem)
                        {
                            key.unmarshal((DOMElement*)keyItem, fileVer, pKeyParam);
                            value = new _Value();
                            value->unmarshal((DOMElement*)valItem, fileVer, pValParam);
                            theMap[key] = value;
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }
};



///////////////////////////////////
//    STL multimap stream I/O operations
//

//    multimap IO class
template<class _Key, class _Value, class _Pr = std::less<_Key>, class _ValCast = _Value >
class multiMapXmlIO {
//  this declarations are needed to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper
    typedef typename std::multimap<_Key, _Value, _Pr>::iterator MULTIMAP_VAL_ITER;
    typedef typename std::multimap<_Key, _Value*, _Pr>::iterator MULTIMAP_REF_ITER;

public:
    //    write / read map of value to value
	static void writeValueToValue(xercesc::DOMDocument* doc, DOMElement* parent, 
        const char* name, std::multimap<_Key, _Value, _Pr>& theMap)
    {
       	DOMElement* item = doc->createElement(X(OBJ_MMAP_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        MULTIMAP_VAL_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            XMLSerializer::setAttr(subitem, OBJ_KEY_TAG, iter->first);
            XMLSerializer::setAttr(subitem, OBJ_VAL_TAG, (_ValCast)iter->second);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readValueToValue(DOMElement* parent, const char* name, 
        std::multimap<_Key, _Value, _Pr>& theMap)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_MMAP_TAG, name);
        if (item)
        {
            DOMNode* child;
            char* tmp;
            _Key key;
            _Value    value;
            _ValCast tpValue;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_KEY_TAG, key) &&
                            XMLSerializer::getAttr((DOMElement*)child, OBJ_VAL_TAG, tpValue))
                        {
                            value = (_Value)tpValue;
                            theMap.insert(std::make_pair(key, value) );
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

    //    write / read map of value to object pointer
	static void writeValueToRef(xercesc::DOMDocument* doc, DOMElement* parent, 
        const char* name, std::multimap<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
       	DOMElement* item = doc->createElement(X(OBJ_MMAP_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        MULTIMAP_REF_ITER iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            XMLSerializer::setAttr(subitem, OBJ_KEY_TAG, iter->first);
            iter->second->marshal(doc, subitem, pParam);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readValueToRef(DOMElement* parent, const char* name, 
        std::multimap<_Key, _Value*, _Pr>& theMap, float fileVer, void* pParam)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_MMAP_TAG, name);
        if (item)
        {
            DOMNode* child;
            char* tmp;
            _Key key;
            _Value* value;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_KEY_TAG, key))
                        {
                            value = new _Value();
                            value->unmarshal((DOMElement*)child, fileVer, pParam);
                            theMap.insert(std::make_pair(key, value) );
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

    //    write / read map of object to value
	static void writeObjToValue(xercesc::DOMDocument* doc, DOMElement* parent, 
        const char* name, std::multimap<_Key, _Value, _Pr>& theMap, void* pParam)
    {
       	DOMElement* item = doc->createElement(X(OBJ_MMAP_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        MULTIMAP_VAL_ITER    iter;
        _Key key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            XMLSerializer::setAttr(subitem, OBJ_VAL_TAG, (_ValCast)iter->second);
            key = iter->first;
            key.marshal(doc, subitem, pParam);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readObjToValue(DOMElement* parent, const char* name, 
        std::multimap<_Key, _Value, _Pr>& theMap, float fileVer, void* pParam)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_MMAP_TAG, name);
        if (item)
        {
            DOMNode* child;
            char* tmp;
            _Key key;
            _Value    value;
            _ValCast tpValue;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        if (XMLSerializer::getAttr((DOMElement*)child, OBJ_VAL_TAG, tpValue))
                        {
                            key.unmarshal((DOMElement*)child, fileVer, pParam);
                            value = (_Value)tpValue;
                            theMap.insert(std::make_pair(key, value) );
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }

    //    write / read map of object to object pointer
	static void writeObjToRef(xercesc::DOMDocument* doc, DOMElement* parent, 
        const char* name, std::multimap<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
       	DOMElement* item = doc->createElement(X(OBJ_MMAP_TAG));
        XMLSerializer::setAttr(item, OBJ_NAME_TAG, name);
        MULTIMAP_VAL_ITER    iter;
        //_Key key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            DOMElement* subitem = doc->createElement(X(OBJ_ITEM_TAG));
            DOMElement* keyItem = doc->createElement(X(OBJ_KEY_TAG));
            DOMElement* valItem = doc->createElement(X(OBJ_VAL_TAG));
            iter->first.marshal(doc, keyItem, pKeyParam);
            iter->second->marshal(doc, valItem, pKeyParam);
            subitem->appendChild(keyItem);
            subitem->appendChild(valItem);
            item->appendChild(subitem);
        }
        parent->appendChild(item);
    }

    static void readObjToRef(DOMElement* parent, const char* name, 
        std::multimap<_Key, _Value*, _Pr>& theMap, float fileVer, void* pKeyParam, void* pValParam)
    {
        DOMElement* item = XMLSerializer::getChild(parent, OBJ_MMAP_TAG, name);
        if (item)
        {
            DOMNode* child;
            char* tmp;
            _Key key;
            _Value* value;
            for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
            {
                if (child->getNodeType() == DOMNode::ELEMENT_NODE)
                {
                    tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                    if (strcmp(tmp, OBJ_ITEM_TAG) == 0)
                    {
                        XMLString::release(&tmp);
                        DOMNode* keyItem = XMLSerializer::getChild((DOMElement*)child, OBJ_KEY_TAG, 0);
                        DOMNode* valItem = XMLSerializer::getChild((DOMElement*)child, OBJ_VAL_TAG, 0);
                        if (keyItem && valItem)
                        {
                            key.unmarshal((DOMElement*)keyItem, fileVer, pKeyParam);
                            value = new _Value();
                            value->unmarshal((DOMElement*)valItem, fileVer, pKeyParam);
                            theMap.insert(std::make_pair(key, value) );
                        }
                    }
                    else
                    {
                        XMLString::release(&tmp);
                    }
                }
            }
        }
    }
};


/*
//    multiMap IO class
template<class _Key, class _Value, class _Pr = std::less<_Key>, class _ValCast = _Value >
class multiMapIO {
//  this declarations are needed to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper   
   typedef typename std::multimap<_Key, _Value, _Pr>::iterator MULTIMAP_VAL_ITER;
   
    typedef typename std::multimap<_Key, _Value*, _Pr>::iterator MULTIMAP_REF_ITER;

public:
    //    write / read map of value to value   
   static void writeValueToValue(std::iostream& stream, std::multimap<_Key, _Value, _Pr>& theMap)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_VAL_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            writeStream(stream, (*iter).first);
            writeStream(stream, (*iter).second);
        }
    }
   
    static void readValueToValue(std::iostream& stream, std::multimap<_Key, _Value, _Pr>& theMap)
    {
        int        iSize;
        _Key    key;
        _Value    value;
        _ValCast tpValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, key);
            readStream(stream, tpValue);
            value = (_Value)tpValue;
            theMap.insert(std::make_pair(key, value) );

        }
    }

    //    write / read map of value to object pointer
   static void writeValueToRef(std::iostream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_REF_ITER    iter;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            writeStream(stream, (*iter).first);
            (*iter).second->serialize(stream, true, pParam);
        }
    }

   static void readValueToRef(std::iostream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pParam)
    {
        int        iSize;
        _Key    key;
        _Value*    pValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, key);
            pValue = new _Value();
            pValue->serialize(stream, false, pParam);
            theMap[key] = pValue;
        }
    }

    //    write / read multi map of object to value   
   static void writeObjToValue(std::iostream& stream, std::multimap<_Key, _Value, _Pr>& theMap, void* pParam)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_VAL_ITER    iter;
        _Key    key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            key = (*iter).first;
            key.serialize(stream, true, pParam);
            writeStream(stream, (*iter).second);
        }
    }
   
    static void readObjToValue(std::iostream& stream, std::multimap<_Key, _Value, _Pr>& theMap, void* pParam)
    {
        int        iSize;
        _Key    key;
        _Value    value;
        _ValCast tpValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            key.serialize(stream, false, pParam);
            readStream(stream, tpValue);
            value = (_Value)tpValue;
            theMap[key] = value;
        }
    }

    //    write / read multi map of object to object pointer
   static void writeObjToRef(std::iostream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
        writeStream(stream, (int)theMap.size());
        MULTIMAP_REF_ITER    iter;
        _Key    key;
        for (iter = theMap.begin(); iter != theMap.end(); ++iter)
        {
            key = (*iter).first;
            key.serialize(stream, true, pKeyParam);
            (*iter).second->serialize(stream, true, pValParam);
        }
    }
   
    static void readObjToRef(std::iostream& stream, std::multimap<_Key, _Value*, _Pr>& theMap, void* pKeyParam, void* pValParam)
    {
        int        iSize;
        _Key    key;
        _Value*    pValue;

        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            key.serialize(stream, false, pKeyParam);
            pValue = new _Value();
            pValue->serialize(stream, false, pValParam);
            theMap[key] = pValue;
        }
    }
};


*/
#endif    /*    XMLSERIALIZER_INCLUDED    */


