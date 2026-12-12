#include"pre_hdr.h"

mac *hdptr=0;
mac_ar *hd_ar=0;
int main(int argc,char **fn)
{
        FILE *fps=fopen(fn[1],"r");//opening source code if exists

        if(fps==0)
        {
                printf(RED);
                printf("Error: file not exists!\n");//displays error if file not found
                printf(RESET);
                return 0;
        }

        char ext_i[20],*pt;
        strcpy(ext_i,fn[1]);
        pt=strchr(ext_i,'.');//creates a string i.e, filename.i
        *++pt='i';


        FILE *fpd=fopen(ext_i,"w");// creates .i file 

        char *s,*p,*q,t,*r,*end;
        int sz,hdr=0,h,f,m,mw,i,j,k;
        h=f=m=mw=0;// flags to handle header file incl, macro handler

        fseek(fps,0,SEEK_END);
        sz=ftell(fps);// to get size of src file

        s=malloc(sz);

        rewind(fps);
        while(fgets(s,sz,fps)!=0)// fetches line by line from src file
        {
                h=m=mw=0;
                if(hdr==0)//  that monitor int main , it helps to avoid searching header file and macro statements after main
                        if(strstr(s,"int main"))
                                hdr=1;
                if(hdr!=1)
                {
                        h=hdr_incl(s,&fpd);// calls hdr file inclusion func
                        m=mac_wo_arg(s);   // calls macro without args
                        mw=mac_w_arg(s);   // calls macro with args
                }
                if(h||m||mw)   //skips storing headerfile , macro definition statements in .i file
                        continue;
                f=0;
                for(p=s;*p;p++)
                {
                        if(*p=='"')
                        f=!f;// skips macro replacement inside " "

                        if(f==0)
                        {

                        mac *ptr=hdptr;
                        while(ptr)
                        {
                                if(strncmp(p,ptr->mn,strlen(ptr->mn))==0)
                                {
                                        q=strstr(p,ptr->mn);
                                        memmove(q+strlen(ptr->mb),q+strlen(ptr->mn),strlen(q+strlen(ptr->mn))+1);//shifts string without overwriting
                                        memcpy(q,ptr->mb,strlen(ptr->mb));


                                }
                                ptr=ptr->next;// traversing through all defined macros
                        }// replacing macros without args

                        mac_ar *ptr2=hd_ar;
                        while(ptr2)
                        {
                                if(strncmp(p,ptr2->mn,strlen(ptr2->mn))==0)
                                {
                                        q=strstr(p,ptr2->mn);

                                        q=q+strlen(ptr2->mn)+1;

                                        // Extract actual arguments
                                        i=0;

                                        while(*q!=')' && *q!='\0')
                                        {
                                                while(*q==' ' || *q=='\t')
                                                        q++;

                                                j=0;

                                                while(*q!=',' && *q!=' ' && *q!=')' && *q!='\0')
                                                        ptr2->mcp[i][j++]=*q++;

                                                if(*q==',')
                                                        q++;
                                                ptr2->mcp[i][j]='\0';


                                                i++;
                                          }
                                          char exp[70];

                                        strcpy(exp,ptr2->mb);

                                        // Replace formal arguments in macro body
                                        for(i=0;exp[i];)
                                        {
                                                if((exp[i]>='a' && exp[i]<='z') ||(exp[i]>='A' && exp[i]<='Z') ||exp[i]=='_')
                                                {
                                                        j=0;

                                                        while((exp[i]>='a' && exp[i]<='z') ||(exp[i]>='A' && exp[i]<='Z') ||
                                                                        (exp[i]>='0' && exp[i]<='9') ||
                                                                        exp[i]=='_')
                                                        {
                                                                ptr2->temp[j++]=exp[i++];
                                                        }

                                                        ptr2->temp[j]='\0';

                                                        int matched=0;

                                                        for(k=0;k<10 && ptr2->fp[k][0];k++)
                                                        {
                                                                if(strcmp(ptr2->temp,ptr2->fp[k])==0)
                                                                {
                                                                        int fl,al;

                                                                        fl=strlen(ptr2->fp[k]);
                                                                        al=strlen(ptr2->mcp[k]);

                                                                        memmove(exp+i-fl+al,exp+i,strlen(exp+i)+1);

                                                                        memcpy(exp+i-fl,ptr2->mcp[k],al);

                                                                        i=i-fl+al;
                                                                        matched=1;
                                                                        break;
                                                                }
                                                        }

                                                        // If identifier is not a formal argument,
                                                        // continue from the next identifier.
                                                        if(!matched)
                                                                continue;
                                                }
                           else
                                                        i++;
                                        }
                                        // Insert expanded macro into source line ONCE
                                        r=p;
                                        end=q+1;

                                        memmove(r+strlen(exp),end,strlen(end)+1);

                                        memcpy(r,exp,strlen(exp));

                                        p=r+strlen(exp)-1;
                                }

                                ptr2=ptr2->next;

                           }
                        }


        }
        cmnt_rmvl(s);//comment removal function call
        fputs(s,fpd);//stores each  line in dest
}
free(s);
fclose(fps);
fclose(fpd);
return  0;
}
                      }

