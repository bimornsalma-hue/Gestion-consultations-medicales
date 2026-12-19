#include "gestion.h"

using namespace std;
Date::Date(int annee, int mois, int jour){
    this -> annee = annee;
    this -> mois = mois;
    this -> jour = jour;
}
int Date::getAnnee() const { return annee; }
int Date::getMois() const { return mois; }
int Date::getJour() const { return jour; }

// l'annee est bissextile si : 
// 1) divisible par 4 seulement
// 2) divisible par 400 seulement
// 3) divisible par 4, 100 et 400
// 4) divisible par 400 et 100
// sinon elle est seculaire (non bissextile) fevrier a 28 jours
bool Date::estBissextile(int annee) {
    return (annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0);
}

// on veut savoir le nombre de jours dans un mois donné avec la verification si l'année 
// est bissextile (fevrier = 29) ou non bissextile (fevrier = 28) 
int Date::joursDansMois(int annee, int mois) {
    // Tableau des durées des mois pour une année non bissextile.
    static const int jours[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mois == 2 && estBissextile(annee)) return 29;
    return jours[mois - 1];
}

// Vérifie que la date représentée par l'objet est une date réelle du calendrier.
bool Date::estValide() const {
    if (annee < 1 || mois < 1 || mois > 12 || jour < 1) return false;
    return jour <= joursDansMois(annee, mois);
}
Date Date::operator+(int nbJours) const {
    Date r(*this); // Constructeur de recopie : r est une copie de la date courante,

    // On avance d'un jour à la fois, nbJours fois.
    for (int i = 0; i < nbJours; i++) {
        r.jour++; // Passe au jour suivant.

        // Si on dépasse la fin du mois, on passe au 1er du mois suivant.
        if (r.jour > joursDansMois(r.annee, r.mois)) {
            r.jour = 1;
            r.mois++;

            // Si on dépasse décembre, on passe au 1er janvier de l'année suivante.
            if (r.mois > 12) {
                r.mois = 1;
                r.annee++;
            }
        }
    }
    return r;
}

bool Date::operator==(const Date& autre) const {
    return annee == autre.annee && mois == autre.mois && jour == autre.jour;
}

bool Date::operator<(const Date& autre) const {
    if (annee != autre.annee) {
        return annee < autre.annee;
    }
    if (mois != autre.mois) {
        return mois < autre.mois;
    }
    return jour < autre.jour;
}

bool Date::operator<=(const Date& autre) const { 
    return *this < autre || *this == autre; 
}
ostream& operator<<(ostream& os, const Date& d) {
    // ? => if  : => else
    os << (d.jour < 10 ? "0" : "") << d.jour << "/" << (d.mois < 10 ? "0" : "") << d.mois << "/" << d.annee;
    return os;
}
Medecin::Medecin(const string& nom, const string& specialisation, int experience){
    this -> nom = nom;
    this -> specialisation = specialisation;
    this -> experience = experience;
}
    
const string& Medecin::getNom() const { return nom; }
const string& Medecin::getSpecialisation() const { return specialisation; }
int Medecin::getExperience() const { return experience; }

bool Medecin::operator==(const Medecin& autre) const {
    return nom == autre.nom && specialisation == autre.specialisation;
}

ostream& operator<<(ostream& os, const Medecin& m) {
    os << "Dr " << m.nom << " (" << m.specialisation << ", " << m.experience << " ans d'experience)";
    return os;
}
//  GESTION MEDECINS
void GestionMedecins::ajouter(const Medecin& m) { 
    medecins.push_back(m); 
}

const Medecin* GestionMedecins::chercherParNom(const string& nom) const {
    for (const Medecin& m : medecins)
        if (m.getNom() == nom) return &m;
    return nullptr;
}

const vector<Medecin>& GestionMedecins::getMedecins() const { 
    return medecins; 
}

void GestionMedecins::afficherTous() const {
    if (medecins.empty()) cout << "Aucun medecin enregistre.\n";
    for (const Medecin& m : medecins) cout << " - " << m << "\n";
}
// GESTION CONSULTATIONS
// Question 4
bool GestionConsultations::medecinDisponible(const Medecin& m, const Date& d) const {
    for (const Consultation& c : consultations)
        if (c.getMedecin() == m && c.getDate() == d) return false;
    return true;
}
// Question 5:on cherche les medcins avec des consultations dans une date entrée avec la condition s'ils sont déjà affiches ou non
void GestionConsultations::afficherMedecinsParDate(const Date& d) const {
    vector<Medecin> dejaAffiches;
    for (const Consultation& c : consultations) {
        if (c.getDate() == d) {
            // Le médecin a-t-il déjà été affiché ?
            bool dejaVu = false;
            for (const Medecin& m : dejaAffiches) {
                if (m == c.getMedecin()) {
                    dejaVu = true;
                    break;
                }
            }
            if (!dejaVu) {
                cout << " - " << c.getMedecin() << "\n";
                dejaAffiches.push_back(c.getMedecin());
            }
        }
    }
    if (dejaAffiches.empty())
        cout << "Aucun medecin n'a de consultation a cette date.\n";
}

// Question 6 : reserver seulement si le medecin est disponible
bool GestionConsultations::reserver(const Medecin& m, const Patient& p, const Date& d, const string& diagnostic) {
    if (!medecinDisponible(m, d)) return false;
    consultations.push_back(Consultation(m, p, d, diagnostic));
    return true;
}
// Question 8 : consultations d'un medecin pendant un mois donne
void GestionConsultations::afficherConsultationsMedecinMois(const Medecin& m, int mois, int annee) const {
    int compteur = 0;
    for (const Consultation& c : consultations) {
        if (c.getMedecin() == m && c.getDate().getMois() == mois && c.getDate().getAnnee() == annee) {
            cout << " - " << c << "\n";
            compteur++;
        }
    }
    if (compteur == 0)
        cout << "Aucune consultation pour ce medecin ce mois-la.\n";
}

// Question 13 : nombre de consultations programmees pour chaque medecin
void GestionConsultations::afficherNbConsultationsParMedecin(const vector<Medecin>& medecins) const {
    if (medecins.empty()) {
        cout << "Aucun medecin enregistre.\n";
        return;
    }
    for (const Medecin& m : medecins) {
        int compteur = 0;
        for (const Consultation& c : consultations)
            if (c.getMedecin() == m) compteur++;
        cout << " - " << m << " : " << compteur << " consultation(s)\n";
    }
}

// Question 14 : medecin le plus sollicite (interpretation de l'enonce :
// une consultation n'ayant qu'un seul medecin, on cherche le medecin qui a le plus grand nombre de consultations)
void GestionConsultations::afficherMedecinLePlusSollicite(const vector<Medecin>& medecins) const {
    if (medecins.empty() || consultations.empty()) {
        cout << "Aucune donnee disponible.\n";
        return;
    }
    int maxNb = -1;
    const Medecin* meilleur = nullptr;
    for (const Medecin& m : medecins) {
        int nb = 0;
        for (const Consultation& c : consultations)
            if (c.getMedecin() == m) nb++;
        if (nb > maxNb) {
            maxNb = nb;
            meilleur = &m;
        }
    }
    cout << "Medecin le plus sollicite : " << *meilleur << " (" << maxNb << " consultation(s))\n";
    for (const Consultation& c : consultations)
        if (c.getMedecin() == *meilleur) cout << " - " << c << "\n";
}

void GestionConsultations::afficherToutes() const {
    if (consultations.empty()) cout << "Aucune consultation.\n";
    for (const Consultation& c : consultations) cout << " - " << c << "\n";
}