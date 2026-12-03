#ifndef ATELIER_H
#define ATELIER_H

#include "commande.h"

typedef struct {
    Commande **commandes; /* Tableau de pointeurs, chaque commande est allouee separement. */
    int nb_commandes;
    int capacite;
    int simulation_valide;
} Atelier;

/* FOURNIE. Alloue un atelier vide : commandes NULL, compteurs et indicateur a 0.
   Retourne NULL si l'allocation echoue. A detruire avec atelier_liberer. */
Atelier *atelier_initialiser(void);

/**
 * @warning Ne pas appeler pour vider un atelier occupé: fuite de mémoire
 * possible par perte d'adresses d'allocations.
 * @param atelier Struct @c atelier vierge ou n'ayant plus d'allocations. Si
 * @c NULL, est sans effet.
 * @return Rien. Modifie les quatre champs de @c *atelier.
 */
void atelier_reinitialiser(Atelier *atelier);

/**
 * Recherche de commande via indentifiant dans le tableau des commandes de
 * l'atelier.
 * @param atelier Adresse d'un atelier initialisé.
 * @param id Identifiant de la commande à trouver.
 * @return L'indice de la commande trouvée, ou -1 si introuvable.
 */
int atelier_rechercher(const Atelier *atelier, int id);

/**
 * Garantit au moins une place libre dans le tableau des commandes après le
 * traitement. S’il reste de la place, retourne 1. Si la capacité est de 0,
 * réserve 4 cases. Sinon, double la capacité.
 * @param atelier adresse de l'atelier initialisé à modifier
 * @retval 0 Erreur d'allocation. Tableau de pointeurs, capacité et contenu
 * inchangés.
 * @retval 1 Place restante (atelier inchangé) ou réallocation réussie (atelier
 * changé).
 */
int atelier_agrandir(Atelier *atelier);

/* Enregistre uniquement l'adresse, sans copier ni modifier la commande.
   La commande provient de commande_initialiser et n'appartient a aucun atelier.
   Au succes, l'atelier devient proprietaire et la liberera; ne plus la liberer
   ailleurs. En cas d'echec, l'appelant en reste proprietaire et doit la liberer
   ou reutiliser. L'objet reste modifiable ensuite (simulation/priorite), malgre
   le const de cet appel. */
/**
 * Vérifie que @c *commande est valide que commande->id est unique. Agrandit
 * tableau de commandes au besoin, puis enregistre uniquement l’adresse reçue.
 * Après un ajout réussi, augmente nb_commandes et invalide la simulation.
 * @attention Ne crée, ne copie, ne modifie et ne libère aucune commande.
 * @warning La commande sera allouée peu importe le retour.
 * @param atelier Adresse de l'atelier initialisé à modifier.
 * @param commande Adresse d'une commande retournée par @c commande_initialiser.
 * Elle ne doit pas déjà appartenir à un atelier.
 * @retval 1 Adresse enregistrée. Incrémente nb_commandes, invalide la
 * simulation. L'atelier devient propriétaire de la commande et se charge de sa
 * libération.
 * @retval 0 Échec, @c *atelier inchangé. L'appelant peut réessayer ou
 * libérer la commande.
 */
int atelier_ajouter(Atelier *atelier, const Commande *commande);

/**
 * Recherche la commande correspondant à l’identifiant, appelle @c commande_liberer()
 * sur son adresse, puis décale les pointeurs suivants pour éviter un trou.
 * @warning Ne libère pas directement les champs de la commande; cette
 * responsabilité appartient au module @c commande .
 * @attention Modifie *atelier.
 * @param atelier adresse de la struct à modifier
 * @param id identifiant de la commande à retirer
 * @retval 1 Suppression réussie
 * @retval 0 Commande introuvable
 */
int atelier_supprimer(Atelier *atelier, int id);

int atelier_modifier_priorite(Atelier *atelier, int id, int nouvelle_priorite);

/* Appeler commande_liberer pour chaque commande, puis liberer le tableau et l'Atelier.
   Accepte NULL. Ne pas reutiliser le pointeur apres sa liberation. */
void atelier_liberer(Atelier *atelier);

#endif
