#include"headers.h"

DATETIME getCurrentDateTime()
{
    DATETIME dt;

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    dt.jour    = tm.tm_mday;
    dt.mois    = tm.tm_mon + 1;
    dt.annee   = tm.tm_year + 1900;
    dt.heure   = tm.tm_hour;
    dt.minute  = tm.tm_min;
    dt.seconde = tm.tm_sec;

    return dt;
}

void afficherDateTime(DATETIME dt)
{
    printf("%d/%d/%d %c %02d:%02d:%02d\n",
           dt.jour,dt.mois,dt.annee,133,dt.heure,dt.minute,dt.seconde);
}

char *generateNumeroCompte()
{
    FILE* file = fopen(FILE_ACCOUNTS, "rb");
    char* numero = malloc(20);
    long taille = getFileSize(FILE_ACCOUNTS);
    int nb = (int)taille/sizeof(ACCOUNT);
    nb++;
    sprintf(numero, "CPT-%03d", nb);
    return numero;
}

char *generateNumeroOperation()
{
    FILE* file = fopen(FILE_OPERATIONS, "rb");
    char* numero = malloc(20);
    long taille = getFileSize(FILE_OPERATIONS);
    int nb = (int)taille/sizeof(OPERATION);
    nb++;
    sprintf(numero, "OP-%03d", nb);
    return numero;
}

void creerCompte()
{
    ACCOUNT acc;
    acc.balance = 5000;
    strcpy(acc.owner, "Abdoulaye GAYE");
    acc.createdAt = getCurrentDateTime();
    strcpy(acc.numero, generateNumeroCompte());
    saveAccountInFile(FILE_ACCOUNTS, acc);
    printf("Compte (%s) cree avec succes\n", acc.numero);
}

void listerComptes()
{
    ACCOUNT acc;
    FILE *f = fopen(FILE_ACCOUNTS, "rb");
    rewind(f);
    printf("\n===================================================================================\n");
    printf("| %-10s | %-19s | %-12s | %-29s |\n",
           "NUMERO",
           "DATE CREATION",
           "SOLDE",
           "PROPRIETAIRE");
    printf("===================================================================================\n");
    while(fread(&acc, sizeof(ACCOUNT), 1, f) == 1)
    {
        afficherCompte(acc);
    }
    printf("===================================================================================\n");
    fclose(f);
}

ACCOUNT *rechercherCompteParNumero(char numeroCompte[])
{
    FILE *f = fopen(FILE_ACCOUNTS, "rb");
    ACCOUNT *acc = malloc(sizeof(ACCOUNT));
    if (f == NULL)
    {
        return NULL;
    }
    while (fread(acc, sizeof(ACCOUNT), 1, f) == 1)
    {
        if (strcasecmp(numeroCompte, acc->numero) == 0)
        {
            fclose(f);
            return acc;
        }
    }
    fclose(f);
    free(acc);
    return NULL;
}


void depot(char numeroCompte[], float amount)
{
    FILE *f = fopen(FILE_ACCOUNTS, "rb+");
    ACCOUNT *acc = rechercherCompteParNumero(numeroCompte);
    if(acc != NULL)
    {
        acc->balance += amount;
        fseek(f, -sizeof(ACCOUNT), SEEK_CUR);
        fwrite(acc, sizeof(ACCOUNT), 1, f);
        printf("Depot de %.2f effectue sur le compte %s.\n", amount, numeroCompte);
        OPERATION op;
        op.account = *acc;
        op.amount = amount;
        strcpy(op.numero, generateNumeroOperation());
        op.operationDate = getCurrentDateTime();
        strcpy(op.type, "DEPOT");
        saveOperationInFile(FILE_OPERATIONS, op);
    }
    else
    {
        printf("Compte %s introuvable.\n", numeroCompte);
    }
    fclose(f);
}

void retrait(char numeroCompte[], float montant)
{
    FILE *f = fopen(FILE_ACCOUNTS, "rb+");
    ACCOUNT *acc = rechercherCompteParNumero(numeroCompte);
    if(acc != NULL)
    {
        if(acc->balance > montant)
        {
            acc->balance -= montant;
            fseek(f, -sizeof(ACCOUNT), SEEK_CUR);
            fwrite(acc, sizeof(ACCOUNT), 1, f);
            printf("Retrait de %.2f effectue sur le compte %s.\n", montant, numeroCompte);
            OPERATION op;
            op.account = *acc;
            op.amount = montant;
            strcpy(op.numero, generateNumeroOperation());
            op.operationDate = getCurrentDateTime();
            strcpy(op.type, "RETRAIT");
            saveOperationInFile(FILE_OPERATIONS, op);
        }
        else
        {
            puts("Solde insuffisant.");
        }
    }
    else
    {
        printf("Compte %s introuvable.\n", numeroCompte);
    }
    fclose(f);
}

void listerOperations()
{
    OPERATION op;
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    rewind(f);
    printf("\n========================================================================================================\n");
    printf("| %-10s | %-19s | %-12s | %-30s | %-17s |\n",
           "NUMERO",
           "DATE OPERATION",
           "MONTANT",
           "NUMERO COMPTE",
           "TYPE OPERATION");
    printf("========================================================================================================\n");
    while(fread(&op, sizeof(OPERATION), 1, f) == 1)
    {
        afficherOperation(op);
    }
    printf("========================================================================================================\n");
    fclose(f);
}

int nombreComptes()
{
    long taille = getFileSize(FILE_ACCOUNTS);
    return (int)taille/sizeof(ACCOUNT);
}

int quitterApplication()
{
    puts("Bye Bye !");
    return 0;
}

long getFileSize(char filename[])
{
    FILE *f = fopen(filename, "rb");
    long taille = 0;
    if (f == NULL)
    {
        printf("Erreur ouverture fichier.\n");
        return -1;
    }
    fseek(f, 0, SEEK_END);
    taille = ftell(f);
    fclose(f);
    return taille;
}

void saveAccountInFile(char filename[], ACCOUNT acc)
{
    FILE *f = fopen(filename, "ab");
    fwrite(&acc, sizeof(ACCOUNT), 1, f);
    fclose(f);
}

void saveOperationInFile(char filename[], OPERATION op)
{
    FILE *f = fopen(filename, "ab");
    fwrite(&op, sizeof(OPERATION), 1, f);
    fclose(f);
}

void afficherCompte(ACCOUNT acc)
{
    printf("| %-10s | %02d/%02d/%04d %02d:%02d:%02d | %-12.2f | %-29s |\n",
           acc.numero,
           acc.createdAt.jour,
           acc.createdAt.mois,
           acc.createdAt.annee,
           acc.createdAt.heure,
           acc.createdAt.minute,
           acc.createdAt.seconde,
           acc.balance,
           acc.owner);
}

void afficherOperation(OPERATION op) {
    printf("| %-10.10s | %02d/%02d/%04d %02d:%02d:%02d | %-12.2f | %-30s | %-17s |\n",
           op.numero,
           op.operationDate.jour,
           op.operationDate.mois,
           op.operationDate.annee,
           op.operationDate.heure,
           op.operationDate.minute,
           op.operationDate.seconde,
           op.amount,
           op.account.numero,
           op.type);
}


