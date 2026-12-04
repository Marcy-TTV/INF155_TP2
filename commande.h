#ifndef COMMANDE_H
#define COMMANDE_H

#define TAILLE_DESCRIPTION 60

typedef struct {
    int id;
    char description[TAILLE_DESCRIPTION];
    char *demandeur; /* Chaine dynamique : copie independante dans l'atelier. */
    int duree;
    int priorite;
    int arrivee;
    int debut;
    int fin;
} Commande;

/**
 * Vérifie l’identifiant, les deux chaînes, la durée, la priorité et l’arrivée, sans modifier ni libérer de données.
 * Les deux chaînes doivent être non vides, sans « ; » ou retour à la ligne. Commande.description n'accepte pas NULL,
 * chaine vide, ';', CR ou LF.
 * @attention Les champs debut et fin ne sont pas validés.
 * @param commande Ptr vers un struct Commande
 * @return Booléen.
 * @retval 0 Commande invalide.
 * @retval 1 Commande valide.
 */
int commande_est_valide(const Commande *commande);

/**
 * Alloue la structure et définit ses champs à partir des paramètres entiers.
 * Les paramètres chaîne sont copiés dans leurs champs de commande
 * correspondants. Met debut et fin à -1, puis vérifie les données avec
 * commande_est_valide.
 * En cas d'échec: nettoie allocations partielles avec commande_liberer().
 * @param id Entier à affecter.
 * @param description Chaîne accessible se terminant par octet nul.
 * @param demandeur Chaîne accessible se terminant par octet nul.
 * @param duree Entier à affecter.
 * @param priorite Entier à affecter.
 * @param arrivee Entier à affecter.
 * @return Adresse de la commande allouée et initialisée; NULL si une donnée est invalide ou une
 * allocation échoue.
 */
Commande *commande_initialiser(int id, const char *description, const char *demandeur,
                               int duree, int priorite, int arrivee);

/**
 * Libère demandeur, puis commande. Ne libère jamais commande.description
 * séparément. Accepte NULL sans effet et accepte une commande dont le champ
 * commande.demandeur est à NULL (nettoyage d’une init partielle).
 * Le pointeur devient inutilisable après la libération.
 * @param commande L'adresse d'une commande allouée dynamiquement, ou NULL. Ne
 * jamais passer l’adresse d’une variable locale ou d'un pointeur déjà libéré.
 * @return Rien. Le retrait du tableau d'atelier se fait dans le module atelier.
 */
void commande_liberer(Commande *commande);

#endif
