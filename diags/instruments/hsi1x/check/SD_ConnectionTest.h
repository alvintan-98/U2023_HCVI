#pragma once

#include "dev/DcvTaskBase.h"
//#include "../common/SD1_DiagUtil.h"
#include "dev/DcvReg.h"
#include <sstream>
#include "UnisonDiag.h"  // For utl_IPinML, FloatS, etc.


class SD_ConnectionTest : public LTXC::DCVAPI::DcvTaskBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&) {};
		virtual void TaskCleanup(const utl_IPinML&);
		SD_ConnectionTest();

	private:

		// generic parameters
		int verbose;
		bool isSim;
		int dcvModeInt;

		bool runtest(const utl_IPinML& iPins, int dcvMode);
		bool testTxDCConnectionPath(const utl_IPinML& iPinsTx, PinML& pinMLTx, int slot);
		bool testTxACConnectionPath(const utl_IPinML& iPinsTx, PinML& pinMLTx, int slot);
		bool testTxCMConnectionPath(const utl_IPinML& iPinsTx, PinML& pinMLTx, int slot);
		bool testDutSafeConnectionPath(const utl_IPinML& iPinsTx, PinML& pinMLTx, int slot);

		// Basic test limits, ID, and message structure
		double txDCIopen4mAExpect;
		double txDCIopen4mALoLimit;
		double txDCIopen4mAHiLimit;
		int txDCIopen4mADlogId;
		std::stringstream txDCIopen4mADlogMsg;

		double txDCVopenExpect;
		double txDCVopenLoLimit;
		double txDCVopenHiLimit;
		int txDCVopenDlogId;
		std::stringstream txDCVopenDlogMsg;

		double txDCIloadExpect;
		double txDCIloadLoLimit;
		double txDCIloadHiLimit;
		int txDCIloadDlogId;
		std::stringstream txDCIloadDlogMsg;

		double txDCVloadExpect;
		double txDCVloadLoLimit;
		double txDCVloadHiLimit;
		int txDCVloadDlogId;
		std::stringstream txDCVloadDlogMsg;

		double txDCRdcpathExpect;
		double txDCRdcpathLoLimit;
		double txDCRdcpathHiLimit;
		int txDCRdcpathDlogId;
		std::stringstream txDCRdcpathDlogMsg;

		double txDCIopen40uAExpect;
		double txDCIopen40uALoLimit;
		double txDCIopen40uAHiLimit;
		int txDCIopen40uADlogId;
		std::stringstream txDCIopen40uADlogMsg;

		double txDCIpmuopenRawExpect;
		double txDCIpmuopenRawLoLimit;
		double txDCIpmuopenRawHiLimit;
		int txDCIpmuopenRawDlogId;
		std::stringstream txDCIpmuopenRawDlogMsg;

		double txDCIpmuopenExpect;
		double txDCIpmuopenLoLimit;
		double txDCIpmuopenHiLimit;
		int txDCIpmuopenDlogId;
		std::stringstream txDCIpmuopenDlogMsg;

		double txDCIdcopenRawExpect;
		double txDCIdcopenRawLoLimit;
		double txDCIdcopenRawHiLimit;
		int txDCIdcopenRawDlogId;
		std::stringstream txDCIdcopenRawDlogMsg;

		double txDCIdcopenExpect;
		double txDCIdcopenLoLimit;
		double txDCIdcopenHiLimit;
		int txDCIdcopenDlogId;
		std::stringstream txDCIdcopenDlogMsg;

		double txACVcapExpect;
		double txACVcapLoLimit;
		double txACVcapHiLimit;
		int txACVcapDlogId;
		std::stringstream txACVcapDlogMsg;

		double txACIopen40uAExpect;
		double txACIopen40uALoLimit;
		double txACIopen40uAHiLimit;
		int txACIopen40uADlogId;
		std::stringstream txACIopen40uADlogMsg;

		double txACIacopenRawExpect;
		double txACIacopenRawLoLimit;
		double txACIacopenRawHiLimit;
		int txACIacopenRawDlogId;
		std::stringstream txACIacopenRawDlogMsg;

		double txACIacopenExpect;
		double txACIacopenLoLimit;
		double txACIacopenHiLimit;
		int txACIacopenDlogId;
		std::stringstream txACIacopenDlogMsg;

		double txCMIopenExpect;
		double txCMIopenLoLimit;
		double txCMIopenHiLimit;
		int txCMIopenDlogId;
		std::stringstream txCMIopenDlogMsg;

		double txCMVcmdacExpect;
		double txCMVcmdacLoLimit;
		double txCMVcmdacHiLimit;
		int txCMVcmdacDlogId;
		std::stringstream txCMVcmdacDlogMsg;

		double txCMIdacloadExpect;
		double txCMIdacloadLoLimit;
		double txCMIdacloadHiLimit;
		int txCMIdacloadDlogId;
		std::stringstream txCMIdacloadDlogMsg;

		double txCMVdacloadExpect;
		double txCMVdacloadLoLimit;
		double txCMVdacloadHiLimit;
		int txCMVdacloadDlogId;
		std::stringstream txCMVdacloadDlogMsg;

		double txCMRcmdacExpect;
		double txCMRcmdacLoLimit;
		double txCMRcmdacHiLimit;
		int txCMRcmdacDlogId;
		std::stringstream txCMRcmdacDlogMsg;

		double txCMVcmExpect;
		double txCMVcmLoLimit;
		double txCMVcmHiLimit;
		int txCMVcmDlogId;
		std::stringstream txCMVcmDlogMsg;

		double txCMIcmloadExpect;
		double txCMIcmloadLoLimit;
		double txCMIcmloadHiLimit;
		int txCMIcmloadDlogId;
		std::stringstream txCMIcmloadDlogMsg;

		double txCMVcmloadExpect;
		double txCMVcmloadLoLimit;
		double txCMVcmloadHiLimit;
		int txCMVcmloadDlogId;
		std::stringstream txCMVcmloadDlogMsg;

		double txCMRcmpathExpect;
		double txCMRcmpathLoLimit;
		double txCMRcmpathHiLimit;
		int txCMRcmpathDlogId;
		std::stringstream txCMRcmpathDlogMsg;
		std::stringstream txCMRcmpathDeltaDlogMsg;

		double txCMIopen40uAExpect;
		double txCMIopen40uALoLimit;
		double txCMIopen40uAHiLimit;
		int txCMIopen40uADlogId;
		std::stringstream txCMIopen40uADlogMsg;

		double txCMIcmopenRawExpect;
		double txCMIcmopenRawLoLimit;
		double txCMIcmopenRawHiLimit;
		int txCMIcmopenRawDlogId;
		std::stringstream txCMIcmopenRawDlogMsg;

		double txCMIcmopenExpect;
		double txCMIcmopenLoLimit;
		double txCMIcmopenHiLimit;
		int txCMIcmopenDlogId;
		std::stringstream txCMIcmopenDlogMsg;

        double dutIdisconExpect;
        double dutIdisconLoLimit;
        double dutIdisconHiLimit;
        int dutIdisconDlogId;
        std::stringstream dutIdisconDlogMsg;
        
        double dutIopenRawExpect;
        double dutIopenRawLoLimit;
        double dutIopenRawHiLimit;
        int dutIopenRawDlogId;
        std::stringstream dutIopenRawDlogMsg;
        
        double dutIopenExpect;
        double dutIopenLoLimit;
        double dutIopenHiLimit;
        int dutIopenDlogId;
        std::stringstream dutIopenDlogMsg;
        
        double dutIcloseRawExpect;
        double dutIcloseRawLoLimit;
        double dutIcloseRawHiLimit;
        int dutIcloseRawDlogId;
        std::stringstream dutIcloseRawDlogMsg;
        
        double dutIcloseExpect;
        double dutIcloseLoLimit;
        double dutIcloseHiLimit;
        int dutIcloseDlogId;
        std::stringstream dutIcloseDlogMsg;
        
        double dutVcloseRawExpect;
        double dutVcloseRawLoLimit;
        double dutVcloseRawHiLimit;
        int dutVcloseRawDlogId;
        std::stringstream dutVcloseRawDlogMsg;
        
        double dutVdisconnExpect;
        double dutVdisconnLoLimit;
        double dutVdisconnHiLimit;
        int dutVdisconnDlogId;
        std::stringstream dutVdisconnDlogMsg;
        
        double dutVcloseExpect;
        double dutVcloseLoLimit;
        double dutVcloseHiLimit;
        int dutVcloseDlogId;
        std::stringstream dutVcloseDlogMsg;
        
        double rdutSafeExpect;
        double rdutSafeLoLimit;
        double rdutSafeHiLimit;
        int rdutSafeDlogId;
        std::stringstream rdutSafeDlogMsg;
        
        int dutStatePatternDlogId;

};
