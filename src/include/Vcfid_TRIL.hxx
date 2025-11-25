#ifndef VCF_ID_TRILL_HXX
#define VCF_ID_TRILL_HXX
/*******************************************************************************
      
	Copyright:	(C) Trillium a division of LTX 1993. All rights reserved
      
	Filename:	Vcfid_TRIL.hxx
	Created:	Don Organ, 8/18/93 - split out from Vcfid.hxx
	Purpose:	Contains classes associated with VCFs that are
			specific to the Trillium Tester architectures.
*******************************************************************************/
#include "sm_chrptr.hxx"
#include <Vcfid.hxx>
#include "include/tr_typedefs.h"
#include "include/PrimitiveArrays.hxx"
#include <Pwid.hxx>

#include "pointer_typedefs.hxx"

/*******************************************************************************
		EV_VcfNameId()
 *******************************************************************************/

class EV_VcfNameId 
{
   private:
      int name_index;
   public:
      static const EV_VcfNameId NIL;
      EV_VcfNameId ()				: name_index(-1)			{};
      EV_VcfNameId (int id)			: name_index(id)			{};
      EV_VcfNameId (const EV_VcfNameId  &n_id)	: name_index(n_id.name_index)	{};
      EV_VcfNameId (const char *, const EV_Spid &);
      void Zap()				{ name_index = -1; };

      operator double()		const	{ return double(name_index); };
      operator float()		const	{ return float(name_index); };
      operator int()			const	{ return name_index; };

      const EV_VcfNameId &operator= (const EV_VcfNameId &id)	{ name_index = id; return *this; };
      int operator==(const EV_VcfNameId &id)	const		{ return boolean(name_index == id.name_index); }
      int operator!=(const EV_VcfNameId &id)	const		{ return boolean(name_index != id.name_index); }

      const char *GetName() const;
      const EV_Spid GetSpid() const;
      EV_VcfName *GetData ();
      void RemoveAncestors (const EV_Vcfid &);
};

/*******************************************************************************
		EV_VcfNameIdArray()
 *******************************************************************************/

class EV_VcfNameIdArray : public IntArray
{
	public:
		EV_VcfNameIdArray(const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = 0) : IntArray(debugInfo, -1,step_size,start_size) {
				EV_ASSERT0(sizeof(EV_VcfNameId) == sizeof(int),
					"Can't use IntArray for EV_VcfNameId, they have different sizes");
				};
		EV_VcfNameId &operator[](int i)	        { return *(EV_VcfNameId*)&IntArray::operator[](i); };
		EV_VcfNameId &operator[](int i) const	{ return *(EV_VcfNameId*)&IntArray::operator[](i); };
};

/*******************************************************************************
		EV_VcfName()
 *******************************************************************************/

class EV_VcfName : public BaseSharedObject
{
    private:
	sm_chrptr 	VcfName;		/* Name as it appears in pattern */
	EV_Spid		spid;			/* Super Pattern Id of Vcf */
	EV_VcfNameId	MyIndex;		/* Index into global name array */
	EV_VcfidArray	Dependants;		/* array of Vcfids that use this name - used for lookups */
    public:
	EV_VcfName (const char *, const EV_Spid &);
	~EV_VcfName ();
	void SetId (const EV_VcfNameId &);
	int GetNumDependants ()			{ return Dependants.LargestDefined () + 1; };
	int AddDependant (const EV_Vcfid &);
	int RemoveDependant (const EV_Vcfid &);
	void RemoveAncestors (const EV_Vcfid &);
};
	

/*******************************************************************************
		EV_VcfData()
 *******************************************************************************/

class EV_VcfData : public BaseSharedObject
{
    private:
	EV_VcfNameId VcfName;			/* Vcf name data structure */
	EV_PwidArray Pwids;			/* Array of Pattern Waveform Ids */
	IntArray PwidUsage;			/* Array of Pwid usage counts for merges */
	EVv_status_flags_t Flags;		/* status flags of data structure */
	BaseSymbolPtr	Parent;				/* base pointer back to my parent Basesymbol */
	EV_Vcfid MyIndex;			/* Vcfid index of myself */
	EV_VcfidArray Dependants;		/* Other Vcfids that are dependant on me */
	EV_Vcfid MyMaster;			/* Vcfid that I'm based on */

	EV_VcfData(EV_VcfData &vcf);		/* kill copy constructor and operator equals */
	EV_VcfData &operator= (const EV_VcfData &vcf_data);
    public:
	EV_VcfData();
	EV_VcfData(const char *vcf, const EV_Spid &super, BaseSymbol *parent = NULL);
	~EV_VcfData();

	EV_VcfData &operator += (const EV_VcfData &);	/* Adds Pwids and usage of input EV_Vcfid */
	EV_VcfData &operator -= (const EV_VcfData &);	/* Subtracts Pwids and usage of input EV_Vcfid */

	const char *GetName ();
	const EV_Spid GetSuperId ();
	void SetPwid (int which, const EV_Pwid &pwid)	{ Pwids[which] = pwid; };
	void AddPwid (const EV_Pwid &, int usage = 1);
	void RemovePwid (const EV_Pwid &, int usage = 1);
	boolean	ResolvePwid (const EV_Pwid &, int usage = 1);
	void SetId (const EV_Vcfid &id);
	int NumDependants ()				{ return Dependants.LargestDefined () + 1; };

	int FindPwid (const EV_Pwid &);
	
	void AddDependant (const EV_Vcfid &id);
	void RemoveDependant (const EV_Vcfid &id);
	void RemoveAncestors ();
	void SetDirtyFlag (boolean state);
	void    DebugDump (FILE *fout = stderr, int indent = 0);
	void    DebugDump (FILE *fout = stderr, int indent = 0) const
        {   EV_VcfData *non_const_this = (EV_VcfData*) this;
   	    non_const_this->DebugDump(fout, indent);   };
};


/* ***************************************************************************** */

extern EV_VcfNameId EV_NullVcfName;

#endif					/* #ifndef VCF_ID_TRILL_HXX */

