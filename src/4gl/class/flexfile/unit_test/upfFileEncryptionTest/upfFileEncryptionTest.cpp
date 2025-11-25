#include <unit_test/BoostTestSut.h>


#include "typeinfo"
#include <iostream>
#include <vector>
#include <string>

#include "UnitTestSupport.h"
#include <boost/algorithm/string/erase.hpp>
#include <boost/assign/list_of.hpp>
#include <boost/typeof/typeof.hpp>
#include "ltxzip_obj.hxx"
#include "PatternLV.hxx"

using namespace UTL;
using UTL_SV_Helpers::ClearScalarValue;
using namespace boost::assign;
using namespace LTXC::UnitTest;


bool Setup()
{
    extern bool LoadDrivers(const std::vector<std::string> & vec);
    if (!LoadDrivers(std::vector<std::string> ()))
        return false;
    SetLoadedSites(list_of(UTL::SITE_1)(UTL::SITE_2));
    SetActiveSites(list_of(UTL::SITE_1)(UTL::SITE_2));
    return true;
}
RUN_TESTS_WITH_SETUP(&Setup,NULL);


#include <iostream>
#include <fstream>
#include <array>

#include <openssl/evp.h>
#include "fileapi/Flags.h"
#include "fileapi/CopyFile.h"
#include "EV_FlexFile.h"

#include <boost/filesystem.hpp>


namespace bfs = boost::filesystem;

using namespace std;
using namespace stgcore;

namespace {

class DomainGroupDataTest : public EVf_Section {  private: int* cCksum; public:  DomainGroupDataTest(int* chksum);   int FlexRead(); };
    class DomainDataTest : public EVf_Section {  private: int* cCksum; int* numDomains; public:  DomainDataTest(int* numDomainsP, int* chksum);   int FlexRead(); };
class LVEntryFileDataTest : public EVf_Section {  private: int* cCksum; public:  LVEntryFileDataTest(int* chksum);   int FlexRead(); };
class StringDataTest : public EVf_Section {  private: int* cCksum; public:  StringDataTest(int* chksum);   int FlexRead(); };
class DefaultVectorDataTest : public EVf_Section {  private: int* cCksum; public:  DefaultVectorDataTest(int* chksum);   int FlexRead(); };
class PatPinSupportDataTest : public EVf_Section {  private: int* cCksum; public:  PatPinSupportDataTest(int* chksum);   int FlexRead(); };
class PinAliasMapSupportDataTest : public EVf_Section {  private: int* cCksum; public:  PinAliasMapSupportDataTest(int* chksum);   int FlexRead(); };
class PinReferenceDataTest : public EVf_Section {  private: int* cCksum; public:  PinReferenceDataTest(int* chksum);   int FlexRead(); };
class HeaderIdsUsedDataTest : public EVf_Section {  private: int* cCksum; public:  HeaderIdsUsedDataTest(int* chksum);   int FlexRead(); };
class ScanSubestDefDataTest : public EVf_Section {  private: int* cCksum; public:  ScanSubestDefDataTest(int* chksum);   int FlexRead(); };
class BackgroundDataTest : public EVf_Section {  private: int* cCksum; public:  BackgroundDataTest(int* chksum);   int FlexRead(); };
class FractionalBusLabelsDataTest : public EVf_Section {  private: int* cCksum; public:  FractionalBusLabelsDataTest(int* chksum);   int FlexRead(); };
class MicroInstrTableDataTest : public EVf_Section {  private: int* cCksum; public:  MicroInstrTableDataTest(int* chksum);   int FlexRead(); };
class PinListDataTest : public EVf_Section {  private: int* cCksum; public:  PinListDataTest(int* chksum);   int FlexRead(); };
class PatternLVPinTypeDataTest : public EVf_Section {  private: int* cCksum; public:  PatternLVPinTypeDataTest(int* chksum);   int FlexRead(); };
class MicroInstRefTableDataTest : public EVf_Section {  private: int* cCksum; public:  MicroInstRefTableDataTest(int* chksum);   int FlexRead(); };
class DNT_CellTransitionFileDataTest : public EVf_Section {  private: int* cCksum; public:  DNT_CellTransitionFileDataTest(int* chksum);   int FlexRead(); };
class PatternAddrXrefDataTest : public EVf_Section {  private: int* cCksum; public:  PatternAddrXrefDataTest(int* chksum);   int FlexRead(); };
class PatternEvoXrefDataTest : public EVf_Section {  private: int* cCksum; public:  PatternEvoXrefDataTest(int* chksum);   int FlexRead(); };
class DefaultBackgroundDataTest : public EVf_Section {  private: int* cCksum; public:  DefaultBackgroundDataTest(int* chksum);   int FlexRead(); };
class IdGWIDDataTest : public EVf_Section {  private: int* cCksum; public:  IdGWIDDataTest(int* chksum);   int FlexRead(); };
class DirIdDataTest : public EVf_Section {  private: int* cCksum; public:  DirIdDataTest(int* chksum);   int FlexRead(); };
class VectorIDDataTest : public EVf_Section {  private: int* cCksum; public:  VectorIDDataTest(int* chksum);   int FlexRead(); };
class PatRefReqListDataTest : public EVf_Section {  private: int* cCksum; public:  PatRefReqListDataTest(int* chksum);   int FlexRead(); };
class PSelIdDataTest : public EVf_Section {  private: int* cCksum; public:  PSelIdDataTest(int* chksum);   int FlexRead(); };
class DomainPSelIdDataTest : public EVf_Section {  private: int* cCksum; public:  DomainPSelIdDataTest(int* chksum);   int FlexRead(); };
class DomainDirIdDataTest : public EVf_Section {  private: int* cCksum; public:  DomainDirIdDataTest(int* chksum);   int FlexRead(); };
class DomainGWIdDataTest : public EVf_Section {  private: int* cCksum; public:  DomainGWIdDataTest(int* chksum);   int FlexRead(); };
class SyncRefUsagesDataTest : public EVf_Section {  private: int* cCksum; public:  SyncRefUsagesDataTest(int* chksum);   int FlexRead(); };
class WFTRefTableDataTest : public EVf_Section {  private: int* cCksum; public:  WFTRefTableDataTest(int* chksum);   int FlexRead(); };
class CellTableDataTest : public EVf_Section {  private: int* cCksum; public:  CellTableDataTest(int* chksum);   int FlexRead(); };
class EV_SegmentLookupDataTest : public EVf_Section {  private: int* cCksum; public:  EV_SegmentLookupDataTest(int* chksum);   int FlexRead(); };

    class WSFileVdsSetupDataTest : public EVf_Section {  private: int* cCksum; std::vector<int> blockSizes;  public:  WSFileVdsSetupDataTest(int* chksum);   int FlexRead(); std::vector<int>& getBlockSizes() { return blockSizes; } };
    class WSFileScanBlockDataTest : public EVf_Section {  private: int* cCksum; std::vector<int> blockSizes; ; bool readScanOffsetData;  public:  WSFileScanBlockDataTest(int* chksum, std::vector<int> block_sizes, bool readScanOffsets);   int FlexRead(); };
class WSFileLabelsBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFileLabelsBlockTest(int* chksum);   int FlexRead(); };
class WSFileNTLevelsPinBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFileNTLevelsPinBlockTest(int* chksum);   int FlexRead(); };
class WSFileCommentBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFileCommentBlockTest(int* chksum);   int FlexRead(); };
class WSFileMicroInstBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFileMicroInstBlockTest(int* chksum);   int FlexRead(); };
class WSFileWidNumBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFileWidNumBlockTest(int* chksum);   int FlexRead(); };
class WSFileDirBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFileDirBlockTest(int* chksum);   int FlexRead(); };
class WSFileScanLookupDataTest : public EVf_Section {  private: int* cCksum; public:  WSFileScanLookupDataTest(int* chksum);   int FlexRead(); };
class WSFileGlobalInstumentDataTest : public EVf_Section {  private: int* cCksum; std::vector<int>* CompModes; std::vector<int>* DataSizes; public:  WSFileGlobalInstumentDataTest(int* chksum, std::vector<int>* compressionMoodes, std::vector<int>* dataSizes);   int FlexRead(); };
class WSFileGlobalInstumentDataBlobTest : public EVf_Section {  private: int* cCksum; int dataSize;  public:  WSFileGlobalInstumentDataBlobTest(EVf_WriteMode wrmode, int* chksum, int data_size);   int FlexRead(); };
class WSFileBlockInstrumentDataTest : public EVf_Section {  private: int* cCksum; std::vector<int>* compModes; std::vector<int>* dataSizes; public:  WSFileBlockInstrumentDataTest(int* chksum, std::vector<int>* compressionMoodes, std::vector<int>* datasizes);   int FlexRead(); };
class WSFileBlockInstrumentDataBlobTest : public EVf_Section {  private: int* cCksum; int dataSize; public:  WSFileBlockInstrumentDataBlobTest(EVf_WriteMode wrmode, int* chksum, int datasize);   int FlexRead(); };
class WSFileGwidBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFileGwidBlockTest(int* chksum);   int FlexRead(); };
class WSFilePSelBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFilePSelBlockTest(int* chksum);   int FlexRead(); };
class WSFileDomainGwidBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFileDomainGwidBlockTest(int* chksum);   int FlexRead(); };
class WSFileDomainPSelIdBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFileDomainPSelIdBlockTest(int* chksum);   int FlexRead(); };
class WSFileDomainDirIdBlockTest : public EVf_Section {  private: int* cCksum; public:  WSFileDomainDirIdBlockTest(int* chksum);   int FlexRead(); };


    void serializeStr(std::vector<ltx_byte>& objData, const char* str, int str_len)
    {
        if (str == NULL) return;
        for (int index = 0; index < str_len; index++) {
            objData.push_back(str[index]);
        }
    }
    
    void serializeInt(std::vector<ltx_byte>& objData, int intData)
    {
        objData.push_back((intData >> 24) & 0xFF);
        objData.push_back((intData >> 16) & 0xFF);
        objData.push_back((intData >> 8) & 0xFF);
        objData.push_back((intData) & 0xFF);
    }
    

 
    DomainGroupDataTest:: DomainGroupDataTest(int* chksum): EVf_Section(EVf_DomainGroupData_ID), cCksum(chksum)  {}
    int DomainGroupDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();		  // read flex file section header
        std::vector<ltx_byte> objData;
        
        int num_domain_groups = 0;
        bytes_read += FLReadInt32(num_domain_groups); // read direction id
        
        char temp_string[16384] = "";
        char* str_ptr = temp_string;
        
        // write the number of domain groups
        if (num_domain_groups > 0) {
            for (int index = 0; index < num_domain_groups; index++) {
                int strlen =  FLReadString (str_ptr, 16384);
                serializeStr(objData, str_ptr, strlen);
                bytes_read += strlen;
                
                int num_domain_indexes = 0;
                bytes_read += FLReadInt32(num_domain_indexes);
                serializeInt(objData, num_domain_indexes);
                std::vector<int> domainIndexes(num_domain_indexes);
                if (num_domain_indexes > 0) {
                    bytes_read += FLReadInt32Array(domainIndexes.data(), num_domain_indexes);
                    for(auto&& dr : domainIndexes) serializeInt(objData, dr);
                }
            }
        }
        
        std::vector<int> periodRatios(num_domain_groups);
        bytes_read += FLReadInt32Array(periodRatios.data(), num_domain_groups);
        for(auto&& dr : periodRatios) serializeInt(objData, dr);
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }
        

    DomainDataTest:: DomainDataTest(int* numDomainsP, int* chksum):    EVf_Section(EVf_DomainData_ID), cCksum(chksum), numDomains(numDomainsP) {}
    int DomainDataTest::FlexRead() 
    {

        int bytes_read = 0;
        EVf_Section::FlexRead();		  // read flex file section header
        std::vector<ltx_byte> objData;
   
        int num_domains = 0;
        bytes_read += FLReadInt32(num_domains);
        serializeInt(objData, num_domains);

        
        char temp_string[16384] = "";
        char* str_ptr = temp_string;
        
        if (num_domains > 0) {
            for (int index = 0; index < num_domains; index++) {
                int strlen = FLReadString (str_ptr, 16384);
                serializeStr(objData, str_ptr, strlen);
                bytes_read += strlen;
            }
            
            std::vector<int> domainRatios(num_domains);
            bytes_read += FLReadInt32Array(domainRatios.data(), num_domains);
            for(auto&& dr : domainRatios) serializeInt(objData, dr);
        }
        *numDomains = num_domains;
        *cCksum = crc32_calc(objData.data(), 0, objData.size());

        return bytes_read;
    }
        

    LVEntryFileDataTest:: LVEntryFileDataTest(int* chksum):   EVf_Section(EVf_LVEntryData_ID), cCksum(chksum)  {}
    int LVEntryFileDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
        
        int pattype = 0;
        
        
        bytes_read += FLReadInt32(pattype);	// read the pattern type from the file
        serializeInt(objData, pattype);
        
        char* digital_type_name = NULL;
        int strlen =  FLReadStringCB(digital_type_name, 0);
        bytes_read += strlen;
        serializeStr(objData, digital_type_name, strlen);
        delete[] digital_type_name;

        int data;
        bytes_read += FLReadInt32(data);		// read the load variation size
        serializeInt(objData, data);
        bytes_read += FLReadInt32(data);		// read the load variation count
        serializeInt(objData, data);
        bytes_read += FLReadInt32(data);  // read the load variation translation_count
        serializeInt(objData, data);
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }
        


    StringDataTest:: StringDataTest(int* chksum):  EVf_Section(EVf_String_ID), cCksum(chksum)  {}
    int StringDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
        char* text_str = NULL;
        bytes_read += FLReadStringCB(text_str, 0);		// read length of the string
        serializeStr(objData, text_str, bytes_read);
        delete[] text_str;
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    DefaultVectorDataTest:: DefaultVectorDataTest(int* chksum): EVf_Section(EVf_LVDefaultVector_ID), cCksum(chksum)  {}
    int DefaultVectorDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
        int use_default = EVf_Section::GetValue1();
        if (!use_default) return TRUE;
        
        char* vector_string = NULL;
        int strlen = FLReadStringCB (vector_string, 0);	        // read the name of load variation
        bytes_read += strlen;
        serializeStr(objData, vector_string, strlen);
        char* header_name   = NULL;
        strlen = FLReadStringCB (header_name, 0);		// read the name of header_name
        serializeStr(objData, header_name, strlen);
        bytes_read += strlen;
        char* wftref_name = NULL;
        strlen = FLReadStringCB (wftref_name, 0);		// read the name of wftref
        serializeStr(objData, wftref_name, strlen);
        bytes_read += strlen;
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    PatPinSupportDataTest:: PatPinSupportDataTest(int* chksum): EVf_Section(EVf_PinSupportData_ID), cCksum(chksum)  {}
    int PatPinSupportDataTest::FlexRead() 
    {
        int bytes_read = 0;
        char temp_string[16384] = "";
        char* str_ptr = temp_string;
        EVf_Section::FlexRead();  // read the section header
        std::vector<ltx_byte> objData;


        // Step 1: Read the PinList information
        int strlen = FLReadString (str_ptr, 16384);
        bytes_read += strlen;
        serializeStr(objData, str_ptr, strlen);


        // Step 2: Read the SubsetPins information
        int num_subset_pins = 0;
        bytes_read += FLReadInt32(num_subset_pins);  // read number of SubsetPins
        serializeInt(objData, num_subset_pins);

        for (int index = 0; index < num_subset_pins; index++) {
            // Step 2.1: Read the SubsetPins.Name
            int strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);

            // Step 2.2: Read the SubsetPins.Pins
            strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);
        }

        // Step 3: Read the PinUsage information
        int num_pin_usages = 0;
        bytes_read += FLReadInt32(num_pin_usages);  // read number of PinUsage
        serializeInt(objData, num_pin_usages);

        for (int index = 0; index < num_pin_usages; index++) {
            // Step 3.1: Read PinUsage.DigitalType
            int strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);

            // Step 3.2: Read PinUsage.Pins
            strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);

            // Step 3.3: Read PinUsage.Attribute for compatibilty with U5.1.X, ignore the value read.
            strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);

        }

        // Step 4: Read the Bus information
        int num_bus_usages = 0;
        bytes_read += FLReadInt32(num_bus_usages);  // read number of Bus
        serializeInt(objData, num_bus_usages);

        for (int index = 0; index < num_bus_usages; index++) {
            // Step 4.1: Read Bus.Name
            int strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);

            // Step 4.2: Read Bus.Pins
            strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);

            // Step 4.2: Read Bus.Radix
            int bus_radix = 0;
            bytes_read += FLReadInt32(bus_radix);
            serializeInt(objData, bus_radix);
        }

        // Step 5: Read the DataRatio information
        int num_ratio_usages = 0;
        bytes_read += FLReadInt32(num_ratio_usages);  // read number of DataRatio
        serializeInt(objData, num_ratio_usages);
        for (int index = 0; index < num_ratio_usages; index++) {
            // Step 5.1: Read DataRatio.Value
            int ratio_value = 0;
            bytes_read += FLReadInt32(ratio_value);
            serializeInt(objData, ratio_value);
            // Step 5.2: Read DataRatio.Pins
            int strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);
        }

    *cCksum = crc32_calc(objData.data(), 0, objData.size());
    return (bytes_read);
    }

    PinAliasMapSupportDataTest:: PinAliasMapSupportDataTest(int* chksum): EVf_Section(EVf_PinAliasMapSupportData_ID), cCksum(chksum)  {}
    int PinAliasMapSupportDataTest::FlexRead() 
    {
        int bytes_read = 0;
        char temp_string[16384] = "";
        char* str_ptr = temp_string;
        EVf_Section::FlexRead();  // read the section header
        std::vector<ltx_byte> objData;
        
	// Step 1: Read the Default Alias Map name
        int strlen = FLReadString (str_ptr, 16384);
        bytes_read += strlen;
        serializeStr(objData, str_ptr, strlen);
        
        // Step 2: Read the PinAliasMap information
        int num_pin_aliasmaps = 0;
        bytes_read += FLReadInt32(num_pin_aliasmaps);  // read number of PinAliasMap
        serializeInt(objData, num_pin_aliasmaps);
        for (int index = 0; index < num_pin_aliasmaps; index++) {
            // Step 2.1: Read the PinAliasMap.Name
            int strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);
            // Step 2.2: Read the PinAliasMap.Pins
            strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);
        }
        
	// Step 3: Read the AliasMap contents and verify they are the same as when the pattern
	//         was compiled. If they are not give the user an error for each AliasMap that
	//         is mismatched.
	int num_alias_maps = 0;
        bytes_read += FLReadInt32(num_alias_maps);  // read number of PinAliasMap
        serializeInt(objData, num_alias_maps);
	for (int alias_map_index = 0; alias_map_index < num_alias_maps; alias_map_index++) {
            int strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);
            
	    int file_data_size = 0;
	    bytes_read += FLReadInt32(file_data_size);  // read number of PinAliasMap
            serializeInt(objData, file_data_size);
            std::vector<int8> file_data(file_data_size);
	    bytes_read += FLReadInt8Array(file_data.data(), file_data_size);
            for(auto&& dr : file_data) serializeInt(objData, dr);
	}

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return (bytes_read);

    }

    PinReferenceDataTest:: PinReferenceDataTest(int* chksum): EVf_Section(EVf_PinReferenceData_ID), cCksum(chksum)  {}
    int PinReferenceDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();                                    // write the section header
        std::vector<ltx_byte> objData;
        
        int num_refids = 0;
        bytes_read += FLReadInt32(num_refids);
        serializeInt(objData, num_refids);
        if (num_refids > 0) {
            char temp_string[16384] = "";
            char* str_ptr = temp_string;
            
            for (int index = 0; index < num_refids; index++) {
                int strlen = FLReadString (str_ptr, 16384);
                serializeStr(objData, str_ptr, strlen);
                bytes_read += strlen;
                PinReferenceId pinrefid(temp_string);
                
                int is_pgid = FALSE;
                bytes_read += FLReadInt32(is_pgid);      // read is pgid flag
                serializeInt(objData, num_refids);
                
                if (is_pgid) {
                    int strlen = FLReadString (str_ptr, 16384);
                    serializeStr(objData, str_ptr, strlen);
                    bytes_read += strlen;
                }
                else {
                    int strlen = FLReadString (str_ptr, 16384);
                    serializeStr(objData, str_ptr, strlen);
                    bytes_read += strlen;
                }
            }
            
            std::vector<int> reftypes(num_refids);
            bytes_read += FLReadInt32Array(reftypes.data(), num_refids);
            for(auto&& dr : reftypes) serializeInt(objData, dr);
            
        }
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    HeaderIdsUsedDataTest:: HeaderIdsUsedDataTest(int* chksum): EVf_Section(EVf_SegSigHeadersUseds_ID), cCksum(chksum)  {}
    int HeaderIdsUsedDataTest::FlexRead() 
    { 
        int bytes_read = 0;

        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;

        int num_signal_headers = 0;
        int DoNotSaveToEva = GetValue1();
        bytes_read += FLReadInt32(num_signal_headers);	// read the size of name array
        serializeInt(objData, num_signal_headers);
  
        char syncref_name[256] = "";
        for (int index = 0; index < num_signal_headers; index++)  {
            
            int local_id = -1;
            bytes_read += FLReadInt32(local_id);	// read the size of name array
            serializeInt(objData, local_id);

            int num_recs = 0;
            bytes_read += FLReadInt32(num_recs);
            serializeInt(objData, num_recs);

            std::vector<int8>  seperators(num_recs);
            bytes_read += FLReadInt8Array(seperators.data(), num_recs);
            for(auto&& dr : seperators) serializeInt(objData, dr);

            // local_id == 0 is the DefaultSignalHeader which is where the syncref names are stored.
            if (local_id == 0) {
                // read the syncref names
                int num_syncrefs = 0;
                bytes_read += FLReadInt32(num_syncrefs);
                serializeInt(objData, num_syncrefs);

                for (int srec_index = 0; srec_index < num_syncrefs; srec_index++) {
                    char* syncref_name_ptr;
                    int strlen = FLReadStringCB (syncref_name_ptr, 0);
                    bytes_read += strlen;
                    serializeStr(objData, syncref_name_ptr, strlen);
                    delete[] syncref_name_ptr;
                }
            }
        }

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
        
    }

    ScanSubestDefDataTest:: ScanSubestDefDataTest(int* chksum): EVf_Section(EVf_ScanSubsetDef_ID), cCksum(chksum)  {}
    int ScanSubestDefDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();                            // read flex file section header
        std::vector<ltx_byte> objData;
        
        char temp_string[16384] = "";
        char* str_ptr = temp_string;
        
        int num_scan_subset_recs = 0;
        bytes_read += FLReadInt32(num_scan_subset_recs);      // read number of ScanSubsetPins records
        serializeInt(objData, num_scan_subset_recs);
        for (int rec_index = 0; rec_index < num_scan_subset_recs; ++rec_index) {
            // Read the ScanSubsetPins name
            int strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);
            
            // Read the number of ScanSubsetPinsSubRecords
            int num_scan_subset_pin_records = 0;
            bytes_read += FLReadInt32(num_scan_subset_pin_records);      // read number of ScanSubsetPinsSubRecords
            serializeInt(objData, num_scan_subset_pin_records);
            for (int sub_rec_index = 0; sub_rec_index < num_scan_subset_pin_records; ++sub_rec_index) {
                // Read ScanSubsetPinsSubRecords[n].Pins
                int strlen = FLReadString (str_ptr, 16384);
                bytes_read += strlen;
                serializeStr(objData, str_ptr, strlen);
                
                // Read ScanSubsetPinsSubRecords[n].Length
                int scan_subset_pin_chain_length = -1;
                bytes_read += FLReadInt32(scan_subset_pin_chain_length);
                serializeInt(objData, scan_subset_pin_chain_length);
                
                // Read ScanSubsetPinsSubRecords[n].FillMode
                int scan_subset_pin_fill_mode = -1;
                bytes_read += FLReadInt32(scan_subset_pin_fill_mode);
                serializeInt(objData, scan_subset_pin_fill_mode);
                
                // Read ScanSubsetPinsSubRecords[n].FillAlias
                strlen = FLReadString (str_ptr, 16384);
                bytes_read += strlen;
                serializeStr(objData, str_ptr, strlen);
            }
        }
        
        
        int num_scan_pins = 0;
        str_ptr = temp_string;
        bytes_read += FLReadInt32(num_scan_pins);
        serializeInt(objData, num_scan_pins);

        for (int it = 0; it < num_scan_pins; it++) {

            int strlen = FLReadString (str_ptr, 16384);
            bytes_read += strlen;
            serializeStr(objData, str_ptr, strlen);
            
            int num_scan_ids = 0;
            bytes_read += FLReadInt32(num_scan_ids);
            serializeInt(objData, num_scan_ids);

            std::vector<int16> scanCellids(num_scan_ids);
            bytes_read += FLReadInt16Array(scanCellids.data(), num_scan_ids);
            for(auto&& dr :scanCellids) serializeInt(objData, dr);
        }
    
    *cCksum = crc32_calc(objData.data(), 0, objData.size());
    return bytes_read;
    }

    BackgroundDataTest:: BackgroundDataTest(int* chksum): EVf_Section(EVf_BackgroundVector_ID), cCksum(chksum)  {}
    int BackgroundDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();                            // read flex file section header
        std::vector<ltx_byte> objData;
        int num_vectors = EVf_Section::GetValue1();
        if (num_vectors == 0) return (bytes_read);
        
        int num_pins = 0;
        bytes_read += FLReadInt32(num_pins);         // read number of pins
        serializeInt(objData, num_pins);
        int num_strings = 0;
        bytes_read += FLReadInt32(num_strings);       // read number of background vector strings
        serializeInt(objData, num_strings);
        int num_load = 0;
        bytes_read += FLReadInt32(num_load);      // read number of background transitions
        serializeInt(objData, num_load);
        
        int index;
        for (index = 1; index < num_vectors; index++) {
            for (int pin = 0; pin < num_pins; pin++) {
                int16 lcellid = 0;
                bytes_read += FLReadInt16(lcellid);
                serializeInt(objData, lcellid);
            }
        }
        
        for (index = 1; index < num_vectors; index++) {
            int lvecid = 0;
            bytes_read += FLReadInt32(lvecid);
            serializeInt(objData, lvecid);
        }
        
        // read the background string indecies for the background vectors
        std::vector<int16> str_index(num_vectors);
        bytes_read += FLReadInt16Array(str_index.data(), num_vectors);
        for(auto&& dr : str_index) serializeInt(objData, dr);
        
        // read the background ids and vector strings for all strings (including default)
        char* background_str;
        char* background_id;
        for (index = 0; index < num_strings; index++) {
            int strlen = FLReadStringCB(background_id, 0);
            serializeStr(objData, background_id, strlen);
            bytes_read += strlen;
            strlen = FLReadStringCB(background_str, 0);
            serializeStr(objData, background_str, strlen);
            bytes_read += strlen;
            delete[] background_str;
            delete[] background_id;
        }
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    FractionalBusLabelsDataTest:: FractionalBusLabelsDataTest(int* chksum): EVf_Section(EVf_FBLabelsData_ID), cCksum(chksum)  {}
    int FractionalBusLabelsDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();					// read flex file section header
        std::vector<ltx_byte> objData;
        int num_labels = EVf_Section::GetValue1();
        
        for (int label_index = 0; label_index < num_labels; label_index++)  {
            char* label_name = NULL;
            int llabelid = 0;
            int strlen = FLReadStringCB(label_name, 0);
            serializeStr(objData, label_name, strlen);
            bytes_read += strlen;
            
            int start_addr, start_count, end_addr, end_count, lstats =0;
            bytes_read += FLReadInt32(start_addr);
            serializeInt(objData, start_addr);
            bytes_read += FLReadInt32(start_count);
            serializeInt(objData, start_count);
            bytes_read += FLReadInt32(end_addr);
            serializeInt(objData, end_addr);
            bytes_read += FLReadInt32(end_count);
            serializeInt(objData, end_count);
            bytes_read += FLReadInt32(lstats);
            serializeInt(objData, lstats);
            bytes_read += FLReadInt32(llabelid);
            serializeInt(objData, llabelid);
            
            delete[] label_name;
        }
  
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    MicroInstrTableDataTest:: MicroInstrTableDataTest(int* chksum): EVf_Section(EVf_VecMicroData_ID), cCksum(chksum)  {}
    int MicroInstrTableDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
        int num_microinsts = EVf_Section::GetValue1();
        int micro_code_first = EVf_Section::GetValue2();
        if (num_microinsts == 0) return TRUE;			// no micro instructions in this pattern
        
        char* name_pool = NULL;
        bytes_read += FLReadStringCB(name_pool, 0);                // read the name pool
        serializeStr(objData, name_pool, bytes_read);
        std::vector<int> index_array(num_microinsts);
        bytes_read += FLReadInt32Array(index_array.data(), num_microinsts);	// read the index array
        for(auto&& dr :index_array) serializeInt(objData, dr);

        std::vector<int> usage_counts(num_microinsts);
        bytes_read += FLReadInt32Array(usage_counts.data(), num_microinsts);// read the usage counts array
        for(auto&& dr :usage_counts) serializeInt(objData, dr);
        
        delete[] name_pool;
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    PinListDataTest:: PinListDataTest(int* chksum): EVf_Section(EVf_PinList_ID),  cCksum(chksum)  {}
    int PinListDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
        char pin_name[256] = "";

        int num_pins = 0;
        int ok = TRUE;
        bytes_read += FLReadInt32(num_pins);		// read number of pins
        serializeInt(objData, num_pins);

        for (int pin_num = 0; pin_num < num_pins; pin_num++)  {
            char* pin_name_ptr = pin_name;
            int strlen =  FLReadString(pin_name_ptr,256);
            bytes_read += strlen;
            serializeStr(objData, pin_name_ptr, strlen);
        }
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }



    PatternLVPinTypeDataTest:: PatternLVPinTypeDataTest(int* chksum): EVf_Section(EVf_LVPinRateData_ID), cCksum(chksum)  {}
    int PatternLVPinTypeDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
        int num_signal_pins = EVf_Section::GetValue1();
        int ContainsScan = EVf_Section::GetValue2();

        for (int count = 0; count< num_signal_pins; count++)  {
            int16 pin_type;
            bytes_read += FLReadInt16(pin_type); // read header indexes
            serializeInt(objData, pin_type);
        }

        if (ContainsScan)   {
            int mode = 0;
            bytes_read += FLReadInt32(mode);  
            serializeInt(objData, mode);

            // read the number of scan header ids that are used by this pattern.
            int num_scan_headers = 0;
            bytes_read += FLReadInt32(num_scan_headers);  
            serializeInt(objData, num_scan_headers);
      
            char header_name[256] = "";
            for (int header_index = 0; header_index < num_scan_headers; header_index++)  {
                // read the name of the signal header used for scan vectors.
                char* header_name_ptr = header_name;
                int strlen = FLReadString (header_name_ptr, 256);				// read the header_name
                bytes_read += strlen;
                serializeStr(objData, header_name_ptr, strlen);
                
                int num_scan_vectors_inner = 0;
                // read the number of scan vectors that are in this pattern.
                bytes_read += FLReadInt32(num_scan_vectors_inner);  
                serializeInt(objData, num_scan_vectors_inner);
            }
        }
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    MicroInstRefTableDataTest:: MicroInstRefTableDataTest(int* chksum):  EVf_Section(EVf_LabelRef_ID),  cCksum(chksum)  {}
    int MicroInstRefTableDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();					// read flex file section header
        std::vector<ltx_byte> objData;
        int num_refs = EVf_Section::GetValue1();
        if (num_refs == 0) return TRUE;				// no references in this pattern

        char* name_pool = NULL;
        bytes_read += FLReadStringCB(name_pool, 0);		        // read the name pool
        serializeStr(objData, name_pool, bytes_read);

        std::vector<int> index_array(num_refs);
        bytes_read += FLReadInt32Array(index_array.data(), num_refs);		// read the index array
        for(auto&& dr :index_array) serializeInt(objData, dr);
        delete[] name_pool;
  
        std::vector<int> offsets(num_refs);
        bytes_read += FLReadInt32Array(offsets.data(), num_refs);	// read the index array
        for(auto&& dr :offsets) serializeInt(objData, dr);
	
        std::vector<int> addrs(num_refs);
        bytes_read += FLReadInt32Array(addrs.data(), num_refs);	// read the index array
        for(auto&& dr :addrs) serializeInt(objData, dr);

        std::vector<int> ref_types(num_refs);
        bytes_read += FLReadInt32Array(ref_types.data(), num_refs);	// read the index array
        for(auto&& dr :ref_types) serializeInt(objData, dr);

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    DNT_CellTransitionFileDataTest:: DNT_CellTransitionFileDataTest(int* chksum): EVf_Section(EVf_DNT_CellTrans_ID), cCksum(chksum)  {}
    int DNT_CellTransitionFileDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();					// read flex file section header
        std::vector<ltx_byte> objData;

        int num_pins = 0;
        bytes_read += FLReadInt32(num_pins);                 
        serializeInt(objData, num_pins);
        for (int pin_index = 0; pin_index < num_pins; pin_index++)  {
            int tbl_size = 0;
            bytes_read += FLReadInt32(tbl_size);			// read transition table size
            serializeInt(objData, tbl_size);
            if (tbl_size > 0)  {
                int compressed_tbl_size = 0;
                bytes_read += FLReadInt32(compressed_tbl_size);	// read compressed transition table size
                serializeInt(objData, compressed_tbl_size);
                for (int ii = 0; ii < compressed_tbl_size; ii++) {
                    int from_cell_index = 0;
                    bytes_read += FLReadInt32(from_cell_index);	// Read the From Cell index
                    serializeInt(objData, from_cell_index);

                    int num_to_cells = 0;
                    bytes_read += FLReadInt32(num_to_cells);	        // Read the number of To_Cells
                    if (num_to_cells > 0)  {
                        
                        // read the array of cell transtions
                        std::vector<int> single_cell_trans(num_to_cells*2);
                        bytes_read += FLReadInt32Array(single_cell_trans.data(), 2*num_to_cells);
                        for(auto&& dr :single_cell_trans) serializeInt(objData, dr);
                    }
                }
            }
        }
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    PatternAddrXrefDataTest:: PatternAddrXrefDataTest(int* chksum):  EVf_Section(EVf_PatternAddrXref_ID),  cCksum(chksum) {}
    int PatternAddrXrefDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();		  	           // read flex file section header
        std::vector<ltx_byte> objData;
        int num_xref_entries = EVf_Section::GetValue1();
        int use_compression = EVf_Section::GetValue2();
        if (num_xref_entries == 0) return TRUE;

        // check if number of entries exceeds shared memory allocation limit
        if (num_xref_entries >= MAX_XREF_ENTRIES) {
            return TRUE;
        }
  
        std::vector<int> addrs(num_xref_entries);
        bytes_read += FLReadInt32Array(addrs.data(), num_xref_entries);	// read the sort array
        for(auto&& dr :addrs) serializeInt(objData, dr);
        if (use_compression) {
            std::vector<int> orig_end(num_xref_entries);
            bytes_read += FLReadInt32Array(orig_end.data(), num_xref_entries);	// read the sort array
            for(auto&& dr : orig_end) serializeInt(objData, dr);
        }
        
        std::vector<int> new_end(num_xref_entries);
        bytes_read += FLReadInt32Array(new_end.data(), num_xref_entries);	// read the sort array
        for(auto&& dr : new_end) serializeInt(objData, dr);
        

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    PatternEvoXrefDataTest:: PatternEvoXrefDataTest(int* chksum):  EVf_Section(EVf_PatternAddrXref_ID),  cCksum(chksum) {}
    int PatternEvoXrefDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();		  	           // read flex file section header
        std::vector<ltx_byte> objData;
        int num_xref_entries = EVf_Section::GetValue1();
        int use_compression = EVf_Section::GetValue2();
        if (num_xref_entries == 0) return TRUE;

        // check if number of entries exceeds shared memory allocation limit
        if (num_xref_entries >= MAX_XREF_ENTRIES) {
            return TRUE;
        }
  
        std::vector<int> addrs(num_xref_entries);
        bytes_read += FLReadInt32Array(addrs.data(), num_xref_entries);	// read the sort array
        for(auto&& dr : addrs) serializeInt(objData, dr);
        if (use_compression) {
            std::vector<int> orig_end(num_xref_entries);
            bytes_read += FLReadInt32Array(orig_end.data(), num_xref_entries);	// read the sort array
            for(auto&& dr : orig_end) serializeInt(objData, dr);
        }
        
        std::vector<int> new_end(num_xref_entries);
        bytes_read += FLReadInt32Array(new_end.data(), num_xref_entries);	// read the sort array
        for(auto&& dr : new_end) serializeInt(objData, dr);
        

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    DefaultBackgroundDataTest:: DefaultBackgroundDataTest(int* chksum): EVf_Section(EVf_DefaultBackground_ID),  cCksum(chksum)  {}
    int DefaultBackgroundDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
        int num_vectors = EVf_Section::GetValue1();
        int num_pins = EVf_Section::GetValue2();
        
        if (num_vectors == 0 || num_pins == 0) return (int)TRUE;
        
        int no_default = 0;
        bytes_read += FLReadInt32(no_default);       // read flag indicating no default background data
        serializeInt(objData, no_default);
        
        // there better be just the background vector
        if (num_vectors > 1 || no_default)
            return (int)FALSE;
        
        for (int pin = 0; pin < num_pins; pin++) {
            int16 lcellid = 0;
            bytes_read += FLReadInt16(lcellid);
            serializeInt(objData, lcellid);
        }
        
        int lvecid = 0;
        bytes_read += FLReadInt32(lvecid);
        serializeInt(objData, lvecid);
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    IdGWIDDataTest:: IdGWIDDataTest(int* chksum): EVf_Section(EVf_IdGWID_ID),  cCksum(chksum)  {}
    int IdGWIDDataTest::FlexRead() 
    {
        int   bytes_read = 0;
        const char  *pattern_group = NULL;

        EVf_Section::FlexRead();
        std::vector<ltx_byte> objData;
        int containsGWIDs = EVf_Section::GetValue2();
        if (containsGWIDs == 0) {
            return -1;
        }

        // read the number of GWIDs
        int num_gwids = 0;
        bytes_read += FLReadInt32(num_gwids);
        serializeInt(objData, num_gwids);
                
        for (int index = 0; index < num_gwids; index++) {
            int lwftrefid = 0, lgwid = 0;
            bytes_read += FLReadInt32(lgwid);
            serializeInt(objData, lgwid);
            bytes_read += FLReadInt32(lwftrefid);
            serializeInt(objData, lwftrefid);
            
            int   num_aliasgrp_pins = 0;
            bytes_read += FLReadInt32(num_aliasgrp_pins); 
            serializeInt(objData, num_aliasgrp_pins);

            // read alias gpr chars per pin
            std::vector<int8> groupaliases(num_aliasgrp_pins);
            bytes_read += FLReadInt8Array(groupaliases.data(), num_aliasgrp_pins);
            for(auto&& dr :groupaliases) serializeInt(objData, dr);
        }
        
        // Step 2: Read the usage information
        int num_id_usage = 0;
        bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
        serializeInt(objData, num_id_usage);
        
        std::vector<int> usage_counts(num_id_usage);
        bytes_read += FLReadInt32Array(usage_counts.data(), num_id_usage);
        for(auto&& dr :usage_counts) serializeInt(objData, dr);
        
        // Step 3: For each DataRatio read the local ids.
        int num_unique_data_ratios = 0;
        bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
        serializeInt(objData, num_unique_data_ratios);
        
        for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
            int data_ratio = 0;
            bytes_read += FLReadInt32(data_ratio);  // read the data ratio
            serializeInt(objData, data_ratio);
            int num_dr_local_ids = 0;
            bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
            serializeInt(objData, num_dr_local_ids);
            
            std::vector<int> slice_ids(num_dr_local_ids);
            for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                int local_id = -1;
                bytes_read += FLReadInt32(local_id);  // read the local id
                serializeInt(objData, local_id);
            } // for (int ii = 0; ...)
        } // for (int dr_index = 0; ...)
    
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    DirIdDataTest:: DirIdDataTest(int* chksum): EVf_Section(EVf_Dir_Data), cCksum(chksum)  {}
    int DirIdDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();    // read section header
        std::vector<ltx_byte> objData;
        int lIdRev = EVf_Section::GetValue2();

        if (lIdRev == 1) {
            // Step 1: Read data values for each id used
            int num_ids = 0;
            bytes_read += FLReadInt32(num_ids);
            serializeInt(objData, num_ids);
            for (int ii = 0; ii < num_ids; ++ii) {
                int data_length = 0;
                bytes_read += FLReadInt32(data_length);
                serializeInt(objData, data_length);
                std::vector<int> id_data(data_length);
                bytes_read += FLReadInt32Array((int*)id_data.data(), data_length); // Note: Last entry is the KeepAlive flag
                for(auto&& dr :id_data) serializeInt(objData, dr);
            } // for (int ii = 0; ...)

            // Step 2: Read the usage information
            int num_id_usage = 0;
            bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
            std::vector<int> usage_counts(num_id_usage);
            bytes_read += FLReadInt32Array(usage_counts.data(), num_id_usage);
            for(auto&& dr :usage_counts) serializeInt(objData, dr);

            // Step 3: For each DataRatio read the local ids.
            int num_unique_data_ratios = 0;
            bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
            serializeInt(objData, num_unique_data_ratios);
            for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
                int data_ratio = 0;
                bytes_read += FLReadInt32(data_ratio);  // read the data ratio
                serializeInt(objData, data_ratio);
                int num_dr_local_ids = 0;
                bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
                serializeInt(objData, num_dr_local_ids);
                for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                    int local_id = -1;
                    bytes_read += FLReadInt32(local_id);  // read the local id
                    serializeInt(objData, local_id);
                } // for (int ii = 0; ...)
            } // for (int dr_index = 0; ...)
        } // if (lIdRev == 1)

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return (bytes_read);
    }

    VectorIDDataTest:: VectorIDDataTest(int* chksum):  EVf_Section(EVf_VectorId_ID),  cCksum(chksum)  {}
    int VectorIDDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
        int containsGWIDs = EVf_Section::GetValue2();
        
        int num_VectorIDs = 0;
        bytes_read += FLReadInt32(num_VectorIDs);
        serializeInt(objData, num_VectorIDs);
        
        for (int index = 0; index < num_VectorIDs; index++)  {

            int lwftrefid= 0, lheaderid= 0, local_domain_gwid = 0, global_domain_gwid = 0;
            bytes_read += FLReadInt32(lwftrefid);
            serializeInt(objData, lwftrefid);
            
            bytes_read += FLReadInt32(lheaderid);
            serializeInt(objData, lheaderid);
            
            int odd_lwftrefid = -1;
            bytes_read += FLReadInt32(odd_lwftrefid);
            serializeInt(objData, odd_lwftrefid);
            if (containsGWIDs == TRUE) {
                // read the local gwid 
                bytes_read += FLReadInt32(local_domain_gwid);
                serializeInt(objData, local_domain_gwid);
            }
        }
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    PatRefReqListDataTest:: PatRefReqListDataTest(int* chksum): EVf_Section(EVf_PatRefReqTable_ID),  cCksum(chksum)  {}
    int PatRefReqListDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();                            // read flex file section header
        std::vector<ltx_byte> objData;
        int containsGWIDs = EVf_Section::GetValue2();

        int num_tables = 0;
        bytes_read += FLReadInt32(num_tables);
        serializeInt(objData, num_tables);
        for (int index = 0; index < num_tables; index++) {
            int lwftrefid = 0;
            bytes_read += FLReadInt32(lwftrefid);
            serializeInt(objData, lwftrefid);

            int data_ratio = 0;
            bytes_read += FLReadInt32(data_ratio);
            serializeInt(objData, data_ratio);

            int num_pins_comp = 0;
            bytes_read += FLReadInt32(num_pins_comp);
            serializeInt(objData, num_pins_comp);
            for (int pin_index = 0; pin_index < num_pins_comp; pin_index++) {
          
                int num_cellids = 0;
                bytes_read += FLReadInt32(num_cellids);  // read the number of cellids contained by this pin
                serializeInt(objData, num_cellids);
                
                if (num_cellids > 0) {
                    if (num_cellids > 0) {
                        for (int cell = 0; cell < num_cellids; cell++)  {
                            
                            int lcellid = 0;
                            bytes_read += FLReadInt32(lcellid);  // read the CellIDs
                            serializeInt(objData, lcellid);
                            int usage = 0;
                            bytes_read += FLReadInt32(usage);   // read the usage
                            serializeInt(objData, usage);
                        }
                    }
                }
            } // for (int pin_index = 0; ...)
            
        } // for (int index = 0; ...)
  
        // Check Flag for GWID Enabled before reading
        if (containsGWIDs) {
            for (int j = 0; j < num_tables; j++) {
                int number_of_gwids = 0;
                bytes_read += FLReadInt32(number_of_gwids);
                serializeInt(objData, number_of_gwids);
                for (int i = 0; i < number_of_gwids; i++) {
                    int lgwid = 0;
                    bytes_read += FLReadInt32(lgwid);
                    serializeInt(objData, lgwid);
                    int usage = 0;
                    bytes_read += FLReadInt32(usage);
                    serializeInt(objData, usage);
                } // for (int i = 0; ...)
            } // for (int j = 0; ...)
        } // if (GenerateGWIDS && containsGWIDs)

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    PSelIdDataTest:: PSelIdDataTest(int* chksum): EVf_Section(EVf_IdPSel_ID),  cCksum(chksum)  {}
    int PSelIdDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();    // read section header
        std::vector<ltx_byte> objData;
        int lIdRev = EVf_Section::GetValue2();
        
        if (lIdRev == 1) {
            // Step 1: Read data values for each pattern select used
            int num_ids = 0;
            bytes_read += FLReadInt32(num_ids);
            serializeInt(objData, num_ids);
            for (int ii = 0; ii < num_ids; ++ii) {
                int data_length = 0;
                bytes_read += FLReadInt32(data_length);
                serializeInt(objData, data_length);

                std::vector<int> id_data(data_length);
                bytes_read += FLReadInt32Array(id_data.data(), data_length);
                for(auto&& dr :id_data) serializeInt(objData, dr);
            } // for (int ii = 0; ...)

            // Step 2: Read the usage information
            int num_id_usage = 0;
            bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
            serializeInt(objData, num_id_usage);
            
            std::vector<int> usage_counts(num_id_usage);
            bytes_read += FLReadInt32Array(usage_counts.data(), num_id_usage);
            for(auto&& dr :usage_counts) serializeInt(objData, dr);
            
            // Step 3: For each DataRatio read the local ids.
            int num_unique_data_ratios = 0;
            bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
            serializeInt(objData, num_unique_data_ratios);
            
            for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
                int data_ratio = 0;
                bytes_read += FLReadInt32(data_ratio);  // read the data ratio
                int num_dr_local_ids = 0;
                bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
                serializeInt(objData, num_dr_local_ids);
                
                for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                    int local_id = -1;
                    bytes_read += FLReadInt32(local_id);  // read the local id
                    serializeInt(objData, local_id);
                } // for (int ii = 0; ...)
            } // for (int dr_index = 0; ...)
        } // if (lIdRev == 1)
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return (bytes_read);
    }

    DomainPSelIdDataTest:: DomainPSelIdDataTest(int* chksum): EVf_Section(EVf_Domain_PSel_ID),  cCksum(chksum)  {}
    int DomainPSelIdDataTest::FlexRead() 
    {
        int bytes_read = 0;

        EVf_Section::FlexRead();    // read section header
        std::vector<ltx_byte> objData;
        int lIdRev = EVf_Section::GetValue2();

        if (lIdRev == 1) {
            // Step 1: Read data values for each domain pattern select used
            int num_ids = 0;
            bytes_read += FLReadInt32(num_ids);
            serializeInt(objData, num_ids);
            for (int ii = 0; ii < num_ids; ++ii) {
                int data_length = 0;
                bytes_read += FLReadInt32(data_length);
                serializeInt(objData, data_length);
                std::vector<unsigned int> id_data(data_length);
                bytes_read += FLReadInt32Array((int*)id_data.data(), data_length);
                for(auto&& dr :id_data) serializeInt(objData, dr);
            } // for (int ii = 0; ...)

            // Step 2: Read the usage information
            int num_id_usage = 0;
            bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
            serializeInt(objData, num_id_usage);
            std::vector<int> usage_counts(num_id_usage);
            bytes_read += FLReadInt32Array(usage_counts.data(), num_id_usage);
            for(auto&& dr :usage_counts) serializeInt(objData, dr);

            // Step 3: For each DataRatio read the local ids.
            int num_unique_data_ratios = 0;
            bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
            serializeInt(objData, num_unique_data_ratios);
            for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
                int data_ratio = 0;
                bytes_read += FLReadInt32(data_ratio);  // read the data ratio
                serializeInt(objData, data_ratio);
                int num_dr_local_ids = 0;
                bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
                serializeInt(objData, num_dr_local_ids);
                for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                    int local_id = -1;
                    bytes_read += FLReadInt32(local_id);  // read the local id
                    serializeInt(objData, local_id);
                } // for (int ii = 0; ...)
            } // for (int dr_index = 0; ...)
        } // if (lIdRev == 1)

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return (bytes_read);
    }

    DomainDirIdDataTest:: DomainDirIdDataTest(int* chksum): EVf_Section(EVf_Domain_Dir_ID), cCksum(chksum)  {}
    int DomainDirIdDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();    // read section header
        std::vector<ltx_byte> objData;
        int lIdRev = EVf_Section::GetValue2();
        if (lIdRev == 1) {
            // Step 1: Read data values for each domain direction id used
            int num_ids = 0;
            bytes_read += FLReadInt32(num_ids);
            serializeInt(objData, num_ids);
            for (int ii = 0; ii < num_ids; ++ii) {
                int data_length = 0;
                bytes_read += FLReadInt32(data_length);
                serializeInt(objData, data_length);
                std::vector<unsigned int> id_data(data_length);
                bytes_read += FLReadInt32Array((int*)id_data.data(), data_length);
                for(auto&& dr :id_data) serializeInt(objData, dr);
            } // for (int ii = 0; ...)
            
            // Step 2: Read the usage information
            int num_id_usage = 0;
            bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
            serializeInt(objData, num_id_usage);
            std::vector<int> usage_counts(num_id_usage);
            bytes_read += FLReadInt32Array(usage_counts.data(), num_id_usage);
            for(auto&& dr : usage_counts) serializeInt(objData, dr);
            
            // Step 3: For each DataRatio read the local ids.
            int num_unique_data_ratios = 0;
            bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
            serializeInt(objData, num_unique_data_ratios);
            for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
                int data_ratio = 0;
                bytes_read += FLReadInt32(data_ratio);  // read the data ratio
                serializeInt(objData, data_ratio);
                int num_dr_local_ids = 0;
                bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
                serializeInt(objData, num_dr_local_ids);
                for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                    int local_id = -1;
                    bytes_read += FLReadInt32(local_id);  // read the local id
                    serializeInt(objData, local_id);
                } // for (int ii = 0; ...)
            } // for (int dr_index = 0; ...)
        } // if (lIdRev == 1)
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return (bytes_read);
    }

    DomainGWIdDataTest:: DomainGWIdDataTest(int* chksum):  EVf_Section(EVf_Domain_GWID), cCksum(chksum)  {}
    int DomainGWIdDataTest::FlexRead() 
    {
        int bytes_read = 0;
        int lIdRev = EVf_Section::GetValue2();
         EVf_Section::FlexRead();    // read section header
        std::vector<ltx_byte> objData;

         if (lIdRev == 1) {
             // Step 1: Read data values for each domain global waveform id used
             int num_ids = 0;
             bytes_read += FLReadInt32(num_ids);
             serializeInt(objData, num_ids);
             
             for (int ii = 0; ii < num_ids; ++ii) {
                 int data_length = 0;
                 bytes_read += FLReadInt32(data_length);
                 serializeInt(objData, data_length);

                 std::vector<int> id_data(data_length);
                 bytes_read += FLReadInt32Array(id_data.data(), data_length);
                 for(auto&& dr :id_data) serializeInt(objData, dr);
             } // for (int ii = 0; ...)


             // Step 2: Read the usage information
             int num_id_usage = 0;
             bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
             serializeInt(objData, num_id_usage);

             std::vector<int> usage_counts(num_id_usage);
             bytes_read += FLReadInt32Array(usage_counts.data(), num_id_usage);
             for(auto&& dr :usage_counts) serializeInt(objData, dr);

             // Step 3: For each DataRatio read the local ids.
             int num_unique_data_ratios = 0;
             bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
             serializeInt(objData, num_unique_data_ratios);

             for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
                 int data_ratio = 0;
                 bytes_read += FLReadInt32(data_ratio);  // read the data ratio
                 serializeInt(objData, data_ratio);

                 int num_dr_local_ids = 0;
                 bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
                 serializeInt(objData, num_dr_local_ids);

                 for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                     int local_id = -1;
                     bytes_read += FLReadInt32(local_id);  // read the local id
                     serializeInt(objData, local_id);
                 } // for (int ii = 0; ...)
             } // for (int dr_index = 0; ...)
         } // if (lIdRev == 1)
         
         *cCksum = crc32_calc(objData.data(), 0, objData.size());
         return (bytes_read);
    }

    SyncRefUsagesDataTest:: SyncRefUsagesDataTest(int* chksum): EVf_Section(EVf_SyncRefUsagesData_ID), cCksum(chksum)  {}
    int SyncRefUsagesDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead(); // read flex file section header
        std::vector<ltx_byte> objData;
        
        int num_syncref_usages = 0;
        bytes_read += FLReadInt32(num_syncref_usages);
        serializeInt(objData, num_syncref_usages);
        
        char temp_string[16384] = "";
        char* syncref_name = temp_string;
        
        // read the number of syncref usages
        for (int index = 0; index < num_syncref_usages; index++) {
            int strlen = FLReadString (syncref_name, 16384);
            bytes_read += strlen;
            serializeStr(objData, syncref_name, strlen);
            
            int num_locs = 0;
            bytes_read += FLReadInt32(num_locs);
            serializeInt(objData, num_locs);
            std::vector<int> locs_array(num_locs);
            bytes_read += FLReadInt32Array(locs_array.data(), num_locs);
            for(auto&& dr :locs_array) serializeInt(objData, dr);
        }
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }
    
    WFTRefTableDataTest:: WFTRefTableDataTest(int* chksum):   EVf_Section(EVf_WFTRefTable_ID), cCksum(chksum)  {}
    int WFTRefTableDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
        int num_names=0;
        bytes_read += FLReadInt32(num_names);	// read the size of name array
        serializeInt(objData, num_names);

        for (int local_id = 0; local_id < num_names; local_id++)     {
            char* wftname = NULL;
            int strlen = FLReadStringCB(wftname, 0);		        // read the wftname
            bytes_read += strlen;
            serializeStr(objData, wftname, strlen);
            delete[] wftname;
        }
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;

    }


    CellTableDataTest:: CellTableDataTest(int* chksum):  EVf_Section(EVf_NoCpgCellTable_ID),  cCksum(chksum)  {}
    int CellTableDataTest::FlexRead() 
    {
        int bytes_read = 0;

        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
 
        int num_cell_pins = 0;
        bytes_read += FLReadInt32(num_cell_pins);         // read the number pins in the cell table
        serializeInt(objData, num_cell_pins);
        
        for (int pin_index = 0; pin_index < num_cell_pins; pin_index++)   {
            int num_cells=0;
            bytes_read += FLReadInt32(num_cells);   // read the number cells for this pin
            serializeInt(objData, num_cells);
            if (num_cells > 0)  {
                for (int local_cellid = 0; local_cellid < num_cells; local_cellid++) {
                    int aliasid=0;
                    int lwftrefid =0;
                    int usage = 0;
                    // read the cell data (aliasid, wftrefid, patlv usage)
                    bytes_read += FLReadInt32(aliasid);
                    serializeInt(objData, aliasid);
                    bytes_read += FLReadInt32(lwftrefid);
                    serializeInt(objData, lwftrefid);
                    bytes_read += FLReadInt32(usage);
                    serializeInt(objData, usage);
                }
            }
        }

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    EV_SegmentLookupDataTest::EV_SegmentLookupDataTest(int* chksum): EVf_Section(EVf_SegmentLookup_ID), cCksum(chksum) {}
    int EV_SegmentLookupDataTest::FlexRead() 
    {
        int bytes_read = 0;
        EVf_Section::FlexRead();				// read flex file section header
        std::vector<ltx_byte> objData;
        if (EVf_Section::GetValue1() == 0) return -1;         // do not support the old file format for segment lookup
        
        int array_size = 0;
        int num_elements = 0;
        EV_SegInfoConfig config = EV_SegNotCompiled;
        
        // Read the Lookup Data member from the file
        bytes_read += FLReadInt32(array_size);     // read size of the lookup array in bytes
        serializeInt(objData, array_size);
        bytes_read += FLReadInt32(num_elements);   // read the number of elments in the array
        serializeInt(objData, num_elements);
        bytes_read += FLReadInt32((int32&)config);         // read the config of the lookup array
        serializeInt(objData, config);
        if (array_size == 0) {
            *cCksum = crc32_calc(objData.data(), 0, objData.size());
	   return bytes_read;
        }
        
        switch (config) {
        case EV_SegSmallCompile: {
            // array contains int8s
            std::vector<int8> data(array_size);
            bytes_read += FLReadInt8Array(data.data(), array_size);              // read the contents 
            for(auto&& dr :data) serializeInt(objData, dr);
        }
            break;
        case EV_SegMediumCompile: {
            // array contains int16s
            std::vector<int16> data(num_elements);
            bytes_read += FLReadInt16Array((int16*)data.data(), num_elements);             // read the contents 
            for(auto&& dr :data) serializeInt(objData, dr);
        }
            break;
        case EV_SegLargeCompile: {
            // array contains int32s
            std::vector<int> data(num_elements);
            bytes_read += FLReadInt32Array(data.data(), num_elements);             // read the contents 
            for(auto&& dr :data) serializeInt(objData, dr);
        }
            break;
        }
        
        
        // Read the VecInfo data member from the file
        
        bytes_read += FLReadInt32(array_size);      // read size of the VecInfo array in bytes
        serializeInt(objData, array_size);
        int numPairs = array_size /  sizeof (EV_SegVecIdMicroId);
        for (int index = 0; index < numPairs; index++)  {
            int pairData = 0;
            bytes_read += FLReadInt32(pairData); // read the contents 
            serializeInt(objData, pairData);
        }
       
       // Read the VecIdInfo data member from the file.
       int num_vectorids = 0;
       bytes_read += FLReadInt32(num_vectorids);   // read the number of vectorids
       serializeInt(objData, num_vectorids);
       for (int index = 0; index < num_vectorids; index++)
         {
           int lvectorid = 0;
           bytes_read += FLReadInt32(lvectorid);  // read local vectorid
           serializeInt(objData, lvectorid);
         }


       // Read the VecMicroIdInfo data member from the file.
       int num_microids = 0;
       bytes_read += FLReadInt32(num_microids);   // read the number of microids
       serializeInt(objData, num_microids);
       for (int index = 0; index < num_microids; index++)
           {
	   int32 inst;
	   int32 data;
           bytes_read += FLReadInt32(inst);  // read local micro inst  instruction
           serializeInt(objData, inst);
           bytes_read += FLReadInt32(data);  // read local micro inst data
           serializeInt(objData, data);
         }


       // read remaining data members of EV_GenericegmentLookup
       int numVectors = 0;
       bytes_read += FLReadInt32(numVectors);
       serializeInt(objData, numVectors);

       *cCksum = crc32_calc(objData.data(), 0, objData.size());
       return bytes_read;
    }
    

    WSFileVdsSetupDataTest::WSFileVdsSetupDataTest(int* chksum):EVf_Section(EVf_WSSetup_ID), cCksum(chksum)  {}
    int WSFileVdsSetupDataTest::FlexRead()
    {
        int bytes_read =0;
  
        EVf_Section::FlexRead();                                    // read flex file section header
        std::vector<ltx_byte> objData;
  
        char* version_str = NULL;
        
        int strlen =  FLReadStringCB(version_str, 0);      // read the version string for the VDS data
        serializeStr(objData, version_str, strlen);
        bytes_read += strlen;
        delete[] version_str;
        int num_blocks = 0;
        bytes_read += FLReadInt32(num_blocks);                     // read num blocks from the file
        serializeInt(objData, num_blocks);

        blockSizes.resize(num_blocks);
        bytes_read += FLReadInt32Array(blockSizes.data(), num_blocks);    // read block sizes from the file
        for(auto&& dr :blockSizes) serializeInt(objData, dr);

       *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    WSFileScanBlockDataTest:: WSFileScanBlockDataTest(int* chksum, std::vector<int> block_sizes, bool readScanOffsets):  EVf_Section(EVf_WSScanBlockData_ID), cCksum(chksum), blockSizes(block_sizes), readScanOffsetData(readScanOffsets)  {}
    int     WSFileScanBlockDataTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();                                // read flex file section header
        std::vector<ltx_byte> objData;
        int version = EVf_Section::GetValue1();
        int num_blocks = 0;
        bytes_read += FLReadInt32(num_blocks);                  // read num blocks from the file
        
        for (int index = 0; index < num_blocks; index++)   {
            if (readScanOffsetData) {
                int bsize = blockSizes[index];
                std::vector<int64> scan_offsets(bsize);
                bytes_read += FLReadInt64Array (scan_offsets.data(), bsize);
                for(auto&& dr :scan_offsets) serializeInt(objData, dr);
            }
        
            // Read the ScanSupport data
            int word_size = 0;
            int num_elements = 0;
            bytes_read += FLReadInt32(num_elements);
            serializeInt(objData, num_elements);
            if (num_elements > 0) {
                bytes_read += FLReadInt32(word_size);
                serializeInt(objData, word_size);
                std::vector<int> scan_support_data(num_elements*word_size);
                bytes_read += FLReadInt32Array (scan_support_data.data(), num_elements*word_size);
                for(auto&& dr :scan_support_data) serializeInt(objData, dr);
            }
        }

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }
    WSFileLabelsBlockTest:: WSFileLabelsBlockTest(int* chksum): EVf_Section(EVf_Label_ID),cCksum(chksum) {}
    int     WSFileLabelsBlockTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();                      // read flex file section header
        std::vector<ltx_byte> objData;
        int num_vectors = -0;
        bytes_read += FLReadInt32(num_vectors);    	// read num vectors from the file
        serializeInt(objData, num_vectors);

        for (int index = 0; index < num_vectors; index++)   {
            int vector_index = 0, num_labels = 0;
            bytes_read += FLReadInt32(vector_index); // read vector index
            serializeInt(objData, vector_index);
            bytes_read += FLReadInt32(num_labels);    // read number labels
            serializeInt(objData, num_labels);
            std::vector<int> label_data(num_labels);
            bytes_read += FLReadInt32Array(label_data.data(), num_labels);    // read label data
            for(auto&& dr : label_data) serializeInt(objData, dr);
        }

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    WSFileNTLevelsPinBlockTest:: WSFileNTLevelsPinBlockTest(int* chksum):  EVf_Section(EVf_VecNTSignalData_ID, EVf_ltxzipCompressed),  cCksum(chksum)  {}
    int     WSFileNTLevelsPinBlockTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();			// read flex file section header
        std::vector<ltx_byte> objData;
        int section_size = EVf_Section::GetValue2();

        std::vector<int16> vdata(section_size);
        bytes_read += FLreadInt16Array_Native(vdata.data(), section_size); // read pin section data
        for(auto&& dr :vdata) serializeInt(objData, dr);
  
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    WSFileCommentBlockTest:: WSFileCommentBlockTest(int* chksum):  EVf_Section(EVf_VecComment_ID), cCksum(chksum) {}
    int     WSFileCommentBlockTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();                   // read flex file section header
        std::vector<ltx_byte> objData;
        int num_vectors = -0;
        bytes_read += FLReadInt32(num_vectors);    // read number of comment vectors
        serializeInt(objData, num_vectors);

        for (int index = 0; index < num_vectors; index++)  {
            int     vector_index = 0;
            bytes_read += FLReadInt32(vector_index);    // read vector index
            serializeInt(objData, vector_index);

            char* content = NULL;
            int comment_size = FLReadStringCB(content, 0);            // read comment text
            serializeStr(objData, content, comment_size);
            bytes_read += comment_size;
        }

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    WSFileMicroInstBlockTest:: WSFileMicroInstBlockTest(int* chksum):  EVf_Section(EVf_VecMicroCode_ID), cCksum(chksum) {}
    int     WSFileMicroInstBlockTest::FlexRead() 
    { 
        int bytes_read =0;

        EVf_Section::FlexRead();                                    // read flex file section header
        std::vector<ltx_byte> objData;
        int num_vectors = 0;
        bytes_read += FLReadInt32(num_vectors);    // read number of vectors
        serializeInt(objData, num_vectors);

        std::vector<int> micro_ary(num_vectors);
        bytes_read += FLReadInt32Array(micro_ary.data(), num_vectors);        // read micro instruction ids
        for(auto&& dr : micro_ary) serializeInt(objData, dr);

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }
    WSFileWidNumBlockTest:: WSFileWidNumBlockTest(int* chksum): EVf_Section(EVf_VecWid_ID), cCksum(chksum) {}
    int     WSFileWidNumBlockTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();                    
        std::vector<ltx_byte> objData;
        int num_vectors = 0;
        bytes_read += FLReadInt32(num_vectors); // read number of vectors
        serializeInt(objData, num_vectors);

        std::vector<int> wid_ary(num_vectors);
        bytes_read += FLReadInt32Array(wid_ary.data(), num_vectors);  // read wid num from the file
        for(auto&& dr : wid_ary) serializeInt(objData, dr);

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }
    WSFileDirBlockTest:: WSFileDirBlockTest(int* chksum): EVf_Section(EVf_VecDir_ID), cCksum(chksum) {}
    int  WSFileDirBlockTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();                   // read flex file section header
        std::vector<ltx_byte> objData;
        int containsDirs = EVf_Section::GetValue1();
        if (containsDirs == false) {
            return TRUE;
        }
        int num_vectors = 0;
        bytes_read += FLReadInt32(num_vectors);   // read number of vectors
        serializeInt(objData, num_vectors);
        
        std::vector<int> dir_array(num_vectors);
        bytes_read += FLReadInt32Array(dir_array.data(), num_vectors);  // read direction ids from file
        for(auto&& dr : dir_array) serializeInt(objData, dr);
        
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }
    WSFileGlobalInstumentDataTest:: WSFileGlobalInstumentDataTest(int* chksum, std::vector<int>* compressionMoodes, std::vector<int>* dataSizes): EVf_Section(EVf_IdGlobalInstrData_ID), cCksum(chksum), CompModes(compressionMoodes), DataSizes(dataSizes) {}
    int     WSFileGlobalInstumentDataTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();    // read flex file section header
        std::vector<ltx_byte> objData;
        int num_data_blobs = EVf_Section::GetValue1();
        if (num_data_blobs > 0) {
            DataSizes->resize(num_data_blobs);
            bytes_read += FLReadInt32Array(DataSizes->data(), num_data_blobs);    // read the size array from file
            for(auto&& dr :*DataSizes) serializeInt(objData, dr);
            
            CompModes->resize(num_data_blobs);
            bytes_read += FLReadInt32Array(CompModes->data(), num_data_blobs);    // read the compression mode array from file
            for(auto&& dr : *CompModes) serializeInt(objData, dr);
        }

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    WSFileGlobalInstumentDataBlobTest:: WSFileGlobalInstumentDataBlobTest(EVf_WriteMode wrmode, int* chksum, int data_size): EVf_Section(EVf_IdGlobalInstrDataBlob_ID, wrmode), cCksum(chksum), dataSize(data_size)  {}
    int     WSFileGlobalInstumentDataBlobTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();    // read flex file section header
        std::vector<ltx_byte> objData;
        if (dataSize > 0) {
            std::vector<int8> dataBlob(dataSize);
            bytes_read += FLReadInt8Array(dataBlob.data(), dataSize);    // read the block data from file
            for(auto&& dr : dataBlob) serializeInt(objData, dr);
        }
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    WSFileBlockInstrumentDataTest:: WSFileBlockInstrumentDataTest(int* chksum, std::vector<int>* compressionMoodes, std::vector<int>* datasizes):  EVf_Section(EVf_IdBlockInstrData_ID), cCksum(chksum), compModes(compressionMoodes), dataSizes(datasizes) {}
    int     WSFileBlockInstrumentDataTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();    // read flex file section header
        std::vector<ltx_byte> objData;

        int num_data_blobs = EVf_Section::GetValue1();
        if (num_data_blobs > 0) {
            dataSizes->resize(num_data_blobs);
            bytes_read += FLReadInt32Array(dataSizes->data(), num_data_blobs);    // read the size array from file
            for(auto&& dr : *dataSizes) serializeInt(objData, dr);

            compModes->resize(num_data_blobs);
            bytes_read += FLReadInt32Array(compModes->data(), num_data_blobs);    // read the mode array from file
            for(auto&& dr : *compModes) serializeInt(objData, dr);
        }

        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }
    WSFileBlockInstrumentDataBlobTest:: WSFileBlockInstrumentDataBlobTest(EVf_WriteMode wrmode, int* chksum, int datasize): EVf_Section(EVf_IdBlockInstrDataBlob_ID, wrmode), cCksum(chksum), dataSize(datasize) {}
    int     WSFileBlockInstrumentDataBlobTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();    // read flex file section header
        std::vector<ltx_byte> objData;
        if (dataSize > 0) {
            std::vector<int8> blob_data(dataSize);
            bytes_read += FLReadInt8Array(blob_data.data(), dataSize);    // read the block data from file
            for(auto&& dr : blob_data) serializeInt(objData, dr);
        }
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }
    WSFileGwidBlockTest:: WSFileGwidBlockTest(int* chksum):  EVf_Section(EVf_Vec_GWID), cCksum(chksum) {}
    int     WSFileGwidBlockTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();                                    // read flex file section header
        std::vector<ltx_byte> objData;

        int num_vectors = 0;
        bytes_read += FLReadInt32(num_vectors); // read number of vectors
        serializeInt(objData, num_vectors);
        
        std::vector<int> wid_ary(num_vectors);
        bytes_read += FLReadInt32Array(wid_ary.data(), num_vectors);       // read wid num from the file
        for(auto&& dr : wid_ary)  serializeInt(objData, dr);
        *cCksum = crc32_calc(objData.data(), 0, objData.size());

        return bytes_read;
    }

    WSFilePSelBlockTest:: WSFilePSelBlockTest(int* chksum):  EVf_Section(EVf_VecPSel_ID), cCksum(chksum) {}
    int     WSFilePSelBlockTest::FlexRead() 
    { 
        int bytes_read =0;

        EVf_Section::FlexRead();                                    // read flex file section header
        std::vector<ltx_byte> objData;
        int num_vectors = 0;
        bytes_read += FLReadInt32(num_vectors);                     // read number of vectors
        serializeInt(objData, num_vectors);

        std::vector<int> wid_ary(num_vectors);
        bytes_read += FLReadInt32Array(wid_ary.data(), num_vectors);       // read wid num from the file
        for(auto&& dr : wid_ary)  serializeInt(objData, dr);
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }

    WSFileDomainGwidBlockTest:: WSFileDomainGwidBlockTest(int* chksum):  EVf_Section(EVf_Domain_GWID), cCksum(chksum) {}
    int     WSFileDomainGwidBlockTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();  // read flex file section header
        std::vector<ltx_byte> objData;
        
        int num_vectors = 0;
        bytes_read += FLReadInt32(num_vectors);  // read number of domain gwid
        serializeInt(objData, num_vectors);

        std::vector<int> int_ary(num_vectors);
        bytes_read += FLReadInt32Array(int_ary.data(), num_vectors);  // read num domain gwid from the file
        for(auto&& dr : int_ary) serializeInt(objData, dr);
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;

    }
    WSFileDomainPSelIdBlockTest:: WSFileDomainPSelIdBlockTest(int* chksum): EVf_Section(EVf_Domain_PSel_ID), cCksum(chksum) {}
    int     WSFileDomainPSelIdBlockTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();  // read flex file section header
        std::vector<ltx_byte> objData;
        
        int num_vectors = 0;
        bytes_read += FLReadInt32(num_vectors);  // read number of domain gwid
        serializeInt(objData, num_vectors);

        std::vector<int> int_array(num_vectors);
        bytes_read += FLReadInt32Array(int_array.data(), num_vectors);  // read num domain gwid from the file
        for(auto&& dr : int_array) serializeInt(objData, dr);
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }
    WSFileDomainDirIdBlockTest:: WSFileDomainDirIdBlockTest(int* chksum): EVf_Section(EVf_Domain_Dir_ID), cCksum(chksum) {}
    int     WSFileDomainDirIdBlockTest::FlexRead() 
    { 
        int bytes_read =0;
        EVf_Section::FlexRead();  // read flex file section header
        std::vector<ltx_byte> objData;
        
        int num_vectors = 0;
        bytes_read += FLReadInt32(num_vectors);  // read number of domain gwid
        serializeInt(objData, num_vectors);

        std::vector<int> int_array(num_vectors);
        bytes_read += FLReadInt32Array(int_array.data(), num_vectors);  // read num domain gwid from the file
        for(auto&& dr : int_array) serializeInt(objData, dr);
        *cCksum = crc32_calc(objData.data(), 0, objData.size());
        return bytes_read;
    }





























    void getWSCksum(EVf_FlexToc* ws_toc, int& wsCksum, bool readScanOffsetData)
    {

        std::vector<ltx_byte> objData;
        // read workspace setup data
        
        int globalSetupDataCksum = 0;
        std::vector<int> compressionMoodes;
        std::vector<int> dataSizes;;
        WSFileGlobalInstumentDataTest *global_instrument_data = new WSFileGlobalInstumentDataTest(&globalSetupDataCksum, &compressionMoodes, &dataSizes);
        
        int section_data_ok = ws_toc->RetrieveSection(global_instrument_data);                               // read global translation data.
        delete global_instrument_data;
        serializeInt(objData, globalSetupDataCksum);
        if (section_data_ok <0) return;
        
        // read global instrument data if this is a Tester Specific  workspace
        int num_global_instrument_data_blobs = dataSizes.size();
        for (int global_blob_index = 0; global_blob_index < num_global_instrument_data_blobs; ++global_blob_index) {
            if (dataSizes[global_blob_index] > 0) {
                EVf_WriteMode blob_write_mode = (EVf_WriteMode)(compressionMoodes[global_blob_index]);
                int instrDataCksum = 0;
                WSFileGlobalInstumentDataBlobTest *global_instrument_data_blob = new WSFileGlobalInstumentDataBlobTest(blob_write_mode, &instrDataCksum, dataSizes[global_blob_index]);
                section_data_ok = ws_toc->RetrieveSection(global_instrument_data_blob, global_blob_index);       // read global_blob_index'th global translation data blob.
                delete global_instrument_data_blob;
                serializeInt(objData, instrDataCksum);
            }
        }
        
        
        // read workspace setup data (num blocks, block sizes etc. 
        int wsSetupCksum = 0;
        WSFileVdsSetupDataTest *vds_setup_data = new WSFileVdsSetupDataTest(&wsSetupCksum);
        section_data_ok = ws_toc->RetrieveSection(vds_setup_data);                                   // read setup data for vds
        serializeInt(objData, wsSetupCksum);
        std::vector<int> blockSizes = vds_setup_data->getBlockSizes();
        delete vds_setup_data;
        
        
        int scanBlockDataCksum = 0;
        WSFileScanBlockDataTest *scan_block_data = new WSFileScanBlockDataTest(&scanBlockDataCksum, blockSizes, readScanOffsetData);
        ws_toc->RetrieveSection(scan_block_data);                                       // read setup data for vds
        serializeInt(objData, scanBlockDataCksum);
        delete scan_block_data;
        
        EVf_FlexVToc* vtoc = ws_toc->RetrieveVToc();                          // get the vtoc for the block data
        
        // read the data from the workspace
        int blockOffset =0;
        for (int block = 0; block < blockSizes.size(); block++) {
            
            for (int component_index = 0; component_index < (int)EV_END_VECTOR_COMPONENTS; component_index++) {
                switch (component_index) {
                case EV_START_VECTOR_COMPONENTS:
                    break;
                case EV_VECTOR_LEVELS: {
                    EVf_FlexToc* pin_toc = vtoc->RetrieveSubToc(blockOffset);
                    if (pin_toc == NULL) continue;
                    
                    // Get the number of pins and number of vectors from the pin TOC
                    int num_pin_recs = pin_toc->GetValue1();
                    
                    WSFileNTLevelsPinBlockTest *dnt_pin_block = NULL;
                    for (int pin_index = 0; pin_index < num_pin_recs; pin_index++) {
                        int pinDataCksum = 0;
                        dnt_pin_block = new WSFileNTLevelsPinBlockTest(&pinDataCksum);
                        pin_toc->RetrieveSection(dnt_pin_block, pin_index);
                        delete dnt_pin_block;
                        serializeInt(objData, pinDataCksum);
                    }
                }
                    break;
                    
                case EV_VECTOR_MICROINST:  {
                    int microBlockCksum =0;
                    WSFileMicroInstBlockTest *microinst_block = new WSFileMicroInstBlockTest(&microBlockCksum);
                    vtoc->RetrieveSection (microinst_block, blockOffset);
                    delete microinst_block;
                    serializeInt(objData, microBlockCksum);
                }
                    break;
                    
                case EV_VECTOR_GWID: {
                    int gwidBlockCksum =0;
                    WSFileGwidBlockTest *gwid_block = new WSFileGwidBlockTest(&gwidBlockCksum);
                    vtoc->RetrieveSection (gwid_block, blockOffset);
                    delete gwid_block;
                    serializeInt(objData, gwidBlockCksum);
                }
                    break;
                    
                case EV_VECTOR_PSEL_ID: {
                    int pselidBlockCksum =0;
                    WSFilePSelBlockTest *pselid_block = new WSFilePSelBlockTest(&pselidBlockCksum);
                    vtoc->RetrieveSection(pselid_block, blockOffset);
                    delete pselid_block;
                    serializeInt(objData, pselidBlockCksum);
                }
                    break;
                    
                case EV_VECTOR_LABELS:{
                    int labelsBlockCksum = 0;
                    WSFileLabelsBlockTest *labels_block = new WSFileLabelsBlockTest(&labelsBlockCksum);
                    vtoc->RetrieveSection (labels_block, blockOffset);
                    delete labels_block;
                    serializeInt(objData, labelsBlockCksum);
                }
                    break;
                    
                case EV_VECTOR_COMMENTS: {
                    int commentBlockCksum =0;
                    WSFileCommentBlockTest *comment_block = new WSFileCommentBlockTest(&commentBlockCksum);
                    vtoc->RetrieveSection (comment_block, blockOffset);
                    delete comment_block;
                    serializeInt(objData, commentBlockCksum);
                }
                    break;
                    
                case EV_VECTOR_WIDNUM: {
                    int widBlockCksum =0;
                    WSFileWidNumBlockTest *wid_block = new WSFileWidNumBlockTest(&widBlockCksum);
                    vtoc->RetrieveSection (wid_block, blockOffset);
                    delete wid_block;
                    serializeInt(objData, widBlockCksum);
                }
                    break;
                    
                    
                case EV_INSTRUMENT_DATA: {
                    
                    EVf_FlexToc* block_blob_toc = vtoc->RetrieveSubToc(blockOffset);
                    
                    int blockInstDataCksum = 0;
                    std::vector<int> dataSizes;
                    std::vector<int> compModes;
                    WSFileBlockInstrumentDataTest* block_instrument_data = new WSFileBlockInstrumentDataTest(&blockInstDataCksum, &compModes, &dataSizes);
                    vtoc->RetrieveSection(block_instrument_data, blockOffset);
                    delete block_instrument_data;
                    serializeInt(objData, blockInstDataCksum);
                    
                    if (block_blob_toc == NULL) continue;
                    
                    
                    int num_data_blobs = compModes.size();
                    for (int block_blob_index = 0; block_blob_index < num_data_blobs; ++block_blob_index) {
                        if (dataSizes[block_blob_index] > 0) {
                            EVf_WriteMode blob_write_mode = (EVf_WriteMode)compModes[block_blob_index];
                            int blockDataBlockCksum = 0;
                            WSFileBlockInstrumentDataBlobTest *block_instrument_data_blob = new WSFileBlockInstrumentDataBlobTest(blob_write_mode, &blockDataBlockCksum , dataSizes[block_blob_index]);
                            block_blob_toc->RetrieveSection(block_instrument_data_blob, block_blob_index);  // Read block_blob_index'th block translation data blob.
                            delete block_instrument_data_blob;
                            serializeInt(objData, blockDataBlockCksum);
                        }
                    }
                }
                    break;
                    
                case EV_VECTOR_DIRECTION_ID: {
                    int blockDiridCksum = 0;
                    WSFileDirBlockTest *dir_block = new WSFileDirBlockTest(&blockDiridCksum);
                    vtoc->RetrieveSection (dir_block, blockOffset);
                    delete dir_block;
                    serializeInt(objData, blockDiridCksum);
                }
                    break;
                    
                case EV_VECTOR_DOMAIN_GWID: {
                    int blockDomainGwidCksum = 0;
                    WSFileDomainGwidBlockTest *domain_gwid_block = new WSFileDomainGwidBlockTest(&blockDomainGwidCksum);
                    vtoc->RetrieveSection (domain_gwid_block, blockOffset);
                    delete domain_gwid_block;
                    serializeInt(objData, blockDomainGwidCksum);
                }
                    break;
                    
                case EV_VECTOR_DOMAIN_PSEL_ID: {
                    int blockDomainPselidCksum = 0;
                    WSFileDomainPSelIdBlockTest *domain_pselid_block = new WSFileDomainPSelIdBlockTest(&blockDomainPselidCksum);
                    vtoc->RetrieveSection (domain_pselid_block, blockOffset);
                    delete domain_pselid_block;
                    serializeInt(objData, blockDomainPselidCksum);
                }
                    break;
                    
                case EV_VECTOR_DOMAIN_DIRECTION_ID: {
                    int blockDomainDiridCksum = 0;
                    WSFileDomainDirIdBlockTest *domain_dirid_block = new WSFileDomainDirIdBlockTest(&blockDomainDiridCksum);
                    vtoc->RetrieveSection (domain_dirid_block, blockOffset);
                    delete domain_dirid_block;
                    serializeInt(objData, blockDomainDiridCksum);
                }
                    break;
                    
                }  // end switch statement
            }                                   
            
            blockOffset += blockSizes[block];
        }

        wsCksum = crc32_calc(objData.data(), 0, objData.size());
    }


    std::vector <std:: string> upfFileNames;

    // Use OpenSSL to generate an AES encrypted file
    int  getCksum(std::string upfFile)
    {
        std::vector<ltx_byte> objData;
        int cksum = 0;

        EVf_FlexFile* flexFile = new EVf_FlexFile(EVf_Native);
        flexFile->SetDirName("testUpfDir"); 
        upfFile.resize(upfFile.rfind("."));
        std::cout << "pattern file to open = " << upfFile << std::endl;
            
        EVf_FlexToc* toc = flexFile->OpenFile(EVf_ReadOnly, upfFile.c_str(), ".upf"); 
        if (toc == NULL) cksum = -1;

        int flagValues = toc->GetValue1();
        bool enableGwids = flagValues & 0x1;
        bool enablePSelIds = (flagValues & 0x2) >> 1;
        bool enableDirIds = (flagValues & 0x4) >> 2;

        int domainGroupCksum = 0;
        DomainGroupDataTest* domain_groups = new DomainGroupDataTest(&domainGroupCksum);
        int section_data_ok = toc->RetrieveSection(domain_groups);
        if (section_data_ok == 0) return cksum;

        delete domain_groups;
        serializeInt(objData, domainGroupCksum);


        int domainCksum =0;
        int numDomains = 0;
        DomainDataTest*  domains = new DomainDataTest(&numDomains, &domainCksum);
        section_data_ok = toc->RetrieveSection(domains);
        delete domains;
        serializeInt(objData, domainCksum);

        for (int domainIndex = 0; domainIndex < numDomains; domainIndex++) {
            // read the contents of each domain

            EVf_FlexToc* domain_toc = toc->RetrieveSubToc(domainIndex);
            if (domain_toc == NULL) break;
	  
            int max_data_ratio = domain_toc->GetValue1();
	  
            // read all the LV_Entry records for this tester type from the file and
            // add them to the list of load varations in the TIPattern object.
	  
            boolean lv_found = FALSE;
            int num_instances = 1;
            int num_found = 0;
  
            for (int data_ratio = 0; data_ratio <= max_data_ratio; data_ratio++) {
                EVf_FlexToc* data_ratio_toc = domain_toc->RetrieveSubToc(data_ratio);
                if (data_ratio_toc == NULL) continue;
	      
                int num_instances = data_ratio_toc->GetValue1();
                for (int instance = 0; instance < num_instances; instance++) {
		  
                    // read the LVEntry record from the file for this load variation
                    int lvEntryCksum =0;
                    LVEntryFileDataTest *lv = new LVEntryFileDataTest(&lvEntryCksum);
                    int read_status = data_ratio_toc->RetrieveSection(lv, instance);
                    delete lv;
                    if (read_status == -1) break;
                    if (read_status == 0)
                        continue;
                    else {

                        serializeInt(objData, lvEntryCksum);

                        // read object data for dataRatio n  pattern
                        EVf_FlexToc* lv_toc = data_ratio_toc->RetrieveSubToc(instance); // get load variation entry toc
                        if (lv_toc == NULL) continue;
                        
                        int contains_pattern_comment = true;
                        
                        // read 	the pin list from the pattern object
                        int patPinsCksum = 0;
                        PinListDataTest* pin_list = new PinListDataTest(&patPinsCksum);
                        section_data_ok = lv_toc->RetrieveSection(pin_list);
                        serializeInt(objData, patPinsCksum);
                        delete pin_list;
                        
                        int wftrefCksum = 0;
                        WFTRefTableDataTest* wftref_data = new WFTRefTableDataTest(&wftrefCksum);
                        section_data_ok = lv_toc->RetrieveSection(wftref_data);
                        if (section_data_ok == -1) continue;
                        delete wftref_data;
                        serializeInt(objData, wftrefCksum);
                        
                        int pinSupportDataCksum =0;
                        PatPinSupportDataTest* pin_support_data = new PatPinSupportDataTest(&pinSupportDataCksum);
                        lv_toc->RetrieveSection(pin_support_data);
                        delete pin_support_data;
                        serializeInt(objData, pinSupportDataCksum);
                        
                        // read the scan subset definitions
                        int scanSubsetDataCksum = 0;
                        ScanSubestDefDataTest* scan_subset_defs = new ScanSubestDefDataTest(&scanSubsetDataCksum);
                        section_data_ok = lv_toc->RetrieveSection(scan_subset_defs);
                        delete scan_subset_defs;
                        if (section_data_ok == -1) continue;
                        serializeInt(objData, scanSubsetDataCksum);
                        
                        int headerIdCksum = 0;
                        HeaderIdsUsedDataTest* shdata = new HeaderIdsUsedDataTest(&headerIdCksum);
                        section_data_ok = lv_toc->RetrieveSection(shdata);
                        delete shdata;
                        if (section_data_ok == -1) continue;
                        serializeInt(objData, headerIdCksum);
                        
                        int pinTypeDataCksum = 0;
                        PatternLVPinTypeDataTest* ptypes = new PatternLVPinTypeDataTest(&pinTypeDataCksum);
                        section_data_ok = lv_toc->RetrieveSection(ptypes);                 // read the pin types info from the file
                        delete ptypes;
                        if (section_data_ok == -1) continue;
                        serializeInt(objData, pinTypeDataCksum);
                        
                        int aliasMapDataCksum = 0;
                        PinAliasMapSupportDataTest* pin_aliasmap_data = new PinAliasMapSupportDataTest(&aliasMapDataCksum);
                        section_data_ok = lv_toc->RetrieveSection(pin_aliasmap_data);
                        delete pin_aliasmap_data;
                        if (section_data_ok == -1) continue;
                        serializeInt(objData, aliasMapDataCksum);
                        
                        
                        // read the pattern CellTable from the file
                        int cellTableCksum = 0;
                        CellTableDataTest* cells = new CellTableDataTest(&cellTableCksum);
                        section_data_ok = lv_toc->RetrieveSection(cells);
                        delete cells;
                        if (section_data_ok == -1) continue;
                        serializeInt(objData, aliasMapDataCksum);
                        
                        if (enableGwids == true) {
                            
                            int gwidDataCksum  = 0;
                            IdGWIDDataTest* gwid_data = new IdGWIDDataTest(&gwidDataCksum);
                            section_data_ok = lv_toc->RetrieveSection(gwid_data);
                            delete gwid_data;
                            if (section_data_ok == -1) continue;
                            serializeInt(objData, gwidDataCksum);
                            
                            int domainGwidDataCksum  = 0;
                            DomainGWIdDataTest* domain_gwid_data = new DomainGWIdDataTest(&domainGwidDataCksum);
                            section_data_ok = lv_toc->RetrieveSection(domain_gwid_data);
                            delete domain_gwid_data;
                            if (section_data_ok == -1 ) continue;
                            serializeInt(objData, domainGwidDataCksum);
                        }
                        
                        if (enablePSelIds == TRUE) {
                            int pselidDataCksum = 0;
                            PSelIdDataTest* pselid_data = new PSelIdDataTest(&pselidDataCksum);
                            section_data_ok = lv_toc->RetrieveSection(pselid_data);
                            delete pselid_data;
                            if (section_data_ok == -1 ) continue;
                            serializeInt(objData, pselidDataCksum);
                            
                            int domainPselIdCksum = 0;
                            DomainPSelIdDataTest* domain_pselid_data = new DomainPSelIdDataTest(&domainPselIdCksum);
                            section_data_ok = lv_toc->RetrieveSection(domain_pselid_data);
                            delete domain_pselid_data;
                            if (section_data_ok == -1 ) continue;
                            serializeInt(objData, domainPselIdCksum);
                        }
                        
                        if (enableDirIds == true) {
                            int dirIdDataCksum = 0;
                            DirIdDataTest* dirid_data = new DirIdDataTest(&dirIdDataCksum);
                            section_data_ok = lv_toc->RetrieveSection(dirid_data);
                            delete dirid_data; 
                            if (section_data_ok == -1 ) continue;
                            serializeInt(objData, dirIdDataCksum);
                            
                            // Read the DomainDirIds used by this pattern object
                            int domainDirIdCksum = 0;
                            DomainDirIdDataTest* domain_dirid_data = new DomainDirIdDataTest(&domainDirIdCksum);
                            section_data_ok = lv_toc->RetrieveSection(domain_dirid_data);
                            delete domain_dirid_data; 
                            if (section_data_ok == -1 ) continue;
                            serializeInt(objData, domainDirIdCksum);
                        }
                        
                        int patRefReqCksum = 0;
                        PatRefReqListDataTest* pat_reqdata = new PatRefReqListDataTest(&patRefReqCksum);
                        section_data_ok = lv_toc->RetrieveSection(pat_reqdata);
                        delete pat_reqdata;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, patRefReqCksum);
                        
                        int vectorIdCksum = 0;
                        VectorIDDataTest* vectorid_data = new VectorIDDataTest(&vectorIdCksum);
                        section_data_ok = lv_toc->RetrieveSection(vectorid_data);
                        delete vectorid_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, vectorIdCksum);
                        
                        int evoXrefCksum = 0;
                        PatternEvoXrefDataTest* evo_xref_data = new PatternEvoXrefDataTest (&evoXrefCksum);
                        section_data_ok = lv_toc->RetrieveSection(evo_xref_data, 1);       // read the pattern evo xref into the LV
                        delete evo_xref_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, evoXrefCksum);
                        
                        int stringDataCksum = 0;
                        StringDataTest *dmsd_pin_list = new StringDataTest(&stringDataCksum);
                        section_data_ok = data_ratio_toc->RetrieveSection (dmsd_pin_list, EVP_SEC_PIN_LIST);
                        delete dmsd_pin_list;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, stringDataCksum);
                        
                        
                        int labelDataCksum = 0;
                        FractionalBusLabelsDataTest* fb_labels_data = new FractionalBusLabelsDataTest (&labelDataCksum);
                        section_data_ok = lv_toc->RetrieveSection(fb_labels_data);           // read the labels table into the LV
                        delete fb_labels_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, labelDataCksum);
                        
                        
                        int microTableCksum = 0;
                        MicroInstrTableDataTest* micro_inst_data = new MicroInstrTableDataTest (&microTableCksum);
                        section_data_ok = lv_toc->RetrieveSection(micro_inst_data);       // read the micro inst table into the LV
                        delete micro_inst_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, microTableCksum);
                        
                        int microRefTableCksum = 0;
                        MicroInstRefTableDataTest* ref_data = new MicroInstRefTableDataTest (&microRefTableCksum);
                        section_data_ok = lv_toc->RetrieveSection(ref_data);              // read the reference table into the LV
                        delete ref_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, microRefTableCksum);
                        
                        int defaulVecDataCksum = 0;
                        DefaultVectorDataTest* local_default_data = new DefaultVectorDataTest(&defaulVecDataCksum);
                        section_data_ok = lv_toc->RetrieveSection(local_default_data);         // read the default vector data
                        delete local_default_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, microRefTableCksum);
                        
                        int backgroundDataCksum = 0;
                        BackgroundDataTest* background_data = new BackgroundDataTest(&backgroundDataCksum);
                        section_data_ok = lv_toc->RetrieveSection(background_data);
                        delete background_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, microRefTableCksum);
                        
                        int defBckDataCksum = 0;
                        DefaultBackgroundDataTest* def_background_data = new DefaultBackgroundDataTest(&defBckDataCksum);
                        section_data_ok = lv_toc->RetrieveSection(def_background_data);
                        delete def_background_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, defBckDataCksum);
                        
                        int memDescCksum = 0;
                        StringDataTest mds_name(&memDescCksum);
                        section_data_ok = lv_toc->RetrieveSection(&mds_name);             // get the name of the memory descriptor
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, memDescCksum);
                        
                        if (contains_pattern_comment) {
                            int commentCksum = 0;
                            StringDataTest *pattern_comment = new StringDataTest(&commentCksum);
                            section_data_ok = lv_toc->RetrieveSection (pattern_comment, EVP_SEC_COMMENT);                      // get the pattern comment
                            if (section_data_ok == -1 ) continue;
                            serializeInt(objData, commentCksum);
                        }
                        
                        int seglookupCksum = 0;
                        EV_SegmentLookupDataTest* segment_lookup_data = new EV_SegmentLookupDataTest(&seglookupCksum);
                        section_data_ok = lv_toc->RetrieveSection(segment_lookup_data);
                        delete segment_lookup_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, seglookupCksum);
                        
                        int pinRefCksum = 0;
                        PinReferenceDataTest* pinref_data = new PinReferenceDataTest(&pinRefCksum);
                        section_data_ok = lv_toc->RetrieveSection(pinref_data);
                        delete pinref_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, pinRefCksum);
                        
                        int syncRefUsageCksum = 0;
                        SyncRefUsagesDataTest* syncref_usages_data = new SyncRefUsagesDataTest(&syncRefUsageCksum);
                        section_data_ok = lv_toc->RetrieveSection(syncref_usages_data);
                        delete syncref_usages_data;
                        if (section_data_ok == -1 ) continue;
                        serializeInt(objData, syncRefUsageCksum);

                        int numWS = 1;
                        int wsDataRatio = data_ratio;
                        if (data_ratio == 0) {
                            // this is the generic PatternLV it can hve multiple dataRatios.
                            numWS = max_data_ratio;
                            wsDataRatio = 1;
                        }
                        else {
                            // instr specific patterns have no dataRatio therefore it is set to 0
                            wsDataRatio = 0;
                        }
                       for (int ws_index = 0; ws_index < numWS; ws_index++, wsDataRatio++) {
                            EVf_FlexToc* ws_toc = lv_toc->RetrieveSubToc(wsDataRatio);
                            if (ws_toc == NULL) continue;
                            int wsCksum = 0;
                            getWSCksum(ws_toc, wsCksum, true);
                            serializeInt(objData, wsCksum);

                        }
                       
                       if (data_ratio == 0) {
                           // read scan work space data if the pattern is a scan pattern, this data is only saved for the generic patternlv (data_ratio = 0)
                           EVf_FlexToc * scan_ws_toc = lv_toc->RetrieveSubToc(EVP_SEC_SCAN_WS);                 // get pattern scan work space entry toc
                           if (scan_ws_toc != NULL) {
                               int scanWsCksum = 0;
                               getWSCksum(scan_ws_toc, scanWsCksum, false);
                               serializeInt(objData, scanWsCksum);
                           }
                       }
                    }
                }
            }
        }

        cksum= crc32_calc(objData.data(), 0, objData.size());

        flexFile->CloseFile();
        delete flexFile;
        

        std::cout << "getting cksum of " << upfFile << std::endl;
        return cksum;
    }

    struct SuiteFixture
    {

        SuiteFixture()
        {
            upfFileNames.push_back("DIGFormats.upf");
            upfFileNames.push_back("GXScanPat_24Chains_48K.upf");
            upfFileNames.push_back("GXScanPat_BlockBoundryCheck.upf");
            upfFileNames.push_back("Pat_Flag_CLoopA_F1.upf");
            upfFileNames.push_back("Pat_Match_CLoop_Dom1.upf");
            upfFileNames.push_back("Pat_Match_Jmp_Dom1.upf");
            upfFileNames.push_back("PatternDataRatio1Micro.upf");
            upfFileNames.push_back("PatternDataRatio2Micro.upf");
    
            boost::system::error_code ec;
            if (bfs::exists("testUpfDir", ec))
                bfs::remove_all("testUpfDir");
            bfs::create_directory("testUpfDir");
            
            using stgcore::FileAPI::CopyFile;
            using stgcore::FileAPI::Flags;
            
            // Copy upf files to encrypted upf file
            for (std::vector<std::string>::iterator viter = upfFileNames.begin(); viter != upfFileNames.end(); ++viter) {
                std::string srcFilePath = "./" + *viter;
                std::string orgFilePath = "./testUpfDir/" + *viter;
                std::string encryptedFilePath = "./testUpfDir/enc" + *viter;
                
                if (bfs::exists(srcFilePath,ec)) {
                    std::cout << "copy orig file " << srcFilePath << " to test dir " << orgFilePath << std::endl;
                    bfs::copy( srcFilePath, orgFilePath);
                }
                
                std::cout << "encrypting pattern file " << orgFilePath << " to " << encryptedFilePath  << std::endl;
                CopyFile(orgFilePath, encryptedFilePath, Flags::Default | Flags::Encrypt);
                std::cout << "Done enctrypting pattern file" << std::endl;
            }

        }
    };
}

BOOST_AUTO_TEST_SUITE(upfEncryptionTest, *boost::unit_test::fixture<SuiteFixture>())

BOOST_AUTO_TEST_CASE(CompareUpfData)
{

    for (std::vector<std::string>::iterator viter = upfFileNames.begin(); viter != upfFileNames.end(); ++viter) {
        std::string orgFile = *viter;
        std::string encryptedFile = "enc" + *viter;
        int origCksum = getCksum(orgFile);
        int encCksum = getCksum(encryptedFile);
        BOOST_TEST_REQUIRE(origCksum==encCksum);
    }
    
}

BOOST_AUTO_TEST_SUITE_END()
