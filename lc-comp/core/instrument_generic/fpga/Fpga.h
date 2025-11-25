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
 * Generic Fpga interface
 *
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "instrument_generic/jtag/JTagDevice.h"
#include "cosmlib/array/ArrayDefinitions.h"

namespace LTXC
{
	namespace Core {
		class Fpga;
		typedef std::vector <Fpga *> FpgaList;

		class FpgaLoader;
		class InstrumentInfo;
		class InstrumentModule;

		class Fpga {
			friend std::ostream &operator<<(std::ostream&, const Fpga&);
		public:
			typedef enum {
			  loadType=1,
			  eraseType=2,
			  blankType=4,
			  endType=8
			} revType;

			//--------------------------------------------------------------------------
			// Helper objects.
			class LoadAssist {
			  int _refCount;

			public:
			  typedef Cosmos::ManagedObjectVector<LoadAssist> LoadAssistList;
			  typedef Cosmos::ManagedObjectPointer<LoadAssist> LoadAssistPtr;
			  LoadAssist() : _refCount(0), _hwc(NULL) {};
			  virtual ~LoadAssist() {};
			  virtual void triggerLoad(HWContext&) {};
			  void reserveContext(HWContext &hwc) { _hwc = &hwc; }
			  void incRefCount() { if (++_refCount == 1) reserveLoad(); }
			  void destroy()     {
			    if (--_refCount <=0) {
			      triggerLoad(*_hwc);
			      _hwc = NULL; // Done with it, we don't need to reference it anymore
			    }
			  }

			protected:
			  HWContext *_hwc;
			  virtual void reserveLoad() {};

			private:
			  LoadAssist(const LoadAssist&); // Disallow.
			  LoadAssist &operator=(const LoadAssist&); // Disallow.
			};

			//--------------------------------------------------------------------------
			typedef std::set<std::string> FeatureList;
			friend std::ostream &operator<<(std::ostream &out, const FeatureList&);

			Fpga(const InstrumentInfo &iInfo, const std::string &name, 
				 const std::string &altName = "", const std::string &features = "DEFAULT");
			virtual ~Fpga();

			JTagDevice        *jTagDevice()       const { return _jTagDevice; }
			const InstrumentInfo     &instrInfo() const { return _iInfo; }
			InstrumentModule   *getParentModule() const { return _parentMod; }
			virtual const std::string &getName()  const { return _name; }
			virtual const std::string &altName()  const { return _altName; }
			const std::string &getImagePath()     const { return _imagePath; }
			const std::string &getNewImagePath(revType cmdType = loadType) const;
			const std::string &getImageName()     const { return _imageName; }
			const std::string &getImageFeatures() const { return _imageFeatures; }
			const std::string &getSupportedFeatures() const { return _supportedFeatures; }
			const std::string &getBuildId()       const { return _imageBuildId; }
			unsigned int       expectJTagUCode()  const { return _expectJTagUCode; }
			unsigned int       expectDesignRev()  const { return _expectDesignRev; }
			unsigned int       getDesignRev()     const { return _designRev; }
			unsigned int       getPureDesignRev() const { return _pureDesignRev; }

			bool matchName(const std::string&) const;
			bool isSameType(const Fpga*) const;

			bool matchFeatures(const FeatureList&);
			const FeatureList &getMatchingFeatures() const { return _matchingFeatures; }

			virtual JTagDevBase *getJTagProgDevice() const { return 0; }
			virtual FpgaLoader *getFpgaLoader() const { return 0; }
			virtual LoadAssist *getLoadAssist() const { return 0; }
			virtual void refreshImageCache() const { } // Used to trigger reload of images from disk if changed.

			typedef enum { MatchDflt= 0, MatchEQ= 1, MatchGE=3 } MatchType;
			// MatchDflt uses system / instrument / Fpga default settings. 
			//  InstrumentBusSM referenced for default infrastructure setting.
			// MatchEQ uses RevisionMask to test against.
			// MatchGE uses GEMaxRevMask must be GE.
			virtual bool isLoadCompatible(const Fpga*) const;
			virtual bool isLoaded(HWContext&, unsigned int expUCode, unsigned int expDRev, MatchType mch=MatchDflt) const; 
			virtual bool isLoaded(HWContext &hwc, MatchType mch=MatchDflt) const { return isLoaded(hwc, _expectJTagUCode, _expectDesignRev, mch); }
			virtual bool isProgrammed(HWContext&) const;  // Basic functional test only.
			virtual void setNewImageInfo(HWContext&, const std::string &iPath, unsigned int iRev, revType cmdType = loadType);

			void setJTagDevice(JTagDevice&); // Set our JTag device. Exception if already set.
			int &index() { return _index; }
			void setLoadDelay(int dly) { _sleepDly = dly; }
			int getLoadDelay() const { return _sleepDly; }
			virtual revType getRevType() const { return loadType; }

			virtual void print(std::ostream &str, bool allInfo=true) const; // Always print name / rev info.

			//--------------------------------------------------------------------------
			enum { DefaultRev   = 0x0fffffff, //!< Default revision value,  typically reads as major.minor.rev
				   RevisionMask = 0x0fffffff, //   xx.major.minor.rev
				   MajorRevMask = 0x0fff0000, //   Default major revision position (typical MustMatch for any rev check).
				   MinorRevMask = 0x0000ff00, //   Default minor revision position.
				   BuxfxRevMask = 0x000000ff, //   Default bugfix revision position.
				   PureRevMask  = 0x00ffff00, //
				   GEMaxRevMask = 0x00ffffff, //   Max GE major.minor.rev check mask.
				   ConfigLdFlgs = 0xf0000000, // 
				   AlwaysReload = 0x10000000, // Always reload, even if rev matches.                 @rev in Cdb file.
				   NoAutoReload = 0x40000000 }; // No autoload, must use manual "LoadFpga" controls. *rev in Cdb file.

			static bool alwaysReload(unsigned int expUCode, unsigned int expDRev);
			bool alwaysReload() const { return alwaysReload(_expectJTagUCode, _expectDesignRev); }

		private: // Force interface usage so subclass overload applies
			const InstrumentInfo &_iInfo; //!< Instrument containing this Fpga Slot/Register info
			const std::string _name; //!< Fpga name for loading and display purposes
			const std::string _altName; //!< alternate imageName (if any)

		protected:


			// Fpga Image information:
			//  Extracted from the Fpga image file by the FpgaLoader.
			//  Information is created by the release/image build process.
			friend class FpgaLoader;
			std::string  _imageName; //!< Image name
			std::string  _imagePath; //!< Full path to loaded image
			std::string  _newImagePath; //!< Full path to image to load next
			std::string  _newErasePath; //!< Full path to image to erase flash
			std::string  _newBlankPath; //!< Full path to image to check if blank
			std::string  _imageBuildId; //!< Image file buildId for SW bug tracking capability
			unsigned int _expectDesignRev; //!< Expected DesignRev,    matched to design rev read from FPGA by InstrModule.
			unsigned int _expectJTagUCode; //!< Expected JTagUserCode, matched to JTagDevice.usercode()
			std::string  _imageFeatures; //!< Image list of features
			std::string  _supportedFeatures; //!< list of features fpga can support
			FeatureList  _matchingFeatures; //!< list of matching features
			bool         _refOnly; // reference only(image is used to compare revision number).
			// Fpga Design rev:
			//  Updated by the Parent InstrModule object
			//  by reading an internal register in the Fpga. The design Rev 
			//  indicates key capabilities, for use by the ITA hw-drivers.
			friend class InstrumentModule;
			unsigned int _designRev;     // DesignRev     : Major.Minor.Rev read from FPGA by InstrModule.
			unsigned int _pureDesignRev; // PureDesignRev : Major.Minor (functionality feature revision piece).

			//! Parent InstrumentModule.
			//  Updated by the Parent InstrConfig object (Instrument / Module).
			//  Used by the FpgaLoader to determine the correct Image file to load.
			InstrumentModule *_parentMod;
					
			//! JTag info for jTag accessable devices.
			//  All FPGA's are supposed to be accessable, but incase not, this can be NULL.
			JTagDevice *_jTagDevice;

			// If this flag is set, then FPGA's following in the list must be reloaded
			bool _forceNext;

			// Loading helper items.
			int _index;
			int _sleepDly;
			
		private: // Disallow copies of any kind.
			Fpga(const Fpga&);
			Fpga &operator=(const Fpga&);
		};
	}
}
