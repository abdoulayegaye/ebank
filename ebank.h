typedef struct
{
    int jour;
    int mois;
    int annee;
    int heure;
    int minute;
    int seconde;
} DATETIME;

typedef struct
{
    char numero[45];
    char owner[50];
    float balance;
    DATETIME createdAt;
} ACCOUNT;


typedef struct
{
    char numero[45];
    char type[50];
    float amount;
    ACCOUNT account;
    DATETIME operationDate;
} OPERATION;

DATETIME getCurrentDateTime();
void afficherDateTime(DATETIME dt);
char *generateNumeroCompte();
char *generateNumeroOperation();
void creerCompte();
void listerComptes();
ACCOUNT *rechercherCompteParNumero(char[]);
void depot(char[], float);
void retrait(char numeroCompte[], float montant);
void listerOperations();
int nombreComptes();
int quitterApplication();
long getFileSize(char[]);
void saveAccountInFile(char[], ACCOUNT);
void saveOperationInFile(char[], OPERATION);
void afficherCompte(ACCOUNT);
void afficherOperation(OPERATION);
