#include <stdexcept>
#include <sstream>
#include "CSCMemStream.h"

CSCMemStream::CSCMemStream()
  : m_stream(*new Stream())
{
}

CSCMemStream::~CSCMemStream()
{
	delete &m_stream;
}

void CSCMemStream::toBuffer(std::string& buffer)
{
	m_stream.reset();
	serialize();
	std::ostringstream os;
	os << static_cast<int>(getObjType());
	buffer = os.str();
	buffer += '!';
	for (const Buffer *buf = m_stream.getBufferHead(); buf != 0;
	  buf = buf->m_next) {
		buffer.append(buf->m_data, buf->m_curWrite);
	}
}

void CSCMemStream::marshal(DOMElement *parent)
{
	// Should never happen but throw an exception just in case.
	std::invalid_argument e("Stream::marshal() - not supported.");
	throw e;
}

void CSCMemStream::unmarshal(DOMElement *parent)
{
	// Should never happen but throw an exception just in case.
	std::invalid_argument e("Stream::unmarshal() - not supported.");
	throw e;
}

void CSCMemStream::fromBuffer(const std::string& buffer)
{
	m_stream.reset();
	std::string::size_type numBytes = buffer.size();
	const char *data = buffer.data();
	while (numBytes > 0) {
		Buffer *buf = new Buffer();
		if (numBytes > Buffer::Size) {
			::memcpy(buf->m_data, data, Buffer::Size);
			buf->m_curWrite = Buffer::Size;
			data += Buffer::Size;
			numBytes -= Buffer::Size;
		} else {
			::memcpy(buf->m_data, data, numBytes);
			buf->m_curWrite = numBytes;
			numBytes = 0;
		}
		m_stream.addBuffer(buf);
	}
	unserialize();
}

CSCMemStream::Stream::Stream()
  : m_bufferHead(0),
	m_bufferTail(0),
	m_bufferCurrent(0)
{
}

CSCMemStream::Stream::~Stream()
{
	reset();
}

void CSCMemStream::Stream::writeString(const std::string& str)
{
	std::string::size_type length = str.length();
	writeBytes(&length, sizeof(length));
	writeBytes(str.data(), length);
}

void CSCMemStream::Stream::readString(std::string& str)
{
	std::string::size_type length = 0;
	readBytes(&length, sizeof(length));
	char *data = new char[length];
	readBytes(data, length);
	str.assign(data, length);
	delete [] data;
}

void CSCMemStream::Stream::writeBytes(const void *src, size_t numBytes)
{
	if (m_bufferTail == 0) {
		m_bufferHead = m_bufferTail = new Buffer();
	}
	if (numBytes <= Buffer::Size - m_bufferTail->m_curWrite) {
		::memcpy(m_bufferTail->m_data + m_bufferTail->m_curWrite, src,
		  numBytes);
		m_bufferTail->m_curWrite += numBytes;
	} else {
		const char *dp = reinterpret_cast<const char *>(src);
		while (numBytes > 0) {
			unsigned int numLeft = Buffer::Size - m_bufferTail->m_curWrite;
			unsigned int numWrite = numBytes < numLeft ? numBytes : numLeft;
			::memcpy(m_bufferTail->m_data + m_bufferTail->m_curWrite, dp,
			  numWrite);
			m_bufferTail->m_curWrite += numWrite;
			dp += numWrite;
			numBytes -= numWrite;
			if (numBytes > 0) {
				m_bufferTail->m_next = new Buffer();
				m_bufferTail = m_bufferTail->m_next;
			}
		}
	}
}

void CSCMemStream::Stream::readBytes(void *dest, size_t numBytes)
{
	if (m_bufferCurrent != 0) {
		if (numBytes <= m_bufferCurrent->m_curWrite - m_bufferCurrent->
		  m_curRead) {
			::memcpy(dest, m_bufferCurrent->m_data + m_bufferCurrent->
			  m_curRead, numBytes);
			m_bufferCurrent->m_curRead += numBytes;
			numBytes = 0;
		} else {
			char *dp = reinterpret_cast<char *>(dest);
			while (m_bufferCurrent != 0 && numBytes > 0) {
				unsigned int numAvailable = m_bufferCurrent->m_curWrite -
				  m_bufferCurrent->m_curRead;
				unsigned int numRead = numBytes < numAvailable ?
				  numBytes : numAvailable;
				::memcpy(dp, m_bufferCurrent->m_data + m_bufferCurrent->
				  m_curRead, numRead);
				m_bufferCurrent->m_curRead += numRead;
				dp += numRead;
				numBytes -= numRead;
				if (m_bufferCurrent->m_curRead == m_bufferCurrent->m_curWrite) {
					m_bufferCurrent = m_bufferCurrent->m_next;
				}
			}
		}
	}
	if (numBytes > 0) {
		std::underflow_error(
		  "Stream::readBytes() - premature end of data.");
	}
}

void CSCMemStream::Stream::reset()
{
	Buffer *buf = m_bufferHead;
	while (buf != 0) {
		Buffer *next = buf->m_next;
		delete buf;
		buf = next;
	}	
	m_bufferHead = m_bufferTail = m_bufferCurrent = 0;
}


void CSCMemStream::Stream::addBuffer(Buffer *buffer)
{
	if (m_bufferHead == 0) {
		m_bufferHead = m_bufferTail = m_bufferCurrent = buffer;
	} else {
		m_bufferTail->m_next = buffer;
		m_bufferTail = buffer;
	}
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream, const
  std::string& value)
{
	stream.writeString(value);
	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream, std::string&
  value)
{
	stream.readString(value);
	return stream;
}
