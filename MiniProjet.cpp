#include<Grapic.h>
#include <iostream>
#include <unistd.h>
#include <math.h>
#include <time.h>

using namespace grapic;
using namespace std;



// Les différentes constantes qui permettent de régler la carte:

const float DIMW = 650 ;          // Dimension de la fenetre
const int MAX_TAB_SIZE = 100 ;    // Taille max du tableau
const float WIDTH_SIZE = 80 ;     // Nombre cases en largeur
const float HEIGHT_SIZE = 80 ;    // Nombre cases en hauteur
const int interval = 1000000;     // Interval entre chaque update
const int taille_ligne = 50;
const int taille_zone = 4;



struct Position
{
    int x, y ;
};

Position make_pos(int x, int y)
{
    Position p;
    p.x = x;
    p.y = y;
    return p;
}

enum TypeCase
{
    ARBRE, FEU, CENDRE, VIDE, EAU      // Les cinq etat que peuvent prendre une case
};

enum EtatJeu
{
    MENU, OBSERVATEUR, JOUEUR       // Les 3 etats de jeu
};

struct Cellule
{
    Position pos ;
    TypeCase type ;
};


//Structure carte pour la zone de simulation :
struct Carte
{
    Cellule tab[MAX_TAB_SIZE][MAX_TAB_SIZE];
	int dx, dy;
	EtatJeu etat;
};

int modulo(float x, float y)
{
    float mod = x;
    int cnt = 0 ;
    while (mod >= y)
    {
       mod = mod - y;
       cnt += 1;
    }
    return cnt;
}
//Procédure qui permet de créer une zone d'eau en fonction de la taille choisi
void ZoneEau(Carte& c, int x, int y)
{
    for (int i = -taille_zone/2 ; i < (int)((taille_zone/2.f)+0.5f) ; i++)
    {
        if (y+i < c.dy && y+i >= 0)
        {
            for (int j = -taille_zone/2 ; j < (int)((taille_zone/2.f)+0.5f) ; j++)
            {
                if (x+j < c.dx && x+j >= 0)
                    c.tab[y+i][x+j].type = EAU ;
            }
        }
    }
}

// Initialise la Carte aleatoirement :
void init(Carte &c, int &Nb_start)
{
    c.dx = WIDTH_SIZE ;
    c.dy = HEIGHT_SIZE ;
    c.etat = MENU;
    int  i, j ;
    int random, seuil;
    int random_x_eau, random_y_eau;
    int nb_eau = 0;
    seuil = (rand()%41)+40;
    cout<<"seuil " <<seuil<<endl;
    for (i = 0; i < c.dx;i++)   // Doubles boucles qui parcourt toute la carte pour générer une foret aléatoirement
    {
        for (j = 0; j < c.dy; j++)
        {
            c.tab[i][j].pos.x = j ;
            c.tab[i][j].pos.y = i ;
            random = irand(0, 100) ;
            if (random < seuil )
            {
                c.tab[i][j].type = ARBRE ;
                Nb_start++;
            }
            else
            {
                c.tab[i][j].type = VIDE ;
            }
        }
    }
    int MAX_ZONE_EAU;                                  // En fonction de la taille de la carte il y aura plus ou moins de zones d'eau
    if(WIDTH_SIZE >= 60 && HEIGHT_SIZE >= 60)
        MAX_ZONE_EAU = 3;
    else if (WIDTH_SIZE >= 20 && HEIGHT_SIZE >= 20)
        MAX_ZONE_EAU = 2;
    else
        MAX_ZONE_EAU = 1;
    for (i = 0; i < MAX_ZONE_EAU; i++)                       // Initialise les zones d'eau
    {
        random_x_eau = irand(0, WIDTH_SIZE-1);
        random_y_eau = irand(0, HEIGHT_SIZE-1);
        ZoneEau(c, random_x_eau, random_y_eau);
    }
    c.tab[irand (0, WIDTH_SIZE)][irand (0, HEIGHT_SIZE)].type = FEU ;
}

// Test si oui ou non la case à côté est en feu (renvoit TRUE ou FALSE)
bool VoisinEnFeu(Carte &c, int x, int y)
{
    int i;
    for (i = -1 ; i <= 1 ; i += 2)
    {
        if (x - i > 0 && x - i < c.dx)
        {
            if (c.tab[x-i][y].type == FEU)
            {
                return true ;
            }
        }
        if (y - i > 0 && y - i < c.dx)
        {
            if (c.tab[x][y-i].type == FEU)
            {
                return true;
            }
        }
    }
    return false ;
}

// Test si oui ou non la case à côté est de l'eau (renvoit TRUE ou FALSE)
bool VoisinEnEau(Carte &c, int x, int y)
{
    int i;
    for (i = -1; i<=1; i+=2)
    {
        if (x - i > 0 && x - i < c.dx)
        {
            if(c.tab[x-i][y].type == EAU)
            {
                return true;
            }
        }
        if (y - i > 0 && y - i < c.dx)
        {
            if(c.tab[x][y-i].type == EAU)
            {
                return true;
            }
        }
    }
    return false;
}

// Test si oui ou non il y a encore du feu sur la carte (renvoit TRUE ou FALSE)
bool FeuActif(Carte &c)
{
    int i,j;
    for (i = 0; i < c.dx;i++)
    {
        for (j = 0; j < c.dy; j++)
        {
            if (c.tab[i][j].type == FEU)
                return false;
        }
    }
    return true;
}

//Fonction qui compte le nombre d'arbres restant
int Nb_arbre(Carte c)
{
    int i,j;
    int compteur = 0;
    for (i = 0; i < c.dx;i++)                // Doubles boucles pour parcourir la carte et ainsi voir le nombre d'arbres qu'il y a
    {
        for (j = 0; j < c.dy; j++)
        {
            if (c.tab[i][j].type == ARBRE)
                compteur+=1;
        }

    }
    return compteur;
}
// Affiche la Carte :
void draw(Carte c, int Nb_start)
{
    int i, j;
    int compteur = 0;
    color(0, 0, 0);
    grid(0, taille_ligne, DIMW-1, DIMW-1, c.dx, c.dy);
    for (i = 0; i < c.dy;i++)                          // Affiche la carte, et les différentes couleurs des cases en fonction de leur type
    {
        for (j = 0; j < c.dx; j++)
        {
            if (c.tab[i][j].type == FEU)
                color(139, 0, 0);
            else if (c.tab[i][j].type == CENDRE)
                color(128, 128, 128);
            else if (c.tab[i][j].type == ARBRE)
                color(0, 128, 0);
            else if (c.tab[i][j].type == EAU)
                color(0,0,255);
            else
                color(255, 250, 250);
            rectangleFill(j*(DIMW/WIDTH_SIZE), taille_ligne+i*(DIMW/HEIGHT_SIZE), (j+1)*(DIMW/WIDTH_SIZE), taille_ligne+(i+1)*(DIMW/HEIGHT_SIZE));
        }
    }
    int a = (Nb_arbre(c));                                    //Toute cette partie sert à afficher les différentes informations.
    int Nb_brule = Nb_start - a;
    color(0,0,0);
    print (10, 25, "Le nombre d'arbres au depart : ");
    print(290,25,Nb_start);
    print(425,25, "Nombre d'arbres brules : ");
    print(590,3,Nb_brule);
    print(10,3,"Le nombre d'arbres restant est : ");
    if(a>= 0.75*Nb_start)          // En fonction du nombre d'arbres restants, cela va s'afficher d'une certaine couleur
        color(50,205,50);
    else if (a>=0.5*Nb_start)
        color(255,215,140);
    else if (a>=0.25*Nb_start)
        color(255,140,0);
    else
        color(220,20,60);

    print(308,3,a);
    if(FeuActif(c)&& c.etat == JOUEUR)          // Vérifie s'il y a encore du feu, si ce n'est pas le cas affiche si le joueur a perdu ou gagner si il est dans le mode joueur
    {
        if (a<= 0.25*Nb_start)
        {
            color(0,0,0);
            print(300,300,"Perdu !");
            print(160,280, "Le nombre d'arbres restants est trop bas !");
        }
        else
        {
            color(0,0,0);
            print(300,300,"Gagne !");
        }
    }
}

// Initialise l'image du menu
void initImage(Image &im)
{
    im = image("data/foret.jpg");
}

// Affiche le menu
void drawMenu(Image im)
{
    image_draw(im,0,0,650,700);
    color(255,255,255);
    print(295,640,"Bienvenue !");
    print(210,610,"Deux modes sont disponibles:");
    print(18,580,"Observateur : aucune interaction n'est possible");
    print(18,560,"Joueur : possibilite de mettre le feu et selon le nombre d'arbres à la fin,");
    print(95,540,"vous serez perdants ou gagnants.");
    print(280, 500, "Bonne chance !");
    rectangle(250, 440, 450, 480);
    print (285, 445, "OBSERVATEUR");
    rectangle(250, 380, 450, 420);
    print (310, 385, "JOUEUR");

}

// Permet de faire les différentes action (choisir son mode de jeu et mettre du feu)
void action(Carte& c)
{
    int x, y;
    if(c.etat == JOUEUR)                      // Si c'est le mode joueur alors on peut déclencher un feu là ou l'on clique
    {
        while (isMousePressed(SDL_BUTTON_LEFT))
        {
            mousePos(x,y);
            Position mouse_pos = make_pos(x,y);
            if (c.tab[modulo((float)(mouse_pos.y-taille_ligne), (DIMW/HEIGHT_SIZE))][modulo((float)mouse_pos.x, (DIMW/WIDTH_SIZE))].type != EAU)
                c.tab[modulo((float)(mouse_pos.y-taille_ligne), (DIMW/HEIGHT_SIZE))][modulo((float)mouse_pos.x, (DIMW/WIDTH_SIZE))].type = FEU;
        }
    }
    else if(c.etat == MENU)
    {
        while (isMousePressed(SDL_BUTTON_LEFT))
        {
            mousePos(x,y);
            Position mouse_pos = make_pos(x,y);
                if (mouse_pos.x > 250 && mouse_pos.x < 450 && mouse_pos.y > 440 && mouse_pos.y < 480)
                    c.etat = OBSERVATEUR ;
                if (mouse_pos.x > 250 && mouse_pos.x < 450 && mouse_pos.y > 380 && mouse_pos.y < 420)
                    c.etat = JOUEUR ;
        }
    }
}



void update(Carte &c, int &etape)
{
    Carte tempo = c ; // Carte temporaire entre chaque update
    int i, j;
    for (i = 0; i < c.dx;i++)
    {
        for (j = 0; j < c.dy; j++)
        {
            if (c.tab[i][j].type == FEU)
            {
                tempo.tab[i][j].type = CENDRE ;
            }
            else if (c.tab[i][j].type == CENDRE)
            {
                tempo.tab[i][j].type = VIDE ;
            }
            else if (c.tab[i][j].type == ARBRE)
            {
                if (VoisinEnFeu(c,i, j)&& !VoisinEnEau(c,i,j))
                {
                    tempo.tab[i][j].type = FEU;
                }
            }


        }
    }
    c = tempo ;
    etape += 1;
}

// Programme principal
int main(int , char**)
{
    bool stop = false ;
    srand(time(NULL));
    winInit("Simulateur de feu de foret",DIMW,DIMW+taille_ligne);
    float time;
    int etape = 0;
    int Nb_start = 0;
    Carte c;
    Image im;
    init(c, Nb_start);
    initImage(im);
    while(!stop)
    {
        winClear();
        if (c.etat == MENU)
        {
            drawMenu(im);            // Affiche le menu
        }
        else
        {
            draw(c, Nb_start);                 // Lance la simulation
            time = elapsedTime();
            if (time > etape*(interval/1000000))
                update(c, etape);
        }
        action(c);                       // Possibilité de mettre du feu seulement en mode joueur
        stop = winDisplay();
    }
    winQuit();
	return 0;
}
