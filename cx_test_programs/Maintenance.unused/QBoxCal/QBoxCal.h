/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "../../Source/Core/MathLib/MathLib.h"

extern double QBoxFreqs[1000];
extern int numQBoxFreqs;
extern char *qPorts[3];
extern char *qPath[4];
extern BOOL runStatus;
 
QBOX_PATH getPath(const char * modeStr);
QBOX_PORT getPort(int port);

struct s_qBoxCals 
{
    double	sourceFactor;
	double	measureFactors[4];
	double	couplerFactors[4];
};

typedef struct s_qBoxPortCals 
{
    double  frequency;
    s_qBoxCals ports[3];
} s_qBoxPortCals;


extern s_qBoxPortCals qBoxCalFactors[100];

struct s_qBoxTerms 
{
    complex	e00;
	complex e10e01;
	complex e11;
};

typedef struct s_qBoxErrorTerms 
{
    double  frequency;
    s_qBoxTerms ports[3];
} s_qBoxErrorTerms;
extern s_qBoxErrorTerms qBoxErrorTerms[100];

extern "C" TESTAPP_API CCV_STATE MeasureCalibrationParams(QBOX_PORT qBoxPort,RF16_PORT rfPort ); 
extern "C" TESTAPP_API CCV_STATE ReturnLossCalibrationParams(QBOX_PORT qBoxPort); 
extern "C" TESTAPP_API CCV_STATE SourceCalibrationParams(QBOX_PORT qBoxPort,RF16_PORT rfPort); 

extern "C" TESTAPP_API CCV_STATE SourceCalibration(); 
extern "C" TESTAPP_API CCV_STATE ReturnLossCalibration() ;
extern "C" TESTAPP_API CCV_STATE MeasureCalibration() ;
