// macro replacement with handler
#include"pre_hdr.h"
int mac_w_arg(char *s)
{
        char *p;
        int i=0,j=0;

        if(p=strchr(s,'#'))
        {
                if(p=strstr(p,"define"))
                {

                        mac_ar *new;
                        new=calloc(1,sizeof(mac_ar));

                        p=strchr(p,' ');
                        i=0;
                        while(*p==' ')// skips spaces in b/w define and macro name
                                p++;

                        while(*p!=' '&&*p!='('&&*p!='\t')
                                new->mn[i++]=*p++;// copies macro name
                        new->mn[i]='\0';


                        if(*p=='(')
                        {
                                p++;
                                i=0;
                                while(*p && *p!=')'&&i<10)
                                {
                                        j=0;


                                        while(*p && *p!=','&&*p!=')'&&*p!=' '&&*p!='\t')
                                        {
                                                if(j<19)
                                                        new->fp[i][j++]=*p++;//  copies formal args from  macro name
                                        }

                                        new->fp[i][j]='\0';
                                        i++;

                                        while((*p==' ')||(*p=='\t'))
                                                p++;

                                        if(*p==',')
                                                p++;
                                }
                                if(*p==')')
                                        p++;


                        }
                        while((*p==' ')||(*p=='\t'))//skips spaces in  b/w mac_name and mac_body
                                p++;
                        i=0;
                        while((*p!=' ')&&(*p!='\n')&&(*p!='\t')&&(*p!='\r'))
                                new->mb[i++]=*p++;//copies macro body
                        new->mb[i]='\0';

                        if(hd_ar==0)
                                hd_ar=new;
                        else
                        {
                                mac_ar *last=hd_ar;
                                while(last->next)
                                        last=last->next;

                                last->next=new;
                        }
                        new->next=0;

                        return 1;// returns 1 upon successful storing macro related data
                }
        }
        else
                return 0;// returns 0 upon failure
}

