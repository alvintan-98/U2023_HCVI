


namespace LTXC
{
	//-----------------------------------------------------------------------------
	//!
	//! This is the interface definitions for a general purpose converstation library.
	//!
	//-----------------------------------------------------------------------------

	namespace Math
	{
	  const double* MagRatioTodB(const double* dataBegin,const double* dataEnd, double* result);
	  void dBToMagRatio(const double* dataBegin,const double* dataEnd, double* result);
	  const double* PowerRatioTodB(const double* dataBegin,const double* dataEnd, double* result);
	  void dBToPowerRatio(const double* dataBegin,const double* dataEnd, double* result);
	  const double* MagRatioTodBc(const double* dataBegin,const double* dataEnd,double maxRatio, double* result);
	  void MaskBits(const unsigned int* in_arr, unsigned int* out_arr, unsigned int mask, unsigned int mask_len,
			  unsigned int incr1, unsigned int start2, unsigned int incr2, unsigned int len);

	};
};

