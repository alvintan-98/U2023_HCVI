////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  UTL_ParSearchTest.cpp
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>
#include "Unison.h"
#include "UTL_ParSearch.h"
#include <UTL_ModelInterface.h>

using namespace std;

static const char *Seq1 = "SetupVLSI";
static const char *LB1 = "Site8";
static const char *Th1 = "Th1";
static const char *Th2 = "Th2";
static const char *Th3 = "Th3";

// ***************************************************************************** 

// ***************************************************************************** 
// The SUT uses the application callback to send results back to the UTL_ParSearch
// object. Each individual test below creates a BoolM1D variable that is installed
// here and is then played out in sequence, emulating the results from a test.

static BoolM1D CBSteps;
static int CBIndex = 0;

void InstallCBSteps(const BoolM1D &steps)
{
	CBSteps = steps;
	CBIndex = 0;
}

BoolM CallBackFunc1()
{
// cout << "    Step " << CBIndex << " = " << CBSteps[CBIndex] << endl;
	BoolM ret = CBSteps[CBIndex++];
 	return ret;
}

static std::vector<FloatM> CallValues;
BoolM CallBackFunc2()
{
	CallValues.emplace_back("nt5");
 	return true;
}

// ***************************************************************************** 
// CalcBinarySteps figures out the number of binary search steps based on the
// number of points in the Axis.

static int CalcBinarySteps(int nsteps, double reso)
{
	int val = 1;
	for (int ii = 0; ii < 24; ii++) {
		if (val >= nsteps) {
			if (reso > 1.0) {
				int reso_bits = CalcBinarySteps(int(reso + 0.999), 1.0);
				return ii - reso_bits;
			}
			return ii;
		}
		val *= 2;
	}
 	return 24;
}

// ***************************************************************************** 
// CalcBinary builds a BoolS1D representing the results of a Binary search for
// a specified transition. It will start with either a pass or fail based on the
// specified state variable.

static BoolS1D CalcBinary(int percent, int nbits, bool state)
{
	BoolS1D ret(nbits + 2, state);
	double target = percent;
	double value = 0;
	double delta = 100;
	for (int ii = 0; ii < nbits + 2; ii++) {
		bool nstate = (value < target) ? state : !state;
		ret[ii] = nstate;
		if (state == nstate)
			value += delta;
		else
			value -= delta;
		delta /= 2.0;
	}
// fprintf(stdout, "    CalcBinary(%d, %d, %d)\n", percent, nbits, state);
// for (int zz = 0; zz < nbits + 2; zz++)
// fprintf(stdout, "        ret[%d] = %d\n", zz, ret[zz]);
	return ret;
}

// ***************************************************************************** 
// MergeBinarySerial will open up the return results to emulate the serial execution
// behavior on a Binary search. The engine executes everything together until sites
// split off and then executes the split off serially.

static BoolM1D MergeBinarySerial(const BoolM1D &val, int max_possible = -1)
{
	int npoints = 0;
	int Arr[1024];
	int len = val.GetSize();
	int ii = 0, last_hg = -1;
				// transfer everything that is the same across all sites
	BoolM Match = val[0];
	Arr[npoints++] = 0;
	for (ii = 1; ii < len; ii++) {
		int cnt = 0;
		BoolM RefMatch = Match.Equal(val[ii]);
		bool all_match = true, match;
		for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
			if (cnt++ == 0)
				match = RefMatch[*s1];
			if (RefMatch[*s1] != match)
				all_match = false;
		}
		Arr[npoints++] = ii;
		last_hg = ii;
		if (all_match == false)				// serialization starts after the first test where they don't match
			break;
	}
        int split_at = npoints;
	int nsites = ActiveSites.GetLargestSite();
	int RefSite[MAX_SUPPORTED_SITES];
	memset(RefSite, 0, nsites * sizeof(SITE));
	int Hash[MAX_SUPPORTED_SITES];
	int num_groups = 1;
	int si = 0;
	for (si = 0; si < nsites; si++)
		Hash[si] = (RefSite[si] << 1) | int(val[SITE(si+1)][last_hg]);
	for (si = 0; si < nsites; si++) {
		for (int si2 = 0; si2 < si; si2++) {
			if (Hash[si2] == Hash[si]) {
				RefSite[si] = RefSite[si2];
				break;
			}
		}
		if (Hash[RefSite[si]] != Hash[si]) {
			num_groups++;
			RefSite[si] = si;
		}
	}
        for (ii = last_hg + 1; ii < len; ii++) {
		for (int zz = 0; zz < num_groups; zz++)
			Arr[npoints++] = ii;
		for (si = 0; si < nsites; si++)
			Hash[si] = (RefSite[si] << 1) | int(val[SITE(si+1)][ii]);
		for (si = 0; si < nsites; si++) {
			for (int si2 = 0; si2 < si; si2++) {
				if (Hash[si2] == Hash[si]) {
					RefSite[si] = RefSite[si2];
					break;
				}
			}
			if (Hash[RefSite[si]] != Hash[si]) {
				num_groups++;
				RefSite[si] = si;
			}
		}
	}
	BoolM1D ret(npoints);
	for (ii = 0; ii < npoints; ii++) {
		ret.SetValue(ii, val[Arr[ii]]);
// if (ii == split_at)
// cout << "-----" << endl;
// cout << "ret[" << ii << "] = " << ret[ii] << endl;
	}
	return ret;
}

// ***************************************************************************** 
// CalcLinear builds a BoolS1D representing the results of a Linear search for
// a specified transition. It will start with either a pass or fail based on the
// specified state variable.

static BoolS1D CalcLinear(int percent, int nsteps, bool state)
{
	BoolS1D ret(nsteps + 1, state);
        double step = 100.0 / nsteps;
	double target = percent;
	double value = 0.0;
	for (int ii = 0; ii <= nsteps; ii++) {
		ret[ii] = (value < target) ? state : !state;
		value += step;
	}
	return ret;
}

// ***************************************************************************** 
// CalcLinLin builds a BoolS1D representing the results of a Linear-Linear search for
// a specified transition. It will start with either a pass or fail based on the
// specified state variable. The LIN_LIN algorithm does a coarse search to 5% of the
// range, backs up to the last known state (pass or fail) towards zero and subtracts
// 3 more (for jitter reasons), and then does a fine search to find the edge.

static BoolS1D CalcLinLin(int percent, int nsteps, bool state)
{
	bool temp[1024];
	int ii = 0;
        double step = double(nsteps) / 20.0;
	int num_fine = nsteps / 10;
	double target = percent;
	double value = 0.0;
	int ind = 0;
	for (ii = 0; ii <= nsteps; ii++) {
		temp[ind++] = (value < target) ? state : !state;
		if (value >= target)
			break;
		value += step;
	}
	value -= (step + 3);
	int start_fine = ind;
	for (; ii < nsteps; ii++) {
		temp[ind++] = (value < target) ? state : !state;
		value += 1.0;
	}
	BoolS1D ret(ind + 1, state);
	for (ii = 0; ii <= ind; ii++)
		ret[ii] = temp[ii];

// 	for (ii = 0; ii <= ind; ii++) {
//		if (ii == start_fine) fprintf(stdout, " ");
//		fprintf(stdout, "%c", (ret[ii] == true) ? 'T' : 'F');
//	}
//	fprintf(stdout, "\n");
	return ret;
}

// ***************************************************************************** 
// The MergeLinLin function fixes a grouping of different LIN_LIN streams so they
// play out together in the search algorithm. The coarse search will continue until
// all streams converge.

static BoolM1D MergeLinLin(const BoolM1D &val, int max_possible = -1)
{
	int starts[MAX_SUPPORTED_SITES];
	memset(starts, char(-1), sizeof(starts));
	int len = val.GetSize();
	int max_start = -1, ii = 0;
	SiteIter s1;
	for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		bool ref = val[*s1][0];
		for (ii = 1; ii < len; ii++) {
			if (val[*s1][ii] != ref) {
				starts[*s1] = ii + 1;
				if (ii >= max_start)
					max_start = ii + 1;
				break;
			}
		}
		if (starts[*s1] < 0) {
			starts[*s1] = max_possible;
			if (max_possible > max_start)
				max_start = max_possible;
		}
	}
	BoolM1D ret(len, false);
	for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
		for (ii = 0; ii < starts[*s1]; ii++)
			ret[*s1][ii] = val[*s1][ii];
		if (starts[*s1] < max_start) {
			bool state = val[*s1][starts[*s1] - 1];
			for (ii = starts[*s1]; ii < max_start; ii++)
				ret[*s1][ii] = state;
		}
		int offset = max_start - starts[*s1];
		for (ii = max_start; ii < len; ii++)
			ret[*s1][ii] = val[*s1][ii - offset];
//		fprintf(stdout, "Site %d: ", *s1);
//		for (ii = 0; ii < len; ii++) {
//			if (ii == max_start)
//				fprintf(stdout, " ");
//			fprintf(stdout, "%c", (ret[*s1][ii] == true) ? 'T' : 'F');
//		}
//		fprintf(stdout, "\n");	
	}
	return ret;
}

// ***************************************************************************** 
// CalcBinLin builds a BoolS1D representing the results of a Binary-Linear search for
// a specified transition. It will start with either a pass or fail based on the
// specified state variable. The BIN_LIN algorithm does a binary search to 5% of the
// range, backs up to the last known state (pass or fail) towards zero and subtracts
// 3 more (for jitter reasons), and then does a fine search to find the edge.

static BoolS1D CalcBinLin(int percent, int nsteps, bool state)
{
	double reso = double(nsteps)/20.0;
	int nbits = CalcBinarySteps(nsteps, reso) + 2;
	int ii = 0;
	double target = percent;
	double value = 0.0;
	bool temp[1024];
	int ind = 0;
	double lp = 0.0;
	double delta = nsteps;
	for (ii = 0; ii < nbits; ii++) {
		bool nstate = (value < target) ? state : !state;
		temp[ind++] = nstate;
		if (nstate == state)
			lp = value;
		if (state == nstate)
			value += delta;
		else
			value -= delta;
		delta /= 2.0;
	}
	int start_lin = ind;
	int loc = (int)lp - 3;
// fprintf(stdout, "loc = %d, lp = %g, state = %d\n", loc, lp, state);
	if (loc < 0) loc = 0;
	value = loc;
	for (ii = 0; ii < nsteps / 6; ii++) {
		temp[ind++] = (value < target) ? state : !state;
		value += 1.0;
	}
	BoolS1D ret(ind + 1, false);
 	for (ii = 0; ii <= ind; ii++)
		ret[ii] = temp[ii];
// 	for (ii = 0; ii <= ind; ii++) {
//		if (ii == start_lin) fprintf(stdout, " ");
//		fprintf(stdout, "%c", (ret[ii] == true) ? 'T' : 'F');
//	}
//	fprintf(stdout, "\n");
	return ret;
}

// ***************************************************************************** 
// CalcLinear builds a BoolS1D representing the results of a Linear search for
// a specified transition and state for the SEARCH_FAIL_TO_PASS and SEARCH_PASS_TO_FAIL
// algorithms. This create two transitions to insure the algorithm picks the correct
// transition.

static BoolS1D CalcLinear(int percent, int nsteps, bool state, bool do_pass)
{
	BoolS1D ret(nsteps + 1, state);
        double step = 100.0 / nsteps;
	double time1 = (percent < 50) ? percent : 101 - percent;
	double time2 = (percent < 50) ? 101 - percent : percent;
	bool rstate = (percent < 50) ? state : !state;
	if (do_pass == false)
		rstate = !rstate;
	double value = 0.0;
	for (int ii = 0; ii <= nsteps; ii++) {
		if ((value + 1e-12) < time1)
			ret[ii] = rstate;
		else if ((value + 1e-12) < time2)
			ret[ii] = !rstate;
		else
			ret[ii] = rstate;
		value += step;
	}
//	for (int ii = 0; ii <= nsteps; ii++)
//	  	fprintf(stdout, "%c", (ret[ii] == true) ? 'T' : 'F');
//	fprintf(stdout, "\n");
	return ret;
}

#define CloseM(v1, v2, mg)	((v1 > (v2 - mg)) && (v1 < (v2 + mg)))

// Test the SEARCH_BINARY algorithm
TEST(BinarySearch)
{
	{
		UnitTestSetupObjects setupObjects("SubF_10MHz_OnStart_0_4__0", Seq1);
		CHECK(setupObjects.Valid());
		Axis ax1("nt5_axis");
		int nsteps = ax1.GetNumberOfSteps();
		int nbinary = CalcBinarySteps(nsteps, 1.0);
		BoolS1D PF20 = CalcBinary(20, nbinary, true);
		BoolS1D PF39 = CalcBinary(39, nbinary, true);
		BoolS1D PF61 = CalcBinary(61, nbinary, true);
		BoolS1D PF77 = CalcBinary(77, nbinary, true);
		BoolS1D FP20 = CalcBinary(20, nbinary, false);
		BoolS1D FP39 = CalcBinary(39, nbinary, false);
		BoolS1D FP61 = CalcBinary(61, nbinary, false);
		BoolS1D FP77 = CalcBinary(77, nbinary, false);
		CallbackFunction func1(CallBackFunc1);
// All sites the same - pass to fail
		utl_ParSearch src1;
		src1.SetAxis(ax1);
		CHECK(src1.Ready() == true);
		CHECK(src1.GetNumSteps() == nsteps);

		BoolM1D Alg1 = PF20;		// 20% of scale
		InstallCBSteps(Alg1);
		SearchErrorsM err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		IntM PS = src1.GetPresentStep();
		IntM LPS = src1.GetLastPassStep();
		IntM LFS = src1.GetLastFailStep();
		CHECK(LPS == 19);
		CHECK(LFS == 20);
		FloatM PV = src1.GetValue();
		FloatM LP = src1.GetLastPass();
		FloatM LF = src1.GetLastFail();
		CHECK(CloseM(LP, 19e-9, 1e-12));
		CHECK(CloseM(LF, 20e-9, 1e-12));
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed

		Alg1 = PF39;		// Negative tests
		Alg1[SITE_1] = false;
		Alg1[SITE_5] = true;
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1[SITE_1] == SEARCH_NO_PASS);
		CHECK(err1[SITE_2] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_3] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_4] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_5] == SEARCH_NO_FAIL);
		CHECK(err1[SITE_6] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_7] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_8] == SEARCH_NO_ERRORS);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 38);
		CHECK(LFS[SITE_3] == 39);
		CHECK(LPS[SITE_4] == 38);
		CHECK(LFS[SITE_4] == 39);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 38);
		CHECK(LFS[SITE_7] == 39);
		CHECK(LPS[SITE_8] == 38);
		CHECK(LFS[SITE_8] == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 39e-9, 1e-12));
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_5]);

		Alg1 = PF39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 38);
		CHECK(LFS == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 38e-9, 1e-12));
		CHECK(CloseM(LF, 39e-9, 1e-12));

		Alg1 = PF61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 60);
		CHECK(LFS == 61);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 60e-9, 1e-12));
		CHECK(CloseM(LF, 61e-9, 1e-12));

		Alg1 = PF77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 76);
		CHECK(LFS == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 76e-9, 1e-12));
		CHECK(CloseM(LF, 77e-9, 1e-12));
// All sites the same - fail to pass
		Alg1 = FP20;		// 20% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 20);
		CHECK(LFS == 19);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 20e-9, 1e-12));
		CHECK(CloseM(LF, 19e-9, 1e-12));

		Alg1 = FP39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 39);
		CHECK(LFS == 38);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 39e-9, 1e-12));
		CHECK(CloseM(LF, 38e-9, 1e-12));

		Alg1 = FP61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 61);
		CHECK(LFS == 60);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 61e-9, 1e-12));
		CHECK(CloseM(LF, 60e-9, 1e-12));

		Alg1 = FP77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 77);
		CHECK(LFS == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 77e-9, 1e-12));
		CHECK(CloseM(LF, 76e-9, 1e-12));
// Each site different - pass to fail
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = PF61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_4] == 76);
		CHECK(LFS[SITE_4] == 77);
		CHECK(LPS[SITE_5] == 19);
		CHECK(LFS[SITE_5] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 60);
		CHECK(LFS[SITE_7] == 61);
		CHECK(LPS[SITE_8] == 76);
		CHECK(LFS[SITE_8] == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 77e-9, 1e-12));

// Each site different - fail to pass
		Alg1 = FP20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = FP61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 20);
		CHECK(LFS[SITE_1] == 19);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_3] == 61);
		CHECK(LFS[SITE_3] == 60);
		CHECK(LPS[SITE_4] == 77);
		CHECK(LFS[SITE_4] == 76);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_8] == 77);
		CHECK(LFS[SITE_8] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 76e-9, 1e-12));

// Each site different - both directions
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_4] == 76);
		CHECK(LFS[SITE_4] == 77);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_8] == 77);
		CHECK(LFS[SITE_8] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 76e-9, 1e-12));

		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_8] == 76);
		CHECK(LFS[SITE_8] == 77);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_4] == 77);
		CHECK(LFS[SITE_4] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 76e-9, 1e-12));

		// check callback function is called only twice when start/stop results are same
		CallValues.clear();
		CallbackFunction func2(CallBackFunc2);
		CHECK(src1.Execute(SEARCH_BINARY) == SEARCH_NO_FAIL);
		CHECK_EQUAL(2,         CallValues.size());
		CHECK_EQUAL(FloatM(0), CallValues[0]);     // 0ns
		CHECK(CloseM(CallValues[1], 1e-7, 1e-12)); // 100ns
	}
}

// Test the SEARCH_LINEAR algorithm
TEST(LinearSearch)
{
	{
		UnitTestSetupObjects setupObjects("SubF_10MHz_OnStart_0_4__0", Seq1);
		CHECK(setupObjects.Valid());
		Axis ax1("nt5_axis");
		int nsteps = ax1.GetNumberOfSteps();
		BoolS1D PF20 = CalcLinear(20, nsteps, true);
		BoolS1D PF39 = CalcLinear(39, nsteps, true);
		BoolS1D PF61 = CalcLinear(61, nsteps, true);
		BoolS1D PF77 = CalcLinear(77, nsteps, true);
		BoolS1D FP20 = CalcLinear(20, nsteps, false);
		BoolS1D FP39 = CalcLinear(39, nsteps, false);
		BoolS1D FP61 = CalcLinear(61, nsteps, false);
		BoolS1D FP77 = CalcLinear(77, nsteps, false);
		CallbackFunction func1(CallBackFunc1);
// All sites the same - pass to fail
		utl_ParSearch src1;
		src1.SetAxis(ax1);
		CHECK(src1.Ready() == true);
		CHECK(src1.GetNumSteps() == nsteps);

		BoolM1D Alg1 = PF20;		// 20% of scale
		InstallCBSteps(Alg1);
		SearchErrorsM err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		IntM PS = src1.GetPresentStep();
		IntM LPS = src1.GetLastPassStep();
		IntM LFS = src1.GetLastFailStep();
		CHECK(LPS == 19);
		CHECK(LFS == 20);
		FloatM PV = src1.GetValue();
		FloatM LP = src1.GetLastPass();
		FloatM LF = src1.GetLastFail();
		CHECK(CloseM(LP, 19e-9, 1e-12));
		CHECK(CloseM(LF, 20e-9, 1e-12));
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed

		Alg1 = PF39;		// Negative tests
		Alg1[SITE_1] = false;
		Alg1[SITE_5] = true;
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1[SITE_1] == SEARCH_NO_PASS);
		CHECK(err1[SITE_2] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_3] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_4] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_5] == SEARCH_NO_FAIL);
		CHECK(err1[SITE_6] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_7] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_8] == SEARCH_NO_ERRORS);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 38);
		CHECK(LFS[SITE_3] == 39);
		CHECK(LPS[SITE_4] == 38);
		CHECK(LFS[SITE_4] == 39);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 38);
		CHECK(LFS[SITE_7] == 39);
		CHECK(LPS[SITE_8] == 38);
		CHECK(LFS[SITE_8] == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 39e-9, 1e-12));
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_5]);

		Alg1 = PF39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 38);
		CHECK(LFS == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 38e-9, 1e-12));
		CHECK(CloseM(LF, 39e-9, 1e-12));

		Alg1 = PF61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 60);
		CHECK(LFS == 61);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 60e-9, 1e-12));
		CHECK(CloseM(LF, 61e-9, 1e-12));

		Alg1 = PF77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 76);
		CHECK(LFS == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 76e-9, 1e-12));
		CHECK(CloseM(LF, 77e-9, 1e-12));
// All sites the same - fail to pass
		Alg1 = FP20;		// 20% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 20);
		CHECK(LFS == 19);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 20e-9, 1e-12));
		CHECK(CloseM(LF, 19e-9, 1e-12));

		Alg1 = FP39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 39);
		CHECK(LFS == 38);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 39e-9, 1e-12));
		CHECK(CloseM(LF, 38e-9, 1e-12));

		Alg1 = FP61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 61);
		CHECK(LFS == 60);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 61e-9, 1e-12));
		CHECK(CloseM(LF, 60e-9, 1e-12));

		Alg1 = FP77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == false);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 77);
		CHECK(LFS == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 77e-9, 1e-12));
		CHECK(CloseM(LF, 76e-9, 1e-12));
// Each site different - pass to fail
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = PF61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_4] == 76);
		CHECK(LFS[SITE_4] == 77);
		CHECK(LPS[SITE_5] == 19);
		CHECK(LFS[SITE_5] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 60);
		CHECK(LFS[SITE_7] == 61);
		CHECK(LPS[SITE_8] == 76);
		CHECK(LFS[SITE_8] == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 77e-9, 1e-12));

// Each site different - fail to pass
		Alg1 = FP20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = FP61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 20);
		CHECK(LFS[SITE_1] == 19);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_3] == 61);
		CHECK(LFS[SITE_3] == 60);
		CHECK(LPS[SITE_4] == 77);
		CHECK(LFS[SITE_4] == 76);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_8] == 77);
		CHECK(LFS[SITE_8] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 76e-9, 1e-12));

// Each site different - both directions
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_4] == 76);
		CHECK(LFS[SITE_4] == 77);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_8] == 77);
		CHECK(LFS[SITE_8] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 76e-9, 1e-12));

		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LINEAR);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_8] == 76);
		CHECK(LFS[SITE_8] == 77);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_4] == 77);
		CHECK(LFS[SITE_4] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 76e-9, 1e-12));
	}
}

// Test the SEARCH_BIN_LIN algorithm
TEST(BinLinSearch)
{
	{
		UnitTestSetupObjects setupObjects("SubF_10MHz_OnStart_0_4__0", Seq1);
		CHECK(setupObjects.Valid());
		Axis ax1("nt5_axis");
		int nsteps = ax1.GetNumberOfSteps();
		BoolS1D PF20 = CalcBinLin(20, nsteps, true);
		BoolS1D PF39 = CalcBinLin(39, nsteps, true);
		BoolS1D PF61 = CalcBinLin(61, nsteps, true);
		BoolS1D PF77 = CalcBinLin(77, nsteps, true);
		BoolS1D FP20 = CalcBinLin(20, nsteps, false);
		BoolS1D FP39 = CalcBinLin(39, nsteps, false);
		BoolS1D FP61 = CalcBinLin(61, nsteps, false);
		BoolS1D FP77 = CalcBinLin(77, nsteps, false);

		CallbackFunction func1(CallBackFunc1);
// All sites the same - pass to fail
		utl_ParSearch src1;
		src1.SetAxis(ax1);
		CHECK(src1.Ready() == true);
		CHECK(src1.GetNumSteps() == nsteps);

		BoolM1D Alg1 = PF20;		// 20% of scale
		InstallCBSteps(Alg1);
		SearchErrorsM err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		IntM PS = src1.GetPresentStep();
		IntM LPS = src1.GetLastPassStep();
		IntM LFS = src1.GetLastFailStep();
		CHECK(LPS == 19);
		CHECK(LFS == 20);
		FloatM PV = src1.GetValue();
		FloatM LP = src1.GetLastPass();
		FloatM LF = src1.GetLastFail();
		CHECK(CloseM(LP, 19e-9, 1e-12));
		CHECK(CloseM(LF, 20e-9, 1e-12));
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed

		Alg1 = PF39;		// Negative tests
		Alg1[SITE_1] = false;
		Alg1[SITE_5] = true;
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1[SITE_1] == SEARCH_NO_PASS);
		CHECK(err1[SITE_2] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_3] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_4] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_5] == SEARCH_NO_FAIL);
		CHECK(err1[SITE_6] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_7] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_8] == SEARCH_NO_ERRORS);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 38);
		CHECK(LFS[SITE_3] == 39);
		CHECK(LPS[SITE_4] == 38);
		CHECK(LFS[SITE_4] == 39);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 38);
		CHECK(LFS[SITE_7] == 39);
		CHECK(LPS[SITE_8] == 38);
		CHECK(LFS[SITE_8] == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 39e-9, 1e-12));
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_5]);

		Alg1 = PF39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 38);
		CHECK(LFS == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 38e-9, 1e-12));
		CHECK(CloseM(LF, 39e-9, 1e-12));

		Alg1 = PF61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 60);
		CHECK(LFS == 61);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 60e-9, 1e-12));
		CHECK(CloseM(LF, 61e-9, 1e-12));

		Alg1 = PF77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 76);
		CHECK(LFS == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 76e-9, 1e-12));
		CHECK(CloseM(LF, 77e-9, 1e-12));

// All sites the same - fail to pass
		Alg1 = FP20;		// 20% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 20);
		CHECK(LFS == 19);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 20e-9, 1e-12));
		CHECK(CloseM(LF, 19e-9, 1e-12));
// cout << "Current " << PS << ", LastPass " << LPS << ", LastFail " << LFS << endl;

		Alg1 = FP39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 39);
		CHECK(LFS == 38);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 39e-9, 1e-12));
		CHECK(CloseM(LF, 38e-9, 1e-12));

		Alg1 = FP61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 61);
		CHECK(LFS == 60);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 61e-9, 1e-12));
		CHECK(CloseM(LF, 60e-9, 1e-12));

		Alg1 = FP77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 77);
		CHECK(LFS == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 77e-9, 1e-12));
		CHECK(CloseM(LF, 76e-9, 1e-12));
// Each site different - pass to fail
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = PF61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_4] == 76);
		CHECK(LFS[SITE_4] == 77);
		CHECK(LPS[SITE_5] == 19);
		CHECK(LFS[SITE_5] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 60);
		CHECK(LFS[SITE_7] == 61);
		CHECK(LPS[SITE_8] == 76);
		CHECK(LFS[SITE_8] == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 77e-9, 1e-12));

// Each site different - fail to pass
		Alg1 = FP20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = FP61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 20);
		CHECK(LFS[SITE_1] == 19);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_3] == 61);
		CHECK(LFS[SITE_3] == 60);
		CHECK(LPS[SITE_4] == 77);
		CHECK(LFS[SITE_4] == 76);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_8] == 77);
		CHECK(LFS[SITE_8] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 76e-9, 1e-12));

// Each site different - both directions
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_4] == 76);
		CHECK(LFS[SITE_4] == 77);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_8] == 77);
		CHECK(LFS[SITE_8] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 76e-9, 1e-12));

		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_8] == 76);
		CHECK(LFS[SITE_8] == 77);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_4] == 77);
		CHECK(LFS[SITE_4] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 76e-9, 1e-12));
	}
}

// Test the SEARCH_LIN_LIN algorithm
TEST(LinLinSearch)
{
	{
		UnitTestSetupObjects setupObjects("SubF_10MHz_OnStart_0_4__0", Seq1);
		CHECK(setupObjects.Valid());
		Axis ax1("nt5_axis");
		int nsteps = ax1.GetNumberOfSteps();
		BoolS1D PF20 = CalcLinLin(20, nsteps, true);
		BoolS1D PF39 = CalcLinLin(39, nsteps, true);
		BoolS1D PF61 = CalcLinLin(61, nsteps, true);
		BoolS1D PF77 = CalcLinLin(77, nsteps, true);
		BoolS1D FP20 = CalcLinLin(20, nsteps, false);
		BoolS1D FP39 = CalcLinLin(39, nsteps, false);
		BoolS1D FP61 = CalcLinLin(61, nsteps, false);
		BoolS1D FP77 = CalcLinLin(77, nsteps, false);

		CallbackFunction func1(CallBackFunc1);
// All sites the same - pass to fail
		utl_ParSearch src1;
		src1.SetAxis(ax1);
		CHECK(src1.Ready() == true);
		CHECK(src1.GetNumSteps() == nsteps);

		BoolM1D Alg1 = PF20;		// 20% of scale
		InstallCBSteps(Alg1);
		SearchErrorsM err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		IntM PS = src1.GetPresentStep();
		IntM LPS = src1.GetLastPassStep();
		IntM LFS = src1.GetLastFailStep();
		CHECK(LPS == 19);
		CHECK(LFS == 20);
		FloatM PV = src1.GetValue();
		FloatM LP = src1.GetLastPass();
		FloatM LF = src1.GetLastFail();
		CHECK(CloseM(LP, 19e-9, 1e-12));
		CHECK(CloseM(LF, 20e-9, 1e-12));
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed

		Alg1 = PF39;		// Negative tests
		Alg1[SITE_1] = false;
		Alg1[SITE_5] = true;
		Alg1 = MergeLinLin(Alg1, 21);
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1[SITE_1] == SEARCH_NO_PASS);
		CHECK(err1[SITE_2] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_3] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_4] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_5] == SEARCH_NO_FAIL);
		CHECK(err1[SITE_6] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_7] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_8] == SEARCH_NO_ERRORS);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 38);
		CHECK(LFS[SITE_3] == 39);
		CHECK(LPS[SITE_4] == 38);
		CHECK(LFS[SITE_4] == 39);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 38);
		CHECK(LFS[SITE_7] == 39);
		CHECK(LPS[SITE_8] == 38);
		CHECK(LFS[SITE_8] == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 39e-9, 1e-12));
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_5]);

		Alg1 = PF39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 38);
		CHECK(LFS == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 38e-9, 1e-12));
		CHECK(CloseM(LF, 39e-9, 1e-12));

		Alg1 = PF61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 60);
		CHECK(LFS == 61);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 60e-9, 1e-12));
		CHECK(CloseM(LF, 61e-9, 1e-12));

		Alg1 = PF77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 76);
		CHECK(LFS == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 76e-9, 1e-12));
		CHECK(CloseM(LF, 77e-9, 1e-12));

// All sites the same - fail to pass
		Alg1 = FP20;		// 20% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 20);
		CHECK(LFS == 19);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 20e-9, 1e-12));
		CHECK(CloseM(LF, 19e-9, 1e-12));

		Alg1 = FP39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 39);
		CHECK(LFS == 38);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 39e-9, 1e-12));
		CHECK(CloseM(LF, 38e-9, 1e-12));

		Alg1 = FP61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 61);
		CHECK(LFS == 60);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 61e-9, 1e-12));
		CHECK(CloseM(LF, 60e-9, 1e-12));

		Alg1 = FP77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 77);
		CHECK(LFS == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 77e-9, 1e-12));
		CHECK(CloseM(LF, 76e-9, 1e-12));
// Each site different - pass to fail
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = PF61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		Alg1 = MergeLinLin(Alg1);
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_4] == 76);
		CHECK(LFS[SITE_4] == 77);
		CHECK(LPS[SITE_5] == 19);
		CHECK(LFS[SITE_5] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 60);
		CHECK(LFS[SITE_7] == 61);
		CHECK(LPS[SITE_8] == 76);
		CHECK(LFS[SITE_8] == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 77e-9, 1e-12));

// Each site different - fail to pass
		Alg1 = FP20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = FP61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		Alg1 = MergeLinLin(Alg1);
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 20);
		CHECK(LFS[SITE_1] == 19);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_3] == 61);
		CHECK(LFS[SITE_3] == 60);
		CHECK(LPS[SITE_4] == 77);
		CHECK(LFS[SITE_4] == 76);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_8] == 77);
		CHECK(LFS[SITE_8] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 76e-9, 1e-12));

// Each site different - both directions
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		Alg1 = MergeLinLin(Alg1);
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_4] == 76);
		CHECK(LFS[SITE_4] == 77);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_8] == 77);
		CHECK(LFS[SITE_8] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 76e-9, 1e-12));

		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		Alg1 = MergeLinLin(Alg1);
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_LIN_LIN);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_8] == 76);
		CHECK(LFS[SITE_8] == 77);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_4] == 77);
		CHECK(LFS[SITE_4] == 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 76e-9, 1e-12));
	}
}

// Test the SEARCH_PASS_TO_FAIL algorithm
TEST(LinearSearchPass)
{
	{
		UnitTestSetupObjects setupObjects("SubF_10MHz_OnStart_0_4__0", Seq1);
		CHECK(setupObjects.Valid());
		Axis ax1("nt5_axis");
		int nsteps = ax1.GetNumberOfSteps();
		BoolS1D PF20 = CalcLinear(20, nsteps, true, true);
		BoolS1D PF39 = CalcLinear(39, nsteps, true, true);
		BoolS1D PF61 = CalcLinear(61, nsteps, true, true);
		BoolS1D PF77 = CalcLinear(77, nsteps, true, true);
		BoolS1D FP20 = CalcLinear(20, nsteps, false, true);
		BoolS1D FP39 = CalcLinear(39, nsteps, false, true);
		BoolS1D FP61 = CalcLinear(61, nsteps, false, true);
		BoolS1D FP77 = CalcLinear(77, nsteps, false, true);
		CallbackFunction func1(CallBackFunc1);
// All sites the same - pass to fail
		utl_ParSearch src1;
		src1.SetAxis(ax1);
		CHECK(src1.Ready() == true);
		CHECK(src1.GetNumSteps() == nsteps);

		BoolM1D Alg1 = PF20;		// 20% of scale
		InstallCBSteps(Alg1);
		SearchErrorsM err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		IntM PS = src1.GetPresentStep();
		IntM LPS = src1.GetLastPassStep();
		IntM LFS = src1.GetLastFailStep();
		CHECK(LPS == 19);
		CHECK(LFS == 20);
		FloatM PV = src1.GetValue();
		FloatM LP = src1.GetLastPass();
		FloatM LF = src1.GetLastFail();
		CHECK(CloseM(LP, 19e-9, 1e-12));
		CHECK(CloseM(LF, 20e-9, 1e-12));
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed
// cout << "Current " << PS << ", LastPass " << LPS << ", LastFail " << LFS << endl;
// cout << "Current " << PV << ", LastPass " << LP << ", LastFail " << LF << endl;

		Alg1 = PF39;		// Negative tests
		Alg1[SITE_1] = false;
		Alg1[SITE_5] = true;
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1[SITE_1] == SEARCH_NO_PASS);
		CHECK(err1[SITE_2] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_3] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_4] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_5] == SEARCH_NO_FAIL);
		CHECK(err1[SITE_6] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_7] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_8] == SEARCH_NO_ERRORS);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 38);
		CHECK(LFS[SITE_3] == 39);
		CHECK(LPS[SITE_4] == 38);
		CHECK(LFS[SITE_4] == 39);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 38);
		CHECK(LFS[SITE_7] == 39);
		CHECK(LPS[SITE_8] == 38);
		CHECK(LFS[SITE_8] == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 39e-9, 1e-12));
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_5]);

		Alg1 = PF39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 38);
		CHECK(LFS == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 38e-9, 1e-12));
		CHECK(CloseM(LF, 39e-9, 1e-12));

		Alg1 = PF61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 60);
		CHECK(LFS == 61);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 60e-9, 1e-12));
		CHECK(CloseM(LF, 61e-9, 1e-12));

		Alg1 = PF77;		// 71% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 76);
		CHECK(LFS == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 76e-9, 1e-12));
		CHECK(CloseM(LF, 77e-9, 1e-12));
// All sites the same - fail to pass
		Alg1 = FP20;		// 20% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 100 - 20);
		CHECK(LFS == 100 - 19);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 100e-9 - 20e-9, 1e-12));
		CHECK(CloseM(LF, 100e-9 - 19e-9, 1e-12));

		Alg1 = FP39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 100 - 39);
		CHECK(LFS == 100 - 38);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 100e-9 - 39e-9, 1e-12));
		CHECK(CloseM(LF, 100e-9 - 38e-9, 1e-12));

		Alg1 = FP61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 100 - 61);
		CHECK(LFS == 100 - 60);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 100e-9 - 61e-9, 1e-12));
		CHECK(CloseM(LF, 100e-9 - 60e-9, 1e-12));

		Alg1 = FP77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS == 100 - 77);
		CHECK(LFS == 100 - 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP, 100e-9 - 77e-9, 1e-12));
		CHECK(CloseM(LF, 100e-9 - 76e-9, 1e-12));
// Each site different - pass to fail
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = PF61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_4] == 76);
		CHECK(LFS[SITE_4] == 77);
		CHECK(LPS[SITE_5] == 19);
		CHECK(LFS[SITE_5] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 60);
		CHECK(LFS[SITE_7] == 61);
		CHECK(LPS[SITE_8] == 76);
		CHECK(LFS[SITE_8] == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 77e-9, 1e-12));

// Each site different - fail to pass
		Alg1 = FP20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = FP61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 100 - 20);
		CHECK(LFS[SITE_1] == 100 - 19);
		CHECK(LPS[SITE_2] == 100 - 39);
		CHECK(LFS[SITE_2] == 100 - 38);
		CHECK(LPS[SITE_3] == 100 - 61);
		CHECK(LFS[SITE_3] == 100 - 60);
		CHECK(LPS[SITE_4] == 100 - 77);
		CHECK(LFS[SITE_4] == 100 - 76);
		CHECK(LPS[SITE_5] == 100 - 20);
		CHECK(LFS[SITE_5] == 100 - 19);
		CHECK(LPS[SITE_6] == 100 - 39);
		CHECK(LFS[SITE_6] == 100 - 38);
		CHECK(LPS[SITE_7] == 100 - 61);
		CHECK(LFS[SITE_7] == 100 - 60);
		CHECK(LPS[SITE_8] == 100 - 77);
		CHECK(LFS[SITE_8] == 100 - 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 100e-9 - 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 100e-9 - 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 100e-9 - 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 100e-9 - 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 100e-9 - 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 100e-9 - 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 100e-9 - 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 100e-9 - 76e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 100e-9 - 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 100e-9 - 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 100e-9 - 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 100e-9 - 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 100e-9 - 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 100e-9 - 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 100e-9 - 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 100e-9 - 76e-9, 1e-12));

// Each site different - both directions
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_4] == 76);
		CHECK(LFS[SITE_4] == 77);
		CHECK(LPS[SITE_5] == 100 - 20);
		CHECK(LFS[SITE_5] == 100 - 19);
		CHECK(LPS[SITE_6] == 100 - 39);
		CHECK(LFS[SITE_6] == 100 - 38);
		CHECK(LPS[SITE_7] == 100 - 61);
		CHECK(LFS[SITE_7] == 100 - 60);
		CHECK(LPS[SITE_8] == 100 - 77);
		CHECK(LFS[SITE_8] == 100 - 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 100e-9 - 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 100e-9 - 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 100e-9 - 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 100e-9 - 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 100e-9 - 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 100e-9 - 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 100e-9 - 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 100e-9 - 76e-9, 1e-12));

		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_PASS_TO_FAIL);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_3] == 60);
		CHECK(LFS[SITE_3] == 61);
		CHECK(LPS[SITE_8] == 76);
		CHECK(LFS[SITE_8] == 77);
		CHECK(LPS[SITE_5] == 100 - 20);
		CHECK(LFS[SITE_5] == 100 - 19);
		CHECK(LPS[SITE_2] == 100 - 39);
		CHECK(LFS[SITE_2] == 100 - 38);
		CHECK(LPS[SITE_7] == 100 - 61);
		CHECK(LFS[SITE_7] == 100 - 60);
		CHECK(LPS[SITE_4] == 100 - 77);
		CHECK(LFS[SITE_4] == 100 - 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 100e-9 - 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 100e-9 - 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 100e-9 - 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 100e-9 - 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 100e-9 - 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 100e-9 - 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 100e-9 - 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 100e-9 - 76e-9, 1e-12));
	}
}

// Test the SEARCH_FAIL_TO_PASS algorithm
TEST(LinearSearchFail)
{
	{
		UnitTestSetupObjects setupObjects("SubF_10MHz_OnStart_0_4__0", Seq1);
		CHECK(setupObjects.Valid());
		Axis ax1("nt5_axis");
		int nsteps = ax1.GetNumberOfSteps();
		BoolS1D PF20 = CalcLinear(20, nsteps, true, false);
		BoolS1D PF39 = CalcLinear(39, nsteps, true, false);
		BoolS1D PF61 = CalcLinear(61, nsteps, true, false);
		BoolS1D PF77 = CalcLinear(77, nsteps, true, false);
		BoolS1D FP20 = CalcLinear(20, nsteps, false, false);
		BoolS1D FP39 = CalcLinear(39, nsteps, false, false);
		BoolS1D FP61 = CalcLinear(61, nsteps, false, false);
		BoolS1D FP77 = CalcLinear(77, nsteps, false, false);
		CallbackFunction func1(CallBackFunc1);
// All sites the same - pass to fail
		utl_ParSearch src1;
		src1.SetAxis(ax1);
		CHECK(src1.Ready() == true);
		CHECK(src1.GetNumSteps() == nsteps);

		BoolM1D Alg1 = PF20;		// 20% of scale
		InstallCBSteps(Alg1);
		SearchErrorsM err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		IntM PS = src1.GetPresentStep();
		IntM LPS = src1.GetLastPassStep();
		IntM LFS = src1.GetLastFailStep();
		CHECK(LFS == 19);
		CHECK(LPS == 20);
		FloatM PV = src1.GetValue();
		FloatM LP = src1.GetLastPass();
		FloatM LF = src1.GetLastFail();
		CHECK(CloseM(LF, 19e-9, 1e-12));
		CHECK(CloseM(LP, 20e-9, 1e-12));
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed
// cout << "Current " << PS << ", LastPass " << LPS << ", LastFail " << LFS << endl;
// cout << "Current " << PV << ", LastPass " << LP << ", LastFail " << LF << endl;

		Alg1 = PF39;		// Negative tests
		Alg1[SITE_1] = false;
		Alg1[SITE_5] = true;
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1[SITE_1] == SEARCH_NO_PASS);
		CHECK(err1[SITE_2] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_3] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_4] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_5] == SEARCH_NO_FAIL);
		CHECK(err1[SITE_6] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_7] == SEARCH_NO_ERRORS);
		CHECK(err1[SITE_8] == SEARCH_NO_ERRORS);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_3] == 38);
		CHECK(LPS[SITE_3] == 39);
		CHECK(LFS[SITE_4] == 38);
		CHECK(LPS[SITE_4] == 39);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_7] == 38);
		CHECK(LPS[SITE_7] == 39);
		CHECK(LFS[SITE_8] == 38);
		CHECK(LPS[SITE_8] == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 39e-9, 1e-12));
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, PV[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LP[SITE_5]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_1]);
                CHECK_EQUAL(UTL_FAIL_VALUE, LF[SITE_5]);

		Alg1 = PF39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS == 38);
		CHECK(LPS == 39);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF, 38e-9, 1e-12));
		CHECK(CloseM(LP, 39e-9, 1e-12));

		Alg1 = PF61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS == 60);
		CHECK(LPS == 61);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF, 60e-9, 1e-12));
		CHECK(CloseM(LP, 61e-9, 1e-12));

		Alg1 = PF77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS == 76);
		CHECK(LPS == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF, 76e-9, 1e-12));
		CHECK(CloseM(LP, 77e-9, 1e-12));
// All sites the same - fail to pass
		Alg1 = FP20;		// 20% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS == 100 - 20);
		CHECK(LPS == 100 - 19);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF, 100e-9 - 20e-9, 1e-12));
		CHECK(CloseM(LP, 100e-9 - 19e-9, 1e-12));

		Alg1 = FP39;		// 39% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS == 100 - 39);
		CHECK(LPS == 100 - 38);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF, 100e-9 - 39e-9, 1e-12));
		CHECK(CloseM(LP, 100e-9 - 38e-9, 1e-12));

		Alg1 = FP61;		// 61% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS == 100 - 61);
		CHECK(LPS == 100 - 60);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF, 100e-9 - 61e-9, 1e-12));
		CHECK(CloseM(LP, 100e-9 - 60e-9, 1e-12));

		Alg1 = FP77;		// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS == 100 - 77);
		CHECK(LPS == 100 - 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF, 100e-9 - 77e-9, 1e-12));
		CHECK(CloseM(LP, 100e-9 - 76e-9, 1e-12));
// Each site different - pass to fail
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = PF61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS[SITE_1] == 19);
		CHECK(LPS[SITE_1] == 20);
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_3] == 60);
		CHECK(LPS[SITE_3] == 61);
		CHECK(LFS[SITE_4] == 76);
		CHECK(LPS[SITE_4] == 77);
		CHECK(LFS[SITE_5] == 19);
		CHECK(LPS[SITE_5] == 20);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_7] == 60);
		CHECK(LPS[SITE_7] == 61);
		CHECK(LFS[SITE_8] == 76);
		CHECK(LPS[SITE_8] == 77);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 77e-9, 1e-12));

// Each site different - fail to pass
		Alg1 = FP20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = FP61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS[SITE_1] == 100 - 20);
		CHECK(LPS[SITE_1] == 100 - 19);
		CHECK(LFS[SITE_2] == 100 - 39);
		CHECK(LPS[SITE_2] == 100 - 38);
		CHECK(LFS[SITE_3] == 100 - 61);
		CHECK(LPS[SITE_3] == 100 - 60);
		CHECK(LFS[SITE_4] == 100 - 77);
		CHECK(LPS[SITE_4] == 100 - 76);
		CHECK(LFS[SITE_5] == 100 - 20);
		CHECK(LPS[SITE_5] == 100 - 19);
		CHECK(LFS[SITE_6] == 100 - 39);
		CHECK(LPS[SITE_6] == 100 - 38);
		CHECK(LFS[SITE_7] == 100 - 61);
		CHECK(LPS[SITE_7] == 100 - 60);
		CHECK(LFS[SITE_8] == 100 - 77);
		CHECK(LPS[SITE_8] == 100 - 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF[SITE_1], 100e-9 - 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_1], 100e-9 - 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 100e-9 - 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 100e-9 - 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 100e-9 - 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 100e-9 - 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 100e-9 - 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 100e-9 - 76e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 100e-9 - 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 100e-9 - 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 100e-9 - 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 100e-9 - 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 100e-9 - 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 100e-9 - 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 100e-9 - 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 100e-9 - 76e-9, 1e-12));

// Each site different - both directions
		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = PF77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = FP39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = FP77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS[SITE_1] == 19);
		CHECK(LPS[SITE_1] == 20);
		CHECK(LFS[SITE_2] == 38);
		CHECK(LPS[SITE_2] == 39);
		CHECK(LFS[SITE_3] == 60);
		CHECK(LPS[SITE_3] == 61);
		CHECK(LFS[SITE_4] == 76);
		CHECK(LPS[SITE_4] == 77);
		CHECK(LFS[SITE_5] == 100 - 20);
		CHECK(LPS[SITE_5] == 100 - 19);
		CHECK(LFS[SITE_6] == 100 - 39);
		CHECK(LPS[SITE_6] == 100 - 38);
		CHECK(LFS[SITE_7] == 100 - 61);
		CHECK(LPS[SITE_7] == 100 - 60);
		CHECK(LFS[SITE_8] == 100 - 77);
		CHECK(LPS[SITE_8] == 100 - 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 76e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 100e-9 - 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 100e-9 - 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 100e-9 - 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 100e-9 - 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 100e-9 - 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 100e-9 - 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 100e-9 - 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 100e-9 - 76e-9, 1e-12));

		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = FP39;	// 39% of scale
		Alg1[SITE_3] = PF61;	// 61% of scale
		Alg1[SITE_4] = FP77;	// 77% of scale
		Alg1[SITE_5] = FP20;	// 20% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_7] = FP61;	// 61% of scale
		Alg1[SITE_8] = PF77;	// 77% of scale
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_FAIL_TO_PASS);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 8);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LFS[SITE_1] == 19);
		CHECK(LPS[SITE_1] == 20);
		CHECK(LFS[SITE_6] == 38);
		CHECK(LPS[SITE_6] == 39);
		CHECK(LFS[SITE_3] == 60);
		CHECK(LPS[SITE_3] == 61);
		CHECK(LFS[SITE_8] == 76);
		CHECK(LPS[SITE_8] == 77);
		CHECK(LFS[SITE_5] == 100 - 20);
		CHECK(LPS[SITE_5] == 100 - 19);
		CHECK(LFS[SITE_2] == 100 - 39);
		CHECK(LPS[SITE_2] == 100 - 38);
		CHECK(LFS[SITE_7] == 100 - 61);
		CHECK(LPS[SITE_7] == 100 - 60);
		CHECK(LFS[SITE_4] == 100 - 77);
		CHECK(LPS[SITE_4] == 100 - 76);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LF[SITE_1], 19e-9, 1e-12));
		CHECK(CloseM(LP[SITE_1], 20e-9, 1e-12));
		CHECK(CloseM(LF[SITE_6], 38e-9, 1e-12));
		CHECK(CloseM(LP[SITE_6], 39e-9, 1e-12));
		CHECK(CloseM(LF[SITE_3], 60e-9, 1e-12));
		CHECK(CloseM(LP[SITE_3], 61e-9, 1e-12));
		CHECK(CloseM(LF[SITE_8], 76e-9, 1e-12));
		CHECK(CloseM(LP[SITE_8], 77e-9, 1e-12));
		CHECK(CloseM(LF[SITE_5], 100e-9 - 20e-9, 1e-12));
		CHECK(CloseM(LP[SITE_5], 100e-9 - 19e-9, 1e-12));
		CHECK(CloseM(LF[SITE_2], 100e-9 - 39e-9, 1e-12));
		CHECK(CloseM(LP[SITE_2], 100e-9 - 38e-9, 1e-12));
		CHECK(CloseM(LF[SITE_7], 100e-9 - 61e-9, 1e-12));
		CHECK(CloseM(LP[SITE_7], 100e-9 - 60e-9, 1e-12));
		CHECK(CloseM(LF[SITE_4], 100e-9 - 77e-9, 1e-12));
		CHECK(CloseM(LP[SITE_4], 100e-9 - 76e-9, 1e-12));
	}
}

TEST(BasicFunctions)
{
	{
		UnitTestSetupObjects setupObjects("SubF_10MHz_OnStart_0_4__0", Seq1);
		CHECK(setupObjects.Valid());
		Axis ax1("nt5_axis");
		int nsteps = ax1.GetNumberOfSteps();
		int nbinary = CalcBinarySteps(nsteps, 1.0);
		BoolS1D PF20 = CalcBinary(20, nbinary, true);
		CallbackFunction func1(CallBackFunc1);
// Verify basic operation
		utl_ParSearch src1("Search2");
		CHECK(src1.Ready() == false);
		src1.SetAxis(ax1);
		CHECK(src1.Ready() == true);
		CHECK(src1.GetNumSteps() == nsteps);
		CHECK(src1.GetAxis() == ax1);

		BoolM1D Alg1 = PF20;		// 20% of scale
		InstallCBSteps(Alg1);
		SearchErrorsM err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		IntM LPS = src1.GetLastPassStep();
		IntM LFS = src1.GetLastFailStep();
		CHECK(LPS == 19);
		CHECK(LFS == 20);
		CHECK(src1.GetNumDependents() > 0);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed
// Verify operator =
		utl_ParSearch src2 = src1;
		InstallCBSteps(Alg1);
		SearchErrorsM err2 = src2.Execute(SEARCH_BINARY);
		CHECK(err2 == SEARCH_NO_ERRORS);
		CHECK(src2.GetNumGroups() == 1);
		LPS = src2.GetLastPassStep();
		LFS = src2.GetLastFailStep();
		CHECK(LPS == 19);
		CHECK(LFS == 20);
// Verify name lookup
		utl_ParSearch *srcp1 = utl_ParSearch::FindSearch("Search1");
		CHECK(srcp1 == NULL);
		srcp1 = new utl_ParSearch("Search1");
		CHECK(srcp1 != NULL);
		utl_ParSearch *srcp2 = utl_ParSearch::FindSearch("Search1");
		CHECK(srcp1 == srcp2);
		delete srcp1;
		srcp2 = utl_ParSearch::FindSearch("Search1");
		CHECK(srcp2 == NULL);
		srcp1 = new utl_ParSearch("Search1", src1);
		CHECK(srcp1 != NULL);
		srcp2 = utl_ParSearch::FindSearch("Search1");
		CHECK(srcp1 == srcp2);
		srcp1 = new utl_ParSearch("Search3", src2);
		InstallCBSteps(Alg1);			// needed for reset of engine
		err2 = srcp2 -> Execute(SEARCH_BINARY);
		CHECK(err2 == SEARCH_NO_ERRORS);
		CHECK(srcp1 -> GetName() != NULL);
		CHECK(strcmp(srcp1 -> GetName(), "Search3") == 0);
		CHECK(srcp2 -> GetName() != NULL);
		CHECK(strcmp(srcp2 -> GetName(), "Search1") == 0);
// Verify incremental Axis
		int AxisTC = src1.GetAxisTC();
		CHECK(AxisTC >= 0);
		int steps = ax1.GetNumberOfSteps();
		ax1.SetNumberOfSteps(steps + 10);
		CHECK(ax1.GetNumberOfSteps() == (steps + 10));
		CHECK(src1.GetAxisTC() > AxisTC);

		AxisTC = src1.GetAxisTC();
		ax1.SetNumberOfSteps(steps);
		CHECK(ax1.GetNumberOfSteps() == (steps));
		CHECK(src1.GetAxisTC() > AxisTC);

		Axis ax2 = CreateAxis();
		ax2.SetParameter(ax1.GetParameter());
		ax2.SetNumberOfSteps(ax1.GetNumberOfSteps());
		ax2.SetStartValue(ax1.GetStartValue());
		ax2.SetStopValue(ax1.GetStopValue());
		CHECK(ax2.Valid());
		src1.SetAxis(ax2);
		CHECK(src1.GetAxis() == ax2);
		AxisTC = src1.GetAxisTC();
		Parameter param1 = ax2.GetParameter(0);
		CHECK(param1.Valid());
		ax2.SetParameter(0, "zt1");
		CHECK(src1.GetAxisTC() > AxisTC);

		AxisTC = src1.GetAxisTC();
		ax2.SetParameter(0, param1);
		CHECK(ax2.GetParameter(0) == param1);
		CHECK(src1.GetAxisTC() > AxisTC);
	}
}

// The apps interface is an engine the updates the tester. This cannot be fully
// tested in an SUT. It uses the functionality of the other searchs so if they
// work, this should work as long as the basic interface works.

TEST(AppsSearch)
{
	{
		int ii = 0;
		UnitTestSetupObjects setupObjects("SubF_10MHz_OnStart_0_4__0", Seq1);
		CHECK(setupObjects.Valid());
		Axis ax1("nt5_axis");
		int nsteps = ax1.GetNumberOfSteps();
		utl_ParSearch src1;
		CHECK(src1.Ready() == false);
		src1.SetAxis(ax1);
		CHECK(src1.Ready() == true);
		CHECK(src1.GetNumSteps() == nsteps);
		CHECK(src1.GetAxis() == ax1);

// verify siteless interface (as much as possible)
		CHECK(src1.ReadySearch());
		for (ii = 0; ii < nsteps; ii += 10) {
			CHECK(src1.ExecuteStep(ii) == SEARCH_NO_ERRORS);
			CHECK(src1.GetNumGroups() == 1);
			CHECK(ax1.GetPresentStep() == ii);
		}
		src1.Restore();
		CHECK(ax1.GetPresentStep() == -1);
// verify multisite interface (as much as possible)
		IntM Step;
		CHECK(src1.ReadySearch());
		Step = 0;
		CHECK(src1.ExecuteStep(Step) == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(ax1.GetPresentStep() == Step[SITE_1]);	// S/B the value of the highest first site in the group
		Step = 23;
		CHECK(src1.ExecuteStep(Step) == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(ax1.GetPresentStep() == Step[SITE_1]);	// S/B the value of the highest first site in the group
		Step[SITE_2] = 24;
		CHECK(src1.ExecuteStep(Step) == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 2);
		CHECK(ax1.GetPresentStep() == Step[SITE_2]);	// S/B the value of the highest first site in the group
		Step[SITE_3] = 25;
		CHECK(src1.ExecuteStep(Step) == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 3);
		CHECK(ax1.GetPresentStep() == Step[SITE_3]);	// S/B the value of the highest first site in the group 
		Step[SITE_2] = 24;
		Step[SITE_3] = 23;
		Step[SITE_4] = 25;
		CHECK(src1.ExecuteStep(Step) == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 3);
		CHECK(ax1.GetPresentStep() == Step[SITE_4]);	// S/B the value of the highest first site in the group
		Step[SITE_2] = 27;
		Step[SITE_3] = 24;
		Step[SITE_4] = 26;
		CHECK(src1.ExecuteStep(Step) == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 4);
		CHECK(ax1.GetPresentStep() == Step[SITE_4]);	// S/B the value of the highest first site in the group
		Step[SITE_5] = 28;
		Step[SITE_5] = 24;
		Step[SITE_7] = 29;
		Step[SITE_8] = 21;
		CHECK(src1.ExecuteStep(Step) == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 6);
		CHECK(ax1.GetPresentStep() == Step[SITE_8]);	// S/B the value of the highest first site in the group
		src1.Restore();
		CHECK(ax1.GetPresentStep() == -1);
	}
}
// Test the SEARCH_BINARY algorithm
TEST(TestSharedResources)
{
	{
		UnitTestSetupObjects setupObjects("SubF_10MHz_OnStart_0_4__0", Seq1);
		CHECK(setupObjects.Valid());
		Axis ax1("tfreq_axis");
		int nsteps = ax1.GetNumberOfSteps();
		int nbinary = CalcBinarySteps(nsteps, 1.0);
		BoolS1D PF20 = CalcBinary(20, nbinary, true);
		BoolS1D PF39 = CalcBinary(39, nbinary, true);
		BoolS1D PF61 = CalcBinary(61, nbinary, true);
		BoolS1D PF77 = CalcBinary(77, nbinary, true);
		BoolS1D FP20 = CalcBinary(20, nbinary, false);
		BoolS1D FP39 = CalcBinary(39, nbinary, false);
		BoolS1D FP61 = CalcBinary(61, nbinary, false);
		BoolS1D FP77 = CalcBinary(77, nbinary, false);
		CallbackFunction func1(CallBackFunc1);
// All sites the same - pass to fail
		utl_ParSearch src1;
		src1.SetAxis(ax1);
		CHECK(src1.Ready() == true);
		CHECK(src1.GetNumSteps() == nsteps);

		BoolM1D Alg1 = PF20;		// 20% of scale
		InstallCBSteps(Alg1);
		SearchErrorsM err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 1);
		CHECK(src1.HasSharedResources() == true);
		IntM PS = src1.GetPresentStep();
		IntM LPS = src1.GetLastPassStep();
		IntM LFS = src1.GetLastFailStep();
		CHECK(LPS == 19);
		CHECK(LFS == 20);
		FloatM PV = src1.GetValue();
		FloatM LP = src1.GetLastPass();
		FloatM LF = src1.GetLastFail();
		CHECK(CloseM(LP, 11.9e6, 1));
		CHECK(CloseM(LF, 12.0e6, 1));
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed

		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1 = MergeBinarySerial(Alg1);
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 2);
		CHECK(src1.HasSharedResources() == true);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 19);
		CHECK(LFS[SITE_3] == 20);
		CHECK(LPS[SITE_4] == 19);
		CHECK(LFS[SITE_4] == 20);
		CHECK(LPS[SITE_5] == 19);
		CHECK(LFS[SITE_5] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 19);
		CHECK(LFS[SITE_7] == 20);
		CHECK(LPS[SITE_8] == 19);
		CHECK(LFS[SITE_8] == 20);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 11.9e6, 1));
		CHECK(CloseM(LF[SITE_1], 12.0e6, 1));
		CHECK(CloseM(LP[SITE_2], 13.8e6, 1));
		CHECK(CloseM(LF[SITE_2], 13.9e6, 1));
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed

		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = PF39;	// 39% of scale
		Alg1[SITE_4] = PF61;	// 61% of scale
		Alg1[SITE_6] = PF39;	// 39% of scale
		Alg1[SITE_8] = PF61;	// 61% of scale
		Alg1 = MergeBinarySerial(Alg1);
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 3);
		CHECK(src1.HasSharedResources() == true);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 38);
		CHECK(LFS[SITE_2] == 39);
		CHECK(LPS[SITE_3] == 19);
		CHECK(LFS[SITE_3] == 20);
		CHECK(LPS[SITE_4] == 60);
		CHECK(LFS[SITE_4] == 61);
		CHECK(LPS[SITE_5] == 19);
		CHECK(LFS[SITE_5] == 20);
		CHECK(LPS[SITE_6] == 38);
		CHECK(LFS[SITE_6] == 39);
		CHECK(LPS[SITE_7] == 19);
		CHECK(LFS[SITE_7] == 20);
		CHECK(LPS[SITE_8] == 60);
		CHECK(LFS[SITE_8] == 61);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 11.9e6, 1));
		CHECK(CloseM(LF[SITE_1], 12.0e6, 1));
		CHECK(CloseM(LP[SITE_2], 13.8e6, 1));
		CHECK(CloseM(LF[SITE_2], 13.9e6, 1));
		CHECK(CloseM(LP[SITE_4], 16.0e6, 1));
		CHECK(CloseM(LF[SITE_4], 16.1e6, 1));
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed

		Alg1 = PF20;		// 20% of scale
		Alg1[SITE_2] = FP20;	// 20% of scale - fail to pass
		Alg1[SITE_6] = FP20;	// 20% of scale
		Alg1 = MergeBinarySerial(Alg1); 		// MergeBinarySerial can't handle PF mixed with FP
		InstallCBSteps(Alg1);
		err1 = src1.Execute(SEARCH_BINARY);
		CHECK(err1 == SEARCH_NO_ERRORS);
		CHECK(src1.GetNumGroups() == 2);
		CHECK(src1.HasSharedResources() == true);
		PS = src1.GetPresentStep();
		LPS = src1.GetLastPassStep();
		LFS = src1.GetLastFailStep();
		CHECK(LPS[SITE_1] == 19);
		CHECK(LFS[SITE_1] == 20);
		CHECK(LPS[SITE_2] == 20);
		CHECK(LFS[SITE_2] == 19);
		CHECK(LPS[SITE_3] == 19);
		CHECK(LFS[SITE_3] == 20);
		CHECK(LPS[SITE_4] == 19);
		CHECK(LFS[SITE_4] == 20);
		CHECK(LPS[SITE_5] == 19);
		CHECK(LFS[SITE_5] == 20);
		CHECK(LPS[SITE_6] == 20);
		CHECK(LFS[SITE_6] == 19);
		CHECK(LPS[SITE_7] == 19);
		CHECK(LFS[SITE_7] == 20);
		CHECK(LPS[SITE_8] == 19);
		CHECK(LFS[SITE_8] == 20);
		PV = src1.GetValue();
		LP = src1.GetLastPass();
		LF = src1.GetLastFail();
		CHECK(CloseM(LP[SITE_1], 11.9e6, 1));
		CHECK(CloseM(LF[SITE_1], 12.0e6, 1));
		CHECK(CloseM(LP[SITE_2], 12.0e6, 1));
		CHECK(CloseM(LF[SITE_2], 11.9e6, 1));
		CHECK(ax1.GetPresentStep() == -1);			// verify restore was executed
	}
}

bool SetupForTests()
{
	{
		SharedMemory::lock shmLock;
		EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
		UTL_GateModelDriverCalls(true);
		Loadboard* lb = (Loadboard *)TR_FindSymbol(LB1, EV_LOADBOARD);
		if (lb != NULL)
			EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
	}
    return true;
}

bool PresetupPattern()
{
    {

        CompilePatterns("ParSearch.una", "D96", "-subr");

    }
    return true;
}


LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("ParSearch.una", PresetupPattern, SetupForTests);
