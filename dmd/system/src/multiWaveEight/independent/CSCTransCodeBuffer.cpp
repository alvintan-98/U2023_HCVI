#include "CSCTransCodeBuffer.h"

// std

#include <iostream>

using namespace std;
void CSCXMLTranscodeBuffer::clearTranscodeBuffer()
{
	for(transcodeBufferIt_t it = m_transcodeBuffer.begin(); it != m_transcodeBuffer.end(); ++it)
	{
		transcodeType_t &tt = *it;
		
		//printf("--> $%8.8lx $%8.8lx\n", tt.data.x, tt.data.c);
		
		switch(tt.type)
		{
			case CSCXMLTranscodeBuffer::XML:	XMLString::release 	( &tt.data.x );break;
			case CSCXMLTranscodeBuffer::CHAR:	XMLString::release 	(static_cast<char**>( &tt.data.c ));break;
			
		  	default:	cerr << "CSCXMLTranscodeBuffer::clearTranscodeBuffer: Error, unknown Element!" << endl;
						break;
		};

	}
	
	 m_transcodeBuffer.clear(); 
}

CSCXMLTranscodeBuffer::CSCXMLTranscodeBuffer()
{
}

CSCXMLTranscodeBuffer::~CSCXMLTranscodeBuffer()
{
	clearTranscodeBuffer();
}
