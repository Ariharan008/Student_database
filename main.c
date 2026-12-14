#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"header.h"
int l;
int main(){
        sll *hptr=0;
        read(&hptr);
        lar(hptr);
        int c,r=0;
        char op;

        while(1){
l: printf("Enter The Option\n");
   printf("A/a]Add new student details\nU/u]Update the student details\nD/d]Display all student details\nC/c]Check how many student records available\nS/s]Sort the student details\nF/f]Get the student details\nR/r]Delete the student details\nQ/q]TO quit\n");
   scanf(" %c",&op);

   switch(op){
           case 'A':
           case 'a':
                   add_middle(&hptr);
                   break;
           case 'U':
           case 'u':
                   update(hptr);
                   break;

           case 'D':
           case  'd':
                   print(hptr);
                   break;
           case 'C':
           case 'c':
                   c=count(hptr);
                   printf("There are %d Records in the databse\n",c);
                   break;
           case 'S':
           case 's':
                   sort(hptr);
                   break;
           case 'F':
           case 'f':
                   search(hptr);
                   break;
           case 'R':
           case  'r':
                   del(&hptr);
                   break;
           case 'Q':
           case 'q':
                   return 0;
                   break;
           default :
                   printf("you enter the wromg option\n");
                   goto l;


   }
        }
        return 0;
}
void lar(sll *ptr){
        while(ptr){
                if(ptr->id>l){
                        l=ptr->id;}
                ptr=ptr->next;
        }
}

int autoid(sll *ptr){
        int k=0,i,j;
        sll *prev,*nxt,t;
        prev=ptr;
        int c;
        c=count(ptr);
        for(i=0;i<c-1;i++){
                nxt=prev->next;
                for(j=0;j<c-1-i;j++){
                        if(prev->id>nxt->id){
                                t.id=prev->id;
                                strcpy(t.name,prev->name);
                                t.mark=prev->mark;

                                prev->id=nxt->id;
                                strcpy(prev->name,nxt->name);
                                prev->mark=nxt->mark;

                                nxt->id=t.id;
                                strcpy(nxt->name,t.name);
                                nxt->mark=t.mark;
                        }
                        nxt=nxt->next;
                }
                prev=prev->next;
        }
        if(ptr!=0){
                for(k=1;k<l;k++){
                        if(ptr->id!=k){
                                break;
                        }
                        if(ptr->next==0){
                                break;
                        }
                        ptr=ptr->next;
                }
        }

        save(ptr);
        if(ptr==0){
                l=k+1;
                return k+1;
        }
        else if(k==l){
                l=k+1;
                return k+1;
        }
        return k;
}
void del(sll **ptr){
        if(*ptr==0){
                printf("No record found\n");
                return ;}
        sll *del=*ptr;
        sll*prev=*ptr;
        int op,i,k=1;
        char n[100];
        float m;
        printf("How you want to delete the data\n1].ID\n2].NAME\n3].MARK\n");
        scanf("%d",&op);
        switch(op){
                case 1:
                        printf("enter the id you want to delete\n");
                        scanf("%d",&i);
                        while(del){
                                k=1;
                                if(del->id==i){
                                        if(del==*ptr){
                                                k=0;
                                                *ptr=del->next;
                                                free(del);
                                                del=*ptr;
                                        }
                                        else{
                                                prev=*ptr;
                                                while(prev->next!=del){
                                                        prev=prev->next;
                                                }
                                                prev->next=del->next;
                                                free(del);
                                                del=prev;
                                        }
                                }
                                if(del!=0 && k!=0){
                                        del=del->next;
                                }
                        }
                        break;
                case 2:
                        printf("enter the name you want to delete\n");
                        scanf(" %[^\n]",n);
                        while(del){
                                k=1;
                                if(strcmp(del->name,n)==0){
                                        if(del==*ptr){
                                                k=0;
                                                *ptr=del->next;
                                                free(del);
                                                del=*ptr;
                                        }
                                        else{
                                                prev=*ptr;
                                                while(prev->next!=del){
                                                        prev=prev->next;
                                                }
                                                prev->next=del->next;
                                                free(del);
                                                del=prev;
                                        }
                                }
                                if(del!=0 && k!=0){
                                        del=del->next;
                                }
                        }
                        break;
                case 3:
                        printf("enter the mark you want to delete\n");
                        scanf("%f",&m);
                        while(del){
                                k=1;
                                if(del->mark==m){
                                        if(del==*ptr){
                                                k=0;
                                                *ptr=del->next;
                                                free(del);
                                                del=*ptr;
                                        }
                                        else{
                                                prev=*ptr;
                                                while(prev->next!=del){
                                                        prev=prev->next;
                                                }
                                                prev->next=del->next;
                                                free(del);
                                                del=prev;
                                        }
                                }
                                if(del!=0 && k!=0){
                                        del=del->next;
                                }
                        }
                        break;
        }
        save(*ptr);
}
void sort1(sll *ptr){
        if(ptr==0){
                printf("no records are found\n");
                return ;
        }
        sll *prev,*nxt,t;
        prev=ptr;
        int i,j;
        int c=count(ptr);
        for(i=0;i<c-1;i++){
                nxt=prev->next;
                for(j=0;j<c-1-i;j++){
                        if(prev->id>nxt->id){
                                t.id=prev->id;
                                strcpy(t.name,prev->name);
                                t.mark=prev->mark;

                                prev->id=nxt->id;
                                strcpy(prev->name,nxt->name);
                                prev->mark=nxt->mark;

                                nxt->id=t.id;
                                strcpy(nxt->name,t.name);
                                nxt->mark=t.mark;
                        }
                        nxt=nxt->next;
                }
                prev=prev->next;
        }
}

void search(sll *ptr){
        if(ptr==0){
                printf("No records are not found\n");
                return ;
        }
        int op,i,j=1;
        float m;
        char n[100];
        printf("Search the record By\n1].ID\n2].NAME\n3].MARK\n");
        scanf("%d",&op);
        switch(op){
                case 1:

                        printf("Enter the id you want to search\n");
                        scanf("%d",&i);
                        while(ptr){
                                if(ptr->id==i){
					j=0;
                                        printf("%d %s %f\n",ptr->id,ptr->name,ptr->mark);
                                }
                                ptr=ptr->next;
                        }
			if(j){
				printf("No records are found\n");
			}
                        break;
                case 2:

                        printf("Enter the the name you want to search\n");
                        scanf(" %[^\n]",n);
                        while(ptr){
                                if(strcmp(ptr->name,n)==0){
					j=0;
                                        printf("%d %s %f\n",ptr->id,ptr->name,ptr->mark);
                                }
                                ptr=ptr->next;
                        }
			if(j){
				printf("No records are found\n");
			}
                        break;
                case 3:

                        printf("enter the matk you want to search\n");
                        scanf("%f",&m);
                        while(ptr){
                                if(ptr->mark==m){
					j=0;
                                        printf("%d %s %f\n",ptr->id,ptr->name,ptr->mark);
                                }
                                ptr=ptr->next;
                        }
			if(j){
				printf("No records are found\n");
			}
                        break;
        }
}


void read(sll **ptr){
        FILE *fp=fopen("DATABASERECORDS","r");
        if(fp==0){
                return ;
        }
        sll *new;
        while(1){
                new=(sll *)malloc(sizeof(sll));
                if(fscanf(fp,"%d %s %f",&new->id,new->name,&new->mark)==-1){
                        break;
                }
                if(*ptr==0){
                        new->next=0;
                        *ptr=new;
                }
                else{
                        sll *last=*ptr;
                        while(last->next){
                                last=last->next;
                        }last->next=new;
                }
        }
        sort1(*ptr);

        save(*ptr);
}
void save(sll *ptr){
        FILE *fp=fopen("DATABASERECORDS","w");

        if(ptr==0){
                return ;
        }
        while(ptr){
                fprintf(fp,"%d %s %f\n",ptr->id,ptr->name,ptr->mark);
                ptr=ptr->next;
        }
        fclose(fp);
}

int count(sll*ptr){
        int c=0;
        if(ptr==0){
                return c;
        }
        while(ptr){
                c++;
                ptr=ptr->next;
        }
        return c;
}
void sort(sll *ptr){
        if(ptr==0){
                printf("Records are not found\n");
                return ;}

        int op,c,op1,i,j;
        sll*prev,*nxt,t;
        prev=ptr;
        printf("How you want to sort the data\n1].BY ID\n2].BY NAME\n3].BY MARK\n");
        scanf("%d",&op);
        c=count(ptr);
        switch(op){
                case 1:
                        printf("HOW YOU WANT TO SORT\n1]. ASCENDING ORDER\n2].DESCENDING ORDER\n");
                        scanf("%d",&op1);
                        for(i=0;i<c-1;i++){
                                nxt=prev->next;

                                for(j=0;j<c-1-i;j++){
                                        if(op1==1){
                                                if(prev->id>nxt->id){
                                                        t.id=prev->id;
                                                        strcpy(t.name,prev->name);
                                                        t.mark=prev->mark;

                                                        prev->id=nxt->id;
                                                        strcpy(prev->name,nxt->name);
                                                        prev->mark=nxt->mark;

                                                        nxt->id=t.id;
                                                        strcpy(nxt->name,t.name);
                                                        nxt->mark=t.mark;
                                                }
                                        }
                                        else if(op1==2){
                                                if(prev->id<nxt->id){
                                                        t.id=prev->id;
                                                        strcpy(t.name,prev->name);
                                                        t.mark=prev->mark;

                                                        prev->id=nxt->id;
                                                        strcpy(prev->name,nxt->name);
                                                        prev->mark=nxt->mark;

                                                        nxt->id=t.id;
                                                        strcpy(nxt->name,t.name);
                                                        nxt->mark=t.mark;
                                                }
                                        }
                                        nxt=nxt->next;
                                }
                                prev=prev->next;
                        }
                        break;
                case 2:
                        printf("HOW YOU WANT TO SORT\n1]. ASCENDING ORDER\n2].DESCENDING ORDER\n");
                        scanf("%d",&op1);
                        for(i=0;i<c-1;i++){
                                nxt=prev->next;
                                for(j=0;j<c-1-i;j++){
                                        if(op1==1){
                                                if(strcmp(prev->name,nxt->name)>0){
                                                        t.id=prev->id;
                                                        strcpy(t.name,prev->name);
                                                        t.mark=prev->mark;

                                                        prev->id=nxt->id;
                                                        strcpy(prev->name,nxt->name);
                                                        prev->mark=nxt->mark;

                                                        nxt->id=t.id;
                                                        strcpy(nxt->name,t.name);
                                                        nxt->mark=t.mark;
                                                }
                                        }
                                        else if(op1==2){
                                                if(strcmp(prev->name,nxt->name)<0){
                                                        t.id=prev->id;
                                                        strcpy(t.name,prev->name);
                                                        t.mark=prev->mark;

                                                        prev->id=nxt->id;
                                                        strcpy(prev->name,nxt->name);
                                                        prev->mark=nxt->mark;

                                                        nxt->id=t.id;
                                                        strcpy(nxt->name,t.name);
                                                        nxt->mark=t.mark;
                                                }
                                        }
                                        nxt=nxt->next;
                                }
                                prev=prev->next;
                        }
                        break;
                case 3:
                        printf("HOW YOU WANT TO SORT\n1]. ASCENDING ORDER\n2].DESCENDING ORDER\n");
                        scanf("%d",&op1);
                        for(i=0;i<c-1;i++){
                                nxt=prev->next;

                                for(j=0;j<c-1-i;j++){
                                        if(op1==1){
                                                if(prev->mark>nxt->mark){
                                                        t.id=prev->id;
                                                        strcpy(t.name,prev->name);
                                                        t.mark=prev->mark;

                                                        prev->id=nxt->id;
                                                        strcpy(prev->name,nxt->name);
                                                        prev->mark=nxt->mark;

                                                        nxt->id=t.id;
                                                        strcpy(nxt->name,t.name);
                                                        nxt->mark=t.mark;
                                                }
                                        }
                                        else if(op1==2){
                                                if(prev->mark<nxt->mark){
                                                        t.id=prev->id;
                                                        strcpy(t.name,prev->name);
                                                        t.mark=prev->mark;

                                                        prev->id=nxt->id;
                                                        strcpy(prev->name,nxt->name);
                                                        prev->mark=nxt->mark;

                                                        nxt->id=t.id;
                                                        strcpy(nxt->name,t.name);
                                                        nxt->mark=t.mark;
                                                }
                                        }
                                        nxt=nxt->next;
                                }
                                prev=prev->next;
                        }
                        break;
        }
        return ;
}
void add_middle(sll**ptr){
        sll *new;
        new=(sll *)malloc(sizeof(sll));
        new->id=autoid(*ptr);
        printf("enter the details of student name mark\n");
        scanf(" %s %f",new->name,&new->mark);
        sll *prev,*temp=*ptr;
        if(temp==0 || new->id<temp->id){
                new->next=temp;
                *ptr=new;
        }
        else{
                prev=*ptr;
                while(temp){
                        if(temp->id>new->id){
                                break;
                        }
                        temp=temp->next;
                }
                while(prev->next!=temp){
                        prev=prev->next;
                }
                new->next=temp;
                prev->next=new;
        }
        save(*ptr);
}


void print(sll *ptr){
        if(ptr==0){
                printf("No records are not found\n");
                return ;
        }
        while(ptr){
                printf("%d %s %f\n",ptr->id,ptr->name,ptr->mark);
                ptr=ptr->next;
        }
}
void update(sll *ptr){
        if(ptr==0){
                printf("No records are not found\n");
                return ;
        }
        sll *temp=ptr;
        int op,op1,i;
        float m;
        char nn[100];
        float nm;
        char n[100];
        printf("Search the record By\n1].ID\n2].NAME\n3].MARK\n");
        scanf("%d",&op);
        switch(op){
                case 1:
                        printf("Enter the id you want to search\n");
                        scanf("%d",&i);
                        while(ptr){
                                if(ptr->id==i){
                                        printf("Enter which details you want to update\n1].Name\n2].Mark\n");
                                        scanf("%d",&op1);
                                        if(op1==1){
                                                printf("Enter the Name you want to update\n");
                                                scanf(" %[^\n]",nn);
                                                strcpy(ptr->name,nn);
                                        }
                                        if(op1==2){
                                                printf("Enter the mark you want to modify\n");
                                                scanf("%f",&nm);
                                                ptr->mark=nm;
                                        }
                                }
                                ptr=ptr->next;
                        }
                        break;
                case 2:
                        printf("Enter the the name you want to search\n");
                        scanf(" %[^\n]",n);
                        while(ptr){
                                if(strcmp(ptr->name,n)==0){
                                        printf("Enter which details you want to update\n1].Name\n2].Mark\n");
                                        scanf("%d",&op1);
                                        if(op1==1){
                                                printf("Enter the Name you want to update\n");
                                                scanf(" %[^\n]",nn);
                                                strcpy(ptr->name,nn);
                                        }
                                        if(op1==2){
                                                printf("Enter the mark you want to modify\n");
                                                scanf("%f",&nm);
                                                ptr->mark=nm;
                                        }

                                }
                                ptr=ptr->next;
                        }
                        break;
                case 3:
                        printf("enter the matk you want to search\n");
                        scanf("%f",&m);
                        while(ptr){
                                if(ptr->mark==m){
                                        printf("Enter which details you want to update\n1].Name\n2].Mark\n");
                                        scanf("%d",&op1);
                                        if(op1==1){
                                                printf("Enter the Name you want to update\n");
                                                scanf(" %[^\n]",nn);
                                                strcpy(ptr->name,nn);
                                        }
                                        if(op1==2){
                                                printf("Enter the mark you want to modify\n");
                                                scanf("%f",&nm);
                                                ptr->mark=nm;
                                        }

                                }
                                ptr=ptr->next;
                        }
                        break;
        }
        save(temp);
}
