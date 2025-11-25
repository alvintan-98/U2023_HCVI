#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <map>

typedef std::map<std::string, std::string> CodeTemplateInstantiation;

//
// A variable within a template
class TemplateVariable
{
    public:
        std::string label;        // the label in the template dialog for this variable
        std::string defaultValue; // the default value
        std::string description;  // tooltip text
        std::string symbol;       // the symbol used in the body of the template definition
};

class TemplateFile
{
    public:
        std::string filename;  // name of the file to be created
        std::string body;      // body of the text to be inserted in the file
};

class CodeTemplate
{
public:
    std::string sourceFile;       // name of the file this template came from
    std::string sourcePath;       // path this template came from
    std::string name;             // name of the template, shows up in the finder
    std::string description;      // description of the template also shows up in the finder
    bool validForNewFile;         // true if this template can be used from File->New...
    bool validForCodeInsert;      // true if this template can be used from the editor
    std::vector<TemplateVariable> variables;  // list of template variables
    std::vector<TemplateFile> files;          // list of files to be generated (file mode)
    std::string body;             // body of the text to be inserted (code mode)

    CodeTemplate ();              // constructor
    bool LoadFromFile (std::string fileName); // load template contents from an XML or plaintext file
    //
    // substitute symbols in the source string with values from the instantiation struct
    std::string PerformSubstitutions(std::string &sourceString, CodeTemplateInstantiation subs);
    //
    // Get the number of files to be generated (file mode)
    int GetNumFiles();
    //
    // Get the filename and file contents with values substituted for the symbols (file mode)
    bool GetFilename (int index, std::string &filename, CodeTemplateInstantiation subs);
    bool GetFileBody (int index, std::string &body, CodeTemplateInstantiation subs);

    static std::vector<CodeTemplate> knownTemplates; // array of all known templates
    static bool LoadTemplates(bool force = false);

    friend std::ostream &operator<< (std::ostream &out, const CodeTemplate &data);
};

    extern CodeTemplate hTemplate;
extern CodeTemplate cppTemplate;
