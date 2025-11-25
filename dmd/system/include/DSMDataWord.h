#ifndef DSMDATA_WORD_H_HEADER_INCLUDED
#define DSMDATA_WORD_H_HEADER_INCLUDED

//**************************************************************
//
//  Revision Information:
//
//  $Revision:  $
//  $Date:   $
//  $Author:    hhovsepy $
//
//**************************************************************
//
//  $Workfile:   DSMDataWord.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2008
//
//  Version:    1.0
//
//  Date:       23.01.08
//
//  Author:     Hayk Hovsepyan
//
//  Description:    Class to hold an image of the DSM data in a device oriented format
//
//--------------------------------------------------------------

#include <vector>
namespace CSC
{

//##Documentation
//##****************************************************************************
//## class
//##        DSMDataWord
//##Description
//##        A class providing methods for DSM data reading/writing
//##        
//##Example:
//##
//##        main(){
//##            CSC::DSMDataWord dataWord;
//##            
//##            //configure dataWord reader
//##            
//##            cscTester->DSM()->Config()->Signal()->Pattern()->getDataAreaBySite( siteNum, deviceRow, deviceColl,
//##                        dataWord );
//##        }
//##
//##****************************************************************************
class DSMDataWord
{
public:

      /**
      Default constructor
      \return - none
      \par Example
      \code
            CSC::DSMDataWord dataWord;

            //configure dataWord reader
            cscTester->DSM()->Config()->Signal()->Pattern()->getDataAreaBySite( siteNum, deviceRow, deviceColl,
                        dataWord );
      \endcode
      */ 
    DSMDataWord();

     /**
      Class destructor
      */
    ~DSMDataWord();

     /**
      Member function.
      Sets the DSM data word size in bits.
      \par Synopsis DSMDataWord::setWordSize(const unsigned _size) 
      \param [in] _size - word size in bits
      \return void
      \par Example
      \code
            CSC::DSMDataWord dataWord;

            dataWord.setWordSize(16);
            //coninue setup
      \endcode
      */ 
    void setWordSize(const unsigned _size);  // in bits

     /**
      Member function.
      Gets the DSM data word size in bits.
      \par Synopsis unsigned DSMDataWord::getWordSize() const
      \return unsigned size in bits
      \par Example
      \code
            CSC::DSMDataWord dataWord;

            dataWord.setWordSize(32)

            //...

            unsigned sizeInBits = dataWord.getWordSize()
            //sizeInBits is equal to 32
      \endcode
      */ 
    unsigned getWordSize() const;

     /**
      Member function.
      Sets the allocated memory to be a table/chart with given rows and columns.
      \par Synopsis void DSMDataWord::setRowColSize(const unsigned _numRows, const unsigned _numCols)
      \param [in] _numRows - number of rows
      \param [in] _numCols - number of columns
      \return void
      \par Example
      \code
            CSC::DSMDataWord dataWord;

            //setup the object to have 16-bit word-array
            dataWord.setWordSize(16);

            //setup the object to be a table, of 16-bit words, having 4 rows and 7 columns
            dataWord.setRowColSize(4, 7);
      \endcode
      */ 
    void setRowColSize(const unsigned _numRows, const unsigned _numCols);

     /**
      Member function.
      Gets the row number of the DSMDataWord object.
      \par Synopsis unsigned DSMDataWord::getRowCount() const
      \return unsigned value of number of rows
      \par Example
      \code
            CSC::DSMDataWord dataWord;

            //setup the object to have 16-bit word-array
            dataWord.setWordSize(16);

            //setup the object to be a table, of 16-bit words, having 4 rows and 7 columns
            dataWord.setRowColSize(4, 7);

            //...
            unsigned rowNumber = dataWord.getRowCount();
            //rowNumber is equal to 4
      \endcode
      */     
    unsigned getRowCount() const;

     /**
      Member function.
      Gets the column number of the DSMDataWord object.
      \par Synopsis unsigned DSMDataWord::getColCount() const
      \return unsigned value of number of columns
      \par Example
      \code
            CSC::DSMDataWord dataWord;

            //setup the object to have 16-bit word-array
            dataWord.setWordSize(16);

            //setup the object to be a table, of 16-bit words, having 4 rows and 7 columns
            dataWord.setRowColSize(4, 7);

            //...
            unsigned columnNumber = dataWord.getColCount();
            //rowNumber is equal to 7
      \endcode
      */     
    unsigned getColCount() const;


     /**
      Member function.
      Sets the object to be an array of words.
      The method allocates _numWords * bytesPerWord memory thus it should be call only after setWordSize().
      \par Synopsis void DSMDataWord::setSize(const unsigned _numWords)
      \param [in] _numWords - number of words
      \return void
      \par Example
      \code
            CSC::DSMDataWord dataWord;

            //setup the object to have 8-bit word-array
            dataWord.setWordSize(8);

            //setup the object to be an array of 100 elements of 8-bit words
            dataWord.setSize(100);
      \endcode
      */ 
    void setSize(const unsigned _numWords);  // numRows=1, numCols=_numWords

     /**
      Member function.
      Gets number of words of object
      \par Synopsis void unsigned DSMDataWord::getSize() const
      \return number of words
      \par Example
      \code
            //Example1
            CSC::DSMDataWord dataWord1;

            //setup the object to be an array of 100 elements
            dataWord1.setSize(100);

            unsigned numberOfWords = dataWord1.getSize();
            //numberOfWords is equal to 100


            //Example2
            CSC::DSMDataWord dataWord2;

            //setup the object to be a table of 4 rows and 7 columns
            dataWord2.setRowColSize(4, 7);

            unsigned numberOfWords = dataWord2.getSize();
            //numberOfWords is equal to 28 = 4 * 7            
      \endcode
      */ 
    unsigned getSize() const;

     /**
      Member function.
      Change/set a word in the collection by specified row and column.
      \par Synopsis void DSMDataWord::setWord(const unsigned _row, const unsigned _col, unsigned long long _data)
      \param [in] _row - row coordinate of the word to set
      \param [in] _col - column coordinate of the word to set
      \param [in] _data - data to set
      \return void
      \par Example
      \code
            CSC::DSMDataWord dataWord;

            dataWord.setWordSize(8);

            //setup the object to be a table of 4 rows and 7 columns
            dataWord.setRowColSize(4, 7);

            unsigned long long data = 0x789ABCDE;//8-byte value

            dataWord.setWord(2, 4, data);
            //the setWord will set the 4th element of the 2nd row to be 0xE: the size of word is 8, thus the first 8 bits of input data will be set.
      \endcode
      */ 
    void setWord(const unsigned _row, const unsigned _col, unsigned long long _data);

     /**
      Member function.
      Change/set a word in the collection by specified offset.
      \par Synopsis void DSMDataWord::setWord(const unsigned _offset, unsigned long long _data)
      \param [in] _offset - offset of the word; 0 for the first element
      \param [in] _data - data to set
      \return void
      \par Example
      \code
            unsigned long long data = 0x789ABCDE;//8-byte value

            //Example1
            CSC::DSMDataWord dataWord1;

            dataWord1.setWordSize(8);

            //setup the object to be a table of 4 rows and 7 columns
            dataWord1.setSize(27);

            dataWord.setWord(26, data);
            //the setWord will set the last(27th) element of the array to be 0xE: the size of word is 8, thus the first 8 bits of input data will be set.


            CSC::DSMDataWord dataWord2;

            dataWord2.setWordSize(16);

            //setup the object to be a table of 4 rows and 7 columns
            dataWord2.setRowColSize(4, 7);

            unsigned long long data = 0x789ABCDE;//8-byte value

            dataWord2.setWord(27, data);
            //the setWord will set the 6th element of the 4th row to be to be 0xDE: the size of word is 16, thus the first 16 bits of input data will be set.
      \endcode
      */ 
    void setWord(const unsigned _offset, unsigned long long _data);


     /**
      Member function.
      Change/set words in the collection, starting from the first element by the number of input words-cout.
      \par Synopsis void DSMDataWord::setWords(std::vector<unsigned long long>& _vData)
      \param [in] _vData - refereence to a std::vector allocator, containing values to set
      \return void
      \par Example
      \code
            unsigned long long data = 0x789ABCDE;//8-byte value

            //Example1
            CSC::DSMDataWord dataWord;

            dataWord.setWordSize(8);

            //the number of elements to reserve
            dataWord.setSize(16);

            std::vector<unsigned long long> vData;
            vData.push_back(0xFF);
            vData.push_back(0xFE);
            vData.push_back(0xFD);
            vData.push_back(0xFC);
            vData.push_back(0xFB);
            vData.push_back(0xFA);
            vData.push_back(0xF9);

            dataWord.setWords(vData);
            //the setWords will set the 1st element equal to 0xF, 2nd - 0xE, 3rd - 0xD, 4th - 0xC, 5th - 0xB, 6th - 0xA, 7th - 0x9
      \endcode
      */ 
    void setWords(std::vector<unsigned long long>& _vData);

     /**
      Member function.
      Gets data from the collection by the given word row and column value.
      \par Synopsis unsigned long long DSMDataWord::getWord(const unsigned _row, const unsigned _col) const
      \param [in] _row - row of the data to get
      \param [in] _col - column of the data to get
      \return unsigned long long
      \par Example
      \code
            unsigned long long data = 0x789ABCDE;//8-byte value

            //Example1
            CSC::DSMDataWord dataWord;

            dataWord.setWordSize(8);

            //the number of elements to reserve
            dataWord.setRowColSize(4,7);

            std::vector<unsigned long long> vData;
            vData.push_back(0xFF);
            vData.push_back(0xFE);
            vData.push_back(0xFD);
            vData.push_back(0xFC);
            vData.push_back(0xFB);
            vData.push_back(0xFA);
            vData.push_back(0xF9);
            vData.push_back(0xF8);

            dataWord.setWords(vData);
            //the setWords will set the 1st element equal to 0xF, 2nd - 0xE, 3rd - 0xD, 4th - 0xC, 5th - 0xB, 6th - 0xA, 7th - 0x9, 8th - 0x8

            unsigned long long value = dataWord.getWord(1, 1);
            //value is equal to 0xF
            value = dataWord.getWord(1, 2);
            //value is equal to 0xE
            value = dataWord.getWord(2, 1);
            //value is equal to 0x8

            value = dataWord.getWord(2, 2);
            //value is unknown
      \endcode
      */
    unsigned long long getWord(const unsigned _row, const unsigned _col) const;

     /**
      Member function.
      Gets data from the collection by the given word offset.
      \par Synopsis unsigned long long DSMDataWord::getWord(const unsigned _offset) const
      \param [in] _offset - word offset to get
      \return unsigned long long
      \par Example
      \code
            unsigned long long data = 0x789ABCDE;//8-byte value

            //Example1
            CSC::DSMDataWord dataWord;

            dataWord.setWordSize(8);

            //the number of elements to reserve
            dataWord.setRowColSize(4,7);

            std::vector<unsigned long long> vData;
            vData.push_back(0xFF);
            vData.push_back(0xFE);
            vData.push_back(0xFD);
            vData.push_back(0xFC);
            vData.push_back(0xFB);
            vData.push_back(0xFA);
            vData.push_back(0xF9);
            vData.push_back(0xF8);

            dataWord.setWords(vData);
            //the setWords will set the 1st element equal to 0xF, 2nd - 0xE, 3rd - 0xD, 4th - 0xC, 5th - 0xB, 6th - 0xA, 7th - 0x9, 8th - 0x8

            unsigned long long value = dataWord.getWord(1, 1);
            //value is equal to 0xF
            value = dataWord.getWord(1, 2);
            //value is equal to 0xE
            value = dataWord.getWord(2, 1);
            //value is equal to 0x8

            value = dataWord.getWord(2, 2);
            //value is unknown
      \endcode
      */
    unsigned long long getWord(const unsigned _offset) const;

     /**
      Member function.
      Frees allocated memory and resets the setup parameters.
      \par Synopsis void DSMDataWord::clear()
      \return void
      \par Example
      \code
            unsigned long long data = 0x789ABCDE;//8-byte value

            //Example1
            CSC::DSMDataWord dataWord;

            dataWord.setWordSize(8);

            //the number of elements to reserve
            dataWord.setRowColSize(4,7);

            std::vector<unsigned long long> vData;
            vData.push_back(0xFF);
            vData.push_back(0xFE);
            vData.push_back(0xFD);
            vData.push_back(0xFC);
            vData.push_back(0xFB);
            vData.push_back(0xFA);
            vData.push_back(0xF9);
            vData.push_back(0xF8);

            dataWord.setWords(vData);

            dataWord.clear();

            unsigned long long value = dataWord.getWord(1, 1);
            //value is unknown

            value = dataWord.getWord(1, 2);
            //value is unknown

            value = dataWord.getSize();
            //value is unknown

            value = dataWord.getBitSize();
            //value is unknown
        \endcode
    */
    void clear();

    /**
      Member function.
      Sets window parameters.
      \par Synopsis void DSMDataWord::setWindow(const unsigned _startRow,const unsigned _startCol,const unsigned _numRows,const unsigned _numCols)
      \param [in] _startRow - start row
      \param [in] _startCol - start column
      \param [in] _numRows - number of rows
      \param [in] _numCols - number of columns
      \return void
      \par Example
      \code
      \endcode
    */    
    void setWindow(
        const unsigned _startRow, 
        const unsigned _startCol,
        const unsigned _numRows, 
        const unsigned _numCols
    );

    /**
      Member function.
      Gets window start row.
      \par Synopsis unsigned DSMDataWord::getWindowStartRow()
      \return unsigned
      \par Example
      \code
      \endcode
    */    
    unsigned getWindowStartRow() const;
    
    /**
      Member function.
      Gets window start column.
      \par Synopsis unsigned DSMDataWord::getWindowStartCol()
      \return unsigned
      \par Example
      \code
      \endcode
    */    
    unsigned getWindowStartCol() const;

    /**
      Gets window row count.
      Sets window parameters.
      \par Synopsis unsigned DSMDataWord::getWindowRowCount()
      \return unsigned
      \par Example
      \code
      \endcode
    */    
    unsigned getWindowRowCount() const;
    
     /**
      Member function.
      Gets window column count.
      \par Synopsis unsigned DSMDataWord::getWindowColCount()
      \return unsigned
      \par Example
      \code
      \endcode
    */    
    unsigned getWindowColCount() const;
    
    /**
      Member function.
      Resets window parameters.
      \par Synopsis void DSMDataWord::resetWindow()
      \return void
      \par Example
      \code
      \endcode
    */        
    void resetWindow();

private:    

    void freeBuffer();
    unsigned calcOffset(const unsigned _row, const unsigned _col) const;

    unsigned m_wordSize; // in bits
    unsigned m_wordSizeByte;
    unsigned m_numRows;
    unsigned m_numCols;
    unsigned m_size;
    unsigned char* m_pDataBuf;
    
    unsigned m_windowStartRow;
    unsigned m_windowStartCol;
    unsigned m_windowRowSize;
    unsigned m_windowColSize;
};

}
#endif//DSMDATA_WORD_H_HEADER_INCLUDED
