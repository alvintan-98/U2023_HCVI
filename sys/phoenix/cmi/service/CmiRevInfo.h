#pragma once
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "instrument_generic/fpga/Fpga.h"

namespace LTXC
{
	namespace CmiCdb {

		// Contain information about a specific FPGA revision from the XML database
		class SWFpgaRevision {
            std::string _instrName;
			std::string _fpgaName;
			std::string _fpgaRev;
			std::string _minRevision;
			std::string _maxRevision;
			std::string _fpgaImage;
			std::string _hwVarStart;
			std::string _hwVarEnd;
			std::string _brdRev;
			Core::Fpga::revType _cmdType;

			unsigned int convRev(const std::string&) const;

		public:
			SWFpgaRevision(const std::string &name, const std::string &fpgaRev, 
						   const std::string &minRev, const std::string &maxRev, const std::string &fpgaImage, 
						   const std::string &hwVarStart, const std::string &hwVarEnd, 
						   const std::string &brdRev, Core::Fpga::revType cmdType = Core::Fpga::loadType);

            SWFpgaRevision(const std::string &instrName, const std::string &hwVarStart,
                           const std::string name);

			~SWFpgaRevision();
            
            const std::string  &instrName() const { return _instrName; }
			const std::string       &name() const { return _fpgaName; }
			const std::string        &rev() const { return _fpgaRev; }
			unsigned int           revNum() const { return convRev(_fpgaRev); }
			const std::string  &imagePath() const { return _fpgaImage; }
			const std::string     &minRev() const { return _minRevision; }
			const std::string     &maxRev() const { return _maxRevision; }
			const std::string &hwVarStart() const { return _hwVarStart; }
			const std::string   &hwVarEnd() const { return _hwVarEnd; }
			const std::string     &brdRev() const { return _brdRev; }
            Core::Fpga::revType imageType() const { return _cmdType; }

			int revCompat(const std::string &Rev, const std::string &hwVar, const std::string &brdRev, 
						  Core::Fpga::revType cmdType = Core::Fpga::loadType) const;

			bool identical(const std::string &name, const std::string &fpgaRev, 
						   const std::string &minRev, const std::string &maxRev, const std::string &fpgaImage, 
						   const std::string &hwVarStart, const std::string &hwVarEnd, const std::string &brdRev, 
						   Core::Fpga::revType cmdType = Core::Fpga::loadType) const;

            void updateFpga(const std::string &name, const std::string &fpgaRev,
                           const std::string &minRev, const std::string &maxRev, const std::string &fpgaImage,
                           const std::string &hwVarStart, const std::string &hwVarEnd, const std::string &brdRev,
                           Core::Fpga::revType cmdType = Core::Fpga::loadType);

		private: // Disallow copies of any kind.
			SWFpgaRevision(const SWFpgaRevision&);
			SWFpgaRevision &operator=(const SWFpgaRevision&);
		};
		typedef std::vector<SWFpgaRevision*> SWFpgaRevisionList;

		class InstrRevisionInfo {
			const std::string _name;
			SWFpgaRevisionList _fpgaRevList;
		public:
			InstrRevisionInfo(const std::string&);
			~InstrRevisionInfo();

			const std::string &name() const { return _name; }
			const SWFpgaRevisionList &getRevList() const{ return _fpgaRevList; }

			const SWFpgaRevision *findImage(const Core::Fpga*, const std::string&, const std::string&, 
                                            const std::string&, const std::string&, 
                                            Core::Fpga::revType cmdType = Core::Fpga::loadType) const;

			void add(const std::string &fpganame, const std::string &fpgaRev,
					 const std::string &minRev, const std::string &maxRev, const std::string &fpgaPath,
					 const std::string &hwVarStart, const std::string &hwVarEnd,
					 const std::string &brdRev, Core::Fpga::revType = Core::Fpga::loadType);
            
            void add(const std::string &instrName, const std::string &hwVarStart,
                     const std::string name);
            
			bool containsFpga(const std::string&) const;
            std::set<std::string> getFpgas() const;
			SWFpgaRevisionList getFpgaList(const std::string &fpganame) const;

            // Manages all FPGA revisions for a specific instrument type.
            static InstrRevisionInfo *findInstr(const std::string&);
            static std::set<std::string> getInstruments();
            static bool addInstr(const std::string&);
            static void clearList();

		private: // Disallow copies of any kind.
			InstrRevisionInfo(const InstrRevisionInfo&);
			InstrRevisionInfo &operator=(const InstrRevisionInfo&);
		};
	}
}
