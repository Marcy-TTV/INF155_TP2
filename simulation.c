#include "simulation.h"

#include <limits.h>
#include <stddef.h>

/* FOURNIE - fonction complete, a conserver. */
static int precede(const Commande *candidate, const Commande *meilleure)
{
    if (candidate->priorite != meilleure->priorite) {
        return candidate->priorite < meilleure->priorite;
    }
    if (candidate->arrivee != meilleure->arrivee) {
        return candidate->arrivee < meilleure->arrivee;
    }
    return candidate->id < meilleure->id;
}

/* FOURNIE - fonction complete, a conserver. */
static void reinitialiser_resultats(Atelier *atelier)
{
    int i;
    atelier->simulation_valide = 0;
    for (i = 0; i < atelier->nb_commandes; ++i) {
        atelier->commandes[i]->debut = -1;
        atelier->commandes[i]->fin = -1;
    }
}

int simulation_selectionner_commande(const Atelier *atelier, int instant)
{
    int idx_meilleure = 0; //Init de la meilleure commande sur la 1ere case
    int i;

    for (i = 0; i< atelier->nb_commandes; ++i) {
        if (atelier->commandes[i]->debut != -1)
            continue;
        if (precede(atelier->commandes[i], atelier->commandes[idx_meilleure]))
            idx_meilleure = i; // Sauvegarder l'index courant comme étant la meilleure commande
    }

    return idx_meilleure;

///////////////////////////////////////////////

    // int meilleur = -1; //conserver l'id de la meilleur commande -1 signifie aucune command admissible
    // for( int i=1 ; i<atelier->nb_commandes; ++i ) {
    //     if (atelier->commandes[i]->arrivee >=  instant) {
    //         if (meilleur == -1) { // si premiere commande valide
    //             meilleur = i;
    //         } else {
    //             // appel precede pour verifier quel commande est la meilleur
    //             meilleur = precede(atelier->commandes[i], atelier->commandes[meilleur]);
    //             //cet appel ne retourne que 0 ou 1 et pas l'index.
    //         }
    //     }
    // }
    // return meilleur;
}

int simulation_prochaine_arrivee(const Atelier *atelier)
{
    /* TODO - MEMBRE B : simulation_prochaine_arrivee.
       Retirer les instructions provisoires et respecter le contrat de l'enonce. */
    (void)atelier;
    return -1;
}

int simulation_executer(Atelier *atelier)
{
    /* TODO - MEMBRE B : simulation_executer.
       Retirer les instructions provisoires et respecter le contrat de l'enonce. */
    (void)atelier;
    (void)reinitialiser_resultats; /* Auxiliaire fourni a utiliser. */
    return 0;
}

double simulation_attente_moyenne(const Atelier *atelier)
{
    if (atelier == NULL || !atelier->simulation_valide || atelier->nb_commandes == 0) {
        return -1;
    }

    double attente_totale = 0;

    for ( int i = 0 ; i < atelier->nb_commandes ; i++ ) {
        const Commande *commande = atelier->commandes[i];
        attente_totale += commande->debut - commande->arrivee;
    }

    return attente_totale / atelier->nb_commandes;
}

/* FOURNIE - fonction complete, a conserver. */
int simulation_duree_totale(const Atelier *atelier)
{
    int derniere_fin = 0;
    int i;
    if (atelier == NULL || !atelier->simulation_valide ||
        atelier->nb_commandes == 0) {
        return -1;
    }
    for (i = 0; i < atelier->nb_commandes; ++i) {
        if (atelier->commandes[i]->fin > derniere_fin) {
            derniere_fin = atelier->commandes[i]->fin;
        }
    }
    return derniere_fin;
}
