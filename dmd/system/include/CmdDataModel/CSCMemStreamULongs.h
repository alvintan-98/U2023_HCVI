#ifndef _CSC_MEM_STREAM_ULONGS_H_

#include <vector>
#include "CSCMemStream.h"

class CSCMemStreamULongs : public CSCMemStream
{
public:
	CSCMemStreamULongs() {}
	CSCMemStreamULongs(const CSCMemStreamULongs& source)
	  : m_data(source.m_data) {}
	~CSCMemStreamULongs() {}
	CSCMemStreamULongs& operator=(const CSCMemStreamULongs& source) {
		if (this != &source) {
			m_data = source.m_data;
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamULongs;
	}

	void addData(unsigned int data) { m_data.push_back(data); }
	const std::vector<unsigned int>& getData() const { return m_data; }

protected:
	virtual void serialize();
	virtual void unserialize();

private:
	std::vector<unsigned int>m_data;
};

#define  _CSC_MEM_STREAM_ULONGS_H_
#endif //_CSC_MEM_STREAM_ULONGS_H_
