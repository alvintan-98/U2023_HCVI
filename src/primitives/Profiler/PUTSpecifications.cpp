#include "Profiler/PUTSpecifications.h"
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <sstream>
#include <stdexcept>
#include <string.h>
#include <vector>
#include <iostream>
#include <algorithm>
#include <libxml/xmlreader.h>
#include <libxml/xmlwriter.h>
#include <ctime>
#include "cosmlib/file/FileUtil.h"

using namespace std;
using namespace LTXC;

// map of unit strings to multipliers
map<string,double> Specification::unitsMap =
{
    {"s", 1.0},
    {"ms", 1.0e-3}, 
    {"us", 1.0e-6},
    {"ns", 1.0e-9},
    {"ps", 1.0e-12}
};

namespace {
};

// column names in the specifications XML file
enum worksheetColumns
{
    SignatureColumn = 1,// Column 1: Statement signature
    ContextColumn,      // Column 2: context specifier
    SpecificationIdentifierColumn,   // Column 3: instrument / workstation specifier
    TimeSpecColumn,     // Column 4: time spec
    MultisiteSpecColumn,// Column 5: multisite spec
    NumSitesColumn,     // Column 6: number of sites for MultisiteSpec
    OverrideColumn,     // Column 7: override specifier (in specification files)
    StddevColumn = 7,   // Column 7: stddev (in measurement files)
    worksheetColumnsCount
};


//
// Tag strings used in the XML syntax
const char *ExcelXML::worksheetTag = "Worksheet";
const char *ExcelXML::rowTag = "Row";
const char *ExcelXML::columnTag = "Column";
const char *ExcelXML::dataTag = "Data";
const char *ExcelXML::cellTag = "Cell";
const char *ExcelXML::nameTag = "ss:Name";
const char *ExcelXML::styleTag = "Style";
const char *ExcelXML::stylesTag = "Styles";
const char *ExcelXML::styleIdDefinitionTag = "ss:ID";
const char *ExcelXML::styleIdUsageTag = "ss:StyleID";
const char *ExcelXML::typeTag = "ss:Type";
const char *ExcelXML::mergeDownTag = "ss:MergeDown";
const char *ExcelXML::indexTag = "ss:Index";
const char *ExcelXML::workbookTag = "Workbook";
const char *ExcelXML::textTag = "#text";
const char *ExcelXML::authorTag = "Author";
const char *ExcelXML::lastAuthorTag = "LastAuthor";
const ExcelXML::AttributeList ExcelXML::noAttributes;


std::string ExcelXML::GetStringForFileType(ExcelXML::PUTFileType pft)
{
    switch (pft)
    {
    case ExcelXML::MeasurementsFile: return ("Measurements");
    case ExcelXML::SpecFile:         return ("Specifications");  // old format...used PTE
    case ExcelXML::MultisiteSpecFile:return ("MultisiteSpecifications");
    case ExcelXML::ReportFile:       return ("Report");
    case ExcelXML::WorkstationFile:  return ("Workstations");
    }
    return "";
}

ExcelXML::PUTFileType ExcelXML::GetFileTypeForString(std::string fileTypeString)
{
    ExcelXML::PUTFileType fileType;
    if (fileTypeString == "Measurements")
        fileType = ExcelXML::MeasurementsFile;
    else if (fileTypeString == "Specifications")
        fileType = ExcelXML::SpecFile;    
    else if (fileTypeString == "MultisiteSpecifications")
        fileType = ExcelXML::MultisiteSpecFile;
    else if (fileTypeString == "Report")
        fileType = ExcelXML::ReportFile;
    else if (fileTypeString == "Workstations")
        fileType = ExcelXML::WorkstationFile;
    else
        fileType = ExcelXML::UnknownFile;
    return fileType;
}

//
// Match a string against a pattern containing wildcards.
// Supports:
// * - match any string of characters
// [ , ] - comma separated list of choices
// This is a rather simplistic implementation and some combinations
// don't work, especially when you start combining wildcards with
// brackets.
bool WildcardMatch(const string &matchString, const string &pattern)
{
    size_t patternMatchPos = 0, stringMatchPos = 0;

    while (1)
    {
        size_t specialCharPos = pattern.find_first_of("[],*", patternMatchPos);
        //
        // No more special characters, just check for a match of the rest of the strings
        if (specialCharPos == string::npos)
        {
            return (pattern.substr(patternMatchPos) == matchString.substr(stringMatchPos));
        }
        else // check for a match up to the next special character
        {
            size_t matchLength = specialCharPos - patternMatchPos;
            if (pattern.substr(patternMatchPos, matchLength) == matchString.substr(stringMatchPos, matchLength))
            {
                patternMatchPos += matchLength; // advance pattern position to the special character
                stringMatchPos += matchLength;    // advance match string position by the same amount
            }
            else
                return (false);
        }
        // open brackets
        if (pattern[specialCharPos] == '[')
        {   // find corresponding close brackets
            size_t closeBracketPos = pattern.find(']', specialCharPos);
            if (closeBracketPos == string::npos)
            {
                cerr << "Bad match string: " << pattern << endl;
                return (false);
            }
            else
            {
                // check each of the comma separated values within the brackets
                bool foundTupleMatch = false;
                size_t tupleEndPos = -1;
                patternMatchPos++;
                while ((tupleEndPos = pattern.find_first_of(",]", patternMatchPos)) != string::npos &&
                       tupleEndPos <= closeBracketPos)
                {
                    string tupleString = pattern.substr(patternMatchPos, tupleEndPos - patternMatchPos);
                    if (matchString.substr(stringMatchPos, tupleString.size()) == tupleString)
                    {
                        foundTupleMatch = true;
                        stringMatchPos += tupleString.size();
                        patternMatchPos = closeBracketPos + 1;
                        break;
                    }
                    patternMatchPos = tupleEndPos + 1;
                }
                // none of the comma separated values matched our string
                if (!foundTupleMatch)
                    return (false);
            }
        }
        // Wildcard
        else if (pattern[patternMatchPos] == '*')
        {
            if (patternMatchPos + 1 == pattern.size()) // pattern ended with wildcard
                return (true);
            else
            {   // look at what follows the wildcard up to the next special character
                size_t nextSpecialCharPos = pattern.find_first_of("[],*", patternMatchPos + 1);
                size_t postWildcardLength = (nextSpecialCharPos == string::npos) ?
                                            (pattern.size() - patternMatchPos - 1) :
                                            (nextSpecialCharPos - patternMatchPos - 1);
                string postWildcardString = pattern.substr(patternMatchPos + 1, postWildcardLength);
                // search for the characters after the wildcard in the match string
                size_t postWildcardMatchPos = matchString.find(postWildcardString, stringMatchPos);
                // we didn't find them, return false
                if (postWildcardMatchPos == string::npos)
                    return (false);
                else // we found them, advance match positions
                {
                    stringMatchPos = postWildcardMatchPos;
                    patternMatchPos = patternMatchPos + 1;
                }
            }
        }
        else // ] or , without corresponding [, error in match string
        {
            cerr << "Bad match string: " << pattern << endl;
            return (false);
        }
    }
    return (true);
}

/////////////////////////////////////////////////////
// Specification class implementation
Specification::
Specification(const std::string& specificationIdentifier_arg, const std::string& time_arg, const std::string& pte_arg, const std::string& multisiteTime_arg, const int numSites, const std::string& override_arg) :
   specificationIdentifier(specificationIdentifier_arg), pte(0.0), multisiteTime(0.0), time(0.0), overrideString(override_arg), numSites(numSites)
{
    // parse time into numeric value, but only if not empty 
    // or both time and multisiteTime are empty
    // timeValue throws error on empty and time can be empty 
    // on multisite spec
    if (!time_arg.empty() || multisiteTime_arg.empty())
        time = timeValue(time_arg);

    // pte is just a double
    int count = sscanf(pte_arg.c_str(), "%lf", &pte);

    if (multisiteTime_arg.empty() && hasPTE() && numSites > 0)
    {
        multisiteTime = ((1-pte) * time * (numSites-1)) + time;
        pte = 0.0;
    }
    // parse multisiteTime strings into numeric values
    else if (!multisiteTime_arg.empty())
    {
        multisiteTime = timeValue(multisiteTime_arg);
        pte = 0.0;
    }
}

//
// convert double value for time into a formatted string
string Specification::
timeString(double value)
{
    char buf[80] = { '\0' };
    if (value != 0)
    {
        for (map<string, double>::iterator unitsMapIter = unitsMap.begin(); unitsMapIter != unitsMap.end(); unitsMapIter++)
        {
            double convertedValue = (value / unitsMapIter->second);
            if (fabs(convertedValue) >= 1.0 && fabs(convertedValue) < 1000)
            {
                sprintf(buf, "%7.3f%s", convertedValue, unitsMapIter->first.c_str());
                break;
            }
        }
    }
    return buf;
}

double Specification::
timeValue(string timeString)
{
    // parse time strings into their numeric values
    double value = -1;
    char buf[20] = { '\0' };
    //
    // time string is a double and a unit
    int count = sscanf(timeString.c_str(), "%lf%s", &value, buf);
    for (int i = 0; i < sizeof(buf); i++)
        buf[i] = tolower(buf[i]);
    if (count != 2 || value == -1 || unitsMap.count(buf) == 0)
        throw runtime_error(string("illegal time string: ") + timeString);
    // look up the multiplier associated with the units in a map
    double multiplier = unitsMap[buf];
    return (value * multiplier);
}

string Specification::
timeString() const
{
    return timeString(time);
}

string Specification::
multisiteTimeString() const
{
    return timeString(multisiteTime);
}

//
// convert double value for stddev into a formatted string
string Specification::
stddevString() const
{
    return timeString(stdDev);
}


Specification::Specification(const std::string & specificationIdentifier_arg, const std::vector<double> &samplesArg) : 
specificationIdentifier(specificationIdentifier_arg), pte(0), multisiteTime(0), time(0), stdDev(0), stdDevMultisite(0), overrideString("")
{
    SetSamples(samplesArg);
}

void Specification::SetSamples(const std::vector<double> &samplesArg)
{
    samples = samplesArg;
    ProcessSamples();     // calculate mean of samples and store in the time field
}

// calculate mean of samples vector
double Specification::mean() const
{
    double sum = 0.0;
    for (vector<double>::const_iterator samplesIter = samples.begin(); samplesIter != samples.end(); samplesIter++)
        sum += *samplesIter;

    if (!samples.empty())
        return (sum / samples.size());
    return 0.0;
}

// calculate stddev of samples vector
double Specification::stddev(double vecMean) const
{
    double sum = 0.0;
    if (samples.size() > 1)
    {
        for (vector<double>::const_iterator samplesIter = samples.begin(); samplesIter != samples.end(); samplesIter++)
        {
            double diff = *samplesIter - vecMean;
            sum += diff * diff;
        }
        return (sqrt(sum/(samples.size()-1)));
    }
    return 0;
}

//
// Remove the sample with the largest deviation from the mean,
// but only if it is greater than the standard deviation
bool Specification::removeOneSample()
{
    double vecMean = mean();
    double vecStddev = stddev(vecMean); // calculate the standard deviation
    //
    // find the largest deviation from the mean. 
    double largestDeviation = 0.0;
    vector<double>::iterator largestDeviationSample;
    for (vector<double>::iterator samplesIter = samples.begin(); samplesIter != samples.end(); samplesIter++)
    {
        double diff = fabs(*samplesIter - vecMean);
        if (diff > largestDeviation)
        {
            largestDeviation = diff;
            largestDeviationSample = samplesIter;
        }
    }
    //
    // Remove it only if it is greater than the standard deviation
    if (largestDeviation > vecStddev)
    {
        samples.erase(largestDeviationSample); // remove this sample
        return true;
    }
    return false;
}

//
// remove up to two samples if their variance is greater than the stddev
void Specification::ProcessSamples()
{
    const int maxCountToRemove = 2;

    bool removedFlag = true;
    for (int removedCount = 0; removedCount < maxCountToRemove && removedFlag; removedCount++)
        removedFlag = removeOneSample();

    time = mean(); // recalculate the mean and store the result as the time
    stdDev = stddev(time);
}

void Specification::SetTimeValues (double singleSiteTime, double nSiteTime, int nSites)
{
    time = singleSiteTime;
    multisiteTime = nSiteTime;
    numSites = nSites;
}

std::ostream& operator<< (std::ostream& out, const Specification& spec)
{
    out << spec.specificationIdentifier << " time=" << spec.timeString() << ", multisiteTime=" << spec.multisiteTimeString();
    out << ", numSites= " << spec.numSites;
    if (!spec.overrideString.empty())
        out << ", override=" << spec.overrideString;
    return (out);
}

bool ExcelXML::
WriteTag (_xmlTextWriter* writer, const string &tag, const string& value, const AttributeList& attributes)
{
    bool rval = true;
    rval &= OpenTag (writer, tag, attributes);
    if (!value.empty())
        rval &= (xmlTextWriterWriteString(writer, BAD_CAST value.c_str()) >= 0);
    rval &= CloseTag (writer);
    return rval;
}

bool ExcelXML::
OpenTag (_xmlTextWriter* writer, const string &tag, const AttributeList& attributes)
{
    bool rval = true;
    rval &= (xmlTextWriterStartElement(writer, BAD_CAST tag.c_str()) >= 0); // Start element
    for (AttributeList::const_iterator attributeIter = attributes.begin(); attributeIter != attributes.end(); attributeIter++)
    {
        rval &= (xmlTextWriterWriteAttribute(writer, BAD_CAST attributeIter->first.c_str(), BAD_CAST attributeIter->second.c_str()) >= 0);
    }
    return rval;
}

bool ExcelXML::
CloseTag (_xmlTextWriter* writer)
{
    bool rval = true;
    rval &= (xmlTextWriterEndElement(writer) >= 0); // End cell element
    return rval;
}

//
// Helper function to write the XML for one cell of the spreadsheet
// Note that value could be empty. We want to ability to put empty cells into the
// spreadsheet as a placeholder.
bool ExcelXML::
WriteCell(xmlTextWriterPtr writer, const std::string &type, const std::string &value, const Attribute &attribute)
{
    bool rval = true;
    rval &= (xmlTextWriterStartElement(writer, BAD_CAST cellTag) >= 0); // Start cell element

    // optional attribute
    if (!attribute.first.empty() && !attribute.second.empty())
        rval &= (xmlTextWriterWriteAttribute(writer, BAD_CAST attribute.first.c_str(), BAD_CAST attribute.second.c_str()) >= 0);

    // the value goes into a data element
    if (!value.empty())
    {
        rval &= (xmlTextWriterStartElement(writer, BAD_CAST dataTag) >= 0); // Start data element
        rval &= (xmlTextWriterWriteAttribute(writer, BAD_CAST typeTag, BAD_CAST type.c_str()) >= 0);
        rval &= (xmlTextWriterWriteString(writer, BAD_CAST value.c_str()) >= 0);
        rval &= (xmlTextWriterEndElement(writer) >= 0); // End data element
    }
    rval &= (xmlTextWriterEndElement(writer) >= 0); // End cell element
    return rval;
}

bool ExcelXML::
WriteCell(xmlTextWriterPtr writer, const std::string &type, const std::string &value, const AttributeList& attributes)
{
    bool rval = true;
    rval &= OpenTag (writer, cellTag, attributes);

    // the value goes into a data element
    if (!value.empty())
    {
        AttributeList att;
        att.push_back(make_pair(typeTag, type.c_str()));
        rval &= OpenTag (writer, dataTag, att);
        rval &= (xmlTextWriterWriteString(writer, BAD_CAST value.c_str()) >= 0);
        rval &= CloseTag (writer); // End data element
    }
    rval &= CloseTag (writer); // End cell element
    return rval;
}


/////////////////////////////////////////////////////
// SpecificationSet class implementation
//
// Output the contents of the specification set to XML
bool SpecificationSet::
addSpecsToTree(xmlTextWriterPtr writer) const
{
    try
    {
        for (SpecToVectorMap::const_iterator specsIter = specToVectorMap.begin(); specsIter != specToVectorMap.end(); specsIter++)
        {
            // Deconstruct the map key into signature and context
            pair<string,string> descriptionContextPair = DeconstructSpecSignature(specsIter->first);
            string description = descriptionContextPair.first;
            string context = descriptionContextPair.second;

            // Iterate over the list of specifications for this entry
            const vector<Specification>& specList = specsIter->second;
            int specCount = specList.size();
            for (vector<Specification>::const_iterator specListIter = specList.begin(); specListIter != specList.end(); specListIter++)
            {
                // Row tag
                if (xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::rowTag) < 0)
                    throw runtime_error("Failed to add row start element.");

                ostringstream mergeDownCount;
                mergeDownCount << specCount-1;
                if (specListIter == specList.begin()) 
                {   // Only the first entry in the list gets the signature and context columns
                    // These entries will get a mergeDown formatting attribute if there is more
                    // than one spec in the list.
                    //
                    ExcelXML::AttributeList att;
                    att.push_back(make_pair(ExcelXML::mergeDownTag,mergeDownCount.str())); 

                    // 1. statement signature column
                    if (!ExcelXML::WriteCell(writer, "String", description, att))
                        throw runtime_error("Failed to write data.");
                    //
                    // 2. context column
                    if (!ExcelXML::WriteCell(writer, "String", context, att))
                        throw runtime_error("Failed to write data.");
                }
                //
                // 3. specificationIdentifier column, this column gets a cellIndex attribute
                //    to force it to be in column 3, since columns 1 and 2 may have been skipped
                ostringstream indexValue;
                indexValue << SpecificationIdentifierColumn;
                if (!ExcelXML::WriteCell(writer, "String", specListIter->specificationIdentifier, make_pair(ExcelXML::indexTag, indexValue.str())))
                    throw runtime_error("Failed to write data.");
                //
                // 4. spec column 
                // For Measurements only write if this is single-site measure sheet and there is no multisite time
                // It could be a multisite sheet, but single-site time because of API in a site loop, so might be writing this
                // even on a multisite sheet. 
                bool timeIsSiteLooped = false;
                bool hasMultisite = false;
                if (GetNumSites() > 1)
                {
                    if (specListIter->multisiteTimeString().empty())
                    {
                        // > 1 site, no multisiteTimeString, 
                        // if timeString is !empty, it's really a site-loop value
                        timeIsSiteLooped = !specListIter->timeString().empty(); 
                    }
                    else
                    {
                        hasMultisite = true; // more than 1 site, multisiteTimeString is not empty
                    }
                }
                // Do not write single site-time if it's really a site loop or we have valid multisite data
                // because then it's a multisite 'sheet' and we are duplicating data
                if (!ExcelXML::WriteCell(writer, "String", (fileType == ExcelXML::MeasurementsFile && (timeIsSiteLooped || hasMultisite)) ? "" : specListIter->timeString()))
                        throw runtime_error("Failed to write data.");
                //
                // 5. multisiteTime column
                if (!ExcelXML::WriteCell(writer, "String", timeIsSiteLooped ? specListIter->timeString() : specListIter->multisiteTimeString()))
                    throw runtime_error("Failed to write data.");
                //
                // 6. numSites column
                if (!ExcelXML::WriteCell(writer, "Number", specListIter->numSites > 0 ? to_string(specListIter->numSites) : (timeIsSiteLooped ? to_string(GetNumSites()) : "")))
                    throw runtime_error("Failed to write data.");
                //
                // 7. stddev / override column
                if (fileType == ExcelXML::MeasurementsFile)
                {
                    if (!ExcelXML::WriteCell(writer, "String", specListIter->stddevString()))
                        throw runtime_error("Failed to write data.");
                }
                else
                {
                if (!ExcelXML::WriteCell(writer, "String", specListIter->overrideString))
                    throw runtime_error("Failed to write data.");
                }
                
                xmlTextWriterEndElement(writer); // End Row element
            }
        }
    }
    catch (runtime_error& e)
    {
        cerr << __PRETTY_FUNCTION__ << " " << e.what() << endl;
        return (false);
    }
    return (true);
}

std::string SpecificationSet::stripUtl (const std::string& input)
{
    static std::string stripString = "UTL::";
    std::string rval;
    int prev_loc = 0;
    do
    {
        // look for next instance of the string
        size_t loc = input.find (stripString, prev_loc);
        // not found, add remained of the string to rval
        if (loc == std::string::npos)
        {
            rval += input.substr(prev_loc, input.size()-prev_loc);
            break; // exit while loop
        }
        else // found, add substring up to next instance of string
        {
            rval += input.substr(prev_loc, loc-prev_loc);
            prev_loc = loc + stripString.size();
        }
    } while (1);
    return rval;
}

// Add a specification to the specification set
void SpecificationSet::
AddSpecification(const std::string& statementSignature, const std::string& context, Specification spec)
{
    string specSignature = stripUtl(statementSignature) + Delimiter + context;
    std::vector<Specification>& specVector = specToVectorMap[specSignature];
    // See if we already have this exact spec
    if (!m_allowRedundantSpecs)
    {
        for (auto specVectorIter = specVector.begin(); specVectorIter != specVector.end(); specVectorIter++)
        {
            // this will be caught in processNode
            if (spec.specificationIdentifier == specVectorIter->specificationIdentifier)
                throw runtime_error ("specification already exists.");
        }
    }
    specToVectorMap[specSignature].push_back(spec);
}
//
// Write a header for an excel xml file. This contains the workbook element, and the list of styles
void ExcelXML::
WriteHeader(xmlTextWriterPtr writer, PUTFileType pft, const char *programName)
{
    // Start the document with the xml default for the version
    if (xmlTextWriterStartDocument(writer, NULL, NULL, NULL) < 0)
        throw runtime_error("testXmlwriterFilename: Error at xmlTextWriterStartDocument\n");

    xmlTextWriterSetIndent(writer, 4);
    xmlTextWriterWriteString(writer, BAD_CAST "<?mso-application progid=\"Excel.Sheet\"?>\n");
    // Begin workbook, root of the xml tree
    if ((xmlTextWriterStartElement(writer, BAD_CAST workbookTag) < 0) || // <Workbook>
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "xmlns", BAD_CAST "urn:schemas-microsoft-com:office:spreadsheet") < 0) ||
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "xmlns:o", BAD_CAST "urn:schemas-microsoft-com:office:office") < 0) ||
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "xmlns:x", BAD_CAST "urn:schemas-microsoft-com:office:excel") < 0) ||
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "xmlns:ss", BAD_CAST "urn:schemas-microsoft-com:office:spreadsheet") < 0) ||
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "xmlns:html", BAD_CAST "http://www.w3.org/TR/REC-html40") < 0))
        throw runtime_error("Failed to write header");

    //
    // Write the DocumentProperties fields
    // I hijacked the Author tag to represent file type and LastAuthor to hold the program name.
    AttributeList a;
    a.push_back(make_pair("xmlns", "urn:schemas-microsoft-com:office:office"));
    OpenTag(writer, "DocumentProperties", a);
    WriteTag(writer, authorTag, GetStringForFileType(pft));
    if (programName != NULL)
        WriteTag(writer, lastAuthorTag, programName);
    char buffer[80];
    std::time_t t = std::time(NULL);
    strftime(buffer, sizeof(buffer), "%Y-%m-%dT%T%Z", std::localtime(&t));
    WriteTag(writer, "Created", buffer);
    WriteTag(writer, "Version", "1.0");
    if ((pft == LTXC::ExcelXML::MeasurementsFile) || (pft == LTXC::ExcelXML::WorkstationFile)) {
        std::string pcName = WorkstationSpecifiers::Instance().GetWorkstationSpecifier();
        WriteTag(writer, "PCName", pcName);
        std::string osVersion =  WorkstationSpecifiers::Instance().GetWorkstationCentOSSpecifier();
        WriteTag(writer, "CentOSVersion", osVersion);
        std::string tunedAdmSetup =  WorkstationSpecifiers::Instance().GetWorkstationTunedAdmSpecifier();
        WriteTag(writer, "TunedProfile", tunedAdmSetup);
    }
    CloseTag(writer);

    // Begin styles definition
    if ((xmlTextWriterStartElement(writer, BAD_CAST stylesTag) < 0) || // <Styles>
        (xmlTextWriterStartElement(writer, BAD_CAST styleTag) < 0) || // <Style>
        (xmlTextWriterWriteAttribute(writer, BAD_CAST styleIdDefinitionTag, BAD_CAST "s1") < 0) ||            // S1 definition
        (xmlTextWriterStartElement(writer, BAD_CAST "Font") < 0) || // <Font>                        // Bold
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Bold", BAD_CAST "1") < 0) ||
        (xmlTextWriterEndElement(writer) < 0) || // </Font>
        (xmlTextWriterEndElement(writer) < 0) || // </Style>

        (xmlTextWriterStartElement(writer, BAD_CAST styleTag) < 0) || // <Style>                              // S2 definition
        (xmlTextWriterWriteAttribute(writer, BAD_CAST styleIdDefinitionTag, BAD_CAST "s2") < 0) ||            // Wrap text
        (xmlTextWriterStartElement(writer, BAD_CAST "Alignment") < 0) || // <Alignment>
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Vertical", BAD_CAST "Bottom") < 0) ||
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:WrapText", BAD_CAST "1") < 0) ||
        (xmlTextWriterEndElement(writer) < 0) || // </Alignment>
        (xmlTextWriterEndElement(writer) < 0) || // </Style>

        (xmlTextWriterStartElement(writer, BAD_CAST styleTag) < 0) || // <Style>                              // S3 definition
        (xmlTextWriterWriteAttribute(writer, BAD_CAST styleIdDefinitionTag, BAD_CAST "s3") < 0) ||            // Bottom right
        (xmlTextWriterStartElement(writer, BAD_CAST "Alignment") < 0) || // <Alignment>
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Horizontal", BAD_CAST "Right") < 0) ||
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Vertical", BAD_CAST "Bottom") < 0) ||
        (xmlTextWriterEndElement(writer) < 0) || // </Alignment>
        (xmlTextWriterEndElement(writer) < 0) || // </Style>

        (xmlTextWriterStartElement(writer, BAD_CAST styleTag) < 0) || // <Style>                              // S4 definition
        (xmlTextWriterWriteAttribute(writer, BAD_CAST styleIdDefinitionTag, BAD_CAST "s4") < 0) ||            // Percentage
        (xmlTextWriterStartElement(writer, BAD_CAST "Alignment") < 0) || // <Alignment>
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Horizontal", BAD_CAST "Right") < 0) ||
        (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Vertical", BAD_CAST "Bottom") < 0) ||
        (xmlTextWriterEndElement(writer) < 0) || // </Alignment>
//        (xmlTextWriterStartElement(writer, BAD_CAST "NumberFormat") < 0) || // NumberFormat
//        (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Format", BAD_CAST "Percent") < 0) ||
//        (xmlTextWriterEndElement(writer) < 0) || // </NumberFormat>
        (xmlTextWriterEndElement(writer) < 0)) // </Style>
        throw runtime_error("Failed to write header");

    // Create styles for background colors.
    // S10-S25 are gradually decreasing shades of red
    // S26-S41 are gradually increasing shades of green
    for (int j = 0; j < 2; j++)
        for (int i = 1; i <= 16; i++)
        {
            char color[80], styleId[80];
            if (j == 0)
                sprintf(color, "#FF%02X%02X", i * 16 - 1, i * 16 - 1);
            else
                sprintf(color, "#%02XFF%02X", (16 - i) * 16, (16 - i) * 16);
            sprintf(styleId, "s%d", 16 * j + i + 9);
            if ((xmlTextWriterStartElement(writer, BAD_CAST styleTag) < 0) || // <Style>                              // S4 definition
                (xmlTextWriterWriteAttribute(writer, BAD_CAST styleIdDefinitionTag, BAD_CAST styleId) < 0) ||            // Percentage
                (xmlTextWriterStartElement(writer, BAD_CAST "Interior") < 0) || // <Alignment>
                (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Color", BAD_CAST color) < 0) ||
                (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Pattern", BAD_CAST "Solid") < 0) ||
                (xmlTextWriterEndElement(writer) < 0) || // </Interior>
                (xmlTextWriterEndElement(writer) < 0)) // </Style>
                throw runtime_error("Failed to write header");
        }

    if (xmlTextWriterEndElement(writer) < 0)   // </Styles>
                                               // End styles definition
        throw runtime_error("Failed to write header");
}

//
// Close the excel xml
void ExcelXML::
WriteFooter(xmlTextWriterPtr writer)
{
    xmlTextWriterEndElement(writer); // </Workbook>
    xmlTextWriterEndDocument(writer);
}

//
// Create an XML file for this specification set.
// This contains the worksheet element, the formatting for the columns
// and the column headers. Then it calls AddSpecsToTree to dump the
// Specifications
bool SpecificationSet::
writeToXML(xmlTextWriterPtr writer, const std::string& worksheetName) const
{
    try
    {
        //
        // Begin worksheet element
        if ((xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::worksheetTag) < 0) || // <Worksheet>
            (xmlTextWriterWriteAttribute(writer, BAD_CAST ExcelXML::nameTag, BAD_CAST worksheetName.c_str()) < 0) ||
            // Begin table element
            (xmlTextWriterStartElement(writer, BAD_CAST "Table") < 0) || // <Table>

            // Formatting for signature column
            (xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::columnTag) < 0) || // <Column>
            (xmlTextWriterWriteAttribute(writer, BAD_CAST ExcelXML::styleIdUsageTag, BAD_CAST "s2") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:AutoFitWidth", BAD_CAST "0") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Width", BAD_CAST "400") < 0) ||
            (xmlTextWriterEndElement(writer) < 0) || // </Column>

            // Formatting for context column
            (xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::columnTag) < 0) || // <Column>
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:AutoFitWidth", BAD_CAST "0") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Width", BAD_CAST "75") < 0) ||
            (xmlTextWriterEndElement(writer) < 0) || // </Column>

            // Formatting for specificationIdentifier column
            (xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::columnTag) < 0) || // <Column>
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:AutoFitWidth", BAD_CAST "0") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Width", BAD_CAST "100") < 0) ||
            (xmlTextWriterEndElement(writer) < 0) || // </Column>

            // Formatting for spec column
            (xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::columnTag) < 0) || // <Column>
            (xmlTextWriterWriteAttribute(writer, BAD_CAST ExcelXML::styleIdUsageTag, BAD_CAST "s3") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:AutoFitWidth", BAD_CAST "0") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Width", BAD_CAST "85") < 0) ||
            (xmlTextWriterEndElement(writer) < 0) || // </Column>

            // Formatting for multisiteTime column
            (xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::columnTag) < 0) || // <Column>
            (xmlTextWriterWriteAttribute(writer, BAD_CAST ExcelXML::styleIdUsageTag, BAD_CAST "s3") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:AutoFitWidth", BAD_CAST "0") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Width", BAD_CAST "85") < 0) ||
            (xmlTextWriterEndElement(writer) < 0) || // </Column>

            // Formatting for numSites column
            (xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::columnTag) < 0) || // <Column>
            (xmlTextWriterWriteAttribute(writer, BAD_CAST ExcelXML::styleIdUsageTag, BAD_CAST "s4") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:AutoFitWidth", BAD_CAST "0") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Width", BAD_CAST "65") < 0) ||
            (xmlTextWriterEndElement(writer) < 0) || // </Column>

            // Formatting for override column
            (xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::columnTag) < 0) || // <Column>
            (xmlTextWriterWriteAttribute(writer, BAD_CAST ExcelXML::styleIdUsageTag, BAD_CAST "s3") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:AutoFitWidth", BAD_CAST "0") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "ss:Width", BAD_CAST "85") < 0) ||
            (xmlTextWriterEndElement(writer) < 0)) // </Column>
            throw runtime_error("Failed to write header");

        // Put in column headers
        if ((xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::rowTag) < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST ExcelXML::styleIdUsageTag, BAD_CAST "s1") < 0))
            throw runtime_error("Failed to write header");

        static const char *columnHeaders[] = {
            "", "Function Signature", "Context", "Instrument", "Time", "Multisite Time", "Num Sites", "Override" };
        static int headerCount = sizeof(columnHeaders)/sizeof(columnHeaders[0]);
        for (int columnIndex = 1; columnIndex < headerCount; columnIndex++)
        {
            const char *headerString = columnHeaders[columnIndex];
            if (columnIndex == OverrideColumn && fileType == ExcelXML::MeasurementsFile)
                headerString = "Stddev";
            if ((xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::cellTag) < 0) ||
                (xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::dataTag) < 0) ||
                (xmlTextWriterWriteAttribute(writer, BAD_CAST "IsHeader", BAD_CAST "true") < 0) ||
                (xmlTextWriterWriteAttribute(writer, BAD_CAST ExcelXML::typeTag, BAD_CAST "String") < 0) ||
                (xmlTextWriterWriteString(writer, BAD_CAST headerString) < 0) ||
                (xmlTextWriterEndElement(writer) < 0) || // End data element
                (xmlTextWriterEndElement(writer) < 0)) // End cell element
                throw runtime_error("Failed to write column");
        }
        xmlTextWriterEndElement(writer); // </Row>
        addSpecsToTree(writer);          // Insert the specs into the XML tree
        xmlTextWriterEndElement(writer); // </Table>
                                         //
                                         // Worksheet options to create non-scrolling top row
        if ((xmlTextWriterStartElement(writer, BAD_CAST "WorksheetOptions") < 0) ||
            (xmlTextWriterWriteAttribute(writer, BAD_CAST "xmlns", BAD_CAST "urn:schemas-microsoft-com:office:excel") < 0) ||
            (xmlTextWriterWriteElement(writer, BAD_CAST "Selected", BAD_CAST "") < 0) ||
            (xmlTextWriterWriteElement(writer, BAD_CAST "FreezePanes", BAD_CAST "") < 0) ||
            (xmlTextWriterWriteElement(writer, BAD_CAST "FrozenNoSplit", BAD_CAST "") < 0) ||
            (xmlTextWriterWriteElement(writer, BAD_CAST "SplitHorizontal", BAD_CAST "1") < 0) ||
            (xmlTextWriterWriteElement(writer, BAD_CAST "TopRowBottomPane", BAD_CAST "1") < 0) ||
            (xmlTextWriterEndElement(writer) < 0)) // End WorksheetOptions
            throw runtime_error("Failed to write column");

        xmlTextWriterEndElement(writer); // </Worksheet>
    }
    catch (runtime_error& e)
    {
        cerr << __PRETTY_FUNCTION__ << e.what() << endl;
        return (false);
    }
    return (true);
}

//
// Parse the contents of one specification row from the XML file.
// The signature and context may be carried over from the previous row
bool SpecificationSet::
processNode(xmlTextReaderPtr reader, const int pteSites)
{
    bool rval = true;
    // these are the fields of a specification. Since we are processing recursively,
    // they won't all be extracted in a single execution of this function.
    static string statementSignature, context, specificationIdentifier, time, multisiteTime, pte, override_, stddev;
    static int nsites = -1; // for individual spec rows, not specset
    static int cellIndex = 1; // tracks which column we are in:
    static int rowIndex = 0;

    int nodeType = xmlTextReaderNodeType(reader);
    const xmlChar *name = xmlTextReaderConstName(reader);

    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::worksheetTag) && nodeType == XML_READER_TYPE_ELEMENT)
    {
        rowIndex = 0;
        xmlChar *attribute = xmlTextReaderGetAttribute(reader, BAD_CAST ExcelXML::nameTag);
        int siteCount = -1;
        if (attribute)
        {
            int count = sscanf((char *)attribute, "%d site measurements", &siteCount);
            if (count == 1 && siteCount != -1)
                numSites = siteCount;
        }
        xmlFree(attribute);
    }
    // End of worksheet, return false to end parse
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::worksheetTag) && nodeType == XML_READER_TYPE_END_ELEMENT)
    {
        return (false);
    }

    //
    // Start of a row, initialize the spec parameters
    // Don't initialize the signature or the context because they
    // could be carried on from the previous row
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::rowTag) && nodeType == XML_READER_TYPE_ELEMENT)
    {
        cellIndex = 0;      // reset column number to 0
        specificationIdentifier.clear();
        time.clear();
        multisiteTime.clear();
        pte.clear();
        stddev.clear();
        nsites = -1;
    }
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::cellTag) && nodeType == XML_READER_TYPE_ELEMENT)
    {
        cellIndex++;
        // Multiple rows can carry the same statement signature and context. When this happens
        // the XML will have an attribute ss:Index telling us to jump ahead to the specified column
        // When we see this, advance cellIndes to the specified column.
        xmlChar *indexAttribute = xmlTextReaderGetAttribute(reader, BAD_CAST "ss:Index");
        if (indexAttribute)
            cellIndex = atoi((char *)indexAttribute);
        xmlFree(indexAttribute);
    }

    // #text nodes hold the actual data for the cell
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::dataTag) && nodeType == XML_READER_TYPE_ELEMENT)
    {
        // I put an attribute called IsHeader on the header row, so we don't try to process it.
        // Just in case the IsHeader attribute gets stripped out at some point,
        // also check to see if the value string matches the column header value
        xmlChar *headerAttribute = xmlTextReaderGetAttribute(reader, BAD_CAST "IsHeader");
        char *value = (char *)xmlTextReaderReadString(reader);
        if (headerAttribute == NULL && rowIndex > 0) // skip the header row
        {
            if (cellIndex == SignatureColumn && value) // Statement signature
            {
                statementSignature = value;
                context.clear();
            }
            else if (cellIndex == ContextColumn && value)
                context = value;
            else if (cellIndex == SpecificationIdentifierColumn && value)
                specificationIdentifier = value;
            else if (cellIndex == TimeSpecColumn && value)
                time = value;
            else if (cellIndex == MultisiteSpecColumn) // && value)
            {
                if (value)
                    if (fileType == ExcelXML::SpecFile)
                        pte = value;
                    else
                        multisiteTime = value; // Measurements & MultisiteSpec will have multisiteTime
                else
                    std::cout << "No multisite value" << std::endl;
            }
            else if (cellIndex == NumSitesColumn)
            {
                if (fileType == ExcelXML::SpecFile && value)
                    override_ = value; // spec file has no numsites column and is behind at override
                else if (fileType == ExcelXML::MeasurementsFile || fileType == ExcelXML::MultisiteSpecFile)
                {
                    // Measurements & MultisiteSpec will have nsites
                    nsites = value ? stoi(value) : 0; 
                }
            }
            else if (fileType == ExcelXML::MeasurementsFile && cellIndex == StddevColumn && value)
                stddev = value;
            else if (fileType == ExcelXML::MultisiteSpecFile && cellIndex == OverrideColumn && value)
                override_ = value;
        }
        xmlFree(headerAttribute);
        xmlFree(value);
    }

    // set spec row nsites if not set, but pteSites or specset numsites is
    if (nsites < 0 && ((!pte.empty() && pteSites > 0) || numSites > 0))
        nsites = (!pte.empty() && pteSites > 0) ? pteSites : numSites; // prefer conversion options

    // End of row
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::rowTag) && nodeType == XML_READER_TYPE_END_ELEMENT)
    {
        rowIndex++;

        // Since this is the close of the row we can add the specs to the map now.
        try
        { // Note: any error in the data will cause the Specification constructor to throw an
          // exception and the data will not be added to the table.
            if (!statementSignature.empty() && !specificationIdentifier.empty())
            {
                Specification newSpec(specificationIdentifier, time, pte, multisiteTime, nsites, override_);
                if (!stddev.empty())
                    newSpec.stdDev = Specification::timeValue(stddev);
                AddSpecification(statementSignature, context, newSpec);
            }
            time.clear();
            pte.clear();
            multisiteTime.clear();
            override_.clear();
            nsites = -1;
        }
        catch (std::runtime_error& e)
        {
            if (statementSignature != "Statement Signature") // header row
                cerr << "PUT error, Illegal entry in XML file: " << statementSignature << ", context=" << context
                   << ", specificationIdentifier=" << specificationIdentifier << ", time=" << time << ", pte=" << pte
                   << ", multisiteTime=" << multisiteTime << ", numSites=" << nsites << ", override=" << override_ << endl
                   << " Specification was not used because " << e.what() << endl;
            m_specErrors = true;
        }
    }
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::authorTag) && nodeType == XML_READER_TYPE_ELEMENT)
    {
        char *value = (char *)xmlTextReaderReadString(reader);
        if (value)
            SetFileType(value);
        xmlFree(value);
    }
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::lastAuthorTag) && nodeType == XML_READER_TYPE_ELEMENT)
    {
        char *value = (char *)xmlTextReaderReadString(reader);
        if (value)
            programName = value;
        xmlFree(value);
    }
    return (rval);
}
//
// This function searches a list of specifications and chooses one based on the parameters passed in
bool SpecificationSet::
GetSpecification(const std::string& specSignature, const std::string& specificationIdentifier, bool getMultisite, Specification& spec) const
{
    spec.init(); // initialize return value
    Specification overallSpec, instrumentSpec;

    // specificationIdentifier is in the format "Workstation:InstrumentList"
    pair<string, string> workstationInstrumentListPair = DeconstructSpecIdentifier(specificationIdentifier);
    string workstation = workstationInstrumentListPair.first;
    string instrumentList = workstationInstrumentListPair.second;

    bool rval = false;
    SpecToVectorMap::const_iterator specToVectorMapIter = specToVectorMap.find(specSignature);
    if (specToVectorMapIter != specToVectorMap.end())
    {
        const std::vector<Specification>& specList = specToVectorMapIter->second;
        //
        // Search for a matching overall spec (spec without an instrument specifier)
        for (std::vector<Specification>::const_iterator specListIter = specList.begin(); specListIter != specList.end(); specListIter++)
        {
            if (specListIter->specificationIdentifier.find(':') != string::npos) // overall specifications have no :
                continue;

            // use this one if it is an exact match
            if (specListIter->specificationIdentifier == workstation) // exact match
            {
                overallSpec = *specListIter;
                break;
            }
            // Wildcard match, save if this is the first, but keep looking in case we find an exact match
            if (WildcardMatch(workstation, specListIter->specificationIdentifier) && overallSpec.empty()) // wildcard match
            {
                overallSpec = *specListIter;
            }
        }

        //
        // Since the instrument for this measurement could include multiple types, we should iterate
        // over the list and choose the tightest spec
        do
        {   // instrument list is comma separated
            size_t commaPos = instrumentList.find_first_of(',');
            string instrument = instrumentList.substr(0, commaPos);
            if (commaPos != string::npos)
                instrumentList = instrumentList.substr(commaPos + 1);
            else
                instrumentList.clear();

            // Search for a matching instrument spec.
            bool overrideFlag = false;
            Specification specForThisInstrument;
            bool foundSpecForThisInstrument = false;
            for (std::vector<Specification>::const_iterator specListIter = specList.begin(); specListIter != specList.end(); specListIter++)
            {
                size_t findPos = specListIter->specificationIdentifier.find(':');
                if (findPos == string::npos) // instrument matches will have a :
                    continue;

                std::string workstationMatch = specListIter->specificationIdentifier.substr(0, findPos);
                std::string instrumentMatch = specListIter->specificationIdentifier.substr(findPos + 1);
                std::string overrideMatch = specListIter->overrideString;

                // use this one if it is an exact match
                if (workstationMatch == workstation && instrumentMatch == instrument)
                {
                    instrumentSpec = *specListIter;
                    // Override is true if the override match string matches our workstation
                    overrideFlag = WildcardMatch(workstation, overrideMatch);
                    break;
                }
                // Wildcard match, save if this is the first, but keep looking in case we find an exact match
                if (WildcardMatch(workstation, workstationMatch) && WildcardMatch(instrument, instrumentMatch) && instrumentSpec.empty())
                {
                    instrumentSpec = *specListIter;
                    // Override is true if the override match string matches our workstation
                    overrideFlag = WildcardMatch(workstation, overrideMatch);
                }
            }
            //
            // Determine whether to use the instrument spec or the overall spec for this instrument
            if (getMultisite) // We're looking for a Multisite spec, use the multisite to determine which entry to return
            {
                // if both overall and instrument specific entries were found and
                // there was no override flag, return the larger of the two.
                if (overallSpec.hasMultisiteTime() && instrumentSpec.hasMultisiteTime() && !overrideFlag)
                    specForThisInstrument = (overallSpec.multisiteTime < instrumentSpec.multisiteTime) ? overallSpec : instrumentSpec;

                else if (instrumentSpec.hasMultisiteTime()) // else use the instrumentSpec if it was found
                    specForThisInstrument = instrumentSpec;
                else if (overallSpec.hasMultisiteTime())    // else use the overallSpec if it was found
                    specForThisInstrument = overallSpec;
            }
            else // were looking for a time spec, use the time to determine which entry to return
            {
                // if both overall and instrument specific entries were found and
                // there was no override flag, return the smaller of the two.
                if (overallSpec.hasTime() && instrumentSpec.hasTime() && !overrideFlag)
                    specForThisInstrument = (overallSpec.time < instrumentSpec.time) ? overallSpec : instrumentSpec;
                else if (instrumentSpec.hasTime()) // use the instrumentSpec if it was found
                    specForThisInstrument = instrumentSpec;
                else if (overallSpec.hasTime())    // else use the overallSpec if it was found
                    specForThisInstrument = overallSpec;
            }
            //
            // Now that we have selected a spec for this instrument, see if it is tighter
            // than any spec we might have gotten for another instrument.
            if (getMultisite)
            {   // if spec is uninitialized or looser than this instrument's spec, replace
                // spec with this instrument's spec
                if (!spec.hasMultisiteTime() || specForThisInstrument.multisiteTime < spec.multisiteTime)
                    spec = specForThisInstrument;
            }
            else
            {
                // if spec is uninitialized or looser than this instrument's spec, replace
                // spec with this instrument's spec
                if (!spec.hasTime() || specForThisInstrument.time < spec.time)
                    spec = specForThisInstrument;
            }
        }
        while (!instrumentList.empty());
    }
    return (!spec.empty());
}

// Get a spec only if it is an exact string match with signature and identifier
bool SpecificationSet::
GetExactSpecification(const std::string& specSignature, const std::string& specificationIdentifier, Specification& spec) const
{
    SpecToVectorMap::const_iterator specToVectorMapIter = specToVectorMap.find(specSignature);
    if (specToVectorMapIter != specToVectorMap.end())
    {
        const std::vector<Specification>& specVec = specToVectorMapIter->second;
        for (auto specVecIter = specVec.begin(); specVecIter != specVec.end(); specVecIter++)
        {
            if (specVecIter->specificationIdentifier == specificationIdentifier)
            {
                spec = *specVecIter;
                return true;
            }
        }
    }
    return false;
}

//
// Read in an XML file
bool SpecificationSet::
readFromXML(xmlTextReaderPtr reader, bool allowRedundantSpecs, int pteSites)
{
    int ret;
    m_allowRedundantSpecs = allowRedundantSpecs;

    while ((ret = xmlTextReaderRead(reader)) == 1 && processNode(reader, pteSites));
    return (ret != -1);
}

//
// Concatenate two fields with a delimiter in between
static std::string
construct(const std::string& a, const std::string& b, const std::string& delimiter)
{
    string rval = a;
    if (!b.empty())
        rval += delimiter + b;
    return (rval);
}

//
// break apart two delimited fields from the input string
static std::pair<std::string, std::string>
deconstruct(const std::string& field, const std::string& delimiter)
{
    std::pair<std::string, std::string> rval;
    size_t delimiterPos = field.find(delimiter);
    if (delimiterPos != string::npos)
    {
        rval.first = field.substr(0, delimiterPos);
        if ((delimiterPos + delimiter.size()) < field.size())
            rval.second = field.substr(delimiterPos + delimiter.size());
    }
    else
        rval.first = field;
    return (rval);
}

std::pair<std::string, std::string> SpecificationSet::
DeconstructSpecSignature(const std::string& specSignature)
{
    return (deconstruct(specSignature, Delimiter));
}

std::string SpecificationSet::
MakeSpecIdentifier(const std::string& workstationId, const std::string& instrumentList)
{
    return (construct(workstationId, instrumentList, ":"));
}

std::pair<std::string, std::string> SpecificationSet::
DeconstructSpecIdentifier(const std::string& specIdentifier)
{
    return (deconstruct(specIdentifier, ":"));
}

std::string SpecificationSet::GetFileType() const
{
    return ExcelXML::GetStringForFileType(fileType);
}

void SpecificationSet::SetFileType(std::string fileTypeString)
{
    fileType = ExcelXML::GetFileTypeForString(fileTypeString);
}

namespace LTXC {
    ostream& operator<<(ostream& out, const WorkstationSpecifiers::WorkstationSpec& spec)
    {
        out << "CPU: " << spec.m_processor << " RAM:" << spec.m_ram << " SWAP: " << spec.m_swapSpace << " OS:" << spec.m_os;
        return (out);
    }
}

//
// WorkstationSpecifiers class implementation
WorkstationSpecifiers::WorkstationSpec::WorkstationSpec(const std::string& processor, uint64_t ram, uint64_t swapSpace, const std::string& os) :
   m_processor(processor), m_ram(ram), m_swapSpace(swapSpace), m_os(os)
{
}

bool WorkstationSpecifiers::WorkstationSpec::isMatch(const WorkstationSpec& other) const
{
    return (other.m_processor == m_processor && other.m_ram >= m_ram && m_os == other.m_os);
}

WorkstationSpecifiers& WorkstationSpecifiers::Instance()
{
    static WorkstationSpecifiers *m_instance = new WorkstationSpecifiers();
    return (*m_instance);
}

void WorkstationSpecifiers::Initialize(const std::string& processor, uint64_t ram, uint64_t swapSpace, const std::string& os)
{
    m_workstationSpec.m_processor = processor;
    m_workstationSpec.m_ram = ram;
    m_workstationSpec.m_swapSpace = swapSpace;
    m_workstationSpec.m_os = os;
}

bool WorkstationSpecifiers::knownWorkstation() const
{
    return m_knownWorkstation;
}

bool WorkstationSpecifiers::correctTunedAdm() const
{
    return m_correctTunedAdm;
}

const std::string& WorkstationSpecifiers::GetWorkstationSpecifier()
{
    if (m_workstationSpec.m_processor.empty())
        throw runtime_error("WorkstationSpecifiers has not been initialized.");

    if (!m_knownWorkstation && m_workstationSpecName.empty())
    {
        m_workstationSpecName = "Unknown";

        // This is for unit testing
        static const char *workstationCheckOverride = getenv ("PUT_WORKSTATION_CHECK_OVERRIDE");

        // search map for a match
        for (std::map<std::string, std::vector<WorkstationSpec> >::const_iterator workstationIDToSpecMapIter = workstationIDToSpecMap.begin(); workstationIDToSpecMapIter != workstationIDToSpecMap.end(); workstationIDToSpecMapIter++)
        {
            for (auto && ws : workstationIDToSpecMapIter->second)
            {
                if (ws.isMatch(m_workstationSpec))
                {
                    m_workstationSpecName = workstationIDToSpecMapIter->first;
                    m_knownWorkstation = true;
                    break;
                }
            }
        }
        if (workstationCheckOverride)
        {
            cout << "using workstation override for unit testing. Workstation set to:" << workstationCheckOverride << endl;
            m_knownWorkstation = true;
            m_workstationSpecName = workstationCheckOverride;
        }

        static bool printedError = false;
        if (!m_knownWorkstation && !printedError)
        {
            cerr << "PUT error: This workstation's specification..." << endl << m_workstationSpec << endl << " is not a supported configuration." << endl;
            cerr << "Supported workstation configurations are:" << endl;
            for (std::map<std::string, std::vector<WorkstationSpec> >::const_iterator workstationIDToSpecMapIter = workstationIDToSpecMap.begin(); workstationIDToSpecMapIter != workstationIDToSpecMap.end(); workstationIDToSpecMapIter++)
                for (auto && ws : workstationIDToSpecMapIter->second)
                    cerr << workstationIDToSpecMapIter->first << ": " << ws << endl;
            printedError = true;
        }

        //
        // This is used to easily generate xml syntax for new workstation types.
        if (getenv("PUT_WORKSTATION_WRITE") != NULL)
        {
            char buffer[80];
            gethostname(buffer, 80);
            AddSpecifier(buffer, m_workstationSpec.m_processor, m_workstationSpec.m_ram, m_workstationSpec.m_swapSpace, m_workstationSpec.m_os);
            writeToFile("workstation.xml");
        }

        if (m_workstationSpecName.empty())
            cerr << "Warning: Workstation spec not initialized." << endl;
    }
    return (m_workstationSpecName);
}

const std::string& WorkstationSpecifiers::GetWorkstationCentOSSpecifier()
{
    FILE *stream;
    char buf[128] = "";
    stream = popen("/usr/bin/lsb_release -rs","r");
    fgets(buf,sizeof(buf), stream);
    pclose(stream);
    std::string sStr = buf;
    sStr.erase(std::remove(sStr.begin(), sStr.end(),'\n'),sStr.end());
    m_workstationCentOSSpecName = sStr;

    return (m_workstationCentOSSpecName);
}

const std::string& WorkstationSpecifiers::GetWorkstationTunedAdmSpecifier()
{
    FILE *stream;
    char buf[128] = "";
    stream = popen("/sbin/tuned-adm active","r");  // Current active profile: latency-performance
    fgets(buf,sizeof(buf), stream);
    pclose(stream);
    std::string sStr = buf;
    std::string mStr("accelerator-performance");
    std::string pStr("Current active profile: ");
    sStr.erase(std::remove(sStr.begin(), sStr.end(),'\n'),sStr.end());
    sStr.erase(0,pStr.size());
    m_workstationTunedAdmProfileName = sStr;

    m_correctTunedAdm = true;
    if ( mStr.compare(m_workstationTunedAdmProfileName) != 0 ) {
        cerr << "PUT error: Tuned profile ..." << endl << "'" << m_workstationTunedAdmProfileName << "'" << endl << " is not correct." << endl;
        cerr << "Recommend tuned profile is '" << mStr << "'. Use 'tuned-adm profile' to change." << endl; 
        m_correctTunedAdm = false;
    }

    return (m_workstationTunedAdmProfileName);
}

WorkstationSpecifiers::WorkstationSpecifiers() :  // private constructor for singleton
m_workstationSpecName(""), m_knownWorkstation(false),  m_correctTunedAdm(true)
{
    const string workstationFilename = "/PUT_workstations.xml";
    string specFileDirectory = "/vobs/sys/unison_test/PUT/specifications";
    //
    // First look in the vobs for the PUT_workstations file
    if (readFromFile(specFileDirectory + workstationFilename) == false)
    {
        // We are not in a view, try reading specifications from the release
        specFileDirectory = LTXC::Cosmos::FileUtil::getUnitTestPath() + "/unit_test/PUT/specifications";

            if (readFromFile(specFileDirectory + workstationFilename) == false)
                cerr << "Unable to read workstation specification file: "
                     << (specFileDirectory + workstationFilename);
    }
}

bool WorkstationSpecifiers::processNode(xmlTextReaderPtr reader)
{
    // these are the fields of a specification. Since we are processing recursively,
    // they won't all be extracted in a single execution of this function.
    static std::string specifier;
    static std::string processor;
    static uint64_t ram = 0;
    static uint64_t swapSpace = 0;
    static std::string os;
    static int cellIndex = 1; // tracks which column we are in:

    int nodeType = xmlTextReaderNodeType(reader);
    const xmlChar *name = xmlTextReaderConstName(reader);
    //
    // Start of a row, initialize the spec parameters
    // Don't initialize the signature or the context because they
    // could be carried on from the previous row
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::rowTag) && nodeType == XML_READER_TYPE_ELEMENT)
    {
        cellIndex = 0;      // reset column number to 0
        processor.clear();
        os.clear();
        ram = 0;
        swapSpace = 0;
    }
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::cellTag) && nodeType == XML_READER_TYPE_ELEMENT)
    {
        cellIndex++;
    }
    // #text nodes hold the actual data for the cell
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::dataTag) && nodeType == XML_READER_TYPE_ELEMENT)
    {
        char *value = (char *)xmlTextReaderReadString(reader);
        if (cellIndex == 1 && value) // cpu identifier string
            specifier = value;
        else if (cellIndex == 2 && value)
            processor = value;
        else if (cellIndex == 3 && value)
            sscanf (value, "%lu", &ram);
        else if (cellIndex == 4 && value)
            sscanf (value, "%lu", &swapSpace);
        else if (cellIndex == 5 && value)
            os = value;
        xmlFree(value);
    }
    // End of row
    if (name && xmlStrEqual(name, BAD_CAST ExcelXML::rowTag) && nodeType == XML_READER_TYPE_END_ELEMENT)
        // Since this is the close of the row we can add the specs to the map now.
        AddSpecifier (specifier, processor, ram, swapSpace, os);

    return (true);
}

bool WorkstationSpecifiers::readFromFile(const string &filename)
{
    xmlTextReaderPtr reader;
    int ret;
    bool rval = true;

    reader = xmlReaderForFile(filename.c_str(), NULL, 0);
    if (reader != NULL)
    {
        while ((ret = xmlTextReaderRead(reader)) == 1)
            processNode(reader);
        xmlFreeTextReader(reader);
        if (ret == -1)
        {
            fprintf(stderr, "%s : failed to parse\n", filename.c_str());
            rval = false;
        }
    }
    else
        rval = false;
    return rval;
}

bool WorkstationSpecifiers::writeToFile(const string &filename) const
{
    xmlTextWriterPtr writer(NULL);
    try
    {
        int rc;
        xmlChar *tmp;

        // Create a new XmlWriter, with no compression.
        writer = xmlNewTextWriterFilename(filename.c_str(), 0);
        if (!writer) throw runtime_error("testXmlwriterFilename: Error creating the xml writer\n");

        ExcelXML::WriteHeader(writer, ExcelXML::WorkstationFile);
        if ((xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::worksheetTag) < 0) || // <Worksheet>
            (xmlTextWriterWriteAttribute(writer, BAD_CAST ExcelXML::nameTag, BAD_CAST "Workstation types") < 0) ||
            // Begin table element
            (xmlTextWriterStartElement(writer, BAD_CAST "Table") < 0)) // <Table>
            throw runtime_error("Failed to write data."); 

        for (std::map<std::string, std::vector<WorkstationSpec> >::const_iterator workstationIDToSpecMapIter = workstationIDToSpecMap.begin(); workstationIDToSpecMapIter != workstationIDToSpecMap.end(); workstationIDToSpecMapIter++)
        {
            for (auto && ws : workstationIDToSpecMapIter->second)
            {
                // Row tag
                if (xmlTextWriterStartElement(writer, BAD_CAST ExcelXML::rowTag) < 0)
                    throw runtime_error("Failed to add row start element.");
                //
                // 1. workstation specifier column
                if (!ExcelXML::WriteCell(writer, "String", workstationIDToSpecMapIter->first))
                    throw runtime_error("Failed to write data.");
                //
                // 2. processor id column
                if (!ExcelXML::WriteCell(writer, "String", ws.m_processor))
                    throw runtime_error("Failed to write data.");
                //
                // 3. ram column
                ostringstream ramStr;
                ramStr << ws.m_ram;
                if (!ExcelXML::WriteCell(writer, "Number", ramStr.str()))
                    throw runtime_error("Failed to write data.");
                //
                // 4. swap space column
                ostringstream swapStr;
                swapStr << ws.m_swapSpace;
                if (!ExcelXML::WriteCell(writer, "Number", swapStr.str()))
                    throw runtime_error("Failed to write data.");
                //
                // 5. os column
                if (!ExcelXML::WriteCell(writer, "String", ws.m_os))
                    throw runtime_error("Failed to write data.");
                xmlTextWriterEndElement(writer); // End Row element
            }
       }

        xmlTextWriterEndElement(writer); // </Table>
        xmlTextWriterEndElement(writer); // </Worksheet>

        ExcelXML::WriteFooter (writer);
        xmlFreeTextWriter(writer);
    }
    catch (runtime_error& e)
    {
        cerr << __PRETTY_FUNCTION__ << e.what() << endl;
        if(writer != NULL)
            xmlFreeTextWriter(writer);
        return (false);
    }
    return (true);

}

void WorkstationSpecifiers::AddSpecifier (const std::string &specifier, const std::string& processor, uint64_t ram, uint64_t swapSpace, const std::string& os)
{
    WorkstationSpec newSpec(processor, ram, swapSpace, os);
    auto it = workstationIDToSpecMap.find(specifier);
    if (it == workstationIDToSpecMap.end())
    {
        std::vector<WorkstationSpec> specVec(1, newSpec);
        workstationIDToSpecMap.insert (make_pair(specifier, specVec));
    }
    else
    {
        bool specExists = false;
        for (auto && ws : it->second)
        {
            if (ws.isMatch(newSpec))
            {
                specExists = true;
                break;
            }
        }
        if (!specExists)
            it->second.push_back(newSpec);
    }
}
