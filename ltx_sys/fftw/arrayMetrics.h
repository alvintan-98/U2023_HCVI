/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef ARRAY_METRICS_H
#define ARRAY_METRICS_H
double Sum (int startDex, int stopDex, int stepDex, double *inArray );
double Sum (int startDex, int stopDex, double *inArray );
double Sum (int inPoints, double *inArray );
float Sum (int startDex, int stopDex, int stepDex, float *inArray );
float Sum (int startDex, int stopDex, float *inArray );
float Sum (int inPoints, float *inArray );
int Sum (int startDex, int stopDex, int stepDex, int *inArray );
int Sum (int startDex, int stopDex, int *inArray );
int Sum (int inPoints, int *inArray );

double Rms (int startDex, int stopDex, int stepDex, double *inArray );
double Rms (int startDex, int stopDex, double *inArray );
double Rms (int inPoints, double *inArray );
float Rms (int startDex, int stopDex, int stepDex, float *inArray );
float Rms (int startDex, int stopDex, float *inArray );
float Rms (int inPoints, float *inArray );

double MeanSq (int startDex, int stopDex, int stepDex, double *inArray );
double MeanSq (int startDex, int stopDex, double *inArray );
double MeanSq (int inPoints, double *inArray );
float MeanSq (int startDex, int stopDex, int stepDex, float *inArray );
float MeanSq (int startDex, int stopDex, float *inArray );
float MeanSq (int inPoints, float *inArray );

double Rss (int startDex, int stopDex, int stepDex, double *inArray );
double Rss (int startDex, int stopDex, double *inArray );
double Rss (int inPoints, double *inArray );
float Rss (int startDex, int stopDex, int stepDex, float *inArray );
float Rss (int startDex, int stopDex, float *inArray );
float Rss (int inPoints, float *inArray );

double Mean (int startDex, int stopDex, int stepDex, double *inArray );
double Mean (int startDex, int stopDex, double *inArray );
double Mean (int inPoints, double *inArray );
float Mean (int startDex, int stopDex, int stepDex, float *inArray );
float Mean (int startDex, int stopDex, float *inArray );
float Mean (int inPoints, float *inArray );

double Variance (int startDex, int stopDex, int stepDex, double *inArray );
double Variance (int startDex, int stopDex, double *inArray );
double Variance (int inPoints, double *inArray );
float Variance (int startDex, int stopDex, int stepDex, float *inArray );
float Variance (int startDex, int stopDex, float *inArray );
float Variance (int inPoints, float *inArray );

double MaxVal (int startDex, int stopDex, int stepDex, double *inArray );
double MaxVal (int startDex, int stopDex, double *inArray );
double MaxVal (int inPoints, double *inArray );
float MaxVal (int startDex, int stopDex, int stepDex, float *inArray );
float MaxVal (int startDex, int stopDex, float *inArray );
float MaxVal (int inPoints, float *inArray );
int MaxVal (int startDex, int stopDex, int stepDex, int *inArray );
int MaxVal (int startDex, int stopDex, int *inArray );
int MaxVal (int inPoints, int *inArray );
unsigned int MaxVal (int startDex, int stopDex, int stepDex, unsigned int *inArray );
unsigned int MaxVal (int startDex, int stopDex, unsigned int *inArray );
unsigned int MaxVal (int inPoint, unsigned int *inArray );
unsigned short MaxVal (int startDex, int stopDex, int stepDex, unsigned short *inArray );
unsigned short MaxVal (int startDex, int stopDex, unsigned short *inArray );
unsigned short MaxVal (int inPoint, unsigned short *inArray );

double Pk2PkVal (int startDex, int stopDex, int stepDex, double *inArray );
double Pk2PkVal (int startDex, int stopDex, double *inArray );
double Pk2PkVal (int inPoints, double *inArray );
float Pk2PkVal (int startDex, int stopDex, int stepDex, float *inArray );
float Pk2PkVal (int startDex, int stopDex, float *inArray );
float Pk2PkVal (int inPoints, float *inArray );
int Pk2PkVal (int startDex, int stopDex, int stepDex, int *inArray );
int Pk2PkVal (int startDex, int stopDex, int *inArray );
int Pk2PkVal (int inPoints, int *inArray );


double MinVal (int startDex, int stopDex, int stepDex, double *inArray );
double MinVal (int startDex, int stopDex, double *inArray );
double MinVal (int inPoints, double *inArray );
float MinVal (int startDex, int stopDex, int stepDex, float *inArray );
float MinVal (int startDex, int stopDex, float *inArray );
float MinVal (int inPoints, float *inArray );
int MinVal (int startDex, int stopDex, int stepDex, int *inArray );
int MinVal (int startDex, int stopDex, int *inArray );
int MinVal (int inPoints, int *inArray );
unsigned int MinVal (int startDex, int stopDex, int stepDex, unsigned int *inArray );
unsigned int MinVal (int startDex, int stopDex, unsigned int *inArray );
unsigned int MinVal (int inPoint, unsigned int *inArray );
unsigned short MinVal (int startDex, int stopDex, int stepDex, unsigned short *inArray );
unsigned short MinVal (int startDex, int stopDex, unsigned short *inArray );
unsigned short MinVal (int inPoint, unsigned short *inArray );

double DotProduct (int startDex, int stopDex, int stepDex, double *inArray1, double *inArray2);
double DotProduct (int startDex, int stopDex, double *inArray1, double *inArray2);
double DotProduct (int inPoints, double *inArray1, double *inArray2);
float DotProduct (int startDex, int stopDex, int stepDex, float *inArray1, float *inArray2);
float DotProduct (int startDex, int stopDex, float *inArray1, float *inArray2);
float DotProduct (int inPoints, float *inArray1, float *inArray2);
int DotProduct (int startDex, int stopDex, int stepDex, int *inArray1, int *inArray2);
int DotProduct (int startDex, int stopDex, int *inArray1, int *inArray2);
int DotProduct (int inPoints, int *inArray1, int *inArray2);

double ErrorVectorMagnitudeIQ (int startDex, int stopDex, int osf, double *inArrayI, double *inArrayQ, double *refArrayI, double *refArrayQ);
double ErrorVectorMagnitudeIQ (int inPoints, int osf, double *inArrayI, double *inArrayQ, double *refArrayI, double *refArrayQ);
float ErrorVectorMagnitudeIQ (int startDex, int stopDex, int osf, float *inArrayI, float *inArrayQ, float *refArrayI, float *refArrayQ);
float ErrorVectorMagnitudeIQ (int inPoints, int osf, float *inArrayI, float *inArrayQ, float *refArrayI, float *refArrayQ);

void LinearFit(int startDex, int stopDex, int stepDex, double *inArrayX, double *inArrayY, double *bestFitMB);
void LinearFit(int startDex, int stopDex, double *inArrayX, double *inArrayY, double *bestFitMB);
void LinearFit(int inPoints, double *inArrayX, double *inArrayY, double *bestFitMB);
void LinearFit(int startDex, int stopDex, int stepDex, float *inArrayX, float *inArrayY, float *bestFitMB);
void LinearFit(int startDex, int stopDex, float *inArrayX, float *inArrayY, float *bestFitMB);
void LinearFit(int inPoints, float *inArrayX, float *inArrayY, float *bestFitMB);

void EyeDiagramXdata (int startDex, int stopDex, int samplesPerSymbol, int numSymbols, double *outArray);
void EyeDiagramXdata (int numPoints, int samplesPerSymbol, int numSymbols, double *outArray);
void EyeDiagramXdata (int startDex, int stopDex, int samplesPerSymbol, int numSymbols, float *outArray);
void EyeDiagramXdata (int numPoints, int samplesPerSymbol, int numSymbols, float *outArray);
void EyeDiagramXdata (int startDex, int stopDex, int samplesPerSymbol, int numSymbols, int *outArray);
void EyeDiagramXdata (int numPoints, int samplesPerSymbol, int numSymbols, int *outArray);

double THD (int inPoints, int fundBin, int numHarms, double *timeArray, bool inDB);
float THD (int inPoints, int fundBin, int numHarms, float *timeArray, bool inDB);

#endif
