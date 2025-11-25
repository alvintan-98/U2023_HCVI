#ifndef _CURI_MAP_CONTROLLER_HEADER_INCLUDED_

namespace curi {
	namespace settings {
		class mapControl {
		private:
			class _coOrdOffset_ {
			public:
				long xOffset;
				long yOffset;
				long zOffset;
				_coOrdOffset_() { xOffset = 0; yOffset = 0; zOffset = 0; }
				_coOrdOffset_(long x, long y) { xOffset = x; yOffset = y; zOffset = 0; }
				_coOrdOffset_(long x, long y, long z) { xOffset = x; yOffset = y; zOffset = z; }
			};

			typedef std::map<long, _coOrdOffset_, std::less<long> > long2coOrdOffset;

			long2coOrdOffset m_site2offset;

			_coOrdOffset_ m_firstSite;

			bool   m_isMapping;
			double m_mapSize;
			double m_mapDieSize_x;
			double m_mapDieSize_y;
			double m_mapDieSize_z;
			double m_mapOriginRotation;
			double m_mapFlatRotation;

			long   m_xTrans;
			long   m_yTrans;
			long   m_zTrans;


		public:
			mapControl();
			virtual ~mapControl();

			inline bool isMapping(void) { return m_isMapping; }
			inline bool isMapping(bool isMap) { m_isMapping = isMap; return m_isMapping; }

			bool        resetMappingSiteOffsets(long numSites, bool zeroBased);

			bool        siteOffset(long site, long x, long y, long z);

			bool		setSiteLocation(long x, long y, long z);
			bool		setSiteLocation(long site, long x, long y, long z);

			bool		getSiteLocation(long site, long& x, long& y, long& z);
			
			inline bool mapSize(double size_uM) { m_mapSize = size_uM; return m_isMapping; }
			inline bool getMapSize(double& size_uM) { size_uM = m_mapSize; return m_isMapping; }

			inline bool mapOriginPosition(double r) { m_mapOriginRotation = r; return m_isMapping; }
			inline bool getMapOriginPosition(double& r) { r = m_mapOriginRotation; return m_isMapping; }

			inline bool mapFlatPosition(double r) { m_mapFlatRotation = r; return m_isMapping; }
			inline bool getMapFlatPosition(double& r) { r = m_mapFlatRotation; return m_isMapping; }

			inline bool dieSize(double x, double y, double z) { m_mapDieSize_x = x; m_mapDieSize_y = y; m_mapDieSize_z = z; return m_isMapping; }
			inline bool getDieSize(double& x, double& y, double& z) { x = m_mapDieSize_x; y = m_mapDieSize_y; z = m_mapDieSize_z; return m_isMapping; }

			bool        mapSiteOffsetTranslation(long x, long y, long z);

			bool        getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, long& centerX, long& centerY, bool& upPositive, bool& rightPositive);

			bool        tranlateToSiteZero(long site, long &X, long &Y, long &Z);

		}; // End class mapControl
	}; // End namespace settings
};  // End namespace curi


#define _CURI_MAP_CONTROLLER_HEADER_INCLUDED_
#endif // _CURI_MAP_CONTROLLER_HEADER_INCLUDED_

