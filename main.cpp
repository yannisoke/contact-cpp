#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>

// Définition des couleurs ANSI
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

// Structure Contact
struct Contact {
    std::string nom;
    std::string prenom;
    std::string telephone;
    std::string email;
};

// Vecteur pour stocker les contacts
std::vector<Contact> contacts;

// Fonction pour sauvegarder les contacts dans un fichier CSV
void sauvegarderContacts(const std::string& filename) {
    std::ofstream file(filename);
    if (!file) {
        std::cout << RED << "Erreur d'ouverture du fichier." << RESET << std::endl;
        return;
    }
    // Intitulés des colonnes issus du code
    file << "nom,prenom,telephone,email\n";
    for (const auto& c : contacts) {
        file << c.nom << "," << c.prenom << "," << c.telephone << "," << c.email << "\n";
    }
    file.close();
    std::cout << "Contacts sauvegardés dans " << filename << std::endl;
}

// Fonction pour charger les contacts depuis un fichier CSV
void chargerContacts(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cout << "Aucun fichier de contacts trouvé." << std::endl;
        return;
    }
    contacts.clear();
    std::string line;
    // Ignorer la première ligne (entête)
    std::getline(file, line);
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string nom, prenom, telephone, email;
        if (std::getline(iss, nom, ',') && std::getline(iss, prenom, ',') && std::getline(iss, telephone, ',') && std::getline(iss, email, ',')) {
            contacts.push_back({nom, prenom, telephone, email});
        }
    }
    file.close();
    std::cout << "Contacts chargés depuis " << filename << std::endl;
}

// Fonction utilitaire pour mettre une chaîne en minuscules
std::string toLower(const std::string& str) {
    std::string res = str;
    for (char& c : res) c = std::tolower(c);
    return res;
}

// Fonction pour rechercher un contact par nom ou prénom (insensible à la casse)
void rechercherContact() {
    std::cin.ignore();
    std::string recherche;
    std::cout << BLUE << "Entrez le nom ou le prénom à rechercher : " << RESET;
    std::getline(std::cin, recherche);
    recherche = toLower(recherche);
    bool trouve = false;
    std::cout << std::endl;
    for (size_t i = 0; i < contacts.size(); ++i) {
        if (toLower(contacts[i].nom) == recherche || toLower(contacts[i].prenom) == recherche) {
            std::cout << GREEN << i + 1 << ". " << contacts[i].nom << " " << contacts[i].prenom << " | Tel: " << contacts[i].telephone << " | Email: " << contacts[i].email << RESET << std::endl;
            trouve = true;
        }
    }
    if (!trouve) {
        std::cout << RED << "Aucun contact trouvé." << RESET << std::endl;
    }
    std::cout << std::endl;
}

// Fonction pour afficher tous les contacts (affichage aligné)
void afficherContacts() {
    if (contacts.empty()) {
        std::cout << RED << "Aucun contact à afficher." << RESET << std::endl;
        std::cout << std::endl;
        return;
    }
    std::cout << std::endl;
    std::cout << BOLD << CYAN << "Liste des contacts :" << RESET << std::endl;
    std::cout << "--------------------------------------------------------------------------------" << std::endl;
    std::cout << "| # | Nom                | Prénom             | Téléphone        | Email         |" << std::endl;
    std::cout << "--------------------------------------------------------------------------------" << std::endl;
    for (size_t i = 0; i < contacts.size(); ++i) {
        std::cout << "| " << std::setw(2) << i + 1 << " | "
                  << std::setw(18) << std::left << contacts[i].nom << " | "
                  << std::setw(18) << std::left << contacts[i].prenom << " | "
                  << std::setw(16) << std::left << contacts[i].telephone << " | "
                  << std::setw(14) << std::left << contacts[i].email << " |" << std::endl;
    }
    std::cout << "--------------------------------------------------------------------------------" << std::endl;
    std::cout << std::endl;
}

// Fonction pour modifier un contact (option de conserver la valeur)
void modifierContact() {
    afficherContacts();
    if (contacts.empty()) return;
    std::cout << BLUE << "Entrez le numéro du contact à modifier : " << RESET;
    size_t index;
    std::cin >> index;
    if (std::cin.fail() || index < 1 || index > contacts.size()) {
        std::cin.clear(); std::cin.ignore(10000, '\n');
        std::cout << RED << "Numéro invalide." << RESET << std::endl;
        std::cout << std::endl;
        return;
    }
    Contact& c = contacts[index - 1];
    std::cin.ignore();
    std::string saisie;
    std::cout << BLUE << "Nouveau nom (actuel: " << c.nom << ") : " << RESET;
    std::getline(std::cin, saisie);
    if (!saisie.empty()) c.nom = saisie;
    std::cout << BLUE << "Nouveau prénom (actuel: " << c.prenom << ") : " << RESET;
    std::getline(std::cin, saisie);
    if (!saisie.empty()) c.prenom = saisie;
    std::cout << BLUE << "Nouveau téléphone (actuel: " << c.telephone << ") : " << RESET;
    std::getline(std::cin, saisie);
    if (!saisie.empty()) c.telephone = saisie;
    std::cout << BLUE << "Nouvel email (actuel: " << c.email << ") : " << RESET;
    std::getline(std::cin, saisie);
    if (!saisie.empty()) c.email = saisie;
    std::cout << GREEN << "Contact modifié avec succès !" << RESET << std::endl;
    std::cout << std::endl;
    sauvegarderContacts("contacts.csv"); // Sauvegarde automatique
}

// Fonction pour supprimer un contact (confirmation)
void supprimerContact() {
    afficherContacts();
    if (contacts.empty()) return;
    std::cout << BLUE << "Entrez le numéro du contact à supprimer : " << RESET;
    size_t index;
    std::cin >> index;
    if (std::cin.fail() || index < 1 || index > contacts.size()) {
        std::cin.clear(); std::cin.ignore(10000, '\n');
        std::cout << RED << "Numéro invalide." << RESET << std::endl;
        std::cout << std::endl;
        return;
    }
    std::cin.ignore();
    std::cout << YELLOW << "Êtes-vous sûr de vouloir supprimer ce contact ? (o/n) : " << RESET;
    char confirm;
    std::cin >> confirm;
    if (confirm == 'o' || confirm == 'O') {
        contacts.erase(contacts.begin() + (index - 1));
        std::cout << GREEN << "Contact supprimé avec succès !" << RESET << std::endl;
        sauvegarderContacts("contacts.csv"); // Sauvegarde automatique
    } else {
        std::cout << CYAN << "Suppression annulée." << RESET << std::endl;
    }
    std::cout << std::endl;
}

// Fonction pour afficher le menu principal
void afficherMenu() {
    std::cout << std::endl;
    std::cout << BOLD << CYAN << "=== Gestionnaire de Contacts ===" << RESET << std::endl;
    std::cout << std::endl;
    std::cout << YELLOW << "1. Ajouter un contact" << RESET << std::endl;
    std::cout << YELLOW << "2. Afficher tous les contacts" << RESET << std::endl;
    std::cout << YELLOW << "3. Rechercher un contact" << RESET << std::endl;
    std::cout << YELLOW << "4. Modifier un contact" << RESET << std::endl;
    std::cout << YELLOW << "5. Supprimer un contact" << RESET << std::endl;
    std::cout << YELLOW << "6. Sauvegarder les contacts" << RESET << std::endl;
    std::cout << YELLOW << "7. Charger les contacts" << RESET << std::endl;
    std::cout << YELLOW << "0. Quitter" << RESET << std::endl;
    std::cout << std::endl;
    std::cout << "Choisissez une option : ";
}


// Fonction pour ajouter un contact (saisie avec espaces)
void ajouterContact() {
    Contact c;
    std::cin.ignore();
    std::cout << BLUE << "Nom : " << RESET;
    std::getline(std::cin, c.nom);
    std::cout << BLUE << "Prénom : " << RESET;
    std::getline(std::cin, c.prenom);
    std::cout << BLUE << "Téléphone : " << RESET;
    std::getline(std::cin, c.telephone);
    std::cout << BLUE << "Email : " << RESET;
    std::getline(std::cin, c.email);
    contacts.push_back(c);
    std::cout << GREEN << "\nContact ajouté avec succès !" << RESET << std::endl;
    std::cout << std::endl;
    sauvegarderContacts("contacts.csv"); // Sauvegarde automatique
}

int main() {
    int choix;
    chargerContacts("contacts.csv"); // Charger les contacts au démarrage
    do {
        afficherMenu();
        std::cin >> choix;
        switch (choix) {
            case 1:
                ajouterContact();
                break;
            case 2:
                afficherContacts();
                break;
            case 3:
                rechercherContact();
                break;
            case 4:
                modifierContact();
                break;
            case 5:
                supprimerContact();
                break;
            case 6:
                sauvegarderContacts("contacts.csv");
                break;
            case 7:
                chargerContacts("contacts.csv");
                break;
            case 0:
                // Quitter
                break;
            default:
                std::cout << "Option invalide." << std::endl;
        }
    } while (choix != 0);

    std::cout << "Sauvegarde automatique avant de quitter..." << std::endl;
    sauvegarderContacts("contacts.csv");
    std::cout << "Au revoir !" << std::endl;
    return 0;
}