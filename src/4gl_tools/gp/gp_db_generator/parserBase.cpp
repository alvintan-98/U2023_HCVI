#include "parserBase.h"
#include <fcntl.h>	// open() and O_XXX flags 
#include <sys/stat.h>	// S_IXXX flags 
#include <sys/types.h>	// mode_t 
#include <unistd.h>	// close() 
#include <stdint.h>     // uint32_t
#include <stdlib.h>
#include <stdio.h>
//#include <ctype.h> //isspace
#include <string.h>
#include <algorithm>
///////////  TEMPORARY
#include <iostream>///////////////
///////////  TEMPORARY

// includes needed by mkpath
#include <libgen.h>
#include <errno.h>

// includes needed for exception handling
#include <new>
#include <stdexcept>

using namespace parser;

strings ParserBase::modifier;

// Utility functions

// Function with behaviour like `mkdir -p'
int mkpath(const char *s, mode_t mode)
{
	char *q, *r = NULL, *path = NULL, *up = NULL;
	int rv;

	rv = -1;
	if (strcmp(s, ".") == 0 || strcmp(s, "/") == 0)
		return (0);

	if ((path = strdup(s)) == NULL)
		exit(1);

	if ((q = strdup(s)) == NULL)
		exit(1);

	if ((r = dirname(q)) == NULL)
		goto out;

	if ((up = strdup(r)) == NULL)
		exit(1);

	if ((mkpath(up, mode) == -1) && (errno != EEXIST))
		goto out;

	if ((mkdir(path, mode) == -1) && (errno != EEXIST))
		rv = -1;
	else
		rv = 0;

out:
	if (up != NULL)
		free(up);
	free(q);
	free(path);
	return (rv);
}

ParserBase::ParserBase()
{
	filteredout() << "apiParser v. 1.0 "  << endl;
	/// common modifiers
	modifier.push_back("static");//1
	modifier.push_back("const");
	modifier.push_back("extern");
	/// variable specific
	modifier.push_back("signed");//4
	modifier.push_back("unsigned");
	modifier.push_back("auto");//
	modifier.push_back("mutable");//
	modifier.push_back("volatile");
	modifier.push_back("register");//9
	/// function specific
	modifier.push_back("virtual");
	modifier.push_back("friend");
	modifier.push_back("inline");
	modifier.push_back("operator");
	modifier.push_back("template"); /// 14
	/// type modifiers
	modifier.push_back("");//reserved
	modifier.push_back("");//reserved (TYPE_BASE)
	modifier.push_back("");//reserved (TYPE_FUNCTION) //17
	modifier.push_back("define");
	modifier.push_back("typedef");
	modifier.push_back("union");
	modifier.push_back("enum");
	modifier.push_back("struct");
	modifier.push_back("class");
	modifier.push_back("namespace");
	//modifier.push_back("template");
	modifier.push_back("typename");//25
	modifier.push_back("");//reserved (TYPE_ENUMERATOR )
	modifier.push_back("");//reserved (TYPE_VARIABLE) //17

	/// access
	modifier.push_back("public");	/// 28
	modifier.push_back("protected");// 29
	modifier.push_back("private");	/// 30

	// header
	setHelpPath("");

	if(arg.version != 1)
	{
		setHeaderEnable(true);
	}
	else
	{
		setHeaderEnable(false);
	}
	headerName = "gpdb";
}

ParserBase::~ParserBase()
{
	string path;
	userTypes.clear();
	constants.clear();

	// Remove leftover files		
	if(arg.removeDocFolder)
		exec(std::string("rm -rf " + arg.docPath + "xml"), false /*dont show anything*/);
	
	if(arg.removeDoxyFile)
		remove( arg.doxyPath.c_str() );
	
}

// uint32_t bitmap - IN / OUT parameter bits are added to
// string tpInfo - IN parameter with multiple or single keywords
void ParserBase::setFlag(uint32_t& bitmap, const string& tpInfo)
{
	static uint32_t sz = modifier.size();
	string mod;
	string::size_type curr = 0, last = 0;

	while( last != string::npos ) 
	{
		curr = tpInfo.find_first_of( " \t\n\r\v\f", last );
		mod = tpInfo.substr(last, curr - last);
		last = tpInfo.find_first_not_of( " \t\n\r\v\f", curr );
		
		for(uint32_t i = 0; i < sz; i++)
		{
			if(modifier[i] == mod)
			{
				if( i < 14 )
					SET_MOD(bitmap, (1 << i));
				else if( i < 25 )
					SET_TYPE(bitmap, (1 << (i - 1)));
				else
					SET_ACCESS(bitmap, (1 << (i - 1)));
				break;
			}
		}
	}
}


// gets SType by string, uninitialized SType if nothig is found
SType ParserBase::getType(const string& str)
{
	//cout << "\ngetType: input = " << str << " len = " << str.size() << endl;
	string query = str;
	uint32_t pos = str.find_first_of("&*");
	if( pos != string::npos )
		query.erase(pos);
	
	//cout << "getType: query = " << query << " len = " << query.size() << endl;
	SType retval;

	int sz = userTypes[0].mem.size();
	// search in variables
	for(int i = 0; i < sz; i++)
	{
//		fprintf (stderr, "getType: var.name = %s\n", variables[i].name.c_str());
		if( query == userTypes[0].mem[i].name )
			return getType(userTypes[0].mem[i].typeInfo);
	}
	// search in apiTypes;
	sz = userTypes.size();
	for(int i = 0; i < sz; i++)
	{
//		fprintf (stderr, "getType: UT.name = %s\n", userTypes[i].name.c_str());
		if( query == userTypes[i].name )
			return userTypes[i];
	}

	// search in functions and member variables;
	for(int i = 0; i < sz; i++)
	{
		int fsz = userTypes[i].func.size(), msz = userTypes[i].mem.size();
		for(int j = 0; j < fsz; j++)
		{
			if( query == userTypes[i].func[j].name )
				return getType(userTypes[i].func[j].retval);
		}
		for(int j = 0; j < msz; j++)
		{
			if( query == userTypes[i].mem[j].name )
				return getType(userTypes[i].mem[j].typeInfo);
		}
	}
	// search in enumerators
	for(int i = 1; i < sz; i++)
	{
		if( GET_TYPE(userTypes[i].bmTypeInfo) & TYPE_ENUM )
		{
			int nsz = userTypes[i].names.size();
			for(int j = 0; j < nsz; j++)
			{
				if( query == userTypes[i].names[j].name )
					return getType(userTypes[i].name);
			}
		}
	}
	// search in constants?
	return retval;
}

////*****************		Read-Write		*********************//

int ParserBase::readParserConfig(const char* pathname)
{
    int fd = open(pathname, O_RDONLY);
    if( fd < 0 )
    {
        fprintf (stderr, "ParserBase::readParserConfig: Cannot open file %s\n", pathname);
        exit (1);
    }

    if(headerEnable)
    {
        if( !readHeader(fd) )
            return 0;
    }

    if( !readVec(fd, userTypes) )
        return 0;

    if( !readVec(fd, constants) )
        return 0;

    if( close(fd) != 0 )
    {
        fprintf (stderr, "ParserBase::readParserConfig: Cannot close file (descriptor=%d)\n", fd);
        exit (1);
    }

    return 1;
}

int ParserBase::writeParserConfig(const char* outputPath)
{
    int fd = open(outputPath, O_RDWR, S_IWUSR | S_IRUSR | S_IRGRP | S_IROTH);
    if( fd < 0 )
    {// file does not exist
        fd = open(outputPath, O_RDWR | O_CREAT, S_IWUSR | S_IRUSR | S_IRGRP | S_IROTH);
        if( fd < 0 )
        {
            fprintf (stderr, "ParserBase::writeParserConfig: Cannot open file %s\n", outputPath);
            exit (1);
        }
    }
    else
    {
        // file exists
        if( close(fd) != 0 )
        {
            fprintf (stderr, "ParserBase::writeParserConfig: (2) Cannot close file (descriptor=%d)\n", fd);
            exit (1);
        }
        if( remove(outputPath) == -1 )
        {
            fprintf (stderr, "ParserBase::writeParserConfig: (3) Cannot delete existing config file (descriptor=%d)\n", fd);
            exit (1);
        }

        fd = open(outputPath, O_RDWR | O_CREAT, S_IWUSR | S_IRUSR | S_IRGRP | S_IROTH);
    }

    if(headerEnable)
    {
        if( !writeHeader(fd) )
            return 0;
    }
    
    if( !writeVec(fd, userTypes) )
        return 0;

    if( !writeVec(fd, constants) )
        return 0;

    if( close(fd) != 0 )
    {
        fprintf (stderr, "ParserBase::writeParserConfig: (5) Cannot close file (descriptor=%d)\n", fd);
        exit (1);
    }

    return 1;
}

    template <class Vec>
int ParserBase::readVec(int fd, Vec& v)
{
    v.clear();
    uint32_t sz = 0;

    if( !readNum(fd, sz) )
        return 0;

    try
    {
        v.resize(sz);
    }
    catch (std::length_error &e)
    {
        std::cerr << "Exception in base parser (line: " << __LINE__ << ")" << std::endl;
        throw;
    }

    for(uint32_t i = 0; i < sz; i++)
    {
        if( !readParserConfig(v[i], fd) )
        {
            fprintf (stderr, "ParserBase::readVec: Cannot read vector\n");
            return 0;
        }
    }
    return 1;
}

    template <class Vec>
int ParserBase::writeVec(int fd, Vec& v)
{
    uint32_t sz = v.size();
    if( !writeNum(fd, sz) )
        return 0;

    for(uint32_t i = 0; i < sz; i++)
    {
        if( !writeParserConfig(v[i], fd) )
        {
            fprintf (stderr, "ParserBase::writeVec: Cannot write vector (descriptor=%d)\n", fd);
            return 0;
        }
    }
    return 1;
}

int ParserBase::readHeader(int fd)
{
    int hdrLength = headerName.length();

    char* p = NULL;
    try
    {
        p = new char[hdrLength + 1];
    }
    catch (std::bad_alloc& e)
    {
        // New has crashed!
        std::cerr << "Exception in base parser (line: " << __LINE__ << ")" << std::endl;
        throw;
    }

    // there is no need to check for p==0, because new will throw an exception during memory allocation
    if( read(fd, p, hdrLength) < 0 )
    {
        std::cerr << "readString: Cannot read string" << std::endl;
        return 0;
    }

    string dummy;
    if(!readString(fd, dummy)) // Read Header Start
    {
        std::cerr << "readString: Cannot read header start" << std::endl;
        return 0;
    }
    if(!readString(fd, dummy)) // Read Help Path
    {
        std::cerr << "readString: Cannot read header path" << std::endl;
        return 0;
    }
    if(!readString(fd, dummy)) // Read Header End
    {
        std::cerr << "readString: Cannot read header end" << std::endl;
        return 0;
    }

    return 1;
}

int ParserBase::writeHeader(int fd)
{
    if( write(fd, headerName.c_str(), headerName.length()) < 0 )
    {
        fprintf (stderr, "writeString: Cannot write header\n");
        return 0;
    }

    string kw_helpPath = "helppath"; //kw = key word
    if( !writeString(fd, kw_helpPath) )
        return 0;
    
    string str = strHelpPath;
    if( !writeString(fd, str) )
        return 0;

    string kw_headerEnd = "hdrend"; //kw = key word
    if( !writeString(fd, kw_headerEnd) )
        return 0;
    
    return 1;
}

void ParserBase::setHelpPath(string str)
{
    strHelpPath = str;
}

int ParserBase::writeString(int fd, string& str)
{
    uint32_t sz = str.size();
    if( !writeNum(fd, sz) )
        return 0;

    if( write(fd, str.c_str(), sz) < 0 )
    {
        fprintf (stderr, "writeString: Cannot write string\n");
        return 0;
    }

    return 1;
}

int ParserBase::readString(int fd, string& str)
{
    uint32_t sz = 0;
    if( !readNum(fd, sz) )
        return 0;

    char *p = NULL;

    try
    {
        str.resize(sz);
        p = new char[sz+1];
    }
    catch (std::length_error &e)
    {
        // Resize has crashed
        // it is not needed to delete *p here because it should be NULL
        std::cerr << "Exception in base parser (line: " << __LINE__ << ")" << std::endl;
        throw;
    }
    catch (std::bad_alloc& e)
    {
        // New has crashed!
        std::cerr << "Exception in base parser (line: " << __LINE__ << ")" << std::endl;
        throw;
    }

    // there is no need to check for p==0, because new will throw an exception during memory allocation
    if( read(fd, p, sz) < 0 )
    {
        fprintf (stderr, "readString: Cannot read string\n");
        return 0;
    }

    p[sz] = '\0';
    str = p;
    delete[] p;

    return 1;
}

int ParserBase::writeNum(int fd, unsigned int& num)
{
    if( write(fd, &num, sizeof(int)) < 0 )
    {
        fprintf (stderr, "ParserBase::writeNum: Cannot write num\n");
        return 0;
    }

    return 1;
}

int ParserBase::readNum(int fd, unsigned int& num)
{
    if( read(fd, &num, sizeof(int)) < 0 )
    {
        fprintf (stderr, "ParserBase::readNum: Cannot read sz\n");
        return 0;
    }

    return 1;
}

int ParserBase::writeParserConfig(SType& type, int fd)
{
    if( !writeNum(fd, type.bmTypeInfo) )
        return 0;

    if( !writeString(fd, type.name) )
        return 0;

    if( !writeString(fd, type.helpLink) )
        return 0;

    if( !writeString(fd, type.fileName) )
        return 0;

    if( !writeNum(fd, type.lineNum) )
        return 0;

    if( !writeString(fd, type.scope) )
        return 0;

    if( !writeString(fd, type.implements) )
        return 0;

    if( !writeVec(fd, type.func) )
        return 0;

    if( !writeVec(fd, type.mem) )
        return 0;


    uint32_t sz = type.names.size();
    if( !writeNum(fd, sz) )
        return 0;

    for(uint32_t i = 0; i < sz; i++)
    {
        if( !writeNum(fd, type.names[i].bmTypeInfo) )
            return 0;

        if( !writeString(fd, type.names[i].name) )
            return 0;

        if( !writeString(fd, type.names[i].helpLink) )
            return 0;

        if( !writeString(fd, type.names[i].fileName) )
            return 0;

        if( !writeNum(fd, type.names[i].lineNum) )
            return 0;
    }

    return 1;
}

int ParserBase::readParserConfig(SType& type, int fd)
{
    if( !readNum(fd, type.bmTypeInfo) )
        return 0;

    if( !readString(fd, type.name) )
        return 0;

    if( !readString(fd, type.helpLink) )
        return 0;

    if( !readString(fd, type.fileName) )
        return 0;

    if( !readNum(fd, type.lineNum) )
        return 0;

    if( !readString(fd, type.scope) )
        return 0;

    if( !readString(fd, type.implements) )
        return 0;

    if( !readVec(fd, type.func) )
        return 0;

    if( !readVec(fd, type.mem) )
        return 0;


    uint32_t sz = type.names.size();
    if( !readNum(fd, sz) )
        return 0;

    try
    {
        type.names.resize(sz);
    }
    catch (std::length_error &e)
    {
        std::cerr << "Exception in base parser (line: " << __LINE__ << ")" << std::endl;
        throw;
    }


    for(uint32_t i = 0; i < sz; i++)
    {
        if( !readNum(fd, type.names[i].bmTypeInfo) )
            return 0;

        if( !readString(fd, type.names[i].name) )
            return 0;

        if( !readString(fd, type.names[i].helpLink) )
            return 0;

        if( !readString(fd, type.names[i].fileName) )
            return 0;

        if( !readNum(fd, type.names[i].lineNum) )
            return 0;
    }

    return 1;
}

int ParserBase::writeParserConfig(SFunc& func, int fd)
{
    if( !writeNum(fd, func.bmTypeInfo) )
        return 0;

    if( !writeString(fd, func.retval) )
        return 0;

    if( !writeString(fd, func.name) )
        return 0;

    if( !writeString(fd, func.helpLink) )
        return 0;

    if( !writeString(fd, func.fileName) )
        return 0;

    if( !writeNum(fd, func.lineNum) )
        return 0;

    if( !writeString(fd, func.params) )
        return 0;

    if( !writeString(fd, func.prompt) )
        return 0;

    if( !writeString(fd, func.parprompts) )
        return 0;

    return 1;
}

int ParserBase::readParserConfig(SFunc& func, int fd)
{
    if( !readNum(fd, func.bmTypeInfo) )
        return 0;

    if( !readString(fd, func.retval) )
        return 0;

    if( !readString(fd, func.name) )
        return 0;

    if( !readString(fd, func.helpLink) )
        return 0;

    if( !readString(fd, func.fileName) )
        return 0;

    if( !readNum(fd, func.lineNum) )
        return 0;

    if( !readString(fd, func.params) )
        return 0;

    if( !readString(fd, func.prompt) )
        return 0;

    if( !readString(fd, func.parprompts) )
        return 0;

    return 1;
}


int ParserBase::writeParserConfig(SVar& var, int fd)
{
    if( !writeNum(fd, var.bmTypeInfo) )
        return 0;

    if( !writeString(fd, var.name) )
        return 0;

    if( !writeString(fd, var.helpLink) )
        return 0;

    if( !writeString(fd, var.fileName) )
        return 0;

    if( !writeNum(fd, var.lineNum) )
        return 0;

    if( !writeString(fd, var.scope) )
        return 0;

    if( !writeString(fd, var.typeInfo) )
        return 0;

    return 1;
}

int ParserBase::readParserConfig(SVar& var, int fd)
{
    if( !readNum(fd, var.bmTypeInfo) )
        return 0;

    if( !readString(fd, var.name) )
        return 0;

    if( !readString(fd, var.helpLink) )
        return 0;

    if( !readString(fd, var.fileName) )
        return 0;

    if( !readNum(fd, var.lineNum) )
        return 0;

    if( !readString(fd, var.scope) )
        return 0;

    if( !readString(fd, var.typeInfo) )
        return 0;

    return 1;
}

void ParserBase::createDoxyfile()
{
	doxyStruct doxyS;

	doxyS.tag = "DOXYFILE_ENCODING";
	doxyS.value = "UTF-8";
	doxyS.comment = "# This tag specifies the encoding used for all characters in the config file\n"
		"# that follow. The default is UTF-8 which is also the encoding used for all\n"
		"# text before the first occurrence of this tag. Doxygen uses libiconv (or the\n"
		"# iconv built into libc) for the transcoding. See\n"
		"# http://www.gnu.org/software/libiconv for the list of possible encodings.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PROJECT_NAME";
	doxyS.value = "";
	doxyS.comment = "# The PROJECT_NAME tag is a single word (or sequence of words) that should\n"
		"# identify the project. Note that if you do not use Doxywizard you need\n"
		"# to put quotes around the project name if it contains spaces.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PROJECT_NUMBER";
	doxyS.value = "";
	doxyS.comment = "# The PROJECT_NUMBER tag can be used to enter a project or revision number.\n"
		"# This could be handy for archiving the generated documentation or\n"
		"# if some version control system is used.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PROJECT_BRIEF";
	doxyS.value = "";
	doxyS.comment = "# Using the PROJECT_BRIEF tag one can provide an optional one line description\n"
		"# for a project that appears at the top of each page and should give viewer\n"
		"# a quick idea about the purpose of the project. Keep the description short.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PROJECT_LOGO";
	doxyS.value = "";
	doxyS.comment = "# With the PROJECT_LOGO tag one can specify an logo or icon that is\n"
		"# included in the documentation. The maximum height of the logo should not\n"
		"# exceed 55 pixels and the maximum width should not exceed 200 pixels.\n"
		"# Doxygen will copy the logo to the output directory.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="OUTPUT_DIRECTORY";
	doxyS.value = "$(DOC_OUTDIR)";
	doxyS.comment = "# The OUTPUT_DIRECTORY tag is used to specify the (relative or absolute)\n"
		"# base path where the generated documentation will be put.\n"
		"# If a relative path is entered, it will be relative to the location\n"
		"# where doxygen was started. If left blank the current directory will be used.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="CREATE_SUBDIRS";
	doxyS.value = "NO";
	doxyS.comment = "# If the CREATE_SUBDIRS tag is set to YES, then doxygen will create\n"
		"# 4096 sub-directories (in 2 levels) under the output directory of each output\n"
		"# format and will distribute the generated files over these directories.\n"
		"# Enabling this option can be useful when feeding doxygen a huge amount of\n"
		"# source files, where putting all generated files in the same directory would\n"
		"# otherwise cause performance problems for the file system.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="OUTPUT_LANGUAGE";
	doxyS.value = "English";
	doxyS.comment = "# The OUTPUT_LANGUAGE tag is used to specify the language in which all\n"
		"# documentation generated by doxygen is written. Doxygen will use this\n"
		"# information to generate all constant output in the proper language.\n"
		"# The default language is English, other supported languages are:\n"
		"# Afrikaans, Arabic, Brazilian, Catalan, Chinese, Chinese-Traditional,\n"
		"# Croatian, Czech, Danish, Dutch, Esperanto, Farsi, Finnish, French, German,\n"
		"# Greek, Hungarian, Italian, Japanese, Japanese-en (Japanese with English\n"
		"# messages), Korean, Korean-en, Lithuanian, Norwegian, Macedonian, Persian,\n"
		"# Polish, Portuguese, Romanian, Russian, Serbian, Serbian-Cyrillic, Slovak,\n"
		"# Slovene, Spanish, Swedish, Ukrainian, and Vietnamese.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="BRIEF_MEMBER_DESC";
	doxyS.value = "YES";
	doxyS.comment = "# If the BRIEF_MEMBER_DESC tag is set to YES (the default) Doxygen will\n"
		"# include brief member descriptions after the members that are listed in\n"
		"# the file and class documentation (similar to JavaDoc).\n"
		"# Set to NO to disable this.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="REPEAT_BRIEF";
	doxyS.value = "YES";
	doxyS.comment = "# If the REPEAT_BRIEF tag is set to YES (the default) Doxygen will prepend\n"
		"# the brief description of a member or function before the detailed description.\n"
		"# Note: if both HIDE_UNDOC_MEMBERS and BRIEF_MEMBER_DESC are set to NO, the\n"
		"# brief descriptions will be completely suppressed.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="ABBREVIATE_BRIEF";
	doxyS.value = "";
	doxyS.comment = "# This tag implements a quasi-intelligent brief description abbreviator\n"
		"# that is used to form the text in various listings. Each string\n"
		"# in this list, if found as the leading text of the brief description, will be\n"
		"# stripped from the text and the result after processing the whole list, is\n"
		"# used as the annotated text. Otherwise, the brief description is used as-is.\n"
		"# If left blank, the following values are used (\"$name\" is automatically\n"
		"# replaced with the name of the entity): \"The $name class\" \"The $name widget\"\n"
		"# \"The $name file\" \"is\" \"provides\" \"specifies\" \"contains\"\n"
		"# \"represents\" \"a\" \"an\" \"the\"\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="ALWAYS_DETAILED_SEC";
	doxyS.value = "NO";
	doxyS.comment = "# If the ALWAYS_DETAILED_SEC and REPEAT_BRIEF tags are both set to YES then\n"
		"# Doxygen will generate a detailed section even if there is only a brief\n"
		"# description.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INLINE_INHERITED_MEMB";
	doxyS.value = "NO";
	doxyS.comment = "# If the INLINE_INHERITED_MEMB tag is set to YES, doxygen will show all\n"
		"# inherited members of a class in the documentation of that class as if those\n"
		"# members were ordinary class members. Constructors, destructors and assignment\n"
		"# operators of the base classes will not be shown.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="FULL_PATH_NAMES";
	doxyS.value = "YES";
	doxyS.comment = "# If the FULL_PATH_NAMES tag is set to YES then Doxygen will prepend the full\n"
		"# path before files name in the file list and in the header files. If set\n"
		"# to NO the shortest path that makes the file name unique will be used.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="STRIP_FROM_PATH";
	doxyS.value = "";
	doxyS.comment = "# If the FULL_PATH_NAMES tag is set to YES then the STRIP_FROM_PATH tag\n"
		"# can be used to strip a user-defined part of the path. Stripping is\n"
		"# only done if one of the specified strings matches the left-hand part of\n"
		"# the path. The tag can be used to show relative paths in the file list.\n"
		"# If left blank the directory from which doxygen is run is used as the\n"
		"# path to strip.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="STRIP_FROM_INC_PATH";
	doxyS.value = "";
	doxyS.comment = "# The STRIP_FROM_INC_PATH tag can be used to strip a user-defined part of\n"
		"# the path mentioned in the documentation of a class, which tells\n"
		"# the reader which header file to include in order to use a class.\n"
		"# If left blank only the name of the header file containing the class\n"
		"# definition is used. Otherwise one should specify the include paths that\n"
		"# are normally passed to the compiler using the -I flag.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SHORT_NAMES";
	doxyS.value = "NO";
	doxyS.comment = "# If the SHORT_NAMES tag is set to YES, doxygen will generate much shorter\n"
		"# (but less readable) file names. This can be useful if your file system\n"
		"# doesn't support long names like on DOS, Mac, or CD-ROM.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="JAVADOC_AUTOBRIEF";
	doxyS.value = "NO";
	doxyS.comment = "# If the JAVADOC_AUTOBRIEF tag is set to YES then Doxygen\n"
		"# will interpret the first line (until the first dot) of a JavaDoc-style\n"
		"# comment as the brief description. If set to NO, the JavaDoc\n"
		"# comments will behave just like regular Qt-style comments\n"
		"# (thus requiring an explicit @brief command for a brief description.)\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="QT_AUTOBRIEF";
	doxyS.value = "NO";
	doxyS.comment = "# If the QT_AUTOBRIEF tag is set to YES then Doxygen will\n"
		"# interpret the first line (until the first dot) of a Qt-style\n"
		"# comment as the brief description. If set to NO, the comments\n"
		"# will behave just like regular Qt-style comments (thus requiring\n"
		"# an explicit \\brief command for a brief description.)\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MULTILINE_CPP_IS_BRIEF";
	doxyS.value = "NO";
	doxyS.comment = "# The MULTILINE_CPP_IS_BRIEF tag can be set to YES to make Doxygen\n"
		"# treat a multi-line C++ special comment block (i.e. a block of //! or ///\n"
		"# comments) as a brief description. This used to be the default behaviour.\n"
		"# The new default is to treat a multi-line C++ comment block as a detailed\n"
		"# description. Set this tag to YES if you prefer the old behaviour instead.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INHERIT_DOCS";
	doxyS.value = "YES";
	doxyS.comment = "# If the INHERIT_DOCS tag is set to YES (the default) then an undocumented\n"
		"# member inherits the documentation from any documented member that it\n"
		"# re-implements.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SEPARATE_MEMBER_PAGES";
	doxyS.value = "NO";
	doxyS.comment = "# If the SEPARATE_MEMBER_PAGES tag is set to YES, then doxygen will produce\n"
		"# a new page for each member. If set to NO, the documentation of a member will\n"
		"# be part of the file/class/namespace that contains it.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="TAB_SIZE";
	doxyS.value = "8";
	doxyS.comment = "# The TAB_SIZE tag can be used to set the number of spaces in a tab.\n"
		"# Doxygen uses this value to replace tabs by spaces in code fragments.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="ALIASES";
	doxyS.value = "";
	doxyS.comment = "# This tag can be used to specify a number of aliases that acts\n"
		"# as commands in the documentation. An alias has the form \"name=value\".\n"
		"# For example adding \"sideeffect=\\par Side Effects:\\n\" will allow you to\n"
		"# put the command \\sideeffect (or @sideeffect) in the documentation, which\n"
		"# will result in a user-defined paragraph with heading \"Side Effects:\".\n"
		"# You can put \\n's in the value part of an alias to insert newlines.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="OPTIMIZE_OUTPUT_FOR_C";
	doxyS.value = "NO";
	doxyS.comment = "# Set the OPTIMIZE_OUTPUT_FOR_C tag to YES if your project consists of C\n"
		"# sources only. Doxygen will then generate output that is more tailored for C.\n"
		"# For instance, some of the names that are used will be different. The list\n"
		"# of all members will be omitted, etc.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="OPTIMIZE_OUTPUT_JAVA";
	doxyS.value = "NO";
	doxyS.comment = "# Set the OPTIMIZE_OUTPUT_JAVA tag to YES if your project consists of Java\n"
		"# sources only. Doxygen will then generate output that is more tailored for\n"
		"# Java. For instance, namespaces will be presented as packages, qualified\n"
		"# scopes will look different, etc.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="OPTIMIZE_FOR_FORTRAN";
	doxyS.value = "NO";
	doxyS.comment = "# Set the OPTIMIZE_FOR_FORTRAN tag to YES if your project consists of Fortran\n"
		"# sources only. Doxygen will then generate output that is more tailored for\n"
		"# Fortran.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="OPTIMIZE_OUTPUT_VHDL";
	doxyS.value = "NO";
	doxyS.comment = "# Set the OPTIMIZE_OUTPUT_VHDL tag to YES if your project consists of VHDL\n"
		"# sources. Doxygen will then generate output that is tailored for\n"
		"# VHDL.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXTENSION_MAPPING";
	doxyS.value = "";
	doxyS.comment = "# Doxygen selects the parser to use depending on the extension of the files it\n"
		"# parses. With this tag you can assign which parser to use for a given extension.\n"
		"# Doxygen has a built-in mapping, but you can override or extend it using this\n"
		"# tag. The format is ext=language, where ext is a file extension, and language\n"
		"# is one of the parsers supported by doxygen: IDL, Java, Javascript, CSharp, C,\n"
		"# C++, D, PHP, Objective-C, Python, Fortran, VHDL, C, C++. For instance to make\n"
		"# doxygen treat .inc files as Fortran files (default is PHP), and .f files as C\n"
		"# (default is Fortran), use: inc=Fortran f=C. Note that for custom extensions\n"
		"# you also need to set FILE_PATTERNS otherwise the files are not read by doxygen.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="BUILTIN_STL_SUPPORT";
	doxyS.value = "NO";
	doxyS.comment = "# If you use STL classes (i.e. std::string, std::vector, etc.) but do not want\n"
		"# to include (a tag file for) the STL sources as input, then you should\n"
		"# set this tag to YES in order to let doxygen match functions declarations and\n"
		"# definitions whose arguments contain STL classes (e.g. func(std::string); v.s.\n"
		"# func(std::string) {}). This also makes the inheritance and collaboration\n"
		"# diagrams that involve STL classes more complete and accurate.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="CPP_CLI_SUPPORT";
	doxyS.value = "NO";
	doxyS.comment ="# If you use Microsoft's C++/CLI language, you should set this option to YES to\n"
		"# enable parsing support.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SIP_SUPPORT";
	doxyS.value = "NO";
	doxyS.comment = "# Set the SIP_SUPPORT tag to YES if your project consists of sip sources only.\n"
		"# Doxygen will parse them like normal C++ but will assume all classes use public\n"
		"# instead of private inheritance when no explicit protection keyword is present.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="IDL_PROPERTY_SUPPORT";
	doxyS.value = "YES";
	doxyS.comment = "# For Microsoft's IDL there are propget and propput attributes to indicate getter\n"
		"# and setter methods for a property. Setting this option to YES (the default)\n"
		"# will make doxygen replace the get and set methods by a property in the\n"
		"# documentation. This will only work if the methods are indeed getting or\n"
		"# setting a simple type. If this is not the case, or you want to show the\n"
		"# methods anyway, you should set this option to NO.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DISTRIBUTE_GROUP_DOC";
	doxyS.value = "NO";
	doxyS.comment = "# If member grouping is used in the documentation and the DISTRIBUTE_GROUP_DOC\n"
		"# tag is set to YES, then doxygen will reuse the documentation of the first\n"
		"# member in the group (if any) for the other members of the group. By default\n"
		"# all members of a group must be documented explicitly.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SUBGROUPING";
	doxyS.value = "YES";
	doxyS.comment = "# Set the SUBGROUPING tag to YES (the default) to allow class member groups of\n"
		"# the same type (for instance a group of public functions) to be put as a\n"
		"# subgroup of that type (e.g. under the Public Functions section). Set it to\n"
		"# NO to prevent subgrouping. Alternatively, this can be done per class using\n"
		"# the \\nosubgrouping command.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INLINE_GROUPED_CLASSES";
	doxyS.value = "NO";
	doxyS.comment = "# When the INLINE_GROUPED_CLASSES tag is set to YES, classes, structs and\n"
		"# unions are shown inside the group in which they are included (e.g. using\n"
		"# @ingroup) instead of on a separate page (for HTML and Man pages) or\n"
		"# section (for LaTeX and RTF).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INLINE_SIMPLE_STRUCTS";
	doxyS.value = "NO";
	doxyS.comment = "# When the INLINE_SIMPLE_STRUCTS tag is set to YES, structs, classes, and\n"
		"# unions with only public data fields will be shown inline in the documentation\n"
		"# of the scope in which they are defined (i.e. file, namespace, or group\n"
		"# documentation), provided this scope is documented. If set to NO (the default),\n"
		"# structs, classes, and unions are shown on a separate page (for HTML and Man\n"
		"# pages) or section (for LaTeX and RTF).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="TYPEDEF_HIDES_STRUCT";
	doxyS.value = "NO";
	doxyS.comment = "# When TYPEDEF_HIDES_STRUCT is enabled, a typedef of a struct, union, or enum\n"
		"# is documented as struct, union, or enum with the name of the typedef. So\n"
		"# typedef struct TypeS {} TypeT, will appear in the documentation as a struct\n"
		"# with name TypeT. When disabled the typedef will appear as a member of a file,\n"
		"# namespace, or class. And the struct will be named TypeS. This can typically\n"
		"# be useful for C code in case the coding convention dictates that all compound\n"
		"# types are typedef'ed and only the typedef is referenced, never the tag name.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag = "EXTRACT_ALL";
	doxyS.value = "YES";
	doxyS.comment = "# If the EXTRACT_ALL tag is set to YES doxygen will assume all entities in\n"
		"# documentation are documented, even if no documentation was available.\n"
		"# Private class members and static file members will be hidden unless\n"
		"# the EXTRACT_PRIVATE and EXTRACT_STATIC tags are set to YES\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXTRACT_PRIVATE";
	doxyS.value = "YES";
	doxyS.comment = "# If the EXTRACT_PRIVATE tag is set to YES all private members of a class\n"
		"# will be included in the documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXTRACT_STATIC";
	doxyS.value = "NO";
	doxyS.comment = "# If the EXTRACT_STATIC tag is set to YES all static members of a file\n"
		"# will be included in the documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXTRACT_LOCAL_CLASSES";
	doxyS.value = "NO";
	doxyS.comment = "# If the EXTRACT_LOCAL_CLASSES tag is set to YES classes (and structs)\n"
		"# defined locally in source files will be included in the documentation.\n"
		"# If set to NO only classes defined in header files are included.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXTRACT_LOCAL_METHODS";
	doxyS.value = "NO";
	doxyS.comment = "# This flag is only useful for Objective-C code. When set to YES local\n"
		"# methods, which are defined in the implementation section but not in\n"
		"# the interface are included in the documentation.\n"
		"# If set to NO (the default) only methods in the interface are included.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXTRACT_ANON_NSPACES";
	doxyS.value = "NO";
	doxyS.comment = "# If this flag is set to YES, the members of anonymous namespaces will be\n"
		"# extracted and appear in the documentation as a namespace called\n"
		"# 'anonymous_namespace{file}', where file will be replaced with the base\n"
		"# name of the file that contains the anonymous namespace. By default\n"
		"# anonymous namespaces are hidden.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HIDE_UNDOC_MEMBERS";
	doxyS.value = "YES";
	doxyS.comment = "# If the HIDE_UNDOC_MEMBERS tag is set to YES, Doxygen will hide all\n"
		"# undocumented members of documented classes, files or namespaces.\n"
		"# If set to NO (the default) these members will be included in the\n"
		"# various overviews, but no documentation section is generated.\n"
		"# This option has no effect if EXTRACT_ALL is enabled.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HIDE_UNDOC_CLASSES";
	doxyS.value = "YES";
	doxyS.comment = "# If the HIDE_UNDOC_CLASSES tag is set to YES, Doxygen will hide all\n"
		"# undocumented classes that are normally visible in the class hierarchy.\n"
		"# If set to NO (the default) these classes will be included in the various\n"
		"# overviews. This option has no effect if EXTRACT_ALL is enabled.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HIDE_FRIEND_COMPOUNDS";
	doxyS.value = "NO";
	doxyS.comment = "# If the HIDE_FRIEND_COMPOUNDS tag is set to YES, Doxygen will hide all\n"
		"# friend (class|struct|union) declarations.\n"
		"# If set to NO (the default) these declarations will be included in the\n"
		"# documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HIDE_IN_BODY_DOCS";
	doxyS.value = "NO";
	doxyS.comment = "# If the HIDE_IN_BODY_DOCS tag is set to YES, Doxygen will hide any\n"
		"# documentation blocks found inside the body of a function.\n"
		"# If set to NO (the default) these blocks will be appended to the\n"
		"# function's detailed documentation block.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INTERNAL_DOCS";
	doxyS.value = "NO";
	doxyS.comment = "# The INTERNAL_DOCS tag determines if documentation\n"
		"# that is typed after a \\internal command is included. If the tag is set\n"
		"# to NO (the default) then the documentation will be excluded.\n"
		"# Set it to YES to include the internal documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="CASE_SENSE_NAMES";
	doxyS.value = "YES";
	doxyS.comment = "# If the CASE_SENSE_NAMES tag is set to NO then Doxygen will only generate\n"
		"# file names in lower-case letters. If set to YES upper-case letters are also\n"
		"# allowed. This is useful if you have classes or files whose names only differ\n"
		"# in case and if your file system supports case sensitive file names. Windows\n"
		"# and Mac users are advised to set this option to NO.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HIDE_SCOPE_NAMES";
	doxyS.value = "NO";
	doxyS.comment = "# If the HIDE_SCOPE_NAMES tag is set to NO (the default) then Doxygen\n"
		"# will show members with their full class and namespace scopes in the\n"
		"# documentation. If set to YES the scope will be hidden.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SHOW_INCLUDE_FILES";
	doxyS.value = "YES";
	doxyS.comment = "# If the SHOW_INCLUDE_FILES tag is set to YES (the default) then Doxygen\n"
		"# will put a list of the files that are included by a file in the documentation\n"
		"# of that file.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="FORCE_LOCAL_INCLUDES";
	doxyS.value = "NO";
	doxyS.comment = "# If the FORCE_LOCAL_INCLUDES tag is set to YES then Doxygen\n"
		"# will list include files with double quotes in the documentation\n"
		"# rather than with sharp brackets.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INLINE_INFO";
	doxyS.value = "YES";
	doxyS.comment = "# If the INLINE_INFO tag is set to YES (the default) then a tag [inline]\n"
		"# is inserted in the documentation for inline members.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SORT_MEMBER_DOCS";
	doxyS.value = "YES";
	doxyS.comment = "# If the SORT_MEMBER_DOCS tag is set to YES (the default) then doxygen\n"
		"# will sort the (detailed) documentation of file and class members\n"
		"# alphabetically by member name. If set to NO the members will appear in\n"
		"# declaration order.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SORT_BRIEF_DOCS";
	doxyS.value = "NO";
	doxyS.comment = "# If the SORT_BRIEF_DOCS tag is set to YES then doxygen will sort the\n"
		"# brief documentation of file, namespace and class members alphabetically\n"
		"# by member name. If set to NO (the default) the members will appear in\n"
		"# declaration order.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SORT_MEMBERS_CTORS_1ST";
	doxyS.value = "NO";
	doxyS.comment = "# If the SORT_MEMBERS_CTORS_1ST tag is set to YES then doxygen\n"
		"# will sort the (brief and detailed) documentation of class members so that\n"
		"# constructors and destructors are listed first. If set to NO (the default)\n"
		"# the constructors will appear in the respective orders defined by\n"
		"# SORT_MEMBER_DOCS and SORT_BRIEF_DOCS.\n"
		"# This tag will be ignored for brief docs if SORT_BRIEF_DOCS is set to NO\n"
		"# and ignored for detailed docs if SORT_MEMBER_DOCS is set to NO.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SORT_GROUP_NAMES";
	doxyS.value = "NO";
	doxyS.comment = "# If the SORT_GROUP_NAMES tag is set to YES then doxygen will sort the\n"
		"# hierarchy of group names into alphabetical order. If set to NO (the default)\n"
		"# the group names will appear in their defined order.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SORT_BY_SCOPE_NAME";
	doxyS.value = "YES";
	doxyS.comment = "# If the SORT_BY_SCOPE_NAME tag is set to YES, the class list will be\n"
		"# sorted by fully-qualified names, including namespaces. If set to\n"
		"# NO (the default), the class list will be sorted only by class name,\n"
		"# not including the namespace part.\n"
		"# Note: This option is not very useful if HIDE_SCOPE_NAMES is set to YES.\n"
		"# Note: This option applies only to the class list, not to the\n"
		"# alphabetical list.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="STRICT_PROTO_MATCHING";
	doxyS.value = "NO";
	doxyS.comment = "# If the STRICT_PROTO_MATCHING option is enabled and doxygen fails to\n"
		"# do proper type resolution of all parameters of a function it will reject a\n"
		"# match between the prototype and the implementation of a member function even\n"
		"# if there is only one candidate or it is obvious which candidate to choose\n"
		"# by doing a simple string match. By disabling STRICT_PROTO_MATCHING doxygen\n"
		"# will still accept a match between prototype and implementation in such cases.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_TODOLIST";
	doxyS.value = "YES";
	doxyS.comment = "# The GENERATE_TODOLIST tag can be used to enable (YES) or\n"
		"# disable (NO) the todo list. This list is created by putting \\todo\n"
		"# commands in the documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_TESTLIST";
	doxyS.value = "YES";
	doxyS.comment = "# The GENERATE_TESTLIST tag can be used to enable (YES) or\n"
		"# disable (NO) the test list. This list is created by putting \\test\n"
		"# commands in the documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_BUGLIST";
	doxyS.value = "YES";
	doxyS.comment = "# The GENERATE_BUGLIST tag can be used to enable (YES) or\n"
		"# disable (NO) the bug list. This list is created by putting \\bug\n"
		"# commands in the documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_DEPRECATEDLIST";
	doxyS.value = "YES";
	doxyS.comment = "# The GENERATE_DEPRECATEDLIST tag can be used to enable (YES) or\n"
		"# disable (NO) the deprecated list. This list is created by putting\n"
		"# \\deprecated commands in the documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="ENABLED_SECTIONS";
	doxyS.value = "";
	doxyS.comment = "# The ENABLED_SECTIONS tag can be used to enable conditional\n"
		"# documentation sections, marked by \\if sectionname ... \\endif.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MAX_INITIALIZER_LINES";
	doxyS.value = "30";
	doxyS.comment = "# The MAX_INITIALIZER_LINES tag determines the maximum number of lines\n"
		"# the initial value of a variable or macro consists of for it to appear in\n"
		"# the documentation. If the initializer consists of more lines than specified\n"
		"# here it will be hidden. Use a value of 0 to hide initializers completely.\n"
		"# The appearance of the initializer of individual variables and macros in the\n"
		"# documentation can be controlled using \\showinitializer or \\hideinitializer\n"
		"# command in the documentation regardless of this setting.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SHOW_USED_FILES";
	doxyS.value = "YES";
	doxyS.comment = "# Set the SHOW_USED_FILES tag to NO to disable the list of files generated\n"
		"# at the bottom of the documentation of classes and structs. If set to YES the\n"
		"# list will mention the files that were used to generate the documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SHOW_FILES";
	doxyS.value = "YES";
	doxyS.comment = "# Set the SHOW_FILES tag to NO to disable the generation of the Files page.\n"
		"# This will remove the Files entry from the Quick Index and from the\n"
		"# Folder Tree View (if specified). The default is YES.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SHOW_NAMESPACES";
	doxyS.value = "YES";
	doxyS.comment = "# Set the SHOW_NAMESPACES tag to NO to disable the generation of the\n"
		"# Namespaces page.\n"
		"# This will remove the Namespaces entry from the Quick Index\n"
		"# and from the Folder Tree View (if specified). The default is YES.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="FILE_VERSION_FILTER";
	doxyS.value = "";
	doxyS.comment = "# The FILE_VERSION_FILTER tag can be used to specify a program or script that\n"
		"# doxygen should invoke to get the current version for each file (typically from\n"
		"# the version control system). Doxygen will invoke the program by executing (via\n"
		"# popen()) the command <command> <input-file>, where <command> is the value of\n"
		"# the FILE_VERSION_FILTER tag, and <input-file> is the name of an input file\n"
		"# provided by doxygen. Whatever the program writes to standard output\n"
		"# is used as the file version. See the manual for examples.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="LAYOUT_FILE";
	doxyS.value = "";
	doxyS.comment = "# The LAYOUT_FILE tag can be used to specify a layout file which will be parsed\n"
		"# by doxygen. The layout file controls the global structure of the generated\n"
		"# output files in an output format independent way. The create the layout file\n"
		"# that represents doxygen's defaults, run doxygen with the -l option.\n"
		"# You can optionally specify a file name after the option, if omitted\n"
		"# DoxygenLayout.xml will be used as the name of the layout file.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="CITE_BIB_FILES";
	doxyS.value = "";
	doxyS.comment = "# The CITE_BIB_FILES tag can be used to specify one or more bib files\n"
		"# containing the references data. This must be a list of .bib files. The\n"
		"# .bib extension is automatically appended if omitted. Using this command\n"
		"# requires the bibtex tool to be installed. See also\n"
		"# http://en.wikipedia.org/wiki/BibTeX for more info. For LaTeX the style\n"
		"# of the bibliography can be controlled using LATEX_BIB_STYLE.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="QUIET";
	doxyS.value = "NO";
	doxyS.comment = "# The QUIET tag can be used to turn on/off the messages that are generated\n"
		"# by doxygen. Possible values are YES and NO. If left blank NO is used.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="WARNINGS";
	doxyS.value = "YES";
	doxyS.comment = "# The WARNINGS tag can be used to turn on/off the warning messages that are\n"
		"# generated by doxygen. Possible values are YES and NO. If left blank\n"
		"# NO is used.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="WARN_IF_UNDOCUMENTED";
	doxyS.value = "YES";
	doxyS.comment = "# If WARN_IF_UNDOCUMENTED is set to YES, then doxygen will generate warnings\n"
		"# for undocumented members. If EXTRACT_ALL is set to YES then this flag will\n"
		"# automatically be disabled.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="WARN_IF_DOC_ERROR";
	doxyS.value = "YES";
	doxyS.comment = "# If WARN_IF_DOC_ERROR is set to YES, doxygen will generate warnings for\n"
		"# potential errors in the documentation, such as not documenting some\n"
		"# parameters in a documented function, or documenting parameters that\n"
		"# don't exist or using markup commands wrongly.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="WARN_NO_PARAMDOC";
	doxyS.value = "NO";
	doxyS.comment = "# The WARN_NO_PARAMDOC option can be enabled to get warnings for\n"
		"# functions that are documented, but have no documentation for their parameters\n"
		"# or return value. If set to NO (the default) doxygen will only warn about\n"
		"# wrong or incomplete parameter documentation, but not about the absence of\n"
		"# documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="WARN_FORMAT";
	doxyS.value = "\"$file:$line: $text\"";
	doxyS.comment = "# The WARN_FORMAT tag determines the format of the warning messages that\n"
		"# doxygen can produce. The string should contain the $file, $line, and $text\n"
		"# tags, which will be replaced by the file and line number from which the\n"
		"# warning originated and the warning text. Optionally the format may contain\n"
		"# $version, which will be replaced by the version of the file (if it could\n"
		"# be obtained via FILE_VERSION_FILTER)\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="WARN_LOGFILE";
	doxyS.value = "";
	doxyS.comment = "# The WARN_LOGFILE tag can be used to specify a file to which warning\n"
		"# and error messages should be written. If left blank the output is written\n"
		"# to stderr.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INPUT";
	doxyS.value = "$(INCLUDE_DIR)";
	doxyS.comment = "# The INPUT tag can be used to specify the files and/or directories that contain\n"
		"# documented source files. You may enter file names like \"myfile.cpp\" or\n"
		"# directories like \"/usr/src/myproject.\" Separate the files or directories\n"
		"# with spaces\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INPUT_ENCODING";
	doxyS.value = "UTF-8";
	doxyS.comment = "# This tag can be used to specify the character encoding of the source files\n"
		"# that doxygen parses. Internally doxygen uses the UTF-8 encoding, which is\n"
		"# also the default input encoding. Doxygen uses libiconv (or the iconv built\n"
		"# into libc) for the transcoding. See http://www.gnu.org/software/libiconv for\n"
		"# the list of possible encodings.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="FILE_PATTERNS";
	doxyS.value = "";
	doxyS.comment = "# If the value of the INPUT tag contains directories, you can use the\n"
		"# FILE_PATTERNS tag to specify one or more wildcard pattern (like *.cpp\n"
		"# and *.h) to filter out the source-files in the directories. If left\n"
		"# blank the following patterns are tested:\n"
		"# *.c *.cc *.cxx *.cpp *.c++ *.d *.java *.ii *.ixx *.ipp *.i++ *.inl *.h *.hh\n"
		"# *.hxx *.hpp *.h++ *.idl *.odl *.cs *.php *.php3 *.inc *.m *.mm *.dox *.py\n"
		"# *.f90 *.f *.for *.vhd *.vhdl\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="RECURSIVE";
	doxyS.value = "NO";
	doxyS.comment = "# The RECURSIVE tag can be used to turn specify whether or not subdirectories\n"
		"# should be searched for input files as well. Possible values are YES and NO.\n"
		"# If left blank NO is used.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXCLUDE";
	doxyS.value = "";
	doxyS.comment = "# The EXCLUDE tag can be used to specify files and/or directories that should\n"
		"# excluded from the INPUT source files. This way you can easily exclude a\n"
		"# subdirectory from a directory tree whose root is specified with the INPUT tag.\n"
		"# Note that relative paths are relative to directory from which doxygen is run.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXCLUDE_SYMLINKS";
	doxyS.value = "NO";
	doxyS.comment = "# The EXCLUDE_SYMLINKS tag can be used select whether or not files or\n"
		"# directories that are symbolic links (a Unix file system feature) are excluded\n"
		"# from the input.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXCLUDE_PATTERNS";
	doxyS.value = "";
	doxyS.comment = "# If the value of the INPUT tag contains directories, you can use the\n"
		"# EXCLUDE_PATTERNS tag to specify one or more wildcard patterns to exclude\n"
		"# certain files from those directories. Note that the wildcards are matched\n"
		"# against the file with absolute path, so to exclude all test directories\n"
		"# for example use the pattern */test/*\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXCLUDE_SYMBOLS";
	doxyS.value = "";
	doxyS.comment = "# The EXCLUDE_SYMBOLS tag can be used to specify one or more symbol names\n"
		"# (namespaces, classes, functions, etc.) that should be excluded from the\n"
		"# output. The symbol name can be a fully qualified name, a word, or if the\n"
		"# wildcard * is used, a substring. Examples: ANamespace, AClass,\n"
		"# AClass::ANamespace, ANamespace::*Test\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXAMPLE_PATH";
	doxyS.value = "";
	doxyS.comment = "# The EXAMPLE_PATH tag can be used to specify one or more files or\n"
		"# directories that contain example code fragments that are included (see\n"
		"# the \\include command).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXAMPLE_PATTERNS";
	doxyS.value = "";
	doxyS.comment = "# If the value of the EXAMPLE_PATH tag contains directories, you can use the\n"
		"# EXAMPLE_PATTERNS tag to specify one or more wildcard pattern (like *.cpp\n"
		"# and *.h) to filter out the source-files in the directories. If left\n"
		"# blank all files are included.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXAMPLE_RECURSIVE";
	doxyS.value = "NO";
	doxyS.comment = "# If the EXAMPLE_RECURSIVE tag is set to YES then subdirectories will be\n"
		"# searched for input files to be used with the \\include or \\dontinclude\n"
		"# commands irrespective of the value of the RECURSIVE tag.\n"
		"# Possible values are YES and NO. If left blank NO is used.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="IMAGE_PATH";
	doxyS.value = "";
	doxyS.comment = "# The IMAGE_PATH tag can be used to specify one or more files or\n"
		"# directories that contain image that are included in the documentation (see\n"
		"# the \\image command).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INPUT_FILTER";
	doxyS.value = "";
	doxyS.comment = "# The INPUT_FILTER tag can be used to specify a program that doxygen should\n"
		"# invoke to filter for each input file. Doxygen will invoke the filter program\n"
		"# by executing (via popen()) the command <filter> <input-file>, where <filter>\n"
		"# is the value of the INPUT_FILTER tag, and <input-file> is the name of an\n"
		"# input file. Doxygen will then use the output that the filter program writes\n"
		"# to standard output.\n"
		"# If FILTER_PATTERNS is specified, this tag will be\n"
		"# ignored.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="FILTER_PATTERNS";
	doxyS.value = "";
	doxyS.comment = "# The FILTER_PATTERNS tag can be used to specify filters on a per file pattern\n"
		"# basis.\n"
		"# Doxygen will compare the file name with each pattern and apply the\n"
		"# filter if there is a match.\n"
		"# The filters are a list of the form:\n"
		"# pattern=filter (like *.cpp=my_cpp_filter). See INPUT_FILTER for further\n"
		"# info on how filters are used. If FILTER_PATTERNS is empty or if\n"
		"# non of the patterns match the file name, INPUT_FILTER is applied.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="FILTER_SOURCE_FILES";
	doxyS.value = "NO";
	doxyS.comment = "# If the FILTER_SOURCE_FILES tag is set to YES, the input filter (if set using\n"
		"# INPUT_FILTER) will be used to filter the input files when producing source\n"
		"# files to browse (i.e. when SOURCE_BROWSER is set to YES).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="FILTER_SOURCE_PATTERNS";
	doxyS.value = "";
	doxyS.comment = "# The FILTER_SOURCE_PATTERNS tag can be used to specify source filters per file\n"
		"# pattern. A pattern will override the setting for FILTER_PATTERN (if any)\n"
		"# and it is also possible to disable source filtering for a specific pattern\n"
		"# using *.ext= (so without naming a filter). This option only has effect when\n"
		"# FILTER_SOURCE_FILES is enabled.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SOURCE_BROWSER";
	doxyS.value = "NO";
	doxyS.comment = "# If the SOURCE_BROWSER tag is set to YES then a list of source files will\n"
		"# be generated. Documented entities will be cross-referenced with these sources.\n"
		"# Note: To get rid of all source code in the generated output, make sure also\n"
		"# VERBATIM_HEADERS is set to NO.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INLINE_SOURCES";
	doxyS.value = "NO";
	doxyS.comment = "# Setting the INLINE_SOURCES tag to YES will include the body\n"
		"# of functions and classes directly in the documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="STRIP_CODE_COMMENTS";
	doxyS.value = "NO";
	doxyS.comment = "# Setting the STRIP_CODE_COMMENTS tag to YES (the default) will instruct\n"
		"# doxygen to hide any special comment blocks from generated source code\n"
		"# fragments. Normal C and C++ comments will always remain visible.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="REFERENCED_BY_RELATION";
	doxyS.value = "YES";
	doxyS.comment = "# If the REFERENCED_BY_RELATION tag is set to YES\n"
		"# then for each documented function all documented\n"
		"# functions referencing it will be listed.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="REFERENCES_RELATION";
	doxyS.value = "YES";
	doxyS.comment = "# If the REFERENCES_RELATION tag is set to YES\n"
		"# then for each documented function all documented entities\n"
		"# called/used by that function will be listed.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="REFERENCES_LINK_SOURCE";
	doxyS.value = "YES";
	doxyS.comment = "# If the REFERENCES_LINK_SOURCE tag is set to YES (the default)\n"
		"# and SOURCE_BROWSER tag is set to YES, then the hyperlinks from\n"
		"# functions in REFERENCES_RELATION and REFERENCED_BY_RELATION lists will\n"
		"# link to the source code.\n"
		"# Otherwise they will link to the documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="USE_HTAGS";
	doxyS.value = "NO";
	doxyS.comment = "# If the USE_HTAGS tag is set to YES then the references to source code\n"
		"# will point to the HTML generated by the htags(1) tool instead of doxygen\n"
		"# built-in source browser. The htags tool is part of GNU's global source\n"
		"# tagging system (see http://www.gnu.org/software/global/global.html). You\n"
		"# will need version 4.8.6 or higher.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="VERBATIM_HEADERS";
	doxyS.value = "NO";
	doxyS.comment = "# If the VERBATIM_HEADERS tag is set to YES (the default) then Doxygen\n"
		"# will generate a verbatim copy of the header file for each class for\n"
		"# which an include is specified. Set to NO to disable this.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="ALPHABETICAL_INDEX";
	doxyS.value = "NO";
	doxyS.comment = "# If the ALPHABETICAL_INDEX tag is set to YES, an alphabetical index\n"
		"# of all compounds will be generated. Enable this if the project\n"
		"# contains a lot of classes, structs, unions or interfaces.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="COLS_IN_ALPHA_INDEX";
	doxyS.value = "5";
	doxyS.comment = "# If the alphabetical index is enabled (see ALPHABETICAL_INDEX) then\n"
		"# the COLS_IN_ALPHA_INDEX tag can be used to specify the number of columns\n"
		"# in which this list will be split (can be a number in the range [1..20])\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="IGNORE_PREFIX";
	doxyS.value = "";
	doxyS.comment = "# In case all classes in a project start with a common prefix, all\n"
		"# classes will be put under the same header in the alphabetical index.\n"
		"# The IGNORE_PREFIX tag can be used to specify one or more prefixes that\n"
		"# should be ignored while generating the index headers.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_HTML";
	doxyS.value = "YES";
	doxyS.comment = "# If the GENERATE_HTML tag is set to YES (the default) Doxygen will\n"
		"# generate HTML output.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_OUTPUT";
	doxyS.value = "html";
	doxyS.comment = "# The HTML_OUTPUT tag is used to specify where the HTML docs will be put.\n"
		"# If a relative path is entered the value of OUTPUT_DIRECTORY will be\n"
		"# put in front of it. If left blank `html' will be used as the default path.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_FILE_EXTENSION";
	doxyS.value = ".html";
	doxyS.comment = "# The HTML_FILE_EXTENSION tag can be used to specify the file extension for\n"
		"# each generated HTML page (for example: .htm,.php,.asp). If it is left blank\n"
		"# doxygen will generate files with .html extension.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_HEADER";
	doxyS.value = "";
	doxyS.comment = "# The HTML_HEADER tag can be used to specify a personal HTML header for\n"
		"# each generated HTML page. If it is left blank doxygen will generate a\n"
		"# standard header. Note that when using a custom header you are responsible\n"
		"#  for the proper inclusion of any scripts and style sheets that doxygen\n"
		"# needs, which is dependent on the configuration options used.\n"
		"# It is adviced to generate a default header using \"doxygen -w html\n"
		"# header.html footer.html stylesheet.css YourConfigFile\" and then modify\n"
		"# that header. Note that the header is subject to change so you typically\n"
		"# have to redo this when upgrading to a newer version of doxygen or when\n"
		"# changing the value of configuration settings such as GENERATE_TREEVIEW!\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_FOOTER";
	doxyS.value = "";
	doxyS.comment = "# The HTML_FOOTER tag can be used to specify a personal HTML footer for\n"
		"# each generated HTML page. If it is left blank doxygen will generate a\n"
		"# standard footer.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_STYLESHEET";
	doxyS.value = "";
	doxyS.comment = "# The HTML_STYLESHEET tag can be used to specify a user-defined cascading\n"
		"# style sheet that is used by each HTML page. It can be used to\n"
		"# fine-tune the look of the HTML output. If the tag is left blank doxygen\n"
		"# will generate a default style sheet. Note that doxygen will try to copy\n"
		"# the style sheet file to the HTML output directory, so don't put your own\n"
		"# stylesheet in the HTML output directory as well, or it will be erased!\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_EXTRA_FILES";
	doxyS.value = "";
	doxyS.comment = "# The HTML_EXTRA_FILES tag can be used to specify one or more extra images or\n"
		"# other source files which should be copied to the HTML output directory. Note\n"
		"# that these files will be copied to the base HTML output directory. Use the\n"
		"# $relpath$ marker in the HTML_HEADER and/or HTML_FOOTER files to load these\n"
		"# files. In the HTML_STYLESHEET file, use the file name only. Also note that\n"
		"# the files will be copied as-is; there are no commands or markers available.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_COLORSTYLE_HUE";
	doxyS.value = "220";
	doxyS.comment = "# The HTML_COLORSTYLE_HUE tag controls the color of the HTML output.\n"
		"# Doxygen will adjust the colors in the stylesheet and background images\n"
		"# according to this color. Hue is specified as an angle on a colorwheel,\n"
		"# see http://en.wikipedia.org/wiki/Hue for more information.\n"
		"# For instance the value 0 represents red, 60 is yellow, 120 is green,\n"
		"# 180 is cyan, 240 is blue, 300 purple, and 360 is red again.\n"
		"# The allowed range is 0 to 359.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_COLORSTYLE_SAT";
	doxyS.value = "100";
	doxyS.comment = "# The HTML_COLORSTYLE_SAT tag controls the purity (or saturation) of\n"
		"# the colors in the HTML output. For a value of 0 the output will use\n"
		"# grayscales only. A value of 255 will produce the most vivid colors.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_COLORSTYLE_GAMMA";
	doxyS.value = "80";
	doxyS.comment = "# The HTML_COLORSTYLE_GAMMA tag controls the gamma correction applied to\n"
		"# the luminance component of the colors in the HTML output. Values below\n"
		"# 100 gradually make the output lighter, whereas values above 100 make\n"
		"# the output darker. The value divided by 100 is the actual gamma applied,\n"
		"# so 80 represents a gamma of 0.8, The value 220 represents a gamma of 2.2,\n"
		"# and 100 does not change the gamma.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_TIMESTAMP";
	doxyS.value = "YES";
	doxyS.comment = "# If the HTML_TIMESTAMP tag is set to YES then the footer of each generated HTML\n"
		"# page will contain the date and time when the page was generated. Setting\n"
		"# this to NO can help when comparing the output of multiple runs.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HTML_DYNAMIC_SECTIONS";
	doxyS.value = "NO";
	doxyS.comment = "# If the HTML_DYNAMIC_SECTIONS tag is set to YES then the generated HTML\n"
		"# documentation will contain sections that can be hidden and shown after the\n"
		"# page has loaded. For this to work a browser that supports\n"
		"# JavaScript and DHTML is required (for instance Mozilla 1.0+, Firefox\n"
		"# Netscape 6.0+, Internet explorer 5.0+, Konqueror, or Safari).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_DOCSET";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_DOCSET tag is set to YES, additional index files\n"
		"# will be generated that can be used as input for Apple's Xcode 3\n"
		"# integrated development environment, introduced with OSX 10.5 (Leopard).\n"
		"# To create a documentation set, doxygen will generate a Makefile in the\n"
		"# HTML output directory. Running make will produce the docset in that\n"
		"# directory and running \"make install\" will install the docset in\n"
		"# ~/Library/Developer/Shared/Documentation/DocSets so that Xcode will find\n"
		"# it at startup.\n"
		"# See http://developer.apple.com/tools/creatingdocsetswithdoxygen.html\n"
		"# for more information.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOCSET_FEEDNAME";
	doxyS.value = "\"Doxygen generated docs\"";
	doxyS.comment = "# When GENERATE_DOCSET tag is set to YES, this tag determines the name of the\n"
		"# feed. A documentation feed provides an umbrella under which multiple\n"
		"# documentation sets from a single provider (such as a company or product suite)\n"
		"# can be grouped.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOCSET_BUNDLE_ID";
	doxyS.value = "org.doxygen.Project";
	doxyS.comment = "# When GENERATE_DOCSET tag is set to YES, this tag specifies a string that\n"
		"# should uniquely identify the documentation set bundle. This should be a\n"
		"# reverse domain-name style string, e.g. com.mycompany.MyDocSet. Doxygen\n"
		"# will append .docset to the name.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOCSET_PUBLISHER_ID";
	doxyS.value = "org.doxygen.Publisher";
	doxyS.comment = "# When GENERATE_PUBLISHER_ID tag specifies a string that should uniquely identify\n"
		"# the documentation publisher. This should be a reverse domain-name style\n"
		"# string, e.g. com.mycompany.MyDocSet.documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOCSET_PUBLISHER_NAME";
	doxyS.value = "Publisher";
	doxyS.comment = "# The GENERATE_PUBLISHER_NAME tag identifies the documentation publisher.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_HTMLHELP";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_HTMLHELP tag is set to YES, additional index files\n"
		"# will be generated that can be used as input for tools like the\n"
		"# Microsoft HTML help workshop to generate a compiled HTML help file (.chm)\n"
		"# of the generated HTML documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="CHM_FILE";
	doxyS.value = "";
	doxyS.comment = "# If the GENERATE_HTMLHELP tag is set to YES, the CHM_FILE tag can\n"
		"# be used to specify the file name of the resulting .chm file. You\n"
		"# can add a path in front of the file if the result should not be\n"
		"# written to the html output directory.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HHC_LOCATION";
	doxyS.value = "";
	doxyS.comment = "# If the GENERATE_HTMLHELP tag is set to YES, the HHC_LOCATION tag can\n"
		"# be used to specify the location (absolute path including file name) of\n"
		"# the HTML help compiler (hhc.exe). If non-empty doxygen will try to run\n"
		"# the HTML help compiler on the generated index.hhp.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_CHI";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_HTMLHELP tag is set to YES, the GENERATE_CHI flag\n"
		"# controls if a separate .chi index file is generated (YES) or that\n"
		"# it should be included in the master .chm file (NO).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="CHM_INDEX_ENCODING";
	doxyS.value = "";
	doxyS.comment = "# If the GENERATE_HTMLHELP tag is set to YES, the CHM_INDEX_ENCODING\n"
		"# is used to encode HtmlHelp index (hhk), content (hhc) and project file\n"
		"# content.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="BINARY_TOC";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_HTMLHELP tag is set to YES, the BINARY_TOC flag\n"
		"# controls whether a binary table of contents is generated (YES) or a\n"
		"# normal table of contents (NO) in the .chm file.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="TOC_EXPAND";
	doxyS.value = "NO";
	doxyS.comment = "# The TOC_EXPAND flag can be set to YES to add extra items for group members\n"
		"# to the contents of the HTML help documentation and to the tree view.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_QHP";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_QHP tag is set to YES and both QHP_NAMESPACE and\n"
		"# QHP_VIRTUAL_FOLDER are set, an additional index file will be generated\n"
		"# that can be used as input for Qt's qhelpgenerator to generate a\n"
		"# Qt Compressed Help (.qch) of the generated HTML documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="QCH_FILE";
	doxyS.value = "";
	doxyS.comment = "# If the QHG_LOCATION tag is specified, the QCH_FILE tag can\n"
		"# be used to specify the file name of the resulting .qch file.\n"
		"# The path specified is relative to the HTML output folder.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="QHP_NAMESPACE";
	doxyS.value = "org.doxygen.Project";
	doxyS.comment = "# The QHP_NAMESPACE tag specifies the namespace to use when generating\n"
		"# Qt Help Project output. For more information please see\n"
		"# http://doc.trolltech.com/qthelpproject.html#namespace\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="QHP_VIRTUAL_FOLDER";
	doxyS.value = "doc";
	doxyS.comment = "# The QHP_VIRTUAL_FOLDER tag specifies the namespace to use when generating\n"
		"# Qt Help Project output. For more information please see\n"
		"# http://doc.trolltech.com/qthelpproject.html#virtual-folders\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="QHP_CUST_FILTER_NAME";
	doxyS.value = "";
	doxyS.comment = "# If QHP_CUST_FILTER_NAME is set, it specifies the name of a custom filter to\n"
		"# add. For more information please see\n"
		"# http://doc.trolltech.com/qthelpproject.html#custom-filters\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="QHP_CUST_FILTER_ATTRS";
	doxyS.value = "";
	doxyS.comment = "# The QHP_CUST_FILT_ATTRS tag specifies the list of the attributes of the\n"
		"# custom filter to add. For more information please see\n"
		"# <a href=\"http://doc.trolltech.com/qthelpproject.html#custom-filters\">\n"
		"# Qt Help Project / Custom Filters</a>.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="QHP_SECT_FILTER_ATTRS";
	doxyS.value = "";
	doxyS.comment = "# The QHP_SECT_FILTER_ATTRS tag specifies the list of the attributes this\n"
		"# project's\n"
		"# filter section matches.\n"
		"# <a href=\"http://doc.trolltech.com/qthelpproject.html#filter-attributes\">\n"
		"# Qt Help Project / Filter Attributes</a>.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="QHG_LOCATION";
	doxyS.value = "";
	doxyS.comment = "# If the GENERATE_QHP tag is set to YES, the QHG_LOCATION tag can\n"
		"# be used to specify the location of Qt's qhelpgenerator.\n"
		"# If non-empty doxygen will try to run qhelpgenerator on the generated\n"
		"# .qhp file.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_ECLIPSEHELP";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_ECLIPSEHELP tag is set to YES, additional index files\n"
		"#  will be generated, which together with the HTML files, form an Eclipse help\n"
		"# plugin. To install this plugin and make it available under the help contents\n"
		"# menu in Eclipse, the contents of the directory containing the HTML and XML\n"
		"# files needs to be copied into the plugins directory of eclipse. The name of\n"
		"# the directory within the plugins directory should be the same as\n"
		"# the ECLIPSE_DOC_ID value. After copying Eclipse needs to be restarted before\n"
		"# the help appears.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="ECLIPSE_DOC_ID";
	doxyS.value = "org.doxygen.Project";
	doxyS.comment = "# A unique identifier for the eclipse help plugin. When installing the plugin\n"
		"# the directory name containing the HTML and XML files should also have\n"
		"# this name.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DISABLE_INDEX";
	doxyS.value = "NO";
	doxyS.comment = "# The DISABLE_INDEX tag can be used to turn on/off the condensed index at\n"
		"# top of each HTML page. The value NO (the default) enables the index and\n"
		"# the value YES disables it.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="ENUM_VALUES_PER_LINE";
	doxyS.value = "4";
	doxyS.comment = "# The ENUM_VALUES_PER_LINE tag can be used to set the number of enum values\n"
		"# (range [0,1..20]) that doxygen will group on one line in the generated HTML\n"
		"# documentation. Note that a value of 0 will completely suppress the enum\n"
		"# values from appearing in the overview section.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_TREEVIEW";
	doxyS.value = "NO";
	doxyS.comment = "# The GENERATE_TREEVIEW tag is used to specify whether a tree-like index\n"
		"# structure should be generated to display hierarchical information.\n"
		"# If the tag value is set to YES, a side panel will be generated\n"
		"# containing a tree-like index structure (just like the one that\n"
		"# is generated for HTML Help). For this to work a browser that supports\n"
		"# JavaScript, DHTML, CSS and frames is required (i.e. any modern browser).\n"
		"# Windows users are probably better off using the HTML help feature.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="TREEVIEW_WIDTH";
	doxyS.value = "250";
	doxyS.comment = "# If the treeview is enabled (see GENERATE_TREEVIEW) then this tag can be\n"
		"# used to set the initial width (in pixels) of the frame in which the tree\n"
		"# is shown.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXT_LINKS_IN_WINDOW";
	doxyS.value = "NO";
	doxyS.comment = "# When the EXT_LINKS_IN_WINDOW option is set to YES doxygen will open\n"
		"# links to external symbols imported via tag files in a separate window.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="FORMULA_FONTSIZE";
	doxyS.value = "10";
	doxyS.comment = "# Use this tag to change the font size of Latex formulas included\n"
		"# as images in the HTML documentation. The default is 10. Note that\n"
		"# when you change the font size after a successful doxygen run you need\n"
		"# to manually remove any form_*.png images from the HTML output directory\n"
		"# to force them to be regenerated.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="FORMULA_TRANSPARENT";
	doxyS.value = "YES";
	doxyS.comment = "# Use the FORMULA_TRANPARENT tag to determine whether or not the images\n"
		"# generated for formulas are transparent PNGs. Transparent PNGs are\n"
		"# not supported properly for IE 6.0, but are supported on all modern browsers.\n"
		"# Note that when changing this option you need to delete any form_*.png files\n"
		"# in the HTML output before the changes have effect.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="USE_MATHJAX";
	doxyS.value = "NO";
	doxyS.comment = "# Enable the USE_MATHJAX option to render LaTeX formulas using MathJax\n"
		"# (see http://www.mathjax.org) which uses client side Javascript for the\n"
		"# rendering instead of using prerendered bitmaps. Use this if you do not\n"
		"# have LaTeX installed or if you want to formulas look prettier in the HTML\n"
		"# output. When enabled you also need to install MathJax separately and\n"
		"# configure the path to it using the MATHJAX_RELPATH option.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MATHJAX_RELPATH";
	doxyS.value = "http://www.mathjax.org/mathjax";
	doxyS.comment = "# When MathJax is enabled you need to specify the location relative to the\n"
		"# HTML output directory using the MATHJAX_RELPATH option. The destination\n"
		"# directory should contain the MathJax.js script. For instance, if the mathjax\n"
		"# directory is located at the same level as the HTML output directory, then\n"
		"# MATHJAX_RELPATH should be ../mathjax. The default value points to the\n"
		"# mathjax.org site, so you can quickly see the result without installing\n"
		"# MathJax, but it is strongly recommended to install a local copy of MathJax\n"
		"# before deployment.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MATHJAX_EXTENSIONS";
	doxyS.value = "";
	doxyS.comment = "# The MATHJAX_EXTENSIONS tag can be used to specify one or MathJax extension\n"
		"# names that should be enabled during MathJax rendering.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SEARCHENGINE";
	doxyS.value = "NO";
	doxyS.comment = "# When the SEARCHENGINE tag is enabled doxygen will generate a search box\n"
		"# for the HTML output. The underlying search engine uses javascript\n"
		"# and DHTML and should work on any modern browser. Note that when using\n"
		"# HTML help (GENERATE_HTMLHELP), Qt help (GENERATE_QHP), or docsets\n"
		"# (GENERATE_DOCSET) there is already a search function so this one should\n"
		"# typically be disabled. For large projects the javascript based search engine\n"
		"# can be slow, then enabling SERVER_BASED_SEARCH may provide a better solution.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SERVER_BASED_SEARCH";
	doxyS.value = "NO";
	doxyS.comment = "# When the SERVER_BASED_SEARCH tag is enabled the search engine will be\n"
		"# implemented using a PHP enabled web server instead of at the web client\n"
		"# using Javascript. Doxygen will generate the search PHP script and index\n"
		"# file to put on the web server. The advantage of the server\n"
		"# based approach is that it scales better to large projects and allows\n"
		"# full text search. The disadvantages are that it is more difficult to setup\n"
		"# and does not have live searching capabilities.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_LATEX";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_LATEX tag is set to YES (the default) Doxygen will\n"
		"# generate Latex output.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="LATEX_OUTPUT";
	doxyS.value = "latex";
	doxyS.comment = "# The LATEX_OUTPUT tag is used to specify where the LaTeX docs will be put.\n"
		"# If a relative path is entered the value of OUTPUT_DIRECTORY will be\n"
		"# put in front of it. If left blank `latex' will be used as the default path.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="LATEX_CMD_NAME";
	doxyS.value = "latex";
	doxyS.comment = "# The LATEX_CMD_NAME tag can be used to specify the LaTeX command name to be\n"
		"# invoked. If left blank `latex' will be used as the default command name.\n"
		"# Note that when enabling USE_PDFLATEX this option is only used for\n"
		"# generating bitmaps for formulas in the HTML output, but not in the\n"
		"# Makefile that is written to the output directory.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MAKEINDEX_CMD_NAME";
	doxyS.value = "makeindex";
	doxyS.comment = "# The MAKEINDEX_CMD_NAME tag can be used to specify the command name to\n"
		"# generate index for LaTeX. If left blank `makeindex' will be used as the\n"
		"# default command name.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="COMPACT_LATEX";
	doxyS.value = "NO";
	doxyS.comment = "# If the COMPACT_LATEX tag is set to YES Doxygen generates more compact\n"
		"# LaTeX documents. This may be useful for small projects and may help to\n"
		"# save some trees in general.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PAPER_TYPE";
	doxyS.value = "a4wide";
	doxyS.comment = "# The PAPER_TYPE tag can be used to set the paper type that is used\n"
		"# by the printer. Possible values are: a4, letter, legal and\n"
		"# executive. If left blank a4wide will be used.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXTRA_PACKAGES";
	doxyS.value = "";
	doxyS.comment = "# The EXTRA_PACKAGES tag can be to specify one or more names of LaTeX\n"
		"# packages that should be included in the LaTeX output.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="LATEX_HEADER";
	doxyS.value = "";
	doxyS.comment = "# The LATEX_HEADER tag can be used to specify a personal LaTeX header for\n"
		"# the generated latex document. The header should contain everything until\n"
		"# the first chapter. If it is left blank doxygen will generate a\n"
		"# standard header. Notice: only use this tag if you know what you are doing!\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="LATEX_FOOTER";
	doxyS.value = "";
	doxyS.comment = "# The LATEX_FOOTER tag can be used to specify a personal LaTeX footer for\n"
		"# the generated latex document. The footer should contain everything after\n"
		"# the last chapter. If it is left blank doxygen will generate a\n"
		"# standard footer. Notice: only use this tag if you know what you are doing!\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PDF_HYPERLINKS";
	doxyS.value = "NO";
	doxyS.comment = "# If the PDF_HYPERLINKS tag is set to YES, the LaTeX that is generated\n"
		"# is prepared for conversion to pdf (using ps2pdf). The pdf file will\n"
		"# contain links (just like the HTML output) instead of page references\n"
		"# This makes the output suitable for online browsing using a pdf viewer.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="USE_PDFLATEX";
	doxyS.value = "NO";
	doxyS.comment = "# If the USE_PDFLATEX tag is set to YES, pdflatex will be used instead of\n"
		"# plain latex in the generated Makefile. Set this option to YES to get a\n"
		"# higher quality PDF documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="LATEX_BATCHMODE";
	doxyS.value = "NO";
	doxyS.comment = "# If the LATEX_BATCHMODE tag is set to YES, doxygen will add the \\batchmode.\n"
		"# command to the generated LaTeX files. This will instruct LaTeX to keep\n"
		"# running if errors occur, instead of asking the user for help.\n"
		"# This option is also used when generating formulas in HTML.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="LATEX_HIDE_INDICES";
	doxyS.value = "NO";
	doxyS.comment = "# If LATEX_HIDE_INDICES is set to YES then doxygen will not\n"
		"# include the index chapters (such as File Index, Compound Index, etc.)\n"
		"# in the output.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="LATEX_SOURCE_CODE";
	doxyS.value = "NO";
	doxyS.comment = "# If LATEX_SOURCE_CODE is set to YES then doxygen will include\n"
		"# source code with syntax highlighting in the LaTeX output.\n"
		"# Note that which sources are shown also depends on other settings\n"
		"# such as SOURCE_BROWSER.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="LATEX_BIB_STYLE";
	doxyS.value = "plain";
	doxyS.comment = "# The LATEX_BIB_STYLE tag can be used to specify the style to use for the\n"
		"# bibliography, e.g. plainnat, or ieeetr. The default style is \"plain\". See\n"
		"# http://en.wikipedia.org/wiki/BibTeX for more info.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_RTF";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_RTF tag is set to YES Doxygen will generate RTF output\n"
		"# The RTF output is optimized for Word 97 and may not look very pretty withn\n"
		"# other RTF readers or editors.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="RTF_OUTPUT";
	doxyS.value = "rtf";
	doxyS.comment = "# The RTF_OUTPUT tag is used to specify where the RTF docs will be put.\n"
		"# If a relative path is entered the value of OUTPUT_DIRECTORY will be\n"
		"# put in front of it. If left blank `rtf' will be used as the default path.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="COMPACT_RTF";
	doxyS.value = "NO";
	doxyS.comment = "# If the COMPACT_RTF tag is set to YES Doxygen generates more compact\n"
		"# RTF documents. This may be useful for small projects and may help to\n"
		"# save some trees in general.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="RTF_HYPERLINKS";
	doxyS.value = "NO";
	doxyS.comment = "# If the RTF_HYPERLINKS tag is set to YES, the RTF that is generated\n"
		"# will contain hyperlink fields. The RTF file will\n"
		"# contain links (just like the HTML output) instead of page references.\n"
		"# This makes the output suitable for online browsing using WORD or other\n"
		"# programs which support those fields.\n"
		"# Note: wordpad (write) and others do not support links.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="RTF_STYLESHEET_FILE";
	doxyS.value = "";
	doxyS.comment = "# Load stylesheet definitions from file. Syntax is similar to doxygen's\n"
		"# config file, i.e. a series of assignments. You only have to provide\n"
		"# replacements, missing definitions are set to their default value.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="RTF_EXTENSIONS_FILE";
	doxyS.value = "";
	doxyS.comment = "# Set optional variables used in the generation of an rtf document.\n"
		"# Syntax is similar to doxygen's config file.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_MAN";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_MAN tag is set to YES (the default) Doxygen will\n"
		"# generate man pages\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MAN_OUTPUT";
	doxyS.value = "man";
	doxyS.comment = "# The MAN_OUTPUT tag is used to specify where the man pages will be put.\n"
		"# If a relative path is entered the value of OUTPUT_DIRECTORY will be\n"
		"# put in front of it. If left blank `man' will be used as the default path.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MAN_EXTENSION";
	doxyS.value = ".3";
	doxyS.comment = "# The MAN_EXTENSION tag determines the extension that is added to\n"
		"# the generated man pages (default is the subroutine's section .3)\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MAN_LINKS";
	doxyS.value = "NO";
	doxyS.comment = "# If the MAN_LINKS tag is set to YES and Doxygen generates man output,\n"
		"# then it will generate one additional man file for each entity\n"
		"# documented in the real man page(s). These additional files\n"
		"# only source the real man page, but without them the man command\n"
		"# would be unable to find the correct page. The default is NO.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_XML";
	doxyS.value = "YES";
	doxyS.comment = "# If the GENERATE_XML tag is set to YES Doxygen will\n"
		"# generate an XML file that captures the structure of\n"
		"# the code including all documentation.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="XML_OUTPUT";
	doxyS.value = "xml";
	doxyS.comment = "# The XML_OUTPUT tag is used to specify where the XML pages will be put.\n"
		"# If a relative path is entered the value of OUTPUT_DIRECTORY will be\n"
		"# put in front of it. If left blank `xml' will be used as the default path.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="XML_SCHEMA";
	doxyS.value = "";
	doxyS.comment = "# The XML_SCHEMA tag can be used to specify an XML schema,\n"
		"# which can be used by a validating XML parser to check the\n"
		"# syntax of the XML files.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="XML_DTD";
	doxyS.value = "";
	doxyS.comment = "# The XML_DTD tag can be used to specify an XML DTD,\n"
		"# which can be used by a validating XML parser to check the\n"
		"# syntax of the XML files.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="XML_PROGRAMLISTING";
	doxyS.value = "YES";
	doxyS.comment = "# If the XML_PROGRAMLISTING tag is set to YES Doxygen will\n"
		"# dump the program listings (including syntax highlighting\n"
		"# and cross-referencing information) to the XML output. Note that\n"
		"# enabling this will significantly increase the size of the XML output.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_AUTOGEN_DEF";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_AUTOGEN_DEF tag is set to YES Doxygen will\n"
		"# generate an AutoGen Definitions (see autogen.sf.net) file\n"
		"# that captures the structure of the code including all\n"
		"# documentation. Note that this feature is still experimental\n"
		"# and incomplete at the moment.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_PERLMOD";
	doxyS.value = "NO";
	doxyS.comment = "# If the GENERATE_PERLMOD tag is set to YES Doxygen will\n"
		"# generate a Perl module file that captures the structure of\n"
		"# the code including all documentation. Note that this\n"
		"# feature is still experimental and incomplete at the\n"
		"# moment.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PERLMOD_LATEX";
	doxyS.value = "NO";
	doxyS.comment = "# If the PERLMOD_LATEX tag is set to YES Doxygen will generate\n"
		"# the necessary Makefile rules, Perl scripts and LaTeX code to be able\n"
		"# to generate PDF and DVI output from the Perl module output.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PERLMOD_PRETTY";
	doxyS.value = "YES";
	doxyS.comment = "# If the PERLMOD_PRETTY tag is set to YES the Perl module output will be\n"
		"# nicely formatted so it can be parsed by a human reader.\n"
		"# This is useful\n"
		"# if you want to understand what is going on.\n"
		"# On the other hand, if this\n"
		"# tag is set to NO the size of the Perl module output will be much smaller\n"
		"# and Perl will parse it just the same.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PERLMOD_MAKEVAR_PREFIX";
	doxyS.value = "";
	doxyS.comment = "# The names of the make variables in the generated doxyrules.make file\n"
		"# are prefixed with the string contained in PERLMOD_MAKEVAR_PREFIX.\n"
		"# This is useful so different doxyrules.make files included by the same\n"
		"# Makefile don't overwrite each other's variables.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="ENABLE_PREPROCESSING";
	doxyS.value = "YES";
	doxyS.comment = "# If the ENABLE_PREPROCESSING tag is set to YES (the default) Doxygen will\n"
		"# evaluate all C-preprocessor directives found in the sources and include\n"
		"# files.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MACRO_EXPANSION";
	doxyS.value = "NO";
	doxyS.comment = "# If the MACRO_EXPANSION tag is set to YES Doxygen will expand all macro\n"
		"# names in the source code. If set to NO (the default) only conditional\n"
		"# compilation will be performed. Macro expansion can be done in a controlled\n"
		"# way by setting EXPAND_ONLY_PREDEF to YES.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXPAND_ONLY_PREDEF";
	doxyS.value = "NO";
	doxyS.comment = "# If the EXPAND_ONLY_PREDEF and MACRO_EXPANSION tags are both set to YES\n"
		"# then the macro expansion is limited to the macros specified with the\n"
		"# PREDEFINED and EXPAND_AS_DEFINED tags.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SEARCH_INCLUDES";
	doxyS.value = "YES";
	doxyS.comment = "# If the SEARCH_INCLUDES tag is set to YES (the default) the includes files\n"
		"# pointed to by INCLUDE_PATH will be searched when a #include is found.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INCLUDE_PATH";
	doxyS.value = "";
	doxyS.comment = "# The INCLUDE_PATH tag can be used to specify one or more directories that\n"
		"# contain include files that are not input files but should be processed by\n"
		"# the preprocessor.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INCLUDE_FILE_PATTERNS";
	doxyS.value = "";
	doxyS.comment = "# You can use the INCLUDE_FILE_PATTERNS tag to specify one or more wildcard\n"
		"# patterns (like *.h and *.hpp) to filter out the header-files in the\n"
		"# directories. If left blank, the patterns specified with FILE_PATTERNS will\n"
		"# be used.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PREDEFINED";
	doxyS.value = "";
	doxyS.comment = "# The PREDEFINED tag can be used to specify one or more macro names that\n"
		"# are defined before the preprocessor is started (similar to the -D option of\n"
		"# gcc). The argument of the tag is a list of macros of the form: name\n"
		"# or name=definition (no spaces). If the definition and the = are\n"
		"# omitted =1 is assumed. To prevent a macro definition from being\n"
		"# undefined via #undef or recursively expanded use the := operator\n"
		"# instead of the = operator.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXPAND_AS_DEFINED";
	doxyS.value = "";
	doxyS.comment = "# If the MACRO_EXPANSION and EXPAND_ONLY_PREDEF tags are set to YES then\n"
		"# this tag can be used to specify a list of macro names that should be expanded.\n"
		"# The macro definition that is found in the sources will be used.\n"
		"# Use the PREDEFINED tag if you want to use a different macro definition that\n"
		"# overrules the definition found in the source code.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="SKIP_FUNCTION_MACROS";
	doxyS.value = "YES";
	doxyS.comment = "# If the SKIP_FUNCTION_MACROS tag is set to YES (the default) then\n"
		"# doxygen's preprocessor will remove all references to function-like macros\n"
		"# that are alone on a line, have an all uppercase name, and do not end with a\n"
		"# semicolon, because these will confuse the parser if not removed.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="TAGFILES";
	doxyS.value = "";
	doxyS.comment = "# The TAGFILES option can be used to specify one or more tagfiles.\n"
		"# Optionally an initial location of the external documentation\n"
		"# can be added for each tagfile. The format of a tag file without\n"
		"# this location is as follows:\n"
		"#\n"
		"# TAGFILES = file1 file2 ...\n"
		"# Adding location for the tag files is done as follows:\n"
		"#\n"
		"# TAGFILES = file1=loc1 \"file2 = loc2\" ...\n"
		"# where \"loc1\" and \"loc2\" can be relative or absolute paths or\n"
		"# URLs. If a location is present for each tag, the installdox tool\n"
		"# does not have to be run to correct the links.\n"
		"# Note that each tag file must have a unique name\n"
		"# (where the name does NOT include the path)\n"
		"# If a tag file is not located in the directory in which doxygen\n"
		"# is run, you must also specify the path to the tagfile here.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_TAGFILE";
	doxyS.value = "$(DOC_OUTDIR)/html/default.tags";
	doxyS.comment = "# When a file name is specified after GENERATE_TAGFILE, doxygen will create\n"
		"# a tag file that is based on the input files it reads.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="ALLEXTERNALS";
	doxyS.value = "NO";
	doxyS.comment = "# If the ALLEXTERNALS tag is set to YES all external classes will be listed\n"
		"# in the class index. If set to NO only the inherited external classes\n"
		"# will be listed.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="EXTERNAL_GROUPS";
	doxyS.value = "YES";
	doxyS.comment = "# If the EXTERNAL_GROUPS tag is set to YES all external groups will be listed\n"
		"# in the modules index. If set to NO, only the current project's groups will\n"
		"# be listed.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="PERL_PATH";
	doxyS.value = "/usr/bin/perl";
	doxyS.comment = "# The PERL_PATH should be the absolute path and name of the perl script\n"
		"# interpreter (i.e. the result of `which perl').\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="CLASS_DIAGRAMS";
	doxyS.value = "YES";
	doxyS.comment = "# If the CLASS_DIAGRAMS tag is set to YES (the default) Doxygen will\n"
		"# generate a inheritance diagram (in HTML, RTF and LaTeX) for classes with base\n"
		"# or super classes. Setting the tag to NO turns the diagrams off. Note that\n"
		"# this option also works with HAVE_DOT disabled, but it is recommended to\n"
		"# install and use dot, since it yields more powerful graphs.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MSCGEN_PATH";
	doxyS.value = "";
	doxyS.comment = "# You can define message sequence charts within doxygen comments using the \\msc\n"
		"# command. Doxygen will then run the mscgen tool (see\n"
		"# http://www.mcternan.me.uk/mscgen/) to produce the chart and insert it in the\n"
		"# documentation. The MSCGEN_PATH tag allows you to specify the directory where\n"
		"# the mscgen tool resides. If left empty the tool is assumed to be found in the\n"
		"# default search path.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HIDE_UNDOC_RELATIONS";
	doxyS.value = "YES";
	doxyS.comment = "# If set to YES, the inheritance and collaboration graphs will hide\n"
		"# inheritance and usage relations if the target is undocumented\n"
		"# or is not a class.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="HAVE_DOT";
	doxyS.value = "NO";
	doxyS.comment = "# If you set the HAVE_DOT tag to YES then doxygen will assume the dot tool is\n"
		"# available from the path. This tool is part of Graphviz, a graph visualization\n"
		"# toolkit from AT&T and Lucent Bell Labs. The other options in this section\n"
		"# have no effect if this option is set to NO (the default)\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOT_NUM_THREADS";
	doxyS.value = "0";
	doxyS.comment = "# The DOT_NUM_THREADS specifies the number of dot invocations doxygen is\n"
		"# allowed to run in parallel. When set to 0 (the default) doxygen will\n"
		"# base this on the number of processors available in the system. You can set it\n"
		"# explicitly to a value larger than 0 to get control over the balance\n"
		"# between CPU load and processing speed.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOT_FONTNAME";
	doxyS.value = "Helvetica";
	doxyS.comment = "# By default doxygen will use the Helvetica font for all dot files that\n"
		"# doxygen generates. When you want a differently looking font you can specify\n"
		"# the font name using DOT_FONTNAME. You need to make sure dot is able to find\n"
		"# the font, which can be done by putting it in a standard location or by setting\n"
		"# the DOTFONTPATH environment variable or by setting DOT_FONTPATH to the\n"
		"# directory containing the font.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOT_FONTSIZE";
	doxyS.value = "10";
	doxyS.comment = "# The DOT_FONTSIZE tag can be used to set the size of the font of dot graphs.\n"
		"# The default size is 10pt.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOT_FONTPATH";
	doxyS.value = "";
	doxyS.comment = "# By default doxygen will tell dot to use the Helvetica font.\n"
		"# If you specify a different font using DOT_FONTNAME you can use DOT_FONTPATH to\n"
		"# set the path where dot can find it.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="CLASS_GRAPH";
	doxyS.value = "YES";
	doxyS.comment = "# If the CLASS_GRAPH and HAVE_DOT tags are set to YES then doxygen\n"
		"# will generate a graph for each documented class showing the direct and\n"
		"# indirect inheritance relations. Setting this tag to YES will force the\n"
		"# the CLASS_DIAGRAMS tag to NO.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="COLLABORATION_GRAPH";
	doxyS.value = "YES";
	doxyS.comment = "# If the COLLABORATION_GRAPH and HAVE_DOT tags are set to YES then doxygen\n"
		"# will generate a graph for each documented class showing the direct and\n"
		"# indirect implementation dependencies (inheritance, containment, and\n"
		"# class references variables) of the class with other documented classes.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GROUP_GRAPHS";
	doxyS.value = "YES";
	doxyS.comment = "# If the GROUP_GRAPHS and HAVE_DOT tags are set to YES then doxygen\n"
		"# will generate a graph for groups, showing the direct groups dependencies\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="UML_LOOK";
	doxyS.value = "NO";
	doxyS.comment = "# If the UML_LOOK tag is set to YES doxygen will generate inheritance and\n"
		"# collaboration diagrams in a style similar to the OMG's Unified Modeling\n"
		"# Language.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="TEMPLATE_RELATIONS";
	doxyS.value = "NO";
	doxyS.comment = "# If set to YES, the inheritance and collaboration graphs will show the\n"
		"# relations between templates and their instances.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INCLUDE_GRAPH";
	doxyS.value = "YES";
	doxyS.comment = "# If the ENABLE_PREPROCESSING, SEARCH_INCLUDES, INCLUDE_GRAPH, and HAVE_DOT\n"
		"# tags are set to YES then doxygen will generate a graph for each documented\n"
		"# file showing the direct and indirect include dependencies of the file with\n"
		"# other documented files.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INCLUDED_BY_GRAPH";
	doxyS.value = "YES";
	doxyS.comment = "# If the ENABLE_PREPROCESSING, SEARCH_INCLUDES, INCLUDED_BY_GRAPH, and\n"
		"# HAVE_DOT tags are set to YES then doxygen will generate a graph for each\n"
		"# documented header file showing the documented files that directly or\n"
		"# indirectly include this file.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="CALL_GRAPH";
	doxyS.value = "NO";
	doxyS.comment = "# If the CALL_GRAPH and HAVE_DOT options are set to YES then\n"
		"# doxygen will generate a call dependency graph for every global function\n"
		"# or class method. Note that enabling this option will significantly increase\n"
		"# the time of a run. So in most cases it will be better to enable call graphs\n"
		"# for selected functions only using the \\callgraph command.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="CALLER_GRAPH";
	doxyS.value = "NO";
	doxyS.comment = "# If the CALLER_GRAPH and HAVE_DOT tags are set to YES then\n"
		"# doxygen will generate a caller dependency graph for every global function\n"
		"# or class method. Note that enabling this option will significantly increase\n"
		"# the time of a run. So in most cases it will be better to enable caller\n"
		"# graphs for selected functions only using the \\callergraph command.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GRAPHICAL_HIERARCHY";
	doxyS.value = "YES";
	doxyS.comment = "# If the GRAPHICAL_HIERARCHY and HAVE_DOT tags are set to YES then doxygen\n"
		"# will generate a graphical hierarchy of all classes instead of a textual one.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DIRECTORY_GRAPH";
	doxyS.value = "YES";
	doxyS.comment = "# If the DIRECTORY_GRAPH, SHOW_DIRECTORIES and HAVE_DOT tags are set to YES\n"
		"# then doxygen will show the dependencies a directory has on other directories\n"
		"# in a graphical way. The dependency relations are determined by the #include\n"
		"# relations between the files in the directories.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOT_IMAGE_FORMAT";
	doxyS.value = "png";
	doxyS.comment = "# The DOT_IMAGE_FORMAT tag can be used to set the image format of the images\n"
		"# generated by dot. Possible values are svg, png, jpg, or gif.\n"
		"# If left blank png will be used. If you choose svg you need to set\n"
		"# HTML_FILE_EXTENSION to xhtml in order to make the SVG files\n"
		"# visible in IE 9+ (other browsers do not have this requirement).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="INTERACTIVE_SVG";
	doxyS.value = "NO";
	doxyS.comment = "# If DOT_IMAGE_FORMAT is set to svg, then this option can be set to YES to\n"
		"# enable generation of interactive SVG images that allow zooming and panning.\n"
		"# Note that this requires a modern browser other than Internet Explorer.\n"
		"# Tested and working are Firefox, Chrome, Safari, and Opera. For IE 9+ you\n"
		"# need to set HTML_FILE_EXTENSION to xhtml in order to make the SVG files\n"
		"# visible. Older versions of IE do not have SVG support.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOT_PATH";
	doxyS.value = "";
	doxyS.comment = "# The tag DOT_PATH can be used to specify the path where the dot tool can be\n"
		"# found. If left blank, it is assumed the dot tool can be found in the path.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOTFILE_DIRS";
	doxyS.value = "";
	doxyS.comment = "# The DOTFILE_DIRS tag can be used to specify one or more directories that\n"
		"# contain dot files that are included in the documentation (see the\n"
		"# \\dotfile command).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MSCFILE_DIRS";
	doxyS.value = "";
	doxyS.comment = "# The MSCFILE_DIRS tag can be used to specify one or more directories that\n"
		"# contain msc files that are included in the documentation (see the\n"
		"# \\mscfile command).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOT_GRAPH_MAX_NODES";
	doxyS.value = "50";
	doxyS.comment = "# The DOT_GRAPH_MAX_NODES tag can be used to set the maximum number of\n"
		"# nodes that will be shown in the graph. If the number of nodes in a graph\n"
		"# becomes larger than this value, doxygen will truncate the graph, which is\n"
		"# visualized by representing a node as a red box. Note that doxygen if the\n"
		"# number of direct children of the root node in a graph is already larger than\n"
		"# DOT_GRAPH_MAX_NODES then the graph will not be shown at all. Also note\n"
		"# that the size of a graph can be further restricted by MAX_DOT_GRAPH_DEPTH.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="MAX_DOT_GRAPH_DEPTH";
	doxyS.value = "0";
	doxyS.comment = "# The MAX_DOT_GRAPH_DEPTH tag can be used to set the maximum depth of the\n"
		"# graphs generated by dot. A depth value of 3 means that only nodes reachable\n"
		"# from the root by following a path via at most 3 edges will be shown. Nodes\n"
		"# that lay further from the root node will be omitted. Note that setting this\n"
		"# option to 1 or 2 may greatly reduce the computation time needed for large\n"
		"# code bases. Also note that the size of a graph can be further restricted by\n"
		"# DOT_GRAPH_MAX_NODES. Using a depth of 0 means no depth restriction.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOT_TRANSPARENT";
	doxyS.value = "NO";
	doxyS.comment = "# Set the DOT_TRANSPARENT tag to YES to generate images with a transparent\n"
		"# background. This is disabled by default, because dot on Windows does not\n"
		"# seem to support this out of the box. Warning: Depending on the platform used,\n"
		"# enabling this option may lead to badly anti-aliased labels on the edges of\n"
		"# a graph (i.e. they become hard to read).\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOT_MULTI_TARGETS";
	doxyS.value = "NO";
	doxyS.comment = "# Set the DOT_MULTI_TARGETS tag to YES allow dot to generate multiple output\n"
		"# files in one run (i.e. multiple -o and -T options on the command line). This\n"
		"# makes dot run faster, but since only newer versions of dot (>1.8.10)\n"
		"# support this, this feature is disabled by default.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="GENERATE_LEGEND";
	doxyS.value = "YES";
	doxyS.comment = "# If the GENERATE_LEGEND tag is set to YES (the default) Doxygen will\n"
		"# generate a legend page explaining the meaning of the various boxes and\n"
		"# arrows in the dot generated graphs.\n";
	doxyFileVec.push_back(doxyS);

	doxyS.tag ="DOT_CLEANUP";
	doxyS.value = "YES";
	doxyS.comment = "# If the DOT_CLEANUP tag is set to YES (the default) Doxygen will\n"
		"# remove the intermediate dot files that are used to generate\n"
		"# the various graphs.\n";
	doxyFileVec.push_back(doxyS);


	vector<doxyStruct>::iterator pos;
	for(pos = doxyFileVec.begin(); pos!=doxyFileVec.end(); ++pos)
	{
		if(pos->tag == "OUTPUT_DIRECTORY")
			pos->value = arg.docPath;
	}
	for(pos = doxyFileVec.begin(); pos!=doxyFileVec.end(); ++pos)
	{
		if(pos->tag == "GENERATE_TAGFILE")
			pos->value = arg.docPath + "html/default.tags";;
	}
	for(pos = doxyFileVec.begin(); pos!=doxyFileVec.end(); ++pos)
	{
		if(pos->tag == "INPUT")
			pos->value = arg.includePath;;
	}

	if(arg.recursive)
	{
		for(pos = doxyFileVec.begin(); pos!=doxyFileVec.end(); ++pos)
		{
			if(pos->tag == "RECURSIVE")
				pos->value = "YES";
		}
	}

	std::string filepath = arg.doxyPath;
	mkpath(arg.docPath.c_str(), 0755);

	FILE* out = fopen(filepath.c_str(), "w");

	if(out != NULL)
	{
		// Generate Doxyfile
		fprintf(out,"# Doxyfile 1.7.5\n");
		for(pos = doxyFileVec.begin(); pos != doxyFileVec.end(); ++pos)
		{
			fprintf(out,"\n%s\n%s\t\t\t\t= %s\n",pos->comment.c_str(),pos->tag.c_str(),pos->value.c_str());
		}

		fclose(out);
	}
	else
	{
		std::cerr << "Connot create Doxyfile" << std::endl;
		exit(1);
	}
}

