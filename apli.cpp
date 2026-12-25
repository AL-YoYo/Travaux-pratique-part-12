#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#include "apli.h"
#include "media_manager.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <limits>
#include <optional>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;

void apli::effacerEcran() const
{
    // Sequence d'echappement ANSI portable (remplace system("cls") / system("clear"))
    cout << "\033[2J\033[H" << flush;
}

int apli::obtenirLargeurTerminal() const
{
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))
    {
        int largeur = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        return max(85, largeur);
    }
#endif
    return 110;
}

void apli::attendreRetour() const
{
    cout << "\nAppuyez sur Entree pour continuer...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int apli::lireEntier(const string &message) const
{
    int valeur;
    while (true)
    {
        cout << message;
        if (cin >> valeur)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valeur;
        }
        if (cin.eof() || cin.bad())
        {
            exit(0);
        }
        cout << "Erreur : veuillez entrer un nombre entier valide.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}


double apli::lireDouble(const string &message) const
{
    double valeur;
    while (true)
    {
        cout << message;
        if (cin >> valeur)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valeur;
        }
        if (cin.eof() || cin.bad())
        {
            exit(0);
        }
        cout << "Erreur : veuillez entrer un nombre valide.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

vector<string> apli::obtenirLignesMenuHorizontal(int largeur) const
{
    string sep(largeur, '=');
    string ligne1 = " MANGA MANAGER | [1] Tout  [2] Recherche  [3] Top 5  [4] Tri  [5] Details  [6] Gestion  [9] Params  [0] Quitter";
    if (static_cast<int>(ligne1.size()) > largeur)
    {
        ligne1 = ligne1.substr(0, largeur - 3) + "...";
    }
    return {sep, ligne1, sep};
}

vector<string> apli::obtenirLignesMenuVertical() const
{
    return {
        "+--------------------------+",
        "|      MANGA MANAGER       |",
        "+--------------------------+",
        "| 1. Afficher tout         |",
        "| 2. Rechercher / Filtrer  |",
        "| 3. Top 5                 |",
        "| 4. Trier les mangas      |",
        "| 5. Consulter details     |",
        "| 6. Gestion (Ajout/Modif) |",
        "| 9. Parametres            |",
        "| 0. Quitter               |",
        "+--------------------------+"};
}

void apli::afficherInterface(const function<void()> &afficherContenu) const
{
    effacerEcran();
    int largeurTotale = obtenirLargeurTerminal();

    // Capture le contenu principal pour le separer proprement du menu
    ostringstream bufferContenu;
    streambuf *ancienCout = cout.rdbuf(bufferContenu.rdbuf());
    afficherContenu();
    cout.rdbuf(ancienCout);

    vector<string> lignesContenu;
    string ligne;
    istringstream fluxLignes(bufferContenu.str());
    while (getline(fluxLignes, ligne))
    {
        lignesContenu.push_back(ligne);
    }

    if (positionMenu == PositionMenu::HAUT)
    {
        for (const auto &l : obtenirLignesMenuHorizontal(largeurTotale))
            cout << l << "\n";
        cout << "\n";
        for (const auto &l : lignesContenu)
            cout << l << "\n";
        cout << "\n"
             << string(largeurTotale, '-') << "\n";
    }
    else if (positionMenu == PositionMenu::BAS)
    {
        for (const auto &l : lignesContenu)
            cout << l << "\n";
        cout << "\n";
        for (const auto &l : obtenirLignesMenuHorizontal(largeurTotale))
            cout << l << "\n";
    }
    else
    {
        vector<string> menuVert = obtenirLignesMenuVertical();
        int largeurMenu = 28;
        int largeurContenuMax = max(50, largeurTotale - largeurMenu - 4);
        size_t nbLignesMax = max(menuVert.size(), lignesContenu.size());

        for (size_t i = 0; i < nbLignesMax; ++i)
        {
            string colMenu = (i < menuVert.size()) ? menuVert[i] : string(largeurMenu, ' ');
            string colContenu = (i < lignesContenu.size()) ? lignesContenu[i] : "";

            if (static_cast<int>(colContenu.size()) > largeurContenuMax)
            {
                colContenu = colContenu.substr(0, largeurContenuMax - 3) + "...";
            }

            if (positionMenu == PositionMenu::GAUCHE)
            {
                cout << left << setw(largeurMenu) << colMenu << " | " << colContenu << "\n";
            }
            else
            {
                cout << left << setw(largeurContenuMax) << colContenu << " | " << colMenu << "\n";
            }
        }
        cout << string(largeurTotale, '-') << "\n";
    }
}

void apli::afficherSousMenuGestion() const {
    cout << "\n--- SOUS-MENU : GESTION & SAUVEGARDE ---\n"
         << "1. Ajouter un manga\n"
         << "2. Modifier un manga\n"
         << "3. Supprimer un manga (par ID)\n"
         << "4. Ajouter un personnage a un manga\n"
         << "5. Modifier un personnage\n"
         << "6. Supprimer un personnage\n"
         << "7. Sauvegarder les modifications dans " << fichierSource << "\n"
         << "0. Retour au menu principal\n";
}
void apli::afficherSousMenuRecherche() const
{
    cout << "\n--- SOUS-MENU : RECHERCHER / FILTRER ---\n"
         << "1. Rechercher par titre (insensible a la casse)\n"
         << "2. Rechercher par identifiant (ID)\n"
         << "3. Filtrer par score minimal et genre\n"
         << "4. Rechercher un personnage (global)\n"
         << "0. Retour au menu principal\n";
}

void apli::afficherSousMenuTri() const
{
    cout << "\n--- SOUS-MENU : TRIER ---\n"
         << "1. Trier par identifiant (ID)\n"
         << "2. Trier par score\n"
         << "3. Trier par nombre de chapitres\n"
         << "4. Trier par titre\n"
         << "0. Retour au menu principal\n";
}

void apli::afficherSousMenuParametres() const
{
    string posActuelle = "Haut (Horizontal)";
    if (positionMenu == PositionMenu::BAS)
        posActuelle = "Bas (Horizontal)";
    else if (positionMenu == PositionMenu::GAUCHE)
        posActuelle = "Gauche (Vertical)";
    else if (positionMenu == PositionMenu::DROITE)
        posActuelle = "Droite (Vertical)";

    cout << "\n--- SOUS-MENU : PARAMETRES ---\n"
         << "1. Recharger le fichier JSON (" << fichierSource << ")\n"
         << "2. Regler le volume global (actuel : " << MediaManager::getVolumeGlobal() << "%)\n"
         << "3. Position du menu (actuel : " << posActuelle << ")\n"
         << "0. Retour au menu principal\n";
}

void apli::traiterRecherche()
{
    int choix;
    do
    {
        afficherSousMenuRecherche();
        choix = lireEntier("Votre choix : ");

        if (choix == 1)
        {
            string titreRecherche;
            cout << "Titre ou mot-cle recherche : ";
            getline(cin, titreRecherche);

            vector<manga> resultats = biblio.rechercherParTitreInsensible(titreRecherche);
            if (!resultats.empty())
            {
                manga::afficherEntete();
                for (const auto &m : resultats)
                    m.afficherInformations();
            }
            else
            {
                cout << "Aucun manga trouve.\n";
            }
        }
        else if (choix == 2)
        {
            int id = lireEntier("ID recherche : ");
            const manga *m = biblio.rechercherParId(id);
            if (m != nullptr)
            {
                manga::afficherEntete();
                m->afficherInformations();
            }
            else
            {
                cout << "ID introuvable.\n";
            }
        }
        else if (choix == 3)
        {
            double scoreMin = lireDouble("Score minimal (0 pour ignorer) : ");
            string genre;
            cout << "Genre (ex: Seinen, Action, Sport - laisser vide pour tous) : ";
            getline(cin, genre);

            vector<manga> filtres = biblio.filtrer(scoreMin, genre);
            if (!filtres.empty())
            {
                manga::afficherEntete();
                for (const auto &m : filtres)
                    m.afficherInformations();
                cout << "\nTotal : " << filtres.size() << " mangas trouves.\n";
            }
            else
            {
                cout << "Aucun manga ne correspond a ces criteres.\n";
            }
        }
        else if (choix == 4)
        {
            string nomPerso;
            cout << "Nom du personnage recherche : ";
            getline(cin, nomPerso);

            auto resultats = biblio.rechercherPersonnageGlobal(nomPerso);
            if (resultats.empty())
            {
                cout << "Aucun personnage trouve.\n";
            }
            else
            {
                for (const auto &paire : resultats)
                {
                    cout << "\n[Manga : " << paire.first << "]";
                    paire.second.afficherFicheDetaillee();
                }
            }
        }
        else if (choix != 0)
        {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}

void apli::traiterTri()
{
    int choix;
    do
    {
        afficherSousMenuTri();
        choix = lireEntier("Votre choix : ");

        if (choix == 1)
        {
            biblio.trierParId();
            cout << "Collection triee par ID.\n";
        }
        else if (choix == 2)
        {
            biblio.trierParScore();
            cout << "Collection triee par score.\n";
        }
        else if (choix == 3)
        {
            biblio.trierParChapitres();
            cout << "Collection triee par chapitres.\n";
        }
        else if (choix == 4)
        {
            biblio.trierParTitre();
            cout << "Collection triee par titre.\n";
        }
        else if (choix != 0)
        {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}

void apli::traiterDetails()
{
    string titreRecherche;
    cout << "\nTitre du manga a consulter : ";
    getline(cin, titreRecherche);

    vector<manga> resultats = biblio.rechercherParTitreInsensible(titreRecherche);
    if (resultats.empty())
    {
        cout << "Manga introuvable.\n";
        attendreRetour();
        return;
    }

    manga *m = biblio.rechercherParId(resultats[0].getId());
    if (m == nullptr)
        return;

    int choixMedia = -1;
    while (choixMedia != 0)
    {
        effacerEcran();
        m->afficherDetailsComplet();
        cout << "\n--- CONSULTATION MULTIMEDIA & PERSONNAGES ---\n"
             << "1. Afficher la couverture (Fenetre Windows Qt)\n"
             << "2. Lire la bande-annonce (YouTube)\n"
             << "3. Gerer la piste audio (Lecture / Pause / Volume)\n"
             << "4. Consulter la fiche detaillee d'un personnage\n"
             << "0. Revenir a Manga Manager\n";
        choixMedia = lireEntier("Votre choix : ");
        if (choixMedia == 1)
        {
            MediaManager::afficherCouverture(m->getMedia().cover, m->getTitre());
        }
        else if (choixMedia == 2)
        {
            MediaManager::lireBandeAnnonce(m->getMedia().trailer);
            attendreRetour();
        }
        else if (choixMedia == 3)
        {
            MediaManager::gererAudioPiste(m->getMediaModifiable().audio, m->getTitre());
        }
        else if (choixMedia == 4)
        {
            if (m->getPersonnages().empty())
            {
                cout << "Aucun personnage renseigne pour ce manga.\n";
            }
            else
            {
                int idPerso = lireEntier("ID du personnage a consulter : ");
                bool trouve = false;
                for (const auto &p : m->getPersonnages())
                {
                    if (p.getId() == idPerso)
                    {
                        p.afficherFicheDetaillee();
                        if (!p.getImage().empty())
                        {
                            MediaManager::afficherCouverture(p.getImage(), p.getNom());
                        }
                        trouve = true;
                        break;
                    }
                }
                if (!trouve)
                    cout << "Personnage introuvable avec cet ID dans ce manga.\n";
            }
            attendreRetour();
        }
        else if (choixMedia != 0)
        {
            cout << "Option invalide.\n";
        }
    }
}
void apli::traiterGestion() {
    int choix;
    do {
        afficherSousMenuGestion();
        choix = lireEntier("Votre choix : ");

        if (choix == 1) { // Ajouter un manga
            int id = lireEntier("ID unique du manga : ");
            if (biblio.idMangaExiste(id)) {
                cout << "Erreur : un manga avec l'ID " << id << " existe deja.\n";
                continue;
            }

            string titre, genreInput, auteur, statut, synopsis;
            cout << "Titre : "; getline(cin, titre);
            cout << "Genre principal : "; getline(cin, genreInput);
            vector<string> genres = {genreInput.empty() ? "Inconnu" : genreInput};
            cout << "Auteur : "; getline(cin, auteur);
            cout << "Statut : "; getline(cin, statut);
            cout << "Synopsis : "; getline(cin, synopsis);

            int chapInput = lireEntier("Chapitres (-1 si inconnu) : ");
            optional<int> chap = (chapInput < 0) ? nullopt : optional<int>(chapInput);
            double score = lireDouble("Score : ");

            manga nouveau(id, titre, genres, chap, score);
            if (!auteur.empty()) nouveau.setAuteur(auteur);
            if (!statut.empty()) nouveau.setStatut(statut);
            if (!synopsis.empty()) nouveau.setSynopsis(synopsis);

            Media med;
            cout << "Couverture (chemin local) : "; getline(cin, med.cover);
            cout << "Bande-annonce (URL YouTube) : "; getline(cin, med.trailer);
            nouveau.setMedia(med);

            biblio.ajoutermanga(nouveau);
            if (biblio.sauvegarderJSON(fichierSource)) {
                cout << "Manga ajoute et sauvegarde avec succes.\n";
            }
        }
        else if (choix == 2) { // Modifier un manga sans casser l'ordre du vector
            int idRecherche = lireEntier("ID du manga a modifier : ");
            manga* m = biblio.rechercherParId(idRecherche);
            if (m == nullptr) {
                cout << "ID introuvable.\n";
                continue;
            }

            m->afficherDetailsComplet();
            string titre, genreInput, auteur, statut, synopsis;
            cout << "Nouveau titre (laisser vide pour conserver '" << m->getTitre() << "') : ";
            getline(cin, titre);
            if (!titre.empty()) m->setTitre(titre);

            cout << "Nouveau genre principal (laisser vide pour conserver) : ";
            getline(cin, genreInput);
            if (!genreInput.empty()) m->setGenres({genreInput});

            cout << "Nouvel auteur (laisser vide pour conserver) : ";
            getline(cin, auteur);
            if (!auteur.empty()) m->setAuteur(auteur);

            cout << "Nouveau statut (laisser vide pour conserver) : ";
            getline(cin, statut);
            if (!statut.empty()) m->setStatut(statut);

            cout << "Nouveau synopsis (laisser vide pour conserver) : ";
            getline(cin, synopsis);
            if (!synopsis.empty()) m->setSynopsis(synopsis);

            int chapInput = lireEntier("Nouveaux chapitres (-1 si inconnu, -2 pour conserver) : ");
            if (chapInput == -1) m->setChapitres(nullopt);
            else if (chapInput >= 0) m->setChapitres(chapInput);

            double score = lireDouble("Nouveau score (-1 pour conserver) : ");
            if (score >= 0.0) m->setScore(score);

            if (biblio.sauvegarderJSON(fichierSource)) {
                cout << "Manga modifie et sauvegarde avec succes.\n";
            }
        }
        else if (choix == 3) { // Supprimer un manga avec confirmation
            int id = lireEntier("ID du manga a supprimer : ");
            const manga* m = biblio.rechercherParId(id);
            if (m == nullptr) {
                cout << "ID introuvable.\n";
                continue;
            }
            if (demanderConfirmation("Confirmer la suppression definitive de '" + m->getTitre() + "' ?")) {
                if (biblio.supprimermanga(id) && biblio.sauvegarderJSON(fichierSource)) {
                    cout << "Manga supprime et sauvegarde mise a jour.\n";
                }
            } else {
                cout << "Suppression annulee.\n";
            }
        }
        else if (choix == 4) { // Ajouter un personnage
            int idManga = lireEntier("ID du manga auquel ajouter le personnage : ");
            manga* m = biblio.rechercherParId(idManga);
            if (m == nullptr) {
                cout << "Manga introuvable.\n";
                continue;
            }

            int idPerso = lireEntier("ID unique du personnage : ");
            if (biblio.idPersonnageExiste(idPerso)) {
                cout << "Erreur : un personnage avec l'ID " << idPerso << " existe deja.\n";
                continue;
            }

            string nom, role, desc, capInput, img;
            cout << "Nom du personnage : "; getline(cin, nom);
            cout << "Role (ex: Main, Supporting) : "; getline(cin, role);
            Personnage p(idPerso, nom, role);

            int ageInput = lireEntier("Age (-1 si inconnu) : ");
            if (ageInput >= 0) p.setAge(ageInput);

            double tailleInput = lireDouble("Taille en cm (-1 si inconnue) : ");
            if (tailleInput > 0) p.setTaille(tailleInput);

            cout << "Description : "; getline(cin, desc);
            if (!desc.empty()) p.setDescription(desc);

            cout << "Capacite principale (laisser vide si aucune) : "; getline(cin, capInput);
            if (!capInput.empty()) p.setCapacites({capInput});

            cout << "Chemin image (laisser vide si aucun) : "; getline(cin, img);
            if (!img.empty()) p.setImage(img);

            m->getPersonnagesModifiable().push_back(p);
            if (biblio.sauvegarderJSON(fichierSource)) {
                cout << "Personnage ajoute et sauvegarde avec succes.\n";
            }
        }
        else if (choix == 5) { // Modifier un personnage
            int idManga = lireEntier("ID du manga contenant le personnage : ");
            manga* m = biblio.rechercherParId(idManga);
            if (m == nullptr) {
                cout << "Manga introuvable.\n";
                continue;
            }

            int idPerso = lireEntier("ID du personnage a modifier : ");
            auto& persos = m->getPersonnagesModifiable();
            bool trouve = false;

            for (auto& p : persos) {
                if (p.getId() == idPerso) {
                    trouve = true;
                    p.afficherFicheDetaillee();
                    string nom, role, desc;
                    cout << "Nouveau nom (laisser vide pour conserver) : "; getline(cin, nom);
                    if (!nom.empty()) p.setNom(nom);

                    cout << "Nouveau role (laisser vide pour conserver) : "; getline(cin, role);
                    if (!role.empty()) p.setRole(role);

                    int ageInput = lireEntier("Nouvel age (-1 pour inconnu, -2 pour conserver) : ");
                    if (ageInput == -1) p.setAge(nullopt);
                    else if (ageInput >= 0) p.setAge(ageInput);

                    cout << "Nouvelle description (laisser vide pour conserver) : "; getline(cin, desc);
                    if (!desc.empty()) p.setDescription(desc);

                    if (biblio.sauvegarderJSON(fichierSource)) {
                        cout << "Personnage modifie et sauvegarde.\n";
                    }
                    break;
                }
            }
            if (!trouve) cout << "Personnage introuvable dans ce manga.\n";
        }
        else if (choix == 6) { // Supprimer un personnage avec prudence sur le vector
            int idManga = lireEntier("ID du manga contenant le personnage : ");
            manga* m = biblio.rechercherParId(idManga);
            if (m == nullptr) {
                cout << "Manga introuvable.\n";
                continue;
            }

            int idPerso = lireEntier("ID du personnage a supprimer : ");
            auto& persos = m->getPersonnagesModifiable();
            auto it = find_if(persos.begin(), persos.end(), [idPerso](const Personnage& p) {
                return p.getId() == idPerso;
            });

            if (it != persos.end()) {
                if (demanderConfirmation("Confirmer la suppression de '" + it->getNom() + "' ?")) {
                    persos.erase(it); // Suppression sécurisée via itérateur valide
                    if (biblio.sauvegarderJSON(fichierSource)) {
                        cout << "Personnage supprime et sauvegarde mise a jour.\n";
                    }
                } else {
                    cout << "Suppression annulee.\n";
                }
            } else {
                cout << "Personnage introuvable.\n";
            }
        }
        else if (choix == 7) { // Sauvegarde explicite
            if (biblio.sauvegarderJSON(fichierSource)) {
                cout << "Sauvegarde effectuee avec succes dans " << fichierSource << ".\n";
            }
        }
        else if (choix != 0) {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}
void apli::traiterParametres()
{
    int choix;
    do
    {
        effacerEcran();
        afficherSousMenuParametres();
        choix = lireEntier("Votre choix : ");
        if (choix == 1)
        {
            if (biblio.chargerJSON(fichierSource))
            {
                cout << "Fichier recharge avec succes.\n";
            }
            attendreRetour();
        }
        else if (choix == 2)
        {
            int nouveauVolume = lireEntier("Nouveau volume global (0-100) : ");
            MediaManager::setVolumeGlobal(nouveauVolume);
            attendreRetour();
        }
        else if (choix == 3)
        {
            cout << "\nChoisissez la disposition et la position du menu :\n"
                 << "1. Haut (Menu Horizontal)\n"
                 << "2. Bas (Menu Horizontal)\n"
                 << "3. Gauche (Menu Vertical)\n"
                 << "4. Droite (Menu Vertical)\n";
            int pos = lireEntier("Votre choix : ");
            if (pos == 1)
                positionMenu = PositionMenu::HAUT;
            else if (pos == 2)
                positionMenu = PositionMenu::BAS;
            else if (pos == 3)
                positionMenu = PositionMenu::GAUCHE;
            else if (pos == 4)
                positionMenu = PositionMenu::DROITE;
            else
                cout << "Position invalide.\n";
        }
        else if (choix != 0)
        {
            cout << "Option invalide.\n";
        }
    } while (choix != 0);
}
bool apli::demanderConfirmation(const string& message) const {
    string rep;
    cout << message << " (o/n) : ";
    getline(cin, rep);
    return (!rep.empty() && (rep[0] == 'o' || rep[0] == 'O' || rep[0] == 'y' || rep[0] == 'Y'));
}
void apli::executer() {
    biblio.chargerJSON(fichierSource);
    int choix = -1;

    function<void()> zonePrincipale = [&]() {
        cout << "Bienvenue dans Manga Manager.\n";
        cout << "Selectionnez une option dans la barre de navigation.\n";
    };

    while (choix != 0) {
        afficherInterface(zonePrincipale);
        choix = lireEntier("Votre choix : ");

        switch (choix) {
            case 1:
                zonePrincipale = [&]() { biblio.afficherTout(); };
                break;
            case 2:
                effacerEcran();
                traiterRecherche();
                zonePrincipale = [&]() { cout << "Recherche terminee.\n"; };
                break;
            case 3:
                zonePrincipale = [&]() { biblio.afficherTop5(); };
                break;
            case 4:
                effacerEcran();
                traiterTri();
                zonePrincipale = [&]() { biblio.afficherTout(); };
                break;
            case 5:
                effacerEcran();
                traiterDetails();
                zonePrincipale = [&]() { cout << "Consultation terminee.\n"; };
                break;
            case 6:
                effacerEcran();
                traiterGestion();
                zonePrincipale = [&]() { biblio.afficherTout(); };
                break;
            case 9:
                traiterParametres();
                break;
            case 0:
                effacerEcran();
                cout << "Au revoir !\n";
                break;
            default:
                zonePrincipale = [&]() { cout << "Choix invalide. Veuillez reessayer.\n"; };
                break;
        }
    }
}

    
