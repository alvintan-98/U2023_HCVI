/* this is a suggested boilerplate. Add routines etc of your own */

static
void
xdSoftSetupObject( getfun, appshell)
	void_f getfun;
	Widget appshell;
{
}

/* since the real routine is standard and static to this module */
void
xdSoftUserSetValues( argv, argc)
	ArgList argv;
	Cardinal argc;
{
	xdSoftObjectSetValues( argv, argc);
}


void_f
vcrUserGetValuesProc()
{
	Arg args[2];
	Cardinal ac = 0;
	void_f gf;

	XtSetArg( args[ac], XDNgetValues, &gf); ac++;
	xdSoftObjectGetValues( args, ac);

	if (!gf)
		return (void_f)0;

	return gf;
}
