#ifndef _CSC_APG_CAPTURE_CONFIG_INTERFACE_H_
#define _CSC_APG_CAPTURE_CONFIG_INTERFACE_H_

#include <vector>
#include "CscDmdApi.h"
//#include "CSCBasicTypes.h"



class CSCAPGCaptureConfigInterface 
{
   public:
     virtual ~CSCAPGCaptureConfigInterface() {}

   /**
     Returns a vector of rows for this APG Capture Config.
     \n
     \par Synopsis: cscTester->APGCaptureConfig()->getRows(std::vector<CSC::DMD::CSCAPGResourceID>& rows);	
     \param [out] rows - the rows for which this configuration are valid
     \return void 
     \par Example: 
     \code
     ...
     string cfgName = "cfgName";
     std::vector<CSC::DMD::CSCAPGResourceID> rows;
     cscTester->APGCaptureConfig(cfgName)->getRows(rows);
     ...
     \endcode
    */
     virtual void getRows(std::vector<CSC::DMD::CSCAPGResourceID>& rows) const = 0;

   /**
     Returns a vector of columns for this APG Capture Config.
     \n
     \par Synopsis: cscTester->APGCaptureConfig()->getColumns(std::vector<CSC::DMD::CSCAPGResourceID>& cols);	
     \param [out] cols - the columns for which this configuration are valid
     \return void 
     \par Example: 
     \code
     ...
     string cfgName = "cfgName";
     std::vector<CSC::DMD::CSCAPGResourceID> columns;
     cscTester->APGCaptureConfig(cfgName)->getColumns(columns);
     ...
     \endcode
    */
     virtual void getColumns(std::vector<CSC::DMD::CSCAPGResourceID>& cols) const = 0;

   /**
     Returns a vector of data segments for this APG Capture Config.
     \n
     \par Synopsis: cscTester->APGCaptureConfig()->getDataSegments(std::vector<CSC::DMD::CSCAPGResourceID>& dataSeg);	
     \param [out] dataSegments - the data segments for which this configuration are valid
     \return void 
     \par Example: 
     \code
     ...
     string cfgName = "cfgName";
     std::vector<CSC::DMD::CSCAPGResourceID> dataSegments;
     cscTester->APGCaptureConfig(cfgName)->getDataSegments(dataSegments);
     ...
     \endcode
    */
     virtual void getDataSegments(std::vector<CSC::DMD::CSCAPGResourceID>& dataSegments) const = 0;

   /**
     Returns true if FastRow mode was selected for this APG Capture Config
     \n
     \par Synopsis: bool cscTester->APGCaptureConfig()->isFastRow();	
     \return bool - fast row status
     \par Example: 
     \code
     ...
     string cfgName = "cfgName";
     if (cscTester->APGCaptureConfig(cfgName)->isFastRow())
     {
         //do something
     }
     else
     {
         //do something else
     }
     ...
     \endcode
    */
     virtual bool isFastRow() const = 0;

   /**
     Returns true if MSB first mode was selected for this APG Capture Config
     \n
     \par Synopsis: bool cscTester->APGCaptureConfig()->isMSBFirst();	
     \return bool - MSB first mode
     \par Example: 
     \code
     ...
     string cfgName = "cfgName";
     if (cscTester->APGCaptureConfig(cfgName)->isMSBFirst())
     {
         //Big Endien
     }
     else
     {
         //Litte Endian
     }
     ...
     \endcode
    */
     virtual bool isMSBFirst() const = 0;

   /**
     Returns Capture Width parameter from the AGCaptureConfig
     \n
     \par Synopsis: unsigned int cscTester->APGCaptureConfig()->getCaptureWidth();	
     \return unsigned int - capture width
     \par Example: 
     \code
     ...
     string cfgName = "cfgName";
     unsigned int captureWidth = cscTester->APGCaptureConfig(cfgName)->getCaptureWidth();
    
     ...
     \endcode
    */
     virtual unsigned int getCaptureWidth() const = 0;

    /**
     Returns Row Width parameter from the AGCaptureConfig
     \n
     \par Synopsis: unsigned int cscTester->APGCaptureConfig()->getRowWidth();	
     \return unsigned int - row width
     \par Example: 
     \code
     ...
     string cfgName = "cfgName";
     unsigned int rowWidth = cscTester->APGCaptureConfig(cfgName)->getRowWidth();
    
     ...
     \endcode
    */
     virtual unsigned int getRowWidth() const = 0;

     /**
     Returns Column Width parameter from the AGCaptureConfig
     \n
     \par Synopsis: unsigned int cscTester->APGCaptureConfig()->getColumnWidth();	
     \return unsigned int - column width
     \par Example: 
     \code
     ...
     string cfgName = "cfgName";
     unsigned int columnWidth = cscTester->APGCaptureConfig(cfgName)->getColumnWidth();
    
     ...
     \endcode
    */
     virtual unsigned int getColumnWidth() const = 0;

     /**
     Returns Internal Data Width parameter from the AGCaptureConfig
     \n
     \par Synopsis: unsigned int cscTester->APGCaptureConfig()->getInternalDataWidth();	
     \return unsigned int - internal data width
     \par Example: 
     \code
     ...
     string cfgName = "cfgName";
     unsigned int intDataWidth = cscTester->APGCaptureConfig(cfgName)->getInternalDataWidth();
    
     ...
     \endcode
    */
     virtual unsigned int getInternalDataWidth() const = 0;


     /**
     Loads APG Capture configuration into hardware
     \n
     \par Synopsis: cscTester->APGCaptureConfig()->apply();	
     \return void
     \par Example: 
     \code
     ...
     string cfgName = "cfgName";
     cscTester->APGCaptureConfig(cfgName)->apply();
    
     ...
     \endcode
    */
     virtual void apply() = 0;
    // virtual CSCAPGCaptureConfigInterface* Config(const std::string& configName) =0;
};

#endif //_CSC_APG_CAPTURE_CONFIG_INTERFACE_H_
