
/*************************************************************************

	Copyright:	(C) LTX 1989-1992. All rights Reserved

	Filename:	PatternFileInterfaces.cxx

	Purpose:
		Classes that are used to Read and Write data from the Flex file

	History:
		6/23/93  	GLT		Created.
		6/11/97         GLT             Modified for new flex file interface
                10/25/99  JT Change back to using the GetName() of Pgid which
                             should get back the name of the pin and not the
                             connection name
	Debug Bits -

***************************************************************************/

#include <stdlib.h>
#include <string.h>
#include <memory.h>
#include <TIPattern.hxx>
#include <TriggerRefId.hxx>
#include <PatternGroup.hxx>
#include <PatternFileInterfaces.hxx>
#include <map>

#if !defined(STAND_ALONE)
#include <Device.hxx>
#include <WFTData.hxx>
#endif // !defined(STAND_ALONE)

#ifdef DO_SEMAPHORE_CHECKS
#define CHECK_SEM tr_check_shm_sem_c CheckSem (__FILE__, __LINE__)
#else
#define CHECK_SEM
#endif



// *************************************************************************
//        DomanGroupData
//	Class to read and write a the DomainGroups data via the flex file.
// *************************************************************************

// write domain group data to the file
DomainGroupData::
DomainGroupData(const ShmStringArray* domain_group_names,
		const IntArray* period_ratios,
		const Int2dArray* domain_group_domain_indexes):
   EVf_Section(EVf_DomainGroupData_ID), 
   DomainGroupNames((ShmStringArray*)domain_group_names),
   DomainGroupPeriodRatios((IntArray*)period_ratios),
   DomainGroupDomainIndexes((Int2dArray*)domain_group_domain_indexes)
   

{
}
    
// read domain group data from the file.
DomainGroupData::
DomainGroupData(ShmStringArray* domain_group_names,
		IntArray* period_ratios,
		Int2dArray* domain_group_domain_indexes):
   EVf_Section(EVf_DomainGroupData_ID), 
   DomainGroupNames(domain_group_names),
   DomainGroupPeriodRatios(period_ratios),
   DomainGroupDomainIndexes(domain_group_domain_indexes)
{
}

DomainGroupData::
~DomainGroupData ()
{
}

int DomainGroupData::
FlexRead()
{
  int bytes_read = 0;
  bool containsDirs = false;
  EVf_Section::FlexRead();		  // read flex file section header

  int num_domain_groups = 0;
  bytes_read += FLReadInt32(num_domain_groups); // read direction id

  if (num_domain_groups > 0) {
      DomainGroupNames->PreSize(num_domain_groups-1);
      DomainGroupPeriodRatios->PreSize(num_domain_groups-1);
      DomainGroupDomainIndexes->PreSize(num_domain_groups-1,0);
  }

  char temp_string[16384] = "";
  char* str_ptr = temp_string;

  // write the number of domain groups
  if (num_domain_groups > 0) {
      for (int index = 0; index < num_domain_groups; index++) {
	  bytes_read += FLReadString (str_ptr, 16384);
	  DomainGroupNames->Submit(index, str_ptr);
	  
	  int num_domain_indexes = 0;
	  bytes_read += FLReadInt32(num_domain_indexes);
	  
	  IntArray& domain_indexes_arr = (*DomainGroupDomainIndexes)[index];
	  domain_indexes_arr.PreSize(num_domain_indexes-1);
	  
	  if (num_domain_indexes  > 0) {
	      int*  domain_indexes  = domain_indexes_arr.GetArray();
	      bytes_read += FLReadInt32Array(domain_indexes, num_domain_indexes);
	  }
      }
      
      int* period_ratios = DomainGroupPeriodRatios->GetArray();
      bytes_read += FLReadInt32Array(period_ratios, num_domain_groups);
  }
  
  return bytes_read;
}

int DomainGroupData::
FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();                                   // write the section header

    int num_domain_groups = DomainGroupPeriodRatios->LargestDefined() +1;

    // write the number of domain groups
    bytes_written += FLWriteInt32(num_domain_groups);
    if (num_domain_groups > 0) {
        for (int index = 0; index < num_domain_groups; index++) {
            const char* domain_group_name = DomainGroupNames->Get(index);
            int domain_group_name_len = strlen(domain_group_name);
            bytes_written += FLWriteInt32(domain_group_name_len);      // write the size of the domain_group_name
            bytes_written += FLWriteInt8Array((int8*)domain_group_name, domain_group_name_len);   
	    
	    IntArray& domain_indexes_arr = (*DomainGroupDomainIndexes)[index];
	    int num_domain_indexes = domain_indexes_arr.LargestDefined() +1;
            bytes_written += FLWriteInt32(num_domain_indexes);
	    if (num_domain_indexes  > 0) {
		int*  domain_indexes  = domain_indexes_arr.GetArray();
		bytes_written += FLWriteInt32Array(domain_indexes, num_domain_indexes);
	    }
	}

	int* period_ratios = DomainGroupPeriodRatios->GetArray();
        bytes_written += FLWriteInt32Array(period_ratios, num_domain_groups);
    }

    return bytes_written;
}

void DomainGroupData::
DebugDump(FILE *, unsigned int) const
{
}

const char* DomainGroupData::
Id() const
{
    return ("DomainGroupData");
}





// *************************************************************************
//        DomanData
//	Class to read and write a the Domains data via the flex file.
// *************************************************************************

// write domain group to the file
DomainData::
DomainData(const ShmStringArray* domain_names,
	   const IntArray* domain_ratios):
    EVf_Section(EVf_DomainData_ID), 
    DomainNames((ShmStringArray*)domain_names),
    DomainRatios((IntArray*)domain_ratios)
	   
{
}

    
// read domain group from the file.
DomainData::
DomainData(ShmStringArray* domain_names,
	   IntArray* domain_ratios):
    EVf_Section(EVf_DomainData_ID), 
    DomainNames(domain_names),
    DomainRatios(domain_ratios)
	   
{
}
    
DomainData::
~DomainData ()
{
}

int DomainData::
FlexRead()
{
  int bytes_read = 0;
  bool containsDirs = false;
  EVf_Section::FlexRead();		  // read flex file section header

  int num_domains = 0;
  bytes_read += FLReadInt32(num_domains);

  DomainNames->PreSize(num_domains);
  DomainRatios->PreSize(num_domains);

  char temp_string[16384] = "";
  char* str_ptr = temp_string;

  // write the number of domains
  if (num_domains > 0) {
      for (int index = 0; index < num_domains; index++) {
	  bytes_read += FLReadString (str_ptr, 16384);
	  DomainNames->Submit(index, str_ptr);
      }
      
      int* domain_ratios = DomainRatios->GetArray();
      bytes_read += FLReadInt32Array(domain_ratios, num_domains);
  }
  
  return bytes_read;
}


int DomainData::
FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();                                   // write the section header

    int num_domains = DomainRatios->LargestDefined() +1;

    // write the number of domains
    bytes_written += FLWriteInt32(num_domains);
    if (num_domains > 0) {
        for (int index = 0; index < num_domains; index++) {
            const char* domain_name = DomainNames->Get(index);
            int domain_name_len = strlen(domain_name);
            bytes_written += FLWriteInt32(domain_name_len);      // write the size of the domain_name
            bytes_written += FLWriteInt8Array((int8*)domain_name, domain_name_len);   
	}

	int* domain_ratios = DomainRatios->GetArray();
        bytes_written += FLWriteInt32Array(domain_ratios, num_domains);
    }

    return bytes_written;
}

void DomainData::
DebugDump(FILE *, unsigned int) const
{
}

const char* DomainData::
Id() const
{
    return ("DomainData");
}


/* ------------------------------------- LVEntryFileData Class functions --------------------------------- */


//****************************************************************************
// LVEntryFileData   : constructor for write 			       
//****************************************************************************

LVEntryFileData::
LVEntryFileData(EV_PatternType pattern_type, 
		int lv_size, int lv_count): 

  EVf_Section(EVf_LVEntryData_ID), 
  pat_type(pattern_type), 
  size(lv_size), 
  count(lv_count),
  translation_count(0)

{
}

//****************************************************************************
//  LVEntryFileData   : constructor for read 				
//****************************************************************************

LVEntryFileData::
LVEntryFileData(): 
  EVf_Section(EVf_LVEntryData_ID),
  translation_count(0)

{
}

//****************************************************************************
//  LVEntryFileData   :  Destructor 					
//****************************************************************************

LVEntryFileData::
~LVEntryFileData()

{
}


//****************************************************************************
//  FlexRead : Read data from the file into the class members		
//****************************************************************************

int LVEntryFileData::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();				// read flex file section header

  int pattype = 0;
  

  bytes_read += FLReadInt32(pattype);	// read the pattern type from the file
  pat_type = EV_PatternType(pattype);

  char* digital_type_name = NULL;
  bytes_read += FLReadStringCB(digital_type_name,0);
  EVP_DigitalId digital_type(digital_type_name);
  pat_type.SetDigitalType(digital_type);
  if (digital_type_name != NULL) {
    delete[] digital_type_name;
    digital_type_name = NULL;
  }
  
  bytes_read += FLReadInt32(size);		// read the load variation size
  bytes_read += FLReadInt32(count);		// read the load variation count
  bytes_read += FLReadInt32(translation_count);  // read the load variation translation_count

  return bytes_read;
}

//*************************************************************************
//  FlexWrite   : Write Data from the class members into the file		
//**************************************************************************

int LVEntryFileData::
FlexWrite()

{

  int bytes_written = 0;
  EVf_Section::FlexWrite();					// write the section header
  
  int type = 0;

  type = (int)pat_type;
  bytes_written += FLWriteInt32(type);		// write the pattern type 
  EVP_DigitalId dig_type = pat_type.GetDigitalType();
  const char* digital_type_name = dig_type.GetName();

  int string_len = strlen(digital_type_name);
  bytes_written += FLWriteInt32(string_len);     // write the size of the string
  bytes_written += FLWriteInt8Array((int8*)digital_type_name, string_len);       // write the load variation name

  bytes_written += FLWriteInt32(size);		// write the load variation size
  bytes_written += FLWriteInt32(count);		// write the load variation count
  bytes_written += FLWriteInt32(translation_count);   // write the load variation translation_count

  // write the PatternMode to the file (to get the same check sum for normal patterns).
  int pattern_modev = 1;
  bytes_written += FLWriteInt32(pattern_modev);
  return bytes_written;
}


//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void LVEntryFileData::
DebugDump (FILE *file, int unsigned indent) const
	
{
}

//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* LVEntryFileData::
Id () const
	
{
    return "LVEntryFileData";
}

// ------------------------------------- StringData Class functions --------------------------------- 

//**************************************************************************
//  StringData   : constructor for write 					
//**************************************************************************

StringData::
StringData(const char *text): EVf_Section(EVf_String_ID), string_newed(FALSE)

{ text_str = (NC_CHAR)text; }

//**************************************************************************
//  StringData   : constructor for read 					
//**************************************************************************

StringData::
StringData(): EVf_Section(EVf_String_ID) , text_str(NULL), string_newed(TRUE)

{ }

//**************************************************************************
//  StringData   :  Destructor 						
//**************************************************************************

StringData::
~StringData()

{ if (string_newed) delete[] text_str; }


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int StringData::
FlexRead()

{
    int bytes_read = 0;
    EVf_Section::FlexRead();				// read flex file section header
    bytes_read += FLReadStringCB(text_str,0);		// read length of the string
    return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file		
//**************************************************************************

int StringData::
FlexWrite()

{
  int bytes_written = 0;
  EVf_Section::FlexWrite();				      // write the section header
  int string_len = 0;
  if (text_str == NULL)
    bytes_written += FLWriteInt32(string_len);      // write the number of wftids
  else
    {
      string_len = strlen(text_str);
      bytes_written += FLWriteInt32(string_len);     // write the size of the string
      bytes_written += FLWriteInt8Array((int8*)text_str, string_len);       // write the load variation name
    }
  
  return bytes_written;
}

//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void StringData::
DebugDump (FILE *file, int unsigned indent) const
	
{
    fprintf (file, "StringData debug dump, text_str = %s, indent = %d\n", EV_NS(text_str), indent);
    fprintf (file, "\n");
}

//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* StringData::
Id () const
	
{
    return "StringData";
}


// ------------------------------------- DefaultVectorData Class functions --------------------------------- 

//**************************************************************************
//  DefaultVectorData   : constructor for write 				
//**************************************************************************

DefaultVectorData::
DefaultVectorData(int use_default_vec, const char* vec_string, const char* wftref, const char* header): 
    
  EVf_Section(EVf_LVDefaultVector_ID), 
  vector_string((NC_CHAR)vec_string), 
  wftref_name((NC_CHAR)wftref),
  header_name((NC_CHAR)header), 
  strings_newed(FALSE), 
  use_default(use_default_vec)

{

}

//**************************************************************************
//  DefaultVectorData   : constructor for read 				
//**************************************************************************

DefaultVectorData::
DefaultVectorData():
    
  EVf_Section(EVf_LVDefaultVector_ID), 
  vector_string(NULL), 
  wftref_name(NULL),
  header_name(NULL), 
  strings_newed(TRUE), 
  use_default(FALSE)

{

}

//**************************************************************************
//  DefaultVectorData   :  Destructor 					
//**************************************************************************

DefaultVectorData::
~DefaultVectorData()

{
  if (strings_newed)
    {
      delete[] vector_string;
      delete[] wftref_name;
      delete[] header_name;
    }
}


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int DefaultVectorData::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();				// read flex file section header
  use_default = EVf_Section::GetValue1();
  if (!use_default) return TRUE;

  if( vector_string ) delete[] vector_string;  vector_string = NULL;
  bytes_read += FLReadStringCB (vector_string,0);	        // read the name of load variation
  if( header_name )   delete[] header_name;    header_name   = NULL;
  bytes_read += FLReadStringCB (header_name,0);		// read the name of header_name
  bytes_read += FLReadStringCB (wftref_name,0);		// read the name of wftref

  return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file		
//**************************************************************************

int DefaultVectorData::
FlexWrite()

{
  int bytes_written = 0;
    
  EVf_Section::SetValue1 (use_default);
  EVf_Section::FlexWrite();				 // write the section header
  if (!use_default) return (int)TRUE;

  int name_len = strlen(vector_string);
  bytes_written += FLWriteInt32(name_len);     // write the size of the string
  bytes_written += FLWriteInt8Array((int8*)vector_string, name_len);	 // write the vector_string

  name_len = strlen(header_name);
  bytes_written += FLWriteInt32(name_len);     // write the size of the string
  bytes_written += FLWriteInt8Array((int8*)header_name, name_len);      // write the header_name

  name_len = strlen(wftref_name);
  bytes_written += FLWriteInt32(name_len);     // write the size of the string
  bytes_written += FLWriteInt8Array( (int8*)wftref_name, name_len);      // write the wftref_name
  return bytes_written;
}


//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void DefaultVectorData::
DebugDump (FILE *file, int unsigned indent) const
	
{
    fprintf (file, "DefaultVectorData debug dump, vector_string = %s, header = %s, wftref = %s , indent = %d\n", 
	     EV_NS(vector_string), EV_NS(header_name), EV_NS(wftref_name), indent);
    fprintf (file, "\n");
}

//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* DefaultVectorData::
Id () const
	
{
    return "DefaultVectorData";
}


#if !defined(PATTERN_READER)

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Class: PatPinSupportData
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

//------------------------------------------------------------------------
// Constructor used for writing data to the binary file.
//------------------------------------------------------------------------
PatPinSupportData::
PatPinSupportData(const EVP_PinSupportData* pin_support_data) :
    EVf_Section(EVf_PinSupportData_ID),
    PinSupportDataPtr((EVP_PinSupportData*)pin_support_data)
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Constructor used for reading the data from the binary file.
//------------------------------------------------------------------------
PatPinSupportData::
PatPinSupportData(EVP_PinSupportData* pin_support_data) :
    EVf_Section(EVf_PinSupportData_ID),
    PinSupportDataPtr(pin_support_data)
{
    // Intentionally left blank
}
 
//------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------
PatPinSupportData::
~PatPinSupportData()
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Reads the data from the binary file into the PinSupportData object
// (passed in via the constructor).
// Returns number of bytes read (0 if an error occured).
//------------------------------------------------------------------------
int PatPinSupportData::
FlexRead()
{
    int bytes_read = 0;
    if (PinSupportDataPtr != NULL) {
        int strLen = 0;
        int bufLen = 0;
        char* str_ptr = NULL;
        EVf_Section::FlexRead();  // read the section header
        // Step 1: Read the PinList information
        bufLen = FLReadStringCB (str_ptr, strLen);
        bytes_read += bufLen;
        if (bufLen > strLen)
            strLen = bufLen;
        PinSupportDataPtr->SetDefaultPinList(str_ptr);

        // Step 2: Read the SubsetPins information
        int num_subset_pins = 0;
        bytes_read += FLReadInt32(num_subset_pins);  // read number of SubsetPins
        for (int index = 0; index < num_subset_pins; index++) {
            // Step 2.1: Read the SubsetPins.Name
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinSupportDataPtr->SetSubsetPinName(index, str_ptr);
            // Step 2.2: Read the SubsetPins.Pins
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinSupportDataPtr->SetSubsetPinPins(index, str_ptr);
        }

        // Step 3: Read the PinUsage information
        int num_pin_usages = 0;
        bytes_read += FLReadInt32(num_pin_usages);  // read number of PinUsage
        for (int index = 0; index < num_pin_usages; index++) {
            // Step 3.1: Read PinUsage.DigitalType
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinSupportDataPtr->SetPinUsageDigitalType(index, str_ptr);
            // Step 3.2: Read PinUsage.Pins
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinSupportDataPtr->SetPinUsagePins(index, str_ptr);
            // Step 3.3: Read PinUsage.Attribute for compatibilty with U5.1.X, ignore the value read.
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;

        }

        // Step 4: Read the Bus information
        int num_bus_usages = 0;
        bytes_read += FLReadInt32(num_bus_usages);  // read number of Bus
        for (int index = 0; index < num_bus_usages; index++) {
            // Step 4.1: Read Bus.Name
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinSupportDataPtr->SetBusName(index, str_ptr);
            // Step 4.2: Read Bus.Pins
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinSupportDataPtr->SetBusPins(index, str_ptr);
            // Step 4.2: Read Bus.Radix
            int bus_radix = 0;
            bytes_read += FLReadInt32(bus_radix);
            PinSupportDataPtr->SetBusRadix(index, bus_radix);
        }

        // Step 5: Read the DataRatio information
        int num_ratio_usages = 0;
        bytes_read += FLReadInt32(num_ratio_usages);  // read number of DataRatio
        for (int index = 0; index < num_ratio_usages; index++) {
            // Step 5.1: Read DataRatio.Value
            int ratio_value = 0;
            bytes_read += FLReadInt32(ratio_value);
            PinSupportDataPtr->SetDataRatioValue(index, ratio_value);
            // Step 5.2: Read DataRatio.Pins
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinSupportDataPtr->SetDataRatioPins(index, str_ptr);
        }
        delete[] str_ptr;
    }
    return (bytes_read);
}

//------------------------------------------------------------------------
// Writes the data from the PinSupportData object (passed in via the
// constructor) to the binary file.
// Returns the number of bytes that were written. (0 if an error occured).
//------------------------------------------------------------------------
int PatPinSupportData::
FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();  // write the section header
    if (PinSupportDataPtr != NULL) {
        // Step 1: Write the PinList information
        const char* pin_list = PinSupportDataPtr->GetDefaultPinList();
        int pin_list_length = (pin_list != NULL) ? strlen(pin_list) : 0;
        bytes_written += FLWriteInt32(pin_list_length);  // write the size of the string
        bytes_written += FLWriteInt8Array((int8*)pin_list, pin_list_length);  // write the string

        // Step 2: Write the SubsetPins information
        int num_subset_pins = PinSupportDataPtr->GetNumSubsetPins();
        bytes_written += FLWriteInt32(num_subset_pins);  // write the size of the SubsetPins
        for (int index = 0; index < num_subset_pins; index++) {
            // Step 2.1: Write the SubsetPins.Name
            const char* subset_pin_name = PinSupportDataPtr->GetSubsetPinName(index);
            int subset_pin_name_len = (subset_pin_name != NULL) ? strlen(subset_pin_name) : 0;
            bytes_written += FLWriteInt32(subset_pin_name_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)subset_pin_name, subset_pin_name_len);  // write the string
            // Step 2.2: Write the SubsetPins.Pins
            const char* subset_pin_pins = PinSupportDataPtr->GetSubsetPinPins(index);
            int subset_pin_pins_len = (subset_pin_pins != NULL) ? strlen(subset_pin_pins) : 0;
            bytes_written += FLWriteInt32(subset_pin_pins_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)subset_pin_pins, subset_pin_pins_len);  // write the string
        }

        // Step 3: Write the PinUsage information
        int num_pin_usages = PinSupportDataPtr->GetNumPinUsages();
        bytes_written += FLWriteInt32(num_pin_usages);  // write the size of the PinUsage
        for (int index = 0; index < num_pin_usages; index++) {
            // Step 3.1: Write PinUsage.DigitalType
            const char* digital_type = PinSupportDataPtr->GetPinUsageDigitalType(index);
            int digital_type_len = (digital_type != NULL) ? strlen(digital_type) : 0;
            bytes_written += FLWriteInt32(digital_type_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)digital_type, digital_type_len);  // write the string
            // Step 3.2: Write PinUsage.Pins
            const char* pin_usage_pins = PinSupportDataPtr->GetPinUsagePins(index);
            int pin_usage_pins_len = (pin_usage_pins != NULL) ? strlen(pin_usage_pins) : 0;
            bytes_written += FLWriteInt32(pin_usage_pins_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)pin_usage_pins, pin_usage_pins_len);  // write the string
	    // write empty string for PinUsage Attr for compatibility with U5.1.X
            const char* pin_usage_attr = NULL;
            int pin_usage_attr_len = 0;
            bytes_written += FLWriteInt32(pin_usage_attr_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)pin_usage_attr, pin_usage_attr_len);  // write the string

        }

        // Step 4: Write the Bus information
        int num_bus_usages = PinSupportDataPtr->GetNumBuses();
        bytes_written += FLWriteInt32(num_bus_usages);  // write the size of the Bus
        for (int index = 0; index < num_bus_usages; index++) {
            // Step 4.1: Write Bus.Name
            const char* bus_name = PinSupportDataPtr->GetBusName(index);
            int bus_name_len = (bus_name != NULL) ? strlen(bus_name) : 0;
            bytes_written += FLWriteInt32(bus_name_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)bus_name, bus_name_len);  // write the string
            // Step 4.2: Write Bus.Pins
            const char* bus_pins = PinSupportDataPtr->GetBusPins(index);
            int bus_pins_len = (bus_pins != NULL) ? strlen(bus_pins) : 0;
            bytes_written += FLWriteInt32(bus_pins_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)bus_pins, bus_pins_len);  // write the string
            // Step 4.2: Write Bus.Radix
            int bus_radix = PinSupportDataPtr->GetBusRadix(index);
            bytes_written += FLWriteInt32(bus_radix);
        }

        // Step 5: Write the DataRatio information
        int num_ratio_usages = PinSupportDataPtr->GetNumDataRatios();
        bytes_written += FLWriteInt32(num_ratio_usages);  // write the size of the DataRatio
        for (int index = 0; index < num_ratio_usages; index++) {
            // Step 5.1: Write DataRatio.Value
            int ratio_value = PinSupportDataPtr->GetDataRatioValue(index);
            bytes_written += FLWriteInt32(ratio_value);  // write the ratio
            // Step 5.2: Write DataRatio.Pins
            const char* ratio_pins = PinSupportDataPtr->GetDataRatioPins(index);
            int ratio_pins_len = (ratio_pins != NULL) ? strlen(ratio_pins) : 0;
            bytes_written += FLWriteInt32(ratio_pins_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)ratio_pins, ratio_pins_len);  // write the string
        }
    }
    return (bytes_written);
}

//------------------------------------------------------------------------
// Displays the contens of the object.
//------------------------------------------------------------------------
void PatPinSupportData::
DebugDump(FILE *file, unsigned int indent) const
{
    // Not yet implmeneted
}

//------------------------------------------------------------------------
// Returns a string which contains the name of the object.
//------------------------------------------------------------------------
const char* PatPinSupportData::
Id() const
{
    return ("PatPinSupportData");
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Class: PinAliasMapSupportData
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

//------------------------------------------------------------------------
// Constructor used for writing data to the binary file.
//------------------------------------------------------------------------
PinAliasMapSupportData::
PinAliasMapSupportData(const EVP_PinAliasMapSupportData* pin_aliasmap_support_data) :
    EVf_Section(EVf_PinAliasMapSupportData_ID),
    PinAliasMapDataPtr((EVP_PinAliasMapSupportData*)pin_aliasmap_support_data),
    ErrorObj(NULL),
    AliasMapStatus(true)
    
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Constructor used for reading the data from the binary file.
//------------------------------------------------------------------------
PinAliasMapSupportData::
PinAliasMapSupportData(EVP_PinAliasMapSupportData* pin_aliasmap_support_data, PatternErrorObject* errorobj) :
    EVf_Section(EVf_PinAliasMapSupportData_ID),
    PinAliasMapDataPtr(pin_aliasmap_support_data),
    ErrorObj(errorobj),
    AliasMapStatus(true)
{
    // Intentionally left blank
}
 
//------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------
PinAliasMapSupportData::
~PinAliasMapSupportData()
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Reads the data from the binary file into the PinAliasMapSupportData object
// (passed in via the constructor).
// Returns number of bytes read (0 if an error occured).
//------------------------------------------------------------------------
int PinAliasMapSupportData::
FlexRead()
{
    int bytes_read = 0;
    if (PinAliasMapDataPtr != NULL) {
        int strLen = 0;
        int bufLen = 0;
        char* str_ptr = NULL;
        EVf_Section::FlexRead();  // read the section header

	// Step 1: Read the Default Alias Map name
        bufLen = FLReadStringCB (str_ptr, strLen);
        bytes_read += bufLen;
        if (bufLen > strLen)
            strLen = bufLen;
	PinAliasMapDataPtr->SetDefaultAliasMapName(str_ptr);

        // Step 2: Read the PinAliasMap information
        int num_pin_aliasmaps = 0;
        bytes_read += FLReadInt32(num_pin_aliasmaps);  // read number of PinAliasMap
        for (int index = 0; index < num_pin_aliasmaps; index++) {
            // Step 2.1: Read the PinAliasMap.Name
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinAliasMapDataPtr->SetPinAliasMapName(index, str_ptr);
            // Step 2.2: Read the PinAliasMap.Pins
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinAliasMapDataPtr->SetPinAliasMapPins(index, str_ptr);
        }

	// Step 3: Read the AliasMap contents and verify they are the same as when the pattern
	//         was compiled. If they are not give the user an error for each AliasMap that
	//         is mismatched.
	int num_alias_maps = 0;
        bytes_read += FLReadInt32(num_alias_maps);  // read number of PinAliasMap
	for (int alias_map_index = 0; alias_map_index < num_alias_maps; alias_map_index++) {
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
	    UNO_AliasMap* aliasMap =   (UNO_AliasMap *)TR_FindSymbol(str_ptr, EV_ALIAS_MAP);
	    if (aliasMap == NULL) {
		// error, the aliasMap is no longer in the program.
		if (ErrorObj) {
		    ErrorObj->SetErrorData(str_ptr);
		    ErrorObj->SetErrorType(EVP_AliasMapEntryMissing);
		    ErrorObj->DisplayErrorMsg(0);
		}
		AliasMapStatus = false;
		continue;
	    }
	    
	    ByteVector* obj_data = aliasMap->Serialize();
	    int obj_data_size = (obj_data) ? obj_data->size() : 0;
	    if (obj_data_size == 0) continue;

	    int8* obj_data_bytes = (int8*)&((*obj_data)[0]);
	    int file_data_size = 0;
	    bytes_read += FLReadInt32(file_data_size);  // read number of PinAliasMap
	    VByteArray file_data;
	    file_data.PreSize(file_data_size);
	    
	    int8* file_data_bytes = file_data.GetArray();
	    bytes_read += FLReadInt8Array(file_data_bytes, file_data_size);

	    if (file_data_size != obj_data_size || memcmp(file_data_bytes, obj_data_bytes, file_data_size) != 0) {
		// error the alias map conents do not match
		if (ErrorObj) {
		    ErrorObj->SetErrorData(str_ptr);
		    ErrorObj->SetErrorType(EVP_AliasMapEntryMismatch);
		    ErrorObj->DisplayErrorMsg(0);
		}
		AliasMapStatus = false;
	    }
	    delete obj_data;
	}
        delete[] str_ptr;
    }
    return (bytes_read);
}

//------------------------------------------------------------------------
// Writes the data from the PinAliasMapSupportData object (passed in via the
// constructor) to the binary file.
// Returns the number of bytes that were written. (0 if an error occured).
//------------------------------------------------------------------------
int PinAliasMapSupportData::
FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();  // write the section header
    if (PinAliasMapDataPtr != NULL) {
	// Step 1: Write the Default AliasMap name
	const char* default_alias_map_name = PinAliasMapDataPtr->GetDefaultAliasMapName();
	int default_alias_map_name_len = (default_alias_map_name) ? strlen(default_alias_map_name) : 0;
	bytes_written += FLWriteInt32(default_alias_map_name_len);  // write the size of the string
	bytes_written += FLWriteInt8Array((int8*)default_alias_map_name, default_alias_map_name_len);  // write the string

        // Step 2: Write the PerPinAliasMap information
        int num_pin_aliasmaps = PinAliasMapDataPtr->GetNumPinAliasMapRecords();
        bytes_written += FLWriteInt32(num_pin_aliasmaps);  // write the size of the PinAliasMap
        for (int index = 0; index < num_pin_aliasmaps; index++) {
            // Step 1.1: Write the PinAliasMap.Name
            const char* alias_map_name = PinAliasMapDataPtr->GetPinAliasMapName(index);
            int alias_map_name_len = (alias_map_name != NULL) ? strlen(alias_map_name) : 0;
            bytes_written += FLWriteInt32(alias_map_name_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)alias_map_name, alias_map_name_len);  // write the string
            // Step 1.2: Write the PinAliasMap.Pins
            const char* alias_map_pins = PinAliasMapDataPtr->GetPinAliasMapPins(index);
            int alias_map_pins_len = (alias_map_pins != NULL) ? strlen(alias_map_pins) : 0;
            bytes_written += FLWriteInt32(alias_map_pins_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)alias_map_pins, alias_map_pins_len);  // write the string
        }

	//Step 3: Write the AliasMap data contents for each alias map used 
	PerPinAliasMap PerPinAliasMapObj = PinAliasMapDataPtr->GetPerPinAliasMap();
	int num_alias_maps = PerPinAliasMapObj.GetNumAliasMaps();
	bytes_written += FLWriteInt32(num_alias_maps);  // write number of alias maps used.
	for (int alias_map_index = 0; alias_map_index < num_alias_maps; alias_map_index++) {
	    const UNO_AliasMap* alias_map = PerPinAliasMapObj.GetAliasMapByIndex(alias_map_index);
	    if (alias_map == NULL) continue;  
	    const char * alias_map_name = alias_map->GetName();
	    int alias_map_name_len = (alias_map_name) ? strlen(alias_map_name) : 0;

	    // Step 3.1: write the name of the alias map
            bytes_written += FLWriteInt32(alias_map_name_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)alias_map_name, alias_map_name_len);  // write the string

	    // get the contents for this alias map object and write it out to the file
	    ByteVector* data = alias_map->Serialize();
	    int data_size = (data) ? data->size() : 0;
	    int8* byte_data = (int8*)&((*data)[0]);
	    // Step 3.2: Write the AliasMap contents
            bytes_written += FLWriteInt32(data_size);  // write the size of the alias map data
            bytes_written += FLWriteInt8Array((int8*)byte_data, data_size);  // write the alias map data
            if (data != NULL) { delete data; data = NULL; }
	}
    }
    return (bytes_written);
}

//------------------------------------------------------------------------
// Displays the contens of the object.
//------------------------------------------------------------------------
void PinAliasMapSupportData::
DebugDump(FILE *file, unsigned int indent) const
{
    // Not yet implmeneted
}

//------------------------------------------------------------------------
// Returns a string which contains the name of the object.
//------------------------------------------------------------------------
const char* PinAliasMapSupportData::
Id() const
{
    return ("PinAliasMapSupportData");
}



//==========================================================================
// This class is used to read and write the DMSD PinReference data to the 
// .epf file It is used for the Fusion tester.  
//==========================================================================

//------------------------------------------------------------------------
// Constructor used for writing data to the .epf file.
//------------------------------------------------------------------------
PinReferenceData::
PinReferenceData(const IntArray* refids, 
                  const IntArray* reftypes, 
                  const IntArray* refpins, 
                  const ShmStringArray* refpinstring):
    EVf_Section(EVf_PinReferenceData_ID),
    RefIds ((IntArray*)refids),
    RefTypes ((IntArray*)reftypes),
    RefPins((IntArray*)refpins),
    RefPinStringArray((ShmStringArray*)refpinstring),
    ErrorFound(FALSE),
    ErrorMessages(NULL)
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Constructor used for reading the data from the .epf file.
//------------------------------------------------------------------------
PinReferenceData::
PinReferenceData(IntArray* refids, 
                  IntArray* reftypes, 
                  IntArray* refpins,
                  ShmStringArray* refpinstring,
                  CharPtrArray* errors):
    EVf_Section(EVf_PinReferenceData_ID),
    RefIds (refids),
    RefTypes (reftypes),
    RefPins(refpins),
    RefPinStringArray(refpinstring),
    ErrorFound(FALSE),
    ErrorMessages(errors)
{
    // Intentionally left blank
}


//------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------
PinReferenceData::
~PinReferenceData() 
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Reads the data from the .epf file into the PatternLV object arrays
// (passed in via the constructor).  Returns number of bytes read (0 if 
// an error occured).
//------------------------------------------------------------------------
int PinReferenceData::
FlexRead() 
{
    int bytes_read = 0;

#if !defined(STAND_ALONE)

    EVf_Section::FlexRead();                                    // write the section header

    int num_refids = 0;
    EV_String error_msg;

    // write the name of the alias map object.
    bytes_read += FLReadInt32(num_refids);
    if (num_refids > 0) {
        RefIds->PreSize(num_refids);
        RefTypes->PreSize(num_refids);
        RefPins->PreSize(num_refids);
        RefPinStringArray->PreSize(num_refids);
      
        int* refids = RefIds->GetArray();
        int* refpins = RefPins->GetArray();
        int* reftypes = RefTypes->GetArray();

        int strLen = 0;
        int bufLen = 0;
	char* str_ptr = NULL;
      
        for (int index = 0; index < num_refids; index++) {
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinReferenceId pinrefid(str_ptr);
            int pin_ref_name_len = strlen(str_ptr);
            refids[index] = (int)pinrefid;

            int is_pgid = FALSE;
            bytes_read += FLReadInt32(is_pgid);      // read is pgid flag

            if (is_pgid) {
                bufLen = FLReadStringCB (str_ptr, strLen);
                bytes_read += bufLen;
                if (bufLen > strLen)
                    strLen = bufLen;
                RefPinStringArray->Submit(index, str_ptr);
                EVO_PinGroup *anon_group = new(BASE_SHMINFO) EVO_PinGroup ();
                EVO_PinGroupExpr *ee = anon_group -> GetExpr ();
                ee -> FixType (EXPR_PIN);
                boolean status_ok = ee -> Change (str_ptr);
                if (status_ok == FALSE) {
                    int pingroup_len = strlen(str_ptr);
                    char* error_msgd = new char[pingroup_len + pin_ref_name_len + sizeof("%s, PinGroup : '%s' is not a valid Pin/PinGroup.")];
                    sprintf(error_msgd, "%s, PinGroup : '%s' is not a valid Pin/PinGroup.", pinrefid.GetName(), str_ptr);
                    if (ErrorMessages != NULL)
                        (*ErrorMessages)[index] = error_msgd;
                    ErrorFound = TRUE;
                }

                EV_Pgid anon_pgid = anon_group -> GetGroupID ();
                refpins[index] = (int)anon_pgid;
            }
            else {
                bufLen = FLReadStringCB (str_ptr, strLen);
                bytes_read += bufLen;
                if (bufLen > strLen)
                    strLen = bufLen;
                RefPinStringArray->Submit(index, str_ptr);
                bytes_read += strLen;
                if (strLen > 0) {
                    EV_Pgid pgid = EV_Pgid::NameToPin(str_ptr);
                    if (pgid.Valid() == FALSE) {
                        int pingroup_len = strlen(str_ptr);
                        char* error_msgd = new char[pingroup_len + pin_ref_name_len + sizeof("%s, Pin : '%s' is not a valid Pin")];
                        sprintf(error_msgd, "%s, Pin : '%s' is not a valid Pin.", pinrefid.GetName(), str_ptr);
                        if (ErrorMessages != NULL)
                            (*ErrorMessages)[index] = error_msgd;
                        ErrorFound = TRUE;
                    }
                    refpins[index] = (int)pgid;
                }
                else
                    refpins[index] = -1;
            }
        }
        delete[] str_ptr;

        bytes_read += FLReadInt32Array(reftypes, num_refids);
    }
#endif //!defined (STAND_ALONE)
    return bytes_read;
}

//------------------------------------------------------------------------
// Writes the data in the PatternLV PinReference arrays (passed in via the 
// constructor) to the .epf file. Returns the number of bytes that were 
// written. (0 if an error occured).
//------------------------------------------------------------------------
int PinReferenceData::
FlexWrite() 
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();                                   // write the section header

    int num_refids = RefIds->LargestDefined() +1;

    // write the name of the alias map object.
    bytes_written += FLWriteInt32(num_refids);
    if (num_refids > 0) {
        int* refids = RefIds->GetArray();
        int* refpins = RefPins->GetArray();
        for (int index = 0; index < num_refids; index++) {
            PinReferenceId refid(refids[index]);
            const char* refname = refid.GetName();
            int refname_len = strlen(refname);
            bytes_written += FLWriteInt32(refname_len);      // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)refname, refname_len);             // write the name of the triggerref

            EV_Pgid pins(refpins[index]);
            bytes_written += FLWriteInt32(pins.IsGroup() ? TRUE : FALSE);      // write TRUE if pgid, FALSE if pin.
            const char* refpinstring = RefPinStringArray->Get(index);
            int refpinstring_len = strlen(refpinstring);
            bytes_written += FLWriteInt32(refpinstring_len);      // write the size of the pin string
            bytes_written += FLWriteInt8Array((int8*)refpinstring, refpinstring_len);           // write the name of the triggerref
        }

        int* reftypes = RefTypes->GetArray();
        bytes_written += FLWriteInt32Array(reftypes, num_refids);
    }

    return bytes_written;
}


//------------------------------------------------------------------------
// Displays the contents of the object.
//------------------------------------------------------------------------
void PinReferenceData::
DebugDump(FILE *, unsigned int) const 
{
    // Not implemented yet
}

//------------------------------------------------------------------------
// Returns a string which contains the name of the object.
//------------------------------------------------------------------------
const char* PinReferenceData::
Id() const 
  
{
  return NULL;
}



// ------------------------------------- HeaderIdsUsedData Class functions --------------------------------- 


//**************************************************************************
//  HeaderIdsUsedData   : constructor for write 				
//**************************************************************************
HeaderIdsUsedData::
HeaderIdsUsedData(const PatternLV* patlv, const EV_HeaderIdArray* headerids):

  EVf_Section(EVf_SegSigHeadersUseds_ID), 
  PatLV((PatternLV*)patlv),
  HeaderIds((EV_HeaderIdArray*)headerids),
  PinSupportData(NULL),
  ErrorMessage(NULL),
  PatternGroup(NULL)

{
}

//**************************************************************************
//  HeaderIdsUsedData   : constructor for read
//**************************************************************************
HeaderIdsUsedData::
HeaderIdsUsedData(const PatternLV* patlv, 
		  EV_HeaderIdArray* local_to_global, 
		  EVP_PinSupportData* pin_support_data,
		  EVP_PatternGroup* pg):

  EVf_Section(EVf_SegSigHeadersUseds_ID), 
  PatLV((PatternLV*)patlv),
  HeaderIds(local_to_global),
  PinSupportData(pin_support_data),
  ErrorMessage(NULL),
  PatternGroup(pg)
{
}

//**************************************************************************
//  HeaderIdsUsedData   : destructor
//**************************************************************************
HeaderIdsUsedData::
~HeaderIdsUsedData ()
{
  delete[] ErrorMessage;
}

//**************************************************************************
//  HeaderIdsUsedData   : read signal header ids from the .efp file
//**************************************************************************
int HeaderIdsUsedData::
FlexRead()
{
  int bytes_read = 0;
#if !defined(STAND_ALONE) 

  EVf_Section::FlexRead();				// read flex file section header
  int num_signal_headers = 0;
  int DoNotSaveToEva = GetValue1();
  bytes_read += FLReadInt32(num_signal_headers);	// read the size of name array
  
  Byte2dArray* Separators = PinSupportData->GetHeaderSeparators();
  Separators->PreSize(num_signal_headers);

  char syncref_name[256] = "";
  for (int index = 0; index < num_signal_headers; index++)
    {
      
      int local_id = -1;
      bytes_read += FLReadInt32(local_id);	// read the size of name array

      int num_recs = 0;
      bytes_read += FLReadInt32(num_recs);
      

      ByteArray& header_separators = (*Separators)[local_id];

      header_separators.PreSize(num_recs);
      int8* separators = header_separators.GetArray();
      bytes_read += FLReadInt8Array((int8*)separators, num_recs);

      //check for  existing SignalHeader
      EV_HeaderId headerid = PatLV->GetSignalHeadersId(local_id);
      EVO_SignalHeader* sh = headerid.GetHeader();
      (*HeaderIds)[local_id] = headerid;

      int num_signals = sh->GetNumSignals();
      if (num_signals == num_recs) {
	  // update the separators for this signalheader;
	  for (int rec_index = 0; rec_index < num_recs; rec_index++) {
	      if (separators[rec_index] == 0)
		  sh->RemoveSeparatorI(rec_index);
	      else
		  sh->InsertSeparatorI(rec_index);
	  }
      }

      // local_id == 0 is the DefaultSignalHeader which is where the syncref names are stored.
      if (local_id == 0) {
	  // read the syncref names
	  int num_syncrefs = 0;
	  bytes_read += FLReadInt32(num_syncrefs);

	  for (int srec_index = 0; srec_index < num_syncrefs; srec_index++) {
	      char* syncref_name_ptr;
	      bytes_read += FLReadStringCB (syncref_name_ptr,0);
	      PatLV->AddTriggerRef(syncref_name_ptr);
	      delete[] syncref_name_ptr;
	  }
      }

      
      if (PatternGroup != NULL && sh != NULL)
	PatternGroup->AddHeader(*sh);

      PinSupportData->UpdateSeparators(sh);

    }

#endif // !defined(STAND_ALONE) 
  

  return bytes_read;
}

//**************************************************************************
//  HeaderIdsUsedData   : write the signal headers ids to the .epf file.
//**************************************************************************
int HeaderIdsUsedData::
FlexWrite()
{

    int bytes_written = 0;
    
    int num_headers = 0;
    int DoNotSaveToEva  = FALSE;
    num_headers = HeaderIds->LargestDefined() +1;
    
    EV_HeaderId* headerids = HeaderIds->GetArray();
    
    // count the number of valid signal headerids in the list
    int num_valid_headerids = 0;
    int header_index = 0;
    for (header_index = 0; header_index < num_headers; header_index++) {
	EV_HeaderId headerid = headerids[header_index];
	if (headerid.Valid())
	    {
		num_valid_headerids++;
		EVO_SignalHeader* sh = headerid.GetHeader();
		if (sh)
		    DoNotSaveToEva = (sh->SaveToEVA() == FALSE);
	    }
    }
    
    SetValue1(DoNotSaveToEva);
    EVf_Section::FlexWrite();					            // write the section header
    
    // write the number of headers that are used by this pattern.
    bytes_written += FLWriteInt32(num_valid_headerids); 
    
    for (header_index = 0; header_index < num_headers; header_index++) {
	EV_HeaderId headerid = headerids[header_index];
	if (headerid.Valid())  {
	    EVO_SignalHeader* header = headerid.GetHeader();

	    int num_headers = PatLV->GetNumSignalHeadersDefined();
	    int lheaderid = 0;
	    int found = false;
	    for (lheaderid = 0; lheaderid < num_headers && found == false; lheaderid++) {
		EV_HeaderId sheaderid = PatLV->GetSignalHeadersId(lheaderid);
		if (sheaderid == headerid) {
		    found = true;
		    break;
		}
	    }
	    if (found == false) continue;

	    bytes_written += FLWriteInt32(lheaderid); 
	    
	    // create the array of separators for this SignalHeader
	    int num_recs = header->GetNumSignals();
	    bytes_written += FLWriteInt32(num_recs);
	    int8 separators[num_recs];
	    for (int rec_index = 0; rec_index < num_recs; rec_index++) {
		BaseSignalHeaderRec* shrec = header->GetSignalHeaderRec(rec_index);
		bool separator = false;
		if (shrec != NULL) 
		    separator = shrec->ContainsSeparator();
		separators[rec_index] = separator;
	    }

	    bytes_written += FLWriteInt8Array(separators, num_recs);

	    // The default SignalHeader is stored in localid = 0
	    if (lheaderid == 0) {
		// write out the syncref names if there are any
		int num_syncrefs = PatLV->GetNumTriggerRefs();
		bytes_written += FLWriteInt32(num_syncrefs);

		for (int srec_index = 0; srec_index < num_syncrefs; srec_index++) {
		    const char* syncref = PatLV->GetTriggerRefName(srec_index);

		    int syncref_name_len = 0;
		    if (syncref != NULL)
			syncref_name_len = strlen(syncref);
		    
		    // write the name of the syncref
		    bytes_written += FLWriteInt32(syncref_name_len); 
		    if (syncref_name_len > 0)
			bytes_written += FLWriteInt8Array((int8*)syncref, syncref_name_len);
		}
	    }
	}
    }

return bytes_written;
}


//**************************************************************************
//  HeaderIdsUsedData   : Dump object data			
//**************************************************************************
void HeaderIdsUsedData::
DebugDump(FILE *, unsigned int) const
{
}


//**************************************************************************
//  HeaderIdsUsedData   : return class name string
//**************************************************************************
const char* HeaderIdsUsedData::
Id() const
{
  return "HeaderIdsUsedData";
}



// -----------------------------------------------------------------------------------------------------------

    /**************************************************************************
    ScanSubestDefData
    
    Class to read and write the ScanSubsetDef ascii data for a pattern
    *************************************************************************/
    
    //------------------------------------------------------------------------
    // Constructor to write the ScanSubestDefData data to file.
    //------------------------------------------------------------------------
ScanSubestDefData::
ScanSubestDefData(const EVP_ScanSupportData* scan_support):
    EVf_Section(EVf_ScanSubsetDef_ID),
    scan_support_data((EVP_ScanSupportData*)scan_support)
{
}
    
    //------------------------------------------------------------------------
    // Constructor to read the ScanSubestDefData data from
    // the enVision process.
    //------------------------------------------------------------------------
ScanSubestDefData::
ScanSubestDefData(EVP_ScanSupportData* scan_support):
    EVf_Section(EVf_ScanSubsetDef_ID),
    scan_support_data(scan_support)
{
#if !defined(STAND_ALONE)
#endif
}

 ScanSubestDefData::
~ScanSubestDefData ()
{
}

int ScanSubestDefData::
FlexRead()

{

    int bytes_read = 0;
#if !defined(STAND_ALONE)
    EVf_Section::FlexRead();                            // read flex file section header
    char temp_string[16384] = "";
    char* str_ptr = temp_string;

    int num_scan_subset_recs = 0;
    bytes_read += FLReadInt32(num_scan_subset_recs);      // read number of ScanSubsetPins records
    for (int rec_index = 0; rec_index < num_scan_subset_recs; ++rec_index) {
        // Read the ScanSubsetPins name
        bytes_read += FLReadString (str_ptr, 16384);
        scan_support_data->SetScanSubsetRecordName(rec_index, str_ptr);
        // Read the number of ScanSubsetPinsSubRecords
        int num_scan_subset_pin_records = 0;
        bytes_read += FLReadInt32(num_scan_subset_pin_records);      // read number of ScanSubsetPinsSubRecords
        for (int sub_rec_index = 0; sub_rec_index < num_scan_subset_pin_records; ++sub_rec_index) {
            // Read ScanSubsetPinsSubRecords[n].Pins
            bytes_read += FLReadString (str_ptr, 16384);
            scan_support_data->SetScanSubsetPinRecordPins(rec_index, sub_rec_index, str_ptr);
            // Read ScanSubsetPinsSubRecords[n].Length
            int scan_subset_pin_chain_length = -1;
            bytes_read += FLReadInt32(scan_subset_pin_chain_length);
            scan_support_data->SetScanSubsetPinRecordLength(rec_index, sub_rec_index, scan_subset_pin_chain_length);
            // Read ScanSubsetPinsSubRecords[n].FillMode
            int scan_subset_pin_fill_mode = -1;
            bytes_read += FLReadInt32(scan_subset_pin_fill_mode);
            scan_support_data->SetScanSubsetPinRecordFillMode(rec_index, sub_rec_index, (SignalHeaderScanFillMode)scan_subset_pin_fill_mode);
            // Read ScanSubsetPinsSubRecords[n].FillAlias
            bytes_read += FLReadString (str_ptr, 16384);
            scan_support_data->SetScanSubsetPinRecordFillAlias(rec_index, sub_rec_index, str_ptr);
        }
    }


    // read the ScanIdToCellIds Lookup data
    Word2dArray& scan_lookup =  scan_support_data->GetScanidToCellidLookup();
    int num_scan_pins = 0;
    bytes_read += FLReadInt32(num_scan_pins);
    for (int it = 0; it < num_scan_pins; it++) {
    	bytes_read += FLReadString(str_ptr, 16384);            // read comment text
    	EV_Pgid pin_pgid = EV_Pgid::NameToPin(str_ptr);
    	int pin = (int)pin_pgid;
    	scan_lookup[pin].PreSize(4);
    	int16* scanCellids = scan_lookup[pin].GetArray();
    	
    	int num_scan_ids = 0;
    	bytes_read += FLReadInt32(num_scan_ids);
    	bytes_read += FLReadInt16Array(scanCellids, num_scan_ids);
    }
    

#endif
    return bytes_read;
}    


int ScanSubestDefData::
FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();                            // write the section header

    int num_scan_subset_recs = scan_support_data->GetNumScanSubsetRecords();
    bytes_written += FLWriteInt32(num_scan_subset_recs);  // write the number of ScanSubsetPins records
    for (int rec_index = 0; rec_index < num_scan_subset_recs; ++rec_index) {
        // Write the ScanSubsetPins name
        const char* scan_subset_pin_name = scan_support_data->GetScanSubsetRecordName(rec_index);
        int scan_subset_pin_name_len = (scan_subset_pin_name != NULL) ? strlen(scan_subset_pin_name) : 0;
        bytes_written += FLWriteInt32(scan_subset_pin_name_len);  // write the size of the string
        bytes_written += FLWriteInt8Array((int8*)scan_subset_pin_name, scan_subset_pin_name_len);  // write the string
        // Write the number of ScanSubsetPinsSubRecords
        int num_scan_subset_pin_records = scan_support_data->GetNumScanSubsetPinRecords(rec_index);
        bytes_written += FLWriteInt32(num_scan_subset_pin_records);  // write the number of ScanSubsetPins sub-records
        for (int sub_rec_index = 0; sub_rec_index < num_scan_subset_pin_records; ++sub_rec_index) {
            // Write ScanSubsetPinsSubRecords[n].Pins
            const char* scan_subset_pin_pins = scan_support_data->GetScanSubsetPinRecordPins(rec_index, sub_rec_index);
            int scan_subset_pin_pins_len = (scan_subset_pin_pins != NULL) ? strlen(scan_subset_pin_pins) : 0;
            bytes_written += FLWriteInt32(scan_subset_pin_pins_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)scan_subset_pin_pins, scan_subset_pin_pins_len);  // write the string
            // Write ScanSubsetPinsSubRecords[n].Length
            int scan_subset_pin_chain_length = scan_support_data->GetScanSubsetPinRecordLength(rec_index, sub_rec_index);
            bytes_written += FLWriteInt32(scan_subset_pin_chain_length);
            // Write ScanSubsetPinsSubRecords[n].FillMode
            SignalHeaderScanFillMode scan_subset_pin_fill_mode = scan_support_data->GetScanSubsetPinRecordFillMode(rec_index, sub_rec_index);
            bytes_written += FLWriteInt32((int32)scan_subset_pin_fill_mode);
            // Write ScanSubsetPinsSubRecords[n].FillAlias
            const char* scan_subset_pin_fill_alias = scan_support_data->GetScanSubsetPinRecordFillAlias(rec_index, sub_rec_index);
            int scan_subset_pin_fill_alias_len = (scan_subset_pin_fill_alias != NULL) ? strlen(scan_subset_pin_fill_alias) : 0;
            bytes_written += FLWriteInt32(scan_subset_pin_fill_alias_len);  // write the size of the string
            bytes_written += FLWriteInt8Array((int8*)scan_subset_pin_fill_alias, scan_subset_pin_fill_alias_len);  // write the string
        }
    }


    // write the ScanIdToCellId Lookup data
    Word2dArray& scan_lookup =  scan_support_data->GetScanidToCellidLookup();
    int pin_lookup_pins = scan_lookup.LargestDefined() +1;
    int num_scan_pins = 0;
    for (int pin = 0; pin < pin_lookup_pins; pin++) {
	int num_scan_ids = scan_lookup[pin].LargestDefined() +1;
	if (num_scan_ids > 0) num_scan_pins++;
    }
    bytes_written += FLWriteInt32(num_scan_pins);

    for (int pin = 0; pin < pin_lookup_pins; pin++) {
	int num_scan_ids = scan_lookup[pin].LargestDefined() +1;
	if (num_scan_ids > 0) {
	    // get the name of the scan pin and write it to the file.
	    EV_Pgid scan_pin(pin);
	    const char* pin_name = scan_pin.GetName();
	    int pin_name_len = strlen(pin_name);
	    bytes_written += FLWriteInt32(pin_name_len);  // write the size of the string
	    bytes_written += FLWriteInt8Array((int8*) pin_name, pin_name_len);      // write the pin name
	    bytes_written += FLWriteInt32(num_scan_ids);
	    int16* scanCellIds = scan_lookup[pin].GetArray();
	    bytes_written += FLWriteInt16Array((int16*) scanCellIds, num_scan_ids);      // write the pin name
	}
    }


    return bytes_written;
}

void ScanSubestDefData::
DebugDump(FILE *, unsigned int) const
    
{
}
const char* ScanSubestDefData::
Id() const
{
    return ("ScanSubestDefData");
}


// ------------------------------------- BackgroundData Class functions --------------------------------- 

//**************************************************************************
//  BackgroundData   : constructor for write using epc
//**************************************************************************

BackgroundData::
BackgroundData(const EVP_ScanSupportData* scan_support, EV_Pgid pins): 
    
  EVf_Section(EVf_BackgroundVector_ID), 
  scan_support_data((EVP_ScanSupportData*)scan_support),
  PinList(pins),
  LocalToGlobalCellIds(NULL),
  VectorIdLocalToGlobal(NULL)

{
}

#if !defined(STAND_ALONE)
//**************************************************************************
//  BackgroundData   : constructor for read/write using envision 				
//**************************************************************************

BackgroundData::
BackgroundData(const EVP_ScanSupportData* scan_support,
	       EV_Pgid pins,
	       const Int2dArray* local_to_global_cells,
	       const IntArray* local_to_global_vectorids):
    
  EVf_Section(EVf_BackgroundVector_ID), 
  scan_support_data((EVP_ScanSupportData*)scan_support),
  PinList(pins),
  LocalToGlobalCellIds((Int2dArray*)local_to_global_cells),
  VectorIdLocalToGlobal((IntArray*)local_to_global_vectorids)

{
}
#endif


//**************************************************************************
//  BackgroundData   :  Destructor 					
//**************************************************************************

BackgroundData::
~BackgroundData()

{
}


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int BackgroundData::
FlexRead()
{
    int bytes_read = 0;
#if !defined(STAND_ALONE)
    EVf_Section::FlexRead();                            // read flex file section header
    int num_vectors = EVf_Section::GetValue1();

    if (num_vectors == 0) return (bytes_read);

    int num_pins = 0;
    bytes_read += FLReadInt32(num_pins);         // read number of pins
    int num_strings = 0;
    bytes_read += FLReadInt32(num_strings);       // read number of background vector strings
    int num_load = 0;
    bytes_read += FLReadInt32(num_load);      // read number of background transitions
    scan_support_data->SetNumLoadBackground(num_load);

    int max_pgid = PinList.Largest();
    scan_support_data->Initialize(num_pins, num_vectors, max_pgid, num_strings);
    int np;
    int* pin_list = PinList.GetPinList(np);

    // check for file corruption/incompatible pattern.
    if (np != num_pins) return -1;

    // Read the cell ids for the background vectors.  The background vector (0) is read elsewhere
    int index;
    for (index = 1; index < num_vectors; index++) {
        int16* pin_data = scan_support_data->GetBackgroundVectorData (index);
        // read the local cellids and convert them to global cellids
        for (int pin = 0; pin < num_pins; pin++) {
            int16 lcellid = 0;
            int pgid = pin_list[pin];
            bytes_read += FLReadInt16(lcellid);
            pin_data[pgid] = lcellid;
        }
    }

    // read the vector ids for the background vectors
    int* vecid_data = scan_support_data->GetVectorIdsData();
    // read the local vector ids and convert them to global 
    for (index = 1; index < num_vectors; index++) {
        int lvecid = 0;
        bytes_read += FLReadInt32(lvecid);
        vecid_data[index] = (*VectorIdLocalToGlobal)[lvecid];
    }

    // read the background string indecies for the background vectors
    int16* str_index = scan_support_data->GetBackgroundStrIndexArray();
    bytes_read += FLReadInt16Array(str_index, num_vectors);

    // read the background ids and vector strings for all strings (including default)
    char* background_str;
    char* background_id;
    for (index = 0; index < num_strings; index++) {
        bytes_read += FLReadStringCB(background_id,0);
        bytes_read += FLReadStringCB(background_str,0);
        int len = strlen(background_str);
        if (len > 0)
            scan_support_data->SetBackgroundString(background_str, background_id);
        delete[] background_str;
        delete[] background_id;
    }

#endif
    return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file		
//**************************************************************************

int BackgroundData::
FlexWrite()
{
    int bytes_written = 0;

    int num_vectors = scan_support_data->GetNumBackgroundVectors();
    int num_pins = scan_support_data->GetNumPins();
    int num_strings = scan_support_data->GetNumBackgroundStrings();
    EVf_Section::SetValue1 (num_vectors);
    int version = 2;  // can now handle > 2048 background vectors
    EVf_Section::SetValue2 (version);
    EVf_Section::FlexWrite();                            // write the section header


    if (num_vectors == 0) return (bytes_written);

    bytes_written += FLWriteInt32(num_pins);  // write the number of pins
    bytes_written += FLWriteInt32(num_strings);  // write the number of background strings
    int num_load = scan_support_data->GetNumLoadBackground();
    bytes_written += FLWriteInt32(num_load);     // write the number of background transistions
    int np;
    int* pin_list = PinList.GetPinList(np);

    // Write the list of pin names that are contained by this object.
    int16* pin_data;
    int index;
    for (index = 1; index < num_vectors; index++) {
        pin_data = scan_support_data->GetBackgroundVectorData(index);
        for (int pin = 0; pin < num_pins; pin++) {
            int pgid = pin_list[pin];
            int16 lcellid = pin_data[pgid];
            bytes_written += FLWriteInt16(lcellid);
        }
    }

    // Write the list of vectorids.
    int* vecid_data;
    vecid_data = scan_support_data->GetVectorIdsData();
    for (index = 1; index < num_vectors; index++) {
        int lvecid = vecid_data[index];
#if !defined(STAND_ALONE)
        lvecid = VectorIdLocalToGlobal->FindValue(vecid_data[index]);
#endif
        bytes_written += FLWriteInt32(lvecid);
    }

    // read the background string indecies for the background vectors
    int16* str_index = scan_support_data->GetBackgroundStrIndexArray();
    bytes_written += FLWriteInt16Array(str_index, num_vectors);

    // read the background ids and vector strings for all strings (including default)
    const char* background_str;
    const char* background_id;
    char null_str = '\0';
    for (index = 0; index < num_strings; index++) {
        background_id  = scan_support_data->GetBackgroundId(index);
        background_str = scan_support_data->GetBackgroundString(index);
        if (background_str == NULL)
            background_str = &null_str;
        int name_len = strlen(background_id);
        bytes_written += FLWriteInt32(name_len);  // write the size of the string
        bytes_written += FLWriteInt8Array((int8*)background_id, name_len); // write the wftref_name
        name_len = strlen(background_str);
        bytes_written += FLWriteInt32(name_len);  // write the size of the string
        bytes_written += FLWriteInt8Array((int8*)background_str, name_len);// write the wftref_name
    }

    return bytes_written;
}


//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void BackgroundData::
DebugDump (FILE *, unsigned int) const
	
{
}


//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* BackgroundData::
Id () const
	
{
    return "BackgroundData";
}


// ------------------------------------- FractionalBusLabelsData Class functions --------------------------------- 


#if defined (STAND_ALONE)
//**************************************************************************
//  FractionalBusLabelsData   : constructor for write 				
//**************************************************************************

FractionalBusLabelsData::
FractionalBusLabelsData(const TSLabelData* labels): 
  
  EVf_Section(EVf_FBLabelsData_ID), 
  label_table((TSLabelData*)labels),
  data_ratio(1),
  labels_sync_error(FALSE),
  segment_index(0)

{ }

#else
//**************************************************************************
//  FractionalBusLabelsData   : constructor for write 				
//**************************************************************************

FractionalBusLabelsData::
FractionalBusLabelsData(const TSLabelData* labels, const IntArray* ltog_labelids): 
  
  EVf_Section(EVf_FBLabelsData_ID), 
  label_table((TSLabelData*)labels),
  local_to_global_labelids((IntArray*)ltog_labelids),
  data_ratio(1),
  labels_sync_error(FALSE),
  segment_index(0)

{ }
#endif // defined (STAND_ALONE)



//**************************************************************************
//  FractionalBusLabelsData   : constructor for read 				
//**************************************************************************

FractionalBusLabelsData::
FractionalBusLabelsData(int dataRatio, 
			TSLabelData* labels, 
			IntArray* ltog_labelids,
			int seg_index): 

  EVf_Section(EVf_FBLabelsData_ID), 
  label_table(labels),
  local_to_global_labelids(ltog_labelids),
  data_ratio(dataRatio),
  labels_sync_error(FALSE),
  segment_index(seg_index)

{ }

//**************************************************************************
//  FractionalBusLabelsData   :  Destructor 					
//**************************************************************************

FractionalBusLabelsData::
~FractionalBusLabelsData()

{ }


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int FractionalBusLabelsData::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();					// read flex file section header
  int num_labels = EVf_Section::GetValue1();

  for (int label_index = 0; label_index < num_labels; label_index++)
    {
      char* label_name = NULL;
      int llabelid = 0;
      bytes_read += FLReadStringCB(label_name,0);
      
      int start_addr, start_count, end_addr, end_count, lstats =0;
      bytes_read += FLReadInt32(start_addr);
      bytes_read += FLReadInt32(start_count);
      bytes_read += FLReadInt32(end_addr);
      bytes_read += FLReadInt32(end_count);
      bytes_read += FLReadInt32(lstats);
      bytes_read += FLReadInt32(llabelid);

      int glabelid = label_table->AddLabel(label_name, start_addr, start_count, end_addr, end_count, lstats);
      (*local_to_global_labelids)[llabelid] = glabelid;

      delete[] label_name;
    }


  // get a pointer to the parse_table (namepool object used to store the label names)
  EVP_StringLookupTable* parse_table = label_table->GetParseTable();

  if (num_labels > 0)  {
      // create the alpha_sort_array, which contains indirect indexes used to 
      // access the labels sorted alphabetically.
      parse_table->sort_lookup_table();
  }
  else
      parse_table->enable_sorting();

  // Create the AddrSortArray which contains indirect indexes used to access
  // the labels sorted by address.
  label_table->SortLabelTable();
  
  return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file		
//**************************************************************************

int FractionalBusLabelsData::
FlexWrite()

{

  int bytes_written = 0;
  int num_labels = label_table->GetNumLabels(); 

  EVf_Section::SetValue1 (num_labels);

  EVf_Section::FlexWrite();						// write the section header
  
  int* label_id_to_index = label_table->GetLabelIdToIndex();
  int num_label_ids = label_table->GetNumLabelIds();
  //int status = 0;
  for (int labelid = 0; labelid < num_label_ids; labelid++)
    {
      if (label_id_to_index[labelid] >= 0)
	{
	  const char* label_name = NULL;
	  int start_addr, start_count, end_addr, end_count, lstats =0;

	  /*status =*/ label_table->GetLabelInfo (labelid, label_name, start_addr, start_count, 
					      end_addr, end_count, lstats);
	
	  int label_name_len = strlen(label_name);
	  bytes_written += FLWriteInt32(label_name_len);
	  bytes_written += FLWriteInt8Array((int8*)label_name, label_name_len);
	  bytes_written += FLWriteInt32(start_addr);
	  bytes_written += FLWriteInt32(start_count);
	  bytes_written += FLWriteInt32(end_addr);
	  bytes_written += FLWriteInt32(end_count);
	  bytes_written += FLWriteInt32(lstats);

#if defined(STAND_ALONE)
	  bytes_written += FLWriteInt32(labelid);
#else
	  // Get the local labelid
	  int llabelid = local_to_global_labelids->FindValue(labelid);
	  if (llabelid == -1)
	    // if the pattern is not a fractional bus program loaded from the old
	    // pattern file, the lookup will be blank. The local and global label
	    // ids are the same.
	    llabelid = labelid;

	  bytes_written += FLWriteInt32(llabelid);
#endif // defined(STAND_ALONE)

	}
    }

  return bytes_written;
}


//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void FractionalBusLabelsData::
DebugDump (FILE *file, int unsigned indent) const
	
{
  label_table->DebugDump(file, indent);
  fprintf (file, "\n");
}

//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* FractionalBusLabelsData::
Id () const
	
{
  return "FractionalBusLabelsData";
}





// ------------------------------------- MicroInstrTableData Class functions --------------------------------- 

//**************************************************************************
//  MicroInstrTableData   : constructor for write 				
//**************************************************************************

MicroInstrTableData::
MicroInstrTableData(const MicroInstTable* micro_inst_table,
		    int microcode_first): 

EVf_Section(EVf_VecMicroData_ID), 
microinst_table((MicroInstTable*)micro_inst_table),
micro_code_first(microcode_first)

{ }


//**************************************************************************
//  MicroInstrTableData   : constructor for read 				
//**************************************************************************

MicroInstrTableData::
MicroInstrTableData(): 

EVf_Section(EVf_VecMicroData_ID), 
microinst_table(NULL),
micro_code_first(FALSE)

{ }

//**************************************************************************
//  MicroInstrTableData   :  Destructor 					
//**************************************************************************

MicroInstrTableData::
~MicroInstrTableData()

{ }


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int MicroInstrTableData::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();				// read flex file section header
  int num_microinsts = EVf_Section::GetValue1();
  micro_code_first = EVf_Section::GetValue2();
  if (num_microinsts == 0) return TRUE;			// no micro instructions in this pattern

#if !defined(STAND_ALONE)
  microinst_table = new(BASE_SHMINFO) MicroInstTable();			// create a new micro instruction table
#else
  microinst_table = new MicroInstTable();			// create a new micro instruction table
#endif // !defined(STAND_ALONE)

  int bytes_per_section = num_microinsts*4;
  int* index_array = new int[num_microinsts];
  memset( index_array, 0, sizeof( int ) * num_microinsts );
  int* usage_counts = new int[num_microinsts];
  memset( usage_counts, 0, sizeof( int ) * num_microinsts );

  char* name_pool = NULL;
  bytes_read += FLReadStringCB(name_pool,0);                // read the name pool
  bytes_read += FLReadInt32Array(index_array, num_microinsts);	// read the index array
  bytes_read += FLReadInt32Array(usage_counts, num_microinsts);// read the usage counts array

  // initalize the micro instruction state machine

  microinst_table->LookupTable.Initialize(name_pool, index_array, usage_counts, num_microinsts);

  delete[] index_array;
  delete[] usage_counts;
  delete[] name_pool;

  return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file		
//**************************************************************************

int MicroInstrTableData::
FlexWrite()

{
  int bytes_written = 0;
  int num_microinsts = 0;
  if (microinst_table != NULL)
    num_microinsts = microinst_table->LookupTable.IndexAllocated(); 
  EVf_Section::SetValue1 (num_microinsts);
  EVf_Section::SetValue2 (micro_code_first);
  EVf_Section::FlexWrite();						// write the section header

  if (num_microinsts == 0) return (int) TRUE;				// no micro instructions in this pattern

  int bytes_per_section = num_microinsts *4;
	
  const char* name_pool = microinst_table->LookupTable.GetNameArray();
  int name_pool_len = microinst_table->LookupTable.TotalNameBytes();
  bytes_written += FLWriteInt32(name_pool_len);
  bytes_written += FLWriteInt8Array((int8*)name_pool, name_pool_len);			// write out the name pool for the micro instructions

  const int* index_array = microinst_table->LookupTable.GetIdxArray();
  bytes_written += FLWriteInt32Array((int32*)index_array, num_microinsts);		// write the index array for the namepool

  const int* usage_counts = microinst_table->LookupTable.GetUsageArray();
  bytes_written += FLWriteInt32Array((int32*)usage_counts, num_microinsts);		// write the ussage counts for the state machine

  return bytes_written;
}


//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void MicroInstrTableData::
DebugDump (FILE *file, unsigned int) const
	
{
//	microinst_table->DebugDump(file, indent);
    fprintf (file, "\n");
}

//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* MicroInstrTableData::
Id () const
	
{
    return "MicroInstrTableData";
}

// ------------------------------------- PinListData Class functions --------------------------------- 

//**************************************************************************
//  PinListData   : constructor for write 					
//**************************************************************************

PinListData::
PinListData(const EV_Pgid& pins): 

  EVf_Section(EVf_PinList_ID), 
  pin_list(pins),
  num_invalid_pins(0),
  ErrorMessage(NULL),
  ErrorType(-1)

{ }


//**************************************************************************
//  PinListData   : constructor for read 					
//**************************************************************************

PinListData::
PinListData(EV_Pgid& pins): 

  EVf_Section(EVf_PinList_ID) , 
  pin_list(pins),
  num_invalid_pins(0),
  ErrorMessage(NULL),
  ErrorType(-1)

{ }

//**************************************************************************
//  PinListData   :  Destructor 						
//**************************************************************************

PinListData::
~PinListData()

{
  if (ErrorMessage)
    delete[] ErrorMessage;
}


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int PinListData::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();				// read flex file section header

  int num_pins = 0;
  int ok = TRUE;
  bytes_read += FLReadInt32(num_pins);		// read number of pins
  pin_list.Clear();
  EV_PinGroupData *pin_data = pin_list.GetData();
  char pin_name[256] = "";

  int error_msg_size = 0;

  for (int pin_num = 0; pin_num < num_pins; pin_num++)
    {
      char* pin_name_ptr = pin_name;
      bytes_read += FLReadString(pin_name_ptr, 256);	// read the pin name
#if !defined(STAND_ALONE)

      // this pin is not a digital pin, (the warning was already given when
      // the signal header was parsed by the ObjectProcessor.
      EV_Pgid pin_id = EV_Pgid::NameToPin(pin_name);
      if (pin_id.Valid() == FALSE)
      {
          if (num_invalid_pins == 0)
          {
              // make the buffer big enough to hold all the pins with each pin name
              // being upto 100 characters long.
              ErrorMessage = new char[num_pins*100];
              sprintf (ErrorMessage, "%s", EV_NS(pin_name));
          }
          else
          {
            //   sprintf (ErrorMessage, "%s, %s", ErrorMessage, EV_NS(pin_name));
              strcat(ErrorMessage, ", ");
              strcat(ErrorMessage, EV_NS(pin_name));
          }

          num_invalid_pins++;
          if (ErrorType < 0)
              ErrorType = EVP_Error_InvalidPins;
      }
      else if (pin_id.GetPinType() == ANALOG_PIN ||
               pin_id.GetPinType() == DC_PIN || pin_id.GetPinType() == CBIT_PIN || pin_id.GetPinType() == RESOURCE_PIN)
      {
          EVO_PinType *pt = pin_id.GetEVO_PinType();
          const char* pin_type_name = pt->GetPinTypeName(pin_id.GetPinType());
          if (num_invalid_pins == 0)
          {
              // make the buffer big enough to hold all the pins with each pin name
              // being upto 100 characters long.
              ErrorMessage = new char[num_pins*100];
              sprintf (ErrorMessage, "%s(Type is %s)", EV_NS(pin_name), EV_NS(pin_type_name));
          }
          else
          {
            //   sprintf (ErrorMessage, "%s, %s(Type is %s)", ErrorMessage, EV_NS(pin_name), EV_NS(pin_type_name));
              strcat(ErrorMessage, ", ");
              strcat(ErrorMessage, EV_NS(pin_name));
              strcat(ErrorMessage, "(Type is ");
              strcat(ErrorMessage, EV_NS(pin_type_name));
              strcat(ErrorMessage, ")");
          }

          num_invalid_pins++;
          ErrorType = EVP_Error_InvalidPinTypes;
      }
      else
          pin_data->AddPin(pin_id);
#else
      EV_Pgid pin_id = EV_Pgid::NameToPin(pin_name);	// get the pin id for the pin
      pin_data->AddPin(pin_id);
#endif // !defined(STAND_ALONE)
    }

  return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file				
//**************************************************************************

int PinListData::
FlexWrite()
{
  int bytes_written = 0;
  EVf_Section::FlexWrite();					// write the section header

  int debug = 0;
  char *envVar = getenv("PinListData_Flex");
  if (envVar != NULL) debug = 1;
  if (debug) fprintf(stdout, "PinListData::FlexWrite()\n");

  int num_pins =0; 
  int* pins = pin_list.GetPinList(num_pins);
  bytes_written += FLWriteInt32(num_pins);		// write the number of gwids 
  for (int pin_num = 0; pin_num < num_pins; pin_num++)
    {
      const char* pin_name = ((EV_Pgid&)(pins[pin_num])).GetName();
      int pin_name_len = strlen(pin_name);
      bytes_written += FLWriteInt32(pin_name_len);     // write the size of the string
      bytes_written += FLWriteInt8Array((int8*)pin_name, pin_name_len);	 // write the load variation name
      if (debug) fprintf(stdout, "  pin[%d] = %s\n", pin_num, pin_name);
    }

  return bytes_written;
}


//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void PinListData::
DebugDump (FILE *file, int unsigned indent) const
	
{
    pin_list.DebugDump(file, indent);
    fprintf (file, "\n");
}

//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* PinListData::
Id () const
	
 {
    return "PinListData";
}






#else  // if !definded(PATTERN_READER)

// --------------------------------------------------------------------------------------------------
// The following APIs are used only for the pattern_reader, they are the equivalent
// of the APIs the are above the #else statement but only read a subset of the data.
// --------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Class: PatPinSupportData
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

//------------------------------------------------------------------------
// Constructor used for reading the data from the binary file.
//------------------------------------------------------------------------
PatPinSupportData::
PatPinSupportData(PinSupportData* pin_support_data) :
    EVf_Section(EVf_PinSupportData_ID),
    PinSupportDataPtr(pin_support_data)
{
    // Intentionally left blank
}
 
//------------------------------------------------------------------------
// Reads the data from the binary file into the PinSupportData object
// (passed in via the constructor).
// Returns number of bytes read (0 if an error occured).
//------------------------------------------------------------------------
int PatPinSupportData::
FlexRead()
{
    int bytes_read = 0;
    if (PinSupportDataPtr != NULL) {
        int strLen = 0;
        int bufLen = 0;
        char* str_ptr = NULL;
        EVf_Section::FlexRead();  // read the section header
        // Step 1: Read the PinList information
        bufLen = FLReadStringCB (str_ptr, strLen);
        bytes_read += bufLen;
        if (bufLen > strLen)
            strLen = bufLen;
	PinSupportDataPtr->pinList = str_ptr;

        // Step 2: Read the SubsetPins information
        int num_subset_pins = 0;
        bytes_read += FLReadInt32(num_subset_pins);  // read number of SubsetPins
	PinSupportDataPtr->subSetNames.resize(num_subset_pins);
	PinSupportDataPtr->subSetPins.resize(num_subset_pins);
        for (int index = 0; index < num_subset_pins; index++) {
            // Step 2.1: Read the SubsetPins.Name
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
	    PinSupportDataPtr->subSetNames[index] = str_ptr;
            // Step 2.2: Read the SubsetPins.Pins
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
	    PinSupportDataPtr->subSetPins[index] = str_ptr;
        }

        // Step 3: Read the PinUsage information
        int num_pin_usages = 0;
        bytes_read += FLReadInt32(num_pin_usages);  // read number of PinUsage
	PinSupportDataPtr->pinUsageName.resize(num_pin_usages);
	PinSupportDataPtr->pinUsagePins.resize(num_pin_usages);
        for (int index = 0; index < num_pin_usages; index++) {
            // Step 3.1: Read PinUsage.DigitalType
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
	    PinSupportDataPtr->pinUsageName[index] = str_ptr;
            // Step 3.2: Read PinUsage.Pins
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinSupportDataPtr->pinUsagePins[index] = str_ptr;
            // Step 3.3: Read PinUsage.Attribute for compatibilty with U5.1.X, ignore the value read.
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
        }

        // Step 4: Read the Bus information
        int num_bus_usages = 0;
        bytes_read += FLReadInt32(num_bus_usages);  // read number of Bus
	PinSupportDataPtr->busName.resize(num_bus_usages);
	PinSupportDataPtr->busPins.resize(num_bus_usages);
	PinSupportDataPtr->busRadix.resize(num_bus_usages);
        for (int index = 0; index < num_bus_usages; index++) {
            // Step 4.1: Read Bus.Name
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
	    PinSupportDataPtr->busName[index] = str_ptr;
            // Step 4.2: Read Bus.Pins
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
	    PinSupportDataPtr->busPins[index] = str_ptr;
            // Step 4.2: Read Bus.Radix
            int bus_radix = 0;
            bytes_read += FLReadInt32(bus_radix);
	    PinSupportDataPtr->busRadix[index] = bus_radix;
        }

        // Step 5: Read the DataRatio information
        int num_ratio_usages = 0;
        bytes_read += FLReadInt32(num_ratio_usages);  // read number of DataRatio
	PinSupportDataPtr->DataRatioValues.resize(num_ratio_usages);
	PinSupportDataPtr->DataRatioPins.resize(num_ratio_usages);
        for (int index = 0; index < num_ratio_usages; index++) {
            // Step 5.1: Read DataRatio.Value
            int ratio_value = 0;
            bytes_read += FLReadInt32(ratio_value);
            PinSupportDataPtr->DataRatioValues[index] = ratio_value;
            // Step 5.2: Read DataRatio.Pins
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinSupportDataPtr->DataRatioPins[index] = str_ptr;
        }
        delete[] str_ptr;
    }
    return (bytes_read);
}


//------------------------------------------------------------------------
// Constructor used for reading the data from the binary file.
//------------------------------------------------------------------------
PinAliasMapSupportData::
PinAliasMapSupportData(XR_PinAliasMapSupportData* pin_aliasmap_support_data) :
    EVf_Section(EVf_PinAliasMapSupportData_ID),
    PinAliasMapDataPtr(pin_aliasmap_support_data)
{
    // Intentionally left blank
}
 

//------------------------------------------------------------------------
// Reads the data from the binary file into the PinAliasMapSupportData object
// (passed in via the constructor).
// Returns number of bytes read (0 if an error occured).
//------------------------------------------------------------------------
int PinAliasMapSupportData::
FlexRead()
{
    int bytes_read = 0;
    if (PinAliasMapDataPtr != NULL) {
        int strLen = 0;
        int bufLen = 0;
        char* str_ptr = NULL;
        EVf_Section::FlexRead();  // read the section header

	// Step 1: Read the Default Alias Map name
        bufLen = FLReadStringCB (str_ptr, strLen);
        bytes_read += bufLen;
        if (bufLen > strLen)
            strLen = bufLen;
	PinAliasMapDataPtr->defaultAliasMap = str_ptr;

        // Step 2: Read the PinAliasMap information
        int num_pin_aliasmaps = 0;
        bytes_read += FLReadInt32(num_pin_aliasmaps);  // read number of PinAliasMap
	PinAliasMapDataPtr->perPinAliasMap.resize(num_pin_aliasmaps);
	PinAliasMapDataPtr->perPinAliasPins.resize(num_pin_aliasmaps);
        for (int index = 0; index < num_pin_aliasmaps; index++) {
            // Step 2.1: Read the PinAliasMap.Name
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinAliasMapDataPtr->perPinAliasMap[index] = str_ptr;
            // Step 2.2: Read the PinAliasMap.Pins
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
            PinAliasMapDataPtr->perPinAliasPins[index] = str_ptr;
        }
        delete[] str_ptr;
    }
    return (bytes_read);
}


//------------------------------------------------------------------------
// Constructor used for reading the data from the .epf file.
//------------------------------------------------------------------------
PinReferenceData::
PinReferenceData(XR_PinRefSupport* pinRefSupport):
    EVf_Section(EVf_PinReferenceData_ID),
    PinRefSupport (pinRefSupport)
{
    // Intentionally left blank
}


//------------------------------------------------------------------------
// Reads the data from the .epf file into the PatternLV object arrays
// (passed in via the constructor).  Returns number of bytes read (0 if 
// an error occured).
//------------------------------------------------------------------------
int PinReferenceData::
FlexRead() 
{
    int bytes_read = 0;


    EVf_Section::FlexRead();                                    // write the section header

    int num_refids = 0;

    // write the name of the alias map object.
    bytes_read += FLReadInt32(num_refids);
    if (num_refids > 0) {
        PinRefSupport->refName.resize(num_refids);
        PinRefSupport->refType.resize(num_refids);
        PinRefSupport->refPins.resize(num_refids);
      
        int strLen = 0;
        int bufLen = 0;
	char* str_ptr = NULL;
      
        for (int index = 0; index < num_refids; index++) {
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
	    PinRefSupport->refName[index] = str_ptr;

            int is_pgid = FALSE;
            bytes_read += FLReadInt32(is_pgid);      // read is pgid flag
            
            bufLen = FLReadStringCB (str_ptr, strLen);
            bytes_read += bufLen;
            if (bufLen > strLen)
                strLen = bufLen;
	    PinRefSupport->refPins[index] = str_ptr;
        }
	
        delete[] str_ptr;
	int* reftypes = PinRefSupport->refType.data();
        bytes_read += FLReadInt32Array(reftypes, num_refids);
    }
    return bytes_read;
}




// ------------------------------------- SyncRefNamesData Class functions --------------------------------- 


//**************************************************************************
//  SyncRefNamesData   : constructor for read
//**************************************************************************
SyncRefNamesData::
SyncRefNamesData(std::vector<std::string>* sync_ref_names) :

    EVf_Section(EVf_SegSigHeadersUseds_ID), 
    syncRefNames(sync_ref_names)
{
}

//**************************************************************************
//  SyncRefNamesData   : read signal header ids from the .efp file
//**************************************************************************
int SyncRefNamesData::
FlexRead()
{
  int bytes_read = 0;
  EVf_Section::FlexRead();				// read flex file section header
  int num_signal_headers = 0;
  int DoNotSaveToEva = GetValue1();
  bytes_read += FLReadInt32(num_signal_headers);	// read the size of name array
  

  char syncref_name[256] = "";
  for (int index = 0; index < num_signal_headers; index++)
    {
      
      int local_id = -1;
      bytes_read += FLReadInt32(local_id);	// read the size of name array

      int num_recs = 0;
      bytes_read += FLReadInt32(num_recs);
      
      
      std::vector<int8> header_separators;
      header_separators.resize(num_recs);
      int8* separators = header_separators.data();
      bytes_read += FLReadInt8Array((int8*)separators, num_recs);

      if (local_id == 0) {
	  // read the syncref names
	  int num_syncrefs = 0;
	  bytes_read += FLReadInt32(num_syncrefs);
	  syncRefNames->resize(num_syncrefs);
	  for (int srec_index = 0; srec_index < num_syncrefs; srec_index++) {
	      char* syncref_name_ptr;
	      bytes_read += FLReadStringCB (syncref_name_ptr,0);
	      (*syncRefNames)[srec_index] = syncref_name_ptr;
	      delete[] syncref_name_ptr;
	  }
	  break;
      }

    }

  

  return bytes_read;
}


// -----------------------------------------------------------------------------------------------------------

    /**************************************************************************
    ScanSubestDefData
    
    Class to read and write the ScanSubsetDef ascii data for a pattern
    *************************************************************************/

    //------------------------------------------------------------------------
    // Constructor to read the ScanSubestDefData data from
    // the enVision process.
    //------------------------------------------------------------------------
ScanSubestDefData::
ScanSubestDefData(XR_ScanSubsetData* scan_support):
    EVf_Section(EVf_ScanSubsetDef_ID),
    scan_support_data(scan_support)
{
}

int ScanSubestDefData::
FlexRead()

{

    int bytes_read = 0;
    EVf_Section::FlexRead();                            // read flex file section header
    char temp_string[16384] = "";
    char* str_ptr = temp_string;

    int num_scan_subset_recs = 0;
    bytes_read += FLReadInt32(num_scan_subset_recs);      // read number of ScanSubsetPins records
    scan_support_data->scanRecs.resize(num_scan_subset_recs);

    for (int rec_index = 0; rec_index < num_scan_subset_recs; ++rec_index) {
        // Read the ScanSubsetPins name
        bytes_read += FLReadString (str_ptr, 16384);
        scan_support_data->scanRecs[rec_index].recName = str_ptr;
        // Read the number of ScanSubsetPinsSubRecords

        int num_scan_subset_pin_records = 0;
        bytes_read += FLReadInt32(num_scan_subset_pin_records);      // read number of ScanSubsetPinsSubRecords
	scan_support_data->scanRecs[rec_index].scanPins.resize(num_scan_subset_pin_records);
	scan_support_data->scanRecs[rec_index].scanLen.resize(num_scan_subset_pin_records);
	scan_support_data->scanRecs[rec_index].scanFillMode.resize(num_scan_subset_pin_records);
	scan_support_data->scanRecs[rec_index].scanFillAlias.resize(num_scan_subset_pin_records);

        for (int sub_rec_index = 0; sub_rec_index < num_scan_subset_pin_records; ++sub_rec_index) {
            // Read ScanSubsetPinsSubRecords[n].Pins
            bytes_read += FLReadString (str_ptr, 16384);
	    scan_support_data->scanRecs[rec_index].scanPins[sub_rec_index] = str_ptr;

            // Read ScanSubsetPinsSubRecords[n].Length
            int scan_subset_pin_chain_length = -1;
            bytes_read += FLReadInt32(scan_subset_pin_chain_length);
	    scan_support_data->scanRecs[rec_index].scanLen[sub_rec_index] = scan_subset_pin_chain_length;

            // Read ScanSubsetPinsSubRecords[n].FillMode
            int scan_subset_pin_fill_mode = -1;
            bytes_read += FLReadInt32(scan_subset_pin_fill_mode);
	    scan_support_data->scanRecs[rec_index].scanFillMode[sub_rec_index] = scan_subset_pin_fill_mode;

            // Read ScanSubsetPinsSubRecords[n].FillAlias
            bytes_read += FLReadString (str_ptr, 16384);
	    scan_support_data->scanRecs[rec_index].scanFillAlias[sub_rec_index] = str_ptr[0];	    
        }
    }

    return bytes_read;
}    



// ------------------------------------- BackgroundData Class functions --------------------------------- 

//**************************************************************************
//  BackgroundData   : constructor for read
//**************************************************************************

BackgroundData::
BackgroundData(XR_BackgroundData* scan_support): 
    
  EVf_Section(EVf_BackgroundVector_ID), 
  scan_support_data(scan_support)

{
}


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int BackgroundData::
FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();                            // read flex file section header
    int num_vectors = EVf_Section::GetValue1();

    if (num_vectors == 0) return (bytes_read);

    int num_pins = 0;
    bytes_read += FLReadInt32(num_pins);         // read number of pins
    int num_strings = 0;
    bytes_read += FLReadInt32(num_strings);       // read number of background vector strings
    int num_load = 0;
    bytes_read += FLReadInt32(num_load);      // read number of background transitions


    // Read the cell ids for the background vectors.  The background vector (0) is read elsewhere
    int index;
    for (index = 1; index < num_vectors; index++) {
        // read the local cellids and convert them to global cellids
        for (int pin = 0; pin < num_pins; pin++) {
            int16 lcellid = 0;
            bytes_read += FLReadInt16(lcellid);
        }
    }

    // read the local vector ids and convert them to global 
    for (index = 1; index < num_vectors; index++) {
        int lvecid = 0;
        bytes_read += FLReadInt32(lvecid);
    }

    // read the background string indecies for the background vectors
    std::vector<int16> bgindexes;
    bgindexes.resize(num_vectors);
    int16* str_index = bgindexes.data();
    
    bytes_read += FLReadInt16Array(str_index, num_vectors);

    // read the background ids and vector strings for all strings (including default)
    char* background_str;
    char* background_id;

    scan_support_data->backgroundName.resize(num_strings);
    scan_support_data->backgroundVecStr.resize(num_strings);

    for (index = 0; index < num_strings; index++) {
        bytes_read += FLReadStringCB(background_id,0);
        bytes_read += FLReadStringCB(background_str,0);
	scan_support_data->backgroundName[index] = background_id;
	scan_support_data->backgroundVecStr[index] = background_str;
        delete[] background_str;
        delete[] background_id;
    }

    return bytes_read;
}




//**************************************************************************
//  FractionalBusLabelsData   : constructor for read 				
//**************************************************************************

FractionalBusLabelsData::
FractionalBusLabelsData(int* numLabels, unsigned int* cksum):

  EVf_Section(EVf_FBLabelsData_ID), 
  num_labels(numLabels),
  objCksum(cksum)

{ }



void serializeStr(std::vector<ltx_byte>& objData, const char* str, int strLen)
{
    if (str == NULL) return;
    for (int index = 0; index < strLen; index++) {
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


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int FractionalBusLabelsData::
FlexRead()

{
  int bytes_read = 0;
  std::vector<ltx_byte> objData;

  EVf_Section::FlexRead();					// read flex file section header
  *num_labels = EVf_Section::GetValue1();
  serializeInt(objData, *num_labels);


  // serialize the labelTable so we can get the cksum of it.

  for (int label_index = 0; label_index < *num_labels; label_index++)
    {
      char* label_name = NULL;
      int llabelid = 0;
      int len = FLReadStringCB(label_name,0);
      serializeStr(objData, label_name, len);
      
      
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

  *objCksum = crc32_calc(objData.data(), 0, objData.size());
  return objData.size();
}




// ------------------------------------- MicroInstrTableData Class functions --------------------------------- 

//**************************************************************************
//  MicroInstrTableData   : constructor for read 				
//**************************************************************************

MicroInstrTableData::
MicroInstrTableData(int* num_microInstrs, unsigned int* cksum): 
EVf_Section(EVf_VecMicroData_ID), 
numMicros(num_microInstrs),
objCksum(cksum)

{ }


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int MicroInstrTableData::
FlexRead()

{
  int bytes_read = 0;
  std::vector<ltx_byte> objData;

  EVf_Section::FlexRead();				// read flex file section header
  *numMicros = EVf_Section::GetValue1();
  serializeInt(objData, *numMicros);
  int num_microinsts = *numMicros;


  int micro_code_first = EVf_Section::GetValue2();
  serializeInt(objData, micro_code_first);
  if (num_microinsts > 0) {

      int bytes_per_section = num_microinsts*4;
      int* index_array = new int[num_microinsts];
      memset( index_array, 0, sizeof( int ) * num_microinsts );

      int* usage_counts = new int[num_microinsts];
      memset( usage_counts, 0, sizeof( int ) * num_microinsts );
      
      char* name_pool = NULL;
      int len = FLReadStringCB(name_pool,0);                // read the name pool
      serializeStr(objData, name_pool, len);
      
      bytes_read += FLReadInt32Array(index_array, num_microinsts);	// read the index array
      for (int index = 0; index < num_microinsts; index++) 
	  serializeInt(objData, index_array[index]);


      bytes_read += FLReadInt32Array(usage_counts, num_microinsts);// read the usage counts array
      for (int index = 0; index < num_microinsts; index++) 
	  serializeInt(objData, usage_counts[index]);

      delete[] index_array;
      delete[] usage_counts;
      delete[] name_pool;
  }

  *objCksum = crc32_calc(objData.data(), 0, objData.size());
  return objData.size();
}

// ------------------------------------- PinListData Class functions --------------------------------- 


//**************************************************************************
//  PinListData   : constructor for read 					
//**************************************************************************

PinListData::
PinListData(std::vector<std::string>* pin_names): 
  EVf_Section(EVf_PinList_ID) , 
  pinNames(pin_names)

{ }



//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int PinListData::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();				// read flex file section header

  int num_pins = 0;
  int ok = TRUE;
  bytes_read += FLReadInt32(num_pins);		// read number of pins
  char pin_name[256] = "";

  for (int pin_num = 0; pin_num < num_pins; pin_num++)
    {
      char* pin_name_ptr = pin_name;
      bytes_read += FLReadString(pin_name_ptr, 256);	// read the pin name
      pinNames->push_back(pin_name);
    }

  return bytes_read;
}









#endif  // !definded(PATTERN_READER)
 

//=========================================================================================================================================================

#if !defined(PATTERN_READER)






// ------------------------------------- PatternLVPinTypeData Class functions --------------------------------- 

//**************************************************************************
//  PatternLVPinTypeData   : constructor for write 				
//**************************************************************************

PatternLVPinTypeData::
PatternLVPinTypeData(const WordArray *pin_types, 
		     const EV_Pgid lv_pins, 
		     int contains_scan,
		     EV_HeaderIdArray* scan_header_ids, 
		     IntArray* num_scan_vectors):

  EVf_Section(EVf_LVPinRateData_ID), 
  PinTypes((WordArray*)pin_types), 
  LVPins(lv_pins),
  ContainsScan(contains_scan),
  ScanHeaderIds(scan_header_ids),
  NumScanVectors(num_scan_vectors)

{ }

//**************************************************************************
//  PatternLVPinTypeData   : constructor for read 				
//**************************************************************************

PatternLVPinTypeData::
PatternLVPinTypeData(WordArray* pin_types, 
		     const EV_Pgid lv_pins,
		     EV_HeaderIdArray* scan_header_ids, 
		     IntArray* num_scan_vectors):
 
  EVf_Section(EVf_LVPinRateData_ID) , 
  PinTypes(pin_types), LVPins(lv_pins),
  ContainsScan(FALSE),
  ScanHeaderIds(scan_header_ids),
  NumScanVectors(num_scan_vectors)

{ }

//**************************************************************************
//  PatternLVPinTypeData   :  Destructor 					
//**************************************************************************

PatternLVPinTypeData::
~PatternLVPinTypeData()

{ }


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int PatternLVPinTypeData::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();				// read flex file section header
  int num_signal_pins = EVf_Section::GetValue1();
  ContainsScan = EVf_Section::GetValue2();

  int largest_pin = (int)LVPins.Largest()+ 1;
  int pin_list_size = 0;
  int* pin_list = LVPins.GetPinList(pin_list_size);
  
  // check for file corruption problem
  if (num_signal_pins != pin_list_size) return -1;
  

  PinTypes->PreSize(largest_pin);
  short* type_data = PinTypes->GetArray();
  short pin_type = 0;
  for (int count = 0; count< num_signal_pins; count++)
    {
      bytes_read += FLReadInt16(pin_type); // read header indexes
      type_data[pin_list[count]] = pin_type;
    }

  if (ContainsScan)
    {
      // read mode from the file, this is not used, it is in the file to keep
      // binary checksum compatibility.
      int mode = 0;
      bytes_read += FLReadInt32(mode);  

      // read the number of scan header ids that are used by this pattern.
      int num_scan_headers = 0;
      bytes_read += FLReadInt32(num_scan_headers);  
      
      // PreSize the ScanHeaderIds and NumScanVector arrays
      ScanHeaderIds->PreSize(num_scan_headers);
      NumScanVectors->PreSize(num_scan_headers);
      
      EV_HeaderId* scan_headerids = ScanHeaderIds->GetArray();
      int* num_scan_vectors = NumScanVectors->GetArray();
      
      char header_name[256] = "";
      for (int header_index = 0; header_index < num_scan_headers; header_index++)  {
          // read the name of the signal header used for scan vectors.
          char* header_name_ptr = header_name;
          bytes_read += FLReadString (header_name_ptr, 256);				// read the header_name
          
          //check for  existing SignalHeader
          EVO_SignalHeader* sh = (EVO_SignalHeader *) TR_FindSymbol (header_name, EV_SIGNAL_HEADER); 
          EV_HeaderId headerid;
          if (sh != NULL) {
              headerid = sh->GetHeaderId();
              (*ScanHeaderIds)[(int)headerid] = headerid;
          }
	  
          int num_scan_vectors_inner = 0;
          // read the number of scan vectors that are in this pattern.
          bytes_read += FLReadInt32(num_scan_vectors_inner);  
          if (sh != NULL)
              (*NumScanVectors)[(int)headerid] = num_scan_vectors_inner;
          
      }
    }

  return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file		
//**************************************************************************

int PatternLVPinTypeData::
FlexWrite()

{

  int bytes_written = 0;
  int num_signal_pins = 0;
  int* pin_list = LVPins.GetPinList(num_signal_pins);
  EVf_Section::SetValue1(num_signal_pins);
  EVf_Section::SetValue2(ContainsScan);
  EVf_Section::FlexWrite();					            // write the section header

  short* type_data = PinTypes->GetArray();
  for (int count = 0; count< num_signal_pins; count++)
    bytes_written += FLWriteInt16(type_data[pin_list[count]]);// write out compress list of pin types

  if (ContainsScan)
    {
      // Write out an extra word, so we can read the old style (one scan header patterns)
      // The flex read will check for this word being  > 0 (old way, one scan header) or
      // -1 (new way mulptile scan headers per pattern).
      int mode = -1;
      bytes_written += FLWriteInt32(mode); 

      int num_headers = ScanHeaderIds->LargestDefined() +1;
      EV_HeaderId* scan_headerids = ScanHeaderIds->GetArray();

      // figure out the number of scan headers that are used by this pattern.
      int num_scan_headers = 0;
      int header_index = 0;
      for (header_index = 0; header_index < num_headers; header_index++)
	{
	  EV_HeaderId headerid = scan_headerids[header_index];
	  if (headerid.Valid())
	    num_scan_headers++;
	}
      
      // write the number of scan headers that are used by this pattern.
      bytes_written += FLWriteInt32(num_scan_headers); 


      int* num_scan_vectors = NumScanVectors->GetArray();
      for (header_index = 0; header_index < num_headers; header_index++)
	{
	  EV_HeaderId headerid = scan_headerids[header_index];
	  if (headerid.Valid())
	    {

	      EVO_SignalHeader* header = headerid.GetHeader();
	      const char* header_name = header->GetName();
	      int header_name_len = strlen(header_name);
	  
	      // write the name of the signal header used for scan vectors.
	      bytes_written += FLWriteInt32(header_name_len); 
	      bytes_written += FLWriteInt8Array( (int8*)header_name, header_name_len);
	      
	      // write the number of scan vectors contained by this pattern.
	      bytes_written += FLWriteInt32(num_scan_vectors[header_index]);     
	    }
	}
    }

  return bytes_written;
}


//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void PatternLVPinTypeData::
DebugDump (FILE *file, int unsigned indent) const
	
{
  fprintf (file, "PatternLVPinTypeData debug dump,  indent = %d\n", indent);
  int num_indexes = PinTypes->LargestDefined()+1;
  for (int count = 0; count< num_indexes; count++)
    fprintf (file, "PinTypes[%d] = %d\n", count, (*PinTypes)[count]);
  
  fprintf (file, "\n");
}

//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* PatternLVPinTypeData::
Id () const
	
{
  return "PatternLVPinTypeData";
}


// ------------------------------------- MicroInstRefTableData Class functions --------------------------------- 

//**************************************************************************
//  MicroInstRefTableData   : constructor for write 			
//**************************************************************************

MicroInstRefTableData::
MicroInstRefTableData(const MicroInstRefTable* ref_table): 

  EVf_Section(EVf_LabelRef_ID), 
  RefTable((MicroInstRefTable*)ref_table)

{ }


//**************************************************************************
//  MicroInstRefTableData   : constructor for read 				
//**************************************************************************

MicroInstRefTableData::
MicroInstRefTableData(): 
  
  EVf_Section(EVf_LabelRef_ID), 
  RefTable(NULL)

{ }

//**************************************************************************
//  MicroInstRefTableData   :  Destructor 					
//**************************************************************************

MicroInstRefTableData::
~MicroInstRefTableData()

{ }


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int MicroInstRefTableData::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();					// read flex file section header
  int num_refs = EVf_Section::GetValue1();

  if (num_refs == 0) return TRUE;				// no references in this pattern

#if !defined(STAND_ALONE)
  RefTable = new(BASE_SHMINFO) MicroInstRefTable();		// create a new reference table
#else
  RefTable = new MicroInstRefTable();				// create a new reference table
#endif // !defined(STAND_ALONE)

  int bytes_per_section = num_refs*4;
  int* index_array = new int[num_refs];
  memset( index_array, 0, sizeof( int ) * num_refs );

  char* name_pool = NULL;
  bytes_read += FLReadStringCB(name_pool,0);		        // read the name pool
  bytes_read += FLReadInt32Array(index_array, num_refs);		// read the index array
  RefTable->RefNames.Initialize(name_pool, index_array, num_refs, BASE_SHMINFO); // initialize ref names

  delete[] index_array;
  delete[] name_pool;

  std::vector<int> offsets;
  offsets.resize(num_refs);
  bytes_read += FLReadInt32Array(offsets.data(), num_refs);	// read the index array
	
  RefTable->Addrs.PreSize(num_refs);
  int* addrs = RefTable->Addrs.GetArray();
  bytes_read += FLReadInt32Array(addrs, num_refs);	// read the index array

  RefTable->InstrTypes.PreSize(num_refs);
  int* ref_types = RefTable->InstrTypes.GetArray();
  bytes_read += FLReadInt32Array(ref_types, num_refs);	// read the index array

  RefTable->SortArray.PreSize(num_refs);		// presize the SortArray

  // initialize sort array to 1 to 1 sort

  int* sort_array = RefTable->SortArray.GetArray();
  for (int count = 0; count < num_refs; count++)
    sort_array[count] = count;

#if !defined(STAND_ALONE)
  (void)RefTable->RefLVs[num_refs-1];			// presize the lv ref array
  RefTable->ResolvedAddrs.PreSize(num_refs);		// presize the ResolvedAddrs array
  RefTable->RefStatus.PreSize(num_refs);		// presize the RefStatus array
#endif // !defined(STAND_ALONE)
	
  RefTable->SortRefTable();				// sort the ref table by addrs
  return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file		
//**************************************************************************

int MicroInstRefTableData::
FlexWrite()

{

  int bytes_written = 0;
  int num_refs = 0;
  if (RefTable != NULL)
    num_refs = RefTable->SortArray.LargestDefined() +1;

  EVf_Section::SetValue1 (num_refs);
  EVf_Section::FlexWrite();					// write the section header

  if (num_refs == 0) return TRUE;				// this pattern contains no micro instruction refs

  int bytes_per_section = num_refs *4;

  const char* name_pool = RefTable->RefNames.GetNameArray();
  int name_pool_len = RefTable->RefNames.LastByte();
  bytes_written += FLWriteInt32(name_pool_len);
  bytes_written += FLWriteInt8Array((int8*)name_pool, name_pool_len);		// write out the name pool for the reference table

  const int* index_array = RefTable->RefNames.GetIndexArray();
  bytes_written += FLWriteInt32Array((int32*) index_array, num_refs);	// write the index array for the namepool

  std::vector<int> offsets(num_refs, 0);
  bytes_written += FLWriteInt32Array(offsets.data(), num_refs);	// write the ref table offsets 

  int* addrs = RefTable->Addrs.GetArray();
  bytes_written += FLWriteInt32Array(addrs, num_refs);		// write the ref table addrs

  int* ref_types = RefTable->InstrTypes.GetArray();
  bytes_written += FLWriteInt32Array(ref_types, num_refs);	// write the ref table types

  return bytes_written;
}


//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void MicroInstRefTableData::
DebugDump (FILE *file, int unsigned indent) const
	
{
    RefTable->DebugDump(file, indent);
    fprintf (file, "\n");
}

//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* MicroInstRefTableData::
Id () const
	
{
    return "MicroInstRefTableData";
}




// ------------------------------------- DNT_CellTransitionFileData Class functions --------------------------------- 




//--------------------------------------------------------------------------
// constructor for reading/writing cell transistions from/to the .epf 
// file for enVision processes.
//--------------------------------------------------------------------------
DNT_CellTransitionFileData::
DNT_CellTransitionFileData(DNT_CellTransitions* tbl, EV_Pgid pins,
			   const Int2dArray* local_to_global_cells):

EVf_Section(EVf_DNT_CellTrans_ID), 
cell_tbl(tbl),
PGPins(pins),
StandAlone(FALSE),
LocalToGlobalCellIds((Int2dArray*)local_to_global_cells)

{
}

//--------------------------------------------------------------------------
// constructor for writing cell transistions to the .epf file for
// the StandAlone pattern compiler
//--------------------------------------------------------------------------
DNT_CellTransitionFileData::
DNT_CellTransitionFileData(const DNT_CellTransitions* tbl, EV_Pgid pins, int stand_alone) : 

EVf_Section(EVf_DNT_CellTrans_ID), 
cell_tbl((DNT_CellTransitions*)tbl),
PGPins(pins),
StandAlone(stand_alone),
LocalToGlobalCellIds(NULL)

{
  StandAlone = TRUE;
}



//**************************************************************************
//  DNT_CellTransitionFileData   :  Destructor 				
//**************************************************************************

DNT_CellTransitionFileData::
~DNT_CellTransitionFileData()

{
}


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int DNT_CellTransitionFileData::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();					// read flex file section header
#if !defined (STAND_ALONE)

  int num_pins = 0;
  bytes_read += FLReadInt32(num_pins);                 

  int npg_pins = 0;
  int *pg_pins = PGPins.GetPinList (npg_pins);

  // check for file corruption/incompatible pattern.
  if (npg_pins != num_pins) return -1;

  int num_total_pins = (int)PGPins.Largest() +1;

  int max_pins = num_pins;;
  max_pins = num_total_pins;

  // allocate pointers to EV_IdTransitTbls (initially set to SHMNULL)
  cell_tbl->Initialize(max_pins); 
  EV_IdTransitTblPtr* TransitionTables = (EV_IdTransitTblPtr*) cell_tbl->GetArray();

  for (int pin_index = 0; pin_index < num_pins; pin_index++)
    {
      

      int tbl_size=0;
      int compressed_tbl_size = 0;
      IdTransitCell *single_cell_trans = NULL;
      int num_to_cells = 0;
      int from_cell_index = 0;

      // Create the CellTransition table for this pin
      EV_IdTransitTbl* pin_cell_trans_tbl = new(BASE_SHMINFO) EV_IdTransitTbl(4, 0);

      bytes_read += FLReadInt32(tbl_size);			// read transition table size
      if (tbl_size > 0) 
	{
	  // presize the array to the exact number of from ids.
	  pin_cell_trans_tbl->PreSizeExact(tbl_size-1);
	  bytes_read += FLReadInt32(compressed_tbl_size);	// read compressed transition table size
      
          int pin = pg_pins[pin_index];

	  for (int ii = 0; ii < compressed_tbl_size; ii++) 
	    {
	      bytes_read += FLReadInt32(from_cell_index);	// Read the From Cell index
	      int from_cellid = from_cell_index;
	      // convert to glocal cellid if read from .epf file
	      if (LocalToGlobalCellIds != NULL)
		from_cellid = (*LocalToGlobalCellIds)[pin][from_cell_index];
	      if (from_cellid == -1) continue;

	      bytes_read += FLReadInt32(num_to_cells);	        // Read the number of To_Cells
	      if (num_to_cells > 0)
		{
		  // create an array of TransitionCells (one cell per to_cell)
		  single_cell_trans = new IdTransitCell[num_to_cells];
		  //		  tr_assert(single_cell_trans != NULL);
		  
		  // read the array of cell transtions
		  bytes_read += FLReadInt32Array((int32*)single_cell_trans, 2*num_to_cells);
		  
		  EV_IdTransitArray &local_cell_ary = (*pin_cell_trans_tbl)[from_cellid];
		  // presize the array to the exact number of to ids.
		  local_cell_ary.PreSizeExact(num_to_cells-1);
		  
		  for (int jj = 0; jj < num_to_cells; jj++)
		    {
		      int toid = single_cell_trans[jj].to_id;

		      // convert to glocal cellid if read from .epf file
		      if (LocalToGlobalCellIds != NULL)
			toid = (*LocalToGlobalCellIds)[pin][single_cell_trans[jj].to_id];

		      if (toid != -1)
			local_cell_ary[toid] += single_cell_trans[jj].usage;
		    }
		  delete [] single_cell_trans;
		}
	    }


	  TransitionTables[pin] = pin_cell_trans_tbl;
	}
    }

#endif // !defined (STAND_ALONE)
  
    return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file				
//**************************************************************************

int DNT_CellTransitionFileData::
FlexWrite()

{

  int bytes_written = 0;
  EVf_Section::FlexWrite();					// write the section header

  int npg_pins = 0;
  int *pg_pins = PGPins.GetPinList (npg_pins);

  bytes_written = FLWriteInt32 (npg_pins);              // write number of pins
  for (int pin_index = 0; pin_index < npg_pins; pin_index++)
    {
      int tbl_size=0;
      int pin = pg_pins[pin_index];
      
      EV_IdTransitTbl* pin_cell_trans_tbl = cell_tbl->GetTransitionTable(pin);
      if (pin_cell_trans_tbl == NULL)
	bytes_written += FLWriteInt32(tbl_size);
      else
	{
	  if(StandAlone == FALSE)
	    {
#if !defined(STAND_ALONE)
	      EV_IdTransitArray *local_cell_tbl = NULL;
	      int compressed_tbl_size = 0;
	      IdTransitCell *single_cell_trans = NULL;
	      int num_to_cells = 0;
	      
	      if ((local_cell_tbl = pin_cell_trans_tbl->GetIdTransitArrays()) != NULL) 
		{
		  tbl_size = pin_cell_trans_tbl->LargestDefined() + 1;
		  bytes_written += FLWriteInt32(tbl_size);	// write the table size 
		  
		  if (tbl_size > 0) 
		    {
		      for (int count = 0; count < tbl_size; count++) 
			{
			  if (!local_cell_tbl[count].IsNull())
			    compressed_tbl_size++;
			}
		      
		      bytes_written += FLWriteInt32(compressed_tbl_size);	// write the table size 
		      
		      for (int from_cell_index = 0; from_cell_index < tbl_size; from_cell_index++) 
			{
			  if ((single_cell_trans = local_cell_tbl[from_cell_index].GetArray()) != NULL) 		
			    {
			      int from_cellid = from_cell_index;
			      if (LocalToGlobalCellIds != NULL)
				{
				  // get the local cellid for this global cellid (All data in the .epf
				  // file is local, i.e., relative to that file, when the data is read
				  // back it is created as the global value).
				  from_cellid = (*LocalToGlobalCellIds)[pin].FindValue(from_cell_index);
				}
			      
			      bytes_written += FLWriteInt32(from_cellid);
			      num_to_cells = local_cell_tbl[from_cell_index].GetSize();
			      bytes_written += FLWriteInt32(num_to_cells);

			      IdTransitCell *cell_trans = single_cell_trans;
			      int created_cell_trans = FALSE;

			      // if LocalToGlobalCellIds != NULL, we are writing to the .epf file
			      // before we write the cell transitions they need to be converted 
			      // to the local cellids.
			      if (LocalToGlobalCellIds != NULL)
				{
				  cell_trans = new IdTransitCell[num_to_cells];
				  created_cell_trans = TRUE;
				  
				  // convert the global cellids to local cellids to write the transistions
				  // to the file.
				  for (int index = 0; index < num_to_cells; index++)
				    {
				  
				      int pgcellid = single_cell_trans[index].to_id;
				      
				      // get the local cellid for this global cellid (All data in the .epf
				      // file is local, i.e., relative to that file, when the data is read
				      // back it is created as the global value).
				      int cellid = pgcellid;
				      if (LocalToGlobalCellIds != NULL)
					cellid = (*LocalToGlobalCellIds)[pin].FindValue(pgcellid);
				      cell_trans[index].to_id = cellid;
				      cell_trans[index].usage = single_cell_trans[index].usage;
				    }
				}

			      if (num_to_cells > 0)
				bytes_written += FLWriteInt32Array((int32*)cell_trans, 2*num_to_cells);
			      
			      if (created_cell_trans)
				delete[] cell_trans;
			    } 
			}
		    }
		}
#endif // !defined(STAND_ALONE)
	    }
	  else
	    {
	      // write the data from the stand alone compiler version of the cell transitions object.
	      // The StandAlone version of this object is simply a 2d array whose contents is the
	      // usage for the from_cellid to to_cellid that it is indexed by. For example if the
	      // transition cellid 3 to cellid 4 has 10 usages, the obj[3][4] == 10. Because the
	      // data is stored differently than the non stand alone version we have to do some
	      // extra work to store it to the file in the same format.

#if defined(STAND_ALONE)

	      VIntArray** row_transitions;
	      int compressed_tbl_size = 0;
	      int num_to_cells = 0;
	      
	      if ((row_transitions = pin_cell_trans_tbl->GetArray()) != NULL) 
		{
		  int total_from_trans = pin_cell_trans_tbl->LargestDefined() + 1;
		  if (total_from_trans > 0)
		    {
		      // get the number from transitions that are contained in this
		      // array, and the largest used from transition.
		      for (int count = 0; count < total_from_trans; count++) 
			{
			  // check to see if this row is used 
			  if (row_transitions[count] != NULL)
			    {
			      VIntArray* to_trans = row_transitions[count];
			      if (to_trans->LargestDefined() >=  0)
				{
				  compressed_tbl_size++;
				  tbl_size = count+1;
				}
			    }
			}
		      
		      
		      bytes_written += FLWriteInt32(tbl_size);	// write the table size 
		      
		      if (tbl_size > 0) 
			{
			  
			  bytes_written += FLWriteInt32(compressed_tbl_size);	// write the table size 
			  
			  for (int from_cell_index = 0; from_cell_index < total_from_trans; from_cell_index++) 
			    {
			      if (row_transitions[from_cell_index] != NULL) 		
				{
				  VIntArray* to_trans = row_transitions[from_cell_index];
				  int total_to_cells = to_trans->LargestDefined() +1;
				  if (total_to_cells > 0)
				    {
				      
				      bytes_written += FLWriteInt32(from_cell_index);
				      
				      // get the number of to cells in this array that are used, the
				      // array contains the usage counts for each transistion from
				      // the from cell to the to_cell. The usage counts are stored
				      // at the to cell index. We need to write the to cell and to usage
				      // to the file.
				      int* to_cell_usages = to_trans->GetArray();
				      num_to_cells = 0;
				      int to_cell_index = 0;
				      for ( to_cell_index = 0; to_cell_index < total_to_cells; to_cell_index++)
					{
					  if (to_cell_usages[to_cell_index] > 0)
					    num_to_cells++;
					}
				      
				      bytes_written += FLWriteInt32(num_to_cells);
				      
				      // write the to_cell index and to_cell usage for each transition
				      for (to_cell_index = 0; to_cell_index < total_to_cells; to_cell_index++)
					{
					  int usage = to_cell_usages[to_cell_index];
					  if (usage > 0)
					    {
					      bytes_written += FLWriteInt32(to_cell_index);
					      bytes_written += FLWriteInt32(usage);
					    }
					}
				    } 
				}
			    }
			}
		    }	//  if ((row_transistions = pin_cell_trans_tbl->GetArray()) != NULL) 
		}
#endif // defined(STAND_ALONE)

	    }  // Stand alone compile
	}
    }
  
  return bytes_written;
}


//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void DNT_CellTransitionFileData::
DebugDump (FILE *file, int unsigned indent) const
	
{
    cell_tbl->DebugDump(file, indent);
    fprintf (file, "\n");
}

//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* DNT_CellTransitionFileData::
Id () const
	
{
    return "DNT_CellTransitionFileData";
}






// ------------------------------------- PatternAddrXrefData Class functions --------------------------------- 

//**************************************************************************
//  PatternAddrXrefData   : constructor for read/write 			    
//**************************************************************************

PatternAddrXrefData::
PatternAddrXrefData(const PatternAddrXref* xref, int number_dpm_vectors): 

  EVf_Section(EVf_PatternAddrXref_ID), 
  addr_xref((PatternAddrXref*)xref),
  num_dpm_vectors(number_dpm_vectors)

{ }


//**************************************************************************
//  PatternAddrXrefData   :  Destructor 					
//**************************************************************************

PatternAddrXrefData::
~PatternAddrXrefData()

{ }


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int PatternAddrXrefData::
FlexRead()

{
  int bytes_read = 0;
  EVf_Section::FlexRead();		  	           // read flex file section header
  int num_xref_entries = EVf_Section::GetValue1();
  int use_compression = EVf_Section::GetValue2();
  if (num_xref_entries == 0) return TRUE;

#if !defined(STAND_ALONE)
  // check if number of entries exceeds shared memory allocation limit
  if (num_xref_entries >= MAX_XREF_ENTRIES) {
    addr_xref->invalid = TRUE;
    return TRUE;
  }
#endif // !defined(STAND_ALONE)
  
  addr_xref->num_elements = num_xref_entries;
  addr_xref->use_compression = use_compression;
  
  int bytes_per_section = num_xref_entries * sizeof(int);
  
  addr_xref->Addrs.PreSize(num_xref_entries-1);               // pre size xref data
  if (use_compression)
    addr_xref->OrigEnd.PreSize(num_xref_entries-1);           // pre size xref data
  addr_xref->NewEnd.PreSize(num_xref_entries-1);              // pre size xref data

  int* addrs    = addr_xref->Addrs.GetArray();
  int* orig_end = addr_xref->OrigEnd.GetArray();
  int* new_end  = addr_xref->NewEnd.GetArray();
	
  bytes_read += FLReadInt32Array(addrs, num_xref_entries);	// read the sort array
  if (use_compression)
    bytes_read += FLReadInt32Array(orig_end, num_xref_entries);	// read the sort array
  bytes_read += FLReadInt32Array(new_end, num_xref_entries);	// read the sort array

  if (num_dpm_vectors > 0)
    bytes_read += FLReadInt32(num_dpm_vectors);

  return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file		
//**************************************************************************

int PatternAddrXrefData::
FlexWrite()

{

  int bytes_written = 0;
  int num_xref_entries = 0;
  int use_compression = FALSE;
  if (addr_xref != NULL)
    {
      num_xref_entries = addr_xref->num_elements;
      if (addr_xref->invalid) num_xref_entries = MAX_XREF_ENTRIES;
      use_compression = addr_xref->use_compression;
    }
  EVf_Section::SetValue1 (num_xref_entries);
  EVf_Section::SetValue2 (use_compression);
  EVf_Section::FlexWrite();		                                // write the section header
  
  if (num_xref_entries == 0) return (int)TRUE;

  // check if number of entries exceeds shared memory allocation limit - skip write
  if (num_xref_entries >= MAX_XREF_ENTRIES) {
#if defined (STAND_ALONE)
    printf("Warning: UNO Cross References deleted due to size\n");
#endif
    return TRUE;
  }
    
  int bytes_per_section = num_xref_entries *4;
  
  int* addrs = addr_xref->Addrs.GetArray();
  bytes_written += FLWriteInt32Array(addrs, num_xref_entries);

  if (use_compression)
    {
      int* orig_end = addr_xref->OrigEnd.GetArray();
      bytes_written += FLWriteInt32Array(orig_end, num_xref_entries);
    }
    
  int* new_end = addr_xref->NewEnd.GetArray();
  bytes_written += FLWriteInt32Array(new_end, num_xref_entries);

  if (num_dpm_vectors > 0)
    bytes_written += FLWriteInt32(num_dpm_vectors);
  
  return bytes_written;
}

//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void PatternAddrXrefData::
DebugDump (FILE *file, int unsigned indent) const
	
{
    addr_xref->DebugDump(file, indent);
    fprintf (file, "\n");
}

//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* PatternAddrXrefData::
Id () const
	
{
    return "PatternAddrXrefData";
}


// ------------------------------------- PatternEvoXrefData Class functions --------------------------------- 

//**************************************************************************
//  PatternEvoXrefData   : constructor for read/write 			    
//**************************************************************************

PatternEvoXrefData::
PatternEvoXrefData(const PatternEvoXref* xref): 

  PatternAddrXrefData((const PatternAddrXref*)xref)

{ }


//**************************************************************************
//  PatternEvoXrefData   :  Destructor 					
//**************************************************************************

PatternEvoXrefData::
~PatternEvoXrefData()

{ }


//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* PatternEvoXrefData::
Id () const
	
{
    return "PatternEvoXrefData";
}



// ------------------------------------- DefaultBackgroundData Class functions --------------------------------- 

//**************************************************************************
//  DefaultBackgroundData   : constructor for write using epc
//**************************************************************************

DefaultBackgroundData::
DefaultBackgroundData(const EVP_ScanSupportData* scan_support, EV_Pgid pins): 
    
    EVf_Section(EVf_DefaultBackground_ID), 
    scan_support_data((EVP_ScanSupportData*)scan_support),
    PinList(pins),
    LocalToGlobalCellIds(NULL),
    VectorIdLocalToGlobal(NULL),
    PatLV(NULL)
{
}

#if !defined(STAND_ALONE)
//**************************************************************************
//  DefaultBackgroundData   : constructor for read/write using envision 				
//**************************************************************************

DefaultBackgroundData::
DefaultBackgroundData(const EVP_ScanSupportData* scan_support,
		      EV_Pgid pins,
		      const Int2dArray* local_to_global_cells,
		      const IntArray* local_to_global_vectorids,
		      PatternLV* patlv):
    
    EVf_Section(EVf_DefaultBackground_ID), 
    scan_support_data((EVP_ScanSupportData*)scan_support),
    PinList(pins),
    LocalToGlobalCellIds((Int2dArray*)local_to_global_cells),
    VectorIdLocalToGlobal((IntArray*)local_to_global_vectorids),
    PatLV(patlv)

{
}
#endif


//**************************************************************************
//  DefaultBackgroundData   :  Destructor 					
//**************************************************************************

DefaultBackgroundData::
~DefaultBackgroundData()

{
}


//**************************************************************************
//  FlexRead : Read data from the file into the class members		
//**************************************************************************

int DefaultBackgroundData::
FlexRead()

{
  int bytes_read = 0;
#if !defined(STAND_ALONE)
  EVf_Section::FlexRead();				// read flex file section header
  int num_vectors = EVf_Section::GetValue1();
  int num_pins = EVf_Section::GetValue2();

  if (num_vectors == 0 || num_pins == 0) return (int)TRUE;

  int no_default = 0;
  bytes_read += FLReadInt32(no_default);       // read flag indicating no default background data

  // there better be just the background vector
  if (num_vectors > 1 || no_default)
      return (int)FALSE;

  int max_pgid = PinList.Largest();
  scan_support_data->Initialize(num_pins, num_vectors, max_pgid);
  int np;
  int* pin_list = PinList.GetPinList(np);

  // check for file corruption/incompatible pattern.
  if (np != num_pins) return -1;


  // Read the pin names that are contained by this object
  int index = 0;
  int16* pin_data = scan_support_data->GetBackgroundVectorData (index);
  // read the local cellids and convert them to global cellids
  for (int pin = 0; pin < num_pins; pin++) {
      int16 lcellid = 0;
      int pgid = pin_list[pin];
      bytes_read += FLReadInt16(lcellid);
      pin_data[pgid] = lcellid;
  }

  int* vecid_data = scan_support_data->GetVectorIdsData();
  // read the local vector ids and convert them to global 
  int lvecid = 0;
  bytes_read += FLReadInt32(lvecid);
  vecid_data[index] = (*VectorIdLocalToGlobal)[lvecid];

  const char* background_str = scan_support_data->GetBackgroundString(0);
  if (background_str == NULL || strlen(background_str) == 0) {
      // decompile the background vector string
      background_str = PatLV->GetBackgroundVectorString(pin_data);
      scan_support_data->SetBackgroundString(background_str, DEFAULT_BACKGROUND_ID);
      delete background_str;
  }
#endif
  return bytes_read;
}

//**************************************************************************
//  FlexWrite   : Write Data from the class members into the file		
//**************************************************************************

int DefaultBackgroundData::
FlexWrite()

{
  int bytes_written = 0;
    
  int num_vectors = 0;
  if (scan_support_data->GetDefaultDefined())
      num_vectors = 1;
  int num_pins = scan_support_data->GetNumPins();
  EVf_Section::SetValue1 (num_vectors);
  EVf_Section::SetValue2 (num_pins);
  EVf_Section::FlexWrite();				 // write the section header

  if (num_vectors == 0 || num_pins == 0) return (int)TRUE;

  int no_default = (scan_support_data->GetDefaultDefined() == 0);
  bytes_written += FLWriteInt32(no_default);  // write the size of the string
  int np;
  int* pin_list = PinList.GetPinList(np);

  // Write the list of pin names that are contained by this object.
  int16* pin_data;
  int index = 0;
  pin_data = scan_support_data->GetBackgroundVectorData(index);
  for (int pin = 0; pin < num_pins; pin++) {
      int pgid = pin_list[pin];
      int16 lcellid = pin_data[pgid];
      bytes_written += FLWriteInt16(lcellid);
  }

  // Write the list of vectorids.
  int* vecid_data;
  vecid_data = scan_support_data->GetVectorIdsData();
  int lvecid = vecid_data[index];
#if !defined(STAND_ALONE)
  lvecid = VectorIdLocalToGlobal->FindValue(vecid_data[index]);
#endif
  bytes_written += FLWriteInt32(lvecid);

  return bytes_written;
}


//**************************************************************************
//  DebugDump__vtl : Display pin data               			 
//**************************************************************************
void DefaultBackgroundData::
DebugDump (FILE *, unsigned int) const
	
{
}


//**************************************************************************
//  Id : Returns Name of the object						
//**************************************************************************
const char* DefaultBackgroundData::
Id () const
	
{
    return "DefaultBackgroundData";
}



// ------------------------------------- IdGWIDData Class functions --------------------------------- 

//==========================================================================
// This class is used to read and write the gwid content to  the .epf file
//==========================================================================

//------------------------------------------------------------------------
// Constructor used for writing data to the .epf file for STAND_ALONE
//------------------------------------------------------------------------
IdGWIDData::
IdGWIDData(const EVP_PerSliceIdSupport* id_support,
           const EVP_IDLookupTable* idgwids,
           const PerPinAliasMap* alias_map,
           const EV_Pgid lv_pins) :
    EVf_Section(EVf_IdGWID_ID),
    IdGwidTable((EVP_IDLookupTable*)idgwids),
    AliasMaps((PerPinAliasMap*) alias_map),
    WFTRefLocalToGlobal((IntArray*)NULL),
    LVPins(lv_pins),
    Cpgid (-1),
    ErrorMessage(NULL),
    FileError(FALSE),
    m_IdSupport((EVP_PerSliceIdSupport*)id_support)
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Constructor used for writing data to the .epf file from envision
//------------------------------------------------------------------------
IdGWIDData::
IdGWIDData(const EVP_PerSliceIdSupport* id_support,
           const IntArray* local_to_global_wftrefs, 
           const EVP_IDLookupTable* idgwids,
           const PerPinAliasMap* alias_map,
           const EV_Pgid lv_pins) :
    EVf_Section(EVf_IdGWID_ID),
    IdGwidTable((EVP_IDLookupTable*)idgwids),
    AliasMaps((PerPinAliasMap*) alias_map),
    WFTRefLocalToGlobal((IntArray*)local_to_global_wftrefs),
    LVPins(lv_pins),
    Cpgid (-1),
    ErrorMessage(NULL),
    FileError(FALSE),
    m_IdSupport((EVP_PerSliceIdSupport*)id_support)
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Constructor used for reading data from the .epf file.
//------------------------------------------------------------------------
  
IdGWIDData::
IdGWIDData(EVP_PerSliceIdSupport* id_support,
           const IntArray* local_to_global_wftrefs,
           const EVP_IDLookupTable* idgwids,
           const PerPinAliasMap* alias_map,
           int   cpgid,
           const EV_Pgid lv_pins) :
    EVf_Section(EVf_IdGWID_ID),
    AliasMaps((PerPinAliasMap*) alias_map),
    WFTRefLocalToGlobal((IntArray*)local_to_global_wftrefs),
    IdGwidTable((EVP_IDLookupTable*)NULL),
    LVPins(lv_pins),
    Cpgid (cpgid),
    ErrorMessage(NULL),
    FileError(FALSE),
    m_IdSupport(id_support)
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------
IdGWIDData::
~IdGWIDData() 
{
  if (ErrorMessage)
    delete[] ErrorMessage;
}

//------------------------------------------------------------------------
// Reads the data from the .epf file into the IdGWIDData object (passed in
// via the constructor).  Returns number of bytes read (0 if an error occured).
// Flag has been checked to see if GWID Enabled before writing - we won't 
// even be here if the flag is set to FALSE.
//------------------------------------------------------------------------

#include <alloca.h>
int IdGWIDData::
FlexRead() 
{
    int   bytes_read = 0;
    const char  *pattern_group = NULL;

#if !defined(STAND_ALONE)

    EV_Cpgid cpgid (Cpgid);
    pattern_group = cpgid.GetName();
  
#else
    int cpgid = 0;
#endif // !defined(STAND_ALONE)
  
    int debug = 0;
    char *envVar = getenv("IdGWIDData_Flex");
    if (envVar != NULL) debug = 1;
    if (debug) fprintf(stdout, "IdGWIDData::FlexRead()\n");

    EVf_Section::FlexRead();
    int containsGWIDs = EVf_Section::GetValue2();
    if (containsGWIDs == 0) {
        // GWID information expected but not seen.
        FileError = TRUE;
        ErrorMessage = new char[256];
        snprintf (ErrorMessage, 256, "Missing internal gwid information: Cell information from the table '%s' was expected but not seen in the compiled pattern.\n", pattern_group);
        return -1;
    }

    // read the number of GWIDs
    int num_gwids = 0;
    bytes_read += FLReadInt32(num_gwids);
    if (debug) fprintf(stdout, "  Reading Gwids:\n    num_gwids = %d\n", num_gwids);
    std::vector<int> l2g_lookup(num_gwids);
    int* gwid_ids = l2g_lookup.data();

    for (int index = 0; index < num_gwids; index++) {
        int lwftrefid = 0, lgwid = 0;
        bytes_read += FLReadInt32(lgwid);
        bytes_read += FLReadInt32(lwftrefid);
        int gwftrefid = (*WFTRefLocalToGlobal)[lwftrefid];
        if (debug) fprintf(stdout, "      Gwid[%2d] = lwftrefid = %d (%08x)", lgwid, lwftrefid, gwftrefid);

        int num_signal_pins = 0;
        int* pin_list = LVPins.GetPinList(num_signal_pins);
        int num_total_pins = (int)LVPins.Largest() +1;
        int aliasGrpIds[num_total_pins+1];
        memset(aliasGrpIds, 0xFF, sizeof(int)* num_total_pins+1);

        int   num_aliasgrp_pins = 0;
        bytes_read += FLReadInt32(num_aliasgrp_pins); 
        if (debug) fprintf(stdout, ", num_aliasgrp_pins = %d, { ", num_aliasgrp_pins);

        // check for file corruption problem
        if (num_signal_pins != num_aliasgrp_pins) {
            FileError = TRUE;
            ErrorMessage = new char[1024];
            snprintf (ErrorMessage, 1024, "Incomplete internal alias information: Cell data should be provided for all signals in the table '%s'. Currently there are %d pins and %d alias group ids.\n", pattern_group, num_signal_pins, num_aliasgrp_pins); 
            FileError = TRUE;
            return -1;
        }

        // read alias gpr chars per pin
        char groupaliases[num_aliasgrp_pins+1];
        bytes_read += FLReadInt8Array((int8*)groupaliases, num_aliasgrp_pins);

        // convert the alias chars into groupids.
        for (int pin_index = 0; pin_index < num_signal_pins; pin_index++) {
            char group_alias = groupaliases[pin_index];
            int pgid = pin_list[pin_index];
            int groupid = AliasMaps->GetAliasGroupId(pgid, group_alias);
            aliasGrpIds[pgid] = groupid;
            if (debug) fprintf(stdout, "%02x (%2d), ", groupaliases[pin_index], aliasGrpIds[pgid]);
        }

        int nameidv = -1;
#if !defined(STAND_ALONE)
        WFTRefID refid(gwftrefid);
        const char* wftrefname = refid.GetWFTRefName();
        EV_WFTNameId nameid(wftrefname, cpgid);
        nameidv = (int)nameid;
#endif // !defined(STAND_ALONE)
 
        EVP_IdGWID GwidId(nameidv, aliasGrpIds, num_total_pins);

        int global_gwid = GwidId.GetID();
        // update the local to global gwid lookup
        gwid_ids[lgwid] = global_gwid;
        if (debug) fprintf(stdout, " } = EVP_IdGWID(0x%08x)\n", global_gwid);
    }
    // Update the lookup table in the object
    m_IdSupport->SetLocalToGlobalIdLookup(l2g_lookup);

    // Step 2: Read the usage information
    int num_id_usage = 0;
    bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
    if (debug) fprintf(stdout, "  Reading UsageTable:\n    num_id_usage = %d", num_id_usage);
    std::vector<int> usage_counts(num_id_usage);
    int* usage_counts_array = usage_counts.data();
    bytes_read += FLReadInt32Array(usage_counts_array, num_id_usage);
    if (debug) {
        fprintf(stdout, ", Usage: { ");
        for (int di = 0; di < num_id_usage; ++di) {
            fprintf(stdout, "%d, ", usage_counts_array[di]);
        }
        fprintf(stdout, " }\n");
    }
    // Update the usage count table in the object
    m_IdSupport->SetIdUsageCount(usage_counts);

    // Step 3: For each DataRatio read the local ids.
    int num_unique_data_ratios = 0;
    bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
    if (debug) fprintf(stdout, "  Reading PerSlice Ids:\n    num_unique_data_ratios = %d\n", num_unique_data_ratios);
    for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
        int data_ratio = 0;
        bytes_read += FLReadInt32(data_ratio);  // read the data ratio
        if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
        int num_dr_local_ids = 0;
        bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
        if (debug) fprintf(stdout, ", num_dr_local_ids = %d, Data: { ", num_dr_local_ids);
        std::vector<int> slice_ids(num_dr_local_ids);
        int* DataSliceIdSetArray = slice_ids.data();
        for (int ii = 0; ii < num_dr_local_ids; ++ii) {
            int local_id = -1;
            bytes_read += FLReadInt32(local_id);  // read the local id
            if (debug) fprintf(stdout, "%2d, ", local_id);
            // Convert the local_id to global_id for storing in SliceIdSetArray
            if ((local_id >= 0) && (local_id < num_gwids)) {
                DataSliceIdSetArray[ii] = gwid_ids[local_id];
            } // if ((local_id >= 0) && ...)
        } // for (int ii = 0; ...)
        // Update the slice id table in the object
        m_IdSupport->SetDataSliceIdSet(data_ratio, slice_ids);
        if (debug) fprintf(stdout, " }\n");
    } // for (int dr_index = 0; ...)

    return bytes_read;
}


//------------------------------------------------------------------------
// Writes the data in the IdGWIDData object (passed in via the constructor)
// to the .epf file. Returns the number of bytes that were written.
// (0 if an error occured).
// Flag has been checked to see if GWID Enabled before writing - we won't 
// even be here if the flag is set to FALSE.
//------------------------------------------------------------------------
int IdGWIDData::
FlexWrite() 
{
    int bytes_written = 0;
    
    EVf_Section::FlexWrite();  // write the section header

    int debug = 0;
    char *envVar = getenv("IdGWIDData_Flex");
    if (envVar != NULL) debug = 1;
    if (debug) fprintf(stdout, "IdGWIDData::FlexWrite()\n");
  
    const int* gwidIds = NULL;
    int   number_of_gwids = 0;
    int   alias_group_id = -1;

    // Create alias map between aliasgrp id and alias
    typedef std::map<int, char> AliasGrpToChar;
    std::map<int, AliasGrpToChar> alias_mapid_to_lookup;

    int num_aliasmaps = AliasMaps->GetNumAliasMaps();
    for (int alias_map_index = 0; alias_map_index < num_aliasmaps; alias_map_index++) {
        const UNO_AliasMap* alias_map = AliasMaps->GetAliasMapByIndex(alias_map_index);
        if (alias_map != NULL) {
            int alias_mapid = alias_map->GetId();
            int num_groups = alias_map->GetNumberOfGroups();
            for (int group = 0; group < num_groups; group++) {
                char group_alias = alias_map->GetAlias(group, 0);
                int groupid = alias_map->AliasToAliasGroupId(group_alias);
                alias_mapid_to_lookup[alias_mapid][groupid] = group_alias;      
            }
        }
    }

    //-----------------------------------------------------------------------
    // Write out GWID information
    //-----------------------------------------------------------------------
// #if !defined(STAND_ALONE)
    const IntArray* LocalToGlobalGwidIds = &(m_IdSupport->GetLocalToGlobalIdLookup());
    number_of_gwids = LocalToGlobalGwidIds->LargestDefined() +1;
    if (number_of_gwids <= 0) {
        return -1;
    }
    gwidIds = LocalToGlobalGwidIds->GetArray();
// #else
//     number_of_gwids = IdGwidTable->GetNumberOfIds(); 
// #endif
    if (number_of_gwids >= 1) {
        int containsGWIDs = 1;
        EVf_Section::SetValue2(containsGWIDs);
    }

    bytes_written += FLWriteInt32(number_of_gwids); 
    if (debug) fprintf(stdout, "  Writing Gwids:\n    number_of_gwids = %d\n", number_of_gwids);
    for (int gwid_index = 0; gwid_index < number_of_gwids; gwid_index++) {
        int lwftrefid = 0;
        // create object from the global value in the local table
        EVP_IdGWID gwid(gwidIds[gwid_index]);  
// #if !defined(STAND_ALONE)
//         EVP_IdGWID gwid(gwidIds[gwid_index], EVP_ID_GWID);  
// #else
//         EVP_IdGWID gwid(gwid_index, EVP_ID_GWID);  
// #endif

        // get the global alias group id array contained in the GWID
        std::vector<int> gwid_data = gwid.GetData();
        int gwid_data_size = gwid_data.size();
        if (gwid_data_size == 0) continue;
        int num_values = gwid_data_size - 1; // Note: Last entry is wft_id
        int out_wft_id = gwid_data[gwid_data_size - 1];
        int* alias_grpids = gwid_data.data();
      
        // Write out the local gwid number
        bytes_written += FLWriteInt32(gwid_index);  // write the local gwid value out to the file
        if (debug) fprintf(stdout, "      Gwid[%2d] = gwid 0x%08x", gwid_index, gwid.GetID());

        //Translate local to global for this value.
#if !defined(STAND_ALONE)
        // the gwid contains a wftnameid need to convert this to a local wftrefid
        EV_WFTNameId nameid (out_wft_id);
        const char* wftrefname = nameid.GetName();
        WFTRefID wftrefid(wftrefname);
        int wftrefidv = (int)wftrefid;
        lwftrefid = WFTRefLocalToGlobal->FindValue(wftrefidv);
#else
        lwftrefid = out_wft_id;
#endif 
        bytes_written += FLWriteInt32(lwftrefid);  // write out local wftrefid
        if (debug) fprintf(stdout, ", lwftrefid = %d (%08x)", lwftrefid, out_wft_id);
   
        // Now write the first alias in the alias group for each pin.
        int num_signal_pins = 0;
        int* pin_list = LVPins.GetPinList(num_signal_pins);
        char alias_grpchars[num_signal_pins+1];
       
        // number of alias group ids to be written out
        bytes_written += FLWriteInt32(num_signal_pins);  
        if (debug) fprintf(stdout, ", num_signal_pins = %d, { ", num_signal_pins);

        // write out all the alias group id information - per pin entries
        for (int pin_index = 0; pin_index < num_signal_pins; pin_index++) {
            int pgid = pin_list[pin_index];
            int alias_grpid = alias_grpids[pgid];
            // convert the alias groupid into an alias character
            const UNO_AliasMap* aliasmap  = AliasMaps->GetAliasMap(pgid);
            if (aliasmap) {
                int aliasmapid = aliasmap->GetId();
                char groupalias = alias_mapid_to_lookup[aliasmapid][alias_grpid];
                alias_grpchars[pin_index] = groupalias;
                if (debug) fprintf(stdout, "%02x (%2d), ", groupalias, alias_grpid);
            }
        }
       
        bytes_written += FLWriteInt8Array((int8*)alias_grpchars, num_signal_pins);       // write the load variation name
        if (debug) fprintf(stdout, " }\n");
    }

    const IntArray& LToGIdLookup = m_IdSupport->GetLocalToGlobalIdLookup();
    int num_ids = LToGIdLookup.LargestDefined() + 1;

    // Step 2: Write the usage information
    const IntArray& IdUsageCount = m_IdSupport->GetIdUsageCount();
    const int* IdUsageCountArray = IdUsageCount.GetArray();
    bytes_written += FLWriteInt32(num_ids);  // write the length of usage data
    if (debug) fprintf(stdout, "  Writing UsageTable:\n    num_ids = %d", num_ids);
    bytes_written += FLWriteInt32Array((int *)IdUsageCountArray, num_ids);  // UsageCount must be same size as LToGIdLookup
    if (debug) {
        fprintf(stdout, ", Usage: { ");
        for (int di = 0; di < num_ids; ++di) {
            fprintf(stdout, "%d, ", IdUsageCountArray[di]);
        }
        fprintf(stdout, " }\n");
    }

    // Step 3: For each DataRatio save the local ids.
    std::vector<unsigned int> DataRatioVector = m_IdSupport->GetDataRatiosUsage();
    bytes_written += FLWriteInt32(DataRatioVector.size());  // write the number of unique data ratios
    if (debug) fprintf(stdout, "  Writing PerSlice Ids:\n    DataRatioVector.size() = %lu\n", DataRatioVector.size());
    for (std::vector<unsigned int>::const_iterator iter = DataRatioVector.begin(); iter != DataRatioVector.end(); ++iter) {
        int data_ratio = *iter;
        bytes_written += FLWriteInt32(data_ratio);  // write the data ratio
        if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
        const IntArray& DataSliceIdSet = m_IdSupport->GetDataSliceIdSet(data_ratio);
        int DataSliceIdSetSize = DataSliceIdSet.LargestDefined() + 1;
        int* DataSliceIdSetArray = DataSliceIdSet.GetArray();
        bytes_written += FLWriteInt32(DataSliceIdSetSize);  // write the number of data ratio local ids
        if (debug) fprintf(stdout, ", DataSliceIdSetSize = %d, Data: { ", DataSliceIdSetSize);
        // Convert global ids saved per slice to local ids for saving
        for (int ii = 0; ii < DataSliceIdSetSize; ++ii) {
            int local_id = m_IdSupport->GetLocalId(DataSliceIdSetArray[ii]);
            bytes_written += FLWriteInt32(local_id);  // write the local id
            if (debug) fprintf(stdout, "%2d, ", local_id);
        }
        if (debug) fprintf(stdout, " }\n");
    }

    return bytes_written;
}

//------------------------------------------------------------------------
// Displays the contents of the IdGWIDData object.
//------------------------------------------------------------------------
void IdGWIDData::
DebugDump(FILE *, unsigned int) const 
{
    // Pending
}

//------------------------------------------------------------------------
// Returns a string which contains the name of the object.
//------------------------------------------------------------------------
const char* IdGWIDData::
Id() const 
{
    return "IdGWIDData";
}


//==========================================================================
// This class is used to read and write the VectorID Table to the 
// .epf file  It is used for the Fusion tester.  
//==========================================================================

#if defined(STAND_ALONE)

//------------------------------------------------------------------------
// Constructor for Writing the VectorID table object (StandAlone). Writes
// all the ids in the vectorid object.
//------------------------------------------------------------------------
VectorIDData::
VectorIDData(const PatternLV* patlv, const EVP_IDLookupTable* vectorids, int enableGWIDs):
  EVf_Section(EVf_VectorId_ID),
  PatLV((PatternLV*)patlv),
  VectorIdTable((EVP_IDLookupTable*)vectorids),
  LToGVectorIDs(NULL),
  WFTRefLocalToGlobal (NULL),
  SHLocalToGlobal(NULL),
  Group(NULL),
  LocalToGlobalDomainGwidIds(NULL),
  GenerateGWIDS(enableGWIDs)
{
}

#else

//------------------------------------------------------------------------
// Constructor for Writing the VectorID table object (enVision). Writes
// the vector ids specified in the local_to_global array.
//------------------------------------------------------------------------
VectorIDData::
VectorIDData(const PatternLV* patlv,
	     const IntArray* wftref_local_to_global,
	     const EV_HeaderIdArray* shid_local_to_global,
	     const IntArray* local_to_global_groupids,
	     const IntArray* vectorid_local_to_global,
             const IntArray* local_to_global_domain_gwids,
             int enableGWIDs):

  EVf_Section(EVf_VectorId_ID),
  PatLV((PatternLV*)patlv),
  VectorIdTable(NULL),
  LToGVectorIDs((IntArray*)vectorid_local_to_global),
  WFTRefLocalToGlobal ((IntArray*)wftref_local_to_global),
  SHLocalToGlobal((EV_HeaderIdArray*)shid_local_to_global),
  Group(NULL),
  LocalToGlobalDomainGwidIds((IntArray*)local_to_global_domain_gwids),
  GenerateGWIDS(enableGWIDs)
{
}

//------------------------------------------------------------------------
// Constructor for Reading the VectorID table object
//------------------------------------------------------------------------
VectorIDData::
VectorIDData(IntArray* vectorid_local_to_global,  
	     const IntArray* wftref_local_to_global,
	     const EV_HeaderIdArray* shid_local_to_global,
	     const IntArray* local_to_global_groupids,
	     EVP_PatternGroup* pg,
             const IntArray* local_to_global_domain_gwids,
             int enableGWIDs):

  EVf_Section(EVf_VectorId_ID),
  PatLV(NULL),
  VectorIdTable(NULL),
  LToGVectorIDs(vectorid_local_to_global),
  WFTRefLocalToGlobal ((IntArray*)wftref_local_to_global),
  SHLocalToGlobal((EV_HeaderIdArray*)shid_local_to_global),
  Group(pg),
  LocalToGlobalDomainGwidIds((IntArray*)local_to_global_domain_gwids),
  GenerateGWIDS(enableGWIDs)
{
}

#endif // !defined(STAND_ALONE)


//------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------
VectorIDData::
~VectorIDData () 
  
{
}

//------------------------------------------------------------------------
// Reads the data from the .epf file into the vectorid table
//------------------------------------------------------------------------
int VectorIDData::
FlexRead() 
  
{
  int bytes_read = 0;
#if !defined(STAND_ALONE)

  EVf_Section::FlexRead();				// read flex file section header
  int containsGWIDs = EVf_Section::GetValue2();

  int num_VectorIDs = 0;

  // read the size of LocalToGlobal VectorIDid array
  bytes_read += FLReadInt32(num_VectorIDs);
  LToGVectorIDs->PreSize(num_VectorIDs);

  int* vectorids = LToGVectorIDs->GetArray();
  int groupid = FALSE;

  for (int index = 0; index < num_VectorIDs; index++)
    {

      int lwftrefid= 0, lheaderid= 0, local_domain_gwid = 0, global_domain_gwid = 0;
      // read the local wftrefname id
      bytes_read += FLReadInt32(lwftrefid);

      // Get the vectorid type, it is stored in the upper two bits of the
      // lwfterfid when the vector id info is written to disk.
      lwftrefid = lwftrefid & 0x7FFFFFFF;

      int wftnameidv;
      EV_WFTNameId wftnameid ;
      int odd_wftnameidv;
	  
      // read the local header id
      bytes_read += FLReadInt32(lheaderid);

	  
      // read the local odd wftrefid
      int odd_lwftrefid = -1;
      bytes_read += FLReadInt32(odd_lwftrefid);


      if (containsGWIDs == TRUE) {
         // read the local gwid 
         bytes_read += FLReadInt32(local_domain_gwid);
      }

      // create the wftrefid object, so we can get the wftref name
      WFTRefID wftrefid((*WFTRefLocalToGlobal)[lwftrefid]);
      const char* wftname = wftrefid.GetWFTRefName();
      
      // create the wftnameid object.
      wftnameid = EV_WFTNameId(wftname, Group->GetCpgid());
      
      if (GenerateGWIDS == TRUE) {
	 global_domain_gwid = (*LocalToGlobalDomainGwidIds)[local_domain_gwid];
	 if (global_domain_gwid == -1) { 
	     vectorids[index] = -1;
	     continue;
	 }
      }

      // get the SignalHeaderID
      EV_HeaderId headerid((*SHLocalToGlobal)[lheaderid]);

      // create the vectorid object.
      EVP_DomainGWID dgwidobj(global_domain_gwid);
      int dgwidobj_index = dgwidobj.GetIdIndex();
      EVP_VectorID vectorid (wftnameid, headerid, dgwidobj_index);

      int vectoridv = (int)vectorid;
      vectorids[index] = vectoridv;
    }

#endif // defined(STAND_ALONE)
  return bytes_read;
}

//------------------------------------------------------------------------
// Writes the data in the LVector object (passed in via the constructor)
// to the .epf file. Returns the number of bytes that were written.
// (0 if an error occured).
//------------------------------------------------------------------------
int VectorIDData::
FlexWrite() 
  
{
  int bytes_written = 0;
  EVf_Section::FlexWrite();				  // write the section header

  int size  = 0;
  const int* vectorids = NULL;
  //IntArray* local_to_global_wftrefid = NULL;

  if (GenerateGWIDS == TRUE) { 
     int containsGWIDs = 1; 
     EVf_Section::SetValue2(containsGWIDs);
  }

#if !defined(STAND_ALONE)
  // writing from enVision the number of vector ids is the size 
  // of the LToGVectorIDs array
  size = LToGVectorIDs->LargestDefined() +1;
  vectorids = LToGVectorIDs->GetArray();
  //local_to_global_wftrefid = WFTRefLocalToGlobal;
#else
  // writing from stand alone compiler, number of vector ids is 
  // the number of ids in the table.
  size = VectorIdTable->GetNumberOfIds();
  EVP_ID_Type id_type = VectorIdTable->GetType();
#endif // !defined(STAND_ALONE)


  // write the number of VectorIDnames that are contains in this group.
  bytes_written += FLWriteInt32(size);          

  // write out each of the VectorID Names used by this pattern group.
  for (int index = 0; index < size; index++)
    {
      const char* wftname = NULL;
      int lwftrefid = 0;
      int lheaderid = 0;
      EV_WFTNameId nameid;
      EVP_DomainGWID dgwid;

#if !defined(STAND_ALONE)
      // create the vectorid object (writing from enVision, get the global
      // vector id int, and create the vectorid object.
      EVP_VectorID vectorid(vectorids[index]);

      EV_HeaderId headerid;

      // get the contents of the object,
      vectorid.GetData(nameid, headerid, dgwid);
      
      // get the name of the wftref
      wftname = nameid.GetName();
      tr_assert (wftname != NULL);
      
      // get the wftrefid for this wftref name, then convert it to the local wftrefid
      // (the .epf file only contains local ids)
      WFTRefID wftrefid(wftname);
      lwftrefid = WFTRefLocalToGlobal->FindValue((int)wftrefid);
      
      // get the local headerid (header id relative to the pattern that this
      // object is being written to)
      lheaderid = SHLocalToGlobal->FindValue((int)headerid);


#else
      // create the vectorid object (write the stand alone object, create
      // the vectorid based on the index, and the type

      EVP_VectorID vectorid(index, id_type);
      EV_HeaderId local_headerid;

      // get the contents of the object (the StandAlone compiler creates the
      // vectorid with wftrefid and headerids (not wftnameid, and headerids)
      vectorid.GetData(nameid, local_headerid, dgwid);
      lwftrefid = (int)nameid;

      int num_headers = PatLV->GetNumSignalHeadersDefined();
      lheaderid = 0;
      int found = false;
      for (lheaderid = 0; lheaderid < num_headers && found == false; lheaderid++) {
	  EV_HeaderId sheaderid = PatLV->GetSignalHeadersId(lheaderid);
	  if (sheaderid == local_headerid) {
	      found = true;
	      break;
	  }
      }

#endif // !defined(STAND_ALONE)
      
      // write the contents of this vectorid
      // write the wftref name id
      bytes_written += FLWriteInt32(lwftrefid);          

      // write the lheader name id
      bytes_written += FLWriteInt32(lheaderid);          
      
      // write the odd wftrefid
      int odd_lwftrefid = -1;
      bytes_written += FLWriteInt32(odd_lwftrefid);          

      if (GenerateGWIDS == TRUE) {
	 int ldgwid = 0;
#if !defined(STAND_ALONE)
	 ldgwid = LocalToGlobalDomainGwidIds->FindValue(dgwid.GetID());
#else
	 ldgwid = dgwid.GetIdIndex();
#endif
         // write the lheader name id
         bytes_written += FLWriteInt32(ldgwid);
      }
    }

  return bytes_written;
}


//------------------------------------------------------------------------
// Displays the contents of the wftlookup object.
//------------------------------------------------------------------------
void VectorIDData::
DebugDump(FILE*, unsigned int) const 
  
{
}

//------------------------------------------------------------------------
// Returns a string which contains the name of the object.
//------------------------------------------------------------------------
const char* VectorIDData::
Id() const 
  
{
  return "VectorIDData";
}


//==========================================================================
// This class is used to read/write the PatRefReqTable info from/to the
// .efp file. When the pattern is compiled by the StandAlone pattern compiler
//  a PatRefReqTable is generated for each wftrefid used by the pattern.
// These tables are written to the .epf file by this class. When the pattern
// object is read from enVision, the PatRefReqTable is transformed into 
// the WFTids list in the pattern object. The FlexRead method will create
// the wftids list from the data in the file.
//==========================================================================



//------------------------------------------------------------------------
// Constructor to write the PatRefReqTable list to the .epf file from
// the StandAlone Compiler.
//------------------------------------------------------------------------
PatRefReqListData::
PatRefReqListData(EV_Pgid pins, 
                  const VirtVPtr2dArray* pat_ref_req_list,
                  int enableGWIDs) :
    EVf_Section(EVf_PatRefReqTable_ID),
    PinList(pins),
    LocalToGlobalCellIds(NULL),
    WFTRefLocalToGlobal(NULL),
    LocalToGlobalGwidIds(NULL),
    LocalToGlobalAliasGrpIds(NULL),
    PatRefReqList((VirtVPtr2dArray*)pat_ref_req_list),
    WFTidList(NULL),
    Group(NULL),
    ParentPattern(NULL),
    NumUserPins(0),
    FileError(FALSE),
    ReadOnlyUsageCounts(FALSE),
    GenerateGWIDS(enableGWIDs),
    IdGwidTable(NULL)
{
    // Intentionally left blank
}

#if !defined(STAND_ALONE)

//------------------------------------------------------------------------
// Constructor to write the PatRefReqTable list to the .epf file from
// the enVision process.
//------------------------------------------------------------------------
PatRefReqListData::
PatRefReqListData(EV_Pgid pins, 
                  const Int2dArray* local_to_global_cells,
                  const IntArray* local_to_global_wftrefs,
                  const IntArray* local_to_global_groupids_wftref,
                  const IntArray* local_to_global_gwids,
                  const EV_WFTidArray* wftid_list,
                  int   enableGWIDs) :
    EVf_Section(EVf_PatRefReqTable_ID),
    PinList(pins),
    LocalToGlobalCellIds((Int2dArray*)local_to_global_cells),
    WFTRefLocalToGlobal((IntArray*)local_to_global_wftrefs),
    LocalToGlobalGwidIds((IntArray*)local_to_global_gwids),
    LocalToGlobalAliasGrpIds(NULL),
    PatRefReqList(NULL),
    WFTidList((EV_WFTidArray*)wftid_list),
    Group(NULL),
    ParentPattern(NULL),
    NumUserPins(0),
    FileError(FALSE),
    ReadOnlyUsageCounts(FALSE),
    GenerateGWIDS(enableGWIDs),
    IdGwidTable(NULL)
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Constructor to Read the PatRefReqTable
//------------------------------------------------------------------------
PatRefReqListData::
PatRefReqListData(EV_Pgid pins, 
                  const Int2dArray* local_to_global_cells,
                  const IntArray* local_to_global_wftrefs,
                  const IntArray* local_to_global_groupids_wftref,
                  const IntArray* local_to_global_gwids,
                  const IntArray* local_to_global_aliasgrpids,
                  int num_user_pins,
                  const EVP_PatternGroup* group, 
                  const PatternLV* parent_pattern,
                  EV_WFTidArray* wftid_list,
                  boolean read_usage_counts_only,
                  int enableGWIDs,
                  const EVP_IDLookupTable* idgwids) :
    EVf_Section(EVf_PatRefReqTable_ID),
    PinList(pins),
    LocalToGlobalCellIds((Int2dArray*)local_to_global_cells),
    WFTRefLocalToGlobal((IntArray*)local_to_global_wftrefs),
    LocalToGlobalGwidIds((IntArray*)local_to_global_gwids),
    LocalToGlobalAliasGrpIds((IntArray*)local_to_global_aliasgrpids),
    PatRefReqList(NULL),
    WFTidList(wftid_list),
    Group((EVP_PatternGroup*)group),
    ParentPattern((PatternLV*)parent_pattern),
    NumUserPins(num_user_pins),
    FileError(FALSE),
    ReadOnlyUsageCounts(read_usage_counts_only),
    GenerateGWIDS(enableGWIDs),
    IdGwidTable((EVP_IDLookupTable*)idgwids)
{
    // Intentionally left blank
}

#endif // !defined(STAND_ALONE)

//------------------------------------------------------------------------
// Destructor
//------------------------------------------------------------------------
PatRefReqListData::
~PatRefReqListData()
{
    // Intentionally left blank
}

//------------------------------------------------------------------------
// Reads the PatRefReqTables from the .epf file and creates the wftid list
// which corresponds to this data. Returns number of bytes read (0 if an error occured).
//------------------------------------------------------------------------
int PatRefReqListData::
FlexRead()
{
    int bytes_read = 0;
#if !defined(STAND_ALONE)
    EVP_GCellID::EnableCache ();                                // no reason not to enable this cache
    EVf_Section::FlexRead();                            // read flex file section header
    int containsGWIDs = EVf_Section::GetValue2();
    char *envVar = getenv("PatRefReqListData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "PatRefReqListData::FlexRead()\n  containsGWIDs = %d\n", containsGWIDs);

    int num_tables = 0;

    int num_pins = 0;
    int num_pins_comp = 0;
    int *pin_list = PinList.GetPinList (num_pins);
    int num_total_pins = (int)PinList.Largest() +1;
    EV_Cpgid cpgid = Group->GetCpgid();

    // read the size of wftid array
    bytes_read += FLReadInt32(num_tables);
    if (debug) fprintf(stdout, "  num_tables = %d\n", num_tables);
    WFTidList->PreSize(num_tables);

    // if mux mode pattern, create reverse lookup (mux pgid to user pgid)
    int* mux_pin_to_user_pin = NULL;

    std::vector<EVP_PatRefReqTable*> myArray(num_tables);

    for (int index = 0; index < num_tables; index++) {
        EV_WFTid wftid;
      
        // read the local wftrefid 
        int lwftrefid = 0;
        bytes_read += FLReadInt32(lwftrefid);
        if (debug) fprintf(stdout, "    lwftrefid = %d\n", lwftrefid);
        int wftrefv = (*WFTRefLocalToGlobal)[lwftrefid];
        WFTRefID wftrefid(wftrefv);
      

        // get the wftref name
        const char* wftrefname = wftrefid.GetWFTRefName();

        // read the data ratio 
        int data_ratio = 0;
        bytes_read += FLReadInt32(data_ratio);
        if (debug) fprintf(stdout, "    data_ratio = %d\n", data_ratio);

        // create the wftid for this object.
        wftid = EV_WFTid(wftrefname, cpgid, ParentPattern, data_ratio);

        (*WFTidList)[index] = wftid; 
      
        EV_WFTData* wftdata = wftid.GetData();
        tr_assert(wftdata != NULL);  

        EVP_PatRefReqTable& reftable = wftdata->GetPatRefReqTable();
        wftdata->SetSegmentNumber(ParentPattern->GetSegmentId());

        bytes_read += FLReadInt32(num_pins_comp);
        if (debug) fprintf(stdout, "    num_pins_comp = %d\n", num_pins_comp);
        if (num_pins != num_pins_comp) {
            FileError = TRUE;
            EVP_GCellID::DisableCache ();
            return -1;
        }

        if (ReadOnlyUsageCounts == FALSE)
            reftable.InitializeGCellIds(num_total_pins);
        else
            reftable.InitializeUsageCounts();

        for (int pin_index = 0; pin_index < num_pins; pin_index++) {
          
            int num_cellids = 0;
            bytes_read += FLReadInt32(num_cellids);  // read the number of cellids contained by this pin
          
            if (num_cellids > 0) {
                if (debug) fprintf(stdout, "      pin_index = %d, num_cellids = %d { ", pin_index, num_cellids);
                int pin = pin_list[pin_index];
                if (num_cellids > 0) {
                    /*int src_pin = pin;
                    if (pin_index >= NumUserPins)
                        src_pin = mux_pin_to_user_pin[pin];*/

                    if (ReadOnlyUsageCounts == FALSE)
                        reftable.PreSizeGCellIdList(pin, num_cellids);
                    else
                        reftable.PreSizeGCellUsageList(pin, num_cellids);

                    int* cellids = reftable.GetGCellIDList(pin);
                    int* usage_counts = NULL;
                  
                    if (ReadOnlyUsageCounts)
                        usage_counts = reftable.GetGCellUsageList(pin);
                  
                    for (int cell = 0; cell < num_cellids; cell++)  {
                        int usage = 0;
                        int gcellid = 0;
                        // read the normal mode gcell from the .epf file
                      
                        int cellid = 0;
                      
                        int lcellid = 0;
                        bytes_read += FLReadInt32(lcellid);  // read the CellIDs
                      
                        // invalid lcellid, the pattern file is corrupt and needs to be recompiled.
                        if (lcellid == -1) {
                            FileError = TRUE;
                            EVP_GCellID::DisableCache ();
                            return -1;
                        }

                        bytes_read += FLReadInt32(usage);   // read the usage
                        if (debug) fprintf(stdout, "%d (%d), ", lcellid, usage);
                      
                        EVP_GCellType gcell_type(lcellid & EVP_GCELL_TYPE_MASK);
                        EVP_IdContentType gcell_content = gcell_type.GetTypeContent();
                      
                        // get the global cellid corresponding to this local cellid.
                        cellid = (*LocalToGlobalCellIds)[pin][lcellid & EVP_GCELL_CELL_MASK];

                        // invalid lceilid, the pattern file is corrupt and needs to be recompiled.
                        if (cellid == -1) {
                            // cellid is used in the PatRefReq but not in the CellTable thus they
                            // are out of sync somehow, and the file is corrupt.
                            FileError = TRUE;
                            EVP_GCellID::DisableCache ();
                            return -1;
                        }
                      
                        // now create global cellids from the cpgid and the cellid.
                        EVP_GCellID gcell_id(cellid, cpgid, gcell_type);
                        gcellid = (int)gcell_id;
                        cellids[cell] = gcellid;
                      
                        if (ReadOnlyUsageCounts)
                            usage_counts[cell] = usage;
                    }
                  
                    // sort the Cellids and Usages by the Cellid
                    if (num_cellids > 1)
                        reftable.Sort(pin);
                }
                if (debug) fprintf(stdout, "}\n");
            }
        } // for (int pin_index = 0; ...)

        // Save off reftables for GwidList generation later
        if (GenerateGWIDS && containsGWIDs) {
            myArray[index] = &reftable;
        }
    } // for (int index = 0; ...)
    EVP_GCellID::DisableCache ();
  
    // Check Flag for GWID Enabled before reading
    if (GenerateGWIDS && containsGWIDs) {
        if (debug) fprintf(stdout, "  Reading GWID information:\n    num_tables = %d\n", num_tables);
        // Read GWID information next
        int number_of_gwids = 0;
        int lgwid = 0;
        int usage = 0;
        int lwftrefid = 0;
        int aliasgrpid = 0;
        int num_aliasgrps = 0;
        int current_gwid = 0;
      
        for (int j = 0; j < num_tables; j++) {
          
            bytes_read += FLReadInt32(number_of_gwids);
            if (debug) fprintf(stdout, "      [%2d] number_of_gwids = %d\n", j, number_of_gwids);
          
            // Store the array in the PatRefReqTable
            EVP_PatRefReqTable* mytable = myArray[j];
            IntArray *gwidList = mytable->GetGwidList();
            gwidList->PreSize(number_of_gwids);
            IntArray *gwidListUsages = mytable->GetGwidListUsages();
            gwidListUsages->PreSize(number_of_gwids);
          
            // Stuff the new global GWID into the GwidList.
            for (int i = 0; i < number_of_gwids; i++) {
                bytes_read += FLReadInt32(lgwid);
                current_gwid = (*LocalToGlobalGwidIds)[lgwid];
                int location = gwidList->FindValue(current_gwid);
                int loc = location;
                if (loc < 0 ) { // only want it once in the list
                    (void)mytable->AddGwidToList(current_gwid, location, loc, false); 
                }
                // Adding the gwid to the list automatically bumps the usage count
                // so account for this here.
                bytes_read += FLReadInt32(usage);
                if (debug) fprintf(stdout, "        lgwid = %d, usage = %d\n", lgwid, usage);
                mytable->MergeGwidIdUsages(location,usage); 
              
                // Now make sure the global lookup table has the right usage count for the gwid.
                // Global table usage was set to 1 when the gwid was made originally so account
                // for that intial setting just once - when we add it to our list.
                usage = (loc < 0) ? usage-1 : usage;
                EVP_IdGWID gwidobj(current_gwid);
                int gwid_index = gwidobj.GetIdIndex();
                IdGwidTable->GetIdToDataContents(gwid_index)->IncUsage(usage);
            } // for (int i = 0; ...)
        } // for (int j = 0; ...)
    } // if (GenerateGWIDS && containsGWIDs)
#endif // !defined(STAND_ALONE)
    return bytes_read;
}

//------------------------------------------------------------------------
// Writes the data in the PatRefReqTable (STAND_ALONE) or the wftid list
// to the .epf file. Returns the number of bytes that were written.
// (0 if an error occured).
//------------------------------------------------------------------------
int PatRefReqListData::
FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite();                     // write the section header
    char *envVar = getenv("PatRefReqListData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "PatRefReqListData::FlexWrite()\n");

    int number_of_gwids = 0;
#if !defined(STAND_ALONE)
    number_of_gwids = LocalToGlobalGwidIds->LargestDefined() +1;
    if (number_of_gwids == 0) GenerateGWIDS = FALSE;
#endif
    if (GenerateGWIDS) {
        int containsGWIDs = 1;
        EVf_Section::SetValue2(containsGWIDs);
        if (debug) fprintf(stdout, "  containsGWIDs = %d\n", containsGWIDs);
    }

    int num_tables = 0;
    int ref_table_index = 0;
    int data_ratio = 0;

    // First get total number of wftids, the wftids for STAND_ALONE are stored in a 2d array
    // per data_ratio and per wftrefid, the wftids for non STAND_ALONE are stored in a 1d array.
#if !defined(STAND_ALONE)
    num_tables = WFTidList->LargestDefined() +1;
    int num_wftrefs = num_tables;
    std::vector<EVP_PatRefReqTable*> myArray(num_wftrefs);
#else
    // The PatRefReqList is a 2d array which contains PatRefReqTables per DataRatio
    // and per wftref id.  Get the total number of wftids to write out to the file.

    int num_data_ratios = PatRefReqList->LargestDefined() +1;
    for (data_ratio = 0; data_ratio < num_data_ratios; data_ratio++) {
        VirtVPtrArray& patrefreqs = (*PatRefReqList)[data_ratio];
        int num_lwftids = patrefreqs.LargestDefined() +1;
        for (int lwftrefid = 0; lwftrefid < num_lwftids; lwftrefid++) {
            EVP_PatRefReqTable* preqtable = (EVP_PatRefReqTable*)patrefreqs[lwftrefid].dref();
            if (preqtable != NULL && preqtable->GetNumPins() >0)
                num_tables++;
        }
    }
    std::vector<SAC_PatRefReqTable*> myArray(num_tables);
#endif // !defined(STAND_ALONE)

    int num_pins = 0;
    int *pin_list = PinList.GetPinList (num_pins);
  
    // write the number of pat ref req tables that are contained in the file.
    bytes_written += FLWriteInt32(num_tables);
    if (debug) fprintf(stdout, "  num_tables = %d\n", num_tables);

    int wftref_group_nameid =0;
#if !defined(STAND_ALONE)

    for (int index = 0; index < num_wftrefs; index++) {
        // get the PatRefReqTable for the specified index
        EVP_PatRefReqTable* reqtable = NULL;
      
        EV_WFTid wftid = (*WFTidList)[index];
        EV_WFTData* wftdata = wftid.GetData();
        tr_assert(wftdata != NULL);
        const char* wftname = wftdata->GetName();
        WFTRefID wftrefid(wftname);
        wftref_group_nameid = WFTRefLocalToGlobal->FindValue((int)wftrefid);
        data_ratio = wftdata->GetDataRatio();
        reqtable = &wftdata->GetPatRefReqTable();
#else

    for (data_ratio = 0; data_ratio < num_data_ratios; data_ratio++) {
        VirtVPtrArray& patrefreqs = (*PatRefReqList)[data_ratio];
        int num_lwftids = patrefreqs.LargestDefined() +1;
        for (int lwftrefid = 0; lwftrefid < num_lwftids; lwftrefid++) {
            EVP_PatRefReqTable* reqtable = (EVP_PatRefReqTable*)patrefreqs[lwftrefid].dref();
            if (reqtable == NULL || reqtable->GetNumPins() == 0) continue;
            wftref_group_nameid = lwftrefid;
      
#endif // !defined(STAND_ALONE)

            // Save off pointer to the req table
            myArray[ref_table_index++] = reqtable;

            // write the local wftrefid to the file.
            bytes_written += FLWriteInt32 (wftref_group_nameid);
            if (debug) fprintf(stdout, "    wftref_group_nameid = %d\n", wftref_group_nameid);

            // write the data_ratio to the file.
            bytes_written += FLWriteInt32 (data_ratio);
            if (debug) fprintf(stdout, "    data_ratio = %d\n", data_ratio);

            bytes_written += FLWriteInt32(num_pins);                 // write the wftrefid of the waveform reference
            if (debug) fprintf(stdout, "    num_pins = %d\n", num_pins);

            // write the list of cellids for each pin 
            for (int pin_index = 0; pin_index < num_pins; pin_index++) {
                // first create a list of pattern group cellids, extract the
                // cellid from the global cellid and then write the cellid list and
                // the usage counts to the file.
              
                int pin = pin_list[pin_index];
                int num_cellids = 0;
                int* gcellid_usage = NULL;

#if !defined(STAND_ALONE)
                num_cellids = reqtable->GetNumGCellIdsUsed(pin);
#else
                // to find the number of cellids used we need to look at the array
                // and find all cellids which have usage counts > 0.
                int num_cells_used  = reqtable->GetNumCellIdsUsed(pin);
                if (num_cells_used > 0) {
                    gcellid_usage = reqtable->GetCellIDList(pin);
                    for (int cindex =0; cindex < num_cells_used; cindex++) {
                        if (gcellid_usage[cindex] > 0)
                            num_cellids++;
                    }
                }
#endif // !defined(STAND_ALONE)

                bytes_written += FLWriteInt32(num_cellids);       // write the number of cellids
                if (num_cellids > 0) {
                    if (debug) fprintf(stdout, "      pin = %d, num_cellids = %d { ", pin, num_cellids);

#if !defined(STAND_ALONE)
                    gcellid_usage = reqtable->GetGCellUsageList(pin);
                    int* gcellid_list = reqtable->GetGCellIDList(pin);
#endif // !defined(STAND_ALONE)

                    int current_cell = 0;
                    for (int cell = 0; cell < num_cellids; cell++)  {
                        int usage = 0;
                        int cellid = 0;
                        EVP_GCellType gcell_type;
                        int gcell_typev = 0;
                        //EVP_IdContentType id_content;

#if !defined(STAND_ALONE)
                        usage = gcellid_usage[cell];
                        // get the pattern group cellid for this gcellid.
                        EV_Cpgid cpgidv;
                        int pgcellid = 0;
                        EVP_GCellID gcellid(gcellid_list[cell]);
                        gcellid.GetData(pgcellid, cpgidv, gcell_type);
                        //id_content = gcell_type.GetTypeContent();
                        gcell_typev = (int)gcell_type;

                        // get the local cellid for this global cellid (All data in the .epf
                        // file is local, i.e., relative to that file, when the data is read
                        // back it is created as the global value).
                        cellid = (*LocalToGlobalCellIds)[pin].FindValue(pgcellid);
#else
                        while (gcellid_usage[current_cell] == 0)
                            current_cell++;

                        // the index is the coded cellid, the contents is the usage count
                        // of that id.
                        usage = gcellid_usage[current_cell];

                        // decode the cell id
                        cellid = current_cell >> EVP_GCELL_TYPE_SIZE;

                        // get the cell type
                        gcell_typev = current_cell & SAC_GCELL_TYPE_MASK;
                        if (gcell_typev != 0) {
                            // the gcell type bits are stored in bits 28..31 in the file.
                            gcell_typev = (gcell_typev << 28);
                        }

                        gcell_type = EVP_GCellType(gcell_typev);
                        //id_content = gcell_type.GetTypeContent();

                        current_cell++;

#endif // !defined(STAND_ALONE)

                        if (gcell_typev != 0)
                            cellid |= gcell_typev;
                  
                        bytes_written += FLWriteInt32(cellid);       // write the pattern group cellid
                        bytes_written += FLWriteInt32(usage);        // write the usage count
                        if (debug) fprintf(stdout, "%d (%d), ", cellid, usage);
                    }
                    if (debug) fprintf(stdout, "}\n");
                }
            } // for (int pin_index = 0; ...)
        }
#if defined (STAND_ALONE)
    }
#endif

    if (GenerateGWIDS) {
        // write the Gwid information stored in the PatRefReqTable object
        // TBD:  check Flag for GwidEnabled before writing information out
        if (debug) fprintf(stdout, "  Writing GWID information:\n    number of pat ref req tables = %d\n", num_tables);
        for (int table_index = 0; table_index < num_tables; table_index++) {
            // write out number of tables we have gwid information in.
#if defined(STAND_ALONE)
            SAC_PatRefReqTable* mytable = myArray[table_index];
#else
            EVP_PatRefReqTable* mytable = myArray[table_index];
#endif
            const IntArray* gwidList = mytable->GetGwidList();
            const IntArray* gwidListUsages = mytable->GetGwidListUsages();
            int* arrayOfGwids = gwidList->GetArray();
            int* arrayOfGwidUsages = gwidListUsages->GetArray();
            
            int listSize = (gwidList->LargestDefined()) + 1;
            int listSizeUsages = (gwidListUsages->LargestDefined()) + 1;

            // check for file corruption problem
            if (listSize != listSizeUsages) return -1;
   
            // how many gwids are contained in the array
            bytes_written += FLWriteInt32(listSize);   
            if (debug) fprintf(stdout, "      PatRefReqTable[%2d] contains %d gwids in the GwidList\n", table_index, listSize);

            // Write out local gwid number for entire list.
            int lgwid = -1;
            for (int gwid_index = 0; gwid_index < listSize; gwid_index++) {
                int global_gwid = arrayOfGwids[gwid_index];   
                int usage = arrayOfGwidUsages[gwid_index];   

                if (global_gwid == -1) continue;
                EVP_IdGWID ggwid(global_gwid);
#if defined(STAND_ALONE)
                lgwid = ggwid.GetIdIndex();
#else
                lgwid = LocalToGlobalGwidIds->FindValue(global_gwid);
             
#endif 
                bytes_written += FLWriteInt32(lgwid);   
                bytes_written += FLWriteInt32(usage);   
                if (debug) fprintf(stdout, "        [%2d]local gwid number = %d and usage count = %d\n", gwid_index, lgwid, usage);
            } // for (int gwid_index = 0; ...)
        } // for (int table_index = 0; ...)
    } // if (GenerateGWIDS)
    return bytes_written;
}


//------------------------------------------------------------------------
// Displays the contents of the PatRefReq table object.
//------------------------------------------------------------------------
void PatRefReqListData::
DebugDump(FILE *, unsigned int) const 
{
    // Not implemented yet
}

//------------------------------------------------------------------------
// Returns a string which contains the name of the object.
//------------------------------------------------------------------------
const char* PatRefReqListData::
Id() const 
{
    return "PatRefReqListData";
}
  


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// *****************************************************************************
// class PSelIdData implementation
// *****************************************************************************

// constructor to write pattern select data to the file
PSelIdData::PSelIdData(const PatternLV* parent, const EVP_PerSliceIdSupport* id_support) :
    EVf_Section(EVf_IdPSel_ID),
    m_Parent(parent),
    m_IdSupport((EVP_PerSliceIdSupport*)id_support),
    m_FileError(0),
    m_ErrorMessage()
{
    // Intentionally left blank
}

// constructor to read pattern select data from the file
PSelIdData::PSelIdData(const PatternLV* parent, EVP_PerSliceIdSupport* id_support) :
    EVf_Section(EVf_IdPSel_ID),
    m_Parent(parent),
    m_IdSupport(id_support),
    m_FileError(0),
    m_ErrorMessage()
{
    // Intentionally left blank
}

PSelIdData::~PSelIdData()
{
    // Intentionally left blank
}

int PSelIdData::FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();    // read section header
    int lIdRev = EVf_Section::GetValue2();
    char *envVar = getenv("PSelIdData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "PSelIdData::FlexRead() for Pattern: %s\n", m_Parent->GetName());
    if (debug) fprintf(stdout, "  lIdRev = %d\n", lIdRev);

    EV_Pgid LVPins = m_Parent->GetLVPins();
    int num_signal_pins = 0;
    int* pin_list = LVPins.GetPinList(num_signal_pins);

    if (lIdRev == 1) {
        // Step 1: Read data values for each pattern select used
        int num_ids = 0;
        bytes_read += FLReadInt32(num_ids);
        if (debug) fprintf(stdout, "  Reading LToGLookup:\n    num_ids = %d\n", num_ids);
        std::vector<int> l2g_lookup(num_ids);
        int* LToGIdLookupArray = l2g_lookup.data();
        for (int ii = 0; ii < num_ids; ++ii) {
            int data_length = 0;
            bytes_read += FLReadInt32(data_length);
            if (debug) fprintf(stdout, "    [%2d] data_length = %d", ii, data_length);
            std::vector<int> id_data;
            id_data.resize(data_length, -1);
            int *id_data_array = id_data.data();
            bytes_read += FLReadInt32Array((int*)id_data_array, data_length);
            if (debug) {
                fprintf(stdout, ", data: { ");
                for (int di = 0; di < data_length; ++di) {
                    fprintf(stdout, "%2d, ", id_data_array[di]);
                }
                fprintf(stdout, " }");
            }

	    int largestPin = LVPins.Largest();
	    std::vector<int> pselidData;
	    pselidData.resize(largestPin+1, -1);
	    int* pselid_array = pselidData.data();

	    // now reorder the data by the pgid instead of pin_index;
	    for (int pin_index=0; pin_index < num_signal_pins; pin_index++) {
		int pin = pin_list[pin_index];
		int pselid = id_data_array[pin_index];
		pselid_array[pin] = pselid;
	    }	    


            // create global id object using its data
            EVP_PSELId Id(pselidData);
            if (debug) fprintf(stdout, " = EVP_PSELId(0x%08x)\n", Id.GetID());
            // put global ID at local index in LToGIdLookup
            LToGIdLookupArray[ii] = Id.GetID();
        } // for (int ii = 0; ...)
        // Update the lookup table in the object
        m_IdSupport->SetLocalToGlobalIdLookup(l2g_lookup);

        // Step 2: Read the usage information
        int num_id_usage = 0;
        bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
        if (debug) fprintf(stdout, "  Reading UsageTable:\n    num_id_usage = %d", num_id_usage);
        std::vector<int> usage_counts(num_id_usage);
        int* usage_counts_array = usage_counts.data();
        bytes_read += FLReadInt32Array(usage_counts_array, num_id_usage);
        if (debug) {
            fprintf(stdout, ", Usage: { ");
            for (int di = 0; di < num_id_usage; ++di) {
                fprintf(stdout, "%d, ", usage_counts_array[di]);
            }
            fprintf(stdout, " }\n");
        }
        // Update the usage count table in the object
        m_IdSupport->SetIdUsageCount(usage_counts);

        // Step 3: For each DataRatio read the local ids.
        int num_unique_data_ratios = 0;
        bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
        if (debug) fprintf(stdout, "  Reading PerSlice Ids:\n    num_unique_data_ratios = %d\n", num_unique_data_ratios);
        for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
            int data_ratio = 0;
            bytes_read += FLReadInt32(data_ratio);  // read the data ratio
            if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
            int num_dr_local_ids = 0;
            bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
            if (debug) fprintf(stdout, ", num_dr_local_ids = %d, Data: { ", num_dr_local_ids);
            std::vector<int> slice_ids(num_dr_local_ids);
            int* DataSliceIdSetArray = slice_ids.data();
            for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                int local_id = -1;
                bytes_read += FLReadInt32(local_id);  // read the local id
                if (debug) fprintf(stdout, "%2d, ", local_id);
                // Convert the local_id to global_id for storing in SliceIdSetArray
                if ((local_id >= 0) && (local_id < num_ids)) {
                    DataSliceIdSetArray[ii] = LToGIdLookupArray[local_id];
                } // if ((local_id >= 0) && ...)
            } // for (int ii = 0; ...)
            // Update the slice id table in the object
            m_IdSupport->SetDataSliceIdSet(data_ratio, slice_ids);
            if (debug) fprintf(stdout, " }\n");
        } // for (int dr_index = 0; ...)
    } // if (lIdRev == 1)
    if (debug) fprintf(stdout, "  bytes_read = %d\n", bytes_read);
    return (bytes_read);
}

int PSelIdData::FlexWrite()
{
    int bytes_written = 0;
    int lIdRev = 1;
    EVf_Section::SetValue2(lIdRev);  // revision of Id data
    EVf_Section::FlexWrite();  // write the section header

    EV_Pgid LVPins = m_Parent->GetLVPins();
    int num_signal_pins = 0;
    int* pin_list = LVPins.GetPinList(num_signal_pins);

    char *envVar = getenv("PSelIdData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "PSelIdData::FlexWrite() for Pattern: %s\n", m_Parent->GetName());
    if (debug) fprintf(stdout, "  lIdRev = %d\n", lIdRev);

    // Step 1: Write data values for each pattern select used
    const IntArray& LToGIdLookup = m_IdSupport->GetLocalToGlobalIdLookup();
    const int* LToGIdLookupArray = LToGIdLookup.GetArray();
    int num_ids = LToGIdLookup.LargestDefined() + 1;
    bytes_written += FLWriteInt32(num_ids);    // write the number of Ids
    if (debug) fprintf(stdout, "  Writing LToGLookup:\n    num_ids = %d\n", num_ids);
    for (int ii = 0; ii < num_ids; ++ii) {
        // create global id object to get its data
        EVP_PSELId Id(LToGIdLookupArray[ii]);
        std::vector<int> id_data = Id.GetData();
        int data_length = id_data.size();

        bytes_written += FLWriteInt32(num_signal_pins);  // write the length of data
        if (debug) fprintf(stdout, "    [%2d] EVP_PSELId(0x%08x) : data_length = %d", ii, LToGIdLookupArray[ii], data_length);
        int *id_data_array = id_data.data();
        int pselid_array[num_signal_pins];
	// write the pselid in the pinlist order to the file.
	for (int pin_index=0; pin_index < num_signal_pins; pin_index++) {
	    int pin = pin_list[pin_index];
	    int dirid = id_data_array[pin];
	    pselid_array[pin_index] = dirid;
	}

        bytes_written += FLWriteInt32Array((int*)pselid_array, num_signal_pins);
        if (debug) {
            fprintf(stdout, ", data: { ");
            for (int di = 0; di < num_signal_pins; ++di) {
                fprintf(stdout, "%2d, ", pselid_array[di]);
            }
            fprintf(stdout, " }\n");
        }
    } // for (int ii = 0; ...)


    // Step 2: Write the usage information
    const IntArray& IdUsageCount = m_IdSupport->GetIdUsageCount();
    const int* IdUsageCountArray = IdUsageCount.GetArray();
    bytes_written += FLWriteInt32(num_ids);  // write the length of usage data
    if (debug) fprintf(stdout, "  Writing UsageTable:\n    num_ids = %d", num_ids);
    bytes_written += FLWriteInt32Array((int *)IdUsageCountArray, num_ids);  // UsageCount must be same size as LToGIdLookup
    if (debug) {
        fprintf(stdout, ", Usage: { ");
        for (int di = 0; di < num_ids; ++di) {
            fprintf(stdout, "%d, ", IdUsageCountArray[di]);
        }
        fprintf(stdout, " }\n");
    }

    // Step 3: For each DataRatio save the local ids.
    std::vector<unsigned int> DataRatioVector = m_IdSupport->GetDataRatiosUsage();
    bytes_written += FLWriteInt32(DataRatioVector.size());  // write the number of unique data ratios
    if (debug) fprintf(stdout, "  Writing PerSlice Ids:\n    DataRatioVector.size() = %lu\n", DataRatioVector.size());
    for (std::vector<unsigned int>::const_iterator iter = DataRatioVector.begin(); iter != DataRatioVector.end(); ++iter) {
        int data_ratio = *iter;
        bytes_written += FLWriteInt32(data_ratio);  // write the data ratio
        if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
        const IntArray& DataSliceIdSet = m_IdSupport->GetDataSliceIdSet(data_ratio);
        int DataSliceIdSetSize = DataSliceIdSet.LargestDefined() + 1;
        int* DataSliceIdSetArray = DataSliceIdSet.GetArray();
        bytes_written += FLWriteInt32(DataSliceIdSetSize);  // write the number of data ratio local ids
        if (debug) fprintf(stdout, ", DataSliceIdSetSize = %d, Data: { ", DataSliceIdSetSize);
        // Convert global ids saved per slice to local ids for saving
        for (int ii = 0; ii < DataSliceIdSetSize; ++ii) {
            int local_id = m_IdSupport->GetLocalId(DataSliceIdSetArray[ii]);
            bytes_written += FLWriteInt32(local_id);  // write the local id
            if (debug) fprintf(stdout, "%2d, ", local_id);
        }
        if (debug) fprintf(stdout, " }\n");
    }
    if (debug) fprintf(stdout, "  bytes_written = %d\n", bytes_written);
    return (bytes_written);
}

void PSelIdData::DebugDump(FILE* file, unsigned int indent) const
{
    // Not implemented yet
}

const char* PSelIdData::Id() const
{
    return "PSelIdData";
}

// ------------------------------------- DirIdData Class functions --------------------------------- 

//==========================================================================
// This class is used to read and write the DirId content to the .epf file
//==========================================================================

//------------------------------------------------------------------------
// Constructor 
//------------------------------------------------------------------------
/****************************************************************************/
// constructor to write direction id data to the file
DirIdData::DirIdData(const PatternLV* parent, const EVP_PerSliceIdSupport* id_support) :
    EVf_Section(EVf_Dir_Data),
    m_Parent(parent),
    m_IdSupport((EVP_PerSliceIdSupport*)id_support),
    m_FileError(0),
    m_ErrorMessage()
{
    // Intentionally left blank
}

// constructor to read direction id data from the file
DirIdData::DirIdData(const PatternLV* parent, EVP_PerSliceIdSupport* id_support) :
    EVf_Section(EVf_Dir_Data),
    m_Parent(parent),
    m_IdSupport(id_support),
    m_FileError(0),
    m_ErrorMessage()
{
    // Intentionally left blank
}

DirIdData::~DirIdData()
{
    // Intentionally left blank
}

int DirIdData::FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();    // read section header
    int lIdRev = EVf_Section::GetValue2();
    char *envVar = getenv("DirIdData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "DirIdData::FlexRead() for Pattern: %s\n", m_Parent->GetName());
    if (debug) fprintf(stdout, "  lIdRev = %d\n", lIdRev);

    EV_Pgid LVPins = m_Parent->GetLVPins();
    int num_signal_pins = 0;
    int* pin_list = LVPins.GetPinList(num_signal_pins);

    if (lIdRev == 1) {
        // Step 1: Read data values for each id used
        int num_ids = 0;
        bytes_read += FLReadInt32(num_ids);
        if (debug) fprintf(stdout, "  Reading LToGLookup:\n    num_ids = %d\n", num_ids);
        std::vector<int> l2g_lookup(num_ids);
        int* LToGIdLookupArray = l2g_lookup.data();
        for (int ii = 0; ii < num_ids; ++ii) {
            int data_length = 0;
            bytes_read += FLReadInt32(data_length);
            if (debug) fprintf(stdout, "    [%2d] numPins = %d", ii, data_length);
            std::vector<int> id_data;
            id_data.resize(data_length, -1); // Note: Last entry is the KeepAlive flag
            int *id_data_array = id_data.data();
            bytes_read += FLReadInt32Array((int*)id_data_array, data_length); // Note: Last entry is the KeepAlive flag
            if (debug) {
                fprintf(stdout, ", data: { ");
                for (int di = 0; di < data_length; ++di) {
                    fprintf(stdout, "%2d, ", id_data_array[di]);
                }
                fprintf(stdout, " }");
            }

	    int largestPin = LVPins.Largest();
	    std::vector<int> diridData;
	    diridData.resize(largestPin+2, -1);
	    int* dirid_array = diridData.data();

	    // now reorder the data by the pgid instead of pin_index;
	    for (int pin_index=0; pin_index < num_signal_pins; pin_index++) {
		int pin = pin_list[pin_index];
		int dirid = id_data_array[pin_index];
		dirid_array[pin] = dirid;
	    }	    
	    dirid_array[largestPin+1] = id_data_array[num_signal_pins]; // copy the keepAlive flag

            // create global id object using its data
            EVP_IdDir Id(diridData);
            if (debug) fprintf(stdout, " = EVP_IdDir(0x%08x)\n", Id.GetID());
            // put global ID at local index in LToGIdLookup
            LToGIdLookupArray[ii] = Id.GetID();
        } // for (int ii = 0; ...)
        // Update the lookup table in the object
        m_IdSupport->SetLocalToGlobalIdLookup(l2g_lookup);

        // Step 2: Read the usage information
        int num_id_usage = 0;
        bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
        if (debug) fprintf(stdout, "  Reading UsageTable:\n    num_id_usage = %d", num_id_usage);
        std::vector<int> usage_counts(num_id_usage);
        int* usage_counts_array = usage_counts.data();
        bytes_read += FLReadInt32Array(usage_counts_array, num_id_usage);
        if (debug) {
            fprintf(stdout, ", Usage: { ");
            for (int di = 0; di < num_id_usage; ++di) {
                fprintf(stdout, "%d, ", usage_counts_array[di]);
            }
            fprintf(stdout, " }\n");
        }
        // Update the usage count table in the object
        m_IdSupport->SetIdUsageCount(usage_counts);

        // Step 3: For each DataRatio read the local ids.
        int num_unique_data_ratios = 0;
        bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
        if (debug) fprintf(stdout, "  Reading PerSlice Ids:\n    num_unique_data_ratios = %d\n", num_unique_data_ratios);
        for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
            int data_ratio = 0;
            bytes_read += FLReadInt32(data_ratio);  // read the data ratio
            if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
            int num_dr_local_ids = 0;
            bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
            if (debug) fprintf(stdout, ", num_dr_local_ids = %d, Data: { ", num_dr_local_ids);
            std::vector<int> slice_ids(num_dr_local_ids);
            int* DataSliceIdSetArray = slice_ids.data();
            for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                int local_id = -1;
                bytes_read += FLReadInt32(local_id);  // read the local id
                if (debug) fprintf(stdout, "%2d, ", local_id);
                // Convert the local_id to global_id for storing in SliceIdSetArray
                if ((local_id >= 0) && (local_id < num_ids)) {
                    DataSliceIdSetArray[ii] = LToGIdLookupArray[local_id];
                } // if ((local_id >= 0) && ...)
            } // for (int ii = 0; ...)
            // Update the slice id table in the object
            m_IdSupport->SetDataSliceIdSet(data_ratio, slice_ids);
            if (debug) fprintf(stdout, " }\n");
        } // for (int dr_index = 0; ...)
    } // if (lIdRev == 1)
    if (debug) fprintf(stdout, "  bytes_read = %d\n", bytes_read);
    return (bytes_read);
}

int DirIdData::
FlexWrite()
{
    int bytes_written = 0;
    int lIdRev = 1;
    EVf_Section::SetValue2(lIdRev);  // revision of Id data
    EVf_Section::FlexWrite();  // write the section header

    char *envVar = getenv("DirIdData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "DirIdData::FlexWrite() for Pattern: %s\n", m_Parent->GetName());
    if (debug) fprintf(stdout, "  lIdRev = %d\n", lIdRev);

    EV_Pgid LVPins = m_Parent->GetLVPins();
    int num_signal_pins = 0;
    int* pin_list = LVPins.GetPinList(num_signal_pins);
    
    // Step 1: Write data values for each id used
    const IntArray& LToGIdLookup = m_IdSupport->GetLocalToGlobalIdLookup();
    const int* LToGIdLookupArray = LToGIdLookup.GetArray();
    int num_ids = LToGIdLookup.LargestDefined() + 1;
    bytes_written += FLWriteInt32(num_ids);    // write the number of ids
    if (debug) fprintf(stdout, "  Writing LToGLookup:\n    num_ids = %d\n", num_ids);
    for (int ii = 0; ii < num_ids; ++ii) {
        // create global id object to get its data
        EVP_IdDir Id(LToGIdLookupArray[ii]);
        std::vector<int> id_data = Id.GetData();  // Note: Last entry contains the KeepAlive flag
        int data_length = id_data.size();

        bytes_written += FLWriteInt32(num_signal_pins+1);  // write the length of data
        if (debug) fprintf(stdout, "    [%2d] EVP_IdDir(0x%08x) : numPins = %d", ii, LToGIdLookupArray[ii], num_signal_pins);
        int *id_data_array = id_data.data();
        int dirid_array[num_signal_pins+2];
	// write the dirids in the pinlist order to the file.
	for (int pin_index=0; pin_index < num_signal_pins; pin_index++) {
	    int pin = pin_list[pin_index];
	    int dirid = id_data_array[pin];
	    dirid_array[pin_index] = dirid;
	}
	dirid_array[num_signal_pins] = id_data_array[data_length-1];  // save the KeepAlive flag

        bytes_written += FLWriteInt32Array((int*)dirid_array, num_signal_pins+1);
        if (debug) {
            fprintf(stdout, ", data: { ");
            for (int di = 0; di < num_signal_pins+1; ++di) {
                fprintf(stdout, "%2d, ", dirid_array[di]);
            }
            fprintf(stdout, " }\n");
        }
    } // for (int ii = 0; ...)


    // Step 2: Write the usage information
    const IntArray& IdUsageCount = m_IdSupport->GetIdUsageCount();
    const int* IdUsageCountArray = IdUsageCount.GetArray();
    bytes_written += FLWriteInt32(num_ids);  // write the length of usage data
    if (debug) fprintf(stdout, "  Writing UsageTable:\n    num_ids = %d", num_ids);
    bytes_written += FLWriteInt32Array((int *)IdUsageCountArray, num_ids);  // UsageCount must be same size as LToGIdLookup
    if (debug) {
        fprintf(stdout, ", Usage: { ");
        for (int di = 0; di < num_ids; ++di) {
            fprintf(stdout, "%d, ", IdUsageCountArray[di]);
        }
        fprintf(stdout, " }\n");
    }


    // Step 3: For each DataRatio save the local ids.
    std::vector<unsigned int> DataRatioVector = m_IdSupport->GetDataRatiosUsage();
    bytes_written += FLWriteInt32(DataRatioVector.size());  // write the number of unique data ratios
    if (debug) fprintf(stdout, "  Writing PerSlice Ids:\n    DataRatioVector.size() = %lu\n", DataRatioVector.size());
    for (std::vector<unsigned int>::const_iterator iter = DataRatioVector.begin(); iter != DataRatioVector.end(); ++iter) {
        int data_ratio = *iter;
        bytes_written += FLWriteInt32(data_ratio);  // write the data ratio
        if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
        const IntArray& DataSliceIdSet = m_IdSupport->GetDataSliceIdSet(data_ratio);
        int DataSliceIdSetSize = DataSliceIdSet.LargestDefined() + 1;
        int* DataSliceIdSetArray = DataSliceIdSet.GetArray();
        bytes_written += FLWriteInt32(DataSliceIdSetSize);  // write the number of data ratio local ids
        if (debug) fprintf(stdout, ", DataSliceIdSetSize = %d, Data: { ", DataSliceIdSetSize);
        // Convert global ids saved per slice to local ids for saving
        for (int ii = 0; ii < DataSliceIdSetSize; ++ii) {
            int local_id = m_IdSupport->GetLocalId(DataSliceIdSetArray[ii]);
            bytes_written += FLWriteInt32(local_id);  // write the local id
            if (debug) fprintf(stdout, "%2d, ", local_id);
        }
        if (debug) fprintf(stdout, " }\n");
    }
    if (debug) fprintf(stdout, "  bytes_written = %d\n", bytes_written);
    return (bytes_written);
}

void DirIdData::DebugDump(FILE *file, unsigned int indent) const
{
    // Not implemented yet
}

const char * DirIdData::Id() const
{
    return "DirIdData";
}



// ---------------------------------------------------------------------------

/*************************************************************************
 class DomainPSelIdData
 Note: Class to read and write a the DomainPSelIdData via the flex file.
 *************************************************************************/
// constructor to write domain pattern select data to the file
DomainPSelIdData::DomainPSelIdData(const PatternLV* parent, const EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support) :
    EVf_Section(EVf_Domain_PSel_ID),
    m_Parent(parent),
    m_IdSupport((EVP_PerSliceIdSupport*)id_support),
    m_BaseIdSupport(base_id_support)
{
    // Intentionally left blank
}

// constructor to read domain pattern select data from the file
DomainPSelIdData::DomainPSelIdData(const PatternLV* parent, EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support) :
    EVf_Section(EVf_Domain_PSel_ID),
    m_Parent(parent),
    m_IdSupport(id_support),
    m_BaseIdSupport(base_id_support)
{
    // Intentionally left blank
}

DomainPSelIdData::~DomainPSelIdData()
{
    // Intentionally left blank
}

int DomainPSelIdData::FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();    // read section header
    int lIdRev = EVf_Section::GetValue2();
    char *envVar = getenv("DomainPSelIdData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "DomainPSelIdData::FlexRead() for Pattern: %s\n", m_Parent->GetName());
    if (debug) fprintf(stdout, "  lIdRev = %d\n", lIdRev);
    const EVO_TIPattern* tipat = m_Parent->GetParentObj();
    std::vector<int> domainIndexToDomainId;
    int numDomains = tipat->GetNumDomains();
    for (int domainIndex = 0; domainIndex < numDomains; domainIndex++)
	domainIndexToDomainId.push_back(tipat->GetDomainId(domainIndex));

    if (lIdRev == 1) {
        // Step 1: Read data values for each domain pattern select used
        int num_ids = 0;
        bytes_read += FLReadInt32(num_ids);
        if (debug) fprintf(stdout, "  Reading LToGLookup:\n    num_ids = %d\n", num_ids);
        std::vector<int> l2g_lookup(num_ids);
        int* LToGIdLookupArray = l2g_lookup.data();
        for (int ii = 0; ii < num_ids; ++ii) {
            int data_length = 0;
            bytes_read += FLReadInt32(data_length);
            if (debug) fprintf(stdout, "    [%2d] data_length = %2d", ii, data_length);
            std::vector<unsigned int> id_data;
            id_data.resize(data_length, -1);
            unsigned int *id_data_array = id_data.data();
            bytes_read += FLReadInt32Array((int*)id_data_array, data_length);
            if (debug) {
                fprintf(stdout, ", local data: { ");
                for (int di = 0; di < data_length; ++di) {
                    fprintf(stdout, "0x%08x, ", id_data_array[di]);
                }
                fprintf(stdout, " }\n");
            }
            EVP_DomainPSelId::ConvertLocalIdToGlobalId(id_data, m_BaseIdSupport, domainIndexToDomainId);
            if (debug) {
                fprintf(stdout, "                          global data: { ");
                for (int di = 0; di < data_length; ++di) {
                    fprintf(stdout, "0x%08x, ", id_data_array[di]);
                }
                fprintf(stdout, " }");
            }
            // create global domain id object using its data
            EVP_DomainPSelId Id(id_data);
            if (debug) fprintf(stdout, " = EVP_DomainPSelId(0x%08x)\n", Id.GetID());
            // put global ID at local index in LToGIdLookup
            LToGIdLookupArray[ii] = Id.GetID();
        } // for (int ii = 0; ...)
        // Update the lookup table in the object
        m_IdSupport->SetLocalToGlobalIdLookup(l2g_lookup);

        // Step 2: Read the usage information
        int num_id_usage = 0;
        bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
        if (debug) fprintf(stdout, "  Reading UsageTable:\n    num_id_usage = %d", num_id_usage);
        std::vector<int> usage_counts(num_id_usage);
        int* usage_counts_array = usage_counts.data();
        bytes_read += FLReadInt32Array(usage_counts_array, num_id_usage);
        if (debug) {
            fprintf(stdout, ", Usage: { ");
            for (int di = 0; di < num_id_usage; ++di) {
                fprintf(stdout, "%d, ", usage_counts_array[di]);
            }
            fprintf(stdout, " }\n");
        }
        // Update the usage count table in the object
        m_IdSupport->SetIdUsageCount(usage_counts);

        // Step 3: For each DataRatio read the local ids.
        int num_unique_data_ratios = 0;
        bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
        if (debug) fprintf(stdout, "  Reading PerSlice Ids:\n    num_unique_data_ratios = %d\n", num_unique_data_ratios);
        for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
            int data_ratio = 0;
            bytes_read += FLReadInt32(data_ratio);  // read the data ratio
            if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
            int num_dr_local_ids = 0;
            bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
            if (debug) fprintf(stdout, ", num_dr_local_ids = %d, Data: { ", num_dr_local_ids);
            std::vector<int> slice_ids(num_dr_local_ids);
            int* DataSliceIdSetArray = slice_ids.data();
            for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                int local_id = -1;
                bytes_read += FLReadInt32(local_id);  // read the local id
                if (debug) fprintf(stdout, "%2d, ", local_id);
                // Convert the local_id to global_id for storing in SliceIdSetArray
                if ((local_id >= 0) && (local_id < num_ids)) {
                    DataSliceIdSetArray[ii] = LToGIdLookupArray[local_id];
                } // if ((local_id >= 0) && ...)
            } // for (int ii = 0; ...)
            // Update the slice id table in the object
            m_IdSupport->SetDataSliceIdSet(data_ratio, slice_ids);
            if (debug) fprintf(stdout, " }\n");
        } // for (int dr_index = 0; ...)
    } // if (lIdRev == 1)
    if (debug) fprintf(stdout, "  bytes_read = %d\n", bytes_read);
    return (bytes_read);
}

int DomainPSelIdData::FlexWrite()
{
    int bytes_written = 0;
    int lIdRev = 1;
    EVf_Section::SetValue2(lIdRev);  // revision of Id data
    EVf_Section::FlexWrite();  // write the section header

    char *envVar = getenv("DomainPSelIdData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "DomainPSelIdData::FlexWrite() for Pattern: %s\n", m_Parent->GetName());
    if (debug) fprintf(stdout, "  lIdRev = %d\n", lIdRev);
    const EVO_TIPattern* tipat = m_Parent->GetParentObj();
    int domainIdSize = tipat->GetNumSegments();
    std::vector<int> domainIdToDomainIndex;
    for (int domainId = 0; domainId < domainIdSize; domainId++)
	domainIdToDomainIndex.push_back(tipat->GetDomainIndex(domainId));

    // Step 1: Write data values for each domain pattern select used
    const IntArray& LToGIdLookup = m_IdSupport->GetLocalToGlobalIdLookup();
    const int* LToGIdLookupArray = LToGIdLookup.GetArray();
    int num_ids = LToGIdLookup.LargestDefined() + 1;
    bytes_written += FLWriteInt32(num_ids);    // write the number of Ids
    if (debug) fprintf(stdout, "  Writing LToGLookup:\n    num_ids = %d\n", num_ids);
    for (int ii = 0; ii < num_ids; ++ii) {
        // create global domain id object to get its data
        EVP_DomainPSelId Id(LToGIdLookupArray[ii]);
        std::vector<unsigned int> id_data = Id.GetData();
        int data_length = id_data.size();
        bytes_written += FLWriteInt32(data_length);  // write the length of data
        if (debug) fprintf(stdout, "    [%2d] EVP_DomainPSelId(0x%08x) : data_length = %2d", ii, LToGIdLookupArray[ii], data_length);
        unsigned int *id_data_array = id_data.data();
        if (debug) {
            fprintf(stdout, ", global data: { ");
            for (int di = 0; di < data_length; ++di) {
                fprintf(stdout, "0x%08x, ", id_data_array[di]);
            }
            fprintf(stdout, " }\n");
        }
        EVP_DomainPSelId::ConvertGlobalIdToLocalId(id_data, m_BaseIdSupport, domainIdToDomainIndex);
        bytes_written += FLWriteInt32Array((int*)id_data_array, data_length);
        if (debug) {
            fprintf(stdout, "                                                           local data: { ");
            for (int di = 0; di < data_length; ++di) {
                fprintf(stdout, "0x%08x, ", id_data_array[di]);
            }
            fprintf(stdout, " }\n");
        }
    } // for (int ii = 0; ...)

    // Step 2: Write the usage information
    const IntArray& IdUsageCount = m_IdSupport->GetIdUsageCount();
    const int* IdUsageCountArray = IdUsageCount.GetArray();
    bytes_written += FLWriteInt32(num_ids);  // write the length of usage data
    if (debug) fprintf(stdout, "  Writing UsageTable:\n    num_ids = %d", num_ids);
    bytes_written += FLWriteInt32Array((int *)IdUsageCountArray, num_ids);  // UsageCount must be same size as LToGIdLookup
    if (debug) {
        fprintf(stdout, ", Usage: { ");
        for (int di = 0; di < num_ids; ++di) {
            fprintf(stdout, "%d, ", IdUsageCountArray[di]);
        }
        fprintf(stdout, " }\n");
    }

    // Step 3: For each DataRatio save the local ids.
    std::vector<unsigned int> DataRatioVector = m_IdSupport->GetDataRatiosUsage();
    bytes_written += FLWriteInt32(DataRatioVector.size());  // write the number of unique data ratios
    if (debug) fprintf(stdout, "  Writing PerSlice Ids:\n    DataRatioVector.size() = %lu\n", DataRatioVector.size());
    for (std::vector<unsigned int>::const_iterator iter = DataRatioVector.begin(); iter != DataRatioVector.end(); ++iter) {
        int data_ratio = *iter;
        bytes_written += FLWriteInt32(data_ratio);  // write the data ratio
        if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
        const IntArray& DataSliceIdSet = m_IdSupport->GetDataSliceIdSet(data_ratio);
        int DataSliceIdSetSize = DataSliceIdSet.LargestDefined() + 1;
        int* DataSliceIdSetArray = DataSliceIdSet.GetArray();
        bytes_written += FLWriteInt32(DataSliceIdSetSize);  // write the number of data ratio local ids
        if (debug) fprintf(stdout, ", DataSliceIdSetSize = %d, Data: { ", DataSliceIdSetSize);
        // Convert global ids saved per slice to local ids for saving
        for (int ii = 0; ii < DataSliceIdSetSize; ++ii) {
            int local_id = m_IdSupport->GetLocalId(DataSliceIdSetArray[ii]);
            bytes_written += FLWriteInt32(local_id);  // write the local id
            if (debug) fprintf(stdout, "%2d, ", local_id);
        }
        if (debug) fprintf(stdout, " }\n");
    }
    if (debug) fprintf(stdout, "  bytes_written = %d\n", bytes_written);
    return (bytes_written);
}

void DomainPSelIdData::DebugDump(FILE *file, unsigned int indent) const
{
    // Not implemented yet
}

const char* DomainPSelIdData::Id() const
{
    return "DomainPSelIdData";
}

// ---------------------------------------------------------------------------

/*************************************************************************
 class DomainDirIdData
 Note: Class to read and write a the DomainDirIdData via the flex file.
 *************************************************************************/
// constructor to write domain direction data to the file
DomainDirIdData::DomainDirIdData(const PatternLV* parent, const EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support) :
    EVf_Section(EVf_Domain_Dir_ID),
    m_Parent(parent),
    m_IdSupport((EVP_PerSliceIdSupport*)id_support),
    m_BaseIdSupport(base_id_support)
{
    // Intentionally left blank
}

// constructor to read domain direction data from the file
DomainDirIdData::DomainDirIdData(const PatternLV* parent, EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support) :
    EVf_Section(EVf_Domain_Dir_ID),
    m_Parent(parent),
    m_IdSupport(id_support),
    m_BaseIdSupport(base_id_support)
{
    // Intentionally left blank
}

DomainDirIdData::~DomainDirIdData ()
{
    // Intentionally left blank
}

int DomainDirIdData::FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();    // read section header
    int lIdRev = EVf_Section::GetValue2();
    char *envVar = getenv("DomainDirIdData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "DomainDirIdData::FlexRead() for Pattern: %s\n", m_Parent->GetName());
    if (debug) fprintf(stdout, "  lIdRev = %d\n", lIdRev);
    const EVO_TIPattern* tipat = m_Parent->GetParentObj();
    std::vector<int> domainIndexToDomainId;
    int numDomains = tipat->GetNumDomains();
    for (int domainIndex = 0; domainIndex < numDomains; domainIndex++)
	domainIndexToDomainId.push_back(tipat->GetDomainId(domainIndex));

    if (lIdRev == 1) {
        // Step 1: Read data values for each domain direction id used
        int num_ids = 0;
        bytes_read += FLReadInt32(num_ids);
        if (debug) fprintf(stdout, "  Reading LToGLookup:\n    num_ids = %d\n", num_ids);
        std::vector<int> l2g_lookup(num_ids);
        int* LToGIdLookupArray = l2g_lookup.data();
        for (int ii = 0; ii < num_ids; ++ii) {
            int data_length = 0;
            bytes_read += FLReadInt32(data_length);
            if (debug) fprintf(stdout, "    [%2d] data_length = %2d", ii, data_length);
            std::vector<unsigned int> id_data;
            id_data.resize(data_length, -1);
            unsigned int *id_data_array = id_data.data();
            bytes_read += FLReadInt32Array((int*)id_data_array, data_length);
            if (debug) {
                fprintf(stdout, ", local data: { ");
                for (int di = 0; di < data_length; ++di) {
                    fprintf(stdout, "0x%08x, ", id_data_array[di]);
                }
                fprintf(stdout, " }\n");
            }
            EVP_DomainDirId::ConvertLocalIdToGlobalId(id_data, m_BaseIdSupport, domainIndexToDomainId);
            if (debug) {
                fprintf(stdout, "                          global data: { ");
                for (int di = 0; di < data_length; ++di) {
                    fprintf(stdout, "0x%08x, ", id_data_array[di]);
                }
                fprintf(stdout, " }");
            }
            // create global domain id object using its data
            EVP_DomainDirId Id(id_data);
            if (debug) fprintf(stdout, " = EVP_DomainDirId(0x%08x)\n", Id.GetID());
            // put global ID at local index in LToGIdLookup
            LToGIdLookupArray[ii] = Id.GetID();
        } // for (int ii = 0; ...)
        // Update the lookup table in the object
        m_IdSupport->SetLocalToGlobalIdLookup(l2g_lookup);

        // Step 2: Read the usage information
        int num_id_usage = 0;
        bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
        if (debug) fprintf(stdout, "  Reading UsageTable:\n    num_id_usage = %d", num_id_usage);
        std::vector<int> usage_counts(num_id_usage);
        int* usage_counts_array = usage_counts.data();
        bytes_read += FLReadInt32Array(usage_counts_array, num_id_usage);
        if (debug) {
            fprintf(stdout, ", Usage: { ");
            for (int di = 0; di < num_id_usage; ++di) {
                fprintf(stdout, "%d, ", usage_counts_array[di]);
            }
            fprintf(stdout, " }\n");
        }
        // Update the usage count table in the object
        m_IdSupport->SetIdUsageCount(usage_counts);

        // Step 3: For each DataRatio read the local ids.
        int num_unique_data_ratios = 0;
        bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
        if (debug) fprintf(stdout, "  Reading PerSlice Ids:\n    num_unique_data_ratios = %d\n", num_unique_data_ratios);
        for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
            int data_ratio = 0;
            bytes_read += FLReadInt32(data_ratio);  // read the data ratio
            if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
            int num_dr_local_ids = 0;
            bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
            if (debug) fprintf(stdout, ", num_dr_local_ids = %d, Data: { ", num_dr_local_ids);
            std::vector<int> slice_ids(num_dr_local_ids);
            int* DataSliceIdSetArray = slice_ids.data();
            for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                int local_id = -1;
                bytes_read += FLReadInt32(local_id);  // read the local id
                if (debug) fprintf(stdout, "%2d, ", local_id);
                // Convert the local_id to global_id for storing in SliceIdSetArray
                if ((local_id >= 0) && (local_id < num_ids)) {
                    DataSliceIdSetArray[ii] = LToGIdLookupArray[local_id];
                } // if ((local_id >= 0) && ...)
            } // for (int ii = 0; ...)
            // Update the slice id table in the object
            m_IdSupport->SetDataSliceIdSet(data_ratio, slice_ids);
            if (debug) fprintf(stdout, " }\n");
        } // for (int dr_index = 0; ...)
    } // if (lIdRev == 1)
    if (debug) fprintf(stdout, "  bytes_read = %d\n", bytes_read);
    return (bytes_read);
}

int DomainDirIdData::FlexWrite()
{
    int bytes_written = 0;
    int lIdRev = 1;
    EVf_Section::SetValue2(lIdRev);  // revision of Id data
    EVf_Section::FlexWrite();  // write the section header

    char *envVar = getenv("DomainDirIdData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "DomainDirIdData::FlexWrite() for Pattern: %s\n", m_Parent->GetName());
    if (debug) fprintf(stdout, "  lIdRev = %d\n", lIdRev);
    const EVO_TIPattern* tipat = m_Parent->GetParentObj();
    int domainIdSize = tipat->GetNumSegments();
    std::vector<int> domainIdToDomainIndex;
    for (int domainId = 0; domainId < domainIdSize; domainId++)
	domainIdToDomainIndex.push_back(tipat->GetDomainIndex(domainId));

    // Step 1: Write data values for each domain direction ids used
    const IntArray& LToGIdLookup = m_IdSupport->GetLocalToGlobalIdLookup();
    const int* LToGIdLookupArray = LToGIdLookup.GetArray();
    int num_ids = LToGIdLookup.LargestDefined() + 1;
    bytes_written += FLWriteInt32(num_ids);    // write the number of Ids
    if (debug) fprintf(stdout, "  Writing LToGLookup:\n    num_ids = %d\n", num_ids);
    for (int ii = 0; ii < num_ids; ++ii) {
        // create global domain id object to get its data
        EVP_DomainDirId Id(LToGIdLookupArray[ii]);
        std::vector<unsigned int> id_data = Id.GetData();
        int data_length = id_data.size();
        bytes_written += FLWriteInt32(data_length);  // write the length of data
        if (debug) fprintf(stdout, "    [%2d] EVP_DomainDirId(0x%08x) : data_length = %2d", ii, LToGIdLookupArray[ii], data_length);
        unsigned int *id_data_array = id_data.data();
        if (debug) {
            fprintf(stdout, ", global data: { ");
            for (int di = 0; di < data_length; ++di) {
                fprintf(stdout, "0x%08x, ", id_data_array[di]);
            }
            fprintf(stdout, " }\n");
        }
        EVP_DomainDirId::ConvertGlobalIdToLocalId(id_data, m_BaseIdSupport, domainIdToDomainIndex);
        bytes_written += FLWriteInt32Array((int*)id_data_array, data_length);
        if (debug) {
            fprintf(stdout, "                                                          local data: { ");
            for (int di = 0; di < data_length; ++di) {
                fprintf(stdout, "0x%08x, ", id_data_array[di]);
            }
            fprintf(stdout, " }\n");
        }
    } // for (int ii = 0; ...)

    // Step 2: Write the usage information
    const IntArray& IdUsageCount = m_IdSupport->GetIdUsageCount();
    const int* IdUsageCountArray = IdUsageCount.GetArray();
    bytes_written += FLWriteInt32(num_ids);  // write the length of usage data
    if (debug) fprintf(stdout, "  Writing UsageTable:\n    num_ids = %d", num_ids);
    bytes_written += FLWriteInt32Array((int *)IdUsageCountArray, num_ids);  // UsageCount must be same size as LToGIdLookup
    if (debug) {
        fprintf(stdout, ", Usage: { ");
        for (int di = 0; di < num_ids; ++di) {
            fprintf(stdout, "%d, ", IdUsageCountArray[di]);
        }
        fprintf(stdout, " }\n");
    }

    // Step 3: For each DataRatio save the local ids.
    std::vector<unsigned int> DataRatioVector = m_IdSupport->GetDataRatiosUsage();
    bytes_written += FLWriteInt32(DataRatioVector.size());  // write the number of unique data ratios
    if (debug) fprintf(stdout, "  Writing PerSlice Ids:\n    DataRatioVector.size() = %lu\n", DataRatioVector.size());
    for (std::vector<unsigned int>::const_iterator iter = DataRatioVector.begin(); iter != DataRatioVector.end(); ++iter) {
        int data_ratio = *iter;
        bytes_written += FLWriteInt32(data_ratio);  // write the data ratio
        if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
        const IntArray& DataSliceIdSet = m_IdSupport->GetDataSliceIdSet(data_ratio);
        int DataSliceIdSetSize = DataSliceIdSet.LargestDefined() + 1;
        int* DataSliceIdSetArray = DataSliceIdSet.GetArray();
        bytes_written += FLWriteInt32(DataSliceIdSetSize);  // write the number of data ratio local ids
        if (debug) fprintf(stdout, ", DataSliceIdSetSize = %d, Data: { ", DataSliceIdSetSize);
        // Convert global ids saved per slice to local ids for saving
        for (int ii = 0; ii < DataSliceIdSetSize; ++ii) {
            int local_id = m_IdSupport->GetLocalId(DataSliceIdSetArray[ii]);
            bytes_written += FLWriteInt32(local_id);  // write the local id
            if (debug) fprintf(stdout, "%2d, ", local_id);
        }
        if (debug) fprintf(stdout, " }\n");
    }
    if (debug) fprintf(stdout, "  bytes_written = %d\n", bytes_written);
    return (bytes_written);
}

void DomainDirIdData::DebugDump(FILE *file, unsigned int indent) const
{
    // Not implemented yet
}

const char* DomainDirIdData::Id() const
{
    return "DomainDirIdData";
}

// ---------------------------------------------------------------------------

/*************************************************************************
 class DomainGWIdData
 Note: Class to read and write a the DomainGWIdidData via the flex file.
 *************************************************************************/
// constructor to write domain GWId data to the file
DomainGWIdData::DomainGWIdData(const PatternLV* parent, const EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support) :
    EVf_Section(EVf_Domain_GWID),
    m_Parent(parent),
    m_IdSupport((EVP_PerSliceIdSupport*)id_support),
    m_BaseIdSupport(base_id_support)
{
    // Intentionally left blank
}

// constructor to read domain GWId data from the file
DomainGWIdData::DomainGWIdData(const PatternLV* parent, EVP_PerSliceIdSupport* id_support, const EVP_PerSliceIdSupport* base_id_support) :
    EVf_Section(EVf_Domain_GWID),
    m_Parent(parent),
    m_IdSupport(id_support),
    m_BaseIdSupport(base_id_support)
{
    // Intentionally left blank
}

DomainGWIdData::~DomainGWIdData ()
{
    // Intentionally left blank
}

int DomainGWIdData::FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead();    // read section header
    int lIdRev = EVf_Section::GetValue2();
    char *envVar = getenv("DomainGWIdData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "DomainGWIdData::FlexRead() for Pattern: %s\n", m_Parent->GetName());
    if (debug) fprintf(stdout, "  lIdRev = %d\n", lIdRev);

    const EVO_TIPattern* tipat = m_Parent->GetParentObj();
    std::vector<int> domainIndexToDomainId;
    int numDomains = tipat->GetNumDomains();
    for (int domainIndex = 0; domainIndex < numDomains; domainIndex++)
	domainIndexToDomainId.push_back(tipat->GetDomainId(domainIndex));

    if (lIdRev == 1) {
        // Step 1: Read data values for each domain global waveform id used
        int num_ids = 0;
        bytes_read += FLReadInt32(num_ids);
        if (debug) fprintf(stdout, "  Reading LToGLookup:\n    num_ids = %d\n", num_ids);
        std::vector<int> l2g_lookup(num_ids);
        int* LToGIdLookupArray = l2g_lookup.data();
        for (int ii = 0; ii < num_ids; ++ii) {
            int data_length = 0;
            bytes_read += FLReadInt32(data_length);
            if (debug) fprintf(stdout, "    [%2d] data_length = %2d", ii, data_length);
            std::vector<unsigned int> id_data;
            id_data.resize(data_length, -1);
            unsigned int *id_data_array = id_data.data();
            bytes_read += FLReadInt32Array((int*)id_data_array, data_length);
            if (debug) {
                fprintf(stdout, ", local data: { ");
                for (int di = 0; di < data_length; ++di) {
                    fprintf(stdout, "0x%08x, ", id_data_array[di]);
                }
                fprintf(stdout, " }\n");
            }
            EVP_DomainGWID::ConvertLocalIdToGlobalId(id_data, m_BaseIdSupport, domainIndexToDomainId);
            if (debug) {
                fprintf(stdout, "                          global data: { ");
                for (int di = 0; di < data_length; ++di) {
                    fprintf(stdout, "0x%08x, ", id_data_array[di]);
                }
                fprintf(stdout, " }");
            }
            // create global domain id object using its data
            EVP_DomainGWID Id(id_data);
            if (debug) fprintf(stdout, " = EVP_DomainGWID(0x%08x)\n", Id.GetID());
            // put global ID at local index in LToGIdLookup
            LToGIdLookupArray[ii] = Id.GetID();
        } // for (int ii = 0; ...)
        // Update the lookup table in the object
        m_IdSupport->SetLocalToGlobalIdLookup(l2g_lookup);

        // Step 2: Read the usage information
        int num_id_usage = 0;
        bytes_read += FLReadInt32(num_id_usage);  // read the number of Id usage
        if (debug) fprintf(stdout, "  Reading UsageTable:\n    num_id_usage = %d", num_id_usage);
        std::vector<int> usage_counts(num_id_usage);
        int* usage_counts_array = usage_counts.data();
        bytes_read += FLReadInt32Array(usage_counts_array, num_id_usage);
        if (debug) {
            fprintf(stdout, ", Usage: { ");
            for (int di = 0; di < num_id_usage; ++di) {
                fprintf(stdout, "%d, ", usage_counts_array[di]);
            }
            fprintf(stdout, " }\n");
        }
        // Update the usage count table in the object
        m_IdSupport->SetIdUsageCount(usage_counts);

        // Step 3: For each DataRatio read the local ids.
        int num_unique_data_ratios = 0;
        bytes_read += FLReadInt32(num_unique_data_ratios);  // read the number of unique data ratios
        if (debug) fprintf(stdout, "  Reading PerSlice Ids:\n    num_unique_data_ratios = %d\n", num_unique_data_ratios);
        for (int dr_index = 0; dr_index < num_unique_data_ratios; ++dr_index) {
            int data_ratio = 0;
            bytes_read += FLReadInt32(data_ratio);  // read the data ratio
            if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
            int num_dr_local_ids = 0;
            bytes_read += FLReadInt32(num_dr_local_ids);  // read the number of local ids
            if (debug) fprintf(stdout, ", num_dr_local_ids = %d, Data: { ", num_dr_local_ids);
            std::vector<int> slice_ids(num_dr_local_ids);
            int* DataSliceIdSetArray = slice_ids.data();
            for (int ii = 0; ii < num_dr_local_ids; ++ii) {
                int local_id = -1;
                bytes_read += FLReadInt32(local_id);  // read the local id
                if (debug) fprintf(stdout, "%2d, ", local_id);
                // Convert the local_id to global_id for storing in SliceIdSetArray
                if ((local_id >= 0) && (local_id < num_ids)) {
                    DataSliceIdSetArray[ii] = LToGIdLookupArray[local_id];
                } // if ((local_id >= 0) && ...)
            } // for (int ii = 0; ...)
            // Update the slice id table in the object
            m_IdSupport->SetDataSliceIdSet(data_ratio, slice_ids);
            if (debug) fprintf(stdout, " }\n");
        } // for (int dr_index = 0; ...)
    } // if (lIdRev == 1)
    if (debug) fprintf(stdout, "  bytes_read = %d\n", bytes_read);
    return (bytes_read);
}

int DomainGWIdData::FlexWrite()
{
    int bytes_written = 0;
    int lIdRev = 1;
    EVf_Section::SetValue2(lIdRev);  // revision of Id data
    EVf_Section::FlexWrite();  // write the section header

    char *envVar = getenv("DomainGWIdData_Flex");
    int debug = (envVar != NULL) ? 1 : 0;
    if (debug) fprintf(stdout, "DomainGWIdData::FlexWrite() for Pattern: %s\n", m_Parent->GetName());
    if (debug) fprintf(stdout, "  lIdRev = %d\n", lIdRev);
    const EVO_TIPattern* tipat = m_Parent->GetParentObj();
    int domainIdSize = tipat->GetNumSegments();
    std::vector<int> domainIdToDomainIndex;
    for (int domainId = 0; domainId < domainIdSize; domainId++)
	domainIdToDomainIndex.push_back(tipat->GetDomainIndex(domainId));
    

    // Step 1: Write data values for each domain global waveform id used
    const IntArray& LToGIdLookup = m_IdSupport->GetLocalToGlobalIdLookup();
    const int* LToGIdLookupArray = LToGIdLookup.GetArray();
    int num_ids = LToGIdLookup.LargestDefined() + 1;
    bytes_written += FLWriteInt32(num_ids);    // write the number of Ids
    if (debug) fprintf(stdout, "  Writing LToGLookup:\n    num_ids = %d\n", num_ids);
    for (int ii = 0; ii < num_ids; ++ii) {
        // create global domain id object to get its data
        EVP_DomainGWID Id(LToGIdLookupArray[ii]);
        std::vector<unsigned int> id_data = Id.GetData();
        int data_length = id_data.size();
        bytes_written += FLWriteInt32(data_length);  // write the length of data
        if (debug) fprintf(stdout, "    [%2d] EVP_DomainGWID(0x%08x) : data_length = %2d", ii, LToGIdLookupArray[ii], data_length);
        unsigned int *id_data_array = id_data.data();
        if (debug) {
            fprintf(stdout, ", global data: { ");
            for (int di = 0; di < data_length; ++di) {
                fprintf(stdout, "0x%08x, ", id_data_array[di]);
            }
            fprintf(stdout, " }\n");
        }
        EVP_DomainGWID::ConvertGlobalIdToLocalId(id_data, m_BaseIdSupport, domainIdToDomainIndex);
        bytes_written += FLWriteInt32Array((int*)id_data_array, data_length);
        if (debug) {
            fprintf(stdout, "                                                         local data: { ");
            for (int di = 0; di < data_length; ++di) {
                fprintf(stdout, "0x%08x, ", id_data_array[di]);
            }
            fprintf(stdout, " }\n");
        }
    } // for (int ii = 0; ...)

    // Step 2: Write the usage information
    const IntArray& IdUsageCount = m_IdSupport->GetIdUsageCount();
    const int* IdUsageCountArray = IdUsageCount.GetArray();
    bytes_written += FLWriteInt32(num_ids);  // write the length of usage data
    if (debug) fprintf(stdout, "  Writing UsageTable:\n    num_ids = %d", num_ids);
    bytes_written += FLWriteInt32Array((int *)IdUsageCountArray, num_ids);  // UsageCount must be same size as LToGIdLookup
    if (debug) {
        fprintf(stdout, ", Usage: { ");
        for (int di = 0; di < num_ids; ++di) {
            fprintf(stdout, "%d, ", IdUsageCountArray[di]);
        }
        fprintf(stdout, " }\n");
    }

    // Step 3: For each DataRatio save the local ids.
    std::vector<unsigned int> DataRatioVector = m_IdSupport->GetDataRatiosUsage();
    bytes_written += FLWriteInt32(DataRatioVector.size());  // write the number of unique data ratios
    if (debug) fprintf(stdout, "  Writing PerSlice Ids:\n    DataRatioVector.size() = %lu\n", DataRatioVector.size());
    for (std::vector<unsigned int>::const_iterator iter = DataRatioVector.begin(); iter != DataRatioVector.end(); ++iter) {
        int data_ratio = *iter;
        bytes_written += FLWriteInt32(data_ratio);  // write the data ratio
        if (debug) fprintf(stdout, "    data_ratio = %d", data_ratio);
        const IntArray& DataSliceIdSet = m_IdSupport->GetDataSliceIdSet(data_ratio);
        int DataSliceIdSetSize = DataSliceIdSet.LargestDefined() + 1;
        int* DataSliceIdSetArray = DataSliceIdSet.GetArray();
        bytes_written += FLWriteInt32(DataSliceIdSetSize);  // write the number of data ratio local ids
        if (debug) fprintf(stdout, ", DataSliceIdSetSize = %d, Data: { ", DataSliceIdSetSize);
        // Convert global ids saved per slice to local ids for saving
        for (int ii = 0; ii < DataSliceIdSetSize; ++ii) {
            int local_id = m_IdSupport->GetLocalId(DataSliceIdSetArray[ii]);
            bytes_written += FLWriteInt32(local_id);  // write the local id
            if (debug) fprintf(stdout, "%2d, ", local_id);
        }
        if (debug) fprintf(stdout, " }\n");
    }
    if (debug) fprintf(stdout, "  bytes_written = %d\n", bytes_written);
    return (bytes_written);
}

void DomainGWIdData::DebugDump(FILE *file, unsigned int indent) const
{
    // Not implemented yet
}

const char* DomainGWIdData::Id() const
{
    return "DomainGWIdData";
}

// ---------------------------------------------------------------------------

// *************************************************************************
//        SyncRefUsageData
//	Class to read and write the SyncRefUsage data via the flex file.
// *************************************************************************

// write syncref usage data to the file
SyncRefUsagesData::
SyncRefUsagesData(const Int2dArray* sync_ref_usages):
    EVf_Section(EVf_SyncRefUsagesData_ID), 
    SyncRefUsages((Int2dArray*)sync_ref_usages)
{
}
    
// read syncref usages data from the file.
SyncRefUsagesData::
SyncRefUsagesData(Int2dArray* sync_ref_usages):
    EVf_Section(EVf_SyncRefUsagesData_ID), 
    SyncRefUsages(sync_ref_usages)
{
}
    
SyncRefUsagesData::
~SyncRefUsagesData ()
{
}

int SyncRefUsagesData::
FlexRead()
{
    int bytes_read = 0;
    EVf_Section::FlexRead(); // read flex file section header

    int num_syncref_usages = 0;
    bytes_read += FLReadInt32(num_syncref_usages);

    char temp_string[16384] = "";
    char* syncref_name = temp_string;

    // read the number of syncref usages
    for (int index = 0; index < num_syncref_usages; index++) {
        bytes_read += FLReadString (syncref_name, 16384);
      
        TriggerRefId trigger_ref_id(syncref_name);
        int syncref_id = (int)trigger_ref_id;

        int num_locs = 0;
        bytes_read += FLReadInt32(num_locs);
        IntArray& locations = (*SyncRefUsages)[syncref_id];
        locations.PreSize(num_locs);
        int* locs_array = locations.GetArray();
        bytes_read += FLReadInt32Array(locs_array, num_locs);
    }
    return bytes_read;
}

int SyncRefUsagesData::
FlexWrite()
{
    int bytes_written = 0;
    EVf_Section::FlexWrite(); // write the section header

    int num_syncref_usages = SyncRefUsages->LargestDefined() +1;
    int num_used_syncref_usages = 0;
    for (int index = 0; index < num_syncref_usages; index++)
        if((*SyncRefUsages)[index].GetSize() > 0)
            ++num_used_syncref_usages;

    // write the number of syncref usages
    bytes_written += FLWriteInt32(num_used_syncref_usages);
    for (int index = 0; index < num_syncref_usages; index++) {
        if((*SyncRefUsages)[index].GetSize() > 0) {
            TriggerRefId trigger_ref_id(index);
            const char* syncref_name = trigger_ref_id.GetName();
            int syncref_name_len = strlen(syncref_name);
            bytes_written += FLWriteInt32(syncref_name_len);
            bytes_written += FLWriteInt8Array((int8*)syncref_name, syncref_name_len);   
            int* locs = (*SyncRefUsages)[index].GetArray();
            int num_locs = (*SyncRefUsages)[index].LargestDefined() +1;
            bytes_written += FLWriteInt32(num_locs);
            bytes_written += FLWriteInt32Array((int32*)locs, num_locs);   
        }
    }
    return bytes_written;
}

void SyncRefUsagesData::
DebugDump (FILE *file, unsigned int indent) const
{
    fprintf (file, "SyncRefUsagesData debug dump, indent = %d\n", indent);

    int num_syncref_usages = SyncRefUsages->LargestDefined() +1;
    for (int index = 0; index < num_syncref_usages; index++) {
        if((*SyncRefUsages)[index].GetSize() > 0) {
            TriggerRefId trigger_ref_id(index);
            int syncref_id = (int)trigger_ref_id;
            const char* syncref_name = trigger_ref_id.GetName();
            int syncref_name_len = strlen(syncref_name);
            int* locs = (*SyncRefUsages)[index].GetArray();
            int num_locs = (*SyncRefUsages)[index].LargestDefined() +1;
            for(int loc = 0; loc < num_locs; ++loc)
                fprintf (file, "SyncRefUsages[%d]: syncref_name = %s, syncref_id = %d, location[%d] = %d\n", 
                         index, syncref_name, syncref_id, loc, locs[loc]);
        }
    }
    fprintf (file, "\n");
}

const char* SyncRefUsagesData::
Id() const
{
    return ("SyncRefUsagesData");
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

#endif // !defined(PATTERN_READER)
