#include "personnage.h"
#include <iostream>
#include <iomanip>

using namespace std;

Personnage::Personnage()
    : id(0), nom("Inconnu"), age(nullopt), taille(nullopt),
      role("Inconnu"), description("Aucune description disponible."), image("") {}

Personnage::Personnage(int id, const string& nom, const string& role)
    : id(id), nom(nom), age(nullopt), taille(nullopt),
      role(role.empty() ? "Inconnu" : role),
      description("Aucune description disponible."), image("") {}

int Personnage::getId() const { return id; }
string Personnage::getNom() const { return nom; }
optional<int> Personnage::getAge() const { return age; }
optional<double> Personnage::getTaille() const { return taille; }
string Personnage::getRole() const { return role; }
string Personnage::getDescription() const { return description; }
vector<string> Personnage::getCapacites() const { return capacites; }
string Personnage::getImage() const { return image; }

void Personnage::setId(int id) { this->id = id; }
void Personnage::setNom(const string& nom) { this->nom = nom; }
void Personnage::setAge(optional<int> age) { this->age = age; }
void Personnage::setTaille(optional<double> taille) { this->taille = taille; }
void Personnage::setRole(const string& role) { this->role = role; }
void Personnage::setDescription(const string& description) { this->description = description; }
void Personnage::setCapacites(const vector<string>& capacites) { this->capacites = capacites; }
void Personnage::setImage(const string& image) { this->image = image; }

void Personnage::afficherResume() const {
    cout << "  [" << id << "] " << nom << " (" << role << ")\n";
}

void Personnage::afficherFicheDetaillee() const {
    cout << "\n----------------------------------------\n";
    cout << "          FICHE PERSONNAGE              \n";
    cout << "----------------------------------------\n";
    cout << "ID          : " << (id > 0 ? to_string(id) : "Inconnu") << "\n";
    cout << "Nom         : " << nom << "\n";
    cout << "Role        : " << role << "\n";
    cout << "Age         : " << (age.has_value() ? to_string(age.value()) + " ans" : "Inconnu") << "\n";

    if (taille.has_value()) {
        cout << "Taille      : " << fixed << setprecision(2) << taille.value() << " cm\n";
    } else {
        cout << "Taille      : Inconnue\n";
    }

    cout << "Description : " << description << "\n";

    cout << "Capacites   : ";
    if (capacites.empty()) {
        cout << "Aucune renseignee\n";
    } else {
        for (size_t i = 0; i < capacites.size(); ++i) {
            cout << capacites[i] << (i + 1 < capacites.size() ? ", " : "\n");
        }
    }

    cout << "Image       : " << (image.empty() ? "Aucune" : image) << "\n";
    cout << "----------------------------------------\n";
}
