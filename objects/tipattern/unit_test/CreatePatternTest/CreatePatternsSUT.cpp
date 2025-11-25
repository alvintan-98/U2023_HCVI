////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Tigran Babayan
// Module:      PHXMiscTestHUT.cpp
//
// Description:
//  Hardware unit test for testing Diamond miscellaneous pattern operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>
#include <PatSetup.hxx>
#include <PatternMap.hxx>
#include <object_load.hxx> // for getUnisonString
#undef TC
#include <EV_FlexFile.h>
#include "fileapi/FileStream.h"

using namespace stgcore;

void CheckCompilePattern(const char* patname, EVO_TIPattern *tiPat)
{
    IMPORT_UT_CONTEXT();

    // Open the pattern file
    std::stringstream fullPatName; 
    fullPatName << patname << ".uno";

    auto fileptr = FileAPI::OFileStream(fullPatName.str());
    CHECK_ABORT_FAIL(fileptr != nullptr);

    // Save the pattern file
    const char *unisonString(ObjectProcess::getUnisonString());
    *fileptr << unisonString;
    tiPat->SavePattern(fileptr, 0);

    // Compile the pattern
    int cmdStatus;
    std::stringstream upcCmd;
    upcCmd << "upc -f -I CreatePatternsSUT.una -sp './' -bp './' " << fullPatName.str().c_str();
    cmdStatus = system(upcCmd.str().c_str());
    CHECK(cmdStatus == 0);
    if(cmdStatus != 0)
        std::cout << "Command \"" << upcCmd.str().c_str() << "\" returned status " << std::hex << std::showbase << cmdStatus << std::dec << std::endl;

    if(cmdStatus == 0) {
        // Delete the generated pattern files
        std::stringstream rmCmd;
        rmCmd << "\\rm -f " << patname << ".*";
        cmdStatus = system(rmCmd.str().c_str());
        CHECK(cmdStatus == 0);
        if(cmdStatus != 0)
            std::cout << "Command \"" << upcCmd.str().c_str() << "\" returned status " << std::hex << std::showbase << cmdStatus << std::dec << std::endl;
    }
}

TEST(CreateSingleDomainPattern)
{
    int num_pats = TR_GetNumOfNames(EV_TI_PATTERN);
    CHECK(num_pats == 7);

    UTLPatternSupport::RegisterDigitalTypeName("D96", false);

    // error creating pattern with different pins than the namespace.
    bool status =  EVO_TIPattern::CreateNewPattern("Logic", "NewPat1Err", "./", "./", "VLSI", "AllIns", "LTXC_DigMap", "D96");
    CHECK(status == false);
    
    status =  EVO_TIPattern::CreateNewPattern("Logic", "NewPat1", "./", "./", "VLSI", "AllPins", "LTXC_DigMap", "D96");
    CHECK(status == true);

    num_pats = TR_GetNumOfNames(EV_TI_PATTERN);
    CHECK(num_pats == 8);

    EVO_TIPattern *newpat = (EVO_TIPattern*) TR_FindSymbol ( "NewPat1", EV_TI_PATTERN);
    CHECK(newpat != NULL);
    
    int num_domains = newpat->GetNumDomains();
    CHECK(num_domains == 1);


    PatternLV* generic_patlv = newpat->GetGenericPatternLVI();
    CHECK (generic_patlv != NULL);
    
    int num_vectors = generic_patlv->GetPatternSize();
    CHECK(num_vectors == 0);

    std::string default_aliasmap_name = generic_patlv->GetDefaultAliasMapName();
    CHECK(default_aliasmap_name.empty() == false);
    CHECK(default_aliasmap_name ==std::string("LTXC_DigMap"));


    //   test code for saving a pattern created from scratch

    auto fileptr = FileAPI::OFileStream("NewPat1.uno");
    CHECK_ABORT_FAIL(fileptr != nullptr);
    const char *unisonString(ObjectProcess::getUnisonString());
    *fileptr << unisonString;

    newpat->SavePattern(fileptr, 0);


    // Create Pattern in existing NameSpace don't pass in the Default AliasMap.
    std::string defaliasmap;

    status =  EVO_TIPattern::CreateNewPattern("Logic", "NewPat2", "./", "./", "VLSI", "AllPins", defaliasmap, "D96");
    CHECK(status == true);

    num_pats = TR_GetNumOfNames(EV_TI_PATTERN);
    CHECK(num_pats == 9);

    EVO_TIPattern *newpat2 = (EVO_TIPattern*) TR_FindSymbol ( "NewPat2", EV_TI_PATTERN);
    CHECK(newpat2 != NULL);
    
    num_domains = newpat2->GetNumDomains();
    CHECK(num_domains == 1);


    PatternLV* generic_patlv2 = newpat2->GetGenericPatternLVI();
    CHECK (generic_patlv2 != NULL);
    
    num_vectors = generic_patlv2->GetPatternSize();
    CHECK(num_vectors == 0);


    std::string default_aliasmap_name2 = generic_patlv2->GetDefaultAliasMapName();
    CHECK(default_aliasmap_name2.empty() == false);
    CHECK(default_aliasmap_name2 ==std::string("LTXC_DigMap"));


    //   test code for saving a pattern created from scratch

    auto fileptr2 = FileAPI::OFileStream("NewPat2.uno");
    CHECK_ABORT_FAIL(fileptr2 != nullptr);
    *fileptr2 << unisonString;

    newpat2->SavePattern(fileptr2, 0);



    // Create Pattern in existing NameSpace don't pass in the Default AliasMap, or digitaltype
    std::string digtype;

    status =  EVO_TIPattern::CreateNewPattern("Logic", "NewPat3", "./", "./", "VLSI", "AllPins", defaliasmap, digtype);
    CHECK(status == true);

    num_pats = TR_GetNumOfNames(EV_TI_PATTERN);
    CHECK(num_pats == 10);

    EVO_TIPattern *newpat3 = (EVO_TIPattern*) TR_FindSymbol ( "NewPat2", EV_TI_PATTERN);
    CHECK(newpat3 != NULL);
    
    num_domains = newpat3->GetNumDomains();
    CHECK(num_domains == 1);


    PatternLV* generic_patlv3 = newpat3->GetGenericPatternLVI();
    CHECK (generic_patlv3 != NULL);
    
    num_vectors = generic_patlv3->GetPatternSize();
    CHECK(num_vectors == 0);


    std::string default_aliasmap_name3 = generic_patlv3->GetDefaultAliasMapName();
    CHECK(default_aliasmap_name3.empty() == false);
    CHECK(default_aliasmap_name3 ==std::string("LTXC_DigMap"));



}



TEST(CreateSingleDomainPatternNewNamespace)
{
    int num_pats = TR_GetNumOfNames(EV_TI_PATTERN);
    CHECK(num_pats == 10);
    
    std::string defaliasmap;
    std::string digtype;
    // create pattern with empty alias map in new NameSpace (fail creation)
    bool status =  EVO_TIPattern::CreateNewPattern("Logic", "NewPat1NN", "./", "./", "NewNameSpace", "AllPins", defaliasmap, "D96");
    CHECK(status == false);

    // create pattern with empty digtype in new NameSpace (fail creation)
    status =  EVO_TIPattern::CreateNewPattern("Logic", "NewPat1NN", "./", "./", "NewNameSpace", "AllPins", "LTXC_DigMap", digtype);
    CHECK(status == false);

    
    //create pattern with empty digtype in new NameSpace 
    status =  EVO_TIPattern::CreateNewPattern("Logic", "NewPat1NN", "./", "./", "NewNameSpace", "AllPins", "LTXC_DigMap", "D96");
    CHECK(status == true);

    num_pats = TR_GetNumOfNames(EV_TI_PATTERN);
    CHECK(num_pats == 11);

    EVO_TIPattern *newpat = (EVO_TIPattern*) TR_FindSymbol ( "NewPat1NN", EV_TI_PATTERN);
    CHECK(newpat != NULL);
    
    int num_domains = newpat->GetNumDomains();
    CHECK(num_domains == 1);


    PatternLV* generic_patlv = newpat->GetGenericPatternLVI();
    CHECK (generic_patlv != NULL);
    
    int num_vectors = generic_patlv->GetPatternSize();
    CHECK(num_vectors == 0);

    std::string default_aliasmap_name = generic_patlv->GetDefaultAliasMapName();
    CHECK(default_aliasmap_name.empty() == false);
    CHECK(default_aliasmap_name ==std::string("LTXC_DigMap"));


    bool bstatus = false;

    // create new vector in the newly created pattern and verify it was created correctly.
    status = generic_patlv->InsertVector(0,1);
    CHECK(status == 0);

    std::string new_vector_data= "0000000000000000XXXXXXXXXXXXXXXX";
    bstatus = generic_patlv->SetVectorAliases(0, new_vector_data);
    CHECK(bstatus == true);

    EV_HeaderId headerid = generic_patlv->GetSignalHeaderId(0);
    CHECK(headerid.Valid() == true);
    bstatus = generic_patlv->SetSignalHeaderId(0, headerid);
    CHECK(bstatus == true);
    

    std::string wftref = "TS01";
    bstatus = generic_patlv->SetWFTRef(0, wftref);
    CHECK(bstatus == true);

    num_vectors = generic_patlv->GetPatternSize();
    CHECK(num_vectors == 1);

    std::string vec_wftref;
    bstatus = generic_patlv->GetWFRef(0, vec_wftref);
    CHECK(bstatus == true);
    CHECK(vec_wftref.empty() == false);
    CHECK(strcmp(wftref.c_str(), vec_wftref.c_str())==0);
    
    std::string vectorData;
    bstatus = generic_patlv->GetVectorAliases(0, vectorData);
    CHECK(bstatus == true);
    CHECK(vectorData.empty() == false);
    CHECK(strcmp(new_vector_data.c_str(), vectorData.c_str()) ==0); 


}


void CheckCreatePattern(int num_orig_pats, 
			bool clone,  
			const char* refpatname, 
			const char* newpatname, 
			const char* patSetupName,
			const char* pattype = NULL)
{
    IMPORT_UT_CONTEXT();
    
    int num_pats = TR_GetNumOfNames(EV_TI_PATTERN);
    CHECK(num_pats == num_orig_pats);


    bool status = true;
    if (clone == false) {
	status = EVO_TIPattern::CreatePattern(refpatname, pattype,  newpatname);
	CHECK (status == true);
    }
    else {
	status = EVO_TIPattern::ClonePattern(refpatname, newpatname);
	CHECK (status == true);
    }

    if(status == false)
        return;

    int num_pats2 = TR_GetNumOfNames(EV_TI_PATTERN);
    CHECK(num_pats2 == num_pats+1);


    EVO_TIPattern *newpat = (EVO_TIPattern*) TR_FindSymbol ( newpatname, EV_TI_PATTERN);
    CHECK(newpat != NULL);

    EVO_TIPattern *refpat = (EVO_TIPattern*) TR_FindSymbol (refpatname, EV_TI_PATTERN);
    CHECK(refpat != NULL);

    int num_domains_ref = refpat->GetNumDomains();
    int num_domains_new = newpat->GetNumDomains();
    CHECK(num_domains_new == num_domains_ref);

    int num_domain_groups_ref = refpat->GetNumDomainGroups();
    int num_domain_groups_new = newpat->GetNumDomainGroups();
    CHECK(num_domain_groups_ref == num_domain_groups_new);
    for (int domain_group_index = 0; domain_group_index < num_domain_groups_ref; domain_group_index++) {
	const char* domain_group_name_ref = refpat->GetDomainGroupName(domain_group_index);
	const char* domain_group_name_new = newpat->GetDomainGroupName(domain_group_index);
	CHECK(domain_group_name_ref != NULL);
	CHECK(domain_group_name_new != NULL);
	CHECK(strcmp(domain_group_name_ref, domain_group_name_new) == 0);
	
	int period_ratio_ref = refpat->GetPeriodRatio(domain_group_index);
	int period_ratio_new = newpat->GetPeriodRatio(domain_group_index);
	CHECK(period_ratio_ref == period_ratio_new);
	int num_group_domains_ref = refpat->GetNumDomainGroupDomains(domain_group_index);
	int num_group_domains_new = newpat->GetNumDomainGroupDomains(domain_group_index);
	CHECK(num_group_domains_ref == num_group_domains_new);
	for (int domain_index = 0; domain_index < num_group_domains_ref; domain_index++) {
	    int domain_ratio_ref = refpat->GetDomainGroupDomainRatio(domain_group_index, domain_index);
	    int domain_ratio_new = newpat->GetDomainGroupDomainRatio(domain_group_index, domain_index);
	    CHECK(domain_ratio_ref == domain_ratio_new);
	    const char* domain_name_ref = refpat->GetDomainGroupDomainName(domain_group_index, domain_index);
	    const char* domain_name_new = newpat->GetDomainGroupDomainName(domain_group_index, domain_index);
	    CHECK(domain_name_ref != NULL);
	    CHECK(domain_name_new != NULL);
	    CHECK(strcmp(domain_name_ref, domain_name_new) == 0);
	}
    }
    


    int num_ref_domains = refpat->GetNumDomains();
    int num_new_domains = newpat->GetNumDomains();
    CHECK(num_ref_domains == num_new_domains);

    for (int domain_index = 0; domain_index <num_ref_domains; domain_index++) {

	PatternLV* ref_generic_patlv = refpat->GetGenericPatternLVI(domain_index);
	CHECK (ref_generic_patlv != NULL);

	PatternLV* generic_patlv = newpat->GetGenericPatternLVI(domain_index);
	CHECK (generic_patlv != NULL);
	
	int num_vectors = 0;
	num_vectors  = generic_patlv->GetPatternSize();
	if (clone == false) {
	    CHECK(num_vectors == 10);
	}
	else {
	    int num_src_vectors = ref_generic_patlv->GetPatternSize();
	    CHECK(num_src_vectors == num_vectors);
	}

	
	const char* ref_def_wftref = ref_generic_patlv->GetDefaultWaveformRef();
	const char* def_wftref = generic_patlv->GetDefaultWaveformRef();
	if (ref_def_wftref != NULL && def_wftref != NULL) {
	    CHECK(strcmp(def_wftref,ref_def_wftref)== 0);
	}
	
	const char*  ref_def_vec = ref_generic_patlv->GetDefaultVectorString();
	const char*  new_def_vec = generic_patlv->GetDefaultVectorString();
	if (ref_def_vec != NULL && new_def_vec != NULL) {
	    CHECK(strcmp(new_def_vec,ref_def_vec)== 0);
	}

	
	EVP_PinSupportData* ref_PinSupportData = ref_generic_patlv->AllocatePinSupportData();;
	EVP_PinSupportData* new_PinSupportData = generic_patlv->AllocatePinSupportData();
	CHECK(ref_PinSupportData != NULL);
	CHECK(new_PinSupportData != NULL);
	
	
	// check the subset definitions
	int ref_num_subset_pins = ref_PinSupportData->GetNumSubsetPins();
	int new_num_subset_pins = new_PinSupportData->GetNumSubsetPins();
	CHECK(ref_num_subset_pins == new_num_subset_pins);
	
	for (int index = 0; index < ref_num_subset_pins; index++) {
	    const char* ref_subset_pin_name = ref_PinSupportData->GetSubsetPinName(index);
	    const char* new_subset_pin_name = new_PinSupportData->GetSubsetPinName(index);
	    CHECK(ref_subset_pin_name != NULL);
	    CHECK(new_subset_pin_name != NULL);
	    CHECK(strcmp(ref_subset_pin_name, new_subset_pin_name) == 0);
	    
	    const char* ref_subset_pin_pins = ref_PinSupportData->GetSubsetPinPins(index);
	    const char* new_subset_pin_pins = new_PinSupportData->GetSubsetPinPins(index);
	    CHECK(ref_subset_pin_pins != NULL);
	    CHECK(new_subset_pin_pins != NULL);
	    CHECK(strcmp(ref_subset_pin_pins, new_subset_pin_pins)==0);
	}
	
	// check the bus definitions
	int ref_num_bus_usages = ref_PinSupportData->GetNumBuses();
	int new_num_bus_usages = new_PinSupportData->GetNumBuses();
	CHECK(ref_num_subset_pins == new_num_subset_pins);
	
	for (int index = 0; index < ref_num_bus_usages; index++) {
	    const char* ref_bus_name = ref_PinSupportData->GetBusName(index);
	    const char* new_bus_name = new_PinSupportData->GetBusName(index);
	    CHECK(ref_bus_name != NULL);
	    CHECK(new_bus_name != NULL);
	    CHECK(strcmp(ref_bus_name, new_bus_name) == 0);
	    
	    const char* ref_bus_pins = ref_PinSupportData->GetBusPins(index);
	    const char* new_bus_pins = new_PinSupportData->GetBusPins(index);
	    CHECK(ref_bus_pins != NULL);
	    CHECK(new_bus_pins != NULL);
	    CHECK(strcmp(ref_bus_pins, new_bus_pins) == 0);
	    
	    int ref_bus_radix = ref_PinSupportData->GetBusRadix(index);
	    int new_bus_radix = new_PinSupportData->GetBusRadix(index);
	    CHECK(ref_bus_radix == new_bus_radix);
	    
	}
	
	
	if (generic_patlv->IsScanPattern() && ref_generic_patlv->IsScanPattern()) {
	    
	    // check background vector strings.
	    const char* defbgid = NULL;
	    const char* ref_dbgvec = ref_generic_patlv->GetBackgroundVectorString(defbgid);
	    const char* new_dbgvec = generic_patlv->GetBackgroundVectorString(defbgid);
	    CHECK(ref_dbgvec != NULL);
	    CHECK(new_dbgvec != NULL);
	    CHECK(strcmp(ref_dbgvec, new_dbgvec) == 0);
	    
	    int ref_num_bgids = ref_generic_patlv->GetNumBackgroundIds();
	    int new_num_bgids = generic_patlv->GetNumBackgroundIds();
	    for (int bgid_index = 0; bgid_index < ref_num_bgids; bgid_index++) {
		const char* ref_bgid =  ref_generic_patlv->GetBackgroundId(bgid_index);
		const char* new_bgid =  generic_patlv->GetBackgroundId(bgid_index);
		CHECK(ref_bgid != NULL);
		CHECK(new_bgid != NULL);
		CHECK(strcmp(ref_bgid, new_bgid)==0);
		
		const char* ref_bgvec = generic_patlv->GetBackgroundVectorString(ref_bgid);
		const char* new_bgvec = generic_patlv->GetBackgroundVectorString(new_bgid);
		CHECK(ref_bgvec != NULL);
		CHECK(new_bgvec != NULL);
		CHECK(strcmp(ref_bgvec, new_bgvec)==0);
	    }
	    
	    
	    // check scan defintion data
	    EVP_ScanSupportData* ref_scan_support_data = ref_generic_patlv->AllocateScanSupportData();
	    EVP_ScanSupportData* new_scan_support_data = generic_patlv->AllocateScanSupportData();
	    CHECK(ref_scan_support_data != NULL);
	    CHECK(new_scan_support_data != NULL);
	    
	    
	    int ref_num_scan_subset_recs = ref_scan_support_data->GetNumScanSubsetRecords();
	    int new_num_scan_subset_recs = new_scan_support_data->GetNumScanSubsetRecords();
	    CHECK(ref_num_scan_subset_recs == new_num_scan_subset_recs);
	    
	    for (int rec_index = 0; rec_index < ref_num_scan_subset_recs; ++rec_index) {
		// copy the ScanSubsetPins name
		const char* ref_scan_subset_pin_name = ref_scan_support_data->GetScanSubsetRecordName(rec_index);
		const char* new_scan_subset_pin_name = new_scan_support_data->GetScanSubsetRecordName(rec_index);
		CHECK(ref_scan_subset_pin_name != NULL);
		CHECK(new_scan_subset_pin_name != NULL);
		CHECK(strcmp(ref_scan_subset_pin_name, new_scan_subset_pin_name) == 0);
		
		int ref_num_scan_subset_pin_records = ref_scan_support_data->GetNumScanSubsetPinRecords(rec_index);
		int new_num_scan_subset_pin_records = new_scan_support_data->GetNumScanSubsetPinRecords(rec_index);
		CHECK(ref_num_scan_subset_pin_records == new_num_scan_subset_pin_records);
		
		for (int sub_rec_index = 0; sub_rec_index < ref_num_scan_subset_pin_records; ++sub_rec_index) {
		    // get the pins for this record
		    const char* ref_scan_subset_pin_pins = ref_scan_support_data->GetScanSubsetPinRecordPins(rec_index, sub_rec_index);
		    const char* new_scan_subset_pin_pins = new_scan_support_data->GetScanSubsetPinRecordPins(rec_index, sub_rec_index);
		    CHECK(ref_scan_subset_pin_pins != NULL);
		    CHECK(new_scan_subset_pin_pins != NULL);
		    CHECK(strcmp(ref_scan_subset_pin_pins, new_scan_subset_pin_pins)== 0);
		    
		    // get the chain length for this record
		    int ref_scan_subset_pin_chain_length = ref_scan_support_data->GetScanSubsetPinRecordLength(rec_index, sub_rec_index);
		    int new_scan_subset_pin_chain_length = new_scan_support_data->GetScanSubsetPinRecordLength(rec_index, sub_rec_index);
		    CHECK(ref_scan_subset_pin_chain_length == new_scan_subset_pin_chain_length);
		    
		    // get the FillMode for this record.
		    SignalHeaderScanFillMode ref_scan_subset_pin_fill_mode = ref_scan_support_data->GetScanSubsetPinRecordFillMode(rec_index, sub_rec_index);
		    SignalHeaderScanFillMode new_scan_subset_pin_fill_mode = new_scan_support_data->GetScanSubsetPinRecordFillMode(rec_index, sub_rec_index);
		    CHECK(ref_scan_subset_pin_fill_mode == new_scan_subset_pin_fill_mode);
		    
		    // get the FillAlias for this record
		    const char* ref_scan_subset_pin_fill_alias = ref_scan_support_data->GetScanSubsetPinRecordFillAlias(rec_index, sub_rec_index);
		    const char* new_scan_subset_pin_fill_alias = new_scan_support_data->GetScanSubsetPinRecordFillAlias(rec_index, sub_rec_index);
		    CHECK(ref_scan_subset_pin_fill_alias != NULL);
		    CHECK(new_scan_subset_pin_fill_alias != NULL);
		    CHECK(ref_scan_subset_pin_fill_alias[0] == new_scan_subset_pin_fill_alias[0]);
		}
	    }
	}


	std::string ref_default_aliasmap_name = ref_generic_patlv->GetDefaultAliasMapName();
	std::string default_aliasmap_name = generic_patlv->GetDefaultAliasMapName();
	CHECK(default_aliasmap_name.empty() == false);
	CHECK(default_aliasmap_name == ref_default_aliasmap_name);
	
	char ref_vector_str[512];
	char vector_str[512];
	int vstatus = 0;
	
	const char* ref_waveform_ref = NULL;
	const char* ref_header = NULL;

	if (clone == false) {
	    vstatus = ref_generic_patlv->GetVectorData(0, ref_vector_str, sizeof(ref_vector_str),  &ref_waveform_ref, &ref_header, false, false);
	    CHECK(vstatus == 0);
	}
	
	for (int vec = 0; vec < num_vectors; vec++) {
	    const char* waveform_ref = NULL;
	    const char* header = NULL;

	    if (clone) {
		// check labels
		std::string reflabel;
		std::string newlabel;
		bool bstatus = ref_generic_patlv->GetLabel(vec, reflabel);
		CHECK(bstatus == true);

		bstatus = generic_patlv->GetLabel(vec, newlabel);
		CHECK(bstatus == true);
		if (reflabel.empty() == false) {
		    CHECK(strcmp(reflabel.c_str(), newlabel.c_str()) == 0);
		}
		else {
		    CHECK(newlabel.empty()== true);
		}


		// check micro-instructions
		std::string refmicroInst;
		std::string newmicroInst;
		bstatus = ref_generic_patlv->GetMicroInstruction(vec, refmicroInst);
		CHECK(bstatus == true);

		bstatus = generic_patlv->GetMicroInstruction(vec, newmicroInst);
		CHECK(bstatus == true);
		if (refmicroInst.empty() == false)
		    CHECK(strcmp(refmicroInst.c_str(), newmicroInst.c_str()) == 0);
		else
		    CHECK(newmicroInst.empty() == true);

		// check comments

	     // get the comments 
	     std::string refcomments;
	     std::string newcomments;

	     // check before vector comments
 	     bstatus = ref_generic_patlv->GetComment(vec, EV_COMMENT_BEFORE_VECTOR, refcomments);
	     CHECK(bstatus == true);

	     bstatus = generic_patlv->GetComment(vec, EV_COMMENT_BEFORE_VECTOR, newcomments);
	     CHECK(bstatus == true);

	     if (refcomments.empty() == false) 
		 CHECK(strcmp(refcomments.c_str(), newcomments.c_str()) == 0);
	     else 
		 CHECK(newcomments.empty()== true);


	     // check before at vector comments
 	     bstatus = ref_generic_patlv->GetComment(vec, EV_COMMENT_AT_VECTOR, refcomments);
	     CHECK(bstatus == true);

	     bstatus = generic_patlv->GetComment(vec, EV_COMMENT_AT_VECTOR, newcomments);
	     CHECK(bstatus == true);

	     if (refcomments.empty() == false) 
		 CHECK(strcmp(refcomments.c_str(), newcomments.c_str()) == 0);
	     else 
		 CHECK(newcomments.empty()== true);


	     // check before after vector comments
 	     bstatus = ref_generic_patlv->GetComment(vec, EV_COMMENT_AFTER_VECTOR, refcomments);
	     CHECK(bstatus == true);

	     bstatus = generic_patlv->GetComment(vec, EV_COMMENT_AFTER_VECTOR, newcomments);
	     CHECK(bstatus == true);

	     if (refcomments.empty() == false) 
		 CHECK(strcmp(refcomments.c_str(), newcomments.c_str()) == 0);
	     else 
		 CHECK(newcomments.empty()== true);
	    }

	    if (clone == true) {
		vstatus = ref_generic_patlv->GetVectorData(vec, ref_vector_str, sizeof(ref_vector_str),  &ref_waveform_ref, &ref_header);
		CHECK(vstatus == 0);
	    }

	    vstatus = generic_patlv->GetVectorData(vec, vector_str, sizeof(vector_str),  &waveform_ref, &header);
	    CHECK(vstatus == 0);
	    CHECK(waveform_ref != NULL);
	    CHECK(header != NULL);
	    CHECK(ref_waveform_ref != NULL);
	    CHECK(ref_header != NULL);
	    CHECK(strcmp(vector_str, ref_vector_str) == 0);
	}
    }

    if (clone) {
	// verify the cloned pattern was added to the pattern setup object and
	// the PatternMap object.

	EVO_PatSetup *patSetup = (EVO_PatSetup*) TR_FindSymbol (patSetupName, EV_PAT_SETUP);
	CHECK(patSetup != NULL);

	const char* namespaceName = patSetup->GetNamespace();
	CHECK(namespaceName != NULL);
	EVO_PatternMap * patMap = EVO_PatSetup::FindPatternMap(namespaceName);
	CHECK(patMap != NULL);
	
	// make sure the pattern has been added to the patternMap
	int patIndex = patMap->FindPattern(newpatname);
	CHECK(patIndex > 0);
	
	const EVO_PatSetup* PMpatSetup = patMap->GetPatSetup(patIndex);
	CHECK(patSetup == PMpatSetup);
	
	int psRowIndex = patSetup->FindPatternListRowObject(newpat);
	CHECK(psRowIndex > 0);

	CheckCompilePattern(newpatname, newpat);
    }

}

TEST(CreatePatFromRefPattern)
{
    int num_orig = 11;		
    CheckCreatePattern(num_orig,    false, "VPatA", "NewPatA", NULL, "Logic");
    CheckCreatePattern(num_orig+1,  false, "VPatB", "NewPatB", NULL, "Logic");
    CheckCreatePattern(num_orig+2,  false, "VScanPatA", "NewScanPatA", NULL, "Scan");
    CheckCreatePattern(num_orig+3,  false, "VPatA_MTD", "NewVPatA_MTD", NULL, "Logic");
    CheckCreatePattern(num_orig+4,  false, "VScanPatA", "NewVPatA2", NULL, "Logic");
    CheckCreatePattern(num_orig+5,  false, "VScanPatA", "NewKap1", NULL, "Kap");
    CheckCreatePattern(num_orig+6,  false, "VPatA", "NewKap2", NULL, "Kap");
    CheckCreatePattern(num_orig+7,  false, "NewKap1", "NewKap3", NULL, "Kap");
    CheckCreatePattern(num_orig+8,  false, "NewKap1", "NewVPatA3", NULL, "Logic");
    CheckCreatePattern(num_orig+9,  false, "VPatA", "NewScanPatA2", NULL, "Scan");
    CheckCreatePattern(num_orig+10, false, "NewPat1NN", "NewVPatA4", NULL, "Logic");
}



TEST (ClonePatternTest)
{
    int num_orig = 22;
    CheckCreatePattern(num_orig,    true, "VPatA", "CNewPatA", "VPSA");
    CheckCreatePattern(num_orig+1,  true, "VPatB", "CNewPatB", "VPSA");
    CheckCreatePattern(num_orig+2,  true, "VScanPatA", "CNewScanPatA", "VPSA");
    CheckCreatePattern(num_orig+3,  true, "VPatA_MTD", "CNewVPatA_MTD", "VPSA_MTD");
    CheckCreatePattern(num_orig+4,  true, "VKapPat", "CNewKapPat", "VPSA");
    CheckCreatePattern(num_orig+5,  true, "VPatA_UD_no_def_vector", "CNewVPatA_UD_no_def_vector", "VPSA");
}

TEST (NegClonePatternTest)
{
    bool status = true;
    status = EVO_TIPattern::ClonePattern("VPatA", "name with spaces");
    CHECK (status == false);
}


bool PreSetupPattern()
{
  return CompilePatterns("CreatePatternsSUT.una");
}

bool PostSetup(void)
{
    return true;
}


LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP( "CreatePatternsSUT.una", PreSetupPattern, PostSetup);


