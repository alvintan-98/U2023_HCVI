#pragma once
namespace LTXC {
	int const MAX_CHANNELS_PER_HMM_PORT(2);
	int const MAX_PORTS_PER_HMM(4);
	int const MAX_CHANNELS_PER_HMM(MAX_CHANNELS_PER_HMM_PORT * MAX_PORTS_PER_HMM);

	// Lower case to match IU names in OpTool/Help/AboutThisTester
	char const IU_NAME_HMM[] = "rf_hmm";

	char const *const UTL_BOARD_NAME_HMM = "RF_HMM";
	char const *const UTL_HWTYPE_HMM = "HMM"; // original hw type
}
