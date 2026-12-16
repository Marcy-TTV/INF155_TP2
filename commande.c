#include "commande.h"

#include <stdlib.h>
#include <string.h>

int commande_est_valide(const Commande *commande)
{
    if (commande == NULL || commande->id <= 0 || commande->duree <= 0 ||
        commande->arrivee < 0 || commande->priorite < 1 || commande->priorite > 3) {
        return 0;
    }

    if (commande->description[0] == '\0' ||
        commande->demandeur == NULL || commande->demandeur[0] == '\0') {
        return 0;
    }

    // Trouver des caractères interdits dans description
    for (size_t i = 0; i < sizeof commande->description; ++i) {
        char caractere = commande->description[i];
        if (caractere == ';' || caractere == '\r' || caractere == '\n') {
            return 0;
        }
    }

    // Trouver des caractères interdits dans demandeur (1 si non, 0 si oui)
    return strpbrk(commande->demandeur, ";\r\n") == NULL;
}

Commande *commande_initialiser(int id, const char *description, const char *demandeur,
                               int duree, int priorite, int arrivee)
{
    if (description == NULL || demandeur == NULL) {
        return NULL;
    }

    size_t longueur_description = strlen(description);
    if (longueur_description >= TAILLE_DESCRIPTION) {
        return NULL;
    }

    Commande *commande = malloc(sizeof *commande);
    if (commande == NULL) {
        return NULL;
    }

    size_t taille_demandeur = strlen(demandeur) + 1;
    commande->demandeur = malloc(taille_demandeur);
    if (commande->demandeur == NULL) {
        commande_liberer(commande);
        return NULL;
    }

    memcpy(commande->description, description, longueur_description + 1);
    memcpy(commande->demandeur, demandeur, taille_demandeur);
    commande->id = id;
    commande->duree = duree;
    commande->arrivee = arrivee;
    commande->priorite = priorite;
    commande->debut = -1;
    commande->fin = -1;

    if (!commande_est_valide(commande)) {
        commande_liberer(commande);
        return NULL;
    }
    return commande;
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
