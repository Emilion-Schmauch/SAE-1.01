#include <stdio.h>
#include <string.h>
#include <assert.h>
#pragma warning(disable:4996 6031)

enum { MAX_PARTICIPANTS = 100, MAX_CONCOURS = 20, MAX_CARACTERES = 31 };
/*
* Structure représentant un participant
*/
typedef struct {
    char prenom[MAX_CARACTERES];
    char nom[MAX_CARACTERES];
    unsigned int identifiant;
} Participant;

/*
* Structure représentant un concours
*/

typedef struct {
    char nom[MAX_CARACTERES];
    unsigned int identifiant;
    unsigned int score[MAX_PARTICIPANTS]; // Index de score correspond aux identifiants des participants-1
    int etat_bilan[MAX_PARTICIPANTS]; // Les index corespondent aux identifians des participants-1. Leurs valeurs correspondent au classement des participants.
}Concours;

/*
 * Prend en paramètre la liste des participants (tableau de structures Participant),
 * un prenom (str), un nom (str) et le nombre de participants déjà inscrits (unsigned int).
 * Vérifie qu'aucun participant ne possède déjà le même prénom et le même nom.
 * Renvoie 1 si l'inscription est possible, sinon 0.
 */
int test_validite_inscrire(const Participant liste_participants[], const char prenom[],
    const char nom[], const unsigned int nombre_participants) {
    for (unsigned int i = 0; i < nombre_participants; ++i) {
        if (strcmp(liste_participants[i].prenom, prenom) == 0 &&
            strcmp(liste_participants[i].nom, nom) == 0) {
            return 0;
        }
    }
    return 1;
}
/*
 * Prend en paramètre un prenom (str), un nom (str), le nombre de participants après inscription (unsigned int),
 * un pointeur vers un participant (Participant*), la liste des concours (tableau de structures Concours)
 * et le nombre de concours (unsigned int).
 * Remplit la structure pointée avec les informations du nouveau participant et initialise son bilan à dernier du classement
 * dans chacun des concours existants.
 * Ne renvoie rien.
 */
void inscrire(char prenom[], char nom[], unsigned int nombre_participants,
    Participant* part_p, Concours liste_concours[], unsigned int nombre_concours) {

    part_p->identifiant = nombre_participants;
    strcpy(part_p->prenom, prenom);
    strcpy(part_p->nom, nom);

    for (unsigned int i = 0; i < nombre_concours; ++i) {
        liste_concours[i].etat_bilan[nombre_participants - 1] = nombre_participants;
    }

    return;
}

/*
 * Prend en paramètre la liste des participants (tableau de structures Participant),
 * la liste des concours (tableau de structures Concours), le nombre de participants
 * et le nombre de concours (unsigned int).
 * Affiche la liste des participants ainsi que le nombre de concours dans lesquels chacun a obtenu des points.
 * Ne renvoie rien.
 */
void participants(const Participant liste_participants[], const Concours liste_concours[],
    unsigned int nombre_participants, unsigned int nombre_concours) {
    if (nombre_participants == 0) {
        printf("Aucun participant inscrit\n");
        return;
    }
    for (unsigned int i = 0; i < nombre_participants; ++i) {
        unsigned nombre_concours_part_actuel = 0;
        for (unsigned int j = 0; j < nombre_concours; ++j) {
            if (liste_concours[j].score[i] > 0) {
                nombre_concours_part_actuel += 1;
            }
        }
        printf("(%u) %s %s : %u concours\n", liste_participants[i].identifiant, liste_participants[i].prenom,
            liste_participants[i].nom, nombre_concours_part_actuel);
    }
    return;
}
/*
 * Prend en paramètre la liste des concours (tableau de structures Concours),
 * le nom du nouveau concours (str) et le nombre de concours existants (unsigned int).
 * Vérifie qu'aucun concours ne possède déjà le même nom.
 * Renvoie 1 si la création est possible, sinon 0.
 */

int test_validite_creer(const Concours liste_concours[], const char nom_concours[], unsigned int nombre_concours) {
    for (unsigned int i = 0; i < nombre_concours; ++i) {
        if (strcmp(liste_concours[i].nom, nom_concours) == 0) {
            return 0;
        }
    }
    return 1;
}

/*
 * Prend en paramètre le nom du concours (str), son identifiant (unsigned int),
 * un pointeur vers une structure Concours (Concours*) et le nombre de participants existants (unsigned int).
 * Le nombre de concours ne doit pas excéder le maximum de concours (vérifié par une assertion)
 * Remplit la structure pointée avec le nom et l'identifiant du concours.
 * Initialise les scores à 0 et le dernier bilan connu de chaque participant à 1, c'est-à-dire 1er.
 * Ne renvoie rien.
 */

void creer(const char nom_concours[], unsigned int identifiant, Concours* concours, unsigned int nombre_participants) {
    assert(identifiant <= MAX_CONCOURS);
    strcpy(concours->nom, nom_concours);
    concours->identifiant = identifiant;
    for (int i = 0; i < MAX_PARTICIPANTS; ++i) {
        concours->score[i] = 0;
    }
    for (unsigned int i = 0;i < nombre_participants;++i) {
        concours->etat_bilan[i] = 1;
    }
    return;

}

/*
 * Prend en paramètre la liste des concours (tableau de structures Concours)
 * et le nombre de concours existants (unsigned int).
 * Affiche la liste des concours ainsi que le nombre de participants ayant obtenu des points dans chacun d'eux.
 * Ne renvoie rien.
 */

void concours(const Concours liste_concours[], unsigned int nombre_concours) {
    if (nombre_concours == 0) {
        printf("Aucun concours cree\n");
        return;
    }

    for (unsigned int i = 0; i < nombre_concours; ++i) {
        unsigned int nombre_participants_score_non_nul = 0;
        for (unsigned int j = 0; j < MAX_PARTICIPANTS; ++j) {
            if (liste_concours[i].score[j] > 0) {
                nombre_participants_score_non_nul++;
            }
        }
            printf("(%u) %s : %u %s\n", liste_concours[i].identifiant, liste_concours[i].nom, 
                nombre_participants_score_non_nul, nombre_participants_score_non_nul > 1 ? "paticipants":"participant");
    }
    return;
}



/*
 * Prend en paramètre l'identifiant du participant (unsigned int), l'identifiant du concours (unsigned int),
 * le nombre de points à attribuer (int), la liste des concours (tableau de structures Concours),
 * la liste des participants (tableau de structures Participant), le nombre de concours
 * et le nombre de participants (unsigned int).
 * Vérifie que le participant et le concours existent et que le nombre de points est strictement positif.
 * Affiche un message d'erreur pour chaque paramètre incorrect.
 * Renvoie 1 si tous les paramètres sont valides, sinon 0.
 */

int test_validite_gain(
    unsigned int id_participant,
    unsigned int id_concours,
    int nb_points,
    const Concours liste_concours[],
    const Participant liste_participants[],
    unsigned int nombre_concours,
    unsigned int nombre_participants
) {
    int id_p_trouve = 0;
    int id_c_trouve = 0;
    unsigned int retour = 1;

    for (unsigned int i = 0; i < nombre_participants; ++i) {
        if (liste_participants[i].identifiant == id_participant) {
            id_p_trouve = 1;
            break;
        }
    }

    if (!id_p_trouve) {
        printf("Participant incorrect\n");
        retour = 0;
    }

    for (unsigned int i = 0; i < nombre_concours; ++i) {
        if (liste_concours[i].identifiant == id_concours) {
            id_c_trouve = 1;
            break;
        }
    }

    if (!id_c_trouve) {
        printf("Concours incorrect\n");
        retour = 0;
    }

    if (nb_points <= 0) {
        printf("Points incorrects\n");
        retour = 0;
    }
    return retour;
}

/*
 * Prend en paramètre l'identifiant du participant (unsigned int), l'identifiant du concours (unsigned int),
 * le nombre de points à attribuer (int) et la liste des concours (tableau de structures Concours).
 * Ajoute les points au score du participant dans le concours correspondant et affiche un message de confirmation.
 * Ne renvoie rien.
 */

void gain(unsigned int id_participant, unsigned int id_concours, int nb_points, Concours liste_concours[]) {
    liste_concours[id_concours - 1].score[id_participant - 1] += nb_points;
    printf("Gain enregistre\n");
    return;
}

/*
 * Prend en paramètre la liste des participants (tableau de structures Participant),
 * l'identifiant du participant recherché (unsigned int) et le nombre de participants (unsigned int).
 * Vérifie que l'identifiant correspond à un participant inscrit.
 * Affiche un message d'erreur si l'identifiant est incorrect.
 * Renvoie 1 si le participant existe, sinon 0.
 */

int test_validite_scores(const Participant liste_participants[], unsigned int id_participant, unsigned int nombre_participants) {
    for (unsigned int i = 0; i < nombre_participants; ++i) {
        if (liste_participants[i].identifiant == id_participant) {
            return 1;
        }
    }
    printf("Identifiant incorrect\n");
    return 0;
}

/*
 * Prend en paramètre l'identifiant du participant (unsigned int), la liste des concours
 * (tableau de structures Concours), la liste des participants (tableau de structures Participant),
 * le nombre de concours et le nombre de participants (unsigned int).
 * Affiche le prénom et le nom du participant ainsi que les scores qu'il a obtenus dans chaque concours.
 * Affiche un message si le participant n'a obtenu aucun point.
 * Ne renvoie rien.
 */

void scores(unsigned int id_participant, const Concours liste_concours[], const Participant liste_participants[],
    const unsigned int nombre_concours, const unsigned int nombre_participants) {
    printf("%s %s\n", liste_participants[id_participant - 1].prenom, liste_participants[id_participant - 1].nom);
    unsigned int id_concours;
    char nom_concours[MAX_CARACTERES];
    unsigned int nb_points;
    unsigned int point_gagne = 0;
    for (unsigned int i = 0; i < nombre_concours; ++i) {
        nb_points = liste_concours[i].score[id_participant - 1];
        if (nb_points != 0) {
            point_gagne = 1;
            id_concours = liste_concours[i].identifiant;
            strcpy(nom_concours, liste_concours[i].nom);
            printf("(%u) %s : %u %s\n", id_concours, nom_concours, nb_points, nb_points > 1 ? "points":"point");
        }
        if (!point_gagne || nombre_concours == 0) {
            printf("Aucun gain\n");
        }
    }
    return;
}

/*
 * Prend en paramètre la liste des participants (tableau de structures Participant), un pointeur vers le nombre de participants (pointeur d'entier non-signé)
 * la liste des concours (tableau de structures Concours), un pointeur vers le nombre de concours (pointeur d'entier non-signé)
 * et de concours ainsi que leurs compteurs.
 * Vérifie que la base est vide et que les capacités des tableaux sont suffisantes.
 * Inscrit 4 participants, crée 3 concours et attribue des scores comportant
 * plusieurs situations d'ex aequo.
 * Affiche "Validé" lorsque les données de test ont été créées.
 * Renvoie 1 si le test a été créé, sinon 0.
 */

void creer_bd_testable(Participant liste_participants[], unsigned int* nombre_participants,
    Concours liste_concours[], unsigned int* nombre_concours) {

    if (*nombre_participants != 0 || *nombre_concours != 0) {
        printf("TEST doit etre execute sur une base vide\n");
        return;
    }

    char prenoms[4][MAX_CARACTERES] = {
        "Albert", "Georges", "Marcel", "Victor"
    };

    char noms[4][MAX_CARACTERES] = {
        "Camus", "Perec", "Pagnol", "Hugo"
    };

    for (unsigned int i = 0; i < 4; ++i) {
        Participant part;

        inscrire(prenoms[i], noms[i], *nombre_participants + 1,
            &part, liste_concours, *nombre_concours);

        liste_participants[*nombre_participants] = part;
        ++(*nombre_participants);
    }

    char noms_concours[3][MAX_CARACTERES] = {
        "Magic the Gathering", "Donjons & Dragons", "Warhammer"
    };

    for (unsigned int i = 0; i < 3; ++i) {
        Concours c;

        creer(noms_concours[i], *nombre_concours + 1,
            &c, *nombre_participants);

        liste_concours[*nombre_concours] = c;
        ++(*nombre_concours);
    }

    unsigned int scores_test[3][4] = {
        { 3, 3, 2, 1 },
        { 5, 2, 2, 1 },
        { 4, 4, 4, 2 }
    };

    for (unsigned int i = 0; i < 3; ++i) {
        for (unsigned int j = 0; j < 4; ++j) {
            liste_concours[i].score[j] = scores_test[i][j];
        }
    }

    printf("Valide\n");
}


/*
 * Prend en paramètre l'identifiant du concours recherché (unsigned int),
 * la liste des concours (tableau de structures Concours) et le nombre de concours (unsigned int).
 * Vérifie que l'identifiant correspond à un concours existant.
 * Affiche un message d'erreur si l'identifiant est incorrect et renvoie 0.
 * Sinon renvoie 1.
 */

int test_validite_classement_bilan(unsigned int id_concours, Concours liste_concours[], unsigned int nombre_concours) {
    unsigned int id_trouve = 0;
    for (unsigned int i = 0; i < nombre_concours; ++i) {
        if (liste_concours[i].identifiant == id_concours) {
            id_trouve = 1;
        }
    }
    if (!id_trouve) {
        printf("Identifiant incorrect\n");
        return 0;
    }
    return 1;
}

/*
 * Prend en paramètre un tableau de scores (tableau d'entiers non signés)
 * et le nombre de participants (unsigned int).
 * Vérifie que les scores sont triés dans l'ordre décroissant.
 * Renvoie 1 si le tableau est trié, sinon 0.
 */

int test_participants_triees(const unsigned int liste_scores[], unsigned int nombre_participants) {
    for (unsigned int i = 0;i < nombre_participants-1;++i) {
        if (liste_scores[i] < liste_scores[i + 1]) {
            return 0;
        }
    }
    return 1;
}

/*
 * Prend en paramètre la liste des concours (tableau de structures Concours),
 * la liste des participants (tableau de structures Participant), le nombre de participants (unsigned int),
 * l'identifiant du concours (unsigned int) et un indicateur précisant s'il s'agit d'un BILAN (unsigned int).
 * Trie temporairement les participants selon leurs scores dans le concours sélectionné,
 * puis affiche leur classement en tenant compte des ex aequo.
 * Si l'indicateur est activé, affiche également le nombre de places gagnées ou perdues
 * depuis la dernière commande BILAN et met à jour le dernier classement connu des participants.
 * Ne renvoie rien.
 */

void classement_bilan(Concours liste_concours[], const Participant liste_participants[]
    , unsigned int nombre_participants, unsigned int id_concours, unsigned int est_bilan) {

    printf("%s\n", liste_concours[id_concours - 1].nom);
    unsigned int score_positif_trouve = 0;
    for (unsigned int i = 0; i < nombre_participants; ++i) {
        if (liste_concours[id_concours - 1].score[i] > 0) {
            score_positif_trouve = 1;
        }
    }
    if (!score_positif_trouve) {
        printf("Aucun participant\n");
        return;
    }

    unsigned int index = 0;
    Participant liste_participants_triees[MAX_PARTICIPANTS];
    unsigned int liste_scores_triees[MAX_PARTICIPANTS];
    for (unsigned int i = 0;i < nombre_participants;++i) {
        liste_participants_triees[i] = liste_participants[i];
        liste_scores_triees[i] = liste_concours[id_concours-1].score[i];
    }
    while (!(test_participants_triees(liste_scores_triees,nombre_participants))) {
        if (liste_scores_triees[index] < liste_scores_triees[index+1]){
            unsigned int ancien= liste_scores_triees[index];
            liste_scores_triees[index] = liste_scores_triees[index + 1];
            liste_scores_triees[index + 1] = ancien;

            Participant ancien_participant=liste_participants_triees[index];
            liste_participants_triees[index] = liste_participants_triees[index + 1];
            liste_participants_triees[index + 1] = ancien_participant;
            }
        index == nombre_participants - 2 ? index = 0 : index++;
    }
    int ex = 0;
    int position;
    for (unsigned int i = 0; i < nombre_participants; ++i) {
        if(liste_scores_triees[i]>0){
        position = i + 1 - ex;
        if (liste_scores_triees[i] == liste_scores_triees[i + 1] || ex) {

            if (liste_scores_triees[i] > 1)
                printf("%uex -> (%u) %s %s : %u %s", position, liste_participants_triees[i].identifiant, liste_participants_triees[i].prenom,
                    liste_participants_triees[i].nom, liste_scores_triees[i], liste_scores_triees[i] > 1 ? "points" : "point");
            if (liste_scores_triees[i] == liste_scores_triees[i + 1]) ex++;
            else ex = 0;
        }
        else {
                printf("%u -> (%u) %s %s : %u %s", position, liste_participants_triees[i].identifiant, liste_participants_triees[i].prenom,
                    liste_participants_triees[i].nom, liste_scores_triees[i],liste_scores_triees[i]>1?"points":"point");
            ex = 0;
        }
        if (est_bilan) {

            int ancien_rang = liste_concours[id_concours - 1].etat_bilan[liste_participants_triees[i].identifiant - 1];
            int difference = ancien_rang - position;

            if (difference >= 0) {
                printf(" : +%d %s\n", difference, difference > 1 ? "places" : "place");
            }
            else {
                printf(" : %d %s\n", difference, difference < -1 ? "places" : "place");

            }
                liste_concours[id_concours - 1].etat_bilan[liste_participants_triees[i].identifiant - 1] = position;
        }
            else printf("\n");

        }
        
    }
    return;
}

/*
 * Prend en paramètre les identifiants des deux concours à comparer (unsigned int),
 * la liste des concours (tableau de structures Concours), le nombre de concours
 * et le nombre de participants (unsigned int).
 * Vérifie que les deux concours existent, qu'au moins un participant a obtenu des points
 * dans l'un des deux concours et que les concours sont compatibles.
 * Deux concours sont incompatibles si un participant a obtenu des points dans le deuxième
 * concours sans en avoir obtenu dans le premier.
 * Affiche un message d'erreur si une condition n'est pas respectée.
 * Renvoie 1 si la comparaison est possible, sinon 0.
 */

int test_validite_comparaison(unsigned int id_concours,unsigned int id_concours2, const Concours liste_concours[], unsigned int nombre_concours, 
    unsigned int nombre_participants) {
    unsigned int id_trouve = 0;
    unsigned int participants_trouve = 0;
    for (unsigned int i = 0; i < nombre_concours; ++i) {
        if (liste_concours[i].identifiant == id_concours){
            id_trouve = 1;
        }
    }
    if (!id_trouve) {
        printf("Identifiant incorrect\n");
        return 0;
    }
    id_trouve = 0;
    for (unsigned int i = 0; i < nombre_concours; ++i) {
        if (liste_concours[i].identifiant == id_concours2) {
            id_trouve = 1;
        }
    }
    if (!id_trouve) {
        printf("Identifiant incorrect\n");
        return 0;
    }
    for (unsigned int i = 0; i < nombre_participants;++i) {
        if (liste_concours[id_concours - 1].score[i] > 0 || liste_concours[id_concours2 - 1].score[i] > 0) {
            participants_trouve += 1;
        }
    }
    if (participants_trouve==0) {
        printf("Aucun participant\n");
        return 0;
    }
    for (unsigned int i = 0; i < nombre_participants;++i) {
        if (liste_concours[id_concours - 1].score[i] == 0 && liste_concours[id_concours2 - 1].score[i] > 0) {
            printf("Concours incompatibles\n");
            return 0;
        }
    }
    return 1;
    
}

/*
 * Prend en paramètre les identifiants des deux concours à comparer (unsigned int),
 * la liste des concours (tableau de structures Concours), le nombre de concours,
 * le nombre de participants (unsigned int) et la liste des participants
 * (tableau de structures Participant).
 * Affiche les scores de chaque participant dans les deux concours ainsi que le pourcentage
 * représentant le rapport entre le score du deuxième concours et celui du premier.
 * Ne renvoie rien.
 */

void comparaison(unsigned int id_concours, unsigned int id_concours2, const Concours liste_concours[], 
    unsigned int nombre_concours, unsigned int nombre_participants, Participant liste_participants[]) {
    printf("%s versus %s\n", liste_concours[id_concours2 - 1].nom, liste_concours[id_concours - 1].nom);
    for (unsigned int i = 0;i < nombre_participants;++i) {
        if (liste_concours[id_concours-1].score[i] > 0) {
            float pourcentage = (float)liste_concours[id_concours2 - 1].score[i] *100/ (float)liste_concours[id_concours - 1].score[i];
            unsigned int score_c1 = liste_concours[id_concours - 1].score[i];
            unsigned int score_c2 = liste_concours[id_concours2 - 1].score[i];
            printf("(%u) %s %s : %u %s/%u %s : %.2f%%\n", liste_participants[i].identifiant, liste_participants[i].prenom, liste_participants[i].nom,
                score_c2,score_c2>1?"points":"point", score_c1,score_c1>1?"points":"point", pourcentage);
        }
    }
    return;
}



/*
 * Fonction principale du programme.
 * Initialise les tableaux de participants et de concours ainsi que les différentes variables.
 * Lit et interprète les commandes saisies par l'utilisateur.
 * Appelle les fonctions correspondantes après avoir vérifié la validité des paramètres.
 * Termine le programme lorsque la commande EXIT est saisie.
 * Renvoie 0 lorsque le programme se termine normalement (avec EXIT).
 */

int main()
{
    char commande[100];
    Participant liste_participants[MAX_PARTICIPANTS];
    unsigned int nombre_participants = 0;
    char prenom[MAX_CARACTERES];
    char nom[MAX_CARACTERES];
    int validite;
    char nom_concours[MAX_CARACTERES];
    Concours liste_concours[20];
    unsigned int nombre_concours = 0;
    unsigned int id_participant;
    unsigned int id_concours;
    unsigned int id_concours2;
    // La création de toutes ces variables unsigned int n'était pas nécéssaire. Cela a été fait pour plus de clarté au niveau des noms.
    int nb_points;

    while (1)
    {
        scanf("%s", &commande);
        if (strcmp(commande, "EXIT") == 0)
        {
            break;
        }
        if (strcmp(commande, "INSCRIRE") == 0)
        {
            scanf(" %s %s", prenom, nom);
            validite = test_validite_inscrire(liste_participants, prenom, nom, nombre_participants);
            if (validite) {
                Participant part;
                inscrire(
                    prenom,nom,
                    nombre_participants + 1,&part,
                    liste_concours, nombre_concours);
                liste_participants[nombre_participants] = part;
                ++nombre_participants;
                printf("Inscription enregistree (%u)\n", nombre_participants);
            }
            else {
                printf("Nom incorrect\n");
            }
        }
        if (strcmp(commande, "PARTICIPANTS") == 0) {
            participants(liste_participants, liste_concours, nombre_participants, nombre_concours);
        }
        if (strcmp(commande, "CREER") == 0) {
            scanf(" %s", nom_concours);
            validite = test_validite_creer(liste_concours, nom_concours, nombre_concours);
            if (validite) {
                Concours concours;
                creer(nom_concours, nombre_concours + 1, &concours,nombre_participants);
                liste_concours[nombre_concours] = concours;
                nombre_concours++;
                printf("Creation enregistree (%u)\n", nombre_concours);

            }
            else {
                printf("Nom incorrect\n");
            }

        }
        if (strcmp(commande, "CONCOURS") == 0) {
            concours(liste_concours, nombre_concours);
        }
        if (strcmp(commande, "GAIN") == 0) {
            scanf(" %u %u %d", &id_participant, &id_concours, &nb_points);
            validite = test_validite_gain(id_participant, id_concours, nb_points, liste_concours
                , liste_participants, nombre_concours, nombre_participants);
            if (validite) {
                gain(id_participant, id_concours, nb_points, liste_concours);
            }

        }
        if (strcmp(commande, "SCORES") == 0) {
            scanf(" %u", &id_participant);
            validite = test_validite_scores(liste_participants, id_participant, nombre_participants);
            if (validite) {
                scores(id_participant, liste_concours, liste_participants
                    , nombre_concours, nombre_participants);
            }
        }
        if (strcmp(commande, "TEST") == 0) { // Cette commande n'est pas demandée par le sujet. Elle a été créee pour faciliter les tests en créant une base de donée prête à êtes testée.
            creer_bd_testable(liste_participants, &nombre_participants, liste_concours, &nombre_concours);
        }
        if (strcmp(commande, "CLASSEMENT") == 0) {
            scanf(" %u", &id_concours);
            validite = test_validite_classement_bilan(id_concours, liste_concours, nombre_concours);
            if (validite) {
                classement_bilan(liste_concours, liste_participants
                    , nombre_participants, id_concours,0);
            }
        }
        if (strcmp(commande, "COMPARAISON") == 0) {
            scanf(" %u %u", &id_concours, &id_concours2);
            validite= test_validite_comparaison(id_concours,id_concours2, liste_concours, nombre_concours, nombre_participants);
            if (validite) {
                comparaison(id_concours, id_concours2, liste_concours, nombre_concours, nombre_participants, liste_participants);
            }
        }
        if (strcmp(commande, "BILAN") == 0) {
            scanf(" %u", &id_concours);
            validite = test_validite_classement_bilan(id_concours, liste_concours, nombre_concours);
            if (validite) {
                classement_bilan(liste_concours, liste_participants
                    , nombre_participants, id_concours, 1);
            }
        }
    }

    return 0;
}
