////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Katie Levis (kgraham)
// Module:      UTLRFUserCal.cpp
// Created:     May 2, 2011
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/2/11   KL  Initial implementation kgraham_UOXRF_134126

//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/idrivers/common/UTLRFUserCal.cpp
//
////////////////////////////////////////////////////////////////////////////////

#include <UnisonDriver.h>
#include <math.h>
#include <algorithm>

#ifndef CFG_PROFILE_HXX
#endif

using namespace std;

namespace UTL
{

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// User APIs
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

	RFUserCal::RFUserCal(const PinML& Pins, const UnsignedS mux_lines, const BoolS1D& facing_rf_port):
		s2pPins(Pins), S2PPortList(), S2PPortIsFacingRF(), s2pDataMap()
	{
		initialize (Pins, mux_lines, facing_rf_port);
	}

	RFUserCal::RFUserCal(const PinML& Pins, const UnsignedS mux_lines, const BoolS& facing_rf_port):
		s2pPins(Pins), S2PPortList(), S2PPortIsFacingRF(), s2pDataMap()
	{
		initialize (Pins, mux_lines, BoolS1D (Pins.GetNumPins() * ActiveSites.GetNumSites(), facing_rf_port));	
	}
	
	//since gcc4.4 does not yet support constructor delegation and we have two different constructors, make them both go down this path
	void RFUserCal::initialize (const PinML& Pins, const UnsignedS mux_lines, const BoolS1D& facing_rf_port)
	{
	
	on = true;
        if (mux_lines == 1)
            mux_mode = false;
        else
            mux_mode = true;

        mux_line = 0;

        RFUserCalS2P.resize(mux_lines);
        s2pDataMap.resize(mux_lines);

        for (int i = 0; i < mux_lines; i++) {
            s2pDataMap[i].resize(UTL_RF_MAX_NUM_PORTS + 1);
            RFUserCalS2P[i].format = RF_RI;
            RFUserCalS2P[i].freqUnits = "Hz";
            RFUserCalS2P[i].referenceResistance = 50;
        }

		if (Pins == UTL_VOID) 
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Cannot pass UTL_VOID as the pins in RFUserCal Object");
			return;
		}
		
		int numFacingRfPins = facing_rf_port.GetSize();
		if (Pins.GetNumPins() * ActiveSites.GetNumSites() != numFacingRfPins)
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Number of BoolS1D facing_rf_port values must match the number of pins");
			return;
		}
		
		//go through each relevant Pin, find its channel, set that particular channel to true
		utl_IPinMLIter piter;
		utl_IPinML iPorts = UTL_GetInternalPinML(s2pPins);
		int pinNumber = 0;
		for ( piter = iPorts.Begin(); !piter.End(); piter++ )
		{
			unsigned int channel = (*piter).GetBoardChannel();	// we store the channels so we know which s2p files to read in
			
			if (channel > 32)
			{
				UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid Channel Number used, Pin object passed is likely corrupt or UTL_VOID");
				return;
			}
			
            if (channel < UTL_RF_MAX_NUM_PORTS + 1)
            {
                //Mark that channel as facing RF or not based on the passed in BoolS1D
                S2PPortIsFacingRF[channel] = facing_rf_port[pinNumber];
                
                S2PPortList[channel] = true;
            }
			
			pinNumber++;
		}  
	
	
	
	}
		
	RFUserCal::~RFUserCal()
	{
	}
	
	


FloatS1D RFUserCal::GetFrequencyList(SITE site, UnsignedS pin_index)
{
    bool DEBUG_USER_CAL = false;
    if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;

    utl_IPinMLIter piter;
    utl_IPinML iPorts = UTL_GetInternalPinML(s2pPins);
    int channel = -1;
    for ( piter = iPorts.Begin(); !piter.End(); piter++ )
    {
        int p_index = (*piter).GetPinIndex();
        SITE curSite = (*piter).GetSite();

        if ((p_index == pin_index) && (site == curSite)) 
        {
            channel = (*piter).GetBoardChannel();
        }
    }

    if (channel == -1) 
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Cannot find given Pin Index and Site in the RFUserCal Pin configuration");
        return FloatS1D(1,0);
    }

    s2pMapIter mapIterator;
    FloatS1D frequencies(s2pDataMap[mux_line][channel].size());
    unsigned int freqidx = 0;
    for (mapIterator=s2pDataMap[mux_line][channel].begin(); mapIterator != s2pDataMap[mux_line][channel].end(); ++mapIterator)
    {
        frequencies[freqidx] = mapIterator->first;
        freqidx++;
        if ( DEBUG_USER_CAL )	 cout<<"GetFrequency List: "  << mapIterator->first <<endl;
    }
    
    return frequencies;
}




///////////////////////////////////////////////////////
// Converter Functions used with RFUserCal (RI, MA, DB)
// 
  void convertS2PDataRI2MA(FACTOR_TYPE real, FACTOR_TYPE imag, FACTOR_TYPE & mag, FACTOR_TYPE & angle)
	{
		bool DEBUG_USER_CAL = false;
		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;
        //		if ( DEBUG_USER_CAL )	cout << "inside  convertS2PDataRI2MA " << endl;

		mag = sqrt((real * real) + (imag * imag));
		angle= atan2(imag , real) * 180.0 / M_PI;
	}

	void convertS2PDataMA2RI(FACTOR_TYPE mag, FACTOR_TYPE angle, FACTOR_TYPE & real, FACTOR_TYPE & imag)
	{
		bool DEBUG_USER_CAL = false;
		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;
        //		if ( DEBUG_USER_CAL )	cout << "inside  convertS2PDataRI2MA " << endl;

		double rAng = angle * M_PI / 180.0;
		real = mag * cos(rAng);
		imag = mag * sin(rAng);
	}


	void convertS2PDataRI2DB(FACTOR_TYPE real, FACTOR_TYPE imag, FACTOR_TYPE & db1, FACTOR_TYPE & db2)
	{
		bool DEBUG_USER_CAL = false;
		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;
        //		if ( DEBUG_USER_CAL )	cout << "inside  convertS2PDataRI2DB " << endl;

		
		db1 = 10 * log10(real * real + imag * imag);

		//angle
		db2= atan2(imag , real) * 180.0 / acos(-1.0);

	}

	void convertS2PDataDB2MA(FACTOR_TYPE db1, FACTOR_TYPE db2, FACTOR_TYPE & mag, FACTOR_TYPE & angle)
	{
		bool DEBUG_USER_CAL = false;
		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;
        //		if ( DEBUG_USER_CAL )	cout << "inside  convertS2PDataDB2MA " << endl;
		// if the format is "DB" we need to first convert all the DB to Mag  e^(db/20) = mag

		angle = db2;

		mag = pow(10, db1 / 20);
	}

	void convertS2PDataMA2DB(FACTOR_TYPE mag, FACTOR_TYPE angle, FACTOR_TYPE & db1, FACTOR_TYPE & db2)
	{
		bool DEBUG_USER_CAL = false;
		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;
        //		if ( DEBUG_USER_CAL )	cout << "inside  convertS2PDataMA2DB " << endl;
		// convert all the mag values to DB db = 20log(mag) 

		db1 = 20 * log10(mag);
		db2 = angle;
	}

	void convertS2PDataDB2RI(FACTOR_TYPE db1, FACTOR_TYPE db2, FACTOR_TYPE & real, FACTOR_TYPE & imag)
	{
		bool DEBUG_USER_CAL = false;
		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;
        //		if ( DEBUG_USER_CAL )	cout << "inside  convertS2PDataDB2RI " << endl;

		//convert angle to radians
		double rAng = db2 * M_PI / 180.0;

		double mag = pow(10, db1 / 20);

		real = mag * cos(rAng);
		imag = mag * sin(rAng);
	}

/*
/ ConvertS2PDataMap: Convert the entire map within a RFUserCal object from one format to another
/*/ 
	void RFUserCal::convertS2PDataMap(RF_USER_CAL_FORMAT fromFormat, RF_USER_CAL_FORMAT toFormat)
	{

		for ( int channel = 1; channel <= 32; channel++ )
		{
			s2pMapIter mapIterator = s2pDataMap[mux_line][channel].begin();
	
			for ( ; mapIterator != s2pDataMap[mux_line][channel].end(); mapIterator++ ) // map iterator
			{
				sParameterData::iterator p1;
	
				double lineArray [8] = {-1};
				double convertedArray [8] = {-1};
	
				int pCount = 0;
				for ( p1 = mapIterator->second.begin(); p1 != mapIterator->second.end(); p1++ )	// vector iterator
				{
					//cout << *p1 << "  " ;
					if (pCount < 8) {
					lineArray[pCount] = *p1;
					pCount ++;
					}
				}
					//convert every pair to the new format
	
				if (toFormat == RF_RI) 
				{
					if (fromFormat == RF_MA)
					{
					for (int i = 0; i < 8; i+=2) 
						convertS2PDataMA2RI(lineArray[i], lineArray[i+1], convertedArray[i], convertedArray[i+1]);
					}
					else if (fromFormat == RF_DB) 
					{
					for (int i = 0; i < 8; i+=2) 
						convertS2PDataDB2RI(lineArray[i], lineArray[i+1], convertedArray[i], convertedArray[i+1]);
					}
				}
				else if (toFormat == RF_MA) 
				{
					if (fromFormat == RF_RI)
					{
					for (int i = 0; i < 8; i+=2) 
						convertS2PDataRI2MA(lineArray[i], lineArray[i+1], convertedArray[i], convertedArray[i+1]);
					}
					else if (fromFormat == RF_DB) 
					{
					for (int i = 0; i < 8; i+=2) 
						convertS2PDataDB2MA(lineArray[i], lineArray[i+1], convertedArray[i], convertedArray[i+1]);
					}
				}
				else if (toFormat == RF_DB) 
				{
					if (fromFormat == RF_RI)
					{
					for (int i = 0; i < 8; i+=2) 
						convertS2PDataRI2DB(lineArray[i], lineArray[i+1], convertedArray[i], convertedArray[i+1]);
					}
					else if (fromFormat == RF_MA) 
					{
					for (int i = 0; i < 8; i+=2) 
						convertS2PDataMA2DB(lineArray[i], lineArray[i+1], convertedArray[i], convertedArray[i+1]);
					}
				}
	
				pCount = 0;
				for ( p1 = mapIterator->second.begin(); p1 != mapIterator->second.end(); p1++ )	// vector iterator
				{
					*p1 = convertedArray[pCount]; 
					pCount++;
				}
					
	
			}
		}


		RFUserCalS2P[mux_line].format = toFormat;
	}


	string RFUserCal::getFormatStr(RF_USER_CAL_FORMAT format)
	{
		switch (format) 
		{
		case RF_RI:
			return "RI";
		case RF_MA:
			return "MA";
		case RF_DB:
			return "DB";
		}
		return "Invalid";
	}

	RF_USER_CAL_FORMAT RFUserCal::getFormatFromStr(string format)
	{
		if (format == "RI")
			return RF_RI;
		else if (format == "MA")
			return RF_MA;
		else if (format == "DB")
			return RF_DB;
		else
		//default format:
		return RF_RI;
	}

/*
/  Write: Writes new .s2p files into given path, in the given format. Will write one file for each
/*/
	void RFUserCal::Write(const char *filePath , RF_USER_CAL_FORMAT format, const BoolS & preservePinDirection)
	{
		bool DEBUG_USER_CAL = false;
		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;
		if ( DEBUG_USER_CAL )	cout << "Inside Write for User Cal Object"  << endl;
        std::string path(filePath);

		if (format != RFUserCalS2P[mux_line].format)
			convertS2PDataMap(RFUserCalS2P[mux_line].format, format);

		s2pData::iterator myMapiter;
		for ( int chan_num = 1; chan_num <= 32; chan_num++ )
		{
			myMapiter = s2pDataMap[mux_line][chan_num].begin();
			if ( myMapiter != s2pDataMap[mux_line][chan_num].end() )	// there is something in the map
			{

                stringstream ss;
                ss << path;
                if (path.compare(path.length()-1, 1, "/") != 0) ss << "/";
                ss << "RF_" << chan_num;
                if (mux_mode) ss << "_" << mux_line+1;
                ss << ".s2p";
                string fullPath = ss.str();

                if ( DEBUG_USER_CAL )	cout << "Write:  fullPath = " << fullPath  << endl;

                FILE *fp = fopen(fullPath.c_str(), "w+");
                if ( !fp )
		{
			std::string errmsg;
			errmsg = "Invalid file path " + fullPath + " passed in with RFUserCal.Write()";
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, errmsg.c_str());
			return;
		}


                fprintf(fp, "! File created using LTX-Credence RFUserCal Class \n"); 
                fprintf(fp, "# %s S %s R %7.2f \n", RFUserCalS2P[mux_line].freqUnits.c_str(), getFormatStr(format).c_str(), RFUserCalS2P[mux_line].referenceResistance); 
                fprintf(fp, "!  Frequency     S11          S11        S21         S21        S12         S12        S22          S22\n");

                sParameterData::const_iterator p1;

                for ( ; myMapiter !=  s2pDataMap[mux_line][chan_num].end() ; myMapiter++ )
		{
                    // store the frequency in the file
                    double freq = myMapiter->first;
                    
                    fprintf(fp, "%12.1f   ", freq);
                    
                    int rowCount = 0;
		    double rowData [8] = {0.0};
		   
                    for ( p1 = myMapiter->second.begin(); p1 != myMapiter->second.end(); p1++ )
                    {
                        
                        double val = *p1;
			rowData[rowCount] = val;
			
			rowCount++;			       
                        
		     }
			//if a channel's s2p was declared inverted by facing_rf_port= false, we want Write to flip the factors back by default so the user gets the same
			//file. preservePinDirection can be set to false to have Write always return a version with the direction used in our internal data.
		   if (S2PPortIsFacingRF[chan_num] == false && preservePinDirection == true)
			{
			double temp = rowData[0];
			double temp2 = rowData[1];
			
			rowData[0] = rowData[6];
			rowData[1] = rowData[7];
			
			rowData[6] = temp;
			rowData[7] = temp2;
			
			temp = rowData[2];
			temp2 = rowData[3];
			
			rowData[2] = rowData[4];
			rowData[3] = rowData[5];
			
			rowData[4] = temp;
			rowData[5] = temp2;
			

		        }
		   for (rowCount = 0; rowCount < 8; rowCount++)
		   {
		   	fprintf(fp, "%20.17f   ", rowData[rowCount]);
		   }
                 
		   fprintf(fp, "\n"); // next line
		} //freq loop
		
                fclose(fp);

			}//if(!s2pDataMap[mux_line][chan_num]->empty())

		}// chan_num loop

	}


/*
  loadS2PDir: Takes a directory name, tries to access directory. Calls loadS2PFiles on that directory
 */
	bool RFUserCal::loadS2PDir(const char *s2pDir)
	{
		bool status = true;
		bool DEBUG_USER_CAL = false;
		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;

		if ( DEBUG_USER_CAL )	 cout << " inside RFUserCal::loadS2PDir" << endl;

		struct stat st;
		if ( stat(s2pDir,&st) == 0 )
		{
			if ( DEBUG_USER_CAL )	cout << "Found directory " << std::string(s2pDir) << ", loading files" << endl;
			status = loadS2PFiles(s2pDir);	// load all s2p files under specified directory
		}
		else
		{
			std::string dir(s2pDir);
			if ( DEBUG_USER_CAL )	cout << "Error- can't read dir" << dir << endl;
			std::string errmsg;
			errmsg = "Unable to open directory " + dir + " in RFUserCal.Load()";
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, errmsg.c_str());
			return false;
		}
		return true;
	}


/*
 loadS2PFiles: Passes in directory of S2P files
 Reads each file in directory, find S2P files (named RF_1.s2p to RF_32.s2p),
 then calls ParseS2P for each file found. Recurses through directories.
*/
	bool RFUserCal::loadS2PFiles(const char *s2pDir)
	{
		bool status = true;
		bool DEBUG_USER_CAL = false;

		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;

		if ( DEBUG_USER_CAL )	cout << "inside  RFUserCal::loadS2PFiles" << endl;

		if ( s2pDir && s2pDir[0] != '\0' )
		{
			DIR *dir = opendir (s2pDir);
			
			if ( dir != NULL )
			{
				errno = 0;
				struct dirent *dent = NULL;
				while ( (status == true) && (((dent = readdir(dir)) != NULL) || (errno == EINTR)) )
				{
					if ( errno == EINTR )
					{
						errno = 0;
						continue;
					}

                    std::string fileName(dent->d_name);
					std::string fullName = std::string(s2pDir) + "/" + fileName;
                    if ( DEBUG_USER_CAL )	cout << "loadS2PFiles:  fullName = " << fullName  << endl;
					if ( !fileName.empty() )
					{
						if ( (fileName.compare(".") == 0) ||
                             (fileName.compare("..") == 0) )
							continue;
                        
                        // If it's a directory, recursively call this routine
                        struct stat stat_struct;
                        int result = lstat (fullName.c_str(), &stat_struct);
                        if ( S_ISDIR (stat_struct.st_mode) )
						{
                            if ( DEBUG_USER_CAL )	cout << "loadS2PFiles:  directory, load recursively" << endl;
                            status = loadS2PFiles(fullName.c_str());  
                        }
                        else
                        {
                            // It's an ordinary file.  Check it, and parse it if OK
                            unsigned int port, line;
                            bool fileOK = parseFileName(fileName, port, line);

                            if (fileOK)
                            {
                                if ( DEBUG_USER_CAL )	cout << "Loading file " << fileName << endl;

                                if ( S2PPortList[port] == true )
                                    status = parseS2P(fullName.c_str(), port, line-1);
								else
									if ( DEBUG_USER_CAL )	cout << "S2PPortList[port] == false! Can't parse file " << endl;
                            }
                        }

                    }
                }
                closedir(dir);
            } 
            else
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unable to open directory in RFUserCal.Load()");
                return false;
            }
        }
        return status;
    }

bool RFUserCal::parseFileName(std::string fileName, unsigned int &port, unsigned int &line)
{

    bool DEBUG_USER_CAL = false;

    if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;
        
    if ( DEBUG_USER_CAL )	cout << "inside RFUserCal::parseFileName, fileName = " << fileName << endl;

    std::string name(fileName); // make a copy so we can mangle it
    
    // look for RF_
    if (name.compare(0, 3, "RF_") != 0)
        return false;

    if ( DEBUG_USER_CAL )	cout << "...found RF_" << endl;

    size_t pos = 3;
    std::string portstr = name.substr(pos);
    port = atoi(portstr.c_str()); //using atoi because it doesn't throw exceptions
    if ( DEBUG_USER_CAL )	cout << "...port = " << port << endl;
    if ((port < 1) || (port > UTL_RF_MAX_NUM_PORTS))
        return false;

    size_t digits = ((port > 99) ? 3 : ((port > 9) ? 2 : 1));
    pos += digits;


    if (mux_mode) {
        // find the next underscore
        size_t muxpos = name.find("_", pos);
        if (muxpos == string::npos)
            return false;

        if ( DEBUG_USER_CAL )	cout << "...found second _" << endl;

        std::string muxstr = name.substr(muxpos+1);
        line = atoi(muxstr.c_str());

        if ( DEBUG_USER_CAL )	cout << "...line = " << line << endl;
        if ( DEBUG_USER_CAL )	cout << "...Map Size = " << s2pDataMap.size() << endl;

        if ((line < 1) || (line > s2pDataMap.size()))
            return false;
        
        if ( DEBUG_USER_CAL )	cout << "...digits = " << digits << endl;
        digits = ((line > 99) ? 3 : ((line > 9) ? 2 : 1));
        pos = muxpos + digits + 1;
        if ( DEBUG_USER_CAL )	cout << "...digits = " << digits << endl;


    }
    else {
        line = 1;
    }
    
    // the rest of the name should be ".s2p"
    if (name.compare(pos, name.length(), ".s2p") != 0)
        return false;

    if ( DEBUG_USER_CAL )	cout << "...found .s2p, returning true" << endl;

    // whew, we made it
    return true;
}

/*
/parseS2P: Parses s2p file data into RFUserCal Object data (s2pDataMap)
/*/
    bool RFUserCal::parseS2P(const char *fileName, unsigned int port, unsigned int mux_line)
	{

		bool status = true;
		bool firstDataLine = true;
		bool DEBUG_USER_CAL = false;
		bool conversionNeeded = false;
		string optionLine[5];
		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;
		if ( DEBUG_USER_CAL )	cout << "Inside  parseS2P" << port << endl;

		ifstream myFile(fileName, ifstream::in);
		if ( !myFile.is_open() )
		{
			std::string errmsg;
			errmsg = "Unable to open .s2p file " + std::string(fileName);
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, errmsg.c_str());
			return false;
		}
		string sparamLine;
		// read every line from the stream
		if ( DEBUG_USER_CAL )	cout << "port = " << port << endl;
		double frequencyMult = 1;
		while ( getline(myFile, sparamLine) )
		{
			std::replace(sparamLine.begin(), sparamLine.end(), '\t', ' ');
			stringstream spaceSeparatedStream(sparamLine);
			string column = "", tmpstr = "";
			string frequencyStr; //, CartS11Str, PolarS11Str, CartS21Str, PolarS21Str, CartS12Str, PolarS12Str, CartS22Str, PolarS22Str;
			double frequency ; //, CartS11, PolarS11, CartS21, PolarS21, CartS12, PolarS12, CartS22, PolarS22;
			long double sdata;
			RF_USER_CAL_FORMAT format = RF_RI;


			// -ignore comment lines which start with !
			// -# begins the option line we read the first one and ignore any others
			// -read every element from the following lines that is seperated by spaces
			// and put it into the RFUserCalData structure
			// -Each file has its own option line and we need to look at that in order to 
			// parse the data and convert when needed

			// ignore "!" 
			// store option information call convert as needed
			// after the option line the rest we throw into the map 

			while ( getline(spaceSeparatedStream, column, ' ') )
			{
				if (column == "") //skips spaces in the beginning of the line 
					continue;
				if ( column[0] == '!') // skip this line its a comment // need to check first element because user may  not have a space
					break;
				else if ( column == "#" )	// here is the option line lets store the info
				{
					if ( DEBUG_USER_CAL )	cout << "This is the option Line: " << column << endl;

					int i = 0;
					while ( getline(spaceSeparatedStream, tmpstr, ' ') )
					{
						if ( tmpstr != "" )	 // ignoring white space
						{
							optionLine[i] = tmpstr;
							i++;
						}
					}

					RFUserCalS2P[mux_line].freqUnits = optionLine[0];
					// optionLine[1] is S
					RFUserCalS2P[mux_line].format = getFormatFromStr(optionLine[2]);
					// optionLine[3] is R
					RFUserCalS2P[mux_line].referenceResistance =  atof(optionLine[4].c_str());

					if ( DEBUG_USER_CAL )
                        			printf("Read Freq units: %s\n", RFUserCalS2P[mux_line].freqUnits.c_str());
					if (RFUserCalS2P[mux_line].freqUnits.compare("GHZ") == 0)
					{
                        			if ( DEBUG_USER_CAL )
                            				printf("Found Frequency Units of GHz\n");
                        			frequencyMult = 1e9;
					}
					else if (RFUserCalS2P[mux_line].freqUnits.compare("MHZ") == 0)
					{
                        			if ( DEBUG_USER_CAL )
                            				printf("Found Frequency Units of MHz\n");
						frequencyMult = 1e6;
					}
					else if (RFUserCalS2P[mux_line].freqUnits.compare("KHZ") == 0)
					{
                        			if ( DEBUG_USER_CAL )
                            				printf("Found Frequency Units of KHz\n");
						frequencyMult = 1e3;
					}
					else
					{
                        			if ( DEBUG_USER_CAL )
                            				printf("Defaulting to Frequency Units of Hz\n");
						frequencyMult = 1;
					}


					if ( DEBUG_USER_CAL )
						cout << "freqUnits: " << RFUserCalS2P[mux_line].freqUnits << "   formatStr: " << RFUserCalS2P[mux_line].format << "   referenceResistance: " << RFUserCalS2P[mux_line].referenceResistance << endl;
					if ( RFUserCalS2P[mux_line].format != RF_RI)
					{
						if ( DEBUG_USER_CAL )
							cout << "Conversion is needed"  << endl;
						conversionNeeded = true;
					} else
						if ( DEBUG_USER_CAL )
						cout << "Conversion is not needed"  << endl;
					break;
				} 
				else
				{

					if ( firstDataLine )
					{
						if ( DEBUG_USER_CAL )	cout << "   freq      " "  S11    " <<  "  S11    " << " S21       " <<  " S21    " << 
							" S12        " <<  " S12   " <<  "  S22     " <<  " S22    " <<  endl;
						firstDataLine = false;
					}
					
					frequencyStr = column;
					frequency = atof(frequencyStr.c_str());
					frequency *= frequencyMult;
					if ( DEBUG_USER_CAL )	cout << frequencyStr << ":"<<frequencyMult<<"    "  ;
					if ( DEBUG_USER_CAL )	cout << frequency << "    "  ;

					//used to store data for a single frequency on the data map
					sParameterData myData;

					while ( getline(spaceSeparatedStream, tmpstr, ' ') )
					{
						if ( tmpstr != "" )	 // ignoring white space  
						{
							if ( DEBUG_USER_CAL )	cout << tmpstr.c_str() << "    "  ;
							
							sdata = strtod(tmpstr.c_str(), NULL);

							myData.push_back(sdata );

						}
					}
					
					if (S2PPortIsFacingRF[port] == true)
						s2pDataMap[mux_line][port].insert( pair<double, sParameterData>(frequency, myData));
					else //S parameters were measured while not facing RF port, swap them before loading into data map
					{
						double temp1 = myData[0];
						double temp2 = myData[1];
						
						//S11 becomes S22
						myData[0] = myData[6];
						myData[1] = myData[7];
						
						//S22 becomes S11
						myData[6] = temp1;
						myData[7] = temp2;
						
						temp1 = myData[2];
						temp2 = myData[3];
						
						//S21 becomes S12
						myData[2] = myData[4];
						myData[3] = myData[5];
						
						//S12 becomes S21
						myData[4] = temp1;
						myData[5] = temp2;
						
						s2pDataMap[mux_line][port].insert( pair<double, sParameterData>(frequency, myData));
						
					
					}

					if ( DEBUG_USER_CAL )	cout << endl;

					break;
				}
			}
		}

		myFile.close();

		return status;

	}

/*
/Load: Takes in a directory path, and loads all files within that follow the RF_#.s2p format
This is used directly by the user in APPs, unlike loadS2PDir.
/*/
	void RFUserCal::Load(const char* path)
	{

		bool DEBUG_USER_CAL = false;
		if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;

		if ( DEBUG_USER_CAL )
			cout << "inside RFUserCal::Load" << endl;

		bool status = loadS2PDir(path);

	}

/*
/SetValue : Internal function used with all the set methods of the api (including setPair's)
/*/
	void RFUserCal::SetValue (SITE site, UnsignedS pin_index, FloatS 
								test_freq, RF_SPARAMETER parameter, FloatS val, FloatS val2, RF_USER_DATA_FORMAT valueType)
	{
		utl_IPinMLIter piter;
		utl_IPinML iPorts = UTL_GetInternalPinML(s2pPins);
		int channel = -1;
		for ( piter = iPorts.Begin(); !piter.End(); piter++ )
		{
			int p_index = (*piter).GetPinIndex();
			SITE curSite = (*piter).GetSite();

			if ((p_index == pin_index) && (site == curSite))
			{
				channel = (*piter).GetBoardChannel();
     }
		}
		//or iPorts[site][pidx]
		if (channel == -1) 
		{
			stringstream errStr;
			errStr << "Cannot find given Pin Index and Site in Pin configuration when setting RFUserCal value.";
			errStr << "Pin Index: " << pin_index << " Site: " << site;
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, errStr.str().c_str());
			return;
		}

		s2pMapIter mapIterator = s2pDataMap[mux_line][channel].find((double)test_freq);
		int indexChanged = -1;

		int xSlot;
		int ySlot;
	
		switch (parameter) 
		{
		case RF_S11:
			xSlot = 0;
			ySlot = 1;
			break;
		case RF_S21:
			xSlot = 2;
			ySlot = 3;
			break;
		case RF_S12:
			xSlot = 4;
			ySlot = 5;
			break;
		case RF_S22:
			xSlot = 6;
			ySlot = 7;
			break;
		default:
			cout << "Invalid parameter passed!";
			return;
		}


		sParameterData myData (8,0);
		bool newRow = false;
		bool isPair = false;

		if (mapIterator == s2pDataMap[mux_line][channel].end()) 
		{
			//data for given frequency does not yet exist in s2pData
			newRow = true;
		}
		else
		{
			//->first = frequency, ->second = sParameter Data (4 complex values (real-imag pairs), s11, s21, s12, s22)
			myData = mapIterator->second;
		}
			

		RF_USER_CAL_FORMAT DataFormat = RFUserCalS2P[mux_line].format;

		if (DataFormat == RF_RI) 
		{
			if (valueType == RF_REAL) 
			{
				myData[xSlot] = val;
				indexChanged = xSlot;
			}
			else if (valueType == RF_IMAG) 
			{
				myData[ySlot] = val;
				indexChanged = ySlot;
			}
			else if (valueType == RF_MAG) 
			{
				UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Inserting Magnitude Value in RI Data Map. Can't convert without the angle. Convert the value and use SetReal(), or use SetMAPair() instead");
				return;
			}
			else if (valueType == RF_ANG) 
			{
				UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Inserting Angle Value in RI Data Map. Can't convert without the Magnitude. Convert the value and use SetImaginary(), or use SetMAPair() instead");
				return;
			}
			else if (valueType == RF_RI_PAIR) 
			{
				isPair = true;
				indexChanged = xSlot;
				myData[xSlot] = val;
				myData[ySlot] = val2;
			}
			else if (valueType == RF_MA_PAIR) 
			{
				isPair = true;
				indexChanged = xSlot;
				double realVal, imagVal;
				//need to convert pair from MA to RI to insert into RI table
				convertS2PDataMA2RI((double)val, (double)val2, realVal, imagVal);
				myData[xSlot] = realVal;
				myData[ySlot] = imagVal;
			}
			else
			{
				UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unknown format of data being inserted into map.");
				return;
			}

		}
		else if (DataFormat == RF_MA) 
		{
			if (valueType == RF_MAG) 
			{
				myData[xSlot] = val;
			}
			else if (valueType == RF_ANG) 
			{
				myData[ySlot] = val;
			}
			else if (valueType == RF_REAL) 
			{
				UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Inserting Real Value into MA Data Map. Can't convert without the imaginary. Convert the value and use SetMagnitude(), or use SetRIPair() instead");
				return;
			}
			else if (valueType == RF_IMAG) 
			{
				UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Inserting Imaginary Value in MA Data Map. Can't convert without the real value. Convert the value and use SetAngle(), or use SetRIPair() instead");
				return;
			}
			else if (valueType == RF_MA_PAIR) 
			{
				isPair = true;
				indexChanged = xSlot;
				myData[xSlot] = val;
				myData[ySlot] = val2;
			}
			else if (valueType == RF_RI_PAIR) 
			{
				isPair = true;
				indexChanged = xSlot;
				double magVal, angVal;
				//need to convert pair from MA to RI to insert into RI table
				convertS2PDataRI2MA((double)val, (double)val2, magVal, angVal);
				myData[xSlot] = magVal;
				myData[ySlot] = angVal;
			}
			else
			{
				UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Unknown format of data being inserted into map.");
				return;
			}
		}
		else if (DataFormat == RF_DB) 
		{
			if (valueType == RF_MA_PAIR)
			{
				isPair = true;
				double dbVal1, dbVal2;
				//need to convert pair from MA to DB to insert into DB table
				convertS2PDataMA2DB((double)val, (double)val2, dbVal1, dbVal2);
				myData[xSlot] = dbVal1;
				myData[ySlot] = dbVal2;
			
			}
			else if (valueType == RF_RI_PAIR)
			{
				isPair = true;
				double dbVal1, dbVal2;
				//need to convert pair from RI to DB to insert into DB table
				convertS2PDataRI2DB((double)val, (double)val2, dbVal1, dbVal2);
				myData[xSlot] = dbVal1;
				myData[ySlot] = dbVal2;
			
			}
			else
			{
		
				UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Inserting RI or MA value in a DB Data Map. Cannot convert without the full complex value. Use SetRIPair() or SetMAPair() instead.");
				return;
			}
		}

		if (newRow) 
			s2pDataMap[mux_line][channel].insert( pair<double, sParameterData>(test_freq, myData));
		else
		{
			sParameterData::iterator p1;
			int pCount = 0;
			for ( p1 = mapIterator->second.begin(); p1 != mapIterator->second.end(); p1++ )	// vector iterator
			{
				if (pCount == indexChanged) 
				{
					*p1 = myData[pCount];
				}
				//if we're inserting a pair, we will also insert indexChanged + 1
				else if (isPair && (pCount == indexChanged + 1)) 
				{
					*p1 = myData[pCount];
				}
				pCount++;
			}
		}
				

	}
		

/*
/GetValue : Internal function used with all the get methods of the api
*/
	FloatS RFUserCal::GetValue (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, RF_USER_DATA_FORMAT valueType)
	{

		utl_IPinMLIter piter;
		utl_IPinML iPorts = UTL_GetInternalPinML(s2pPins);
		int channel = -1;
		bool DEBUG_USER_CAL = false;

		for ( piter = iPorts.Begin(); !piter.End(); piter++ )
		{
			int p_index = (*piter).GetPinIndex();
			SITE curSite = (*piter).GetSite();

			if ((p_index == pin_index) && (site == curSite))
			{
				channel = (*piter).GetBoardChannel();
			}
		}

        if ( DEBUG_USER_CAL )	cout << "In GetValue(): mux_line = " << mux_line << "  channel = " << channel << endl;
		
		if (channel == -1) 
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Cannot find given Pin Index and Site in the RFUserCal Pin configuration");
			return 0;
		}

		s2pMapIter mapIterator = s2pDataMap[mux_line][channel].find((double)test_freq);

		if (mapIterator == s2pDataMap[mux_line][channel].end()) 
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Cannot find values set for requested frequency in the RFUserCal Map. Returning 0.");
			return 0;
		}
		sParameterData dataRow = mapIterator->second;

		if (dataRow.size() < 8) 
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Data for the given frequency seems to be corrupted! Returning 0.");
			return 0;
		}

		int xSlot, ySlot;
		FACTOR_TYPE resX, resY;
	
		switch(parameter)
		{
		case RF_S11:
			xSlot = 0;
			ySlot = 1;
			break;
		case RF_S21:
			xSlot = 2;
			ySlot = 3;
			break;
		case RF_S12:
			xSlot = 4;
			ySlot = 5;
			break;
		case RF_S22:
			xSlot = 6;
			ySlot = 7;
			break;
		default:
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid RF_SPARAMETER provided with the Get function");
			break;
		}
		

		RF_USER_CAL_FORMAT mapFormat = RFUserCalS2P[mux_line].format;

		if (mapFormat == RF_RI)
		{
			if (valueType == RF_REAL) 
			{
				return (FloatS)dataRow[xSlot];
			}
			else if (valueType == RF_IMAG) 
			{
				return (FloatS)dataRow[ySlot];
			}
			else if (valueType == RF_MAG) 
			{
				convertS2PDataRI2MA(dataRow[xSlot], dataRow[ySlot], resX, resY);
				return resX;
			}
			else if (valueType == RF_ANG) 
			{
				convertS2PDataRI2MA(dataRow[xSlot], dataRow[ySlot], resX, resY);
				return resY;
			}
			else
			{
				UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid valueType provided in Get function.");						  
			}
			
		}
		else if (mapFormat == RF_MA) 
		{
			if (valueType == RF_MAG) 
			{
				return (FloatS)dataRow[xSlot];
			}
			else if (valueType == RF_ANG) 
			{
				return (FloatS)dataRow[ySlot];
			}
			else if (valueType == RF_REAL) 
			{
				convertS2PDataMA2RI(dataRow[xSlot], dataRow[ySlot], resX, resY);
				return resX;
			}
			else if (valueType == RF_IMAG) 
			{
				convertS2PDataMA2RI(dataRow[xSlot], dataRow[ySlot], resX, resY);
				return resY;
			}
			else
			{
				UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid valueType provided in Get function.");						  
			}
		}
		else if (mapFormat == RF_DB) 
		{
			if (valueType == RF_MAG) 
			{
				convertS2PDataDB2MA(dataRow[xSlot], dataRow[ySlot], resX, resY);
				return resX;
			}
			else if (valueType == RF_ANG) 
			{
				convertS2PDataDB2MA(dataRow[xSlot], dataRow[ySlot], resX, resY);
				return resY;
			}
			else if (valueType == RF_REAL) 
			{
				convertS2PDataDB2RI(dataRow[xSlot], dataRow[ySlot], resX, resY);
				return resX;
			}
			else if (valueType == RF_IMAG) 
			{
				convertS2PDataDB2RI(dataRow[xSlot], dataRow[ySlot], resX, resY);
				return resY;
			}
		}
		else
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid valueType provided in Get function.");	
			return 0;
		}
			
	return 0;
}

	FloatS1D RFUserCal::GetRIPair (int chan, FloatS test_freq, RF_SPARAMETER parameter)
	{
		utl_IPinML ipins = UTL_GetInternalPinML(s2pPins);
		for (utl_IPinMLIter i_pins = ipins.Begin(); !i_pins.End(); i_pins++)
			if (chan == (*i_pins).GetBoardChannel())
        return GetRIPair((*i_pins).GetSite(), (*i_pins).GetPinIndex(), test_freq, parameter);
    return UTL_VOID;
	}
/*
/GetRIPair : Gets the real-imaginary pair for a particular site, pin index, frequency and S param
/*/
	FloatS1D RFUserCal::GetRIPair (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter)
	{
		utl_IPinMLIter piter;
		utl_IPinML iPorts = UTL_GetInternalPinML(s2pPins);
		int channel = -1;
		for ( piter = iPorts.Begin(); !piter.End(); piter++ )
		{
			int p_index = (*piter).GetPinIndex();
			SITE curSite = (*piter).GetSite();

			if ((p_index == pin_index) && (site == curSite))
			{
				channel = (*piter).GetBoardChannel();
			}
		}

		if (channel == -1) 
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Cannot find given Pin Index and Site in the RFUserCal Pin configuration");
			FloatS1D zero(2);
			zero[0] = 0;
			zero[1] = 0;
			return zero;
		}

		s2pMapIter mapIterator = s2pDataMap[mux_line][channel].find((double)test_freq);

		if (mapIterator == s2pDataMap[mux_line][channel].end()) 
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Cannot find values set for requested frequency in the RFUserCal Map. Returning 0.");
			FloatS1D zero(2);
			zero[0] = 0;
			zero[1] = 0;
			return zero;
		}
		sParameterData dataRow = mapIterator->second;

		if (dataRow.size() < 8) 
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Data for the given frequency seems to be corrupted! Returning 0.");
			FloatS1D zero(2);
			zero[0] = 0;
			zero[1] = 0;
			return zero;
		}
		int xSlot, ySlot;
		FACTOR_TYPE resX, resY;
		
		
		switch(parameter)
		{
		case RF_S11:
			xSlot = 0;
			ySlot = 1;
			break;
		case RF_S21:
			xSlot = 2;
			ySlot = 3;
			break;
		case RF_S12:
			xSlot = 4;
			ySlot = 5;
			break;
		case RF_S22:
			xSlot = 6;
			ySlot = 7;
			break;
		default:
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid RF_SPARAMETER provided with the Get function");
			FloatS1D zero(2);
			zero[0] = 0;
			zero[1] = 0;
			return zero;
		}
		
		

		RF_USER_CAL_FORMAT mapFormat = RFUserCalS2P[mux_line].format;

		FloatS1D retVal (2);

		if (mapFormat == RF_RI)
		{
			retVal[0] = dataRow[xSlot];
			retVal[1] = dataRow[ySlot];
			return retVal;
			
		}
		else if (mapFormat == RF_MA) 
		{
			convertS2PDataMA2RI(dataRow[xSlot], dataRow[ySlot], retVal[0], retVal[1]);
			return retVal;
		}
		else if (mapFormat == RF_DB) 
		{
			convertS2PDataDB2RI(dataRow[xSlot], dataRow[ySlot], retVal[0], retVal[1]);
			return retVal;
		}
		else
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid RFUserCal Map Format");
			return UTL_VOID;
		}

	}
	
	
/*
/GetMAPair : Gets the magnitude-angle pair for a particular site, pin index, frequency and S param in FloatS1D format
/*/
	FloatS1D RFUserCal::GetMAPair (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter)
	{

		utl_IPinMLIter piter;
		utl_IPinML iPorts = UTL_GetInternalPinML(s2pPins);
		int channel = -1;
		for ( piter = iPorts.Begin(); !piter.End(); piter++ )
		{
			int p_index = (*piter).GetPinIndex();
			SITE curSite = (*piter).GetSite();

			if ((p_index == pin_index) && (site == curSite))
			{
				channel = (*piter).GetBoardChannel();
			}
		}

		if (channel == -1) 
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Cannot find given Pin Index and Site in the RFUserCal Pin configuration");
			FloatS1D zero(2);
			zero[0] = 0;
			zero[1] = 0;
			return zero;
		}

		s2pMapIter mapIterator = s2pDataMap[mux_line][channel].find((double)test_freq);
		
		if (mapIterator == s2pDataMap[mux_line][channel].end()) 
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Cannot find values set for requested frequency in the RFUserCal Map. Returning 0.");
			FloatS1D zero(2);
			zero[0] = 0;
			zero[1] = 0;
			return zero;
		}
		sParameterData dataRow = mapIterator->second;

		if (dataRow.size() < 8) 
		{
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Data for the given frequency seems to be corrupted! Returning 0.");
			return UTL_VOID;
		}
		int xSlot, ySlot;
		FACTOR_TYPE resX, resY;
		
		switch(parameter)
		{
		case RF_S11:
			xSlot = 0;
			ySlot = 1;
			break;
		case RF_S21:
			xSlot = 2;
			ySlot = 3;
			break;
		case RF_S12:
			xSlot = 4;
			ySlot = 5;
			break;
		case RF_S22:
			xSlot = 6;
			ySlot = 7;
			break;
		default:
			UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid RF_SPARAMETER provided with the Get function");
			FloatS1D zero(2);
			zero[0] = 0;
			zero[1] = 0;
			return zero;
		}
		

		RF_USER_CAL_FORMAT mapFormat = RFUserCalS2P[mux_line].format;

		FloatS1D retVal (2);

		if (mapFormat == RF_MA)
		{
			retVal[0] = dataRow[xSlot];
			retVal[1] = dataRow[ySlot];
			return retVal;
			
		}
		else if (mapFormat == RF_RI) 
		{
			convertS2PDataRI2MA(dataRow[xSlot], dataRow[ySlot], retVal[0], retVal[1]);
			return retVal;
		}
		else if (mapFormat == RF_DB) 
		{
			convertS2PDataDB2MA(dataRow[xSlot], dataRow[ySlot], retVal[0], retVal[1]);
			return retVal;
		}
		else
		{	
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid RFUserCal Map Format");
			return UTL_VOID;
		}

	}

/*
/GetPowerOffset:
/Returns the Power Offset in log form, calculated from the s21
*/
	FloatS RFUserCal::GetPowerOffset (SITE site, UnsignedS pin_index, FloatS test_freq)
	{
		double s21real = GetReal(site,pin_index,test_freq,RF_S21);
		double s21imag = GetImaginary(site,pin_index,test_freq,RF_S21);

		return 10.0 * log10(s21real * s21real + s21imag * s21imag);

	}

/*
/GetMagnitude: Return the magnitude value for a given site, pin index, frequency and S Parameter
/*/
	FloatS RFUserCal::GetMagnitude  (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter)
	{
		return GetValue(site,pin_index,test_freq,parameter,RF_MAG);
	}


/*
/SetMagnitude: Set the magnitude value of a given site, pin index, frequency and S Parameter
/*/
	void RFUserCal::SetMagnitude   (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS mag)
	{
		SetValue(site,pin_index,test_freq,parameter, mag, 0, RF_MAG);
	} 


/*
/GetAngle: Get the angle value of a given site, pin index, frequency and S Parameter
/*/
	FloatS RFUserCal::GetAngle       (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter)
	{
		return GetValue(site,pin_index,test_freq,parameter,RF_ANG);
	}

/*
/SetAngle: Set the angle value of a given site, pin index, frequency and S Parameter
/*/
	void RFUserCal::SetAngle     (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS angle)
	{
		SetValue(site,pin_index,test_freq,parameter, angle, 0, RF_ANG);
	}

/*
/GetReal: Get the real value of a given site, pin index, frequency and S Parameter
*/
	FloatS RFUserCal::GetReal    (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter)
	{
		return GetValue(site,pin_index,test_freq,parameter,RF_REAL);
	}

/*
/SetReal: Set the real value of a given site, pin index, frequency and S Parameter
/*/
	void RFUserCal::SetReal    (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS real)
	{
		SetValue(site,pin_index,test_freq,parameter, real, 0, RF_REAL);
	}

/*
/GetImaginary: Get the imaginary value of a given site, pin index, frequency and S Parameter
/*/
	FloatS RFUserCal::GetImaginary  (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter)
	{
		return GetValue(site,pin_index,test_freq,parameter,RF_IMAG);
	}

/*
/SetImaginary: Set the imaginary value of a given site, pin index, frequency and S Parameter
/*/
	void RFUserCal::SetImaginary   (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS img)
	{
		SetValue(site,pin_index,test_freq,parameter, img, 0, RF_IMAG);
	}

/*
/SetMAPair: Set a Magnitude-Angle pair for a given site, pin index, frequency and S Parameter
/*/
	void RFUserCal::SetMAPair   (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS mag, FloatS ang)
	{
		SetValue(site,pin_index,test_freq,parameter, mag, ang, RF_MA_PAIR);
	}

/*
/SetRIPair: Set a Real-Imaginary pair for a given site, pin index, frequency and S Parameter
/*/
	void RFUserCal::SetRIPair   (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS real, FloatS imag)
	{
		SetValue(site,pin_index,test_freq,parameter, real, imag, RF_RI_PAIR);
	}

/*
/turnOff: Turns off use of S2P User Cal in the current setup 
*/
	void RFUserCal::turnOff()
	{
	  on = false;
	}

/*
/turnOn: Turns on the user of S2P User Cal in the current setup
*/
	void RFUserCal::turnOn()
	{
	  on = true;
	}

/*
/isOn: Checks if the  
*/
	bool RFUserCal::isOn()
	{
	  return on;
	} 

/*
/SelectMuxLine: Select one line of a 1:N mux
    User's parameter is 1-based, internal storage is 0-based
*/
    void RFUserCal::SelectMuxLine(const UnsignedS line)
	{
        if (line > s2pDataMap.size()) {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Mux Line number is too large, setting to 1");
            mux_line = 0;
        }
        else
            mux_line = line - 1;
	} 


}	// namespace UTL

 
