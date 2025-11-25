#!/usr/bin/python3
#**************************************************************************    
# (c) Copyright 2010-2010 LTX-Credence Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of LTX-Credence.  All Rights Reserved.                                *
#**************************************************************************    

# When running unit tests inside a nightly build,
# "$LATEST_BUILD" has been set.
# Import the modules from the VOB:
import sys
sys.path.append("/vobs/lc-comp/core/instrument_generic/capconnect")
sys.path.append("/vobs/lc-comp/core/testerbus/capconnect")
sys.path.append("/vobs/lc-comp/cosmos/cap/area")
sys.path.append("/vobs/idrivers/config/python_helpers")

slotName   = "Slot30"
doclear = 0
dofill  = 0
docond  = 0

#--------------------------------------------------------------------------------------
usage = """TestHistory:
Test history usage on selected slot.

Test Parameters:
	-slot=n      : slot/instrument to use. (THCTL Slot30 is default).
	-forceclear  : clear current history (all of it)
	-testfill    : fill with dummy test info
	-condence    : condence history contents (keeps first2 + last2 records of each type)
"""

def processMyArgs():
	global slotName
	global doclear
	global dofill
	global docond
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1):
			if   (cmd == "-forceclear"): doclear = 1
			elif (cmd == "-testfill"):   dofill  = 1
			elif (cmd == "-condence"):   docond  = 1
			else: err = 1
		elif (len(asplit) != 2): err = 1
		elif (cmd == "-slot"): slotName = "Slot"+repr(int(asplit[1]))
		else: err = 1

	return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
	print(usage)
	sys.exit()

#--------------------------------------------------------------------------------------
def clearHistory(hist):
	idlist = hist.getRecordIds()
	print(" ** Erasing", len(idlist), "Ids **")
	hist.eraseIds(idlist)
	print(" ** Done Erasing")

def cleanHistory(hist):
	tlist = hist.getRecordedTypes()
	print(" ** Condencing records", tlist)
	clrList = []
	for typ in tlist:
		idlist = hist.getRecordIds(typ)
		if (len(idlist) > 4):
			elist = idlist[2:-2]
			print(" **  Purging", len(elist), "Ids for type:", typ)
			clrList += elist
	if (len(clrList) > 0):
		print(" **  Purging", len(clrList), "Ids")
		hist.eraseIds(clrList)
	print(" ** Done condencing")

def fillHistory(hist,name):
	hist.addRecord("TstHdr",(name+":1DummyHeader adpprtpeg[en[e[oeqng[9ouen[gioneo[vbneo["))
	hist.addRecord("TstRawDat","1Adofqeunmv[oqenv[oetgj[otgjo[mi'wrotbmi'rwbmi[wr;itgbvno")
	hist.addRecord("TstRawDat","1Bdofperigv[oqenv[oetgj[otgjo[mi'wrotbmi'rwbmi[wr;itgbvno")
	hist.addRecord("TstRawDat","1Adofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","1Bdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","1Cdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","1Ddofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","1Edofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","1Fdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","1Gdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","1Hdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","1Jdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","1Kdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","1Hdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRslt","Failed")
	hist.addRecord("TstHdr",(name+":2DummyHeader adpprtpeg[en[e[oeqng[9ouen[gioneo[vbneo["))
	hist.addRecord("TstHdr",(name+":2DMyHdr adpprtpeg[en[e[oeqn["))
	hist.addRecord("TstRawDat","1Adofqeunmv[oqenv[oetgj[otgjo[mi'wrotbmi'rwbmi[wr;itgbvno")
	hist.addRecord("TstRawDat","1Bdofperigv[oqenv[oetgj[otgjo[mi'wrotbmi'rwbmi[wr;itgbvno")
	hist.addRecord("TstRawDat","2Adofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","2Bdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","2Cdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","2Ddofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","2Edofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","2Fdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","2Gdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","2Hdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","2Jdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","2Kdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRawDat","2Hdofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstRslt","Failed")

def addSummary(hist):
	hist.addRecord("TstSum0","Summatr Abyt")
	hist.addRecord("TstSumDat","1Adofperiguh")
	hist.addRecord("TstSumDat","1Adofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")
	hist.addRecord("TstSum1","Summatr Abyt")
	hist.addRecord("TstSumDat","1Adofperiguh")
	hist.addRecord("TstSumDat","1Adofperiguhepigvnpeignp[egvnp[etgnv[oqetjnv[eotn[eqovobueuovb[oeuvb[oequmnvb[oeqvb[oqenv[oqemnvb[oqeunv[oqeunv[oeqnv[oqeunmv[oqenv[oqengvo[ehngvo[ehnjvoeugvoeu[oegvuhno[evbu[eovbneo[vbune[0orgvuin[qeovun[eomnv[oqeuv[qeovr]qeiopvb]ipqerv]pqevier]pierfg[oeuirgo[uqeigo[ije[tguor[otgjrpoitgujrotujgo[etgj[otgjo[rtv;oervm;oermi'wrotbmi'rwbmi[rwbn'rwobn;iwrbnlkwervbjn;wroebun;rwebrieubn;wrbinwr;itgbvnwripbn;wribnr;wibnr;ibnir;biurtnbro;'bnr;bn[orbnwr;nb[wrogbn;rotgbjnrw'bonr['bo")

def	addConfig(hist):
	hist.addRecord("Config","CPU=abdfic;IMA=xiu4080;Slot=15")

#--------------------------------------------------------------------------------------
import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()
TesterBus.tbus.socketReadTimeout(120) # allow SW debugging.

rsrc  = TesterBus.Resource(slotName)
ritem = rsrc.getFirstRsrcItem()
instr = ritem.getInstrument()
hist  = instr.getHistory()

print(instr.display())
print()
eepSize = hist.getStorageSpace()
remSize = hist.getRemainingSpace()
usedSize = eepSize - remSize
typeList = hist.getRecordedTypes()
print(" History: size=", usedSize, ",", hist.getNumRecords(), "Records,", len(typeList), "Types, remainingSize=", remSize)
msg=""
for typ in typeList:
	if (len(msg)): msg += ", "
	msg += typ+"("+str(hist.getNumRecords(typ))+")"
if (len(msg)):
	print("  Types=", msg)
print() 

if (doclear):
	clearHistory(hist)

if (dofill):
	fillHistory(hist,"TestA")
	fillHistory(hist,"TestB")
	fillHistory(hist,"TestC")
	fillHistory(hist,"TestD")
	addSummary(hist)
	addConfig(hist)

if (docond):
	cleanHistory(hist)

remSize = hist.getRemainingSpace()
usedSize = eepSize - remSize
typeList = hist.getRecordedTypes()
print(" History: size=", usedSize, ",", hist.getNumRecords(), "Records,", len(typeList), "Types, remainingSize=", remSize)
msg=""
for typ in typeList:
	if (len(msg)): msg += ", "
	msg += typ+"("+str(hist.getNumRecords(typ))+")"
if (len(msg)):
	print("  Types=", msg)
print() 
