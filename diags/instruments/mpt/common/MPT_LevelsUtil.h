#pragma once

/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////
// Module: MPT_LevelsUtil.h
//
// Purpose: Search and other utility functions for comparator and differential 
// cheker/cal/verify
//
// History:
//   04/09/2013 Ravi Mirakhur - Created
//
//////////////////////////////////////////////////////////////////////////
//Desing document reference : 
//MPT Comparator Ck/Cal/Vrf
//Design Document
//Part Number: <924-xxxx-xx>
//Author: Nat Greco
//////////////////////////////////////////////////////////////////////////

#include <map>


// Forward declarations of classes and typedefs used in the header file.  The
// idea is to avoid dependencies on other header files whenever possible.

class utl_IPinML;

// Utility functions

class MPTLevelsUtil
{
	public:

		enum CVSTATUS {
			LOW,              // all pins CV is lower than reference voltage  
			HIGH,             // all pins CV is higher than reference voltage
			MIXED             // In all CV for some pins is low and some high
		};


// enumerator for different driver levels 
		enum LevelType {
			VIH,						// vih
			VIL,						// vil
			VTT,						// vtt = (vil+vih)/2
			AN_IN,					// analog in for refernce
			CV							//comparator voltage
	
	};

	typedef std::map <int, double> CvResults ; // pin and value 
// Methods 
//
//
	 void set_pinConfiguration(const utl_IPinML& pins,int wrData);

   void ComparatorEnable(const utl_IPinML& iPins);
	 bool SetDriverLevels(const utl_IPinML& iPins,LevelType LT,double value);
	 void SetDAC(const utl_IPinML iPins, double forceVal);



// virtual destructor
virtual ~MPTLevelsUtil();

// getInstance for siingleton
static MPTLevelsUtil *getInstance();


	private:
		// Disallow copies, and allow only the getInstance member function to
		// create the singleton instance.
		MPTLevelsUtil()  {};
		MPTLevelsUtil(const MPTLevelsUtil&);
		MPTLevelsUtil & operator=(const MPTLevelsUtil&);

};


