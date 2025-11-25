////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      EVCT_Section.cxx
// Created:     Friday February 3, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              2/3/06         Split this class into own file (was in EVO_CTest.cxx)
//
////////////////////////////////////////////////////////////////////////////////

#include <EVO_CTest.hxx>
#include <string.h>
#include <UTL_UTest.h>

#if PHASE_EXEC_LIB
#include <RunTimeData.hxx>
#endif


//------------------------------------------------------------------------------
//
//                   class EVCT_Section
//
//------------------------------------------------------------------------------
EVCT_Section::EVCT_Section()
  : BaseSharedObject(),
    name(),
    tests(BASE_SHARED_SHMINFO),
    numTests(0),
    Attributes(),
    enabled(true),
    testGroupIndexArray (BASE_SHARED_SHMINFO, -1, 8, 0),
    SharedAttributes (NO_ATTRIBUTE),
    sectionProgramSectionId (-1)
{
  // Intentionally left blank
}

EVCT_Section::EVCT_Section(const char *nm)
  : BaseSharedObject(),
    name(nm, BASE_SHARED_SHMINFO),
    tests(BASE_SHARED_SHMINFO),
    numTests(0),
    Attributes(),
    enabled(true),
    testGroupIndexArray (BASE_SHARED_SHMINFO, -1, 8, 0),
    SharedAttributes (NO_ATTRIBUTE),
    sectionProgramSectionId (-1)
{
  // Intentionally left blank
}

EVCT_Section::EVCT_Section(const EVCT_Section& sect, const EVO_CTest *parent, const FlowNodeMap *nodeMap)
  : BaseSharedObject(),
    name(sect.name, BASE_SHARED_SHMINFO),
    tests(sect.tests, BASE_SHARED_SHMINFO),
    numTests(sect.numTests),
    Attributes(sect.Attributes, BASE_SHARED_SHMINFO),
    enabled(sect.enabled),
    testGroupIndexArray (sect.testGroupIndexArray, BASE_SHARED_SHMINFO),
    SharedAttributes (sect.SharedAttributes),
    sectionProgramSectionId (sect.sectionProgramSectionId)
{
  // replace the test group if doing subflow cloning
  if (nodeMap) {
    for (int idx = 0; idx < numTests; ++idx) {
      EVO_SharedFlowNode *node = tests[idx].dref();
      if (node) {
        FlowNodeMap::const_iterator itr = nodeMap->find(node);
        if (itr != nodeMap->end())
          tests[idx] = itr->second;
      }
    }
  }

  AddAncestorToTests(parent);
}

  
EVCT_Section::~EVCT_Section()
{
  name.free();
  Attributes.free();
}

/*
 * Diana 2/24/06 - This was needed when EVO_CTest contained an ObjectArray of
 * EVCT_Sections. Now it is an array of pointers to sections, so this is no longer
 * needed. And since it is now incomplete (due to addition of runtime data in the
 * sections) I am just going to comment it out. Leaving it here in case we have need
 * of it in the future because the basics are here.
 *
bool EVCT_Section::operator==(const EVCT_Section &section) const
{
  if (this == &section) return true;

  const char *otherSectionName = section.GetName();
  const char *sectionName = GetName();
  bool nameSame = false;
  
  // if neither has a name, then that is treated as the same name
  // if both have names, then the name must be the same
  if (otherSectionName == NULL  &&  sectionName == NULL)
    nameSame = true;
  else if (otherSectionName != NULL  &&  sectionName != NULL)
    nameSame = (strcmp(otherSectionName, sectionName) == 0);

  if (!nameSame)
    return false;

  if (enabled != section.enabled  ||  numTests != section.numTests)
    return false;

  for (int i = 0; i < numTests; i++)
    if (GetTest(i) != section.GetTest(i))
      return false;

  return true;
}
*/

EVO_Test* EVCT_Section::GetTest(int index) const
{
  if (index < 0 || index >= numTests)
    return 0;

  EVO_SharedFlowNode *flownode = tests[index].dref();
  return (EVO_Test *)(flownode ? flownode->GetExecuteObj() : 0);
}

EVO_FlowNode *EVCT_Section::GetTestGroup(int index) const
{
  EVO_SharedFlowNode *shared = GetTestGroupShared(index);
  return (shared ? shared->GetFirstFlowNode() : 0);
}

EVO_SharedFlowNode *EVCT_Section::GetTestGroupShared(int index) const
{
  return (index >= 0 || index < numTests ? tests[index].dref() : 0);
}


int EVCT_Section::AddTest(EVO_SharedFlowNode &testGrp)
{
  tests[numTests] = testGrp;
  testGroupIndexArray[numTests] = -1;
  return numTests++;
}


int EVCT_Section::InsertTest(int beforeIndex, EVO_SharedFlowNode &testGrp)
{
  int index = -1;
  if (beforeIndex == 0  &&  numTests == 0)
    index = AddTest(testGrp);
  else if (beforeIndex >= 0  &&  beforeIndex < numTests) {
    tests.Skootch(beforeIndex);
    testGroupIndexArray.Skootch(beforeIndex);
    index = beforeIndex;
    tests[index] = testGrp;
    testGroupIndexArray[index] = -1;
    numTests++;
  }
  return index;
}


EVO_SharedFlowNode* EVCT_Section::ReplaceTest(int index, EVO_SharedFlowNode &testGrp)
{
  EVO_SharedFlowNode *oldTestGrp = 0;
  if (index >= 0  &&  index < numTests  &&  tests[index].dref() != &testGrp) {
    oldTestGrp   = tests[index].dref();
    tests[index] = testGrp;
    testGroupIndexArray[index] = -1;
  }
  return oldTestGrp;
}


EVO_SharedFlowNode* EVCT_Section::RemoveTest(int index)
{
  EVO_SharedFlowNode *testGrp = 0;
  if (index >= 0  &&  index < numTests) {
    testGrp = tests[index].dref();
    tests.Squeeze(index);
    testGroupIndexArray.Squeeze(index);
    numTests--;
  }
  return testGrp;
}


void EVCT_Section::RemoveAncestorFromTests(EVO_CTest *anc)
{
  // the CTest calls this if this section is being removed from it and when the 
  // entire CTest is being deleted - I can't do this in the section destructor
  // without a back pointer to the CTest as a member variable and I'd rather not
  // add that just for this
  if (anc == NULL) return;
  
  for (int i = 0; i < numTests; i++) {
    tests[i]->DelAncestor(anc);
    UTL_UTest *test = tests[i]->GetTestGroupExecObj();
    if (test != NULL)
      test->DelAncestor(anc);

  }
}

void EVCT_Section::AddAncestorToTests(const EVO_CTest *anc)
{
  if (!anc)
    return;
  
  for (int idx = 0; idx < numTests; ++idx) {
    tests[idx]->AddAncestor(anc);
    UTL_UTest *test = tests[idx]->GetTestGroupExecObj();
    if (test)
      test->AddAncestor(anc);

  }
}

// ---------------------------------------------------------------------------

EVCT_Section::SharedResourceAttr EVCT_Section::SetAttributes(const EVO_CTest *ctest,
                                                             const char      *attr)
{
  const char *current_section_attr = GetAttributes ();
  if (attr && current_section_attr && strcmp(attr, current_section_attr) == 0)
    // No change, attr is same as current_section_attr
    return NO_ATTRIBUTE;

  SharedResourceAttr OldAttr = GetSharedResourceAttr ();
  if (!UpdateSharedResourceAttr(ctest, attr)) // if invalid attributes
      return NO_ATTRIBUTE;

  SharedResourceAttr NewAttr = GetSharedResourceAttr ();
  return (SharedResourceAttr)(OldAttr ^ NewAttr); // XOR to identify the change in attr
}

// ---------------------------------------------------------------------------

int EVCT_Section::GetTestGroupIndex(int test_idx) const
{
    return testGroupIndexArray[test_idx];
}

// ---------------------------------------------------------------------------

void EVCT_Section::SetTestGroupIndex(int test_idx, int test_group_idx)
{
    testGroupIndexArray[test_idx] = test_group_idx;
}

//------------------------------------------------------------------------------

bool EVCT_Section::HasSharedResourceAttr (SharedResourceAttr attr) const
{
    return ((SharedAttributes & attr) ? true : false);
}

//------------------------------------------------------------------------------

namespace {
  struct ValidAttributeResourceStruct {
      const char				*Token;
      EVCT_Section::SharedResourceAttr	 TokenAttr;
      const char				*TokenDesc;
  };

  // currently no attributes are supported
  struct ValidAttributeResourceStruct ValidAttributeResourceDatabase[] = {
  };

  const int NumValidAttributeResourceTokens = sizeof (ValidAttributeResourceDatabase) / sizeof (struct ValidAttributeResourceStruct);
};

//------------------------------------------------------------------------------

// Static method to return the index'th token string
const char *EVCT_Section::GetAttributeTokenString (int index)
{
    const char *token_string = NULL;
    if ((index >= 0) && (index < NumValidAttributeResourceTokens)) {
	token_string = ValidAttributeResourceDatabase[index].Token;
    }
    return (token_string);
}

//------------------------------------------------------------------------------

// Static method to return the index'th token enumeration value
EVCT_Section::SharedResourceAttr EVCT_Section::GetAttributeTokenEnum (int index)
{
    EVCT_Section::SharedResourceAttr token_attr = NO_ATTRIBUTE;
    if ((index >= 0) && (index < NumValidAttributeResourceTokens)) {
	token_attr = ValidAttributeResourceDatabase[index].TokenAttr;
    }
    return (token_attr);
}

//------------------------------------------------------------------------------

// Static method to return the token string for the bit-field enumeration
const char *EVCT_Section::GetAttributeTokenString (SharedResourceAttr attr_enum)
{
    for (int index = 0; index < NumValidAttributeResourceTokens; index++) {
	if (EVCT_Section::GetAttributeTokenEnum (index) == attr_enum) {
	    return EVCT_Section::GetAttributeTokenString (index);
	}
    }
    return NULL;
}

//------------------------------------------------------------------------------

extern void StripWhiteSpaces (const char *old_name, char* new_name);	// defined in SeqActions.cxx

//------------------------------------------------------------------------------
// to validate whether the attr is valid string or not and update if valid
// returns true if valid attr, else false
bool EVCT_Section::UpdateSharedResourceAttr(const EVO_CTest *ctest, const char *attr)
{
    if (!attr || *attr == '\0') { // clear attributes if empty string
        SharedAttributes = NO_ATTRIBUTE;
        Attributes.free();
        return true;
    }

    bool valid_attr_tokens = true;
    int  attributes = 0;
    char stripped_ws_token[1024];
    char dup_attr_string[1024];
    strcpy (dup_attr_string, attr);
    // Search for 1st token
    char* l;
    char *token = strtok_r (dup_attr_string, ",", &l);
    while (token != NULL) {
        StripWhiteSpaces (token, stripped_ws_token);
        if (stripped_ws_token[0] != '\0') {
            bool found = false;
            for (int ii = 0; ii < NumValidAttributeResourceTokens; ii++) {
                if (strcmp (stripped_ws_token, EVCT_Section::GetAttributeTokenString (ii)) == 0) {
                    found = true;
                    break;	// out of for (int ii = 0; ...) loop
                } // if (strcmp (stripped_ws_token, ...))
            } // for (int ii = 0; ...)
            if (!found) {
                // Warning message: Invalid attribute token '$stripped_ws_token' found for section 'section_name' in Concurrent Test '%s'. This token will be ignored.
                EV_String errorStr;
                errorStr.sprintf ("Attribute token '%s' is invalid for section '%s' in Concurrent TestGroup '%s'. This token will be ignored.\n",
                                  EV_NS(stripped_ws_token), EV_NS(GetName()),
                                  EV_NS(ctest ? ctest->GetDisplayName() : "Unknown"));
                tr_error_handler (ERR_ADVISORY, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
                                  errorStr.getString ());
                valid_attr_tokens = false;
            } // if (!found)
        } // if (stripped_ws_token[0] != '\0')
        // Continue the search for next token
        token = strtok_r (NULL, ",", &l);
    } // while (token != NULL)
    
    if (valid_attr_tokens) {
        SharedAttributes = (SharedResourceAttr)attributes;
        Attributes.strcpy(attr, BASE_SHARED_SHMINFO);
    }

    return (valid_attr_tokens);
}

//------------------------------------------------------------------------------

int EVCT_Section::GetSectionProgramSectionId() const
{
    return (sectionProgramSectionId);
}

//------------------------------------------------------------------------------

void EVCT_Section::SetSectionProgramSectionId(int program_section_id)
{
    sectionProgramSectionId = program_section_id;
}

//------------------------------------------------------------------------------

void EVCT_Section::DebugDump (FILE *file, int indent) const
{
  fprintf (file, "%sDebugDump of EVCT_Section (this=%p):\n", Indent (indent), this);
  fprintf (file, "%sname: %s, numTests: %d, enabled: %s, sectionProgramSectionId: %d\n", Indent (indent + 1),
           EV_NS(GetName ()), numTests, (enabled ? "True" : "False"), sectionProgramSectionId);
  fprintf (file, "%sAttributes: 0x%08x (%s)\n", Indent (indent + 1), (int)(GetSharedResourceAttr ()), EV_NS(GetAttributes()));

  for (int test_index = 0; test_index < numTests; test_index++) {
    EVO_Test *test = GetTest (test_index);
    fprintf (file, "%stests[%d] = %p (%s)\n", Indent(indent + 1),
             test_index, test, EV_NS((test != NULL) ? test -> GetDisplayName () : "NULL"));
  }
}



//------------------------------------------------------------------------------
//
//                   class EVCT_TestIterator
//
//------------------------------------------------------------------------------
EVCT_TestIterator::EVCT_TestIterator(const EVO_CTest &ct, bool updateRTD)
  : ctest(ct),
    currentSection(NULL),
    numSections(ct.NumSections()),
    sectionIndex(0),
    numTests(0),
    testIndex(0),
    updateRunTimeData(updateRTD)
{
  Reset();
}

void EVCT_TestIterator::updateSectionInRuntime(int sectIndex)
{
#if PHASE_EXEC_LIB
  if (updateRunTimeData)
    ev_RunTime.SetActiveSection(sectIndex);
#else
  //sectIndex; // keep the compiler happy
#endif
}

void EVCT_TestIterator::Reset()
{
  sectionIndex = 0;
  testIndex = 0;
  
  if (numSections > 0) {
    currentSection = ctest.GetSection(0);
    numTests = currentSection->NumTests();

    // if there are no tests in the first section, then use operator++ to advance
    // until we find a section with tests in it
    if (numTests == 0)
      operator++();
    else
      updateSectionInRuntime (sectionIndex);
  }
  else {
    currentSection = NULL;
    numTests = 0;
  }
}


void EVCT_TestIterator::operator++()
{
  if (Done()) return;

  // Advance to the next test
  testIndex++;
  
  if (testIndex >= numTests) {
    // advance to the next section
    if (++sectionIndex >= numSections) {
      currentSection = NULL;      // we are Done
      updateSectionInRuntime(-1);
    }
    else {
      // set up start of next section
      testIndex = 0;
      numTests = 0;

      // Note: there should be no NULL sections, if there are any then something is
      // wrong and the end result is that iteration will cease at the null section
      // because numTests will be 0, operator++ will be called again, and Done will
      // be true.
      currentSection = ctest.GetSection(sectionIndex);
      if (currentSection != NULL)
        numTests = currentSection->NumTests();

      // skip over sections that have no tests
      if (numTests == 0)
        operator++();
      else
        updateSectionInRuntime (sectionIndex);
    }
  }
}
