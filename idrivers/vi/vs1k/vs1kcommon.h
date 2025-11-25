#pragma once
////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Henry Benson
// VS1K driver
////////////////////////////////////////////////////////////////////////////////


// Common definitions:
const	unsigned	int	VS1K_MAX_BOARDS		=	8;	  //Max number of VS1Ks in a system
const	unsigned	int	VS1K_NUM_CHANNELS	=	8;	  //Number of channels on each VS1K board
const	unsigned	int	VS1K_MAX_CHANNELS	=	(VS1K_MAX_BOARDS*VS1K_NUM_CHANNELS);	 //Total # of channels in system
const	unsigned	int	VS1K_MAX_CHANNEL_NUM	=	512;  //Max channel number in system

const	unsigned	int	VS1K_MIN_SAMPLES	=	1;	
const	unsigned	int	VS1K_MAX_SAMPLES	=	1023;	

const	double	VS1K_MIN_VOLTAGE_DIAG		=	-5.0;	
const	double	VS1K_MIN_VOLTAGE			=	0.0;	
const	double	VS1K_MAX_VOLTAGE			=	1000.0;	

const	double	VS1K_MIN_BANDWIDTH			=	200.0;	
const	double	VS1K_MAX_BANDWIDTH			=	1600.0;	

const	double	VS1K_MIN_IRANGE				=	20.0e-6;	
const	double	VS1K_MAX_IRANGE				=	20.0e-3;	

const	double	VS1K_INIT_VFORCE			=	0.0;	
const	double	VS1K_INIT_VRANGE			=	100.0;	
const	double	VS1K_INIT_MVRANGE			=	1000.0;	
const	double	VS1K_INIT_MIRANGE			=	20.0e-6;	

