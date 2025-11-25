#define __attribute(p)

#define __attribute__(p)

#define	__BEGIN_DECLS	extern "C" {

#define	__END_DECLS	}

#define __cdecl

#define __CONCAT__(A,B) A##B

#define	__CONCAT1(x,y)	x##y

#define	__CONCAT(x,y)	__CONCAT1(x,y)

#define __const const

#define __cplusplus

#define __intN_t(N, MODE) typedef int int##N##_t __attribute__ ((__mode__ (MODE)))

#define	__inline	inline

#define __MATHCALL(function, args) __MATHDECL (_Mdouble_complex_,function, args)

#define __MATHCALL(function,suffix, args) __MATHDECL (_Mdouble_,function,suffix, args)

#define __MATHCALLX(function,suffix, args, attrib) __MATHDECLX (_Mdouble_,function,suffix, args, attrib)

#define __MATHDECL(type, function, args) __MATHDECL_1(type, function, args); \
  __MATHDECL_1(type, __CONCAT(__,function), args)

#define __MATHDECL(type, function,suffix, args) __MATHDECL_1(type, function,suffix, args); \
  __MATHDECL_1(type, __CONCAT(__,function),suffix, args)

#define __MATHDECL_1(type, function, args) extern type __MATH_PRECNAME(function) args

#define __MATHDECL_1(type, function,suffix, args) extern type __MATH_PRECNAME(function,suffix) args

#define __MATHDECLX(type, function,suffix, args, attrib) __MATHDECL_1(type, function,suffix, args) __attribute__ (attrib); \
  __MATHDECL_1(type, __CONCAT(__,function),suffix, args) __attribute__ (attrib)

#define _ANSI_ARGS_(args) args

#define _ARGUMENTS(args) args

#define __P(args) args

#define _PROTO(args) args

#define __PARAMS(protos) protos

#define _P(protos) protos

#define P(protos) protos

#define _PARAMS(protos) protos

#define __REDIRECT(name, proto, alias) name proto __asm__ (__ASMNAME (#alias))

#define	__signed	signed

#define __SOCKADDR_ALLTYPES __SOCKADDR_ONETYPE (sockaddr) \
__SOCKADDR_ONETYPE (sockaddr_at) \
__SOCKADDR_ONETYPE (sockaddr_ax25) \
__SOCKADDR_ONETYPE (sockaddr_dl) \
__SOCKADDR_ONETYPE (sockaddr_eon) \
__SOCKADDR_ONETYPE (sockaddr_in) \
__SOCKADDR_ONETYPE (sockaddr_in6) \
__SOCKADDR_ONETYPE (sockaddr_inarp) \
__SOCKADDR_ONETYPE (sockaddr_ipx) \
__SOCKADDR_ONETYPE (sockaddr_iso) \
__SOCKADDR_ONETYPE (sockaddr_ns) \
__SOCKADDR_ONETYPE (sockaddr_un) \
__SOCKADDR_ONETYPE (sockaddr_x25)

#define __SOCKADDR_ONETYPE(type) struct type *__##type##__;

#define __u_intN_t(N, MODE) typedef unsigned int u_int##N##_t __attribute__ ((__mode__ (MODE)))

#define __dead2
#define __pure2
#define __unused

#undef __WIN32__

#define _ElfW_1(e,w,t) e##w##t

#define _GM2H_(p) ((struct gm_to_host_comm_s *)(p))

#define _H2GM_(p) ((struct host_to_gm_comm_s *)(p))

#define _IBMR2

#define _INCLUDE__STDC__

#define _NAMESPACE_STD_START

#define _NAMESPACE_STD_END

#undef _NO_PROTO

#undef _NONSTD_TYPES

#define _PARAMS(protos) __P(protos)

#define _POSIX_C_SOURCE

#define _PROTOTYPES

#define _SIZEOF(x) sz_##x

#define __STDC__

#define	__STRING(x)	#x

#define	__volatile	volatile

#define	__XSTRING(x) __STRING(x)

#define _Xconst const

#define _XFUNCPROTOBEGIN extern "C" {

#define _XFUNCPROTOEND }

#define _XLockMutex_fn (*_XLockMutex_fn_p)

#define _XOPEN_SOURCE

#define _XtShell_h_Const const

#define _XtStringDefs_h_Const const

#define _XUnlockMutex_fn (*_XUnlockMutex_fn_p)

#define ARCHDR struct ar_hdr

#define BUGVDEF(bugvar,lev) int bugvar = (lev);

#define BUGXDEF(bugvar) extern bugvar;

#define BZ_API(func) func

#define BZ_EXPORT

#define BZ_EXTERN extern

#define CAT(a,b) a##b

#define CAT3(a,b,c) a##b##c

#define CAT4(a,b,c,d) a##b##c##d

#define CIRCLEQ_ENTRY(type) struct {								 \
	struct type *cqe_next;

#define CIRCLEQ_HEAD(name, type) struct name {								 \
	struct type *cqh_first;

#define COMPUNIT struct compilation_unit

#define CONST const

#define CONST_DECL const

#define DEFSTRING(v,s) rep_ALIGN_CELL(const static rep_string v) = { \
	((sizeof(s) - 1) << rep_STRING_LEN_SHIFT) \
	| rep_CELL_STATIC_BIT | rep_String, \
	(u_char *)s \
    }

#define DEFSYM(x, name) repv Q ## x; DEFSTRING(str_ ## x, name)

#define DEFUN(name, arglist, args) name arglist args;

#define DEFUN(name,fsym,ssym,args,type) DEFSTRING(rep_CONCAT(ssym, __name), name);				 \
    extern repv fsym args;						 \
    rep_ALIGN_CELL(rep_xsubr ssym) = { type, fsym,			 \
					rep_VAL(&rep_CONCAT(ssym, __name)), \
					rep_NULL };			 \
    repv fsym args

#define DEFUN_INT(name,fsym,ssym,args,type,interactive) DEFSTRING(rep_CONCAT(ssym, __name), name);				 \
    DEFSTRING(rep_CONCAT(ssym, __int), interactive);			 \
    extern repv fsym args;						 \
    rep_ALIGN_CELL(rep_xsubr ssym) = { type, fsym,			 \
					rep_VAL(&rep_CONCAT(ssym, __name)), \
					rep_VAL(&rep_CONCAT(ssym, __int)) }; \
    repv fsym args

#define DEFUN_VOID(name) name()

#define DLLEXPORT

#define Enter(type, w, dev, chan, a, b, c) type Func;								 \
    dev_t Dev;								 \
    chan_t Chan;							 \
    int Flag1;								 \
    int Flag2;								 \
    int Line;								 \
    int Which = !TRC_ISON(0) ? (Flag1 = Flag2 = 0) :			 \
	((Dev = dev),							 \
	 (Chan = chan),							 \
	 (Flag1 = TTY_TRCMK[0]&(1<<w)),					 \
	 (Flag2 = TTY_TRCMK[1]&(1<<w)),					 \
	 (Flag1 && (TRCHKGT(_TTYHKID(w), Dev, Chan, a, b, c), 0)), w)

#define export

#define far

#define FARDATA

#define FILHDR struct header

#define G_GNUC_CONST const

#define G_GNUC_FORMAT

#define G_GNUC_FORMAT(format_idx,arg_idx)

#define G_GNUC_PRINTF

#define G_GNUC_PRINTF(format_idx,arg_idx)

#define G_GNUC_SCANF

#define G_GNUC_SCANF(format_idx,arg_idx)

#define G_GNUC_UNUSED __attribute__((unused))

#define g_string(x) #x

#define GLCALLBACKP __stdcall *

#define GLUAPI

#define GLUTAPI extern

#define GLUTAPIENTRY

#define GLUTAPIENTRYV

#define GLUTCALLBACK

#define GUTILS_C_VAR extern

#define IDMASTER(xx) IDCAT2(xx,_CNTLS),	 \
		IDCAT2(xx,_UNITS),	 \
		IDCAT2(xx,_CHAN),	 \
		IDCAT2(xx,_TYPE)

#define IDSYSTEM(xx,ctlr) IDCAT3(xx,_,ctlr),		 \
		IDCAT4(xx,_,ctlr,_VECT),	 \
		IDCAT4(xx,_,ctlr,_SIOA),	 \
		IDCAT4(xx,_,ctlr,_EIOA),	 \
		IDCAT4(xx,_,ctlr,_SCMA),	 \
		IDCAT4(xx,_,ctlr,_ECMA)

#define INITPTR struct init_pointer_record

#define JOIN(a,b) a##b

#define jpeg_common_fields struct jpeg_error_mgr * err;

#define LDRFIX struct loader_fixup

#define LIST_ENTRY(type) struct {								 \
	struct type *le_next;  \
    }

#define LIST_HEAD(name, type) struct name {								 \
	struct type *lh_first; \
    }

#define LOCAL(type) static type

#undef MACOS

#define METHODDEF(type) static type

#undef MSDOS

#define NeedFunctionPrototyes

#define NeedWidePrototypes 0

#define NETSPL_DECL(s) int s;

#define NETSPL_MPDECL(s)

#define NETSPL_SPDECL(s)

#define PNG_EXTERN

#define RELOC struct fixup_request_record

#define rep_ALIGN_CELL(d) d

#define rep_CONCAT__(x, y) x##y

#define rep_QUOTE__(x) #x

#define CIRCLEQ_HEAD(name, type)					\
    struct name {								\
	    struct type *cqh_first;	\
	    struct type *cqh_last;	\
    }

#define CIRCLEQ_ENTRY(type)						\
    struct {								\
	    struct type *cqe_next;	\
	    struct type *cqe_prev;	\
    }

#define OF(args) args

#define _RE_ARGS(args) args

#define SLIST_HEAD(name, type)						\
    struct name {								\
	    struct type *slh_first;	\
    }

#define SLIST_ENTRY(type)						\
struct {						\
	struct type *sle_next;	\
}

#define SP_WRITE_DECL struct strioctl lpwrite_str   ;

#define SPAHDR struct space_dictionary_record

#define StandardLocalRecord int attr; \
  int archived; \
  int secret

#define StandardSyncAbs int (*MatchRecord)(SyncAbs*, LocalRecord**, PilotRecord*); \
  int (*FreeMatch)(SyncAbs*, LocalRecord**); \
  int (*ArchiveLocal)(SyncAbs*, LocalRecord*); \
  int (*ArchiveRemote)(SyncAbs*,LocalRecord*,PilotRecord*); \
  int (*StoreRemote)(SyncAbs*,PilotRecord*); \
  int (*ClearStatusArchiveLocal)(SyncAbs*,LocalRecord*); \
  int (*Iterate)(SyncAbs*,LocalRecord**); \
  int (*IterateSpecific)(SyncAbs*,LocalRecord**, int flag, int archived); \
  int (*Purge)(SyncAbs*); \
  int (*SetStatus)(SyncAbs*,LocalRecord*,int status); \
  int (*SetArchived)(SyncAbs*,LocalRecord*, int); \
  unsigned long (*GetPilotID)(SyncAbs*,LocalRecord*); \
  int (*SetPilotID)(SyncAbs*,LocalRecord*,unsigned long); \
  int (*Compare)(SyncAbs*,LocalRecord*,PilotRecord*); \
  int (*CompareBackup)(SyncAbs*,LocalRecord*,PilotRecord*); \
  int (*FreeTransmit)(SyncAbs*,LocalRecord*,PilotRecord*); \
  int (*DeleteAll)(SyncAbs*); \
  PilotRecord * (*Transmit)(SyncAbs*,LocalRecord*)

#define START_FSM {						 \
			iob->markstack = NULL;				 \
			iob->timeflag = FALSE;				 \
			iob->in_fsm = TRUE;				 \
			if (!(iob->intloc.proc > (int (*)()) 1 )) {

#define STAILQ_HEAD(name, type)						\
    struct name {								\
	    struct type *stqh_first;	\
	    struct type **stqh_last;	\
    }

#define STAILQ_ENTRY(type)						\
    struct {								\
	    struct type *stqe_next;	*/			\
    }


#define STRINGIFY(x) #x

#define TAILQ_ENTRY(type) struct {								 \
	struct type *tqe_next;\
    }

#define TAILQ_HEAD(name, type) struct name {								 \
	struct type *tqh_first; \
    }

#define TIX_DECLARE_CMD(func) int func _ANSI_ARGS_((ClientData clientData, \
	Tcl_Interp *interp, int argc, char ** argv))

#define TIX_DECLARE_SUBCMD(func) int func _ANSI_ARGS_((ClientData clientData, \
	Tcl_Interp *interp, int argc, char ** argv))

#define TIX_DEFINE_CMD(func) int func(clientData, interp, argc, argv) \
    ClientData clientData;

#define UINT32_C(c) c ## U

#define UINT8_C(c) c ## U

#define VERBATIM(x) x

#define vsema(sema) {					

#undef WIN32

#undef WIN32_LEAN_AND_MEAN

#define WINDOW struct _win_st

#define WINDOW struct _win_st

#define WINGDIAPI

#define ZEXPORT

#define ZEXPORTVA

#define ZEXTERN extern

#undef notdef

