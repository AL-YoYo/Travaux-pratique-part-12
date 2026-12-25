#include "manga.h"
#include <iostream>
#include <iomanip>

using namespace std;

manga::manga()
    : id(0), titre("Inconnu"), auteur("Inconnu"), dateSortie("Inconnue"),
      statut("Inconnu"), synopsis("Aucun synopsis disponible."),
      genres({"Inconnu"}), chapitres(nullopt), score(0.0) {}

manga::manga(int id, const string& titre, const vector<string>& genres, optional<int> chapitres, double score)
    : id(id), titre(titre), auteur("Inconnu"), dateSortie("Inconnue"),
      statut("Inconnu"), synopsis("Aucun synopsis disponible."),
      genres(genres.empty() ? vector<string>{"Inconnu"} : genres),
      chapitres(chapitres), score(score) {}

int manga::getId() const { return id; }
string manga::getTitre() const { return titre; }
string manga::getTitreOriginal() const { return titreOriginal; }
vector<string> manga::getTitresAlternatifs() const { return titresAlternatifs; }
string manga::getAuteur() const { return auteur; }
string manga::getDateSortie() const { return dateSortie; }
string manga::getStatut() const { return statut; }
string manga::getSynopsis() const { return synopsis; }
vector<string> manga::getGenres() const { return genres; }
optional<int> manga::getChapitres() const { return chapitres; }
double manga::getScore() const { return score; }
Media manga::getMedia() const { return media; }
vector<Personnage> manga::getPersonnages() const { return personnages; }
void manga::setTitre(const string& titre) { this->titre = titre; }
void manga::setTitreOriginal(const string& titreOriginal) { this->titreOriginal = titreOriginal; }
void manga::setTitresAlternatifs(const vector<string>& titresAlternatifs) { this->titresAlternatifs = titresAlternatifs; }
void manga::setAuteur(const string& auteur) { this->auteur = auteur; }
void manga::setDateSortie(const string& dateSortie) { this->dateSortie = dateSortie; }
void manga::setStatut(const string& statut) { this->statut = statut; }
void manga::setSynopsis(const string& synopsis) { this->synopsis = synopsis; }
void manga::setGenres(const vector<string>& genres) { this->genres = genres; }
void manga::setChapitres(optional<int> chapitres) { this->chapitres = chapitres; }
void manga::setScore(double score) { this->score = score; }
void manga::setMedia(const Media& media) { this->media = media; }
void manga::setPersonnages(const vector<Personnage>& personnages) { this->personnages = personnages; }

void manga::afficherEntete() {
    cout << "\n" << left
         << setw(8) << "ID"
         << setw(33) << "Titre"
         << setw(18) << "Genres"
         << setw(10) << "Chap."
         << "Score\n"
         << string(77, '-') << "\n";
}

void manga::afficherInformations() const {
    string titreAffiche = (titre.size() > 30) ? titre.substr(0, 27) + "..." : titre;

    string genresStr;
    for (size_t i = 0; i < genres.size(); ++i) {
        genresStr += genres[i];
        if (i + 1 < genres.size()) genresStr += ", ";
    }
    if (genresStr.size() > 16) genresStr = genresStr.substr(0, 13) + "...";

    string chapAffiche = chapitres.has_value() ? to_string(chapitres.value()) : "?";

    cout << left
         << setw(8) << id
         << setw(33) << titreAffiche
         << setw(18) << genresStr
         << setw(10) << chapAffiche
         << fixed << setprecision(2) << score << "\n";
}

void manga::afficherDetailsComplet() const {
    cout << "\n========================================\n";
    cout << "           DETAILS DU MANGA             \n";
    cout << "========================================\n";
    cout << "ID              : " << id << "\n";
    cout << "Titre           : " << titre << "\n";
    if (!titreOriginal.empty()) {
        cout << "Titre original  : " << titreOriginal << "\n";
    }
    if (!titresAlternatifs.empty()) {
        cout << "Titres alt.     : ";
        for (size_t i = 0; i < titresAlternatifs.size(); ++i) {
            cout << titresAlternatifs[i] << (i + 1 < titresAlternatifs.size() ? ", " : "\n");
        }
    }
    cout << "Auteur          : " << auteur << "\n";
    cout << "Date de sortie  : " << dateSortie << "\n";
    cout << "Statut          : " << statut << "\n";

    cout << "Genres          : ";
    for (size_t i = 0; i < genres.size(); ++i) {
        cout << genres[i] << (i + 1 < genres.size() ? ", " : "\n");
    }

    cout << "Chapitres       : " << (chapitres.has_value() ? to_string(chapitres.value()) : "Inconnu") << "\n";
    cout << "Score           : " << fixed << setprecision(2) << score << " / 10\n";
    cout << "Synopsis        : " << synopsis << "\n";

    if (!media.cover.empty() || !media.trailer.empty() || !media.audio.file.empty()) {
    cout << "--- Medias ---\n";
    if (!media.cover.empty())   cout << "  Couverture    : " << media.cover << "\n";
    if (!media.trailer.empty()) cout << "  Bande-annonce : " << media.trailer << "\n";
    if (!media.audio.file.empty()) {
        cout << "  Audio         : " << media.audio.file
             << " [" << (media.audio.enabled ? "Active" : "Desactive")
             << " | Vol. piste : " << media.audio.volume << "%]\n";
    }
}

    if (!personnages.empty()) {
    cout << "--- Personnages (" << personnages.size() << ") ---\n";
    for (const auto& p : personnages) {
        p.afficherResume();
    }
}
    cout << "========================================\n";
}
