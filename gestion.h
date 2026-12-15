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
    Date(int annee = 2000, int mois = 1, int jour = 1);//à definir dans cpp!!!

    int getAnnee() const;
    int getMois() const;
    int getJour() const;

    static bool estBissextile(int annee);//Bissextile = 366
    static int joursDansMois(int annee, int mois);
    bool estValide() const;

    Date operator+(int nbJours) const;       // ajoute des jours
    bool operator==(const Date& autre) const;

    //bool operator<(const Date& autre) const;  // utile pour les périodes  ????????
    //bool operator<=(const Date& autre) const; ????????????????????????????????????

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


// Class Patient 
class Patient {
private:
    string nom;
    int age;
    char sexe; 
    int numeroDossier;

public:
    Patient(const string& nom = "", int age = 0, char sexe = 'M',int numeroDossier = 0);  //  //à définir dans cpp !!!

    const string& getNom() const;
    int getAge() const;
    char getSexe() const;
    int getNumeroDossier() const;

    void setNom(const string& n);
    void setAge(int a);
    void setSexe(char s);

    bool operator==(const Patient& autre) const;  // même numéro de dossier
    friend ostream& operator<<(ostream& os, const Patient& p);
};


// Class Consultation 
class Consultation {
private:
    Medecin medecin;
    Patient patient;
    Date date;
    string diagnostic;

public:
    Consultation(const Medecin& medecin, const Patient& patient, const Date& date, const string& diagnostic = "");    //à définir dans cpp !!!

    const Medecin& getMedecin() const;
    const Patient& getPatient() const;
    const Date& getDate() const;
    const string& getDiagnostic() const;

    bool operator==(const Consultation& autre) const;  // date + médecin + patient
    friend ostream& operator<<(ostream& os, const Consultation& c);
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


// Class GestionPatients 
class GestionPatients {
private:
    vector<Patient> patients;

public:
    bool ajouter(const Patient& p);  // refuse un numéro de dossier déjà utilisé
    const Patient* chercherParDossier(int numeroDossier) const;
    bool modifier(int numeroDossier, const string& nom, int age, char sexe);  // point 11
    const vector<Patient>& getPatients() const;
    void afficherTous() const;
};

// Class GestionConsultations 
class GestionConsultations {
private:
    vector<Consultation> consultations;

public:
    // --- Base (déjà écrit comme modèle) ---
    bool medecinDisponible(const Medecin& m, const Date& d) const;        // 4  [A]
    bool reserver(const Medecin& m, const Patient& p, const Date& d, const string& diagnostic = "");                    // 6  [A]
    bool dejaInscrit(const Patient& p, const Medecin& m, const Date& d) const;                                // 12 [B]
    void afficherToutes() const;

    // --- À implémenter côté A ---
    void afficherMedecinsParDate(const Date& d) const;                    // 5
    void afficherConsultationsMedecinMois(const Medecin& m, int mois, int annee) const;               // 8
    void afficherNbConsultationsParMedecin(const vector<Medecin>& medecins) const;                      // 13
    void afficherMedecinLePlusSollicite(const vector<Medecin>& medecins) const;                      // 14

    // --- À implémenter côté B ---
    void afficherConsultationsPatientPeriode(const Patient& p, const Date& debut, const Date& fin) const;      // 7
    void afficherPatientsParDate(const Date& d) const;                    // 9
    void afficherPatientsPlusDe50AnsCardiologie() const;                  // 10
};

#endif  // GESTION_H