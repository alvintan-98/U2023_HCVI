#ifndef CSC_DYNAMIC_ARRAY_2D
#define CSC_DYNAMIC_ARRAY_2D

#include <vector>
#include "CSCGenericException.h"
#include "CFatalException.h"

//##ModelId=407CA1A0024B
template <typename T>
class CSCDynamicArray2D
{
public:
    //##ModelId=407CA1A101A3
    CSCDynamicArray2D() { m_rows = m_cols = 0; }
    //##ModelId=407CA1A101AB
    CSCDynamicArray2D(int rows, int cols) 
	{
		for(int i=0; i<rows; ++i){
	       m_data.push_back(std::vector<T>(cols));
	    }
	    m_rows = rows;
	    m_cols = cols;
	}
    // other ctors ....
    //##ModelId=407CA1A101AE
    std::vector<T> & operator[](int i)
	{
		if ( i >= m_rows ) {
	        CSCErrorOutOfRangeException e("CSCDynamicArray2D::operator[] - invalid index");
	        e.setFormattedMessage(e.getFormat(), "range", 0, m_rows-1);
	        THROW_FORMAT(e);
	    }
	    return m_data[i];
    }
    //##ModelId=407CA1A101B0
    const std::vector<T> & operator[] (int i) const 
	{
		if ( i >= m_rows ) {
	        CSCErrorOutOfRangeException e("CSCDynamicArray2D::operator[] - invalid index");
	        e.setFormattedMessage(e.getFormat(), "range", 0, m_rows-1);
	        THROW_FORMAT(e);
	    }
	    return m_data[i];
	}

    //##ModelId=407CA1A101B7
    void reserve(int rows, int cols)
	{
		for(int i=0; i<rows; ++i){
	        m_data.push_back(std::vector<T>(cols));
	    }
	    m_rows = rows;
	    m_cols = cols;
	}
    //##ModelId=407CA1A101BA
    void clear(bool freeInst)
	{
		std::vector<T> colData;
	    for(int i=0; i<m_rows; ++i){
	        if ( freeInst == true ) {
	            for ( int j = 0; j < m_cols; j++ ) {
	                if ( m_data[i][j] ) {
	                    delete (m_data[i][j]);
	                }
	            }
	        }
	        m_data[i].clear();
	    }
	    m_data.clear();
	}

    //##ModelId=407CA1A101BF
    int getRowSize() 
    {
	    return m_rows;
    }

    //##ModelId=407CA1A101C0
    int getColSize()
    {
	    return m_cols;
    }
    
private:
    //##ModelId=407CA1A10197
    std::vector<std::vector<T> > m_data;
    //##ModelId=407CA1A101A1
    int m_rows;
    //##ModelId=407CA1A101A2
    int m_cols;
};
#endif
