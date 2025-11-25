#ifndef VFC_ID_HXX
#define VFC_ID_HXX
/*******************************************************************************
      
	Copyright:	(C) Trillium a division of LTX 1992. All rights reserved
      
	Filename:	Vcfid.hxx
	Purpose:
*******************************************************************************/
    
#include <Spid.hxx>

class EV_Pwid;
class EV_VcfData;
class EV_VcfName;

enum EVv_status_flags_t {
   EVv_PWidsDirty 		= 0x1,
   EVv_MaxFlag			= 0x100
};

#define EVv_PWID_REALLOC		8

/*******************************************************************************
		EV_Vcfid()
 *******************************************************************************/
 /* This class identifies a VCF (Vector Cycle Format) to the enVision software. */
class EV_Vcfid
{
   private:
      int vcf_index;
   public:
      static const EV_Vcfid NIL;
      EV_Vcfid ()				: vcf_index(-1)			{};
      EV_Vcfid (int id)			: vcf_index(id)			{};
      EV_Vcfid (const EV_Vcfid  &v_id)	: vcf_index(v_id.vcf_index)	{};
      EV_Vcfid (const char *name, const EV_Spid &super, BaseSymbol *parent = NULL);

      void Zap()				{ vcf_index = -1; };
      boolean Valid()			const	{ return boolean(vcf_index != -1); };

      operator double()		const	{ return double(vcf_index); };
      operator float()		const	{ return float(vcf_index); };
      operator int()			const	{ return vcf_index; };

      EV_Vcfid &operator= (const EV_Vcfid &id)	{ vcf_index = id; return *this; };
      EV_Vcfid &operator += (const EV_Vcfid &);	/* Adds Pwids and usage of input EV_Vcfid */
      EV_Vcfid &operator -= (const EV_Vcfid &);	/* Subtracts Pwids and usage of input EV_Vcfid */
      int operator==(const EV_Vcfid &vcfid)	const	{ return boolean(vcf_index == vcfid.vcf_index); }
      int operator!=(const EV_Vcfid &vcfid)	const	{ return boolean(vcf_index != vcfid.vcf_index); }

      const char *GetName() const;

      EV_VcfData *GetData();
      const EV_Spid GetSpid() const;

      int NumPwids() const;
      const EV_Pwid &GetPwid(int which) const;
      void	AddPwid (const EV_Pwid &pwid, int usage = 1);
      void	RemovePwid (const EV_Pwid &pwid, int usage = 1);
      boolean	ResolvePwid (const EV_Pwid &, int usage = 1);
      void	ZapPwids ();

      void AddDependant (int id);
      void RemoveDependant (int id);
      void RemoveAncestors ();

      boolean	GetPwidsChanged () const;
      void SetDirtyFlag (boolean state);

      int CompareVcf (const EV_Vcfid &);		/* like string compare but on VcfNameId for speed */

      void DebugDump(FILE *fout = stderr, int indent = 0);

      static EV_Vcfid FindVcf(const char *vcf_name, const EV_Spid &super, BaseSymbol *parent = NULL);
      static int	NumVcfids ();
};		/* class EV_Vcfid          */


/*******************************************************************************
		EV_VcfidArray()
 *******************************************************************************/

class EV_VcfidArray : public IntArray
{
    public:
	EV_VcfidArray(const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = 0) : IntArray(debugInfo, -1,step_size,start_size) {
				EV_ASSERT0(sizeof(EV_Vcfid) == sizeof(int),
				"Can't use IntArray for EV_Vcfid, they have different sizes");
	};
	EV_Vcfid &operator[](int i) const	{ return *(EV_Vcfid*)&IntArray::operator[](i); };
	EV_Vcfid &operator[](int i) { return *(EV_Vcfid*)&IntArray::operator[](i); };
	void AddArray (const EV_VcfidArray &, BaseSymbol *parent = NULL);
        void RemoveArray (const EV_VcfidArray &);
	void Sort ();			/* Will sort array by VcfNameId - setup for operator stuff */
	int FindVcfid (const EV_Vcfid &);
	void ClearUsage ();		/* will reset array to not used condition - clearing all backarcs */
	void DebugDump(FILE *fout = stderr, int indent = 0);
	void DebugDump(FILE *fout = stderr, int indent = 0) const     //Added for WorkShop6
	{   EV_VcfidArray *non_const_this = (EV_VcfidArray*) this;
	    non_const_this->DebugDump(fout, indent);
	};
};


#include <Vcfid_TRIL.hxx>

extern EV_Vcfid EV_NullVcfid;
#endif					/* #ifndef VFC_ID_HXX */

