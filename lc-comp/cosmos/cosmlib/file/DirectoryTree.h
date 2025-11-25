/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "FileUtil.h"
#include <vector>
#include <string>
#include <set>
#include <map>

/*****************************************************************************
 * Generic DirectoryTree interface, used for numeric/type/revision searching for a file.
 *****************************************************************************/
namespace LTXC
{
	namespace Cosmos {

		class DirectoryTree {
			static bool ltCaselessCompare(const std::string&, const std::string&);
			struct CLStrComp : public std::binary_function<std::string, std::string, void> {
			public:
				//! Less than operator for comparing FileName keys.
				bool operator()(const std::string &lhs, const std::string &rhs) const {
					return DirectoryTree::ltCaselessCompare(lhs,rhs);
				}
			};
			typedef std::set <std::string, CLStrComp> FileSet;
			typedef std::map <std::string, DirectoryTree*, CLStrComp> DirMap;

			FileUtil::PathName _path;
			DirMap             _dirMap; // All directories at this branch.
			FileSet            _fileSet; // All files at this branch.

		public:
			~DirectoryTree();
			DirectoryTree(const std::string &rootDir);
			DirectoryTree(const DirectoryTree &);
			DirectoryTree &operator=(const DirectoryTree &);

			void searchAndFillTree(const std::string &fileExt, 
								   const std::string &subDir = "", bool goDeep = true);

			// Return list of all found files.
			void getFiles(std::vector<std::string>&) const;

                        static void trimToLatest(std::vector<std::string>&fileList);

			//===================================================================
			class GuideDir : public std::string {
				bool _opt;
			public:
				~GuideDir() {};
				GuideDir(): _opt(false) {};
				GuideDir(const std::string &v):std::string(v), _opt(false) {};
				GuideDir(const std::string &v, bool o):std::string(v), _opt(o) {};
				GuideDir(const GuideDir &rhs):std::string(rhs), _opt(rhs._opt) {};
				GuideDir &operator=(const GuideDir &rhs) { 
					if (this != &rhs) ((std::string&)*this) = rhs, _opt = rhs._opt;
					return *this; }
				bool isOptional() const { return _opt; }
			};
			//===================================================================
			// Finds are head / tail wild-card type matches.  
			//  If fileName is "ab" all files starting with "ab" match.
			//  Likewise if ext is "p" any file ending in "p" matches.
			//  Therefore a empty name/extension is a wild-card.
			//===================================================================
			// Find the given file using the GuideList of directories to look in.
			//  Directory listing is tranversed in order of the guide list.
			//  If a guide directory is optional, the directory can be skipped.
			// ** This is the standard FPGA search mechanism.
			typedef std::vector <GuideDir> GuideList;
			bool findFile(const std::string &fileName, const std::string &fileExt,
						  const GuideList&, FileUtil::PathName &foundPath);

			//===================================================================
			// Find the given filename in the directory tree.
			// The found files are returned in order of revision.
			// if (!foundFiles.empty())
			//   foundFiles[0] is the latest rev (largest number)
			//   foundFiles.back() is the oldest (reference revision).
			//  Typical usage is on a single directory level, goDeep allows a tree walk. 
			//   In a tree walk a files at a given level are adjacent.
			//   File order is a breadth first walk of the tree.
			typedef std::vector<FileUtil::NameParts> FileRevisionList;
			bool findFiles(const std::string &fileName, const std::string &fileExt,
						   FileRevisionList &foundFiles, bool goDeep=false);
			//===================================================================

			void displayTree(std::ostream&, const std::string &offs="", bool showReal=false) const;

		private:
			typedef std::set<FileUtil::PathName> DirSet; // Used to assure loops are not entered.
			bool fillTree(const std::string &fExt, DirSet&);

			bool chkForFile(const std::string &fname, const std::string &fext, 
							GuideList, FileUtil::PathName&, bool skip = false);
		};
	}
}
/*****************************************************************************/
