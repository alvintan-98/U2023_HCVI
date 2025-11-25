#include "TestProg.hxx"
#include "RunTimeData.hxx"

#include "Unison.h"
#include "UTL_PatBurst.h"
#include "utl_ObjectAccessor.h"
#include "UTL_UTest.h"
#include "UnisonErrors.h"
#include "PatSetup.hxx"
#include "UTL_GenBurstExec.h"
#include "UTL_BurstLoader.h"

using namespace std;

utl_PatBurst::utl_PatBurst() : utl_BasicObj(UTL::OBJ_PATTERN_BURST), PatSetup(NULL), burstIndex(-1), Name(), validBurst(false)
{
}

utl_PatBurst::utl_PatBurst(const char *name) : utl_BasicObj(UTL::OBJ_PATTERN_BURST), PatSetup(NULL), burstIndex(-1), Name(name)
{
	ParseBurstFullName(Name, setupName, burstName);
	CheckSetup();
	validBurst=BurstNameExists(Name.c_str());
}

utl_PatBurst::utl_PatBurst(const utl_PatBurst &ot) : utl_BasicObj(ot), PatSetup(NULL), burstIndex(-1), Name(ot.Name)
{
	ParseBurstFullName(Name, setupName, burstName);
	CheckSetup();
	validBurst=BurstNameExists(Name.c_str());
}

utl_PatBurst::utl_PatBurst(const char *name, const utl_PatBurst &ot) : utl_BasicObj(ot), PatSetup(NULL), burstIndex(-1), Name(name)
{
	ParseBurstFullName(Name, setupName, burstName);
	CheckSetup();
	validBurst=BurstNameExists(Name.c_str());
}

utl_PatBurst::~utl_PatBurst()
{
}

utl_PatBurst &utl_PatBurst::operator = (const utl_PatBurst &ot)
{
	Name = ot.Name;
	PatSetup = NULL;
	burstIndex = -1;
	ParseBurstFullName(Name, setupName, burstName);
	CheckSetup();
	validBurst=BurstNameExists(Name.c_str());
	return *this;
}

bool utl_PatBurst::operator == (const utl_PatBurst &ot) const
{
	if ((Name == ot.Name) && (PatSetup != NULL) && (ot.PatSetup != NULL)) {
		// They are the same if the name is the same and the Namespace is the same
		if (PatSetup -> GetCpgid() == ot.PatSetup -> GetCpgid())
			return true;
	}
	return false;
}

bool utl_PatBurst::operator != (const utl_PatBurst &ot) const
{
	return (operator == (ot)) ? false : true;
}

void utl_PatBurst::ParseBurstFullName(const std::string& burstFullName, std::string& patSetupName, std::string& burstName)
{
	int idx = burstFullName.find( "." );
	if( idx != -1 )	{
		burstName = burstFullName.substr(idx+1, burstFullName.length()-idx);
		patSetupName = burstFullName.substr(0, idx);
	}
	else {
		burstName = "";
		patSetupName = "";
	}
}

bool utl_PatBurst::BurstNameExists(const char *name)
{
	if (!name)
		return false;

	string setup, burst;
	ParseBurstFullName(name, setup, burst);
	EVO_PatSetup* patSetup = (EVO_PatSetup*)TR_FindSymbol( setup.c_str(), EV_PAT_SETUP );
	if (patSetup != NULL) 
	{
		int index = patSetup -> GetPatternBurstIdx(burst.c_str());

		return (index >= 0);
	}
	return false;
}

void utl_PatBurst::CheckSetup() const
{
	if ((PatSetup == NULL) && (setupName.size() > 0))
		((utl_PatBurst *)this) -> PatSetup = (EVO_PatSetup*)TR_FindSymbol( setupName.c_str(), EV_PAT_SETUP ); // CheckSetup needs to be const, this is Lazy behavior
}

EV_PatternBurst* utl_PatBurst::GetBurst() const
{
	CheckSetup();

	EV_PatternBurst* burst = NULL;
	if (PatSetup != NULL) {
		if(burstIndex>=0 && burstIndex < PatSetup->GetNumPatternBursts()) {
			const char* idxBurstName = PatSetup -> GetPatternBurstName(burstIndex);
			if(idxBurstName) {
				if(!strcmp(burstName.c_str(), idxBurstName)) {
					burst = PatSetup -> GetPatternBurst(burstIndex);
				}
			}
		}
		if(burst == NULL) {
			((utl_PatBurst *)this) -> burstIndex = PatSetup -> GetPatternBurstIdx(burstName.c_str()); // GetBurst needs to be const, this is Lazy behavior
			if (burstIndex >= 0) {
				burst = PatSetup -> GetPatternBurst(burstIndex);
			}
		}
	}

	return burst;
}

int utl_PatBurst::GetIdentifier () const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		return burst->m_ExecID;
	}
	return -1;
}

int utl_PatBurst::GetStopCount() const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		const Expr *ee = burst -> GetStopCountExpr();
		if (ee != NULL) {
			int count = ee -> GetIntValue();
			if (count != TR_NO_INT)
				return count;
		}
	}
	return -1;
}

void utl_PatBurst::SetStopCount(const int count)
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		char buff[1024];
		sprintf(buff, "%d", count);
		burst -> SetStopCount(buff);
	}
}

int utl_PatBurst::GetIgnoreCount() const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		const Expr *ee = burst -> GetIgnoreCountExpr();
		if (ee != NULL) {
			int count = ee -> GetIntValue();
			if (count != TR_NO_INT)
				return count;
		}
	}
	return -1;
}

void utl_PatBurst::SetIgnoreCount(const int count)
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		char buff[1024];
		sprintf(buff, "%d", count);
		burst -> SetIgnoreCount(buff);
	}
}

int utl_PatBurst::GetNumberOfRows() const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		return burst -> GetNumRows();
	}
	return 0;
}

const char *utl_PatBurst::GetTag(int row)
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		int nrows = burst -> GetNumRows();
		if ((row >= 0) && (row < nrows))
			return burst -> GetRowName(row);
	}
	return NULL;
}

const Expr *utl_PatBurst::GetStartLabelExpr(int row) const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		int nrows = burst -> GetNumRows();
		if ((row >= 0) && (row < nrows)) {
			const EV_PatternBurstRow *burst_row = burst -> GetRow(row);
			if (burst_row != NULL)
				return burst_row -> GetStartLabelExpr();
		}
	}
	return NULL;
}

const Expr *utl_PatBurst::GetEndLabelExpr(int row) const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		int nrows = burst -> GetNumRows();
		if ((row >= 0) && (row < nrows)) {
			const EV_PatternBurstRow *burst_row = burst -> GetRow(row);
			if (burst_row != NULL)
				return burst_row -> GetEndLabelExpr();
		}
	}
	return NULL;
}

const Expr *utl_PatBurst::GetActionExpr(int row) const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		int nrows = burst -> GetNumRows();
		if ((row >= 0) && (row < nrows))
			return burst -> GetRowActionExpr(row);
	}
	return NULL;
}

UTL::BURST_ACTION utl_PatBurst::GetAction(int row) const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		int nrows = burst -> GetNumRows();
		if ((row >= 0) && (row < nrows))
			return burst -> GetRowAction(row);
	}
	return UTL::ACTION_NOACTION;
}

const EVO_TIPattern *utl_PatBurst::GetPattern(int row) const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		int nrows = burst -> GetNumRows();
		if ((row >= 0) && (row < nrows)) {
			const BaseSymbol *symb = burst -> GetRowPattern(row);
			if ((symb != NULL) && (symb -> GetType() == EV_TI_PATTERN))
				return (EVO_TIPattern *)symb;
		}
	}
	return NULL;
}

int utl_PatBurst::GetNumLoadedPatterns() const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		const UTL_BurstLoader* loader = burst->GetLoader();
		if(loader) {
			return loader->GetNumPatterns();
		}
	}
	return 0;
}

const EVO_TIPattern *utl_PatBurst::GetLoadedPattern(int index) const
{
	EV_PatternBurst* burst = GetBurst();
	if (burst != NULL) {
		const UTL_BurstLoader* loader = burst->GetLoader();
		if(loader) {
			if ((index < 0) || (index >= loader->GetNumPatterns())) {
				return NULL;
			}

			return loader->GetPattern( index );
		}
	}
	return NULL;
}

const UTL::StringS utl_PatBurst::GetText() const
{
	UTL::StringS str = Name.c_str();
	return str;
}

void utl_PatBurst::Print() const
{
	UTL::StringS str = GetText();
	cout << str;
}

void utl_PatBurst::CopyContent(const utl_BasicObj &ot)
{
	if (ot.GetType() == UTL::OBJ_PATTERN_BURST) {
		utl_PatBurst *ptr = ((utl_PatBurst *)&ot);
		*this = *ptr;
	}
}

void utl_PatBurst::Reclaim()
{
	delete this;
}

bool utl_PatBurst::VMEqual(const utl_BasicObj &ot) const
{
	if ((this != NULL) && (GetType() == UTL::OBJ_PATTERN_BURST) && (ot.GetType() == UTL::OBJ_PATTERN_BURST))
		return (*this) == ((const utl_PatBurst &)ot);
	return false;
}

const char *utl_PatBurst::GetVMName() const
{
	return Name.c_str();
}

const char *utl_PatBurst::GetSetupName() const
{
	return setupName.c_str();
}

const char *utl_PatBurst::GetBurstName() const
{
	return burstName.c_str();
}

