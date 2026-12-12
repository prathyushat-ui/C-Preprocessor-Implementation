//preprocessor header file
#ifndef PRE_HDR_H
#define PRE_HDR_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#define RED  "\033[031;1m"
#define RESET "\033[0m"
typedef struct macro
{
        char mn[20];
        char mb[70];
        struct macro *next;
}mac;

typedef struct macroarg
{
        char mn[20];
        char mb[70];
        char mcp[10][20];
        char fp[10][20];
        char temp[10];
        struct macroarg *next;
}mac_ar;

extern mac *hdptr;
extern mac_ar *hd_ar;

void cmnt_rmvl(char *);
int  hdr_incl(char *,FILE**);
int mac_wo_arg(char *);
int mac_w_arg(char *);
#endif
