#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsDiagSiteCtrl.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:
//
//    Description:
//
//--------------------------------------------------------------------------------------------------------------

#ifndef __CSCDPS_DIAG_SET_GET_H__
#define __CSCDPS_DIAG_SET_GET_H__


#include "CSCDpsDiagBaseClass.h"

namespace CSC {
    namespace Diag {
	namespace Dps16 {


	    class CSCDpsDiagSetGet : public CSCDpsDiagBaseClass {
	    public:
		CSCDpsDiagSetGet (  const std::string& configuration,
				    int                slot,
				    CTaskBase         *dcInterface = 0,
				    CSCDPS16CardImp   *dps16CardImp  = 0);


		~CSCDpsDiagSetGet ( );

		void resetInstrument ( );

		void loadSysInitResource( );

		void getDpssTolookAt (  std::vector<int>& dpsToLookAt,
					bool              expandGangedDps );

		void getDpsMeasureParams ( const std::vector<int>&    dpsToLookAt,
					   std::vector<double>& dpsFilter,
					   std::vector<double>& delay,
					   std::vector<double>& sampleInterval,
					   std::vector<int>&    location,
					   std::vector<int>&    numberOfSample );

		void dumpDpsMeasureParams ( const std::vector<int>& dpsToLookAt,
					    std::ostream&           oStream = std::cout );

		void getConfiguration( csc::UINT32& configuration );

		void getSiteMask ( unsigned int& siteMask );

		void setSiteMask ( unsigned int siteMask );

		void getDpsVoltage ( const std::vector<int>&  dpsToLookAt,
				     std::vector<double>&     dpsVoltage );

		void getDpsVoltage ( const std::vector<int>&   dpsToLookAt,
				     std::vector<std::string>& strDpsVoltage );

		void setVForce ( const std::vector<int>& dpsToSet,
				 double                  dpsVoltage );

		void getDpsClamps( const std::vector<int>&  dpsToLookAt,
				   std::vector<double>&     dpsClamps);

		void getDpsClamps( const std::vector<int>&   dpsToLookAt,
				   std::vector<std::string>& strDpsClamps);

		void setIClamp ( const std::vector<int>& dpsToSet,
				 double                  iClamp );

		void getIrange( const std::vector<int>& dpsToLookAt,
				std::vector<double>&    irange );

		void getIrange( const std::vector<int>&   dpsToLookAt,
				std::vector<std::string>& strIrange );
		void setIRange ( const std::vector<int>& dpsToSet,
				 dps16::IRangeHexCode    iRange );

		void getMeasureSource ( const std::vector<int>&  dpsToLookAt,
					std::vector<std::string>& msrSrc);
		void getDpsOutputConnectedStatus ( const std::vector<int>&  dpsToLookAt,
						   std::vector<bool>&       outputConnected );

		void dumpDpsState ( std::ostream& oStream = std::cout  );

		teDiagResult runTest(void);

	    private:
		void createSiteMask (  const std::vector<int>& dpsToLookAt,
				       unsigned int&           siteMask );

		void restoreSiteMask ( const std::vector<int>& dpsToLookAt );

		void setSiteMask ( const std::vector<int>& dpsToLookAt );

	    private:

		unsigned int m_savedSiteMask;
	    };


	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif // __CSCDPS_DIAG_SET_GET_H__
