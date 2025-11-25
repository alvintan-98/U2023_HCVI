#ifndef XML_PARSER_H_
#define XML_PARSER_H_

#define DMD_PARSER_FILE "./parser.conf"

#include "parserBase.h"
#include "HelpLinksParser.h"
#include <doxmlintf.h>


namespace parser
{
	class XMLParser: public ParserBase
	{
	public:
		//XMLParser();
		virtual ~XMLParser(){}

        void getCustomerDirIncludes(const string &customerDir);
		void parseFromXML(const char*, string);
		void addLinks2HTML(const char*, string);

	private:
		void classCompounds(ICompound *cmp, SType &t);
		void structCompounds(ICompound *cmp, SType &t);
		void unionCompounds(ICompound *cmp, SType &t);
		void namespaceCompounds(ICompound *cmp, SType &t);
		void split(SType &t);
		void delSpace(string &st);
		string readPrompt(IMember *member);
		string readPromptExtended(IDoc *doc, string &prompt);
		//void varTypeInfo(IMember *mem, SVar &var);
		void funcTypeInfo(IMember *mem, SFunc &func);
		void getTypenames(ICompound *c, vector<std::string> &names);
		int find(string tpInfo, vector<std::string> names);
		//void getLinks(const QString &path);
		//void rw(){writeParserConfig(); readParserConfig();}
        bool formAbsolutePath(string givenPath, string& absolutePath);
		bool formRightPath(string& outputPath);
        void splitFileName(const string &fullName, size_t path2RemoveLength, string &path, string &name);
        string changeFileNameVobs2Customer(const string &vobsName);
        map<string,string> mapFileName2Path;
		
		vector<SType> namespaceTypes;
	    HelpLinksParser helpLinksParser;
	};
}
#endif /*XML_PARSER_H_*/
