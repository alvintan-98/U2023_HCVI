//*******************************************************************
//
// Revision Information:
// $Revision:$
// $Date:$
// $Author: $
//
//*******************************************************************
//
//	$Workfile: CSCDPIN96Features.cpp$
//
//-------------------------------------------------------------------
//
// Copyright (C) 2004 Credence Systems Corporation
//
// Version: 1.0
// 
// Date:	2007-JAN-08
//
// Author: Mwangi Kanyi
//
// Description: A single class where callers can query presence of level
// of various features on the DPIN96 board.
//              
// 
//**********************************************************************

#include "DPIN96CardImp.h"
#ifdef DIAMOND_LINUX
	#include <unistd.h>
#endif

#ifdef CSC_BENCHMARK_EN
#include "CSCTracer.h"
CSCTracer wrtVilTracer( "write_vil_tracer" );
#endif

using namespace std;
using namespace CSC::DMD;
using namespace LTXC;

// Constructor to setup DPIN96CardImp pointer
CSCDPIN96Features::CSCDPIN96Features( CSCDPIN96CardImp &pDpin96 ): //, unsigned int mod,  unsigned int slot ) :
   m_dpin96(pDpin96),
   m_BI_fw_rev(0),
   m_IC_fw_rev(0),
   m_VMC_fw_rev(0),
   m_AdcRes( 0.0 ),
   m_Vmid( 0.0 ),
   m_isGoodADC(TRUE),
   m_isDD109632Dash10(false)
{
    // convert ADC_code (UINT16) to Voltage 
    int rev(m_dpin96.hwVersion());
	if (rev < 0 || rev > 99) m_isGoodADC = false;
    if (!m_dpin96.is16MegType() && (rev >= 10)) {
		m_isDD109632Dash10 = true;
		m_AdcRes = (15.0 / 0xFFFF);
		m_Vmid = +2.25;
		return;
	}
	//DD 1096-16 671-5450-xxYY has -2.5V to 7.5V range
	// and 32Meg rev[0..9], [60..69]
	m_AdcRes = (10.0 / 0xFFFF);
	m_Vmid = +2.5; //board version 0..9 uses -2.5V to 7.5V range
}

// destructor
CSCDPIN96Features::~CSCDPIN96Features()
{
}

const std::string& CSCDPIN96Features::getSerialNumber() const
{
	return m_dpin96.getInstrInfo().getId().serialNum();
}

// DPIN96 16M Boards have part number 671-5450-xxYYY
// DD10963 32M Boards have part number 671-7419-xxYYY. 
unsigned int
CSCDPIN96Features::getNumPowerSupplies( ) const
{
    if (m_dpin96.is16MegType()) return 16;
	return 13;
}

// DPIN96 16M Boards have part number 671-5450-xxYYY
// DD10963 32M Boards have part number 671-7419-xxYYY. 
unsigned int
CSCDPIN96Features::getVectorMemoryDepth( ) const 
{
    if (m_dpin96.is16MegType())    return VMEM_DEPTH_16MILLION;
	if (m_dpin96.hwVersion() < 50) return VMEM_DEPTH_32MILLION;
    return VMEM_DEPTH_64MILLION;
}

////////////////////////////////////////////////////////////////////////////////
// 
// ::GetProperExpectedVoltage( )
//
// Description: this function returns 9.0 or 10.5 depending on DPin96 board part 
// number (more precisely - dash number) according the following logic:
//
//  DD1096-16Meg version
//  dash numbers:      return value:
//    00 - 10              9.0 V    -9.0 V
//    11 - 19             10.5 V    -9.0 V
//    20 - 23              9.0 V    -9.0 V
//    24 - 29             10.5 V    -9.0 V
//    30 - 49              9.0 V    -9.0 V
//    50 - 99             10.5 V    -9.0 V
//
//  DD1096-32Meg version
//    00 - 09             10.5 V    -9.0 V
//    10 - 12              2.5 V    -7.0 V
//    13 - 49              2.0 V    -7.0 V
//
//  DD1096-64Meg version
//    50 - 99              2.0 V    -7.0 V
//
// Arguments:
//    INPUT:   psupply 1 or 10 expected
//
//    OUTPUT:  double
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////

double 
CSCDPIN96Features::getProperExpectedVoltage( int psupply ) const
{
    // extract dash number (expected to be like 671-5450-xxYYY)
    // we are interested in that 'xx' part, which is 2-digit dash number
    // We would choose safer way and look for digits right after last dash
    // in the part number string

    int rev(m_dpin96.hwVersion());
    if (m_dpin96.is16MegType()) { //DD1096-16 has part number 671-5450-xxYYY
		if ((rev >= 20 && rev < 24) || // for {20..23}
			(rev <= 10)             || // and {0..10}
			(rev >= 30 && rev < 50)) // and {30..49}
			return 9.0;			// return 9.0V
		// for {11..19}, {24..29}, {50..99} return 10.5
    }
	else { //DD1096-32 / DD1096-64 has part number 671-7419-xxYYY
		if (rev >= 10) {
			if( psupply == 10 ) return -7.0;
			if ( psupply == 1 ) {
				if (rev <= 12) //671-7419-10 to 671-7419-12
					return 2.5;
				else
					return 2.0;
			}
		}
	}
    //default to 10.5V or -9.0V
    if      ( psupply == 1 )  return 10.5;
	else if ( psupply == 10 ) return -9.0;
	return 0;
}

 
double CSCDPIN96Features::getADCMeasMaxAllowance( ) const
{

    if ( getisDD109632Dash10() )
	    return dpin96::DD10963_DASH1x_ADC_Meas_Max_Allowance;

	return dpin96::ADC_Meas_Max_Allowance;
}

bool CSCDPIN96Features::getisDD109632Dash10() const
{
    return m_isDD109632Dash10;
}

bool CSCDPIN96Features::getisGoodADC() const
{
  return m_isGoodADC ;
}

double CSCDPIN96Features::getAdcRes() const
{
    return m_AdcRes;
}

double CSCDPIN96Features::getVmid() const
{
    return m_Vmid;
}


