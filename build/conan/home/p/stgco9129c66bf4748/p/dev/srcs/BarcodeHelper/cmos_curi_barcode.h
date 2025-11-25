/*************************************************************************\
* (c) Copyright 2022, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/*!
 * \file
 *
 * \copyright 2022 Cohu Inc.
 *
 */

#ifndef __CMOS_CURI_BARCODE_CLASS__
#define __CMOS_CURI_BARCODE_CLASS__ 1

#include <vector>
#include <set>
#include <string>
#include <map>
#include <numeric>   // for std::accumulate


namespace curi
{
    class LoggerBase;
    namespace plugins
    {
        class equipment; // forward declare for use in BarcodeHelper

        /*! base class for the BarcodeHelper object */
        class BarcodeHelper
        {
        public:
            typedef std::vector<uint32_t> SiteVector;
            /*! Base BarcodeHelper constructor */
            BarcodeHelper(const std::string &barcodeEnableStr, curi::plugins::equipment &equip, const bool siteTranslation = false, curi::LoggerBase *logger = 0);
            virtual ~BarcodeHelper() {};
            /*! Calls the appropriate method based on the "BarcodeEnable" curi_conf.xml token. */
            virtual void process2DID(const SiteVector &sitesFromRobot);

            virtual uint32_t barcodeErrorBin() const;
            virtual void setBarcodeErrorBin(const uint32_t errorBin);

            typedef std::set<std::string> SupportedProtocolsSet;
            static const SupportedProtocolsSet &stockSupportedProtocols();
        protected:
            virtual void sendBarcodeErrorBinInfo(const SiteVector &sitesFromRobot);
            virtual void getAndSendBarcodeData(const SiteVector &sitesFromRobot);
            virtual void getAndSend2DIDData(const SiteVector &sitesFromRobot);
            virtual void getAndSendMaterialIDData(const SiteVector &sitesFromRobot);
            virtual void getAndSendCCDDataQueryPerSite(const SiteVector &sitesFromRobot);
            virtual void getAndSendCCDDataSingleQuery(const SiteVector &sitesFromRobot);
            virtual void getAndSendCCDDataCommon(const std::vector< std::pair< int, std::string> > &ccds);
            virtual void getAndSendOcrData(const SiteVector &sitesFromRobot);
            virtual void getAndSendBarcodeNumber(const SiteVector &sitesFromRobot);
            virtual void getAndSendScanStringData(const SiteVector &sitesFromRobot);
            virtual void getAndSendSNData(const SiteVector &sitesFromRobot);
            virtual void updateBarcodeStringsForScanStrSNCCD(const std::vector<std::string> &ccds);
            virtual void getSitesForScanStrSN(const SiteVector &sitesFromRobot, const std::string &query, std::vector<std::string> &ccds);
            virtual void getAndSendCCDDataSingleQueryLC(const SiteVector &sitesFromRobot);
            virtual void getAndSendHVCData(const SiteVector &sitesFromRobot);
            virtual void getAndSendCZBarcodeData(const SiteVector &sitesFromRobot);

            /// For checksums computation in getAndSendBarcodeNumber()
            inline int barcodeNumberProtocolChecksum(const std::string& data) {
                return std::accumulate(data.begin(), data.end(), 0) % 128;
            }
            /// the value of the "BarcodeEnable" variable
            const std::string _barcodeEnableStr;
            /// reference to the curi::plugins::equipment to which this BarcodeHelper belongs
            equipment &_equip;
            /// whether or not to use the "Equipment Site Translation" variable
            const bool _useSiteTranslation;
            /// reference to the logger object associated with this BarcodeHelper
            curi::LoggerBase &_logger;

        private:
            BarcodeHelper(const BarcodeHelper &);
            BarcodeHelper &operator=(const BarcodeHelper &);
        };
    }
}
#endif // __CMOS_CURI_BARCODE_CLASS__
