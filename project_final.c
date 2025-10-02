#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define longueurChaineMax 50
#define MaxAnimal 200
int nombreAnimalDisponible = 20, nextId = 21; 

struct Animal {
    int id;
    char nom[longueurChaineMax];
    char espece[longueurChaineMax];
    int age;
    char habitat[longueurChaineMax];
    float poids;
};

int menuPrincipale () {
    int choix;
    printf("\n");
    printf("===================MENU PRINCIPALE===================\n");
    printf("1. Ajouter un Animal\n");
    printf("2. Afficher les animaux\n");
    printf("3. Modifier un animal\n");
    printf("4. Supprimer un Animal\n");
    printf("5. Rechercher un animal et afficher\n");
    printf("6. Statistiques\n");
    printf("7. Quitter\n");
    printf("=====================================================\n");
    printf("Votre choix: ");
    scanf("%d", &choix);
    getchar(); // kim7i \n li kib9a fi buffer
    return choix;
}

int menuAjouter () {
    int choix;
    printf("\n");
    printf("===================MENU AJOUTER===================\n");
    printf("1. Ajouter simple.\n");
    printf("2. Ajouter multiple\n");
    printf("=====================================================\n");
    printf("Votre choix: ");
    scanf("%d", &choix);
    getchar(); // kim7i \n li kib9a fi buffer
    return choix;
}

int menuAfficher () {
    int choix;
    printf("\n");
    printf("====================MENU AFFICHER====================\n");
    printf("1. Afficher la liste complete.\n");
    printf("2. Trier par nom\n");
    printf("3. Trier par âge\n");
    printf("4. Afficher uniquement les animaux dun habitat specifique\n");
    printf("5. Quitter\n");
    printf("=====================================================\n");
    printf("Votre choix: ");
    scanf("%d", &choix);
    getchar(); // kim7i \n li kib9a fi buffer
    return choix;
}

int menuModifier () {
    int choix;
    printf("\n");
    printf("====================MENU MODIFIER====================\n");
    printf("1. Modifier lhabitat dun animal.\n");
    printf("2. Modifier lage\n");
    printf("=====================================================\n");
    printf("Votre choix: ");
    scanf("%d", &choix);
    getchar(); // kim7i \n li kib9a fi buffer
    return choix;
}

int menuRecherche () {
    int choix;
    printf("\n");
    printf("====================MENU RECHERCHE===================\n");
    printf("1. Rechercher par id\n");
    printf("2. Rechercher par nom\n");
    printf("3. Rechercher par espece\n");
    printf("=====================================================\n");
    printf("Votre choix: ");
    scanf("%d", &choix);
    getchar(); // kim7i \n li kib9a fi buffer
    return choix;
}

int menuStatistiques () {
    int choix;
    printf("\n");
    printf("==================MENU Statistiques==================\n");
    printf("1. Nombre total danimaux dans le zoo\n");
    printf("2. age moyen des animaux\n");
    printf("3. Plus vieux et plus jeune animal\n");
    printf("=====================================================\n");
    printf("Votre choix: ");
    scanf("%d", &choix);
    getchar(); // kim7i \n li kib9a fi buffer
    return choix;
}

void affichageTouteAnimal (struct Animal animal[MaxAnimal], int tailleTableau) {
    int i;
    for (i = 0; i < tailleTableau; i++) {
        printf("les details de Animal %d:\n",i + 1);
        printf("ID: %d | Nom: %s | Espece: %s | Age: %d ans | Habitat: %s | Poids: %.1f kg\n",
            animal[i].id,
            animal[i].nom,
            animal[i].espece,
            animal[i].age,
            animal[i].habitat,
            animal[i].poids
        );
        printf("\n");
    }
}

// A = 65 - Z = 90 char | a = 97 - z = 122 | 0 = 48 - 9 = 57 number String
bool handlerString (char nomSearch[50]) {
    int i;
    if (strlen(nomSearch) < 3) {
        return false;
    } else {
        for (i = 0; nomSearch[i] != '\0'; i++) {
            if (nomSearch[i] < 'A' || (nomSearch[i] > 'Z' && nomSearch[i] < 'a') || nomSearch[i] > 'z') {
                return false;
            }
        }     
    }
    return true;
}

// 0 = 48 - 9 = 57
// bool handlerNumberInt (int nombre) {

// }

void toLowerCase (char chaine[longueurChaineMax]) {
    int i;
    for (i = 0; chaine[i] != '\0'; i++) {
        if (chaine[i] >= 'A' && chaine[i] <= 'Z') {
            chaine[i] = chaine[i] + 32;
        }  
    } 
}

// id < 0 > nbreAnimal
bool isIdExiste (struct Animal animal[MaxAnimal], int id) {
    if (id <= 0 || id > nombreAnimalDisponible) {
        printf("wrong id !\n");
        return false;
    }
    return true;
}

// sercch minimum a = 97 and z = 122 ASCII
void TrieParNom (struct Animal animal[MaxAnimal]) {
    int i, j, caseMinAlphabet;
    char temp1[longueurChaineMax], minAlphabete[longueurChaineMax];
    struct Animal swapAnimal;
    
    struct Animal animalCopie[MaxAnimal];
    for (i = 0; i < nombreAnimalDisponible; i++) {
        animalCopie[i] = animal[i];
    }
 
    for (i = 0; i < nombreAnimalDisponible - 1; i++) {
        strcpy(minAlphabete, animalCopie[i].nom);
        // toLowerCase(minAlphabete);
        caseMinAlphabet = i;

        for (j = i + 1; j < nombreAnimalDisponible; j++) {
            strcpy(temp1, animalCopie[j].nom);
            // toLowerCase(temp1);
            if (stricmp(temp1, minAlphabete) < 0) {
                strcpy(minAlphabete, temp1);
                caseMinAlphabet = j;
            }
        } 

        swapAnimal = animalCopie[i];
        animalCopie[i] = animalCopie[caseMinAlphabet];
        animalCopie[caseMinAlphabet] = swapAnimal;
    }
    
    affichageTouteAnimal(animalCopie, nombreAnimalDisponible);
}

void TrieParAge (struct Animal animals[MaxAnimal]) {
    int i, j, indexMinAge, minAge;
    struct Animal swapAnimal;
    
    struct Animal animalAgeTrie[MaxAnimal];
    for (i = 0; i < nombreAnimalDisponible; i++) {
        animalAgeTrie[i] = animals[i];
    }
    
    for (i = 0; i < nombreAnimalDisponible - 1; i++) {
        minAge = animalAgeTrie[i].age;
        indexMinAge = i;
        for (j = i + 1; j < nombreAnimalDisponible; j++) {
            if (minAge > animalAgeTrie[j].age) {
                minAge = animalAgeTrie[j].age;
                indexMinAge = j;
            }
        }
        swapAnimal = animalAgeTrie[i];
        animalAgeTrie[i] = animalAgeTrie[indexMinAge]; 
        animalAgeTrie[indexMinAge] = swapAnimal;
    }
    // return animalAgeTrie[MaxAnimal];
    affichageTouteAnimal(animalAgeTrie, nombreAnimalDisponible);
}

void AfficheTrieHabitat (struct Animal animal[MaxAnimal], char trieHabitat[longueurChaineMax]) {
    int i, j = -1;
    struct Animal animalTrieHabitat[MaxAnimal];
    char temp1[longueurChaineMax];
    // toLowerCase(trieHabitat);
    for (i = 0; i < nombreAnimalDisponible; i++) {
        strcpy(temp1, animal[i].habitat);
        // toLowerCase(temp1);
        if (stricmp(temp1, trieHabitat) == 0) {
            j++;
            animalTrieHabitat[j] = animal[i];
        } 
    }
    affichageTouteAnimal(animalTrieHabitat, j + 1);
}

bool AnimalIsVide() {
    if (nombreAnimalDisponible == 0) {
        printf("La Stock est vide, choisissez la première option!\n");
        return true;
    }
    return false;
}

void supprimerNewline(char chaine[longueurChaineMax]) {
    int i;
    for (i = 0; chaine[i] != '\0'; i++) {
        if (chaine[i] == '\n') {
            chaine[i] = '\0';
            break;
        }
    }
}

void AjouterAnimal (struct Animal animal[MaxAnimal], int nombreAnimalAjout) {
    int maxAnimal = nombreAnimalDisponible + nombreAnimalAjout, age;
    float poids;
    if (maxAnimal <= 200) {
        int i;
        for (i = nombreAnimalDisponible; i < nombreAnimalAjout + nombreAnimalDisponible; i++) {
            animal[i].id = nextId; // l3a hsab supprimer nombreAnimalDisponible--
            printf("Donner les details de animal %d :\n", i + 1);
            do {
                printf("nom : ");
                fgets(animal[i].nom, longueurChaineMax, stdin);
                supprimerNewline(animal[i].nom);
            } while (!handlerString(animal[i].nom));
            
            do {
                printf("espece : ");
                fgets(animal[i].espece, longueurChaineMax, stdin);
                supprimerNewline(animal[i].espece);
            } while (!handlerString(animal[i].espece));
    
            // do {
                printf("age : ");
                // scanf("%d", &age);
                scanf("%d", &animal[i].age);
            // } while (animal[i].age <= 0);
                getchar();
            do {
                printf("habitat : ");
                fgets(animal[i].habitat, longueurChaineMax, stdin);
                supprimerNewline(animal[i].habitat);
            } while (!handlerString(animal[i].habitat));
    
            printf("poids : ");
            scanf("%f", &animal[i].poids);
            getchar();
    
            nextId++;
            printf("\n");
        } 
        printf("ajouter %d animal avec succes.\n", nombreAnimalAjout);
        nombreAnimalDisponible += nombreAnimalAjout;
    } else {
        printf("non espace!\n");
    }
    
}

void affichageOneAnimal (struct Animal animal[MaxAnimal], int caseAffiche) {
    printf("les details de Animal %d:\n", caseAffiche + 1);
    printf("ID: %d | Nom: %s | Espece: %s | Age: %d ans | Habitat: %s | Poids: %.1f kg\n",
        animal[caseAffiche].id,
        animal[caseAffiche].nom,
        animal[caseAffiche].espece,
        animal[caseAffiche].age,
        animal[caseAffiche].habitat,
        animal[caseAffiche].poids
    );
    printf("\n");
}

void SupprimerAnimal (struct Animal animal[MaxAnimal], int id) {
    int i;
    for (i = id - 1; i < nombreAnimalDisponible - 1; i++) {
        animal[i] = animal[i + 1];
    }
    nombreAnimalDisponible--;
}

int RechercherParId (struct Animal animal[MaxAnimal], int id) {
    int i;
    for (i = 0; i < nombreAnimalDisponible; i++) {
        if (id == animal[i].id) {
            return i;
        } 
    } 
    return -1; 
}

// kan9aleb 3la animal bi nom mni kil9ah kihathom fi table ou ki affichihom
void RechercheNomAnimal (struct Animal animal[MaxAnimal], char nomSearch[longueurChaineMax]) {
    int i, j = -1;
    struct Animal animalNomSearch[MaxAnimal];
    
    for (i = 0; i < nombreAnimalDisponible; i++) {
        if (stricmp(nomSearch, animal[i].nom) == 0) {
            j++;
            animalNomSearch[j] = animal[i];
        } 
    }
    if (j == -1) {
        printf("%s Nexiste pas\n", nomSearch);
    } else {
        affichageTouteAnimal(animalNomSearch, j + 1);
    }
}

void RechercheEspeceAnimal (struct Animal animal[MaxAnimal], char nomSearch[longueurChaineMax]) {
    int i, j = -1;
    struct Animal animalNomSearch[MaxAnimal];
    // char temp1[longueurChaineMax];
    // toLowerCase(nomSearch);
    
    for (i = 0; i < nombreAnimalDisponible; i++) {
        // strcpy(temp1, animal[i].espece);
        // toLowerCase(temp1);
        if (stricmp(nomSearch, animal[i].espece) == 0) {
            j++;
            animalNomSearch[j] = animal[i];
        } 
    }
    if (j == -1) {
        printf("%s Nexiste pas\n", nomSearch);
    } else {
        affichageTouteAnimal(animalNomSearch, j + 1);
    }
}

float moyenneAgeAnimal (struct Animal animal[MaxAnimal]) {
    int i;
    float moyenneAge = 0;
    for (i = 0; i < nombreAnimalDisponible; i++) {
        moyenneAge += animal[i].age;
    } 
    moyenneAge /= nombreAnimalDisponible; 
    return moyenneAge;
}

int MaxAgeAnimal (struct Animal animal[MaxAnimal]) {
    int i, maxAgeAnimal, indexMaxAgeAnimal;
    maxAgeAnimal = animal[0].age;
    indexMaxAgeAnimal = 0;
    for (i = 1; i < nombreAnimalDisponible; i++) {
        if (maxAgeAnimal < animal[i].age) {
            maxAgeAnimal = animal[i].age;
            indexMaxAgeAnimal = i;
        }
    } 
    return indexMaxAgeAnimal;
}

int MinAgeAnimal (struct Animal animal[MaxAnimal]) {
    int i, minAgeAnimal, indexMinAgeAnimal;
    minAgeAnimal = animal[0].age;
    indexMinAgeAnimal = 0;
    for (i = 1; i < nombreAnimalDisponible; i++) {
        if (minAgeAnimal > animal[i].age) {
            minAgeAnimal = animal[i].age;
            indexMinAgeAnimal = i;
        }
    } 
    return indexMinAgeAnimal;
}

// question fin sas supprimer plusiuer animal par id
void supprimerMultiple (struct Animal animal[MaxAnimal], int sup[], int nombreId) {
    int i, idSup, j, k;
    struct Animal anim[MaxAnimal];

    for (i = 0; i < nombreAnimalDisponible; i++) {
       anim[i] = animal[i];
    }

    for (i = 0; i < nombreId; i++) {
        for (j = 0; j < nombreAnimalDisponible; j++) {
            if (sup[i] == anim[j].id) {
                for (k = j; k < nombreAnimalDisponible - 1; k++) {
                    anim[k] = anim[k + 1];
                }
                break;
            }
        }
        nombreAnimalDisponible--;
    }
    // nombreAnimalDisponible -= nombreId;
    affichageTouteAnimal(anim, nombreAnimalDisponible);
}

int main() {
    // struct Animal animal[MaxAnimal];
    struct Animal animal[MaxAnimal] = {
        {1, "Simba", "Lion", 5, "Savane", 190.5},
        {2, "Shere Khan", "Tigre", 7, "Jungle", 220.3},
        {3, "Melman", "Girafe", 10, "Savane", 800.0},
        {4, "Gloria", "Hippopotame", 12, "Riviere", 1500.0},
        {5, "Marty", "Zebre", 8, "Savane", 400.0},
        {6, "Baloo", "Ours", 15, "Foret", 300.0},
        {7, "King Kong", "Gorille", 20, "Jungle", 200.0},
        {8, "Dumbo", "Elephant", 25, "Savane", 5400.0},
        {9, "Skipper", "Pingouin", 4, "Aquatique", 30.5},
        {10, "Nemo", "Poisson clown", 2, "Aquatique", 1.2},
        {11, "Kaa", "Serpent", 9, "Jungle", 80.0},
        {12, "Rango", "Cameleon", 3, "Desert", 0.3},
        {13, "Alex", "Lion", 11, "Savane", 210.0},
        {14, "Diego", "Tigre", 13, "Jungle", 250.5},
        {15, "Julien", "Lemurien", 6, "Jungle", 3.5},
        {16, "Speedy", "Tortue", 100, "Aquatique", 250.0},
        {17, "Rocky", "Chameau", 14, "Desert", 500.0},
        {18, "Kiki", "Koala", 5, "Foret", 15.0},
        {19, "Polo", "Panda", 9, "Foret", 120},
        {20, "Toto", "Perroquet", 2, "Jungle", 1.0},
    };

    int choix, nombreAnimalAjouter, choixAfficher, choixAjouter, choixModifier, choixRecherche,
    choixStatistiques, id, idRecheche, nouveleAge;
    char nouveleHabitat[longueurChaineMax], nomSearch[longueurChaineMax], trieHabitat[longueurChaineMax];
    // int tabId[] = {1, 2, 3};
    // supprimerMultiple(animal, tabId, 3);

    do {
        choix = menuPrincipale();
        switch (choix) {
            case 1:    
                choixAjouter = menuAjouter();
                switch (choixAjouter) {
                    case 1:
                        AjouterAnimal(animal, 1);
                        break;
                    case 2:
                        printf("donner nombre animal ajouter: ");
                        scanf("%d", &nombreAnimalAjouter);
                        getchar();
                        AjouterAnimal(animal, nombreAnimalAjouter);
                        break; 
                    default:
                        printf("Choix invalide, reessayez!\n");
                        break;
                }
                break;
            case 2:
                if (!AnimalIsVide()) {
                    // do {
                        choixAfficher = menuAfficher();
                        switch (choixAfficher) {
                            case 1:
                                affichageTouteAnimal(animal, nombreAnimalDisponible);
                                break;
                            case 2:
                                TrieParNom(animal);
                                break;
                            case 3:
                                TrieParAge(animal);
                                break;
                            case 4:
                                printf("donner habitat specifique: ");
                                fgets(trieHabitat, longueurChaineMax, stdin);
                                supprimerNewline(trieHabitat);
                                if (handlerString(trieHabitat)) {
                                    AfficheTrieHabitat(animal, trieHabitat);
                                } else {
                                    printf("nom Invalide!\n");
                                }
                                break;
                            default:
                                // if (choixAfficher != 5) {
                                    printf("Choix invalide, reessayez!!\n");
                                // }
                                break;
                        }
                    // } while (choixAfficher != 5);
                }
                break;
            case 3:
                if (!AnimalIsVide()) {
                    choixModifier = menuModifier();
                    switch (choixModifier) {
                    case 1:
                        printf("donner id par modifier: ");
                        scanf("%d", &id);
                        getchar();
                        idRecheche = RechercherParId(animal, id);
                        if (idRecheche == -1) {
                            printf("Aucun animal na cette identite\n");
                        } else {
                            printf("donner la nouvele lhabitat: ");
                            fgets(nouveleHabitat, longueurChaineMax, stdin);
                            supprimerNewline(nouveleHabitat);
                            if (handlerString(trieHabitat)) {
                                strcpy(animal[id - 1].habitat, nouveleHabitat);
                                printf("modifier lhabitat de animal %d avec succes", id);
                            } else {
                                printf("nom Invalide!\n");
                            }
                        }
                        // if (isIdExiste(animal, id)) {
                        // }
                        break;
                    case 2: 
                        printf("donner id par modifier: ");
                        scanf("%d", &id);
                        // if (isIdExiste(animal, id)) {
                        // }
                        idRecheche = RechercherParId(animal, id);
                        if (idRecheche == -1) {
                            printf("Aucun animal na cette identite\n");
                        } else {
                            printf("donner la nouvele age: ");
                            scanf("%d", &nouveleAge);
                            getchar();
                            animal[id - 1].age = nouveleAge;
                            printf("modifier age de animal %d avec succes", id);
                        }
                        break;
                    default:
                        printf("Choix invalide, reessayez!!!\n");
                        break;
                    }
                }
                break;
            case 4:
                if (!AnimalIsVide()) {
                    printf("donner id: ");
                    scanf("%d", &id);
                    getchar();
                    idRecheche = RechercherParId(animal, id);
                    if (idRecheche == -1) {
                        printf("Aucun animal na cette identite\n");
                    } else {
                        SupprimerAnimal(animal, id);
                        printf("suppremer animal %d avec succes", id);
                    }
                }
                break;
            case 5:
                if (!AnimalIsVide()) {
                    choixRecherche = menuRecherche();
                    switch (choixRecherche) {
                        case 1:
                            printf("donner id: ");
                            scanf("%d", &id);
                            getchar();
                            idRecheche = RechercherParId(animal, id);
                            if (idRecheche == -1){
                                printf("Aucun animal na cette identite\n");
                            } else {
                                affichageOneAnimal(animal, idRecheche);
                            }
                            // if (isIdExiste) {
                            //     RechercherParId(id);
                            // } 
                            break;
                        case 2:
                            printf("donner le nom: ");
                            fgets(nomSearch, longueurChaineMax, stdin);
                            supprimerNewline(nomSearch);
                            if (handlerString(nomSearch)) {
                                RechercheNomAnimal(animal, nomSearch);
                            } else {
                                printf("nom Invalide!\n");
                            }
                            break;
                        case 3:
                            printf("donner le nom: ");
                            fgets(nomSearch, longueurChaineMax, stdin);
                            supprimerNewline(nomSearch);
                            if (handlerString(nomSearch)) {
                                RechercheEspeceAnimal(animal, nomSearch);
                            } else {
                                printf("nom Invalide!\n");
                            }
                            break;
                        default:
                            printf("Choix invalide, reessayez!!!!\n");
                            break;
                    }
                }
                break;
            case 6:
                if (!AnimalIsVide()) {
                    choixStatistiques = menuStatistiques();
                    switch (choixStatistiques) {
                        case 1:
                            printf("Nombre total danimaux dans le zoo est: %d\n", nombreAnimalDisponible);
                            break;
                        case 2:
                            printf("Age moyen des animaux est: %.1f", moyenneAgeAnimal(animal));
                            break;
                        case 3:
                            printf("Plus vieux animal:\n");
                            affichageOneAnimal(animal, MaxAgeAnimal(animal));
                            printf("plus jeune animal:\n");
                            affichageOneAnimal(animal, MinAgeAnimal(animal));
                            break;
                        default:
                            printf("Choix invalide, reessayez!!!!!\n");
                            break;
                    }
                }
                break;
            default:
                if (choix != 7) {
                    printf("Choix invalide, reessayez!\n");
                }
                break;
        } 
    } while (choix != 7);

    return 0;
}