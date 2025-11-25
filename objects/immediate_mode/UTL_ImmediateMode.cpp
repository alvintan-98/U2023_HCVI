////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include <sys/stat.h>
#include <sstream>
#include <map>
#include <queue>
#include <set>
#include <filestuff.h>
#include <TestProg.hxx>

#include <UTL_ImmediateMode.h>
#include "DLLFileStatus.hxx"
#include <fstream>
#include <errno.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/types.h>

//------------------------------------------------------------------------------
UTL_ImmediateMode::UTL_ImmediateMode()
   : BaseSymbol(EV_IMM_MODE),
   m_includePaths(BASE_SYMBOL_SHMINFO),
   m_linkerPaths(BASE_SYMBOL_SHMINFO),
   m_compilerFlags(BASE_SYMBOL_SHMINFO),
   m_linkerFlags(BASE_SYMBOL_SHMINFO),
   m_temporary(false)
{}

//------------------------------------------------------------------------------
UTL_ImmediateMode::UTL_ImmediateMode(const char* name)
   : BaseSymbol(name, EV_IMM_MODE),
   m_includePaths(BASE_SYMBOL_SHMINFO),
   m_linkerPaths(BASE_SYMBOL_SHMINFO),
   m_compilerFlags(BASE_SYMBOL_SHMINFO),
   m_linkerFlags(BASE_SYMBOL_SHMINFO),
   m_temporary(false)
{}

//------------------------------------------------------------------------------
UTL_ImmediateMode::~UTL_ImmediateMode()
{
	if(isTemporary())
	{
		RemoveImmediateFile();
	}
}

namespace
{
	bool IsFileExist(const char* fileName)
	{
		bool ret = false;
		if(fileName != NULL)
		{
			std::ifstream fl(fileName);
			ret = fl.good();
			fl.close();
		}

		return ret;
	}

	int MakeDir(const char *path, mode_t mode)
	{
		char *pp, *sp;
		int status = 0;
		char *copypath = strdup(path);

		pp = copypath;

		while(status == 0 && (sp = strchr(pp, '/')) != 0)
		{
			if(sp != pp)
			{
				*sp = '\0';
				struct stat st;
				if(stat(copypath, &st) != 0)
				{
					if(mkdir(copypath, mode) != 0 && errno != EEXIST)
					{
						status = -1;
					}
				}
				else if(!S_ISDIR(st.st_mode))
				{
					status = -1;
				}
				*sp = '/';
			}
			pp = sp + 1;
		}

		if(status == 0)
		{
			struct stat st;
			if(stat(copypath, &st) != 0)
			{
				if(mkdir(copypath, mode) != 0 && errno != EEXIST)
				{
					status = -1;
				}
			}
			else if(!S_ISDIR(st.st_mode))
			{
				status = -1;
			}
		}

		free(copypath);

		return status;
	}

	std::string ExecuteCommand(const std::string &cmd)
	{
		FILE* pipe = popen((cmd + " 2>&1").c_str(), "r");
		if (!pipe)
			return std::string("Cannot pipe command: ") + cmd;

		char buffer[128];
		std::string result = "";
		while(!feof(pipe)) {
			if(fgets(buffer, 128, pipe) != NULL)
				result += buffer;
		}
		pclose(pipe);
		return result;
	}

}

// --- Include Paths manipulation interface ---
//------------------------------------------------------------------------------
bool UTL_ImmediateMode::addIncludePath( const char* path, bool addDuplicate )
{
    if(path == NULL && *path == '\0')
        return false;

    if(!addDuplicate)
    {
        for (int i = 0; i < m_includePaths.LargestDefined() + 1; i++)
        {
            if(strcmp(m_includePaths[i], path) == 0)
                return true;
        }
    }
    m_includePaths.Submit(m_includePaths.LargestDefined() + 1, path);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::removeIncludePath( unsigned index )
{
    m_includePaths.Squeeze( index );
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::insertIncludePath( unsigned    index,
                                                const char* path )
{
    if(path && *path)
    {
        m_includePaths.Submit(index, path);
        return true;
    }

    return false;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::replaceIncludePath( unsigned    index,
                                                 const char* path )
{
    if(path == NULL && *path == '\0')
        return false;

    if(index > m_includePaths.LargestDefined() || index < 0)
        return false;

    m_includePaths.Submit(index, path);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::moveIncludePath( unsigned from,
                                              unsigned num,
                                              unsigned to )
{
    if(from > m_includePaths.LargestDefined())
        return false;

    for(unsigned idx = 0; idx < num; idx++)
    {
        unsigned tmp_from = from + idx, tmp_to = to + idx;
        std::string tmp (m_includePaths[tmp_to]);
        m_includePaths.Submit(tmp_to, m_includePaths[tmp_from]);
        m_includePaths.Clear(tmp_from);
        m_includePaths.Submit(tmp_from, tmp.c_str());
    }

    return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ImmediateMode::clearIncludePaths( void )
{
    for (int i = 0; i < m_includePaths.LargestDefined() + 1; i++)
    {
        m_includePaths.Clear(i);
    }
    return true;
}

//------------------------------------------------------------------------------
unsigned UTL_ImmediateMode::getNumIncludePaths( void ) const
{
    return m_includePaths.LargestDefined() + 1;
}

//------------------------------------------------------------------------------
const char* UTL_ImmediateMode::getIncludePath( unsigned index ) const
{
    return m_includePaths[index];
}

// --- END: Include Paths manipulation interface ---

// --- Linker Paths manipulation interface ---
//------------------------------------------------------------------------------
bool UTL_ImmediateMode::addLinkerPath( const char* path, bool addDuplicate )
{
    if(path == NULL && *path == '\0')
        return false;

    if(!addDuplicate)
    {
        for (int i = 0; i < m_linkerPaths.LargestDefined() + 1; i++)
        {
            if(strcmp(m_linkerPaths[i], path) == 0)
                return true;
        }
    }
    m_linkerPaths.Submit(m_linkerPaths.LargestDefined() + 1, path);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::removeLinkerPath( unsigned index )
{
    m_linkerPaths.Squeeze( index );
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::insertLinkerPath( unsigned    index,
                                                const char* path )
{
    if(path == NULL && *path == '\0')
        return false;

    m_linkerPaths.Submit(index, path);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::replaceLinkerPath( unsigned    index,
                                                 const char* path )
{
    if(path == NULL && *path == '\0')
        return false;

    if(index > m_linkerPaths.LargestDefined() || index < 0)
        return false;

    m_linkerPaths.Submit(index, path);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::moveLinkerPath( unsigned from,
                                              unsigned num,
                                              unsigned to )
{
    if(from > m_linkerPaths.LargestDefined())
        return false;

    for(unsigned idx = 0; idx < num; idx++)
    {
        unsigned tmp_from = from + idx, tmp_to = to + idx;
        std::string tmp (m_linkerPaths[tmp_to]);
        m_linkerPaths.Submit(tmp_to, m_linkerPaths[tmp_from]);
        m_linkerPaths.Clear(tmp_from);
        m_linkerPaths.Submit(tmp_from, tmp.c_str());
    }

    return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ImmediateMode::clearLinkerPaths( void )
{
    for (int i = 0; i < m_linkerPaths.LargestDefined() + 1; i++)
    {
        m_linkerPaths.Clear(i);
    }
    return true;
}

//------------------------------------------------------------------------------
unsigned UTL_ImmediateMode::getNumLinkerPaths( void ) const
{
    return m_linkerPaths.LargestDefined() + 1;
}

//------------------------------------------------------------------------------
const char* UTL_ImmediateMode::getLinkerPath( unsigned index ) const
{
    return m_linkerPaths[index];
}

// --- END: Linker Paths manipulation interface ---

// --- Linker Flag manipulation interface ---
//------------------------------------------------------------------------------
bool UTL_ImmediateMode::addLinkerFlag( const char* flag)
{
    if(flag == NULL && *flag == '\0')
        return false;

    for (int i = 0; i < m_linkerFlags.LargestDefined() + 1; i++)
    {
        if(strcmp(m_linkerFlags[i], flag) == 0)
            return true;
    }

    m_linkerFlags.Submit(m_linkerFlags.LargestDefined() + 1, flag);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::removeLinkerFlag( unsigned index )
{
    m_linkerFlags.Squeeze( index );
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::insertLinkerFlag( unsigned    index,
                                                const char* flag )
{
    if(flag == NULL && *flag == '\0')
        return false;

    m_linkerFlags.Submit(index, flag);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::replaceLinkerFlag( unsigned    index,
                                                 const char* flag )
{
    if(flag == NULL && *flag == '\0')
        return false;

    if(index > m_linkerFlags.LargestDefined() || index < 0)
        return false;

    m_linkerFlags.Submit(index, flag);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::moveLinkerFlag( unsigned from,
                                              unsigned num,
                                              unsigned to )
{
    if(from > m_linkerFlags.LargestDefined())
        return false;

    for(unsigned idx = 0; idx < num; idx++)
    {
        unsigned tmp_from = from + idx, tmp_to = to + idx;
        std::string tmp (m_linkerFlags[tmp_to]);
        m_linkerFlags.Submit(tmp_to, m_linkerFlags[tmp_from]);
        m_linkerFlags.Clear(tmp_from);
        m_linkerFlags.Submit(tmp_from, tmp.c_str());
    }

    return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ImmediateMode::clearLinkerFlags( void )
{
    for (int i = 0; i < m_linkerFlags.LargestDefined() + 1; i++)
    {
        m_linkerFlags.Clear(i);
    }
    return true;
}

//------------------------------------------------------------------------------
unsigned UTL_ImmediateMode::getNumLinkerFlags( void ) const
{
    return m_linkerFlags.LargestDefined() + 1;
}

//------------------------------------------------------------------------------
const char* UTL_ImmediateMode::getLinkerFlag( unsigned index ) const
{
    return m_linkerFlags[index];
}

// --- END: Linker Flag manipulation interface ---

// --- Compiler Flag manipulation interface ---
//------------------------------------------------------------------------------
bool UTL_ImmediateMode::addCompilerFlag( const char* flag )
{
    if(flag == NULL && *flag == '\0')
        return false;

    for (int i = 0; i < m_compilerFlags.LargestDefined() + 1; i++)
    {
        if(strcmp(m_compilerFlags[i], flag) == 0)
            return true;
    }

    m_compilerFlags.Submit(m_compilerFlags.LargestDefined() + 1, flag);
    return true;
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
bool UTL_ImmediateMode::removeCompilerFlag( unsigned index )
{
    m_compilerFlags.Squeeze( index );
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::insertCompilerFlag( unsigned    index,
                                                const char* flag )
{
    if(flag == NULL && *flag == '\0')
        return false;

    m_compilerFlags.Submit(index, flag);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::replaceCompilerFlag( unsigned    index,
                                                 const char* flag )
{
    if(flag == NULL && *flag == '\0')
        return false;

    if(index > m_compilerFlags.LargestDefined() || index < 0)
        return false;

    m_compilerFlags.Submit(index, flag);
    return true;
}

//------------------------------------------------------------------------------
bool UTL_ImmediateMode::moveCompilerFlag( unsigned from,
                                              unsigned num,
                                              unsigned to )
{
    if(from > m_compilerFlags.LargestDefined())
        return false;

    for(unsigned idx = 0; idx < num; idx++)
    {
        unsigned tmp_from = from + idx, tmp_to = to + idx;
        std::string tmp (m_compilerFlags[tmp_to]);
        m_compilerFlags.Submit(tmp_to, m_compilerFlags[tmp_from]);
        m_compilerFlags.Clear(tmp_from);
        m_compilerFlags.Submit(tmp_from, tmp.c_str());
    }

    return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool UTL_ImmediateMode::clearCompilerFlags( void )
{
    for (int i = 0; i < m_compilerFlags.LargestDefined() + 1; i++)
    {
        m_compilerFlags.Clear(i);
    }
    return true;
}

//------------------------------------------------------------------------------
unsigned UTL_ImmediateMode::getNumCompilerFlags( void ) const
{
    return m_compilerFlags.LargestDefined() + 1;
}

//------------------------------------------------------------------------------
const char* UTL_ImmediateMode::getCompilerFlag( unsigned index ) const
{
    return m_compilerFlags[index];
}
// --- END: Compiler Flag manipulation interface ---

// --- Build Path manipulation interface ---
//------------------------------------------------------------------------------
void UTL_ImmediateMode::setBuildPath( const char* path )
{
   if(path && *path)
       m_buildPath.strcpy(path, BASE_SYMBOL_SHMINFO);
   else
       m_buildPath.free();
}

//------------------------------------------------------------------------------
const char* UTL_ImmediateMode::getBuildPath( void ) const
{
   return m_buildPath.GetStringSafe();
}

// --- Immediate file path manipulation interface ---
//------------------------------------------------------------------------------
void UTL_ImmediateMode::setImmediateFilePath( const char* path )
{
   if(path && *path)
       m_immediateFilePath.strcpy(path, BASE_SYMBOL_SHMINFO);
   else
       m_immediateFilePath.free();
}

//------------------------------------------------------------------------------
const char* UTL_ImmediateMode::getImmediateFilePath( void ) const
{
   return m_immediateFilePath.GetStringSafe();
}

// --- END: Compiler Flag manipulation interface ---

const char *UTL_ImmediateMode::getLoadFromFile() const
{
   const char* from = GetAioLoadFromFile();
   if( from && from[0] ) return from;
   return GetAIODefaultFullFilename();
}

//------------------------------------------------------------------------------
const char *UTL_ImmediateMode::getLoadFromPath() const
{
	return dir_part(( char* )getLoadFromFile() );
}

//------------------------------------------------------------------------------
void UTL_ImmediateMode::setTemporary(bool temp, signed int pid)
{
	m_temporary = temp;

	std::ostringstream ss;
	ss << (m_temporary ? "/tmp" : ".") << "/";

	ss << "libImm";
	if (pid != -1)
		ss << "_pid_" << pid ;
	ss << "/" << GetRealDisplayName();

	setImmediateFilePath(ss.str().c_str());
}
//------------------------------------------------------------------------------
bool UTL_ImmediateMode::isTemporary() const
{
	return m_temporary;
}

bool UTL_ImmediateMode::RemoveImmediateFile()
{
	const char *sf = getImmediateFilePath();
	const char *lf = getLoadFromPath();
	if(sf == NULL || lf == NULL || *sf == 0 || *lf == 0)
	{
		return false;
	}

	EV_RefString to = expandingPath( sf, lf );
	const char* fileName  = to.getSafeString();
	if(fileName == NULL || *fileName == 0)
	{
		return false;
	}

	const char *bldPath = dir_part(fileName);
	if(bldPath == NULL || *bldPath == 0)
	{
		return false;
	}

	bool ret = true;

	std::string rmFile("rm -f ");
	std::string rmDir("rmdir "); // rmdir will not remove directory if it is not empty!
	rmFile += fileName;
	rmFile += "*";
	rmDir += bldPath;

	ExecuteCommand(rmFile.c_str());
	ExecuteCommand(rmDir.c_str());

	return ret;
}

bool UTL_ImmediateMode::CreateImmediateFile(const std::string &content, bool forceCreate)
{
	const char *sf = getImmediateFilePath();
	const char *lf = getLoadFromPath();
	if(sf == NULL || lf == NULL || *sf == 0 || *lf == 0)
	{
		return false;
	}

	EV_RefString to = expandingPath( sf, lf );
	const char* fileName  = to.getSafeString();
	if(fileName == NULL || *fileName == 0)
	{
		return false;
	}

	const char *bldPath = dir_part(fileName);
	if(bldPath == NULL || *bldPath == 0)
	{
		return false;
	}

	bool ret = true;
	if(!IsFileExist(fileName) || forceCreate)
	{
		mode_t mask = umask(0);
		ret = (MakeDir(bldPath, 0777) == 0);

		if(ret)
		{
			std::ofstream srcStream(fileName, std::ios_base::out | std::ios_base::trunc);
			if(srcStream.is_open())
			{
				srcStream << content.c_str();
				srcStream.close();
			}
			else
			{
				ret = false;
			}
		}

		umask(mask);
	}

	return ret;
}

std::string UTL_ImmediateMode::GetRealDisplayName() const
{
	std::string displayName = GetName();
	displayName += ".cpp";
	return displayName;
}

//------------------------------------------------------------------------------
// PURPOSE: If obj is being removed/overlay, need to modify the member data
void UTL_ImmediateMode::SetAncChange__vtl(BaseStatusObj*    obj,
                                          const EVO_Status& status,
                                          EVO_StatusData*   data)
{
   if (status.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
       status.IsChangeBitSet(EVO_Status::ChangedSubObj)) {
      // When doing a destruct (not overlay), obj is the
      // object being deleted.  However, for overlay, obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = (const BaseSymbol*)obj;
      //const BaseSymbol* newobj = NULL;
      if (data && data->GetType() == EVO_StatusData::SubObjChange) {
         EVO_SubObjChangeData* sData = (EVO_SubObjChangeData*)data;
         oldobj = sData->GetOldSymbol();
         /*newobj =*/ sData->GetNewSymbol();
      }

      bool found = false;
      ev_type atype = (oldobj ? oldobj->GetType() : EV_NOTHING);
      if (atype == EV_NULL_SYMBOL)
         atype = ((EVO_NullSymbol*)oldobj)->GetOldType();
      // Here, implement your member data changes

   } // if overlay or remove
}

//------------------------------------------------------------------------------
void UTL_ImmediateMode::DebugDump__vtl(FILE*        file,
                                       unsigned int indent,
                                       const char*) const
{
   fprintf(file, "%sDebugDump of %s, %s:\n",
           EV_NS(Indent(indent)),
           EV_NS(ev_GetTypeStr(GetType())),
           EV_NS(GetName()));

   BaseSymbol::DebugDump__vtl(file, indent + 1);

   // Implement debug dump of every member data here
   fprintf( file, "%sBuildPath:   %s\n", EV_NS(Indent(indent)),
            getBuildPath());

   if( getNumIncludePaths() > 0 )
   {
      fprintf( file, "%sIncludePaths:\n", EV_NS(Indent(indent)) );
      for( unsigned ii = 0; ii < getNumIncludePaths(); ++ii )
         fprintf( file, "%s  %s\n", EV_NS(Indent(indent)),
                  getIncludePath( ii ) );
   }

   if( getNumLinkerPaths() > 0 )
   {
      fprintf( file, "%sLinkerPaths:\n", EV_NS(Indent(indent)) );
      for( unsigned ii = 0; ii < getNumLinkerPaths(); ++ii )
         fprintf( file, "%s  %s\n", EV_NS(Indent(indent)),
                  getLinkerPath( ii ) );
   }

   if( getNumLinkerFlags() > 0 )
   {
      fprintf( file, "%sLinkerFlags:\n", EV_NS(Indent(indent)) );
      for( unsigned ii = 0; ii < getNumLinkerFlags(); ++ii )
         fprintf( file, "%s  %s\n", EV_NS(Indent(indent)),
                  getLinkerFlag( ii ) );
   }

   if( getNumCompilerFlags() > 0 )
   {
      fprintf( file, "%sCompilerFlags:\n", EV_NS(Indent(indent)) );
      for( unsigned ii = 0; ii < getNumCompilerFlags(); ++ii )
         fprintf( file, "%s  %s\n", EV_NS(Indent(indent)),
                  getCompilerFlag( ii ) );
   }

   fprintf(file, "%sEnd of DebugDump of %s, %s\n",
           EV_NS(Indent(indent)),
           EV_NS(ev_GetTypeStr(GetType())),
           EV_NS(GetName()));
}
//------------------------------------------------------------------------------
boolean UTL_ImmediateMode::ParseAndLoad__vtl()
{
   // Implement part for the loading, all the info from yacc has been parsed
   return TRUE;
}
