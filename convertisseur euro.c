//Déclaration des Bibliotheques
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//Déclaration des variables
int fin,monnaie,i;
double montant;

//Fichiers
FILE * fichierecrit;
FILE * fichierlu;

/*Structures
structure recevant le fichier taux _de_conversion*/
struct conv
{
	double taux;
	char devise[30];
}taux_conv[16];

//Nom et prenom de l'utilisateur
struct identite
{
	char nom[20];
	char prenom[20];
	char civilite[4];
}civil;

/*Fonctions
Calcul de conversion euro vers monnaie*/
double conversion1(double montant_saisi, int choix_monnaie)
{
	double result;
	result = montant_saisi * taux_conv[choix_monnaie].taux;
	return(result);
};

//Calcul de conversion monnaie vers euro
double conversion2(double montant_saisi, int choix_monnaie)
{
	double result;
	result = montant_saisi / taux_conv[choix_monnaie].taux;
	return(result);
};

//test de sauvegarde
int sauv()
{ int compnom, comppren,test;

compnom= strcmp(civil.nom,"");
comppren= strcmp(civil.prenom,"");

	if((compnom==0)||(comppren==0))
	{
		test = 0;
	}else{
		test = 1;
	};
	return(test);
}

/*Procédures
Mise à jour du fichier taux_de_conversion*/
void majconversion()
{
		int count;
		fichierlu=fopen("taux_de_conversion.txt","w");
		for(count=0;count<16;count++)
		{
			printf("%lf %s\n",taux_conv[count].taux,taux_conv[count].devise);
			fprintf(fichierlu,"%lf %s\n",taux_conv[count].taux,taux_conv[count].devise);
		};
		fclose(fichierlu);

}

void choix1()
//Action afficher les taux de conversion
{
	system("cls");
	printf("1 euro est egal a :\n\n\n");
	for(i=1;i<16;i++)
	{
		printf("%lf %s\n\n",taux_conv[i].taux, taux_conv[i].devise);	
	};
	system("pause");
	system("cls");
}

void choix2()
//Action actualiser la monnaie en cas de changement de taux
{
	fin=0;
			do
			{
				printf("\n\nChoississez une monnaie a actualiser :\n\n\n 1)  dollar americain\n\n 2)  drachme grecque\n\n 3)  escudo portuguais\n\n 4)  florin néerlandais\n\n 5)  franc belge\n\n 6)  franc francais\n\n 7)  franc luxembourgeois\n\n 8)  lire italienne\n\n 9)  livre irlandaise\n\n 10) livre sterling\n\n 11) mark allemand\n\n 12) mark finlandais\n\n 13) peseta espagnole\n\n 14) schilling autrichien\n\n 15) yen japonais\n\n 0) retour\n\n\nChoix : ");
				scanf("%d",&monnaie);
				system("cls");
					if((monnaie>0)&&(monnaie<16))
					{
						fin=0;
						printf("\n\n Saisissez le nouveau taux de conversion : ");
						scanf("%lf",&taux_conv[monnaie].taux);
						printf("\n\n\n Le nouveau taux est maintenant fixe a :\n\n\n\n                   1 EURO = %2.5lf %s  \n\n\n",taux_conv[monnaie].taux,taux_conv[monnaie].devise);
						majconversion();
						system("\n\n\n\n\n\n pause");
						system("cls");
					}else{
						if(monnaie==0)
							{
								fin=1;
							}else{
								printf("Erreur de saisie\n");
								system("pause");
								system("cls");
							};
						};
			}while(fin!=1);
}

void choix3()
//Action s'enregistrer
{
	int enr;
	fin=0;
			printf("\n\n                     Veuillez saisir vos nom et prenom");
			printf("\n\nCivilite (M., Mme, Mlle) (tapez a pour annuler) : ");
			scanf("%s",&civil.civilite);
			enr=strcmp(civil.civilite,"a");
			if(enr!=0)
			{				
				printf("\nNom : ");
				scanf("%s",&civil.nom);
				printf("\nPrenom : ");
				scanf("%s",&civil.prenom);

//Ajout de la civilitée de l'utilisateur sur le fichier Renseignements.txt
				fichierecrit = fopen("renseigements.txt","a");
				fprintf(fichierecrit,"\n%s %s %s :\n\n",civil.civilite,civil.nom, civil.prenom);
				fclose(fichierecrit);	
			};
			system("cls");
}

void choix4()
//Action convertir monnaie actuelle en EURO
{
	fin=0;
			do
			   {
				   system("cls");
				   printf(" \n\nChoisissez la monnaie que vous souhaitez convertir en euro :\n\n\n\n 1)  dollar americain\n\n 2)  drachme grecque\n\n 3)  escudo portuguais\n\n 4)  florin neerlendais\n\n 5)  franc belge\n\n 6)  franc francais\n\n 7)  franc luxembourgeois\n\n 8)  lire italienne\n\n 9)  livre irlandaise\n\n 10) livre sterling\n\n 11) mark allemand\n\n 12) mark finlandais\n\n 13) peseta espagnole\n\n 14) schilling autrichien\n\n 15) yen japonais\n\n 0) MENU PRINCIPAL\n\n\n\n");
				   scanf("%d",&monnaie);
				   system("cls");
				   		if((monnaie>0)&&(monnaie<16))
						{
							printf("\n\n\n\t%s vers EURO \n\n\n",taux_conv[monnaie].devise);
							printf("\n\nVeuillez saisir le montant a convertir : ");
							scanf("%lf",&montant);
							printf("\n\n\n\t%lf %s = %8.2lf euro(s)\n\n\n",montant,taux_conv[monnaie].devise,conversion2(montant,monnaie));
							system("pause");
							system("cls");

//Ajout de la conversion effectuée Monnaie vers EURO sur le fichier Renseignements.txt
							if(sauv()==1)
							{
								fichierecrit=fopen("renseigements.txt","a");
								fprintf(fichierecrit,"Conversion traitee :  %lf %s = %8.2lf euro(s)\n",montant,taux_conv[monnaie].devise,montant);
								fclose(fichierecrit);
							};
						}else{
							if(monnaie==0)
							{
								fin=1;
							}else{
								printf("Erreur de saisie\n\n");
								system("pause");
								system("cls");
							};
				   };
		}while(fin!=1);
}

void choix5()
//Action convertir somme en EURO en monnaie choisie
{
	fin=0;
			do
				{
					printf(" \n\nChoisissez en quelle devise vous souhaitez convertir votre montant :\n\n\n\n 1)  dollar americain\n\n 2)  drachme grecque\n\n 3)  escudo portuguais\n\n 4)  florin neerlendais\n\n 5)  franc belge\n\n 6)  franc francais\n\n 7)  franc luxembourgeois\n\n 8)  lire italienne\n\n 9)  livre irlandaise\n\n 10) livre sterling\n\n 11) mark allemand\n\n 12) mark finlandais\n\n 13) peseta espagnole\n\n 14) schilling autrichien\n\n 15) yen japonais\n\n 0) MENU PRINCIPAL\n\n\n\n");
					scanf("%d",&monnaie);
					system("cls");
						if((monnaie>0)&&(monnaie<16))
						{   
							printf("\n\n\n\tEURO vers %s \n\n\n",taux_conv[monnaie].devise);
							printf("\n\n\n    Veuillez saisir le montant (en euros) a convertir : ");
							scanf("%lf",&montant);
							printf("\n\n\n\n\t%lf euro(s) = %8.2lf %s\n\n\n\n",montant,conversion1(montant,monnaie),taux_conv[monnaie].devise);
							system("pause");
							system("cls");

//Ajout de la conversion effectuée Euro vers monnaie sur le fichier Renseignements.txt
							if(sauv()==1)
							{
								fichierecrit=fopen("renseigements.txt","a");
								fprintf(fichierecrit,"Conversion traitee : %lf euro(s) = %8.2lf %s\n",montant,conversion1(montant,monnaie),taux_conv[monnaie].devise);
								fclose(fichierecrit);
							};
						}else{
							if(monnaie==0)
							{
								fin=1;
							}else{
								printf("Erreur de saisie\n");
								system("pause");
								system("cls");
							};
				};
		}while(fin!=1);
}

void choix6()
//Action convertir de l'Euro à toutes les monnaies
{
	fin=0;
		do
			{
				printf("Veuillez saisir un montant en euro pour voir sa correspondance dans toutes les\nautres monnaies (tapez 0 pour annuler) : \n\n");
				scanf("%lf", &montant);
				if (montant!=0)
				{
					printf("\n\n%lf euro(s) = \n\n", montant);
					for(monnaie=1;monnaie<16;monnaie++)
					{
						printf("%10.2lf ",conversion1(montant,monnaie));
						printf("%s\n\n",taux_conv[monnaie].devise);
						if(sauv()==1)
						{
							fichierecrit = fopen("renseigements.txt","a");
							fprintf(fichierecrit,"Conversion traitee :  %lf euro(s) = %8.2lf %s\n",montant,conversion1(montant,monnaie),taux_conv[monnaie].devise);
							fclose(fichierecrit);
						};
					};
				}else{
					if (montant==0)
					{
						fin=1;
					}else{
						printf("Erreur de saisie\n");
						system("pause");
						system("cls");
					};
				};
				system("pause");
				system("cls");
			}while(fin!=1);
}

void choix0()
//Action quitter le programme
{
			fin=2;
}


void main()
{
	//déclaration
	int action;

	//initialisation des variables
	i=0;
	fin=0;

	//lecture du fichier taux_de_conversion
	fichierlu=fopen("taux_de_conversion.txt","r");
	while(!feof(fichierlu))
	{	
		fscanf(fichierlu,"%lf %s",&taux_conv[i].taux,&taux_conv[i].devise);
		i++;
	};
	
	fclose(fichierlu);
	
	do
	{
	//interface et menu du programme
		printf("\n\n\n");
	    printf("                                   CONVERTISSEUR\n\n\n");
		printf("                         ******  *     *  *****      *****    \n");
		printf("                        *        *     *  *    *    *     *   \n");
		printf("                       *         *     *  *     *   *     *   \n"); 
		printf("                    *******      *     *  *     *   *     *   \n");
		printf("                      *          *     *  *     *   *     *   \n");
		printf("                    *******      *     *  *   *     *     *   \n");
		printf("                       *         *     *  *    *    *     *   \n");
		printf("                        *        *     *  *     *   *     *   \n");
		printf("                         ******  *******  *      *   *****    \n");
	    printf("\n\n\n\n");

//choix de l'action
		printf(" Choisissez une action a effectuer :\n\n\n\n  1) Afficher les taux de conversion actuels\n\n  2) Actualiser un taux de conversion    \n\n  3) S'enregistrer afin de sauver les conversions effectuees \n\n  4) Convertir une monnaie quelconque en euros  \n\n  5) Convertir de l'euro a une autre monnaie    \n\n  6) Voir les correspondances dans les toutes autres monnaies  \n\n  0) Quitter         \n\n\n");
		printf("Choix : ");
		scanf("%d",&action);
		system("cls");
		
		switch(action)
		{
		case 1:
			choix1();
		break;

		case 2:
			choix2();
		break;
		
		case 3:
			choix3();
		break;

		case 4:
			choix4();
		break;

		case 5:
			choix5();
		break;
		
		case 6:
			choix6();
		break;
		
		case 0:
			choix0();
		break;

		default:

//Avertissement en cas d'erreur de saisie
			printf("\n\n\n\n\tErreur de saisie\n\n\n");
			system("pause");
			system("cls");
			break;
		};
	}while(fin!=2);
}