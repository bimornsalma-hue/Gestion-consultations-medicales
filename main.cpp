#include <limits>

#include "gestion.h"

using namespace std;
// FONCTIONS DE SAISIE
int lireEntier(const string& message) {
    while (true) {
        cout << message;
        string ligne;
        getline(cin, ligne);
        try {
            size_t pos;
            int v = stoi(ligne, &pos);
            if (pos == ligne.size()) return v;
        } catch (...) {
        }
        cout << "Entree invalide, recommencez.\n";
    }
}

string lireTexte(const string& message) {
    cout << message;
    string s;
    getline(cin, s);
    return s;
}

Date lireDate(const string& message) {
    while (true) {
        cout << message << "\n";
        int j = lireEntier("  Jour  : ");
        int m = lireEntier("  Mois  : ");
        int a = lireEntier("  Annee : ");
        Date d(a, m, j);
        if (d.estValide()) return d;
        cout << "Date invalide, recommencez.\n";
    }
}
// DONNEES DE TEST (question 15)
void chargerDonneesTest(GestionMedecins& gm, GestionPatients& gp,
                        GestionConsultations& gc) {
    gm.ajouter(Medecin("EL Jadid", "Cardiologie", 15));
    gm.ajouter(Medecin("EL Mourabiti", "Pediatrie", 8));
    gm.ajouter(Medecin("Rbati", "Dermatologie", 5));

    gp.ajouter(Patient("Saida", 62, 'M', 1001));
    gp.ajouter(Patient("Salma", 34, 'F', 1002));
    gp.ajouter(Patient("Malak", 55, 'F', 1003));

    gc.reserver(*gm.chercherParNom("EL Jadid"), *gp.chercherParDossier(1001),
                Date(2026, 12, 20), "Hypertension");
    gc.reserver(*gm.chercherParNom("Rbati"), *gp.chercherParDossier(1002),
                Date(2026, 12, 20), "Grippe");
    // Karim a une 2e consultation le meme jour : teste l'absence de doublon
    gc.reserver(*gm.chercherParNom("EL Mourabiti"), *gp.chercherParDossier(1001),
                Date(2026, 12, 20), "Eczema");
    // Youssef (55 ans) voit un dermatologue : ne doit pas sortir en cardiologie
    gc.reserver(*gm.chercherParNom("Rbati"), *gp.chercherParDossier(1003),
                Date(2027, 1, 5), "Controle");
}
//  SOUS-MENUS
void menuMedecins(GestionMedecins& gm) {
    int choix;
    do {
        cout << "\n--- MEDECINS ---\n"
             << "1. Ajouter un medecin\n"
             << "2. Afficher tous les medecins\n"
             << "0. Retour\n";
        choix = lireEntier("Choix : ");
        switch (choix) {
            case 1: {
                string nom = lireTexte("Nom : ");
                string spec = lireTexte("Specialisation : ");
                int exp = lireEntier("Experience (annees) : ");
                gm.ajouter(Medecin(nom, spec, exp));
                cout << "Medecin ajoute.\n";
                break;
            }
            case 2: gm.afficherTous(); break;
            case 0: break;
            default: cout << "Choix invalide.\n";
        }
    } while (choix != 0);
}
void menuConsultations(GestionMedecins& gm, GestionPatients& gp,
                       GestionConsultations& gc) {
    int choix;
    do {
        cout << "\n--- CONSULTATIONS ---\n"
             << "1. Reserver une consultation (questions 4, 6, 12)\n"
             << "2. Afficher toutes les consultations\n"
             << "3. Medecin disponible a une date ? (question 4)\n"
             << "0. Retour\n";
        choix = lireEntier("Choix : ");
        switch (choix) {
            case 1: {
                const Medecin* m = gm.chercherParNom(lireTexte("Nom du medecin : "));
                const Patient* p = gp.chercherParDossier(lireEntier("Dossier patient : "));
                if (!m || !p) { cout << "Medecin ou patient introuvable.\n"; break; }
                Date d = lireDate("Date de la consultation :");
                if (gc.dejaInscrit(*p, *m, d)) { cout << "Patient deja inscrit.\n"; break; }
                string diag = lireTexte("Diagnostic (optionnel) : ");
                if (gc.reserver(*m, *p, d, diag)) cout << "Consultation reservee.\n";
                else cout << "Medecin indisponible a cette date.\n";
                break;
            }
            case 2: gc.afficherToutes(); break;
            case 3: {
                const Medecin* m = gm.chercherParNom(lireTexte("Nom du medecin : "));
                if (!m) { cout << "Medecin introuvable.\n"; break; }
                Date d = lireDate("Date :");
                cout << (gc.medecinDisponible(*m, d) ? "Disponible.\n" : "Occupe.\n");
                break;
            }
            case 0: break;
            default: cout << "Choix invalide.\n";
        }
    } while (choix != 0);
}


