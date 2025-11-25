namespace LTXC
{
	namespace Vp
	{
		// returns an absolute value of <value>
		template <class T> T Abs(const T& value)
		{
			return (value < 0   ?   -value  :  value);
		}
		// returns max value among selected elements of <array_input>
		template <class T> T Max(const T* array_input, unsigned int Incr, unsigned int Len)
		{
			T tmpMax = *array_input;
			for (unsigned int i = 0; i < Len; ++i, array_input += Incr)
			{
				if (*array_input > tmpMax) tmpMax = *array_input;
			}
			return (tmpMax);
		}
		// returns min value among selected elements of <array_input>
		template <class T> T Min(const T* array_input, unsigned int Incr, unsigned int Len)
		{
			T tmpMin = *array_input;
			for (unsigned int i = 0; i < Len; ++i, array_input += Incr)
			{
				if (*array_input < tmpMin) tmpMin = *array_input;
			}
			return (tmpMin);
		}
		// returns absolute max value among selected elements of <array_input>
		template <class T> T AbsMax(const T* array_input, unsigned int Incr, unsigned int Len)
		{
			T tmpMax = Abs(*array_input);
			T absVal;
			for (unsigned int i = 0; i < Len; ++i, array_input += Incr)
			{
				absVal = Abs(*array_input);
				if (absVal > tmpMax) tmpMax = absVal;
			}
			return (tmpMax);
		}
		// returns absolute min value among selected elements of <array_input>
		template <class T> T AbsMin(const T* array_input, unsigned int Incr, unsigned int Len)
		{
			T tmpMin = Abs(*array_input);
			T absVal;
			for (unsigned int i = 0; i < Len; ++i, array_input += Incr)
			{
				absVal = Abs(*array_input);
				if (absVal < tmpMin) tmpMin = absVal;
			}
			return (tmpMin);
		}
		// returns scalar variable equal to the array index of the largest element of <array1>.
		template <class T> unsigned int IndexMax(const T* array_input, unsigned int Incr, unsigned int Len)
		{
			T tmpMax = *array_input;
			unsigned int scalar = 0;
			for (unsigned int i = 0; i < Len; ++i, array_input += Incr)
			{
				if (*array_input > tmpMax){ scalar = i; tmpMax = *array_input; }
			}
			return (scalar * Incr);
		}
		// returns scalar variable equal to the array index of the smallest element of <array1>.
		template <class T> unsigned int IndexMin(const T* array_input, unsigned int Incr, unsigned int Len)
		{
			T tmpMin = *array_input;
			unsigned int scalar = 0;
			for (unsigned int i = 0; i < Len; ++i, array_input += Incr)
			{
				if (*array_input < tmpMin){ scalar = i; tmpMin = *array_input; }
			}
			return (scalar * Incr);
		}
		// returns scalar variable equal to the array index of the selected elements of <array1> 
		// with the largest absolute value.
		template <class T> unsigned int IndexAbsMax(const T* array_input, unsigned int Incr, unsigned int Len)
		{
			T valMax = Abs(*array_input);
			unsigned int scalar = 0;
			T valAbs;
			for (unsigned int i = 0; i < Len; ++i, array_input += Incr)
			{
				valAbs = Abs(*array_input);
				if (valAbs > valMax){ scalar = i; valMax = valAbs; }
			}
			return (scalar * Incr);
		}
		// returns scalar variable equal to the array index of the selected elements of <array1> 
		// with the smallest absolute value.
		template <class T> unsigned int IndexAbsMin(const T* array_input, unsigned int Incr, unsigned int Len)
		{
			T valMin = Abs(*array_input);
			unsigned int scalar = 0;
			T valAbs;
			for (unsigned int i = 0; i < Len; ++i, array_input += Incr)
			{
				valAbs = Abs(*array_input);
				if (valAbs < valMin){ scalar = i; valMin = valAbs; }
			}
			return (scalar * Incr);
		}
		// compares two vectors, element-by-element, and returns the results to a third vector
		// if equal - 1, else 0.
		template <class T> void CompareEqual(const T* array1, unsigned int Incr1,
										   const T* array2, unsigned int Incr2,
										   T* array3, unsigned int Incr3, unsigned int Len)
		{
			for (unsigned int i = 0; i < Len; ++i, array1 += Incr1, array2 += Incr2, array3 += Incr3)
			{
				if (*array1 == *array2){ *array3 = 1; }
				else { *array3 = 0; }
			}
		}
		// compares two vectors, element-by-element, and returns the results to a third vector
		// if great or equal - 1, else 0.
		template <class T> void CompareGreaterOrEqual(const T* array1, unsigned int Incr1,
										   const T* array2, unsigned int Incr2,
										   T* array3, unsigned int Incr3, unsigned int Len)
		{
			for (unsigned int i = 0; i < Len; ++i, array1 += Incr1, array2 += Incr2, array3 += Incr3)
			{
				if (*array1 < *array2){ *array3 = 0; }
				else { *array3 = 1; }
			}
		}
		// compares two vectors, element-by-element, and returns the results to a third vector
		// if great - 1, else 0.
		template <class T> void CompareGreater(const T* array1, unsigned int Incr1,
										   const T* array2, unsigned int Incr2,
										   T* array3, unsigned int Incr3, unsigned int Len)
		{
			for (unsigned int i = 0; i < Len; ++i, array1 += Incr1, array2 += Incr2, array3 += Incr3)
			{
				if (*array1 > *array2){ *array3 = 1; }
				else { *array3 = 0; }
			}
		}
		// Performes matrix multiplication of selected elements of <arr1> and <arr2>. The result 
		// is being put into <arr3>
		template <class T> void MatrixMultiply(const T* arr1, unsigned int Incr1C, unsigned int Incr1R,
									 const T* arr2, unsigned int Incr2C, unsigned int Incr2R,
									 T* arr3, unsigned int Incr3C, unsigned int Incr3R,
									 unsigned int R1, unsigned int C2, unsigned int R2)
		{
			unsigned int lc1, lc2, lc3;
			unsigned int i, j, k;
			unsigned int idxu, idxv, idxy;
			T sum;
		
			lc1 = Incr1C * Incr1R * R2;
			lc2 = Incr2C * Incr2R * C2;
			lc3 = Incr3C * Incr3R * C2;
		
			for(k = 0; k < C2; ++k)
			{
				idxy = k * Incr3R;
				for(j = 0; j < R1; ++j, idxy += lc3)
				{
					sum  = 0;
					idxu = j * lc1;
					idxv = k * Incr2R;
					for(i = 0; i < R2; ++i, idxu += Incr1R, idxv += lc2)
					{
						sum  += *(arr1 + idxu) * *(arr2 + idxv);
					}
					*(arr3 + idxy) = sum;
				}
			}
		}
		// Performes an indirect addressing or table lookup. Values of <array1> 
		// become index offsets to <table_array> for insertion into <array2>.
		template <class T> int Gather(const T* table_array, unsigned int table_array_len,
									  const unsigned int* array1, unsigned int inc1, T* array2,
									  unsigned int inc2, unsigned int len)
		{
			unsigned int ii1 = 0, ii2 = 0, i, idx;
			for (i = 0; i < len; i++)
			{
				idx = *(array1 + ii1);
				if (table_array_len < idx)
				{	/*error: the array idx attempted to go beyond the length table_array_len*/
					return idx; 
				}
				*(array2 + ii2) = *(table_array + idx);
				ii1 += inc1;
				ii2 += inc2;
			}
			return -1;
		}
	};
};


