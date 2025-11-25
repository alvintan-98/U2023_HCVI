IDIR = /user/tools/bld_utils/RpmGen
IFILES = \
	post-in.tmpl \
	post-trans.tmpl \
	post-un.tmpl \
	pre-in.tmpl \
	pre-trans.tmpl \
	pre-un.tmpl \
	rpmgen \
	specfile.tmpl

ALLFILES = $(addprefix $(IDIR)/,$(IFILES)) sendall
DIFFFILES = $(addprefix DIFF$(IDIR)/,$(IFILES))
all: $(ALLFILES)

diff:
	for f in $(IFILES) ; do\
	  tst=`diff $$f $(IDIR)/$$f|wc -l`;\
	  [[ $$tst != "0" ]] && echo $$tst diff $$f $(IDIR)/$$f; \
	  [[ $$tst = "0" ]] && echo  ---- $$tst $$f $(IDIR)/$$f; \
	done;

$(IDIR)/%: %
	install $< $(IDIR)


sendall:
	sendfile $(IDIR)

