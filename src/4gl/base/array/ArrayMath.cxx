/* *****************************************************************************
	ArrayMath.cxx

	These are the interim array and mixed signal specific math functions. They
        are intended to be callable from the Test Method environment directly and 
        will also be the underlying support for DataArray class math operations
        associated with the expression processor. 

	History:
	11-04-96 .KSF.	Created.

  ***************************************************************************** */

typedef struct {
          double r;
          double i;
        } complex;

#define   cmov(a,b)     {(a).r = (b).r; (a).i = (b).i;}
#define   conjg(a,b)    {(a).r = (b).r; (a).i = -(b).i;}
#define   cadd(a,b,c)   {(a).r = (b).r + (c).r; (a).i = (b).i + (c).i;}
#define   csub(a,b,c)   {(a).r = (b).r - (c).r; (a).i = (b).i - (c).i;}
#define   cmul(a,b,c)   {complex tt; \
		tt.r = (double)((b).r * (c).r) - (double)((b).i * (c).i); \
		tt.i = (double)((b).r * (c).i) + (double)((b).i * (c).r); \
			(a).r = tt.r; (a).i = tt.i;}

#include <mtplib/ev_iostream.hxx>
#include <math.h>
#include <ArrayMath.hxx>

void EVM_f1r4f (complex u[], int32 *iu, complex y[], int32 *iy, int32 *ny)

{
 complex temp0, temp1, temp2, temp3;
 complex cbuf;
 int32   i = 0, j = 0, k = 0;

 for (i = 0; i < *ny; i++) 
      cmov(y[i * *iy], u[i * *iu]);

 for (j = 0, i = 0; i < *ny-1; i++, j += k) {
      if (i < j) { 
          cmov(temp0, y[j * *iy]);
          cmov(y[j * *iy], y[i * *iy]);
          cmov(y[i * *iy], temp0);
	 }
      for (k = *ny/2; k < j+1; k /= 2)
          j -= k;
     }

 for (i = 0; i < *ny; i += 4) {
      cadd(temp0, y[i * *iy], y[(i+1) * *iy]);
      csub(temp1, y[i * *iy], y[(i+1) * *iy]);
      cadd(temp2, y[(i+2) * *iy], y[(i+3) * *iy]);
      csub(cbuf, y[(i+2) * *iy], y[(i+3) * *iy]);
      temp3.r = 0.0;
      temp3.i = -1.0;
      cmul(temp3, temp3, cbuf);
      cadd(y[i * *iy], temp0, temp2);
      cadd(y[(i+1) * *iy], temp1, temp3);
      csub(y[(i+2) * *iy], temp0, temp2);
      csub(y[(i+3) * *iy], temp1, temp3);
     }
}

/**********************************************************************/

void EVM_ftr4f (complex y[], int32 *iy, int32 *ny)

{
 double  angle = 0.0;
 double rew=0.0, imw=0.0, rece=0.0, imce=0.0, dtemp = 0.0;
 complex ce, ce2, ce3;
 complex temp0, temp1, temp2, temp3;
 complex cbuf1, cbuf2;
 int32   i=0, j=0, k=0, l=0, l4=0, m=0, i1=0, i2=0, i3 = 0;

 for (i= *ny, m=0; i>1; i/=2, m++) ;

 for (k = 3; k <= m-2; k += 2) {
      l = 1<<(k-1);
      l4 = 4*l;
      angle = M_PI/(2.0*l);
      rew = cos(angle);
      imw = -sin(angle);
      rece = 1.0;
      imce = 0.0;
      ce.r = 1.0;
      ce.i = 0.0;
      for (j = 0; j < l; j++) {
           cmul(ce2, ce, ce);
           cmul(ce3, ce, ce2);
           for (i = j; i < *ny; i += l4) {
                i1 = i + l;
                i2 = i1 + l;
                i3 = i2 + l;
                cmul(cbuf1, ce2, y[i1 * *iy]);
                cadd(temp0, y[i * *iy], cbuf1);
                csub(temp1, y[i * *iy], cbuf1);
                cmul(cbuf1, ce, y[i2 * *iy]);
                cmul(cbuf2, ce3, y[i3 * *iy]);
                cadd(temp2, cbuf1, cbuf2);
                temp3.r = 0.0;
                temp3.i = -1.0;
                csub(cbuf1, cbuf1, cbuf2);
                cmul(temp3, temp3, cbuf1);
                cadd(y[i * *iy], temp0, temp2);
                cadd(y[i1 * *iy], temp1, temp3);
                csub(y[i2 * *iy], temp0, temp2);
                csub(y[i3 * *iy], temp1, temp3);
	      }
	    dtemp = rew * rece - imw * imce;
	    imce = rew * imce + imw * rece;
	    rece = dtemp;
	    ce.r = rece;
	    ce.i = imce;
	 }
    }
}

/*********************************************************************/
               
void EVM_flr4f (complex y[], int32 *iy, int32 *ny)

{
 double  angle = 0.0;
 double rew=0.0, imw=0.0, rece=0.0, imce=0.0, dtemp = 0.0;
 complex ce, ce2, ce3;
 complex temp0, temp1, temp2, temp3;
 complex cbuf1, cbuf2;
 int32   k=0, k1=0, k2=0, k3=0, l = 0;

 angle = 2.0 * M_PI / *ny;
 rew = cos(angle);
 imw = -sin(angle);
 rece = 1.0;
 imce = 0.0;
 ce.r = 1.0;
 ce.i = 0.0;

 for (l = *ny/4, k = 0; k < l; k++) {
      cmul(ce2, ce, ce);
      cmul(ce3, ce, ce2);
      k1 = k + l;
      k2 = k1 + l;
      k3 = k2 + l;
      cmul(cbuf1, ce2, y[k1 * *iy]);
      cadd(temp0, y[k * *iy], cbuf1);
      csub(temp1, y[k * *iy], cbuf1);
      cmul(cbuf1, ce, y[k2 * *iy]);
      cmul(cbuf2, ce3, y[k3 * *iy]);
      cadd(temp2, cbuf1, cbuf2);
      temp3.r = 0.0;
      temp3.i = -1.0;
      csub(cbuf1, cbuf1, cbuf2);
      cmul(temp3, temp3, cbuf1);
      cadd(y[k * *iy], temp0, temp2);
      cadd(y[k1 * *iy], temp1, temp3);
      csub(y[k2 * *iy], temp0, temp2);
      csub(y[k3 * *iy], temp1, temp3);
      dtemp = rew * rece - imw * imce;
      imce = rew * imce + imw * rece;
      rece = dtemp;
      ce.r = rece;
      ce.i = imce;
    }
}

/*********************************************************************/

void EVM_flr2f (complex y[], int32 *iy, int32 *ny)

{
 double  angle= 0.0;
 double rew=0.0, imw=0.0, rece=0.0, imce=0.0, dtemp = 0.0;

 complex ce, temp;
 int32   k = 0, k1 = 0;

 angle = 2.0 * M_PI / *ny;
 rew = cos(angle);
 imw = -sin(angle);
 rece = 1.0;
 imce = 0.0;
 ce.r = 1.0;
 ce.i = 0.0;

 for (k = 0; k < *ny/2; k++) {
      k1 = k + *ny / 2;
      cmul(temp, ce, y[k1 * *iy]);
      csub(y[k1 * *iy], y[k * *iy], temp);
      cadd(y[k * *iy], y[k * *iy], temp);
      dtemp = rew * rece - imw * imce;
      imce = rew * imce + imw * rece;
      rece = dtemp;
      ce.r = rece;
      ce.i = imce;
    }
}

void  EVM_cfftf_ (complex cu[], int32 *icu, complex cy[], int32 *icy, int32 *n)

{
    int32 iu = 0, iy = 0;

    iu = *icu >> 1;
    iy = *icy >> 1;
    EVM_f1r4f (cu,&iu,cy,&iy,n);
    EVM_ftr4f (cy,&iy,n);

    if ((*n & 1398101) == 0)
	EVM_flr2f (cy,&iy,n);
    else
	EVM_flr4f (cy,&iy,n);
}


void EVM_xfeof (complex y[], int32 *yii, double *a, int32 *ny)

{
 double  ang = 0.0;
 complex temp1, temp2, w;
 complex cbuf, two; 
 int32   i = 0, ii = 0;

 two.r = 2.0; two.i = 0.0;
 *a = 2.0 * (y[0].r - y[0].i);
 y[0].r = 2.0 * (y[0].r + y[0].i);
 y[0].i = 0.0;
 conjg(cbuf, y[(*ny/2) * *yii]);
 cmul(y[(*ny/2) * *yii], two, cbuf);

 for (i=0; i < *ny/2-1; i++) {
      ii = *ny - i - 2;
      conjg(cbuf, y[(ii+1) * *yii]);
      cadd(temp1, cbuf, y[(i+1) * *yii]);
      ang = (i+1) * M_PI / *ny;
      w.r = sin(ang);
      w.i = cos(ang);
      csub(temp2, cbuf, y[(i+1) * *yii]);
      cmul(temp2, w, temp2);
      csub(cbuf, temp1, temp2);
      conjg(y[(ii+1) * *yii], cbuf);
      cadd(y[(i+1) * *yii], temp1, temp2);
      }
}

void  EVM_rfftfn_ (const double u[], int32 *uii, complex y[], int32 *yii, double *a, const int32 *ny)

{
 int32 iy = 0, i = 0, j = 0;
 double nq = 0.0;

 iy = *yii >> 1;
 for (i = 0, j = 0; i < *ny; i+=2, j++){
    y[j * iy].r = u[i * *uii]; 
    y[j * iy].i = u[(i + 1) * *uii]; 
 }
 i = *ny >> 1;
 EVM_cfftf_ (y,yii,y,yii,&i);
 EVM_xfeof (y,&iy,&nq,&i);
 *a = nq;
}



//-------------------------------Inverse FFT -----------------------------------------------

void EVM_f1r4i (complex u[], int32 *iu, complex y[], int32 *iy, int32 *ny)

{
 complex temp0, temp1, temp2, temp3;
 complex cbuf;
 int32   i = 0, j = 0, k = 0;

 for (i = 0; i < *ny; i++)
      cmov(y[i * *iy], u[i * *iu]);

 for (j = 0, i = 0; i < *ny-1; i++, j += k) {
      if (i < j) {
          cmov(temp0, y[j * *iy]);
          cmov(y[j * *iy], y[i * *iy]);
          cmov(y[i * *iy], temp0);
         }
      for (k = *ny/2; k < j+1; k /= 2)
          j -= k;
     }

 for (i = 0; i < *ny; i += 4) {
      cadd(temp0, y[i * *iy], y[(i+1) * *iy]);
      csub(temp1, y[i * *iy], y[(i+1) * *iy]);
      cadd(temp2, y[(i+2) * *iy], y[(i+3) * *iy]);
      csub(cbuf, y[(i+2) * *iy], y[(i+3) * *iy]);
      temp3.r = 0.0;
      temp3.i = 1.0;
      cmul(temp3, temp3, cbuf);
      cadd(y[i * *iy], temp0, temp2);
      cadd(y[(i+1) * *iy], temp1, temp3);
      csub(y[(i+2) * *iy], temp0, temp2);
      csub(y[(i+3) * *iy], temp1, temp3);
     }
}

void EVM_ftr4i (complex y[], int32 *iy, int32 *ny)

{
 double  angle = 0.0;
 double rew=0.0, imw=0.0, rece=0.0, imce=0.0, dtemp = 0.0;
 complex ce, ce2, ce3;
 complex temp0, temp1, temp2, temp3;
 complex cbuf1, cbuf2;
 int32   i=0, j=0, k=0, l=0, l4=0, m=0, i1=0, i2=0, i3 = 0;

 for (i= *ny, m=0; i>1; i/=2, m++) ;
 for (k = 3; k <= m-2; k += 2) {
      l = 1<<(k-1);
      l4 = 4*l;
      angle = M_PI/(2.0*l);
      rew = cos(angle);
      imw = sin(angle);
      rece = 1.0;
      imce = 0.0;
      ce.r = 1.0;
      ce.i = 0.0;
      for (j = 0; j < l; j++) {
           cmul(ce2, ce, ce);
           cmul(ce3, ce, ce2);
           for (i = j; i < *ny; i += l4) {
                i1 = i + l;
                i2 = i1 + l;
                i3 = i2 + l;
                cmul(cbuf1, ce2, y[i1 * *iy]);
                cadd(temp0, y[i * *iy], cbuf1);
                csub(temp1, y[i * *iy], cbuf1);
                cmul(cbuf1, ce, y[i2 * *iy]);
                cmul(cbuf2, ce3, y[i3 * *iy]);
                cadd(temp2, cbuf1, cbuf2);
                temp3.r = 0.0;
                temp3.i = 1.0;
                csub(cbuf1, cbuf1, cbuf2);
                cmul(temp3, temp3, cbuf1);
                cadd(y[i * *iy], temp0, temp2);
                cadd(y[i1 * *iy], temp1, temp3);
                csub(y[i2 * *iy], temp0, temp2);
                csub(y[i3 * *iy], temp1, temp3);
              }
            dtemp = rew * rece - imw * imce;
            imce = rew * imce + imw * rece;
            rece = dtemp;
            ce.r = rece;
            ce.i = imce;
         }
    }
}

void EVM_flr4i (complex y[], int32 *iy, int32 *ny)

{
 double  angle = 0.0;
 double rew=0.0, imw=0.0, rece=0.0, imce=0.0, dtemp = 0.0;
 complex ce, ce2, ce3; // Removed "w"
 complex temp0, temp1, temp2, temp3;
 complex cbuf1, cbuf2;
 int32   k=0, k1=0, k2=0, k3=0, l = 0;

 angle = 2.0 * M_PI / *ny;
 rew = cos(angle);
 imw = sin(angle);
 rece = 1.0;
 imce = 0.0;
 ce.r = 1.0;
 ce.i = 0.0;

 for (l = *ny/4, k = 0; k < l; k++) {
      cmul(ce2, ce, ce);
      cmul(ce3, ce, ce2);
      k1 = k + l;
      k2 = k1 + l;
      k3 = k2 + l;
      cmul(cbuf1, ce2, y[k1 * *iy]);
      cadd(temp0, y[k * *iy], cbuf1);
      csub(temp1, y[k * *iy], cbuf1);
      cmul(cbuf1, ce, y[k2 * *iy]);
      cmul(cbuf2, ce3, y[k3 * *iy]);
      cadd(temp2, cbuf1, cbuf2);
      temp3.r = 0.0;
      temp3.i = 1.0;
      csub(cbuf1, cbuf1, cbuf2);
      cmul(temp3, temp3, cbuf1);
      cadd(y[k * *iy], temp0, temp2);
      cadd(y[k1 * *iy], temp1, temp3);
      csub(y[k2 * *iy], temp0, temp2);
      csub(y[k3 * *iy], temp1, temp3);
      dtemp = rew * rece - imw * imce;
      imce = rew * imce + imw * rece;
      rece = dtemp;
      ce.r = rece;
      ce.i = imce;
    }
}

void EVM_flr2i (complex y[], int32 *iy, int32 *ny)

{
 double  angle = 0.0;
 double rew=0.0, imw=0.0, rece=0.0, imce=0.0, dtemp = 0.0;

 complex ce, temp; // Removed "w"
 int32   k = 0, k1 = 0;

 angle = 2.0 * M_PI / *ny;
 rew = cos(angle);
 imw = sin(angle);
 rece = 1.0;
 imce = 0.0;
 ce.r = 1.0;
 ce.i = 0.0;

 for (k = 0; k < *ny/2; k++) {
      k1 = k + *ny / 2;
      cmul(temp, ce, y[k1 * *iy]);
      csub(y[k1 * *iy], y[k * *iy], temp);
      cadd(y[k * *iy], y[k * *iy], temp);
      dtemp = rew * rece - imw * imce;
      imce = rew * imce + imw * rece;
      rece = dtemp;
      ce.r = rece;
      ce.i = imce;
    }
}

void  EVM_cffti_ (complex cu[], int32 *icu, complex cy[], int32 *icy, int32 *ny)

{
    int32 iu  = 0, iy = 0;

    iu = *icu >> 1;
    iy = *icy >> 1;
    EVM_f1r4i (cu,&iu,cy,&iy,ny);
    EVM_ftr4i (cy,&iy,ny);

    if ((*ny & 1398101) == 0)
        EVM_flr2i (cy,&iy,ny);
    else
        EVM_flr4i (cy,&iy,ny);
}

void EVM_xfeoi (complex v[], double *a, complex u[], int32 *uii, int32 *ny)

{
 double  ang = 0.0;
 complex temp1, temp2, w;
 complex cbuf, two;
 int32   i = 0, ii = 0;

 two.r = 2.0; two.i = 0.0;
 v[0].i = u[0].r - *a;
 v[0].r = u[0].r + *a;
 conjg(cbuf, u[(*ny/2) * *uii]);
 cmul(v[*ny/2], two, cbuf);

 for (i=0; i < *ny/2-1; i++) {
      ii = *ny - i - 2;
      conjg(cbuf, u[(ii+1) * *uii]);
      cadd(temp1, cbuf, u[(i+1) * *uii]);
      ang = (i+1) * M_PI / *ny;
      w.r = sin(ang);
      w.i = -cos(ang);
      csub(temp2, cbuf, u[(i+1) * *uii]);
      cmul(temp2, w, temp2);
      csub(cbuf, temp1, temp2);
      conjg(v[ii+1], cbuf);
      cadd(v[i+1], temp1, temp2);
      }
}

void  EVM_rfftin_ (complex cu[], int32 *uii, double *a, double ry[], int32 *yii, const int32 *ny)

{
 complex v[1024];
 int32 i=0, iuv=0, n = 0;
 double nq = 0.0;

 nq = *a;
 n = *ny >> 1;
 iuv = *uii >> 1;
 if (n <= 1024){
     EVM_xfeoi (v,&nq,cu,&iuv,&n);
     iuv = 2L;
     EVM_cffti_ (v,&iuv,v,&iuv,&n);

     for (i = 0; i < n; i++){
        ry[2 * i * *yii] = v[i].r;
        ry[(2 * i + 1) * *yii] = v[i].i;
     }
 }

 else {
     i = 1L;
     EVM_xfeoi (cu,&nq,cu,&i,&n);
     iuv = 2L;
     EVM_cffti_ (cu,&iuv,(complex *) &ry[0],&iuv,&n);
 }
}

EVM_DFTResultsData::EVM_DFTResultsData () {
  DCOffset	      = 0.0;
  TotalSignalRMS      = 0.0;
  TotalNonHarmonicRMS = 0.0;
  NumberOfHarmonics   = 0; 
  HarmonicData	      = NULL; 
  };

EVM_DFTResultsData::~EVM_DFTResultsData () {
  if (HarmonicData != NULL)
    delete HarmonicData;
  };
double  EVM_AveArray  (const double InputArray[], const int32 ArraySize) {
  double ave = 0;
  for (int32 counter = 0; counter < ArraySize; counter++)
    ave	+= InputArray[counter];
  if (ArraySize > 0)
    ave /= ArraySize; 
  return (ave);
  };


//  The following arrays are the weights for the C-message and Psophometric filters.
const double EVM_CPCM_filt[] =
    {
     0.003536,  0.005757,  0.001588, -0.001037, -0.001310,  0.000406,
    -0.005459,  0.004647,  0.000406,  0.007847,  0.004445, -0.004238,
    -0.004238, -0.015000, -0.069166, -0.076617, -0.067742, -0.222212, 
     0.437869,  0.438273, -0.219183, -0.074809, -0.077333, -0.070771,
    -0.011204, -0.004470,  0.004970,  0.007847,  0.000851,  0.004970, 
    -0.005459,  0.000992, -0.001189, -0.001037,  0.002587,  0.005485
    };
const int EVM_CPCM_FILT_LEN = (sizeof (EVM_CPCM_filt) / sizeof (double));

const double EVM_PPCM_filt[] =
    {
     0.014085,  0.006692,  0.005272,  0.002256, -0.000321, -0.006631,
    -0.002372, -0.007357,  0.000365, -0.005158, -0.001924, -0.021737,
    -0.042505, -0.067184, -0.112970, -0.066976, -0.129639,  0.436405, 
     0.436415, -0.129639, -0.066976, -0.112970, -0.067184, -0.042495,
    -0.021737, -0.001924, -0.005934,  0.000345, -0.007755, -0.002500, 
    -0.006631, -0.000341,  0.002236,  0.005232,  0.006472,  0.015085
    };
const int EVM_PPCM_FILT_LEN = (sizeof (EVM_PPCM_filt) / sizeof (double));


void EVM_PolToCartArray (EVM_SineCosinePair ResultArray[], const EVM_MagPhasePair InputArray[], const int32 ArraySize) {
  for (int32 counter = 0; counter < ArraySize; counter++)
    {
    ResultArray[counter].Sine	= InputArray[counter].Magnitude * sin(InputArray[counter].Phase);
    ResultArray[counter].Cosine = InputArray[counter].Magnitude * cos(InputArray[counter].Phase);
    };
  };


void EVM_FVM (EVM_SineCosineMag &Magnitude, const double TimeDomainArray[], const int32 NumberOfSamples, const int32 BinNumber) {
  Magnitude.Sine = 0; 
  Magnitude.Cosine = 0; 
  Magnitude.Magnitude = 0; 
  tr_assert (!((NumberOfSamples < EVM_minimum_FFT_samples) || (NumberOfSamples > EVM_maximum_FFT_samples)));  // USER ERROR???
  tr_assert (!((BinNumber < EVM_minimum_bin_number) || (BinNumber > (NumberOfSamples / 2))));  // USER ERROR???
  if (BinNumber == 0)   // Looking for DC component.
    {
    double sum = 0;
    for (int32 counter = 0; counter < NumberOfSamples; counter++) 
      sum += TimeDomainArray[counter];
    Magnitude.Cosine = sum / NumberOfSamples;    // Put average value into cosine component. 
    }
  else
    {
    double sin_sum = 0;
    double cos_sum = 0;
    double interval = (double)((2.0 * M_PI * (double)BinNumber) / (double)NumberOfSamples);
    for (int32 counter = 0; counter < NumberOfSamples; counter++) 
      {
      sin_sum += sin(interval * counter) * TimeDomainArray[counter];
      cos_sum += cos(interval * counter) * TimeDomainArray[counter];
      }
    Magnitude.Sine   = sin_sum * (double)(2.0 / (double)NumberOfSamples);
    Magnitude.Cosine = cos_sum * (double)(2.0 / (double)NumberOfSamples);
    }
  Magnitude.Magnitude = sqrt((Magnitude.Sine * Magnitude.Sine) + (Magnitude.Cosine * Magnitude.Cosine));  
  };

void EVM_FFT (EVM_SineCosinePair FreqDomainArray[], const double TimeDomainArray[], const int32 NumberOfSamples) {
  complex *complex_array  = new complex[NumberOfSamples / 2];                       // Acquire local complex array.
  tr_assert (complex_array != NULL);
  tr_assert (!((NumberOfSamples < EVM_minimum_FFT_samples) || (NumberOfSamples > EVM_maximum_FFT_samples)));  // USER ERROR???
  int32 local_number = NumberOfSamples;
  while (!(local_number & 0x1))
    local_number >>= 1; 
  tr_assert (!(local_number != 0x1));  // USER ERROR - not binary multiple of two.
  int32  TimeDomainArrayStride = 1; 
  int32  complex_array_stride  = 2;
  double  nyquist_value = 0.0;
  EVM_rfftfn_ (TimeDomainArray, &TimeDomainArrayStride, complex_array, &complex_array_stride, &nyquist_value, &NumberOfSamples);
  for (int32 counter = 0; counter < (NumberOfSamples / 2); counter++)
    {
    FreqDomainArray[counter].Cosine = complex_array[counter].r;
    FreqDomainArray[counter].Sine   = complex_array[counter].i;
    }
  delete[] complex_array;
  };

void EVM_MagFFT (double FreqDomainArray[], const double TimeDomainArray[], const int32 NumberOfSamples) {
  complex *complex_array  = new complex[NumberOfSamples / 2];                       // Acquire local complex array.
  tr_assert (complex_array != NULL);
  tr_assert (!((NumberOfSamples < EVM_minimum_FFT_samples) || (NumberOfSamples > EVM_maximum_FFT_samples)));  // USER ERROR???
  int32 local_number = NumberOfSamples;
  while (!(local_number & 0x1))
    local_number >>= 1; 
  tr_assert (!(local_number != 0x1));  // USER ERROR - not binary multiple of two.
  int32  TimeDomainArrayStride = 1; 
  int32  complex_array_stride = 2;
  double  nyquist_value = 0.0;
  EVM_rfftfn_ (TimeDomainArray, &TimeDomainArrayStride, complex_array, &complex_array_stride, &nyquist_value, &NumberOfSamples);
  for (int32 counter = 0; counter < (NumberOfSamples / 2); counter++) {
    // D. Snitily, LTXun02407 - add scaling to fix FFT function - not sure if this is
    // the best place to do this, so I am only going to add it in the versions of the
    // the FFT functions in this file that are called from DataArray.cxx
    complex_array[counter].r /= NumberOfSamples;
    complex_array[counter].i /= NumberOfSamples;
    FreqDomainArray[counter] = sqrt((complex_array[counter].r * complex_array[counter].r) +
                                   (complex_array[counter].i * complex_array[counter].i));
  }
  delete[] complex_array;
  };

void EVM_PowFFT (double FreqDomainArray[], const double TimeDomainArray[], const int32 NumberOfSamples) {
  complex *complex_array  = new complex[NumberOfSamples / 2];                       // Acquire local complex array.
  tr_assert (complex_array != NULL);
  tr_assert (!((NumberOfSamples < EVM_minimum_FFT_samples) || (NumberOfSamples > EVM_maximum_FFT_samples)));  // USER ERROR???
  int32 local_number = NumberOfSamples;
  while (!(local_number & 0x1))
    local_number >>= 1; 
  tr_assert (!(local_number != 0x1));  // USER ERROR - not binary multiple of two.
  int32  TimeDomainArrayStride = 1; 
  int32  complex_array_stride = 2;
  double  nyquist_value = 0.0;
  EVM_rfftfn_ (TimeDomainArray, &TimeDomainArrayStride, complex_array, &complex_array_stride, &nyquist_value, &NumberOfSamples);
  for (int32 counter = 0; counter < (NumberOfSamples / 2); counter++) {
    // D. Snitily, LTXun02407 - add scaling to fix FFT function - not sure if this is
    // the best place to do this, so I am only going to add it in the versions of the
    // the FFT functions in this file that are called from DataArray.cxx
    complex_array[counter].r /= NumberOfSamples;
    complex_array[counter].i /= NumberOfSamples;
    FreqDomainArray[counter] = (complex_array[counter].r * complex_array[counter].r) +
                               (complex_array[counter].i * complex_array[counter].i);
  }
  delete[] complex_array;
  };

void EVM_InvFFT (double TimeDomainArray[], const EVM_SineCosinePair FreqDomainArray[], const int32 NumberOfSamples) {
  complex *complex_array  = new complex[NumberOfSamples / 2];                       // Acquire local complex array.
  tr_assert (complex_array != NULL);
  tr_assert (!((NumberOfSamples < EVM_minimum_FFT_samples) || (NumberOfSamples > EVM_maximum_FFT_samples)));  // USER ERROR???
  int32 local_number = NumberOfSamples;
  while (!(local_number & 0x1))
    local_number >>= 1; 
  tr_assert (!(local_number != 0x1));  // USER ERROR - not binary multiple of two.
  for (int32 counter = 0; counter < (NumberOfSamples / 2); counter++)
    {
    complex_array[counter].r = FreqDomainArray[counter].Cosine;
    complex_array[counter].i = FreqDomainArray[counter].Sine;
    }
  int32  TimeDomainArrayStride = 1; 
  int32  complex_array_stride  = 2;
  double  nyquist_value = 0;

  EVM_rfftin_ (complex_array, &complex_array_stride, &nyquist_value, TimeDomainArray, &TimeDomainArrayStride, &NumberOfSamples);
  delete[] complex_array;
  };
