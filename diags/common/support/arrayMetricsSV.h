#ifndef ARRAY_METRICS_SV_H
#define ARRAY_METRICS_SV_H

#include "BasicVars.h"

UTL::FloatS Sum (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray );
UTL::FloatS Sum (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray );
UTL::FloatS Sum (UTL::IntS inPoints, UTL::FloatS1D &inArray );
UTL::IntS Sum (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::IntS1D &inArray );
UTL::IntS Sum (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS1D &inArray );
UTL::IntS Sum (UTL::IntS inPoints, UTL::IntS1D &inArray );

UTL::FloatS Rms (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray );
UTL::FloatS Rms (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray );
UTL::FloatS Rms (UTL::IntS inPoints, UTL::FloatS1D &inArray );

UTL::FloatS MeanSq (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray );
UTL::FloatS MeanSq (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray );
UTL::FloatS MeanSq (UTL::IntS inPoints, UTL::FloatS1D &inArray );

UTL::FloatS Rss (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray );
UTL::FloatS Rss (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray );
UTL::FloatS Rss (UTL::IntS inPoints, UTL::FloatS1D &inArray );

UTL::FloatS Mean (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray );
UTL::FloatS Mean (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray );
UTL::FloatS Mean (UTL::IntS inPoints, UTL::FloatS1D &inArray );

UTL::FloatS Variance (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray );
UTL::FloatS Variance (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray );
UTL::FloatS Variance (UTL::IntS inPoints, UTL::FloatS1D &inArray );

UTL::FloatS MaxVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray );
UTL::FloatS MaxVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray );
UTL::FloatS MaxVal (UTL::IntS inPoints, UTL::FloatS1D &inArray );
UTL::IntS MaxVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::IntS1D &inArray );
UTL::IntS MaxVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS1D &inArray );
UTL::IntS MaxVal (UTL::IntS inPoints, UTL::IntS1D &inArray );

UTL::FloatS Pk2PkVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray );
UTL::FloatS Pk2PkVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray );
UTL::FloatS Pk2PkVal (UTL::IntS inPoints, UTL::FloatS1D &inArray );
UTL::IntS Pk2PkVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::IntS1D &inArray );
UTL::IntS Pk2PkVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS1D &inArray );
UTL::IntS Pk2PkVal (UTL::IntS inPoints, UTL::IntS1D &inArray );


UTL::FloatS MinVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray );
UTL::FloatS MinVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray );
UTL::FloatS MinVal (UTL::IntS inPoints, UTL::FloatS1D &inArray );
UTL::IntS MinVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::IntS1D &inArray );
UTL::IntS MinVal (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS1D &inArray );
UTL::IntS MinVal (UTL::IntS inPoints, UTL::IntS1D &inArray );

UTL::FloatS DotProduct (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray1, UTL::FloatS1D &inArray2);
UTL::FloatS DotProduct (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray1, UTL::FloatS1D &inArray2);
UTL::FloatS DotProduct (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS1D &inArray2);
UTL::IntS DotProduct (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::IntS1D &inArray1, UTL::IntS1D &inArray2);
UTL::IntS DotProduct (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS1D &inArray1, UTL::IntS1D &inArray2);
UTL::IntS DotProduct (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS1D &inArray2);

void LinearFit(UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArrayX, UTL::FloatS1D &inArrayY, UTL::FloatS1D &bestFitMB);
void LinearFit(UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArrayX, UTL::FloatS1D &inArrayY, UTL::FloatS1D &bestFitMB);
void LinearFit(UTL::IntS inPoints, UTL::FloatS1D &inArrayX, UTL::FloatS1D &inArrayY, UTL::FloatS1D &bestFitMB);

UTL::FloatS THD (UTL::IntS inPoints, UTL::IntS fundBin, UTL::IntS numHarms, UTL::FloatS1D &timeArray, bool inDB);

#endif
