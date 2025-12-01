#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct Client{
    int id;
    char nom[30]; 
    char operation[100]; 
} stClient; 
typedef struct ElementFile{
    stClient Client;
    struct ElementFile *Next;
}stElementF;
typedef struct File{
    stElementF *tete;
    stElementF *queue;
    int nf;
}stFile;
//structure Pile
typedef struct ElementPile{
    char Operation[100];
    struct ElementPile *Next;
}stElementP;
typedef struct Pile{
    stElementP *tete;
    int nf;
}stPile;
int readAnswer(){
    int answer=0;
    do{
        printf("Entrez votre choix:\n");
        scanf(" %d",&answer);
    }while(answer>5 || answer<0);
    return answer;
}
void Fill_Client_Info(stClient *Client){
    printf("Entrez l'identite de client : \n ");
    scanf(" %d",&(Client->id));
    printf("Entrez le nom de client : \n ");
    scanf(" %s",&(Client->nom));
    printf("Entrez l'operation de client : \n ");
    scanf(" %[^\n]",Client->operation);
} 
void confirmer_Pile_Op(stPile *Pile){
    printf("%s", Pile->tete->Operation);
}
stClient *CreerClient(){
    stClient *C=malloc(sizeof(stClient));
    if(C==NULL){
        perror("erreeur!");
        exit(0);
    }
    Fill_Client_Info(C);
    return C;
}
void initialiserPile(stPile *p){
    p->tete=NULL;
    p->nf=0;
}
void Creer_Ligne_PileClient(stClient *Client, char Op[]){
    char copie[100];
    strcpy(copie,Op);
    sprintf(Op, " Le client d\'ID : %d et de nom: %s  est : %s ", Client->id, Client->nom , copie);
}
void empiler(stPile *p, char op[]){
    stElementP *P1=(stElementP *)malloc(sizeof(stElementP));
    P1->Operation[0]='\0';
    strcpy(P1->Operation,op);
    if(P1==NULL)
    {
        perror("Erreur je n'ai pu le creer !\n");
        exit(0);
    }
    if(p->nf==0){
        P1->Next=NULL;
        p->tete=P1;
    }  
    else{
        P1->Next=p->tete;
        p->tete=P1;
    }
    p->nf++;
}
char* depiler(stPile  *p){
    char *Op_annulee=malloc(100*sizeof(char));
    int i=0;
    if(Op_annulee==NULL){
        printf("Erreur!");
        exit(0);
    }
    stElementP *ptr;
    if(p->tete==NULL){
        perror(" La File est vide ");
        exit(0);
    }
    ptr=p->tete;
    strcpy(Op_annulee,ptr->Operation);
    p->tete=p->tete->Next;
    free(ptr);
    p->nf--;
    return Op_annulee;
}
void afficherHistorique(stPile *p){
   stElementP *ptr=p->tete;
   printf("*******Les operations ******\n");
   while(ptr!=NULL)
   {
    printf("%s",ptr->Operation);
    ptr=ptr->Next;
   }
}
/*char * RepMenu(){
    int reponse=0;
    char * Annuler="Annuler la commande ?";
    char * traiter="Traiter la commande ?";
    printf ("entrez votre choix :\n");
    printf("1)%s\n",Annuler);
    printf("2)%s\n",traiter);
    scanf(" %d",&reponse);
    (reponse==1)

}*/
//La file
stFile *creerFile(){
    stFile * FILE=(stFile*)malloc(sizeof(stFile));
    if(FILE==NULL){
        perror("erreeur!");
        exit(0);
    }
    return FILE;
}
stPile * CreerPile(){
    stPile *Pile=(stPile *)malloc(sizeof(stPile));
     if(Pile==NULL){
        perror("erreeur!");
        exit(0);
    }
    return Pile;
}
void initialiserFile(stFile *f){
    f->tete=NULL;
    f->queue=NULL;
    f->nf=0;
}
int estVideFile(stFile *f){
    return (f->nf==0)? 1:0;
}
void enfiler(stFile *f, stClient *c){
    stElementF* E1=(stElementF*)malloc(sizeof(stElementF));
    E1->Next=NULL;
    if(E1==NULL){
        perror("Erreur :-( ");
        exit(0);
    }
    E1->Client=*c;
    if(estVideFile(f)){
        f->tete=E1;
        f->queue=E1;
    }
    else{
        f->queue->Next=E1;
        f->queue=E1; 
    }
    f->nf++;
}
stClient defiler(stFile *f){
    stElementF *ptr1;
    stClient Client_servi;
    if(estVideFile(f)){
        printf("la file est deja vide \n");
        exit(0);
    }
    ptr1=f->tete;
    f->tete=f->tete->Next;
    Client_servi=ptr1->Client;
    free(ptr1);
    f->nf--;
    if(f->tete==NULL) f->queue=NULL;
    return Client_servi;
}
void afficherFile(stFile *f){
    stElementF *ptr=f->tete;
    while(ptr!=NULL){
        printf("L'id est : %d ",ptr->Client.id);
        printf("le nom est : %s ",(ptr->Client).nom);
        printf("l'operation  est : %s  \n",(ptr->Client).operation);
        ptr=ptr->Next;
    }
}
void affichePile(stPile *Pile){
    stElementP *P1;
    P1=Pile->tete;
    while(P1!=NULL){
        printf("%s\n",P1->Operation);
        P1=P1->Next;
    }
}
void Menu(){
    printf("\n \tBienvenue chere employe dans notre centre de service\t \n ");
    printf("\n*******************************************************\n");
    printf("1 Ajouter un client à la file d\'attente.\n");
    printf("2 Traiter le prochain client (le retirer de la file et enregistrer l\'operation). \n");
    printf("3 Annuler la dernière operation effectuee (en depilant l\'historique) \n");
    printf("4 Afficher la liste des clients en attente.\n");
    printf("5 Afficher l\'historique des operations. \n");
    printf("0 Quitter le programme. \n");
}
void commencerProgramme(stFile *File, stPile *Pile, int nbre){
    char Op[200];
    stClient *Client;
    stClient Client_servi;
     switch(nbre){
        case 1 :
        Client=CreerClient();
        enfiler(File,Client);
        strcpy(Op," a ete ajoute ");
        Creer_Ligne_PileClient(Client,Op);
        /*empiler(Pile,Op);
        confirmer_Pile_Op(Pile);*/
        break;
        case 2 :
        Client_servi=defiler(File);
        strcat(Client_servi.operation, " a ete traite avec succes ");
        strcpy(Op, Client_servi.operation);
        Creer_Ligne_PileClient(&Client_servi,Op);
        empiler(Pile,Op);
        confirmer_Pile_Op(Pile);
        break;
        case 3:
        char *tmp=depiler(Pile);
        strcpy(Op,tmp);
        free(tmp);
        strcat(Op," ---> cette Operation a ete annule ");
        empiler(Pile,Op);
        confirmer_Pile_Op(Pile);
        break;
        case 4:
        afficherFile(File);
        break;
        case 5:
        affichePile(Pile);
        break;
        case 0:
        break;
    }
}
int main(){
    stFile *File=creerFile();
    initialiserFile(File);
    stPile *Pile=CreerPile();
    initialiserPile(Pile);
    Menu();
    int answer=readAnswer();
    while(answer !=0)
    {
        commencerProgramme(File,Pile,answer);
        Menu();
        answer=readAnswer();  
    }
}
