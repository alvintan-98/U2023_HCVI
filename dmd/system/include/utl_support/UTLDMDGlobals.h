#ifndef UTL_DMD_GLOBALS_H
#define UTL_DMD_GLOBALS_H
// globals needed for the DMD wrapper for UTL/UOD

char const *const UTL_DMD_HWTYPE_AWGMW     			= "AWGMW";
//char const *const UTL_DMD_HWTYPE_BPM_BUS   		= "BPM_BUS";
//char const *const UTL_DMD_HWTYPE_BPM_STAR  		= "BPM_STAR";
char const *const UTL_DMD_HWTYPE_DD1096_16 			= "DD1096_16";
char const *const UTL_DMD_HWTYPE_DD1096_32 			= "DD1096_32";
char const *const UTL_DMD_HWTYPE_DD1096_64 			= "DD1096_64";
char const *const UTL_DMD_DIGITAL_TYPE_DD1096       = "D96";
char const *const UTL_DMD_HWTYPE_DIBUCBIT  			= "DIBUCBIT";
char const *const UTL_DMD_HWTYPE_DIBUP5V   			= "DIBUP5V";
char const *const UTL_DMD_HWTYPE_DIBUN5V   			= "DIBUN5V";
char const *const UTL_DMD_HWTYPE_DIBUR5V   			= "DIBUR5V";
char const *const UTL_DMD_HWTYPE_DIBUP12V  			= "DIBUP12V";
char const *const UTL_DMD_HWTYPE_DIBUF24V  			= "DIBUF24V";
char const *const UTL_DMD_HWTYPE_DIBUSPI   			= "DIBUSPI";
char const *const UTL_DMD_HWTYPE_DIBUI2C   			= "DIBUI2C";
char const *const UTL_DMD_HWTYPE_DIBUCAL   			= "DIBUCAL";
char const *const UTL_DMD_HWTYPE_DIBUSYSTRIGIN   	= "SYSTRIGIN";
char const *const UTL_DMD_HWTYPE_DIBUSYSTRIGOUT   	= "SYSTRIGOUT";
char const *const UTL_DMD_HWTYPE_DIGMW     			= "DIGMW";
char const *const UTL_DMD_HWTYPE_DPS16     			= "DPS16";
char const *const UTL_DMD_HWTYPE_HDVI      			= "HDVI";
char const *const UTL_DMD_HWTYPE_VIS16     			= "VIS16";
char const *const UTL_DMD_HWTYPE_VI1     			= "VI1";

char const *const UTL_DMD_CHDESIG_DP 		= "DP";
char const *const UTL_DMD_CHDESIG_VI 		= "VI";
char const *const UTL_DMD_CHDESIG_CBIT 		= "CBIT";
char const *const UTL_DMD_CHDESIG_SYS_CBIT 	= "SYS_CBIT";
char const *const UTL_DMD_CHDESIG_GND 		= "GND";
char const *const UTL_DMD_CHDESIG_TMU 		= "TMU";
char const *const UTL_DMD_CHDESIG_SYNC 		= "SYNC";
char const *const UTL_DMD_CHDESIG_P5 		= "P5V";
char const *const UTL_DMD_CHDESIG_P12 		= "P12V";
char const *const UTL_DMD_CHDESIG_P15 		= "P15V";
char const *const UTL_DMD_CHDESIG_R5 		= "R5V";
char const *const UTL_DMD_CHDESIG_F24 		= "F24V";
char const *const UTL_DMD_CHDESIG_N5 		= "N5V";
char const *const UTL_DMD_CHDESIG_N15 		= "N15V";
char const *const UTL_DMD_CHDESIG_CAL 		= "CAL";
char const *const UTL_DMD_CHDESIG_SPI 		= "SPI";
char const *const UTL_DMD_CHDESIG_I2C 		= "I2C";
char const *const UTL_DMD_CHDESIG_IN 		= "SYSTRIGIN"; 
char const *const UTL_DMD_CHDESIG_OUT 		= "SYSTRIGOUT";
char const *const UTL_DMD_CHDESIG_AWG 		= "AWG";
char const *const UTL_DMD_CHDESIG_DIG 		= "DIG";



int const MAX_SLOTS_DMD(9);
int const MAX_CHANNELS_PER_BOARD_AWGMW(8); // 4 AWGs * 2 High/Low sides
int const MAX_CHANNELS_PER_BOARD_DD1096_16(96);
int const MAX_CHANNELS_PER_BOARD_DD1096_32(96);
int const MAX_CHANNELS_PER_BOARD_DD1096_64(96);
int const MAX_CHANNELS_PER_BOARD_DIBUCBIT(64);
int const MAX_CHANNELS_PER_BOARD_DIBUP5V(1);
int const MAX_CHANNELS_PER_BOARD_DIBUN5V(1);
int const MAX_CHANNELS_PER_BOARD_DIBUR5V(1);
int const MAX_CHANNELS_PER_BOARD_DIBUP12V(1);
int const MAX_CHANNELS_PER_BOARD_DIBUF24V(1);
int const MAX_CHANNELS_PER_BOARD_DIBUSPI(1);
int const MAX_CHANNELS_PER_BOARD_DIBUI2C(1);
int const MAX_CHANNELS_PER_BOARD_DIBUCAL(1);
int const MAX_CHANNELS_PER_BOARD_DIBUSYSTRIGIN(8);
int const MAX_CHANNELS_PER_BOARD_DIBUSYSTRIGOUT(8);
int const MAX_CHANNELS_PER_BOARD_DIGMW(8); // 4 DIGs * 2 High/Low sides
int const MAX_CHANNELS_PER_BOARD_DPS16(16);
int const MAX_CHANNELS_PER_BOARD_HDVI(72);
int const MAX_CHANNELS_PER_BOARD_VIS16(16);
#endif
