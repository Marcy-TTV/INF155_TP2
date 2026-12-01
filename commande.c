#include "commande.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define TAILLE_MAX_DESCRIPTION 60

int commande_est_valide(const Commande *commande)
{
    if (commande != NULL) { // verigier que commande pointe vers une commande
        if (commande->id <= 0 || commande->duree <= 0 || commande->arrivee < 0) { // Verifier que l'identifiant, la duree sont strictement positive et l'arriver positive
            return 0;
        }
        if (!(commande->priorite == 1 || commande->priorite == 2 || commande->priorite == 3 )) {
            // verifier que la priorite est egale a 1,2 ou 3
            return 0;
        }

        // verifier que description est non NULL contient un \0 parmis les 60 cases non vides sans << ; >> ou << \n >>
        if (commande->description == NULL || commande->description[0] == '\0' ) { // non nul non vide
            return 0;
        }

        int desc_valide = 1;
        int terminal = 0;

        for(int i=0; i < TAILLE_MAX_DESCRIPTION; i++) {
            if (commande->description[i] == ';' || commande->description[i] == '\n') { // pas de ;  et \n
                desc_valide = 0;
            }
            if (commande->description[i] == '\0') {
                terminal = 1;
            }
        }
        if (desc_valide == 0 || terminal == 0) {
            return 0;
        }

        // verifier que le demandeur est non NULL non vides sans << ; >> ou << \n >>
        if (commande->demandeur == NULL || commande->demandeur[0] == '\0' ) { // non nul non vide
            return 0;
        }
        int longeur = strlen(commande->demandeur);
        int dem_valide = 1;
        for(int i=0; i < longeur; i++) {
            if (commande->demandeur[i] == ';' || commande->demandeur[i] == '\n') { // pas de ;  et \n
                dem_valide = 0;
            }
        }
        if (dem_valide == 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

Commande *commande_initialiser(int id, const char *description, const char *demandeur,
                               int duree, int priorite, int arrivee)
{
    Commande *commande = NULL;
    commande = (Commande *) malloc(sizeof(Commande)); // Allouer une nouvelle variable de type commande
    if (commande == NULL) {
        //printf("Erreur d'allocation\n");
        return NULL;
    }

    commande->id = id; //modifier id
    strcpy(commande->description, description); // copier la describtion dans la nouvelle structure

    commande->demandeur = (char *)malloc(strlen(demandeur) + 1); // Allouer dynamiiquement le demandeur
    if (commande->demandeur == NULL) {
        //printf("Erreur d'allocation\n");
        commande_liberer(commande);
        return NULL;
    }
    strcpy(&(*(commande->demandeur)), demandeur); // copier le demandeur dans la nouvelle variable

    commande->duree = duree;
    commande->arrivee = arrivee;
    commande->priorite = priorite;

    commande->debut = -1;
    commande->fin = -1;

    if (commande_est_valide(commande)) {
        return commande;
    } else {
        //printf("Erreur lors de l'initialisation de la commande\n");
        commande_liberer(commande);
        return NULL;
    }
}

void commande_liberer(Commande *commande)
{
    if (commande != NULL) {
        if (commande->demandeur != NULL) {
            free(commande->demandeur); // liberer demandeur
        }
        free(commande); // liberer commande
        commande = NULL; // s'assurer que le pointeur ne sera pas reutiliser
    }
}
