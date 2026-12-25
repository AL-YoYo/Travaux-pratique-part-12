#ifndef MANGA_H
#define MANGA_H

#include <string>
#include <vector>
#include <optional>
#include "personnage.h"

using namespace std;
struct AudioInfo {
    string file = "";
    bool enabled = true;
    int volume = 100; // Volume propre a la piste (0 a 100)
};

struct Media {
    string cover = "";
    string trailer = "";
    AudioInfo audio;
};

struct Character {
    string name = "Inconnu";
    string role = "Secondaire";
};

class manga {
private:
    int id;
    string titre;
    string titreOriginal;
    vector<string> titresAlternatifs;
    string auteur;
    string dateSortie;
    string statut;
    string synopsis;
    vector<string> genres;
    optional<int> chapitres;
    double score;
    Media media;
    vector<Personnage> personnages;

public:
    manga();
    manga(int id, const string& titre, const vector<string>& genres, optional<int> chapitres, double score);

    // Accesseurs principaux
    int getId() const;
    string getTitre() const;
    string getTitreOriginal() const;
    vector<string> getTitresAlternatifs() const;
    string getAuteur() const;
    string getDateSortie() const;
    string getStatut() const;
    string getSynopsis() const;
    vector<string> getGenres() const;
    optional<int> getChapitres() const;
    double getScore() const;
    Media getMedia() const;
    vector<Personnage> getPersonnages() const;
    vector<Personnage>& getPersonnagesModifiable() { return personnages; }

    // Mutateurs
    void setTitre(const string& titre);
    void setTitreOriginal(const string& titreOriginal);
    void setTitresAlternatifs(const vector<string>& titresAlternatifs);
    void setAuteur(const string& auteur);
    void setDateSortie(const string& dateSortie);
    void setStatut(const string& statut);
    void setSynopsis(const string& synopsis);
    void setGenres(const vector<string>& genres);
    void setChapitres(optional<int> chapitres);
    void setScore(double score);
    void setMedia(const Media& media);
    void setPersonnages(const vector<Personnage>& personnages);
    Media& getMediaModifiable() { return media; }


    // Affichage uniforme
    static void afficherEntete();
    void afficherInformations() const;
    void afficherDetailsComplet() const;
};

#endif
