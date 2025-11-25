#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsCalHardware.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     Tom Chang
//
//    Description:      The header file of class  CSCDpsCalHardware.cpp. This file
//                               calibrates the force voltage capability of the DPS.  This is a 
//                               hardware calibration, in the sense that it "changes" the hardware
//                               state via the CAL dacs. The final calibration values are also stored
//                               in the cal eeprom.  
//--------------------------------------------------------------------------------------------------------------

#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSCALHARDWARE_H_HEADER_INCLUDED_BFE95DC5
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSCALHARDWARE_H_HEADER_INCLUDED_BFE95DC5

#include <cstring>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <vector>
#include <fstream>                           //    file stream
#include "CSCBasicTypes.h"
#include <sys/stat.h>                        //    for mkdir()
#include <sys/types.h>                       //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include "CSCRM_ResMap.h"                    //    CSCRM_ResMap class
#include "CSCRM_SigSiteMap.h"                //    CSCRM_SigSiteMap class
#include "CSCRM_ResourceInfo.h"              //    CSCRM_ResourceInfo clas
#include "CSCRM_ServicesResMapInterfaceImpl.h" //   CSCRM_ServicesResMapIn
#include "CInstrumentManager.h"              //    CSCInstrumentManager cl
#include "CSCDpsDiagBaseClass.h"
#include "CInstrumentType.h"
#include "DPS16Type.h"
#include "OutputImpl.h"
#include "CSCMessageDriverInterface.h"
#include "CInstrumentException.h"
//#include "idTranslations.h"                  //    ID translations
#include "DPSManager.h"
#include "CDiagControl.h"


class CTaskBase;

namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    //##ModelId=419507C4026A
	    class CSCDpsCalHardware : public CSC::Diag::Dps16::CSCDpsDiagBaseClass 
		{                                                   
		public:
		    //##ModelId=40BE827A00ED
		    CSCDpsCalHardware( const string &configuration,
				      int           slot,
				       CTaskBase*    dcInterface ); 

		    //##ModelId=40BE827A00F7
		    ~CSCDpsCalHardware();

		    //##ModelId=419507C702AC
		    teDiagResult runTest(void);

		    //##ModelId=419507C702B4
		    void verify(void);

		    //##ModelId=419507C702C9
		    double findMax( int numElements, double reference, double *&data);

		    //##ModelId=40BE827A012B
		    void loadCalValToEEPROM(csc::UINT32 slot);

		    //##ModelId=40BE827A013D
		    void readCalEEPROM(csc::UINT32 slot);


		    //##ModelId=40BE827A00DB
		    teDiagResult m_diagStatus;

		protected:

		    void initForAtestRun ( DpsMeasureParameter& msrParam );

		    void cleanup ( );

		    void initGainAndOffsetTable ( );

		    void setUpMeasureParams ( DpsMeasureParameter& msrParam );

		    void calibrateOffset ( DpsMeasureParameter& msrParam );

		    void getMaxDpsOffsets ( std::vector<double>& measuredOffsets,
					    int intOffset,
					    DpsMeasureParameter& msrParam);

		    void checkIfOffsetCanBeCalibrated ( std::vector<double>& measuredLowOffsetV,
							std::vector<double>& measuredHighOffsetV,
							std::vector<bool>&   dpsCanBeCalibrated,
							DpsMeasureParameter& msrParam);

		    void calibrateTheOffsetOfAdps ( int dpsNum, DpsMeasureParameter& msrParam );

		    void calibrateGain ( DpsMeasureParameter& msrParam );

		    void checkForSlopeOfOne ( DpsMeasureParameter& msrParam,
					      double vPt1, double vPt2 );

		    //##ModelId=419507C702D5
		    void measureSlope(double v1, double v2, std::vector<double>& slope,
				      DpsMeasureParameter& msrParam );

		    //##ModelId=419507C702E6
		    void forceAndMeasureVoltage(std::vector<double>& offset, double vRef,
						DpsMeasureParameter& msrParam );

		    bool calculateGain (std::vector<csc::UINT08>& gain1,
					std::vector<csc::UINT08>& gain2,
					std::vector<double>&  slope1,
					std::vector<double>&  slope2 );

		    void sendGainAndOffsetToHdw ( std::vector<csc::UINT08>& gain,
						  std::vector<csc::UINT08>& offset );

		    void sendGainAndOffsetToHdw ( csc::UINT08 gain, csc::UINT08 offset );

		    void sendGainToHdw ( int dpsNum, csc::UINT08 gain );

		    void sendOffsetToHdw ( int dpsNum, csc::UINT08 offset );

		    void displayCalResult ( );

		    void checkIfCanBeCalibrated ( DpsMeasureParameter& msrParam );

		private:
		    std::vector<csc::UINT08> m_VforceGain;
		    std::vector<csc::UINT08> m_VforceOffset;

		};  

	} // name space Dps
    } // name space Diag
} // namespace CSC

#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCalHARDWARE_H_HEADER_INCLUDED_BFE95DC5 */
