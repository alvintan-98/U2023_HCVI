#pragma once
//Linux Style EOL
#ifndef __HDVI_CSCHDVIVERIFYTASKBASE__H__
#define __HDVI_CSCHDVIVERIFYTASKBASE__H__
/*******************************************************************************************  
 **	 _    _ _______      _______  __      __       _  __ _           _   _                 
 **	| |  | |  __ \ \    / /_   _| \ \    / /      (_)/ _(_)         | | (_)                
 **	| |__| | |  | \ \  / /  | |    \ \  / /__ _ __ _| |_ _  ___ __ _| |_ _  ___  _ __      
 **	|  __  | |  | |\ \/ /   | |     \ \/ / _ \ '__| |  _| |/ __/ _` | __| |/ _ \| '_ \     
 **	| |  | | |__| | \  /   _| |_     \  /  __/ |  | | | | | (_| (_| | |_| | (_) | | | |    
 **	|_|  |_|_____/   \/   |_____|     \/ \___|_|  |_|_| |_|\___\__,_|\__|_|\___/|_| |_|    
 **                                                                                         
 **	FILE:		CSHDVIVerifyTaskBase.h
 **	DESCRIPTION:	Declaration of HDVI Verification TaskBase.
 **	COPYRIGHTS:	(c)2012 www.salland.com                                               
 **
 *******************************************************************************************/
#include "CSCHDVITaskBase.h"

int const MAX_RESISTORS(10);
int const MAX_SLOTS(96); // TODO need rework

class CSCHDVIVerifyTaskBase:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
	CSCHDVIVerifyTaskBase(); 
	~CSCHDVIVerifyTaskBase() {}

private:
	static double Resistor_values[MAX_RESISTORS][MAX_SLOTS]; // Make array of vectors max 96 boards
	static bool resistorMeasured[MAX_SLOTS];

protected:
	bool MeasureResistors(void);	// measure resistors with agilent.
	bool ReadResistorValues(void);	// read resistor values out of the flash.

	void setResistorValue(int slot, unsigned int resistor, double value);
	double getResistorValue(int slot, unsigned int resistor);
	void setResistorValuesValid(int slot, bool valid);
	bool getResistorValuesValid(int slot);

	double dblExpectedResistorValue[9]; // = {62e3, 7.5e3, 1.0e3, 120.0, 6.8, 3.9, 880, 107, 2.5 }
	double dblExpectedSwitchResistance; //  = 0.2
	
	int Resistor_Connection[9];
	CSCDMMInterface * m_meter;
};


#endif //      __HDVI_CSCHDVIVERIFYTASKBASE__H__
