#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmos/cosmlib/xml/XmlParser.h"
#include "GX1DiagPatternParser.h"
#include "GX1DiagTimingRec.h"
#include "GX1DiagSequenceRec.h"

namespace LTXC {
	namespace GX1DiagPatPsr {

		// Top level class for the CMI service
	        typedef std::pair<std::string, GX1DiagSequenceBlk*> SequencePair;
	        typedef std::map<std::string, GX1DiagSequenceBlk*> SequenceMap;
		typedef std::pair<std::string, int> jmpTargetPair;
		typedef std::vector<jmpTargetPair> jmpTargetVec;
		class GX1DiagPatLoader {
		public:

		        static GX1DiagPatLoader &instance();
			~GX1DiagPatLoader();

			bool scanXmlFiles(const std::string&);
			//			const Cosmos::ArrayOfInt *getVecImage(const std::string&);
			const GX1DiagPatternRec *getVecImage(const std::string&) const;
			const std::string getFirstPattern(void);
			const LabelMap &getLabelMap(const std::string&);
			const PatternMap &getPatternMap(void) { return _pattMap; }
			const GX1DiagTimingBlk *getTimingBlk(int idx) const { return _timingVec[idx]; }
			const TimingVec &getTimingBlk(void) const { return _timingVec; }
			const PaletteVec &getPatternPalette(void) const { return _paletteVec; }
			const PatternVec &getPatternVec(void) const { return _pattVec; }
			const GX1DiagSequenceBlk &getSeqBlk (const std::string&) const;
			const SequenceMap &getSeqMap(void) const { return _seqMap; }
			bool addPLabels(const LabelMap&, int, int);
			const LabelMap &getPLabelMap(int idx) const { return _pLabels[idx]; }
			void pushJmpTarget(int segIdx, const std::string addr, int cacheSize);
			const jmpTargetVec &getJmpList(int segIdx) const { return _jmpTarget[segIdx]; }

		private:
			typedef std::vector<std::string> StringList;
			void processTagList(const Cosmos::XmlParser::TagList&);
			void processPatternTag(Cosmos::XmlParser::TagSection*);
			void processPatternRec(Cosmos::XmlParser::TagSection*, GX1DiagPatternRec*);
			void printVecImage(int segIdx, const Cosmos::ArrayOfInt &vecImage);
			void processTimingTag(Cosmos::XmlParser::TagSection*);
			void processTimingSection(Cosmos::XmlParser::TagSection*, GX1DiagTimingBlk*, int);
			void processTimeSet(Cosmos::XmlParser::TagSection*, GX1DiagTimingBlk*, unsigned int, int);
			void processPaletteChan(Cosmos::XmlParser::TagSection*, Cosmos::BitMask&, GX1DiagPatternPalette&);
			void processPaletteFmt(Cosmos::XmlParser::TagSection*, GX1DiagPatternPalette&);
			void processPaletteTag(Cosmos::XmlParser::TagSection*);
			void processSequenceTag(Cosmos::XmlParser::TagSection*);
			void processSequenceList(Cosmos::XmlParser::TagSection*, GX1DiagSequenceBlk&);
			void processSequenceSeg(Cosmos::XmlParser::TagSection*, GX1DiagSequenceRec&);
			std::string _pattFile;
			StringList countList;
			std::string printOutName;
			GX1DiagPatPsr::VectorList vecList;
			PatternMap _pattMap;
			PatternVec _pattVec;
			TimingVec _timingVec;
			std::string _firstPattern;
			PaletteVec _paletteVec;
			SequenceMap _seqMap;
			bool _kapPresent;
			LabelMap _pLabels[4];
			bool _dbg;
			static GX1DiagPatLoader *_instance;
			jmpTargetVec _jmpTarget[4];
			//			GX1DplFactory *_myFactory;

		private: // Disallow copies of any kind.
			GX1DiagPatLoader();
			GX1DiagPatLoader(const GX1DiagPatLoader&);
			GX1DiagPatLoader &operator=(const GX1DiagPatLoader&);
		};
	}
}
