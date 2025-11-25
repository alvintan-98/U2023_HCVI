#include <algorithm>
#include <fstream>
#include <getopt.h>
#include <iostream>
#include <libgen.h>
#include <set>
#include <stdlib.h>
#include <string>
#include <errno.h>
#include <unistd.h>
#include <sys/param.h>
#include "CSCTMDLexer.hpp"
#include "CSCTMDParser.hpp"

ANTLR_USING_NAMESPACE(antlr)

static void printHelp(const std::string&);
static void genHeader(std::ofstream& file,
  const CSCTestMethodDescription& tmd);
static void genSource(std::ofstream& file,
  const CSCTestMethodDescription& tmd);
static void genArgsHeader(std::ofstream& file,
  const CSCTestMethodDescription& tmd);
static void genMakefile(std::ofstream& file,
  const CSCTestMethodDescription& tmd);
static std::string getParamValue(const CSCTestMethodDescription::Parameter&
  param, const std::string& value, const std::string which);

int main(int argc, char *argv[])
{
	const std::string progName(::basename(argv[0]));
	const std::string errorString(": ERROR: ");
	std::string outDir;
	static struct option args[] = {
	  { "help",		0, 0, 'h' },
	  { "outDir",	1, 0, 'o' },
	  { 0,			0, 0, 0   }
	};
	while (1) {
		int optIndex = 0;
		int opt = ::getopt_long(argc, argv, "ho:", args, &optIndex);
		if (opt == -1) {
			break;
		}
		switch (opt) {
		  case 'h':
			printHelp(progName);
			return EXIT_SUCCESS;
			break;
		  case 'o':
			outDir = optarg;
			break;
		  case ':':
		  case '?':
			printHelp(progName);
			return EXIT_FAILURE;
		}
	}
	std::string fileName;
	if (optind + 1 == argc) {
		fileName = argv[optind];
	} else {
		printHelp(progName);
		return EXIT_FAILURE;
	}
	std::ifstream tmdFile(fileName.c_str());
	if (!tmdFile) {
        char szError[1024];
		std::cerr << progName << errorString << fileName << ": "
		  << strerror_r(errno, szError, 1024) << std::endl;
		return EXIT_FAILURE;
	}
	CSCTMDLexer lexer(tmdFile);
	CSCTMDParser parser(lexer);
	try {
		parser.parse();
	} catch(const RecognitionException& e) {
		std::cerr << progName << errorString << fileName << ": "
		  << "line " << e.getLine() << ":" << e.getColumn() << ": "
		  << e.getMessage() << std::endl;
		return EXIT_FAILURE;
	} catch(const ANTLRException& e) {
		std::cerr << progName << errorString << fileName << ": " <<
		  e.getMessage() << std::endl;
		return EXIT_FAILURE;
	} catch(const std::exception& e) {
		std::cerr << progName << errorString << fileName << ": " <<
		  e.what() << std::endl;
		return EXIT_FAILURE;
	}
	if (outDir.empty() == true) {
		char buffer[MAXPATHLEN + 1];
		::strcpy(buffer, fileName.c_str());
		outDir = ::dirname(buffer);
	}
	const CSCTestMethodDescription& tmd = parser.getTestMethodDescription();
	std::string hPath(outDir + "/" + tmd.getName() + ".h");
	if (::access(hPath.c_str(), F_OK) != 0) {
		std::ofstream hFile(hPath.c_str());
		if (!hFile) {
            char szError[1024];
			std::cerr << progName << errorString << hFile << ": "
			  << strerror_r(errno, szError, 1024) << std::endl;
			return EXIT_FAILURE;
		}
		genHeader(hFile, tmd);
	}
	std::string cppPath(outDir + "/" + tmd.getName() + ".cpp");
	if (::access(cppPath.c_str(), F_OK) != 0) {
		std::ofstream cppFile(cppPath.c_str());
		if (!cppFile) {
            char szError[1024];
			std::cerr << progName << errorString << cppFile << ": "
			  << strerror_r(errno, szError, 1024) << std::endl;
			return EXIT_FAILURE;
		}
		genSource(cppFile, tmd);
	}
	hPath = outDir + "/" + tmd.getName() + "Args.h";
	std::ofstream hFile(hPath.c_str());
	if (!hFile) {
        char szError[1024];
		std::cerr << progName << errorString << hFile << ": "
		  << strerror_r(errno, szError, 1024) << std::endl;
		return EXIT_FAILURE;
	}
	try {
		genArgsHeader(hFile, tmd);
	} catch(const std::exception& e) {
		std::cerr << progName << errorString << fileName << ": " <<
		  e.what() << std::endl;
		return EXIT_FAILURE;
	}
	std::string makePath(outDir + "/makefile");
	if (::access(makePath.c_str(), F_OK) != 0) {
		std::ofstream makeFile(makePath.c_str());
		if (!makeFile) {
            char szError[1024];
			std::cerr << progName << errorString << makeFile << ": "
			  << strerror_r(errno, szError, 1024) << std::endl;
			return EXIT_FAILURE;
		}
		genMakefile(makeFile, tmd);
	}
	return EXIT_SUCCESS;
}

static void printHelp(const std::string& progName)
{
	std::cout << "Usage: " << std::endl;
	std::cout << "  " << progName << " [options [args]] <TMD file>"
	  << std::endl << std::endl;
	std::cout << "  Options:" << std::endl;
	std::cout << std::endl;
	std::cout << "    --help                 -h                  Display this information" << std::endl;
	std::cout << "    --outDir <directory>   -o <directory>      Output directory" << std::endl;
}

static void genHeader(std::ofstream& file,
  const CSCTestMethodDescription& tmd)
{
	const std::string indent("    ");
	const std::string className(tmd.getName());
	std::string upperClassName(className);
	std::transform(upperClassName.begin(), upperClassName.end(),
	  upperClassName.begin(), toupper);
	file << "// !!!!!---------------------------------------------------------------!!!!!" << std::endl;
	file << "// !!!!! Do not modify or delete any lines in this file.  Additions    !!!!!" << std::endl;
	file << "// !!!!! may be made to the private section of the class.              !!!!!" << std::endl;
	file << "// !!!!!---------------------------------------------------------------!!!!!" << std::endl;
	file << "#ifndef  _" << upperClassName << "_H_" << std::endl << std::endl;
	file << "#include \"CSCTestMethod.h\"" << std::endl;
	file << "#include \"" << className << "Args.h\"" << std::endl;
	file << "#include \"CscDmd.h\"" << std::endl << std::endl;
	file << "class " << className << " : public CSCTestMethod" << std::endl;
	file << "{" << std::endl;
	file << "public:" << std::endl;
	file << indent << className << "();" << std::endl;
	file << indent << "virtual ~" << className << "();" << std::endl
	  << std::endl;
	file << indent << "virtual void begin();" << std::endl;
	file << indent << "virtual void main();" << std::endl;
	file << indent << "virtual void end();" << std::endl << std::endl;
	file << "private:" << std::endl;
	file << indent << className << "(const " << className << "& source);"
	  << std::endl;
	file << indent << className << "& operator=(const " << className
	  << "& source);" << std::endl << std::endl;
	file << indent << className << "Args args;" << std::endl;
	file << indent << "DEFINE_TEST_METHOD_CLASS(" << className << ")"
	  << std::endl <<std::endl;
	file << indent << "// !!!!! Add your code after this line. !!!!!"
	  << std::endl <<std::endl;
	file << "};" << std::endl <<std::endl;
	file << "#define  _" << upperClassName << "_H_" << std::endl;
	file << "#endif //_" << upperClassName << "_H_" << std::endl;
}

static void genSource(std::ofstream& file,
  const CSCTestMethodDescription& tmd)
{
	const std::string className(tmd.getName());
	file << "#include \"" << className << ".h\"" << std::endl << std::endl;
	file << "// !!!!! Do not modify or delete next line. !!!!!" << std::endl;
	file << "IMPLEMENT_TEST_METHOD_CLASS(" << className << ")" << std::endl
	  << std::endl;
	file << className << "::" << className << "()" << std::endl << "{"
	  << std::endl << "}" << std::endl << std::endl;
	file << className << "::~" << className << "()" << std::endl << "{"
	  << std::endl << "}" << std::endl << std::endl;
	file << "void " << className << "::begin()" << std::endl << "{"
	  << std::endl << "}" << std::endl << std::endl;
	file << "void " << className << "::main()" << std::endl << "{"
	  << std::endl << "}" << std::endl << std::endl;
	file << "void " << className << "::end()" << std::endl << "{"
	  << std::endl << "}" << std::endl;
}

static void genArgsHeader(std::ofstream& file,
  const CSCTestMethodDescription& tmd)
{
	const std::string indent("    ");
	std::string className(tmd.getName());
	std::string upperClassName(className);
	std::transform(upperClassName.begin(), upperClassName.end(),
	  upperClassName.begin(), toupper);
	className += "Args";
	file << "// !!!!!---------------------------------------------------------------!!!!!" << std::endl;
	file << "// !!!!! This file is auto generated from the test method description. !!!!!" << std::endl;
	file << "// !!!!! Do not modify this file in any way.                           !!!!!" << std::endl;
	file << "// !!!!!---------------------------------------------------------------!!!!!" << std::endl;
	file << std::endl;
	file << "#ifndef  _" << upperClassName << "_ARGS_H_" << std::endl
	  << std::endl;
	file << "#include \"CSCTestMethodArgs.h\"" << std::endl << std::endl;
	file << "class " << className << " : public CSCTestMethodArgs"
	  << std::endl;
	file << "{" << std::endl;
	file << "public:" << std::endl;
	const std::vector<CSCTestMethodDescription::Parameter*>&parameters =
	  tmd.getParameters();
	file << indent << className << "()";

	// Class constructor initialization list
	std::string initString("  : ");
	for (std::vector<CSCTestMethodDescription::Parameter*>::const_iterator
	  pos = parameters.begin(); pos != parameters.end(); ++pos) {
		const CSCTestMethodDescription::Parameter& param = *(*pos);
		if (param.isList() == true) {
			continue;
		} else if (param.getType()
		  >= CSCTestMethodDescription::Parameter::t_StringFirst
		  && param.getType()
		  <= CSCTestMethodDescription::Parameter::t_StringLast
		  && param.getDefaultValues().empty() == true) {
			continue;
		}
		if (initString.empty() == false) {
			file << std::endl << indent << initString;
			initString.clear();
		} else {
			file << "," << std::endl << indent << indent;
		}
		file << param.getName() << "(";
		if (param.getDefaultValues().empty() == true) {
			file << "0";
		} else {
			file << getParamValue(param, param.getDefaultValues().front(),
			  "default");
		}
		file << ")";
	}
	file << " {" << std::endl << std::endl;

	// List default values.
	unsigned int num = 0;
	for (std::vector<CSCTestMethodDescription::Parameter*>::const_iterator
	  pos = parameters.begin(); pos != parameters.end(); ++pos) {
		const CSCTestMethodDescription::Parameter& param = *(*pos);
		if (param.isList() == true && param.getDefaultValues().empty()
		  == false) {
			const std::vector<std::string>&defaultValues =
			  param.getDefaultValues();
			for (std::vector<std::string>::const_iterator defPos =
			  defaultValues.begin(); defPos != defaultValues.end();
			  ++defPos) {
				file << indent << indent << param.getName() << ".push_back("
				  << getParamValue(param, *defPos, "default") << ");"
				  << std::endl;
			}
			++num;
		}
	}
	if (num > 0) {
		file << std::endl;
	}

	// Set dispatch tables.
	num = 0;
	for (std::vector<CSCTestMethodDescription::Parameter*>::const_iterator
	  pos = parameters.begin(); pos != parameters.end(); ++pos) {
		const CSCTestMethodDescription::Parameter& param = *(*pos);
		file << indent << indent << "m_setFunctions[\"" << param.getName()
		  << "\"] = (cscTestMethodArgsSetFunction)&" << className << "::set"
		  << param.getName() << ";" << std::endl;
		++num;
	}
	if (num > 0) {
		file << std::endl;
	}

	// Add dispatch tables.
	num = 0;
	for (std::vector<CSCTestMethodDescription::Parameter*>::const_iterator
	  pos = parameters.begin(); pos != parameters.end(); ++pos) {
		const CSCTestMethodDescription::Parameter& param = *(*pos);
		if (param.isList() == true) {
			file << indent << indent << "m_addFunctions[\"" << param.getName()
			  << "\"] = (cscTestMethodArgsSetFunction)&" << className
			  << "::add" << param.getName() << ";" << std::endl;
			++num;
		}
	}
	if (num > 0) {
		file << std::endl;
	}

	// Get dispatch tables.
	num = 0;
	for (std::vector<CSCTestMethodDescription::Parameter*>::const_iterator
	  pos = parameters.begin(); pos != parameters.end(); ++pos) {
		const CSCTestMethodDescription::Parameter& param = *(*pos);
		file << indent << indent << "m_getFunctions[\"" << param.getName()
		  << "\"] = (cscTestMethodArgsGetFunction)&" << className << "::get"
		  << param.getName() << ";" << std::endl;
		++num;
	}
	if (num > 0) {
		file << std::endl;
	}

	// List members
	num = 0;
	for (std::vector<CSCTestMethodDescription::Parameter*>::const_iterator
	  pos = parameters.begin(); pos != parameters.end(); ++pos) {
		const CSCTestMethodDescription::Parameter& param = *(*pos);
		if (param.isList() == true) {
			file << indent << indent << "m_listMembers.insert(\""
			  << param.getName() << "\");" << std::endl;
			++num;
		}
	}
	if (num > 0) {
		file << std::endl;
	}

	// Required members
	for (std::vector<CSCTestMethodDescription::Parameter*>::const_iterator
	  pos = parameters.begin(); pos != parameters.end(); ++pos) {
		const CSCTestMethodDescription::Parameter& param = *(*pos);
		if (param.isOptional() == false) {
			file << indent << indent << "m_requiredMembers.insert(\""
			  << param.getName() << "\");" << std::endl;
		}
	}
	file << indent << "}" << std::endl;

	file << indent << "virtual ~" << className << "() {}" << std::endl
	  << std::endl;

	// Member variables
	for (std::vector<CSCTestMethodDescription::Parameter*>::const_iterator
	  pos = parameters.begin(); pos != parameters.end(); ++pos) {
		const CSCTestMethodDescription::Parameter& param = *(*pos);
		std::string strType;
		if (param.getType()
		  >= CSCTestMethodDescription::Parameter::t_StringFirst
		  && param.getType()
		  <= CSCTestMethodDescription::Parameter::t_StringLast) {
			strType = "std::string";
		} else {
			std::ostringstream os;
			os << param.getType();
			strType = os.str();
		}
		if (param.isList() == true) {
			file << indent << "std::vector<" << strType << ">"
			  << param.getName() << ";" << std::endl;
		} else {
			file << indent << strType << " " << param.getName() << ";"
			  << std::endl;
		}
	}

	file << std::endl;
	file << "private:" << std::endl;
	file << indent << className << "(const " << className << "& source);"
	  << std::endl;
	file << indent << className << "& operator=(const " << className
	  << "& source);" << std::endl;

	// Set, add, and get functions
	for (std::vector<CSCTestMethodDescription::Parameter*>::const_iterator
	  pos = parameters.begin(); pos != parameters.end(); ++pos) {
		const CSCTestMethodDescription::Parameter& param = *(*pos);
		file << std::endl;

		std::string strType;
		if (param.getType()
		  >= CSCTestMethodDescription::Parameter::t_StringFirst
		  && param.getType()
		  <= CSCTestMethodDescription::Parameter::t_StringLast) {
			strType = "std::string";
		} else {
			std::ostringstream os;
			os << param.getType();
			strType = os.str();
		}

		// Set
		file << indent << "void set" << param.getName()
		  << "(const std::string& value) {" << std::endl;
		if (param.isList() == true) {
			file << indent << indent << param.getName() << ".clear();"
			  << std::endl;
			file << indent << indent << "if (value.empty() == false) {"
			  << std::endl;
			file << indent << indent << indent << "add" << param.getName()
			  << "(value);" << std::endl;
			file << indent << indent << "}" << std::endl;
		} else {
			file << indent << indent << "setValue(\"" << param.getName()
			  << "\", " << param.getName() << ", value";
			if (param.getMinimumValue().empty() == false) {
				file << ", " << getParamValue(param, param.getMinimumValue(),
				  "minimum");
			}
			if (param.getMaximumValue().empty() == false) {
				if (param.getMinimumValue().empty() == true) {
					file << ", std::numeric_limits<" << param.getType() <<
					  ">::max()";
				}
				file << ", " << getParamValue(param, param.getMaximumValue(),
				  "maximum");
			}
			file << ");" << std::endl;
		}
		file << indent << "}" << std::endl;

		// Add
		if (param.isList() == true) {
			file << indent << "void add" << param.getName()
			  << "(const std::string& value) {" << std::endl;
			file << indent << indent << strType << " myValue;" << std::endl;
			file << indent << indent << "setValue(\"" << param.getName()
			  << "\", myValue, value";
			if (param.getMinimumValue().empty() == false) {
				file << ", " << getParamValue(param, param.getMinimumValue(),
				  "minimum");
			}
			if (param.getMaximumValue().empty() == false) {
				if (param.getMinimumValue().empty() == true) {
					file << ", std::numeric_limits<" << param.getType() <<
					  ">::max()";
				}
				file << ", " << getParamValue(param, param.getMaximumValue(),
				  "maximum");
			}
			file << ");" << std::endl;
			file << indent << indent << param.getName()
			  << ".push_back(myValue);" << std::endl;
			file << indent << "}" << std::endl;
		}

		// Get
		file << indent << "void get" << param.getName()
		  << "(std::vector<std::string>& value) const {" << std::endl;
		if (param.isList() == true) {
			std::string strType;
			if (param.getType()
			  >= CSCTestMethodDescription::Parameter::t_StringFirst
			  && param.getType()
			  <= CSCTestMethodDescription::Parameter::t_StringLast) {
				strType = "std::string";
			} else {
				std::ostringstream os;
				os << param.getType();
				strType = os.str();
			}
			file << indent << indent << "for (std::vector<" << strType
			  << ">::const_iterator pos = " << param.getName()
			  << ".begin(); pos != " << param.getName()
			  << ".end(); ++pos) {" << std::endl;
			file << indent << indent << indent
			  << "value.push_back(getValue(*pos));" << std::endl;
			file << indent << indent << "}" << std::endl;
		} else {
			file << indent << indent << "value.push_back(getValue("
			  << param.getName() << "));" << std::endl;
		}
		file << indent << "}" << std::endl;
	}

	file << "};" << std::endl << std::endl;
	file << "#define  _" << upperClassName << "_ARGS_H_" << std::endl;
	file << "#endif //_" << upperClassName << "_ARGS_H_" << std::endl;
}

static void genMakefile(std::ofstream& file,
  const CSCTestMethodDescription& tmd)
{
	const std::string indent("\t");
	file << "TESTLIB = " << tmd.getName() <<  ".so" << std::endl << std::endl;
	file << "# NOTE:  For every .tmd file in the TESTMETHODS macro, a build rule needs" << std::endl;
	file << "# to be added at the bottom of the file to create a dependency between" << std::endl;
	file << "# test method description and the internal C++ implementation header file." << std::endl;
	file << "TESTMETHODS = \\" << std::endl;
	file << indent << tmd.getName() << ".tmd \\" << std::endl;
	file << indent << "#" << std::endl << std::endl;
	file << "C++_FLAGS = \\" << std::endl;
	file << indent << "-Wall \\" << std::endl;
	file << indent << "#" << std::endl << std::endl;
	file << "C++_INCLUDES = \\" << std::endl;
	file << indent << "#" << std::endl << std::endl;
	file << "LD_FLAGS = \\" << std::endl;
	file << indent << "#" << std::endl << std::endl;
	file << "LIBS = \\" << std::endl;
	file << indent << "#" << std::endl << std::endl;
	file << "include $(DMD)/sys/testmethods.makefile" << std::endl
	  << std::endl;
	file << tmd.getName() << "Args.h: " << tmd.getName() << ".tmd"
	  << std::endl;
    file << indent << "$(DMD)/bin/tmt $<" << std::endl;

}

static std::string getParamValue(const CSCTestMethodDescription::Parameter&
  param, const std::string& value, const std::string which)
{
	static std::set<std::string>validUnits;
	if (validUnits.empty() == true) {
		validUnits.insert("a");
		validUnits.insert("cel");
		validUnits.insert("f");
		validUnits.insert("h");
		validUnits.insert("hz");
		validUnits.insert("m");
		validUnits.insert("ohm");
		validUnits.insert("s");
		validUnits.insert("v");
		validUnits.insert("w");
	}
	if (param.getType() >= CSCTestMethodDescription::Parameter::t_StringFirst
	 && param.getType() <= CSCTestMethodDescription::Parameter::t_StringLast){
		return '"' + value + '"';
	}
	std::istringstream is(value);
	std::ostringstream cValue;
	switch (param.getType()) {
	  case CSCTestMethodDescription::Parameter::t_Char: {
		char v; is >> v; cValue << v; break; }
	  case CSCTestMethodDescription::Parameter::t_uChar: {
		unsigned char v; is >> v; cValue << v; break; }
	  case CSCTestMethodDescription::Parameter::t_Int: {
		int v; is >> v; cValue << v; break; }
	  case CSCTestMethodDescription::Parameter::t_uInt: {
		unsigned int v; is >> v; cValue << v; break; }
	  case CSCTestMethodDescription::Parameter::t_Long: {
		long v; is >> v; cValue << v; break; }
	  case CSCTestMethodDescription::Parameter::t_uLong: {
		unsigned long v; is >> v; cValue << v; break; }
	  case CSCTestMethodDescription::Parameter::t_LongLong: {
		long long v; is >> v; cValue << v; break; }
	  case CSCTestMethodDescription::Parameter::t_uLongLong: {
		unsigned long long v; is >> v; cValue << v; break; }
	  case CSCTestMethodDescription::Parameter::t_Double: {
		double v; is >> v; cValue << "(double)" << v; break; }
	  default:
		break;
	}
	std::ios::pos_type valueSize = value.size();
	if (is.tellg() < valueSize) {
		char mult;
		is >> mult;
		std::string units;
		if (is.tellg() > valueSize) {
			is >> units;
			if (is.tellg() != valueSize) {
				throw std::invalid_argument("parameter: " + param.getName()
				  + ": invalid " + which + " value: " + value);
			}
		}
		switch (mult) {
		  case 'a': cValue << "e-18"; break;
		  case 'f': cValue << "e-15"; break;
		  case 'p': cValue << "e-12"; break;
		  case 'n': cValue << "e-9"; break;
		  case 'u': cValue << "e-6"; break;
		  case 'm': cValue << "e-3"; break;
		  case 'k': cValue << "e+3"; break;
		  case 'M': cValue << "e+6"; break;
		  case 'G': cValue << "e+9"; break;
		  case 'T': cValue << "e+12"; break;
		  case 'P': cValue << "e+15"; break;
		  case 'E': cValue << "e+18"; break;
		  default: units = mult + units; break;
		}
		if (units.empty() == false) {
			std::transform(units.begin(), units.end(), units.begin(),
			  tolower);
			if (validUnits.find(units) == validUnits.end()) {
				throw std::invalid_argument("parameter: " + param.getName()
				  + ": invalid " + which + " value: " + value);
			}
		}
	}
	return cValue.str();
}
