#ifndef _CSC_MEM_STREAM_TMD_H_

#include <string>
#include <vector>
#include "CSCMemStream.h"
#include "CSCTestMethodDescription.h"
#include <string>

class CSCMemStreamTMD : public CSCMemStream, public CSCTestMethodDescription
{
public:
	CSCMemStreamTMD() {}
	~CSCMemStreamTMD() {}
	CSCMemStreamTMD(const CSCMemStreamTMD& source)
	  : CSCTestMethodDescription(source) {}
	CSCMemStreamTMD(const CSCTestMethodDescription& source)
	  : CSCTestMethodDescription(source) {}
	CSCMemStreamTMD& operator=(const CSCMemStreamTMD& source) {
		if (this != &source) {
			CSCTestMethodDescription::operator=(source);
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamTMD;
	}

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	friend CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
	  const CSCMemStreamTMD& object);
	friend CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
	  CSCMemStreamTMD& object);
};

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamTMD& object);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamTMD& object);

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCTestMethodDescription::Parameter& object);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCTestMethodDescription::Parameter& object);

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCTestMethodDescription::ExitPort& object);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCTestMethodDescription::ExitPort& object);

#define  _CSC_MEM_STREAM_TMD_H_
#endif //_CSC_MEM_STREAM_TMD_H_
