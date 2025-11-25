

// ****************************** Unison ***************************************
//
// 		UnitModifier.h
//
// 		Macros for handling units
//
// ****************************** Unison ***************************************

#ifndef UNIT_MODIFIER_H
#define UNIT_MODIFIER_H

//---------------------------------------------------------------------------
// User Multipliers
//---------------------------------------------------------------------------


#ifndef		USE_UNIT_MODIFIERS

//	Amps
#define		 A		
#define		 mA		*1e-3
#define		 uA		*1e-6
#define		 nA		*1e-9
#define		 pA		*1e-12
#define		 fA		*1e-15

//	Volts
#define		 V		
#define		 kV		*1e3
#define		 mV		*1e-3
#define		 uV		*1e-6
#define		 nV		*1e-9
#define		 pV		*1e-12
#define		 fV		*1e-15

//	Watts
#define		 W		
#define		 mW  	*1e-3
#define		 uW  	*1e-6

//	seconds
#define		 sec	
#define		 msec	*1e-3
#define		 usec	*1e-6
#define		 nsec	*1e-9
#define		 psec	*1e-12
#define		 fsec	*1e-15

//	Hertz
#define		 Hz		
#define		 kHz	*1e3
#define		 MHz	*1e6
#define		 GHz	*1e9

//	deciBels
#define		 dBm	
#define		 dB		

//	Ohms
#define		 Ohm	
#define		 kOhm	*1e3
#define		 MOhm	*1e6
#define		 GOhm	*1e9
#define		 TOhm	*1e12

//	Farads
#define		 F		
#define		 mF		*1e-3
#define		 uF		*1e-6
#define		 nF		*1e-9
#define		 pF		*1e-12

//	Henries
#define		 H		
#define		 mH		*1e-3
#define		 uH		*1e-6
#define		 nH		*1e-9

//	Degrees
#define		 deg	
#define		 mdeg	*1e-3

//	Radians
#define		 rad	
#define		 mrad	*1e-3

//	Misc
#define		 ppm	*1e-6
#define		 rpm	
#define		 UI	

#endif		//	USE_UNIT_MODIFIERS


#endif		/* #ifndef UNIT_MODIFIER_H */

