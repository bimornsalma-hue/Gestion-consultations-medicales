#ifndef GESTION_H
#define GESTION_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Date {
private:
    int annee, mois, jour;
public:
    Date(int annee = 2000, int mois = 1, int jour = 1);
    int getAnnee() const;
    int getMois() const;
    int getJour() const;
    static bool estBissextile(int annee);
    static int joursDansMois(int annee, int mois);
    bool estValide() const;
    Date operator+(int nbJours) const;
    bool operator==(const Date& autre) const;
    bool operator<(const Date& autre) const;
    bool operator<=(const Date& autre) const;
    friend ostream& operator<<(ostream& os, const Date& d);
};

class Medecin {
private:
    string nom, specialisation;
    int experience;
public:
    Medecin(const string& nom = "", const string& specialisation = "", int experience = 0);
    const string& getNom() const;
    const string& getSpecialisation() const;
    int getExperience() const;
    bool operator==(const Medecin& autre) const;
    friend ostream& operator<<(ostream& os, const Medecin& m);
};

class Patient {
private:
    string nom;
    int age;
    char sexe;
    int numeroDossier;
public:
    Patient(const string& nom = "", int age = 0, char sexe = 'M', int numeroDossier = 0);
    const string& getNom() const;
    int getAge() const;
    char getSexe() const;
    int getNumeroDossier() const;
    void setNom(const string& n);
    void setAge(int a);
    void setSexe(char s);
    bool operator==(const Patient& autre) const;
    friend ostream& operator<<(ostream& os, const Patient& p);
};

class Consultation {
private:
    Medecin medecin;
    Patient patient;
    Date date;
    string diagnostic;
public:
    Consultation(const Medecin& medecin, const Patient& patient, const Date& date, const string& diagnostic = "");
    const Medecin& getMedecin() const;
    const Patient& getPatient() const;
    const Date& getDate() const;
    const string& getDiagnostic() const;
    bool operator==(const Consultation& autre) const;
    friend ostream& operator<<(ostream& os, const Consultation& c);
};

class GestionMedecins {
private:
    vector<Medecin> medecins;
public:
    void ajouter(const Medecin& m);
    const Medecin* chercherParNom(const string& nom) const;
    const vector<Medecin>& getMedecins() const;
    void afficherTous() const;
};

class GestionPatients {
private:
    vector<Patient> patients;
public:
    bool ajouter(const Patient& p);
    const Patient* chercherParDossier(int numeroDossier) const;
    bool modifier(int numeroDossier, const string& nom, int age, char sexe);
    const vector<Patient>& getPatients() const;
    void afficherTous() const;
};

class GestionConsultations {
private:
    vector<Consultation> consultations;
public:
    bool medecinDisponible(const Medecin& m, const Date& d) const;
    bool reserver(const Medecin& m, const Patient& p, const Date& d, const string& diagnostic = "");
    bool dejaInscrit(const Patient& p, const Medecin& m, const Date& d) const;
    void afficherToutes() const;
    void afficherMedecinsParDate(const Date& d) const;
    void afficherConsultationsMedecinMois(const Medecin& m, int mois, int annee) const;
    void afficherNbConsultationsParMedecin(const vector<Medecin>& medecins) const;
    void afficherMedecinLePlusSollicite(const vector<Medecin>& medecins) const;
    void afficherConsultationsPatientPeriode(const Patient& p, const Date& debut, const Date& fin) const;
    void afficherPatientsParDate(const Date& d) const;
    void afficherPatientsPlusDe50AnsCardiologie() const;
};

#endif  // GESTION_H