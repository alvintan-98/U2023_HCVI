
#ifndef __CAL_XML__FILE__READER_H__
#define __CAL_XML__FILE__READER_H__


#include <map>

#include <xercesc/parsers/XercesDOMParser.hpp>

#include "DOMTreeErrorReporter.h"
#include <xercesc/util/XercesDefs.hpp>


namespace CSC {
    namespace DMD {
	namespace CalManager {


	    typedef std::map<std::string, std::string> AttributeType;

	    class CSCXmlFileReader {
	    public:
		CSCXmlFileReader ( );
		~CSCXmlFileReader ( );

		//protected:
		DOMDocument * parseXmlFile ( const std::string& fileName, 
					     CSC::DMD::CalManager::DOMTreeErrorReporter* errReporter );

		void getElementTagName ( DOMElement*     domElement, 
					 std::string&    tagName );


	//	void getElementTagName ( DOMElement*     domElement, 
	//				 std::string&    tagName );

		void getTextNodeValue ( DOMText*     textNode, 
					std::string& textValue );

		void getAttributes ( DOMNode*       node, 
				     AttributeType& attributes );


		bool getOneNodesAttributesIntValue ( DOMNode* node,
						     const    std::string&,
						     int&     intValue );

		bool getOneNodesAttributesTextValue ( DOMNode*           node,
						      const std::string& attributeName,
						      std::string&       strValue );


	    protected:
		XercesDOMParser * m_parser;

	    private:
		void initXMLUtils ( );

		void createParser ( CSC::DMD::CalManager::DOMTreeErrorReporter *errReporter );

	    };

	} // CalManager
    } // DMD
} // CSC


#endif //  __CAL_XML__FILE__READER_H__
