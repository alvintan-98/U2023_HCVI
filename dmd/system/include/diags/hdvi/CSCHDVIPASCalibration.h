#pragma once
#ifndef __CSHDVIPASCalibration__H__
#define __CSHDVIPASCalibration__H__
/***************************************************************************************  
 **	 _    _ _______      _______        _____      _ _ _               _   _                
 **	| |  | |  __ \ \    / /_   _|      / ____|    | (_) |             | | (_)               
 **	| |__| | |  | \ \  / /  | |       | |     __ _| |_| |__  _ __ __ _| |_ _  ___  _ __     
 **	|  __  | |  | |\ \/ /   | |   PAS | |    / _` | | | '_ \| '__/ _` | __| |/ _ \| '_ \    
 **	| |  | | |__| | \  /   _| |_      | |___| (_| | | | |_) | | | (_| | |_| | (_) | | | |   
 **	|_|  |_|_____/   \/   |_____|      \_____\__,_|_|_|_.__/|_|  \__,_|\__|_|\___/|_| |_|   
 **                                 
 **                                                                                      
 **	FILE:		CSHDVIPASCalibration.h
 **	DESCRIPTION:	Declaration of HDVI PAS Calibration
 **	COPYRIGHTS:	(c)2007 www.salland.com                                               
 **
 ***************************************************************************************/

/* Revision History
 * 
 * July 17nd 2007, NC: Created
 *
 * Revision: $Rev: 855 $
 *
 * End revision history */

#include "CSCHDVITaskBase.h"
#include "CSCHDVICalDataset.h"
#include "CSCHDVICalUtilities.h"

#define	WRITE(x,y)	inst()->writeReg(slot(),x,y)
#define	READ(x,y)	inst()->readReg(slot(),x,y)


/**
  * 	\brief	Class for General Calibration isues (boardwise).
  *	
  *	Into this class the general HDVI calibration is performed.
  *	The class does calibration tasks who are not for one particular channel.
  */
class CSHDVIPASCalibration:
	public CSCHDVITaskBase, 
	public CSCHDVICalUtilities
{
 public:
// Construction/destruction
    CSHDVIPASCalibration() {
        ActualHDVICalDataset=new HDVICalDataset();
    }
    ~CSHDVIPASCalibration() {
        delete ActualHDVICalDataset;
    }
    
// Overrided:
    virtual void registerTask()
    {
        // register the task
        Register(
            "PAS Calibration",
            keTSKTYPE_CALIBRATION,
            "00000",
            "001",
            "Calibrate the PAS instruments");
        // Declare target instrument type
        DeclareTargetType(csc::keInstrumentType_HDVI);
    }
   virtual bool test();
      
private:      
   HDVICalDataset * ActualHDVICalDataset;
   
   int DoPASCalibration(csc::UINT32 uiChannel);
   int DoJupterPASCalibration(csc::UINT32 uiChannel);
   
   bool waitForHdviReady(void);
   void WritePasHexCalFactor(int PasChannel, double PasRange, PasCalFactor PasFactor, unsigned long ulHexValue);

   virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual unsigned long getVersion();
};

#endif //      __CSHDVIPASCalibration__H__

