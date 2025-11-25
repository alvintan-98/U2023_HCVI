///////////////////////////////////////////////////////////////////
//Name:          ModDemodMath.cpp
//Purpose:       Modulation/Demodulation Math Support Functions
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Nov 17, 2011   Created
///////////////////////////////////////////////////////////////////
#include "ModDemodMath.h"
#include <string>
#include <sstream>
#include "math.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace std;

static double HalfBandTapsHawk[83]={    0.00000381469727 ,0.00000000000000 ,-0.00001144409180 ,0.00000000000000 ,0.00002670288086 ,
                                        0.00000000000000 ,-0.00006484985352 ,0.00000000000000 ,0.00013351440430 ,0.00000000000000 ,
                                        -0.00025558471680 ,0.00000000000000 ,0.00046539306641 ,0.00000000000000 ,-0.00080108642578 ,
                                        0.00000000000000 ,0.00131988525391 ,0.00000000000000 ,-0.00209045410156 ,0.00000000000000 ,
                                        0.00320053100586 ,0.00000000000000 ,-0.00475311279297 ,0.00000000000000 ,0.00689697265625 ,
                                        0.00000000000000 ,-0.00981521606445 ,0.00000000000000 ,0.01377868652344 ,0.00000000000000 ,
                                        -0.01921844482422 ,0.00000000000000 ,0.02692794799805 ,0.00000000000000 ,-0.03858566284180 ,
                                        0.00000000000000 ,0.05855941772461 ,0.00000000000000 ,-0.10296249389648 ,0.00000000000000 ,
                                        0.31724929809570 ,0.49999618530273 ,0.31724929809570 ,0.00000000000000 ,-0.10296249389648 ,
                                        0.00000000000000 ,0.05855941772461 ,0.00000000000000 ,-0.03858566284180 ,0.00000000000000 ,
                                        0.02692794799805 ,0.00000000000000 ,-0.01921844482422 ,0.00000000000000 ,0.01377868652344 ,
                                        0.00000000000000 ,-0.00981521606445 ,0.00000000000000 ,0.00689697265625 ,0.00000000000000 ,
                                        -0.00475311279297 ,0.00000000000000 ,0.00320053100586 ,0.00000000000000 ,-0.00209045410156 ,
                                        0.00000000000000 ,0.00131988525391 ,0.00000000000000 ,-0.00080108642578 ,0.00000000000000 ,
                                        0.00046539306641 ,0.00000000000000 ,-0.00025558471680 ,0.00000000000000 ,0.00013351440430 ,
                                        0.00000000000000 ,-0.00006484985352 ,0.00000000000000 ,0.00002670288086 ,0.00000000000000 ,
                                        -0.00001144409180 ,0.00000000000000 ,0.00000381469727 };

ModDemodMath MD_MATH;




ModDemodMath::ModDemodMath()
{

     
    MD_PI = MATH.Rad(FloatS(180.0));
    MD_TWO_PI = MD_PI*2;
    
    
   
    
    
//  BuildFilters();

//static double HalfBandFilter2[91]={ 0.00000037959549458579046, 0.0, -0.00000188522690883739790, 0.0, 0.00000631679768280781290, 0.0, -0.00001714568296516642800, 0.0, 0.00004050729752353704100, 0.0,
//                            -0.00008643726393636634600, 0.0, 0.00017034233427409484000, 0.0, -0.00031463709181725057000, 0.0, 0.00055046205266483207000, 0.0, -0.00091941310830671234000, 0.0,
//                             0.00147528815618265230000, 0.0, -0.00228602729667391020000, 0.0, 0.00343635004966377860000, 0.0, -0.00503220393585753630000, 0.0, 0.00720930876234452710000, 0.0,
//                            -0.01015052028315289300000, 0.0, 0.01412236138825386600000, 0.0, -0.01955568705667870600000, 0.0, 0.02723910221711597900000, 0.0, -0.03884955161833382500000, 0.0,
//                             0.05876127990600849000000, 0.0, -0.10309241345022993000000, 0.0, 0.31729425159500324000000, 0.50000000000000000000000, 0.31729425159500324000000, 0.0, -0.10309241345022993000000, 0.0,
//                             0.05876127990600849000000, 0.0, -0.03884955161833382500000, 0.0, 0.02723910221711597900000, 0.0, -0.01955568705667870600000, 0.0, 0.01412236138825386600000, 0.0,
//                            -0.01015052028315289300000, 0.0, 0.00720930876234452710000, 0.0, -0.00503220393585753630000, 0.0, 0.00343635004966377860000, 0.0, -0.00228602729667391020000, 0.0,
//                             0.00147528815618265230000, 0.0, -0.00091941310830671234000, 0.0, 0.00055046205266483207000, 0.0, -0.00031463709181725057000, 0.0, 0.00017034233427409484000, 0.0,
//                            -0.00008643726393636634600, 0.0, 0.00004050729752353704100, 0.0, -0.00001714568296516642800, 0.0, 0.00000631679768280781290, 0.0, -0.00000188522690883739790, 0.0, 0.00000037959549458579046};
//


}
ModDemodMath::~ModDemodMath()
{

    

}
int ModDemodMath::GetFloatArray(StringS file_path, FileBinaryFormat data_format, FloatS1D& data)
{
    IntS status = MD_STS_OK;
    if(data_format != Ascii)
    {
        IntS FileHandle = IO.Open (file_path, "r");
        if(FileHandle==0)
        {
            std::string filename;
            filename = (std::string)file_path;
            fprintf(stderr, "ERROR! Unable To Open File %s\n", filename.c_str());
            return(MD_FILE_READ_ERROR);
        }
        ConvertFromS conversion_type = NO_CONVERT;

        switch(data_format)
        {
        case(BigEndianSingle):
            conversion_type = BIG_ENDIAN_FLOAT;
            break;
        case(LittleEndianDouble):
            conversion_type = NO_CONVERT;
            break;
        case(BigEndianDouble):
            conversion_type = BIG_ENDIAN_DOUBLE;
            break;
        default:
            conversion_type = NO_CONVERT;
            break;
        }


        status = IO.Read (FileHandle,data, conversion_type);
        IO.Close(FileHandle);
    } else   //Do the ascii case
    {




    }



    return(MD_STS_OK);
}
 int ModDemodMath::WriteFloatArray(const StringS& file_path, const FileBinaryFormat& data_format, const FloatS1D& data) {
// -----------------------------------------------------------------------------------------------------------------------

    IntS    status = MD_STS_OK;
    
    std::string     filestring  = (std::string) file_path;
    FILE            *thefile    = NULL;
    if(data_format != Ascii) {

        thefile         = fopen (filestring.c_str(), "wb");

        if(!thefile) {
            fprintf ( stderr, "ERROR! Unable To Open File %s\n", filestring.c_str() );
            return  (MD_FILE_READ_ERROR);
        }

        unsigned long   data_size = data.GetSize();
        unsigned long   idx       = 0;
        float           temp, tempswap;
        double           tempd, tempswapd;

        switch(data_format) {
        case(BigEndianSingle):  //Cadence
            for(idx=0; idx<data_size; idx++) {
                temp        = (float)data[idx];
                tempswap    = byteswapper_float (temp);
                fwrite (&tempswap, 1, sizeof(tempswap), thefile);
            }
            break;
        case(LittleEndianSingle):    
           for(idx=0; idx<data_size; idx++) {
               temp        = (float)data[idx];
               fwrite (&temp, 1, sizeof(temp), thefile);
           }
             break;
        case(LittleEndianDouble):
            for(idx=0; idx<data_size; idx++) {
                tempd       = data[idx];
                fwrite(&tempd, 1, sizeof(tempd), thefile);
            }
            break;
        case(BigEndianDouble):
            for(idx=0; idx<data_size; idx++) {
                tempd       =  data[idx];
                tempswapd   = byteswapper_double(tempd);
                fwrite(&tempswapd, 1, sizeof(tempswapd), thefile);
            }
            break;
        default:
            break;
        }

        fclose(thefile);

        // StringS     message = "# O'K -- Wrote data to  BINARY file "+ file_path;
        // message.Print();

    } else   //Do the ascii case
    {
        thefile         = fopen (filestring.c_str(), "w");
        if(!thefile) {
            fprintf ( stderr, "ERROR! Unable To Open File %s\n", filestring.c_str() );
            return  (MD_FILE_READ_ERROR);
        }

        unsigned long   data_size = data.GetSize();
        unsigned long   idx       = 0;
  
        for(idx=0; idx<data_size; idx++) {
            if(data_format ==Ascii){fprintf(thefile, "%5.19e\n", data[idx]);}
           // if(data_format ==AsciiCsv){fprintf(thefile, "5.19e,",data[idx]);}
        }      
        fclose(thefile);
    }

    return(MD_STS_OK);
}


void ModDemodMath::NormalizeToRss(FloatS1D& i_ary, FloatS1D& q_ary)
{
    FloatS peak;

    peak =MATH.Max( MATH.Sqrt((i_ary*i_ary) + (q_ary*q_ary)));

    i_ary = i_ary/peak;
    q_ary = q_ary/peak;


}
void ModDemodMath::QuadraturePhaseCorrection(FloatS1D& i_ary, FloatS1D& q_ary, FloatS phasedeg)
{
    i_ary = i_ary - q_ary*MATH.Sin(MATH.Rad(phasedeg));
    q_ary = q_ary*MATH.Cos(MATH.Rad(phasedeg));
}
void ModDemodMath::InterleaveComplex(const FloatS1D& i_ary, const FloatS1D& q_ary, FloatS1D& cplx_ary)
{
    UnsignedS real_size = i_ary.GetSize();
    if(cplx_ary.GetSize() != real_size*2)
        cplx_ary.Resize(real_size*2);

    VP.Pick(i_ary, 0, 1, cplx_ary, 0, 2, real_size);
    VP.Pick(q_ary, 0, 1, cplx_ary, 1, 2, real_size);

}

void ModDemodMath::DeInterleaveComplex(const FloatS1D& cplx_ary, FloatS1D& i_ary, FloatS1D& q_ary)
{
    UnsignedS cplx_size = cplx_ary.GetSize();
    if(i_ary.GetSize() != cplx_size/2)
        i_ary.Resize(cplx_size/2);
    if(q_ary.GetSize() != cplx_size/2)
        q_ary.Resize(cplx_size/2);

    VP.Pick(cplx_ary, 0, 2, i_ary, 0, 1, cplx_size/2);
    VP.Pick(cplx_ary, 1, 2, q_ary, 0, 1, cplx_size/2);


}
void ModDemodMath::Envelope(const FloatS1D& cplx_in, FloatS1D& envelope_out)
{
    //SEE SPR 139256. VP.Mgsq overruns its output array by 1
    //if(cplx_in.GetSize()/2   != envelope_out.GetSize() )  //SPR
    if(cplx_in.GetSize()/2 + 1 != envelope_out.GetSize() )
        envelope_out.Resize(cplx_in.GetSize()/2 +1);
    //envelope_out.Resize(cplx_in.GetSize()/2 +1);      //SPR
//printf("Size Envelope Out = %u\n", envelope_out.GetSize());
    //VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize());
    VP.Mgsq(cplx_in, 1, envelope_out, 0, envelope_out.GetSize()-1);
    envelope_out.Resize(envelope_out.GetSize()-1, SV_CONTENT_KEEP);  //SPR
    envelope_out = MATH.Sqrt(envelope_out);


}
void ModDemodMath::PhaseProfile(const FloatS1D& cplx_in, PhaseFormatS format, FloatS1D& phase_out)
{
    if(phase_out.GetSize() != cplx_in.GetSize()/2)
        phase_out.Resize(cplx_in.GetSize()/2);

    UnsignedS size = phase_out.GetSize();
    FloatS pi_loc = MATH.Rad(FloatS(180.0));
    FloatS1D i_ary(size), q_ary(size), phase_wrapped(size);

    DeInterleaveComplex(cplx_in, i_ary, q_ary);
    VP.ATan2(q_ary, 1, i_ary,1, phase_wrapped, 1, size);
    VP.PhaseUnwrapRad(pi_loc, phase_wrapped , 1, phase_out, 1, size);

    if(format == PHASE_DEG)
        phase_out = MATH.Deg(phase_out);

}
//Box-Muller method
void ModDemodMath::GaussianNoise(const FloatS& mean, const FloatS& sigma, FloatS1D& noise_array)
{
    UnsignedS nelm = noise_array.GetSize();
    UnsignedS i;
    FloatS uniform1, uniform2, gauss, powr;
    MATH.Randomize(0);
    for(i=0; i<nelm; ++i)
    {
        do {
            uniform1 =2.0* MATH.Rnd();
            uniform2 = 2.0*MATH.Rnd();
            uniform1 -=1.0;
            uniform2 -=1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while(powr>=1.0);
        powr = MATH.Sqrt((-2.0*MATH.Log(powr))/powr);
        gauss = uniform1*powr;
        noise_array[i] = gauss*sigma + mean;


    }



}
IntS ModDemodMath::BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
    FloatS Nyquist = sample_rate/2.0;
    FloatS Fourier = sample_rate/FloatS((double)num_samples);
    FloatS aliasfreq;
    IntS NyquistBand = IntS((int)(MATH.Abs(signal_freq)/Nyquist));
    if((NyquistBand % 2) == 0)
        aliasfreq = MATH.Abs(signal_freq)-(FloatS((double)NyquistBand)*Nyquist);
    else
        aliasfreq = (FloatS((double)NyquistBand +1)*Nyquist)-MATH.Abs(signal_freq);

    return(MATH.Round(aliasfreq/Fourier));
}


//////////////////////////////////////////////////
// Private stuff goes down here
/////////////////////////////////////////////////
float  ModDemodMath::byteswapper_float(float data)
{
    union {
        float f_data;
        unsigned char MyByte[sizeof(float)];
    } indata, outdata;

    indata.f_data = data;
    outdata.MyByte[3] = indata.MyByte[0];
    outdata.MyByte[2] = indata.MyByte[1];
    outdata.MyByte[1] = indata.MyByte[2];
    outdata.MyByte[0] = indata.MyByte[3];
    return(outdata.f_data);

}
double  ModDemodMath::byteswapper_double(double data)
{
    union {
        double f_data;
        unsigned char MyByte[sizeof(double)];
    } indata, outdata;

    indata.f_data = data;
    outdata.MyByte[7] = indata.MyByte[0];
    outdata.MyByte[6] = indata.MyByte[1];
    outdata.MyByte[5] = indata.MyByte[2];
    outdata.MyByte[4] = indata.MyByte[3];
    outdata.MyByte[3] = indata.MyByte[4];
    outdata.MyByte[2] = indata.MyByte[5];
    outdata.MyByte[1] = indata.MyByte[6];
    outdata.MyByte[0] = indata.MyByte[7];
    return(outdata.f_data);

}
std::vector<std::string> ModDemodMath::split_pn(const std::string &st )
{ 
    std::vector<std::string> tokens;
    size_t comment_found = 0;
    size_t delimiter_found = 0;
    unsigned long string_stop =st.size()-1; //This marks the last element of the string that we can use
    unsigned long string_start =0;
    
    comment_found = st.find("//");  //Find a comment on the line
    if(comment_found == std::string::npos)    //We didnt find a comment
    {
       // printf("            No Comment on line\n");
        string_stop = st.size(); 
    }
    else
    {
       
        string_stop = comment_found;
        //  printf("        Comment found at: %u\n", string_stop);
    }
    
    if(string_start == string_stop) //All comment line, just return nothing
    {
        //printf("        All Comment, returning\n");
        return(tokens);  
    }
    const char* delims = "- \t\n";
    std::string no_comment_string = st.substr(string_start, string_stop-string_start);
    no_comment_string+="\n";
   // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims );    
    while(delimiter_found != std::string::npos)
    {
       // printf("        start %i   stop %i   delim loc %i\n", string_start, string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found-string_start));
        
       // printf("            token = %s\n", tokens[tokens.size()-1].c_str());
        
        string_start =  delimiter_found  +1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    
    }
    
    
    //Remove whitespace from the tokens vector
    //Any token that is entirely whitespace gets removed
    //Whitespace from individual tokens remain. 
    unsigned num_tokens = tokens.size();
    for(int i = 0;i<num_tokens;i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r " );    
        if(delimiter_found == std::string::npos)
        {
            tokens.erase (tokens.begin()+i);
            i--;
            num_tokens = tokens.size();
        }  
    }
    
    
    if(0)
    {
        //Debug print this stuff off
        num_tokens = tokens.size();
        for(int i = 0;i<num_tokens;i++)
        {
      
        printf("           new token = %s\n", tokens[i].c_str());
        
        }
    }
    return(tokens);
}
int ModDemodMath::string_to_int(const std::string &string_val)
{
    return((int)string_to_long_int(string_val.c_str()));

}

long int ModDemodMath::string_to_long_int(const char *string_val)
{

    unsigned text_length;
    const  char *entry_string;
    char *entry_string_loc=NULL;	//going to create a copy so I can modify it

    char *end_of_number=NULL;
    long int int_value=0;

    text_length = strlen(string_val);
    //JAMES_PRINT_STUFF printf("The length is %u\n", text_length);
    entry_string_loc = (char*)malloc(text_length + 1);//1 more for term
    if(entry_string_loc == NULL)
    {
        printf("Error allocating freq_string_loc\n");
        return(0);
    }
    memcpy(entry_string_loc, string_val, text_length*sizeof(char));
    entry_string_loc[text_length] = '\0';

    int_value=strtol(entry_string_loc, &end_of_number, 10); //base 10 entries only
    //JAMES_PRINT_STUFF printf("Entry is %li\n", int_value);



    free(entry_string_loc);
    return(int_value);

}

void ModDemodMath::LeastSquaresFit(const FloatS1D &y_values, const FloatS1D &x_values, FloatS &slope, FloatS &intercept)
{
    unsigned long size = y_values.GetSize();
    if(size!=x_values.GetSize())
    {
        fprintf(stderr, "LeastSquaresFit:: Error, Y and X arrays must have the same length!\n");
        return;
    }

    FloatS sum_x=0;
    FloatS sum_x_squared = 0;
    FloatS sum_xy = 0;
    FloatS sum_y = 0;

    FloatS D;
    sum_x = MATH.Sum(x_values);
    sum_y = MATH.Sum(y_values);
    sum_xy = MATH.Sum(x_values*y_values);
    sum_x_squared = MATH.SumOfSquares(x_values);

    D = FloatS(size)*sum_x_squared - sum_x*sum_x;

    slope = (FloatS(size)*sum_xy - sum_x*sum_y)/D;
    intercept = (sum_y * sum_x_squared - sum_x * sum_xy) /D;



}
bool ModDemodMath::IsPowerOfTwo(const unsigned& value)
{
    unsigned valuLoc = value;
    unsigned bits = sizeof(valuLoc)*8;
   
    unsigned num = 0;
    for(int i = 0;i<bits;i++)
    {         
        num+=(valuLoc&1);       
        if(num>1)
            return(false);
        valuLoc>>=1;
    }
    return(true);

}
double ModDemodMath::PolyValue(const std::vector<double> &coefficients, const double &xValue)
{
    double result = 0;
    
    if(coefficients.size()>0)
    {
        result+=coefficients[0];
        if(coefficients.size()>1)
        {
            for(int i = 0;i<coefficients.size()-1;i++)
            {
                result+=pow(xValue, (double)i+1)*coefficients[i+1];
            }
        }
    }else
    {
        fprintf(stderr, "Error:ModDemodMath::PolyValue -> coefficients array is empty!\n");
    }
    return(result);
    



}
             


