//
// Copyright (C) LTXC 2012  ALL RIGHTS RESERVED
//
// Module: IdeOutlineService.h
// Created: Oct 2, 2012
// Description:
//   Outline ImmediateMode support for TestTool

#ifndef IDEOUTLINEIMMEDIATE_H
#define IDEOUTLINEIMMEDIATE_H

#include <string>
#include <iostream>
#include <map>
#include <set>

#include <IdeTranscript.h>

#include <dlfcn.h>
#include <wx/string.h>

class IdeOutlineDocument;

class IdeOutlineService{
public:
	IdeOutlineService(IdeOutlineDocument *doc);
	~IdeOutlineService();

// Interface
public:
	/* Main interface functions */
	// Outline Execution Control
	int BuildLibrary(std::map< wxString, std::pair <wxString, wxString> >, const wxString &filename);

	// waiting for map <Name, <Type, Address> >
	bool InitEnvironment(const std::map< wxString, std::pair <wxString, wxString> > &varMap, const wxString& filename);
	bool SyncWithDoc();
	void SetOutlineFilePath(const wxString &path);
	void SetOutlineObjectName(const wxString &name);
	void SetModified();

	const wxString& GetFullBuildPath();
	const wxString& GetCallbackName();

	void ClearExternalIncludes();
	void AddExternalIncludeDir(const wxString &dir);

	void ClearExternalLibraryFlags();
	void AddExternalLibraryFlag(const wxString &flag);

	void ClearExternalLibraryDirs();
	void AddExternalLibraryDir(const wxString &dir);

	void ClearAppLibBuildDirs();
	void AddAppLibBuildDir(const wxString &dir);

    void CreateContextHeader();

// Utilities
private:
	//Generatie functions
	wxString ExtractHeaders(const wxString &outlineCode);// Extract includes from test program
	wxString ExtractVariables(const std::map< wxString, std::pair <wxString, wxString> > &varMap);// Extract variables to temp header
	std::string GenerateFileTepmlate();
	void SaveVarMap(const std::map< wxString, std::pair <wxString, wxString> > &varMap);
	bool IsVarMapModified(const std::map< wxString, std::pair <wxString, wxString> > &varMap);
	bool IsModified(const std::map< wxString, std::pair <wxString, wxString> > &varMap);

	int Compile();
	bool ExecCmd(const wxString &cmd, IdeTranscript *editor);

private:
	wxString m_compiler;
	wxString m_preprocessor;
	wxString m_linker;
	wxString m_buildPath;
	wxString m_includePaths;
	wxString m_libraryPaths;
	wxString m_compilerOptions;
	wxString m_libs;
	wxString m_immName;
	wxString m_sourcePath;
	wxString m_headerPath;
	wxString m_outlineFile;
	wxString m_outlineObjectName;
	wxString m_compiledLibraryPath;
	wxString m_callbackName;
	wxString m_imFileName;
	bool m_modified;
	bool m_temporary;
	std::map< wxString, std::pair <wxString, wxString> > m_oldMap;

	// Internal includes
	std::set< wxString > m_gccDefaultIncludePaths;
	std::set< wxString > m_forceIncludePaths;

	// Document data
	std::set< wxString > m_allIncludePaths;

	// External data
	std::set< wxString > m_externalIncludes;
	std::set< wxString > m_externalLibraryDirs;
	std::set< wxString > m_externalLibraryFlags;
	std::set< wxString > m_appLibBuildDirs;

	IdeOutlineDocument *m_doc;
};

#endif //IDEOUTLINEIMMEDIATE_H

