#include <CodeTemplates.h>
#include <iostream>
#include <fstream>
#include <sstream>
// Not using them in this file and they conflict with GTK, glib, etc
#define QT_NO_SIGNALS_SLOTS_KEYWORDS
#include "QtXml/qdom.h"
#include "QtCore/qfile.h" 
#include <wx/dir.h>
#include <wx/utils.h>
#include <wx/log.h>
#include <IdeFrame.h>
#include <TestProg.hxx>
using namespace std;
const string templateExt = ".template";
CodeTemplate hTemplate;
CodeTemplate cppTemplate;

//
// Helper class. I just did this because I didn't want QDomElement to show up in the
// header file.
class TemplateVariableLoad : public TemplateVariable
{
public:
    TemplateVariableLoad (QDomElement element)
    {
        if (element.tagName() != "variable")
             return;
         for (QDomElement templateField = element.firstChildElement(); !templateField.isNull(); templateField = templateField.nextSiblingElement())
          {
             if (templateField.tagName() == "label")
                  label = templateField.text().toStdString();
             else if (templateField.tagName() == "defaultValue")
                  defaultValue = templateField.text().toStdString();
             else if (templateField.tagName() == "description")
                  description = templateField.text().toStdString();
             else if (templateField.tagName() == "symbol")
                  symbol = templateField.text().toStdString();
             else
             {
                 ostringstream errMsg;
                 errMsg << "CodeTemplate::TemplateVariable unknown tagName=" << templateField.tagName().toStdString() << endl;
                 wxLogError (errMsg.str().c_str());
             }
         }
    }
};

//
// Helper class. I just did this because I didn't want QDomElement to show up in the
// header file.
class TemplateFileLoad : public TemplateFile
{
public:
    TemplateFileLoad (QDomElement &element)
    {
        if (element.tagName() != "file")
            return;
        for (QDomElement templateField = element.firstChildElement(); !templateField.isNull(); templateField = templateField.nextSiblingElement())
        {
            if (templateField.tagName() == "filename")
                filename = templateField.text().toStdString();
            else if (templateField.tagName() == "body")
                body = templateField.text().toStdString();
            else
            {
                ostringstream errMsg;
                errMsg << "CodeTemplate::TemplateFile unknown tagName=" << templateField.tagName().toStdString() << endl;
                wxLogError (errMsg.str().c_str());
            }
        }
    }
};


vector<CodeTemplate> CodeTemplate::knownTemplates;

CodeTemplate::CodeTemplate() : validForNewFile(false), validForCodeInsert(false)
{
}


//
// Helper function, search out the symbols to substitute within the sourceString and replace them
// with the appropriate values from the instantiation struct
std::string CodeTemplate::PerformSubstitutions(std::string &sourceString, CodeTemplateInstantiation subs)
{
    std::string rval = sourceString;
    for (std::vector<TemplateVariable>::iterator variableIter = variables.begin(); 
          variableIter != variables.end(); variableIter++)
    {
        if (variableIter->symbol.size() == 0 || subs.count (variableIter->label) == 0)
            continue;

        std::string replaceString = subs[variableIter->label];
        std::string searchString = "${" + variableIter->symbol + "}";
        size_t found;
        while ((found = rval.find (searchString)) != string::npos )
            rval.replace (found, searchString.size(), replaceString);
    }
    return rval;
}

//
// Populate the CodeTemplate class from the file
bool CodeTemplate::LoadFromFile (std::string fileName)
{
    bool rval = true;
    if (!fileName.empty()) {
        QDomDocument doc;
        QFile file(fileName.c_str());
        sourceFile = fileName;
        if (file.open(QFile::ReadOnly|QFile::Text) == true) {
            doc.setContent(&file);
            QDomElement root = doc.documentElement();
            if (root.tagName() == "template")
            {
                for (QDomElement templateField = root.firstChildElement(); !templateField.isNull(); 
                      templateField = templateField.nextSiblingElement())
                {
                    if (templateField.tagName() == "name")
                        name = templateField.text().toStdString();
                    else if (templateField.tagName() == "description")
                        description = templateField.text().toStdString();
                    else if (templateField.tagName() == "body")
                    {
                        body = templateField.text().toStdString();
                        if (body.size() > 0)
                            validForCodeInsert = true;
                    }
                    else if (templateField.tagName() == "variable")
                        variables.push_back(TemplateVariableLoad(templateField));
                    else if (templateField.tagName() == "file")
                    {
                        files.push_back (TemplateFileLoad(templateField));
                        validForNewFile = true;
                    }
                    else
                    {
                        ostringstream errMsg;
                        errMsg << "CodeTemplate::Load unknown tagName=" << templateField.tagName().toStdString() << endl;
                        wxLogError (errMsg.str().c_str());
                    }
                }
                file.close();
            }
            else
            {
                // this is not a template XML file, treat it
                 // just as a text file to be loaded.
                 file.close();
                 ifstream infile (fileName.c_str());
                 infile >> body;
                 size_t pos = fileName.find(templateExt);
                 name = (pos == string::npos) ? fileName : fileName.substr (0, pos);
                 validForCodeInsert = (body.size() > 0);
            }
        }
        else
        {
            ostringstream errMsg;
            errMsg << "CodeTemplate::Load could not open " << fileName.c_str();
            wxLogError (errMsg.str().c_str());
            rval = false;
        }
    }
    return rval;
}

//
// Get the number of files instantiated by this template
int CodeTemplate::GetNumFiles()
{
    return files.size();
}

//
// Get the info for a template file with variable substitutions done
bool CodeTemplate::GetFilename (int index, std::string &filename, CodeTemplateInstantiation subs)
{
    if (index >= files.size() || index < 0)
        return false;

    filename = PerformSubstitutions(files[index].filename, subs);
    return true;
}

//
// Get the info for a template file with variable substitutions done
bool CodeTemplate::GetFileBody (int index, std::string &body, CodeTemplateInstantiation subs)
{
    if (index >= files.size() || index < 0)
        return false;

    body = PerformSubstitutions(files[index].body, subs);
    return true;
}


std::ostream &operator<< (ostream &out, const CodeTemplate &data)
{
    out << "Source file=" << data.sourcePath << "/" << data.sourceFile << endl;
    out << "Name=" << data.name << ", Desc=" << data.description << (data.validForNewFile ? " NewFileType" : "") 
        << (data.validForCodeInsert ? " CodeInsertType" : "");
    out << endl << "Variables:" << endl;
    for (vector<TemplateVariable>::const_iterator varIter = data.variables.begin(); varIter != data.variables.end(); varIter++)
        out << "Label=" << varIter->label << ", Desc=" << varIter->description << ", default=" << varIter->defaultValue << ", symbol=" << varIter->symbol << endl;
    for (vector<TemplateFile>::const_iterator fileIter = data.files.begin(); fileIter != data.files.end(); fileIter++)
        out << "File: " << fileIter->filename << " Body:" << fileIter->body << endl;
    out << "template body:" << data.body << endl;
    return out;
}


bool CodeTemplate::LoadTemplates(bool force)
{
    if (force)
        knownTemplates.clear();

    if (knownTemplates.size())   // if the known templates list is not empty, the
        return true;             //   templates have already been loaded

    UTL_ApplLibSearchPath* searchPath = EV_CURTP->getSearchPath();
    int numPaths = searchPath->getNumLoadedPaths();
    for (int ii = 0; ii < numPaths; ii++)
    {
        wxString path = expandingPath(searchPath->getLoadedPath(ii)).getString();
        if (!wxDir::Exists(path))
            continue;
        wxDir dir(path);
        if (!dir.IsOpened())
            continue;
        wxString filename;
        wxString specification = wxString("*") + templateExt.c_str();
        bool cont = dir.GetFirst (&filename, specification, wxDIR_FILES);
        while (cont)
        {
            CodeTemplate newTmpl;
            newTmpl.sourcePath = path;
            wxString fullpath = wxString(path) + "/" + filename.c_str();
            if (newTmpl.LoadFromFile (fullpath.c_str()))
                knownTemplates.push_back(newTmpl);
            cont = dir.GetNext (&filename);
        }
    }
    // initialize built-in templates
    TemplateFile hFile, cppFile;
    hFile.filename = "newfile.h";
    hTemplate.files.push_back (hFile);
    cppFile.filename = "newfile.cpp";
    cppTemplate.files.push_back(cppFile);
    return true;
}

