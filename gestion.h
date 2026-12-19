#ifndef GESTION_H
#define GESTION_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;
// Class Date 
class Date {
private:
    int annee;
    int mois;
    int jour;

public:
    Date(int annee, int mois, int jour);

    int getAnnee() const;
    int getMois() const;
    int getJour() const;

    static bool estBissextile(int annee);//Bissextile = 366
    static int joursDansMois(int annee, int mois);
    bool estValide() const;

    Date operator+(int nbJours) const;       // ajoute des jours
    bool operator==(const Date& autre) const;

    bool operator<(const Date& autre) const;  // utile pour les périodes 
    bool operator<=(const Date& autre) const;

    friend ostream& operator<<(std::ostream& os, const Date& d);
};
// Class Médecin 
class Medecin {
private:
    string nom;
    string specialisation;
    int experience;  // en années

public:
    Medecin(const string& nom = "", const string& specialisation = "", int experience = 0);     //à définir dans cpp !!!!
 
    const string& getNom() const;    //Voir l'explication!!
    const string& getSpecialisation() const;    //Voir l'explication!!
    int getExperience() const;

    bool operator==(const Medecin& autre) const;
    friend ostream& operator<<(ostream& os, const Medecin& m);
};
// Class GestionMedecins 
class GestionMedecins {
private:
    vector<Medecin> medecins;

public:
    void ajouter(const Medecin& m);
    const Medecin* chercherParNom(const string& nom) const;
    const vector<Medecin>& getMedecins() const;
    void afficherTous() const;
};
#endif  // GESTION_H