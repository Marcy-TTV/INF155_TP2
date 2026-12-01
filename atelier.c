#include "atelier.h"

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

void atelier_reinitialiser(Atelier *atelier) //Met un atelier a 0
{
    atelier->commandes = NULL;
    atelier->capacite = 0;
    atelier->simulation_valide = 0;
    atelier->nb_commandes = 0;
}

int atelier_rechercher(const Atelier *atelier, int id) //Trouve la commande
{
    for(int i=1; i<atelier->nb_commandes; i++) {
        if (atelier->commandes[i]->id == id) {
            return i;
        }
    }
    return -1;
}

int atelier_agrandir(Atelier *atelier) // agrandit capacité
{
    if (atelier->capacite <= atelier->nb_commandes) {

        Commande **nouv = realloc(atelier->commandes, atelier->capacite * 2);
        if (nouv == NULL) {
            printf("Erreur d'allocation\n");
            return 0;
        }

        atelier->commandes = nouv; // mettre la nouvelle taille dans atelier
        atelier->capacite  = atelier->capacite * 2; // changer la capacite
        return 1;
    }
    return 1;
}

int atelier_ajouter(Atelier *atelier, const Commande *commande)
{
    if (atelier == NULL || commande == NULL) return 0;
    for (int i=1; i<atelier->nb_commandes; i++) { // verifier que id est unique
        if (atelier->commandes[i]->id == commande->id) {
            printf("Erreur identifiant de la commande non unique");
            return 0;
        }
    }

    if (atelier_agrandir(atelier)) { // verifier si il reste de l'espace et agrandit au besoin
        atelier->commandes[atelier->nb_commandes] = commande;
        atelier->nb_commandes++; // mettre a jour les commandes
        atelier->simulation_valide = 0; // invalide la simulation
        return 1;
    }
    return 0;
}

int atelier_supprimer(Atelier *atelier, int id)
{
    int commande_est_trouvee = 0;
    int i = -1;
    int j = -1;

    // Vérifier si commande introuvable
    if (atelier_rechercher(atelier, id) != 1) {
        return 0;
    }

    for (i = 0; i < atelier->nb_commandes; i++) {
        if (!commande_est_trouvee && atelier->commandes[i]->id == id) {
            commande_liberer(atelier->commandes[i]);
            commande_est_trouvee = 1;
            atelier->nb_commandes--;
        }
        if (commande_est_trouvee) {
            //possible bug puisque pointeur non-remis a null.
            atelier->commandes[i] = atelier->commandes[i+1];
        }
    } //todo: possibilite de traiter le cas commande introuvable ici

    if (!commande_est_trouvee) {
        return 0;
    }


    atelier->nb_commandes--;

    (void)atelier;
    (void)id;
    return 0;
}

int atelier_modifier_priorite(Atelier *atelier, int id, int nouvelle_priorite)
{
    if( atelier != NULL) {
        for (int i=1; i<atelier->nb_commandes; i++) {
            if (atelier->commandes[i]->id == id) {
                atelier->commandes[i]->priorite = nouvelle_priorite;
                return 1;
            }
        }
    }
    return 0;
}

void atelier_liberer(Atelier *atelier)
{
    if (atelier != NULL) {
        for (int i=1; i<atelier->nb_commandes; i++) { // liberer les commandes
            commande_liberer(atelier->commandes[i]);
        }
        free(atelier->commandes); // liberer le tableau de pointeurs vers les commandes
        free(atelier); // liberer la structure Atelier
        atelier = NULL; // s'assurer que le pointeur ne sera pas reutiliser
    }

}
