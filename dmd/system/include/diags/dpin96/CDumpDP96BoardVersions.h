#pragma once
//*****************************************************************************
//
// Revision Information
//
// $Revision:1 $
// $Date: 1/1/04 8:15a $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CAdcMeasureDiag.h $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2004
//
// Version:       1.0
//
// Date:          Apr, 29, 2004
//
// Author:        KLadwig
//
// Description:  
//                                        
//             
//_____________________________________________________________________________
//
// CDumpDP96BoardVersions

#ifndef CDumpDP96BoardVersions_h
#define CDumpDP96BoardVersions_h


#include "CDiagBaseClass.h"


//##ModelId=4096C4170052
class CSCDumpDP96BoardVersions  : public CSCDiagBaseClass
{
public:
	
	//##ModelId=4096C4190308
	CSCDumpDP96BoardVersions(std::string &configuration, std::string &slot, CTaskBase *DCInterface);
	
	//##ModelId=4096C4190330
	~CSCDumpDP96BoardVersions( void );
	
	//##ModelId=4096C419033A
	void registerTest(void);
	//##ModelId=4096C419034E
	int runTest(void);
	//##ModelId=4096C4190362
	void loadResourceMap(void) {}
	//##ModelId=4096C4190376
	void calibrate(csc::UINT32 slot) {}

	
	//##ModelId=4096C41901F0
	CSCDPIN96CardImp *p_srv;
	
private:
	
	
	//##ModelId=4096C419020E
	CSCTHConfigMap *p_THConfig;
	//    CSCDP96Type *p_DP96Type;
	
	//##ModelId=4096C4190236
	CSCMessageDriverInterface * p_MsgIf ;

	//##ModelId=4096C4190286
	csc::UINT32 p_slot;
	
	//##ModelId=4096C41902E0
	csc::UINT32 p_currentBoard;
	
	CTaskBase* m_dcInterface;
	
};
#endif   //CDumpDP96BoardVersions_h


