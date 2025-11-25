#include "DiagCommonSupport.h"

void ArraySet (IntS startDex, IntS stopDex, IntS stepDex, FloatS1D &array, FloatS value )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue = value;
	double *lArray;
	sz = array.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (array, lArray);	
	ArraySet(start,stop,step,lArray,lValue);
	dArray2svFloatS1D (lArray,array);
	delete [] lArray;
}

void ArraySet (IntS startDex, IntS stopDex, FloatS1D &array, FloatS value )
{
	int start = startDex, stop = stopDex, step = 1; 
	unsigned int sz;
	double lValue = value;
	double *lArray;
	sz = array.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (array, lArray);	
	ArraySet(start,stop,step,lArray,lValue);
	dArray2svFloatS1D (lArray,array);
	delete [] lArray;
}
void ArraySet (IntS inPoints, FloatS1D &array, FloatS value )
{
	int start = 0, stop = inPoints-1, step = 1; 
	unsigned int sz;
	double lValue = value;
	double *lArray;
	sz = array.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (array, lArray);	
	ArraySet(start,stop,step,lArray,lValue);
	dArray2svFloatS1D (lArray,array);
	delete [] lArray;
}

void ArraySet (IntS startDex, IntS stopDex, IntS stepDex, IntS1D &array, IntS value )
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	int lValue = value;
	int *lArray;
	sz = array.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (array, lArray);	
	ArraySet(start,stop,step,lArray,lValue);
	iArray2svIntS1D (lArray,array);
	delete [] lArray;
}
void ArraySet (IntS startDex, IntS stopDex, IntS1D &array, IntS value )
{
	int start = startDex, stop = stopDex, step = 1; 
	unsigned int sz;
	int lValue = value;
	int *lArray;
	sz = array.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (array, lArray);	
	ArraySet(start,stop,step,lArray,lValue);
	iArray2svIntS1D (lArray,array);
	delete [] lArray;
}
void ArraySet (IntS inPoints, IntS1D &array, IntS value )
{
	int start = 0, stop = inPoints-1, step = 1; 
	unsigned int sz;
	int lValue = value;
	int *lArray;
	sz = array.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (array, lArray);	
	ArraySet(start,stop,step,lArray,lValue);
	iArray2svIntS1D (lArray,array);
	delete [] lArray;
}

void ArrayOfIndices (IntS startDex, IntS stopDex, IntS stepDex, FloatS1D &array, FloatS scaleFactor)
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue = scaleFactor;
	double *lArray;
	sz = array.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	dArray2svFloatS1D (lArray,array);
	delete [] lArray;

}
void ArrayOfIndices (IntS startDex, IntS stopDex, IntS stepDex, FloatS1D &array)
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	double lValue = 1.0;
	double *lArray;
	sz = array.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	dArray2svFloatS1D (lArray,array);
	delete [] lArray;

}
void ArrayOfIndices (IntS startDex, IntS stopDex, FloatS1D &array, FloatS scaleFactor)
{
	int start = startDex, stop = stopDex, step = 1; 
	unsigned int sz;
	double lValue = scaleFactor;
	double *lArray;
	sz = array.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	dArray2svFloatS1D (lArray,array);
	delete [] lArray;

}
void ArrayOfIndices (IntS startDex, IntS stopDex, FloatS1D &array)
{
	int start = startDex, stop = stopDex, step = 1; 
	unsigned int sz;
	double lValue = 1.0;
	double *lArray;
	sz = array.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	dArray2svFloatS1D (lArray,array);
	delete [] lArray;

}
void ArrayOfIndices (IntS inPoints, FloatS1D &array, FloatS scaleFactor)
{
	int start = 0, stop = inPoints-1, step = 1; 
	unsigned int sz;
	double lValue = scaleFactor;
	double *lArray;
	sz = array.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	dArray2svFloatS1D (lArray,array);
	delete [] lArray;

}
void ArrayOfIndices (IntS inPoints, FloatS1D &array)
{
	int start = 0, stop = inPoints-1, step = 1; 
	unsigned int sz;
	double lValue = 1.0;
	double *lArray;
	sz = array.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	dArray2svFloatS1D (lArray,array);
	delete [] lArray;

}

void ArrayOfIndices (IntS startDex, IntS stopDex, IntS stepDex, IntS1D &array, IntS scaleFactor)
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	int lValue = scaleFactor;
	int *lArray;
	sz = array.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	iArray2svIntS1D (lArray,array);
	delete [] lArray;

}
void ArrayOfIndices (IntS startDex, IntS stopDex, IntS stepDex, IntS1D &array)
{
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz;
	int lValue = 1;
	int *lArray;
	sz = array.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	iArray2svIntS1D (lArray,array);
	delete [] lArray;

}
void ArrayOfIndices (IntS startDex, IntS stopDex, IntS1D &array, IntS scaleFactor)
{
	int start = startDex, stop = stopDex, step = 1; 
	unsigned int sz;
	int lValue = scaleFactor;
	int *lArray;
	sz = array.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	iArray2svIntS1D (lArray,array);
	delete [] lArray;

}
void ArrayOfIndices (IntS startDex, IntS stopDex, IntS1D &array)
{
	int start = startDex, stop = stopDex, step = 1; 
	unsigned int sz;
	int lValue = 1;
	int *lArray;
	sz = array.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	iArray2svIntS1D (lArray,array);
	delete [] lArray;

}
void ArrayOfIndices (IntS inPoints, IntS1D &array, IntS scaleFactor)
{
	int start = 0, stop = inPoints-1, step = 1; 
	unsigned int sz;
	int lValue = scaleFactor;
	int *lArray;
	sz = array.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	iArray2svIntS1D (lArray,array);
	delete [] lArray;

}
void ArrayOfIndices (IntS inPoints, IntS1D &array)
{
	int start = 0, stop = inPoints-1, step = 1; 
	unsigned int sz;
	int lValue = 1;
	int *lArray;
	sz = array.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (array, lArray);	
	ArrayOfIndices(start,stop,step,lArray,lValue);
	iArray2svIntS1D (lArray,array);
	delete [] lArray;

}

void ArrayShift (IntS inPoints, IntS offset, FloatS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints, circularShift = offset; 
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);	
	ArrayShift(numPoints,circularShift,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void ArrayShift (IntS inPoints, IntS offset, IntS1D &inArray, IntS1D &outArray)
{
	int numPoints = inPoints, circularShift = offset; 
	int lArray[numPoints];
	int lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);	
	ArrayShift(numPoints,circularShift,lArray,lArray2);
	iArray2svIntS1D (lArray2,outArray);
}
void ArrayShift (IntS inPoints, IntS offset, IntS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints, circularShift = offset; 
	int lArray[numPoints];
	double lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);	
	ArrayShift(numPoints,circularShift,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void ArrayReverse (IntS inPoints, FloatS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints; 
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);	
	ArrayReverse(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void ArrayReverse (IntS inPoints, IntS1D &inArray, IntS1D &outArray)
{
	int numPoints = inPoints; 
	int lArray[numPoints];
	int lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);	
	ArrayReverse(numPoints,lArray,lArray2);
	iArray2svIntS1D (lArray2,outArray);
}
void ArrayReverse (IntS inPoints, IntS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints; 
	unsigned int sz;
	int lArray[numPoints];
	double lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);	
	ArrayReverse(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}

void ArrayClip (IntS inPoints, FloatS clip_val, bool bipolar , FloatS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints; 
	double lValue = clip_val;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);	
	ArrayClip(numPoints,lValue, bipolar, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);

}
void ArrayClip (IntS inPoints, IntS clip_val, bool bipolar , IntS1D &inArray, IntS1D &outArray)
{
	int numPoints = inPoints; 
	int lValue = clip_val;
	int lArray[numPoints];
	int lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);	
	ArrayClip(numPoints,lValue, bipolar, lArray, lArray2);
	iArray2svIntS1D (lArray2,outArray);
}
void ArrayClip (IntS inPoints, IntS clip_val, bool bipolar , IntS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints; 
	int lValue = clip_val;
	int lArray[numPoints];
	double lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);	
	ArrayClip(numPoints,lValue, bipolar, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}

void ArrayExtrema (IntS startDex, IntS stopDex, FloatS1D &inArray, FloatS1D &outArray)
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	double *lArray;
	double lArray2[4];
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	ArrayExtrema(start, stop, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
	delete [] lArray;

}

void ArrayExtrema (IntS inPoints, FloatS1D &inArray, FloatS1D &outArray)
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	double *lArray;
	double lArray2[4];
	sz = inArray.GetSize();
	lArray = new double[sz];	
	svFloatS1D2dArray (inArray, lArray);	
	ArrayExtrema(start, stop, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
	delete [] lArray;

}

void ArrayExtrema (IntS startDex, IntS stopDex, IntS1D &inArray, IntS1D &outArray)
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	int *lArray;
	int lArray2[4];
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	ArrayExtrema(start, stop, lArray, lArray2);
	iArray2svIntS1D (lArray2,outArray);
	delete [] lArray;

}
void ArrayExtrema (IntS inPoints, IntS1D &inArray, IntS1D &outArray)
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	int *lArray;
	int lArray2[4];
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	ArrayExtrema(start, stop, lArray, lArray2);
	iArray2svIntS1D (lArray2,outArray);
	delete [] lArray;

}
void ArrayExtrema (IntS startDex, IntS stopDex, IntS1D &inArray, FloatS1D &outArray)
{
	int start = startDex, stop = stopDex; 
	unsigned int sz;
	int *lArray;
	double lArray2[4];
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	ArrayExtrema(start, stop, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
	delete [] lArray;

}
void ArrayExtrema (IntS inPoints, IntS1D &inArray, FloatS1D &outArray)
{
	int start = 0, stop = inPoints-1; 
	unsigned int sz;
	int *lArray;
	double lArray2[4];
	sz = inArray.GetSize();
	lArray = new int[sz];	
	svIntS1D2iArray (inArray, lArray);	
	ArrayExtrema(start, stop, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
	delete [] lArray;

}
void ArrayGetVals (IntS startDex, IntS stopDex, IntS stepDex, FloatS1D &inArray ,FloatS1D &outArray)
{
	// sz2 or the size of the output array should be (int) ((stopDex - startDex)/stepDex) + 1 or greater
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz,sz2;
	double *lArray;
	double *lArray2;
	sz = inArray.GetSize();
	sz2 = outArray.GetSize();
	lArray = new double[sz];	
	lArray2 = new double[sz2];	
	svFloatS1D2dArray (inArray, lArray);	
	ArrayGetVals(sz, start, stop, step, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
	delete [] lArray;
	delete [] lArray2;
}
void ArrayGetVals (IntS startDex, IntS stopDex, IntS stepDex, IntS1D &inArray ,IntS1D &outArray)
{
	// sz2 or the size of the output array should be (int) ((stopDex - startDex)/stepDex) + 1 or greater
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz,sz2;
	int *lArray;
	int *lArray2;
	sz = inArray.GetSize();
	sz2 = outArray.GetSize();
	lArray = new int[sz];	
	lArray2 = new int[sz2];	
	svIntS1D2iArray (inArray, lArray);	
	ArrayGetVals(sz, start, stop, step, lArray, lArray2);
	iArray2svIntS1D (lArray2,outArray);
	delete [] lArray;
	delete [] lArray2;
}
void ArrayGetVals (IntS startDex, IntS stopDex, IntS stepDex, IntS1D &inArray , FloatS1D &outArray)
{
	// sz2 or the size of the output array should be (int) ((stopDex - startDex)/stepDex) + 1 or greater
	int start = startDex, stop = stopDex, step = stepDex; 
	unsigned int sz,sz2;
	int *lArray;
	double *lArray2;
	sz = inArray.GetSize();
	sz2 = outArray.GetSize();
	lArray = new int[sz];	
	lArray2 = new double[sz2];	
	svIntS1D2iArray (inArray, lArray);	
	ArrayGetVals(sz, start, stop, step, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
	delete [] lArray;
	delete [] lArray2;
}
void ArrayMultiply (IntS inPoints, FloatS1D &inArray1, FloatS1D &inArray2, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints], lArray2[numPoints], lArray3[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	svFloatS1D2dArray (inArray2, lArray2);	
	ArrayMultiply (numPoints,lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
			
}
void ArrayMultiply (IntS inPoints, IntS1D &inArray1, IntS1D &inArray2, IntS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints], lArray2[numPoints], lArray3[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	svIntS1D2iArray (inArray2, lArray2);	
	ArrayMultiply (numPoints,lArray, lArray2, lArray3);
	iArray2svIntS1D (lArray3,outArray);
			
}
void ArrayMultiply (IntS inPoints, IntS1D &inArray1, IntS1D &inArray2, FloatS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints], lArray2[numPoints]; 
	double lArray3[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	svIntS1D2iArray (inArray2, lArray2);	
	ArrayMultiply (numPoints,lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
			
}

void ArrayAddition (IntS inPoints, FloatS1D &inArray1, FloatS1D &inArray2, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints], lArray2[numPoints], lArray3[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	svFloatS1D2dArray (inArray2, lArray2);	
	ArrayAddition (numPoints,lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
			
}
void ArrayAddition (IntS inPoints, IntS1D &inArray1, IntS1D &inArray2, IntS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints], lArray2[numPoints], lArray3[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	svIntS1D2iArray (inArray2, lArray2);	
	ArrayAddition (numPoints,lArray, lArray2, lArray3);
	iArray2svIntS1D (lArray3,outArray);
			
}
void ArrayAddition (IntS inPoints, IntS1D &inArray1, IntS1D &inArray2, FloatS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints], lArray2[numPoints]; 
	double lArray3[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	svIntS1D2iArray (inArray2, lArray2);	
	ArrayAddition (numPoints,lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
			
}

void ArraySubtraction (IntS inPoints, FloatS1D &inArray1, FloatS1D &inArray2, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints], lArray2[numPoints], lArray3[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	svFloatS1D2dArray (inArray2, lArray2);	
	ArraySubtraction (numPoints,lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
			
}

void ArraySubtraction (IntS inPoints, IntS1D &inArray1, IntS1D &inArray2, IntS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints], lArray2[numPoints], lArray3[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	svIntS1D2iArray (inArray2, lArray2);	
	ArraySubtraction (numPoints,lArray, lArray2, lArray3);
	iArray2svIntS1D (lArray3,outArray);
			
}
void ArraySubtraction (IntS inPoints, IntS1D &inArray1, IntS1D &inArray2, FloatS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints], lArray2[numPoints]; 
	double lArray3[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	svIntS1D2iArray (inArray2, lArray2);	
	ArraySubtraction (numPoints,lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
			
}

void ArrayScalarMultiply (IntS inPoints, FloatS1D &inArray1, FloatS scalarVal ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double scalar = scalarVal;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayScalarMultiply (numPoints,lArray, scalar, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArrayScalarMultiply (IntS inPoints, IntS1D &inArray1, IntS scalarVal ,IntS1D &outArray)
{
	int numPoints = inPoints;
	int scalar = scalarVal;
	int lArray[numPoints]; 
	int lArray2[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	ArrayScalarMultiply (numPoints,lArray, scalar, lArray2);
	iArray2svIntS1D (lArray2,outArray);
			
}
void ArrayScalarMultiply (IntS inPoints, IntS1D &inArray1, IntS scalarVal ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	int scalar = scalarVal;
	int lArray[numPoints]; 
	double lArray2[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	ArrayScalarMultiply (numPoints,lArray, scalar, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArrayScalarAddition (IntS inPoints, FloatS1D &inArray1, FloatS scalarVal ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double scalar = scalarVal;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayScalarAddition (numPoints,lArray, scalar, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}
void ArrayScalarAddition (IntS inPoints, IntS1D &inArray1, IntS scalarVal ,IntS1D &outArray)
{
	int numPoints = inPoints;
	int scalar = scalarVal;
	int lArray[numPoints]; 
	int lArray2[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	ArrayScalarAddition (numPoints,lArray, scalar, lArray2);
	iArray2svIntS1D (lArray2,outArray);
			
}
void ArrayScalarAddition (IntS inPoints, IntS1D &inArray1, IntS scalarVal ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	int scalar = scalarVal;
	int lArray[numPoints]; 
	double lArray2[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	ArrayScalarAddition (numPoints,lArray, scalar, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArrayCumSum (IntS inPoints, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayCumSum (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}
void ArrayCumSum (IntS inPoints, IntS1D &inArray1, IntS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints]; 
	int lArray2[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	ArrayCumSum (numPoints,lArray, lArray2);
	iArray2svIntS1D (lArray2,outArray);
			
}
void ArrayCumSum (IntS inPoints, IntS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints]; 
	double lArray2[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	ArrayCumSum (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArraySlope (IntS inPoints, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArraySlope (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}
void ArraySlope (IntS inPoints, IntS1D &inArray1, IntS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints]; 
	int lArray2[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	ArraySlope (numPoints,lArray, lArray2);
	iArray2svIntS1D (lArray2,outArray);
			
}
void ArraySlope (IntS inPoints, IntS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints]; 
	double lArray2[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	ArraySlope (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArrayLog10 (IntS inPoints, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayLog10 (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArrayAntiLog10 (IntS inPoints, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayAntiLog10 (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArrayPower (IntS inPoints, IntS exponent, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	int exp = exponent;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayPower (numPoints,exponent, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArrayPower (IntS inPoints, IntS exponent, IntS1D &inArray1, IntS1D &outArray)
{
	int numPoints = inPoints;
	int exp = exponent;
	int lArray[numPoints]; 
	int lArray2[numPoints];
	svIntS1D2iArray (inArray1, lArray);	
	ArrayPower (numPoints,exponent, lArray, lArray2);
	iArray2svIntS1D (lArray2,outArray);
			
}

void ArrayPower (IntS inPoints, FloatS exponent, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double exp = exponent;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayPower (numPoints,exponent, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArrayLog (IntS inPoints, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayLog (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}
void ArrayRemoveDc (IntS inPoints, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayRemoveDc (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void PhaseUnwrap (IntS inPoints, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	PhaseUnwrap (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArrayRadToDeg (IntS inPoints, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayRadToDeg (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}

void ArrayDegToRad (IntS inPoints, FloatS1D &inArray1, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints]; 
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray1, lArray);	
	ArrayDegToRad (numPoints,lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
			
}
void ArrayNormalize (IntS inPoints, FloatS pkVal, FloatS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints; 
	double pk = pkVal; 
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);	
	ArrayNormalize(numPoints,pk,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
