#include "Profiler/PUTMeasurements.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <dirent.h>
#include <signal.h>
#include <errno.h>
#include <sys/swap.h>
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <sys/utsname.h>
#include <libcpuid.h>
#include <libxml/xmlreader.h>
#include <libxml/xmlwriter.h>
#include <boost/filesystem.hpp>
#include "cosmlib/file/FileUtil.h"

using namespace std;
using namespace LTXC;
namespace fs = boost::filesystem;

MeasurementSet::MeasurementSet()
{
    fileType = ExcelXML::MeasurementsFile;
}

//
// Add a set of samples to the measurement set
void MeasurementSet::AddMeasurement(const std::string& statementSignature, const std::string& context, const std::string& instrument, const vector<double>& samplesArg)
{
    string specSignature = stripUtl(statementSignature) + Delimiter + context;
    string specIdentifier = WorkstationSpecifiers::Instance().GetWorkstationSpecifier() + ":" + instrument;
    specToVectorMap[specSignature].push_back(Specification(specIdentifier, samplesArg)); // add to measurement set
}

// Singleton done in the valgrind friendly style
PUTSpecifications& PUTSpecifications::Instance()
{
    static PUTSpecifications *my_instance = new PUTSpecifications();
    return (*my_instance);
}

//
// Write measurements structure out to an xml file
void PUTSpecifications::WriteMeasurements(const char *filename, const char *testprogramName)
{
    ostringstream measfile;
    measfile << filename << ".xml";
    string measfilename = measfile.str();

    // Create the dir if it does not exist
    string dir = measfilename.substr(0, measfilename.find_last_of('/'));
    fs::create_directories(dir);

    // Create a new XmlWriter, with no compression.
    xmlTextWriterPtr writer = xmlNewTextWriterFilename(measfilename.c_str(), 0);
    if (!writer)
    {
        ostringstream errMsg;
        errMsg << "testXmlwriterFilename: Error creating the xml writer: " << measfile.str();
        throw runtime_error(errMsg.str());
    }

    ExcelXML::WriteHeader(writer, ExcelXML::MeasurementsFile, testprogramName);
    for (std::map<int, MeasurementSet>::const_iterator siteCountToMeasurementSetMapIter = siteCountToMeasurementSetMap.begin(); siteCountToMeasurementSetMapIter != siteCountToMeasurementSetMap.end(); siteCountToMeasurementSetMapIter++)
    {
        ostringstream sheetName;
        sheetName << siteCountToMeasurementSetMapIter->first << " site measurements";
        siteCountToMeasurementSetMapIter->second.writeToXML(writer, sheetName.str());
    }
    ExcelXML::WriteFooter(writer);
    xmlFreeTextWriter(writer);

}

bool PUTSpecifications::CHECK_MEASUREMENT (FILE* out, const string &signature, const Specification &expected, const Specification &actual, bool &header_done)
{
    bool rval = true;
    if (actual.hasTime())
    {
        if (m_showAll || (expected.hasTime() && actual.time > expected.time))
        {
                if (!header_done)
                {
                    fprintf (out, "\nPerformance unit test measurement %s:\n", m_showAll ? "results" : "failures");
                    // in showAll mode there is an extra pass/fail field in the output
                    if (m_showAll)
                        fprintf (out, "%s ", " ");
                    fprintf (out, "%10s %10s %4s %4s %6s %10s %10s %s\n", "Actual", "Expected", "Act#", "Exp#", "WS", "Instrument", "Context", "Description");
                    // output header
                    header_done = true;
                }
                // datalog pass/fail value
                pair<string,string> descriptionContextPair = MeasurementSet::DeconstructSpecSignature(signature);
                // normally we want to see the specId of the spec, but if the spec is not available, 
                // use the specId of the measurement
                string specId = expected.hasTime() ? expected.specificationIdentifier : actual.specificationIdentifier;
                pair<string,string> workstationInstrumentListPair = MeasurementSet::DeconstructSpecIdentifier(specId);
                if (m_showAll)
                    fprintf (out, "%s ", !expected.hasTime() ? "S" : (actual.time > expected.time) ? "F" : "P");
                fprintf (out, "%10s %10s %4s %4s %6s %10s %10s %s\n", actual.timeString().c_str(), 
                         expected.hasTime() ? (expected.timeString().c_str()) : "No Spec", 
                         "1",
                         "1",
                         workstationInstrumentListPair.first.c_str(), 
                         workstationInstrumentListPair.second.c_str(), 
                         descriptionContextPair.second.c_str(), 
                         descriptionContextPair.first.c_str());

        }
        // Select fail bin
        if (expected.hasTime() && actual.time > expected.time)
            rval = false;
    }
    return rval;
}

//
// Test a multisite measurement against its specification
// 
bool PUTSpecifications::CHECK_MULTISITE (FILE* out, const string &signature, const Specification &expected, const Specification &actual, bool &header_done)
{
    bool rval = true;
    if (actual.hasMultisiteTime() && actual.numSites > 0 && (m_showAll || (actual.numSites == expected.numSites)))
    {
        if (m_showAll || (expected.hasMultisiteTime() && actual.multisiteTime > expected.multisiteTime))
        {
            if (!header_done)
            {
                fprintf (out, "\nPerformance unit test Multisite %s:\n", m_showAll ? "results" : "failures");
                // in showAll mode there is an extra pass/fail field in the output
                if (m_showAll)
                    fprintf (out, "%s ", " ");
                fprintf(out, "%10s %10s %4s %4s %6s %10s %10s %s\n", "Actual", "Expected", "Act#", "Exp#", "WS", "Instrument", "Context", "Description");
                // output header
                header_done = true;
            }
            // datalog pass/fail value
            pair<string,string> descriptionContextPair = MeasurementSet::DeconstructSpecSignature(signature);
            // normally we want to see the specId of the spec, but if the spec is not available, 
            // use the specId of the measurement
            string specId = expected.hasMultisiteTime() ? expected.specificationIdentifier : actual.specificationIdentifier;
            pair<string,string> workstationInstrumentListPair = MeasurementSet::DeconstructSpecIdentifier(specId);
            if (m_showAll)
                fprintf (out, "%s ", (!expected.hasMultisiteTime() || actual.numSites!=expected.numSites) ? 
                        "S" : (actual.multisiteTime > expected.multisiteTime) ? "F" : "P");

            fprintf (out, "%10s %10s %4d %4d %6s %10s %10s %s\n", 
                     actual.multisiteTimeString().c_str(), 
                     (expected.hasMultisiteTime() && actual.numSites==expected.numSites) ? (expected.multisiteTimeString().c_str()) : "No Spec",
                     actual.numSites,
                     expected.numSites,
                     workstationInstrumentListPair.first.c_str(), 
                     workstationInstrumentListPair.second.c_str(), 
                     descriptionContextPair.second.c_str(), 
                     descriptionContextPair.first.c_str());

            // Select fail bin
            if (expected.hasMultisiteTime() && actual.numSites==expected.numSites && actual.multisiteTime > expected.multisiteTime)
                rval = false;
        }
    }
    return rval;
}

//
// Test measured values against their specifications
bool PUTSpecifications::EvaluatePerformance(const char *filename)
{
    bool rval = true;
    FILE *outfile = NULL;
    try
    {
        if (filename)
            outfile = fopen(filename, "w");
        if (!outfile)
            outfile = stdout;

        //
        // Fail if workstation is not recognized
        if (!WorkstationSpecifiers::Instance().knownWorkstation())
            throw runtime_error("Workstation type is not known.");

        if (!WorkstationSpecifiers::Instance().correctTunedAdm())
            throw runtime_error("Tuned profile is not correct.");

        if (!specifications.specValid())
            throw runtime_error("Errors in PUT specifications.");


        for (std::map<int, MeasurementSet>::const_iterator siteCountToMeasurementSetMapIter = siteCountToMeasurementSetMap.begin(); 
              siteCountToMeasurementSetMapIter != siteCountToMeasurementSetMap.end(); siteCountToMeasurementSetMapIter++)
        {
            bool header_done = false;
            int nSites = siteCountToMeasurementSetMapIter->first;

            // Iterate over the measurements
            const MeasurementSet& measurements = siteCountToMeasurementSetMapIter->second;
            for (SpecToVectorMap::const_iterator measurementsIter = measurements.specToVectorMap.begin();
                 measurementsIter != measurements.specToVectorMap.end(); measurementsIter++)
            {
                const string& specSignature = measurementsIter->first;
                const std::vector<Specification> & measurementVec = measurementsIter->second;
                for (std::vector<Specification>::const_iterator measurementVecIter = measurementVec.begin(); 
                      measurementVecIter != measurementVec.end(); ++measurementVecIter)
                {
                    const string& specIdentifier = measurementVecIter->specificationIdentifier;
                    Specification spec;

                    // Multiple sites, check multisite
                    if (nSites > 1)
                    {
                        // Choose the appropriate spec
                        specifications.GetSpecification(specSignature, specIdentifier, true, spec);
                        rval &= CHECK_MULTISITE(outfile, specSignature, spec, *measurementVecIter, header_done);
                    }
                    else // single site, check spec value
                    {
                        // Choose the appropriate spec
                        specifications.GetSpecification(specSignature, specIdentifier, false, spec);
                        rval &= CHECK_MEASUREMENT(outfile, specSignature, spec, *measurementVecIter, header_done);
                    }
                }
            }
        }
    }
    catch (runtime_error& e)
    {
        ostringstream errMsg;
        errMsg << "Error in evaluating PUT measurements: " << e.what() << endl;
        cerr << errMsg.str();
        rval = false;
    }
    if (filename)
        fclose(outfile);
    return rval;
}

//
// Store vector of samples in the measurement structure
void PUTSpecifications::AddMeasurement(int siteCount, const std::string& statementSignature, const std::string& context, const std::string& instrument, const vector<double>& samplesArg)
{
    siteCountToMeasurementSetMap[siteCount].AddMeasurement(statementSignature, context, instrument, samplesArg);
    siteCountToMeasurementSetMap[siteCount].SetNumSites(siteCount);
}

//
// Iterate over all of the measurements
void PUTSpecifications::ProcessSamples()
{
    // Generate values
    std::map<int, MeasurementSet>::iterator firstSiteMeasurementSetMapIter = siteCountToMeasurementSetMap.find(1);

    for (std::map<int, MeasurementSet>::iterator siteCountToMeasurementSetMapIter = siteCountToMeasurementSetMap.begin(); 
          siteCountToMeasurementSetMapIter != siteCountToMeasurementSetMap.end(); siteCountToMeasurementSetMapIter++)
    {
        int siteCount = siteCountToMeasurementSetMapIter->first;
            // If this is a multi-site run and there exists a single site dataset, set Multisite Time
        if (siteCount > 1 && firstSiteMeasurementSetMapIter != siteCountToMeasurementSetMap.end())
        {
            SpecToVectorMap& nSiteMeasurements = siteCountToMeasurementSetMapIter->second.specToVectorMap;
            const SpecToVectorMap& singleSiteMeasurements = firstSiteMeasurementSetMapIter->second.specToVectorMap;
            //
            // iterate over the single site measurements
            for (SpecToVectorMap::const_iterator singleSiteMeasurementsIter = singleSiteMeasurements.begin();
                 singleSiteMeasurementsIter != singleSiteMeasurements.end(); singleSiteMeasurementsIter++)
            {
                const string& specSignature = singleSiteMeasurementsIter->first;
                SpecToVectorMap::iterator nSiteMeasurementsIter = nSiteMeasurements.find(specSignature);
                if (nSiteMeasurementsIter == nSiteMeasurements.end())
                {
                    ostringstream errMsg;
                    errMsg << "Warning: " << siteCount << " sites measurement not found for " << specSignature;
                    cerr << errMsg.str();
                    continue;
                }
                std::vector<Specification> & nSiteMeasurementVec = nSiteMeasurementsIter->second;
                const std::vector<Specification> & singleSiteMeasurementVec = singleSiteMeasurementsIter->second;
                if (nSiteMeasurementVec.size() != singleSiteMeasurementVec.size())
                    continue;

                int numCalls = singleSiteMeasurementVec.size();
                for (int i = 0; i < numCalls; ++i)
                {
                    double singleSiteMeasurement = singleSiteMeasurementVec[i].time;
                    double nSiteMeasurement = nSiteMeasurementVec[i].time;
                    nSiteMeasurementVec[i].SetTimeValues (singleSiteMeasurement, nSiteMeasurement, siteCount);
                }
            }
        }
    }
}

//
// show all mode will display all of the measurements whether they were
// passing, failing or skipped because there was no defined specification.
// It is intended for checking to make sure that the specifications were
// defined properly.
void PUTSpecifications::setShowAll(bool showAll)
{
    m_showAll = showAll;
}

PUTSpecifications::PUTSpecifications() : m_showAll(false)
{
    try
    {
        if (getenv("PUT_SHOW_ALL_MEASUREMENTS") != NULL)
            m_showAll = true;
        ReadSpecifications();
    }
    catch (runtime_error &e)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << e.what() << endl;
        cerr << errMsg.str();
    }
}

// read in xml files for defining specifications
void PUTSpecifications::ReadSpecifications()
{
    // Read the specifications from the spec files.

    // Try reading the specifications from the directory in the vobs first
    string specFileDirectory = "/vobs/sys/unison_test/PUT/specifications";
    fs::path specPath(specFileDirectory);
    if (!exists(specPath) || !fs::is_directory(specPath))
    {
        // We are not in a view, try reading specifications from TRILLIUM_DIR
        string trilliumDir = LTXC::Cosmos::FileUtil::getUnitTestPath();
        specPath = fs::path(string(trilliumDir) + "/unit_test/PUT/specifications");
        if (!exists(specPath) || !fs::is_directory(specPath))
            throw runtime_error("Specification directory not found");
        cout << "specification directory is: " << specPath << endl;
    }

    // Directory has been opened, now read the specification files
    fs::directory_iterator dend;
    for (fs::directory_iterator specPathIter = fs::directory_iterator(specPath); specPathIter != dend; specPathIter++)
    {
        fs::directory_entry& file = *specPathIter;
        if (file.status().type() != fs::regular_file)
            continue;
        //
        // If the file is an xml, but not PUT_workstations.xml then treat it as a spec file.
        if (file.path().extension() == ".xml" && file.path().filename() != "PUT_workstations.xml")
        {
            // this message might be unnecessarily verbose
            ostringstream errMsg;
            errMsg << "Reading performance specifications from: " << file.path().filename() << endl;
            cout << errMsg.str();
            xmlTextReaderPtr reader;
            reader = xmlReaderForFile(file.path().c_str(), NULL, 0);
            if (reader != NULL)
            {
                if (!specifications.readFromXML(reader))
                    throw runtime_error(string("Failed to parse ") + file.path().generic_string());
                xmlFreeTextReader(reader);
            }
            else
                throw runtime_error(string("Unable to open ") + file.path().generic_string());
        }
    }

    string specIdentifier = WorkstationSpecifiers::Instance().GetWorkstationSpecifier();
    std::cout << "CPU Model Name : " << specIdentifier << std::endl;
    string centOSSpecIdentifier = WorkstationSpecifiers::Instance().GetWorkstationCentOSSpecifier();
    std::cout << "CentOS Version : " << centOSSpecIdentifier << std::endl;
    string tunedAdmSpecIdentifier = WorkstationSpecifiers::Instance().GetWorkstationTunedAdmSpecifier();
    std::cout << "Tuned profile : " << tunedAdmSpecIdentifier << std::endl;

    if (specifications.empty())
        throw runtime_error("No performance specifications found");
}

