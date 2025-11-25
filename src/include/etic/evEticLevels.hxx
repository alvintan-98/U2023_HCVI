#ifndef EVETICLEVELS_HXX
#define EVETICLEVELS_HXX

#include <BaseEtic.hxx>
enum evEticLevelsType {
	GET_LEVELS_,
	SET_LEVELS_
} ;

class evEticLevels : public BaseEtic
{
  public:
	evEticLevelsType Type;
	tr_float_t	vil_;		// arguments of evEticLevels
	tr_float_t	vih_;
	tr_float_t	vol_;
	tr_float_t	voh_;
	tr_float_t	ioh_;
	tr_float_t	ioh_range_;
	tr_float_t	iol_;
	tr_float_t	iol_range_;
	tr_float_t	vref_;
	tr_float_t	tcl_;
	tr_float_t	tch_;
	boolean		return_val;


	evEticLevels(evEticLevelsType Type, int32 pin_grp, const ev_MinorId& minor_id, const char *file, unsigned32 line, boolean param_check);

#ifdef TPA
	void Execute();
	static void Exec(BaseEtic *base_ptr);
#else
	boolean ParameterCheck();
#endif /* !TPA */



        void DebugDump(FILE*fout=stderr,unsigned int indent=0, const char*section=NULL) const;
        void LocalDebugDump(FILE*fout=stderr,unsigned int indent=0, const char*section=NULL) const;

	private:
        static int TPA_EticId;	 // all ETIC must have one of these
	int& StaticEticId();

	~evEticLevels();	// Not implemented.
};

#endif
