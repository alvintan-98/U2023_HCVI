/* File: clean_path.c
 *
 * Description:
 *
 * Modification History:
 *   1) 05/23/98 GPZ - Solaris/ANSI-C port.
 *   2) 15-Jul-98 JRJ - Portability changes
 */

/* Includes.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Constants/Macros.
 */

/* Types.
 */
typedef struct pc {
	char		*pc;
	int		 l;
	struct pc	*p;
	struct pc	*n;
} cleanpath_pc_t;

/* Externals.
 */

/* Globals.
 */

/* Local Globals.
 */

static
struct pc *
free_pc (struct pc *pc)
{
	struct pc	*n = pc->n;

	if (pc->pc)
		(void)free(pc->pc);
	(void)free(pc);
	return(n);
}

/* Function:	clean_path
 *
 * Description
 *
 */
char *
clean_path (char *path)
{
	struct pc	*h = NULL, *t = NULL, *c, *n;
	char		*p = path, *pp;
	int		 len, d, dd, again;

	if (*p != '/')
		return(path);
	p = (char *)strchr(p, '/');
	while (p)
	{
		++p;
		if ((pp = (char *)strchr(p, '/')) != 0)
			len = (int)(pp - p);
		else	len = strlen(p);
		if (len == 0)
		{
			p = pp;
			continue;
		}
		if (!(c = (struct pc *)calloc(1, sizeof(struct pc))))
			goto DONE;
		if (!(c->pc = (char *)calloc(len+1, sizeof(char))))
			goto DONE;
		(void)strncpy(c->pc, p, len);
		c->l = len;
		if (t)
		{
			c->p = t;
			t->n = c;
			t = c;
		}
		else	h = t = c;
		p = pp;
	}
	for (c = h; c; c = n)
	{
		again = 0;
		d = strcmp(c->pc, ".");
		dd = strcmp(c->pc, "..");
AGAIN:
		if (!d || !dd)
		{
			if (c->p)
				c->p->n = c->n;
			else	h = c->n;
			if (c->n)
				c->n->p = c->p;
			else	t = c->p;
		}
		if (!dd && !again)
		{
			n = (c->p) ? c->p : h;
			(void)free_pc(c);
			c = n;
			++again;
			goto AGAIN;
		}
		n = (!d || again) ? free_pc(c) : c->n;
	}
	*path = 0;
	for (p = path, c = h; c; p += c->l, c = c->n)
	{
		*p++ = '/';
		(void)strcpy(p, c->pc);
	}
	*p = 0;
DONE:
	for (c = h; c; c = n)
		n = free_pc(c);
	return(path);
}

#ifdef TEST
main (argc, argv)
int	 argc;
char	*argv[];
{
	(void)printf("%s\n", clean_path(argv[1]));
}
#endif

#include <string>
#include <sys/param.h>

