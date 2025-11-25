#include "DiagCommonSupport.h"

FloatS Sum (IntS startDex, IntS stopDex, IntS stepDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Sum(start,stop,step,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Sum (IntS startDex, IntS stopDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Sum(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Sum (IntS inPoints, FloatS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Sum(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
IntS Sum (IntS startDex, IntS stopDex, IntS  stepDex, IntS1D &inArray )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	int lValue;
	int *lArray;
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	lValue = Sum(start,stop,step,lArray);
	delete [] lArray;
	return (lValue);
}
IntS Sum (IntS startDex, IntS stopDex, IntS1D &inArray )
{
	int start = 0, stop = stopDex; 
	unsigned int sz;
	int lValue;
	int *lArray;
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	lValue = Sum(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
IntS Sum (IntS inPoints, IntS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	int lValue;
	int *lArray;
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	lValue = Sum(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}

FloatS Rms (IntS startDex, IntS stopDex, IntS  stepDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Rms(start,stop,step,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Rms (IntS startDex, IntS stopDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Rms(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Rms (IntS inPoints, FloatS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Rms(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}

FloatS MeanSq (IntS startDex, IntS stopDex, IntS  stepDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = MeanSq(start,stop,step,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS MeanSq (IntS startDex, IntS stopDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = MeanSq(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS MeanSq (IntS inPoints, FloatS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = MeanSq(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}

FloatS Rss (IntS startDex, IntS stopDex, IntS  stepDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Rss(start,stop,step,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Rss (IntS startDex, IntS stopDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Rss(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Rss (IntS inPoints, FloatS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Rss(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}

FloatS Mean (IntS startDex, IntS stopDex, IntS  stepDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Mean(start,stop,step,lArray);
	delete [] lArray;
	return (lValue);
}

FloatS Mean (IntS startDex, IntS stopDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Mean(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Mean (IntS inPoints, FloatS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Mean(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}

FloatS Variance (IntS startDex, IntS stopDex, IntS  stepDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Variance(start,stop,step,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Variance (IntS startDex, IntS stopDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Variance(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Variance (IntS inPoints, FloatS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Variance(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}

FloatS MaxVal (IntS startDex, IntS stopDex, IntS  stepDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = MaxVal(start,stop,step,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS MaxVal (IntS startDex, IntS stopDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = MaxVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS MaxVal (IntS inPoints, FloatS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = MaxVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
IntS MaxVal (IntS startDex, IntS stopDex, IntS1D &inArray )
{
	int start = 0, stop = stopDex; 
	unsigned int sz;
	int lValue;
	int *lArray;
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	lValue = MaxVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
IntS MaxVal (IntS inPoints, IntS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	int lValue;
	int *lArray;
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	lValue = MaxVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}

FloatS Pk2PkVal (IntS startDex, IntS stopDex, IntS  stepDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Pk2PkVal(start,stop,step,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Pk2PkVal (IntS startDex, IntS stopDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Pk2PkVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS Pk2PkVal (IntS inPoints, FloatS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = Pk2PkVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
IntS Pk2PkVal (IntS startDex, IntS stopDex, IntS1D &inArray )
{
	int start = 0, stop = stopDex; 
	unsigned int sz;
	int lValue;
	int *lArray;
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	lValue = Pk2PkVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
IntS Pk2PkVal (IntS inPoints, IntS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	int lValue;
	int *lArray;
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	lValue = Pk2PkVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}


FloatS MinVal (IntS startDex, IntS stopDex, IntS  stepDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = MinVal(start,stop,step,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS MinVal (IntS startDex, IntS stopDex, FloatS1D &inArray )
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = MinVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
FloatS MinVal (IntS inPoints, FloatS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double lValue;
	double *lArray;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	lValue = MinVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
IntS MinVal (IntS startDex, IntS stopDex, IntS1D &inArray )
{
	int start = 0, stop = stopDex; 
	unsigned int sz;
	int lValue;
	int *lArray;
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	lValue = MinVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}
IntS MinVal (IntS inPoints, IntS1D &inArray )
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	int lValue;
	int *lArray;
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	lValue = MinVal(start,stop,lArray);
	delete [] lArray;
	return (lValue);
}

FloatS DotProduct (IntS startDex, IntS stopDex, IntS  stepDex, FloatS1D &inArray, FloatS1D &inArray2 )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue;
	double *lArray, *lArray2;
	sz = inArray.GetSize();
	lArray = new double[sz];	
	lArray2 = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	svFloatS1D2dArray (inArray2, lArray2);	
	lValue = DotProduct(start,stop,step,lArray,lArray2);
	delete [] lArray;
	delete [] lArray2;
	return (lValue);
}
FloatS DotProduct (IntS startDex, IntS stopDex, FloatS1D &inArray1, FloatS1D &inArray2)
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double lValue;
	double *lArray, *lArray2;
	sz = inArray1.GetSize();
	lArray = new double[sz];	
	lArray2 = new double[sz];	
	svFloatS1D2dArray (inArray1, lArray);	
	svFloatS1D2dArray (inArray2, lArray2);	
	lValue = DotProduct(start,stop,lArray, lArray2);
	delete [] lArray;
	delete [] lArray2;
	return (lValue);
}
FloatS DotProduct (IntS inPoints, FloatS1D &inArray1, FloatS1D &inArray2)
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double lValue;
	double *lArray, *lArray2;
	sz = inArray1.GetSize();
	lArray = new double[sz];	
	lArray2 = new double[sz];	
	svFloatS1D2dArray (inArray1, lArray);	
	svFloatS1D2dArray (inArray2, lArray2);	
	lValue = DotProduct(start,stop,lArray, lArray2);
	delete [] lArray;
	delete [] lArray2;
	return (lValue);
}
IntS DotProduct (IntS startDex, IntS stopDex, IntS stepDex, IntS1D &inArray1, IntS1D &inArray2)
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	int lValue;
	int *lArray, *lArray2;
	sz = inArray1.GetSize();
	lArray = new int[sz];	
	lArray2 = new int[sz];	
	svIntS1D2iArray (inArray1, lArray);	
	svIntS1D2iArray (inArray2, lArray2);	
	lValue = DotProduct(start,stop,step,lArray, lArray2);
	delete [] lArray;
	delete [] lArray2;
	return (lValue);
}
IntS DotProduct (IntS startDex, IntS stopDex, IntS1D &inArray1, IntS1D &inArray2)
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	int lValue;
	int *lArray, *lArray2;
	sz = inArray1.GetSize();
	lArray = new int[sz];	
	lArray2 = new int[sz];	
	svIntS1D2iArray (inArray1, lArray);	
	svIntS1D2iArray (inArray2, lArray2);	
	lValue = DotProduct(start,stop,lArray, lArray2);
	delete [] lArray;
	delete [] lArray2;
	return (lValue);
}
IntS DotProduct (IntS inPoints, IntS1D &inArray1, IntS1D &inArray2)
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	int lValue;
	int *lArray, *lArray2;
	sz = inArray1.GetSize();
	lArray = new int[sz];	
	lArray2 = new int[sz];	
	svIntS1D2iArray (inArray1, lArray);	
	svIntS1D2iArray (inArray2, lArray2);	
	lValue = DotProduct(start,stop,lArray, lArray2);
	delete [] lArray;
	delete [] lArray2;
	return (lValue);
}

void LinearFit(IntS startDex, IntS stopDex, IntS stepDex, FloatS1D &inArrayX, FloatS1D &inArrayY, FloatS1D &bestFitMB)
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double *lArray, *lArray2;
	double lArray3[4];
	sz = inArrayX.GetSize();
	lArray = new double[sz];	
	lArray2 = new double[sz];	
	svFloatS1D2dArray (inArrayX, lArray);	
	svFloatS1D2dArray (inArrayY, lArray2);	
	LinearFit(start, stop, step, lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,bestFitMB);
	delete [] lArray;
	delete [] lArray2;

}
void LinearFit(IntS startDex, IntS stopDex, FloatS1D &inArrayX, FloatS1D &inArrayY, FloatS1D &bestFitMB)
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double *lArray, *lArray2;
	double lArray3[4];
	sz = inArrayX.GetSize();
	lArray = new double[sz];	
	lArray2 = new double[sz];	
	svFloatS1D2dArray (inArrayX, lArray);	
	svFloatS1D2dArray (inArrayY, lArray2);	
	LinearFit(start, stop, lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,bestFitMB);
	delete [] lArray;
	delete [] lArray2;

}
void LinearFit(IntS inPoints, FloatS1D &inArrayX, FloatS1D &inArrayY, FloatS1D &bestFitMB)
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double *lArray, *lArray2;
	double lArray3[4];
	sz = inArrayX.GetSize();
	lArray = new double[sz];	
	lArray2 = new double[sz];	
	svFloatS1D2dArray (inArrayX, lArray);	
	svFloatS1D2dArray (inArrayY, lArray2);	
	LinearFit(start, stop, lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,bestFitMB);
	delete [] lArray;
	delete [] lArray2;

}

FloatS THD (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D &timeArray, bool inDB)
{
	int numPoints = inPoints, fund = fundBin, harmonics = numHarms; 
	double lValue;
	double lArray[numPoints];
	svFloatS1D2dArray (timeArray, lArray);	
	lValue = THD(numPoints, fund, harmonics, lArray, inDB);
	return (lValue);
}
