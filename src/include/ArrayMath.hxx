#ifndef ARRAYMATH_HXX
#define ARRAYMATH_HXX
/* *****************************************************************************
	ArrayMath.hxx

	These are the interim array and mixed signal specific math functions. They
        are intended to be callable from the Test Method environment directly and 
        will also be the underlying support for DataArray class math operations
        associated with the expression processor. 

	History:
	11-04-96 .KSF.	Created.

  ***************************************************************************** */
#include <primitives.h>

const int32 EVM_minimum_FFT_samples = 16;      // 2 to the 4th power. Limited by FFTs
const int32 EVM_maximum_FFT_samples = 1048576; // 2 to the 20th power. Limited by FFTs.
const int32 EVM_minimum_bin_number = 0;        // Bins always start at 0.

struct EVM_SineCosinePair {         // Struct for cartesion cordinate system.
    double Cosine;                  // Cosine component for Fourier transforms.
    double Sine;                    // Sine component for Fourier transforms.
    };

struct EVM_MagPhasePair {          // Struct for polar cordinate system
    double Magnitude;               // Magnitude of vector. 
    double Phase;                   // Phase of vector.
    };

struct EVM_SineCosineMag {         // Struct for individual harmonic data.
    double Cosine;                  // Cosine component for Fourier transforms.
    double Sine;                    // Sine component for Fourier transforms.
    double Magnitude;               // Magnitude of data vector. 
    };

class EVM_DFTResultsData {         // Struct for Complete DFT data
   public:
     EVM_DFTResultsData ();         // Constructor. 
     ~EVM_DFTResultsData ();        // Destructor.
     double DCOffset;                // DC offset of entire waveform. Same as average.
     double TotalSignalRMS;          // RMS of entire signal inculding all harmonics.
     double TotalNonHarmonicRMS;     // RMS of entire signal minus specified harmoinics. Noise.
     EVM_SineCosineMag *HarmonicData;// Pointer to harmonic data array.
   private:
     int32 NumberOfHarmonics;       // Current size of HarmonicData array;
   };

/* The following set of functions are the basic array math operations. They involve at least one array
  component and all have both floating point and integer overloads. Each set has array to array math and
  array to scalar math. */


/*This set of functions are specilized filters and are used exclusively for telecom devices. Their purpose is to
  remove the non-critical noise components that are the result of the response of the telephone equipment and
  that of the human ear. There are two standards for this filter since the telephone equipment is different in
  various parts of the world; Noth America uses the "C-message" while europe uses the "Psophometric" weights.
  Other than the slightly different filter weights the translation process is the same. Both input and output
  arrays must be the same size and at least 35 elements long or the results are non-repeatable. */
// Filters using the C-message weights.

// Returns average of double input array.
double  EVM_AveArray    (const double InputArray[], const int32 ArraySize);


/* This set of functions perform bi-directional tranformations between polar coordinate (magnitude and angle)
   system and cartesion coordinates (x and y components) system. */
// Transforms polar to cart.
void EVM_PolToCartArray (EVM_SineCosinePair ResultArray[], const EVM_MagPhasePair   InputArray[],
                          const int32 ArraySize);

/*This set of functions performs bi-directional tranformations between the time domain and the frequency
  domain. A time domain array is one in which the array index represents a consistant time interval. This
  is the form of the data that is read from a sampling instrument such as the ASPU/HR measure. It is also
  the form of the data that is feed to a synthesizer instrument such as the ASPU-HR source. In the time
  domain array there will be many samples. The number of samples depends greatly on the application but
  is typicaly between 64 and 2048. DSP requires that these samples have very precise spacing. A great deal
  of DSP (Digital Signal Processing) is performed in a different domain; specifically the frequency domain.
  Data in this form dictates that the array index represents a consistent frequency interval instead of a
  time interval. The process of transforming data from the time domain to the frequency domain is one of
  separating out the individual frequency components that act together to form the time domain image. This
  separation into discrete frequencies provides an easy mechanism for testing the quality and integrity of
  the time domain image. The transformation process is called a Fourier Transform. In its simplest form,
  the fourier transform takes the form of the Fourier Volt Meter. This operation takes the time domain
  data and extracts the sine and cosine values for the specified bin. A bin is the consistent frequency
  interval mentioned above which is the basis for the frequency domain view. As such, it is also the index
  value of the frequency domain array produced by the transformation. A bin can be best described as the 
  number of cycles completed within the UTP (Unit Test Period). The UTP is the time duration for the 
  sampling processes. Bin 1 then represent the magnitude of the sine and cosine wave that completes one
  full cycle within the UTP. Bin 2 represents the magnitude of the sine and cosine wave that completes
  2 cycles within the UTP. This process repeats until you reach the number "sample points / 2". This last
  point is the Nyquist Frequency and is the largest bin possible given the number of samples. There can
  be only integer numbers for bins. For instance, if a waveform where to complete 1.5 cycles in the UTP
  then the set of sampled data is said to be non-coherent. This means that the energy in the in-between
  bins is smeared over lots of integer frequency bins. One major rule in DSP testing is to avoid 
  non-coherent sampling. There are very few exceptions to this rule.
  The FVM calculates the sine and cosine pair for a given bin. If a loop were made over all bins then
  the result would be a frequecy domain view of the time domain input. This is a slow process so the FFT
  (Fast Fourier Transform) was created to extract all frequency components. It operates much faster
  but has the sometimes significant restriction in that the number of samples for an FFT must always
  be a power of 2, i.e., ...,64,128,256,512,.... */

/* EVM_FVM (Fourier Volt Meter) transforms a time domain array of points into a sine, cosine and magnitude
   triplet which correspond to the frequency bin specified in "BinNumber". Please see above for a brief
   description of what frequency bins are and their relationships. The sine and cosine output pair is
   the cartesian coordinate system representation of the phase and magnitude for the selected bin. The
   number of samples (i.e. NumberOfsamples argument) can be any integer in the range of 16 to 1048576. The
   BinNumber input argument specifies the fourier bin of interest and must be in the range of "0" (DC
   component) to "NumberOfSamples / 2"(Nyquist bin).  The input parameter "NumberOfSamples" specifies
   the size of the TimeDomainArray. */
void EVM_FVM (EVM_SineCosineMag &Magnitude, const double TimeDomainArray[], const int32 NumberOfSamples,
                const int32 BinNumber);

/* EVM_ FFT (Fast Fourier Transform) transforms a time domain array of points into the sine and cosine pairs
   of the frequency components for each of the Fourier bins. Please see above for a brief description of
   what frequency bins are and their relationships. The sine and cosine output pairs are the cartesian 
   coordinate system representation of the phase and magnitude of each of the bins. All FFTs, including 
   this one, require that the number of samples (i.e. NumberOfsamples argument) must be a power of 2.
   Furthermore only values between 16 and 1048576 inclusive are legal. The FreqDomainArray may be one half
   the size of the TimeDomainArray since only frequency bins from 0 to (NumberOfSamples / 2) are valid.
   The input parameter "NumberOfSamples" specifies the size of the TimeDomainArray. */
void EVM_FFT (EVM_SineCosinePair FreqDomainArray[], const double TimeDomainArray[],
                const int32 NumberOfSamples);

/* EVM_MagFFT (Magnitude Fast Fourier Transform) transforms a time domain array of points into the magnitude
   of the frequency components for each of the Fourier bins. Please see above for a brief description of
   what frequency bins are and their relationships. The magnitude is defined as the square root of the
   sum of the squares of the sine and cosine components. This is the same as the magnitude element in
   the polor coordinate system. All FFTs, including this one, require that the number of samples 
   (i.e. NumberOfsamples argument) must be a power of 2. Furthermore only values between 16 and 1048576
   inclusive are legal. The FreqDomainArray may be one half the size of the TimeDomainArray since only
   frequency bins from 0 to (NumberOfSamples / 2) are valid. The input parameter "NumberOfSamples"
   specifies the size of the TimeDomainArray. */
void EVM_MagFFT (double FreqDomainarray[], const double TimeDomainArray[], const int32 NumberOfSamples);

/* EVM_PowFFT ( Power Fast Fourier Transform) transforms a time domain array of points into the "power"
   of the frequency components for each of the Fourier bins. Please see above for a brief description
   of what frequency bins are and their relationships. The results of this operation are not strictly
   power since there is no calculation involving impedance. The results are more precisely in units
   of voltage squared. When calculations involving the results of this operation relate one bin to an
   other bin or a group of other bins, the impedance factors out and it is a direct measure of power
   ratios. All FFTs, including this one, require that the number of samples 
   (i.e. NumberOfsamples argument) must be a power of 2 between 16 and 1048576 inclusive. The FreqDomainArray
   may be one half the size of the TimeDomainArray since only frequency bins from 0 to (NumberOfSamples / 2)
   are valid. The input parameter "NumberOfSamples" specifies the size of the TimeDomainArray. */
void EVM_PowFFT (double FreqDomainArray[], const double TimeDomainArray[], const int32 NumberOfSamples);

/* EVM_InvFFT ( Inverse Fast Fourier Transform) transforms a frequency domain array of sine and cosine pairs
   into the time domain. It is the complement to the FFT operation. Please see above for a brief
   description of what frequency bins are and their relationships. The input array (freqDomainArray) must
   be in sine and cosine pairs. these are shown in the SineCosinePair structure above. All FFTs, including
   this one, require that the number of samples (i.e. NumberOfsamples argument) must be a power of 2
   between 16 and 1048576 inclusive. The TimeDomainArray must be at least twice the number of elements of the
   Frequency domain array. The input parameter "NumberOfSamples" specifies the size of the FreqDomainArray.
    */
void EVM_InvFFT (double TimeDomainArray[], const EVM_SineCosinePair FreqDomainArray[],
                   const int32 NumberOfSamples);

#endif				/* #ifndef ARRAYMATH_HXX */







