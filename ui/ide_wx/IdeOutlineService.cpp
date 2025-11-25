
//
// Copyright (C) LTXC 2012  ALL RIGHTS RESERVED
//
// Module: IdeOutlineService.cpp
// Created: Oct 2, 2012
// Description:
//   Outline ImmediateMode support for TestTool

#ifndef IDEOUTLINEEDITOR_H
	#include "IdeOutlineEditor.h"
#endif

#ifndef IDEFRAME_H
#endif

#ifndef IDEDEBUGSERVICE_H
	#include "IdeDebugService.h"
#endif

#ifndef IDECOMPILESERVICE_H
#include "IdeCompileService.h"
#endif

#ifndef IDEFRAME_H
#endif

#ifndef  IDETRANSCRIPT_H 
#endif

#include <linux/version.h>

#include <wx/wfstream.h>
#include <wx/sstream.h>
#include <wx/msgdlg.h>
#include <sstream>
#include <fstream>
#include <boost/filesystem.hpp>

namespace bfs = boost::filesystem;

wxString ConvertFilePath(UTL_ImmediateMode * im,const wxString& originalString, bool convertToRelative);

namespace
{
	wxString exec(const wxString &cmd)
	{
		wxString result;
		FILE* pipe = popen((cmd + " 2>&1").c_str(), "r");
		if (!pipe)
		{
			result = wxString("Cannot pipe command: ") + cmd;
		}

		if(result.IsEmpty())
		{
			char buffer[128];
			while(!feof(pipe)) {
				if(fgets(buffer, 128, pipe) != NULL)
					result += buffer;
			}
			pclose(pipe);
		}

		return result;
	}
}


// Constructors & Destructor
IdeOutlineService::IdeOutlineService(IdeOutlineDocument *doc){
#if LINUX_VERSION_CODE == KERNEL_VERSION(2,6,9)
	m_compiler = "/usr/bin/g++4 ";
	m_linker = "/usr/bin/gcc4 -shared ";
#else
	m_compiler = "/usr/bin/g++ ";
	m_linker = "/usr/bin/g++ -shared -m64 ";
#endif
	m_preprocessor = "preprocessor ";

	m_buildPath = wxEmptyString;
	m_includePaths = wxEmptyString;
	m_libraryPaths = wxEmptyString;
	m_compilerOptions = wxEmptyString;
	m_libs = wxEmptyString;
	m_sourcePath = wxEmptyString;
	m_headerPath = wxEmptyString;
	m_outlineFile = wxEmptyString;
	m_outlineObjectName = wxEmptyString;
	m_compiledLibraryPath = wxEmptyString;
	m_callbackName = "UTL_ImmediateUnisonCallback";
	m_imFileName = wxEmptyString;

	m_oldMap.clear();
	m_externalIncludes.clear();
	m_externalLibraryDirs.clear();
	m_externalLibraryFlags.clear();
	m_appLibBuildDirs.clear();
	m_forceIncludePaths.clear();
	m_gccDefaultIncludePaths.clear();

	m_doc = doc;
	m_temporary = false;

	UTL_ImmediateMode *im = NULL;
	if(m_doc)
	{
		im = m_doc->GetObject();
	}

	if(im)
	{
		m_temporary = im->isTemporary();
		im->CreateImmediateFile(GenerateFileTepmlate());

		m_forceIncludePaths.insert(
			ConvertFilePath(im, "$CUSTOMER_DIR/unison/ltx/include/", false)
		);
	}

	wxString includesRaw = exec("echo | " + m_compiler + " -Wp,-v -x c++ - -fsyntax-only ");
	wxStringTokenizer tkz(includesRaw, "\r\n");
	bool startRecording = false;
	while(tkz.HasMoreTokens())
	{
		wxString line = tkz.GetNextToken().Trim().Trim(false);

		if(startRecording && line.StartsWith("/"))
		{
			m_gccDefaultIncludePaths.insert(line);
		}
		else if(line.StartsWith("#"))
		{
			startRecording = true;
		}
		else if(startRecording && line.StartsWith("End of search list"))
		{
			break;
		}
	}

	SetModified();
}

IdeOutlineService::~IdeOutlineService()
{
	std::string rmFileCmd = "rm -f "; // delete all files using rm command!
	std::string rmDirCmd = "rmdir "; // delete all files using rm command!

	rmFileCmd += m_sourcePath + " ";// cpp file
	rmFileCmd += m_headerPath + " ";// h file
	rmFileCmd += m_buildPath + m_immName + ".o ";// Obj file
	rmFileCmd += m_buildPath + m_immName + ".pre ";// Obj file
	rmFileCmd += m_buildPath + m_immName + ".ii ";// Obj file
	rmFileCmd += m_compiledLibraryPath + " ";//so file

	rmDirCmd += m_buildPath;

	exec(rmFileCmd);
	exec(rmDirCmd);
}

// Main interface functions
int IdeOutlineService::BuildLibrary(std::map< wxString, std::pair <wxString, wxString> > varMap, const wxString& filename)
{
	m_modified = IsModified(varMap);
	if(m_modified)
	{
		if(filename == wxEmptyString || !InitEnvironment(varMap, filename))
		{
			// Leave m_modified == true
			return 1;
		}

		SaveVarMap(varMap);
		m_modified = false;
	}

	return Compile();
}


bool IdeOutlineService::InitEnvironment(const std::map< wxString, std::pair <wxString, wxString> > &varMap, const wxString& filename)
{
	// Get STC Editor farm pointer
	wxAuiNotebook *farmEditor    = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
	// Get Outline Editor farm pointer
	wxAuiNotebook *farmImmediate = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_IMMEDIATEFARM);

	// outlineCode - code stored in outline (.imm) file, testCode - code stored in TestTool's cpp file.
	wxString testCode(""), outlineCode("");

	if(farmEditor != NULL)
	{
			wxString testFilename = filename;
			if( !wxFile::Exists(testFilename) )
			{
				return false;
			}
			wxFileInputStream fileStream(testFilename);
			wxStringOutputStream copyStream(&testCode);
			if(fileStream.IsOk())
			{
				fileStream.Read(copyStream);
			}
	}
	if(farmImmediate != NULL)
	{
		if(m_doc != NULL)
		{
			if( !wxFile::Exists(m_outlineFile) )
			{
				return false;
			}
			wxFileInputStream fileStream(m_outlineFile);
			wxStringOutputStream copyStream(&outlineCode);
			if(fileStream.IsOk())
			{
				fileStream.Read(copyStream);
			}
		}
	}

	if(testCode.IsEmpty() || outlineCode.IsEmpty())
	{
		return false;
	}

	/* Header File Structure UnisonContext.h
	---------------------------------------------------
		// Warning: Don't modify this file, it is auto generated.

		// --- Exported: headers ---
		#include <Unison.h>
		// -------


		// --- Exported: test local variables ---
		namespace
		{
			// Import test local variables
			IntS &var1 = *reinterpre_cast<IntS *>(0xXXXXXXXX);
			...
		}

		// ------
	---------------------------------------------------
	*/

	/* Immediate File Sample MySnippet.cpp
		#include "UnisonContext.h"
		// WARNING: Don't modify entry function name, it should be - ImmediateCode
		void ImmediateCode()
		{
			UnisonImportVariables();
			// Test Code...
			...
		}
	*/

	/* Source File Structure Immediate_SelfGenerated_123.cpp
	---------------------------------------------------
		// Warning: Don't modify this file, it is auto generated.
		namespace
		{
			[IMPORT IMM FILE CONTENT]

			void ImmediateInit()
			{
				// This function might be used for profiling, debugging...
				;
			}

			void ImmediateFinish()
			{
				// This function might be used for profiling, debugging...
				;
			}
		}

		extern "C" void ImmediateUnisonCallback()
		{
			ImmediateInit();
			OutlineCode();
			ImmediateFinish()
		}

	---------------------------------------------------
	*/

	wxString vars = ExtractVariables(varMap);
	// 155184 vkurkchi, this prevent IM code execution
	// Actually there is no harm when this string is empty
	//if(vars.IsEmpty())
	//{
		//return false;
	//}

	wxString headerSelf = 
				  "// Warning: Don't modify this file, it is auto generated.\n"
				  "\n"
				  "// --- Exported: headers ---\n" ;
	headerSelf += ExtractHeaders(testCode);
	headerSelf += "// -------\n"
				  "// --- Exported: test local variables ---\n"
				  "// Macros to import test local variables\n";
	headerSelf += vars;
	headerSelf += "\n";

	wxString sourceSelf =  outlineCode.c_str();
	sourceSelf += 
				  "// Warning: Don't modify this file, it is auto generated.\n";

	// We don't need header and source files right now, maybe in future:
	// #include " + "<UnisonContext.h>" + "\n"
	sourceSelf += 
				  "namespace\n"
				  "{\n";
	sourceSelf +=
					  "\tvoid ImmediateInit()\t"
					  "\t{\n"
						  "\t\t// This function might be used for profiling, debugging...\n"
						  "\t\t;\n"
					  "\t}\n"
					  "\tvoid ImmediateFinish()\t"
					  "\t{\n"
						  "\t\t// This function might be used for profiling, debugging...\n"
						  "\t\t;\n"
					  "\t}\n"
				  "}\n"
				  "\n"
				  "extern \"C\" void " + m_callbackName + "()\n"
				  "{\n"
					  "\tImmediateInit();\n"
					  "\tImmediateUnisonCallback();\n"
					  "\tImmediateFinish();\n"
				  "}\n\n";

	mode_t mask = umask(0);
	if(!wxFileName::Mkdir(m_buildPath, 0777, wxPATH_MKDIR_FULL))
	{
		return false;
	}

	std::ofstream headerStream(m_headerPath.c_str(), std::ios_base::out | std::ios_base::trunc);
	if(!headerStream.is_open())
	{
		return false;
	}

	headerStream << headerSelf.c_str();
	headerStream.close();

	std::ofstream srcStream(m_sourcePath.c_str(), std::ios_base::out | std::ios_base::trunc);
	if(!srcStream.is_open())
	{
		return false;
	}

	srcStream << sourceSelf.c_str();
	srcStream.close();
	umask(mask);

	return true;
}

bool IdeOutlineService::SyncWithDoc()
{
	SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(m_doc && UnisonCanAccessSharedMemory() && tryShmLock)
	{
		UTL_ImmediateMode *im = m_doc->GetObject();
		if(!im)
		{
			return false;
		}

		int target_pid = -1; // get ghost_pid from testprog
		target_pid = EV_CURTP->ghost_pid;  // get utlrt pid from shared memory
		m_buildPath = m_doc->GetBuildPath();
		m_buildPath = m_buildPath.Trim(false).Trim(true);
		m_buildPath = ConvertFilePath(im, m_buildPath, false);
		m_buildPath += (m_buildPath.EndsWith("/")) ? "" : "/";
		m_buildPath += wxString::Format("libImm_pid_%d/", target_pid);

		m_immName = "libImm";
		m_sourcePath = m_buildPath + m_immName + ".cpp";
		m_headerPath = m_buildPath + "UnisonContext.h";
		m_compiledLibraryPath = m_buildPath + m_immName + "Mode.so";

		// holds all include paths
		std::set< wxString > includePaths;
		m_doc->GetIncludePaths(includePaths);
		// Add external include paths here
		includePaths.insert(m_externalIncludes.begin(), m_externalIncludes.end());

		if(includePaths != m_allIncludePaths)
		{
			// Config changed, this need to be tracked for ExtractHeaders function
			SetModified();
			m_allIncludePaths.clear();
			m_allIncludePaths.insert(includePaths.begin(), includePaths.end());
			m_allIncludePaths.insert(m_forceIncludePaths.begin(), m_forceIncludePaths.end());
		}

		// m_includePaths is handled in ExtractHeaders function

		std::set<wxString> libPaths;
		m_doc->GetLibraryPaths(libPaths);
		// Add external library paths here
		libPaths.insert(m_externalLibraryDirs.begin(),
						m_externalLibraryDirs.end());
		// Add app lib paths here
		libPaths.insert(m_appLibBuildDirs.begin(),
						m_appLibBuildDirs.end());

		m_libraryPaths = " ";
		for(std::set< wxString >::const_iterator cit = libPaths.begin();
			cit != libPaths.end();
			++cit)
		{
			m_libraryPaths += "-L" + *cit + " ";
		}

		std::set<wxString> linkerFlags;
		m_doc->GetLinkerFlags(linkerFlags);
		// Add external linker flags here
		linkerFlags.insert(	m_externalLibraryFlags.begin(),
							m_externalLibraryFlags.end());

		m_libs = " ";
		for(std::set< wxString >::const_iterator cit = linkerFlags.begin();
			cit != linkerFlags.end();
			++cit)
		{
			m_libs += *cit + " ";
		}

		std::set<wxString> compilerFlags;
		m_doc->GetCompilerFlags(compilerFlags);

		m_compilerOptions = " ";
		for(std::set< wxString >::const_iterator cit = compilerFlags.begin();
			cit != compilerFlags.end();
			++cit)
		{
			m_compilerOptions += *cit + " ";
		}
		m_compilerOptions += " -fPIC -c ";

		return true;
	}
	return false;
}

void IdeOutlineService::SetOutlineFilePath(const wxString &path)
{
	m_outlineFile = path;
}

void IdeOutlineService::SetOutlineObjectName(const wxString &name)
{
	m_outlineObjectName = name;
}

void IdeOutlineService::SetModified()
{
	m_modified = true;
}

const wxString& IdeOutlineService::GetFullBuildPath()
{
	return m_compiledLibraryPath;
}

const wxString& IdeOutlineService::GetCallbackName()
{
	return m_callbackName;
}

void IdeOutlineService::ClearExternalIncludes()
{
	m_externalIncludes.clear();
}

void IdeOutlineService::AddExternalIncludeDir(const wxString &dir)
{
	if(dir != wxEmptyString)
	{
		m_externalIncludes.insert(dir);
	}
}

void IdeOutlineService::ClearExternalLibraryFlags()
{
	m_externalLibraryFlags.clear();
}

void IdeOutlineService::AddExternalLibraryFlag(const wxString &dir)
{
	if(dir != wxEmptyString)
	{
		m_externalLibraryFlags.insert(dir);
	}
}

void IdeOutlineService::ClearExternalLibraryDirs()
{
	m_externalLibraryDirs.clear();
}

void IdeOutlineService::AddExternalLibraryDir(const wxString &dir)
{
	if(dir != wxEmptyString)
	{
		m_externalLibraryDirs.insert(dir);
	}
}

void IdeOutlineService::ClearAppLibBuildDirs()
{
	m_appLibBuildDirs.clear();
}

void IdeOutlineService::AddAppLibBuildDir(const wxString &dir)
{
	if(dir != wxEmptyString)
	{
		m_appLibBuildDirs.insert(dir);
	}
}

wxString IdeOutlineService::ExtractHeaders(const wxString &testCode)
{
	std::map< wxString, wxString > filesInPaths;
	// Iterate throgh all include directories and get list of all files in directories
	for(std::set< wxString >::const_iterator cit = m_allIncludePaths.begin();
			cit != m_allIncludePaths.end();
			++cit)
	{
		wxString dir = *cit;
		wxArrayString files;
		wxDir::GetAllFiles(dir, &files, wxEmptyString, wxDIR_FILES);
		for(unsigned int idx = 0; idx < files.GetCount(); idx++)
		{
			filesInPaths.insert(std::pair<wxString, wxString>(wxFileName(files[idx]).GetFullName(), dir)); // store <filename, path>
		}
	}

	std::set<wxString> filteredIncludePaths;
	filteredIncludePaths.insert(m_buildPath);
	filteredIncludePaths.insert(m_forceIncludePaths.begin(), m_forceIncludePaths.end());

	wxStringTokenizer tkz(testCode, "\t\r\n");
	// Parse outlineCode and find all #if*s, #endifs, #defines and #includes
	wxString output("");
	bool prevLineIsNotFinished = false;
	while(tkz.HasMoreTokens())
	{
		wxString line = tkz.GetNextToken();
		// Remove white spaces
		line.Trim();
		line.Trim(true);
		line += "\n";
		if(line.compare(0, 8, "#include") == 0)
		{
			wxString file = line.After('<').BeforeLast('>');
			if(file.IsEmpty())
			{
				file = line.After('"').BeforeLast('"');
			}

			file = file.Trim().Trim(false);
			if(!file.IsEmpty())
			{
				std::map< wxString, wxString >::iterator findResult = filesInPaths.find(file);

				// This search should be fast enough!
				if(findResult != filesInPaths.end())
				{
					output += line;
					filteredIncludePaths.insert(findResult->second);
				}
				else
				{
					wxString subdir = wxEmptyString;
					if(file.Find('/', true) != wxNOT_FOUND)
					{
						subdir = file.BeforeLast('/');
						file = file.AfterLast('/');
					}
					// Not found in Unison Include paths
					// Look in g++ standart paths
					for(std::set< wxString >::iterator it = m_gccDefaultIncludePaths.begin();
							it != m_gccDefaultIncludePaths.end();
							it++)
					{
						wxString dir = wxString(*it).Trim().Trim(false);
						if(!subdir.IsEmpty())
						{
							if(!dir.EndsWith("/"))
								dir += "/";
							dir += subdir;
						}
						wxString ret = wxDir::FindFirst(dir, file, wxDIR_FILES);
						if(ret != wxEmptyString)
						{
							output += line;
						}
					}
				}
			}
		}
		else if(line.compare(0, 6, "#undef") == 0)
		{
			output += line;
		}
		else if(line.compare(0, 7, "#define") == 0)
		{
			output += line;
			prevLineIsNotFinished = line.EndsWith("\\");
		}
		else if(line.compare(0, 7, "typedef") == 0)
		{
			output += line;
			prevLineIsNotFinished = line.EndsWith("\\");
		}
		else if(prevLineIsNotFinished)
		{
			// Previous line was not finished!
			output += line;
			prevLineIsNotFinished = line.EndsWith("\\");
		}
	}

	m_includePaths = "";
	for(std::set<wxString>::const_iterator cit = filteredIncludePaths.begin();
		cit != filteredIncludePaths.end();
		++cit)
	{
		m_includePaths += "-I" + *cit + " ";
	}

	return output;
}

wxString IdeOutlineService::ExtractVariables(const std::map< wxString, std::pair <wxString, wxString> > & varMap)
{
	wxString varCode = "";
	// Create iterator to variable map
	std::map<wxString, std::pair <wxString, wxString> >::const_iterator it;
	for(it = varMap.begin(); it != varMap.end(); it++)
	{
		wxString varName = it->first; // For example MyVar
		wxString varType = it->second.first; // For example IntS
		wxString varAddr = it->second.second; // For example 0x00112233
		// It should be like this: \tIntS &MyVar = *reinterpret_cast<IntS*>(0x00112233);\n
		// Skip unknown variablesm, gcc magic variables and this pointer
		if (varType.find("UNKNOWN") != wxString::npos ||
			varName.Cmp("this") == 0 ||
			varName.Cmp("__func__") == 0 ||
			varName.Cmp("__FUNCTION__") == 0 ||
			varName.Cmp("__PRETTY_FUNCTION__") == 0)
		{
			// TODO: Add some reporting here!
			continue;
		}
		size_t arrayStartIndex = varType.find("[");
		if(arrayStartIndex != wxString::npos)
		{
			// It  is array!
			varType = varType.substr(0, arrayStartIndex);
			varCode += " " + varType + "*" + varName + " = " + "reinterpret_cast<" + varType + "*>(" + varAddr + ");";
		}
		else if(varType.EndsWith("&"))
		{
			// It is reference!
			varType = varType.BeforeFirst('&');
			varCode += " " + varType + " &" + varName + " = " + "*reinterpret_cast<" + varType + "*>(" + varAddr + ");";
		}
		else		
		{
			// It is regular variable!
			varCode += " " + varType + " &" + varName + " = " + "*reinterpret_cast<" + varType + "*>(" + varAddr + ");";
		}
		
	}
	// 155184 vkurkchi, In case when varCode is empty we need ImportUnisonVariables() macros!
	//if(!varCode.IsEmpty())
	{
		varCode = "#define ImportUnisonVariables() " + varCode;
	}
	return varCode;
}

// Generate Outline File Template
std::string IdeOutlineService::GenerateFileTepmlate()
{
	return std::string( "#include <UnisonContext.h>\n"
				 "\n"
				 "void ImmediateUnisonCallback()\n"
				 "{\n"
				 "\tImportUnisonVariables();\n"
				 "\t// Type your code here\n"
				 "\n"
				 "\t\n"
				 "}\n");
}

void IdeOutlineService::SaveVarMap(const std::map< wxString, std::pair <wxString, wxString> > &varMap)
{
	m_oldMap.clear();
	std::map<wxString, std::pair <wxString, wxString> >::const_iterator it;
	for(it = varMap.begin(); it != varMap.end(); it++)
	{
		m_oldMap[it->first] = std::pair<wxString, wxString>(it->second.first, it->second.second);
	}
}

bool IdeOutlineService::IsVarMapModified(const std::map< wxString, std::pair <wxString, wxString> > &varMap)
{
	if(varMap.size() != m_oldMap.size())
		return true;

	std::map<wxString, std::pair <wxString, wxString> >::const_iterator it;
	for(it = varMap.begin(); it != varMap.end(); it++)
	{
		wxString varName = it->first;

		std::pair <wxString, wxString> pr = m_oldMap[varName];
		if( ! pr.first.IsSameAs(it->second.first) ||
			! pr.second.IsSameAs(it->second.second) )
			return true;
	}

	return false;
}

bool IdeOutlineService::IsModified(const std::map< wxString, std::pair <wxString, wxString> > &varMap)
{
	bool sourceFileExist = wxFile::Exists(m_sourcePath);
	bool headerFileExist = wxFile::Exists(m_headerPath);

	return (m_modified || !sourceFileExist || !headerFileExist || IsVarMapModified(varMap));
}

// Utilities
// Compile&Run process

int IdeOutlineService::Compile()
{
	wxString objectPath = m_buildPath + m_immName + ".o ";

	wxString preFilePath = m_buildPath + m_immName + ".pre ";
	wxString iiFilePath = m_buildPath + m_immName + ".ii ";
	wxString midFilePath = "/dev/null ";

	// shell commands
	wxString removeOld = "rm -f " + objectPath + preFilePath + iiFilePath + m_compiledLibraryPath;

	wxString preprocessSubCmd1 = m_compiler + "-E " + m_compilerOptions +
						     m_includePaths +
						     m_sourcePath + " > " + preFilePath;

	wxString preprocessSubCmd2 = m_preprocessor + preFilePath + iiFilePath + midFilePath;

	wxString compileSubCmd = m_compiler + m_compilerOptions +
						   m_includePaths +
						   "-o " + objectPath + "-c " + iiFilePath;

	wxString linkCmd = m_linker + m_libraryPaths + m_libs + objectPath + "-o " + m_compiledLibraryPath;
	wxString compileCmd = preprocessSubCmd1 + "\n" + preprocessSubCmd2 + "\n" + compileSubCmd + "\n";
	bool passed = true;

	// Open/Create Compile Output window
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	IdeCompileDocument *compileme = (IdeCompileDocument *)frame->GetDocManager()->FindDocument("Compile", ewDOCVIEW_SERVICE );
	if(compileme == NULL) // create and initialize the service
	{
		if(frame)
		{
			compileme = (IdeCompileDocument *) frame->GetDocManager()->CreateService( "Compile", wxDOC_SILENT, 0 );
			compileme->SetFrame( frame ); 
		}
	}
	// Access to Compile view and Editor
	IdeCompileView *viewx = NULL;
	IdeTranscript * editor = NULL;
	if(compileme) // create and initialize the service
	{
		// Error Out!
		viewx = (IdeCompileView*)compileme->GetFirstView();
		if(viewx)
		{
			editor = viewx->GetEditor();
		}
	}

	if(viewx)
	{
		viewx->ChangeAuiTitle("Compiling Immediate");
		IdeTranscript * editor = viewx->GetEditor();
		if(editor)
		{
			editor->ClearList();
			editor->OnAppendItemText ("Starting Outline Code Compile...", true);
		}
	}
	passed = ExecCmd(removeOld, editor);

	// Don't proceed if prev. commaand failed!
	if(passed)
	{
		passed = ExecCmd(compileCmd, editor);
	}

	// Don't proceed if prev. commaand failed!
	if(passed)
	{
		passed = ExecCmd(linkCmd, editor);
	}

	// One of the commands failed!
	if(!passed)
	{
		if(viewx != NULL)
		{
			UTL_ImmediateMode *im = m_doc->GetObject();
			wxString imName = wxEmptyString;
			if(im != NULL)
			{
				SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
				if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
				{
					imName = im->GetName();
				}
			}

			viewx->ChangeAuiTitle("Immediate Failed : " + m_outlineObjectName);
			return 1;
		}
	}
	else
	{
		if(viewx)
		{
			viewx->ChangeAuiTitle("Immediate Done");
			if(editor != NULL)
			{
				editor->OnAppendItemText ("Outline Code Compiled", true);
			}
		}
	}

	return 0;
}

bool IdeOutlineService::ExecCmd(const wxString &cmd, IdeTranscript *editor)
{
	bool status = (editor != NULL);

	if(status)
	{
		// User should know wwich command is executing right now
		wxStringTokenizer tkz(cmd, "\r\n;", wxTOKEN_RET_EMPTY);
		while(tkz.HasMoreTokens())
		{
			wxString subCmd;
			subCmd = tkz.GetNextToken();
			editor->OnAppendItemText (subCmd, true);
			wxString ret = exec(subCmd);

			// Error is returned in stat
			if(!ret.IsEmpty())
			{
				editor->OnAppendItemText (ret, false);
				status = false;
				break;
			}
		}
	}

	return status;
}

void IdeOutlineService::CreateContextHeader()
{
    // create UnisonContext.h if not exists
	std::string file = m_headerPath.ToAscii();
	if (!bfs::exists(file))
	{
		std::ofstream strm(file);
		strm << "#include \"Unison.h\"\n";
	}
}