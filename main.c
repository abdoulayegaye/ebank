#include"headers.h"

main()
{
    int choice, nb;
    char numero[20];
    float montant;
    do
    {
        puts("MENU");
        puts("1. Creation compte");
        puts("2. Liste comptes");
        puts("3. Recherche compte");
        puts("4. Depot");
        puts("5. Retrait");
        puts("6. Liste operations");
        puts("7. Nombre de comptes");
        puts("8. Quitter");
        do
        {
            puts("Faites un choix !");
            scanf("%d",&choice);
        }
        while(choice<1 || choice>10);
        switch(choice)
        {
        case 1:
            creerCompte();
            PAUSE
            CLEAR
            break;
        case 2:
            puts("Liste des comptes");
            listerComptes();
            PAUSE
            CLEAR
            break;
        case 3:
            fflush(stdin);
            puts("Donner le numero de compte a rechercher");
            gets(numero);
            ACCOUNT *account = rechercherCompteParNumero(numero);
            if(account != NULL)
            {
                puts("Compte Trouve");
                afficherCompte(*account);
            }
            else
            {
                puts("Compte introuvable");
            }
            PAUSE
            CLEAR
            break;
        case 4:
            fflush(stdin);
            puts("Donner le numero de compte a deposer");
            gets(numero);
            do
            {
                puts("Donner le montant a deposer");
                scanf("%f",&montant);
            }
            while(montant<=0);
            depot(numero, montant);
            PAUSE
            CLEAR
            break;
        case 5:
            fflush(stdin);
            puts("Donner le numero de compte a retirer");
            gets(numero);
            do
            {
                puts("Donner le montant a retirer");
                scanf("%f",&montant);
            }
            while(montant<=0);
            retrait(numero, montant);
            PAUSE
            CLEAR
            break;
        case 6:
            puts("Liste des operations");
            listerOperations();
            PAUSE
            CLEAR
            break;
        case 7:
            nb = nombreComptes();
            if(nb != 0)
                printf("Nombre de comptes : %d\n", nb);
            else
                puts("Aucun compte");
            PAUSE
            CLEAR
            break;
        case 8:
            quitterApplication();
        }
    }
    while(1);
}
