//*******************************************************************
//
// Revision Information:
// $Revision:$
// $Date:$
// $Author: $
//
//*******************************************************************
//
//	$Workfile: CSCDPIN96Features.h$
//
//-------------------------------------------------------------------
//
// Copyright (C) 2004 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	2007-JAN-08
//
// Author: Ben White
//
// Description: A single class where callers can query presence of level
// of various features on the DPIN96 board.
//              
// 
//******************************************************************


#ifndef __CSCDPIN96FEATURES_H__
#define __CSCDPIN96FEATURES_H__

#include <string>


const unsigned int VMEM_DEPTH_16MILLION = 16*1024*1024;
const unsigned int VMEM_DEPTH_32MILLION = 32*1024*1024;
const unsigned int VMEM_DEPTH_64MILLION = 64*1024*1024;

class CSCDPIN96CardImp;


class CSCDPIN96Features
{
public:
	CSCDPIN96Features( CSCDPIN96CardImp &pDpin96);
   ~CSCDPIN96Features();

   // Here are the functions that query various DPIN96 features & attributes.
   const std::string& getSerialNumber() const;

   unsigned int getNumPowerSupplies() const;
   unsigned int getVectorMemoryDepth() const;

   double getProperExpectedVoltage(int psupply) const;
   void isDD109632Dash10() const ;


   double getADCMeasMaxAllowance( ) const;
   bool  getisDD109632Dash10() const;
   bool getisGoodADC() const;
   double getAdcRes() const;
   double getVmid() const;
//////////////////////////////////////////////////////////////////////////

private:  // private data member

    CSCDPIN96CardImp  &m_dpin96;
    // Firmware version numbers.
    unsigned int m_BI_fw_rev;
    unsigned int m_IC_fw_rev;
    unsigned int m_VMC_fw_rev;

    double            m_AdcRes;
    double            m_Vmid;
    bool              m_isGoodADC;
    bool              m_isDD109632Dash10;

	// Disallow copies of any kind.
	CSCDPIN96Features(const CSCDPIN96Features&);
	CSCDPIN96Features &operator=(const CSCDPIN96Features&);
};

#endif   // __CSCDPIN96FEATURES_H__
