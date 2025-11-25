#ifndef INCLUDE_RTOM_CSCDSMPatternPerSignalInterface_H_HEADER_INCLUDED_BF3ECA24
#define INCLUDE_RTOM_CSCDSMPatternPerSignalInterface_H_HEADER_INCLUDED_BF3ECA24

//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  
//  $Author:    hhovsepy $
//
//**************************************************************
//
//  $Workfile:   CSCDSMPatternPerSignalInterface.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2007
//
//  Version:    1.0
//
//  Date:       19/12/07
//
//  Author:     Hayk Hovsepyan
//
//  Description:    The CSCDSMPatternPerSignalInterface class defines an abstract interface
//                  to give access to DSM pattern per-signal features. 
//                  This interface is a part of the user API.
//
//--------------------------------------------------------------
#include "iostream"
#include "sstream"
#include "InstrumentWaveformDefs.h"
#include "DSMDataWord.h"

/**
 The DSM pattern per-signal interface class defines the interfaces allowing users to get and change the
 pattern per-signal information.
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to DSM pattern-per-signal-related API's.
*/
class CSCDSMPatternPerSignalInterface
{
 public:
     virtual ~CSCDSMPatternPerSignalInterface() {}

   /**
      Sets the DSM data word at specified row/column location inside of DSM pattern for the specified site.
      The data will only be written to the specified site if the pattern is loaded into a site independent signal. 
      Otherwise all sites will be updated with the same data.
      \n Note: A DSM configuration must be applied before calling this function.
      \n Note: the contents will only be valid for the size of the internal data width. If the device is serial data, 
      the dataWord will be stored in seralized form.
      \n Note: affects only instances of the DSM pattern loaded for the specified signal if it contains the specified coordinates of the config. 
      \n Note: coordinates used in this function are device row and column rather than the offsets inside the pattern.
      \par Synopsis cscTester->DSM()->Signal()->Pattern()->setDataAtRowColumnBySite(const unsigned int siteNum,
      <b>const unsigned int deviceRow, const unsigned int deviceColumn, const unsigned long long dataWord)</b>
      \param [in] siteNum - site number
      \param [in] deviceRow - device row number(absolute value)
      \param [in] deviceColumn - device column number(absolute value)
      \param [in] dataWord - data to be set
      \return void
      \par Example
      \code
      cscTester->DSM()->Signal("signalName")->Pattern("patternName")->setDataAtRowColumnBySite(2, 1, 0, 0x1FF);
      \endcode
   */ 
    virtual void setDataAtRowColumnBySite(
        const unsigned int siteNum, 
        const unsigned int deviceRow, 
        const unsigned int deviceColumn, 
        const unsigned long long dataWord) = 0;

   /**
        Reads the data word at the specified row/column location inside the DSM pattern for the specified site.
	\n Note: A DSM configuration must be applied before calling this function.
	\par Synopsis cscTester->DSM()->Signal()->Pattern()->getDataAtRowColumnBySite(const unsigned int siteNum,
	<b>const unsigned int deviceRow, const unsigned int deviceColumn)</b>
	\param [in] siteNum - site number
	\param [in] deviceRow - device row number(absolute value)
	\param [in] deviceColumn - device column number(absolute value)
	\return unsigned long long - the desired data word at the specified location
	\par Example
	\code
	unsigned long long dataWord;
	dataWord = cscTester->DSM()->Signal("signalName")->Pattern("patternName")->getDataAtRowColumnBySite(1,0,0);
	\endcode
   */ 
    virtual unsigned long long getDataAtRowColumnBySite( 
        unsigned int siteNum,
        unsigned int deviceRow,
        unsigned int deviceColumn
        ) = 0;

    /**
        Reads the data word at the specified offset location inside of DSM pattern for the specified site.
	\n Note: A DSM configuration must be applied before calling this function.
        \n Note: The 'offset' parameter is different from the offset specified in the job file. This is the offset specified
	inside the DSM memory (in words). The word size is specified in the User DSM Pattern block.
	\par Synopsis cscTester->DSM()->Signal()->Pattern()->getDataAtOffsetBySite(const unsigned int siteNum, unsigned int offset)
	\param [in] siteNum - site number
	\param [in] offset - offset relative to the beginning of the DSM pattern in words where the Word size is specified in the UserDSM->Patterns block.
	\return unsigned long long - the desired data word at the specified offset
	\par Example
	\code
	unsigned long long dataWord;
	dataWord = cscTester->DSM()->Signal("signalName")->Pattern("patternName")->getDataAtOffsetBySite(1, 100);
	\endcode
    */
    virtual unsigned long long getDataAtOffsetBySite(
        const unsigned int siteNum, 
        const unsigned int offset
        ) = 0;

    /**
      Sets the DSM data word at specified offset inside of DSM pattern for the specified site.
      \n Note: A DSM configuration must be applied before calling this function.
      \n Note: The 'offset' parameter is different from the offset specified in job file. This is the offset specified
      inside the DSM memory (in words). The word size is specified in the User DSM Pattern block.
      \par Synopsis cscTester->DSM()->Config()->Signal()->setDataAtOffsetBySite(const unsigned int siteNum, const unsigned int offset, 
      <b>const unsigned long long dataWord)</b>
      \param [in] siteNum - site number
      \param [in] offset - offset inside DSM memory
      \param [in] dataWord - the data word value to set
      \return void
      \par Example
      \code
      unsigned long long dataWord;
      dataWord = cscTester->DSM()->Config("config1")->Signal("Sig00")->getDataAtOffsetBySite(0, 0);
      cout << "DSM data on site 0 at address 0x0 = " << dataWord << endl;
      \endcode
   */ 
   virtual void setDataAtOffsetBySite(const unsigned int siteNum, const unsigned int offset, 
       const unsigned long long dataWord) = 0;

   /**
      Saves the DSM pattern data for the first currently active site.
      The extention of the given file name is used to determine file format. (Only '.hex' is supported at this time)
      \n Note: A DSM configuration must be applied before calling this function.
      \n Note: If the file already exists, it will be overwritten. 
      \par Synopsis cscTester->DSM()->Config()->Signal()->Pattern()->save(const std::string& fileName)
      \param [in] fileName - filename with a .hex extention to save data into
      \return void
      \par Example
      \code
      cscTester->DSM()->Config("configName")->Signal("signalName")->Pattern("patternName")->save("fileName.hex");
      \endcode
   */ 
   virtual void save( const std::string& fileName ) = 0;

   /**
      Saves the DSM pattern data for the specified site.
      The extention of the given file name is used to determine file format. (Only '.hex' is supported at this time)
      \n Note: A DSM configuration must be applied before calling this function.
      \n Note: If the file already exists, it will be overwritten. 
      \par Synopsis cscTester->DSM()->Config()->Signal()->Pattern()->saveBySite(const unsigned int siteNum, const std::string& fileName) 
      \param [in] siteNum - site number
      \param [in] fileName- filename with a .hex extention to save data into
      \return void
      \par Example
      \code
      cscTester->DSM()->Config("configName")->Signal("signalName")->Pattern("patternName")->saveBySite(0, "fileName.hex");
      \endcode
   */ 
   virtual void saveBySite( const unsigned int siteNum, const std::string& fileName ) = 0;

   /**
      Reads data words from specified row/column of the DSM for the specified site for the number of rows and columns specified in the
      output data word structure.
      \n Note: A DSM configuration must be applied before calling this function.
      \par Synopsis cscTester->DSM()->Config()->Signal()->Pattern()->getDataAreaBySite(const unsigned int siteNum, const unsigned int deviceRowStart, 
      <b>const unsigned int deviceColStart, DSMDataWord& dataWord)</b>
      \param [in] siteNum - site number 
      \param [in] deviceRowStart - row to start reading data from
      \param [in] deviceColStart - column to start reading data from
      \param [in,out] dataWord - data words are written to this structure for the number of rows and columns specified in this structure  
      \return void
      \par Example
      \code
      DSMDataWord dataWord;
      dataWord.setWordSize(16);//in bits
      unsigned numRows = 5;
      unsigned numCols = 3;
      dataWord.setRowColSize( numRows, numCols );
      cscTester->DSM()->Config("configName")->Signal("signalName")->Pattern("patternName")->getDataAreaBySite(0, 1, 1, dataWord);
      \endcode
   */
   virtual void getDataAreaBySite(
       const unsigned int siteNum, 
       const unsigned int deviceRowStart, 
       const unsigned int deviceColStart, 
       CSC::DSMDataWord& dataWord) = 0;

   /**
      Reads data words from specified offset of the DSM for the specified site for the number of rows and columns specified in the
      output data word structure.
      \n Note: A DSM configuration must be applied before calling this function.
      \n Note: The 'offset' parameter is different from the offset specified in job file. This is the offset specified
      inside the DSM memory (in words). The word size is specified in the User DSM Pattern block.
      \par Synopsis cscTester->DSM()->Config()->Signal()->Pattern()->getDataRangeBySite(const unsigned int siteNum, const unsigned int offset, 
      <b>CSC::DSMDataWord& dataWord)</b>
      \param [in] siteNum - site number 
      \param [in] offset - offset into the DSM pattern block
      \param [in,out] dataWord - data words are written to this structure for the number of rows and columns specified in this structure  
      \return void
      \par Example
      \code
      DSMDataWord dataWord;
      dataWord.setWordSize(16);//in bits
      unsigned numRows = 5;
      unsigned numCols = 3;
      dataWord.setRowColSize( numRows, numCols );
      cscTester->DSM()->Config("configName")->Signal("signalName")->Pattern("patternName")->getDataRangeBySite(0, 24, dataWord);
      \endcode
   */
   virtual void getDataRangeBySite(
       const unsigned int siteNum, 
       const unsigned int offset, 
       CSC::DSMDataWord& dataWord) = 0;
};



#endif //INCLUDE_RTOM_CSCDSMPatternPerSignalInterface_H_HEADER_INCLUDED_BF3ECA24
