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
void chargerDonneesTest(GestionMedecins& gm, GestionPatients& gp, GestionConsultations& gc) {
    gm.ajouter(Medecin("Alami", "Cardiologie", 15));
    gm.ajouter(Medecin("Benani", "Pediatrie", 8));
    gm.ajouter(Medecin("Chraibi", "Dermatologie", 5));

    gp.ajouter(Patient("Karim", 62, 'M', 1001));
    gp.ajouter(Patient("Salma", 34, 'F', 1002));
    gp.ajouter(Patient("Youssef", 55, 'M', 1003));

    gc.reserver(*gm.chercherParNom("Alami"), *gp.chercherParDossier(1001), Date(2026, 12, 20), "Hypertension");
    gc.reserver(*gm.chercherParNom("Benani"), *gp.chercherParDossier(1002), Date(2026, 12, 20), "Grippe");
    // Karim a une 2e consultation le meme jour : teste l'absence de doublon
    gc.reserver(*gm.chercherParNom("Chraibi"), *gp.chercherParDossier(1001), Date(2026, 12, 20), "Eczema");
    // Youssef (55 ans) voit un dermatologue : ne doit pas sortir en cardiologie
    gc.reserver(*gm.chercherParNom("Chraibi"), *gp.chercherParDossier(1003), Date(2027, 1, 5), "Controle");
}
// SOUS-MENUS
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
void menuPatients(GestionPatients& gp) {
    int choix;
    do {
        cout << "\n--- PATIENTS ---\n"
             << "1. Ajouter un patient\n"
             << "2. Modifier un patient (question 11)\n"
             << "3. Afficher tous les patients\n"
             << "0. Retour\n";
        choix = lireEntier("Choix : ");
        switch (choix) {
            case 1: {
                string nom = lireTexte("Nom : ");
                int age = lireEntier("Age : ");
                string sexe = lireTexte("Sexe (M/F) : ");
                int num = lireEntier("Numero de dossier : ");
                if (gp.ajouter(Patient(nom, age, sexe.empty() ? 'M' : sexe[0], num)))
                    cout << "Patient ajoute.\n";
                else
                    cout << "Ce numero de dossier existe deja.\n";
                break;
            }
            case 2: {
                int num = lireEntier("Numero de dossier a modifier : ");
                string nom = lireTexte("Nouveau nom : ");
                int age = lireEntier("Nouvel age : ");
                string sexe = lireTexte("Nouveau sexe (M/F) : ");
                if (gp.modifier(num, nom, age, sexe.empty() ? 'M' : sexe[0]))
                    cout << "Patient modifie.\n";
                else
                    cout << "Patient introuvable.\n";
                break;
            }
            case 3: gp.afficherTous(); break;
            case 0: break;
            default: cout << "Choix invalide.\n";
        }
    } while (choix != 0);
}
void menuConsultations(GestionMedecins& gm, GestionPatients& gp, GestionConsultations& gc) {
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
void menuRecherches(GestionMedecins& gm, GestionPatients& gp, GestionConsultations& gc) {
    int choix;
    do {
        cout << "\n--- RECHERCHES ET STATISTIQUES ---\n"
             << "1. Medecins ayant une consultation a une date   (5)\n"
             << "2. Consultations d'un medecin sur un mois       (8)\n"
             << "3. Nombre de consultations par medecin          (13)\n"
             << "4. Medecin le plus sollicite                    (14)\n"
             << "5. Consultations d'un patient sur une periode   (7)\n"
             << "6. Patients ayant une consultation a une date   (9)\n"
             << "7. Patients > 50 ans chez un cardiologue        (10)\n"
             << "0. Retour\n";
        choix = lireEntier("Choix : ");
        switch (choix) {
            case 1: gc.afficherMedecinsParDate(lireDate("Date :")); break;
            case 2: {
                const Medecin* m = gm.chercherParNom(lireTexte("Nom du medecin : "));
                if (!m) { cout << "Medecin introuvable.\n"; break; }
                int mois = lireEntier("Mois : ");
                int annee = lireEntier("Annee : ");
                gc.afficherConsultationsMedecinMois(*m, mois, annee);
                break;
            }
            case 3: gc.afficherNbConsultationsParMedecin(gm.getMedecins()); break;
            case 4: gc.afficherMedecinLePlusSollicite(gm.getMedecins()); break;
            case 5: {
                const Patient* p = gp.chercherParDossier(lireEntier("Dossier patient : "));
                if (!p) { cout << "Patient introuvable.\n"; break; }
                Date debut = lireDate("Date de debut :");
                Date fin = lireDate("Date de fin :");
                gc.afficherConsultationsPatientPeriode(*p, debut, fin);
                break;
            }
            case 6: gc.afficherPatientsParDate(lireDate("Date :")); break;
            case 7: gc.afficherPatientsPlusDe50AnsCardiologie(); break;
            case 0: break;
            default: cout << "Choix invalide.\n";
        }
    } while (choix != 0);
}
// OPTION 5 : DEMONSTRATION DE TOUTES LES QUESTIONS DU PROJET
void titre(const string& texte) {
    cout << "\n=== " << texte << " ===\n";
}
void demonstrationProjet(GestionMedecins& gm, GestionPatients& gp, GestionConsultations& gc) {
    // On utilise les donnees de test chargees par chargerDonneesTest()
    const Medecin* alami = gm.chercherParNom("Alami");
    const Medecin* benani = gm.chercherParNom("Benani");
    const Patient* karim = gp.chercherParDossier(1001);
    const Patient* salma = gp.chercherParDossier(1002);
    if (!alami || !benani || !karim || !salma) {
        cout << "Les donnees de test sont absentes : impossible de lancer la demonstration.\n";
        return;
    }
    titre("Date : operateurs +, == et <<");
    Date d(2026, 12, 25);
    cout << d << " + 10 jours = " << d + 10 << "\n";
    cout << "28/02/2028 + 1 jour = " << Date(2028, 2, 28) + 1 << "\n";
    cout << d << " == 25/12/2026 ? " << (d == Date(2026, 12, 25) ? "oui" : "non") << "\n";
    cout << d << " == 26/12/2026 ? " << (d == Date(2026, 12, 26) ? "oui" : "non") << "\n";
    titre("Afficher un medecin, un patient, une consultation");
    cout << *alami << "\n" << *karim << "\n" << Consultation(*alami, *karim, Date(2026, 12, 20), "Hypertension") << "\n";
    titre("Un medecin est-il disponible a une date ?");
    cout << "Dr Alami le 20/12/2026 : "
         << (gc.medecinDisponible(*alami, Date(2026, 12, 20)) ? "disponible" : "occupe") << "\n";
    cout << "Dr Alami le 21/12/2026 : "
         << (gc.medecinDisponible(*alami, Date(2026, 12, 21)) ? "disponible" : "occupe") << "\n";

    titre("Medecins ayant des consultations le 20/12/2026");
    gc.afficherMedecinsParDate(Date(2026, 12, 20));

    titre("Reserver une consultation (si medecin disponible)");
    cout << "Reservation Karim / Benani le 10/01/2027 : "
         << (gc.reserver(*benani, *karim, Date(2027, 1, 10), "Controle")
                 ? "acceptee" : "refusee") << "\n";
    cout << "Reservation Salma / Benani le 10/01/2027 : "
         << (gc.reserver(*benani, *salma, Date(2027, 1, 10), "Fievre")
                 ? "acceptee" : "refusee (medecin indisponible)") << "\n";

    titre("Consultations de Karim du 01/12/2026 au 31/01/2027");
    gc.afficherConsultationsPatientPeriode(*karim, Date(2026, 12, 1), Date(2027, 1, 31));

    titre("Consultations du Dr Alami en decembre 2026");
    gc.afficherConsultationsMedecinMois(*alami, 12, 2026);

    titre("Patients ayant une consultation le 20/12/2026");
    gc.afficherPatientsParDate(Date(2026, 12, 20));

    titre("Patients de plus de 50 ans ayant consulte un cardiologue");
    gc.afficherPatientsPlusDe50AnsCardiologie();

    titre("Modifier les informations d'un patient (dossier 1003)");
    if (gp.chercherParDossier(1003)) {
        cout << "Avant : " << *gp.chercherParDossier(1003) << "\n";
        gp.modifier(1003, "Youssef Amrani", 56, 'M');
        cout << "Apres : " << *gp.chercherParDossier(1003) << "\n";
    } else {
        cout << "Patient 1003 introuvable.\n";
    }

    titre("Un patient est-il deja inscrit (date + medecin) ?");
    cout << "Karim chez Alami le 20/12/2026 : "
         << (gc.dejaInscrit(*karim, *alami, Date(2026, 12, 20)) ? "oui" : "non") << "\n";
    cout << "Salma chez Alami le 20/12/2026 : "
         << (gc.dejaInscrit(*salma, *alami, Date(2026, 12, 20)) ? "oui" : "non") << "\n";

    titre("Nombre de consultations programmees par medecin");
    gc.afficherNbConsultationsParMedecin(gm.getMedecins());

    titre("Medecin le plus sollicite");
    gc.afficherMedecinLePlusSollicite(gm.getMedecins());

    titre("Toutes les donnees");
    cout << "--- Medecins ---\n";      gm.afficherTous();
    cout << "--- Patients ---\n";      gp.afficherTous();
    cout << "--- Consultations ---\n"; gc.afficherToutes();
}
// MAIN
int main() {
    GestionMedecins gm;
    GestionPatients gp;
    GestionConsultations gc;

    chargerDonneesTest(gm, gp, gc);

    int choix;
    do {
        cout << "\n===== GESTION DES CONSULTATIONS MEDICALES =====\n"
             << "1. Medecins\n"
             << "2. Patients\n"
             << "3. Consultations\n"
             << "4. Recherches et statistiques\n"
             << "5. Projet (toutes les questions)\n"
             << "0. Quitter\n";
        choix = lireEntier("Choix : ");
        switch (choix) {
            case 1: menuMedecins(gm); break;
            case 2: menuPatients(gp); break;
            case 3: menuConsultations(gm, gp, gc); break;
            case 4: menuRecherches(gm, gp, gc); break;
            case 5: demonstrationProjet(gm, gp, gc); break;
            case 0: cout << "Au revoir.\n"; break;
            default: cout << "Choix invalide.\n";
        }
    } while (choix != 0);

    return 0;
}