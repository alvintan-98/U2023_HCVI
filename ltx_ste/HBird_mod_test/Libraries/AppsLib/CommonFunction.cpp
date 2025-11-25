
#include "DiagCommonSupport.h"

#include "CommonFunction.h"

#include "dspFunctionsSV.h"
#include "dspMeasurementSV.h"

using namespace std;

void AC(int numPoints, FloatS1D inArray, double clkFreq, double chFreq,
   	FloatS &outTHD_dB, FloatS &outSINAD_dB, FloatS &outSNHR_dB, FloatS &outSFDR_dB, FloatS &fundAmp_dBm)
{

//  FloatS2D FreqAndTHDLimits; 
//  FloatS2D FreqAndSINADLimits; 
//  FloatS2D FreqAndSNHRLimits; 
//  FloatS2D FreqAndSFDRLimits; 
//  StringS folderPath = SYS.GetProgramPath() ;  //get folder path
//  StringS limitFile = folderPath + "Limits/THD_Limits.txt";
//  FreqAndTHDLimits = Globals::ReadSrcFile(limitFile);
//    
//  limitFile = folderPath + "Limits/SINAD_Limits.txt";
//  FreqAndSINADLimits = Globals::ReadSrcFile(limitFile);
//    
//  limitFile = folderPath + "Limits/SNHR_Limits.txt";
//  FreqAndSNHRLimits = Globals::ReadSrcFile(limitFile);
//    
//  limitFile = folderPath + "Limits/SFDR_Limits.txt";
//  FreqAndSFDRLimits = Globals::ReadSrcFile(limitFile);    
// FILE *outputFile1;
 char timeStamp[200];
 struct tm* t;
// char filename[512];
 
 time_t curTime;
 curTime=time(0);
 t=localtime(&curTime);
 sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);

 int index = 7;
 // Allocate Data Array Memory
 int *binArray    = new int [index];
 float *harmArray = new float[index];
 int fundBin = 1000;
 int numHarms = 2;
 bool inDB    = true;
 
 int lowerInBandBin = 1;
 int UpperInBandBin = (int)(numPoints/2.0) - 2;
 bool avgPwr  = false;
 bool rmsBool = false;
 float percent = 10.0;
 double *fundTone = new double[1];
 FloatS1D MagTempSV(numPoints);
 FloatS1D outHarmArray(numHarms);
 fundTone[0]= chFreq;
 if(clkFreq != 0)
 {
  fundBin = CalculateBin (numPoints, clkFreq, fundTone);
 }
 LogdBm(numPoints, 50.0, inArray,  MagTempSV);
 fundAmp_dBm = MagTempSV[fundBin];
 if(fundAmp_dBm > MagTempSV[fundBin+2])
  {
 //Pwrfft (numPoints, avgPwr, inArray ,pwrSpec); //get powerspectrum    
 //Magfft (numPoints, rmsBool, inArray ,pwrSpec); //get Magfft array     
// outTHD_dB      = THD  (numPoints, numCyclesIn, index,pwrSpec, binArray, harmArray);  		
   // outTHD_dB   = measureTHD  (numPoints, fundBin, numHarms, inArray, inDB, lowerInBandBin , UpperInBandBin);
    outSNHR_dB  = measureSNHR (numPoints, fundBin, inArray, lowerInBandBin, UpperInBandBin);
    outSINAD_dB = measureSINAD(numPoints, fundBin, inArray, lowerInBandBin, UpperInBandBin);
    outSFDR_dB  = measureSFDR (numPoints, fundBin, inArray, percent);
    outTHD_dB   = measureTHDLocal(numPoints, fundBin, numHarms, inArray, outHarmArray, inDB, lowerInBandBin, UpperInBandBin);
  }
  else
  {
    outTHD_dB   = -999.99;
    outSNHR_dB  = 999.99;
    outSINAD_dB = 999.99;
    outSFDR_dB  = 999.99;
  }
 //Magfft (numPoints, rmsBool, inArray ,pwrSpec); //get Magfft array     
 //outSINAD_dB    = SINAD(numPoints, numCyclesIn, pwrSpec);
// outSNHR_dB     = SNHR (numPoints, numCyclesIn, pwrSpec, 1);
// outSFDR_dB     = SFDR (numPoints, numCyclesIn, 10.0,pwrSpec);
 
//FloatS  measureTHD  (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D &timeArray, bool inDB, IntS lowerInBandBin = 0, IntS UpperInBandBin = 0);
//FloatS  measureSNHR (IntS inPoints, IntS fundBin, FloatS1D &timeArray, IntS startBin = NULL, IntS UpperInBandBin = 0);
//FloatS  measureSINAD(IntS inPoints, IntS fundBin, FloatS1D &timeArray, IntS lowerInBandBin = 0, IntS UpperInBandBin = 0);
//FloatS  measureSFDR (IntS inPoints, IntS fundBin, FloatS1D &timeDomain, FloatS percent);
//FloatS  measureNoiseRms(IntS inPoints, IntS fundBin, FloatS1D &timeDomain, IntS lowerInBandBin = 0, IntS UpperInBandBin = 0);
//FloatS  measureNoisePk2Pk(IntS inPoints, IntS fundBin, FloatS1D &timeDomain, IntS lowerInBandBin = 0, IntS UpperInBandBin = 0);
//FloatS calculateTOI (IntS inPoints, FloatS rfToneFreq1 , FloatS rfToneFreq2 , FloatS loFreq , FloatS sampleFreq ,FloatS1D &timeArray);
//FloatS calculateTOI (IntS inPoints, FloatS rfToneFreq1 , FloatS rfToneFreq2 , FloatS sampleFreq ,FloatS1D &timeArray);
 //cout << "Test Result"<<endl;
 //cout << "Measure THD   = "<<outTHD_dB<<endl;
 //cout << "Measure SNHR  = "<<outSNHR_dB<<endl;
 //cout << "Measure SINAD = "<<outSINAD_dB<<endl;
 //cout << "Measure SFDR  = "<<outSFDR_dB<<endl;
 // clean up
 delete [] binArray;
 delete [] harmArray;
	
}


//======================================================================
int CalculateBin (int N, double Fs, double *Ftone)	/*	Number of Samples, Sampling Frequency (kHz), Desired Tone Frequency (kHz) */
{
	int    M;										/*	Output Bin Number */
	double Mtemp, M_local;
	int    NyqRegion = 1;							/*	0< Region1 <F2/2 ,  Fs/2<Region2<1Fs; 
														Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs; 
														2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
														3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs; */

	
	M_local =  (*Ftone *(double)(N))/Fs;			/*	calculate fractional M: */
	M  =  (int)(M_local + 0.5);						/*	round to get an integer value for M: */
	Mtemp = M;

	*Ftone = ((double) (M)) * Fs / ((double) N);	/*	calculate actual bin tone */
	while (Mtemp > (N/2))
	{
		Mtemp = N - Mtemp;
		NyqRegion = NyqRegion + 1;
		if (Mtemp<0)
		{
			Mtemp = (Mtemp * (-1));
		}
	}           
	M = (int)Mtemp;
	return M;
}

//=============================================================================
static StringS FindFreqUnits(StringS Header)
{
    /* Find The Frequency Units In A String */
    string header = static_cast<string>(Header);
    transform(header.begin(), header.end(), header.begin(), ::tolower);
    string possible_units[] = { "ghz", "mhz", "khz", "hz", "dsa_setting" };
    for (int count = 0; count < 5; ++count)
        if (header.find(possible_units[count]) != string::npos)
            return static_cast<StringS>(possible_units[count].c_str());
        		
    cout << "Invalid Frequency Units: " << Header << endl;
    return static_cast<StringS>("");
}
//===================================================================================
static double FreqMultiplier(StringS FreqUnit)
{
    /* Returns The Frequency Multiplier For Unit Conversions */
    string freq_unit = static_cast<string>(FreqUnit);
    transform(freq_unit.begin(), freq_unit.end(), freq_unit.begin(), ::tolower);
    if (freq_unit == "ghz")
        return 1e9;
    else if (freq_unit == "mhz")
        return 1e6;
    else if (freq_unit == "khz")
        return 1e3;
    else if (freq_unit == "hz")
        return 1;
    else if (freq_unit == "dsa_setting")
        return 1;

    cout << "Invalid Frequency Units" << endl;
    return 0;
}

//==============================================================================
FloatS2D Globals::ReadSrcFile(StringS File, StringS NewUnits)
{
    /* Parses In Test Data Including Limits */
    StringS freq_units; 
    string line, string_data;    
    string::size_type delimiter;
    double data, freq_multiplier;
    int count, row, column, columns;
    
    

    FloatS1D line_data(0);
    FloatS2D output_data(0, 0);

    ifstream myFile;

    myFile.open(File);
    if (!myFile.is_open())
    {
        cout << "Cannot Open File: " << File << endl;
        return output_data;
    }
    row = 0;
    columns = 0;
    while (!myFile.eof())
    {
        column = 0;
        getline(myFile, line);
        if (line == "")
            break;
        while (line.length() > 0)
        {
            delimiter = line.find(' ');
            if (delimiter == string::npos)
                delimiter = line.find('\t');

            if (delimiter != string::npos)
            {
                count = delimiter;
                while (line[count] == ' ' || line[count] == '\t')
                    ++count;
                if (count != delimiter)
                    delimiter = count;
                string_data = line.substr(0, delimiter - 1);
                line = line.substr(delimiter);
            }
            else
            {
                string_data = line;
                line = "";
            }
            if (row == 0)
            {
                freq_units = FindFreqUnits(static_cast<StringS>(string_data.c_str()));
                freq_multiplier = FreqMultiplier(freq_units) / FreqMultiplier(NewUnits);
                break;
            }
            istringstream linestream(string_data);
            if (!(linestream >> data))
            {
                cout << "Invalid Data" << endl;
                output_data.Clear();
                return output_data;
            }
            if (column >= columns)
                line_data.Resize(column + 1);
            if (column == 0)
                data = data * freq_multiplier;
            line_data[column++] = data;
        }
        if (row == 0)
        {
            ++row;
            continue;
        }
        if (columns == 0)
            columns = line_data.GetSize();
        else if (column != columns)
        {
            cout << "Column Length Mismatch" <<endl;
            output_data.Clear();
            return output_data;
        }
        output_data.Resize(row, columns);
        output_data[row - 1] = line_data;
        ++row;
    }
    return output_data;
}
//======================================================================
StringS1D Globals::SearchSrcFiles(StringS1D Headers, StringS Directory)
{
    /* Looks For Files That Contain Any Of The Headers In The Specified Directory */
    int i;
    DIR *dir;
    string fname, header;
    struct dirent *ent;
    dir = opendir(Directory); // launch tester from Directory containing una file and source code
    StringS1D outputFiles(Headers.GetSize(), "");

    struct stat file_1, file_2;
    
    if (dir == NULL)
    {
        cout << "Invalid Directory" << endl;
        cout << "launch tester from Directory containing una file and source code" << endl;
        outputFiles.Clear();
    }
    while ((ent = readdir(dir)) != NULL)
    {
        for (i = 0; i < Headers.GetSize(); ++i)
        {
            fname = static_cast<string>(ent->d_name);
            header = static_cast<string>(Headers[i]);

            if (fname.find(".xls") != string::npos)
                break;

            transform(fname.begin(), fname.end(), fname.begin(), ::tolower);
            transform(header.begin(), header.end(), header.begin(), ::tolower);
            //if (outputFiles[i] != "")
                //continue;
            if (fname.find(header) != string::npos)
            {
                if (outputFiles[i] == "")
                    outputFiles[i] = Directory + ent->d_name;
                else
                {
                    if (!stat(outputFiles[i], &file_1) && !stat(Directory + ent->d_name, &file_2))
                    {
                        if (difftime(file_1.st_mtime, file_2.st_mtime) < 0)
                            /* File_2 Was Modified More Recently */
                            outputFiles[i] = Directory + ent->d_name;
                    }
                    else
                    {
                        cout << "File Doesn't Exist" << endl;
                        outputFiles.Clear();
                        return outputFiles;
                    }
                }
                break;
            }
        } 
    }
    for (i = 0; i < Headers.GetSize(); ++i)
        if (outputFiles[i] == "")
          {
              cout << "Error: Not All Files Where Found" << endl;
              cout << "File Not Found: " << Headers[i] << endl;
              outputFiles.Clear();
              break;
          }
    closedir(dir);
    return outputFiles;
}
//=======================================================================
StringS Globals::SearchSrcFile(StringS FileName, StringS Directory)
{
    StringS1D tempfname(1), tempoutput(1);
    tempfname[0] = FileName;

    tempoutput = Globals::SearchSrcFiles(tempfname, Directory);

    return tempoutput[0];
}

//===========================================================================
StringS DateTimeStamp()
{
  StringS TimeStamp = "";
  UnsignedS Month; 
  UnsignedS Day; 
  UnsignedS Year;
  UnsignedS Hour;
  UnsignedS Minute; 
  UnsignedS Second; 
  TIME.GetDate (Month, Day, Year );
  TIME.GetTime (Hour, Minute, Second );
  TimeStamp = Year.GetText() + "-"+ Month.GetText() + "-" + Day.GetText()+ "_" + Hour.GetText() + "-"+ Minute.GetText() + "-"+ Second.GetText(); 
  return TimeStamp;
 }
 //===============================================================================
 StringS BoardSerVerRev(IntS slot)
 {
  
    //BoardInfoStruct boardID = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    //UnsignedS partNum = boardID.PartNumber;
  
    StringS boardSer = "";
    StringS boardRev = "";
    StringS boardVer = "";
    StringS boardSerVerRev = "";
    // boardSer = SYSTEMDIAG.GetInstrumentSerialNumber(slot);
    boardSer = SYSTEMDIAG.ReadSerialNumber(slot);
    boardVer = SYSTEMDIAG.ReadBoardVersion(slot);
    boardRev = SYSTEMDIAG.ReadBoardRevision(slot);
    boardSerVerRev = boardSer + "-" + boardVer + "-" + boardRev + "_";
    //StringS GetInstrumentPartNumber(IntS slot);
    //ReadSerialNumber(const UnsignedS& Slot, const UnsignedS& Address = 0x0001);
    // returns the board version
		//static StringS ReadBoardVersion(const UnsignedS& Slot, const UnsignedS& Address = 0x0001);
		// returns the board revision
		//static StringS ReadBoardRevision(const UnsignedS& Slot, const UnsignedS& Address = 0x0001);

    return boardSerVerRev;
 }
 //========================================================================================
 
 //float THD (int numPoints, int toneBin, int nHarmonics, float *powerSpec, int *outBinHarm, float *outHarmArray)
 //FloatS measureTHD  (int numPoints, int toneBin, int nHarmonics, BoolS , int *outBinHarm, float *outHarmArray)
 //(numPoints, toneBin, inmHarms, inArray, inDB, lowerInBandBin , UpperInBandBin);
 FloatS  measureTHDLocal  (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D timeArray, FloatS1D outHarmArray, BoolS inDB, IntS lowerInBandBin, IntS UpperInBandBin)
 {
  FloatS harmonicPwr = 0.0;
  FloatS local_THD_dB = 0;
  int index = 0;
  int bin   = 0;
  int i     = 0;
  int imageBand = 0;
  int image = 0;
  int tempBin = 0;
  int toneBin = fundBin;
  FloatS1D powerSpec(inPoints);
  Pwrfft (inPoints, false, timeArray , powerSpec);
  for(index = 2, i = 0; index <= numHarms; index++, i++)  //number of harmonic is 7  
  { 
	bin = ((index*toneBin)%inPoints);
	if(bin > inPoints/2)
    {
		bin = inPoints - bin;
		imageBand = (int)(2*bin/inPoints - 0.5);
		image = (int)(bin - imageBand*inPoints/2);
		if ((imageBand%2) == 0)
		{
			bin = image;
		}
		else
		{
			bin = inPoints/2 - image;
		}
	}
	if(bin == inPoints)
	{
		harmonicPwr = harmonicPwr + (0.5*powerSpec[bin]);
	}
	//if((bin != 0)&&(bin != toneBin)&&(bin != tempBin))
		if((bin != 0)&&(bin != toneBin)&&(bin != tempBin) && (bin != (int)(inPoints/2)))
	{
		harmonicPwr = harmonicPwr + powerSpec[bin];
		outHarmArray[i] = (float) 10*log10(powerSpec[bin]/powerSpec[toneBin]);
		tempBin = bin;
	}
	else
	{
		;
	}
	//outBinHarm[i] = bin;
  }
  local_THD_dB   = (float) 10*log10(harmonicPwr / powerSpec[toneBin]); 
  return (local_THD_dB);
}
//===FUNCTION FOR COAXIAL RELAY USE OVI TO CONTROL=============================
//===Init=====================================================



void ExtCoaxControl(FloatS Ftone, BoolS filter, BoolS Debug, BoolS Factory)
{
//PinML MyOviPins = "OVI1+OVI2+OVI3+OVI4+OVI5+OVI6+OVI7+OVI8";
//PinML MyOviCbits = "OVICBIT1+OVICBIT2+OVICBIT3+OVICBIT4+OVICBIT5+OVICBIT6+OVICBIT7+OVICBIT8"; 
StringS testSlot ;
StringS testerType= SYS.GetTestHeadType();

PinML MyCbits ;

    if (testerType == "DMDx"){
        MyCbits = "Slot0_CBIT_1+Slot0_CBIT_2+Slot0_CBIT_3+Slot0_CBIT_4+Slot0_CBIT_5+Slot0_CBIT_6+Slot0_CBIT_7+Slot0_CBIT_8+Slot0_CBIT_41+Slot0_CBIT_42+Slot0_CBIT_43+Slot0_CBIT_44+Slot0_CBIT_45+Slot0_CBIT_46+Slot0_CBIT_47+Slot0_CBIT_48";
        testSlot = "Slot0";}
    else if (testerType == "DX"){
        MyCbits = "Slot2_CBIT_1+Slot2_CBIT_2+Slot2_CBIT_3+Slot2_CBIT_4+Slot2_CBIT_5+Slot2_CBIT_6+Slot2_CBIT_7+Slot2_CBIT_8";
        //testSlot = "Slot2";
        //MyCbits = "OVICBIT1+OVICBIT2+OVICBIT3+OVICBIT4+OVICBIT5+OVICBIT6+OVICBIT7+OVICBIT8";
        testSlot = "Slot2";
        }


 //VI.Initialize(MyOviPins);
 CBIT.Open(MyCbits);
 
 //***********
 /////////////////////////////////////////////////////////
 //Coaxial Filters
// PinM DutPowerPin = "Slot0_P12V_1";
// //DutPowerPin = "SDUP12V1";
// if (DutPowerPin.Valid())
// {
//    SYS.EnableDUTPower(DutPowerPin);
//    cout << "Enabling 12 V Supply for Ext Relays.." << endl;
//    TIME.Wait(1.0);
// }
 
 
 
  if((filter)&& (Factory))
// if(digTest == TRUE && (digConnect == DIGHSB_CONN_DUT_SE_N_B))
		{
			if(Ftone <=1.9e6 ){	
			 if (testerType == "DMDx"){
            PinM cbit1 = testSlot+"_CBIT_1";   //1.9 MHz LPF
			PinM cbit41 = testSlot+"_CBIT_41";   //1.9 MHz LPF
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit1); //Close Port on Filter Receiver     
            CBIT.Close(cbit41); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 1.9MHz");}}
			
			if (testerType == "DX"){
			PinM cbit1 = testSlot+"_CBIT_1";   //1.9 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit1); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 1.9MHz");}}
			}
             
        else if(Ftone >=1.9e6		&& Ftone <5.6e6){ 
		    if (testerType == "DMDx"){
            PinM cbit2 = testSlot+"_CBIT_2";
            PinM cbit42 = testSlot+"_CBIT_42"; 
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit2);//Close Port on Filter Receiver    
           CBIT.Close(cbit42); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 5.0 MHz");}}        //6.4 MHz LPF
            
			if (testerType == "DX"){
			PinM cbit2 = testSlot+"_CBIT_2";   //5 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit2); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 5.0MHz");}}
			}
			
        else if(Ftone >=5.6e6		&& Ftone <10.1e6){  
            if (testerType == "DMDx"){
			PinM cbit3 = testSlot+"_CBIT_3";
            PinM cbit43 = testSlot+"_CBIT_43";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit3); //Close Port on Filter Receiver     
            CBIT.Close(cbit43); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 10.0 MHz");}}        //10.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit3 = testSlot+"_CBIT_3";   //10 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit3); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 10.0MHz");}}
			}		
			
        else if(Ftone >=10.1e6	&& Ftone <15e6){ 
			if (testerType == "DMDx"){
                PinM cbit4 = testSlot+"_CBIT_4";
                PinM cbit44 = testSlot+"_CBIT_44";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit4); //Close Port on Filter Receiver     
            CBIT.Close(cbit44); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 15.0 MHz");}}        //16.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit4 = testSlot+"_CBIT_4";   //15 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit4); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 15.0MHz");}}
			}
			
        else if(Ftone >=15e6	&& Ftone <25e6){ 
			if (testerType == "DMDx"){
            PinM cbit5 = testSlot+"_CBIT_5";
            PinM cbit45 = testSlot+"_CBIT_45";		  
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit5); //Close Port on Filter Receiver      
            CBIT.Close(cbit45); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 22.0 MHz");}}
			
			if (testerType == "DX"){
			PinM cbit5 = testSlot+"_CBIT_5";   //22 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit5); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 22.0MHz");}}
			}
			
        else if(Ftone >=25e6	&& Ftone <52e6){ 
		     if (testerType == "DMDx"){ 
                PinM cbit6 = testSlot+"_CBIT_6";
                PinM cbit46 = testSlot+"_CBIT_46";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit6); //Close Port on Filter Receiver     
            CBIT.Close(cbit46); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 48.0 MHz");}}        //40.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit6 = testSlot+"_CBIT_6";   //22 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit6); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 48.0MHz");}}
			}
			
        else if(Ftone >=52e6	&& Ftone <=60e6){ 
	          if (testerType == "DMDx"){
              PinM cbit7 = testSlot+"_CBIT_7";
              PinM cbit47 = testSlot+"_CBIT_47";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit7); //Close Port on Filter Receiver   
            CBIT.Close(cbit47); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 60.0 MHz");}}
			
			if (testerType == "DX"){
			PinM cbit7 = testSlot+"_CBIT_7";   //60 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit7); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 60.0MHz");}}
			}
			
        else if(Ftone >60e6  ){                 
			if (testerType == "DMDx"){ 
             PinM cbit8 = testSlot+"_CBIT_8";
            PinM cbit48 = testSlot+"_CBIT_48";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit8); //Close Port on Filter Receiver      
            CBIT.Close(cbit48); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to Bypass");}} //100.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit8 = testSlot+"_CBIT_8";   //100 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit8); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 100.0MHz");}}
			}
			
			
        else ;
            
            
		}

 ////////////////////////////////////////////////////////
 else if((filter)&& (!Factory))
// if(digTest == TRUE && (digConnect == DIGHSB_CONN_DUT_SE_N_B))
		{
			if(Ftone <=1.9e6 ){	
			 if (testerType == "DMDx"){
            PinM cbit1 = testSlot+"_CBIT_1";   //1.9 MHz LPF
			PinM cbit41 = testSlot+"_CBIT_41";   //1.9 MHz LPF
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit1); //Close Port on Filter Receiver     
            CBIT.Close(cbit41); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 1.9MHz");}}
			
			if (testerType == "DX"){
			PinM cbit1 = testSlot+"_CBIT_1";   //1.9 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit1); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 1.9MHz");}}
			}
             
        else if(Ftone >=1.9e6		&& Ftone <5.6e6){ 
		    if (testerType == "DMDx"){
            PinM cbit2 = testSlot+"_CBIT_2";
            PinM cbit42 = testSlot+"_CBIT_42"; 
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit2);//Close Port on Filter Receiver    
           CBIT.Close(cbit42); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 5.0 MHz");}}        //6.4 MHz LPF
            
			if (testerType == "DX"){
			PinM cbit2 = testSlot+"_CBIT_2";   //5 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit2); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 5.0MHz");}}
			}
			
        else if(Ftone >=5.6e6		&& Ftone <10.1e6){  
            if (testerType == "DMDx"){
			PinM cbit3 = testSlot+"_CBIT_3";
            PinM cbit43 = testSlot+"_CBIT_43";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit3); //Close Port on Filter Receiver     
            CBIT.Close(cbit43); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 10.0 MHz");}}        //10.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit3 = testSlot+"_CBIT_3";   //10 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit3); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 10.0MHz");}}
			}		
			
        else if(Ftone >=10.1e6	&& Ftone <15e6){ 
			if (testerType == "DMDx"){
                PinM cbit4 = testSlot+"_CBIT_4";
                PinM cbit44 = testSlot+"_CBIT_44";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit4); //Close Port on Filter Receiver     
            CBIT.Close(cbit44); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 15.0 MHz");}}        //16.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit4 = testSlot+"_CBIT_4";   //15 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit4); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 15.0MHz");}}
			}
			
        else if(Ftone >=15e6	&& Ftone <25e6){ 
			if (testerType == "DMDx"){
            PinM cbit5 = testSlot+"_CBIT_5";
            PinM cbit45 = testSlot+"_CBIT_45";		  
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit5); //Close Port on Filter Receiver      
            CBIT.Close(cbit45); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 22.0 MHz");}}
			
			if (testerType == "DX"){
			PinM cbit5 = testSlot+"_CBIT_5";   //22 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit5); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 22.0MHz");}}
			}
			
        else if(Ftone >=25e6	&& Ftone <52e6){ 
		     if (testerType == "DMDx"){ 
                PinM cbit6 = testSlot+"_CBIT_6";
                PinM cbit46 = testSlot+"_CBIT_46";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit6); //Close Port on Filter Receiver     
            CBIT.Close(cbit46); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 48.0 MHz");}}        //40.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit6 = testSlot+"_CBIT_6";   //22 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit6); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 48.0MHz");}}
			}
			
        else if(Ftone >=52e6	&& Ftone <=60e6){ 
	          if (testerType == "DMDx"){
              PinM cbit7 = testSlot+"_CBIT_7";
              PinM cbit47 = testSlot+"_CBIT_47";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit7); //Close Port on Filter Receiver   
            CBIT.Close(cbit47); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 60.0 MHz");}}
			
			if (testerType == "DX"){
			PinM cbit7 = testSlot+"_CBIT_7";   //60 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit7); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 60.0MHz");}}
			}
			
        else if(Ftone >60e6  ){                 
			if (testerType == "DMDx"){ 
             PinM cbit8 = testSlot+"_CBIT_8";
            PinM cbit48 = testSlot+"_CBIT_48";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit8); //Close Port on Filter Receiver      
            CBIT.Close(cbit48); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to Bypass");}} //100.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit8 = testSlot+"_CBIT_8";   //100 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit8); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 100.0MHz");}}
			}
        else ;
            
            
		}
  if (!filter){  
  
  if (testerType == "DMDx"){ 
  PinM cbit8 = testSlot+"_CBIT_8";
  PinM cbit48 = testSlot+"_CBIT_48";
  CBIT.Open(MyCbits);
  CBIT.Close(cbit8); //Close Port on Filter Receiver
  CBIT.Close(cbit48); //Close Port on Filter Relay
  if (Debug){
   DLOG.Text("                           External LPFilter set to Bypass");}}
  
   			if (testerType == "DX"){
			PinM cbit8 = testSlot+"_CBIT_8";   //Bypass
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit8); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
           DLOG.Text("                           External LPFilter set to Bypass");}}    
 
} if((filter)&& (Factory))
// if(digTest == TRUE && (digConnect == DIGHSB_CONN_DUT_SE_N_B))
		{
			if(Ftone <=1.9e6 ){	
			 if (testerType == "DMDx"){
            PinM cbit1 = testSlot+"_CBIT_1";   //1.9 MHz LPF
			PinM cbit41 = testSlot+"_CBIT_41";   //1.9 MHz LPF
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit1); //Close Port on Filter Receiver     
            CBIT.Close(cbit41); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 1.9MHz");}}
			
			if (testerType == "DX"){
			PinM cbit1 = testSlot+"_CBIT_1";   //1.9 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit1); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 1.9MHz");}}
			}
             
        else if(Ftone >=1.9e6		&& Ftone <5.6e6){ 
		    if (testerType == "DMDx"){
            PinM cbit2 = testSlot+"_CBIT_2";
            PinM cbit42 = testSlot+"_CBIT_42"; 
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit2);//Close Port on Filter Receiver    
           CBIT.Close(cbit42); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 5.0 MHz");}}        //6.4 MHz LPF
            
			if (testerType == "DX"){
			PinM cbit2 = testSlot+"_CBIT_2";   //5 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit2); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 5.0MHz");}}
			}
			
        else if(Ftone >=5.6e6		&& Ftone <10.1e6){  
            if (testerType == "DMDx"){
			PinM cbit3 = testSlot+"_CBIT_3";
            PinM cbit43 = testSlot+"_CBIT_43";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit3); //Close Port on Filter Receiver     
            CBIT.Close(cbit43); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 10.0 MHz");}}        //10.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit3 = testSlot+"_CBIT_3";   //10 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit3); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 10.0MHz");}}
			}		
			
        else if(Ftone >=10.1e6	&& Ftone <15e6){ 
			if (testerType == "DMDx"){
                PinM cbit4 = testSlot+"_CBIT_4";
                PinM cbit44 = testSlot+"_CBIT_44";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit4); //Close Port on Filter Receiver     
            CBIT.Close(cbit44); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 15.0 MHz");}}        //16.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit4 = testSlot+"_CBIT_4";   //15 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit4); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 15.0MHz");}}
			}
			
        else if(Ftone >=15e6	&& Ftone <25e6){ 
			if (testerType == "DMDx"){
            PinM cbit5 = testSlot+"_CBIT_5";
            PinM cbit45 = testSlot+"_CBIT_45";		  
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit5); //Close Port on Filter Receiver      
            CBIT.Close(cbit45); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 22.0 MHz");}}
			
			if (testerType == "DX"){
			PinM cbit5 = testSlot+"_CBIT_5";   //22 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit5); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 22.0MHz");}}
			}
			
        else if(Ftone >=25e6	&& Ftone <52e6){ 
		     if (testerType == "DMDx"){ 
                PinM cbit6 = testSlot+"_CBIT_6";
                PinM cbit46 = testSlot+"_CBIT_46";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit6); //Close Port on Filter Receiver     
            CBIT.Close(cbit46); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 48.0 MHz");}}        //40.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit6 = testSlot+"_CBIT_6";   //22 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit6); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 48.0MHz");}}
			}
			
        else if(Ftone >=52e6	&& Ftone <=60e6){ 
	          if (testerType == "DMDx"){
              PinM cbit7 = testSlot+"_CBIT_7";
              PinM cbit47 = testSlot+"_CBIT_47";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit7); //Close Port on Filter Receiver   
            CBIT.Close(cbit47); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 60.0 MHz");}}
			
			if (testerType == "DX"){
			PinM cbit7 = testSlot+"_CBIT_7";   //60 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit7); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 60.0MHz");}}
			}
			
        else if(Ftone >60e6  ){                 
			if (testerType == "DMDx"){ 
             PinM cbit8 = testSlot+"_CBIT_8";
            PinM cbit48 = testSlot+"_CBIT_48";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit8); //Close Port on Filter Receiver      
            CBIT.Close(cbit48); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to Bypass");}} //100.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit8 = testSlot+"_CBIT_8";   //100 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit8); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 100.0MHz");}}
			}
			
			
        else ;
            
            
		}

 ////////////////////////////////////////////////////////
 else if((filter)&& (!Factory))
// if(digTest == TRUE && (digConnect == DIGHSB_CONN_DUT_SE_N_B))
		{
			if(Ftone <=1.9e6 ){	
			 if (testerType == "DMDx"){
            PinM cbit1 = testSlot+"_CBIT_1";   //1.9 MHz LPF
			PinM cbit41 = testSlot+"_CBIT_41";   //1.9 MHz LPF
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit1); //Close Port on Filter Receiver     
            CBIT.Close(cbit41); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 1.9MHz");}}
			
			if (testerType == "DX"){
			PinM cbit1 = testSlot+"_CBIT_1";   //1.9 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit1); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 1.9MHz");}}
			}
             
        else if(Ftone >=1.9e6		&& Ftone <5.6e6){ 
		    if (testerType == "DMDx"){
            PinM cbit2 = testSlot+"_CBIT_2";
            PinM cbit42 = testSlot+"_CBIT_42"; 
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit2);//Close Port on Filter Receiver    
           CBIT.Close(cbit42); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 5.0 MHz");}}        //6.4 MHz LPF
            
			if (testerType == "DX"){
			PinM cbit2 = testSlot+"_CBIT_2";   //5 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit2); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 5.0MHz");}}
			}
			
        else if(Ftone >=5.6e6		&& Ftone <10.1e6){  
            if (testerType == "DMDx"){
			PinM cbit3 = testSlot+"_CBIT_3";
            PinM cbit43 = testSlot+"_CBIT_43";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit3); //Close Port on Filter Receiver     
            CBIT.Close(cbit43); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 10.0 MHz");}}        //10.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit3 = testSlot+"_CBIT_3";   //10 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit3); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 10.0MHz");}}
			}		
			
        else if(Ftone >=10.1e6	&& Ftone <15e6){ 
			if (testerType == "DMDx"){
                PinM cbit4 = testSlot+"_CBIT_4";
                PinM cbit44 = testSlot+"_CBIT_44";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit4); //Close Port on Filter Receiver     
            CBIT.Close(cbit44); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 15.0 MHz");}}        //16.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit4 = testSlot+"_CBIT_4";   //15 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit4); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 15.0MHz");}}
			}
			
        else if(Ftone >=15e6	&& Ftone <25e6){ 
			if (testerType == "DMDx"){
            PinM cbit5 = testSlot+"_CBIT_5";
            PinM cbit45 = testSlot+"_CBIT_45";		  
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit5); //Close Port on Filter Receiver      
            CBIT.Close(cbit45); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 22.0 MHz");}}
			
			if (testerType == "DX"){
			PinM cbit5 = testSlot+"_CBIT_5";   //22 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit5); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 22.0MHz");}}
			}
			
        else if(Ftone >=25e6	&& Ftone <52e6){ 
		     if (testerType == "DMDx"){ 
                PinM cbit6 = testSlot+"_CBIT_6";
                PinM cbit46 = testSlot+"_CBIT_46";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit6); //Close Port on Filter Receiver     
            CBIT.Close(cbit46); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 48.0 MHz");}}        //40.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit6 = testSlot+"_CBIT_6";   //22 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit6); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 48.0MHz");}}
			}
			
        else if(Ftone >=52e6	&& Ftone <=60e6){ 
	          if (testerType == "DMDx"){
              PinM cbit7 = testSlot+"_CBIT_7";
              PinM cbit47 = testSlot+"_CBIT_47";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit7); //Close Port on Filter Receiver   
            CBIT.Close(cbit47); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 60.0 MHz");}}
			
			if (testerType == "DX"){
			PinM cbit7 = testSlot+"_CBIT_7";   //60 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit7); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 60.0MHz");}}
			}
			
        else if(Ftone >60e6  ){                 
			if (testerType == "DMDx"){ 
             PinM cbit8 = testSlot+"_CBIT_8";
            PinM cbit48 = testSlot+"_CBIT_48";
            CBIT.Open(MyCbits);
            TIME.Wait(0.2);
			CBIT.Close(cbit8); //Close Port on Filter Receiver      
            CBIT.Close(cbit48); //Close Port on Filter Relay
            TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to Bypass");}} //100.0 MHz LPF
			
			if (testerType == "DX"){
			PinM cbit8 = testSlot+"_CBIT_8";   //100 MHz LPF
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit8); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
            DLOG.Text("                           External LPFilter set to 100.0MHz");}}
			}
        else ;                      
		}
  if (!filter){  
  
  if (testerType == "DMDx"){ 
  PinM cbit8 = testSlot+"_CBIT_8";
  PinM cbit48 = testSlot+"_CBIT_48";
  CBIT.Open(MyCbits);
  CBIT.Close(cbit8); //Close Port on Filter Receiver
  CBIT.Close(cbit48); //Close Port on Filter Relay
  if (Debug){
   DLOG.Text("                           External LPFilter set to Bypass");}}
  
   			if (testerType == "DX"){
			PinM cbit8 = testSlot+"_CBIT_8";   //Bypass
			CBIT.Open(MyCbits); //Open Ports on Filter Relays
            TIME.Wait(0.2);
			CBIT.Close(cbit8); //Close Ports on Filter Relays   
			TIME.Wait(0.2);
            if (Debug){
           DLOG.Text("                           External LPFilter set to Bypass");}}    
 
}
}
IntS PromptUserForOk(std::string message)
{

    int returnval = 0;

    StringS stringval;
    IO.Print(IO.Stdout, "\n");
    IO.Print(IO.Stdout, "***********************************\n");
    IO.Print(IO.Stdout, StringS(message.c_str()));
    IO.Print(IO.Stdout, "***********************************\n");
    while(!(stringval=="ok" || stringval == "OK" || stringval == "q" || stringval == "Q"))
    {
        IO.Print(IO.Stdout, "Type \"OK\"  and hit ENTER to continue or \"Q\" to Quit\n");
        IO.Print(IO.Stdout, "");
        returnval = IO.Scan(IO.Stdin, "%s", stringval);
        if(stringval == "q" || stringval == "Q"){
        returnval = 0;}
     
        
    }
     
    return(returnval);
    
    
    
}


BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit)
{
	StringS 	MyReturnString;
	BoolS 		ContinueStatus = true;

	if(PreviousQuit)    /// NO NEED to Ask again if already quit
	{
		ContinueStatus = false;
		return ContinueStatus;
	}

	if (NoNeedToPromptUser)
	{
		ContinueStatus = true;
		return ContinueStatus;
	}

	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	DLOG.Text("\n");
	DLOG.Text(OperatorString);

	IO.Flush(IO.Stdout);
	
	IO.Scan(IO.Stdin, "%s",MyReturnString);
	
	if(MyReturnString == "q" || MyReturnString == "Q")
	{
		IO.Print(IO.Stdout, "Program Quit by Operator");
		ContinueStatus = false;
		PreviousQuit = true;
	}

	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);
	
	return ContinueStatus;
}


UnsignedS GetUserInputPowerdown(StringS OperatorString)
// Returns 0 when Continue with Power On
// Returns 1 when Power Off & Quit
// Returns 2 when Quit & Leave Power On
{
	StringS 	MyReturnString;
	UnsignedS	ContinueStatus = 0;
        
	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	cout << endl << OperatorString << endl;
	
	IO.Scan(IO.Stdin, "%s",MyReturnString);
	
	if(MyReturnString == "q" || MyReturnString == "Q")
	{
		cout<<"Program Quit by Operator";
		ContinueStatus = 1;
	}
	
	if(MyReturnString == "c" || MyReturnString == "C")
	{
		ContinueStatus = 2;
	}
   	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	return ContinueStatus;
}


//TMResultS ContinueTests_or_PowerDown()
TMResultS ContinueTests()
{
	TMResultS Test_Result = TM_FAIL;

	StringS CommandString = "Hit Enter to Continue with ModTest Program \n or,\nHit 'Q' To Exit";
	TMResultS           tst_rslt        = TM_FAIL;

	UnsignedS PowerDownUserInput = GetUserInputPowerdown(CommandString);
	if (!PowerDownUserInput)
	{
		tst_rslt = TM_PASS;
		cout << endl;
		cout << "Continuing with DUT Power ON", cout << endl;
		cout << endl;
	}
	if(PowerDownUserInput == 1)
	{
		tst_rslt = TM_FAIL;
		
	}
	if(PowerDownUserInput == 2)
	{
		tst_rslt = TM_FAIL;
//		cout << endl;
//		cout << "Return Fail & Leaving Power On", cout << endl;
//		cout << endl;
	}
                        
	TIME.Wait(100msec);  
	return tst_rslt;              
}


//===Connect J===============================================================
void CoaxConnect(PinM CoaxRelayJ)
{
  FloatS oviCurrentClampVal = 0.001; //1A range
  FloatS oivCurrentClampSink = -1.0;
  FloatS tempCurrentClamp   = 0.001; //1ma
  FloatS oviSetVoltage = 0.0;
  FloatS CoaxOFF       = 0.0; 
  FloatS CoaxON        = 5.0; 
  //PinML oviAll = "OVI1+OVI2+OVI3+OVI4+OVI5+OVI6+OVI7+OVI8";
  PinML oviAll = "Slot2_VI_1+Slot2_VI_2+Slot2_VI_3+Slot2_VI_4+Slot2_VI_5+Slot2_VI_6+Slot2_VI_7+Slot2_VI_8";
  PinM  ovi1   = "Slot2_VI_1";
  
    //===Turn on ov1 and disconnect previous unknow all ovi connection 
    VI.Initialize(oviAll);

  
    //===set wanted J connection for switch relay===================================
    VI.SetClampsI(CoaxRelayJ, oviCurrentClampVal, oivCurrentClampSink);
    VI.Connect(CoaxRelayJ,VI_TO_DUT,VI_MODE_LOCAL);
    VI.ForceV(CoaxRelayJ,CoaxON);
   
    VI.Gate(CoaxRelayJ, VI_GATE_ON);
   
    //VI.ForceV(CoaxRelayJ, CoaxOFF);
    
    TIME.Wait(100msec); 
}

PinM JConnections(PinML pin, BoolS MMCX, DSPConnectPathS Connect, StringS& JConn)
{
//   PinM  ovi1   = "SLot2_VI_1";
//   PinM  ovi2   = "SLot2_VI_2";
//   PinM  ovi3   = "SLot2_VI_3";
//   PinM  ovi4   = "SLot2_VI_4";
//   PinM  ovi5   = "SLot2_VI_5";
//   PinM  ovi6   = "SLot2_VI_6";
//   PinM  ovi7   = "SLot2_VI_7";
//   PinM  ovi8   = "SLot2_VI_8";
   
StringS testerType= SYS.GetTestHeadType();

PinML MyCbits ;
StringS testSlot ;

    if (testerType == "DMDx"){
    //MyCbits = "Slot0_CBIT_1+Slot0_CBIT_2+Slot0_CBIT_3+Slot0_CBIT_4+Slot0_CBIT_5+Slot0_CBIT_6+Slot0_CBIT_7+Slot0_CBIT_8";
        //MyCbits = "Slot0_CBIT_9+Slot0_CBIT_10+Slot0_CBIT_11+Slot0_CBIT_12+Slot0_CBIT_13+Slot0_CBIT_14+Slot0_CBIT_15+Slot0_CBIT_16"; 
		
		//****Cbits 9-16 Control Ch1 and Ch2 || Cbits 65-72 control Ch3 and Ch4****
    MyCbits = "Slot0_CBIT_9+Slot0_CBIT_10+Slot0_CBIT_11+Slot0_CBIT_12+Slot0_CBIT_13+Slot0_CBIT_14+Slot0_CBIT_15+Slot0_CBIT_16+Slot0_CBIT_65+Slot0_CBIT_66+Slot0_CBIT_67+Slot0_CBIT_68+Slot0_CBIT_69+Slot0_CBIT_70+Slot0_CBIT_71+Slot0_CBIT_72";
    
        testSlot = "Slot0";}
    else if (testerType == "DX"){
        MyCbits = "Slot2_VI_1+Slot2_VI_2+Slot2_VI_3+Slot2_VI_4+Slot2_VI_5+Slot2_VI_6+Slot2_VI_7+Slot2_VI_8";
        testSlot = "Slot2";}

//PinML MyCbits = "Slot0_CBIT_8+Slot0_CBIT_9+Slot0_CBIT_10+Slot0_CBIT_11+Slot0_CBIT_12+Slot0_CBIT_13+Slot0_CBIT_14+Slot0_CBIT_15"; 

 //VI.Initialize(MyOviPins);
 ///////////CBIT.Open(MyCbits);/////DO we need this?????
   
   PinM  pinslot ;
   PinM  pinslot1;
   IntS channel ;
   //IntS channel, slot ;
   PinM cbit1;
   IntS  slot ;
   
   UnsignedS TNum            = 0;
   
   for( PinMLIter pinIter = pin.Begin(); !pinIter.End(); pinIter += 1)
        {
            channel = (*pinIter).GetSlotChannel()[SITE_1];
            slot = (*pinIter).GetSlotNumber()[SITE_1];
        }
        
        if(pin.GetNumPins() >=2){
        
        //if(channel > 1 ){
        pinslot = pin[0].GetPinM();
        pinslot1 = pin[1].GetPinM();}
        else{
            pinslot = pin[0].GetPinM();
            }

 const char* 	hBirdJconnectors[16] =	{
									"J011", 
									"J013",
  								"J010",
									"J012",
									"J015",
                  "J017",
  								"J014",
									"J016",
                                    
                  "J019",
									"J021",
  								"J018",
									"J020",
									"J023",
                  "J025",
  								"J022",
									"J024"                  
									};
                                    
    StringS1D   HBirdJconnectors(hBirdJconnectors);
    //StringS     JConn;// =HBirdJconnectors[0] ; 
    //Try using this to control SPDT coax relay. Modify MSB board. Remove K9 and K10 connect pin 5 of K2 and K3 to ground
    // Using RFDIAG.SetIFMatrix control K2 OR K3 to short to ground
   // SetIFMatrix - Setups the IF matrix based on input mux # (1-4), output mux # (1-4), gain mode (true or false) and port # (1-2)
	//static void SetIFMatrix(const UnsignedS& Brick, const UnsignedS& Input, const UnsignedS& Output, const BoolS& Gain, const UnsignedS& Port);

    //2Throw
    PinML TwoThrow;
 if (testerType == "DMDx"){
    TwoThrow = "Slot0_CBIT_18+Slot0_CBIT_19";
      //if((pinslot == "DIGHB21")|| (pinslot == "DIGHB22" )||(pinslot == "DIGHB17")|| (pinslot == "DIGHB18" ))
        if((pinslot == "Slot15_DIG_1")|| (pinslot == "Slot15_DIG_2" )||(pinslot == "Slot8_DIG_1")|| (pinslot == "Slot8_DIG_2" )||(pinslot == "Slot7_DIG_1")|| (pinslot == "Slot7_DIG_2" )){
            RFDIAG.SetIFMatrix	(4,1,1,0,1);
            CBIT.Close(TwoThrow[0]);
            CBIT.Open(TwoThrow[1]);
            TIME.Wait(100msec);
            }
        else 
            {
            RFDIAG.SetIFMatrix	(4,1,1,0,2);
            CBIT.Close(TwoThrow[1]);
            CBIT.Open(TwoThrow[0]);
            TIME.Wait(100msec);
            }
    }
    
else if (testerType == "DX"){
   
        //if((pinslot == "DIGHB21")|| (pinslot == "DIGHB22" )||(pinslot == "DIGHB17")|| (pinslot == "DIGHB18" ))
        if((pinslot == "Slot15_DIG_1")|| (pinslot == "Slot15_DIG_2" )||(pinslot == "Slot8_DIG_1")|| (pinslot == "Slot8_DIG_2" )||(pinslot == "Slot7_DIG_1")|| (pinslot == "Slot7_DIG_2" )){
            RFDIAG.SetIFMatrix	(4,1,1,0,1);
            TIME.Wait(100msec);//JConnections
            }
        else 
            {
            RFDIAG.SetIFMatrix	(4,1,1,0,2);
            TIME.Wait(100msec);
            }
}
          
 //////////////////////////////////////////////////////////////////////
 
 //ChannelSteer

   if((channel == 1)&& ((pinslot == "Slot8_DIG_1" )||(pinslot == "Slot15_DIG_1" ) || (pinslot == "Slot7_DIG_1" )))
   {
        if(Connect == DSP_TO_COAX2){
            if(MMCX)             
            {IO.Print(IO.Stdout,"Connecting Cables to "+ HBirdJconnectors[0] +" \n");
                JConn =HBirdJconnectors[0]; //"Connect Cables to J011"
             if (testerType == "DMDx"){  
                CBitPath(0);
                 }
             else if     
                (testerType == "DX"){ 
                 //CoaxConnect(MyCbits[0]);
                 }                             
               }
                   else{
                IO.Print(IO.Stdout,"Connecting Cables to "+ HBirdJconnectors[1] + "\n");
                JConn =HBirdJconnectors[1]; //"Connect Cables to J012"
                if (testerType == "DMDx"){  
                    CBitPath(7);
                    }
                else if (testerType == "DX"){ 
                   //CoaxConnect(MyCbits[7]);
                   }
				}
               
            
               }  //JO13
        else if (Connect == DSP_TO_COAX1){
          if(MMCX){IO.Print(IO.Stdout,"Connecting Cables to "+ HBirdJconnectors[2] +" \n");
          JConn =HBirdJconnectors[2]; //"Connect Cables to J013"
                if (testerType == "DMDx"){   
                    CBitPath(1);
                    }
                else if (testerType == "DX"){ 
                    //CoaxConnect(MyCbits[1]);
                    }          
          
            
          } //J010
            else{
            IO.Print(IO.Stdout,"Connecting Cables to "+ HBirdJconnectors[3] +" \n");
            JConn =HBirdJconnectors[3]; //"Connect Cables to J010"
                if (testerType == "DMDx"){  
                    CBitPath(6);
                    }
                else if (testerType == "DX"){ 
                   // CoaxConnect(MyCbits[6]);
                    }      
           
            
           } //J012
        TNum = 1000000;}
        }
    

     if((channel == 2)&& ((pinslot == "Slot8_DIG_2" )||(pinslot == "Slot15_DIG_2" )||(pinslot == "Slot7_DIG_2" ))){
      if(Connect == DSP_TO_COAX2){
            if(MMCX){IO.Print(IO.Stdout,"Connecting Cables to "+ HBirdJconnectors[4] +" \n");
            JConn =HBirdJconnectors[4]; //"Connect Cables to J015"
			//J015
                if (testerType == "DMDx"){  
                    CBitPath(2);                    
                    }
                else if (testerType == "DX"){ 
                   // cbit1 = "SLot2_VI_3";
                   // CoaxConnect(MyCbits[2]);
                    }           
          

           }
		   //J017
            else{
                IO.Print(IO.Stdout,"Connecting Cables to "+ HBirdJconnectors[5] +"\n");
                JConn =HBirdJconnectors[5]; //"Connect Cables to J017"
                if (testerType == "DMDx"){  
                    CBitPath(5);
                    }
                else if (testerType == "DX"){ 
                    //CoaxConnect(MyCbits[5]);
                    }                   
               
            
               }}
        else if (Connect == DSP_TO_COAX1){
          if(MMCX){IO.Print(IO.Stdout,"Connecting Cables to "+ HBirdJconnectors[6] +" \n");
          JConn =HBirdJconnectors[6]; //"Connect Cables to J014"
		  //J014
                if (testerType == "DMDx"){  
                    cbit1 = "Slot0_CBIT_11"; 
                    CBitPath(3);
                    }
                else if (testerType == "DX"){ 
                   // CoaxConnect(MyCbits[3]);
                    }                 
          
            
          } 
            else{
            IO.Print(IO.Stdout,"Connecting Cables to "+ HBirdJconnectors[7] +" \n"); //"Connect Cables to J016"
            JConn =HBirdJconnectors[7];
			//J016
                if (testerType == "DMDx"){  
                    CBitPath(4);
                    }
                else if (testerType == "DX"){ 
                   // CoaxConnect(MyCbits[4]);
                    }              
                          
           }
        TNum = 1100000;}}
    

    if((channel == 3)&& ((pinslot == "Slot8_DIG_3" )||(pinslot == "Slot15_DIG_3" )||(pinslot == "Slot7_DIG_3" ))){
    
       if(Connect == DSP_TO_COAX2){
            if(MMCX){IO.Print(IO.Stdout,"Connect Cables to "+ HBirdJconnectors[8] +" \n"); //"Connect Cables to J019"
            JConn =HBirdJconnectors[8];
			//J019
                if (testerType == "DMDx"){  
                    CBitPath(8);
                    }
                else if (testerType == "DX"){ 
                   // CoaxConnect(MyCbits[8]);
                    } 
                        
            } 
            else{
                IO.Print(IO.Stdout,"Connect Cables to "+ HBirdJconnectors[9] +" \n"); //"Connect Cables to J021"
                JConn =HBirdJconnectors[9];
			//J021
                if (testerType == "DMDx"){  
                    CBitPath(15);
                    }
                else if (testerType == "DX"){ 
                   // CoaxConnect(MyCbits[15]);
                    } 
                            
               
               }} 
        else if (Connect == DSP_TO_COAX1){
          if(MMCX){IO.Print(IO.Stdout,"Connect Cables to "+ HBirdJconnectors[10] +" \n"); //"Connect Cables to J018"
          JConn =HBirdJconnectors[10];
		  //J018
                if (testerType == "DMDx"){  
                    CBitPath(9);
                    }
                else if (testerType == "DX"){ 
                   // CoaxConnect(MyCbits[9]);
                    } 
        
            
        } 
            else{
            IO.Print(IO.Stdout,"Connect Cables to "+ HBirdJconnectors[11] +" \n"); //"Connect Cables to J020"
            JConn =HBirdJconnectors[11];
			//J020
                if (testerType == "DMDx"){  
                    CBitPath(14);
                    }
                else if (testerType == "DX"){ 
                  // CoaxConnect(MyCbits[14]);
                    } 
         
            
         } //J020
            TNum = 1200000;}}
      

    if((channel == 4)&& ((pinslot == "Slot8_DIG_4" )||(pinslot == "Slot15_DIG_4" )|| (pinslot == "Slot7_DIG_4" ))){
       if(Connect == DSP_TO_COAX2){
            if(MMCX){IO.Print(IO.Stdout,"Connect Cables to "+ HBirdJconnectors[12] +" \n"); //"Connect Cables to J023"
            JConn =HBirdJconnectors[12];
			//J023
                if (testerType == "DMDx"){  
                    CBitPath(10);
                    }
                else if (testerType == "DX"){ 
                  //  CoaxConnect(MyCbits[10]);
                    } 
          
            
          } //J023
            else{  
                IO.Print(IO.Stdout,"Connect Cables to "+ HBirdJconnectors[13] +" \n"); //"Connect Cables to J025"
                JConn =HBirdJconnectors[13];
				//J025
                if (testerType == "DMDx"){  
                    cbit1 = "Slot0_CBIT_13";
                    CBitPath(13);
                    }
                else if (testerType == "DX"){ 
                  //  CoaxConnect(MyCbits[13]);
                    }
             
            
            
             }} //J025
        else if (Connect == DSP_TO_COAX1){
          if(MMCX){IO.Print(IO.Stdout,"Connect Cables to "+ HBirdJconnectors[14] +" \n"); //"Connect Cables to J022"
          JConn =HBirdJconnectors[14];
			//J022		  
                if (testerType == "DMDx"){  
                    cbit1 = "Slot0_CBIT_11"; 
                    CBitPath(11);
                    }
                else if (testerType == "DX"){ 
                  // CoaxConnect(MyCbits[11]); 
                   }
                        
       } //J022
            else{
            IO.Print(IO.Stdout,"Connect Cables to "+ HBirdJconnectors[15] +" \n"); //"Connect Cables to J024"
            JConn =HBirdJconnectors[15];
			//j024
                if (testerType == "DMDx"){  
                    cbit1 = "Slot0_CBIT_12"; 
                    CBitPath(12);
                    }
                else if (testerType == "DX"){ 
                  //  CoaxConnect(MyCbits[12]);
                    }
        
            
        } //J024
        TNum = 1300000;}}
        return pinslot;
        //return JConn;e
     }
     
     
void ConnectMMCX(PinML pin,  DSPConnectPathS Connect)
{
PinM pinslot,pinslot1;

    if(pin.GetNumPins() >=2){
        
        //if(channel > 1 ){
        pinslot = pin[0].GetPinM();
        pinslot1 = pin[1].GetPinM();}
        else{
            pinslot = pin[0].GetPinM();
            }
     
    if(Connect == DSP_TO_COAX1){
    // DSPDIAG.CloseRelay(pinslot,0x040);           /////////////Used to test isolation 3/25/15                                                                                       //pin21 and pin 23   //
    //DSPDIAG.CloseRelay(pinslot,0x060);  //Close relays K024(K084), K035(K080)  (mmcx COAX IFD)  
    DSPDIAG.CloseRelay(pinslot,0x064);  //Close relays K024(K084), K035(K080) KO38 (mmcx COAX IFD) 
                                        //need to close relay K20, K38, K79, K58 for -03 DIGHB
    if(pin.GetNumPins() >=2){
    //if(channel >1){
    //DSPDIAG.OpenRelay(pinslot,0x100); //open K040 K077  
    DSPDIAG.CloseRelay(pinslot,0x064);  //Close relays K024(K084), K035(K080)  (mmcx COAX IFD)  
   // DSPDIAG.OpenRelay(pinslot1,0x100); //open K022 K056  
    DSPDIAG.CloseRelay(pinslot1,0x064);  //Close relays K018(K063), K019(K059) (mmcx COAX IFD) 
    }}
    else if (Connect == DSP_TO_COAX2){  
    //DSPDIAG.OpenRelay(pinslot,0x100); //open K040 K077  
    //DSPDIAG.CloseRelay(pinslot,0x050);  //Close relays K013(K082), K035(K080)  (mmcx COAX IFC)  
    DSPDIAG.CloseRelay(pinslot,0x054); // need to close relay K20, K38, K79, K58 for -03 DIGHB
    if(pin.GetNumPins() >=2){
    //if(channel >1){
    //DSPDIAG.OpenRelay(pinslot,0x100); //open K040 K077  
    DSPDIAG.CloseRelay(pinslot,0x054);  //Close relays K013,(K082) K035(K019)  (mmcx COAX IFC)  
   // DSPDIAG.OpenRelay(pinslot1,0x100); //open K022 K056  
    DSPDIAG.CloseRelay(pinslot1,0x054);  //Close relays K017(K061), K019(K059) (mmcx COAX IFC) 
    }
    }
    
  }    
     
//IntS firmwareRev(pin, cpldRev, fpgaRev)
//{
//unsigned long revision = 0;
//FloatS1D cpldRev(3,0.0);
//FloatS1D fpgaRev(3,0.0);
//    for( PinMLIter pinIter = pin.Begin(); !pinIter.End(); pinIter += 1)
//        {
//            digSlotNum = (*pinIter).GetSlotNumber()[SITE_1];
//        }
//            
//     //FPGA Revision
//		revision = DSPDIAG.GetCPLDRevision(pinslot);
//	 IO.Print(commentString, "CPLD Revision %hu.%hu.%hu, DigHBSlot%u  ", (UnsignedS)((revision >> 16) & 0xFF), (UnsignedS)((revision >> 8) & 0xFF), (UnsignedS)(revision & 0xFF), digSlotNum);
//   cpldRev[0] = (UnsignedS)((revision >> 16) & 0xFF);
//   cpldRev[1] = (UnsignedS)((revision >> 8) & 0xFF);
//   cpldRev[2] = (UnsignedS)revision  & 0xFF;
//   
//		revision = DSPDIAG.GetFPGARevision(pinslot);
//		IO.Print(commentString, "FPGA Revision %hu.%hu.%hu, DigHBSlot%u ", (UnsignedS)((revision >> 16) & 0xFF), (UnsignedS)((revision >> 8) & 0xFF), (UnsignedS)(revision & 0xFF), digSlotNum);
//	
//   fpgaRev[0] = (UnsignedS)((revision >> 16) & 0xFF);
//   fpgaRev[1]= (UnsignedS)((revision >> 8) & 0xFF);
//   fpgaRev[2] = (UnsignedS)revision  & 0xFF;
//   return
//   
//   }
    
// for (utl_IPinMLIter i_pins = onePinPerSlot.Begin(); !i_pins.End(); ++i_pins)
//	{
//		PinM digpin = (*i_pins).GetPinName();
//		digSlotNum = (*i_pins).GetBoardSlot();
//		testID = digSlotNum * 1000;
//		if (TaskTrace) cout << "\tdigpin = " << digpin << endl;
//
//		//FPGA Revision
//		revision = DSPDIAG.GetCPLDRevision(digpin);
//		GetTaskLimits("DIGHB_CPLD_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
//		if (using_sim) revision = expected;
//		IO.Print(commentString, "CPLD Revision %hu.%hu.%hu, DigHBSlot%u ", (UnsignedS)((revision >> 16) & 0xFF), (UnsignedS)((revision >> 8) & 0xFF), (UnsignedS)(revision & 0xFF), digSlotNum);
//		TaskPass &= pDatalogger->DLog(testID, digpin, revision, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_HEX32, commentString);
//
//		revision = DSPDIAG.GetFPGARevision(digpin);
//		GetTaskLimits("DIGHB_FPGA_Revision", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
//		if (using_sim) revision = expected;
//		IO.Print(commentString, "FPGA Revision %hu.%hu.%hu, DigHBSlot%u ", (UnsignedS)((revision >> 16) & 0xFF), (UnsignedS)((revision >> 8) & 0xFF), (UnsignedS)(revision & 0xFF), digSlotNum);
//		TaskPass &= pDatalogger->DLog(testID+10, digpin, revision, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_HEX32, commentString);
//	}
//  
void ConnectSDUPower()
{
 PinM DutPowerPin = "Slot0_P12V_1";
 //DutPowerPin = "SDUP12V1";
 if (DutPowerPin.Valid())
 {
    SYS.EnableDUTPower(DutPowerPin);
    cout << "Enabling 12 V Supply for Ext Relays.." << endl;
    TIME.Wait(1.0);
 }
 }
 
 void DisonnectSDUPower()
{
/*     PinM DutPowerPin = "Slot0_P12V_1";
     //DutPowerPin = "SDUP12V1";
     if (DutPowerPin.Valid())
         {
            SYS.DisableDUTPower(DutPowerPin);
            cout << "Disabling 12 V Supply for Ext Relays.." << endl;
            TIME.Wait(1.0);
         }*/

 }
 
 void CBitPath(IntS index)
 {
 
    PinML MyCbits;
    PinML Reset;


    MyCbits = "Slot0_CBIT_9+Slot0_CBIT_10+Slot0_CBIT_11+Slot0_CBIT_12+Slot0_CBIT_13+Slot0_CBIT_14+Slot0_CBIT_15+Slot0_CBIT_16+Slot0_CBIT_65+Slot0_CBIT_66+Slot0_CBIT_67+Slot0_CBIT_68+Slot0_CBIT_69+Slot0_CBIT_70+Slot0_CBIT_71+Slot0_CBIT_72";
    
    Reset = "Slot0_CBIT_17";
    TIME.Wait(0.2);
    //Close CBits
    CBIT.Open(MyCbits);
    TIME.Wait(0.2);

    //SDUPowerOn
    ConnectSDUPower();
    TIME.Wait(0.2);
    //Close Reset
    //CBIT.Close(Reset);
    //TIME.Wait(0.1);
    
    //Open Reset
    //CBIT.Open(Reset);
    //Open 1 CBit
    CBIT.Close(MyCbits[index]);
    TIME.Wait(0.2);

    //Close CBits
    //CBIT.Open(MyCbits);
    //TIME.Wait(0.1);

    //SDUPowerOff
    //DisonnectSDUPower();
 
 }

