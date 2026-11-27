#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstddef>
#include <ctime>
#include <sstream>
#include <limits>

struct ToDo {
    std::string text;
    bool done = false;
    std::string faellig_am;     //Format: JJJJ-MM-TT
};
// Deklaration der Funktionen 
std::string dline_warning(const ToDo& todo);

void todos_add(std::vector<ToDo>& todos);

void show_todos(const std::vector<ToDo>& todos);

void todos_done(std::vector<ToDo>& todos);

void todos_delete(std::vector<ToDo>& todos);

void todos_load(std::vector<ToDo>& todos);

void todos_save(const std::vector<ToDo>& todos);


// Definition der Funktionen
std::string dline_warning(const ToDo& todo) {
    if (todo.done) {
        return "";
    }

    std::tm dline = {};
    std::tm today = {};

    std::time_t actual_time = std::time(nullptr);
    std::tm* local_time = std::localtime(&actual_time);

    if (local_time == nullptr) {
        return "";
    }

    today = *local_time;

    char trennzeichen;

    std::istringstream input(todo.faellig_am);

    input >> dline.tm_year
          >> trennzeichen
          >> dline.tm_mon
          >> trennzeichen
          >> dline.tm_mday;

    if (input.fail()) {
        return " [UNGUELTIGES DATUM]";
    }

    dline.tm_year -= 1900;
    dline.tm_mon -= 1;

    dline.tm_hour = 12;
    dline.tm_min = 0;
    dline.tm_sec = 0;
    dline.tm_isdst = -1;

    today.tm_hour = 12;
    today.tm_min = 0;
    today.tm_sec = 0;
    today.tm_isdst = -1;

    /*
    std::cout << dline.tm_year << '\n';
    std::cout << dline.tm_mon << '\n';
    std::cout << dline.tm_mday << '\n';
    
    std::cout << today.tm_year << '\n';
    std::cout << today.tm_mon << '\n';
    std::cout << today.tm_mday << '\n';
    */

    std::time_t frist_zeit = std::mktime(&dline);
    std::time_t heute_zeit = std::mktime(&today);

    double seconds = std::difftime(frist_zeit, heute_zeit);
    
    int days = static_cast<int>(seconds / (60 * 60 * 24));
    
    if (days < 0) {
        return " [UEBERFAELLIG]";
    }

    if (days == 0) {
        return " [HEUTE FAELLIG]";
    }

    if (days <= 7) {
        return " [BALD FAELLIG]";
    }

    return "";
}

// Funktion zum abrufen der Kurz-Anleitung
void show_info() {
    std::ifstream file("anleitung_todos_app.txt");
    
    if (!file.is_open()) {
        std::cout << "Die Datei konnte nicht geöffnet werden!\n";
        return;
    }
    std::string row;
    
    while (std::getline(file, row)) {
        std::cout << row << "\n";
    }
}


void todos_save(const std::vector<ToDo>& todos) {
    std::ofstream file("todos_list.txt");

    if (!file) {
        std::cout << "Datei konnte nicht zum Schreiben geoeffnet werden.\n";
        return;
    }
    for (const ToDo& todo :todos) {
        file << todo.done << "|" << todo.faellig_am << "|" << todo.text << '\n';
    }
}

void todos_load(std::vector<ToDo>& todos) {
    std::ifstream file("todos_list.txt");

    if (!file) {
        return;
    }

    std::string row; // row für zeile col für spalte

    while (std::getline(file, row)) {
        std::size_t erstes_trennzeichen = row.find('|');

        if (erstes_trennzeichen == std::string::npos) {
            continue;
        }

        std::size_t zweites_trennzeichen =
            row.find('|', erstes_trennzeichen + 1);

        if (zweites_trennzeichen == std::string::npos) {
            continue;
        }

        ToDo todo;

        todo.done =
            (row.substr(0, erstes_trennzeichen) == "1");

        todo.faellig_am =
            row.substr(
                erstes_trennzeichen + 1,
                zweites_trennzeichen - erstes_trennzeichen - 1
            );

        todo.text =
            row.substr(zweites_trennzeichen + 1);

        todos.push_back(todo);
    }
}


void todos_add(std::vector<ToDo>& todos) {
    ToDo new_todo;      // lokale variable deklarieren für eine neu aufgabe
    // Text abfrage
    std::cout << "Neue Aufgabe: ";
    std::cin.ignore(); // ignorieren des vorheriegen zeilen umbruch von der eingabe
    std::getline(std::cin, new_todo.text); // liest den kompletten Text, auch mit Leerzeichen.
    std::cout << "Faellig am (JJJJ-MM-TT): ";
    std::getline(std::cin, new_todo.faellig_am);
    todos.push_back(new_todo); // neue aufgabe hinten an der todoliste anhängen
}

void show_todos(const std::vector<ToDo>& todos) {
    if (todos.empty()) {
        std::cout << "Keine Aufgaben vorhanden.\n";
        return;
    }

    for (std::size_t i = 0; i < todos.size(); i++) {
        std::cout << "Aufgabe " << i + 1 << ". " << std::endl;
        
        if (todos[i].done) {
            std::cout << "[X] ";
        } else {
            std::cout << "[ ] ";
        }
        std::cout << todos[i].text << " (faellig: " << todos[i].faellig_am << ")" << dline_warning(todos[i]) << "\n";
    }
}

void todos_done(std::vector<ToDo>& todos) {
    std::size_t number;

    std::cout << "welche aufgabe soll als erldigt makiert werden? ";
    std::cin >> number;
    
    if (number >= 1 && number  <= todos.size()) {
        todos[number -1].done = true;
        std::cout << "Aufgabe wurde erledigt.\n";

        show_todos(todos);
    } else {
        std::cout << "ungueltige Aufgaben-Nr.\n";
    }
}

void todos_delete(std::vector<ToDo>& todos) {
    if (todos.empty()) {
        std::cout << "Aufgabenliste ist leer!\n";
        return;
    }

    std::size_t number;

    while (true) {
        show_todos(todos);

        std::cout << "\nWelche Aufgabe soll geloescht werden? ";
        std::cout << "(0 = Abrechen)\n";
        std::cin >> number;

        if (number == 0) {
            std::cout << "Loeschen abgebrochen.\n";
            return;
        }
        
        if (number <= todos.size()) {
            todos.erase(todos.begin() + (number - 1));
            std::cout << "Aufgabe wurde geloescht.\n";

            if (todos.empty()) {
                std::cout << "Keine Aufgaben mehr vorhanden.\n";
                return;
            }
        } else {
            std::cout << "Ungueltige Aufgaben-Nr.\n";
        }
    }
}

int main() {
    std::vector<ToDo> todos;
    todos_load(todos);


    int menu = 0;

    while (menu != 6) {
        std::cout << "\n=== To-Do-liste ===\n";
        std::cout << "1. Aufgaben hinzufuegen\n";
        std::cout << "2. Aufgaben anzeigen\n";
        std::cout << "3. Aufgabe abhaken\n";
        std::cout << "4. Aufgabe löschen\n";
        std::cout << "5. Anleitung anzeigen\n";
        std::cout << "6. Beenden\n";
        std::cout << "Menue auswahl: ";
        
        if (!(std::cin >> menu)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
            std::cout << "Ungueltige Eingabe, Bitte eine Zahl eingeben!\n";
            continue;
        }

        if (menu >= 1 && menu <= 6) {
            switch (menu) {
                case 1:
                    todos_add(todos);
                    break;
            
                case 2:
                    show_todos(todos);
                    break;
            
                case 3:
                    todos_done(todos);
                    break;
            
                case 4:
                    todos_delete(todos);
                    break;

                case 5:
                    show_info();
                    break;

                case 6:
                    todos_save(todos);
                    std::cout << "Programm wird beendet.\n";
                    break;
            
                default:
                    std::cout << "ungueltige Auswahl.\n";
                    break;
            }
        } else {
            std::cout << "Ungueltige Auswahl. Bitte 1 bis 6 eingeben!\n";
        }
    }
}