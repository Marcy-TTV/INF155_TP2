#ifndef SIMULATION_H
#define SIMULATION_H

#include "atelier.h"

/**
 * Détermine la commande à exécuter parmi celles arrivées et dont le champ début vaut -1. Le choix est fait en fonction
 * de l'ordre de priorité, d'arrivée et d'identifiant.
 * @param atelier Struct contenant les commandes.
 * @param instant Minute à laquelle l'imprimante est disponible.
 * @return L'indice de la meilleure commande admissible, ou -1 pour aucune commande admissible.
 */
int simulation_selectionner_commande(const Atelier *atelier, int instant);

int simulation_prochaine_arrivee(const Atelier *atelier);

/* Renvoie aussi 0 si une minute de fin depasserait INT_MAX (protection supplementaire du corrige). */
int simulation_executer(Atelier *atelier);

double simulation_attente_moyenne(const Atelier *atelier);

/* FOURNIE : calcul de la fin maximale. */
int simulation_duree_totale(const Atelier *atelier);

#endif
