#ifndef APLI_H
#define APLI_H

#include <string>
#include <vector>
#include <functional>
#include "bibli.h"

using namespace std;

enum class PositionMenu {
    HAUT,  
    BAS,   
    GAUCHE,
    DROITE 
};

class apli {
private:
    bibli biblio;
    string fichierSource = "mangas.json";
    PositionMenu positionMenu = PositionMenu::HAUT;

    
    int lireEntier(const string& message) const;
    double lireDouble(const string& message) const;
    void effacerEcran() const;
    int obtenirLargeurTerminal() const;
    void attendreRetour() const;

    
    vector<string> obtenirLignesMenuHorizontal(int largeur) const;
    vector<string> obtenirLignesMenuVertical() const;
    void afficherInterface(const function<void()>& afficherContenu) const;

    
    void afficherSousMenuRecherche() const;
    void afficherSousMenuTri() const;
    void afficherSousMenuGestion() const;
    void afficherSousMenuParametres() const;

    
    void traiterRecherche();
    void traiterTri();
    void traiterDetails();
    void traiterGestion();
    void traiterParametres();
    bool demanderConfirmation(const string& message) const;

public:
    void executer();
};

#endif
