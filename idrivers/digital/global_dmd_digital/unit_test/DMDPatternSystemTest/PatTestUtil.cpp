#include "PatTestUtil.h"
/*
DigitalPatternTestSupport::DigitalPatternTestSupport( const char *pattern_name )
{
  PatName = pattern_name;
  //Pattern tmpPat(PatName);
  Pat = *(new Pattern(PatName));
  int ii;
  for (ii = 0; ii < 16; ii++)
	D2C[ii] = ii + 16;
  NumFails = getExpectedFailCount();
}

bool DigitalPatternTestSupport::GetStat(char dr, char cp, char &dlchar)
{
    for (int ii = 0; ii < sizeof(MSDIExpect)/sizeof(MSDIExpect[0]); ii++) {
	if ((MSDIExpect[ii].Drive == dr) && (MSDIExpect[ii].Compare == cp)) {
	    dlchar = (MSDIExpect[ii].Pass) ? MSDIExpect[ii].PChar : MSDIExpect[ii].FChar;
	    return MSDIExpect[ii].Pass;
	}
    }
    dlchar = '.';
    return true;
}

int DigitalPatternTestSupport::getExpectedFailCount()
{
  Cycles.clear();
  Vec.clear();
  PinMask.clear();
  DLStr.clear();
  //if (PatName != NULL) {
  //Pattern Pat(PatName);
  if (Pat.Valid()) {
	int npins = 0;
	for (std::map<int, int>::const_iterator it = D2C.begin(); it != D2C.end(); ++it) {
	  if (it -> first >= npins)
		npins = it -> first + 1;
	  if (it -> second >= npins)
		npins = it -> second + 1;
	}
	int nvecs = Pat.GetNumberOfVectors();
	int nfails = 0;
	int cycle = 1;
	for (int vec = 0; vec < nvecs; vec++) {
	  int rpt_val = 1;
	  StringS UInst = Pat.GetMicroInstruction(vec);
	  char ubuff[1024];
	  strcpy(ubuff, (const char *)UInst);
	  char *repeat = strstr(ubuff, "RPT");
	  if (repeat != NULL) {
		rpt_val = atoi(repeat + 4);
	  }
	  StringS VecStr = Pat.GetVectorString(vec);
	  bool has_fail = false;
	  unsigned int mask = 0;
	  std::string dlstr(npins, '.');
	  int bit = 0;
	  for (std::map<int, int>::const_iterator it1 = D2C.begin(); it1 != D2C.end(); ++it1) {
		int dr_index = it1 -> first;
		int cp_index = it1 -> second;
		if ((dr_index < VecStr.Length()) && (cp_index < VecStr.Length())) {
		  char dlchar = '.';
		  bool pass = GetStat(VecStr[dr_index], VecStr[cp_index], dlchar);
		  dlstr[cp_index] = dlchar;
		  if (pass == false) {
			has_fail = true;
			mask |= (1 << bit);
		  }
		  bit++;
		}
	  }
	  for (int zz = 0; zz < rpt_val; zz++) {
		if (has_fail) {
		  Cycles.push_back(cycle);
		  Vec.push_back(vec);
		  PinMask.push_back(mask);
		  DLStr.push_back(dlstr);
		}
		cycle++;
	  }
	}
	return Cycles.size();
  }
  return 0;
}
*/
