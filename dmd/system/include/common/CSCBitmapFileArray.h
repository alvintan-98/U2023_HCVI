#ifndef  _CSC_BITMAP_FILE_ARRAY_H_

#include <ostream>

namespace CSC {
namespace Bitmap {

class Array;

class FileArray
{
public:
	FileArray(unsigned int numRows, unsigned int numCols,
	  unsigned int elementSize, void *buffer);
	~FileArray();

private:
	FileArray(const FileArray& source);
	FileArray& operator=(const FileArray& source);

	Array *m_array;
};

class Array
{
public:
	virtual ~Array() {}

	virtual unsigned int getNumRows() const = 0;
	virtual unsigned int getNumCols() const = 0;

	virtual unsigned int getElement(unsigned int row, unsigned int col) const
	  = 0;
	virtual void setElement(unsigned int row, unsigned int col,
	  unsigned int value) = 0;

	virtual void rawDump(std::ostream& stream, std::ios::fmtflags format)
	  const = 0;
};

template <typename T>
class TypeArray : public Array
{
public:
	TypeArray(unsigned int numRows, unsigned int numCols,
	  unsigned int elementSize, T *buffer);
	virtual ~TypeArray() {}

	virtual unsigned int getNumRows() const { return m_numRows; }
	virtual unsigned int getNumCols() const { return m_numCols; }

	virtual unsigned int getElement(unsigned int row, unsigned int col) const;
	virtual void setElement(unsigned int row, unsigned int col,
	  unsigned int value);

	virtual void rawDump(std::ostream& stream, std::ios::fmtflags format) const;

private:
	TypeArray(const TypeArray& source);
	TypeArray& operator=(const TypeArray& source);

	void boundsCheck(unsigned int row, unsigned int col) const;

	unsigned int m_numRows;
	unsigned int m_numCols;
	unsigned int m_elementSize;
	unsigned int m_numNibbles;
	T *m_buffer;
};

} // namespace Bitmap
} // namespace CSC

#define   _CSC_BITMAP_FILE_ARRAY_H_
#endif // _CSC_BITMAP_FILE_ARRAY_H_
