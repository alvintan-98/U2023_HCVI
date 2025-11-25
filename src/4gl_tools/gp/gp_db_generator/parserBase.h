#ifndef PARSERBASE_H_
#define PARSERBASE_H_

#include "parser.h"
#include <stdint.h>     // uint32_t
#include <map>
#include <stdio.h>

namespace parser
{
	class ParserBase
	{
	protected:
		ParserBase();
		virtual ~ParserBase();
        bool headerEnable;
        string strHelpPath;
	public:
		void setFlag(uint32_t&, const string&);
		static strings modifier; // variable, function & type modifiers
		SType getType(const string&);

	////*****************		Read-Write		*********************//
		int readParserConfig(const char*);
		int readParserConfig(SType&, int);
		int readParserConfig(SVar&, int);
		int readParserConfig(SFunc&, int);
		int readString(int, string&);
		int readNum(int, unsigned int&);
		template <class Vec>
		int readVec(int, Vec&);

		int writeParserConfig(const char*);
		int writeParserConfig(SType&, int);
		int writeParserConfig(SVar&, int);
		int writeParserConfig(SFunc&, int);
		int writeString(int, string&);
		int writeNum(int, unsigned int&);
		template <class Vec>
		int writeVec(int, Vec&);
        
        void setHeaderEnable(bool enable = true){headerEnable = enable;}
		int readHeader(int);
		int writeHeader(int);
		void setHelpPath(string);

		void createDoxyfile();
		
		vector<SType> userTypes;
		vector<SVar> constants;

		struct doxyStruct
		{
			std::string tag;
			std::string value;
			std::string comment;
		};

		vector<doxyStruct>  doxyFileVec;
		map<std::string, pair<std::string,std::string> > DoxyFileMap;
		std::string headerName;
	};
}

#endif /*PARSERBASE_H_*/
