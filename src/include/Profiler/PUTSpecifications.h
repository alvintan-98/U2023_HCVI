#pragma once
#include <string>
#include <map>
#include <vector>

class _xmlTextWriter;
class _xmlTextReader;

namespace LTXC {

static const char *Delimiter = "__"; // this goes between statement name and context in the statement signature
static int delimiterLen = 2;
class ExcelXML
{
public:
    enum PUTFileType
    {
        MeasurementsFile,
        SpecFile,
        MultisiteSpecFile,
        ReportFile,
        WorkstationFile,
        UnknownFile
    };
    typedef const std::pair<std::string,std::string> Attribute;
    typedef std::vector<std::pair<std::string,std::string> > AttributeList;
    static const char *worksheetTag;
    static const char *rowTag;
    static const char *columnTag;
    static const char *dataTag;
    static const char *cellTag;
    static const char *nameTag;
    static const char *styleTag;
    static const char *stylesTag;
    static const char *styleIdDefinitionTag;
    static const char *styleIdUsageTag;
    static const char *typeTag;
    static const char *mergeDownTag;
    static const char *indexTag;
    static const char *workbookTag;
    static const char *textTag;
    static const char *authorTag;
    static const char *lastAuthorTag;
    static const AttributeList noAttributes;

    static void WriteHeader(_xmlTextWriter* writer, PUTFileType pft = UnknownFile, const char *programName = NULL);
    static void WriteFooter(_xmlTextWriter* writer);
    static bool WriteCell(_xmlTextWriter* writer, const std::string &type, const std::string &value, const Attribute &attribute);
    static bool WriteCell(_xmlTextWriter* writer, const std::string &type, const std::string &value, const AttributeList& attributes = noAttributes);
    static bool WriteTag (_xmlTextWriter* writer, const std::string &tag, const std::string& value = std::string(), const AttributeList& attributes = noAttributes);
    static bool OpenTag (_xmlTextWriter* writer, const std::string &tag, const AttributeList& attributes = noAttributes);
    static bool CloseTag (_xmlTextWriter* writer);
    static std::string GetStringForFileType(ExcelXML::PUTFileType pft);
    static PUTFileType GetFileTypeForString(std::string fileTypeString);
};

//
// This class stores a specification. It can also store a set of measurements from the profiler
class Specification
{
public:
    std::string specificationIdentifier; // workstation Id : instrument list
    double time;                         // time normalized to seconds
    double pte;                          // percentage value (OLD - for conversion)
    double multisiteTime;                // multisite time
    double stdDev;                       // standard deviation of samples.
    double stdDevMultisite;              // standard deviation of multisite data
    int numSites;                        // number of sites for multisite data       
    std::string overrideString;          // allows an instrument specific spec to be slower than a general spec
    std::vector<double> samples;         // vector of measurements from the profiler
    //
    // API for specifications
    Specification() : time(0.0), pte(0.0), multisiteTime(0.0), numSites(1), specificationIdentifier(), overrideString() { };
    Specification(const std::string & specificationIdentifier_arg, const std::string & time_arg, const std::string & pte_arg, const std::string & multisiteTime_arg, const int numSites, const std::string & overrideString);
    static std::string timeString(double value);
    std::string timeString() const; // formatted time string with units
    static double timeValue(std::string timeString);
    std::string multisiteTimeString() const;  // formatted multisiteTime string with units
    std::string stddevString() const;

    void init() { time = 0.0; pte = 0.0; multisiteTime = 0.0; overrideString.clear(); specificationIdentifier.clear(); }
    bool hasPTE() const { return (pte > 0);  }
    bool hasMultisiteTime() const { return (multisiteTime > 0); }
    bool hasTime() const { return (time > 0); }
    bool empty() const { return (!(hasTime() || hasPTE() || hasMultisiteTime())); }
    //
    // API for performance measurements
    Specification(const std::string & specificationIdentifier_arg, const std::vector<double> &samplesArg);
    void SetSamples(const std::vector<double> &samplesArg); // add additional samples to a measurement
    void ProcessSamples();                                  // average the samples, store the result in time member
    void SetTimeValues (double singleSiteTime, double nSiteTime, int nSites);

private:
    double mean() const;
    double stddev(double vecMean) const;
    bool removeOneSample();
    static std::map<std::string,double> unitsMap;
}; 

std::ostream& operator<< (std::ostream& out, const Specification& spec);

typedef std::map <std::string, std::vector<Specification> > SpecToVectorMap;

class SpecificationSet
{

public:
    SpecificationSet() : numSites(-1), m_allowRedundantSpecs(false), m_specErrors(false) {};
    bool readFromXML(_xmlTextReader* reader, bool allowRedundantSpecs = false, int pteSites = -1);
    bool writeToXML(_xmlTextWriter* writer, const std::string &sheetName) const;
    bool GetSpecification (const std::string &specSignature, const std::string& specificationIdentifier, bool getMultisite, Specification &spec) const;
    bool GetExactSpecification(const std::string &specSignature, const std::string& specificationIdentifier, Specification &spec) const;
    void AddSpecification (const std::string &statementSignature, const std::string &context, Specification spec);
    bool empty() { return specToVectorMap.empty(); }
    static std::pair<std::string,std::string> DeconstructSpecSignature (const std::string &specSignature);
    static std::string MakeSpecIdentifier (const std::string &workstationId, const std::string &instrumentList);
    static std::pair<std::string,std::string> DeconstructSpecIdentifier (const std::string &specIdentifier);
    SpecToVectorMap specToVectorMap;
    std::string GetFileType() const;
    void SetFileType(std::string fileType);
    void SetProgramName(std::string programNameArg)  { programName = programNameArg; }
    std::string GetProgramName() const { return programName; }
    int GetNumSites() const { return numSites; }
    void SetNumSites(int numSitesArg) { numSites = numSitesArg; }
    bool specValid() { return (m_specErrors == false); }
    static std::string stripUtl (const std::string& input); // remove UTL:: from a function signature
    
protected:
    ExcelXML::PUTFileType fileType;
    int numSites;

private:
    std::string programName;
    bool processNode (_xmlTextReader* reader, const int pteSites);
    bool addSpecsToTree(_xmlTextWriter* writer) const;
    bool m_allowRedundantSpecs; // if false, an exception will be thrown if the same spec exists twice
    bool m_specErrors; // errors found while parsing specifications files

    friend class PUTSpecifications; // needs to access specToMeasurementMap
};


class WorkstationSpecifiers
{
private:
    class WorkstationSpec
    {
    public:
        std::string m_processor;
        uint64_t m_ram;
        uint64_t m_swapSpace;
        std::string m_os;
        WorkstationSpec() {}
        WorkstationSpec (const std::string& processor, uint64_t ram, uint64_t swapSpace, const std::string& os);
        bool isMatch(const WorkstationSpec& other) const;
    };

public:
    static WorkstationSpecifiers& Instance();
    const std::string& GetWorkstationSpecifier();
    const std::string& GetWorkstationCentOSSpecifier();
    const std::string& GetWorkstationTunedAdmSpecifier();
    bool writeToFile(const std::string &filename) const;
    void Initialize(const std::string& processor, uint64_t ram, uint64_t swapSpace, const std::string& os);
    bool knownWorkstation() const;
    bool correctTunedAdm() const;

private:
    bool processNode(_xmlTextReader* reader);
    bool readFromFile(const std::string &filename);
    void AddSpecifier (const std::string &specifier, const std::string& processor, uint64_t ram, uint64_t swapSpace, const std::string& os);

    WorkstationSpecifiers(); // private constructor for singleton
    WorkstationSpec m_workstationSpec;
    std::string m_workstationSpecName;
    std::string m_workstationCentOSSpecName;
    std::string m_workstationTunedAdmProfileName;
    std::map<std::string, std::vector<WorkstationSpec> > workstationIDToSpecMap;
    bool m_knownWorkstation;
    bool m_correctTunedAdm;
    friend class TestValidation;
    friend std::ostream& operator<< (std::ostream& out, const WorkstationSpec &spec);
};

}
