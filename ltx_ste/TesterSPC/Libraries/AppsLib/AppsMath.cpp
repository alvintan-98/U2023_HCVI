#include "wrappers.h"

using namespace std;

namespace LTXCapps
{
    FloatS1D MergeSiteDataIntoScalarHistogram(FloatM1D FloatArray)
    {
        Sites SavedSites = ActiveSites;
	SiteIter site_iter = SavedSites.Begin();
	IntS NumPointsPerSite = FloatArray.GetSize(), NumSites = SavedSites.GetNumSites();
	IntS NumPoints = NumPointsPerSite;
	FloatS1D ScalarArray(NumPoints,0.0);
	RWFloatS1DIter scalar_array = ScalarArray.Begin();
	for (site_iter.Begin(); !site_iter.End(); ++site_iter)
	{
	    SITE current_site = site_iter.GetValue();
	    RWFloatS1DIter float_array = FloatArray[current_site].Begin();
	    scalar_array.Begin();
	    for (int i=0;i<NumPointsPerSite;++i, ++scalar_array, ++float_array)
	    {
	        *scalar_array += *float_array;
	    }
	}
        return (ScalarArray);
    }
    void mMergeSiteDataIntoScalarHistogram(ArrayOfBoolS RowEnable, ArrayOfFloatM1D FloatArray, ArrayOfFloatS1D &ScalarArray,
        FloatS &OverAllMin, FloatS &OverAllMax)
    {
        IntS NumRows = FloatArray.GetSize(), i;
        //OverAllMin = OverAllMax = 0;
	      RArrayOfBoolSIter row_enable = RowEnable.Begin();
	      RArrayOfFloatM1DIter float_array = FloatArray.Begin();
	      RWArrayOfFloatS1DIter scalar_array = ScalarArray.Begin();
	      for (i=0;i<NumRows;++i,++row_enable,++float_array,++scalar_array)
	          if (*row_enable) 
            {
                *scalar_array = MergeSiteDataIntoScalarHistogram(*float_array);
                FloatS LocalMax = MATH.Max(*scalar_array), LocalMin = MATH.Min(*scalar_array);
                OverAllMax = OverAllMax >= LocalMax ? OverAllMax : LocalMax;
                OverAllMin = OverAllMin <= LocalMin ? OverAllMin : LocalMin;
                
            }
    }
    void CheckOutputFloatM1D(FloatM1D &val, IntS num_samples)
    //   Example code to iterate through sites and fill a multisite array that is an output.
    {
        IntS i;
        FloatS a_value;
        
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        val.Resize(num_samples);  // does the second dim, not the first, which is the site dim
        
            for (site_iter.Begin(); !site_iter.End(); ++site_iter)
            {
                RWFloatS1DIter i1 = val[*site_iter].Begin();
                for(i=0; i<num_samples; ++i,++i1) 
                {
                    *i1 = FloatS(double(int(*site_iter)*i));
                }
            }
    
    }
    FloatM2D M1D_to_M2D(FloatM1D ArrayM1D)
    {
        FloatM2D ArrayM2D;
        IntS i, num_samples = ArrayM1D.GetSize();
        ArrayM2D.Resize(1,num_samples);
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter)
            {
                RWFloatS1DIter i1 = ArrayM1D[*site_iter].Begin();
                RWFloatS2DIter i2 = ArrayM2D[*site_iter].Begin();
                RWFloatS1DIter i3 = (*i2).Begin();
                for(i=0; i<num_samples; ++i,++i1,++i3)
                {
                    FloatS val_i1 = *i1;
                    *i3 = *i1;
                    FloatS1D val_i2 = *i2;
                    FloatS val_i3 = *i3;
                }
            }
    return ArrayM2D;
    }
    FloatM1D Slice_M2D_to_M1D(FloatM2D ArrayM2D, IntS dim)
    {
        FloatM1D ArrayM1D;
        IntS i, num_samples=ArrayM2D.GetSize(dim);
        ArrayM1D.Resize(num_samples);
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter)
            {
                RWFloatS1DIter i1 = ArrayM1D[*site_iter].Begin();
                RWFloatS2DIter i2 = ArrayM2D[*site_iter].Begin();
                if (dim == 1)
                {
                    RWFloatS1DIter i3 = (*i2).Begin();    
                    for(i=0; i<num_samples; ++i,++i1,++i3)
                    {
                        *i1 = *i3;
                    }
                }
                else
                {
                     for(i=0; i<num_samples; ++i,++i1,++i2)
                    {
                        *i1 = (*i2)[0];
                    }
                }
            }
    return ArrayM1D;
    }
    UnsignedM1D mFloatToUnsigned(FloatM1D FloatArray, UnsignedS NumberOfBits=8)
    //The number of significant bits in the value including the sign
    //Output is in 2's complement
    {
        IntS i,num_samples = FloatArray.GetSize();
        FloatS1D a_value;
        UnsignedM1D WordArray;
        IntS1D w_value;
        a_value.Resize(1);
        w_value.Resize(1);
        
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        WordArray.Resize(num_samples);  // does the second dim, not the first, which is the site dim
        
            FloatM ScaleFactor = MATH.Max(MATH.Abs(FloatArray));
            for (site_iter.Begin(); !site_iter.End(); ++site_iter)
            {
                RFloatS1DIter i1 = FloatArray[*site_iter].Begin();
                RWUnsignedS1DIter i2 = WordArray[*site_iter].Begin();
                for(i=0; i<num_samples; ++i,++i1,++i2) 
                {
                    a_value[0] = *i1;
                    *i2 = CONV.FloatToFractionalInt (FloatS(*i1), NumberOfBits, FloatS(ScaleFactor[*site_iter]));
                }
            }
        return(WordArray);
    }
    FloatM1D MathDetermineFrequency(FloatM1D InputArray,FloatM SamplingFrequency,FloatM FrequencyOffset,FloatM1D &FftArray)
    {
        FloatM1D Results(9);
        FftArray.Resize(InputArray.GetSize()/2+1);
        if (!FrequencyOffset.Valid() ) FrequencyOffset = 0.0;
        return MATH.MeasureFrequency(InputArray,SamplingFrequency,FrequencyOffset,FftArray);
    }
    FloatM1D Scalar2Db(FloatM1D InArray)
    {
        FloatM1D OutArray;
        OutArray.Resize(InArray.GetSize());
        OutArray = MATH.Log(InArray+1e-16);
        return MATH.Log(InArray+1e-16);
    }
    BoolM AllValuesValid(FloatM1D InputArray)
    {
        BoolM AllValid = true;
        IntS i, num_elements = InputArray.GetSize();
        SiteIter site_iter = ActiveSites.Begin();
        for (site_iter.Begin(); !site_iter.End(); ++site_iter)
        {
            SITE current_site = site_iter.GetValue();
            if (InputArray[current_site] == UTL_VOID)
            {
                AllValid[current_site] = false;
                continue;
            }
            RFloatS1DIter input_array = InputArray[current_site].Begin();
            for(input_array.Begin();!input_array.End();++input_array)
            {
                FloatS a_value=*input_array;
                if (a_value == DIGITAL.GetInvalidFloatValue()) 
                {
                    AllValid[current_site] = false;
                    break;
                }
            }
        }
        return (AllValid);
    }
    BoolM1D mAllValuesValid(ArrayOfBoolS RowEnable, ArrayOfFloatM1D InputArray)
    {
        IntS i, num_rows = InputArray.GetSize();
        BoolM1D AllValid;
        AllValid.Resize(num_rows);
        RArrayOfBoolSIter row_enable = RowEnable.Begin();
        RArrayOfFloatM1DIter input_array = InputArray.Begin();
        for(i=0;i<num_rows;++i,++row_enable,++input_array) 
        { 
            if (*row_enable) AllValid.SetValue(i,AllValuesValid(*input_array)); 
        }
        return(AllValid);
    }
    FloatM1D GetArraySlice(FloatM1D InputArray, IntS StartIndex, IntS StopIndex)
    {
        FloatM1D OutputArray(StopIndex+1-StartIndex);
        IntS i;
        for(i=StartIndex;i<StopIndex+1-StartIndex;++i)
        {
            OutputArray.SetValue(i-StartIndex,InputArray[i]);
        }
        return(OutputArray);
    }
    void mGetArraySlice(ArrayOfBoolS RowEnable, ArrayOfFloatM1D InputArray, ArrayOfIntS StartIndex, 
        ArrayOfIntS StopIndex, ArrayOfFloatM1D &OutputArray)
    {
        RArrayOfBoolSIter row_enable = RowEnable.Begin();
        RArrayOfFloatM1DIter input_array = InputArray.Begin();
        RArrayOfIntSIter start_index = StartIndex.Begin();
        RArrayOfIntSIter stop_index = StopIndex.Begin();
        RWArrayOfFloatM1DIter output_array = OutputArray.Begin();
        IntS i, num_rows = InputArray.GetSize();
        for (i=0;i<num_rows;++i,++row_enable,++input_array,++start_index,++stop_index,++output_array)
        {
            if (*row_enable)
            {
                *output_array = GetArraySlice(*input_array,*start_index,*stop_index);
            //FloatM1D RowArray = GetArraySlice(*input_array,*start_index,*stop_index);
            //*output_array = RowArray;
            }
        }
    }
    FloatM1D ConcatArrays(FloatM1D SrcArray, FloatM1D DestArray)
    {
        IntS num_src_elements=SrcArray.GetSize(), num_dest_elements=DestArray.GetSize();
        FloatM1D newOutputArray(num_src_elements+num_dest_elements);
        SiteIter site_iter = ActiveSites.Begin();
        for (site_iter.Begin(); !site_iter.End(); ++site_iter)
        {
            SITE current_site = site_iter.GetValue();
            RWFloatS1DIter new_output_array = newOutputArray[current_site].Begin();
            RWFloatS1DIter dest_array = DestArray[current_site].Begin();
            RWFloatS1DIter src_array = SrcArray[current_site].Begin();
            for(IntS i=0;i<num_dest_elements;++i,++dest_array,++new_output_array) *new_output_array = *dest_array;
            for(IntS i=0;i<num_src_elements;++i,++src_array,++new_output_array) *new_output_array = *src_array;
        }
        return(newOutputArray);
    }
    void mConcatArrays(ArrayOfBoolS RowEnable, ArrayOfFloatM1D SrcArray, ArrayOfFloatM1D DestArray, ArrayOfFloatM1D &OutputArray)
    {
        RArrayOfBoolSIter row_enable = RowEnable.Begin();
        RWArrayOfFloatM1DIter src_array=SrcArray.Begin(), dest_array=DestArray.Begin(), output_array=OutputArray.Begin();
        IntS i, num_rows = RowEnable.GetSize();
        for(i=0;i<num_rows;++i,++row_enable,++src_array,++dest_array,++output_array)
        {
            if (*row_enable)
            {
                *output_array = ConcatArrays(*src_array,*dest_array);
            }
        }
    }
    FloatS1D MergeSitesToScalar(FloatM1D InputArray)
    {
        FloatS1D OutputArray;
        IntS N=InputArray.GetSize(),i=0;
        SiteIter site_iter = ActiveSites.Begin();
        for (site_iter.Begin(); !site_iter.End(); ++site_iter)  ++i;
        N *= i;
        OutputArray.Resize(N);
        RWFloatS1DIter output_array = OutputArray.Begin();
        for (site_iter.Begin(); !site_iter.End(); ++site_iter)
        {
            SITE current_site = site_iter.GetValue();
            RFloatS1DIter input_array=InputArray[current_site].Begin();
            for (input_array.Begin();!input_array.End();++input_array,++output_array) *output_array = *input_array;
        }
        return (OutputArray);
    }
    void mMergeSitesToScalar(ArrayOfBoolS RowEnable,ArrayOfFloatM1D InputArray,ArrayOfFloatS1D &OutputArray)
    {
        RArrayOfFloatM1DIter input_array=InputArray.Begin();
        RWArrayOfFloatS1DIter output_array=OutputArray.Begin();
        RArrayOfBoolSIter row_enable = RowEnable.Begin();
        IntS i,num_rows = RowEnable.GetSize();
        for(i=0;i<num_rows;++i,++row_enable,++input_array,++output_array)
        {
            if (*row_enable)
                *output_array = MergeSitesToScalar(*input_array);
        }
    }
}

