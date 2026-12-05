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

    // Validation d'erreur initiale
    if (atelier == NULL)
        return -1;

    for (i = 0; i< atelier->nb_commandes; ++i) {
        if (atelier->commandes[i]->debut != -1)
            continue;
        if (precede(atelier->commandes[i], atelier->commandes[idx_meilleure]))
            idx_meilleure = i; // Sauvegarder l'index courant comme étant la meilleure commande
    }

    return idx_meilleure;
}

int simulation_prochaine_arrivee(const Atelier *atelier)
{
    int idx_prochaine = 0; // Init index de la prochaine commande
    int i;

    // Gestion du cas pas de commandes à retourner.
    // TODO: ajout de error-checking? genre si atelier == NULL, etc.
    if (atelier->nb_commandes == 0)
        return -1;

    for (i = 0; i < atelier->nb_commandes; ++i) {
        if (atelier->commandes[i]->arrivee > atelier->commandes[idx_prochaine]->arrivee)
            idx_prochaine = i;
    }

    return idx_prochaine;
}

int simulation_executer(Atelier *atelier)
{
    // Validation d'erreur initiale
    if (atelier == NULL)
        return 0;

    // Pseudocode fourni
    /*
     * Si l'atelier ne contient aucune commande
     *     Retourner 0
     * Fin Si
     *
     * reinitialiser_resultats(atelier) //fournie
     * instant <- 0
     * nb_traitees <- 0
     *
     * Tant que nb_traitees < nb_commandes
     *     indice <- simulation_selectionner_commande(atelier, instant)
     *
     *     Si indice = -1 Alors
     *         instant <- simulation_prochaine_arrivee(atelier)
     *     Sinon
     *         commande <- pointeur vers la commande sélectionnée
     *         commande->debut <- instant
     *         commande->fin <- instant + commande->duree
     *         instant <- commande->fin
     *         nb_traitees <- nb_traitees + 1
     *     Fin Si
     * Fin Tant que
     *
     * simulation_valide <- 1
     * Retourner 1
     */

    if (atelier->nb_commandes == 0)
        return 0;

    reinitialiser_resultats(atelier);
    int instant = 0;
    int nb_traitees = 0;

    while (nb_traitees < atelier->nb_commandes) {
        const int idx_commande = simulation_selectionner_commande(atelier, instant);

        if (idx_commande == -1) {
            instant = simulation_prochaine_arrivee(atelier);
        } else {
            Commande *commande = atelier->commandes[idx_commande];
            commande->debut = instant;
            commande->fin = instant + commande->duree;
            instant = commande->fin;
            nb_traitees++;
        }
    }

    atelier->simulation_valide = 1;
    return 1;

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

    for (int i = 0; i < atelier->nb_commandes; i++) {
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
