/*************************************************************************\
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DirectoryTree.h" // Assure can compile standalone.
#include "PluginRevision.h"
#include <iostream>
#include <iomanip>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>
#include <cstdlib> // For compatibility with GCC 4.3 and higher (realpath() declaration)

using namespace LTXC;
using Cosmos::DirectoryTree;

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
namespace {
	void _convToIntArray(std::vector<unsigned int> &array, std::string const &str) {
		unsigned int num = 0, len = str.length();
		bool hasNum = false;

		for(size_t i = 0; i < len; ++i) {
			if (isdigit(str[i])) {
				hasNum = true;
				num    = num * 10 + str[i] - '0';
			}
			else {
				if (hasNum) {
					array.push_back(num);
					hasNum = false;
					num    = 0;
				}
				array.push_back(tolower(str[i]));
			}
		}
		if (hasNum)
			array.push_back(num);
	}

	int _matchChar(char c1, char c2)	{ 
		return (tolower(c1) - tolower(c2));
	}

	bool _matchHead(const std::string &fHead, const std::string &sRef) {
		size_t len = sRef.length(), size = fHead.length();
		if (size > len) return false;
		for(size_t i = 0; (i < size); i++) 
			if (_matchChar(sRef[i], fHead[i]) != 0) return false;
		return true;
	}

	bool _matchTail(const std::string &fTail, const std::string &sRef) {
		size_t len = sRef.length(), size = fTail.length();
		if (size >= len) return false;
		for(size_t i = 0, j = len-size; (i < size); i++, j++) 
			if (_matchChar(sRef[j], fTail[i]) != 0) return false;
		return true;
	}

	int _compare(const std::string &s2, int &compChars, const std::string &sRef) {
		// Standard s1,s2 with noCase comparison.  0 == equal, <0 less, >0 bigger
		std::vector<unsigned int> vec1, vec2;
		_convToIntArray(vec1, sRef);
		_convToIntArray(vec2, s2);

		size_t len1 = vec1.size(), len2 = vec2.size(), size = len1;
		if (size > len2) size = len2; // Pick shorter of two.
		compChars = 0;
		for(size_t i = 0; (i < size); i++, compChars++) 
			if (vec1[i] != vec2[i]) return ((int)vec1[i] - (int)vec2[i]);
		// Common length of std::strings match, use length as determining factor.
		return ((int)len1 - (int)len2);
	}

	Cosmos::FileUtil::PathName realPath(const std::string &path) {
		if (path.empty()) return Cosmos::FileUtil::PathName("");
		char buff[PATH_MAX];
		return Cosmos::FileUtil::PathName(realpath(path.c_str(), buff));
	}

	//-----------------------------------------------------------------------------
	//-----------------------------------------------------------------------------
	class FileName : public std::string {
		std::string _path;
		bool _isDir;
	public:
		~FileName() {};
		FileName(const FileName &rhs): 
			std::string(rhs), _path(rhs._path), _isDir(rhs._isDir) {
		}
		FileName(const std::string &fname, const std::string &path, bool flg):
			_isDir(flg) {
			if (fname.empty() || (fname[0] == '.')) _path = fname;
			else 
				{
					*this += fname;
					_path  = path;
					_path += fname;
				}
		}
		bool                  isDir() const { return _isDir; }
		const std::string  &getPath() const { return _path; }

	private:
		FileName &operator=(const FileName&);
	};

	//-----------------------------------------------------------------------------
	class FileItr {
		const std::string &_parPath;
		DIR *_dp;
		struct dirent *_ep;
	public:
		FileItr(const std::string &pPath, const std::string&): 
			_parPath(pPath), _dp(opendir(pPath.c_str())), _ep(0) { 
		}
		~FileItr()      {
			if (_dp) closedir(_dp); }
		bool hasData()  { 
			if (_dp != 0) _ep = readdir(_dp);
			return _ep != 0;
		}
		FileName data() { 
			bool isDir=(_ep->d_type==DT_DIR);
			//  Special handling needed to see directories in some file system types.
			//  dirent.d_type is not guaranteed to accurately indicate a directory
			//  The XFS filesystem may return DT_DIR for '.' and '..', but not other entries
			//  Even NFS may not be reliable if there are over ~1000 entries
			//  Use "stat" to get the true nature of the entry
			if (!isDir && (_ep->d_name[0] != '.')) {
				std::string fpath(_parPath);
				struct stat statBuf;
				fpath += _ep->d_name;
				if (stat(fpath.c_str(), &statBuf) == 0 && S_ISDIR(statBuf.st_mode))
				        isDir = true;
			}
			return FileName(_ep->d_name, _parPath, isDir); }
		void next()     { 
		}
	};
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
DirectoryTree::DirectoryTree(const DirectoryTree &rhs):
	_path(rhs._path), _dirMap(rhs._dirMap), _fileSet(rhs._fileSet)
{
}

//-----------------------------------------------------------------------------
DirectoryTree::DirectoryTree(const std::string &rootDir):
	_path(rootDir,true,true)
{
}


//-----------------------------------------------------------------------------
DirectoryTree::~DirectoryTree()
{
	for(auto const &delem : _dirMap)
		delete delem.second;
}

//-----------------------------------------------------------------------------
DirectoryTree &DirectoryTree::operator=(const DirectoryTree &rhs)
{
	if (this != &rhs) {
		_path    = rhs._path;
		_dirMap  = rhs._dirMap; 
		_fileSet = rhs._fileSet;
	}
	return *this;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
bool DirectoryTree::fillTree(const std::string &fExt, DirSet &loopDetect)
{
	// Look at all files.
	for(FileItr fileItr(_path, _path + '*'); fileItr.hasData(); fileItr.next()) {
		const FileName &fName(fileItr.data());
		if (!fName.empty()) {
			if (fName.isDir()) {
				// Only do the directory insert if it is new in the loopDetect set.
				if (loopDetect.insert(realPath(fName.getPath())).second) {
					DirectoryTree *branch(new DirectoryTree(fName.getPath()));
					if (branch->fillTree(fExt, loopDetect))
						_dirMap[fName] = branch; // Only link in if branch has data.
					else delete branch;
				}
			}
			else if (_matchTail(fExt,fName)) 
				_fileSet.insert(fName);
		}
	}
	return !_dirMap.empty() || !_fileSet.empty();
}

//-----------------------------------------------------------------------------
void DirectoryTree::searchAndFillTree(const std::string &fExt, const std::string &dName, bool goDeep)
{
	DirSet loopDetect;

	if (goDeep && (dName.empty())) // Look at all files in directory.
		fillTree(fExt, loopDetect);

	else { 

		if (goDeep && (_dirMap.find(dName) == _dirMap.end())) // Look for a specifi directory
			for(FileItr fileItr(_path, _path+dName+'*'); fileItr.hasData(); fileItr.next()) {
				const FileName &fName(fileItr.data());
				if (fName.isDir() && 
					!ltCaselessCompare(fName,dName) && 
					!ltCaselessCompare(dName,fName)) {
					// Only do the directory insert if it is new in the loopDetect set.
					if (loopDetect.insert(realPath(fName.getPath())).second) {
						DirectoryTree *branch(new DirectoryTree(fName.getPath()));
						if (branch->fillTree(fExt, loopDetect))
							_dirMap[fName] = branch; // Only link in if branch has data.
						else delete branch;
					}
				}
			}

		if (_fileSet.begin() == _fileSet.end()) // Empty fileset, find all files at given path.
			for(FileItr fileItr(_path, _path+'*'+fExt+'*'); fileItr.hasData(); fileItr.next()) {
				const FileName &fName(fileItr.data());
				if (!fName.isDir() && _matchTail(fExt,fName)) 
					_fileSet.insert(fName);
			}
	}
}

//-----------------------------------------------------------------------------
// Fill in list of all found files.
void DirectoryTree::getFiles(std::vector<std::string> &flist) const
{
	for(auto const &felem : _fileSet)
		flist.push_back(_path + felem);
	for(auto const &delem : _dirMap)
		delem.second->getFiles(flist);
}

//-----------------------------------------------------------------------------
bool DirectoryTree::chkForFile(const std::string &fname, const std::string &fext, 
							   DirectoryTree::GuideList guideList, 
							   Cosmos::FileUtil::PathName &fpath, bool skip)
{
    if (!guideList.empty()) {
		GuideDir guideDir(guideList.back());
		guideList.pop_back();

		DirMap::iterator fitr(_dirMap.find(guideDir));
		if (fitr != _dirMap.end()) // Directory match, recurse. 
			if (fitr->second->chkForFile(fname, fext, guideList, fpath)) return true;

		if (guideDir.isOptional()) 
			if (chkForFile(fname, fext, guideList, fpath, true)) return true;

		int compChars;
		for(DirMap::reverse_iterator itr(_dirMap.rbegin()); itr != _dirMap.rend(); ++itr)
			if ((_compare(guideDir, compChars, itr->first) < 0) && (compChars > 2))
				if (itr->second->chkForFile(fname, fext, guideList, fpath)) return true;
	}
	if (skip) return false;		// Skip local check our parent caller will do it.
	for(FileSet::iterator itr(_fileSet.begin()); itr != _fileSet.end(); itr++)
		if ((_matchHead(fname, *itr)) && (_matchTail(fext, *itr))) {
			fpath = _path + (*itr);
			return true;
		}
	return false;
}

//-----------------------------------------------------------------------------
bool DirectoryTree::findFile(const std::string &fname, const std::string &fext, 
							 const DirectoryTree::GuideList &guideList, Cosmos::FileUtil::PathName &fpath)
{
	// Make a local editable copy of the guideList, but reversed order.
	GuideList reversedGuide; 
	for(GuideList::const_reverse_iterator itr(guideList.rbegin()); itr != guideList.rend(); ++itr) 
		reversedGuide.push_back(*itr);
	
	fpath.clear();
	if (chkForFile(fname, fext, reversedGuide, fpath)) return true;

	fpath = _path;				// Not found, return search filepath name.
	if (!guideList.empty()) {
		fpath += " ";
		int depth = 0;
		for(GuideList::const_iterator itr(guideList.begin()); itr != guideList.end(); itr++) {
			fpath += "[";
			fpath += (*itr);
			fpath += _path.seperator();
			if (!itr->isOptional()) depth++;
			else fpath += "]";
		}
		while (depth-- > 0) fpath += "]";
		fpath += " ";
	}
	fpath += fname + "*" + fext;
	return false;
}

//-----------------------------------------------------------------------------
bool DirectoryTree::findFiles(const std::string &fname, const std::string &fext,
							  DirectoryTree::FileRevisionList &foundFiles, bool goDeep)
{
	FileUtil::NameParts::NameIdSet fset;
	for(auto const & felem : _fileSet)
		if ((_matchHead(fname, felem)) && (_matchTail(fext, felem)))
			fset.insert(FileUtil::NameParts(_path + felem, fname));

	for(FileUtil::NameParts::NameIdSet::const_reverse_iterator 
			itr(fset.rbegin()); itr != fset.rend(); ++itr)
		foundFiles.push_back(*itr); // Put into found list in reverse order (highest rev first).

	if (goDeep)  // Recurse to lower levels if selected.
		for(auto const &delem : _dirMap)
			delem.second->findFiles(fname, fext, foundFiles, true);

	return !foundFiles.empty();
}

//-----------------------------------------------------------------------------
void DirectoryTree::displayTree(std::ostream &str, const std::string &offs, bool showReal) const
{
	for(auto const &felem : _fileSet) {
		std::string filePath(_path);
		filePath += felem;
		str<<offs<<filePath;
		if (showReal) str<<"\t\tRealPath: "<<realPath(filePath);
		str<<std::endl;
	}
	for(auto const &delem : _dirMap) 
		delem.second->displayTree(str,offs);
}

//-----------------------------------------------------------------------------
bool DirectoryTree::ltCaselessCompare(std::string const &lhs, std::string const &rhs)
{
	std::vector<unsigned int> lvec, rvec;
	_convToIntArray(lvec, lhs);
	_convToIntArray(rvec, rhs);

	size_t llen = lvec.size(), rlen = rvec.size(), size = rlen;
	if (size > llen) size = llen; // Pick shorter of two.
	for(size_t i = 0; (i < size); ++i) 
		if (lvec[i] != rvec[i]) return (lvec[i] < rvec[i]);
	return (llen < rlen); // Common length of strings match, use length as determining factor.
}

//-----------------------------------------------------------------------------
void DirectoryTree::trimToLatest(std::vector<std::string> &fileList)
{
        std::map<std::string, std::pair<std::string, std::string>> filemap;
        for (auto itr = fileList.begin(); itr != fileList.end(); ++itr) {
                std::string file     = *itr;
                size_t      filePos  = file.rfind('/');
                std::string filename = file.substr(filePos + 1);
                std::string dir      = file.substr(0, filePos);
                size_t      verPos   = dir.rfind('/');
                std::string version  = dir.substr(verPos + 1);
                dir = dir.substr(0, verPos);
                size_t      dirPos   = dir.rfind('/');
                dir = dir.substr(dir.rfind('/', dirPos - 1) + 1); // two directories above version

		std::tuple<int, int, int> ver = SplitPluginRevision(version);
		if (std::get<0>(ver) < 0) // invalid
                        continue;

                std::string key = dir + filename;
                std::pair<std::string, std::string> value = std::make_pair(version, file);
                auto fitr = filemap.find(key);
                if (fitr == filemap.end())
                        filemap[key] = value;
                else {
		    auto fver = SplitPluginRevision(fitr->second.first);
                    if (fver < ver) { // replace if newer version
                        filemap.erase(fitr);
                        filemap[key] = value;
		    }
                }
        }

        fileList.clear();
        fileList.reserve(filemap.size());
        for (auto itr = filemap.begin(); itr != filemap.end(); ++itr)
 		fileList.push_back(itr->second.second);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
