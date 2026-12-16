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
    if (atelier == NULL) {
        return -1;
    }

    int indice_meilleure = -1;
    for (int i = 0; i < atelier->nb_commandes; ++i) {
        const Commande *commande = atelier->commandes[i];
        if (commande->debut != -1 || commande->arrivee > instant) {
            continue;
        }

        if (indice_meilleure == -1 ||
            precede(commande, atelier->commandes[indice_meilleure])) {
            indice_meilleure = i;
        }
    }
    return indice_meilleure;
}

int simulation_prochaine_arrivee(const Atelier *atelier)
{
    if (atelier == NULL) {
        return -1;
    }

    int prochaine_arrivee = -1;
    for (int i = 0; i < atelier->nb_commandes; ++i) {
        const Commande *commande = atelier->commandes[i];
        if (commande->debut == -1 &&
            (prochaine_arrivee == -1 || commande->arrivee < prochaine_arrivee)) {
            prochaine_arrivee = commande->arrivee;
        }
    }
    return prochaine_arrivee;
}

int simulation_executer(Atelier *atelier)
{
    // Validation d'erreur initiale
    if (atelier == NULL || atelier->nb_commandes == 0)
        return 0;

    reinitialiser_resultats(atelier);
    int instant = 0;
    int nb_traitees = 0;

    while (nb_traitees < atelier->nb_commandes) {
        int idx_commande = simulation_selectionner_commande(atelier, instant);

        if (idx_commande == -1) {
            instant = simulation_prochaine_arrivee(atelier);
        } else {
            Commande *commande = atelier->commandes[idx_commande];
            if (commande->duree > INT_MAX - instant) {
                reinitialiser_resultats(atelier);
                return 0;
            }
            commande->debut = instant;
            commande->fin = instant + commande->duree;
            instant = commande->fin;
            nb_traitees++;
        }
    }

    atelier->simulation_valide = 1;
    return 1;
}

double simulation_attente_moyenne(const Atelier *atelier)
{
    if (atelier == NULL || !atelier->simulation_valide || atelier->nb_commandes == 0) {
        return -1;
    }

    double attente_totale = 0.0;

    for (int i = 0; i < atelier->nb_commandes; i++) {
        const Commande *commande = atelier->commandes[i];

        const int attente_cour = commande->debut - commande->arrivee;
        if (attente_cour < 0)
            attente_totale += 0;
        else
            attente_totale += attente_cour;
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
