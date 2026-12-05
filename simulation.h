#ifndef SIMULATION_H
#define SIMULATION_H

#include "atelier.h"

/**
 * Détermine la commande à exécuter parmi celles arrivées et dont le champ début vaut -1. Le choix est fait en fonction
 * de l'ordre de priorité, d'arrivée et d'identifiant.
 * @param atelier Struct Atelier initialisée.
 * @param instant Minute à laquelle l'imprimante est disponible.
 * @return L'indice de la meilleure commande admissible, ou -1 pour aucune commande admissible/cas d'erreur.
 */
int simulation_selectionner_commande(const Atelier *atelier, int instant);

/**
 * Cherche la plus petite minute d’arrivée parmi les commandes encore non exécutées (debut=-1).
 * @attention Permet notamment de faire avancer l’horloge lorsque l’imprimante est inactive.
 * @param atelier Struct Atelier initialisée.
 * @return La minute recherchée, ou -1 si plus de commandes à traiter.
 */
int simulation_prochaine_arrivee(const Atelier *atelier);

/* Renvoie aussi 0 si une minute de fin depasserait INT_MAX (protection supplementaire du corrige). */
/**
 * Simule l’impression de toutes les commandes selon les règles de la section 3. Utilise d'abord reinitialiser_resultats
 * pour remettre les champs @c debut et @c fin à @c -1 , et @c simulation_valide à @c 0 .
 * @attention Modifie @c Atelier.simulation_valide , et les champs @c debut et @c fin de chacune des commandes.
 * @param atelier Struct @c Atelier initialisée sur laquelle exécuter la simulation.
 * @retval 0 Atelier vide ou simulation échouée.
 * @retval 1 Simulation réussie.
 */
int simulation_executer(Atelier *atelier);

/**
 * Calcule la moyenne des temps d’attente des commandes à partir des résultats de la simulation.
 * @param atelier Struct Atelier initialisée.
 * @return La moyenne en minutes, ou -1.0 si la simulation n'est pas valide.
 */
double simulation_attente_moyenne(const Atelier *atelier);

/* FOURNIE : calcul de la fin maximale. */
int simulation_duree_totale(const Atelier *atelier);

#endif
