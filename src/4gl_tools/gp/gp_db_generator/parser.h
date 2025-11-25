#ifndef _PARSER_H_
#define _PARSER_H_

#define ENUM_TYPE   1
#define SIGNAL_TYPE 2
#define COMMON_TYPE 3

#define DMD_PARSER_FILE "./parser.conf"

#define MOD_MASK        0x7FFF
#define _MOD_MASK_      0xFFFF8000
#define MOD_STATIC      0x1
#define MOD_CONST       0x2
#define MOD_EXTERN      0x4
#define MOD_SIGNED      0x8
#define MOD_UNSIGNED    0x10
#define MOD_AUTO        0x20
#define MOD_MUTABLE     0x40
#define MOD_VOLATILE    0x80
#define MOD_REGISTER    0x100
#define MOD_VIRTUAL     0x200
#define MOD_FRIEND      0x400
#define MOD_INLINE      0x800
#define MOD_OPERATOR    0x1000
#define MOD_TEMPLATE    0x2000 // 14
#define GET_MOD(x) (x) & MOD_MASK
#define SET_MOD(x,mod) x |= (mod & MOD_MASK)


#define TYPE_MASK       0x3FFC000
#define _TYPE_MASK_     0xFC003FFF
#define TYPE_BASE       0x8000
#define TYPE_FUNCTION   0x4000
#define TYPE_DEFINE     0x10000
#define TYPE_TYPEDEF    0x20000
#define TYPE_UNION      0x40000
#define TYPE_ENUM       0x80000
#define TYPE_STRUCT     0x100000
#define TYPE_CLASS      0x200000
#define TYPE_NAMESPACE  0x400000
#define TYPE_TYPENAME   0x800000
#define TYPE_ENUMERATOR 0x1000000
#define TYPE_VARIABLE   0x2000000 //26
#define GET_TYPE(x) ((x) & TYPE_MASK)
#define SET_TYPE(x,type) x = (((x) ^ (GET_TYPE(x))) | ((type) & TYPE_MASK))

#define ACCESS_MASK     0x1C000000
#define _ACCESS_MASK_   0xE3FFFFFF
#define ACCESS_PUBLIC   0x4000000
#define ACCESS_PROTECT  0x8000000
#define ACCESS_PRIVATE  0x10000000 // 29
#define GET_ACCESS(x) ((x) & ACCESS_MASK)
#define SET_ACCESS(x,access) x = (((x) ^ (GET_ACCESS(x))) | ((access) & ACCESS_MASK))

#include <string>
#include <vector>

using namespace std;

typedef unsigned int mode_t;

int mkpath(const char *s, mode_t mode);
extern std::string exec(const std::string &cmd, bool printToStdOut);
extern std::ostream& filteredout();

struct commandlinearguments
{
	// Variables
	bool virbale;
	bool help;
	bool recursive;
	bool relativeDoc;
	bool relativeSrc;
	bool silent;
	bool externalDoc;
	bool externalDoxy;
	bool generateDoxy;
	bool removeDoxyFile;
	bool removeDocFolder;
	std::string includePath;
	std::string docPath;
	std::string docAbsolutePath;
	std::string gpdbPath;
	std::string doxyPath;
	std::string gpAbsolutePath;
	std::string doxygenBinary;
	std::string doxygenVersion;
	int version;

	// Utilities
	void parseArguments(int argc,char** argv);
	void dumpValues();
	void gpHelp();
	static void splitString(const std::string &delimiter, std::string src, std::vector<string> &result);
	static void normalizeDirectory(std::vector<string> myVector, std::vector<string> &result);
	static bool generateRelativePath(const std::string &basepath, const std::string &relate, std::string &result);
	static std::string resolveVirtualPath(const std::string &path, const std::string &currentPath);
};

struct sharedObjects
{
	int maxDots;
	int countDot;
	bool checkThread;
	bool phaseDoxygen;
	bool phaseGenerator;
};

extern commandlinearguments arg;
extern sharedObjects sObj;

namespace parser
{
	struct SName
	{
		// for namespaces (in other namespaces), enumerations, enumerators, typedefs, #defines
		uint32_t bmTypeInfo;
		string name;
		string helpLink;
		string fileName;
		uint32_t lineNum;
		SName(): bmTypeInfo(0), lineNum(0) {}
	};
	
	typedef vector<SName> Names;
	typedef vector<string> strings;
	
	struct SParam: public SName
	{
		string prompt;
	};
	
	typedef vector<SParam> paramList;
	
	struct SFunc: public SName
	{
		string retval;
		string params;
		string prompt;
		string parprompts;
		SFunc(){}
	};

	struct SVar: public SName
	{
		string scope;
		string typeInfo;
	};
	
	struct SType: public SName
	{
		SType(){}
		~SType()
		{
			func.clear();
			mem.clear();
		}
		string scope;
		string implements;
		vector<SFunc> func;
		vector<SVar> mem;
		Names names;// for Namespaces, enumerations, typedefs...
		void operator+=(const SType&);
	};
}

#endif //_PARSER_H_
