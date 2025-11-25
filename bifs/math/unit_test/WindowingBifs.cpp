#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>

static FloatS1D GenerateWindow(IntS NumberOfSamples, FloatS1D values)
{
	FloatS sqr_sum(0);
	FloatS scale_factor(0);
	FloatS1D result_f(NumberOfSamples, 0);
	FloatS1D result_t(NumberOfSamples, 0);
	for (int i = 0; i < values.GetSize(); ++i)
	{
		result_f[i] = values[i];
	}
	result_t = MATH.InverseFFT(result_f);
    result_t.Resize(NumberOfSamples);
	for (int i = 0; i < NumberOfSamples; ++i)
	{
		sqr_sum += result_t[i] * result_t[i];
	}
	if (sqr_sum == 0)
	{
		scale_factor = 1;
	}
	else
	{
		scale_factor = sqrt(static_cast<double>(NumberOfSamples / sqr_sum));
	}
	for (int i = 0; i < NumberOfSamples; ++i)
	{
		result_t[i] *= scale_factor;
	}
	return result_t;
}

// Tests the BartlettWindow function for single-site
TEST(BartlettWindow_UnsignedS)
{
	// Check error when input parameter is 0
	FloatS1D result_wrong1 = MATH.BartlettWindow(UnsignedS(0));
	CHECK_EQUAL(0, result_wrong1.GetSize());
	// Check error when input parameter is 1
	result_wrong1 = MATH.BartlettWindow(UnsignedS(1));
	CHECK_EQUAL(1.0, result_wrong1[0]);
	// the test calls the BartlettWindow function in a loop with parameter
	// NumberOfSamples from 5 to 64
	for (UnsignedS NumberOfSamples = 5; NumberOfSamples < 64; ++NumberOfSamples)
	{
		FloatS1D result = MATH.BartlettWindow(NumberOfSamples);

		double diff = result[1] - result[0];
		for (int j = 1; j < NumberOfSamples; ++j)
		{
			if (NumberOfSamples % 2 != 0 && j == NumberOfSamples / 2 + 1)
			{
				CHECK_CLOSE(result[j], result[j - 1], 1e-7);
			}
			else
			{
				CHECK_CLOSE(diff, fabsf(result[j] - result[j - 1]), 1e-7);
			}
		}
	}

	// Check error when input parameter is 1
	result_wrong1 = MATH.BartlettWindow(1);
	CHECK_EQUAL(1.0, result_wrong1[0]);
	// the test calls the BartlettWindow function in a loop with parameter
	// uiNumberOfSamples from 5 to 64
	for (unsigned int uiNumberOfSamples = 5; uiNumberOfSamples < 64; ++uiNumberOfSamples)
	{
		FloatS1D result = MATH.BartlettWindow(uiNumberOfSamples);

		double diff = result[1] - result[0];
		for (int j = 1; j < uiNumberOfSamples; ++j)
		{
			if (uiNumberOfSamples % 2 != 0 && j == uiNumberOfSamples / 2 + 1)
			{
				CHECK_CLOSE(result[j], result[j - 1], 1e-7);
			}
			else
			{
				CHECK_CLOSE(diff, fabsf(result[j] - result[j - 1]), 1e-7);
			}
		}
	}
}
	

// Tests the BlackmanWindow function for single-site
TEST(BlackmanWindow_UnsignedS)
{
	// Check error when input parameter is 0
	FloatS1D result_wrong1 = MATH.BlackmanWindow(UnsignedS(0));
	CHECK_EQUAL(0, result_wrong1.GetSize());
	IntS NumberOfSamples;

	FloatS1D values(5);
	values[0] = 0.42;
	values[1] = 0;
	values[2] = -0.5;
	values[3] = 0;
	values[4] = 0.08;
	// the test calls the BlackmanWindow function in a loop with parameter
	// NumberOfSamples from 6 to 1024
	for (NumberOfSamples = 6; NumberOfSamples < 64; ++NumberOfSamples)
	{
		FloatS1D result = MATH.BlackmanWindow(NumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(NumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, NumberOfSamples, 1e-11);
	}

	// Check error when input parameter is 1
	result_wrong1 = MATH.BlackmanWindow(1);
	CHECK_EQUAL(1.0, result_wrong1[0]);

	int iNumberOfSamples;
	// the test calls the BlackmanWindow function in a loop with parameter
	// iNumberOfSamples from 6 to 1024
	for (iNumberOfSamples = 6; iNumberOfSamples < 64; ++iNumberOfSamples)
	{
		FloatS1D result = MATH.BlackmanWindow(iNumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(iNumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, iNumberOfSamples, 1e-11);
	}
}

// Tests the BlackmanHarrisWindow function for single-site
TEST(BlackmanHarrisWindow_UnsignedS)
{
	// Check error when input parameter is 0
	FloatS1D result_wrong1 = MATH.BlackmanHarrisWindow(UnsignedS(0));
	CHECK_EQUAL(0, result_wrong1.GetSize());
	IntS NumberOfSamples;

	FloatS1D values(7);
	values[0] = 0.35875;
	values[1] = 0;
	values[2] = -0.48829;
	values[3] = 0;
	values[4] = 0.14128;
	values[5] = 0;
	values[6] = -0.01168;
	// the test calls the BlackmanHarrisWindow function in a loop with parameter
	// NumberOfSamples from 8 to 16
	for (NumberOfSamples = 8; NumberOfSamples < 64; ++NumberOfSamples)
	{
		FloatS1D result = MATH.BlackmanHarrisWindow(NumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(NumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, NumberOfSamples, 1e-13);
	}

	// Check error when input parameter is 1
	result_wrong1 = MATH.BlackmanHarrisWindow(1);
	CHECK_EQUAL(1.0, result_wrong1[0]);

	int iNumberOfSamples;
	// the test calls the BlackmanHarrisWindow function in a loop with parameter
	// iNumberOfSamples from 8 to 16
	for (iNumberOfSamples = 8; iNumberOfSamples < 64; ++iNumberOfSamples)
	{
		FloatS1D result = MATH.BlackmanHarrisWindow(iNumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(iNumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, iNumberOfSamples, 1e-13);
	}
}

// Tests the HammingWindow function for single-site
TEST(HammingWindow_UnsignedS)
{
	// Check error when input parameter is 0
	FloatS1D result_wrong1 = MATH.HammingWindow(UnsignedS(0));
	CHECK_EQUAL(0, result_wrong1.GetSize());
	IntS NumberOfSamples;

	FloatS1D values(3);
	values[0] = 0.54;
	values[1] = 0;
	values[2] = -0.46;
	// the test calls the HammingWindow function in a loop with parameter
	// NumberOfSamples from 6 to 64
	for (NumberOfSamples = 6; NumberOfSamples < 64; ++NumberOfSamples)
	{
		FloatS1D result = MATH.HammingWindow(NumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(NumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, NumberOfSamples, 1e-13);
	}

	// Check error when input parameter is 1
	result_wrong1 = MATH.HammingWindow(1);
	CHECK_EQUAL(1, result_wrong1.GetSize());

	int iNumberOfSamples;
	// the test calls the HammingWindow function in a loop with parameter
	// iNumberOfSamples from 6 to 64
	for (iNumberOfSamples = 6; iNumberOfSamples < 64; ++iNumberOfSamples)
	{
		FloatS1D result = MATH.HammingWindow(iNumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(iNumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, iNumberOfSamples, 1e-13);
	}
}

// Tests the HanningWindow function for single-site
TEST(HannWindow_UnsignedS)
{
	// Check error when input parameter is 0
	FloatS1D result_wrong1 = MATH.HannWindow(UnsignedS(0));
	CHECK_EQUAL(0, result_wrong1.GetSize());
	IntS NumberOfSamples;

	FloatS1D values(3);
	values[0] = 0.5;
	values[1] = 0;
	values[2] = -0.5;
	// the test calls the HanningWindow function in a loop with parameter
	// NumberOfSamples from 6 to 64
	for (NumberOfSamples = 6; NumberOfSamples < 64; ++NumberOfSamples)
	{
		FloatS1D result = MATH.HannWindow(NumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(NumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, NumberOfSamples, 1e-13);
	}

	// Check error when input parameter is 1
	result_wrong1 = MATH.HannWindow(1);
	CHECK_EQUAL(1, result_wrong1.GetSize());

	int iNumberOfSamples;
	// the test calls the HanningWindow function in a loop with parameter
	// iNumberOfSamples from 6 to 64
	for (iNumberOfSamples = 6; iNumberOfSamples < 64; ++iNumberOfSamples)
	{
		FloatS1D result = MATH.HannWindow(iNumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(iNumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, iNumberOfSamples, 1e-13);
	}
}

// Tests the Blackman3TermWindow function for single-site
TEST(Blackman3TermWindow_UnsignedS)
{
	// Check error when input parameter is 0
	FloatS1D result_wrong1 = MATH.Blackman3TermWindow(UnsignedS(0));
	CHECK_EQUAL(0, result_wrong1.GetSize());
	IntS NumberOfSamples;

	FloatS1D values(5);
	values[0] = 0.42323;
	values[1] = 0;
	values[2] = -0.49755;
	values[3] = 0;
	values[4] = 0.07922;
	// the test calls the Blackman3TermWindow function in a loop with parameter
	// NumberOfSamples from 6 to 16
	for (NumberOfSamples = 6; NumberOfSamples < 64; ++NumberOfSamples)
	{
		FloatS1D result = MATH.Blackman3TermWindow(NumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(NumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, NumberOfSamples, 1e-13);
	}

	// Check error when input parameter is 1
	result_wrong1 = MATH.Blackman3TermWindow(1);
	CHECK_EQUAL(1.0, result_wrong1[0]);

	int iNumberOfSamples;
	// the test calls the Blackman3TermWindow function in a loop with parameter
	// iNumberOfSamples from 6 to 16
	for (iNumberOfSamples = 6; iNumberOfSamples < 64; ++iNumberOfSamples)
	{
		FloatS1D result = MATH.Blackman3TermWindow(iNumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(iNumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, iNumberOfSamples, 1e-13);
	}
}

// Tests the RosenfeldWindow function for single-site
TEST(RosenfeldWindow_UnsignedS)
{
	// Check error when input parameter is 0
	FloatS1D result_wrong1 = MATH.RosenfeldWindow(UnsignedS(0));
	CHECK_EQUAL(0, result_wrong1.GetSize());
	IntS NumberOfSamples;

	FloatS1D values(5);
	values[0] = 0.762;
	values[1] = 0;
	values[2] = -1.00;
	values[3] = 0;
	values[4] = 0.238;
	// the test calls the RosenfeldWindow function in a loop with parameter
	// NumberOfSamples from 6 to 64
	for (NumberOfSamples = 6; NumberOfSamples < 32; ++NumberOfSamples)
	{
		FloatS1D result = MATH.RosenfeldWindow(NumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(NumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, NumberOfSamples, 1e-14);
	}

	// Check error when input parameter is 1
	result_wrong1 = MATH.RosenfeldWindow(1);
	CHECK_EQUAL(1.0, result_wrong1[0]);

	int iNumberOfSamples;
	// the test calls the RosenfeldWindow function in a loop with parameter
	// NumberOfSamples from 6 to 64
	for (iNumberOfSamples = 6; iNumberOfSamples < 32; ++iNumberOfSamples)
	{
		FloatS1D result = MATH.RosenfeldWindow(iNumberOfSamples);
		FloatS1D resultGenerated = GenerateWindow(iNumberOfSamples, values);
		CHECK_ARRAY_CLOSE(result, resultGenerated, iNumberOfSamples, 1e-14);
	}
}


static bool SetupSites()
{
	int NUM_LOADED_SITES = 4;

	SITE arr1[MAX_SUPPORTED_SITES];

	arr1[0] = SITE_1;
	arr1[1] = SITE_2;
	arr1[2] = SITE_3;
	arr1[3] = SITE_4;

	utl_Sites::SetLoadedSites(arr1, NUM_LOADED_SITES);

	return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);


