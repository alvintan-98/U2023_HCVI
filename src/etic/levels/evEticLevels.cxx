#include <evEticLevels.hxx>

static const char *MyName="ev_levels";

evEticLevels::
evEticLevels(evEticLevelsType Type, int32 pin_grp, const ev_MinorId& minor_id, const char *file, unsigned32 line, boolean param_check) :
	BaseEtic(TPA_EticId, MyName, file, line, param_check, minor_id),
	vil_(TR_NO_FLOAT), vih_(TR_NO_FLOAT), vol_(TR_NO_FLOAT),
	voh_(TR_NO_FLOAT), ioh_(TR_NO_FLOAT), ioh_range_(TR_NO_FLOAT),
	iol_(TR_NO_FLOAT), iol_range_(TR_NO_FLOAT), vref_(TR_NO_FLOAT),
	tcl_(TR_NO_FLOAT), tch_(TR_NO_FLOAT), return_val(FALSE)
{
	fprintf(stderr,"Construct evEticLevels(%08x) size = %d Type = %d\n", this, sizeof(evEticLevels), Type);
}

#ifdef OBSOLETE
evEticLevels::
~evEticLevels()
{
	fprintf(stderr,"Destruct evEticLevels(%08x)\n", this);
}
#endif

void evEticLevels::
DebugDump(FILE*fout,unsigned int indent, const char*section) const
{
	LocalDebugDump(fout, indent, section);
}

void evEticLevels::
LocalDebugDump(FILE*fout,unsigned int indent, const char*section) const
{
	fprintf(fout, "%sevEticLevels::DebugDump() this=%08x \n", EV_NS(ev_Indent(indent)), this);
	if (this != NULL) {
		BaseEtic::LocalDebugDump(fout, indent+1, section);
		fprintf(fout,"%sType = %d vil=%g vih=%g vol=%g voh=%g \n", EV_NS(ev_Indent(indent)), 
				Type, vil_, vih_, vol_, voh_);
		fprintf(fout,"%sioh=%g ioh_range=%g iol=%g iol_range=%g vref=%g tcl=%g tch=%g return=%d\n", EV_NS(ev_Indent(indent)),
				ioh_, ioh_range_, iol_, iol_range_, vref_, tcl_, tch_, return_val);
	}
}

int& evEticLevels::
StaticEticId()
{
	return TPA_EticId;
}

#if TPA
void evEticLevels::
Execute()
{
	LocalDebugDump(stderr, 0, NULL);

}



int evEticLevels::TPA_EticId = BaseEtic::RegisterETIC(MyName, Exec);

#else /* TPA */

int evEticLevels::TPA_EticId = 0;

#endif /* TPA */

