#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct
{
    int day,month,year;
    int hour,minute,second;
    char type[16];
    double amount;
} transaction;

typedef struct
{
    
    int id;
    char surname[64];
    char name[64];
    char idks[64];
    int num_trans;
    transaction *transactions;
} client;

static void trim(char *s){
    size_t i=0;
    while(s[i] && (s[i]==' '|| s[i]=='\t' || s[i]=='\r' || s[i]=='\n')) i++;
    if(i) memmove(s, s+i, strlen(s+i)+1);
    size_t len=strlen(s);



    while(len>0 && (s[len-1]=='\r' || s[len-1]=='\n')) { s[len-1]=0; len--; }
    while(len>0 && (s[len-1]==' ' || s[len-1]=='\t')) { s[len-1]=0; len--; }
}

void cnt_clientsgtransacs(FILE *file,int *client_cnt,int **transcnt){
    *client_cnt=0;
    char buf[512];
    int capacity=0;
    *transcnt=NULL;
    rewind(file);
    while (fgets(buf,sizeof(buf),file)){
        trim(buf);
        if (buf[0]==0) continue;
        int only_digits=1;
        for (char *q=buf; *q; q++) if (!isdigit((unsigned char)*q)) { only_digits=0; break; }
        if (!only_digits) continue;
        int id_val=atoi(buf);
        (void)id_val;
        if (*client_cnt >= capacity){
            capacity=capacity ? capacity*2 : 8;
            int *tmp=(int*)realloc(*transcnt, capacity * sizeof(int));
            if (!tmp) { perror("realloc"); exit(EXIT_FAILURE); }
            *transcnt=tmp;
        }
        int cur=(*client_cnt)++;
        (*transcnt)[cur]=0;
        if (!fgets(buf,sizeof(buf),file)) break;
        if (!fgets(buf,sizeof(buf),file)) break;
        trim(buf);
        int n=0;
        int ok=0;
        if (strlen(buf)>0){
            int all_digits=1;
            for (char *p=buf; *p; p++) if (!isdigit((unsigned char)*p)) { all_digits=0; break; }
            if (all_digits) { n=atoi(buf); ok=1; }
        }
        if (!ok){
            char *p=buf;
            trim(p);
            if (p[0] && isdigit((unsigned char)p[0])) n=atoi(p);
        }
        (*transcnt)[cur]=n;
        for (int i=0;i<n;i++){
            if (!fgets(buf,sizeof(buf),file)) break;
        }
    }
}

int main(){
    FILE *file=fopen("clients_data.txt","r");
    if (!file) { perror("fopen"); return 1; }
    int client_cnt=0;
    int *transcnt=NULL;
    cnt_clientsgtransacs(file, &client_cnt, &transcnt);
    if (client_cnt <= 0) { printf("No clients found\n"); fclose(file); free(transcnt); return 0; }
    client *clients=(client*)malloc(client_cnt * sizeof(client));
    if (!clients) { perror("malloc"); return 1; }
    for (int i=0; i < client_cnt; i++){
        clients[i].num_trans=transcnt[i];
        clients[i].transactions=transcnt[i] > 0 ? (transaction*)malloc(transcnt[i] * sizeof(transaction)) : NULL;
        if (transcnt[i] > 0 && !clients[i].transactions) { perror("malloc"); return 1; }
        clients[i].surname[0]=0;
        clients[i].name[0]=0;
        clients[i].idks[0]=0;
        clients[i].id=0;
    }
    rewind(file);
    char buf[512];
    int cur=-1;
    while (fgets(buf,sizeof(buf),file)){
        trim(buf);
        if (buf[0]==0) continue;
        int only_digits=1;
        for (char *q=buf; *q; q++) if (!isdigit((unsigned char)*q)) { only_digits=0; break; }
        if (!only_digits) continue;
        cur++;
        if (cur >= client_cnt) break;
        clients[cur].id=atoi(buf);
        if (!fgets(buf,sizeof(buf),file)) break;
        trim(buf);
        char *tok=strtok(buf, "\t");
        if (!tok) tok=strtok(buf, " ");
        if (tok) strncpy(clients[cur].surname, tok, sizeof(clients[cur].surname)-1);
        tok=strtok(NULL, "\t");
        if (!tok) tok=strtok(NULL, " ");
        if (tok) strncpy(clients[cur].name, tok, sizeof(clients[cur].name)-1);
        if (!fgets(buf,sizeof(buf),file)) break;
        trim(buf);
        int n=0;
        if (strlen(buf)>0){
            int all_digits=1;
            for (char *p=buf; *p; p++) if (!isdigit((unsigned char)*p)) { all_digits=0; break; }
            if (all_digits) n=atoi(buf);
            else n=atoi(buf);}
        int store=n < clients[cur].num_trans ? n : clients[cur].num_trans;
        for (int i=0;i<n;i++){
            if (!fgets(buf,sizeof(buf),file)) break;
            trim(buf);
            if (i < store){
                int dd,mm,yy,hh,mi,ss2;
                char typebuf[16];
                double amount;
                if (sscanf(buf, "%d.%d.%d %d.%d.%d %15s %lf",
                           &dd,&mm,&yy,&hh,&mi,&ss2, typebuf, &amount) == 8) {
                    clients[cur].transactions[i].day=dd;
                    clients[cur].transactions[i].month=mm;
                    clients[cur].transactions[i].year=yy;
                    clients[cur].transactions[i].hour=hh;
                    clients[cur].transactions[i].minute=mi;
                    clients[cur].transactions[i].second=ss2;
                    strncpy(clients[cur].transactions[i].type, typebuf, sizeof(clients[cur].transactions[i].type)-1);
                    clients[cur].transactions[i].type[sizeof(clients[cur].transactions[i].type)-1]=0;
                    clients[cur].transactions[i].amount=amount;
                } else {
                    clients[cur].transactions[i].day=clients[cur].transactions[i].month=clients[cur].transactions[i].year=0;
                    clients[cur].transactions[i].hour=clients[cur].transactions[i].minute=clients[cur].transactions[i].second=0;
                    clients[cur].transactions[i].type[0]=0;
                    clients[cur].transactions[i].amount=0.0;
            }
        }}
    }
    fclose(file);
    int time0;
    int time1;



    printf("Insert time: ");
    fflush(stdout);
    if (scanf("%d %d",&time0,&time1) != 2) {
        printf("Invalid input\n");
        for (int i=0; i < client_cnt; i++) free(clients[i].transactions);
        free(clients);
        free(transcnt);
        return 1;
    }

    int min=-1;
    for (int i=0; i < client_cnt; i++) {
        int cnt=0;
        for (int j=0; j < clients[i].num_trans; j++) {
            transaction *tr=&clients[i].transactions[j];
            if (strcmp(tr->type, "withdraw") == 0 &&
                tr->hour >= time0 && tr->hour <= time1)
                cnt++;
        }
        if (min == -1 || cnt < min) min=cnt;
    }

    int min_idx=-1;
    for (int i=0; i < client_cnt; i++) {
        int cnt=0;
        for (int j=0; j < clients[i].num_trans; j++) {
            transaction *tr=&clients[i].transactions[j];
            if (strcmp(tr->type, "withdraw") == 0 &&
                tr->hour >= time0 && tr->hour <= time1)
                cnt++;
        }
        if (cnt == min) { min_idx=i; break; }
    }

    if (min_idx >= 0) {
        printf("%s %s %d %d\n",
               clients[min_idx].surname,
               clients[min_idx].name,
               clients[min_idx].id,
               min);
    } else {
        printf("No clients found\n");
    }

    for (int i=0;i<client_cnt;i++){
        free(clients[i].transactions);
    }
    free(clients);
    free(transcnt);
}
