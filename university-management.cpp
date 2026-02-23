#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Classe Etudiant
class Etudiant {
public:
    string nom;
    string matricule;
    string filiere;

    Etudiant() : nom(""), matricule(""), filiere("") {}

    Etudiant(string n, string m, string f) : nom(n), matricule(m), filiere(f) {}

    ~Etudiant() {}

    void setNom(string n) { nom = n; }
    string getNom() { return nom; }

    void setMatricule(string m) { matricule = m; }
    string getMatricule() { return matricule; }

    void setFiliere(string f) { filiere = f; }
    string getFiliere() { return filiere; }
};

// Classe Personnel
class Personnel {
public:
    string nom;
    string numeroEmploye;
    string departement;

    Personnel() : nom(""), numeroEmploye(""), departement("") {}

    Personnel(string n, string num, string dep) : nom(n), numeroEmploye(num), departement(dep) {}

    ~Personnel() {}

    void setNom(string n) { nom = n; }
    string getNom() { return nom; }

    void setNumeroEmploye(string num) { numeroEmploye = num; }
    string getNumeroEmploye() { return numeroEmploye; }

    void setDepartement(string dep) { departement = dep; }
    string getDepartement() { return departement; }
};

// Classe Cours
class Cours {
public:
    string nom;
    string departement;
    string niveau;
    Personnel* enseignant;

    Cours() : nom(""), departement(""), niveau(""), enseignant(nullptr) {}

    Cours(string n, string dep, string niv, Personnel* ens) : nom(n), departement(dep), niveau(niv), enseignant(ens) {}

    ~Cours() {}

    void setNom(string n) { nom = n; }
    string getNom() { return nom; }

    void setDepartement(string dep) { departement = dep; }
    string getDepartement() { return departement; }

    void setNiveau(string niv) { niveau = niv; }
    string getNiveau() { return niveau; }

    void setEnseignant(Personnel* ens) { enseignant = ens; }
    Personnel* getEnseignant() { return enseignant; }
};

// Classe Inscription
class Inscription {
public:
    Etudiant* etudiant;
    Cours* cours;
    bool valide;

    Inscription() : etudiant(nullptr), cours(nullptr), valide(false) {}

    Inscription(Etudiant* e, Cours* c) : etudiant(e), cours(c), valide(false) {}

    ~Inscription() {}

    void valider() { valide = true; }

    void afficherInscription() {
        if (etudiant && cours) {
            cout << "Etudiant: " << etudiant->getNom() << " inscrit au cours: " << cours->getNom() << endl;
            cout << "Validation: " << (valide ? "Validée" : "Non validée") << endl;
        }
    }
};

// Classe Note
class Note {
public:
    Etudiant* etudiant;
    Cours* cours;
    float valeur;

    Note() : etudiant(nullptr), cours(nullptr), valeur(0) {}

    Note(Etudiant* e, Cours* c, float v) : etudiant(e), cours(c), valeur(v) {}

    ~Note() {}

    void setValeur(float v) { valeur = v; }
    float getValeur() { return valeur; }

    void afficherNote() {
        if (etudiant && cours) {
            cout << "Note de " << etudiant->getNom() << " pour le cours " << cours->getNom() << ": " << valeur << endl;
        }
    }
};

// Classe Absence
class Absence {
public:
    Etudiant* etudiant;
    Cours* cours;
    int nbAbsences;

    Absence() : etudiant(nullptr), cours(nullptr), nbAbsences(0) {}

    Absence(Etudiant* e, Cours* c, int n) : etudiant(e), cours(c), nbAbsences(n) {}

    ~Absence() {}

    void setNbAbsences(int n) { nbAbsences = n; }
    int getNbAbsences() { return nbAbsences; }

    void afficherAbsence() {
        if (etudiant && cours) {
            cout << "Absences de " << etudiant->getNom() << " pour le cours " << cours->getNom() << ": " << nbAbsences << endl;
        }
    }
};

int main() {
    vector<Etudiant> etudiants;
    vector<Personnel> personnels;
    vector<Cours> cours;
    vector<Inscription> inscriptions;
    vector<Note> notes;
    vector<Absence> absences;

    int choix;
    do {
        cout << "\nMenu Principal:\n";
        cout << "1. Gestion des Etudiants\n";
        cout << "2. Gestion du Personnel Universitaire\n";
        cout << "3. Gestion des Cours\n";
        cout << "4. Inscriptions aux Cours\n";
        cout << "5. Gestion des Notes\n";
        cout << "6. Gestion des Absences\n";
        cout << "0. Quitter\n";
        cout << "Choisissez une option: ";
        cin >> choix;

        if (choix == 1) {
            int subChoice;
            cout << "\nGestion des Etudiants:\n";
            cout << "1. Ajouter un Etudiant\n";
            cout << "2. Modifier un Etudiant\n";
            cout << "3. Supprimer un Etudiant\n";
            cout << "4. Rechercher un Etudiant\n";
            cout << "Choisissez une option: ";
            cin >> subChoice;

            if (subChoice == 1) {
                string nom, matricule, filiere;
                cout << "Nom: "; cin >> nom;
                cout << "Matricule: "; cin >> matricule;
                cout << "Filiere: "; cin >> filiere;
                etudiants.push_back(Etudiant(nom, matricule, filiere));
            }
            else if (subChoice == 2) {
                string matricule;
                cout << "Matricule de l'Etudiant à modifier: "; cin >> matricule;
                for (auto& etudiant : etudiants) {
                    if (etudiant.getMatricule() == matricule) {
                        string nom, filiere;
                        cout << "Nouveau Nom: "; cin >> nom;
                        cout << "Nouvelle Filiere: "; cin >> filiere;
                        etudiant.setNom(nom);
                        etudiant.setFiliere(filiere);
                        break;
                    }
                }
            }
            else if (subChoice == 3) {
                string matricule;
                cout << "Matricule de l'Etudiant à supprimer: "; cin >> matricule;
                for (auto it = etudiants.begin(); it != etudiants.end(); ++it) {
                    if (it->getMatricule() == matricule) {
                        etudiants.erase(it);
                        break;
                    }
                }
            }
            else if (subChoice == 4) {
                string matricule;
                cout << "Matricule de l'Etudiant à rechercher: "; cin >> matricule;
                for (auto& etudiant : etudiants) {
                    if (etudiant.getMatricule() == matricule) {
                        cout << "Nom: " << etudiant.getNom() << ", Filière: " << etudiant.getFiliere() << endl;
                    }
                }
            }
        }

        else if (choix == 2) {
            int subChoice;
            cout << "\nGestion du Personnel Universitaire:\n";
            cout << "1. Ajouter un Personnel\n";
            cout << "2. Modifier un Personnel\n";
            cout << "3. Supprimer un Personnel\n";
            cout << "4. Rechercher un Personnel\n";
            cout << "Choisissez une option: ";
            cin >> subChoice;

            if (subChoice == 1) {
                string nom, numEmploye, departement;
                cout << "Nom: "; cin >> nom;
                cout << "Numéro d'Employé: "; cin >> numEmploye;
                cout << "Département: "; cin >> departement;
                personnels.push_back(Personnel(nom, numEmploye, departement));
            }
            else if (subChoice == 2) {
                string numEmploye;
                cout << "Numéro de l'Employé à modifier: "; cin >> numEmploye;
                for (auto& pers : personnels) {
                    if (pers.getNumeroEmploye() == numEmploye) {
                        string nom, departement;
                        cout << "Nouveau Nom: "; cin >> nom;
                        cout << "Nouveau Département: "; cin >> departement;
                        pers.setNom(nom);
                        pers.setDepartement(departement);
                        break;
                    }
                }
            }
            else if (subChoice == 3) {
                string numEmploye;
                cout << "Numéro de l'Employé à supprimer: "; cin >> numEmploye;
                for (auto it = personnels.begin(); it != personnels.end(); ++it) {
                    if (it->getNumeroEmploye() == numEmploye) {
                        personnels.erase(it);
                        break;
                    }
                }
            }
            else if (subChoice == 4) {
                string numEmploye;
                cout << "Numéro de l'Employé à rechercher: "; cin >> numEmploye;
                for (auto& pers : personnels) {
                    if (pers.getNumeroEmploye() == numEmploye) {
                        cout << "Nom: " << pers.getNom() << ", Département: " << pers.getDepartement() << endl;
                    }
                }
            }
        }

        else if (choix == 3) {
            int subChoice;
            cout << "\nGestion des Cours:\n";
            cout << "1. Ajouter un Cours\n";
            cout << "2. Modifier un Cours\n";
            cout << "3. Supprimer un Cours\n";
            cout << "4. Rechercher un Cours\n";
            cout << "Choisissez une option: ";
            cin >> subChoice;

            if (subChoice == 1) {
                string nom, departement, niveau;
                cout << "Nom du Cours: "; cin >> nom;
                cout << "Département: "; cin >> departement;
                cout << "Niveau: "; cin >> niveau;

                // Sélection de l'enseignant
                cout << "Choisir un enseignant (entrez le numéro de l'employé): ";
                string numEmploye;
                cin >> numEmploye;
                Personnel* enseignant = nullptr;
                for (auto& pers : personnels) {
                    if (pers.getNumeroEmploye() == numEmploye) {
                        enseignant = &pers;
                        break;
                    }
                }
                if (enseignant != nullptr) {
                    cours.push_back(Cours(nom, departement, niveau, enseignant));
                } else {
                    cout << "Enseignant non trouvé!" << endl;
                }
            }
            else if (subChoice == 2) {
                string nomCours;
                cout << "Nom du Cours à modifier: "; cin >> nomCours;
                for (auto& c : cours) {
                    if (c.getNom() == nomCours) {
                        string nom, departement, niveau;
                        cout << "Nouveau Nom: "; cin >> nom;
                        cout << "Nouveau Département: "; cin >> departement;
                        cout << "Nouveau Niveau: "; cin >> niveau;
                        c.setNom(nom);
                        c.setDepartement(departement);
                        c.setNiveau(niveau);
                        break;
                    }
                }
            }
            else if (subChoice == 3) {
                string nomCours;
                cout << "Nom du Cours à supprimer: "; cin >> nomCours;
                for (auto it = cours.begin(); it != cours.end(); ++it) {
                    if (it->getNom() == nomCours) {
                        cours.erase(it);
                        break;
                    }
                }
            }
            else if (subChoice == 4) {
                string nomCours;
                cout << "Nom du Cours à rechercher: "; cin >> nomCours;
                for (auto& c : cours) {
                    if (c.getNom() == nomCours) {
                        cout << "Nom: " << c.getNom() << ", Département: " << c.getDepartement() << ", Niveau: " << c.getNiveau() << endl;
                    }
                }
            }
        }

        else if (choix == 4) {
            int subChoice;
            cout << "\nInscriptions aux Cours:\n";
            cout << "1. Ajouter une Inscription\n";
            cout << "2. Valider une Inscription\n";
            cout << "3. Afficher les Inscriptions\n";
            cout << "Choisissez une option: ";
            cin >> subChoice;

            if (subChoice == 1) {
                string matriculeEtudiant, nomCours;
                cout << "Entrez le matricule de l'etudiant: ";
                cin >> matriculeEtudiant;
                cout << "Entrez le nom du cours: ";
                cin >> nomCours;

                Etudiant* etudiant = nullptr;
                Cours* coursInscription = nullptr;

                for (auto& e : etudiants) {
                    if (e.getMatricule() == matriculeEtudiant) {
                        etudiant = &e;
                        break;
                    }
                }

                for (auto& c : cours) {
                    if (c.getNom() == nomCours) {
                        coursInscription = &c;
                        break;
                    }
                }

                if (etudiant && coursInscription) {
                    inscriptions.push_back(Inscription(etudiant, coursInscription));
                    cout << "Inscription ajoutée!" << endl;
                } else {
                    cout << "Etudiant ou Cours non trouvé!" << endl;
                }
            }
            else if (subChoice == 2) {
                string matriculeEtudiant, nomCours;
                cout << "Entrez le matricule de l'etudiant: ";
                cin >> matriculeEtudiant;
                cout << "Entrez le nom du cours: ";
                cin >> nomCours;

                for (auto& inscription : inscriptions) {
                    if (inscription.etudiant->getMatricule() == matriculeEtudiant &&
                        inscription.cours->getNom() == nomCours) {
                        inscription.valider();
                        cout << "Inscription validée!" << endl;
                        break;
                    }
                }
            }
            else if (subChoice == 3) {
                for (auto& inscription : inscriptions) {
                    inscription.afficherInscription();
                }
            }
        }

        else if (choix == 5) {
            int subChoice;
            cout << "\nGestion des Notes:\n";
            cout << "1. Ajouter une Note\n";
            cout << "2. Afficher les Notes\n";
            cout << "Choisissez une option: ";
            cin >> subChoice;

            if (subChoice == 1) {
                string matriculeEtudiant, nomCours;
                float note;
                cout << "Entrez le matricule de l'etudiant: ";
                cin >> matriculeEtudiant;
                cout << "Entrez le nom du cours: ";
                cin >> nomCours;
                cout << "Entrez la note: ";
                cin >> note;

                Etudiant* etudiant = nullptr;
                Cours* coursNote = nullptr;

                for (auto& e : etudiants) {
                    if (e.getMatricule() == matriculeEtudiant) {
                        etudiant = &e;
                        break;
                    }
                }

                for (auto& c : cours) {
                    if (c.getNom() == nomCours) {
                        coursNote = &c;
                        break;
                    }
                }

                if (etudiant && coursNote) {
                    notes.push_back(Note(etudiant, coursNote, note));
                    cout << "Note ajoutée!" << endl;
                } else {
                    cout << "Etudiant ou Cours non trouvé!" << endl;
                }
            }
            else if (subChoice == 2) {
                for (auto& note : notes) {
                    note.afficherNote();
                }
            }
        }

        else if (choix == 6) {
            int subChoice;
            cout << "\nGestion des Absences:\n";
            cout << "1. Ajouter une Absence\n";
            cout << "2. Afficher les Absences\n";
            cout << "Choisissez une option: ";
            cin >> subChoice;

            if (subChoice == 1) {
                string matriculeEtudiant, nomCours;
                int nbAbsences;
                cout << "Entrez le matricule de l'etudiant: ";
                cin >> matriculeEtudiant;
                cout << "Entrez le nom du cours: ";
                cin >> nomCours;
                cout << "Entrez le nombre d'absences: ";
                cin >> nbAbsences;

                Etudiant* etudiant = nullptr;
                Cours* coursAbsence = nullptr;

                for (auto& e : etudiants) {
                    if (e.getMatricule() == matriculeEtudiant) {
                        etudiant = &e;
                        break;
                    }
                }

                for (auto& c : cours) {
                    if (c.getNom() == nomCours) {
                        coursAbsence = &c;
                        break;
                    }
                }

                if (etudiant && coursAbsence) {
                    absences.push_back(Absence(etudiant, coursAbsence, nbAbsences));
                    cout << "Absence ajoutée!" << endl;
                } else {
                    cout << "Etudiant ou Cours non trouvé!" << endl;
                }
            }
            else if (subChoice == 2) {
                for (auto& absence : absences) {
                    absence.afficherAbsence();
                }
            }
        }

    } while (choix != 0);

    return 0;
}