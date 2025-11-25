//////////////////////////////////////////////////////////////////////
//             Copyright 2000, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski
// DCV_generate_STDFV4_records.hxx  --
//
//    STDF record population routines for DCV
//
//////////////////////////////////////////////////////////////////////
#ifndef DCV_GENERATE_STDFV4_RECORDS_HXX
#define DCV_GENERATE_STDFV4_RECORDS_HXX

#include "DCV_STDFV4_formatter_classes.hxx"

namespace DCV {

// Convenience function to convert a standard UNIX base time_t (GMT Epoch-Secs)
// into localtime Epoch-Secs per the STDFV4 spec.
u4_integer convert_time_gmt_to_local(u4_integer gmt);

class DCV_STDF_generator
{
  private:

    base_STDF_formatter *fmtr;

    // Test counters.
    int  NumTestsExecuted[STDF_LASTSITE+1]; // Per site (for PRR->num_tests)
    int  ThisSiteFailed[STDF_LASTSITE+1];   // Per site (for PRR->part_flg)

    // Local function prototypes...
    int GetScale(const double value);
    void set_record_limits(double res, double min, double max, bool disableScaling);

  public:

    DCV_STDF_generator(base_STDF_formatter *formatter);

    ~DCV_STDF_generator() {};

    void initialize_STDF_data();
    void generate_FAR_record(FILE *fout);

    void generate_MIR_record(FILE *fout);
    void generate_MRR_record(FILE *fout);
    void generate_one_PMR_record(FILE *fout, int pin, int site);
    void generate_SDR_record(FILE *fout);

    void generate_PIR_record(FILE *fout, int site);
    void generate_PRR_record(FILE *fout, int site);

private:
    void generate_one_MPR_record(
		FILE         *fout,
		int *         pins,        // array[num_values]
		double *      values,      // array[num_values]
		double        min_data,
		double        max_data,
		const char   *unit,
		bool *        testPassed,  // array[num_values]
		bool          disableScaling);

public:
    void generate_MPR_record(
		FILE         *fout,
		unsigned int  testID,
		int           site,
		int *         pins,        // array[num_values]
		double *      value,       // array[num_values]
		unsigned int  num_values,
		double        min_data,
		double        max_data,
		const char   *unit,
		const char   *logMsg,
		bool *        testPassed,  // array[num_values]
		bool          disableScaling);

};

}; // end namespace DCV

#endif
