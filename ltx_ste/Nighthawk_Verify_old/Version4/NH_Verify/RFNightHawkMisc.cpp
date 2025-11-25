#include    "NhSource.h"

StringS     nh_misc_comment         = "NightHawk_Simple_Source";

NhMiscRF NHMISCRF;

NhMiscRF::NhMiscRF()
{
}

NhMiscRF::~NhMiscRF()
{
}
void    NhMiscRF::SaveDataFile        ( StringS1D NhDetails, StringM1D MainFile , StringS IdealFile, StringS FileName )
{

    UnsignedS           number_plots   = MainFile.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

//      new_plots[0]        = "plot   <"+IdealFile+"< using 1:2 with lines;";
        new_plots[0]        = "plot   <"+IdealFile+"< using 1 with lines;";
        for ( int plot_num = 1 ; plot_num <  number_plots; plot_num++)
        {
//          new_plots[plot_num]        = "replot <"+MainFile[*s1][plot_num-1]+"< using 1:2 with lines;";
            new_plots[plot_num]        = "replot <"+MainFile[*s1][plot_num-1]+"< using 1 with lines;";
        }

        printf("\n");
            
        FILE *datafile = NULL;
        std::string filename = std::string(FileName);
        filename+="_Port"+CONV.UnsignedToString(UnsignedS(*s1));
        filename+=".txt";
               
        datafile = fopen(filename.c_str(), "w");
        if(!datafile)
        {
            fprintf(stderr, "ERROR WRITING FILE!\n");
        }    

        fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
        fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
        fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
        fprintf(datafile, "Port :                "+CONV.UnsignedToString(UnsignedS(*s1))+"\n");
        fprintf(datafile, "\n");

        for ( int plot_num = 0 ; plot_num <  number_plots; plot_num++)
        {
            fprintf(datafile, new_plots[plot_num]+"\n");
        }

        fclose(datafile);
    }
}


void    NhMiscRF::SaveMeasDataFile        ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , StringS FileName )
{
 
    UnsignedS           number_plots   = FreqData.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

        printf("\n");
            
        FILE *datafile = NULL;
        std::string filename = std::string(FileName);
        filename+="_Port"+CONV.UnsignedToString(UnsignedS(*s1));
        filename+=".txt";
               
        datafile = fopen(filename.c_str(), "w");
        if(!datafile)
        {
            fprintf(stderr, "ERROR WRITING FILE!\n");
        }    

        fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
        fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
        fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
        fprintf(datafile, "Port :                "+CONV.UnsignedToString(UnsignedS(*s1))+"\n");
        fprintf(datafile, "\n");

        for ( int plot_num = 0 ; plot_num <  number_plots-1; plot_num++)
        {
            fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm   MsrPwrMeter %7.3f dBm  MeasError  %7.3f dB \n", int(plot_num), int(*s1),  double(FreqData[*s1][plot_num]/1.0MHz), double(IdealData[*s1][plot_num]), double(MeasData1[*s1][plot_num]), double(MeasDataErr1[*s1][plot_num]));
        }

        fclose(datafile);
    }
}

void    NhMiscRF::SaveMeasDataFile1        ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1,  FloatM1D MeasVData1 , StringS FileName )
{
 
    UnsignedS           number_plots   = FreqData.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    for ( SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1)
    {

        printf("\n");
            
        FILE *datafile = NULL;
        std::string filename = std::string(FileName);
        filename+="_Port"+CONV.UnsignedToString(UnsignedS(*s1));
        filename+=".txt";
               
        datafile = fopen(filename.c_str(), "w");
        if(!datafile)
        {
            fprintf(stderr, "ERROR WRITING FILE!\n");
        }    

        fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
        fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
        fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
        fprintf(datafile, "Port :                "+CONV.UnsignedToString(UnsignedS(*s1))+"\n");
        fprintf(datafile, "\n");

        for ( int plot_num = 0 ; plot_num <  number_plots-1; plot_num++)
        {
            fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm   MsrPwrMeter %7.3f dBm  MeasError  %7.3f dB   MeasVData1  %7.3f V \n", int(plot_num), int(*s1),  double(FreqData[*s1][plot_num]/1.0MHz), double(IdealData[*s1][plot_num]), double(MeasData1[*s1][plot_num]), double(MeasDataErr1[*s1][plot_num]), double(MeasVData1[*s1][plot_num]));
        }

        fclose(datafile);
    }
}


void    NhMiscRF::SaveMeasDataFile2       ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , StringS FileName )
{
 
    UnsignedS           number_plots   = FreqData.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = std::string(FileName);
    filename+="_AllPorts";
    filename+=".txt";
               
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
    fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
    fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
    fprintf(datafile, "Ports:                4\n");
    fprintf(datafile, "\n");
    
    for ( int plot_num = 0 ; plot_num <  number_plots-1; plot_num++)
    {
        fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm   MsrPwrMeter  %7.3f %7.3f %7.3f %7.3f dBm  MeasError  %7.3f %7.3f %7.3f %7.3f dB \n", int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]), double(MeasData1[SITE_1][plot_num]), double(MeasData1[SITE_2][plot_num]), double(MeasData1[SITE_3][plot_num]), double(MeasData1[SITE_4][plot_num]), double(MeasDataErr1[SITE_1][plot_num]), double(MeasDataErr1[SITE_2][plot_num]), double(MeasDataErr1[SITE_3][plot_num]), double(MeasDataErr1[SITE_4][plot_num]));
    }

    fclose(datafile);
}


void    NhMiscRF::SaveMeasDataFile3       ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , FloatM1D MeasDataAll_u, FloatM1D MeasDataAll_c, FloatM1D MeasDataAll_l, FloatM1D MeasDataAll_cs, FloatM1D MeasDataAll_cc, FloatM2D TempData1, StringS FileName )
{
 
    UnsignedS           number_plots   = FreqData.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = std::string(FileName);
    filename+="_AllPorts";
    filename+=".txt";
               
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
    fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
    fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
    fprintf(datafile, "Ports:                4\n");
    fprintf(datafile, "\n");
    
    for ( int plot_num = 0 ; plot_num <  number_plots-1; plot_num++)
    {
        fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm " , int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]) );
        fprintf(datafile, "MsrNH_DDC  %7.3f %7.3f dBm ",    double(MeasData1[SITE_1][plot_num]),    double(MeasData1[SITE_2][plot_num]));  
        fprintf(datafile, "MeasError  %7.3f %7.3f dB ",     double(MeasDataErr1[SITE_1][plot_num]), double(MeasDataErr1[SITE_2][plot_num]) );  
        fprintf(datafile, "MeasUSB   %7.3f %7.3f dB ",     double(MeasDataAll_u[SITE_1][plot_num]), double(MeasDataAll_u[SITE_2][plot_num]) );  
        fprintf(datafile, "MeasCAR   %7.3f %7.3f dB ",     double(MeasDataAll_c[SITE_1][plot_num]), double(MeasDataAll_c[SITE_2][plot_num]) );  
        fprintf(datafile, "MeasLSB   %7.3f %7.3f dB ",     double(MeasDataAll_l[SITE_1][plot_num]), double(MeasDataAll_l[SITE_2][plot_num]) );  
        fprintf(datafile, "MeasCS    %7.3f %7.3f dB ",     double(MeasDataAll_cs[SITE_1][plot_num]), double(MeasDataAll_cs[SITE_2][plot_num]) );  
        fprintf(datafile, "MeasSS    %7.3f %7.3f dB ",     double(MeasDataAll_cc[SITE_1][plot_num]), double(MeasDataAll_cc[SITE_2][plot_num]) );  
        fprintf(datafile, "TempSrc   %7.3f %7.3f C ",       double(TempData1[SITE_1][0][plot_num]), double(TempData1[SITE_2][0][plot_num]) );
        fprintf(datafile, "TempSynL  %7.3f %7.3f C ",       double(TempData1[SITE_1][1][plot_num]), double(TempData1[SITE_2][1][plot_num]) );
        fprintf(datafile, "TempSrcS  %7.3f %7.3f C ",       double(TempData1[SITE_1][2][plot_num]), double(TempData1[SITE_2][2][plot_num]) );
        fprintf(datafile, "TempSrcM  %7.3f %7.3f C ",       double(TempData1[SITE_1][3][plot_num]), double(TempData1[SITE_2][3][plot_num]) );
        fprintf(datafile, "TempMBOut %7.3f %7.3f C ",       double(TempData1[SITE_1][4][plot_num]), double(TempData1[SITE_2][4][plot_num]) );
        fprintf(datafile, "TempMBIn  %7.3f %7.3f C \n",     double(TempData1[SITE_1][5][plot_num]), double(TempData1[SITE_2][5][plot_num]) );
     // fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm   MsrPwrMeter  %7.3f %7.3f %7.3f %7.3f dBm  MeasError  %7.3f %7.3f %7.3f %7.3f dB  Temp  %7.3f %7.3f %7.3f %7.3f C \n", int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]), double(MeasData1[SITE_1][plot_num]), double(MeasData1[SITE_2][plot_num]), double(MeasData1[SITE_3][plot_num]), double(MeasData1[SITE_4][plot_num]), double(MeasDataErr1[SITE_1][plot_num]), double(MeasDataErr1[SITE_2][plot_num]), double(MeasDataErr1[SITE_3][plot_num]), double(MeasDataErr1[SITE_4][plot_num]), double(TempData1[SITE_1][0][plot_num]), double(TempData1[SITE_1][1][plot_num]), double(TempData1[SITE_1][2][plot_num]), double(TempData1[SITE_1][3][plot_num]) );
    }

    fclose(datafile);
}

void    NhMiscRF::SaveMeasDataFile4       ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , FloatM1D IdealVData, FloatM1D MeasVData1,  FloatM1D MeasDataVErr1 ,  FloatM1D MeasDCVData ,  StringS FileName )
{
 
    UnsignedS           number_plots   = FreqData.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = std::string(FileName);
    filename+="_AllPorts";
    filename+=".txt";
               
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
    fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
    fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
    fprintf(datafile, "Ports:                4\n");
    fprintf(datafile, "\n");
    
    for ( int plot_num = 0 ; plot_num <  number_plots-1; plot_num++)
    {
        fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm " , int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]) );
        fprintf(datafile, "MsrMeter  %7.3f %7.3f %7.3f %7.3f dBm ",     double(MeasData1[SITE_1][plot_num]),                double(MeasData1[SITE_2][plot_num]),                double(MeasData1[SITE_3][plot_num]),                double(MeasData1[SITE_4][plot_num]));
        fprintf(datafile, "MeasError  %7.3f %7.3f %7.3f %7.3f dB ",     double(MeasDataErr1[SITE_1][plot_num]),             double(MeasDataErr1[SITE_2][plot_num]),             double(MeasDataErr1[SITE_3][plot_num]),             double(MeasDataErr1[SITE_4][plot_num]));
        fprintf(datafile, "idealV  %8.4f V ",                           double(IdealVData[SITE_1][plot_num]));
        fprintf(datafile, "MsrVMeter  %8.4f %8.4f %8.4f %8.4f V ",      double(MeasVData1[SITE_1][plot_num]),               double(MeasVData1[SITE_2][plot_num]),               double(MeasVData1[SITE_3][plot_num]),               double(MeasVData1[SITE_4][plot_num]));
        fprintf(datafile, "MeasVError  %8.4f %8.4f %8.4f %8.4f mV ",    double((MeasDataVErr1[SITE_1][plot_num])*1000.0),   double((MeasDataVErr1[SITE_2][plot_num])*1000.0),   double((MeasDataVErr1[SITE_3][plot_num])*1000.0),   double((MeasDataVErr1[SITE_4][plot_num])*1000.0));
        fprintf(datafile, "DcOffset  %8.4f %8.4f %8.4f %8.4f mV \n",    double((MeasDCVData[SITE_1][plot_num])*1000.0),     double((MeasDCVData[SITE_2][plot_num])*1000.0),     double((MeasDCVData[SITE_3][plot_num])*1000.0),     double((MeasDCVData[SITE_4][plot_num])*1000.0));
    }

    fclose(datafile);
}

void    NhMiscRF::SaveMeasDataFile4_2       ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 , FloatM1D IdealVData, FloatM1D MeasVData1,  FloatM1D MeasDataVErr1 ,  FloatM1D MeasDCVData ,  StringS FileName )
{
 
    UnsignedS           number_plots   = FreqData.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = std::string(FileName);
    filename+="_AllPorts";
    filename+=".txt";
               
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
    fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
    fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
    fprintf(datafile, "Ports:                2\n");
    fprintf(datafile, "\n");
    
    for ( int plot_num = 0 ; plot_num <  number_plots-1; plot_num++)
    {
        fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm " , int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]) );
        fprintf(datafile, "MsrMeter  %7.3f %7.3f dBm ",     double(MeasData1[SITE_1][plot_num]),                double(MeasData1[SITE_2][plot_num]));
        fprintf(datafile, "MeasError  %7.3f %7.3f dB ",     double(MeasDataErr1[SITE_1][plot_num]),             double(MeasDataErr1[SITE_2][plot_num]));
        fprintf(datafile, "idealV  %8.4f V ",               double(IdealVData[SITE_1][plot_num]));
        fprintf(datafile, "MsrVMeter  %8.4f %8.4f V ",      double(MeasVData1[SITE_1][plot_num]),               double(MeasVData1[SITE_2][plot_num]));
        fprintf(datafile, "MeasVError  %8.4f %8.4f mV ",    double((MeasDataVErr1[SITE_1][plot_num])*1000.0),   double((MeasDataVErr1[SITE_2][plot_num])*1000.0));
        fprintf(datafile, "DcOffset  %8.4f %8.4f mV \n",    double((MeasDCVData[SITE_1][plot_num])*1000.0),     double((MeasDCVData[SITE_2][plot_num])*1000.0));
    }

    fclose(datafile);
}

void    NhMiscRF::SaveMeasDataFile5       ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1, FloatM1D MeasDataErr1,  FloatM2D ModDataAll   , FloatM2D HarmDataAll, FloatM2D TempData1, StringS FileName )
{
 
    UnsignedS           number_plots   = FreqData.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = std::string(FileName);
    filename+="_AllPorts";
    filename+=".txt";
               
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
    fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
    fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
    fprintf(datafile, "Ports:                4\n");
    fprintf(datafile, "\n");
    
    for ( int plot_num = 0 ; plot_num <  number_plots-1; plot_num++)
    {
        fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm " , int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]) );
        fprintf(datafile, "MsrPwrMeter  %7.3f %7.3f %7.3f %7.3f dBm ",  double(MeasData1[SITE_1][plot_num]),    double(MeasData1[SITE_2][plot_num]), double(MeasData1[SITE_3][plot_num]), double(MeasData1[SITE_4][plot_num]));  
        fprintf(datafile, "MeasError  %7.3f %7.3f %7.3f %7.3f dB ",     double(MeasDataErr1[SITE_1][plot_num]), double(MeasDataErr1[SITE_2][plot_num]), double(MeasDataErr1[SITE_3][plot_num]), double(MeasDataErr1[SITE_4][plot_num]) );  

        fprintf(datafile, "LsbPwr    %7.3f %7.3f %7.3f %7.3f C ",       double(ModDataAll[SITE_1][0][plot_num]), double(ModDataAll[SITE_2][0][plot_num]), double(ModDataAll[SITE_3][0][plot_num]), double(ModDataAll[SITE_4][0][plot_num]) );
        fprintf(datafile, "CarPwr    %7.3f %7.3f %7.3f %7.3f C ",       double(ModDataAll[SITE_1][1][plot_num]), double(ModDataAll[SITE_2][1][plot_num]), double(ModDataAll[SITE_3][1][plot_num]), double(ModDataAll[SITE_4][1][plot_num]) );
        fprintf(datafile, "UsbPwr    %7.3f %7.3f %7.3f %7.3f C ",       double(ModDataAll[SITE_1][2][plot_num]), double(ModDataAll[SITE_2][2][plot_num]), double(ModDataAll[SITE_3][2][plot_num]), double(ModDataAll[SITE_4][2][plot_num]) );
        fprintf(datafile, "SsbSup    %7.3f %7.3f %7.3f %7.3f C ",       double(ModDataAll[SITE_1][3][plot_num]), double(ModDataAll[SITE_2][3][plot_num]), double(ModDataAll[SITE_3][3][plot_num]), double(ModDataAll[SITE_4][3][plot_num]) );
        fprintf(datafile, "CarSup    %7.3f %7.3f %7.3f %7.3f C ",       double(ModDataAll[SITE_1][4][plot_num]), double(ModDataAll[SITE_2][4][plot_num]), double(ModDataAll[SITE_3][4][plot_num]), double(ModDataAll[SITE_4][4][plot_num]) );

        fprintf(datafile, "2ndHarm   %7.3f %7.3f %7.3f %7.3f C ",       double(HarmDataAll[SITE_1][0][plot_num]), double(HarmDataAll[SITE_2][0][plot_num]), double(HarmDataAll[SITE_3][0][plot_num]), double(HarmDataAll[SITE_4][0][plot_num]) );
        fprintf(datafile, "3rdHarm   %7.3f %7.3f %7.3f %7.3f C ",       double(HarmDataAll[SITE_1][1][plot_num]), double(HarmDataAll[SITE_2][1][plot_num]), double(HarmDataAll[SITE_3][1][plot_num]), double(HarmDataAll[SITE_4][1][plot_num]) );
        fprintf(datafile, "2ndRatio  %7.3f %7.3f %7.3f %7.3f C ",       double(HarmDataAll[SITE_1][2][plot_num]), double(HarmDataAll[SITE_2][2][plot_num]), double(HarmDataAll[SITE_3][2][plot_num]), double(HarmDataAll[SITE_4][2][plot_num]) );
        fprintf(datafile, "3rdRatio  %7.3f %7.3f %7.3f %7.3f C ",       double(HarmDataAll[SITE_1][3][plot_num]), double(HarmDataAll[SITE_2][3][plot_num]), double(HarmDataAll[SITE_3][3][plot_num]), double(HarmDataAll[SITE_4][3][plot_num]) );

        fprintf(datafile, "TempSrc   %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][0][plot_num]), double(TempData1[SITE_2][0][plot_num]), double(TempData1[SITE_3][0][plot_num]), double(TempData1[SITE_4][0][plot_num]) );
        fprintf(datafile, "TempSynL  %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][1][plot_num]), double(TempData1[SITE_2][1][plot_num]), double(TempData1[SITE_3][1][plot_num]), double(TempData1[SITE_4][1][plot_num]) );
        fprintf(datafile, "TempSrcS  %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][2][plot_num]), double(TempData1[SITE_2][2][plot_num]), double(TempData1[SITE_3][2][plot_num]), double(TempData1[SITE_4][2][plot_num]) );
        fprintf(datafile, "TempSrcM  %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][3][plot_num]), double(TempData1[SITE_2][3][plot_num]), double(TempData1[SITE_3][3][plot_num]), double(TempData1[SITE_4][3][plot_num]) );
        fprintf(datafile, "TempMBOut %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][4][plot_num]), double(TempData1[SITE_2][4][plot_num]), double(TempData1[SITE_3][4][plot_num]), double(TempData1[SITE_4][4][plot_num]) );
        fprintf(datafile, "TempMBIn  %7.3f %7.3f %7.3f %7.3f C \n",     double(TempData1[SITE_1][5][plot_num]), double(TempData1[SITE_2][5][plot_num]), double(TempData1[SITE_3][5][plot_num]), double(TempData1[SITE_4][5][plot_num]) );
     // fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm   MsrPwrMeter  %7.3f %7.3f %7.3f %7.3f dBm  MeasError  %7.3f %7.3f %7.3f %7.3f dB  Temp  %7.3f %7.3f %7.3f %7.3f C \n", int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]), double(MeasData1[SITE_1][plot_num]), double(MeasData1[SITE_2][plot_num]), double(MeasData1[SITE_3][plot_num]), double(MeasData1[SITE_4][plot_num]), double(MeasDataErr1[SITE_1][plot_num]), double(MeasDataErr1[SITE_2][plot_num]), double(MeasDataErr1[SITE_3][plot_num]), double(MeasDataErr1[SITE_4][plot_num]), double(TempData1[SITE_1][0][plot_num]), double(TempData1[SITE_1][1][plot_num]), double(TempData1[SITE_1][2][plot_num]), double(TempData1[SITE_1][3][plot_num]) );
    }

    fclose(datafile);
}

void    NhMiscRF::SaveMeasDataFile6   ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1, FloatM1D MeasData2, FloatM1D MeasData3,  FloatM1D MeasDataErr1,  FloatM1D MeasDataErr2,  FloatM1D MeasDataErr3 ,  FloatM1D MeasDataVrms1,  FloatM1D MeasDataVrms2,  FloatM1D MeasDataVrms3,  FloatM1D MeasDataFreq,  FloatM1D MeasDataFreqErr, FloatM2D TempData1, StringS FileName )
{
 
    UnsignedS           number_plots   = FreqData.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = std::string(FileName);
    filename+="_AllPorts";
    filename+=".txt";
               
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
    fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
    fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
    fprintf(datafile, "Ports:                4\n");
    fprintf(datafile, "\n");
    
    for ( int plot_num = 0 ; plot_num <  number_plots-1; plot_num++)
    {
        fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm " , int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]) );
        fprintf(datafile, "MsrPwrMeter1  %7.3f %7.3f %7.3f %7.3f dBm ",  double(MeasData1[SITE_1][plot_num]),    double(MeasData1[SITE_2][plot_num]), double(MeasData1[SITE_3][plot_num]), double(MeasData1[SITE_4][plot_num]));  
        fprintf(datafile, "MsrPwrMeter2  %7.3f %7.3f %7.3f %7.3f dBm ",  double(MeasData2[SITE_1][plot_num]),    double(MeasData2[SITE_2][plot_num]), double(MeasData2[SITE_3][plot_num]), double(MeasData2[SITE_4][plot_num]));  
        fprintf(datafile, "MsrPwrMeter3  %7.3f %7.3f %7.3f %7.3f dBm ",  double(MeasData3[SITE_1][plot_num]),    double(MeasData3[SITE_2][plot_num]), double(MeasData3[SITE_3][plot_num]), double(MeasData3[SITE_4][plot_num]));  
        fprintf(datafile, "MeasError1  %7.3f %7.3f %7.3f %7.3f dB ",     double(MeasDataErr1[SITE_1][plot_num]), double(MeasDataErr1[SITE_2][plot_num]), double(MeasDataErr1[SITE_3][plot_num]), double(MeasDataErr1[SITE_4][plot_num]) );  
        fprintf(datafile, "MeasError2  %7.3f %7.3f %7.3f %7.3f dB ",     double(MeasDataErr2[SITE_1][plot_num]), double(MeasDataErr2[SITE_2][plot_num]), double(MeasDataErr2[SITE_3][plot_num]), double(MeasDataErr2[SITE_4][plot_num]) );  
        fprintf(datafile, "MeasError3  %7.3f %7.3f %7.3f %7.3f dB ",     double(MeasDataErr3[SITE_1][plot_num]), double(MeasDataErr3[SITE_2][plot_num]), double(MeasDataErr3[SITE_3][plot_num]), double(MeasDataErr3[SITE_4][plot_num]) );  
        fprintf(datafile, "VrmsDet1   %7.3f %7.3f %7.3f %7.3f V ",     double(MeasDataVrms1[SITE_1][plot_num]), double(MeasDataVrms1[SITE_2][plot_num]), double(MeasDataVrms1[SITE_3][plot_num]), double(MeasDataVrms1[SITE_4][plot_num]) );
        fprintf(datafile, "VrmsDet2   %7.3f %7.3f %7.3f %7.3f V ",     double(MeasDataVrms2[SITE_1][plot_num]), double(MeasDataVrms2[SITE_2][plot_num]), double(MeasDataVrms2[SITE_3][plot_num]), double(MeasDataVrms2[SITE_4][plot_num]) );
        fprintf(datafile, "VrmsDet3   %7.3f %7.3f %7.3f %7.3f V ",     double(MeasDataVrms3[SITE_1][plot_num]), double(MeasDataVrms3[SITE_2][plot_num]), double(MeasDataVrms3[SITE_3][plot_num]), double(MeasDataVrms3[SITE_4][plot_num]) );
        fprintf(datafile, "Freq      %7.3f %7.3f %7.3f %7.3f C ",       double(MeasDataFreq[SITE_1][plot_num]), double(MeasDataFreq[SITE_2][plot_num]), double(MeasDataFreq[SITE_3][plot_num]), double(MeasDataFreqErr[SITE_4][plot_num]) );
        fprintf(datafile, "FreqErr   %7.3f %7.3f %7.3f %7.3f C ",       double(MeasDataFreqErr[SITE_1][plot_num]), double(MeasDataFreqErr[SITE_2][plot_num]), double(MeasDataFreqErr[SITE_3][plot_num]), double(MeasDataFreqErr[SITE_4][plot_num]) );
        fprintf(datafile, "TempSrc   %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][0][plot_num]), double(TempData1[SITE_2][0][plot_num]), double(TempData1[SITE_3][0][plot_num]), double(TempData1[SITE_4][0][plot_num]) );
        fprintf(datafile, "TempSynL  %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][1][plot_num]), double(TempData1[SITE_2][1][plot_num]), double(TempData1[SITE_3][1][plot_num]), double(TempData1[SITE_4][1][plot_num]) );
        fprintf(datafile, "TempSrcS  %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][2][plot_num]), double(TempData1[SITE_2][2][plot_num]), double(TempData1[SITE_3][2][plot_num]), double(TempData1[SITE_4][2][plot_num]) );
        fprintf(datafile, "TempSrcM  %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][3][plot_num]), double(TempData1[SITE_2][3][plot_num]), double(TempData1[SITE_3][3][plot_num]), double(TempData1[SITE_4][3][plot_num]) );
        fprintf(datafile, "TempMBOut %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][4][plot_num]), double(TempData1[SITE_2][4][plot_num]), double(TempData1[SITE_3][4][plot_num]), double(TempData1[SITE_4][4][plot_num]) );
        fprintf(datafile, "TempMBIn  %7.3f %7.3f %7.3f %7.3f C \n",     double(TempData1[SITE_1][5][plot_num]), double(TempData1[SITE_2][5][plot_num]), double(TempData1[SITE_3][5][plot_num]), double(TempData1[SITE_4][5][plot_num]) );
     // fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm   MsrPwrMeter  %7.3f %7.3f %7.3f %7.3f dBm  MeasError  %7.3f %7.3f %7.3f %7.3f dB  Temp  %7.3f %7.3f %7.3f %7.3f C \n", int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]), double(MeasData1[SITE_1][plot_num]), double(MeasData1[SITE_2][plot_num]), double(MeasData1[SITE_3][plot_num]), double(MeasData1[SITE_4][plot_num]), double(MeasDataErr1[SITE_1][plot_num]), double(MeasDataErr1[SITE_2][plot_num]), double(MeasDataErr1[SITE_3][plot_num]), double(MeasDataErr1[SITE_4][plot_num]), double(TempData1[SITE_1][0][plot_num]), double(TempData1[SITE_1][1][plot_num]), double(TempData1[SITE_1][2][plot_num]), double(TempData1[SITE_1][3][plot_num]) );
    }

    fclose(datafile);
}

void    NhMiscRF::SaveMeasDataFile7       ( StringS1D NhDetails, FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1 ,  FloatM2D TempData1 , FloatM1D MeasVData1, StringS FileName )
{
 
    UnsignedS           number_plots   = FreqData.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = std::string(FileName);
    filename+="_AllPorts";
    filename+=".txt";
               
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
    fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
    fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
    fprintf(datafile, "Ports:                4\n");
    fprintf(datafile, "\n");
    
    for ( int plot_num = 0 ; plot_num <  number_plots-1; plot_num++)
    {
        fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm " , int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]) );
        fprintf(datafile, "MsrPwrMeter  %7.3f %7.3f %7.3f %7.3f dBm ",  double(MeasData1[SITE_1][plot_num]),    double(MeasData1[SITE_2][plot_num]), double(MeasData1[SITE_3][plot_num]), double(MeasData1[SITE_4][plot_num]));  
        fprintf(datafile, "MeasError  %7.3f %7.3f %7.3f %7.3f dB ",     double(MeasDataErr1[SITE_1][plot_num]), double(MeasDataErr1[SITE_2][plot_num]), double(MeasDataErr1[SITE_3][plot_num]), double(MeasDataErr1[SITE_4][plot_num]) );  
        fprintf(datafile, "TempSrc   %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][0][plot_num]), double(TempData1[SITE_2][0][plot_num]), double(TempData1[SITE_3][0][plot_num]), double(TempData1[SITE_4][0][plot_num]) );
        fprintf(datafile, "TempSynL  %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][1][plot_num]), double(TempData1[SITE_2][1][plot_num]), double(TempData1[SITE_3][1][plot_num]), double(TempData1[SITE_4][1][plot_num]) );
        fprintf(datafile, "TempSrcS  %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][2][plot_num]), double(TempData1[SITE_2][2][plot_num]), double(TempData1[SITE_3][2][plot_num]), double(TempData1[SITE_4][2][plot_num]) );
        fprintf(datafile, "TempSrcM  %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][3][plot_num]), double(TempData1[SITE_2][3][plot_num]), double(TempData1[SITE_3][3][plot_num]), double(TempData1[SITE_4][3][plot_num]) );
        fprintf(datafile, "TempMBOut %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][4][plot_num]), double(TempData1[SITE_2][4][plot_num]), double(TempData1[SITE_3][4][plot_num]), double(TempData1[SITE_4][4][plot_num]) );
        fprintf(datafile, "TempMBIn  %7.3f %7.3f %7.3f %7.3f C ",       double(TempData1[SITE_1][5][plot_num]), double(TempData1[SITE_2][5][plot_num]), double(TempData1[SITE_3][5][plot_num]), double(TempData1[SITE_4][5][plot_num]) );
        fprintf(datafile, "VRmsDet  %7.3f %7.3f %7.3f %7.3f V \n",      double(MeasVData1[SITE_1][plot_num]),   double(MeasVData1[SITE_2][plot_num]),   double(MeasVData1[SITE_3][plot_num]),   double(MeasVData1[SITE_4][plot_num]) );
     // fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm   MsrPwrMeter  %7.3f %7.3f %7.3f %7.3f dBm  MeasError  %7.3f %7.3f %7.3f %7.3f dB  Temp  %7.3f %7.3f %7.3f %7.3f C \n", int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]), double(MeasData1[SITE_1][plot_num]), double(MeasData1[SITE_2][plot_num]), double(MeasData1[SITE_3][plot_num]), double(MeasData1[SITE_4][plot_num]), double(MeasDataErr1[SITE_1][plot_num]), double(MeasDataErr1[SITE_2][plot_num]), double(MeasDataErr1[SITE_3][plot_num]), double(MeasDataErr1[SITE_4][plot_num]), double(TempData1[SITE_1][0][plot_num]), double(TempData1[SITE_1][1][plot_num]), double(TempData1[SITE_1][2][plot_num]), double(TempData1[SITE_1][3][plot_num]) );
    }

    fclose(datafile);
}

void    NhMiscRF::SaveMeasDataFile8       ( StringS1D NhDetails, StringS test_modulation , FloatM1D  FreqData , FloatM1D IdealData, FloatM1D MeasData1,  FloatM1D MeasDataErr1,  FloatM1D MeasDataEVM1 ,  FloatM2D TempData1 , FloatM2D MeasVData1, StringS FileName )
{
 
    UnsignedS           number_plots   = FreqData.GetSize()+1;   
    StringS1D           new_plots(number_plots);
   
    Sites   SaveSites = ActiveSites;
    printf("\n");
            
    FILE *datafile = NULL;
    std::string filename = std::string(FileName);
    filename+="_AllPorts";
    filename+=".txt";
               
    datafile = fopen(filename.c_str(), "w");
    if(!datafile)
    {
        fprintf(stderr, "ERROR WRITING FILE!\n");
    }    

    fprintf(datafile, "NightHawk PartNumber: "+NhDetails[0]+"\n");
    fprintf(datafile, "Serial Number:        "+NhDetails[1]+"\n");
    fprintf(datafile, "Revision:             "+NhDetails[2]+"\n");
    fprintf(datafile, "Modulation Type:      "+test_modulation+"\n");
    fprintf(datafile, "Loopback Ports: 1 to 2, 3 to 4\n");
    fprintf(datafile, "\n");
    
    for ( int plot_num = 0 ; plot_num <  number_plots-1; plot_num++)
    {
        fprintf(datafile, "PortCalTest  %4d  Port %2d  SrcFreq  %10.2f MHz  PwrLvl %7.3f dBm " , int(plot_num), int(SITE_1),  double(FreqData[SITE_1][plot_num]/1.0MHz), double(IdealData[SITE_1][plot_num]) );
        fprintf(datafile, "MsrEVM  %7.3f %7.3f   ",         double(MeasDataEVM1[SITE_1][plot_num]),  double(MeasDataEVM1[SITE_2][plot_num]));  
        fprintf(datafile, "MsrPwrMeter  %7.3f %7.3f dBm ",  double(MeasData1[SITE_1][plot_num]),     double(MeasData1[SITE_2][plot_num]));  
        fprintf(datafile, "MeasError  %7.3f %7.3f dB ",     double(MeasDataErr1[SITE_1][plot_num]),  double(MeasDataErr1[SITE_2][plot_num]));  
        fprintf(datafile, "TempSrc   %7.3f %7.3f C ",       double(TempData1[SITE_1][0][plot_num]),  double(TempData1[SITE_2][0][plot_num]));
        fprintf(datafile, "TempSynL  %7.3f %7.3f C ",       double(TempData1[SITE_1][1][plot_num]),  double(TempData1[SITE_2][1][plot_num]));
        fprintf(datafile, "TempSrcS  %7.3f %7.3f C ",       double(TempData1[SITE_1][2][plot_num]),  double(TempData1[SITE_2][2][plot_num]));
        fprintf(datafile, "TempSrcM  %7.3f %7.3f C ",       double(TempData1[SITE_1][3][plot_num]),  double(TempData1[SITE_2][3][plot_num]));
        fprintf(datafile, "TempMBOut %7.3f %7.3f C ",       double(TempData1[SITE_1][4][plot_num]),  double(TempData1[SITE_2][4][plot_num]));
        fprintf(datafile, "TempMBIn  %7.3f %7.3f C ",       double(TempData1[SITE_1][5][plot_num]),  double(TempData1[SITE_2][5][plot_num]));
        fprintf(datafile, "VRmsDet  %7.3f %7.3f V \n",      double(MeasVData1[SITE_1][0][plot_num]), double(MeasVData1[SITE_2][0][plot_num]));
    }

    fclose(datafile);
}

void    NhMiscRF::DetailMeasure       ( BoolS ShowRfMeasure,  PinM nh_port )
{

    if  (ShowRfMeasure)
    {
        FloatM   RfMeasFreq             = RF.GetMeasureFrequency            (nh_port);
        FloatM   RfMeasIfFreq           = RF.GetMeasureIFFrequency          (nh_port);
        FloatM   RfMeasLoFreq           = RF.GetMeasureLOFrequency          (nh_port);
        FloatM   RfMeasLoOffset         = RF.GetMeasureLOOffset             (nh_port);
        FloatM   RfMeasLevel            = RF.GetMeasureLevel                (nh_port);
        FloatM   RfMeasBin              = RF.GetMeasureBin                  (nh_port);
        FloatM   RfMeasSamples          = RF.GetMeasureSamples              (nh_port);
        FloatM   RfMeasResBW            = RF.GetMeasureResolutionBandwidth  (nh_port);
        FloatM   RfMeasAves             = RF.GetMeasureAverages             (nh_port);
        RFAverageModeM RfMeasAveMode    = RF.GetMeasureAverageMode          (nh_port);
        FloatM   RfMeasSampleRate       = RF.GetMeasureSampleRate           (nh_port);
        RFMeasureModeM RfMeasMode       = RF.GetMeasureMode                 (nh_port);
        RFFilterTypeM RfIfFilType       = RF.GetMeasureFilterType           (nh_port);
        FloatM   RfMeasInvalidMeas      = RF.GetInvalidMeasureValue         (nh_port);
        FloatM   cal_factor_rf          = RF.GetMeasureRFGain               (nh_port);
        FloatM   cal_factor_if          = RF.GetMeasureIFGain               (nh_port);

        FloatM RfDigCarrierFreq         = RF.GetDigitizerCarrier            (nh_port);
        FloatM RfDigLOFreq              = RF.GetDigitizerLOFrequency        (nh_port);
        FloatM RfDigIFFreq              = RF.GetDigitizerIFFrequency        (nh_port);
        FloatM RfDigConvRate            = RF.GetDigitizerConverterRate      (nh_port);
        FloatM RfDigFilterFreq          = RF.GetDigitizerFilterFrequency    (nh_port);
        FloatM RfDigLoops               = RF.GetDigitizerLoops              (nh_port);
        FloatM RfDigDecRatio            = RF.GetDigitizerDecimationRatio    (nh_port);
        RFPrecisionM RfDigPer           = RF.GetDigitizerPrecision          (nh_port);

        printf("RF.GetMeas       Freq:           %f\n", double(RfMeasFreq[SITE_1]));
        printf("RF.GetMeas       IfFreq:         %f\n", double(RfMeasIfFreq[SITE_1]));
        printf("RF.GetMeas       LoFreq:         %f\n", double(RfMeasLoFreq[SITE_1]));
        printf("RF.GetMeas       LoOffset:       %f\n", double(RfMeasLoOffset[SITE_1]));
        printf("RF.GetMeas       Level:          %f\n", double(RfMeasLevel[SITE_1]));
        printf("RF.GetMeas       Bin:            %f\n", double(RfMeasBin[SITE_1]));
        printf("RF.GetMeas       Samples:        %f\n", double(RfMeasSamples[SITE_1]));
        printf("RF.GetMeas       ResBW:          %f\n", double(RfMeasResBW[SITE_1]));
        printf("RF.GetMeas       Averages:       %f\n", double(RfMeasAves[SITE_1]));
        printf("RF.GetMeas       AverageMode:    %f\n", double(RfMeasAveMode[SITE_1]));
        printf("RF.GetMeas       SampleRate:     %f\n", double(RfMeasSampleRate[SITE_1]));
        printf("RF.GetMeas       MeasMode:       %f\n", double(RfMeasMode[SITE_1]));
        printf("RF.GetMeas       FilType:        %f\n", double(RfIfFilType[SITE_1]));
        printf("RF.GetMeas       RFGain:         %f\n", double(cal_factor_rf[SITE_1]));
        printf("RF.GetMeas       IFGain:         %f\n", double(cal_factor_if[SITE_1]));
        printf("RF.GetMeas       invslidMeas:    %f\n", double(RfMeasInvalidMeas[SITE_1]));

        printf("RF.GetDigitizer  CarrierFreq:    %f\n", double(RfDigCarrierFreq[SITE_1]));
        printf("RF.GetDigitizer  LOFreq:         %f\n", double(RfDigLOFreq[SITE_1]));
        printf("RF.GetDigitizer  IfFreq:         %f\n", double(RfDigIFFreq[SITE_1]));
        printf("RF.GetDigitizer  ConverterRate:  %f\n", double(RfDigConvRate[SITE_1]));
        printf("RF.GetDigitizer  DigFilterFreq:  %f\n", double(RfDigFilterFreq[SITE_1]));
        printf("RF.GetDigitizer  Loops:          %f\n", double(RfDigLoops[SITE_1]));
        printf("RF.GetMeasure    Samples:        %f\n", double(RfMeasSamples[SITE_1]));  
        printf("RF.GetMeasure    DecRatio:       %f\n", double(RfDigDecRatio[SITE_1]));  
        printf("RF.GetMeasure    Percision:      %f\n", double(RfDigPer[SITE_1]));  
    }
}


void    NhMiscRF::StopNhRfWaveform     (PinM nh_port, StringS stop_bb_waves)
{
        FloatS1D                        zero_waverform  (8192);
        FloatS                          Sample_Rate     = 160MHz;
        BoolS                           scale_waveform  = false;
        FloatS                          i_offset        = 0.0;
        FloatS                          q_offset        = 0.0;  
        RFSamplingModeS SamplingMode    = RF_SAMPLING_AUTO;

        RF.DefineSetup          ( stop_bb_waves, nh_port, RF_SOURCE_MOD);
        RF.ResolveSetup         ( stop_bb_waves );
        RF.SetTimeout           (1);
        RF.SelectSetup          (stop_bb_waves);

        RF.DefineWaveform   	   (stop_bb_waves, nh_port, Sample_Rate, 160.0MHz/2, SamplingMode, RF_MODULATION_I_Q);
        if (scale_waveform)
        {
            RF.LoadWaveform     (stop_bb_waves,zero_waverform,zero_waverform, true,RF_TONE_1);
        }
        else
        {
            RF.LoadWaveform     (stop_bb_waves,zero_waverform,zero_waverform, RF_TONE_1);
        }

    	   RF.SelectWaveform               (stop_bb_waves, nh_port,       RF_MODULATION_I_Q);
        RF.SetWaveformSampleRate        (stop_bb_waves, Sample_Rate,   RF_MODULATION_I_Q);
        RF.SetWaveformFilterFrequency   (stop_bb_waves, Sample_Rate/2, RF_MODULATION_I_Q);
        RF.SetSource                    (nh_port, -150.0dBm, 100.0MHz, RF_PERFORMANCE_HIGH_LINEARITY); 
        RF.EnableModulation             (nh_port);

        RF.SetSourceLevelOffset         (nh_port, 0.0dBm);
        RF.ConnectAWG                   (nh_port, RF_MODULATION_I_Q);
  
        RF.SetAWGCommonModeOffset       (nh_port, i_offset, RF_MODULATION_I, RF_TONE_1);  // Maybe not needed
        RF.SetAWGCommonModeOffset       (nh_port, q_offset, RF_MODULATION_Q, RF_TONE_1);  // Maybe not needed
        RF.SetAWGGain                   (nh_port, 0.707, DSP_ANALOG_GAIN, RF_MODULATION_I_Q, RF_TONE_1); 
        RF.Prepare();

        RF.StartAWG                     (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
        TIME.Wait       (10ms);                
}



void    NhMiscRF::CheckWaveform       ( FloatS1D iWaveform, FloatS1D qWaveform, FloatS &WaveFS, FloatS1D &iWaveform_N, FloatS1D &qWaveform_N, FloatS &WaveFS_N , FloatS n_interp)
{
    FloatS MinimumFS = 100.0MHz;
    if(WaveFS<MinimumFS)
    {   //Interpolate the waveforms to a supported sample rate
        FloatS FsRatio              = MinimumFS/WaveFS;
        FloatS interp               = MATH.Log(FsRatio)/MATH.Log(FloatS(2.0));
        double interpolation_ratio  = pow(2.0, ceil(interp.GetScalarValue()));
        FloatS NewFs                = WaveFS*interpolation_ratio;

        iWaveform_N = MATH.UpSample(iWaveform, UnsignedS((unsigned)interpolation_ratio),  UP_SAMPLE_IDEAL);
        qWaveform_N = MATH.UpSample(qWaveform, UnsignedS((unsigned)interpolation_ratio),  UP_SAMPLE_IDEAL);
        WaveFS_N    = NewFs;
       
        if (ShowDetails_Source)
        {
            printf(" Fs Ration = %f\n", FsRatio.GetScalarValue());
            printf(" Interpo   = %f\n", interpolation_ratio);
            printf(" OLD N     = %f\n", double(iWaveform.GetSize()));
            printf(" NEW N     = %f\n", double(iWaveform_N.GetSize()));
            printf(" OLD FS    = %f\n", WaveFS.GetScalarValue());
            printf(" NEW FS    = %f\n", NewFs.GetScalarValue());
        }
    }
    else
    {
        iWaveform_N = iWaveform; 
        qWaveform_N = qWaveform;  
        WaveFS_N    = WaveFS;
    }
}

void    NhMiscRF::NhRfCheckWaveforms  ( PinM nh_port, IntS &number_waveforms )
{
//  Function should check loaded waveforms and print out the details 

    StringS1D       RfWaveforms             = RF.GetWaveforms               (nh_port);
                    number_waveforms        = RfWaveforms.GetSize();

    FloatM          RfWaveformFreq;
    FloatM          RfWaveformFilter;
    UnsignedM       RfWaveformLoop;
    FloatM          RfWavefromMaxV;
    RFModulationModeM RfWaveformModMode;
    FloatM          RfWaveformPhase;
    FloatM          RfWaveformSampleRate;

    for ( int waveform_num = 0 ; waveform_num <  number_waveforms; waveform_num++)
    {
            RF.SelectWaveform       ( RfWaveforms[waveform_num], nh_port, RF_MODULATION_I_Q, RF_TONE_BOTH, RF_MODULATION_I_Q, RF_TONE_1 );
            RfWaveformFreq          = RF.GetWaveformFrequency       (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);
            RfWaveformFilter        = RF.GetWaveformFilterFrequency (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);
            RfWaveformLoop          = RF.GetWaveformLoopCount       (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);
            RfWavefromMaxV          = RF.GetWaveformMaxVoltage      (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);
            RfWaveformModMode       = RF.GetWaveformModulationMode  (RfWaveforms[waveform_num], RF_TONE_BOTH);
            RfWaveformPhase         = RF.GetWaveformPhase           (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);
            RfWaveformSampleRate    = RF.GetWaveformSampleRate      (RfWaveforms[waveform_num], RF_MODULATION_I_Q, RF_TONE_1);  

            printf("RF.Waveform Number: %f  WaveformModMode: %f\n", double(waveform_num), double(RfWaveformModMode[SITE_1]));
            printf("RF.Waveform Number: %f  WaveformSampleR: %f\n", double(waveform_num), double(RfWaveformSampleRate[SITE_1]));
            printf("RF.Waveform Number: %f  WaveformFreq:    %f\n", double(waveform_num), double(RfWaveformFreq[SITE_1]));
            printf("RF.Waveform Number: %f  WaveformPhase:   %f\n", double(waveform_num), double(RfWaveformPhase[SITE_1]));
            printf("RF.Waveform Number: %f  WaveformFilter:  %f\n", double(waveform_num), double(RfWaveformFilter[SITE_1]));
            printf("RF.Waveform Number: %f  WaveformLoop:    %f\n", double(waveform_num), double(RfWaveformLoop[SITE_1]));
            printf("RF.Waveform Number: %f  WaveformMaxV:    %f\n", double(waveform_num), double(RfWavefromMaxV[SITE_1]));
    }    

}

void    NhMiscRF::NhRfCheckSetups  ( PinM nh_port,  NhSetupType setup_type, IntS &number_setups )
{
//  Function should check loaded waveforms and print out the details 

    StringS1D       RfSetups        = RF.GetSetups();
    number_setups                   = RfSetups.GetSize();
    printf("RF.Number of Setups:            %f\n", double(number_setups));
    Sites           SavedSites      = ActiveSites;
    SiteIter        site_iter       = SavedSites.Begin();

    switch(setup_type)
    {
        case(NH_SOURCE):
        {
            printf("\n");
            printf("NH Check Source Setups Test 1:\n");

            for ( int setup_num = 0 ; setup_num <  number_setups; setup_num++)
            {
                printf("RF.Setup Run:       %f\n",        double(setup_num));
                                                          RF.SelectSetup                    (RfSetups[setup_num]);
                RFSetupModeS    RfSetupMode             = RF.GetSetupMode                   (nh_port);
                StringS         RfCurrentSetup          = RF.GetCurrentSetup                ();
                FloatM          RfSourceFreq            = RF.GetSourceFrequency             (nh_port);
                ConnectStateM   RfSourceConnectState    = RF.GetSourceConnectState          (nh_port);
                FloatM          RfSourceLevel           = RF.GetSourceLevel                 (nh_port);
                FloatM          RfSourceLevelOffset     = RF.GetSourceLevelOffset           (nh_port);
                BoolM           RfModulationState       = RF.GetModulationState             (nh_port);

                FloatM          RfAwgCarrier            = RF.GetAWGCarrier                  (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
                FloatM          RfAwgComModeOffset      = RF.GetAWGCommonModeOffset         (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
                ConnectStateM   RfAwgConnectState       = RF.GetAWGConnectState             (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
                FloatM          RfAwgAnalogGain         = RF.GetAWGGain                     (nh_port, DSP_ANALOG_GAIN,  RF_MODULATION_I_Q, RF_TONE_1);
                FloatM          RfAwgDigitalGain        = RF.GetAWGGain                     (nh_port, DSP_DIGITAL_GAIN, RF_MODULATION_I_Q, RF_TONE_1);
                UnsignedM       RfAwgInterRatio         = RF.GetAWGInterpolationRatio       (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
                RFSamplingModeM RfAwgSampMode           = RF.GetAWGSamplingMode             (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
                BoolM           RfAwgUpConverMode       = RF.GetAWGUpconversionMode         (nh_port, RF_MODULATION_I_Q, RF_TONE_1);
                BoolM1D         RfAwgMarkerStateAll     = RF.GetAWGMarkerState              (nh_port, DSP_MARKER_ALL, RF_MODULATION_I_Q, RF_TONE_1);
                BoolM1D         RfAwgMarkerState1       = RF.GetAWGMarkerState              (nh_port, DSP_MARKER_1,   RF_MODULATION_I_Q, RF_TONE_1);
                BoolM1D         RfAwgMarkerState2       = RF.GetAWGMarkerState              (nh_port, DSP_MARKER_2,   RF_MODULATION_I_Q, RF_TONE_1);

             // Print out Readback Data
             // printf("RF.Setup       Mode:           %f\n", RfSetupMode);
                printf("RF.Setup       CurrentSetup:    "+(RfCurrentSetup)+"\n");

                printf("RF.Source      Freq:            "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfSourceFreq[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Source      Level:           "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfSourceLevel[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Source      LevelOffset:     "); site_iter       = SavedSites.Begin(); 
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfSourceLevelOffset[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Source      ConnectState:    "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfSourceConnectState[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Source      ModulationState: "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   
                { if (RfModulationState[*site_iter]) { printf("TRUE  "); } else { printf("FALSE  "); } } printf("\n");
               
                printf("RF.SourceAWG   Carrier:         "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfAwgCarrier[*site_iter])); printf("  "); } printf("\n");

                printf("RF.SourceAWG   CommonModeOff:   "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfAwgComModeOffset[*site_iter])); printf("  "); } printf("\n");

                printf("RF.SourceAWG   ConnectState:    "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfAwgConnectState[*site_iter])); printf("  "); } printf("\n");

                printf("RF.SourceAWG   AnalogGain:      "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfAwgAnalogGain[*site_iter])); printf("  "); } printf("\n");

                printf("RF.SourceAWG   DigitalGain:     "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfAwgDigitalGain[*site_iter])); printf("  "); } printf("\n");

                printf("RF.SourceAWG   InterpolationRT: "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfAwgInterRatio[*site_iter])); printf("  "); } printf("\n");

                printf("RF.SourceAWG   SamplingMode:    "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfAwgSampMode[*site_iter])); printf("  "); } printf("\n");

                printf("RF.SourceAWG   UpConversionMD:  "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   
                { if (RfAwgUpConverMode[*site_iter]) { printf("TRUE  "); } else { printf("FALSE "); } } printf("\n");

            }

            StringS1D           RfWaveforms             = RF.GetWaveforms(nh_port);
            IntS                number_waveforms        = RfWaveforms.GetSize();
            printf("RF.Number of Waveforms:            %f\n", double(number_waveforms));

            FloatM              RfWaveformFreq;
            FloatM              RfWaveformFilter;
            UnsignedM           RfWaveformLoop;
            FloatM              RfWaveformMaxV;
            RFModulationModeM   RfWaveformModMode;
            FloatM              RfWaveformPhase;
            FloatM              RfWaveformSampleRate;

            for ( int waveform_num = 0 ; waveform_num <=  number_waveforms-1; waveform_num++)
            {
                                          RF.SelectWaveform             (RfWaveforms[waveform_num], nh_port, RF_MODULATION_I_Q, RF_TONE_1 );
//              RfWaveformFreq          = RF.GetWaveformFrequency       (RfWaveforms[waveform_num], RF_MODULATION_I, RF_TONE_1);
//              RfWaveformPhase         = RF.GetWaveformPhase           (RfWaveforms[waveform_num], RF_MODULATION_I, RF_TONE_1);
//              RfWaveformFilter        = RF.GetWaveformFilterFrequency (RfWaveforms[waveform_num], RF_MODULATION_I, RF_TONE_1);
                RfWaveformLoop          = RF.GetWaveformLoopCount       (RfWaveforms[waveform_num], RF_MODULATION_I, RF_TONE_1);
                RfWaveformMaxV          = RF.GetWaveformMaxVoltage      (RfWaveforms[waveform_num], RF_MODULATION_I, RF_TONE_1);
                RfWaveformModMode       = RF.GetWaveformModulationMode  (RfWaveforms[waveform_num], RF_TONE_1);
                RfWaveformSampleRate    = RF.GetWaveformSampleRate      (RfWaveforms[waveform_num], RF_MODULATION_I, RF_TONE_1);  

                printf("RF.Waveform    CurrentWaveform: "+(RfWaveforms[waveform_num])+"\n");

                printf("RF.Waveform    Frequency:       "); site_iter       = SavedSites.Begin();;
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfWaveformFreq[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Waveform    Phase:           "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfWaveformPhase[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Waveform    Filter:          "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfWaveformFilter[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Waveform    SampleRate:      "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfWaveformSampleRate[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Waveform    LoopCount:       "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%d",int(RfWaveformLoop[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Waveform    MaxVoltage:      "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfWaveformMaxV[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Waveform    ModulationMode:  "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfWaveformModMode[*site_iter])); printf("  "); } printf("\n");
            }

            RFPathModeM     RfPathMode              = RF.GetPathMode                    (nh_port);
            printf("RF.Misc        RfPathMode:      "); site_iter       = SavedSites.Begin();
            for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfPathMode[*site_iter])); printf("  "); } printf("\n");

            BoolS           RfQuietMode             = RF.GetQuietMode                   ();
            printf("RF.Misc        RfQuietMode:     "); site_iter       = SavedSites.Begin();
            for (; !site_iter.End(); ++site_iter)   
            { if (RfQuietMode) { printf("TRUE  "); } else { printf("FALSE "); } } printf("\n");
 
            ConnectStateM   RfIfOutputConnectState  = RF.GetIFOutputConnectState        (nh_port);
            printf("RF.Misc        RfIfOutConnectST:"); site_iter       = SavedSites.Begin();
            for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfIfOutputConnectState[*site_iter])); printf("  "); } printf("\n");

            printf("\n");
            break;
        }
        case(NH_MEASURE):
        {
            printf("\n");
            printf("NH Check Measure Setups Test 1:\n");

            BoolM           nh_port_timeout;
            BoolM           nh_port_over_range;
            BoolM           nh_port_over_range_sim;

            for ( int setup_num = 0 ; setup_num <  number_setups; setup_num++)
            {
                                                      RF.SelectSetup                    (RfSetups[setup_num]);
                RFSetupModeS    RfSetupMode         = RF.GetSetupMode                   (nh_port);
                StringS         RfCurrentSetup      = RF.GetCurrentSetup                ();
                FloatM          RfMeasFreq          = RF.GetMeasureFrequency            (nh_port);
                FloatM          RfMeasIfFreq        = RF.GetMeasureIFFrequency          (nh_port);
                FloatM          RfMeasLoFreq        = RF.GetMeasureLOFrequency          (nh_port);
                FloatM          RfMeasLoOffset      = RF.GetMeasureLOOffset             (nh_port);
                FloatM          RfMeasLevel         = RF.GetMeasureLevel                (nh_port);
                FloatM          RfMeasLevelOffset   = RF.GetMeasureLevelOffset          (nh_port);
                FloatM          RfMeasBin           = RF.GetMeasureBin                  (nh_port);
                FloatM          RfMeasSamples       = RF.GetMeasureSamples              (nh_port);
                FloatM          RfMeasResBW         = RF.GetMeasureResolutionBandwidth  (nh_port);
                FloatM          RfMeasAves          = RF.GetMeasureAverages             (nh_port);
                RFAverageModeM  RfMeasAveMode       = RF.GetMeasureAverageMode          (nh_port);
                FloatM          RfMeasSampleRate    = RF.GetMeasureSampleRate           (nh_port);
                RFMeasureModeM  RfMeasMode          = RF.GetMeasureMode                 (nh_port);
                RFFilterTypeM   RfIfFilType         = RF.GetMeasureFilterType           (nh_port);
                FloatM          RfMeasInvalidMeas   = RF.GetInvalidMeasureValue         (nh_port);
                FloatM          RfMeasRFCalFactor   = RF.GetMeasureRFGain               (nh_port);
                FloatM          RfMeasIFCalFactor   = RF.GetMeasureIFGain               (nh_port);

                FloatM          RfDigCarrierFreq    = RF.GetDigitizerCarrier            (nh_port);
                FloatM          RfDigLOFreq         = RF.GetDigitizerLOFrequency        (nh_port);
                FloatM          RfDigIFFreq         = RF.GetDigitizerIFFrequency        (nh_port);
                FloatM          RfDigConvRate       = RF.GetDigitizerConverterRate      (nh_port);
                FloatM          RfDigFilterFreq     = RF.GetDigitizerFilterFrequency    (nh_port);
                FloatM          RfDigLoops          = RF.GetDigitizerLoops              (nh_port);
                FloatM          RfDigDecRatio       = RF.GetDigitizerDecimationRatio    (nh_port);
                RFPrecisionM    RfDigPer            = RF.GetDigitizerPrecision          (nh_port);

                FloatM          RfMeasureHarmonic   = RF.GetMeasureHarmonic             (nh_port);
                FloatM          RfTimeOut           = RF.GetTimeout                     ();
                                nh_port_timeout     = RF.Wait                           (nh_port);            
                                                      RF.ReadDigitizerOverrangeFlag     (nh_port, nh_port_over_range, nh_port_over_range_sim);

             // printf("RF.Setup       Mode:           %f\n", RfSetupMode);
                printf("RF.Setup       CurrentSetup:    "+(RfCurrentSetup)+"\n");

                printf("RF.Measure     Freq:            "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasFreq[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     IfFreq:          "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasIfFreq[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     LoFreq:          "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasLoFreq[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     LoOffset:        "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasLoOffset[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     Level:           "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasLevel[*site_iter])); printf("  ");; } printf("\n");
                
                printf("RF.Measure     LevelOffset:     "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasLevelOffset[*site_iter])); printf("  ");; } printf("\n");

                printf("RF.Measure     Bin:             "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasBin[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     Samples:         "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasSamples[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     ResBW:           "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasResBW[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     Averages:        "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasAves[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     AverageMode:     "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasAveMode[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     SampleRate:      "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasSampleRate[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     MeasMode:        "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasMode[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     IfFilterType:    "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfIfFilType[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     MeasRfCalfactor: "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasRFCalFactor[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     MeasIfCalfactor: "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasIFCalFactor[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     InvalidMeas:     "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasInvalidMeas[*site_iter])); printf("  "); } printf("\n");

                printf("RF.MeasureDig  DigCarrierFreq:  "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfDigCarrierFreq[*site_iter])); printf("  "); } printf("\n");

                printf("RF.MeasureDig  DigLoFreq:       "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfDigLOFreq[*site_iter])); printf("  "); } printf("\n");

                printf("RF.MeasureDig  DigIfFreq:       "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfDigIFFreq[*site_iter])); printf("  "); } printf("\n");

                printf("RF.MeasureDig  ConverterRate:   "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfDigConvRate[*site_iter])); printf("  "); } printf("\n");

                printf("RF.MeasureDig  FilterFreq:      "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfDigFilterFreq[*site_iter])); printf("  "); } printf("\n");
                
                printf("RF.MeasureDig  Loops:           "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfDigLoops[*site_iter])); printf("  "); } printf("\n");

                printf("RF.MeasureDig  Samples:         "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasSamples[*site_iter])); printf("  "); } printf("\n");

                printf("RF.MeasureDig  DecimationRatio: "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfDigDecRatio[*site_iter])); printf("  "); } printf("\n");

                printf("RF.MeasureDig  Percision:       "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfDigPer[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     Harmonic:        "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfMeasureHarmonic[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     TimeOut:         "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   { printf("%f",double(RfTimeOut[*site_iter])); printf("  "); } printf("\n");

                printf("RF.Measure     Timeout:         "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   
                { if (nh_port_timeout[*site_iter]) { printf("TRUE  "); } else { printf("FALSE "); } } printf("\n");

                printf("RF.Measure     Overrange:       "); site_iter       = SavedSites.Begin();
                for (; !site_iter.End(); ++site_iter)   
                { if (nh_port_over_range[*site_iter]) { printf("TRUE  "); } else { printf("FALSE "); } } printf("\n");

                printf("\n");
            }
            break;
        }
        default:
        {
            break;
        }
    }



}
