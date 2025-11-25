#pragma once
/****************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 * Generic FpgaLoader interface
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "Fpga.h"
#include "cosmlib/file/DirectoryTree.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC
{
	namespace Core {

		class FpgaLoader {
			friend std::ostream &operator<<(std::ostream&, const FpgaLoader&);

			//-----------------------------------------------------------
			// Helper object to remember scanned directory trees
			class DTreeCache : public HWContext::Memory {
				Cosmos::DirectoryTree *_tree;
				~DTreeCache() {} // Only deletable by baseclass destroy method.
			public:
				DTreeCache(): _tree(0) {}
				Cosmos::DirectoryTree *getTree() { return _tree; }
				void setTree(Cosmos::DirectoryTree *t) { _tree = t; }			
			private: // Disallow copies of any kind.
				DTreeCache(const DTreeCache&);
				DTreeCache &operator=(const DTreeCache&);
			};

			//-----------------------------------------------------------
			class FpgaLoadContext { // Helper class to store list of FPGA's to load
			public:
				FpgaLoadContext(FpgaLoader *refLoader, FpgaList &toDoList);

				FpgaLoader *_refLoader;
				FpgaList _toDoList;
			private: // Disallow copies of any kind.
				FpgaLoadContext(const FpgaLoadContext&);
				FpgaLoadContext &operator=(const FpgaLoadContext&);
			};
			typedef std::vector<FpgaLoadContext*> FpgaLoadContextList;

			//-----------------------------------------------------------

		public:
			FpgaLoader(const std::string &fExt = "generic");
			virtual ~FpgaLoader();

			bool loadFpgaList(HWContext&, FpgaList loadList, bool &forceLoad, bool showAlreadyLoaded,
							  FpgaList &notLoaded, FpgaList &withErrors, InstrumentConfig *baseInstr = NULL, 
							  InstrumentConfig::ConfigMode cmode = InstrumentConfig::Update);

			void getLoadImage(HWContext&, FpgaList &loadList, bool refOnly=false);

			FpgaList getFpgaListToLoad(HWContext&, FpgaList loadList, bool showAlreadyLoaded, bool refOnly=false);

			const std::string &getFilePath() const { return _filePath; }

			bool isSameType(const FpgaLoader*) const;

			virtual bool validateFile();
			virtual bool isLoaded(HWContext&, FpgaList &fpgaList) const;
			virtual bool loadFpga(HWContext&, FpgaList &fpgaList, FpgaList &withErrors);
			void setFpgaParentState(const FpgaList &loadedList, 
									const FpgaList &notLoaded, 
									const FpgaList &errorList);

			virtual bool isLoaderCompatible(const FpgaLoader *) const;
			virtual void displayConfig(std::ostream&, FpgaList &fpgaList, 
									   ConfigDisplay::Flags flags = ConfigDisplay::Normal) const;

		protected:
			std::string   _filePath; //!< File Path
			std::istream *_fpgaFile; //!< Fpga Fileo
			const std::string _fileExt; //!< to build up Fpga filename

			const std::string &getFpgaLoadName(FpgaList&) const;
            void setFpgaImagePath (Fpga&, const std::string&) const;
            void setFpgaImageName (Fpga&, const std::string&) const;
            void setFpgaImageFeat (Fpga&, const std::string&) const;
            void setFpgaImageBldId(Fpga&, const std::string&) const;
            void setFpgaExpJTagUCd(Fpga&, unsigned int) const;
            void setFpgaExpDesRev (Fpga&, unsigned int) const;
			void updateImageInfo(Fpga&, bool  refOnly=false) const;
			bool extractTokenVal(const std::string &str, const std::string &name, std::string &rslt);

			bool findLoadImage(Cosmos::DirectoryTree&, Fpga&, std::string &fullPath, bool refOnly=false);
			Cosmos::DirectoryTree *buildUserTree(const std::string &basePath);
			std::istream *getFpgaFile() { return _fpgaFile; };

			std::string  _imgName;	//!< Image name extracted from file
			std::string  _imgFeatures;	//!< Image features extracted from file
			std::string  _imgBuildId; //!< buildId
			unsigned int _expUCode;	//!< Expected jtag usercode
			unsigned int _expDRev;	//!< Expected design rev

		private:
			bool getLoadImage    (Cosmos::DirectoryTree&, Fpga&, bool dispErr=true, bool refOnly=false);
			bool matchesLoadImage(Cosmos::DirectoryTree&, Fpga&);
			bool isMatchingFeatures(const Fpga&, const std::string &fileName);

			// Disallow copies of any kind.
			FpgaLoader(const FpgaLoader&);
			FpgaLoader &operator=(const FpgaLoader&); //!< disallow
		};
	}
}
