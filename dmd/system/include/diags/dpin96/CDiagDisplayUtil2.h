
//*****************************************************************************
//
// Revision Information
//
// $Revision: 3 $
// $Date: 2/28/03 4:27p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CDiagDisplayUtil2.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2005
//
// Version:       1.0
//
// Date:          Aug 24, 2005
//
// Author:        B. White
//
// Description:   This header contains the declarations for the class
//                CSCDiagDisplayUtil2, and is for use with SPE controller
//                rev 2.
//
//
//_____________________________________________________________________________
//


#ifndef  CSCDiagDisplayUtil2_h
#define  CSCDiagDisplayUtil2_h



#include "CSCBasicTypes.h"
#include "RegisterDescriptor.h"
#include "CDiagUtil3.h"



class CSCDiagDisplayUtil2 {
   public:


   //##ModelId=3EDD2897032D
      CSCDiagDisplayUtil2();

      typedef void (*DataLoggerFunc)( std::stringstream& logStream, int logType );

      static void logOutPut ( std::stringstream& logStream, int logLevel = keDCLOG_ALL, int flags = 0 );


   //##ModelId=4123AAF6009A
      static int compareDcData2(int id,
                                     int slot,
                                     std::string regName,
                                     STI_UNITS unit,
                                     double expectData,
                                     double actualData,
                                     double highGB,
                                     double lowGB,
                                     double offsetAdj,
                                     double rngError,
                                     int &hdrflag,
                                     int calVal,
                                     CTaskBase *DCInterface,
				     unsigned flag = 0,
				     unsigned gbflag = 0 );

      static int compareDcData2(int id,
                                     int ch,
                                     std::string regName,
                                     STI_UNITS unit,
                                     double expectData,
                                     double actualData,
                                     double highGB,
                                     double lowGB,
                                     double offsetAdj,
                                     double rngError,
                                     int &hdrflag,
                                     CSC::Diag::teUseCalValues calVal,
                                     CTaskBase *DCInterface);

      static int compareDPRegData( int id,
		                               	  RegisterDescriptor   reg,
                                          std::string regName,
                                          csc::UINT32 write_data,
                                          csc::UINT32 expect_data,
                                          csc::UINT32 actual_data,
                                          int &hdrflag,
                                          CTaskBase *DCInterface,
										  int ch = TR_NO_INT);

      static int compareTempData(int id,
			                      int ch,
			                      std::string regName,
                                  STI_UNITS unit,
                                  double expectData,
                                  double actualData,
				  double highGB,
				  double lowGB,
                                  double lowLimit,
                                  double hiLimit,
                                  CTaskBase *DCInterface,
				  unsigned gbflag = 0 );


   //##ModelId=3EDD2897039B
      ~CSCDiagDisplayUtil2();

 private:

      static std::string& limitValue ( std::string& strVal, double value,
				       double maxVal, int precision );
};


#endif   //CSCDiagDisplayUtil2_h


