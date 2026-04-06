#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    int id;
    char nomPlat[50];
    float prix;
    int quantite;
    struct node* suivant;
};

struct node* heada = NULL;
struct node* headc = NULL;
float totalVentes = 0;
int currentID = 1;

struct node* trouver(struct node* head, int id) {
    while (head && head->id != id) head = head->suivant;
    return head;
}

struct node* ajouterElement(struct node* head, char nom[], float prix) {
    struct node* temp = malloc(sizeof(struct node));
    temp->id = currentID++;
    strcpy(temp->nomPlat, nom);
    temp->prix = prix;
    temp->quantite = 0;
    temp->suivant = NULL;

    if (!head) return temp;

    struct node* p = head;
    while (p->suivant) p = p->suivant;
    p->suivant = temp;
    return head;
}

struct node* ajouterCommande(struct node* head, int id, char nom[], float prix) {
    struct node* temp = malloc(sizeof(struct node));
    temp->id = id;
    strcpy(temp->nomPlat, nom);
    temp->prix = prix;
    temp->quantite = 0;
    temp->suivant = NULL;

    if (!head) return temp;

    struct node* p = head;
    while (p->suivant) p = p->suivant;
    p->suivant = temp;
    return head;
}

void view(struct node* head) {
    if (!head) {
        printf("\nAucun element !\n");
        return;
    }
    printf("\n%-5s %-20s %-10s\n", "ID", "Plat", "Prix");
    printf("           \n");
    while (head) {
        printf("%-5d %-20s %-10.2f\n", head->id, head->nomPlat, head->prix);
        head = head->suivant;
    }
}

float calculerTotal() {
    float total = 0;
    struct node* p = headc;
    while (p) {
        total += p->prix;
        p = p->suivant;
    }
    return total;
}

struct node* supprimer(struct node* head, int id) {
    struct node *p = head, *prec = NULL;

    while (p && p->id != id) {
        prec = p;
        p = p->suivant;
    }

    if (!p) {
        printf("Element non trouve !\n");
        return head;
    }

    if (!prec) head = p->suivant;
    else prec->suivant = p->suivant;

    free(p);
    printf("Supprime !\n");
    return head;
}

// ===== NOUVEAU : Reordonner les IDs du menu apres suppression =====
void reordonnerIDs(struct node* head) {
    int nouvelID = 1;
    while (head) {
        head->id = nouvelID++;
        head = head->suivant;
    }
    // Mettre a jour currentID pour les prochains ajouts
    currentID = nouvelID;
}

void modifier(struct node* plat) {
    if (!plat) {
        printf("Plat introuvable !\n");
        return;
    }

    int choix;
    printf("\n1.Nom\n2.Prix\n3.Les deux\nChoix: ");
    scanf("%d", &choix);

    if (choix == 1 || choix == 3) {
        printf("Nouveau nom: ");
        scanf(" %[^\n]", plat->nomPlat);
    }
    if (choix == 2 || choix == 3) {
        printf("Nouveau prix: ");
        scanf("%f", &plat->prix);
    }
}

void platPlusAchete() {
    struct node* p = heada;
    int max = 0;

    while (p) {
        if (p->quantite > max)
            max = p->quantite;
        p = p->suivant;
    }

    if (max == 0) {
        printf("Aucune vente !\n");
        return;
    }

    printf("\nPlat(s) le plus achete(s):\n");
    p = heada;
    while (p) {
        if (p->quantite == max)
            printf("  - %s (%d fois)\n", p->nomPlat, p->quantite);
        p = p->suivant;
    }
}

// ===== MAIN =====
int main() {
    int choix;

    // Plats de depart
    heada = ajouterElement(heada, "Cafe", 10);
    heada = ajouterElement(heada, "Croissant", 5);
    heada = ajouterElement(heada, "Jus d'orange", 20);
    heada = ajouterElement(heada, "Eclaire", 8);

    printf("   BIENVENUE AU CAFE SYSTEM   \n");

    while (1) {
        printf("\n1.Admin\n2.Client\n3.Quitter\nChoix: ");
        scanf("%d", &choix);

        if (choix == 3) break;

        // ===== ADMIN : identification obligatoire =====
        if (choix == 1) {
            char user[30], pass[30];
            printf("\n   IDENTIFICATION ADMIN   \n");
            printf("Username: ");
            scanf("%s", user);
            printf("Password: ");
            scanf("%s", pass);

            if (strcmp(user, "hajar") != 0 || strcmp(pass, "hajar@cafe") != 0) {
                printf("Acces refuse !\n");
                continue;
            }
            printf("Bienvenue Admin !\n");
            int ch;
            while (1) {
                printf("\n   MENU ADMIN   \n");
                printf("1.Ajouter\n2.Supprimer\n3.Afficher le Menu \n4.Modifier\n5.Chiffre d'Affaires \n6.les Plus achetés \n7.Deconnexion\nChoix: ");
                scanf("%d", &ch);

                if (ch == 1) {
                    char nom[50];
                    float prix;
                    printf("Nom du plat: ");
                    scanf(" %[^\n]", nom);
                    printf("Prix: ");
                    scanf("%f", &prix);
                    heada = ajouterElement(heada, nom, prix);
                    printf("Plat ajoute avec succes !\n");
                }
                else if (ch == 2) {
                    view(heada);
                    int id;
                    printf("ID a supprimer: ");
                    scanf("%d", &id);
                    heada = supprimer(heada, id);
                    // Reordonner les IDs apres suppression
                    reordonnerIDs(heada);
                    printf("IDs reordonnes !\n");
                    view(heada);
                }
                else if (ch == 3) view(heada);
                else if (ch == 4) {
                    view(heada);
                    int id;
                    printf("ID a modifier: ");
                    scanf("%d", &id);
                    modifier(trouver(heada, id));
                }
                else if (ch == 5)
                    printf("Total des ventes: %.2f DH\n", totalVentes);
                else if (ch == 6)
                    platPlusAchete();
                else if (ch == 7) {
                    printf("Deconnexion...\n");
                    break;
                }
            }
        }

        // ===== CLIENT : acces direct sans identification =====
        else if (choix == 2) {
            int ch;
            while (1) {
                printf("\n   MENU CLIENT   \n");
                printf("1.Commander\n2.Voir commande\n3.Supprimer article\n4.Total\n5.Payer\n6.Deconnexion\nChoix: ");
                scanf("%d", &ch);

                // ===== NOUVEAU : Commander plusieurs IDs =====
                if (ch == 1) {
                    if (!heada) {
                        printf("Aucun plat disponible !\n");
                    } else {
                        view(heada);
                        printf("\nEntrez les IDs des plats (0 pour terminer):\n");
                        int id;
                        int nb = 0;
                        while (1) {
                            printf("ID: ");
                            scanf("%d", &id);
                            if (id == 0) break;

                            struct node* p = trouver(heada, id);
                            if (p) {
                                headc = ajouterCommande(headc, p->id, p->nomPlat, p->prix);
                                p->quantite++;
                                nb++;
                                printf("  >> \"%s\" ajoute a la commande (%.2f DH)\n", p->nomPlat, p->prix);
                            } else {
                                printf("  !! ID %d invalide, ignoré.\n", id);
                            }
                        }
                        printf("%d article(s) ajoute(s). Total actuel: %.2f DH\n", nb, calculerTotal());
                    }
                }
                else if (ch == 2) view(headc);
                else if (ch == 3) {
                    view(headc);
                    int id;
                    printf("ID a supprimer de la commande: ");
                    scanf("%d", &id);

                    struct node* p = trouver(heada, id);
                    if (p && p->quantite > 0) p->quantite--;

                    headc = supprimer(headc, id);
                }
                else if (ch == 4)
                    printf("Total a payer: %.2f DH\n", calculerTotal());
                else if (ch == 5) {
                    float t = calculerTotal();
                    if (t == 0) {
                        printf("Votre commande est vide !\n");
                    } else {
                        totalVentes += t;
                        printf("Paiement effectue: %.2f DH\nMerci et a bientot !\n", t);
                        headc = NULL;
                    }
                }
                else if (ch == 6) {
                    printf("Deconnexion...\n");
                    break;
                }
            }
        }
    }

    printf("\nAu revoir !\n");
    return 0;
}
