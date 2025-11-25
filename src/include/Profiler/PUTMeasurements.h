#pragma once
#include "Profiler/PUTSpecifications.h"
#include <stdint.h>
#include <set>

namespace LTXC {

//
// Contains a set of measured values from the Profiler. This is the result
// of a program execution.
class MeasurementSet : public SpecificationSet
{
public:
    void AddMeasurement (const std::string &statementSignature, const std::string &context, const std::string &instrument, const std::vector<double> &samplesArg);
    void clear();
    MeasurementSet();
};

class PUTSpecifications
{
public:
    static PUTSpecifications& Instance();
    void WriteMeasurements(const char *filename, const char *testprogramName);
    bool EvaluatePerformance(const char *filename = NULL);
    void AddMeasurement (int siteCount, const std::string &statementSignature, const std::string &context, const std::string &instrument, const std::vector<double> &samplesArg);
    void ProcessSamples ();
    void setShowAll(bool showAll);
    bool GetSpecification (const std::string &specSignature, const std::string& specificationIdentifier, bool getMultisite, Specification &spec) const;

private:
    PUTSpecifications();
    void ReadSpecifications();       // read in xml files for defining specifications
    void GetWorkstationSpec();       // determine the workstation type
    bool CHECK_MEASUREMENT (FILE* out, const std::string &signature, const Specification &expected, const Specification &actual, bool &header_done);
    bool CHECK_MULTISITE (FILE* out, const std::string &signature, const Specification &expected, const Specification &actual, bool &header_done);
    bool m_showAll;               // print an entry for passing and skipped as well as failing measurements
    SpecificationSet specifications; // combined specifications
    std::map<int, MeasurementSet> siteCountToMeasurementSetMap; // profiler measurements
    friend class TestValidation;
};

}
