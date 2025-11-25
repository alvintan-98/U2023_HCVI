#ifndef _CURI_MAP_CONTROLLER_HEADER_INCLUDED_

namespace curi {
	namespace settings {
		class mapControl {
		private:
			class _coOrdOffset_ {
			public:
				int32_t xOffset;
				int32_t yOffset;
				int32_t zOffset;
				_coOrdOffset_() { xOffset = 0; yOffset = 0; zOffset = 0; }
				_coOrdOffset_(int32_t x, int32_t y) { xOffset = x; yOffset = y; zOffset = 0; }
				_coOrdOffset_(int32_t x, int32_t y, int32_t z) { xOffset = x; yOffset = y; zOffset = z; }
			};

			typedef std::map<int32_t, _coOrdOffset_, std::less<int32_t> > long2coOrdOffset;

            curi::utilities::CmutexCtrl m_crit;
			long2coOrdOffset m_site2offset;

			_coOrdOffset_ m_firstSite;

			bool   m_isMapping;
			double m_mapSize;
			double m_mapDieSize_x;
			double m_mapDieSize_y;
			double m_mapDieSize_z;
			double m_mapOriginRotation;
			double m_mapFlatRotation;

			int32_t   m_xTrans;
			int32_t   m_yTrans;
			int32_t   m_zTrans;


		public:
			mapControl();
			virtual ~mapControl();

			inline bool isMapping(void) {
                curi::utilities::MutexEntryLock l(m_crit);
                return m_isMapping;
            }

			inline bool isMapping(bool isMap) {
                curi::utilities::MutexEntryLock l(m_crit);
                m_isMapping = isMap;
                return m_isMapping;
            }

			bool resetMappingSiteOffsets(int32_t numSites, bool zeroBased);

			bool siteOffset(int32_t site, int32_t x, int32_t y, int32_t z);

			bool setSiteLocation(int32_t x, int32_t y, int32_t z);
			bool setSiteLocation(int32_t site, int32_t x, int32_t y, int32_t z);

			bool getSiteLocation(int32_t site, int32_t& x, int32_t& y, int32_t& z);
			
			inline bool mapSize(double size_uM) {
                curi::utilities::MutexEntryLock l(m_crit);
                m_mapSize = size_uM;
                return m_isMapping;
            }

			inline bool getMapSize(double& size_uM) {
                curi::utilities::MutexEntryLock l(m_crit);
                size_uM = m_mapSize;
                return m_isMapping;
            }

			inline bool mapOriginPosition(double r) {
                curi::utilities::MutexEntryLock l(m_crit);
                m_mapOriginRotation = r;
                return m_isMapping;
            }

			inline bool getMapOriginPosition(double& r) {
                curi::utilities::MutexEntryLock l(m_crit);
                r = m_mapOriginRotation;
                return m_isMapping;
            }

			inline bool mapFlatPosition(double r) {
                curi::utilities::MutexEntryLock l(m_crit);
                m_mapFlatRotation = r;
                return m_isMapping;
            }

			inline bool getMapFlatPosition(double& r) {
                curi::utilities::MutexEntryLock l(m_crit);
                r = m_mapFlatRotation;
                return m_isMapping;
            }

			inline bool dieSize(double x, double y, double z) {
                curi::utilities::MutexEntryLock l(m_crit);
                m_mapDieSize_x = x;
                m_mapDieSize_y = y;
                m_mapDieSize_z = z;
                return m_isMapping;
            }

			inline bool getDieSize(double& x, double& y, double& z) {
                curi::utilities::MutexEntryLock l(m_crit);
                x = m_mapDieSize_x;
                y = m_mapDieSize_y;
                z = m_mapDieSize_z;
                return m_isMapping;
            }

			bool        mapSiteOffsetTranslation(int32_t x, int32_t y, int32_t z);

			bool        getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, int32_t& centerX, int32_t& centerY, bool& upPositive, bool& rightPositive);

			bool        tranlateToSiteZero(int32_t site, int32_t &X, int32_t &Y, int32_t &Z);

		}; // End class mapControl
	}; // End namespace settings
};  // End namespace curi


#define _CURI_MAP_CONTROLLER_HEADER_INCLUDED_
#endif // _CURI_MAP_CONTROLLER_HEADER_INCLUDED_

