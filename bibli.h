#ifndef BIBLI_H
#define BIBLI_H

#include <vector>
#include <string>
#include "manga.h"
#include "personnage.h"

using namespace std;

class bibli {
private:
    vector<manga> mangas;
    static string enMinuscules(const string& str);

public:
    bool chargerJSON(const string& nomFichier);
    void ajoutermanga(const manga& m);
    bool supprimermanga(int id);
    bool sauvegarderJSON(const string& nomFichier) const;
    bool idMangaExiste(int id) const;
    bool idPersonnageExiste(int idPerso) const;

    
    const manga* rechercherParTitre(const string& titre) const;
    vector<manga> rechercherParTitreInsensible(const string& motCle) const;
    vector<pair<string, Personnage>> rechercherPersonnageGlobal(const string& nomRecherche) const;

    
    void trierParId();
    void trierParScore();
    void trierParChapitres();
    void trierParTitre();

    
    vector<manga> filtrer(double scoreMin, const string& genre = "") const;
    void afficherTop5();
    void afficherTout() const;
    manga* rechercherParId(int id);
    const manga* rechercherParId(int id) const;

};

#endif
