/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

        Modual: ev_str_expr

        Created: Mei-Mei Su     September 14, 1990

        History: Modified to build under C++  09/16/93  -Neela

 ***************************************************************************/

#include <string.h>
#include <stdlib.h>


typedef struct str_expr {
	char *str;
	struct str_expr *next;
} str_expr;


static str_expr *
new_str_expr(char* str)
{
	str_expr *temp;
	if ((temp = (str_expr *) malloc(sizeof(str_expr))) != NULL){
		temp->str = str;
		temp->next = NULL;
	}
	return(temp);
}

static void
free_str_expr(str_expr* expr)
{
	if (expr != NULL) {
		free(expr->str);
		free((char*)expr);
	}
}
	
static str_expr *
parse_str_expr(const char* str)
{
	str_expr *temp;
	char *tstr;
	int cnt;
	if (str == (char *) NULL) {
		return((str_expr *) NULL);
	} else if (*str == '\0') {
		return((str_expr *) NULL);
	} else if (*str == '*') {
		for(;*str == '*';str++);
		temp = new_str_expr(0);
		temp->next = parse_str_expr(str);
		return(temp);
	} else {
		cnt = strcspn(str,"*");
		tstr = (char*)malloc(cnt+1);
		strncpy(tstr,str,cnt);
		*(tstr+cnt) = '\0';
		str = str + cnt;
		temp = new_str_expr(tstr);
		temp->next = parse_str_expr(str);
		return(temp);
	}
}


static int
match_str_expr(str_expr* root, const char* str)
{
	const char *temp1;
	const char *temp2;
	if (root == NULL) {
		if (*str == '\0') {
			return(1);	/* matched to the end */
		} else return(0);
	} else if (root->str) {
		for(temp1 = root->str;*temp1 != '\0'; temp1++) {
			if (*temp1 != *str++) {
				return(0); /* do not match */
			}
		}
		return(match_str_expr(root->next, str));
	} else if (root->next != NULL) { /* must be wild card */
		if (root->next->str) {
			temp2 = root->next->str;
			while ((temp1 = strstr(str, temp2)) != NULL) {
				if (match_str_expr(root->next, temp1)) { /* matched */
					return(1);
				} else str = temp1+1;
			} 
			return(0); /* do not match */
		} else return(match_str_expr(root->next, str)); /* skip the extra wildcard */
	} else return(1);
}
		


int ev_string_match(const char* pattern, const char* str)
{
	str_expr *root;
	int ret;

	root = parse_str_expr(pattern);
	ret = (match_str_expr(root, str));
	free_str_expr(root);
	return(ret);
}


