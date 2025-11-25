#pragma once
// ***************************************************************************** 
// File: UTL_PatBurst.h
// API definition local objects access 

#include "UnisonInclude.h"
#include "BaseObjSupport.h"
#include <vector>
#include "expr.hxx"

class utl_PatBurst : public utl_BasicObj {
public:
	utl_PatBurst();
	utl_PatBurst(const char *name);
	utl_PatBurst(const utl_PatBurst &ot);
	utl_PatBurst(const char *name, const utl_PatBurst &ot);
	~utl_PatBurst();

	utl_PatBurst &operator = (const utl_PatBurst &ot);
	bool operator == (const utl_PatBurst &) const;
	bool operator != (const utl_PatBurst &) const;
    
	// Services
	int GetIdentifier () const;
	int GetStopCount() const;
	void SetStopCount(const int count);
	int GetIgnoreCount() const;
	void SetIgnoreCount(const int count);
	int GetNumberOfRows() const;
	const char *GetTag(int row);
	const Expr *GetStartLabelExpr(int row) const;
	const Expr *GetEndLabelExpr(int row) const;
	const Expr *GetActionExpr(int row) const;
	UTL::BURST_ACTION GetAction(int row) const;
	const EVO_TIPattern *GetPattern(int row) const;
	int GetNumLoadedPatterns() const;
	const EVO_TIPattern *GetLoadedPattern(int index) const;

	// Misc
	virtual const UTL::StringS GetText() const;
	virtual void Print() const;
	virtual void CopyContent(const utl_BasicObj &ot);
	virtual void Reclaim();
	virtual bool VMEqual(const utl_BasicObj &) const;
	virtual const char *GetVMName() const;
	virtual const char *GetSetupName() const;
	virtual const char *GetBurstName() const;
	static bool BurstNameExists(const char *name);
	virtual bool Valid() const { return validBurst; }


private:
	EVO_PatSetup *PatSetup;
	int burstIndex;
	std::string Name;
	std::string setupName;
	std::string burstName;
	bool validBurst;


	void CheckSetup() const;
	EV_PatternBurst* GetBurst() const;
	static void ParseBurstFullName(const std::string& burstFullName, std::string& patSetupName, std::string& burstName);
};

