///////////////////////////////////////////////////////////////////
// Name:          ModDemodMath.cpp
// Purpose:       Modulation/Demodulation Math Support Functions
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Nov 17, 2011   Created
///////////////////////////////////////////////////////////////////
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodPlotter.h"
#include "UTL_ModDemodWaveform.h"
#include "SetupFile.h"
#include "math.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdio.h>
#include <string>

#include <cstring>
#include "../mod_calibration/MathSupport.h"

namespace UTL {
    namespace APPS {

ModDemodMath MD_MATH;

ModDemodMath::ModDemodMath()
{

    //    printf("ModDemod Math init\n");

    m_FftSizeMap.clear();

    MD_PI     = MATH.Rad(FloatS(180.0));
    MD_TWO_PI = MD_PI * 2;

    //  BuildFilters();

    // static double HalfBandFilter2[91]={ 0.00000037959549458579046, 0.0,
    // -0.00000188522690883739790, 0.0, 0.00000631679768280781290, 0.0,
    // -0.00001714568296516642800, 0.0, 0.00004050729752353704100, 0.0,
    //                            -0.00008643726393636634600, 0.0,
    //                            0.00017034233427409484000, 0.0,
    //                            -0.00031463709181725057000, 0.0,
    //                            0.00055046205266483207000, 0.0,
    //                            -0.00091941310830671234000, 0.0,
    //                             0.00147528815618265230000, 0.0,
    //                             -0.00228602729667391020000, 0.0,
    //                             0.00343635004966377860000, 0.0,
    //                             -0.00503220393585753630000, 0.0,
    //                             0.00720930876234452710000, 0.0,
    //                            -0.01015052028315289300000, 0.0,
    //                            0.01412236138825386600000, 0.0,
    //                            -0.01955568705667870600000, 0.0,
    //                            0.02723910221711597900000, 0.0,
    //                            -0.03884955161833382500000, 0.0,
    //                             0.05876127990600849000000, 0.0,
    //                             -0.10309241345022993000000, 0.0,
    //                             0.31729425159500324000000,
    //                             0.50000000000000000000000,
    //                             0.31729425159500324000000, 0.0,
    //                             -0.10309241345022993000000, 0.0,
    //                             0.05876127990600849000000, 0.0,
    //                             -0.03884955161833382500000, 0.0,
    //                             0.02723910221711597900000, 0.0,
    //                             -0.01955568705667870600000, 0.0,
    //                             0.01412236138825386600000, 0.0,
    //                            -0.01015052028315289300000, 0.0,
    //                            0.00720930876234452710000, 0.0,
    //                            -0.00503220393585753630000, 0.0,
    //                            0.00343635004966377860000, 0.0,
    //                            -0.00228602729667391020000, 0.0,
    //                             0.00147528815618265230000, 0.0,
    //                             -0.00091941310830671234000, 0.0,
    //                             0.00055046205266483207000, 0.0,
    //                             -0.00031463709181725057000, 0.0,
    //                             0.00017034233427409484000, 0.0,
    //                            -0.00008643726393636634600, 0.0,
    //                            0.00004050729752353704100, 0.0,
    //                            -0.00001714568296516642800, 0.0,
    //                            0.00000631679768280781290, 0.0,
    //                            -0.00000188522690883739790, 0.0,
    //                            0.00000037959549458579046};
    //
}
ModDemodMath::~ModDemodMath()
{
    m_FftSizeMap.clear();
    //    printf("ModDemod Math destroy\n");
}
void ModDemodMath::BuildFilters()
{

    HalfBandFilter1.Resize(87);
    HalfBandFilter1[0]  = -7.1525574e-007;
    HalfBandFilter1[1]  = 0.0000000e+000;
    HalfBandFilter1[2]  = 3.2186508e-006;
    HalfBandFilter1[3]  = 0.0000000e+000;
    HalfBandFilter1[4]  = -1.0371208e-005;
    HalfBandFilter1[5]  = 0.0000000e+000;
    HalfBandFilter1[6]  = 2.7418137e-005;
    HalfBandFilter1[7]  = 0.0000000e+000;
    HalfBandFilter1[8]  = -6.3419342e-005;
    HalfBandFilter1[9]  = 0.0000000e+000;
    HalfBandFilter1[10] = 1.3279915e-004;
    HalfBandFilter1[11] = 0.0000000e+000;
    HalfBandFilter1[12] = -2.5689602e-004;
    HalfBandFilter1[13] = 0.0000000e+000;
    HalfBandFilter1[14] = 4.6646595e-004;
    HalfBandFilter1[15] = 0.0000000e+000;
    HalfBandFilter1[16] = -8.0299377e-004;
    HalfBandFilter1[17] = 0.0000000e+000;
    HalfBandFilter1[18] = 1.3213158e-003;
    HalfBandFilter1[19] = 0.0000000e+000;
    HalfBandFilter1[20] = -2.0908117e-003;
    HalfBandFilter1[21] = 0.0000000e+000;
    HalfBandFilter1[22] = 3.1988621e-003;
    HalfBandFilter1[23] = 0.0000000e+000;
    HalfBandFilter1[24] = -4.7549009e-003;
    HalfBandFilter1[25] = 0.0000000e+000;
    HalfBandFilter1[26] = 6.8984032e-003;
    HalfBandFilter1[27] = 0.0000000e+000;
    HalfBandFilter1[28] = -9.8162889e-003;
    HalfBandFilter1[29] = 0.0000000e+000;
    HalfBandFilter1[30] = 1.3778925e-002;
    HalfBandFilter1[31] = 0.0000000e+000;
    HalfBandFilter1[32] = -1.9219875e-002;
    HalfBandFilter1[33] = 0.0000000e+000;
    HalfBandFilter1[34] = 2.6929617e-002;
    HalfBandFilter1[35] = 0.0000000e+000;
    HalfBandFilter1[36] = -3.8584948e-002;
    HalfBandFilter1[37] = 0.0000000e+000;
    HalfBandFilter1[38] = 5.8558464e-002;
    HalfBandFilter1[39] = 0.0000000e+000;
    HalfBandFilter1[40] = -1.0296488e-001;
    HalfBandFilter1[41] = 0.0000000e+000;
    HalfBandFilter1[42] = 3.1725073e-001;
    HalfBandFilter1[43] = 4.9999994e-001;
    HalfBandFilter1[44] = 3.1725073e-001;
    HalfBandFilter1[45] = 0.0000000e+000;
    HalfBandFilter1[46] = -1.0296488e-001;
    HalfBandFilter1[47] = 0.0000000e+000;
    HalfBandFilter1[48] = 5.8558464e-002;
    HalfBandFilter1[49] = 0.0000000e+000;
    HalfBandFilter1[50] = -3.8584948e-002;
    HalfBandFilter1[51] = 0.0000000e+000;
    HalfBandFilter1[52] = 2.6929617e-002;
    HalfBandFilter1[53] = 0.0000000e+000;
    HalfBandFilter1[54] = -1.9219875e-002;
    HalfBandFilter1[55] = 0.0000000e+000;
    HalfBandFilter1[56] = 1.3778925e-002;
    HalfBandFilter1[57] = 0.0000000e+000;
    HalfBandFilter1[58] = -9.8162889e-003;
    HalfBandFilter1[59] = 0.0000000e+000;
    HalfBandFilter1[60] = 6.8984032e-003;
    HalfBandFilter1[61] = 0.0000000e+000;
    HalfBandFilter1[62] = -4.7549009e-003;
    HalfBandFilter1[63] = 0.0000000e+000;
    HalfBandFilter1[64] = 3.1988621e-003;
    HalfBandFilter1[65] = 0.0000000e+000;
    HalfBandFilter1[66] = -2.0908117e-003;
    HalfBandFilter1[67] = 0.0000000e+000;
    HalfBandFilter1[68] = 1.3213158e-003;
    HalfBandFilter1[69] = 0.0000000e+000;
    HalfBandFilter1[70] = -8.0299377e-004;
    HalfBandFilter1[71] = 0.0000000e+000;
    HalfBandFilter1[72] = 4.6646595e-004;
    HalfBandFilter1[73] = 0.0000000e+000;
    HalfBandFilter1[74] = -2.5689602e-004;
    HalfBandFilter1[75] = 0.0000000e+000;
    HalfBandFilter1[76] = 1.3279915e-004;
    HalfBandFilter1[77] = 0.0000000e+000;
    HalfBandFilter1[78] = -6.3419342e-005;
    HalfBandFilter1[79] = 0.0000000e+000;
    HalfBandFilter1[80] = 2.7418137e-005;
    HalfBandFilter1[81] = 0.0000000e+000;
    HalfBandFilter1[82] = -1.0371208e-005;
    HalfBandFilter1[83] = 0.0000000e+000;
    HalfBandFilter1[84] = 3.2186508e-006;
    HalfBandFilter1[85] = 0.0000000e+000;
    HalfBandFilter1[86] = -7.1525574e-007;
}

int ModDemodMath::GetFloatArray(StringS file_path, FloatS1D &data, FileDataFormat data_format)
{
    IntS status = MD_STS_OK;
    if (data_format != Ascii && data_format != AsciiCsv)
    {
        IntS FileHandle = IO.Open(file_path, "r");
        if (FileHandle == 0)
        {
            std::string filename;
            filename = (std::string)file_path;
            fprintf(stderr, "ERROR! Unable To Open File %s\n", filename.c_str());
            return (MD_FILE_READ_ERROR);
        }
        IntS Bytes    = IO.Inquire(FileHandle);
        IntS elements = 0;

        if (data_format == LittleEndianSingle)
        {

            // printf("LES\n");
            elements = Bytes / 4;
            data.Resize(elements);
            unsigned bytesPerElement = 4;
            FILE *   thefile         = NULL;
            thefile                  = fopen(((std::string)file_path).c_str(), "r");
            if (!thefile)
            {
                fprintf(stderr, "ERROR! Unable To Open File %s\n", ((std::string)file_path).c_str());
                return (-1);
            }

            unsigned long element = 0;
            double        dval;
            float         fval;
            int           i = 0;
            size_t        ret;
            while (!feof(thefile))
            {
                // printf("I = %i\n", i);
                i++;

                ret = fread(&fval, bytesPerElement, 1, thefile);

                if (ret == 1)
                    data[i - 1] = fval;
            }
            fclose(thefile);
        }
        else
        {

            ConvertFromS conversion_type = NO_CONVERT;

            switch (data_format)
            {
            case (BigEndianSingle):
                conversion_type = BIG_ENDIAN_FLOAT;
                elements        = Bytes / 4;
                break;

            case (LittleEndianDouble):
                conversion_type = NO_CONVERT;
                elements        = Bytes / 8;
                break;
            case (BigEndianDouble):
                conversion_type = BIG_ENDIAN_DOUBLE;
                elements        = Bytes / 8;
                break;
            default:
                conversion_type = NO_CONVERT;
                break;
            }

            data.Resize(elements);
            status = IO.Read(FileHandle, data, conversion_type);
        }
        IO.Close(FileHandle);
    }
    else // Do the ascii case
    {
        std::string filestring = (std::string)file_path;
        UnsignedS   arraySize  = data.GetSize();
        UnsignedS   elements;

        float f;
        elements = 0;

        if (data_format == Ascii)
        {
            FILE *thefile = NULL;
            thefile       = fopen(filestring.c_str(), "r");
            if (!thefile)
            {
                fprintf(stderr, "ERROR! Unable To Open File %s\n", filestring.c_str());
                return (MD_FILE_READ_ERROR);
            }

            //            while(!feof(thefile))
            //            {
            //                ++elements;
            //
            //                fscanf(thefile, "%e\n", &f);
            //            }
            //            rewind(thefile);
            //            data.Resize(elements, SV_CONTENT_KEEP);
            //            arraySize = elements;
            //            elements = 0;
            while (!feof(thefile))
            {
                ++elements;
                if (elements > arraySize)
                    data.Resize(elements, SV_CONTENT_KEEP);

                fscanf(thefile, "%e\n", &f);
                data[elements - 1] = f;

                // printf("F = %f\n", f);
            }
            fclose(thefile);
        }
        else // csv
        {

            std::ifstream     textFile(filestring.c_str(), std::ifstream::in);
            std::stringstream data_stream(stringstream::out | stringstream::in);
            data_stream << textFile.rdbuf();
            std::string   linestring;
            unsigned long line_count = 0;
            double        d;

            while (getline(data_stream, linestring)) // Parse each line
            {
                line_count++;
                std::vector<std::string> tokenz;
                if (!data_stream.good()) // good stream is a happy stream
                    break;

                // printf("%s \n", linestring.c_str());

                tokenz              = split_csv_string(linestring);
                unsigned num_tokenz = tokenz.size();
                for (int i = 0; i < num_tokenz; i++)
                {
                    RemoveSpecialChars(tokenz[i]);
                    std::remove(tokenz[i].begin(), tokenz[i].end(), ' ');
                    d = string_to_double(tokenz[i].c_str());
                    ++elements;
                    if (elements > arraySize)
                        data.Resize(elements, SV_CONTENT_KEEP);

                    data[elements - 1] = d;
                }
            }
            textFile.close();
        }
    }

    return (MD_STS_OK);
}
int ModDemodMath::WriteFloatArray(const StringS &file_path, const FloatS1D &data, const FileDataFormat &data_format)
{
    // -----------------------------------------------------------------------------------------------------------------------

    IntS status = MD_STS_OK;

    std::string filestring = (std::string)file_path;
    FILE *      thefile    = NULL;
    if (data_format != Ascii)
    {

        thefile = fopen(filestring.c_str(), "wb");

        if (!thefile)
        {
            fprintf(stderr, "ERROR! Unable To Open File %s\n", filestring.c_str());
            return (MD_FILE_READ_ERROR);
        }

        unsigned long data_size = data.GetSize();
        unsigned long idx       = 0;
        float         temp, tempswap;
        double        tempd, tempswapd;

        switch (data_format)
        {
        case (BigEndianSingle): // Cadence
            for (idx = 0; idx < data_size; idx++)
            {
                temp     = (float)data[idx];
                tempswap = byteswapper_float(temp);
                fwrite(&tempswap, 1, sizeof(tempswap), thefile);
            }
            break;
        case (LittleEndianSingle):
            for (idx = 0; idx < data_size; idx++)
            {
                temp = (float)data[idx];
                fwrite(&temp, 1, sizeof(temp), thefile);
            }
            break;
        case (LittleEndianDouble):
            for (idx = 0; idx < data_size; idx++)
            {
                tempd = data[idx];
                fwrite(&tempd, 1, sizeof(tempd), thefile);
            }
            break;
        case (BigEndianDouble):
            for (idx = 0; idx < data_size; idx++)
            {
                tempd     = data[idx];
                tempswapd = byteswapper_double(tempd);
                fwrite(&tempswapd, 1, sizeof(tempswapd), thefile);
            }
            break;
        default:
            break;
        }

        fclose(thefile);

        // StringS     message = "# O'K -- Wrote data to  BINARY file "+ file_path;
        // message.Print();
    }
    else // Do the ascii case
    {
        thefile = fopen(filestring.c_str(), "w");
        if (!thefile)
        {
            fprintf(stderr, "ERROR! Unable To Open File %s\n", filestring.c_str());
            return (MD_FILE_READ_ERROR);
        }

        unsigned long data_size = data.GetSize();
        unsigned long idx       = 0;

        for (idx = 0; idx < data_size; idx++)
        {
            if (data_format == Ascii)
            {
                fprintf(thefile, "%5.19e\n", data[idx]);
            }
            if (data_format == AsciiCsv)
            {
                fprintf(thefile, "%5.19e,", data[idx]);
            }
        }
        fclose(thefile);
    }

    return (MD_STS_OK);
}

int ModDemodMath::WriteFloatArray(const StringS &filePath, const FloatM1D &data, const FileDataFormat &dataFormat)
{

    IntS status = MD_STS_OK;

    std::string filestring = (std::string)filePath;

    SetupFileWrite newFile;
    newFile.CreateFile(filestring + ".zip");

    vector<std::string> tokenz = newFile.SplitPath(filestring);

    if (tokenz.size() == 0)
        tokenz.push_back("SavedDataArray");

    std::string fname = tokenz[tokenz.size() - 1];

    SiteIter siterator;

    if (dataFormat != Ascii)
    {

        unsigned long data_size = data.GetSize();
        unsigned long idx       = 0;
        float         temp, tempswap;
        double        tempd, tempswapd;
        float *       tempDataFloat = new float[data_size];
        double *      tempDataDbl   = new double[data_size];

        switch (dataFormat)
        {
        case (BigEndianSingle): // Cadence

            for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                for (idx = 0; idx < data_size; idx++)
                {
                    temp               = (float)data[*siterator][idx];
                    tempDataFloat[idx] = byteswapper_float(temp);
                }
                SITE    thesite    = siterator.GetValue();
                StringS sitestring = SiteToString(thesite);
                newFile.AddBufferToFile(fname + "_" + (std::string)sitestring + ".bin", tempDataFloat,
                                        sizeof(temp) * data_size);
            }
            break;
        case (LittleEndianSingle):

            for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                for (idx = 0; idx < data_size; idx++)
                {
                    temp               = (float)data[*siterator][idx];
                    tempDataFloat[idx] = temp;
                }
                SITE    thesite    = siterator.GetValue();
                StringS sitestring = SiteToString(thesite);
                newFile.AddBufferToFile(fname + "_" + (std::string)sitestring + ".bin", tempDataFloat,
                                        sizeof(temp) * data_size);
            }
            break;
        case (LittleEndianDouble):

            for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {
                for (idx = 0; idx < data_size; idx++)
                {
                    tempd            = data[*siterator][idx];
                    tempDataDbl[idx] = tempd;
                }
                SITE    thesite    = siterator.GetValue();
                StringS sitestring = SiteToString(thesite);
                newFile.AddBufferToFile(fname + "_" + (std::string)sitestring + ".bin", tempDataDbl,
                                        sizeof(tempd) * data_size);
            }
            break;
        case (BigEndianDouble):

            for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
            {

                for (idx = 0; idx < data_size; idx++)
                {
                    tempd            = data[*siterator][idx];
                    tempswapd        = byteswapper_double(tempd);
                    tempDataDbl[idx] = tempswapd;
                }
                SITE    thesite    = siterator.GetValue();
                StringS sitestring = SiteToString(thesite);
                newFile.AddBufferToFile(fname + "_" + (std::string)sitestring + ".bin", tempDataDbl,
                                        sizeof(tempd) * data_size);
            }
            break;

        default:
            break;
        }

        delete[] tempDataFloat;
        delete[] tempDataDbl;
    }
    else // Do the ascii case
    {

        unsigned long data_size = data.GetSize();
        unsigned long idx       = 0;

        for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            std::stringstream thestr(std::stringstream::in | std::stringstream::out);
            for (idx = 0; idx < data_size; idx++)
            {
                if (dataFormat == Ascii)
                    thestr << std::setprecision(19) << data[*siterator][idx] << std::endl;
                else // csv
                    thestr << std::setprecision(19) << data[*siterator][idx] << ",";
            }
            char *stringToPrint = new char[thestr.str().size()];
            memcpy(stringToPrint, thestr.str().c_str(), thestr.str().size());
            SITE    thesite    = siterator.GetValue();
            StringS sitestring = SiteToString(thesite);
            newFile.AddBufferToFile(fname + "_" + (std::string)sitestring + ".txt", stringToPrint, thestr.str().size());
            delete[] stringToPrint;
        }
    }

    newFile.CloseFile();

    return (MD_STS_OK);
}

int ModDemodMath::WriteComplex89600File(const StringS &filePath, const FloatS &sampleRate, const FloatM1D &data)
{
    int      status = 0;
    SiteIter siterator;
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        SITE    thesite    = siterator.GetValue();
        StringS sitestring = SiteToString(thesite);

        status |= WriteComplex89600File(filePath + "_" + sitestring, sampleRate, data[*siterator]);
    }
    return (status);
}
int ModDemodMath::WriteComplex89600File(const StringS &filePath, const FloatS &sampleRate, const FloatS1D &data)
{

    std::string filestring = (std::string)filePath;
    FILE *      thefile    = NULL;
    thefile                = fopen(filestring.c_str(), "w");
    if (!thefile)
    {
        fprintf(stderr, "ERROR! Unable To Open File %s\n", filestring.c_str());
        return (MD_FILE_READ_ERROR);
    }

    unsigned long data_size = data.GetSize();
    unsigned long idx       = 0;

    fprintf(thefile, "XDelta\t%5.19e\n", 1 / sampleRate.GetScalarValue());
    fprintf(thefile, "Y\n");

    for (idx = 0; idx < data_size; idx += 2)
    {
        fprintf(thefile, "%5.19e\t%5.19e\n", data[idx], data[idx + 1]);
    }
    fclose(thefile);

    return (MD_STS_OK);
}
int ModDemodMath::WriteReal89600File(const StringS &filePath, const FloatS &sampleRate, const FloatM1D &data,
                                     FloatS &centerFreq)

{
    int      status = 0;
    SiteIter siterator;
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        SITE    thesite    = siterator.GetValue();
        StringS sitestring = SiteToString(thesite);

        status |= WriteReal89600File(filePath + "_" + sitestring, sampleRate, data[*siterator], centerFreq);
    }
    return (status);
}
int ModDemodMath::WriteReal89600File(const StringS &filePath, const FloatS &sampleRate, const FloatS1D &data,
                                     FloatS &centerFreq)
{
    std::string filestring = (std::string)filePath;
    FILE *      thefile    = NULL;

    thefile = fopen(filestring.c_str(), "w");
    if (!thefile)
    {
        fprintf(stderr, "ERROR! Unable To Open File %s\n", filestring.c_str());
        return (MD_FILE_READ_ERROR);
    }

    unsigned long data_size = data.GetSize();
    unsigned long idx       = 0;

    if (centerFreq == UTL_VOID)
        centerFreq = sampleRate / 4;

    fprintf(thefile, "XDelta\t%5.19e\n", 1 / sampleRate.GetScalarValue());
    fprintf(thefile, "InputCenter\t%5.19e\n", centerFreq.GetScalarValue());
    fprintf(thefile, "Y\n");

    for (idx = 0; idx < data_size; idx++)
    {
        fprintf(thefile, "%5.19e\n", data[idx]);
    }
    fclose(thefile);

    return (MD_STS_OK);
}
StringS ModDemodMath::SiteToString(const SITE &theSite)
{

    if (theSite == MAX_SUPPORTED_SITES)
        return ("MAX_SUPPORTED_SITES");

    if (theSite == ACTIVE_SITES)
        return ("ACTIVE_SITES");

    if (theSite == LOADED_SITES)
        return ("LOADED_SITES");

    if (theSite == NO_SITES)
        return ("NO_SITES");

    int sitenum = (int)theSite;

    std::string sitestring = "SITE_" + int_to_string(sitenum);

    return (StringS(sitestring.c_str()));
}

void ModDemodMath::AppendCopy(FloatS1D &dataArray, const UnsignedS &numCopies)
{
    UnsignedS size    = dataArray.GetSize();
    UnsignedS newSize = size + (size * numCopies);

    dataArray.Resize(newSize, SV_CONTENT_KEEP);

    VP.PickElements(dataArray, 0, 1, size - 1, dataArray, size, 1, size * numCopies);
}
void ModDemodMath::AppendCopy(IntS1D &dataArray, const UnsignedS &numCopies)
{
    UnsignedS size    = dataArray.GetSize();
    UnsignedS newSize = size + (size * numCopies);

    dataArray.Resize(newSize, SV_CONTENT_KEEP);

    VP.PickElements(dataArray, 0, 1, size - 1, dataArray, size, 1, size * numCopies);
}

void ModDemodMath::AppendCopy(FloatM1D &dataArray, const UnsignedS &numCopies)
{
    UnsignedS size    = dataArray.GetSize();
    UnsignedS newSize = size + (size * numCopies);

    dataArray.Resize(newSize, SV_CONTENT_KEEP);

    VP.PickElements(dataArray, 0, 1, size - 1, dataArray, size, 1, size * numCopies);
}

FloatM1D ModDemodMath::SliceComplexArray(const FloatM1D &cplxDataArray, const UnsignedM &startIndices,
                                         const UnsignedS &length)
{
    FloatM1D  temp(length);
    UnsignedS start;
    UnsignedS size = cplxDataArray.GetSize();
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        start = startIndices[*siterator];
        if (start % 2)
            --start;

        VP.PickElements(cplxDataArray[*siterator], start, IntS(1), size - 1, temp[*siterator], IntS(0), IntS(1),
                        length);
    }
    return (temp);
}
std::vector<std::complex<double>> ModDemodMath::ConvertToComplexVector(FloatS1D &complexArray)
{
    unsigned sizearycplx = complexArray.GetSize();
    unsigned sizeary     = sizearycplx / 2;

    std::vector<std::complex<double>> cplxArray(sizeary);
    double *                          data, *blah;
    complexArray.GetPointers(data, blah);

    for (int i = 0, j = 0; i < sizearycplx; i += 2, j++)
    {
        std::complex<double> value(complexArray[i], complexArray[i + 1]);
        cplxArray[j] = value;
    }

    return (cplxArray);
}

FloatS1D ModDemodMath::VectorConvert(std::vector<double> &array)
{
    int      arraysize = array.size();
    FloatS1D arrayConverted(arraysize);
    double * data, *dummy;
    arrayConverted.GetPointers(data, dummy);

    for (int i = 0; i < arraysize; i++)
    {
        data[i] = array[i];
    }

    return (arrayConverted);
}
FloatS1D ModDemodMath::VectorConvert(std::vector<std::complex<double>> &arrayCplx)
{
    int      arraysize = arrayCplx.size();
    FloatS1D arrayConverted(arraysize * 2);
    double * data, *dummy;
    arrayConverted.GetPointers(data, dummy);

    for (int i = 0; i < arraysize; i++)
    {
        data[i * 2]     = std::real(arrayCplx[i]);
        data[i * 2 + 1] = std::imag(arrayCplx[i]);
    }

    return (arrayConverted);
}

FloatM1D ModDemodMath::SliceRealArray(const FloatM1D &realDataArray, const UnsignedM &startIndices,
                                      const UnsignedS &length)
{
    FloatM1D  temp(length);
    UnsignedS start;
    UnsignedS size = realDataArray.GetSize();
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        start = startIndices[*siterator];

        VP.PickElements(realDataArray[*siterator], start, IntS(1), size - 1, temp[*siterator], IntS(0), IntS(1),
                        length);
    }
    return (temp);
}
FloatS1D ModDemodMath::SliceRealArray(const FloatS1D &realDataArray, const UnsignedS &startIndices,
                                      const UnsignedS &length)
{
    FloatS1D  temp(length);
    UnsignedS start;
    UnsignedS size = realDataArray.GetSize();

    start = startIndices;

    VP.PickElements(realDataArray, start, IntS(1), size - 1, temp, IntS(0), IntS(1), length);

    return (temp);
}
FloatS1D ModDemodMath::SliceComplexArray(const FloatS1D &cplxDataArray, const UnsignedS &startIndex,
                                         const UnsignedS &length)
{
    FloatS1D  temp(length);
    UnsignedS start;
    UnsignedS size = cplxDataArray.GetSize();

    start = startIndex;
    if (start % 2)
        --start;

    VP.PickElements(cplxDataArray, start, IntS(1), size - 1, temp, IntS(0), IntS(1), length);

    return (temp);
}
void ModDemodMath::NormalizeToRss(FloatM1D &i_ary, FloatM1D &q_ary)
{
    FloatM peak;

    peak = MATH.Max(MATH.Sqrt((i_ary * i_ary) + (q_ary * q_ary)));

    i_ary = i_ary / peak;
    q_ary = q_ary / peak;
}
void ModDemodMath::NormalizeToRss(FloatS1D &i_ary, FloatS1D &q_ary)
{
    FloatS peak;

    peak = MATH.Max(MATH.Sqrt((i_ary * i_ary) + (q_ary * q_ary)));

    i_ary = i_ary / peak;
    q_ary = q_ary / peak;
}
void ModDemodMath::NormalizeToRss(FloatM1D &cplx_ary)
{

    FloatM1D envelope(cplx_ary.GetSize() / 2);
    FloatM   peak;
    Envelope(cplx_ary, envelope);
    peak     = MATH.Max(envelope);
    cplx_ary = cplx_ary / peak;
}
void ModDemodMath::NormalizeToRss(FloatS1D &cplx_ary)
{

    FloatS1D envelope(cplx_ary.GetSize() / 2);
    FloatS   peak;
    Envelope(cplx_ary, envelope);
    peak     = MATH.Max(envelope);
    cplx_ary = cplx_ary / peak;
}

void ModDemodMath::NormalizeToPeak(FloatM1D &i_ary, FloatM1D &q_ary)
{
    FloatM PeakI, PeakQ;

    PeakI = MATH.Max(MATH.Abs(i_ary));
    PeakQ = MATH.Max(MATH.Abs(q_ary));

    if (PeakQ > PeakI)
        PeakI = PeakQ;

    i_ary = i_ary / PeakI;
    q_ary = q_ary / PeakI;
}
void ModDemodMath::NormalizeToPeak(FloatS1D &i_ary, FloatS1D &q_ary)
{
    FloatS PeakI, PeakQ;

    PeakI = MATH.Max(MATH.Abs(i_ary));
    PeakQ = MATH.Max(MATH.Abs(q_ary));

    if (PeakQ > PeakI)
        PeakI = PeakQ;

    i_ary = i_ary / PeakI;
    q_ary = q_ary / PeakI;
}
void ModDemodMath::NormalizeToPeak(FloatS1D &cplx_ary)
{
    FloatS Peak;

    Peak     = MATH.Max(MATH.Abs(cplx_ary));
    cplx_ary = cplx_ary / Peak;
}
void ModDemodMath::NormalizeToPeak(FloatM1D &cplx_ary)
{
    FloatM Peak;

    Peak     = MATH.Max(MATH.Abs(cplx_ary));
    cplx_ary = cplx_ary / Peak;
}

void ModDemodMath::QuadraturePhaseCorrection(FloatM1D &i_ary, FloatM1D &q_ary, FloatM phasedeg)
{
    if (phasedeg != 0.0)
    {
        i_ary = i_ary - q_ary * MATH.Sin(MATH.Rad(phasedeg));
        q_ary = q_ary * MATH.Cos(MATH.Rad(phasedeg));
    }
}

void ModDemodMath::QuadraturePhaseCorrection(FloatS1D &i_ary, FloatS1D &q_ary, FloatS phasedeg)
{

    if (phasedeg != 0.0)
    {
        i_ary = i_ary - q_ary * MATH.Sin(MATH.Rad(phasedeg));
        q_ary = q_ary * MATH.Cos(MATH.Rad(phasedeg));
    }
}

void ModDemodMath::CarrierRotation(FloatM1D &i_ary, FloatM1D &q_ary, FloatM phasedeg)
{

    FloatM   phaserad = MATH.Rad(phasedeg);
    FloatM1D cos_loc  = i_ary;
    FloatM1D sin_loc  = q_ary;

    i_ary = cos_loc * MATH.Cos(phaserad) - sin_loc * MATH.Sin(phaserad);
    q_ary = cos_loc * MATH.Sin(phaserad) + sin_loc * MATH.Cos(phaserad);
}

void ModDemodMath::CarrierRotation(FloatS1D &i_ary, FloatS1D &q_ary, FloatS phasedeg)
{

    FloatS   phaserad = MATH.Rad(phasedeg);
    FloatS1D cos_loc  = i_ary;
    FloatS1D sin_loc  = q_ary;

    i_ary = cos_loc * MATH.Cos(phaserad) - sin_loc * MATH.Sin(phaserad);
    q_ary = cos_loc * MATH.Sin(phaserad) + sin_loc * MATH.Cos(phaserad);
}
FloatS ModDemodMath::CarrierFrequencyRecoveryOQPSK(FloatS1D &cplxInOut, const FloatS &sampleRate, const UnsignedS &OSR)
{
    UnsignedS inSizeCplx = cplxInOut.GetSize();
    FloatS1D  ia, qa;
    DeInterleaveComplex(cplxInOut, ia, qa);

    ia -= MATH.Average(ia);
    qa -= MATH.Average(qa);

    FloatS1D cplxx;
    InterleaveComplex(ia, qa, cplxx);
    cplxx = MATH.ComplexMultiply(cplxx, cplxx);

    cplxx                                       = MATH.ComplexFFT(cplxx);
    cplxx.Slice(inSizeCplx / 2, inSizeCplx - 1) = 0.0;

    cplxx = MATH.InverseComplexFFT(cplxx);

    FloatS1D han = MATH.HannWindow(cplxx.GetSize() / 2);
    // FloatS1D han = MATH.RosenfeldWindow(cplxx.GetSize()/2);
    FloatS1D win;
    InterleaveComplex(han, han, win);

    cplxx *= win;
    FloatS1D fd = MATH.ComplexFFT(cplxx);
    FloatS1D mfd;
    Envelope(fd, mfd);
    FloatS1D              xtrms = MATH.Xtrm(mfd);
    IntS                  index = (int)xtrms[1];
    ParabolInterpResultsS results =
        ParabolicPeakInterpolation(FloatS(mfd[index - 1]), FloatS(mfd[index]), FloatS(mfd[index + 1]));

    // VSAPlotter::PLOT.BasicLine("FreqCorr", "Fd", "mfd",20.0*MATH.Log( mfd
    // +1e-18));

    results.PeakLocation += index;

    results.PeakLocation *= (sampleRate / FloatS((double)inSizeCplx / 2));

    FloatS1D res(1);
    // MeasureFrequencyComplex(cplxx, sampleRate, res);
    res[0]           = results.PeakLocation;
    FloatS symRate   = sampleRate / OSR;
    FloatS frequency = (res[0] - (symRate / 2)) / 2.0;

    FrequencyCorrect(cplxInOut, sampleRate, frequency);

    return (frequency);
}
FloatS ModDemodMath::CarrierFrequencyRecovery8DPSK(FloatS1D &cplxInOut, const FloatS &sampleRate, const UnsignedS &OSR)
{

    FloatS1D cplxMul = MATH.ComplexMultiply(cplxInOut, cplxInOut);
    cplxMul          = MATH.ComplexMultiply(cplxMul, cplxMul);
    cplxMul          = MATH.ComplexMultiply(cplxMul, cplxMul);

    FloatS ff = sampleRate / (cplxInOut.GetSize() / 2);

    FloatS    symRate = sampleRate / OSR;
    UnsignedS binz    = UnsignedS((unsigned)MATH.Round((symRate / 2.0) / ff));

    cplxMul                                               = MATH.ComplexFFT(cplxMul);
    cplxMul.Slice(binz * 2, cplxMul.GetSize() - binz * 2) = 0.0; // hack hack
    cplxMul                                               = MATH.InverseComplexFFT(cplxMul);

    FloatS1D freqAmplitude;
    MeasureFrequencyComplex(cplxMul, sampleRate, freqAmplitude);

    FloatS ferr = freqAmplitude[0] / 8;

    FrequencyCorrect(cplxInOut, sampleRate, ferr);

    return (ferr);
}

void ModDemodMath::SkewIQ(const FloatM1D &i_ary, FloatM1D &q_ary, const FloatM &sample_rate, const FloatM &skew_seconds)
{
    UnsignedS array_size = i_ary.GetSize();
    FloatM    slope      = skew_seconds * (sample_rate / FloatM((unsigned)array_size)) * 2.0 * MATH.Rad(FloatM(180.0));
    FloatM    offset     = 0.0; // slope;
    FloatM1D  phase_ramp(array_size / 2);

    phase_ramp = MATH.GenerateRamp(array_size / 2, offset, slope * array_size / 2 + offset);

    // TODO:SPR: WHERE IS VP.RAMP!?!?!?!?!?!
    // VP.Ramp(offset, slope, phase_ramp, 1, array_size);

    FloatM1D cos_ary = MATH.Cos(phase_ramp);
    FloatM1D sin_ary = MATH.Sin(phase_ramp);
    FloatM1D cplx_ary(array_size);

    VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size / 2);
    VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size / 2);

    q_ary = MATH.FFT(q_ary);
    FloatM1D dc_nyq(2);
    dc_nyq.Slice(0, 1) = FloatM1D(q_ary.Slice(0, 1));

    q_ary             = MATH.ComplexMultiply(q_ary, cplx_ary);
    q_ary.Slice(0, 1) = dc_nyq;
    q_ary             = MATH.InverseFFT(q_ary);
}

void ModDemodMath::SkewIQ(const FloatS1D &i_ary, FloatS1D &q_ary, const FloatS &sample_rate, const FloatS &skew_seconds)
{
    UnsignedS array_size = i_ary.GetSize();
    FloatS    slope      = skew_seconds * (sample_rate / FloatS((unsigned)array_size)) * 2.0 * MATH.Rad(FloatS(180.0));
    FloatS    offset     = 0.0; // slope;
    FloatS1D  phase_ramp(array_size / 2);

    phase_ramp = MATH.GenerateRamp(array_size / 2, offset, slope * array_size / 2 + offset);

    // TODO:SPR: WHERE IS VP.RAMP!?!?!?!?!?!
    // VP.Ramp(offset, slope, phase_ramp, 1, array_size);

    FloatS1D cos_ary = MATH.Cos(phase_ramp);
    FloatS1D sin_ary = MATH.Sin(phase_ramp);
    FloatS1D cplx_ary(array_size);

    VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size / 2);
    VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size / 2);

    q_ary = MATH.FFT(q_ary);
    FloatS1D dc_nyq(2);
    dc_nyq.Slice(0, 1) = FloatS1D(q_ary.Slice(0, 1));

    q_ary             = MATH.ComplexMultiply(q_ary, cplx_ary);
    q_ary.Slice(0, 1) = dc_nyq;
    q_ary             = MATH.InverseFFT(q_ary);
}

void ModDemodMath::InterleaveComplex(const FloatM1D &i_ary, const FloatM1D &q_ary, FloatM1D &cplx_ary)
{
    UnsignedS real_size = i_ary.GetSize();
    if (cplx_ary.GetSize() != real_size * 2)
        cplx_ary.Resize(real_size * 2);

    VP.Pick(i_ary, 0, 1, cplx_ary, 0, 2, real_size);
    VP.Pick(q_ary, 0, 1, cplx_ary, 1, 2, real_size);
}
void ModDemodMath::InterleaveComplex(const FloatS1D &i_ary, const FloatS1D &q_ary, FloatS1D &cplx_ary)
{
    UnsignedS real_size = i_ary.GetSize();
    if (cplx_ary.GetSize() != real_size * 2)
        cplx_ary.Resize(real_size * 2);

    VP.Pick(i_ary, 0, 1, cplx_ary, 0, 2, real_size);
    VP.Pick(q_ary, 0, 1, cplx_ary, 1, 2, real_size);
}
void ModDemodMath::DeInterleaveComplex(const FloatM1D &cplx_ary, FloatM1D &i_ary, FloatM1D &q_ary)
{
    UnsignedS cplx_size = cplx_ary.GetSize();
    if (i_ary.GetSize() != cplx_size / 2)
        i_ary.Resize(cplx_size / 2);
    if (q_ary.GetSize() != cplx_size / 2)
        q_ary.Resize(cplx_size / 2);

    VP.Pick(cplx_ary, 0, 2, i_ary, 0, 1, cplx_size / 2);
    VP.Pick(cplx_ary, 1, 2, q_ary, 0, 1, cplx_size / 2);
}
void ModDemodMath::DeInterleaveComplex(const FloatS1D &cplx_ary, FloatS1D &i_ary, FloatS1D &q_ary)
{
    UnsignedS cplx_size = cplx_ary.GetSize();
    if (i_ary.GetSize() != cplx_size / 2)
        i_ary.Resize(cplx_size / 2);
    if (q_ary.GetSize() != cplx_size / 2)
        q_ary.Resize(cplx_size / 2);

    VP.Pick(cplx_ary, 0, 2, i_ary, 0, 1, cplx_size / 2);
    VP.Pick(cplx_ary, 1, 2, q_ary, 0, 1, cplx_size / 2);
}
void ModDemodMath::IntFrac(const FloatS &value, FloatS &frac_val, IntS &int_val)
{
    FloatS locvalue = value;
    FloatS intval;
    if (value > 0)
        intval = floor(value);
    else
        intval = ceil(value);
    locvalue -= intval;
    frac_val = locvalue;
    int_val  = IntS((int)intval);

    //    printf("Value = %f\n", value.GetScalarValue());
}
void ModDemodMath::IntFrac(const FloatM &value, FloatM &frac_val, IntM &int_val)
{
    SiteIter siterator;
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {

        FloatS locvalue = value[*siterator];
        FloatS intval;
        if (value > 0)
            intval = floor(locvalue);
        else
            intval = ceil(locvalue);
        locvalue -= intval;
        frac_val[*siterator] = locvalue;
        int_val[*siterator]  = IntS((int)intval);

        //    printf("Value = %f\n", value.GetScalarValue());
    }
}

void ModDemodMath::TimeDelay(FloatS1D &time_domain, const FloatS &sample_rate, const FloatS &delay_seconds)
{
    UnsignedS array_size = time_domain.GetSize();

    // Do an integer sample delay first

    // IntS sample_delay = IntS((int)(delay_seconds/(1./sample_rate)  + 0.5));
    // FloatS remainder_delay = -(delay_seconds -(FloatS((double)sample_delay) *
    // (1./sample_rate)));

    IntS   sample_delay;
    FloatS remainder_delay;
    FloatS samplePeriod = 1.0 / sample_rate;
    FloatS ratio        = delay_seconds / samplePeriod;
    FloatS frac;
    IntFrac(ratio, frac, sample_delay);

    // printf("Frac = %f\n", frac.GetScalarValue());
    remainder_delay = -(delay_seconds - (sample_delay * (1.0 / sample_rate)));

    // fprintf(stderr, "ratio delay %f\n", ratio.GetScalarValue());
    // fprintf(stderr, "Sample delay %i\n", (int)sample_delay);
    // fprintf(stderr, "remainder_delay %e\n", (float)remainder_delay);
    FloatS1D temp_time_domain(array_size);
    if (sample_delay > 0)
    {
        //        printf("sample delay greater than 0\n");
        sample_delay = sample_delay % array_size; // TODO::FIX THS
        if ((int)sample_delay >= (int)array_size)
            fprintf(stderr, "WHOAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA\n");
        VP.PickElements(time_domain, array_size - sample_delay, (1), array_size - 1, temp_time_domain, 0, 1,
                        array_size);
    }
    else
    {
        sample_delay = MATH.Abs(sample_delay) % array_size; // TODO:::FIX THIS
        VP.PickElements(time_domain, MATH.Abs(sample_delay), (1), array_size - 1, temp_time_domain, 0, 1, array_size);
    }
    // printf("sample delay");sample_delay.Print();
    if (remainder_delay == 0.0)
        time_domain = temp_time_domain;
    else
    {

        FloatS   slope = remainder_delay * (sample_rate / FloatS((unsigned)array_size)) * 2.0 * MATH.Rad(FloatS(180.0));
        FloatS   offset = 0.0; // slope;
        FloatS1D phase_ramp(array_size / 2);

        phase_ramp = MATH.GenerateRamp(array_size / 2, offset, slope * array_size / 2 + offset);

        // TODO:SPR: WHERE IS VP.RAMP!?!?!?!?!?!
        // VP.Ramp(offset, slope, phase_ramp, 1, array_size);

        FloatS1D cos_ary = MATH.Cos(phase_ramp);
        FloatS1D sin_ary = MATH.Sin(phase_ramp);
        FloatS1D cplx_ary(array_size);

        VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size / 2);
        VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size / 2);

        temp_time_domain = MATH.FFT(temp_time_domain);
        FloatS1D dc_nyq(2);
        dc_nyq.Slice(0, 1) = temp_time_domain.Slice(0, 1);

        temp_time_domain             = MATH.ComplexMultiply(temp_time_domain, cplx_ary);
        temp_time_domain.Slice(0, 1) = dc_nyq;

        time_domain = MATH.InverseFFT(temp_time_domain);
    }
}
void ModDemodMath::TimeDelay(FloatS1DRef time_domain, const FloatS &sample_rate, const FloatS &delay_seconds)
{
    UnsignedS array_size = time_domain.GetSize();

    // Do an integer sample delay first

    // IntS sample_delay = IntS((int)(delay_seconds/(1./sample_rate)  + 0.5));
    // FloatS remainder_delay = -(delay_seconds -(FloatS((double)sample_delay) *
    // (1./sample_rate)));

    IntS   sample_delay;
    FloatS remainder_delay;
    FloatS samplePeriod = 1.0 / sample_rate;
    FloatS ratio        = delay_seconds / samplePeriod;
    FloatS frac;
    IntFrac(ratio, frac, sample_delay);

    // printf("Frac = %f\n", frac.GetScalarValue());
    remainder_delay = -(delay_seconds - (sample_delay * (1.0 / sample_rate)));

    // fprintf(stderr, "ratio delay %f\n", ratio.GetScalarValue());
    // fprintf(stderr, "Sample delay %i\n", (int)sample_delay);
    // fprintf(stderr, "remainder_delay %e\n", (float)remainder_delay);
    FloatS1D temp_time_domain(array_size);
    if (sample_delay > 0)
    {
        //        printf("sample delay greater than 0\n");
        sample_delay = sample_delay % array_size; // TODO::FIX THS
        if ((int)sample_delay >= (int)array_size)
            fprintf(stderr, "WHOAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA\n");
        VP.PickElements(time_domain, array_size - sample_delay, (1), array_size - 1, temp_time_domain, 0, 1,
                        array_size);
    }
    else
    {
        sample_delay = MATH.Abs(sample_delay) % array_size; // TODO:::FIX THIS
        VP.PickElements(time_domain, MATH.Abs(sample_delay), (1), array_size - 1, temp_time_domain, 0, 1, array_size);
    }
    if (remainder_delay == 0.0)
        time_domain = temp_time_domain;
    else
    {
        // printf("fine adjust %e\n", remainder_delay.GetScalarValue());
        // printf("fine adjust %i\n", sample_delay.GetScalarValue());
        FloatS   slope = remainder_delay * (sample_rate / FloatS((unsigned)array_size)) * 2.0 * MATH.Rad(FloatS(180.0));
        FloatS   offset = 0.0; // slope;
        FloatS1D phase_ramp(array_size / 2);

        phase_ramp = MATH.GenerateRamp(array_size / 2, offset, slope * array_size / 2 + offset);

        // TODO:SPR: WHERE IS VP.RAMP!?!?!?!?!?!
        // VP.Ramp(offset, slope, phase_ramp, 1, array_size);

        FloatS1D cos_ary = MATH.Cos(phase_ramp);
        FloatS1D sin_ary = MATH.Sin(phase_ramp);
        FloatS1D cplx_ary(array_size);

        VP.Pick(cos_ary, 0, 1, cplx_ary, 0, 2, array_size / 2);
        VP.Pick(sin_ary, 0, 1, cplx_ary, 1, 2, array_size / 2);

        temp_time_domain = MATH.FFT(temp_time_domain);
        FloatS1D dc_nyq(2);
        dc_nyq.Slice(0, 1) = temp_time_domain.Slice(0, 1);

        temp_time_domain             = MATH.ComplexMultiply(temp_time_domain, cplx_ary);
        temp_time_domain.Slice(0, 1) = dc_nyq;
        time_domain                  = MATH.InverseFFT(temp_time_domain);
    }
}
void ModDemodMath::TimeDelay(FloatM1D &time_domain, const FloatS &sample_rate, const FloatM &delay_seconds)
{

    SiteIter siterator;
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        // FloatS1D copy = time_domain[*siterator];
        TimeDelay(time_domain[*siterator], sample_rate, delay_seconds[*siterator]);
    }
}

void ModDemodMath::FftShift(const FloatS1D &in_ary, FloatS1D &out_ary)
{
    if (in_ary.GetSize() == 0)
        return;

    if (in_ary.GetSize() != out_ary.GetSize())
        out_ary.Resize(in_ary.GetSize());

    VP.PickElements(in_ary, in_ary.GetSize() / 2, 1, in_ary.GetSize() - 1, out_ary, 0, 1, in_ary.GetSize());
}
void ModDemodMath::FftShift(const FloatM1D &in_ary, FloatM1D &out_ary)
{
    if (in_ary.GetSize() == 0)
        return;
    if (in_ary.GetSize() != out_ary.GetSize())
        out_ary.Resize(in_ary.GetSize());

    VP.PickElements(in_ary, in_ary.GetSize() / 2, 1, in_ary.GetSize() - 1, out_ary, 0, 1, in_ary.GetSize());
}

void ModDemodMath::PowerEnvelope(const FloatM1D &cplx_in, FloatM1D &envelope_out)
{
    if (cplx_in.GetSize() / 2 + 1 != envelope_out.GetSize())
        envelope_out.Resize(cplx_in.GetSize() / 2 + 1);
    // envelope_out.Resize(cplx_in.GetSize()/2 +1);      //SPR

    // VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize());
    VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize() - 1);
    envelope_out.Resize(envelope_out.GetSize() - 1, SV_CONTENT_KEEP); // SPR
}

void ModDemodMath::PowerEnvelope(const FloatS1D &cplx_in, FloatS1D &envelope_out)
{
    // SEE SPR 139256. VP.Mgsq overruns its output array by 1
    // if(cplx_in.GetSize()/2   != envelope_out.GetSize() )  //SPR
    if (cplx_in.GetSize() / 2 + 1 != envelope_out.GetSize())
        envelope_out.Resize(cplx_in.GetSize() / 2 + 1);
    // envelope_out.Resize(cplx_in.GetSize()/2 +1);      //SPR

    // VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize());
    VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize() - 1);
    envelope_out.Resize(envelope_out.GetSize() - 1, SV_CONTENT_KEEP); // SPR
}

void ModDemodMath::PowerEnvelope(const FloatM1D &i_in, const FloatM1D &q_in, FloatM1D &envelope_out)
{
    if (i_in.GetSize() != envelope_out.GetSize())
        envelope_out.Resize(i_in.GetSize());
    FloatM1D cplx_ary;
    InterleaveComplex(i_in, q_in, cplx_ary);
    PowerEnvelope(cplx_ary, envelope_out);
}
void ModDemodMath::PowerEnvelope(const FloatS1D &i_in, const FloatS1D &q_in, FloatS1D &envelope_out)
{

    if (i_in.GetSize() != envelope_out.GetSize())
        envelope_out.Resize(i_in.GetSize());
    FloatS1D cplx_ary;
    InterleaveComplex(i_in, q_in, cplx_ary);
    PowerEnvelope(cplx_ary, envelope_out);
}

void ModDemodMath::Envelope(const FloatM1D &cplx_in, FloatM1D &envelope_out)
{

    // SEE SPR 139256. VP.Mgsq overruns its output array by 1
    // if(cplx_in.GetSize()/2   != envelope_out.GetSize() )  //SPR
    if (cplx_in.GetSize() / 2 + 1 != envelope_out.GetSize())
        envelope_out.Resize(cplx_in.GetSize() / 2 + 1);
    // envelope_out.Resize(cplx_in.GetSize()/2 +1);      //SPR

    // VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize());
    VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize() - 1);
    envelope_out.Resize(envelope_out.GetSize() - 1, SV_CONTENT_KEEP); // SPR
    envelope_out = MATH.Sqrt(envelope_out);
}
void ModDemodMath::Envelope(const FloatS1D &cplx_in, FloatS1D &envelope_out)
{
    // SEE SPR 139256. VP.Mgsq overruns its output array by 1
    // if(cplx_in.GetSize()/2   != envelope_out.GetSize() )  //SPR
    if (cplx_in.GetSize() / 2 + 1 != envelope_out.GetSize())
        envelope_out.Resize(cplx_in.GetSize() / 2 + 1);
    // envelope_out.Resize(cplx_in.GetSize()/2 +1);      //SPR

    // VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize());
    VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize() - 1);
    envelope_out.Resize(envelope_out.GetSize() - 1, SV_CONTENT_KEEP); // SPR
    envelope_out = MATH.Sqrt(envelope_out);
}
void ModDemodMath::Envelope(const FloatM1D &i_in, const FloatM1D &q_in, FloatM1D &envelope_out)
{
    if (i_in.GetSize() != envelope_out.GetSize())
        envelope_out.Resize(i_in.GetSize());
    FloatM1D cplx_ary;
    InterleaveComplex(i_in, q_in, cplx_ary);
    Envelope(cplx_ary, envelope_out);
}
void ModDemodMath::Envelope(const FloatS1D &i_in, const FloatS1D &q_in, FloatS1D &envelope_out)
{
    if (i_in.GetSize() != envelope_out.GetSize())
        envelope_out.Resize(i_in.GetSize());
    FloatS1D cplx_ary;
    InterleaveComplex(i_in, q_in, cplx_ary);
    Envelope(cplx_ary, envelope_out);
}
FloatS ModDemodMath::ComputeWaveformDutyCycle(const FloatS1D &cplxTimeDomain, const FloatS &sampleRate,
                                              const FloatS &smoothingPeriodSeconds,
                                              const FloatS &thresholdRelativeToPeakdB)
{
    FloatS1D envelope;
    Envelope(cplxTimeDomain, envelope);
    return (ComputeEnvelopeDutyCycle(envelope, sampleRate, smoothingPeriodSeconds, thresholdRelativeToPeakdB));
}
FloatS ModDemodMath::ComputeWaveformDutyCycle(const FloatS1D &iArray, const FloatS1D &qArray, const FloatS &sampleRate,
                                              const FloatS &smoothingPeriodSeconds,
                                              const FloatS &thresholdRelativeToPeakdB)
{
    FloatS1D cplx;
    InterleaveComplex(iArray, qArray, cplx);
    return (ComputeWaveformDutyCycle(cplx, sampleRate, smoothingPeriodSeconds, thresholdRelativeToPeakdB));
}
FloatS ModDemodMath::ComputeEnvelopeDutyCycle(const FloatS1D &envelope, const FloatS &sampleRate,
                                              const FloatS &smoothingPeriodSeconds,
                                              const FloatS &thresholdRelativeToPeakdB)
{
    UnsignedS integrationSamples;

    FloatS SampleInterval = 1 / sampleRate;

    if (smoothingPeriodSeconds == UTL_VOID)
        integrationSamples = 10;
    else
        integrationSamples = static_cast<unsigned>(MATH.Round(smoothingPeriodSeconds / SampleInterval));

    FloatS1D envelopeSignal = envelope;

    FloatS1D envLog = MATH.RunningAverage(envelopeSignal, integrationSamples);
    envLog          = MATH.Log(envLog + 1e-19) * 20.0;

    FloatS1D thresholdArray(envLog.GetSize());
    if (thresholdRelativeToPeakdB == UTL_VOID)
    {
        thresholdArray = MATH.Average(envLog) - 15.0;
    }
    else
        thresholdArray = MATH.Max(envLog) - thresholdRelativeToPeakdB;

    FloatS1D clipped(envLog.GetSize());
    VP.CompareGreaterOrEqual(envLog, 1, thresholdArray, 1, clipped, 1, envLog.GetSize());

    return (MATH.Sum(clipped) / clipped.GetSize());
}
FloatM ModDemodMath::ComputeEnvelopeDutyCycle(const FloatM1D &envelope, const FloatS &sampleRate,
                                              const FloatS &smoothingPeriodSeconds,
                                              const FloatS &thresholdRelativeToPeakdB)
{
    UnsignedS integrationSamples;

    FloatS SampleInterval = 1 / sampleRate;

    if (smoothingPeriodSeconds == UTL_VOID)
        integrationSamples = 9;
    else
        integrationSamples = static_cast<unsigned>(MATH.Round(smoothingPeriodSeconds / SampleInterval));

    FloatM1D envelopeSignal = envelope;

    FloatM1D envLog = MATH.RunningAverage(envelopeSignal, integrationSamples);
    envLog          = MATH.Log(envLog + 1e-19) * 20.0;

    FloatM1D thresholdArray(envLog.GetSize());
    if (thresholdRelativeToPeakdB == UTL_VOID)
    {
        thresholdArray = MATH.Average(envLog) - 15.0;
    }
    else
        thresholdArray = MATH.Max(envLog) - thresholdRelativeToPeakdB;

    FloatM1D clipped(envLog.GetSize());
    VP.CompareGreaterOrEqual(envLog, 1, thresholdArray, 1, clipped, 1, envLog.GetSize());

    return (MATH.Sum(clipped) / clipped.GetSize());
}
void ModDemodMath::PeakToAverage(const FloatS1D &i_in, const FloatS1D &q_in, FloatS &peak_to_average_db)
{

    FloatS1D MagEnvelope(i_in.GetSize());
    FloatS   PeakMag, RmsMag;

    Envelope(i_in, q_in,
             MagEnvelope); // Note: This is sqrt(i*i + q*q), not (i*i + q*q)
    PeakMag            = MATH.Max(MagEnvelope);
    RmsMag             = MATH.RMS(MagEnvelope);
    peak_to_average_db = MATH.Log(PeakMag / RmsMag) * 20.0;
}
void ModDemodMath::PeakToAverage(const FloatM1D &i_in, const FloatM1D &q_in, FloatM &peak_to_average_db)
{

    FloatM1D MagEnvelope(i_in.GetSize());
    FloatM   PeakMag, RmsMag;

    Envelope(i_in, q_in,
             MagEnvelope); // Note: This is sqrt(i*i + q*q), not (i*i + q*q)
    PeakMag            = MATH.Max(MagEnvelope);
    RmsMag             = MATH.RMS(MagEnvelope);
    peak_to_average_db = MATH.Log(PeakMag / RmsMag) * 20.0;
}
void ModDemodMath::PeakToAverage(const FloatS1D &cplx_in, FloatS &peak_to_average_db)
{

    FloatS1D MagEnvelope(cplx_in.GetSize() / 2);
    FloatS   PeakMag, RmsMag;

    Envelope(cplx_in,
             MagEnvelope); // Note: This is sqrt(i*i + q*q), not (i*i + q*q)
    PeakMag            = MATH.Max(MagEnvelope);
    RmsMag             = MATH.RMS(MagEnvelope);
    peak_to_average_db = MATH.Log(PeakMag / RmsMag) * 20.0;
}
void ModDemodMath::PeakToAverage(const FloatM1D &cplx_in, FloatM &peak_to_average_db)
{

    FloatM1D MagEnvelope(cplx_in.GetSize() / 2);
    FloatM   PeakMag, RmsMag;

    Envelope(cplx_in,
             MagEnvelope); // Note: This is sqrt(i*i + q*q), not (i*i + q*q)
    PeakMag            = MATH.Max(MagEnvelope);
    RmsMag             = MATH.RMS(MagEnvelope);
    peak_to_average_db = MATH.Log(PeakMag / RmsMag) * 20.0;
}

void ModDemodMath::Integrate(const FloatS1D &in_wave, FloatS1D &out_wave)
{
    UnsignedS size = in_wave.GetSize();
    if (out_wave.GetSize() != size)
        out_wave.Resize(size);
    //    unsigned long i;
    //    out_wave[0] = in_wave[0];
    //    for(i=1; i<size; i++)
    //    {
    //        out_wave[i] =  out_wave[i-1]+in_wave[i];
    //    }

    FloatS1D iwave = in_wave;
    double * out;
    double * in;
    double * junk;
    iwave.GetPointers(in, junk);
    out_wave.GetPointers(out, junk);

    unsigned long i;
    out[0] = in[0];
    for (i = 1; i < size; i++)
        out[i] = out[i - 1] + in[i];
}
void ModDemodMath::Integrate(const FloatM1D &in_wave, FloatM1D &out_wave)
{
    UnsignedS size = in_wave.GetSize();
    if (out_wave.GetSize() != size)
        out_wave.Resize(size);
    //    unsigned long i;
    //    out_wave.SetValue(0, in_wave[0]);
    //    for(i=1; i<size; i++)
    //    {
    //        out_wave.SetValue(i , out_wave[i-1]+in_wave[i]);
    //    }
    FloatM1D iwave = in_wave;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        double *out;
        double *in;
        double *junk;
        iwave[*siterator].GetPointers(in, junk);
        out_wave[*siterator].GetPointers(out, junk);

        unsigned long i;
        out[0] = in[0];
        for (i = 1; i < size; i++)
            out[i] = out[i - 1] + in[i];
    }
}
void ModDemodMath::PhaseProfile(const FloatM1D &cplx_in, PhaseFormatS format, FloatM1D &phase_out)
{
    if (phase_out.GetSize() != cplx_in.GetSize() / 2)
        phase_out.Resize(cplx_in.GetSize() / 2);

    UnsignedS size   = phase_out.GetSize();
    FloatS    pi_loc = MATH.Rad(FloatS(180.0));
    FloatM1D  i_ary(size), q_ary(size), phase_wrapped(size);

    DeInterleaveComplex(cplx_in, i_ary, q_ary);
    // VP.ATan2(i_ary, 1, q_ary,1, phase_wrapped, 1, size); //Reversed from cad
    VP.ATan2(q_ary, 1, i_ary, 1, phase_wrapped, 1, size);
    VP.PhaseUnwrapRad(pi_loc, phase_wrapped, 1, phase_out, 1, size);

    if (format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);
}
void ModDemodMath::PhaseProfile(const FloatS1D &cplx_in, PhaseFormatS format, FloatS1D &phase_out)
{
    if (phase_out.GetSize() != cplx_in.GetSize() / 2)
        phase_out.Resize(cplx_in.GetSize() / 2);

    UnsignedS size   = phase_out.GetSize();
    FloatS    pi_loc = MATH.Rad(FloatS(180.0));
    FloatS1D  i_ary(size), q_ary(size), phase_wrapped(size);

    DeInterleaveComplex(cplx_in, i_ary, q_ary);
    VP.ATan2(i_ary, 1, q_ary, 1, phase_wrapped, 1, size); // Rev from cad
    VP.ATan2(q_ary, 1, i_ary, 1, phase_wrapped, 1, size);
    VP.PhaseUnwrapRad(pi_loc, phase_wrapped, 1, phase_out, 1, size);

    if (format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);
}
void ModDemodMath::PhaseProfile(const FloatM1D &i_in, const FloatM1D &q_in, PhaseFormatS format, FloatM1D &phase_out)
{

    if (phase_out.GetSize() != i_in.GetSize())
        phase_out.Resize(i_in.GetSize());

    UnsignedS size   = phase_out.GetSize();
    FloatS    pi_loc = MATH.Rad(FloatS(180.0));
    FloatM1D  phase_wrapped(size);

    VP.ATan2(i_in, 1, q_in, 1, phase_wrapped, 1, size); // rev from cad
    VP.ATan2(q_in, 1, i_in, 1, phase_wrapped, 1, size);
    VP.PhaseUnwrapRad(pi_loc, phase_wrapped, 1, phase_out, 1, size);

    if (format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);
}
void ModDemodMath::PhaseProfile(const FloatS1D &i_in, const FloatS1D &q_in, PhaseFormatS format, FloatS1D &phase_out)
{

    if (phase_out.GetSize() != i_in.GetSize())
        phase_out.Resize(i_in.GetSize());

    UnsignedS size   = phase_out.GetSize();
    FloatS    pi_loc = MATH.Rad(FloatS(180.0));
    FloatS1D  phase_wrapped(size);

    VP.ATan2(i_in, 1, q_in, 1, phase_wrapped, 1, size); // Rev from cade
    VP.ATan2(q_in, 1, i_in, 1, phase_wrapped, 1, size);
    VP.PhaseUnwrapRad(pi_loc, phase_wrapped, 1, phase_out, 1, size);

    if (format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);
}

///////////////////////////////////
void ModDemodMath::PhaseProfileWrapped(const FloatM1D &cplx_in, PhaseFormatS format, FloatM1D &phase_out)
{
    if (phase_out.GetSize() != cplx_in.GetSize() / 2)
        phase_out.Resize(cplx_in.GetSize() / 2);

    UnsignedS size   = phase_out.GetSize();
    FloatS    pi_loc = MATH.Rad(FloatS(180.0));
    FloatM1D  i_ary(size), q_ary(size), phase_wrapped(size);

    DeInterleaveComplex(cplx_in, i_ary, q_ary);
    // VP.ATan2(i_ary, 1, q_ary,1, phase_wrapped, 1, size); //Reversed from cad
    VP.ATan2(q_ary, 1, i_ary, 1, phase_out, 1, size);

    if (format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);
}
void ModDemodMath::PhaseProfileWrapped(const FloatS1D &cplx_in, PhaseFormatS format, FloatS1D &phase_out)
{
    if (phase_out.GetSize() != cplx_in.GetSize() / 2)
        phase_out.Resize(cplx_in.GetSize() / 2);

    UnsignedS size   = phase_out.GetSize();
    FloatS    pi_loc = MATH.Rad(FloatS(180.0));
    FloatS1D  i_ary(size), q_ary(size), phase_wrapped(size);

    DeInterleaveComplex(cplx_in, i_ary, q_ary);
    // VP.ATan2(i_ary, 1, q_ary,1, phase_wrapped, 1, size);    //Rev from cad
    VP.ATan2(q_ary, 1, i_ary, 1, phase_out, 1, size);

    if (format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);
}
void ModDemodMath::PhaseProfileWrapped(const FloatM1D &i_in, const FloatM1D &q_in, PhaseFormatS format,
                                       FloatM1D &phase_out)
{

    if (phase_out.GetSize() != i_in.GetSize())
        phase_out.Resize(i_in.GetSize());

    UnsignedS size   = phase_out.GetSize();
    FloatS    pi_loc = MATH.Rad(FloatS(180.0));
    FloatM1D  phase_wrapped(size);

    // VP.ATan2(i_in, 1, q_in,1, phase_wrapped, 1, size);  //rev from cad
    VP.ATan2(q_in, 1, i_in, 1, phase_wrapped, 1, size);

    if (format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);
}
void ModDemodMath::PhaseProfileWrapped(const FloatS1D &i_in, const FloatS1D &q_in, PhaseFormatS format,
                                       FloatS1D &phase_out)
{

    if (phase_out.GetSize() != i_in.GetSize())
        phase_out.Resize(i_in.GetSize());

    UnsignedS size   = phase_out.GetSize();
    FloatS    pi_loc = MATH.Rad(FloatS(180.0));
    FloatS1D  phase_wrapped(size);

    // VP.ATan2(i_in, 1, q_in,1, phase_wrapped, 1, size); //Rev from cade
    VP.ATan2(q_in, 1, i_in, 1, phase_wrapped, 1, size);

    if (format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);
}
// void ModDemodMath::BuildSmoothingFilter(const SmoothingFilterTypeS &type,
// const UnsignedS& width, FloatS1D& filterTaps)
//{
//   std::vector<double> impulse(width, 0.0);
//   std::vector<double> xvals(width, 0.0);
//   std::vector<double> coef;
//   switch(type)
//   {
//    case(SMOOTH_FILTER_UNWEIGHTED):
//
//        filterTaps.Resize(width);
//        filterTaps=1/(double)width;
//        break;
//    case(SMOOTH_FILTER_WEIGHTED):
//        if(width%2=0)
//        {
//            fprintf(stderr, "ERROR:ModDemodMath::BuildSmoothingFilter ->
//            Filter width must be odd!\n");
//            return;
//        }
//        for(int i = 0;i<width;i++)
//            xvals[i] = (double)i;
//
//
//        impulse[(width-1)/2] = 1.0;
//        PolyFit(impulse, xvals,3, coef);
//
//        filterTaps.Resize(width);
//        for(int i = 0;i<filterTaps.GetSize();i++)
//        {
//            filterTaps[i] = PolyValue(coef,(double)i);
//        }
//
//        break;
//    default:
//
//
//    break;
//
//   }
//
//
//}
/////////////

void ModDemodMath::GaussianWindow(const FloatS &sigma, FloatS1D &windowArray)
{
    UnsignedS numElements = windowArray.GetSize();

    double xval = -((double)numElements / 2);
    for (int idx = 0; idx < numElements; idx++)
    {
        windowArray[idx] = exp(-0.5 * (((double)xval / sigma) * ((double)xval / sigma)));
        xval++;
    }
}
void ModDemodMath::BuildBurstTaperWindow(const UnsignedS &totalWindowSamples, const UnsignedS &powerRampSamples,
                                         const BurstTaperFunction &function, FloatM1D &outputWindow)
{
    FloatS1D array;
    BuildBurstTaperWindow(totalWindowSamples, powerRampSamples, function, array);
    outputWindow.Resize(array.GetSize(), SV_CONTENT_LOSE);
    outputWindow = array;
}
void ModDemodMath::BuildBurstTaperWindow(const UnsignedS &totalWindowSamples, const UnsignedS &powerRampSamples,
                                         const BurstTaperFunction &function, FloatS1D &outputWindow)
{
    FloatS1D rampArray(powerRampSamples * 2);
    rampArray = 0.0;
    outputWindow.Resize(totalWindowSamples);
    outputWindow = 1.0;

    if (powerRampSamples > 1)
    {
        if (function == TAPER_COSINE && powerRampSamples > 1)
        {
            rampArray[0] = 0.5;
            rampArray[2] = -0.5;
            rampArray[3] = 0.0;
            rampArray    = MATH.InverseFFT(rampArray);
        }
        else
        {
            rampArray = MATH.GenerateTriangle(powerRampSamples * 2, 0, 1.0, powerRampSamples - 1);
        }
        outputWindow.Slice(0, powerRampSamples - 1) = rampArray.Slice(0, powerRampSamples - 1);
        outputWindow.Slice(totalWindowSamples - powerRampSamples, totalWindowSamples - 1) =
            rampArray.Slice(powerRampSamples, powerRampSamples * 2 - 1);
    }
}
void ModDemodMath::BuildGDemodReferences(const FloatS1D &ichips, const FloatS1D &qchips, const FloatS &chipRate,
                                         const UnsignedS &oversampling, const FloatS &ifFreq, const FloatS &filterAlpha,
                                         const StringS &baseName)
{
    UnsignedS numChips = ichips.GetSize();
    if (qchips.GetSize() != numChips)
    {
        fprintf(stderr, "ModDemodMath::BuildGDemodReferences->ERROR: i chips size "
                        "does not match q chips size\n");
        return;
    }

    WriteFloatArray(baseName + "ideal_sym" + numChips + "_i.bin", ichips);
    WriteFloatArray(baseName + "ideal_sym" + numChips + "_q.bin", qchips);

    FloatS1D iup, qup;
    iup = MATH.UpSample(ichips, oversampling, UP_SAMPLE_ZERO_PAD);
    qup = MATH.UpSample(qchips, oversampling, UP_SAMPLE_ZERO_PAD);

    FloatS1D complex;
    InterleaveComplex(iup, qup, complex);

    FloatS1D filter(iup.GetSize());
    BuildCosineFilter(FILTER_RRC, oversampling, filterAlpha, filter);
    FloatS1D freqFilter = MATH.FFT(filter);

    FloatS1D filterMag;
    Envelope(freqFilter, filterMag);

    filterMag /= MATH.Max(filterMag);
    // filterMag[0] = (MATH.Max(filterMag)/2);

    VSAPlotter::PLOT.BasicLine("BuildGDemodReferences", "filterMag", "filterMag", filterMag);

    freqFilter = 0.0;
    FloatS1D zeroArray(filterMag.GetSize(), 0.0);
    InterleaveComplex(filterMag, zeroArray, freqFilter);
    filter = MATH.InverseFFT(freqFilter);

    FloatS1D filterComplex(numChips * oversampling * 2, 0.0);
    VP.Pick(filter, 0, 1, filterComplex, 0, 2, numChips * oversampling);
    freqFilter = MATH.ComplexFFT(filterComplex);

    VSAPlotter::PLOT.BasicLine("BuildGDemodReferences", "ComplexFilter", "freqFilter", freqFilter);

    // Create the reference filter for the demodulator
    FloatS1D filterMod;
    zeroArray.Resize(filter.GetSize());
    zeroArray = 0.0;
    ModulateOntoCarrier(filter, zeroArray, chipRate * oversampling, ifFreq, filterMod);
    filterMod = MATH.FFT(filterMod);
    VSAPlotter::PLOT.BasicLine("BuildGDemodReferences", "modulatedFilter", "filterMod", filterMod);

    WriteFloatArray(baseName + "filter_sym" + numChips + "_x" + oversampling + "_" + filterAlpha + "_RRC_IFfreq" +
                        ifFreq + ".bin",
                    filterMod);

    ////////////////////////////////////////////////
    // Filter I/q

    FloatS1D fdSignal       = MATH.ComplexFFT(complex);
    FloatS1D filterFdSignal = MATH.ComplexMultiply(fdSignal, freqFilter);
    complex                 = MATH.InverseComplexFFT(filterFdSignal);
    // NormalizeToRss(iup, qup);
    VSAPlotter::PLOT.BasicLine("BuildGDemodReferences", "IQ", "Iraw", iup);
    VSAPlotter::PLOT.BasicLine("BuildGDemodReferences", "IQ", "Qraw", qup);

    DeInterleaveComplex(complex, iup, qup); // Filtered

    FloatS par;
    PeakToAverage(iup, qup, par);

    // NormalizeToRss(iup, qup);
    VSAPlotter::PLOT.BasicLine("BuildGDemodReferences", "IQ", "Ifilt", iup);
    VSAPlotter::PLOT.BasicLine("BuildGDemodReferences", "IQ", "Qfilt", qup);

    WriteFloatArray(baseName + "bb_sym" + numChips + "_x" + oversampling + "_" + filterAlpha + "_RRC_i.bin", iup);
    WriteFloatArray(baseName + "bb_sym" + numChips + "_x" + oversampling + "_" + filterAlpha + "_RRC_q.bin", qup);

    // Conjugate spectrum
    fdSignal       = MATH.ComplexFFT(complex); // Filter twice because correlation occurs after filter in demod
    filterFdSignal = MATH.ComplexMultiply(fdSignal, freqFilter);
    complex        = MATH.InverseComplexFFT(filterFdSignal);
    DeInterleaveComplex(complex, iup, qup);

    NormalizeToRss(iup, qup);

    VSAPlotter::PLOT.BasicLine("BuildGDemodReferences", "IQx", "Ifilt", iup);
    VSAPlotter::PLOT.BasicLine("BuildGDemodReferences", "IQx", "Qfilt", qup);

    FloatS1D carrierSig;

    ModulateOntoCarrier(iup, qup, chipRate * oversampling, ifFreq, carrierSig);

    VSAPlotter::PLOT.BasicLine("BuildGDemodReferences", "conjSpec", "carrierSig", carrierSig);

    carrierSig = MATH.FFT(carrierSig);
    VP.Neg(carrierSig.Slice(1, numChips * oversampling - 1), 2, carrierSig.Slice(1, numChips * oversampling - 1), 2,
           numChips * oversampling / 2);

    WriteFloatArray(baseName + "spectrum_sym" + numChips + "_x" + oversampling + "_" + filterAlpha + "_RRC_IFfreq" +
                        ifFreq + ".bin",
                    carrierSig);

    FloatS1D constel;
    InterleaveComplex(ichips, qchips, constel);

    VSAPlotter::PLOT.Constellation("BuildGDemodReferences", "IQConstel", "constel", constel);

    std::string filestring = std::string(baseName) + "RfConfiguration.txt";
    FILE *      thefile    = NULL;
    thefile                = fopen(filestring.c_str(), "w");
    if (!thefile)
    {
        fprintf(stderr, "ERROR! Unable To Open File %s\n", filestring.c_str());
        return;
    }

    fprintf(thefile, "/////////////////////////////////\n");
    fprintf(thefile, "//GDEMOD Waveform File\n");
    fprintf(thefile, "//Created with ModDemodMath::BuildGDemodReferences using "
                     "raw chip data\n");
    fprintf(thefile, "/////////////////////////////////\n\n");

    fprintf(thefile, "///////////////////////////////////////\n");
    fprintf(thefile, "//Waveform Parameters\n");
    fprintf(thefile, "///////////////////////////////////////\n");
    fprintf(thefile, "BBSourceWaveInPhase   \"%s\"\n",
            ((std::string)(baseName + "bb_sym" + numChips + "_x" + oversampling + "_" + filterAlpha + "_RRC_i.bin"))
                .c_str());
    fprintf(thefile, "BBSourceWaveQuadrature   \"%s\"\n",
            ((std::string)(baseName + "bb_sym" + numChips + "_x" + oversampling + "_" + filterAlpha + "_RRC_q.bin"))
                .c_str());
    fprintf(thefile, "BBSourceWaveInPhaseFormat 0\n");
    fprintf(thefile, "BBSourceWaveQuadratureFormat 0\n");
    fprintf(thefile, "BBSourceNumSamples %u\n", iup.GetSize());
    fprintf(thefile, "BBSourceSampleRate    %f\n", (double)chipRate.GetScalarValue() * (double)oversampling);
    fprintf(thefile, "BBSourcePeakToAverage %f\n", par.GetScalarValue());
    fprintf(thefile, "\n\n");

    fprintf(thefile, "///////////////////////////////////////\n");
    fprintf(thefile, "//Demodulation Filter Parameters\n");
    fprintf(thefile, "///////////////////////////////////////\n");
    fprintf(thefile, "FilterWaveFreqResponseReal    \"%s\"\n",
            ((std::string)(baseName + "filter_sym" + numChips + "_x" + oversampling + "_" + filterAlpha +
                           "_RRC_IFfreq" + ifFreq + ".bin"))
                .c_str());
    fprintf(thefile, "FilterWaveFreqResponseRealFormat  0\n");
    fprintf(thefile, "FilterWaveNumSamples  %u\n", filterMod.GetSize());
    fprintf(thefile, "FilterWaveSampleRate %f\n", (double)chipRate.GetScalarValue() * (double)oversampling);
    fprintf(thefile, "\n\n");

    fprintf(thefile, "///////////////////////////////////////\n");
    fprintf(thefile, "//Reference Waveform Parameters\n");
    fprintf(thefile, "///////////////////////////////////////\n");
    fprintf(thefile, "RefWaveReal    \"%s\"\n",
            ((std::string)(baseName + "spectrum_sym" + numChips + "_x" + oversampling + "_" + filterAlpha +
                           "_RRC_IFfreq" + ifFreq + ".bin"))
                .c_str());
    fprintf(thefile, "RefWaveRealFormat  0\n");
    fprintf(thefile, "RefWaveNumSamples  %u\n", carrierSig.GetSize());
    fprintf(thefile, "RefWaveSampleRate %f\n", (double)chipRate.GetScalarValue() * (double)oversampling);

    fprintf(thefile, "\n\n");
    fprintf(thefile, "///////////////////////////////////////\n");
    fprintf(thefile, "//Ideal Chips\n");
    fprintf(thefile, "///////////////////////////////////////\n");
    fprintf(thefile, "RawChipInPhase    \"%s\"\n",
            ((std::string)(baseName + "ideal_sym" + numChips + "_i.bin")).c_str());
    fprintf(thefile, "RawChipQuadrature    \"%s\"\n",
            ((std::string)(baseName + "ideal_sym" + numChips + "_q.bin")).c_str());
    fprintf(thefile, "RawChipInPhaseFormat  0\n");
    fprintf(thefile, "RawChipQuadratureFormat  0\n");
    fprintf(thefile, "RawChipNumSamples %u\n", ichips.GetSize());
    fprintf(thefile, "RawChipSampleRate %f\n", (double)chipRate.GetScalarValue());
    fprintf(thefile, "\n\n");

    fclose(thefile);
}

void ModDemodMath::GaussianImpulse(const FloatS &btProd, const FloatS &samplingRate, const FloatS &oversamplingRatio,
                                   FloatS1D &filterCoefficients)
{

    FloatS ln2       = MATH.Ln(2.0);
    FloatS pi2divln2 = 2.0 * M_PI / ln2;
    FloatS ln2Div2   = ln2 / 2.0;

    UnsignedS numTaps = filterCoefficients.GetSize();
    FloatS    B3dB    = (btProd * (samplingRate / oversamplingRatio)) * 2.0 * M_PI;
    FloatS    alpha   = 0.5 * ln2 / (B3dB * B3dB);
    FloatS    beta    = MATH.Sqrt(2.0 / M_PI) * (0.5 * MATH.Sqrt(M_PI / (2.0 * alpha)));

    IntS   centre;
    FloatS T0;
    if (numTaps % 2 == 0)
    {
        centre = numTaps / 2;
        T0     = FloatS((double)centre) / samplingRate;
    }
    else
    {
        centre = (numTaps + 1) / 2;
        T0     = FloatS((double)centre - 1) / samplingRate;
    }
    IntS   count = 0;
    FloatS t;
    for (int i = 1; i < numTaps; i++)
    {
        count += 1;
        t                     = (double)(i) / samplingRate;
        filterCoefficients[i] = (1.0 / MATH.Sqrt(M_PI)) * beta * MATH.Exp(-1.0 * (t - T0) * (t - T0) * beta * beta);
    }
    FloatS sumval = MATH.Sum(filterCoefficients);
    filterCoefficients /= sumval;
}
void ModDemodMath::BuildCosineFilterFreqResponse(const CosFilterTypeS &type, const FloatS &fRolloffStart,
                                                 const FloatS &beta, const FloatS &sampleRate,
                                                 FloatS1D &filterMagArrayOut)
{

    UnsignedS numPoints = filterMagArrayOut.GetSize();
    FloatS    fres      = sampleRate / numPoints;
    FloatS    period    = 1 / fRolloffStart;
    bool      pt        = true;
    for (int i = 0; i < numPoints; i++)
    {
        FloatS freq = i * fres;
        if (freq <= (1 - beta) / (2 * period))
            filterMagArrayOut[i] = period;
        else
        {
            if (freq <= (1.0 + beta) / (2.0 * period))
            {
                if (pt)
                {
                    //  printf("Freq = %f\n", freq.GetScalarValue());
                    pt = false;
                }

                filterMagArrayOut[i] =
                    (period / 2.0) *
                    (1.0 + MATH.Cos(((M_PI * period) / beta) * (MATH.Abs(freq) - ((1.0 - beta) / (2.0 * period)))));
            }
            else
                filterMagArrayOut[i] = 0.0;
        }
    }

    int j = 1;
    for (int i = numPoints - 1; i >= numPoints / 2; --i)
    {

        filterMagArrayOut[i] = filterMagArrayOut[j];
        j++;
    }

    if (type == FILTER_RRC)
        filterMagArrayOut = MATH.Sqrt(filterMagArrayOut);
}
void ModDemodMath::BuildCosineFilter(const CosFilterTypeS &type, const FloatS &osr, const FloatS &alpha_beta,
                                     FloatS1D &filter_taps)
{
    UnsignedS num_taps = filter_taps.GetSize();
    FloatS    time_index, time_symbol, time_length;
    FloatS    Alpha = alpha_beta;
    FloatS    pi    = MATH.Rad(FloatS(180.0));
    UnsignedS j;

    time_symbol = FloatS(osr);
    time_length = FloatS((unsigned)num_taps);

    switch (type)
    {
    case (FILTER_RC):
        for (j = 0; j < num_taps; ++j)
        {
            time_index = (((time_length / 2.0) + 0.5) * -1.0) + FloatS(float(j + 1));

            if (time_index == 0.0)
            {
                filter_taps[j] = 1.0;
            }
            else
            {
                if (MATH.Abs(time_index) == (time_symbol / (2.0 * Alpha)))
                    filter_taps[j] = (Alpha / 2.0) * MATH.Sin(pi / (2.0 * Alpha));
                else
                    filter_taps[j] =
                        ((MATH.Sin(pi * time_index / time_symbol)) / (pi * time_index / time_symbol)) *
                        ((MATH.Cos(Alpha * pi * time_index / time_symbol)) /
                         (1. - (2.0 * Alpha * time_index / time_symbol) * (2.0 * Alpha * time_index / time_symbol)));
            }
        }
        break;
    case (FILTER_RRC):
        for (j = 0; j < num_taps; ++j)
        {

            time_index = (((time_length / 2.0) + 0.5) * -1.0) + FloatS(float(j + 1));

            if (time_index == 0.0)
            {
                filter_taps[j] = 1.0 - pi / (4.0 * Alpha) * (Alpha - 1.0);
            }
            else
            {
                if (MATH.Abs((time_index / time_symbol) * Alpha) == (0.25))
                    filter_taps[j] = MATH.Sqrt(FloatS(2.0)) / FloatS(8.0) *
                                     ((pi * MATH.Cos(pi / (4.0 * Alpha)) + pi * MATH.Sin(pi / (4.0 * Alpha))) +
                                      2.0 * (MATH.Sin(pi / (4.0 * Alpha)) - MATH.Cos(pi / (4.0 * Alpha))));
                else
                    filter_taps[j] =
                        (MATH.Cos((1.0 + Alpha) * pi * (time_index / time_symbol)) +
                         MATH.Sin((1. - Alpha) * pi * (time_index / time_symbol)) /
                             (4.0 * Alpha * (time_index / time_symbol))) /
                        (1.0 - (4.0 * Alpha * (time_index / time_symbol)) * (4.0 * Alpha * (time_index / time_symbol)));
            }

            filter_taps[j] = 4.0 * ((Alpha / pi) * filter_taps[j]);
        }
        break;

    default:
        break;
    }

    FloatS sumval = MATH.Sum(filter_taps);
    filter_taps /= sumval;
}
void ModDemodMath::BuildCosineFilter(const CosFilterTypeS &type, const UnsignedS &osr, const FloatS &alpha_beta,
                                     FloatS1D &filter_taps)
{
    UnsignedS num_taps = filter_taps.GetSize();
    FloatS    time_index, time_symbol, time_length;
    FloatS    Alpha = alpha_beta;
    FloatS    pi    = MATH.Rad(FloatS(180.0));
    UnsignedS j;

    time_symbol = FloatS((unsigned)osr);
    time_length = FloatS((unsigned)num_taps);

    switch (type)
    {
    case (FILTER_RC):
        for (j = 0; j < num_taps; ++j)
        {
            time_index = (((time_length / 2.0) + 0.5) * -1.0) + FloatS(float(j + 1));

            if (time_index == 0.0)
            {
                filter_taps[j] = 1.0;
            }
            else
            {
                if (MATH.Abs(time_index) == (time_symbol / (2.0 * Alpha)))
                    filter_taps[j] = (Alpha / 2.0) * MATH.Sin(pi / (2.0 * Alpha));
                else
                    filter_taps[j] =
                        ((MATH.Sin(pi * time_index / time_symbol)) / (pi * time_index / time_symbol)) *
                        ((MATH.Cos(Alpha * pi * time_index / time_symbol)) /
                         (1. - (2.0 * Alpha * time_index / time_symbol) * (2.0 * Alpha * time_index / time_symbol)));
            }
        }
        break;
    case (FILTER_RRC):
        for (j = 0; j < num_taps; ++j)
        {

            time_index = (((time_length / 2.0) + 0.5) * -1.0) + FloatS(float(j + 1));

            if (time_index == 0.0)
            {
                filter_taps[j] = 1.0 - pi / (4.0 * Alpha) * (Alpha - 1.0);
            }
            else
            {
                if (MATH.Abs((time_index / time_symbol) * Alpha) == (0.25))
                    filter_taps[j] = MATH.Sqrt(FloatS(2.0)) / FloatS(8.0) *
                                     ((pi * MATH.Cos(pi / (4.0 * Alpha)) + pi * MATH.Sin(pi / (4.0 * Alpha))) +
                                      2.0 * (MATH.Sin(pi / (4.0 * Alpha)) - MATH.Cos(pi / (4.0 * Alpha))));
                else
                    filter_taps[j] =
                        (MATH.Cos((1.0 + Alpha) * pi * (time_index / time_symbol)) +
                         MATH.Sin((1. - Alpha) * pi * (time_index / time_symbol)) /
                             (4.0 * Alpha * (time_index / time_symbol))) /
                        (1.0 - (4.0 * Alpha * (time_index / time_symbol)) * (4.0 * Alpha * (time_index / time_symbol)));
            }

            filter_taps[j] = 4.0 * ((Alpha / pi) * filter_taps[j]);
        }
        break;

    default:
        break;
    }

    FloatS sumval = MATH.Sum(filter_taps);
    filter_taps /= sumval;
}
// void ModDemodMath::Sort(FloatS1D &array)
//{
//    unsigned arraySize = array.GetSize();
//    unsigned i, j;
//    FloatS temporary;
//
//    double *ptr, *dontcare;
//    array.GetPointers(ptr, dontcare);
//    std::sort(ptr, dontcare); //FIX: This last ptr needs to go one beyond the
//    end of the array
//
////    for(i=1;i<arraySize;i++)
////    {
////        j=i;
////        while((j>0)&&(ptr[j-1] > ptr[j]))
////        {
////            temporary = ptr[j];
////            ptr[j]= ptr[j-1];
////            ptr[j-1] = temporary;
////            j--;
////        }
////     }
////
//}
// void ModDemodMath::Ccdf(FloatS1D &iAry, FloatS1D &qAry, FloatS2D &ccdfCurve)
//{
//    UnsignedS inSize = iAry.GetSize();
//    if(inSize!=qAry.GetSize())
//    {
//        fprintf(stderr, "ModDemodMath::Ccdf Error. I and Q arrays must have
//        the same dimensions\n");
//        return;
//    }
//    FloatS1D envel;
//    FloatS avgPower;
//    Envelope(iAry, qAry, envel); //sqrt(II+QQ)
//    envel*=envel; //Power
//
//    avgPower = MATH.Average(envel);
//    envel/=avgPower; //Everything is referenced to the average power envelope
//
//    Sort(envel); //Sort in ascending order
//
//    double *start, *end;
//    double *countStart, *countEnd;
//    envel.GetPointers(start, end);
//    FloatS1D counter(envel.GetSize(), 0);
//    counter.GetPointers(countStart, countEnd);
//
//    double currentVal = 0.0;
//    unsigned counterz = 0;
//    double scale = (double)inSize.GetScalarValue();
//    #if 0
//    //Going to compute for all values, not just values above average power.
//    for(double *val = start,  *countVal =
//    countStart;(val!=end)&&(countVal!=countEnd);val++, countVal++)
//    {
//        currentVal = *val;
//        counterz = 0;
//        for(double *val2= start;val2!=end;val2++)
//         {
//            if(*val2 >= currentVal)
//               counterz++;
//
//         }
//        *countVal = counterz;
//
//    }
//    #else
//     VP.GenerateRamp(scale, -1.0, counter, 1, inSize);
//    #endif
//
//     counter/=scale;
//   // counter=envel;
//     counter*=100;
//    envel = MATH.Log(envel+0.0001e-18)*10.0;
//
//   FloatS1D inter;
//   InterleaveComplex(envel, counter, inter);
// VSAPlotter::PLOT.BasicLine("CCDFDebug", "Envelope", "env", envel);
// VSAPlotter::PLOT.BasicLine("CCDFDebug", "counter", "count", counter);
// VSAPlotter::PLOT.BasicXY("CCDFDebug", "ccdf", "yep", inter);
//
//}
void ModDemodMath::CcdfCurve(FloatS1D &iAry, FloatS1D &qAry, FloatS1D &ccdfCurve)
{
    UnsignedS inSize = iAry.GetSize();
    if (inSize != qAry.GetSize())
    {
        fprintf(stderr, "ModDemodMath::Ccdf Error. I and Q arrays must have the "
                        "same dimensions\n");
        return;
    }

    if (inSize == 0)
    {
        fprintf(stderr, "ModDemodMath::Ccdf Error. Input arrays must have a size "
                        "greater than zero\n");
        return;
    }
    if (ccdfCurve.GetSize() < inSize * 2)
        ccdfCurve.Resize(inSize * 2);

    double *iPtr;
    double *qPtr;
    double *xPtr;
    double *yPtr;
    double *dontCare;

    FloatS1D x(inSize);
    FloatS1D y(inSize);

    iAry.GetPointers(iPtr, dontCare);
    qAry.GetPointers(qPtr, dontCare);
    x.GetPointers(xPtr, dontCare);
    y.GetPointers(yPtr, dontCare);

    CcdfCalc(iPtr, qPtr, inSize, xPtr, yPtr);

    InterleaveComplex(x, y, ccdfCurve);
    // VSAPlotter::PLOT.BasicLine("CCDFDebug", "Envelope", "env", envel);
    // VSAPlotter::PLOT.BasicLine("CCDFDebug", "counter", "count", counter);
    // VSAPlotter::PLOT.BasicXY("CCDFDebug", "ccdf", "yep", inter);
}
void ModDemodMath::CcdfValue(FloatS1D &iAry, FloatS1D &qAry, const FloatS1D &requestedPercentages,
                             FloatS1D &powerAboveAverage)
{
    UnsignedS inSize = iAry.GetSize();
    if (inSize != qAry.GetSize())
    {
        fprintf(stderr, "ModDemodMath::Ccdf Error. I and Q arrays must have the "
                        "same dimensions\n");
        return;
    }

    if (inSize == 0)
    {
        fprintf(stderr, "ModDemodMath::Ccdf Error. Input arrays must have a size "
                        "greater than zero\n");
        return;
    }
    if (powerAboveAverage.GetSize() < requestedPercentages.GetSize())
        powerAboveAverage.Resize(requestedPercentages.GetSize());

    double *iPtr;
    double *qPtr;
    double *xPtr;
    double *yPtr;
    double *dontCare;

    FloatS1D x(inSize);
    FloatS1D y(inSize);

    iAry.GetPointers(iPtr, dontCare);
    qAry.GetPointers(qPtr, dontCare);
    x.GetPointers(xPtr, dontCare);
    y.GetPointers(yPtr, dontCare);

    CcdfCalc(iPtr, qPtr, inSize, xPtr, yPtr);

    unsigned long idx;
    for (int count = 0; count < requestedPercentages.GetSize(); count++)
    {
        idx                      = FindTargetIndex(yPtr, inSize, requestedPercentages[count]);
        powerAboveAverage[count] = x[idx];
    }
}
void ModDemodMath::Quantize(const FloatS1D &inputArray, const IntS &numBits, FloatS1D &outputArray)
{
    // Note, input array should be normaized to 1.
    double scale = pow(2.0, (double)numBits) / 2.0;
    outputArray  = inputArray * scale;
    outputArray  = MATH.Round(outputArray);
    outputArray /= scale;

    VP.Clip(1.0, outputArray, 1, outputArray, 1, outputArray.GetSize());
    VP.Clip(-1.0, outputArray, 1, outputArray, 1, outputArray.GetSize());
}

void ModDemodMath::Quantize(const FloatM1D &inputArray, const IntS &numBits, FloatM1D &outputArray)
{
    // Note, input array should be normaized to 1.
    double scale = pow(2.0, (double)numBits) / 2.0;
    outputArray  = inputArray * scale;
    outputArray  = MATH.Round(outputArray);
    outputArray /= scale;

    VP.Clip(1.0, outputArray, 1, outputArray, 1, outputArray.GetSize());
    VP.Clip(-1.0, outputArray, 1, outputArray, 1, outputArray.GetSize());
}
void ModDemodMath::NoiseImpairment(const FloatS &CNRdB, FloatM1D &iArray, FloatM1D &qArray)
{
    FloatM1D envelope;
    Envelope(iArray, qArray, envelope);
    FloatM sigPower = MATH.SumOfSquares(envelope);

    FloatM1D noisei(iArray.GetSize());
    FloatM1D noiseq(qArray.GetSize());
    GaussianNoise(0.0, 0.1, noisei);
    GaussianNoise(0.0, 0.1, noiseq);

    Envelope(noisei, noiseq, envelope);
    FloatM noisePower = MATH.SumOfSquares(envelope);

    FloatS cnrDb = -CNRdB;

    FloatM powerRatio       = MATH.Pow(FloatS(10.0), (cnrDb / 10.0));
    FloatM neededNoisePower = sigPower * powerRatio;
    FloatM powerScale       = noisePower / neededNoisePower;
    noisei /= MATH.Sqrt(powerScale);
    noiseq /= MATH.Sqrt(powerScale);

    VP.Add(noisei, 1, iArray, 1, iArray, 1, iArray.GetSize());
    VP.Add(noiseq, 1, qArray, 1, qArray, 1, qArray.GetSize());
}
void ModDemodMath::NoiseImpairment(const FloatS &CNRdB, FloatS1D &iArray, FloatS1D &qArray)
{
    FloatS1D envelope;
    Envelope(iArray, qArray, envelope);
    FloatS sigPower = MATH.SumOfSquares(envelope);

    FloatS1D noisei(iArray.GetSize());
    FloatS1D noiseq(qArray.GetSize());
    GaussianNoise(0.0, 0.1, noisei);
    GaussianNoise(0.0, 0.1, noiseq);

    Envelope(noisei, noiseq, envelope);
    FloatS noisePower = MATH.SumOfSquares(envelope);

    FloatS cnrDb      = -CNRdB;
    FloatS powerRatio = MATH.Pow(FloatS(10.0), (cnrDb / 10.0));

    FloatS neededNoisePower = sigPower * powerRatio;
    FloatS powerScale       = noisePower / neededNoisePower;
    noisei /= MATH.Sqrt(powerScale);
    noiseq /= MATH.Sqrt(powerScale);

    VP.Add(noisei, 1, iArray, 1, iArray, 1, iArray.GetSize());
    VP.Add(noiseq, 1, qArray, 1, qArray, 1, qArray.GetSize());
}
void ModDemodMath::GaussianNoise(const FloatM &mean, const FloatM &sigma, FloatM1D &noise_array)
{
    FloatS1D junk(noise_array.GetSize());
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        GaussianNoise(mean[*si], sigma[*si], junk);
        noise_array[*si] = junk;
    }
}
// Box-Muller method
void ModDemodMath::GaussianNoise(const FloatS &mean, const FloatS &sigma, FloatS1D &noise_array)
{
    UnsignedS nelm = noise_array.GetSize();
    unsigned  i;
    double    uniform1, uniform2, gauss, powr;

    // srand((unsigned)time(NULL));
    srand((unsigned)clock());

    double *start, *end;

    noise_array.GetPointers(start, end);
    for (i = 0; i < nelm; i++)
    {
        do
        {

            uniform1 = 2.0 * ((double)rand() / (double)RAND_MAX);
            uniform2 = 2.0 * ((double)rand() / (double)RAND_MAX);

            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1 * uniform1 + uniform2 * uniform2;
            // printf("%u  Uni = %f\n",i,  uniform1);
        } while (powr >= 1.0);
        powr     = MATH.Sqrt((-2.0 * MATH.Log(FloatS(powr))) / FloatS(powr));
        gauss    = uniform1 * powr;
        start[i] = gauss * sigma + mean;
    }
}

void ModDemodMath::ComplexSpectrumLogdBc(const FloatM1D &cplx_in, FloatM1D &spectrum_out)
{
    if (spectrum_out.GetSize() != cplx_in.GetSize() / 2)
        spectrum_out.Resize(cplx_in.GetSize() / 2);

    FloatM1D spectrum(cplx_in.GetSize() / 2);
    spectrum = MATH.ComplexPowerFFT(cplx_in);
    spectrum /= MATH.Max(spectrum);
    FftShift(spectrum, spectrum_out);
    spectrum_out = MATH.Log(spectrum_out + 1e-18) * 10.0;
}

void ModDemodMath::DigitalDownconversion(const FloatM1D &real_in, const FloatS &sample_rate, const FloatM &carrier_freq,
                                         const UnsignedS &deciRatio, FloatM1D &i_out, FloatM1D &q_out)
{
    UnsignedS insize = real_in.GetSize();
    if (i_out.GetSize() != insize / deciRatio)
        i_out.Resize(insize / deciRatio);
    if (q_out.GetSize() != insize / deciRatio)
        q_out.Resize(insize / deciRatio);

    FloatM1D ramp_ary(insize), sin_ary(insize), cos_ary(insize);
    FloatM   pi_loc   = MATH.Rad(FloatS(180.0));
    FloatM   TIMESTEP = 1.0 / sample_rate;
    FloatM   len      = (double)insize - 1.0;
    ramp_ary          = MATH.GenerateRamp(insize, 0.0, 2.0 * pi_loc * carrier_freq * TIMESTEP * len);

    //    VP.Cos(ramp_ary, 1, sin_ary, 1, insize);
    //    sin_ary *=-1.0;
    //    ramp_ary = ramp_ary  + pi_loc/2.0;
    //    VP.Cos(ramp_ary, 1, cos_ary,1, insize);

    VP.Cos(ramp_ary, 1, cos_ary, 1, insize);
    ramp_ary = ramp_ary + pi_loc / 2.0;
    VP.Cos(ramp_ary, 1, sin_ary, 1, insize);

    FloatM1D i_down = real_in * cos_ary;
    FloatM1D q_down = real_in * sin_ary;

    i_out = MATH.Decimate(i_down, deciRatio);
    q_out = MATH.Decimate(q_down, deciRatio);
}
void ModDemodMath::SpectrumShiftToBaseband(const FloatS1D &realIn, const FloatS &sampleRate, const FloatS &carrier_freq,
                                           FloatS1D &cplxOut)
{
    UnsignedS realN = realIn.GetSize();
    FloatS    FF    = sampleRate / realN;
    FloatS1D  realFd;
    realFd = MATH.FFT(realIn);
    FloatS1D cplxFd(realIn.GetSize() * 2);

    UnsignedS binN = MATH.Round(carrier_freq / FF);

    cplxFd.Slice(0, realN - 1) = realFd;

    cplxOut.Resize(cplxFd.GetSize());

    VP.PickElements(cplxFd, binN * 2, 1, realN * 2 - 1, cplxOut, 0, 1, realN * 2);

    cplxOut = MATH.InverseComplexFFT(cplxOut);
}
void ModDemodMath::DigitalDownconversion(const FloatS1D &real_in, const FloatS &sample_rate, const FloatS &carrier_freq,
                                         const UnsignedS &deciRatio, FloatS1D &i_out, FloatS1D &q_out)
{
    UnsignedS insize = real_in.GetSize();
    if (i_out.GetSize() != insize / deciRatio)
        i_out.Resize(insize / deciRatio);
    if (q_out.GetSize() != insize / deciRatio)
        q_out.Resize(insize / deciRatio);

    FloatS1D ramp_ary(insize), sin_ary(insize), cos_ary(insize);
    FloatS   pi_loc   = MATH.Rad(FloatS(180.0));
    FloatS   TIMESTEP = 1.0 / sample_rate;
    FloatS   len      = (double)insize - 1.0;
    ramp_ary          = MATH.GenerateRamp(insize, 0.0, 2.0 * pi_loc * carrier_freq * TIMESTEP * len);

    //    VP.Cos(ramp_ary, 1, sin_ary, 1, insize);
    //    sin_ary *=-1.0;
    //    ramp_ary = ramp_ary  + pi_loc/2.0;
    //    VP.Cos(ramp_ary, 1, cos_ary,1, insize);

    VP.Cos(ramp_ary, 1, cos_ary, 1, insize);
    ramp_ary = ramp_ary + pi_loc / 2.0;
    VP.Cos(ramp_ary, 1, sin_ary, 1, insize);

    FloatS1D i_down = real_in * cos_ary;
    FloatS1D q_down = real_in * sin_ary;

    i_out = MATH.Decimate(i_down, deciRatio);
    q_out = MATH.Decimate(q_down, deciRatio);
}

void ModDemodMath::Correlate(const FloatS1D &patternArray, const FloatM1D &searchArray, FloatM1D &correlArray)
{
    SiteIter siterator;
    correlArray.Resize(searchArray.GetSize());
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        FloatS1D cor;
        Correlate(patternArray, searchArray[*siterator], cor);

        correlArray[*siterator] = cor;
    }
}

void ModDemodMath::Correlate(const FloatS1D &patternArray, const FloatS1D &searchArray, FloatS1D &correlArray)
{
    UnsignedS patternSize     = patternArray.GetSize();
    UnsignedS searchSize      = searchArray.GetSize();
    FloatS1D  internalPattern = patternArray;
    internalPattern.Resize(searchSize); // Pad with zeros

    internalPattern         = MATH.FFT(internalPattern);
    FloatS1D internalSearch = MATH.FFT(searchArray);

    VP.Neg(internalPattern.Slice(1, searchSize - 1), 2, internalPattern.Slice(1, searchSize - 1), 2, searchSize / 2);

    FloatS1D c = MATH.ComplexMultiply(internalSearch, internalPattern);

    correlArray = MATH.InverseFFT(c);
    correlArray = MATH.Abs(correlArray);
}
void ModDemodMath::CorrelateCplx(const FloatS1D &patternArray, const FloatS1D &searchArray, FloatS1D &correlArray)
{
    UnsignedS patternSize     = patternArray.GetSize();
    UnsignedS searchSize      = searchArray.GetSize();
    FloatS1D  internalPattern = patternArray;
    internalPattern.Resize(searchSize); // Pad with zeros

    internalPattern         = MATH.ComplexFFT(internalPattern);
    FloatS1D internalSearch = MATH.ComplexFFT(searchArray);

    VP.Neg(internalPattern.Slice(1, searchSize - 1), 2, internalPattern.Slice(1, searchSize - 1), 2, searchSize / 2);

    FloatS1D c = MATH.ComplexMultiply(internalSearch, internalPattern);

    c = MATH.InverseComplexFFT(c);
    Envelope(c, correlArray);
    // correlArray = MATH.Abs(correlArray);
}
void ModDemodMath::FrequencyCorrect(FloatM1D &cplxArray, const FloatM &sampleRate, const FloatM &frequencyError)
{
    UnsignedS sizeC = cplxArray.GetSize();
    UnsignedS size  = sizeC / 2;
    FloatM1D  ramp(size);
    FloatM1D  cplxCorrect(sizeC);
    FloatM    offset = 0.0;
    FloatM    gain   = (-2.0 * M_PI * frequencyError) / sampleRate;
    VP.GenerateRamp(offset, gain, ramp, 1, size);

    CosSin(ramp, cplxCorrect);

    cplxArray = MATH.ComplexMultiply(cplxArray, cplxCorrect);
}
void ModDemodMath::FrequencyCorrect(FloatS1D &cplxArray, const FloatS &sampleRate, const FloatS &frequencyError)
{
    UnsignedS sizeC = cplxArray.GetSize();
    UnsignedS size  = sizeC / 2;
    FloatS1D  ramp(size);
    FloatS1D  cplxCorrect(sizeC);
    FloatS    offset = 0.0;
    FloatS    gain   = (-2.0 * M_PI * frequencyError) / sampleRate;
    VP.GenerateRamp(offset, gain, ramp, 1, size);

    CosSin(ramp, cplxCorrect);

    cplxArray = MATH.ComplexMultiply(cplxArray, cplxCorrect);
}
void ModDemodMath::ModulateOntoCarrier(const FloatM1D &iArray, const FloatM1D &qArray, const FloatM &sample_rate,
                                       const FloatM &carrier_freq, FloatM1D &realOut)
{
    UnsignedS insize = iArray.GetSize();
    if (realOut.GetSize() != insize)
        realOut.Resize(insize);

    FloatM1D ramp_ary(insize), sin_ary(insize), cos_ary(insize);
    FloatM   pi_loc   = MATH.Rad(FloatS(180.0));
    FloatM   TIMESTEP = 1.0 / sample_rate;
    FloatM   len      = (double)insize - 1.0;
    ramp_ary          = MATH.GenerateRamp(insize, 0.0, 2.0 * pi_loc * carrier_freq * TIMESTEP * len);

    //    VP.Cos(ramp_ary, 1, sin_ary, 1, insize);
    //    sin_ary *=-1.0;
    //    ramp_ary = ramp_ary  + pi_loc/2.0;
    //    VP.Cos(ramp_ary, 1, cos_ary,1, insize);
    //
    VP.Cos(ramp_ary, 1, cos_ary, 1, insize);
    ramp_ary = ramp_ary + pi_loc / 2.0;
    VP.Cos(ramp_ary, 1, sin_ary, 1, insize);

    realOut = iArray * cos_ary;
    realOut += qArray * sin_ary;
}

void ModDemodMath::ModulateOntoCarrier(const FloatS1D &iArray, const FloatS1D &qArray, const FloatS &sample_rate,
                                       const FloatS &carrier_freq, FloatS1D &realOut)
{
    UnsignedS insize = iArray.GetSize();
    if (realOut.GetSize() != insize)
        realOut.Resize(insize);

    FloatS1D ramp_ary(insize), sin_ary(insize), cos_ary(insize);
    FloatS   pi_loc   = MATH.Rad(FloatS(180.0));
    FloatS   TIMESTEP = 1.0 / sample_rate;
    FloatS   len      = (double)insize - 1.0;
    ramp_ary          = MATH.GenerateRamp(insize, 0.0, 2.0 * pi_loc * carrier_freq * TIMESTEP * len);

    VP.Cos(ramp_ary, 1, cos_ary, 1, insize);
    ramp_ary = ramp_ary + pi_loc / 2.0;
    VP.Cos(ramp_ary, 1, sin_ary, 1, insize);

    //
    //
    //
    //  VSAPlotter::PLOT.BasicLine("Modul", "ateontor", "ramp", ramp_ary);
    //   VSAPlotter::PLOT.BasicLine("Modul", "ateonto", "cos", cos_ary);
    //   VSAPlotter::PLOT.BasicLine("Modul", "ateonto", "sin", sin_ary);

    realOut = iArray * cos_ary;
    realOut += qArray * sin_ary;
}
IntS ModDemodMath::OccupiedBandwidthReal(const FloatM1D &real_in, const FloatS &sample_rate,
                                         const FloatS &total_power_bw, const FloatS &pct_bw, FloatM1D &results)
{
    IntS statuz = MD_STS_OK;
    if (results.GetSize() != 3)
        results.Resize(3, SV_CONTENT_LOSE);

    SiteIter siterator;
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        FloatS1D rezultz(3);
        statuz += OccupiedBandwidthReal(real_in[*siterator], sample_rate, total_power_bw, pct_bw, rezultz);
        results[*siterator] = rezultz;
    }

    return statuz;
}

IntS ModDemodMath::OccupiedBandwidthReal(const FloatS1D &real_in, const FloatS &sample_rate,
                                         const FloatS &total_power_bw, const FloatS &pct_bw, FloatS1D &results)
{
    if (results.GetSize() != 3)
        results.Resize(3);

    UnsignedS N = real_in.GetSize();

    if ((N % 2) != 0)
    {
        fprintf(stderr, "OBW:: Error - Array should not be odd in length!\n");
        return (OBW_ODD);
    }
    FloatS fres       = sample_rate / FloatS((double)N);
    FloatS total_span = sample_rate / 2;
    FloatS power_bw   = MATH.Abs(total_power_bw);
    if (MATH.Abs(total_power_bw) > total_span)
    {
        if (MATH.Abs(total_power_bw - total_span) >= fres)
        {
            fprintf(stderr, "OBW:: WARNING - Requested Total Power BW is greater "
                            "than the BW of the capture!!");
            fprintf(stderr, "                       Using entire capture BW for "
                            "total power calculation");
        }
        power_bw = MATH.Abs(total_span);
    }

    FloatS    half_power_bw  = power_bw / 2.0;
    UnsignedS half_power_bin = UnsignedS((unsigned)(half_power_bw / fres + 0.5));

    FloatS1D power_fd(N / 2 + 1);
    power_fd = MATH.PowerFFT(real_in);

    UnsignedS centerBin = (unsigned)((sample_rate / 4.0) / fres + 0.5);

    FloatS total_power = MATH.Sum(power_fd.Slice(centerBin - half_power_bin, centerBin));
    total_power += MATH.Sum(power_fd.Slice(centerBin + 1, centerBin + half_power_bin));

    FloatS    pct_pwr = (((100.0 - pct_bw) / 2.0) / 100.0) * total_power;
    UnsignedS i;
    UnsignedS lower_bin, upper_bin;

    upper_bin        = N;
    lower_bin        = 0;
    FloatS sum_power = 0.0;

    double  forwardSum = 0.0;
    double  reverseSum = 0.0;
    int     j, k;
    FloatSL forwardPower, reversePower;

    for (int i = 0, j = N / 2, k = 0; i < N / 2 + 1; ++i, --j, ++k)
    {

        forwardSum += power_fd[k];
        reverseSum += power_fd[j];
        if (forwardSum >= pct_pwr && upper_bin == N)
            upper_bin = k;

        if (reverseSum >= pct_pwr && lower_bin == 0)
            lower_bin = j;

        // forwardPower.PushBack(forwardSum);
        //   reversePower.PushBack(reverseSum);
    }

    FloatS lower_freq, upper_freq, obw, centroid_freq;

    if (upper_bin < lower_bin)
    {
        int bn    = upper_bin;
        upper_bin = lower_bin;
        lower_bin = bn;
    }

    lower_freq = lower_bin * fres;
    upper_freq = upper_bin * fres;
    obw        = upper_freq - lower_freq;

    centroid_freq = ((upper_freq - lower_freq) / 2.0) + lower_freq;
    results[0]    = obw;
    results[1]    = centroid_freq;
    results[2]    = total_power;

    return (MD_STS_OK);
}
IntS ModDemodMath::OccupiedBandwidthComplex(const FloatM1D &cplx_in, const FloatS &sample_rate,
                                            const FloatS &total_power_bw, const FloatS &pct_bw, FloatM1D &results)
{

    IntS statuz = MD_STS_OK;
    if (results.GetSize() != 3)
        results.Resize(3, SV_CONTENT_LOSE);

    SiteIter siterator;
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        FloatS1D rezultz(3);
        statuz += OccupiedBandwidthComplex(cplx_in[*siterator], sample_rate, total_power_bw, pct_bw, rezultz);
        results[*siterator] = rezultz;
    }

    return statuz;
}

IntS ModDemodMath::OccupiedBandwidthComplex(const FloatS1D &cplx_in, const FloatS &sample_rate,
                                            const FloatS &total_power_bw, const FloatS &pct_bw, FloatS1D &results)
{
    if (results.GetSize() != 3)
        results.Resize(3);

    UnsignedS N_CPLX = cplx_in.GetSize();
    UnsignedS N      = N_CPLX / 2;
    if ((N_CPLX % 2) != 0)
    {
        fprintf(stderr, "OBW Complex:: Error - Array is not complex\n");
        return (OBW_NOT_COMPLEX);
    }
    FloatS fres       = sample_rate / FloatS((double)N);
    FloatS total_span = fres * N;
    FloatS power_bw   = MATH.Abs(total_power_bw);
    if (MATH.Abs(total_power_bw) > MATH.Abs(total_span))
    {
        if (MATH.Abs(total_power_bw - total_span) >= fres)
        {
            fprintf(stderr, "OBW Complex:: WARNING - Requested Total Power BW is "
                            "greater than the BW of the capture!!\n");
            fprintf(stderr, "                 Total Span = %f    Power Bandwidth = %f\n", total_span.GetScalarValue(),
                    total_power_bw.GetScalarValue());
            fprintf(stderr, "                       Using entire capture BW for "
                            "total power calculation");
        }
        power_bw = MATH.Abs(total_span);
    }
    FloatS    half_power_bw  = power_bw / 2.0;
    UnsignedS half_power_bin = UnsignedS((unsigned)(half_power_bw / fres + 0.5));

    FloatS1D power_fd(N);
    FloatS1D power_fdraw(N);
    power_fdraw = MATH.ComplexPowerFFT(cplx_in);
    FftShift(power_fdraw, power_fd);

    N = power_fd.GetSize();
    // Compute the total power
    FloatS total_power = MATH.Sum(power_fdraw.Slice(0, half_power_bin - 1));
    total_power += MATH.Sum(power_fdraw.Slice(N - half_power_bin, N - 1));

    //   total_power = MATH.Sum(power_fd);
    //  printf("TotalPower = %e\n", total_power.GetScalarValue());
    //  printf("HalfPower Bin = ");half_power_bin.Print();
    //   printf("N = ");N.Print();
    // total_power = MATH.Sum(power_fd);
    // Compute the percent power
    FloatS pct_pwr = (((100.0 - pct_bw) / 2.0) / 100.0) * total_power;
    // FloatS pct_pwr = (((100.0 - pct_bw))/100.0) * total_power;
    //  FloatS pct_pwr = (((  pct_bw))/100.0) * total_power;
    UnsignedS i;
    UnsignedS lower_bin, upper_bin;

    upper_bin        = N;
    lower_bin        = 0;
    FloatS sum_power = 0.0;

    double  forwardSum = 0.0;
    double  reverseSum = 0.0;
    int     j, k;
    FloatSL forwardPower, reversePower;

    for (int i = 0, j = N - 1, k = 0; i < N; ++i, --j, ++k)
    {

        forwardSum += power_fd[k];
        reverseSum += power_fd[j];
        if (forwardSum >= pct_pwr && upper_bin == N)
            upper_bin = k;

        if (reverseSum >= pct_pwr && lower_bin == 0)
            lower_bin = j;

        //  forwardPower.PushBack(forwardSum);
        //  reversePower.PushBack(reverseSum);
    }

    //   VSAPlotter::PLOT.BasicLine("OBW2", "power", "fw", forwardPower);
    //   VSAPlotter::PLOT.BasicLine("OBW2", "power", "rv", reversePower);

    //   printf("Upper Bin = %u\n", upper_bin.GetScalarValue());
    //   printf("Lower Bin = %u\n", lower_bin.GetScalarValue());

#if 0
    for(i=half_power_bin-1; i>0; --i)
    {
        sum_power += power_fd[i];
        if(sum_power >= pct_pwr)
        {
        
        printf("Lower Bin!\n");
            lower_bin = i;
            break;
        }
    }
    sum_power = 0.0;
    for(i=N-half_power_bin; i<N; ++i)
    {
        sum_power += power_fd[i];
        if(sum_power >= pct_pwr)
        {
          printf("Upper Bin!\n");
            upper_bin = i;
            break;
        }
    }
#endif

    FloatS lower_freq, upper_freq, obw, centroid_freq;

    if (upper_bin < lower_bin)
    {
        int bn    = upper_bin;
        upper_bin = lower_bin;
        lower_bin = bn;
    }

    lower_freq = lower_bin * fres;
    upper_freq = upper_bin * fres;
    obw        = upper_freq - lower_freq;
    lower_freq -= (N / 2 * fres);
    upper_freq -= (N / 2 * fres);

    //   lower_freq.Print();
    //   upper_freq.Print();

    centroid_freq = ((upper_freq - lower_freq) / 2.0) + lower_freq;
    results[0]    = obw;
    results[1]    = centroid_freq;
    results[2]    = total_power;

    // printf("Fres =");fres.Print();

    return (MD_STS_OK);
}

void ModDemodMath::HilbertTransform(const FloatM1D &real_in, FloatM1D &cplx_out)
{
    cplx_out.Clear();
    UnsignedS in_size  = real_in.GetSize();
    UnsignedS out_size = cplx_out.GetSize();

    if (out_size != UnsignedS(2) * in_size)
        cplx_out.Resize(in_size * 2);

    FloatM1D fd_real(in_size);
    fd_real                        = MATH.FFT(real_in);
    fd_real.Slice(0, 1)            = 0.0;
    cplx_out.Slice(0, in_size - 1) = fd_real;
    cplx_out                       = MATH.InverseComplexFFT(cplx_out); // in place could be slow..test
                                                                       // it
}
void ModDemodMath::HilbertTransform(const FloatS1D &real_in, FloatS1D &cplx_out)
{

    cplx_out.Clear();
    UnsignedS in_size  = real_in.GetSize();
    UnsignedS out_size = cplx_out.GetSize();

    if (out_size != UnsignedS(2) * in_size)
        cplx_out.Resize(in_size * 2);

    FloatS1D fd_real(in_size);
    fd_real                        = MATH.FFT(real_in);
    fd_real.Slice(0, 1)            = 0.0;
    cplx_out.Slice(0, in_size - 1) = fd_real;
    cplx_out                       = MATH.InverseComplexFFT(cplx_out); // in place could be slow..test
                                                                       // it
}

IntS ModDemodMath::BinNumberReal(const FloatS &signal_freq, const FloatS &sample_rate, const UnsignedS &num_samples)
{
    double Nyquist = sample_rate / 2.0;
    double Fourier = sample_rate / FloatS((double)num_samples);
    double aliasfreq;
    int    NyquistBand = ((int)(fabs(signal_freq) / Nyquist));
    if ((NyquistBand % 2) == 0)
        aliasfreq = fabs(signal_freq.GetScalarValue()) - (((double)NyquistBand) * Nyquist);
    else
        aliasfreq = (((double)NyquistBand + 1) * Nyquist) - fabs(signal_freq.GetScalarValue());

    return (MATH.Round(FloatS(aliasfreq / Fourier)));
}
void ModDemodMath::CosSin(const FloatS1D &in_ary, FloatS1D &cplx_out)
{
    UnsignedS in_size = in_ary.GetSize();
    if (cplx_out.GetSize() != in_size)
        cplx_out.Resize(in_size * 2);

    VP.Cos(in_ary, 1, cplx_out, 2, in_size);
    VP.Sin(in_ary, 1, cplx_out.Slice(1, in_size * 2 - 1), 2, in_size);
}
void ModDemodMath::CosSin(const FloatM1D &in_ary, FloatM1D &cplx_out)
{
    UnsignedS in_size = in_ary.GetSize();
    if (cplx_out.GetSize() != in_size)
        cplx_out.Resize(in_size * 2);

    VP.Cos(in_ary, 1, cplx_out, 2, in_size);
    VP.Sin(in_ary, 1, cplx_out.Slice(1, in_size * 2 - 1), 2, in_size);
}
IntS ModDemodMath::GenerateFM(const FloatS &tone_freq, const FloatS &sample_rate, const FloatS &deviation_hz,
                              FloatS1D &cplx_out)
{
    UnsignedS n_cplx = cplx_out.GetSize();
    UnsignedS n_real = n_cplx / 2;
    FloatS1D  bb(n_real, 0.0);
    FloatS1D  bb_out(n_real, 0.0);
    UnsignedS tone_bin;
    if (tone_freq > sample_rate / 2)
    {
        fprintf(stderr, "GenerateFM:: ERROR - Tone freq exceeds nyquist\n");
        return (MD_GENERIC_ERROR);
    }
    tone_bin     = UnsignedS((unsigned)(tone_freq / (sample_rate / n_real) + 0.5)) * 2;
    bb[tone_bin] = -1.0;
    bb           = MATH.InverseFFT(bb);
    MD_MATH.Integrate(bb, bb_out);
    bb = bb_out / sample_rate * 2.0 * MATH.Rad(FloatS(180.0)) * deviation_hz;

    CosSin(bb, cplx_out);

    return (MD_STS_OK);
}

// BasicRfWaveform ModDemodMath::GenerateFMChirp(const FloatS&
// chirpDurationSeconds,  const FloatS &chirpBandwidthHz, const FloatS
// &sampleRate)
BasicRfWaveform ModDemodMath::GenerateFMChirp(const FloatS &chirpDurationSeconds, const FloatS &fStartHz,
                                              const FloatS &fStopHz, const FloatS &sampleRate)
{
    FloatS bbNyq = sampleRate / 2.0;
    FloatS start, stop;
    start = fStartHz;
    stop  = fStopHz;
    if (fStartHz > fStopHz)
    {

        start = fStopHz;
        stop  = fStartHz;
    }
    UnsignedS numSamp = FindFftSize((unsigned)MATH.Round(chirpDurationSeconds * sampleRate), true);
    FloatS    FF      = sampleRate / numSamp;

    start = MATH.Round(start / FF) * FF;
    stop  = MATH.Round(stop / FF) * FF;

    if (MATH.Abs(start) > bbNyq)
    {
        fprintf(stderr, "ModDemodMath::GenerateFMChirp->Error: Start frequency "
                        "exceeds nyquist. Setting fStartHz to max\n");
        if (start < 0.0)
            start = -bbNyq;
        else
            start = bbNyq;

        start += (2 * FF); // keep it 2 bins away from nyquist
    }

    if (MATH.Abs(stop) > bbNyq)
    {
        fprintf(stderr, "ModDemodMath::GenerateFMChirp->Error: Stop frequency "
                        "exceeds nyquist. Setting fStopHz to max\n");
        if (stop < 0.0)
            stop = -bbNyq;
        else
            stop = bbNyq;
        stop -= (2 * FF); // keep it 2 bins away from nyquist
    }

    FloatS chirpBandwidthHz = stop - start;
    FloatS freqShift        = start + chirpBandwidthHz / 2.0;

    freqShift = MATH.Round(freqShift / FF) * FF;
    // printf("Debug = ");
    // start.Print();
    // stop.Print();
    // freqShift.Print();
    // FF.Print();

    FloatS   step = 2.0 / (numSamp / 2.0);
    FloatS1D fmramp(numSamp);

    fmramp[0] = -1.0;
    for (int i = 1; i <= numSamp / 2; i++)
    {

        fmramp[i] = fmramp[i - 1] + step;
    }

    for (int i = 1; i < numSamp / 2; i++)
    {

        fmramp[numSamp / 2 + i] = fmramp[numSamp / 2 + i - 1] - step;
    }

    // FloatS1D fmramp = MATH.GenerateRamp(numSamp, FloatS(-1.0), FloatS(1.0));
    //   FloatS1D fmramp = MATH.GenerateTriangle(numSamp, -1.0+step, 1.0,
    //   numSamp/2-1);
    // FloatS1D fmramp = MATH.SineBin(numSamp, FloatS(1.0), UnsignedS(1));

    // VSAPlotter::PLOT.BasicLine("Rampy", "chir", "p", fmramp);
    FloatS1D integ;
    MD_MATH.Integrate(fmramp, integ);
    FloatS deviation = (chirpBandwidthHz) / 2.0;
    integ            = integ / sampleRate * 2.0 * MATH.Rad(FloatS(180.0)) * deviation;

    FloatS1D cplxOut;
    CosSin(integ, cplxOut);

    FrequencyCorrect(cplxOut, sampleRate, -freqShift);

    BasicRfWaveform wave;
    FloatS1D        iwave, qwave;
    DeInterleaveComplex(cplxOut, iwave, qwave);
    wave.SetBaseBandArrays(iwave, qwave, sampleRate, deviation * 2, 0.0);
    return (wave);
}

IntS ModDemodMath::GenerateAM(const UnsignedS &tone_bin, const FloatS &percent_modulation, FloatS1D &cplx_out)
{
    UnsignedS n_cplx = cplx_out.GetSize();
    UnsignedS n_real = n_cplx / 2;
    FloatS1D  bb(n_real, 0.0);
    if (tone_bin > UnsignedS((unsigned)(n_real / 2 - 1)))
    {
        fprintf(stderr, "GenerateAM:: ERROR - Tone bin exceeds nyquist\n");
        return (MD_GENERIC_ERROR);
    }

    FloatS loc_percent_modulation = percent_modulation / 100.0;
    FloatS carrier_lvl            = 1.0 / (loc_percent_modulation + 1.0);
    FloatS modulation_lvl         = loc_percent_modulation / (loc_percent_modulation + 1.0);

    bb[0]            = carrier_lvl;
    bb[tone_bin * 2] = modulation_lvl;
    bb               = MATH.InverseFFT(bb);
    // cplx_out.Clear();
    VP.Pick(bb, 0, 1, cplx_out, 0, 2, n_real);
    VP.Set(0.0, cplx_out.Slice(1, n_cplx - 1), 2, n_real);

    return (MD_STS_OK);
}
FloatM ModDemodMath::SumArraySlice(const FloatM1D &signal_array, const UnsignedS &start_idx, const UnsignedS &stop_idx)
{
    UnsignedS arysz = signal_array.GetSize();
    FloatM    sumval;
    UnsignedS starti = start_idx, stopi = stop_idx;

    if ((arysz - UnsignedS(1)) > stopi)
    {
        stopi = arysz - 1;
        fprintf(stderr,
                "WARNING: SumArraySlice --> Attempt to index beyond array! "
                "stop_idx = %u Array size = %u\n",
                stop_idx.GetScalarValue(), arysz.GetScalarValue());
        fprintf(stderr, "    Setting stop_idx to %u\n", stopi.GetScalarValue());
    }
    sumval = MATH.Sum(signal_array.Slice(start_idx, stop_idx));

    return (sumval);
}
FloatS ModDemodMath::SumArraySlice(const FloatS1D &signal_array, const UnsignedS &start_idx, const UnsignedS &stop_idx)
{
    UnsignedS arysz = signal_array.GetSize();
    FloatS    sumval;
    UnsignedS starti = start_idx, stopi = stop_idx;

    if ((arysz - UnsignedS(1)) > stopi)
    {
        stopi = arysz - 1;
        fprintf(stderr,
                "WARNING: SumArraySlice --> Attempt to index beyond array! "
                "stop_idx = %u Array size = %u\n",
                stop_idx.GetScalarValue(), arysz.GetScalarValue());
        fprintf(stderr, "    Setting stop_idx to %u\n", stopi.GetScalarValue());
    }
    sumval = MATH.Sum(signal_array.Slice(start_idx, stop_idx));

    return (sumval);
}
FloatS ModDemodMath::DotProduct(FloatS1D &In1, FloatS1D &In2)
{
    IntS inSize1 = In1.GetSize();
    IntS inSize2 = In2.GetSize();

    if (inSize1 != inSize2)
    {
        fprintf(stderr, "ModDemodMath::DotProduct->ERROR: Input arrays must have "
                        "equal dimension\n");
        return (0.0);
    }
    return (VP.Dot(In1, 1, In2, 1, inSize1));
}
FloatM ModDemodMath::DotProduct(FloatM1D &In1, FloatM1D &In2)
{
    IntS inSize1 = In1.GetSize();
    IntS inSize2 = In2.GetSize();

    if (inSize1 != inSize2)
    {
        fprintf(stderr, "ModDemodMath::DotProduct->ERROR: Input arrays must have "
                        "equal dimension\n");
        return (0.0);
    }
    return (VP.Dot(In1, 1, In2, 1, inSize1));
}
void ModDemodMath::Conjugate(FloatS1D &cplxIO)
{
    double *pt1, *jnk;
    if (cplxIO.GetSize())
    {
        cplxIO.GetPointers(pt1, jnk);
        for (double *pt = (pt1 + 1); pt <= jnk; pt += 2)
            *pt *= -1.0;
    }
}
FloatS1D ModDemodMath::DotProductCplx(FloatS1D &cplxIn1, FloatS1D &cplxIn2)
{
    FloatS1D dotProd(2, 0.0);
    IntS     inSize1 = cplxIn1.GetSize();
    IntS     inSize2 = cplxIn2.GetSize();

    if (inSize1 != inSize2)
    {
        fprintf(stderr, "ModDemodMath::DotProductCplx->ERROR: Input arrays must "
                        "have equal dimension\n");
        return (dotProd);
    }
    if ((inSize1 % 2))
    {
        fprintf(stderr, "ModDemodMath::DotProductCplx->ERROR: Input arrays must "
                        "have even dimension\n");
        return (dotProd);
    }

    FloatS1D cmul = MATH.ComplexMultiply(cplxIn1, cplxIn2);
    FloatS1D cosTerm, sinTerm;
    DeInterleaveComplex(cmul, cosTerm, sinTerm);
    dotProd[0] = MATH.Sum(cosTerm);
    dotProd[1] = MATH.Sum(sinTerm);
    return (dotProd);
}

void ModDemodMath::ScaleXSinX(FloatS1D &I_array, FloatS1D &Q_array)
{
    FloatS RFMATH_PI = MATH.Rad(FloatS(180.0));
    int    harm;
    FloatS x;
    int    in_size;

    in_size = I_array.GetSize();
    I_array = MATH.FFT(I_array);
    Q_array = MATH.FFT(Q_array);

    for (harm = 1; harm < in_size / 2 - 1; harm++)
    {
        x                     = RFMATH_PI * harm / in_size;
        I_array[2 * harm]     = x / MATH.Sin(x) * I_array[2 * harm];
        I_array[2 * harm + 1] = x / MATH.Sin(x) * I_array[2 * harm + 1];
        Q_array[2 * harm]     = x / MATH.Sin(x) * Q_array[2 * harm];
        Q_array[2 * harm + 1] = x / MATH.Sin(x) * Q_array[2 * harm + 1];
    }
    I_array = MATH.InverseFFT(I_array);
    Q_array = MATH.InverseFFT(Q_array);
}

//////////////////////////////////////////////////
// Private stuff goes down here
/////////////////////////////////////////////////
float ModDemodMath::byteswapper_float(float data)
{
    union {
        float         f_data;
        unsigned char MyByte[sizeof(float)];
    } indata, outdata;

    indata.f_data     = data;
    outdata.MyByte[3] = indata.MyByte[0];
    outdata.MyByte[2] = indata.MyByte[1];
    outdata.MyByte[1] = indata.MyByte[2];
    outdata.MyByte[0] = indata.MyByte[3];
    return (outdata.f_data);
}
double ModDemodMath::byteswapper_double(double data)
{
    union {
        double        f_data;
        unsigned char MyByte[sizeof(double)];
    } indata, outdata;

    indata.f_data     = data;
    outdata.MyByte[7] = indata.MyByte[0];
    outdata.MyByte[6] = indata.MyByte[1];
    outdata.MyByte[5] = indata.MyByte[2];
    outdata.MyByte[4] = indata.MyByte[3];
    outdata.MyByte[3] = indata.MyByte[4];
    outdata.MyByte[2] = indata.MyByte[5];
    outdata.MyByte[1] = indata.MyByte[6];
    outdata.MyByte[0] = indata.MyByte[7];
    return (outdata.f_data);
}

unsigned long ModDemodMath::byteswapper_ulong(unsigned long data)
{
    union {
        unsigned long f_data;
        unsigned char MyByte[sizeof(unsigned long)];
    } indata, outdata;

    indata.f_data     = data;
    outdata.MyByte[3] = indata.MyByte[0];
    outdata.MyByte[2] = indata.MyByte[1];
    outdata.MyByte[1] = indata.MyByte[2];
    outdata.MyByte[0] = indata.MyByte[3];
    return (outdata.f_data);
}

unsigned short ModDemodMath::byteswapper_ushort(unsigned short data)
{
    union {
        unsigned short f_data;
        unsigned char  MyByte[sizeof(unsigned short)];
    } indata, outdata;

    indata.f_data     = data;
    outdata.MyByte[1] = indata.MyByte[0];
    outdata.MyByte[0] = indata.MyByte[1];

    return (outdata.f_data);
}
int ModDemodMath::string_to_int(const char *string_val) { return ((int)string_to_long_int(string_val)); }
int ModDemodMath::string_to_int(const std::string &string_val) { return ((int)string_to_long_int(string_val.c_str())); }
unsigned ModDemodMath::string_to_unsigned(const char *string_val)
{
    return ((unsigned)string_to_unsigned_long(string_val));
}
unsigned long ModDemodMath::string_to_unsigned_long(const char *string_val)
{

    unsigned    text_length;
    const char *entry_string;
    char *      entry_string_loc = NULL; // going to create a copy so I can modify it

    char *        end_of_number  = NULL;
    unsigned long unsigned_value = 0;

    text_length = strlen(string_val);
    // JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
    entry_string_loc = (char *)malloc(text_length + 1); // 1 more for term
    if (entry_string_loc == NULL)
    {
        printf("Error allocating freq_string_loc\n");
        return (0);
    }
    memcpy(entry_string_loc, string_val, text_length * sizeof(char));
    entry_string_loc[text_length] = '\0';

    unsigned_value = strtoul(entry_string_loc, &end_of_number, 10); // base 10 entries only
    // JAMES_PRINT_STUFF printf("Entry is %li\n", int_value);

    free(entry_string_loc);
    return (unsigned_value);
}

long int ModDemodMath::string_to_long_int(const char *string_val)
{

    unsigned    text_length;
    const char *entry_string;
    char *      entry_string_loc = NULL; // going to create a copy so I can modify it

    char *   end_of_number = NULL;
    long int int_value     = 0;

    text_length = strlen(string_val);
    // JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
    entry_string_loc = (char *)malloc(text_length + 1); // 1 more for term
    if (entry_string_loc == NULL)
    {
        printf("Error allocating freq_string_loc\n");
        return (0);
    }
    memcpy(entry_string_loc, string_val, text_length * sizeof(char));
    entry_string_loc[text_length] = '\0';

    int_value = strtol(entry_string_loc, &end_of_number, 10); // base 10 entries only
    // JAMES_PRINT_STUFF printf("Entry is %li\n", int_value);

    free(entry_string_loc);
    return (int_value);
}

double ModDemodMath::string_to_double(const char *string_val)
{
    unsigned text_length;

    char * string_loc    = NULL; // going to create a copy so I can modify it
    char * split_token   = NULL;
    char * end_of_number = NULL;
    double value         = 0.0;
    double unit_scale    = 1.0;
    char   unitz;

    text_length = strlen(string_val);
    // JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
    string_loc = (char *)malloc(text_length + 1); // 1 more for term
    if (string_loc == NULL)
    {
        printf("Error allocating freq_string_loc\n");
        return (0.0);
    }

    memcpy(string_loc, string_val, text_length * sizeof(char));
    string_loc[text_length] = '\0';

    split_token = strtok(string_loc,
                         "TGMKHmunpfh"); // Take everything before the unit and convert to dbl
    if (split_token != NULL)
    {
        //	JAMES_PRINT_STUFF printf("%s\n",split_token);
        value = strtod(split_token, &end_of_number);
    }
    else
    {
        // printf("BLANK ENTRY\n");
        value = 0.0;
    }
    // JAMES_PRINT_STUFF printf("Value is %f\n",value);

    // Now figure out the unit modifier
    memcpy(string_loc, string_val, text_length * sizeof(char));
    string_loc[text_length] = '\0';
    split_token             = strpbrk(string_loc, "TGMKHmunpfh");
    if (split_token != NULL) // then we have found one of these units
    {
        //	JAMES_PRINT_STUFF printf("Unit Found = %c \n", *split_token);
        unitz = *split_token;

        switch (unitz)
        {

        case 'T':
            unit_scale = 1000000000000.0;
            break;
        case 'G':
            unit_scale = 1000000000.0;
            break;
        case 'M':
            unit_scale = 1000000.0;
            break;
        case 'K':
            unit_scale = 1000.0;
            break;
        case 'H':
            unit_scale = 1.0;
            break;
        case 'm':
            unit_scale = 0.001;
            break;
        case 'u':
            unit_scale = 0.000001;
            break;
        case 'n':
            unit_scale = 0.000000001;
            ;
            break;
        case 'p':
            unit_scale = 0.000000000001;
            break;
        case 'f':
            unit_scale = 0.0000000000000001;
            break;
        case 'h':
            unit_scale = 1.0;
            break;

        default:
            // JAMES_PRINT_STUFF printf("DEEFault\n");
            unit_scale = 1.0;
            break;
        }
    }
    else
    {
        // printf("No Unit found, using Hz\n");
        unit_scale = 1.0;
    }

    value *= unit_scale;
    //	JAMES_PRINT_STUFF printf("Value = %f\n", value);
    free(string_loc);

    return (value);
}
std::string ModDemodMath::double_to_string(const double &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return (thestr.str());
}
std::string ModDemodMath::unsigned_to_string(const unsigned &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return (thestr.str());
}
std::string ModDemodMath::int_to_string(const int &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return (thestr.str());
}
std::string ModDemodMath::float_to_string(const float &value)
{
    std::stringstream thestr(std::stringstream::in | std::stringstream::out);
    thestr << value;
    return (thestr.str());
}

void ModDemodMath::BestFitSine(const FloatS1D &time_array, const FloatS &sample_rate, FloatS1D &fit_array)
{
    UnsignedS arraySize = time_array.GetSize();
    FloatS1D  ToneFreqAmp(arraySize);
    MeasureFrequency(time_array, sample_rate, ToneFreqAmp);
    FloatS1D toneArray(arraySize);
    toneArray = MATH.SineFrequency(sample_rate, arraySize, ToneFreqAmp[1] * MATH.Sqrt(FloatS(2.0)), ToneFreqAmp[0]);
    FloatS1D cplxData(arraySize * 2);
    FloatS1D phaseArray(arraySize);
    FloatS1D phaseArrayTone(arraySize);

    HilbertTransform(time_array, cplxData);

    PhaseProfile(cplxData, PHASE_RAD, phaseArray);

    HilbertTransform(toneArray, cplxData);
    PhaseProfile(cplxData, PHASE_RAD, phaseArrayTone);

    FloatS phaseshift = MATH.Average(phaseArray.Slice(arraySize / 16, arraySize - arraySize / 16) -
                                     phaseArrayTone.Slice(arraySize / 16, arraySize - arraySize / 16));
    fit_array = MATH.SineFrequency(sample_rate, arraySize, ToneFreqAmp[1] * MATH.Sqrt(FloatS(2.0)), ToneFreqAmp[0],
                                   phaseshift); //, phaseshift-MATH.Rad(FloatS(0.0)));

    FloatS slope, intercept;
    LeastSquaresFit(time_array, fit_array, slope, intercept);

    fit_array *= slope;
    fit_array += intercept;
}
BoolS ModDemodMath::SineGlitch(const FloatS1D &time_array, const FloatS &sample_rate, const FloatS &threshold,
                               UnsignedS &glitch_sample)
{
    FloatS1D fit(time_array.GetSize());
    FloatS1D diff(time_array.GetSize());
    BestFitSine(time_array, sample_rate, fit);
    diff = MATH.Abs(time_array - fit);
    FloatS1D xtremez(4);
    FloatS   max_amp = MATH.Max(MATH.Abs(time_array));

    xtremez       = MATH.Xtrm(diff);
    glitch_sample = 0;

    if (xtremez[0] > max_amp * threshold)
    {
        glitch_sample = UnsignedS((unsigned)xtremez[1]);
        return (true);
    }
    return (false);
}

void ModDemodMath::MeasureFrequencyComplex(const FloatS1D &cplxTime, const FloatS &sampleRate, FloatS1D &freqAmplitude)
{
    UnsignedS cplxSize = cplxTime.GetSize();
    FloatS1D  windowArrayCplx(cplxSize);
    FloatS1D  fdArray(cplxSize / 2);
    freqAmplitude.Resize(2);

    FloatS1D windowArrayReal(cplxSize / 2);
    windowArrayReal = MATH.RosenfeldWindow(cplxSize / 2);
    InterleaveComplex(windowArrayReal, windowArrayReal, windowArrayCplx);
    FloatS1D windowTime = cplxTime * windowArrayCplx;
    fdArray             = MATH.Sqrt(MATH.ComplexPowerFFT(windowTime));
    // VSAPlotter::PLOT.BasicLine("MsrFreqCplx", "Cplx", "msr", fdArray);
    FloatS1D xtrmz = MATH.Xtrm(fdArray);
    unsigned fbin  = (unsigned)xtrmz[1];
    // printf("fbin = %u\n", fbin);
    int binsInterp[5];

    // if(fbin>=fdArray.GetSize()-2)
    //{
    // fprintf(stderr, "ModDemodMath::MeasureFrequencyComplex::Warning->Max Tone
    // too close to Nyquist. Unable to perform calculation\n");

    // freqAmplitude[0] = 0.0;
    // freqAmplitude[1] = 0.0;
    // return();

    //}

    binsInterp[0] = fbin - 2;
    binsInterp[1] = fbin - 1;
    binsInterp[2] = fbin;
    binsInterp[3] = fbin + 1;
    binsInterp[4] = fbin + 2;

    double workvar1, workvar2;
    double msr_freq;
    double sumsqvalue = 0;
    for (int i = 0; i < 5; i++)
    {
        if (binsInterp[i] < 0)
        {
            binsInterp[i] = (cplxSize / 2) - abs(binsInterp[i]);
        }
        if (binsInterp[i] >= fdArray.GetSize())
        {
            binsInterp[i] -= fdArray.GetSize();
        }
        sumsqvalue += (fdArray[binsInterp[i]] * fdArray[binsInterp[i]]);
    }

    workvar1 = fdArray[binsInterp[3]] - fdArray[binsInterp[1]];
    workvar2 = 0.475 * (fdArray[binsInterp[4]] - fdArray[binsInterp[0]]);

    msr_freq = (double)fbin + (workvar1 - workvar2) * 1.22453 / fdArray[fbin];

    if (msr_freq > (double)(cplxSize / 4))
    {
        msr_freq = msr_freq - (double)(cplxSize / 2);
    }

    msr_freq *= (sampleRate / FloatS((double)cplxSize / 2));

    freqAmplitude[0] = msr_freq;
    freqAmplitude[1] = MATH.Sqrt(sumsqvalue);
}
// Amplitude returned is in RMS
void ModDemodMath::MeasureFrequency(const FloatS1D &time_array, const FloatS &sample_rate, FloatS1D &freq_amplitude)
{
    UnsignedS arraySize = time_array.GetSize();
    FloatS1D  window(arraySize);
    FloatS1D  fdArray(arraySize / 2 + 1);
    freq_amplitude.Resize(2);

    window = MATH.RosenfeldWindow(arraySize);
    window *= time_array;

    fdArray = MATH.MagFFT(window);

    FloatS1D xtremes(4);
    xtremes = MATH.Xtrm(fdArray.Slice(3, arraySize / 2));

    UnsignedS bin = ((unsigned)xtremes[1]) + 3;

    freq_amplitude = 0.0;
    if (bin > 2 && bin < fdArray.GetSize() - 4)
    {

        FloatS var1       = fdArray[bin + 1] - fdArray[bin - 1];
        FloatS var2       = 0.475 * (fdArray[bin + 2] - fdArray[bin - 2]);
        freq_amplitude[0] = (FloatS((double)(bin)) + (var1 - var2) * 1.22453 / fdArray[bin]) *
                            (sample_rate / FloatS((double)arraySize));

        freq_amplitude[1] = MATH.Sqrt(MATH.SumOfSquares(fdArray.Slice(bin - 3, bin + 3)) / 2.0);
    }
}
void ModDemodMath::Differentiate(FloatM1D &in_ary, FloatM1D &out_ary, const BoolS &periodic)
{
    UnsignedS insize  = in_ary.GetSize();
    UnsignedS outsize = out_ary.GetSize();

    if (periodic)
    {
        if (outsize != insize)
            out_ary.Resize(insize);
    }
    else
    {
        out_ary.Resize(insize - 1);
    }
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        FloatS1D ia = in_ary[*siterator];
        FloatS1D oot;
        Differentiate(ia, oot, periodic);
        out_ary[*siterator] = oot;
    }
}
void ModDemodMath::Differentiate(FloatS1D &in_ary, FloatS1D &out_ary, const BoolS &periodic)
{

    UnsignedS insize  = in_ary.GetSize();
    UnsignedS outsize = out_ary.GetSize();

    if (periodic)
    {
        if (outsize != insize)
            out_ary.Resize(insize);
    }
    else
    {
        out_ary.Resize(insize - 1);
    }

    double *in, *out, *junk;
    out_ary.GetPointers(out, junk);
    in_ary.GetPointers(in, junk);

    int i;
    for (i = 0; i < insize - 1; i++)
    {
        out[i] = in[i + 1] - in[i];
    }

    if (periodic)
        out[i] = in[0] - in[i];
}
void ModDemodMath::FrequencyVsTime(const FloatM1D &cplx_in, const FloatS &sample_rate, FloatM1D &fvt_out)
{
    SiteIter siterator;
    fvt_out.Resize(cplx_in.GetSize() / 2 - 1, SV_CONTENT_LOSE);
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        FloatS1D fvtArray;
        FrequencyVsTime(cplx_in[*siterator], sample_rate, fvtArray);

        fvt_out[*siterator] = fvtArray;
    }
}
void ModDemodMath::FrequencyVsTime(const FloatS1D &cplx_in, const FloatS &sample_rate, FloatS1D &fvt_out)
{
    UnsignedS c_size = cplx_in.GetSize();
    UnsignedS r_size = c_size / 2;

    fvt_out.Resize(r_size - 1);

    FloatS1D phaze(r_size);
    PhaseProfile(cplx_in, PHASE_RAD, phaze);
    Differentiate(phaze, fvt_out, false);
    fvt_out /= (1.0 / sample_rate);
    fvt_out /= MD_PI * 2.0;
}
void ModDemodMath::OQpskDemodulation(const FloatS1D &cplx_in, const FloatS &sample_rate, const FloatS &chip_rate,
                                     FloatS &evm, const BoolS &debug)
{
    UnsignedS N_CPLX   = cplx_in.GetSize();
    UnsignedS N        = N_CPLX / 2;
    FloatS    FF       = sample_rate / (FloatS((unsigned)N));
    UnsignedS OSR      = UnsignedS((unsigned)(sample_rate / chip_rate));
    FloatS    pi       = MATH.Rad(FloatS(180.0));
    FloatS    Timestep = 1.0 / sample_rate;

#define DEBUGGING if (0)
#define USER_DEBUG if (debug)

    FloatS1D i_cap(N, 0), q_cap(N, 0);
    FloatS1D capPhase(N), capPhaseUn(N), capPhaseUnDiff(N), capPhaseSquare(N);
    FloatS1D capPhaseFiltered(N);
    DeInterleaveComplex(cplx_in, i_cap, q_cap);

    UnsignedS NBurst = N;
    if (NBurst / OSR < 1000)
    {
        printf("Warning:: Not enough chips to measure evm!\n");
    }

    VP.ATan2(i_cap, 1, q_cap, 1, capPhase, 1,
             N); // These parameters are reversed from
                 // cadence!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!1
    VP.ATan2(q_cap, 1, i_cap, 1, capPhase, 1, N);
    capPhase = MATH.ATan2(q_cap, i_cap);
    VP.PhaseUnwrapRad(pi, capPhase, 1, capPhaseUn, 1, N);

    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "capPhaseun", "unwrapped", capPhaseUn);

    Differentiate(capPhaseUn, capPhaseUnDiff);
    capPhaseUnDiff[N - 1] = 0.0;
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "capPhaseDiff", "diff", capPhaseUnDiff);

    capPhaseFiltered = MATH.RunningAverage(capPhaseUnDiff, OSR);
    capPhaseSquare   = capPhaseFiltered * capPhaseFiltered;
    // printf("Running Average =%f\n", TIME.GetTimer().GetScalarValue());
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "capPhaseSq", "phasSq", capPhaseSquare);

    FloatS1D fdPhase(N);
    FloatS1D fdI(N), fdQ(N), fdShift(N);
    fdPhase = MATH.FFT(capPhaseSquare);

    UnsignedS binNum    = UnsignedS((unsigned)(chip_rate / FF));
    FloatS    chipFreq  = FloatS((double)binNum) * FF;
    FloatS    chipPhase = MATH.ATan2(FloatS(fdPhase[binNum * 2]), FloatS(fdPhase[binNum * 2 + 1]));

    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "fdPhase", "fdPhase", fdPhase);
    DEBUGGING printf("chipPhase = %f\n", chipPhase.GetScalarValue());

    FloatS symbolPeriod = 1.0 / chipFreq;
    FloatS symbolOffset = (chipPhase / (2.0 * pi)) * symbolPeriod;
    FloatS arrayAlignDelay =
        ((500e-9 / 2.0) + symbolOffset) + (1.0 / sample_rate) + (1.0 / sample_rate); // Seem to be off by one sample here

    double    fracOfSymbol = fmodf(arrayAlignDelay.GetScalarValue(), symbolPeriod.GetScalarValue() / 2);
    DEBUGGING printf("frac Of Symbol = %e\n", fracOfSymbol);

    FloatS1D cosArray(N, 0);
    FloatS1D sinArray(N, 0);
    FloatS1D corrArray(N, 0);
    FloatS   xVal = MATH.Rad(360.0 * arrayAlignDelay * FF);

    DEBUGGING printf("xVal = %f\n", xVal.GetScalarValue());
    DEBUGGING printf("arrayAlignDelay = %e\n", arrayAlignDelay.GetScalarValue());

    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "PhasesbeforeDelay", "capPhase", capPhaseUnDiff);

    TimeDelay(capPhaseUnDiff, sample_rate, -arrayAlignDelay);
    TimeDelay(i_cap, sample_rate, -arrayAlignDelay);
    TimeDelay(q_cap, sample_rate, -arrayAlignDelay);

    // printf("Time Delay =%f\n", TIME.GetTimer().GetScalarValue());

    FloatS1D refPhase(N);
    VP.Pick(capPhaseUnDiff, OSR / 2, OSR, refPhase, OSR / 2, OSR, N / OSR);
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "Phases", "refPhasePicked", refPhase);

    FloatS1D  diffPhase(N);
    UnsignedS j = 0;
    UnsignedS i = 0;
    // printf("Before loop =%f\n", TIME.GetTimer().GetScalarValue());
    // WHOA thi loop is slow!!!!!!
    for (i = OSR / 2; i < UnsignedS((unsigned)(N - OSR / 2)); i += OSR, ++j)
    {
        if (refPhase[i] > 0.0)
            refPhase.Slice(i - OSR / 2 + 1, i - OSR / 2 + OSR + 1) = pi / (OSR * 2); // 0.196352;
        else
            refPhase.Slice(i - OSR / 2 + 1, i - OSR / 2 + OSR + 1) = -pi / (OSR * 2); //-0.196352;
        diffPhase[j] = refPhase[i] - MATH.Average(capPhaseUnDiff.Slice(i - OSR / 4, i + OSR / 4));
    }
    refPhase[0] = refPhase[1];
    // diffPhase = refPhase-capPhaseUnDiff;
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "Phases", "refPhase", refPhase);
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "Phases", "capPhase", capPhaseUnDiff);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "Diff", "diffPhase", diffPhase);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "Diff3", "refPhase", refPhase);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "Diff3", "capPhase", capPhaseUnDiff);

    FloatS frequencyError;
    frequencyError = MATH.Average(diffPhase.Slice(19, j - 20));
    frequencyError /= Timestep;
    frequencyError /= (2.0 * pi);

    // printf("Frequency Error = %f\n", frequencyError.GetScalarValue());
    // printf("Freq Error time =%f\n", TIME.GetTimer().GetScalarValue());
    FloatS1D rampArray(N);
    rampArray = MATH.GenerateRamp(N, 0.0, 2.0 * pi * frequencyError * Timestep * (FloatS((double)(N - 1))));

    VP.Sin(rampArray, 1, sinArray, 1, N);
    VP.Cos(rampArray, 1, cosArray, 1, N);

    FloatS1D itemp(N), qtemp(N);
    itemp = i_cap;
    qtemp = q_cap;
    i_cap = itemp * cosArray - qtemp * sinArray;
    q_cap = itemp * sinArray + qtemp * cosArray;

    Integrate(refPhase, diffPhase);
    diffPhase -= diffPhase[0];

    FloatS1D iref(N), qref(N);
    iref = MATH.Cos(diffPhase);
    qref = MATH.Sin(diffPhase);

    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "I Waves", "iRef", iref);
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "I Waves", "icap", i_cap);
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "Q Waves", "qRef", qref);
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "Q Waves", "qcap", q_cap);

    // printf("Skipped Stuff =%f\n", TIME.GetTimer().GetScalarValue());

    FloatS1D ideci(N / OSR);
    FloatS1D qdeci(N / OSR);
    FloatS1D isamp(N + OSR * 2),
        qsamp(N + OSR * 2); // Add extra for generating ideal waveform before delay

    VP.Pick(iref, 0, OSR, isamp, 0, OSR, N / OSR);
    VP.Pick(qref, 0, OSR, qsamp, 0, OSR, N / OSR);
    VP.Pick(iref, 0, OSR, ideci, 0, 1, N / OSR);
    VP.Pick(qref, 0, OSR, qdeci, 0, 1, N / OSR);

    FloatS maxvalue;
    maxvalue = MATH.Max(isamp);
    isamp /= maxvalue;
    qsamp /= maxvalue;

    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "I Waves", "isamp", isamp);
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "Q Waves", "isamp", qsamp);

    UnsignedS FILTER_N = OSR * 2;
    FloatS1D  HalfSineFil(FILTER_N);
    HalfSineFilter(sample_rate, OSR * 2, HalfSineFil);

    for (i = 0; i < (N); i += OSR * 2)
    {
        if (isamp[i] > 0.5)
        {
            isamp.Slice(i, i + OSR * 2 - 1) = HalfSineFil;
        }
        else
        {
            isamp.Slice(i, i + OSR * 2 - 1) = HalfSineFil * -1.0;
        }
        if (qsamp[i + OSR] > 0.5)
        {
            qsamp.Slice(i + OSR, i + OSR + OSR * 2 - 1) = HalfSineFil;
        }
        else
        {
            qsamp.Slice(i + OSR, i + OSR + OSR * 2 - 1) = HalfSineFil * -1.0;
        }
    }
    qsamp.Slice(0, OSR - 1) = HalfSineFil.Slice(OSR, FILTER_N - 1) * -1.0;
    TimeDelay(isamp, sample_rate, -Timestep * FloatS((double)OSR));
    TimeDelay(qsamp, sample_rate, -Timestep * FloatS((double)OSR));

    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK1", "I Waves", "isampFilt", isamp);
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK1", "Q Waves", "isampFilt", qsamp);
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK1", "I Waves", "iideal", i_cap);
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK1", "I Waves", "iref", iref);

    iref = isamp.Slice(0, N - 1);
    qref = qsamp.Slice(0, N - 1);

#if 0
    j=0;
    unsigned    k=1;
    
    unsigned l=0;
    UnsignedS1D data_bits(N/OSR);
    UnsignedS1D data_bits_inverted(N/OSR);
    
    for(i=0;i<UnsignedS((unsigned)((N/OSR)*2));i++, k++, j++)
    { 
       if( (k%2) == 1 )
       {
            if (ideci[j] > 0.0)
            {
               data_bits[k-1] = 1;
               data_bits_inverted[k-1] = 0;
            }    
            else
            {
               data_bits[k-1] = 0;      
               data_bits_inverted[k-1] = 1;
            }         
       }
       else
       {
            if(qdeci[j] > 0.0 )
            {
                data_bits[k-1] = 1;  
                data_bits_inverted[k-1] = 0;
            }
            else
            {
                data_bits[k-1] = 0;
                data_bits_inverted[k-1] = 1;
            }      
       }
       DEBUGGING printf("Data Bit[%5u] = %3u  %3u\n",k-1, UnsignedS(data_bits[k-1]).GetScalarValue(), UnsignedS(data_bits_inverted[k-1]).GetScalarValue());
       i++;
    }

DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK_BITS", "Databits", "Bits", data_bits);

#endif

    FloatS1D refCplx(N_CPLX), capCplx(N_CPLX), cdiv(N_CPLX);
    InterleaveComplex(iref, qref, refCplx);
    InterleaveComplex(i_cap, q_cap, capCplx);
    cdiv = MATH.ComplexDivide(capCplx, refCplx);

    // Flip I/Q because ATan2 seems to be flipped around
    DeInterleaveComplex(cdiv, itemp, qtemp);
    InterleaveComplex(qtemp, itemp, cdiv);

    PhaseProfile(cdiv, PHASE_RAD, fdPhase);

    rampArray                    = MATH.GenerateRamp(N, 0.0, N - 1);
    fdPhase.Slice(N - 11, N - 1) = fdPhase[N - 12];
    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "Fine Correct", "phaseProfile", fdPhase);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "Ffc", "phaseProfilez", fdPhase);
    //  VSAPlotter::PLOT.TimeArray("OQPSK", "icomp", "icap", i_cap);
    //  VSAPlotter::PLOT.TimeArray("OQPSK", "icomp", "iref", iref);

    //        VSAPlotter::PLOT.TimeArray("OQPSK", "qcomp", "qcap", q_cap);
    //    VSAPlotter::PLOT.TimeArray("OQPSK", "qcomp", "qref", qref);

    FloatS slope, intercept;
    LeastSquaresFit(fdPhase, rampArray, slope, intercept);

    rampArray *= (slope);
    rampArray += intercept;
    rampArray *= -1.0;

    DEBUGGING VSAPlotter::PLOT.TimeArray("OQPSK", "Fine Correct", "Fit", rampArray);

    frequencyError += ((rampArray[1] - rampArray[0]) / Timestep / (2.0 * pi));
    // DEBUGGING
    // printf("Frequency Error Total = %f\n", frequencyError.GetScalarValue());

    // printf("Fine Freq Err =%f\n", TIME.GetTimer().GetScalarValue());

    VP.Sin(rampArray, 1, sinArray, 1, N);
    VP.Cos(rampArray, 1, cosArray, 1, N);
    itemp = i_cap;
    qtemp = q_cap;
    i_cap = itemp * cosArray - qtemp * sinArray;
    q_cap = itemp * sinArray + qtemp * cosArray;

    // Zero out the last symbol as it will be garbage

    // Sym timing
    qtemp = q_cap;
    TimeDelay(qtemp, sample_rate, 500e-9);

    i_cap.Slice(N - OSR * 4, N - 1) = 0.0;
    q_cap.Slice(N - OSR * 4, N - 1) = 0.0;
    qtemp.Slice(N - OSR * 4, N - 1) = 0.0;

    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "delaychec", "icap", i_cap);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "delaychec", "qdel", qtemp);

    FloatS1D envel(N);
    Envelope(i_cap, qtemp, envel);
    envel  = MATH.FFT(envel);
    binNum = UnsignedS((unsigned)(1e6 / FF));

    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "freqsymbol", "fs", envel);

    chipPhase = MATH.ATan2(FloatS(envel[binNum * 2]), FloatS(envel[binNum * 2 + 1]));
    // printf("Bin Num = %u\n", binNum.GetScalarValue());

    symbolPeriod    = 1.0 / 1e6;
    symbolOffset    = (chipPhase / (2.0 * pi)) * symbolPeriod;
    arrayAlignDelay = ((500e-9 / 2.0) + symbolOffset);

    TimeDelay(i_cap, sample_rate, -arrayAlignDelay);
    TimeDelay(q_cap, sample_rate, -arrayAlignDelay);

    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "corrected", "icap", i_cap);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "corrected", "qcap", q_cap);

    isamp   = 0;
    qsamp   = 0;
    ideci   = 0;
    qdeci   = 0;
    capCplx = 0;
    FloatS1D cplxDeci(N / OSR * 2);
    FloatS1D ideci_ideal(N / OSR), qdeci_ideal(N / OSR);
    VP.Pick(i_cap, OSR, OSR, ideci, 0, 1, N / OSR - 1);
    VP.Pick(q_cap, OSR, OSR, qdeci, 0, 1, N / OSR - 1);
    VP.Pick(i_cap, OSR, OSR, isamp, OSR, OSR, N / OSR - 1);
    VP.Pick(q_cap, OSR, OSR, qsamp, OSR, OSR, N / OSR - 1);

    UnsignedS backoff = 10; // backoff symbols front and back

    USER_DEBUG
    {
        VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigLine();
        pconfig.yaxisconfig.Label             = "";
        VSAPlotter::PLOT.Basic("OQPSK_DEMOD", "I/Q Measure Time", "I Meas", i_cap, pconfig);
        VSAPlotter::PLOT.Basic("OQPSK_DEMOD", "I/Q Measure Time", "Q Meas", q_cap, pconfig);
        VSAPlotter::PLOT.Basic("OQPSK_DEMOD", "I/Q Measure Time", "I Meas Sampled", isamp, pconfig);
        VSAPlotter::PLOT.Basic("OQPSK_DEMOD", "I/Q Measure Time", "Q Meas Sampled", qsamp, pconfig);

        //        //Eye
        //        UnsignedS width = OSR*4;
        //
        //        for(i=0, j=0;i<N/width;i++, j+=width)
        //          {
        //          pconfig.dataconfig.Color = 16;
        //
        //         VSAPlotter::PLOT.Basic("OQPSK_DEMOD", "I EYE", "I Meas
        //         Eye"+CONV.IntToString(i), i_cap.Slice(j, j+width-1), pconfig);
        //          pconfig.dataconfig.Color = 9;
        //
        //         VSAPlotter::PLOT.Basic("OQPSK_DEMOD", "I EYE", "I Samp
        //         Eye"+CONV.IntToString(i), isamp.Slice(j, j+width-1), pconfig);
        //
        //        }
    }

    FloatS1D deciPhase(N / OSR);
    deciPhase = MATH.Deg(MATH.ATan2(qdeci, ideci));

    for (i = 0; i < N / OSR; ++i)
    {
        if ((deciPhase[i] <= 45.0) && (deciPhase[i] >= -45.0))
        {
            ideci_ideal[i] = 1.0;
            qdeci_ideal[i] = 0.0;
            continue;
        }
        if ((deciPhase[i] > 45.0) && (deciPhase[i] <= 135.0))
        {
            ideci_ideal[i] = 0.0;
            qdeci_ideal[i] = 1.0;
            continue;
        }
        if ((deciPhase[i] > 135.0) && (deciPhase[i] <= 180.0))
        {
            ideci_ideal[i] = -1.0;
            qdeci_ideal[i] = 0.0;
            continue;
        }
        if ((deciPhase[i] <= -135.0) && (deciPhase[i] >= -180.0))
        {
            ideci_ideal[i] = -1.0;
            qdeci_ideal[i] = 0.0;
            continue;
        }
        if ((deciPhase[i] > -135.0) && (deciPhase[i] < -45.0))
        {
            ideci_ideal[i] = 0.0;
            qdeci_ideal[i] = -1.0;
            continue;
        }
        ideci_ideal[i] = 0.0;
        qdeci_ideal[i] = 0.0;
    }

    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "corrected", "isamp", isamp);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "corrected", "qsamp", qsamp);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "corrected_deci", "qdeci", qdeci);

    //
    InterleaveComplex(ideci, qdeci, cplxDeci);
    InterleaveComplex(i_cap, q_cap, capCplx);

    // Power normalize
    Envelope(cplxDeci, envel);
    envel          = MATH.Sqrt(envel);
    FloatS pow_cap = (MATH.Average(envel.Slice(backoff, N / OSR - backoff)));

    // printf("pow_cap = %f\n", pow_cap.GetScalarValue());

    ideci *= (2.0 / pow_cap);
    qdeci *= (2.0 / pow_cap);
    cplxDeci *= (2.0 / pow_cap);

    FloatS1D cplxDeciIdeal(N / OSR);
    InterleaveComplex(ideci_ideal, qdeci_ideal, cplxDeciIdeal);
    cdiv.Resize(N / OSR * 2);
    cdiv = MATH.ComplexDivide(cplxDeci, cplxDeciIdeal);
    FloatS1D cdivPolar(N / OSR * 2);
    cdivPolar = CONV.CartesianToPolar(cdiv);
    VP.Pick(cdivPolar, 1, 2, deciPhase, 0, 1, N / OSR);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug3", "phase", "deciphase", deciPhase);

    FloatS rotate = (MATH.Average(deciPhase.Slice(backoff, N / OSR - backoff)));
    CarrierRotation(ideci, qdeci, -rotate);

    // printf("Phase Rotate = %f\n", rotate.GetScalarValue());

    LeastSquaresFit(ideci.Slice(backoff, N / OSR - backoff), ideci_ideal.Slice(backoff, N / OSR - backoff), slope,
                    rotate);
    ideci += rotate;
    LeastSquaresFit(qdeci.Slice(backoff, N / OSR - backoff), qdeci_ideal.Slice(backoff, N / OSR - backoff), slope,
                    rotate);
    qdeci += rotate;

    // ideci = 1.0;
    // qdeci = 1.0;

    InterleaveComplex(ideci, qdeci, cplxDeci);
    InterleaveComplex(ideci_ideal, qdeci_ideal, cplxDeciIdeal);

    // Power normalize
    Envelope(cplxDeci, envel);
    envel *= envel;
    DEBUGGING VSAPlotter::PLOT.TimeArray("envelopedebug", "wtf", "envel", envel);

    pow_cap = MATH.Sqrt((1.0 / (MATH.Average(envel.Slice(backoff, N / OSR - backoff)))));

    // printf("pow_cap = %f\n", pow_cap.GetScalarValue());

    pow_cap *= 1.0 / MATH.Sqrt(FloatS((double)2.0));
    ideci *= (pow_cap);
    qdeci *= (pow_cap);

    // Power normalize
    Envelope(cplxDeciIdeal, envel);
    envel *= envel;
    DEBUGGING VSAPlotter::PLOT.TimeArray("envelopedebug", "wtf", "envel", envel);

    pow_cap = MATH.Sqrt((1.0 / (MATH.Average(envel.Slice(backoff, N / OSR - backoff)))));

    // printf("pow_cap = %f\n", pow_cap.GetScalarValue());

    pow_cap *= 1.0 / MATH.Sqrt(FloatS((double)2.0));
    ideci_ideal *= (pow_cap);
    qdeci_ideal *= (pow_cap);

    FloatS1D ierror(N / OSR), qerror(N / OSR);
    ierror = ideci_ideal - ideci;
    qerror = qdeci_ideal - qdeci;
    ierror *= ierror;
    qerror *= qerror;

    USER_DEBUG
    {

        VSAPlotter::PLOT.Constellation("OQPSK_DEMOD", "Constellation", "IQ Measure",
                                       cplxDeci.Slice(backoff * 2, ((N / OSR) * 2) - (backoff * 2) - 1));

        VSAPlotter::PlotConfiguration pconfig = VSAPlotter::PLOT.GetConfigLine();
        pconfig.yaxisconfig.Label             = "Error Squared";
        VSAPlotter::PLOT.Basic("OQPSK_DEMOD", "ERROR", "I Error", ierror.Slice(backoff, N / OSR - backoff), pconfig);
        VSAPlotter::PLOT.Basic("OQPSK_DEMOD", "ERROR", "Q Error", qerror.Slice(backoff, N / OSR - backoff), pconfig);
    }

    FloatS ierrorSum = MATH.Sum(ierror.Slice(backoff, N / OSR - backoff));
    FloatS qerrorSum = MATH.Sum(qerror.Slice(backoff, N / OSR - backoff));
    FloatS evmVal =
        MATH.Sqrt((ierrorSum + qerrorSum) / FloatS(ierror.Slice(backoff, N / OSR - backoff).GetSize())) * 100.0;
    //    printf("Evm Value = %f\n", evmVal.GetScalarValue());

    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "corrected_deci", "qdeciideal", qdeci_ideal);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "corrected_deci_I", "ideci", ideci);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug2", "corrected_deci_I", "ideciideal", ideci_ideal);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug3", "Errorsig", "ierror", ierror);
    DEBUGGING VSAPlotter::PLOT.TimeArray("Debug3", "Errorsig", "qerror", qerror);

    DEBUGGING VSAPlotter::PLOT.Constellation("Const", "Const", "osr", capCplx);
    DEBUGGING VSAPlotter::PLOT.Constellation("Const", "Const", "deci", cplxDeci);

    evm = evmVal;
}

void ModDemodMath::HalfSineFilter(const FloatS &sample_rate, const UnsignedS &oversample_ratio, FloatS1D &half_sine_out)
{
    half_sine_out.Resize(oversample_ratio);
    FloatS TIMESTEP = 1.0 / sample_rate;
    FloatS ChipTime = TIMESTEP * FloatS((double)oversample_ratio);

    int       i;
    UnsignedS FILTER_N = oversample_ratio;
    for (i = 0; i < FILTER_N; i++)
    {
        half_sine_out[i] = MATH.Sin(MD_PI * (((double)(i) * (TIMESTEP)) / (ChipTime)));
    }
}

void ModDemodMath::PolyFit(const std::vector<double> &yValues, const std::vector<double> &xValues,
                           const unsigned &numCoeffs, std::vector<double> &coefficients)
{

    unsigned numy, numx;
    unsigned size;
    numy = yValues.size();
    numx = xValues.size();

    if (numx != numy)
    {
        fprintf(stderr, "Error:ModDemodMath::PolyFit -> xValues and yValues must "
                        "have the same dimensions\n");
        return;
    }
    size = numx;
    if (numCoeffs > size - 1)
    {

        fprintf(stderr, "Error:ModDemodMath::PolyFit ->numCoeffs must not exceed "
                        "the number of elements in xValues -1 \n");
        return;
    }

    std::vector<double>              x(size, 0);
    std::vector<double>              c(numCoeffs, 0);
    std::vector<std::vector<double>> o(numCoeffs, c);

    std::vector<std::vector<double>> a(size, c);
    std::vector<std::vector<double>> b(numCoeffs, x);

    std::fill(b[0].begin(), b[0].end(), 1.0);
    for (int i = 1; i < numCoeffs; i++)
    {
        for (int j = 0; j < xValues.size(); j++)
            b[i][j] = b[i - 1][j] * xValues[j];
    }

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < numCoeffs; j++)
            a[i][j] = b[j][i];
    }

    for (int i = 0; i < numCoeffs; i++)
    {
        for (int j = 0; j < numCoeffs; j++)
        {
            for (int k = 0; k < size; k++)
            {
                o[i][j] = b[i][k] * a[k][j] + o[i][j];
            }
        }
    }

    for (int i = 0; i < numCoeffs; i++)
    {
        for (int k = 0; k < size; k++)
            c[i] = b[i][k] * yValues[k] + c[i];
    }
    double q;
    for (int j = 0; j < numCoeffs - 1; j++)
    {
        for (int i = j + 1; i < numCoeffs; i++)
        {
            if(o[j][j] == 0)
            {
                fprintf(stderr, "Error:ModDemodMath::PolyFit Division by zero! Please check x-values dataset. \n");
                return;
            }
            
            q = o[i][j] / o[j][j];
            for (int k = 0; k < numCoeffs; k++)
            {
                o[i][k] = o[i][k] - q * o[j][k];
            }
            c[i] = c[i] - q * c[j];
        }
    }
    if (coefficients.size() != numCoeffs)
        coefficients.resize(numCoeffs);

    std::fill(coefficients.begin(), coefficients.end(), 0);
    coefficients[numCoeffs - 1] = c[numCoeffs - 1] / o[numCoeffs - 1][numCoeffs - 1];

    for (int i = numCoeffs - 2; i >= 0; i--)
    {
        q = 0.0;
        for (int j = numCoeffs - 1; j >= i; j--)
            q = q + o[i][j] * coefficients[j];
        coefficients[i] = (c[i] - q) / o[i][i];
    }
}

void ModDemodMath::PolyFit(const FloatS1D &yValues, const FloatS1D &xValues,
                           const UnsignedS &numCoeffs, FloatS1D &coefficients)
{

    UnsignedS numy, numx;
    UnsignedS size;
    numy = yValues.GetSize();
    numx = xValues.GetSize();

    if (numx != numy)
    {
        fprintf(stderr, "Error:ModDemodMath::PolyFit -> xValues and yValues must "
                        "have the same dimensions\n");
        return;
    }
    size = numx;
    if (numCoeffs > size - 1)
    {

        fprintf(stderr, "Error:ModDemodMath::PolyFit ->numCoeffs must not exceed "
                        "the number of elements in xValues -1 \n");
        return;
    }

    FloatS1D x(size, 0);
    FloatS1D c(numCoeffs, 0);
    FloatS2D o(numCoeffs, numCoeffs, 0);
    FloatS2D b(numCoeffs, size, 0);

    // [1 x[0] x[0]^2 x[0]^3 ... x[0]^N]
    // [1 x[1] x[1]^2 x[1]^3 ... x[1]^N]
    // ...
    // [1 x[M] x[M]^2 x[M]^3 ... x[M]^N]
    b[0] = 1.0;
    for (size_t i = 1; i < numCoeffs; i++)
    {
        b[i] = b[i - 1] * xValues;
    }

    //Multiply both sides by b^T to reduce dimensionalities (generates o and c)

    // o[numCoeffs x numCoeffs] = b * b^T
    for (size_t i = 0; i < numCoeffs; i++)
    {
        for (size_t j = 0; j < numCoeffs; j++)
        {
            o[i][j] = MATH.Sum(b[i]*b[j]); 
            
            if(o[i][j] == 0)
            {
                fprintf(stderr, "Error:ModDemodMath::PolyFit Division by zero! Please check x-values dataset. \n");
                return;
            }
        }
    }

    // c[numCoeffs x 1] = b[numCoeffs x size] * yValuesb[size x 1]
    for (size_t i = 0; i < numCoeffs; i++)
    {
        c[i] = MATH.Sum(b[i]*yValues);
    }

    //Gaussian elimination
    FloatS q;
    for (size_t j = 0; j < numCoeffs - 1; j++)
    {
        for (size_t i = j + 1; i < numCoeffs; i++)
        {
            q = o[i][j] / o[j][j];
            for (size_t k = 0; k < numCoeffs; k++)
            {
                o[i][k] = o[i][k] - q * o[j][k];
            }
            c[i] = c[i] - q * c[j];
        }
    }
    if (coefficients.GetSize() != numCoeffs)
        coefficients.Resize(numCoeffs);

    //Initialize coefficients vector to 0's always
    coefficients = 0;

    //Unscalling all coefficients
    coefficients[numCoeffs - 1] = c[numCoeffs - 1] / o[numCoeffs - 1][numCoeffs - 1];
    for (int i = numCoeffs - 2; i >= 0; i--)
    {
        q = 0.0;
        for (int j = numCoeffs - 1; j >= i; j--)
        {
            q = q + o[i][j] * coefficients[j];
        }
        coefficients[i] = (c[i] - q) / o[i][i];
    }
}

void ModDemodMath::PolyFit(const FloatM1D &yValues, const FloatM1D &xValues,
                           const UnsignedS &numCoeffs, FloatM1D &coefficients)
{
    if(coefficients.GetSize() != (int)numCoeffs)
        coefficients.Resize((int)numCoeffs);

    SiteIter siterator;
    for (siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        FloatS1D tempCoefficients;
        PolyFit(yValues[*siterator], xValues[*siterator], numCoeffs, tempCoefficients);
        coefficients[*siterator] = tempCoefficients;
    }
}
double ModDemodMath::PolyValue(const std::vector<double> &coefficients, const double &xValue)
{
    double result = 0;

    if (coefficients.size() > 0)
    {
        result += coefficients[0];
        if (coefficients.size() > 1)
        {
            for (int i = 0; i < coefficients.size() - 1; i++)
            {
                result += pow(xValue, (double)i + 1) * coefficients[i + 1];
            }
        }
    }
    else
    {
        fprintf(stderr, "Error:ModDemodMath::PolyValue -> coefficients array is empty!\n");
    }
    return (result);
}

void ModDemodMath::LeastSquaresFit(const std::vector<double> &y_values, const std::vector<double> &x_values,
                                   double &slope, double &intercept)
{

    unsigned long i, nelm;
    double        sum_x         = 0;
    double        sum_x_squared = 0;
    double        sum_xy        = 0;
    double        sum_y         = 0;

    double D;
    nelm = y_values.size();
    for (i = 0; i < nelm; i++)
    {
        sum_x += (double)x_values[i];
        sum_y += (double)y_values[i];
        sum_xy += (double)(x_values[i] * y_values[i]);
        sum_x_squared += (double)(x_values[i] * x_values[i]);
    }

    D = (double)(nelm)*sum_x_squared - sum_x * sum_x;

    slope     = ((double)(nelm)*sum_xy - sum_x * sum_y) / D;
    intercept = (sum_y * sum_x_squared - sum_x * sum_xy) / D;
}
void ModDemodMath::LeastSquaresFit(const FloatS1D &y_values, const FloatS1D &x_values, FloatS &slope, FloatS &intercept)
{
    unsigned long size = y_values.GetSize();
    if (size != x_values.GetSize())
    {
        fprintf(stderr, "LeastSquaresFit:: Error, Y and X arrays must have the same length!\n");
        return;
    }

    FloatS sum_x         = 0;
    FloatS sum_x_squared = 0;
    FloatS sum_xy        = 0;
    FloatS sum_y         = 0;

    FloatS D;
    sum_x         = MATH.Sum(x_values);
    sum_y         = MATH.Sum(y_values);
    sum_xy        = MATH.Sum(x_values * y_values);
    sum_x_squared = MATH.SumOfSquares(x_values);

    D = FloatS(size) * sum_x_squared - sum_x * sum_x;

    slope     = (FloatS(size) * sum_xy - sum_x * sum_y) / D;
    intercept = (sum_y * sum_x_squared - sum_x * sum_xy) / D;
}
void ModDemodMath::LeastSquaresFit(const FloatM1D &y_values, const FloatM1D &x_values, FloatM &slope, FloatM &intercept)
{
    UnsignedM size = y_values.GetSize();
    if (size != x_values.GetSize())
    {
        fprintf(stderr, "LeastSquaresFit:: Error, Y and X arrays must have the same length!\n");
        return;
    }

    FloatM sum_x         = 0;
    FloatM sum_x_squared = 0;
    FloatM sum_xy        = 0;
    FloatM sum_y         = 0;

    FloatM D;
    sum_x         = MATH.Sum(x_values);
    sum_y         = MATH.Sum(y_values);
    sum_xy        = MATH.Sum(x_values * y_values);
    sum_x_squared = MATH.SumOfSquares(x_values);

    D = FloatM(size) * sum_x_squared - sum_x * sum_x;

    slope     = (FloatM(size) * sum_xy - sum_x * sum_y) / D;
    intercept = (sum_y * sum_x_squared - sum_x * sum_xy) / D;
}
bool ModDemodMath::IsPowerOfTwo(const unsigned &value)
{
    unsigned valuLoc = value;
    unsigned bits    = sizeof(valuLoc) * 8;

    unsigned num = 0;
    for (int i = 0; i < bits; i++)
    {
        num += (valuLoc & 1);
        if (num > 1)
            return (false);
        valuLoc >>= 1;
    }
    return (true);
}

///\brief Product of array elements
void Product(const FloatS1D &array);

///\brief Product of array elements
void Product(const FloatM1D &array);

///\brief Product of array elements
void Product(const UnsignedS1D &array);

///\brief Product of array elements
void Product(const UnsignedM1D &array);

FloatS ModDemodMath::Product(const FloatS1D &array)
{
    FloatS Value = 1.0;
    for (int i = 0; i < array.GetSize(); i++)
    {
        Value *= array[i];
    }

    return (Value);
}

FloatM ModDemodMath::Product(const FloatM1D &array)
{
    FloatM Value = 1.0;
    for (int i = 0; i < array.GetSize(); i++)
    {
        Value *= array[i];
    }

    return (Value);
}

UnsignedS ModDemodMath::Product(const UnsignedS1D &array)
{
    UnsignedS Value = 1.0;
    for (int i = 0; i < array.GetSize(); i++)
    {
        Value *= array[i];
    }

    return (Value);
}

UnsignedM ModDemodMath::Product(const UnsignedM1D &array)
{
    UnsignedM Value = 1.0;
    for (int i = 0; i < array.GetSize(); i++)
    {
        Value *= array[i];
    }

    return (Value);
}

IntS ModDemodMath::Product(const IntS1D &array)
{

    IntS Value = 1.0;
    for (int i = 0; i < array.GetSize(); i++)
    {
        Value *= array[i];
    }

    return (Value);
}

IntM ModDemodMath::Product(const IntM1D &array)
{
    IntM Value = 1.0;
    for (int i = 0; i < array.GetSize(); i++)
    {
        Value *= array[i];
    }

    return (Value);
}

void ModDemodMath::PrimeFactorization(const UnsignedS &value, UnsignedS1D &factors)
{
    unsigned              i;
    unsigned              thenumber = value;
    std::vector<unsigned> factorz;
    for (i = 2; i <= thenumber; i++)
    {
        if ((thenumber % i) == 0)
        {
            factorz.push_back(i);
            thenumber /= i;
            if (thenumber == 1)
                break;
            i = 1;
        }
    }
    unsigned numfact = factorz.size();
    factors.Resize(numfact);
    for (i = 0; i < numfact; i++)
        factors[i] = factorz[i];
}
BoolS ModDemodMath::IsGoodFftSize(const UnsignedS &value)
{
    unsigned i;
    unsigned thenumber = value;

    if (IsPowerOfTwo(value))
        return (true);

    std::vector<unsigned> factorz;
    for (i = 2; i <= thenumber; i++)
    {
        if ((thenumber % i) == 0)
        {
            // i
            if ((i != 2) || (i != 3) || (i != 5))
                return (false);
            thenumber /= i;
            if (thenumber == 1)
                break;
            i = 1;
        }
    }
    return (true);
}

UnsignedS ModDemodMath::FindFftSize(const UnsignedS &value, const BoolS &allowLargerSize)
{
    unsigned two, three, five;
    two   = 2;
    three = 1;
    five  = 1;
    unsigned currentValue;
    unsigned closestValue = 0;
    unsigned compare      = value;
    if (allowLargerSize)
        compare += (value / 2);
    signed long diff1, diff2;

    if (m_FftSizeMap.count(value)){
        unsigned storedValue = m_FftSizeMap[value];
        //this catches when we want to get an fft size with the same number
        //of points but change the allowLargerSize from true to false
        if( storedValue <= compare)
                return storedValue;
    }
        

    if (IsGoodFftSize(value))
    {

        m_FftSizeMap[value] = value;
        return (value);
    }

    currentValue = two;
    while (two <= compare)
    {
        three = 1;
        while ((three * two) <= compare)
        {
            five = 1;
            while ((three * two * five) <= compare)
            {
                currentValue = three * two * five;
                diff1        = currentValue - value;
                diff2        = closestValue - value;
                 //printf("Diff1 = %li    Diff2 = %li    %u    %u \n", diff1, diff2, closestValue, currentValue);
                if (abs(diff1) < abs(diff2))
                {
                    closestValue = currentValue;
                     //printf("  -----   >   closestValuye = %u   Current Value = %u\n",
                     //closestValue, currentValue);
                }
                five *= 5;
            }
            three *= 3;
        }
        two *= 2;
    }
    m_FftSizeMap[value] = closestValue;
    return (closestValue);
}
void ModDemodMath::ResamplingRatio(const FloatS &startSampleRate, const FloatS &desiredSampleRate,
                                   UnsignedS &upsampleRatio, UnsignedS &downsampleRatio)
{

    FloatS fsRatio = desiredSampleRate / startSampleRate;

    IntS   numerator   = 1;
    IntS   denominator = 1;
    FloatS deltRatio   = FloatS((double)numerator) / FloatS((double)denominator);
    while (deltRatio != fsRatio)
    {
        if (deltRatio < fsRatio)
            ++numerator;
        else
        {
            ++denominator;
            numerator = IntS((int)(fsRatio * (double)denominator));
        }
        deltRatio = FloatS((double)numerator) / FloatS((double)denominator);
    }

    upsampleRatio   = numerator;
    downsampleRatio = denominator;
}

unsigned long ModDemodMath::FindTargetIndex(double *y, unsigned long nelm, const double &targetValue)
{
    if (nelm < 1)
        return (0);
    double        delta;
    double        minDelta = fabs(y[0] - targetValue);
    unsigned long idxval   = 0;
    for (unsigned long i = 1; i < nelm; i++)
    {
        delta = fabs(y[i] - targetValue);
        if (delta < minDelta)
        {
            minDelta = delta;
            idxval   = i;
        }
    }
    return (idxval);
}
void ModDemodMath::Sort(UnsignedS1D &array, const SortOrder &order)
{

    bool      sw    = true;
    bool      swpit = false;
    int       siz   = array.GetSize();
    unsigned *arrayPtr, *junk;
    array.GetPointers(arrayPtr, junk);
    while (sw)
    {
        sw = false;
        for (int i = 1; i < siz; i++)
        {
            swpit = false;
            if (order == SORT_ASCENDING)
            {
                if (arrayPtr[i] < arrayPtr[i - 1])
                    swpit = true;
            }
            else
            {
                if (arrayPtr[i] > arrayPtr[i - 1])
                    swpit = true;
            }

            if (swpit)
            {
                unsigned t      = arrayPtr[i - 1];
                arrayPtr[i - 1] = arrayPtr[i];
                arrayPtr[i]     = t;
                sw              = true;
            }
        }
    }
}
void ModDemodMath::Sort(IntS1D &array, const SortOrder &order)
{

    bool sw    = true;
    bool swpit = false;
    int  siz   = array.GetSize();
    int *arrayPtr, *junk;
    array.GetPointers(arrayPtr, junk);
    while (sw)
    {
        sw = false;
        for (int i = 1; i < siz; i++)
        {
            swpit = false;
            if (order == SORT_ASCENDING)
            {
                if (arrayPtr[i] < arrayPtr[i - 1])
                    swpit = true;
            }
            else
            {
                if (arrayPtr[i] > arrayPtr[i - 1])
                    swpit = true;
            }

            if (swpit)
            {
                int t           = arrayPtr[i - 1];
                arrayPtr[i - 1] = arrayPtr[i];
                arrayPtr[i]     = t;
                sw              = true;
            }
        }
    }
}
void ModDemodMath::Sort(FloatS1D &array, const SortOrder &order)
{

    bool    sw    = true;
    bool    swpit = false;
    int     siz   = array.GetSize();
    double *arrayPtr, *junk;
    array.GetPointers(arrayPtr, junk);
    while (sw)
    {
        sw = false;
        for (int i = 1; i < siz; i++)
        {
            swpit = false;
            if (order == SORT_ASCENDING)
            {
                if (arrayPtr[i] < arrayPtr[i - 1])
                    swpit = true;
            }
            else
            {
                if (arrayPtr[i] > arrayPtr[i - 1])
                    swpit = true;
            }

            if (swpit)
            {
                double t        = arrayPtr[i - 1];
                arrayPtr[i - 1] = arrayPtr[i];
                arrayPtr[i]     = t;
                sw              = true;
            }
        }
    }
}

// Print CCDF result at 10%, 1%, 0.1% and 0.001%
void ModDemodMath::PrintCcdfTable(double *x, double *y, unsigned long nelm)
{

    printf("*************************************\n");
    printf("*            Ccdf Table             *\n");
    printf("*************************************\n");
    printf("PCT			dB Above Avg\n");
    unsigned long idx;

    double target = 10.0;
    for (unsigned count = 0; count < 5; count++)
    {
        idx = FindTargetIndex(y, nelm, target);
        printf("%f		%f\n", target, x[idx]);
        target /= 10.0;
    }
}

void ModDemodMath::CcdfCalc(double *i_wave, double *q_wave, unsigned long nelm, double *x, double *y)
{
    unsigned long i;
    double        envelope_value = 0;
    double        accum          = 0;

    for (i = 0; i < nelm; i++)
    {
        x[i] = (i_wave[i] * i_wave[i]) + (q_wave[i] * q_wave[i]);
        accum += x[i];
        y[i] = ((double)(nelm - i - 1)) / (double)nelm;
        y[i] *= 100.0;
    }
    accum /= (double)nelm;
    std::vector<double> data;
    data.resize(nelm);

    for (i = 0; i < nelm; i++)
    {
        x[i] /= accum;
        data[i] = 10.0 * log10(x[i]);
    }

    std::sort(data.begin(), data.end());

    for (i = 0; i < nelm; i++)
        x[i] = data[i];
}

ParabolInterpResultsM ModDemodMath::ParabolicPeakInterpolation(const FloatM &magAtPeakMinusOne, const FloatM &magAtPeak,
                                                               const FloatM &magAtPeakPlusOne)
{
    ParabolInterpResultsM results;

    results.PeakLocation =
        (magAtPeakPlusOne - magAtPeakMinusOne) / (2 * (2 * magAtPeak - magAtPeakPlusOne - magAtPeakMinusOne));
    results.PeakMagnitude    = magAtPeak - 0.25 * (magAtPeakMinusOne - magAtPeakPlusOne) * results.PeakLocation;
    results.ParabolCurvature = 0.5 * (magAtPeakMinusOne - 2 * magAtPeak + magAtPeakPlusOne);

    return (results);
}
ParabolInterpResultsS ModDemodMath::ParabolicPeakInterpolation(const FloatS &magAtPeakMinusOne, const FloatS &magAtPeak,
                                                               const FloatS &magAtPeakPlusOne)
{
    ParabolInterpResultsS results;

    results.PeakLocation =
        (magAtPeakPlusOne - magAtPeakMinusOne) / (2 * (2 * magAtPeak - magAtPeakPlusOne - magAtPeakMinusOne));
    results.PeakMagnitude    = magAtPeak - 0.25 * (magAtPeakMinusOne - magAtPeakPlusOne) * results.PeakLocation;
    results.ParabolCurvature = 0.5 * (magAtPeakMinusOne - 2 * magAtPeak + magAtPeakPlusOne);

    return (results);
}

UnsignedS ModDemodMath::FindFftSizeExclude3(const UnsignedS &value, const BoolS &allowLargerSize)
{
    unsigned two, three, five;
    two   = 2;
    three = 1;
    five  = 1;
    unsigned currentValue;
    unsigned closestValue = 0;
    unsigned compare      = value;
    if (allowLargerSize)
        compare += (value / 2);
    long diff1, diff2;

    currentValue = two;
    while (two <= compare)
    {
        three = 1;
        while ((three * two * five) <= compare)
        {

            currentValue = three * two * five;
            diff1        = currentValue - value;
            diff2        = closestValue - value;
            if (abs(diff1) < abs(diff2))
            {
                closestValue = currentValue;
            }
            five *= 5;
            // three*=3;
        }
        two *= 2;
    }
    return (closestValue);
}
UnsignedS ModDemodMath::FindFftSizeExclude5(const UnsignedS &value, const BoolS &allowLargerSize)
{
    unsigned two, three;
    two   = 2;
    three = 1;
    unsigned currentValue;
    unsigned closestValue = 0;
    unsigned compare      = value;
    if (allowLargerSize)
        compare += (value / 2);
    long diff1, diff2;

    currentValue = two;
    while (two <= compare)
    {
        three = 1;
        while ((three * two) <= compare)
        {

            currentValue = three * two;
            diff1        = currentValue - value;
            diff2        = closestValue - value;
            if (abs(diff1) < abs(diff2))
            {
                closestValue = currentValue;
            }
            three *= 3;
        }
        two *= 2;
    }
    return (closestValue);
}
SamplingParametersS ModDemodMath::CalculateUndersamplingParams(const FloatS &basebandPeriod,
                                                               const FloatS &desiredBandwidth, const FloatS &desiredIf,
                                                               const FloatS &maxFs)
{
    SamplingParametersS params;
    params.DigitizerSampleRate   = UTL_VOID;
    params.DigitizerNpoints      = UTL_VOID;
    params.SamplingRatio         = UTL_VOID;
    params.RfLoOffset            = UTL_VOID;
    params.IfBinNumber           = UTL_VOID;
    params.TotalCaptureBandwidth = UTL_VOID;

    double ifToUse = fabs(desiredIf);
    double bbFF    = 1.0 / basebandPeriod;
    int    rat     = 3;

    double totalBw = (maxFs / 2) * rat;
    if (totalBw < desiredBandwidth)
        rat = 5;

    double   digFF    = bbFF / rat;
    unsigned digN     = (unsigned)(maxFs / digFF);
    unsigned realDigN = 0;
    if (rat == 3)
        realDigN = FindFftSizeExclude3(digN, false);
    else
        realDigN = FindFftSizeExclude5(digN, false);

    printf("Real DigN = %u\n", realDigN);

    double digFs = realDigN * digFF;
    int    ifBin = BinNumberReal(ifToUse, digFs, digN);
    printf("DigFs = %f\n", digFs);
    // printf("DigN %u   RealDigN %u\n", digN, realDigN);

    // printf("Parameters = %f	%u	%i	%i\n", digFs, realDigN, rat,
    // ifBin);

    double validif = MATH.Round(ifToUse / bbFF) * bbFF;

    //	std::map<int, double> binToFreqMap;
    //	std::vector<double> validFrequencies;
    //
    //
    //	unsigned count = 0;
    //    double error = fabs(0.0 - ifToUse);
    //	double validif = 0.0;
    //	for(double freq = 0;count<=realDigN/2;count++)
    //	{
    //
    // 		ifBin = BinNumberReal(freq, digFs, realDigN);
    ////
    ////
    ////		unsigned countbefore = binToFreqMap.size();
    ////		binToFreqMap[ifBin] = freq;
    ////		if(countbefore == binToFreqMap.size())
    ////		{
    ////			//printf("%f	%i	%u	*****\n", freq, ifBin,
    /// count);
    ////			printf("Error:: INVALID SETUP!!!!\n");
    ////			break;
    ////
    ////		}//else
    ////			//printf("%f	%i	%u\n", freq, ifBin, count);
    ////
    ////		validFrequencies.push_back(freq);
    ////
    //
    //
    //        if(fabs(freq - ifToUse) < error)
    //		{
    //			error = fabs(freq - ifToUse);
    //			validif = freq;
    //
    //		}
    //
    //
    //
    //		freq+=bbFF;
    //	}
    //
    ////	binToFreqMap.clear();
    //
    //
    //	std::sort(validFrequencies.begin(), validFrequencies.end());
    //
    //	for(int i = 1;i<validFrequencies.size();i++)
    //	{
    //		if(fabs(validFrequencies[i] - ifToUse) < error)
    //		{
    //			error = fabs(validFrequencies[i] - ifToUse);
    //			validif = validFrequencies[i];
    //
    //		}
    //
    //	}

    //	printf("Parameters = %f	%u	%i	%i	%f	%f Totalbw = %f\n",
    // digFs, realDigN, rat, ifBin, validif, ifToUse, bbFF*(realDigN/2));

    params.DigitizerSampleRate = digFs;
    params.DigitizerNpoints    = realDigN;
    params.SamplingRatio       = rat;
    params.RfLoOffset          = MATH.Abs(validif);

    params.IfBinNumber           = (unsigned)(params.RfLoOffset / bbFF + 0.5);
    params.TotalCaptureBandwidth = bbFF * (realDigN / 2);

    return (params);
}
std::vector<std::string> ModDemodMath::split_string(const std::string &st)
{
    vector<string> tokens;
    size_t         comment_found   = 0;
    size_t         delimiter_found = 0;
    unsigned long  string_stop     = st.size() - 1; // This marks the last element of the string that we can use
    unsigned long  string_start    = 0;

    comment_found = st.find("//");     // Find a comment on the line
    if (comment_found == string::npos) // We didnt find a comment
    {
        // printf("            No Comment on line\n");
        string_stop = st.size();
    }
    else
    {

        string_stop = comment_found;
        //  printf("        Comment found at: %u\n", string_stop);
    }

    if (string_start == string_stop) // All comment line, just return nothing
    {
        // printf("        All Comment, returning\n");
        return (tokens);
    }
    const char *delims            = " \t\n";
    string      no_comment_string = st.substr(string_start, string_stop - string_start);
    no_comment_string += "\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims);
    while (delimiter_found != string::npos)
    {
        // printf("        start %i   stop %i   delim loc %i\n", string_start,
        // string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found - string_start));

        // printf("            token = %s\n", tokens[tokens.size()-1].c_str());

        string_start    = delimiter_found + 1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }

    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain.
    unsigned num_tokens = tokens.size();
    for (int i = 0; i < num_tokens; i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r ");
        if (delimiter_found == string::npos)
        {
            tokens.erase(tokens.begin() + i);
            i--;
            num_tokens = tokens.size();
        }
    }

    if (0)
    {
        // Debug print this stuff off
        num_tokens = tokens.size();
        for (int i = 0; i < num_tokens; i++)
        {

            printf("           new token = %s\n", tokens[i].c_str());
        }
    }
    return (tokens);
}
std::vector<std::string> ModDemodMath::split_csv_string(const std::string &st)
{
    vector<string> tokens;
    size_t         comment_found   = 0;
    size_t         delimiter_found = 0;
    unsigned long  string_stop     = st.size() - 1; // This marks the last element of the string that we can use
    unsigned long  string_start    = 0;

    string_stop                   = st.size();
    const char *delims            = ",\n";
    string      no_comment_string = st.substr(string_start, string_stop - string_start);
    no_comment_string += "\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims);
    while (delimiter_found != string::npos)
    {
        // printf("        start %i   stop %i   delim loc %i\n", string_start,
        // string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found - string_start));

        // printf("            token = %s\n", tokens[tokens.size()-1].c_str());

        string_start    = delimiter_found + 1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }

    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain.
    unsigned num_tokens = tokens.size();
    for (int i = 0; i < num_tokens; i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r ");
        if (delimiter_found == string::npos)
        {
            tokens.erase(tokens.begin() + i);
            i--;
            num_tokens = tokens.size();
        }
    }

    return (tokens);
}
void ModDemodMath::RemoveSpecialChars(std::string &datastring)
{
    size_t special_found = datastring.find_first_of("\t\n\v\f\r");
    while (special_found != string::npos)
    {
        datastring.erase(special_found, 1);
        special_found = datastring.find_first_of("\t\n\v\f\r");
    }
}

BasicRfWaveform ModDemodMath::TwoTone(const FloatS &toneSpacing, const FloatS &offsetFrequency, const FloatS &maxFs)
{
    BasicRfWaveform wave;
    FloatS          ff              = (toneSpacing / 2) / 10.0;
    FloatS          targetFs        = maxFs;
    UnsignedS       numpointsTarget = (unsigned)MATH.Round(targetFs / ff);

    // printf("target N = %u\n", numpointsTarget.GetScalarValue());

    UnsignedS realSize = FindFftSize(numpointsTarget, false);

    while (realSize % 4 != 0)
    {
        numpointsTarget -= 2;
        realSize = FindFftSize(numpointsTarget, false);
    }

    FloatS sampleRateToUse = (double)realSize * ff;
    // printf("Real Size = %u   %f\n", realSize.GetScalarValue(),
    // sampleRateToUse.GetScalarValue());

    FloatS1D cplxArray(realSize * 2, 0.0);

    UnsignedS toneBin = (unsigned)MATH.Round((toneSpacing / 2) / ff);

    cplxArray[toneBin * 2]                = 1.0;
    cplxArray[realSize * 2 - toneBin * 2] = 1.0;
    cplxArray                             = MATH.InverseComplexFFT(cplxArray);

    FloatS freqShift = MATH.Round(offsetFrequency / ff) * ff;

    FloatS1D iArray, qArray;

    FrequencyCorrect(cplxArray, sampleRateToUse, freqShift);
    DeInterleaveComplex(cplxArray, iArray, qArray);
    FloatS par;
    PeakToAverage(iArray, qArray, par);
    NormalizeToRss(iArray, qArray);

    wave.SetBaseBandArrays(iArray, qArray, sampleRateToUse, toneSpacing, par);

    return (wave);
}

void ModDemodMath::ResequenceTimeDomain(FloatM1D &timeDomainIn, FloatM1D &timeDomainOut, const UnsignedS &SamplingRatio,
                                        const UnsignedS &offsetStart)
{
    unsigned long long xs = SamplingRatio; //(unsigned long long)round(((float)timeDomainIn.GetSize()/
                                           // SamplingRatio));

    printf("XS = %llu\n", xs);

    int xsz = timeDomainIn.GetSize();

    printf("xsz = %i\n", xsz);
    timeDomainOut.Resize(xsz, SV_CONTENT_LOSE);
    std::map<unsigned long long, unsigned long long> indexmap;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        double *ia, *ea, *ei;
        double *oa, *w;

        timeDomainIn[*siterator].GetPointers(ia, ei);
        timeDomainOut[*siterator].GetPointers(oa, ea);
        unsigned long long k;
        k = offsetStart;
        for (; oa <= ea; oa++)
        {

            k %= (xsz);

            if (indexmap.count(k))
            {
                printf("ERRRRROR!!!!!!!!!!! %llu\n", k);
                return;
            }

            indexmap[k] = k;
            //  printf("K = %i\n", k);
            *oa = *(ia + k);
            k += xs;
        }
    }
}
FloatS ModDemodMath::ModuloPhaseDeg(FloatS &phase)
{ // unwraps the phase in degrees to a value between 0 and 360
    FloatS phase_unwrap;
    if (phase < 0)
        phase_unwrap = phase + MATH.Truncate(MATH.Abs(phase / 360.0)) * 360.0;
    else
        phase_unwrap = phase - MATH.Truncate(MATH.Abs(phase / 360.0)) * 360.0;

    if (MATH.Abs(phase_unwrap) > 180.0)
    {
        if (phase_unwrap > 0)
            phase_unwrap = phase_unwrap - 360.0;
        else
            phase_unwrap = phase_unwrap + 360.0;
    }
    return phase_unwrap;
}
void ModDemodMath::GenerateMultitone(FloatS1D &timeDomain, IntS1D &toneBins, const BoolS &enableSinXCorrection,
                                     const FloatS &phaseOffsetDegrees)
{ // This procedure generates a low crest
  // factor multitone.
    // min_crest_array must be properly dimensioned to even number of samples
    // prior to entering this routine

    //                      RANDOM   METHOD
    //  uses Schroeder , Newman method .
    //  Method phase(n) = -PI * k * k / N
    //                     where N = total number of tones and k varies from 2 to
    //                     N

    IntS   in_size   = timeDomain.GetSize();
    FloatS num_tones = toneBins.GetSize(); // from IntS to FloatS ::Patty
    FloatS amp       = 1.0 / MATH.Sqrt(num_tones);
    timeDomain       = 0.0;
    FloatS  x;
    FloatS  raw_phase, phase, mag;
    IntS    index;
    StringS message;
    for (int i = 0; i < num_tones; ++i)
    {
        x         = double(i * i) / num_tones;
        raw_phase = phaseOffsetDegrees - x * 180.0;
        phase     = ModuloPhaseDeg(raw_phase);
        index     = toneBins[i];
        if (index > in_size / 2)
        {
            message = " frequency exceeds Nyquist rate !!";
            message.Print();
            index = 1;
            break;
        }
        if ((enableSinXCorrection) and (index != 0))
        {
            x   = double(index) / in_size;
            mag = amp * MATH.Rad(180.0) * x / MATH.Sin(MATH.Rad(180.0) * x);
        }
        else
            mag = amp;

        if (index == 0)
            timeDomain[0] = mag;
        else
        {
            timeDomain[2 * index]     = mag * MATH.Cos(MATH.Rad(phase));
            timeDomain[2 * index + 1] = mag * MATH.Sin(MATH.Rad(phase));
        }
    }
    timeDomain = MATH.InverseFFT(timeDomain);
}

void ModDemodMath::GeneratePRBS(const IntS &seqLen2n, IntS1D &dataSequenceOut)
{
    //     --                G(x)=1+x4+x8   + = ex_or
    //-- # of elements          Polynomial            sequence length
    //--                           G(x)                  2^n-1
    //-- -------------          ------------          ---------------
    //--     2                  1+x+x2                      3
    //--     3                  1+x+x3                      7
    //--     4                  1+x+x4                      15
    //--     5                  1+x+x5                      31
    //--     6                  1+x+x6                      63
    //--     7                  1+x+x7                     127
    //--     8                  1+x2+x3+x4+x8              255
    //--     9                  1+x4+x9                    511
    //--     10                 1+x3+x10                  1023
    //--     11                 1+x2+x11                  2047
    //--     12                 1+x+x2+x10+x12            4095
    //--     13                 1+x+x2+x12+x13            8191
    //--     14                 1+x+x2+x12+x14           16383
    //--     15                 1+x+x15                  32767

    int outSize = MATH.Pow(2, seqLen2n) - 1;
    //    if(balanceSequence)
    //        outSize =  MATH.Pow(2, seqLen2n);

    printf("Len = %i\n", outSize);

    dataSequenceOut.Resize(outSize, SV_CONTENT_LOSE);
    dataSequenceOut = 0;
    IntS1D           p(seqLen2n); // register
    std::vector<int> taps;

    switch (seqLen2n)
    {
    case (2):
    case (3):
    case (4):
    case (5):
    case (6):
    case (7):
        taps.push_back(0);
        taps.push_back(seqLen2n - 1);
        break;
    case (8):
        taps.push_back(1);
        taps.push_back(2);
        taps.push_back(3);
        taps.push_back(seqLen2n - 1);
        break;
    case (9):
        taps.push_back(3);
        taps.push_back(seqLen2n - 1);
        break;
    case (10):
        taps.push_back(2);
        taps.push_back(seqLen2n - 1);
        break;
    case (11):
        taps.push_back(1);
        taps.push_back(seqLen2n - 1);
        break;
    case (12):
        taps.push_back(0);
        taps.push_back(1);
        taps.push_back(9);
        taps.push_back(seqLen2n - 1);
        break;
    case (13):
        taps.push_back(0);
        taps.push_back(1);
        taps.push_back(11);
        taps.push_back(seqLen2n - 1);
        break;
    case (14):
        taps.push_back(0);
        taps.push_back(1);
        taps.push_back(11);
        taps.push_back(seqLen2n - 1);
        break;
    case (15):
        taps.push_back(0);
        taps.push_back(seqLen2n - 1);
        break;
    default:
        fprintf(stderr, "GeneratePRBS->ERROR: Invalid 2N Length\n");
        return;
        break;
    }
    p            = 1;
    IntS nextVal = 0;

    for (int k = 0; k < outSize; k++)
    {
        dataSequenceOut[k] = p[seqLen2n - 1];
        for (int i = seqLen2n - 1; i > 0; --i)
        {
            p[i] = p[i - 1];
        }
        p[0] = nextVal;

        int sumx = 0;
        for (int x = 0; x < taps.size(); ++x)
        {
            sumx += p[taps[x]];
        }
        nextVal = sumx % 2;
    }
}
IntS ModDemodMath::BitsToInt(IntS1D &dataBits)
{
    IntS val     = 0;
    int  NumBits = dataBits.GetSize();
    for (int i = NumBits - 1; i >= 0; --i)
    {
        val += dataBits[i] * (int)MATH.Pow(2.0, FloatS((double)NumBits - i - 1));
    }

    return (val);
}

void ModDemodMath::MapQam(IntS1D &dataBitsIn, const IntS &numStates, IntS1D &cplxOut)
{
    if (!IsPowerOfTwo(numStates))
    {
        fprintf(stderr, "ModDemodMath::MapQam::ERROR-> numStates must be a power of 2\n");
        return;
    }

    int numBits       = dataBitsIn.GetSize();
    int bitsPerSymbol = (int)MATH.Round(MATH.Log((double)numStates) / MATH.Log(2.0));

    if (bitsPerSymbol % 2 != 0)
    {
        fprintf(stderr, "ModDemodMath::MapQam::ERROR->Number of bits per symbol "
                        "must be even.\n");
        return;
    }

    int numSymbols = numBits / bitsPerSymbol;

    printf("DBITS = %i\n", numBits);
    printf("States = %i\n", numStates.GetScalarValue());
    printf("Symbols = %i\n", numSymbols);

    if (numBits % bitsPerSymbol != 0)
    {

        int padSize = ceil((double)numBits / (double)bitsPerSymbol) * bitsPerSymbol;
        fprintf(stderr,
                "ModDemodMath::MapQam::Warning->Number of data bits not "
                "evenly divisible by the number of bits per symbol. "
                "Padding number of symbols to %i\n",
                padSize);

        dataBitsIn.Resize(padSize);
        numBits    = padSize;
        numSymbols = numBits / bitsPerSymbol;
    }

    cplxOut.Resize(numSymbols * 2);
    int    codeBits = (int)roundf(((double)bitsPerSymbol) / 2.0);
    int    j        = 0;
    IntS1D bitz(bitsPerSymbol);
    for (int i = 0; i < numBits; i += bitsPerSymbol)
    {

        bitz               = dataBitsIn.Slice(i, i + codeBits - 1);
        cplxOut[j * 2 + 1] = -1 * ((BitsToInt(bitz) * 2) - (int)MATH.Pow(FloatS(2), FloatS(codeBits)) + 1);

        bitz           = dataBitsIn.Slice(i + codeBits, i + codeBits + codeBits - 1);
        cplxOut[j * 2] = -1 * ((BitsToInt(bitz) * 2) - (int)MATH.Pow(FloatS(2), FloatS(codeBits)) + 1);

        j++;
    }
}

void ModDemodMath::signalAlignment(const FloatM1D &reference, const FloatM1D &capture, FloatS sampleRate, FloatM1D &outputCaptureAligned, bool debugFlag)
{
    FloatS alignmentBandwidth = 0; //will compute obw internally
    signalAlignment(reference, capture, sampleRate, alignmentBandwidth, outputCaptureAligned, debugFlag);
}

void ModDemodMath::signalAlignment(const FloatM1D &reference, const FloatM1D &capture, FloatS sampleRate, FloatS alignmentBandwidth, FloatM1D &outputCaptureAligned, bool debugFlag)
{
    IntS startSample = 0;
    IntS stopSample = capture.GetSize()-1;
    signalAlignmentSliced(reference, capture, startSample, stopSample, sampleRate, alignmentBandwidth, outputCaptureAligned, debugFlag);
}//signalAlignment()

void ModDemodMath::signalAlignmentSliced(const FloatM1D &reference, const FloatM1D &capture, IntS startSample, IntS stopSample, FloatS sampleRate, FloatM1D &outputCaptureAligned, bool debugFlag)
{
    FloatS alignmentBandwidth = 0; //will compute obw internally
    signalAlignmentSliced(reference, capture, startSample, stopSample, sampleRate, alignmentBandwidth, outputCaptureAligned, debugFlag);
}
void ModDemodMath::signalAlignmentSliced(const FloatM1D &reference, const FloatM1D &capture, IntS startSample, IntS stopSample, FloatS sampleRate, FloatS alignmentBandwidth, FloatM1D &outputCaptureAligned, bool debugFlag)
{
    IntS sliceSize = stopSample - startSample +1;
    
    if(sliceSize <= 0 || startSample < 0 || stopSample < 0){
        std::cout << "ERROR: Start and stop sample indices must be posive values. Aborting!" << std::endl; 
        return;
    }
    if(reference.GetSize() < 1 || capture.GetSize() < 1){
        std::cout << "ERROR: Invalid input arrays. Aborting!" << std::endl; 
        return;
    }

    FloatM1D inputCapture = reference;
    FloatM1D outputCapture = capture;

    if(inputCapture.GetSize() != outputCapture.GetSize()){
        // Captures must be the same size. Resizing distorted capture to match refCapture
        inputCapture.Resize(outputCapture.GetSize());
    }

    if(sliceSize > outputCapture.GetSize() || sliceSize > inputCapture.GetSize()){
        std::cout << "ERROR: Requested slice size ["<<sliceSize<<"] is larger than input array size ["<<inputCapture.GetSize()<<"]. Aborting!" << std::endl;
        return;
    }

    FloatM1D outputCaptureSliced(sliceSize);
    VP.Pick(outputCapture, startSample, 1, outputCaptureSliced, 0, 1, sliceSize);
    FloatM1D inputCaptureSliced(sliceSize);
    VP.Pick(inputCapture, startSample, 1, inputCaptureSliced, 0, 1, sliceSize);
    
    double bandwidth = alignmentBandwidth;
    if(!(alignmentBandwidth > 0.0)){
        FloatS highEdge, lowEdge;
        bandwidth = CAL_ALGORITHM::FindSignalBandEdges(reference[*ActiveSites.Begin()], sampleRate, highEdge, lowEdge);
    }
    
    FloatM estimatedDelay = CAL_ALGORITHM::findDelaySamplesAndAlign(inputCaptureSliced, outputCaptureSliced, outputCapture); 

    VP.Pick(outputCapture, startSample, 1, outputCaptureSliced, 0, 1, sliceSize); //slice time aligned
    
    CAL_ALGORITHM::correctSignalUsingDelaySLICED(inputCaptureSliced, outputCaptureSliced, sampleRate, bandwidth, outputCapture, inputCapture);
    outputCaptureAligned = outputCapture;


    if(debugFlag){
        // FloatS1D outputCompareBefore = outputCaptureAligned[SITE_1];
        // WriteFloatArray("/tmp/outputCompareBefore.txt", outputCompareBefore, Ascii);
        // FloatS1D inputCompareBefore = inputCapture[SITE_1];
        // WriteFloatArray("/tmp/inputCompareBefore.txt", inputCompareBefore, Ascii);
        FloatM1D outputCaptureNormalized = outputCaptureAligned;
        int errorArrayLength = reference.GetSize();
        outputCaptureNormalized.Resize(errorArrayLength);
        inputCapture.Resize(errorArrayLength);
        FloatM1D outputEnvelopeTemp;
        Envelope(outputCaptureNormalized, outputEnvelopeTemp);
        FloatM averageOutputTemp = MATH.Average(outputEnvelopeTemp);
        FloatM1D inputCaptureEnvelopeTemp;
        Envelope(inputCapture, inputCaptureEnvelopeTemp);
        FloatM averageInputCaptureTemp = MATH.Average(inputCaptureEnvelopeTemp);
        FloatM outputGainTemp    = averageOutputTemp/averageInputCaptureTemp;
        outputCaptureNormalized /= outputGainTemp;
        FloatM1D errorAlignmentRaw(errorArrayLength);
        errorAlignmentRaw = outputCaptureNormalized - inputCapture; 
        FloatM1D errorAlignmentRMS(errorArrayLength/2);
        FloatM1D errorAlignmentI(errorArrayLength/2);
        FloatM1D errorAlignmentQ(errorArrayLength/2);
        FloatM errorAlignmentRMSSum = 0;
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator){
            errorAlignmentRMSSum[*siterator] = 0;
            for(size_t i=0; i<errorAlignmentRMS.GetSize(); i++){
                errorAlignmentRMS[*siterator][i] = std::sqrt((errorAlignmentRaw[*siterator][i+i]*errorAlignmentRaw[*siterator][i+i]) + (errorAlignmentRaw[*siterator][i+i+1]*errorAlignmentRaw[*siterator][i+i+1]));
                errorAlignmentRMSSum[*siterator] += errorAlignmentRMS[*siterator][i];

                errorAlignmentI[*siterator][i] = errorAlignmentRaw[*siterator][i+i];
                errorAlignmentQ[*siterator][i] = errorAlignmentRaw[*siterator][i+i+1];
            }
        }
        std::cout<<"Slice size (cplx) "<<sliceSize/2<<" outputGainTemp "<<outputGainTemp<<" errorAlignmentRMSSum[*ActiveSites.Begin()]--SLICED "<<errorAlignmentRMSSum[*ActiveSites.Begin()]<<" RMSaverage--SLICED "<<errorAlignmentRMSSum[*ActiveSites.Begin()]/errorAlignmentRMS.GetSize()<<" estimatedDelay[SITE_1] "<<estimatedDelay[SITE_1]<< " OR "<< (double)((outputCapture.GetSize()/2.0)-1.0) - (double)(estimatedDelay[SITE_1])<<std::endl;
        // FloatS1D outputCompare = outputCaptureNormalized[SITE_1];
        // WriteFloatArray("/tmp/outputIQCompareAfter.txt", outputCompare, Ascii);
        // FloatS1D inputCompare = inputCapture[SITE_1];
        // WriteFloatArray("/tmp/inputIQCompareAfter.txt", inputCompare, Ascii);
    }// debugFlag

}//signalAlignmentSliced()


    }; // namespace APPS
};     // namespace UTL         
