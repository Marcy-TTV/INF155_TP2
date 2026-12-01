#include "fichiers.h"
#include "lecture.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* FOURNIE - fonction complete, a conserver. */
static Commande *analyser_commande(char *ligne)
{
    char *champs[6];
    char *separateur;
    int id, duree, priorite, arrivee;
    int i;
    champs[0] = ligne;
    for (i = 0; i < 5; ++i) {
        separateur = strchr(champs[i], ';');
        if (separateur == NULL) {
            return NULL;
        }
        *separateur = '\0';
        champs[i + 1] = separateur + 1;
    }
    if (strchr(champs[5], ';') != NULL ||
        !lecture_entier(champs[0], &id) ||
        !lecture_entier(champs[3], &duree) ||
        !lecture_entier(champs[4], &priorite) ||
        !lecture_entier(champs[5], &arrivee)) {
        return NULL;
    }
    return commande_initialiser(id, champs[1], champs[2], duree, priorite, arrivee);
}

int fichiers_charger_commandes(const char *nom_fichier, Atelier *atelier)
{
    if (nom_fichier == NULL || atelier == NULL) {
        return 0;
    }

    FILE *flux = fopen(nom_fichier, "r");
    if (flux == NULL) {
        return 0;
    }

    Atelier *temporaire = atelier_initialiser();
    if (temporaire == NULL) {
        fclose(flux);
        return 0;
    }

    char *ligne = NULL;
    int statut;

    while ((statut = lecture_ligne(flux, &ligne)) == LECTURE_OK) {
        Commande *commande = analyser_commande(ligne);
        free(ligne);
        ligne = NULL;

        if (commande == NULL) {
            statut = LECTURE_ERREUR;
            break;
        }

        if (!atelier_ajouter(temporaire, commande)) {
            commande_liberer(commande);
            statut = LECTURE_ERREUR;
            break;
        }
    }

    int fermeture = fclose(flux);
    if (statut != LECTURE_FIN || fermeture != 0) {
        atelier_liberer(temporaire);
        return 0;
    }

    Atelier ancien = *atelier;
    *atelier = *temporaire;
    *temporaire = ancien;

    atelier_liberer(temporaire);
    return 1;
}

int fichiers_sauvegarder_resultats(const char *nom_fichier, const Atelier *atelier) {


    if (nom_fichier == NULL || atelier == NULL || !atelier->simulation_valide) {

        return 0;
    }

    FILE *fichier = fopen(nom_fichier, "w");
    if (fichier == NULL) {
        return 0;
    }

    int reussite = fputs(
        "id;description;demandeur;arrivee;duree;priorite;debut;fin;attente\n",
        fichier
    ) != EOF;

    for (int i = 0; reussite && i < atelier->nb_commandes; i++) {
        const Commande *commande = atelier->commandes[i];
        int attente = commande->debut - commande->arrivee;

        reussite = fprintf(fichier, "%d;%s;%s;%d;%d;%d;%d;%d;%d\n",
                           commande->id, commande->description,
                           commande->demandeur, commande->arrivee,
                           commande->duree, commande->priorite,
                           commande->debut, commande->fin, attente) >= 0;
    }

    int fermeture = fclose(fichier);


    return reussite && fermeture == 0;
}
