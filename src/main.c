/******************************************************************************/
/* MAIN.c                                                                     */
/******************************************************************************/
#include "./main.h"

Partie partie; //partie actuel initialisé dans le main
Pacman pacman; //structure pacman initialisé dans la fonction initialiser_pacman
Fantome fantomes[NBFANTOMES]; //tableau contenant toute les structures fantome
Noeud ** noeuds; //tableau de noeud utilisé par les fonction de pathfinding
int ** cases; //tableau de cases utilisé par les fonction de pathfinding
char * niveaux[NBNIVEAU] = {"official", "niveau2", "niveau3"}; //tableau contenant les différents niveau
int niveau = 0; //niveau actuel
int score_total = 0; //score total
int temps_total = 0; //temps total

/******************************************************************************/
/* MAIN                                                                       */
/******************************************************************************/
int main(){
	
    Partie  p;      // la structure contenant les données d'une partie
    int i,j;

    printf("Chargement du plan...\n");
    
    char chemin_niveau[30]; //definir un tableau de caracteres capable de contenir le chemin du niveau
	sprintf(chemin_niveau, "data/%s.txt", niveaux[niveau]); //remplie chemin_niveau par le chemin d'acces du niveau
    p = charge_plan(chemin_niveau);
    niveau ++; //change la variable niveau pour le prochain niveau
    
    /* Si problème lors du chargement du plan...                                  */
    if(p.plateau == NULL)
        return 1;

#if DEBUG==1 //Ceci est un drapeau à activer/désactiver dans main.h
    /* Affichage du plan lu                                                       */
    printf("Affichage du plan...\n");
    for(i=0;i!=p.L;i++)
        {
        for(j=0;j!=p.C;j++)
            printf("%c",p.plateau[i][j]);
        printf("\n");
        }
#endif

	partie = p; //initialise partie
	initialiser_partie();
	
    return 0;
    }
    
void initialiser_partie(){
	partie.timer = 0; //initialise le timer a 0
	partie.score = 0; //initialise le score a 0
	
	initialiser_pacman(); //lance la fonction
	initialiser_fantomes(); //initialise les fantomes
	initialiser_path_finding(); //initialise le path finding
	initialiser_bonus(); //initialise les bonus
	
	ouvrir_fenetre(WIDTH, HEIGHT); //ouvre la fenetre
	boucle_de_jeu(); //lance la boucle principal du jeu
}

void initialiser_pacman(){
	pacman.pos = partie.pacman; //definie les coordonnées de pacman
	pacman.vecteur = (Pos){0, 0}; //definie le vecteur de départ de pacman
	pacman.vecteur_suivant = (Pos){0, 0}; //definie le vecteur suivant de départ de pacman
	pacman.vie = NBVIE; //definie le nombre de vie de pacman
	
	for(int ligne = 0; ligne < partie.L; ligne++){
		for(int colonne = 0; colonne < partie.C; colonne++){
			char caractere = partie.plateau[ligne][colonne];
			if(caractere == 'P') //si le carractere est un 'P'
				pacman.spawn = (Pos){ligne, colonne}; //definie le point de réapparition de pacman
		}
	}
}

void initialiser_bonus(){
	
	/* Allocation du tableau des bonus */
	partie.bonus = (int **) malloc(partie.L * sizeof(int *));
	if(partie.bonus == NULL){
		printf("Allocation dynamique impossible\n");
		exit(0);
	}
	for(int l = 0; l!=partie.L;l++){
		partie.bonus[l] = (int *) malloc(partie.C * sizeof(int));
        if(partie.bonus[l] == NULL){
            printf("Allocation dynamique impossible\n");
            exit(0);
		}
	}
	
	for(int ligne = 0; ligne < partie.L; ligne++){
		for(int colonne = 0; colonne < partie.C; colonne++){
			char caractere = partie.plateau[ligne][colonne];
			if(caractere == 'B')
				partie.bonus[ligne][colonne] = 1;
			else 
				partie.bonus[ligne][colonne] = 0;
		}
	}
}

void initialiser_path_finding(){
	
/* Allocation du tableau des noeuds sur les lignes */
	noeuds = (Noeud **) malloc(partie.L * sizeof(Noeud *));
    if(noeuds == NULL){
        printf("Allocation dynamique impossible\n");
        exit(0);
        }
/* Allocation du tableau des cases sur les lignes */
	cases = (int **) malloc(partie.L * sizeof(int *));
	if(cases == NULL){
        printf("Allocation dynamique impossible\n");
        exit(0);
        }
      
/* Allocation des tableaux sur les colonnes */
    for(int l=0;l!=partie.L;l++){
		
        noeuds[l] = (Noeud *) malloc(partie.C * sizeof(Noeud));
        if(noeuds[l] == NULL){
            printf("Allocation dynamique impossible\n");
            exit(0);
            }
        
        cases[l] = (int *) malloc(partie.C * sizeof(int));
        if(cases[l] == NULL){
            printf("Allocation dynamique impossible\n");
            exit(0);
            }
        
		}
}

void initialiser_fantomes(){
	
	for(int i = 0; i < NBFANTOMES; i++){
		fantomes[i] = (Fantome){partie.fantomes[i], partie.fantomes[i], 0, 0, 1, i*COOLDOWN*FPS}; //definie les fantomes avec un delai en fonction de la position du fantomes dans le tableau
	}
}
 
/******************************************************************************/
/* AFFICHAGE DANS LA FENETRE DU NIVEAU                                        */
/******************************************************************************/
void afficher_niveau(){	
	
	int ligne, colonne;
	Pos position_plateau = {HEIGHT/2-(partie.L*TAILLE)/2, WIDTH/4-(partie.C*TAILLE)/2}; //pos ayant une certaine marge sur la fenetre
	
	dessiner_rectangle((Point){0, 0}, WIDTH, HEIGHT, black); //dessine un carré noir pour que les éléments graphique ne se superpose pas
	
	//afficher le niveau
	for(ligne = 0; ligne < partie.L; ligne++){
		for(colonne = 0; colonne < partie.C; colonne++){
			
			char caractere = partie.plateau[ligne][colonne];
			
			//dessiner les murs
			if(caractere == '*'){
				afficher_image(dessiner_mur((Pos){ligne, colonne}), (Point){position_plateau.c + colonne*TAILLE, position_plateau.l + ligne*TAILLE});
			} 
			
			//dessiner les bonus
			if(partie.bonus[ligne][colonne] == 1){ //si il y a un bonus a cette position
				dessiner_disque((Point){position_plateau.c + (colonne*TAILLE)+(TAILLE/2), position_plateau.l + (ligne*TAILLE)+(TAILLE/2)}, TAILLE/2-4, blanc); 
			}
			
			//dessiner les gommes
			if(partie.gomme[ligne][colonne] == 1){ //si il y a une gomme a cette position
				Point pos = {position_plateau.c + (colonne*TAILLE)+(TAILLE/2)-(TAILLE_GOMME/2), position_plateau.l + (ligne*TAILLE)+(TAILLE/2)-(TAILLE_GOMME/2)};
				dessiner_rectangle(pos, TAILLE_GOMME, TAILLE_GOMME, blanc);
			}
		}
	}
	
	//dessiner pacman
	afficher_image(dessiner_pacman(), (Point){position_plateau.c + pacman.pos.c*TAILLE, position_plateau.l + pacman.pos.l*TAILLE});
	
	//dessiner les fantomes
	for(int i = 0; i < NBFANTOMES; i++){
		afficher_image(dessiner_fantome(i), (Point){position_plateau.c + fantomes[i].pos.c*TAILLE, position_plateau.l + fantomes[i].pos.l*TAILLE});
	}
	
	afficher_scoreboard(); //afficher le tableau des scores
	actualiser();
}

char* dessiner_fantome(int fantome){
	
	if(fantomes[fantome].vulnerable == 1){ //si le fantome est vulnerable
		return "./images/vulnerable.bmp"; //renvoie le chemin de l'image d'un fantome vulnerable
	}
	else if(fantome == 0){ //si le fantome est en position 0 dans le tableau fantomes[]
		return "./images/blinky.bmp"; //renvoie le chemin de l'image de blinky
	} else if(fantome == 1){ //si le fantome est en position 1 dans le tableau fantomes[]
		return "./images/pinky.bmp"; //renvoie le chemin de l'image de pinky
	} else if(fantome == 2){ //si le fantome est en position 2 dans le tableau fantomes[]
		return "./images/inky.bmp"; //renvoie le chemin de l'image de inky
	} else if(fantome == 3){ //si le fantome est en position 3 dans le tableau fantomes[]
		return "./images/clyde.bmp"; //renvoie le chemin de l'image de clyde
	} else {
		return "./images/blinky.bmp"; //si le programme était modifié pour rajouter d'autre fantomes, renvoyé par defaut l'image de blinky
	}
}

char* dessiner_pacman(){
	
	if(pacman.vecteur.c == -1){ //si pacman va vers la gauche
		return "./images/pacman_g.bmp"; //renvoie le chemin de l'image de pacman qui va vers la gauche
	} else if(pacman.vecteur.l == -1){ //si pacman va vers le haut
		return "./images/pacman_h.bmp"; //renvoie le chemin de l'image de pacman qui va vers le haut
	} else if(pacman.vecteur.c == 1){ //si pacman va vers la droite
		return "./images/pacman_d.bmp"; //renvoie le chemin de l'image de pacman qui va vers la droite
	} else if(pacman.vecteur.l == 1){ //si pacman va vers le bas
		return "./images/pacman_b.bmp"; //renvoie le chemin de l'image de pacman qui va vers le bas
	} else { 
		return "./images/pacman_g.bmp"; //renvoie le chemin de l'image de pacman qui va vers la gauche par defaut
	}
}

char* dessiner_mur(Pos pos){
	
	//LES MURS
	if(tile_code(pos).gauche == 1 && tile_code(pos).haut == 0 && tile_code(pos).droite == 1 && tile_code(pos).bas == 0) //1010
		return "./images/tiles/tile_1010.bmp";
	else if(tile_code(pos).gauche == 0 && tile_code(pos).haut == 1 && tile_code(pos).droite == 0 && tile_code(pos).bas == 1) //0101
		return "./images/tiles/tile_0101.bmp";
		
	//LES BORDS
	else if(tile_code(pos).gauche == 1 && tile_code(pos).haut == 0 && tile_code(pos).droite == 0 && tile_code(pos).bas == 0) //1000
		return "./images/tiles/tile_1000.bmp";
	else if(tile_code(pos).gauche == 0 && tile_code(pos).haut == 1 && tile_code(pos).droite == 0 && tile_code(pos).bas == 0) //0100
		return "./images/tiles/tile_0100.bmp";
	else if(tile_code(pos).gauche == 0 && tile_code(pos).haut == 0 && tile_code(pos).droite == 1 && tile_code(pos).bas == 0) //0010
		return "./images/tiles/tile_0010.bmp";
	else if(tile_code(pos).gauche == 0 && tile_code(pos).haut == 0 && tile_code(pos).droite == 0 && tile_code(pos).bas == 1) //0001
		return "./images/tiles/tile_0001.bmp";
		
	//LES COINS
	else if(tile_code(pos).gauche == 1 && tile_code(pos).haut == 1 && tile_code(pos).droite == 0 && tile_code(pos).bas == 0) //1100
		return "./images/tiles/tile_1100.bmp";
	else if(tile_code(pos).gauche == 0 && tile_code(pos).haut == 1 && tile_code(pos).droite == 1 && tile_code(pos).bas == 0) //0110
		return "./images/tiles/tile_0110.bmp";
	else if(tile_code(pos).gauche == 0 && tile_code(pos).haut == 0 && tile_code(pos).droite == 1 && tile_code(pos).bas == 1) //0011
		return "./images/tiles/tile_0011.bmp";
	else if(tile_code(pos).gauche == 1 && tile_code(pos).haut == 0 && tile_code(pos).droite == 0 && tile_code(pos).bas == 1) //1001
		return "./images/tiles/tile_1001.bmp";	
		
	//CROISEMENT
	else if(tile_code(pos).gauche == 1 && tile_code(pos).haut == 1 && tile_code(pos).droite == 1 && tile_code(pos).bas == 0) //1110
		return "./images/tiles/tile_1110.bmp";
	else if(tile_code(pos).gauche == 0 && tile_code(pos).haut == 1 && tile_code(pos).droite == 1 && tile_code(pos).bas == 1) //0111
		return "./images/tiles/tile_0111.bmp";
	else if(tile_code(pos).gauche == 1 && tile_code(pos).haut == 0 && tile_code(pos).droite == 1 && tile_code(pos).bas == 1) //1011
		return "./images/tiles/tile_1011.bmp";
	else if(tile_code(pos).gauche == 1 && tile_code(pos).haut == 1 && tile_code(pos).droite == 0 && tile_code(pos).bas == 1) //1101
		return "./images/tiles/tile_1101.bmp";
		
	//CENTRE
	else 
		return "./images/tiles/tile_1111.bmp"; //1111
}

Tile tile_code(Pos pos){
	Tile tile = {1, 1, 1, 1};
	
	if(pos.c-1 < 0 || partie.plateau[pos.l][pos.c-1] != '*') //si il n'y a pas de mur a gauche
		tile.gauche = 0; 
	if(pos.l-1 < 0 || partie.plateau[pos.l-1][pos.c] != '*') //si il n'y a pas de mur en haut
		tile.haut = 0;
	if(pos.c+1 > partie.C-1 || partie.plateau[pos.l][pos.c+1] != '*') //si il n'y a pas de mur a droite
		tile.droite = 0;
	if(pos.l+1 > partie.L-1 || partie.plateau[pos.l+1][pos.c] != '*') //si il n'y a pas de mur en bas
		tile.bas = 0;
		
	return tile; //retourne la tuile
}

void boucle_de_jeu(){
	
	demarage(3); //lance un decompte de 3 secondes
	
	while(1){
		entrer_clavier(); //vérifie les entrées du clavier
		deplacer_pacman(); //déplace pacman
		impact(); //gère les collisions entre pacman et les fantomes
		deplacer_fantomes(); //déplace les fantomes
		impact(); //gère les collisions entre pacman et les fantomes
		detection_win(); //vérifie si le joueur a terminé le niveau
		afficher_niveau(); //affiche le niveau
		attente(1000/FPS); //laisse un delai
		partie.timer ++; //augmente le timer
	}
}

void demarage(int temps){
	
	afficher_niveau(); //affiche le niveau
	
	for(int i = 0; i < temps; i++){
		char text_debut[30]; //definir un tableau de caracteres capable de contenir le compte à rebours
		sprintf(text_debut, "Debut dans %d", temps-i); //écrit dans le tableau le text du compte a rebours
		afficher_texte(text_debut, 30, (Point){WIDTH/4-130, HEIGHT/2-partie.L*TAILLE/2 - 50}, blanc); //affichage du compte à rebours
		actualiser(); //actualise
		attente(1000); //attend 1 seconde
		afficher_niveau(); //affiche le niveau
	}
	actualiser(); //actualise
}

/******************************************************************************/
/* Lis les entrer du clavier                                                  */
/******************************************************************************/
void entrer_clavier(){
		
	traiter_evenements(); //traiter les entrer du clavier
	if(touche_a_ete_pressee(SDLK_UP)){ //si la fleche du haut a été pressé
		pacman.vecteur_suivant = (Pos){-1, 0};
	} else if(touche_a_ete_pressee(SDLK_DOWN)){ //si la fleche du bas a été pressé
		pacman.vecteur_suivant = (Pos){1, 0};
	} else if(touche_a_ete_pressee(SDLK_LEFT)){ //si la fleche de gauche a été pressé
		pacman.vecteur_suivant = (Pos){0, -1};
	} else if(touche_a_ete_pressee(SDLK_RIGHT)){ //si la fleche de droite a été pressé
		pacman.vecteur_suivant = (Pos){0, 1};
	}
	reinitialiser_evenements(); //reinitialiser les entrer du clavier
}

/******************************************************************************/
/* Gere le deplacement de pacman                                              */
/******************************************************************************/
void deplacer_pacman(){
	
	if(!collision(pacman.pos, pacman.vecteur_suivant)){ //si prochaine direction de pacman est possible
		pacman.vecteur = pacman.vecteur_suivant; //le vecteur de pacman change en la direction entré a l'avance par le joueur
	}
	if(teleportation_tunnel() != 1 && !collision(pacman.pos, pacman.vecteur)){ //si il n'y a pas eu de téléportation dans un tunnel et qu'il n'y a pas de collision si pacman avance
		
		pacman.pos.c += pacman.vecteur.c; //ajouter le vecteur a la position de pacman sur les colonnes 	
		pacman.pos.l += pacman.vecteur.l; //ajouter le vecteur a la position de pacman sur les lignes 
		
		manger_gomme(); //verification du contact avec un bonus
		manger_bonus(); //verification du contact avec une gomme
	}
}

void manger_gomme(){
	
	if(partie.gomme[pacman.pos.l][pacman.pos.c] == 1){ //si il y a une gomme a la position de pacman
		partie.score += 10; //ajoute 10 points au score
		partie.gomme[pacman.pos.l][pacman.pos.c] = 0; //suprimmer la gomme
	}
}

void manger_bonus(){
	
	if(partie.bonus[pacman.pos.l][pacman.pos.c] == 1){ //si il y a un bonus a la position de pacman
		partie.bonus[pacman.pos.l][pacman.pos.c] = 0; //enleve le bonus
		for(int i = 0; i < NBFANTOMES; i++){
			fantomes[i].vulnerable = 1; //rendre les fantomes vulnerables
			fantomes[i].temps_vulnerable = partie.timer + TEMPS_VULNERABLE*FPS; //Definir le temps de vulnerabilité des fantomes a 5 secondes
		}
	}
}

void deplacer_fantomes(){
	for(int i = 0; i < NBFANTOMES; i++){	
		
		//VERIFIER QUE L'EFFET DE VULNERABILITE DES FANTOMES
		if(partie.timer >= fantomes[i].temps_vulnerable){ //si le temps de vulnerabilité des fantomes est depassé
			fantomes[i].vulnerable = 0; //enlever la vulnerabilité
		}
		
		if(partie.timer >= fantomes[i].temps_cooldown){ //si le temps d'attente du fantomes est dépassé
			fantomes[i].cooldown = 0; //supprimer l'attente
		}
	
		if(fantomes[i].cooldown == 1){ //si le fantomes est en attente
			//ne pas déplacer le fantome
		}
		
		else if(fantomes[i].vulnerable == 1){ //si le fantome est vulnerable
			fantomes[i].pos = path_finding(fantomes[i].pos, fantomes[i].spawn); //diriger le fantomes vers son point de réapparition
		}
		
		//Deplacement Blinky
		else if(i == 0){ 
			if(distance(fantomes[i].pos, pacman.pos) > 1){ //si la distance entre pacman et blinky est supérieur a 1
				fantomes[i].pos = path_finding(fantomes[i].pos, (Pos) {pacman.pos.l-pacman.vecteur.l, pacman.pos.c-pacman.vecteur.c}); //deplacer blinky vers la case derriere pacman
			} else {
				fantomes[i].pos = path_finding(fantomes[i].pos, pacman.pos); //deplacer blinky vers pacman
			}
		}
		
		//Deplacement Pinky
		else if(i == 1){
			//si il y a un mur une cases avant pacman
			if(!(pacman.pos.l+pacman.vecteur.l >= partie.L || pacman.pos.l+pacman.vecteur.l < 0 || pacman.pos.c+pacman.vecteur.c >= partie.C || pacman.pos.c+pacman.vecteur.c < 0 ||
				partie.plateau[pacman.pos.l+pacman.vecteur.l][pacman.pos.c+pacman.vecteur.c] == '*' || distance(fantomes[i].pos, pacman.pos) <= 2)){
				
				//si il y a un mur 2 cases avant pacman
				if(pacman.pos.l+pacman.vecteur.l*2 >= partie.L || pacman.pos.l+pacman.vecteur.l*2 < 0 || pacman.pos.c+pacman.vecteur.c*2 >= partie.C || pacman.pos.c+pacman.vecteur.c*2 < 0 ||
					partie.plateau[pacman.pos.l+pacman.vecteur.l*2][pacman.pos.c+pacman.vecteur.c*2] == '*' || distance(fantomes[i].pos, pacman.pos) <= 2){
					
					fantomes[i].pos = path_finding(fantomes[i].pos, (Pos) {pacman.pos.l+pacman.vecteur.l, pacman.pos.c+pacman.vecteur.c}); //deplacer pinky vers la cases devant pacman
				} else {					
					fantomes[i].pos = path_finding(fantomes[i].pos, (Pos) {pacman.pos.l+pacman.vecteur.l*2, pacman.pos.c+pacman.vecteur.c*2}); //pinky se deplace vers 2 cases  avant pacman
				}				
				
			} else 
				fantomes[i].pos = path_finding(fantomes[i].pos, pacman.pos); //deplacer pinky vers pacman
		} 
		
		//Deplacement Clyde
		else if(i == 3){
			int rayon = 1;
			if(distance(fantomes[i].pos, pacman.pos) <= 8){ //si la distance entre pacman et clyde est inférieur ou egal a 8
				int fin = 0;
				while(fin == 0){ //tant que clyde n'a pas trouver de chemin
					if(fantomes[i].pos.l + rayon >= partie.L || fantomes[i].pos.c - rayon < 0){ //si il n'y a pas chemin
						fin = 1; //mettre fin a la cherche d'une case en bas a gauche
						fantomes[i].pos = path_finding(fantomes[i].pos, pacman.pos); //deplacer clyde vers pacman
					} else if(partie.plateau[fantomes[i].pos.l + rayon][fantomes[i].pos.c - rayon] != '*'){ //si il n'y a pas de mur a une case en bas a gauche
						fantomes[i].pos = path_finding(fantomes[i].pos, (Pos){fantomes[i].pos.l + rayon, fantomes[i].pos.c - rayon}); //deplacer clyde vers une case en bas a gauche
						fin = 1; //mettre fin a la cherche d'une case en bas a gauche
					} else {
						rayon ++; //sinon augmenter le rayon de recherche de 1
					}
				}
			} else {
				fantomes[i].pos = path_finding(fantomes[i].pos, pacman.pos); //deplacer clyde vers pacman
			}
		}
		
		else {
			fantomes[i].pos = path_finding(fantomes[i].pos, pacman.pos); //deplacer inky vers pacman
		}
	}
}

void impact(){
	
	for(int i = 0; i < NBFANTOMES; i++){
		if(fantomes[i].pos.l == pacman.pos.l && fantomes[i].pos.c == pacman.pos.c){ //si pacman est en collision avec un fatomes
			if(fantomes[i].vulnerable == 1){ //si le fantome est vulnérable
				fantomes[i].pos = fantomes[i].spawn; //téléporter le fantomes a son point de réapparition
				fantomes[i].vulnerable = 0;
				partie.score += 200; //ajouter 200 points de score lorsque pacman mange un fantome
			} else {
				kill_pacman(fantomes[i]);
			}
		}
	}	
}

void kill_pacman(){
	if(pacman.vie <= 1){ //si pacman n'a plus de vie
		game_over();
	} else {
		if(GODMODE != 1){ //si le god mode est activé
			pacman.vie --; //enlever une vie
			pacman.pos = pacman.spawn;
			pacman.vecteur = (Pos){0, 0};
			pacman.vecteur_suivant = (Pos){0, 0};
		}
		for(int i = 0; i < NBFANTOMES; i++){
			fantomes[i].pos = fantomes[i].spawn; //téléporter le fantomes a son point de réapparition
			fantomes[i].cooldown = 1; //activer le delai de sorti des fantomes
			fantomes[i].temps_cooldown = partie.timer+i*COOLDOWN*FPS; //mettre un delai en fonctionde la position du fantomes dans le tableau
			fantomes[i].vulnerable = 0; //remettre les fantomes invulnerable
		}
	}
}

void game_over(){
	
	dessiner_rectangle((Point){0, 0}, WIDTH, HEIGHT, noir); //afficher un ecran noir
	afficher_texte("Game Over", 40, (Point){WIDTH/2-150, HEIGHT/2-20}, blanc); //afficher le game over
	actualiser();
	attente(1000*5); //attendre 5 secondes
	fermer_fenetre();
}

void detection_win(){
	
	for(int ligne = 0; ligne < partie.L; ligne++){
		for(int colonne = 0; colonne < partie.C; colonne++){
			if(partie.gomme[ligne][colonne] == 1){ //si il y a encore au moins une gomme
				return; //ne pas effectuer le reste de la fonction
			}
		}
	}
	
	temps_total += partie.timer; //ajouter le temps du niveau au temps total
	score_total += partie.score; //ajouter le score du niveau au score total
	afficher_score(); //afficher le score
	if(niveau < NBNIVEAU){ //si ce n'est pas le dernier niveau
		main(); //lancer le prochain niveau
	} else {
		afficher_score_final(); //afficher le score total
	}
}

void afficher_score(){
	
	dessiner_rectangle((Point){0, 0}, WIDTH, HEIGHT, noir); //afficher un ecran noir
	
	char text_win[30]; //definir un tableau de caracteres capable de contenir le message a afficher
	sprintf(text_win, "Vous avez reussi le niveau %i", niveau); //ecrit dans le tableau le text du score
	afficher_texte(text_win, 30, (Point){WIDTH/2-260, HEIGHT/4}, blanc); //affichage du score
		
	char text_score[30]; //definir un tableau de caracteres capable de contenir le score a afficher
	sprintf(text_score, "Score : %i", partie.score); //ecrit dans le tableau le text du score
	afficher_texte(text_score, 30, (Point){WIDTH/2-200, HEIGHT/4+150}, blanc); //affichage du score
	
	char text_vie[30]; //definir un tableau de caracteres capable de contenir le nombre de vie a afficher
	sprintf(text_vie, "vies restantes : %i", pacman.vie); //ecrit dans le tableau le text du nombre vie
	afficher_texte(text_vie, 30, (Point){WIDTH/2-200, HEIGHT/4+200}, blanc); //affichage du snombre de vie restante
	actualiser();
	attente(5*1000); //delay de 5 secondes
}

void afficher_score_final(){
	
	dessiner_rectangle((Point){0, 0}, WIDTH, HEIGHT, noir); //afficher un ecran noir
	
	char text_win[50] = "Vous avez reussi tous les niveaux"; //definir un tableau de caracteres capable de contenir le message a afficher
	afficher_texte(text_win, 30, (Point){WIDTH/2-270, HEIGHT/4}, blanc); //affichage du score
		
	char text_score[30]; //definir un tableau de caracteres capable de contenir le score a afficher
	sprintf(text_score, "Score total de %i,", score_total); //ecrit dans le tableau le text du score
	afficher_texte(text_score, 30, (Point){WIDTH/2-210, HEIGHT/4+150}, blanc); //affichage du score
	
	char text_temps[30]; //definir un tableau de caracteres capable de contenir le score a afficher
	sprintf(text_temps, "realise en %i secondes", temps_total/FPS); //ecrit dans le tableau le text du score
	afficher_texte(text_temps, 30, (Point){WIDTH/2-220, HEIGHT/4+200}, blanc); //affichage du score
	actualiser();
	attente(10*1000); //delai de 10 secondes
	fermer_fenetre();
}

/******************************************************************************/
/* Gere les collisions                                                        */
/******************************************************************************/
int collision(Pos origine, Pos vecteur){
	if(origine.l + vecteur.l>=partie.L || origine.l + vecteur.l<0 || origine.c + vecteur.c>=partie.C ||origine.c + vecteur.c<0) //si pacman s'apprète a sortir du plateau
		return 1; //détecter un collision
	return partie.plateau[origine.l + vecteur.l][origine.c + vecteur.c] == '*'; //retourner si il y a une collision (1 si oui, 0 si non)
}

/******************************************************************************/
/* Gere la teleportation de pacman dans les tunnels                           */
/******************************************************************************/
int teleportation_tunnel(){
	
	if(pacman.pos.l + pacman.vecteur.l > partie.L -1){ //si pacman s'apprète à sortir en bas du plateau
		pacman.pos.l = 0; //téléporter en haut
		return 1;
	} else if(pacman.pos.l + pacman.vecteur.l < 0){  //si pacman s'apprète à sortir en haut du plateau
		pacman.pos.l = partie.L-1; //téléporter en bas
		return 1;
	} else if(pacman.pos.c + pacman.vecteur.c > partie.C -1){ //si pacman s'apprète à sortir à droite du plateau
		pacman.pos.c = 0; //téléporter à gauche
		return 1;
	} else if(pacman.pos.c + pacman.vecteur.c < 0){ //si pacman s'apprète à sortir à gauche du plateau
		pacman.pos.c = partie.C-1; //téléporter à droite
		return 1; 
	}
	return 0;
}

void afficher_scoreboard(){
	
	char text_niveau[30]; //definir un tableau de caracteres capable de contenir le nom du niveau
	sprintf(text_niveau, "Niveau %i", niveau); //ecrit dans le tableau le text du niveau
	afficher_texte(text_niveau, 30, (Point){WIDTH/2+WIDTH/6, HEIGHT/8}, blanc); //affichage du niveau
	
	Point point = (Point){WIDTH/2+WIDTH/10, HEIGHT/3}; //point de referance pour l'affichage du scoreboard
	
	char text_score[30]; //definir un tableau de caracteres capable de contenir le score a afficher
	sprintf(text_score, "Score : %i", partie.score); //ecrit dans le tableau le text du score
	afficher_texte(text_score, 30, point, blanc); //affichage du score
	
	char text_timer[30]; //definir un tableau de caracteres capable de contenir le timer a afficher
	sprintf(text_timer, "Timer : %is", partie.timer/FPS); //ecrit dans le tableau le text du timer
	afficher_texte(text_timer, 30, (Point){point.x, point.y+50}, blanc); //affichage du timer
	
	char text_vie[30]; //definir un tableau de caracteres capable de contenir le nombre de vie a afficher 
	sprintf(text_vie, "Vie : %i", pacman.vie); //ecrit dans le tableau le text du nombre de vie
	afficher_texte(text_vie, 30, (Point){point.x, point.y+100}, blanc); //affichage du nombre de vie
}


/******************************************************************************/
/* La partie suivante est entierement consacré au pathfinding                 */
/******************************************************************************/
void initialiser_noeuds(){
	
	for(int ligne = 0; ligne < partie.L; ligne++){
		for(int colonne = 0; colonne < partie.C; colonne++){
			char caractere = partie.plateau[ligne][colonne];
			if(caractere != '*'){ //si il y a un mur
				cases[ligne][colonne] = 1; // stocker toute les cases accessibles par les fantomes
			} else {
				cases[ligne][colonne] = 0;
			}
			//créer un noeud ayant comme statut 0
			noeuds[ligne][colonne] = (Noeud){(Pos){ligne, colonne}, 0, 0, 0, (Pos){ligne, colonne}, 0};
		}
	}
}

Pos path_finding(Pos depart, Pos fin){
	
	if(distance(depart, fin) <= 1){ //si la distance est inferieur a 1
		return fin;
	}
	initialiser_noeuds(); //initialiser les noeuds
	
	Noeud start; //créer un noeud de départ
	start.pos = depart; //initialiser la position de ce noeud a la position de depart
	start.statut = 2; //mettre son statut a 2
	noeuds[start.pos.l][start.pos.c] = (Noeud)start; //l'ajouter dans le tableau des noeuds
	
	int find = 0; //variable étant a 0 tant que le chemin n'a pas été trouvé
	noeuds_a_proximiter(start, depart, fin); //chercher les noeuds a proximiter du noeud de départ
	
	while(find == 0){ //tant que le chemin n'a pas été trouvé
		Noeud noeud_actuel = meilleur_noeud(depart, fin); //récupérer le meilleur noeud
		if(noeud_actuel.statut == 0){ //Si il n'y a pas de chemin possible
			return depart; //retourner la position de départ
		} else {
			noeuds[noeud_actuel.pos.l][noeud_actuel.pos.c].statut = 2; //mettre le statut du noeud actuel
		}
		if(noeud_actuel.pos.l == fin.l && noeud_actuel.pos.c == fin.c){ //si le noeud actuel est arrivé au point d'arrivé
			find = 1; //chemin a été trouvé
			Noeud tracage = noeuds[fin.l][fin.c]; //noeud en position de l'arrivé
			while(tracage.pos.l != depart.l || tracage.pos.c != depart.c){ //tant que le noeud n'est pas a la position de départ
				tracage = noeuds[tracage.parent.l][tracage.parent.c]; //définir tracage a son parent
				if(tracage.parent.l == depart.l && tracage.parent.c == depart.c){ //si le parent de tracage est le point de depart
					return tracage.pos; //retourner le noeud tracage
				}
			}
		} else {
			noeuds_a_proximiter(noeud_actuel, depart, fin);	//chercher les noeuds a proximité du meilleur noeud	
		}
	}
	return depart;
}

void calculer_noeud(Noeud noeud, Pos depart, Pos fin){
	
	double g_cost = distance(noeud.pos, depart); //calcul la distance entre le noeud et le point de départ
	double h_cost = distance(noeud.pos, fin); //calcul la distance entre le noeud et le point d'arrivé
	double f_cost = (g_cost + h_cost); 
	
	//initialiser les valeurs dans le noeud du tableau
	noeuds[noeud.pos.l][noeud.pos.c].g_cost = g_cost; 
	noeuds[noeud.pos.l][noeud.pos.c].h_cost = h_cost;
	noeuds[noeud.pos.l][noeud.pos.c].f_cost = f_cost;
}

void noeuds_a_proximiter(Noeud parent, Pos depart, Pos fin){
		
	if(parent.pos.c -1 >= 0 && noeuds[parent.pos.l][parent.pos.c -1].statut != 2){ //si il y a un noeud a gauche et que son statut n'est pas 2 (évalué)
		Noeud noeud_cote = noeuds[parent.pos.l][parent.pos.c -1]; 
		calculer_noeud(noeud_cote, depart, fin); //calculer le noeud
		calculer_noeud(noeuds[noeud_cote.parent.l][noeud_cote.parent.c], depart, fin); //calculer son noeud parent
		noeud_cote = (Noeud)noeuds[parent.pos.l][parent.pos.c -1]; //redéfinir noeud_cote avec la version calculé du tableau
		
		//si son statut est a 0 (non évalué) et que le g_cost de son parent est supérieur
		if(noeud_cote.statut == 0 || noeuds[noeud_cote.parent.l][noeud_cote.parent.c].g_cost > parent.g_cost){ 
			noeuds[parent.pos.l][parent.pos.c -1].parent = parent.pos; //définir un nouveau parent
		}
		noeuds[parent.pos.l][parent.pos.c -1].statut = 1; //mettre le statut du noeud a gauche a 1 (en attente)
	}
	if(parent.pos.c +1 <= partie.C && noeuds[parent.pos.l][parent.pos.c +1].statut != 2){ //si il y a un noeud a droite et que son statut n'est pas 2 (évalué)
		Noeud noeud_cote = noeuds[parent.pos.l][parent.pos.c +1];
		calculer_noeud(noeud_cote, depart, fin); //calculer le noeud
		calculer_noeud(noeuds[noeud_cote.parent.l][noeud_cote.parent.c], depart, fin); //calculer son noeud parent
		noeud_cote = noeuds[parent.pos.l][parent.pos.c +1]; //redéfinir noeud_cote avec la version calculé du tableau
		
		//si son statut est a 0 (non évalué) et que le g_cost de son parent est supérieur
		if(noeud_cote.statut == 0 || noeuds[noeud_cote.parent.l][noeud_cote.parent.c].g_cost > parent.g_cost){
			noeuds[parent.pos.l][parent.pos.c +1].parent = parent.pos; //définir un nouveau parent
		}
		noeuds[parent.pos.l][parent.pos.c +1].statut = 1; //mettre le statut du noeud a droite a 1 (en attente)
	}
	if(parent.pos.l -1 >= 0 && noeuds[parent.pos.l -1][parent.pos.c].statut != 2){ //si il y a un noeud en haut et que son statut n'est pas 2 (évalué)
		Noeud noeud_cote = noeuds[parent.pos.l -1][parent.pos.c]; 
		calculer_noeud(noeud_cote, depart, fin); //calculer le noeud
		calculer_noeud(noeuds[noeud_cote.parent.l][noeud_cote.parent.c], depart, fin); //calculer son noeud parent
		noeud_cote = noeuds[parent.pos.l -1][parent.pos.c]; //redéfinir noeud_cote avec la version calculé du tableau
		
		//si son statut est a 0 (non évalué) et que le g_cost de son parent est supérieur
		if(noeud_cote.statut == 0 || noeuds[noeud_cote.parent.l][noeud_cote.parent.c].g_cost > parent.g_cost){
			noeuds[parent.pos.l -1][parent.pos.c].parent = parent.pos; //définir un nouveau parent
		}
		noeuds[parent.pos.l -1][parent.pos.c].statut = 1; //mettre le statut du noeud en haut a 1 (en attente)
	}
	if(parent.pos.l +1 <= partie.L && noeuds[parent.pos.l +1][parent.pos.c].statut != 2){ //si il y a un noeud en bas et que son statut n'est pas 2 (évalué)
		Noeud noeud_cote = noeuds[parent.pos.l +1][parent.pos.c];
		calculer_noeud(noeud_cote, depart, fin); //calculer le noeud
		calculer_noeud(noeuds[noeud_cote.parent.l][noeud_cote.parent.c], depart, fin); //calculer son noeud parent
		noeud_cote = noeuds[parent.pos.l +1][parent.pos.c]; //redéfinir noeud_cote avec la version calculé du tableau
		
		//si son statut est a 0 (non évalué) et que le g_cost de son parent est supérieur
		if(noeud_cote.statut == 0 || noeuds[noeud_cote.parent.l][noeud_cote.parent.c].g_cost > parent.g_cost){
			noeuds[parent.pos.l +1][parent.pos.c].parent = parent.pos; //définir un nouveau parent
		}
		noeuds[parent.pos.l +1][parent.pos.c].statut = 1; //mettre le statut du noeud en bas a 1 (en attente)
	}
}

Noeud meilleur_noeud(Pos depart, Pos fin){
	
	Noeud meilleur_noeud;
	meilleur_noeud.statut = 0; //mettre son statut a 0 (non évalué)
	
	for(int ligne = 0; ligne < partie.L; ligne++){
		for(int colonne = 0; colonne < partie.C; colonne++){
			
			if(noeuds[ligne][colonne].statut == 1 && cases[ligne][colonne] == 1){ //verifier que le noeud est en attente
				
				Noeud noeud_actuel = noeuds[ligne][colonne];
				
				/*si le meilleur n'est pas évalué  
				* ou que le meilleur a un statut en attente et que le noeud actuel a un f_cost inferieur a celui du meilleur noeud
				* ou que le meilleur a un statut en attente et que le noeud actuel a un f_cost égal a celui du meilleur noeud mais avec un plus petit h_cost*/
				if(meilleur_noeud.statut == 0 || (meilleur_noeud.statut == 1 && noeud_actuel.f_cost < meilleur_noeud.f_cost) || 
					(meilleur_noeud.statut == 1 && meilleur_noeud.f_cost == noeud_actuel.f_cost && meilleur_noeud.h_cost > noeud_actuel.h_cost)){
						
					meilleur_noeud = noeud_actuel; //remplacer meilleur noeud par noeud actuel
				}
			}
		}
	}
	return meilleur_noeud; //retourner le meilleur noeud
}

//calcul d'une distance entre 2 pos
double distance(Pos pos1, Pos pos2){
	
	double distance_x, distance_y;
	double distance;
	
	if(pos1.c > pos2.c){
		distance_x = pos1.c-pos2.c;
	} else {
		distance_x = pos2.c-pos1.c;
	}
	
	if(pos1.l > pos2.l){
		distance_y = pos1.l-pos2.l;
	} else {
		distance_y = pos2.l-pos1.l;
	}
	
	return distance = sqrt(pow(distance_x, 2) + pow(distance_y, 2));
}
