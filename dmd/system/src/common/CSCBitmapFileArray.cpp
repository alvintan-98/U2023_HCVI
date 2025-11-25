#include <stdexcept>
#include "CSCBitmapFileArray.h"
#include <iomanip>

using namespace CSC::Bitmap;

FileArray::FileArray(unsigned int numRows, unsigned int numCols,
  unsigned int elementSize, void *buffer)
  : m_array(0)
{
	switch (elementSize) {
	  case 1:
	  case 2:
	  case 4:
	  case 8:
		m_array = new TypeArray<unsigned char>(numRows, numCols, elementSize,
		  reinterpret_cast<unsigned char *>(buffer));
		break;
	  case 16:
		m_array = new TypeArray<unsigned short>(numRows, numCols, elementSize,
		  reinterpret_cast<unsigned short *>(buffer));
		break;
	  case 32:
		m_array = new TypeArray<unsigned int>(numRows, numCols, elementSize,
		  reinterpret_cast<unsigned int *>(buffer));
		break;
	  default:
		throw std::invalid_argument(
		  "CSC::Bitmap::FileArray: invalid element size");
		break;
	}
}

FileArray::~FileArray()
{
	delete m_array;
}

template<typename T>
TypeArray<T>::TypeArray(unsigned int numRows, unsigned int numCols,
  unsigned int elementSize, T *buffer)
  : m_numRows(numRows),
	m_numCols(numCols),
	m_elementSize(elementSize),
	m_numNibbles((sizeof(T) * 8) / elementSize),
	m_buffer(buffer)
{
}

template<typename T>
unsigned int TypeArray<T>::getElement(unsigned int row, unsigned int col)
 const
{
	boundsCheck(row, col);
	unsigned int value = 0;
	unsigned int elementNum = (row * m_numCols) + col;
	T& element = *(m_buffer + (elementNum / m_numNibbles));
	if (m_numNibbles == 1) {
		value = static_cast<unsigned int>(element);
	} else {
		T mask = m_elementSize == 1 ? 0x1 : m_elementSize == 2 ? 0x3 : 0xf;
		unsigned int nibble = elementNum % m_numNibbles;
		mask = mask << (nibble * m_elementSize);
		T val = element & mask;
		value = static_cast<unsigned int>(val >> (nibble * m_elementSize));
	}
	return value;
}

template<typename T>
void TypeArray<T>::setElement(unsigned int row, unsigned int col,
  unsigned int value)
{
	boundsCheck(row, col);
	unsigned int elementNum = (row * m_numCols) + col;
	T& element = *(m_buffer + (elementNum / m_numNibbles));
	T val = static_cast<T>(value);
	if (m_numNibbles == 1) {
		element = val;
	} else {
		T mask = m_elementSize == 1 ? 0x1 : m_elementSize == 2 ? 0x3 : 0xf;
		val &= mask;	// Ensure the value fits the element size.
		unsigned int nibble = elementNum % m_numNibbles;
		mask = mask << (nibble * m_elementSize);
		element &= ~mask;	// Zero any previous value.
		val = val << (nibble * m_elementSize);
		element |= val;
	}
}

template<typename T>
void TypeArray<T>::rawDump(std::ostream& stream, std::ios::fmtflags format)
  const
{
	unsigned int numData = (m_numRows * m_numCols) / m_numNibbles;
	unsigned int width = 1;
	for (unsigned int power = 10; numData >= power; power *= 10) {
		++width;
	}
	for (unsigned int i = 0; i < numData; ++i) {
		stream << "buffer[" << std::setw(width) << std::right << i << "] = ";
		if (format == std::ios::hex) {
			stream << std::hex << std::showbase;
		} else if (format == std::ios::oct) {
			stream << std::oct << std::showbase;
		}
		stream << static_cast<unsigned int>(*(m_buffer + i)) << std::endl;
		stream << std::dec << std::noshowbase;
	}
}

template<typename T>
void TypeArray<T>::boundsCheck(unsigned int row, unsigned int col) const
{
	if (row >= m_numRows) {
		throw std::invalid_argument(
		  "CSC::Bitmap::FileArray: row out of bounds");
	} else if (col >= m_numCols) {
		throw std::invalid_argument(
		  "CSC::Bitmap::FileArray: col out of bounds");
	}
}
