/******************************************************************************/
/* MAIN.h                                                                     */
/******************************************************************************/
#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "./partie.h" // on a besoin de connaître la structure Partie
#include "../lib/libgraphique.h" //déclarationde la libgraphique

#define DEBUG 1

/******************************************************************************/
/* Definition des variables statique du jeu                                   */
/******************************************************************************/
#define WIDTH 1280 //largeur de la fenetre
#define HEIGHT 720 //hauteur de la fenetre
#define TAILLE 20 //taille des cases
#define FPS 5 //nombre de fps / vitesse du jeu
#define TAILLE_GOMME 4 //taille des gommes
#define NBVIE 3 //nombre de vie
#define TEMPS_VULNERABLE 8 //temps de vulnerabilite des fantomes pour un bonus
#define COOLDOWN 1 //temps d'attente des fantomes en seconde
#define GODMODE 0 //godmode / mode test
#define NBNIVEAU 3 //nombre de niveau

typedef struct pacman{
	Pos pos; // la position de Pacman dans le plateau
	Pos	vecteur; //les vecteurs de deplacement de pacman
	Pos vecteur_suivant; //le prochain vecteur de pacman lorsqu'il pourra aller dans cette direction
	int vie; //nombre de vie
	Pos spawn; //le spawn de pacman
	} Pacman;

typedef struct fantome{
	Pos pos; // la position du fantome dans le plateau
	Pos	spawn; //le spawn du fantome
	int vulnerable; //boolean qui définit si le fantome est sous l'effet d'une pacgommme
	int temps_vulnerable; //temps de vulnérabilité du fantome
	int cooldown; //si le fantome doit attendre
	int temps_cooldown; //temps avant que le fantome parte
	} Fantome;

typedef struct Noeud{
	Pos pos; //position du noeu
	double g_cost; //valeur du g_cost
	double h_cost; //valeur du h_cost
	double f_cost; //valeur du f_cost
	Pos parent; //position du noeu parent
	int statut; //definie le statut du noeud : 0=non evalué, 1=open_list(en attente), 2=close_list(évalué)
	} Noeud;
	
typedef struct Tile{
	int gauche; //tuile a gauche
	int haut; //tuile en haut
	int droite; //tuile a droite
	int bas; //tuile en bas
	} Tile;
/******************************************************************************/
/* Declaration de toutes les fonctions                                        */
/******************************************************************************/

char* dessiner_fantome(int fantome); //renvoie le chemin de l'image en fonction de son comportement personnel ou de sa vulnerabilité
char* dessiner_pacman(); //renvoie le chemin de l'image de pacman en fonction de sa direction
char* dessiner_mur(Pos pos); //renvoie le chemin de l'image d'un mur en fonction des mur adjacent
Tile tile_code(Pos pos); //renvoie une structure tile d'une position
void initialiser_partie(); //initialise la partie et les autres initialisation
void initialiser_pacman(); //initalise les differentes variable de pacman
void initialiser_fantomes(); //initalise les differents fantomes
void initialiser_path_finding(); //initialise les tableaux des noeuds et des cases necessaire au path finding
void initialiser_bonus(); //initialise les bonus dans un tableau
void afficher_niveau();//declaration de la fonction charger_niveau
void boucle_de_jeu(); //gere la boucle principal du jeu
void demarage(int temps); //ajoute un delay au demarage de la partie
void entrer_clavier(); //declaration de la fonction qui cerifie les entrer du clavier
void deplacer_pacman(); //declaration de la fonction qui deplace pacman
void manger_gomme(); //gere les gommes mangé par pacman
void manger_bonus(); //gere les bonus mangé par pacman
void deplacer_fantomes(); //gere le deplacement des differents fantomes
void impact(); //verifie les impact entre pacman et les fantomes
void kill_pacman(); //fonction qui gère la mort de pacman
void game_over(); //termine le jeu
void detection_win(); //verifie la fin du niveau
void afficher_score(); //affiche le score de fin de niveau
void afficher_score_final(); //affiche le score total de tous les niveaux
int collision(Pos origine, Pos vecteur); //declaration de la fonction verifiant les collisions
int teleportation_tunnel(); //declaration de la fonction de teleportation dans les tunnels
void afficher_scoreboard(); //afficher le tableau des scores

//fonction lié au path finding
Pos path_finding(Pos depart, Pos fin); //cacule selon l'algorithme A* le chemin le plus court entre 2 position
void initialiser_noeuds(); //initialise les noeuds
void calculer_noeud(Noeud noeud, Pos depart, Pos fin); //calcul le g_cost, h_cost, f_cost du noeud
void noeuds_a_proximiter(Noeud parent, Pos depart, Pos fin); //défini les noeuds a proximité en attente
Noeud meilleur_noeud(Pos depart, Pos fin); //renvoie le meilleur noeud
double distance(Pos pos1, Pos pos2); //renvoie un float de la valeur de la distance entre les deux point

#endif
