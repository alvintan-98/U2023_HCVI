
#if !defined(_SAMPLE_DATA_H_)
#define _SAMPLE_DATA_H_

// Arbitrary data patterns used in the FXTMP burst read test.
// These patterns were chosen to cause a lot of switching on the databus, and
// to stress the DRAM and/or FPGA power supply.

const unsigned int pattern1[] = {
	0xFFFFFFFF,
	0xFFFFFFFF,
	0xFFFFFFFF,
	0xFFFFFFFF,
	0x00000000,
	0x00000000,
	0x00000000,
	0x00000000,
};
const unsigned int NUM_PATTERN1 = sizeof(pattern1) / sizeof(pattern1[0]) ;

const unsigned int pattern2[] = {
	0xFFFFFFFF,
	0x00000000,
	0xFFFFFFFF,
	0x00000000,
	0xFFFFFFFF,
	0x00000000,
	0xFFFFFFFF,
	0x00000000,
	0x00000000,
	0xFFFFFFFF,
	0x00000000,
	0xFFFFFFFF,
	0x00000000,
	0xFFFFFFFF,
	0x00000000,
	0xFFFFFFFF,
};
const unsigned int NUM_PATTERN2 = sizeof(pattern2) / sizeof(pattern2[0]) ;

#endif   // _SAMPLE_DATA_H_
