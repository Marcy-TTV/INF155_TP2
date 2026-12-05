#include "atelier.h"
#include "utilitaires.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

/* FOURNIE - fonction complete, a conserver. */
Atelier *atelier_initialiser(void)
{
    Atelier *atelier = malloc(sizeof *atelier);
    if (atelier != NULL) {
        atelier_reinitialiser(atelier);
    }
    return atelier;
}

void atelier_reinitialiser(Atelier *atelier)
{
    // Validation d'erreur initiale
    if (atelier == NULL)
        return;
    
    atelier->commandes = NULL;
    atelier->capacite = 0;
    atelier->simulation_valide = 0;
    atelier->nb_commandes = 0;
}

int atelier_rechercher(const Atelier *atelier, const int id) //Trouve la commande
{
    // Validation d'erreur initiale
    if (atelier == NULL)
        return -1;

    for (int i = 0; i < atelier->nb_commandes; i++) {
        if (atelier->commandes[i]->id == id) {
            return i;
        }
    }

    return -1;
}

/*
 * Selon l'énoncé, le traitement interne doit être fait à l'aide d'un ptr temp.
 * Il faut utiliser malloc pour capacité = 0, et realloc pour doubler.
 */
int atelier_agrandir(Atelier *atelier) // agrandit capacité
{
    // Validation d'erreur initiale
    if (atelier == NULL)
        return 0;

    if (atelier->capacite > atelier->nb_commandes) {
        // On doit toujours avoir une case libre donc le strictement plus grand que est correct
        return 1; // Pas besoin de traitement s'il reste de la place
    }

    // Refactor possible en un seul bloc avec un realloc plus smart.
    // On pourra y travailler plus tard.
    if (atelier->capacite == 0) {
        Commande **nouv = malloc(4 * sizeof(Commande *));
        if (nouv == NULL) {
            erralloc();
            return 0;
        }
        atelier->capacite = 4;
        atelier->commandes = nouv;
        return 1;
    }

    Commande **nouv = realloc(atelier->commandes, 2*atelier->capacite * sizeof(Commande *));
    if (nouv == NULL) {
        erralloc();
        return 0;
    }
    atelier->capacite  = atelier->capacite * 2; // Changer la capacite
    atelier->commandes = nouv; // Assigner l'addr du tab des commandes
    return 1;
}

int atelier_ajouter(Atelier *atelier, const Commande *commande)
{
    // Attrape-erreurs pour atelier ou commande vide
    if (atelier == NULL || commande == NULL) {
        return 0;
    }

    // Vérifier que l'id de commande est unique
    for (int i = 0; i < atelier->nb_commandes; i++) {
        if (atelier->commandes[i]->id == commande->id) {
            printf("Erreur identifiant de la commande non unique\n");
            return 0;
        }
    }

    // Vérifier qu'il reste de l'espace, sinon agrandir
    if (atelier_agrandir(atelier)) {
        atelier->commandes[atelier->nb_commandes] = (Commande *)commande;
        atelier->nb_commandes++; // mettre a jour les commandes
        atelier->simulation_valide = 0; // invalide la simulation
        return 1;
    }

    erralloc();
    return 0;
}

int atelier_supprimer(Atelier *atelier, int id)
{
    // Validation d'erreur initiale
    if (atelier == NULL)
        return 0;

    int commande_est_trouvee = 0;

    for (int i = 0; i < atelier->nb_commandes; i++) {
        if (!commande_est_trouvee && atelier->commandes[i]->id == id) {
            commande_est_trouvee = 1;
            commande_liberer(atelier->commandes[i]);
            atelier->nb_commandes--;
        }
        if (commande_est_trouvee) {
            // Decaler le pointeur de droite vers la case courante (vers la gauche)
            atelier->commandes[i] = atelier->commandes[i+1];
        }
    }

    if (!commande_est_trouvee) {
        return 0;
    }

    return 1;

    // Je ne sais pas ce code sert a quoi (a verifier)
    (void)atelier;
    (void)id;
    return 0;
}

int atelier_modifier_priorite(Atelier *atelier, const int id, const int nouvelle_priorite)
{
    // Attrape-erreurs pour atelier est ptr nul
    if (atelier == NULL)
        return 0;

    int pos_commande = -2;

    // On évite le dédoublement de code en appelant atelier_rechercher
    pos_commande = atelier_rechercher(atelier, id);
    if (pos_commande != -1) {
        atelier->commandes[pos_commande]->priorite = nouvelle_priorite;
        return 1;
    }
    return 0;
}

void atelier_liberer(Atelier *atelier)
{
    // Ne pas traiter si l'atelier est déjà un ptr nul
    if (atelier == NULL)
        return;

    for (int i = 0; i < atelier->nb_commandes; i++) {
        commande_liberer(atelier->commandes[i]);
    }
    free(atelier->commandes); // liberer le tableau de pointeurs vers les commandes
    free(atelier); // liberer la structure Atelier
    atelier = NULL; // s'assurer que le pointeur ne sera pas reutiliser
}
