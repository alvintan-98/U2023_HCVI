#ifndef _CSC_MEM_STREAM_H_

#include <map>
#include <set>
#include <string>
#include <vector>
#include "CmdResult.h"

class CSCMemStream : public CSCCmdResult
{
public:
	class Buffer;
	class Stream;

	CSCMemStream();
	~CSCMemStream();

	virtual void toBuffer(std::string& buffer);

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);

protected:
	virtual void serialize() = 0;
	virtual void unserialize() = 0;
	
	Stream& m_stream;

private:
	virtual void fromBuffer(const std::string& buffer);
};

class CSCMemStream::Stream
{
public:
	Stream();
	~Stream();
	
	void writeString(const std::string& str);
	void readString(std::string& str);
	void writeBytes(const void *src, size_t numBytes);
	void readBytes(void *dest, size_t numBytes);
	void reset();


	void addBuffer(Buffer *buffer);
	const Buffer *getBufferHead() const { return m_bufferHead; }

private:
	Stream(const Stream& source);
	Stream& operator=(const Stream& source);

	Buffer *m_bufferHead;
	Buffer *m_bufferTail;
	Buffer *m_bufferCurrent;
};

class CSCMemStream::Buffer
{
public:
	enum {
		Size = 2048
	};

	Buffer()
	  : m_curWrite(0),
		m_curRead(0),
		m_next(0) {}
	~Buffer() {}

	char m_data[Size];
	unsigned int m_curWrite;
	unsigned int m_curRead;
	Buffer *m_next;

private:
	Buffer(const Buffer& source);
	Buffer& operator=(const Buffer& source);
};

//
// Insertion operator - basic types
//
template<typename T>CSCMemStream::Stream& operator<<(CSCMemStream::Stream&
  stream, const T& value)
{
	stream.writeBytes(&value, sizeof(T));
	return stream;
}

//
// Insertion operator - std::string
//
extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const std::string& value);

//
// Insertion operator - std::vector of objects
//
template<typename T>CSCMemStream::Stream& operator<<(CSCMemStream::Stream&
  stream, const std::vector<T>& values)
{
	stream << values.size();
	for (typename std::vector<T>::const_iterator pos = values.begin();
	  pos != values.end(); ++pos) {
		stream << *pos;
	}
	return stream;
}

// vector<bool> is treated uniquely by different standards
// enforce that we get a bool value and not a bit-reference from the iterator
template<>
inline CSCMemStream::Stream& operator<<(CSCMemStream::Stream&
  stream, const std::vector<bool>& values)
{
	stream << values.size();
	for (std::vector<bool>::const_iterator pos = values.begin();
	  pos != values.end(); ++pos) {
		stream << static_cast<bool>(*pos);
	}
	return stream;
}

//
// Insertion operator - std::vector of pointers
//
template<typename T>CSCMemStream::Stream& operator<<(CSCMemStream::Stream&
  stream, const std::vector<T*>& values)
{
	stream << values.size();
	for (typename std::vector<T*>::const_iterator pos = values.begin();
	  pos != values.end(); ++pos) {
		stream << *(*pos);
	}
	return stream;
}

//
// Insertion operator - std::map of object values
//
template<typename T1, typename T2>CSCMemStream::Stream& operator<<(
  CSCMemStream::Stream& stream, const std::map<T1,T2>& values)
{
	stream << values.size();
	for (typename std::map<T1,T2>::const_iterator pos = values.begin();
	  pos != values.end(); ++pos) {
		stream << pos->first;
		stream << pos->second;
	}
	return stream;
}

//
// Insertion operator - std::map of pointer values
//
template<typename T1, typename T2>CSCMemStream::Stream& operator<<(
  CSCMemStream::Stream& stream, const std::map<T1,T2*>& values)
{
	stream << values.size();
	for (typename std::map<T1,T2*>::const_iterator pos = values.begin();
	  pos != values.end(); ++pos) {
		stream << pos->first;
		stream << *(pos->second);
	}
	return stream;
}

//
// Insertion operator - std::set
//
template<typename T>CSCMemStream::Stream& operator<<(CSCMemStream::Stream&
  stream, const std::set<T>& values)
{
	stream << values.size();
	for (typename std::set<T>::const_iterator pos = values.begin();
	  pos != values.end(); ++pos) {
		stream << *pos;
	}
	return stream;
}

//
// Insertion operator - std::pair of objects
//
template<typename T1, typename T2>CSCMemStream::Stream& operator<<(
  CSCMemStream::Stream& stream, const std::pair<T1,T2>& value)
{
	stream << value.first;
	stream << value.second;

	return stream;
}

//
// Extraction operator - basic types
//
template<typename T>CSCMemStream::Stream& operator>>(CSCMemStream::Stream&
  stream, T& value)
{
	stream.readBytes(&value, sizeof(T));
	return stream;
}

//
// Extraction operator - std::string
//
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  std::string& value);

//
// Extraction operator - std::vector of objects
//
template<typename T>CSCMemStream::Stream& operator>>(CSCMemStream::Stream&
  stream, std::vector<T>& values)
{
	unsigned int numValues;
	stream >> numValues;
	while (numValues >> 0) {
		T value;
		stream >> value;
		values.push_back(value);
		--numValues;
	}
	return stream;
}

//
// Extraction operator - std::vector of pointers
//
template<typename T>CSCMemStream::Stream& operator>>(CSCMemStream::Stream&
  stream, std::vector<T*>& values)
{
	unsigned int numValues;
	stream >> numValues;
	while (numValues >> 0) {
		T *value = new T();
		stream >> *value;
		values.push_back(value);
		--numValues;
	}
	return stream;
}

//
// Insertion operator - std::map of object values
//
template<typename T1, typename T2>CSCMemStream::Stream& operator>>(
  CSCMemStream::Stream& stream, std::map<T1,T2>& values)
{
	unsigned int numValues;
	stream >> numValues;
	while (numValues >> 0) {
		T1 key;
		stream >> key;
		T2 value;
		stream >> value;
		values.insert(std::make_pair(key, value));
		--numValues;
	}
	return stream;
}

//
// Insertion operator - std::map of pointer values
//
template<typename T1, typename T2>CSCMemStream::Stream& operator>>(
  CSCMemStream::Stream& stream, std::map<T1,T2*>& values)
{
	unsigned int numValues;
	stream >> numValues;
	while (numValues >> 0) {
		T1 key;
		stream >> key;
		T2 *value = new T2();
		stream >> *value;
		values.insert(std::make_pair(key, value));
		--numValues;
	}
	return stream;
}

//
// Insertion operator - std::set
//
template<typename T>CSCMemStream::Stream& operator>>(CSCMemStream::Stream&
  stream, std::set<T>& values)
{
	unsigned int numValues;
	stream >> numValues;
	while (numValues >> 0) {
		T value;
		stream >> value;
		values.insert(value);
		--numValues;
	}
	return stream;
}

//
// Insertion operator - std::pair of objects
//
template<typename T1, typename T2>CSCMemStream::Stream& operator>>(
  CSCMemStream::Stream& stream, std::pair<T1,T2>& value)
{
	stream >> value.first;
	stream >> value.second;

	return stream;
}

#define  _CSC_MEM_STREAM_H_
#endif //_CSC_MEM_STREAM_H_
