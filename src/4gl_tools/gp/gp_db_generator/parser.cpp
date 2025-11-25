#include "parser.h"
#include <stdint.h>     // uint32_t
#include <map>

#include <unistd.h>
#include <stdlib.h>
#include <iostream>
#include <sys/time.h>
#include <sys/stat.h>
#include <stdio.h>
#include <fstream>
#include <string.h>
#include <sstream>
#include <algorithm>

using namespace parser;
static std::stringstream dummy;

commandlinearguments arg;
sharedObjects sObj;

int mkpath(const char *s, mode_t mode);
std::string exec(const std::string &cmd, bool printToStdOut);
std::ostream& filteredout();

// String functions
std::string vectorToString(const std::vector<std::string> &vector);
bool ends_with(const std::string &str, const std::string &suffix);
void trim(std::string &str, const std::string &whitespace = " \t\r\n");

void SType::operator+=(const SType& type)
{
	if( bmTypeInfo == type.bmTypeInfo )
	{
		func.insert( func.end(), type.func.begin(), type.func.end() );
		mem.insert( mem.end(), type.mem.begin(), type.mem.end() );
		names.insert( names.end(), type.names.begin(), type.names.end() );
	}
}

void commandlinearguments::parseArguments(int argc,char** argv)
{
	// Reset all member variables
	virbale     = false;
	help        = false;
	recursive   = false;
	relativeSrc = true;
	relativeDoc = true;
	silent      = false;
	externalDoc = false;
	externalDoxy= false;
	removeDoxyFile = true;
	removeDocFolder = true;
	version     = 2;

	includePath = "./";
	gpdbPath.clear();
	docPath.clear();
	docAbsolutePath.clear();
	doxyPath = "./";
	gpAbsolutePath.clear();
	doxygenBinary = "/usr/bin/doxygen";
	doxygenVersion = "";

	vector<std::string> args;
	vector<std::string> flags;

	{
		std::string str;
		for(int i=1;i<argc;++i)
		{
			str=argv[i];
			if(str.compare(0, 1, "-") == 0)
			{
				flags.push_back(str);
			}
			else if(!str.empty())
			{
				args.push_back(str);
			}
		}
	}

	for (size_t i = 0; i < flags.size(); ++i)
	{
		if(flags[i].compare("-html") == 0)
		{
			version = 1;
		}
		else if(flags[i].compare("-xml") == 0)
		{
			version = 1;
		}
		else if(flags[i].compare("-v") == 0)
		{
			virbale = true;
		}
		else if(flags[i].compare("-r") == 0)
		{
			recursive = true;
		}
		else if(flags[i].compare("-h") == 0)
		{
			help = true;
		}
		else if(flags[i].compare("-ad") == 0)
		{
			relativeDoc = false;
		}
		else if(flags[i].compare("-s") == 0)
		{
			silent = true;
		}
		else if(flags[i].compare("-as") == 0)
		{
			relativeSrc = false;
		}
		else if(flags[i].compare("-external-doc") == 0)
		{
			externalDoc = true;
			removeDocFolder = false;
		}
		else if(flags[i].compare("-external-doxy") == 0)
		{
			externalDoxy = true;
			removeDoxyFile = false;
		}
		else if(flags[i].compare("-generate-doxy") == 0)
		{
			generateDoxy = true;
			removeDoxyFile = false;
			removeDocFolder = false;
		}
		else
		{
			std::cerr << "Unknown flag " << flags[i] << std::endl; 
			gpHelp();
			exit(1);
		}
	}

	if(version==2)
	{
		if(args.size() > 0)
		{
			if(externalDoc)
			{
				docPath = args[0];
				if(!docPath.empty() && docPath[docPath.length() - 1] != '/')
				{
					docPath += "/";
				}	
			}
			else if(externalDoxy)
			{
				doxyPath = args[0];
				// Does it exist?
				struct stat s = {0};
				if(stat(doxyPath.substr(0,doxyPath.find_last_of("/")).c_str(),&s) != 0)
				{
					std::cerr << "doxy file path does not exist" << std::endl;
					exit(1);
				}
			}
			else if(generateDoxy)
			{
				doxyPath = args[0];		
				
				// Does it exist?
				struct stat s = {0};
				if(stat(doxyPath.substr(0,doxyPath.find_last_of("/")).c_str(),&s) != 0)
				{
					std::cerr << "doxy file path does not exist" << std::endl;
					exit(1);
				}
			}
			else
			{
			includePath = args[0];
			if(includePath[includePath.length() - 1] != '/')
			{
				includePath += "/";
			}
			// Does it exist?
			struct stat s = {0};
			if (stat(includePath.c_str(), &s) != 0)
			{
				std::cerr << "Source path does not exist" << std::endl;
				exit(1);
			}
		}
		}
		if(args.size() > 1)
		{
			gpdbPath = args[1];
		}
		if(args.size() > 2)
		{
			docPath = args[2];
			if(!docPath.empty() && docPath[docPath.length() - 1] != '/')
			{
				docPath += "/";
			}
		}

		if(gpdbPath.empty())
		{
			gpdbPath = includePath + "database.gpdb";
		}
        else if(gpdbPath[gpdbPath.length() - 1] == '/')
        {
            gpdbPath += "database.gpdb";
        }

		// Prepend ./ to gpdb path if needed
		if(gpdbPath.length() > 0 && (gpdbPath[0] != '.' && gpdbPath[0] != '/'))
		{
			gpdbPath = "./" + gpdbPath;
		}

		// Check does gpdb file path ends with '.gpdb', if not append it
		if(!ends_with(gpdbPath, "gpdb"))
		{
			gpdbPath += ".gpdb";
		}

		// Create gpdb absolute path
		{
			// Extract the dirextory
			size_t idx=gpdbPath.find_last_of('/');
			if(idx != std::string::npos)
			{
				gpAbsolutePath = gpdbPath.substr(0,idx) + "/";
			}
			else
			{
				// There is no directory, use current
				gpAbsolutePath = "./";
			}

			// Does it exist?
			struct stat s = {0};
			if (stat(gpAbsolutePath.c_str(), &s) != 0)
			{
				// No! Go ahead and create the dir
				mkpath(gpAbsolutePath.c_str(), 0755);
			}

			// Convert what we have got to absolute path
            std::string gpdb_path;
            if(gpAbsolutePath.at(0) == '/')
                gpdb_path = gpAbsolutePath;
            else
                gpdb_path = (string("./") + gpAbsolutePath);
			char *tmp = realpath(gpdb_path.c_str(), NULL);
			if(!tmp)
			{
				// There might be some permission issues
				std::cerr << "ERROR: gpdb file path cannot be resolved  " << gpdb_path << std::endl;
				exit(1);
			}
			else
			{
				// Good, file path converted
				gpAbsolutePath = tmp;
			}
			free(tmp);
		}

		if(docPath.empty())
		{
			docPath = includePath + "doc/";
		}

		docAbsolutePath = resolveVirtualPath(docPath, std::string("."));

		//If generateDoxy is set and there are no arguments generate the doxy file in doc path with the name Doxyfile_autogen.
		if(((!externalDoxy) && (!generateDoxy)) || (args.size() == 0 && generateDoxy))
		doxyPath = docPath + "Doxyfile_autogen";
		
		
	}

	char* envDoxygenPath;
	// Check for user defined Doxygen binary
	envDoxygenPath = getenv("GPDB_DOXYGEN_PATH");
	if(envDoxygenPath != NULL && strlen(envDoxygenPath) > 1)
	{
		doxygenBinary = envDoxygenPath;
	}
	doxygenVersion = exec((doxygenBinary + " --version").c_str(), false);
	trim(doxygenVersion);

	if(doxygenVersion.empty())
	{
		std::cerr << "Cannot determine doxygen version" << std::endl;
		exit(1);
	}
}

void commandlinearguments::gpHelp()
{
	std::cout<<"\nGuided Programming Database Generator \n\n";
	std::cout<<"This program uses doxygen to scan source code files to produce \nuser documentation.\n";
	std::cout<<"The program also produces a database that is used by guided programming \nin the TestTool.\n\n";
	std::cout<<"gp_db_generator <flags> <input dir> <gpdb filename> <doc dir> \n\n";
	std::cout<<"flags :\n";
	std::cout<<"-h  : generates this help for gp_db_generator \n";
	std::cout<<"-r  : recursive. Look throughout input path for source files.\n";
	std::cout<<"-v  : verbose mode, output includes doxygen output.\n";
	std::cout<<"-as : absolute source path, relative if not specified. \n";
	std::cout<<"-ad : absolute doc path, relative if not specified. \n";
	std::cout<<"-s  : run in silent mode, without user query. \n";
	std::cout<<"\ninput dir : path to the directory which contains all the source files,\n";
    std::cout<<"                  for example: ../Libraries/myLib \n";
	std::cout<<"gpdb file : pathname to the .gpdb file to be generated, \n";
	std::cout<<"                  for example: ../Libraries/myLib/gpdb/applib.gpdb \n";
	std::cout<<"doc dir   : documentation destination folder where doxygen puts the html files, \n";
	std::cout<<"                  for example: ../Libraries/myLib/doc \n";
	std::cout<<"\nBy default the version of doxygen used is based on the user's PATH. \n";
	std::cout<<"The version of doxygen can be specified using the GPDB_DOXYGEN_PATH \n";
	std::cout<<"environment variable, for example \n";
	std::cout<<"    setenv GPDB_DOXYGEN_PATH /ltx/bin/doxygen\n\n";
    std::cout<<"If -v is not used, and if the environment variable GPDB_ENABLE_LOGGING\n is set to 'yes', the output is saved in file InputPath/gpdb_log.txt\n";
	std::cout<<"\n\ngp_db_generator -external-doc <doc_path> <gpdb file path>";
    std::cout<<"\n- Use this command to generate the gpdb file from an existing\n  Doxygen output doc directory. Requires xml and html output.";
	std::cout<<"\n\ngp_db_generator -external-doxy <Doxyfile> <gpdb file path> <doc_path>";
	std::cout<<"\n- Use this command to specify the Doxyfile to use.";
	std::cout<<"\n  In this case gp_db_generator will create the gpdb file, and create";
    std::cout<<"\n  the Doxygen output doc directory according to the Doxyfile given.";
	std::cout<<"\n\ngp_db_generator -generate-doxy <Doxyfile>";
	std::cout<<"\n- Use this command to only create the default Doxyfile.";
	std::cout<<"\n  No doc files or gpdb file are created.\n\n";
}

void commandlinearguments::dumpValues()
{
    char cCurrentPath[FILENAME_MAX];

    if (!getcwd(cCurrentPath, sizeof(cCurrentPath)))
    {
        //return errno;
    }
	
    std::string includePathOut = includePath;
	if(!relativeSrc)
	{
		char *tmp = realpath(includePathOut.c_str(), NULL);
		if(tmp)
		{
			includePathOut = tmp;
			free(tmp);
		}
	}
	std::cout << "****************************************************************" << std::endl;
	std::cout << "Current Dir:\t\t"        << cCurrentPath << std::endl;
    
	if(externalDoxy == true)
		std::cout << "external doxyfile Path:\t"<< doxyPath << std::endl;
	else if((externalDoc == false) && (generateDoxy == false))
	std::cout << "Include Path:\t\t"        << includePathOut << std::endl;

	if(generateDoxy == true)
		std::cout << "doxyfile Path:\t\t"<< doxyPath << std::endl;
	else
	{
	std::cout << "Recursive:\t\t"           << (recursive ? "yes" : "no") << std::endl;
	std::cout << "Doc Path:\t\t"            << (relativeDoc ? docPath : docAbsolutePath )<< std::endl;
	std::cout << "GPDB File:\t\t"           << gpdbPath << std::endl;
	std::cout << "Doxygen Version:\t"       << doxygenVersion << std::endl;

	std::cout << "Relative Doc Path:\t"     << (relativeDoc ? "yes" : "no") << std::endl;
	std::cout << "Relative Include Path:\t" << (relativeSrc ? "yes" : "no") << std::endl;
	std::cout << "Verbose Mode:\t\t"        << (virbale ? "yes" : "no") << std::endl;
	}
	std::cout << "****************************************************************" << std::endl;
}


void commandlinearguments::splitString(const std::string &delimiter, std::string src, std::vector<string> &result)
{
	while(src.size() > 0)
	{
		std::string token("");
		size_t pos = src.find(delimiter, 0);
		if(pos != std::string::npos)
		{
			token = src.substr(0, pos);
			src.erase(0, pos + 1);
		}
		else
		{
			token = src;
			src.clear();
		}

		// Skip empty tokens
		if(!token.empty())
			result.push_back(token);
	}
}

void commandlinearguments::normalizeDirectory(std::vector<string> myVector, std::vector<string> &result)
{
	result.clear();
	for( vector<string>::const_iterator i = myVector.begin(); i != myVector.end(); ++i) {
		if (*i != "") 
		{
			if (*i == ".")
				continue;
			else if (*i == "..")
			{
				if(result.size() != 0)
				{
					result.pop_back();
				}
				else
				{
					std::cerr << "Cannot resolve directory - " << vectorToString(myVector) << std::endl;
					exit(1);
				}
			}
			else
				result.push_back(*i);
		}
	}
}

bool commandlinearguments::generateRelativePath(const std::string &basepath, const std::string &relate, std::string &result)
{
	result = "";
	if (basepath[0] != '/') { result = ""; return false; /* do nothing */ }
	if (relate[0] != '/') { result = ""; return false; /* do nothing */ }

	std::vector<string> tempVector, baseVector, relateVector;
	std::vector<string>::iterator r_it, b_it;

	splitString("/", basepath, tempVector); 
	normalizeDirectory(tempVector, baseVector);
	tempVector.clear();
	splitString("/", relate, tempVector); 
	normalizeDirectory(tempVector, relateVector);
	size_t b_sz = baseVector.size(), r_sz = relateVector.size();
	std::string temp;

    size_t isame = 0;
    for(; isame < r_sz && isame < b_sz; ++isame) {
        if (baseVector[isame] != relateVector[isame])
            break;
    }
    for(size_t lp = isame; lp < b_sz; ++lp) {
        result += "../";
    }
    if(isame >= b_sz) //actually isame can't be > b_sz
        result += "./";
    for(size_t lp = isame; lp < r_sz; ++lp) {
        result += relateVector[lp] + '/';
    }
    
	return true;
}

std::string commandlinearguments::resolveVirtualPath(const std::string &path, const std::string &cPath)
{
	std::string ret = "";
	if(path.length() > 0)
	{
		if(path[0] == '/')
		{
			ret = path;
		}
		else
		{
			std::string currentPath = cPath;
			{
				char *tmp = realpath(cPath.c_str(), NULL);
				if(tmp)
				{
					currentPath = tmp;
					free(tmp);
				}
			}

			if(!ends_with(currentPath, "/"))
			{
				currentPath += "/";
			}

			std::string fullPath = currentPath + path;
			std::vector<std::string> inputVector, resultVector;
			splitString("/", fullPath, inputVector);
			normalizeDirectory(inputVector, resultVector);
			ret = vectorToString(resultVector); 
		}
	}

	return ret;
}

std::string vectorToString(const std::vector<std::string> &vector)
{
	std::stringstream ss;
	for( std::vector< std::string >::const_iterator i = vector.begin(); i != vector.end(); ++i)
	{
		ss << "/" << *i;
	}
	ss << "/";

	return ss.str();
}

bool ends_with(const std::string &str, const std::string &suffix)
{
	return str.size() >= suffix.size() &&
		str.compare(str.size() - suffix.size(), suffix.size(), suffix) == 0;
}

void trim(std::string &str, const std::string& whitespace)
{
	size_t strBegin = str.find_first_not_of(whitespace);
	if (strBegin == std::string::npos)
		return; // no content

	size_t strEnd = str.find_last_not_of(whitespace);
	size_t strRange = strEnd - strBegin + 1;

	str = str.substr(strBegin, strRange);
}

std::string exec(const std::string &cmd, bool printToStdOut)
{
	FILE* pipe = popen((cmd + " 2>&1").c_str(),"r");
	if (!pipe)
		return std::string("Cannot pipe command: ") + cmd;

	char buffer[128];
	std::string result = "";
	while(!feof(pipe)) {
		if(fgets(buffer, 128, pipe) != NULL)
		{
			if(printToStdOut)
			{
				filteredout() << buffer;
			}
			else
			{
				result += buffer;
			}
		}
	}
	pclose(pipe);
	return result;
}

std::ostream& filteredout()
{
	if(arg.virbale)
		return std::cout;

	char* debugMode = getenv("GPDB_ENABLE_LOGGING");
	if (debugMode != NULL && strcmp(debugMode, "yes") == 0)
	{
		std::string filepath = arg.includePath + "gpdb_log.txt";
		std::ofstream file;
		file.open(filepath.c_str(),std::fstream::out | std::fstream::app);
		if(file.good())
		{
			file<<dummy.rdbuf();
		}
	}
	else
	{
		dummy.str(std::string());
	}

	return dummy;
}
