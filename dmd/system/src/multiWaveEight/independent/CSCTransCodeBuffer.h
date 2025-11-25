#ifndef CSC_XML_TRANSCODE_BUFFER_H
#define CSC_XML_TRANSCODE_BUFFER_H

// std

#include <vector>

// xml

#include <xercesc/parsers/XercesDOMParser.hpp>

XERCES_CPP_NAMESPACE_USE

class CSCXMLTranscodeBuffer
{
	public:	CSCXMLTranscodeBuffer();
			~CSCXMLTranscodeBuffer();

			typedef enum
			{
				XML,
				CHAR
				
			} type_t; 
			
			typedef union
			{
				XMLCh			*x;
				char 			*c;
			} data_t;
			void clearTranscodeBuffer();
			
	private:
				
			typedef struct
			{
				data_t data;
				type_t type;
				
			} transcodeType_t;
			
			typedef std::vector<transcodeType_t> 			transcodeBuffer_t;
			typedef transcodeBuffer_t::iterator 			transcodeBufferIt_t;
			
			transcodeBuffer_t	m_transcodeBuffer;
};

#endif
