#include <Unison.h>
#include "file_functions.h"

using namespace std;
namespace LTXCapps
{
    const char *FileName="./log_file.txt";
    void CreateCustomLogFile()
    {
        LogData debug_log(FileName);
    }

    void CustomPrintHeader()
    {
        LogData debug_log(FileName,1);
        debug_log.outFile << "TesterSPC, DMDx, results....." << endl;
        debug_log.outFile << "Comment:\t" << "Site:\t" << "Mean:\t" << "Min:\t" << "Max:\t" << "StdDev" << endl;
    }
    void CustomPrintData(BoolM Enabled, BoolS DataLog, StringS Comment, FloatM Mean, FloatM Min, FloatM Max, FloatM StandardDeviation, FloatM Cpk)
    {
        const char *delim=" :\t";
        LogData debug_log(FileName,1);
        SiteIter site_iter = ActiveSites.Begin();
    
        for(site_iter.Begin(); !site_iter.End(); site_iter++) {
            SITE current_site = site_iter.GetValue();
	    if (Enabled[current_site])
            {
                debug_log.outFile << Comment <<delim<< current_site <<delim<< Mean[current_site] <<delim<< Min[current_site]
                    <<delim<< Max[current_site] <<delim<< StandardDeviation << endl;
                if(DataLog) 
                    cout << Comment <<delim<< current_site <<delim<< Mean[current_site] <<delim<< Min[current_site]
                        <<delim<< Max[current_site] <<delim<< StandardDeviation <<delim<< Cpk << endl;
            }
        }

    }
    void mCustomPrintData(ArrayOfBoolM EnableRow, ArrayOfBoolS DataLog, ArrayOfStringS Comment, ArrayOfFloatM Mean, ArrayOfFloatM Min, ArrayOfFloatM Max, ArrayOfFloatM StandardDeviation, ArrayOfFloatM Cpk)
    {
	IntS num_rows = Comment.GetSize();
	RArrayOfBoolMIter enable_row = EnableRow.Begin();
        RArrayOfBoolSIter data_log = DataLog.Begin();
	RArrayOfStringSIter comment = Comment.Begin();
        RArrayOfFloatMIter mean = Mean.Begin();
        RArrayOfFloatMIter max = Max.Begin();
        RArrayOfFloatMIter min = Min.Begin();
        RArrayOfFloatMIter std_dev = StandardDeviation.Begin();
        RArrayOfFloatMIter cpk = Cpk.Begin();
	for(IntS i=0; i<num_rows; ++i, ++enable_row, ++data_log, ++comment, ++mean, ++min, ++max, ++std_dev,++cpk)
	{
	    CustomPrintData(*enable_row, *data_log, *comment,*mean,*min,*max,*std_dev,*cpk);
	}
    }
    FloatM1D myBinaryEdgeSearch(StringS PatternName, PinML Pins, FloatM TargetValue, Parameter SpecParameter, EnumS<PARAM_MASK_TYPE> ParamMask, FloatS MinValue, FloatS MaxValue)
    {
        Spec SpecParent = SpecParameter.GetSpec();
        int SpecIndex = SpecParameter.GetSpecIndex();
        SpecCategoryInfo SpecCategory = SpecParent.GetActiveCategory();
        int SpecCategoryIndex = SpecCategory.Value;
        Mask ActiveMask = SpecParent.GetActiveMask();
        ParamMaskTypeS SpecParameterMaskType = ActiveMask.GetMask(SpecIndex);
        //Expression SpecExpression = SpecParameter.GetExpression(SpecCategoryIndex,SpecParameterMaskType);
        Expression SpecExpression = SpecParameter.GetExpression(SpecCategoryIndex,ParamMask);
        FloatM SpecParameterValue = SpecExpression.GetFloatValue();
cout << "Parameter: SpecIndex: "<<SpecIndex<<", CategoryIndex: "<<SpecCategoryIndex<<", From GetMask() MaskType: "<<SpecParameterMaskType<<", Actual MaskType: "<<ParamMask<<", Value: "<<SpecParameterValue<<endl;
        TMResultM FirstPatternResult, MinPatternResult, MaxPatternResult, PatternResult;
        BoolM TransistionFound=false;
        FloatM GrossResults;
        FloatM1D Results;
        Sites SavedSites = ActiveSites;
        SiteIter site_iter = SavedSites.Begin();
        for(site_iter.Begin(); !site_iter.End(); site_iter++) 
        {
            SITE current_site = site_iter.GetValue();
            RunTime.SetActiveSites(current_site);
            SpecParameter.SetMeasureValue(SpecParameterValue);
            FirstPatternResult = DIGITAL.TestPattern(PatternName,false);  //we don't need to datalog here
            SpecParameter.SetMeasureValue(MinValue);
            MinPatternResult = DIGITAL.TestPattern(PatternName,false);  //we don't need to datalog here
            SpecParameter.SetMeasureValue(MaxValue);
            MaxPatternResult = DIGITAL.TestPattern(PatternName,false);  //we don't need to datalog here
            FloatS new_value = SpecParameterValue[current_site];
	    while(!TransistionFound[current_site])
	    {
                PatternResult = DIGITAL.TestPattern(PatternName,false);  //we don't need to datalog here
                DigitalPatternPinStruct PinInfo = DIGITAL.GetPatternPinInfo();
                BoolM2D PinStatus = PinInfo.PinStatus;
                TransistionFound[current_site] = true;
	    }
    
        }
        RunTime.SetActiveSites(SavedSites);
    return(Results);
    }
}

