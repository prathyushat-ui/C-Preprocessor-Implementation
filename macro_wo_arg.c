// macro handler without args
#include"pre_hdr.h"

int mac_wo_arg(char *s)
{
        char *p,*q,*h;
        int sz,i=0,d;
        if(strchr(s,'#'))
        {
                if(p=strstr(s,"define"))
                {
                        if(strchr(p,'('))
                                return 0;
                        mac *new;
                        new=malloc(sizeof(mac));
                        p=strchr(p,' ');
                        i=0;
                        while(*p==' ')//skips spaces in b/w define and macro name
                                p++;

                        while(*p!=' '&&*p!='\n'&&*p!='\t')
                                new->mn[i++]=*p++;// copies macro_name
                        new->mn[i]='\0';


                        while(*p==' ')//skips spaces in b/w  macro name and body
                                p++;
                        i=0;
                        while((*p!=' ')&&(*p!='\n')&&(*p!='\t')&&(*p!='\r'))
                                new->mb[i++]=*p++;// copies macro body
                        new->mb[i]='\0';

                        if(hdptr==0)
                                hdptr=new;
                        else
                        {
                                mac *last=hdptr;
                                while(last->next)
                                        last=last->next;

                                last->next=new;
                        }
                        new->next=0;


                        return 1;// returns 1 upon successful storing macro related data

                }
        }
        else
                return 0;     // returns 0 upon failure

}
