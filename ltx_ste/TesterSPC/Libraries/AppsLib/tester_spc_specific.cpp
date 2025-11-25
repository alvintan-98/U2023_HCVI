#include <Unison.h>
#include "file_functions.h"

using namespace std;
namespace LTXCapps
{
    static Sites InitialSitesEnabled;
    const char *FileName="/tmp/log_file.txt", *DataDump="/tmp/data_dump.txt";
    void CreateCustomLogFile()
    {
        LogData debug_log(FileName);
        LogData data_dump(DataDump);
        InitialSitesEnabled = ActiveSites;
    }
    void LogDataDump(PinML Pins, StringS PreFix, StringS PostFix, FloatM1D FloatArray)
    {
        LogData data_dump(DataDump,1);
        IntS j, NumPins = Pins.GetNumPins(), TotalNumSites = InitialSitesEnabled.GetNumSites();
        int i;
        PinMLIter a_pin = Pins.Begin();
        Sites SavedSites = ActiveSites;
        for (i=0;i<NumPins;++i,++a_pin)
        {
            StringS DataString;
            j=0;
            for (SiteIter site_iter = InitialSitesEnabled.Begin();!site_iter.End();++site_iter,++j)
            {
                StringS Delimeter = j==(TotalNumSites-1)?"":":";
                BoolS SiteIsEnabled = InitialSitesEnabled.IsSiteEnabled(site_iter.GetValue()), SiteIsActive=false;
                for (SiteIter saved_sites = SavedSites.Begin();!saved_sites.End();++saved_sites)
                {
                    if (*saved_sites == site_iter.GetValue())
                    {
                        SiteIsActive = true;
                        break;
                    }
                }
                if (SiteIsActive)
                {
                    FloatS1D float_array = FloatArray[site_iter.GetValue()]; 
                    FloatS Avalue = float_array[i];
                    DataString += CONV.FloatToString(Avalue)+Delimeter;
                }
                else DataString += "N/A"+Delimeter;
            }
            data_dump.outFile << PreFix << *a_pin << PostFix << DataString << endl;
        }
    }
    void mLogDataDump(ArrayOfBoolS RowEnable, ArrayOfPinML Pins, ArrayOfStringS PreFix, ArrayOfStringS PostFix, ArrayOfFloatM1D FloatArray)
    {
        IntS NumRows = RowEnable.GetSize(), i;
        RArrayOfBoolSIter row_enable = RowEnable.Begin();
        RArrayOfPinMLIter pins = Pins.Begin();
        RArrayOfStringSIter pre_fix = PreFix.Begin();
        RArrayOfStringSIter post_fix = PostFix.Begin();
        RArrayOfFloatM1DIter float_array = FloatArray.Begin();
        for(i=0;i<NumRows;++i,++pins,++pre_fix,++post_fix,++float_array,++row_enable)
        {
            if(*row_enable) LogDataDump(*pins,*pre_fix,*post_fix,*float_array);
        }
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
    
        for(site_iter.Begin(); !site_iter.End(); ++site_iter) {
            SITE current_site = site_iter.GetValue();
            if (Enabled[current_site])
            {
                debug_log.outFile << Comment <<delim<< current_site <<delim<< Mean[current_site] <<delim<< Min[current_site]
                    <<delim<< Max[current_site] <<delim<< StandardDeviation[current_site] <<delim<< Cpk[current_site] << endl;
                if(DataLog) 
                    cout << Comment <<delim<< current_site <<delim<< Mean[current_site] <<delim<< Min[current_site]
                        <<delim<< Max[current_site] <<delim<< StandardDeviation[current_site] <<delim<< Cpk[current_site] << endl;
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
    void CustomPrintScalarData(BoolS DataLog, StringS Comment, FloatM Mean, FloatM Min, FloatM Max, FloatM StandardDeviation, FloatM Cpk)
    {
        const char *delim=" :\t";
        LogData debug_log(FileName,1);
        SiteIter site_iter = ActiveSites.Begin();
        SITE current_site = site_iter.GetValue();
        debug_log.outFile << Comment <<delim<< Mean[current_site] <<delim<< Min[current_site]
            <<delim<< Max[current_site] <<delim<< StandardDeviation[current_site] <<delim<< Cpk[current_site] << endl;
        if(DataLog) 
            cout << Comment <<delim<< Mean[current_site] <<delim<< Min[current_site]
                <<delim<< Max[current_site] <<delim<< StandardDeviation[current_site] <<delim<< Cpk[current_site] << endl;
    }
    void mCustomPrintScalarData(ArrayOfBoolS EnableRow, ArrayOfBoolS DataLog, ArrayOfStringS Comment, ArrayOfFloatM Mean, ArrayOfFloatM Min, ArrayOfFloatM Max, ArrayOfFloatM StandardDeviation, ArrayOfFloatM Cpk)
    {
        IntS num_rows = Comment.GetSize();
        RArrayOfBoolSIter enable_row = EnableRow.Begin();
        RArrayOfBoolSIter data_log = DataLog.Begin();
        RArrayOfStringSIter comment = Comment.Begin();
        RArrayOfFloatMIter mean = Mean.Begin();
        RArrayOfFloatMIter max = Max.Begin();
        RArrayOfFloatMIter min = Min.Begin();
        RArrayOfFloatMIter std_dev = StandardDeviation.Begin();
        RArrayOfFloatMIter cpk = Cpk.Begin();
        for(IntS i=0; i<num_rows; ++i, ++enable_row, ++data_log, ++comment, ++mean, ++min, ++max, ++std_dev,++cpk)
        {
            if (*enable_row)
                CustomPrintScalarData(*data_log, *comment,*mean,*min,*max,*std_dev,*cpk);
        }
    }
    void PrintPinsAndValues(PinML Pins, FloatM1D FloatArray)
    {
        PinMLIter pins = Pins.Begin();
        for(SiteIter site_iter = ActiveSites.Begin(); !site_iter.End(); ++site_iter)
        {
            pins.Begin();
            for (RFloatS1DIter float_array = FloatArray[site_iter.GetValue()].Begin(); !float_array.End(); ++float_array,++pins)
                cout << "Pin: " << *pins << ": Site:" << site_iter.GetValue() << ": Value:" << *float_array << endl;
        }
    }
    void mPrintPinsAndValues(ArrayOfBoolS RowEnable, ArrayOfStringS RowComment, ArrayOfPinML Pins, ArrayOfFloatM1D FloatArray)
    {
        IntS num_rows = RowEnable.GetSize();
        RArrayOfBoolSIter row_enable = RowEnable.Begin();
        RArrayOfStringSIter row_comment = RowComment.Begin();
        RArrayOfPinMLIter pins = Pins.Begin();
        RArrayOfFloatM1DIter float_array = FloatArray.Begin();
        for (IntS i=0;i<num_rows;++i,++row_enable,++row_comment,++pins,++float_array)
        {
            if (*row_enable)
            {
                StringS LocalString = *row_comment;
                if (LocalString == UTL_VOID || LocalString.Length() == 0) cout << LocalString;
                cout << endl;
                PrintPinsAndValues(*pins,*float_array);
            }
        }
    }
}

