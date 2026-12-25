#ifndef PERSONNAGE_H
#define PERSONNAGE_H

#include <string>
#include <vector>
#include <optional>

using namespace std;

class Personnage {
private:
    int id;
    string nom;
    optional<int> age;
    optional<double> taille;
    string role;
    string description;
    vector<string> capacites;
    string image;

public:
    Personnage();
    Personnage(int id, const string& nom, const string& role);

    // Accesseurs
    int getId() const;
    string getNom() const;
    optional<int> getAge() const;
    optional<double> getTaille() const;
    string getRole() const;
    string getDescription() const;
    vector<string> getCapacites() const;
    string getImage() const;

    // Mutateurs
    void setId(int id);
    void setNom(const string& nom);
    void setAge(optional<int> age);
    void setTaille(optional<double> taille);
    void setRole(const string& role);
    void setDescription(const string& description);
    void setCapacites(const vector<string>& capacites);
    void setImage(const string& image);

    // Affichages
    void afficherResume() const;
    void afficherFicheDetaillee() const;
};

#endif