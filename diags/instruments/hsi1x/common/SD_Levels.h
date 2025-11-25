#pragma once

#include "dev/DcvTaskBase.h"
#include "dev/DcvReg.h"
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource



class SD_SwingTest : public LTXC::DCVAPI::DcvTaskBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&) {};
		virtual void TaskCleanup(const utl_IPinML&);
		SD_SwingTest(){};

	private:

		int dcvModeInt;

		bool runtest(const utl_IPinML& iPins, int dcvMode);

};




class SD_CommonModeTest : public LTXC::DCVAPI::DcvTaskBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&) {};
		virtual void TaskCleanup(const utl_IPinML&);
		SD_CommonModeTest(){};

	private:

		int dcvModeInt;

		bool measVdac(const LTXC::Core::Resource groupRsrc,
				int testID,
				double expected,
				double loLimit,
				double hiLimit,
				const std::stringstream &dlogMsg,
				bool simulation);

		void connectCMDac2Thctl(const LTXC::Core::Resource groupRsrc, bool connect);

		bool runtest(const utl_IPinML& iPins, int dcvMode);

};


class SD_VodTest : public LTXC::DCVAPI::DcvTaskBase
{
	public:
		virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
		virtual void TaskSetup(const utl_IPinML&) {};
		virtual void TaskCleanup(const utl_IPinML&);
		SD_VodTest(){};

	private:

		bool runtest(const utl_IPinML& iPins, int dcvMode);

};