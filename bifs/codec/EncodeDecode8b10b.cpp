// ****************************** Unison ***************************************
// EncodeDecode8b10b.cpp
// Source for 8b10b encode decode buit in functiona
// ****************************** Unison ***************************************

#include "Unison.h"
#include <MtStack.h>
#include "list"
#include "bitset"
#include "VarSites.h"
#include "stdint.h"
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include "internal/EncodeDecode8b10bIntr.h"

void static msgEncode8b( int index, int symbol, LTXC::ERR_TYPE_8B10B err_type, SITE site)
{
    UTL_ErrorValueList values;
    if(err_type ==  LTXC::UNKNOWN_8B_CTRL)
    {
        values.push_back( UTL_ErrorValueInfo("CtrlSymbArray index", IntS(index)) );
        values.push_back( UTL_ErrorValueInfo("Symbol", IntS(symbol)) );
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "UTL_CODEC::Encode8b10b function - "
                        "Non valid  8b control symbol occured during decoding.", UTL_VOID,
                        site, values, __FILE__, __LINE__);
    }
    else if(err_type ==  LTXC::CTRL_SYMB_INDEX_ERR)
    {
        values.push_back( UTL_ErrorValueInfo("Index", IntS(index)) );
        values.push_back( UTL_ErrorValueInfo("CtrlSymbArray[Index][0]", IntS(symbol)) );
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "UTL_CODEC::Encode8b10b function - "
                        "CtrlSymb position is wrong:\n"
                        "    It should not be less than previous position and more than InputArray8b size.", UTL_VOID,
                        site, values, __FILE__, __LINE__);
    }
}


static void encode8b10b_m (UTL_MT_StackS& stack)
{
    const unsigned int *input_from, *input_to;
    const unsigned int *ctrlsymb_from, *ctrlsymb_to;
    unsigned int       *result_from, *result_to;
    int ctrlSymbCnt, dataSymbCnt; 
    int err_index, err_symb;

    stack.PopConstUnsigned (input_from, input_to);
    dataSymbCnt = stack.PopIntS();
    stack.PopConstUnsigned (ctrlsymb_from, ctrlsymb_to);
    ctrlSymbCnt = stack.PopIntS();
    int arrFormat = stack.PopIntS();
    int runnig_disparity = stack.PopIntS();
    stack.PopUnsigned (result_from, result_to);

    int err_type = LTXC::Codec::Encode8b10b(input_from,dataSymbCnt,
                                            ctrlsymb_from,ctrlSymbCnt,
                                            result_from,
                                            arrFormat, runnig_disparity,
                                            err_index, err_symb);
    if (err_type) 
        msgEncode8b(err_index,err_symb,(LTXC::ERR_TYPE_8B10B)err_type,stack.GetSite());   
}


UnsignedS1D UTL_CODEC::Encode8b10b(const UnsignedS1D& InputArray8b, const UnsignedS2D& CtrlSymbArray,
                               Format10bS ArrFormat, RunnnigDisparityS RD)
{
    UTL_TRACE_BIFS_SSITE();
    
    const unsigned int *input_from, *input_to;
    const unsigned int *ctrlsymb_from, *ctrlsymb_to;
    unsigned int       *result_from, *result_to;
    int result_size, ctrlSymbCnt, dataSymbCnt; 
    int err_index, err_symb;
    //CtrlSymbArray(N,2) is two dimension array and N - is dim2
    ctrlSymbCnt = CtrlSymbArray.GetSize(2);
    dataSymbCnt = InputArray8b.GetSize();

    if (ArrFormat == ONE_SYMBOL)
        result_size = dataSymbCnt + ctrlSymbCnt;
    else
    {
        result_size = (dataSymbCnt + ctrlSymbCnt)/2;
        if ( (dataSymbCnt + ctrlSymbCnt) & 1) // odd number
            result_size++;
    }

    UnsignedS1D Result(result_size,0);
    InputArray8b.GetPointers(input_from,input_to);
    CtrlSymbArray.GetPointers(ctrlsymb_from,ctrlsymb_to);
    Result.GetPointers(result_from,result_to);

    if ( ((input_from && input_to) || dataSymbCnt == 0)
        && ((ctrlsymb_from && ctrlsymb_to) || ctrlSymbCnt == 0)
        && (result_from && result_to) )
    {
        int err_type = LTXC::Codec::Encode8b10b(input_from,dataSymbCnt,
                                     ctrlsymb_from,ctrlSymbCnt,
                                     result_from,
                                     (int)ArrFormat, (int)RD,
                                     err_index, err_symb);
        if (err_type)
            msgEncode8b(err_index,err_symb,(LTXC::ERR_TYPE_8B10B)err_type,NO_SITES);   
    }   
    return Result;
}

UnsignedM1D UTL_CODEC::Encode8b10b(const UnsignedM1D& InputArray8b, const UnsignedM2D& CtrlSymbArray,
                               Format10bS ArrFormat, RunnnigDisparityS RD)
{
    UTL_TRACE_BIFS_MSITE();

    IntS Result_size; 
    IntS CtrlSymbCnt = CtrlSymbArray.GetSize(2);
    IntS DataSymbCnt = InputArray8b.GetSize();
    
    if (ArrFormat == ONE_SYMBOL)
        Result_size = DataSymbCnt + CtrlSymbCnt;
    else
    {
        Result_size = (DataSymbCnt + CtrlSymbCnt)/2;
        if ( (DataSymbCnt + CtrlSymbCnt) & 1) // odd number
            ++Result_size;
    }
    
    UnsignedM1D Result(Result_size,0);

    IntS ArrFormat_s ((int)ArrFormat);
    IntS RD_s ((int)RD);
    UTL_MT_Stack stack;
    stack.Push (InputArray8b);
    stack.Push (DataSymbCnt);
    stack.Push (CtrlSymbArray);
    stack.Push (CtrlSymbCnt);
    stack.Push (ArrFormat_s);
    stack.Push (RD_s);
    stack.Push (Result);
    UTL_MT_Execute (encode8b10b_m, stack);
    return Result;
}

static void decode10b8b_m (UTL_MT_StackS& stack)
{
    const unsigned int *input_from, *input_to;
    unsigned int       *ctrlsymb_from, *ctrlsymb_to;
    unsigned int       *result_from, *result_to;
    int result_size, ctrlSymbCnt, dataSymbCnt; 
    int err_index, err_symb;
    
    stack.PopConstUnsigned (input_from, input_to);
    dataSymbCnt = stack.PopIntS();
    stack.PopUnsigned (ctrlsymb_from, ctrlsymb_to);
    IntS& CtrlSymbCnt = stack.PopIntS();
    int arrFormat = stack.PopIntS();
    stack.PopUnsigned (result_from, result_to);
    IntS& Result_size = stack.PopIntS();
    UnsignedS& Error = stack.PopUnsignedS();

    ctrlSymbCnt = CtrlSymbCnt;
    result_size = Result_size;

    int err_type = LTXC::Codec::Decode10b8b(input_from,dataSymbCnt,
                                            ctrlsymb_from,ctrlSymbCnt,
                                            result_from,result_size,
                                            arrFormat,
                                            err_index, err_symb);
    if (err_type)
    {
        // bit 0,1 is error_type (DISPARITY_10B_ERR, UNKNOWN_10B) and bits 2-31 - error_index 
        Error = ((err_index) << 2) | (err_type  & 3);
    }
    CtrlSymbCnt = ctrlSymbCnt;
    Result_size = result_size;
}


UnsignedS1D UTL_CODEC::Decode10b8b(const UnsignedS1D& InputArray10b, UnsignedS2DRef CtrlSymbArray,
                        UnsignedS& Error, Format10bS ArrFormat)
{
    UTL_TRACE_BIFS_SSITE();
    
    const unsigned int *input_from, *input_to;
    unsigned int *ctrlsymb_from, *ctrlsymb_to;
    unsigned int *result_from, *result_to;
    int result_size = 0, ctrlSymbCnt=0, dataSymbCnt; 
    int err_index, err_symb;

    dataSymbCnt = InputArray10b.GetSize();
    if (ArrFormat == TWO_SYMBOL)
        dataSymbCnt *= 2;
    
    CtrlSymbArray.Resize(dataSymbCnt,2,SV_CONTENT_LOSE);
    UnsignedS1D Result(dataSymbCnt);
   
    InputArray10b.GetPointers(input_from,input_to);
    CtrlSymbArray.GetPointers(ctrlsymb_from, ctrlsymb_to);
    Result.GetPointers(result_from, result_to);
   
    if ( (input_from && input_to) 
        && (ctrlsymb_from && ctrlsymb_to) 
        && (result_from && result_to) )
    {
        int err_type = LTXC::Codec::Decode10b8b(input_from,dataSymbCnt,
                                                ctrlsymb_from,ctrlSymbCnt,
                                                result_from,result_size,
                                                (int)ArrFormat,
                                                err_index, err_symb);
        if (err_type)
        {
            // bit 0,1 is error_type (DISPARITY_10B_ERR, UNKNOWN_10B) and bits 2-31 - error_index 
            Error = ((err_index) << 2) | (err_type  & 3);
        }
    }   
    CtrlSymbArray.ResizeDimension(2,ctrlSymbCnt,SV_CONTENT_KEEP);
    Result.Resize(result_size,SV_CONTENT_KEEP);
    return Result;
}

UnsignedM1D UTL_CODEC::Decode10b8b(const UnsignedM1D& InputArray10b, UnsignedM2DRef CtrlSymbArray,
                        UnsignedM& Error, Format10bS ArrFormat)
{
    UTL_TRACE_BIFS_MSITE();
    IntM Result_size(0), CtrlSymbCnt(0);
    
    IntS DataSymbCnt = InputArray10b.GetSize();
    if (ArrFormat == TWO_SYMBOL)
        DataSymbCnt *= 2;
    
    CtrlSymbArray.Resize(DataSymbCnt,2,SV_CONTENT_LOSE);
    UnsignedM1D Result(DataSymbCnt);
    Error = 0;
    
    IntS ArrFormat_s ((int)ArrFormat);
    UTL_MT_Stack stack;
    stack.Push (InputArray10b);
    stack.Push (DataSymbCnt);
    stack.Push (CtrlSymbArray);
    stack.Push (CtrlSymbCnt);
    stack.Push (ArrFormat_s);
    stack.Push (Result);
    stack.Push (Result_size);
    stack.Push (Error);
    UTL_MT_Execute (decode10b8b_m, stack);

    IntS1D CtrlSymbCntArr (ActiveSites.GetNumSites());
    IntS1D Result_sizeArr (ActiveSites.GetNumSites());
    int i = 0;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si, ++i)
    {
        CtrlSymbCntArr[i] = CtrlSymbCnt[*si];
        Result_sizeArr[i] = Result_size[*si];
    }

    CtrlSymbArray.ResizeDimension(2,MATH.Max(CtrlSymbCntArr),SV_CONTENT_KEEP);
    Result.Resize(MATH.Max(Result_sizeArr),SV_CONTENT_KEEP);
    return Result;
}



