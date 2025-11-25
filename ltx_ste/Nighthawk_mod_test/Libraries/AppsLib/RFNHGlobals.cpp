#include <sys/stat.h>
#include <sstream>
#include <fstream>
#include <iostream>
#include <exception>
#include <string>                      // for std::string
//#include <cstdlib>

#include "time.h"
#include "dirent.h"
#include "RFNHGlobals.h"
#include "DiagCommonSupport.h"


using namespace std;

static UnsignedS 	_RFNH_ModTest_GlobalsDebug = 0;

static const StringS PATH = "/RF_DATA/temp_data/NH_Fixture_Data/";                  /* Default Starting Path For Saving Data */

static const UnsignedS aJ1ToJ8[8] = {1, 5, 7, 3, 8, 6, 2, 4};   /* Default Cable Configuration For Muxes / Port Modules */

static RFModTestModuleTypeS    _ModuleUnderTest = RF_MODTEST_QPMODULE;
static RFModTestFixtureTypeS    _FixtureType = RF_MODTEST_DIRECT_CABLES;

            
static map <StringS, RF_PORT> _Ports;   
static vector <UnsignedS>       _J1ToJ8 (aJ1ToJ8, aJ1ToJ8 + sizeof(aJ1ToJ8) / sizeof(UnsignedS));

static StringS _PortsJ1ToJ8[8] = {"J1", "J2", "J3", "J4", "J5", "J6", "J7", "J8"}; // Must Be Upper Case

static StringS _SerialNum;
static StringS _PartNum;
static StringS _BoardVer;
static StringS _BoardRev;


static StringS _RFNH_Modtest_Data_Path = PATH;

static FloatS2D _RFNH_ModTest_Source_CalFactors(9,1,0.0);

static StringS1D _RFNH_Modtest_CalFactor_Names(9,"");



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



static void BuildPorts()
{
    /* Updates Internal Port Information */
    for (int i = 0; i < 8; ++i)
    {
		_Ports[_PortsJ1ToJ8[i]] = (RF_PORT)(unsigned)(_J1ToJ8[i]-1);
    }
	return;
}

static StringS SplitJ1ToJ8(int start_index, int stop_index)
{
    /* Formats J1ToJ8 */
    stringstream temp;
    string output = "";
    for (int i = start_index; i < stop_index; ++i)
    {
        temp << aJ1ToJ8[i];
        output += temp.str();
        if (i < stop_index - 1)
            output += ",";
        temp.str("");
    }

    return static_cast<StringS>(output.c_str());
}







StringS Globals::GetSavePath() { return _RFNH_Modtest_Data_Path; }




void Globals::SetSavePath(StringS Path)
{    
    /* Sets The Output Data Path */
    struct stat st;
	//cout << "user input path [" <<Path << "]" << endl; 
    if (stat(Path, &st) == 0)
    {
        if (Path[Path.Length() - 1] != '/')
            Path += "/";
		cout << "Path [" <<Path << "]" << endl; 
        if (_RFNH_Modtest_Data_Path != Path)
        {
            _RFNH_Modtest_Data_Path = Path;
            cout << "New Path: " << _RFNH_Modtest_Data_Path << endl;
        }
    }
    else
    	   cout << "Invalid Path: " << Path << endl;
           
    //cout << "New Path: " << _RF23_Modtest_Data_Path << endl;
    TIME.Wait(0.0);
	return;
}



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


StringS Globals::SearchSrcFile(StringS FileName, StringS Directory)
{
    StringS1D tempfname(1), tempoutput(1);
    tempfname[0] = FileName;

    tempoutput = Globals::SearchSrcFiles(tempfname, Directory);

    return tempoutput[0];
}

