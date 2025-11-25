
#ifndef addFunction_H
#define addFunction_H
#include <UnisonDiag.h>
//#include <Unison.h>
#include <vector>
#include <algorithm>


using namespace std;

void DiagControlMSB();
void DiagControlIFDSA(FloatS IFDSA);
int CalculateBin (int N, double Fs, double *Ftone);
void SetLOGenerator(FloatS1D freqlevel);
void SetGenerator1(FloatS1D freqlevel);
void DiagControlRFRcvInput (FloatS msrRange, FloatS mDSA);
void DiagControlIFByPass (FloatS rfMsrRng);
void DiagSetHiPathFilter(PinM MSR, IntS Filter);
void CalLOAmp(UnsignedS Brick, UnsignedS Module);
void LNA2_OFF_LNA3_ON();
void LNA1_OFF_LNA3_ON();
void LNA1_OFF_LNA2_ON();
void DiagControlMsrInutDSA(FloatS mDSA);
void DiagControlMSBpath();
void DiagFlipToIFByPassPath();
//void DiagControlMsrPath(UnsignedS mPath);
#endif // OTHER_H
