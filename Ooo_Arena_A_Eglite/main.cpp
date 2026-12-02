#include <iostream>
#include <string>
#include "QuestSystem.h"

using namespace std; // atver standarta nosaukumvietu
using namespace Ooo; // atver spēles nosaukumvietu

int lasitInt(string prompt, int minVal, int maxVal) { //lai nolasītu skaitļus
    int x;
    while(true){ // cikls atkārtojas līdz ievade ir pareiza
        cout<< prompt; //izprintē jautājumu tajam kas spēlē spēli
        cin>> x;
        if (!cin.good()) { //pārbauda vai netika ievadīti burti jo promptam vajag tikai ciparu
            cout << "You need to enter a number to continue.\n";
            cin.clear();
            cin.ignore(256, '\n'); // iztīra atlikušos simbolus
        }else if (x < minVal ||x > maxVal) { //pārbauda vai skaitlis ir atļautajās robežās jo ir tikai 10 numuri no kuriem izvēlēties
            cout << "That's can't be right... (" << minVal << "-" << maxVal << ")!\n";
            cin.ignore(256, '\n'); //iztīra rindas beigas
        } else { // ja tas ko ievadīja spēlētajs ir derīgi
            cin.ignore(256, '\n'); // notīra jaunas rindas simbolu
            return x; // atgriež ievadīto skaitli
        }
    }}

void printetMenu(){
    cout << "\n~~> Ooo Arena <~~\n"
         << "1. Recruit hero        6. Ice kingdom dungeon\n"
         << "2. Show party          7. Battle log\n"
         << "3. Sort party          8. Quest board\n"
         << "4. Goose shop          9. Save & Report\n"
         << "5. Backpack items      10. Load save\n"
         << "0. Exit\n";
}

int main(int argc, char** argv) { // galvenā funkcija ar komandrindas argumentiem
    QuestSystem game; // izveido spēles objektu
    string saveFile = "party.dat"; // noklusētais fails kurā saglabājas spēles
    if (argc >= 2) { // pārbauda vai programmā ir padots arguments
        saveFile= argv[1]; // izmanto pirmo argumentu kā faila nosaukumu
        try {game.loadPartyBinary(saveFile); } // mēģina uzreiz ielādēt norādīto failu
        catch (const char* err) {cerr<< "Auto-load: " << err << endl; } // parāda ziņojumu ja fails vēl neeksistē
    }

    int choice = -1; // sākuma izvēles mainīgais
    while (choice != 0) { // sākās loop kurš nosaka kad rādās tās spēļu izvēles
        printetMenu();
        choice = lasitInt("Choice: ", 0, 10); // nolasa to ciparu kurš ievadīts
        try {
            switch (choice) {
                case 1: { // pievieno jaunu varoni
                    cout << "1-Finn, 2-Jake\n"; // piedāvā divas klases vai nu Finn vai Jake
                    int cls = lasitInt("Class (1-2): ", 1, 2); // nolasa klases numuru
                    cout << "Hero name (1-30 characters): ";
                    string name;
                    getline(cin, name); // nolasa vārdu ar atstarpēm
                    cout << "Kingdom (0-Candy, 1-Ice, 2-Fire, 3-Lumpy): "; // parāda kingdom kodus
                    int k = lasitInt("", 0, 3); // nolasa kodu
                    game.recruitHero(cls, name, (Kingdom)k); // izsauc pievienošanas metodi
                    break;
                }
                case 2: game.printParty(); break; //komanda
                case 3: game.sortParty(); game.printParty(); break; //komandas kartošana
                case 4: //veikals
                    cout << "Gold: " << game.getGold()
                         << " | 1.Potion(15g) 2.Pie(25g) 3.Elixir(40g)\n";
                    game.visitShop(lasitInt("Buy (1-3): ", 1, 3)); // pērk preci
                    break;
                case 5: { //soma
                    game.printParty();
                    if (game.getPartySize() == 0) break; // iziet ja komanda tukša
                    int hIdx = lasitInt("Hero #: ", 1, game.getPartySize()) - 1; // izvēlas varoni
                    cout << "1.Potion(+35) 2.Pie(+60) 3.Elixir(+100)\n"; // parāda lietas kas ir somā
                    game.useBackpackItem(lasitInt("Item (1-3): ", 1, 3), hIdx); //izmanto to lietu ko spēlētājs izvēlas
                    break;
                }
                case 6: game.runDungeonQuest(); break; // cīņas
                case 7: game.printBattleLog(); break; // cīņu žurnāls
                case 8: game.readQuestsFromText("quests.txt"); break; // nolasa uzdevumu failu
                case 9: // saglabāšana
                    game.savePartyBinary(saveFile); // saglabā bināri
                    game.exportReportToText("adventure_report.txt"); // saglabā tekstā
                    break;
                case 10: game.loadPartyBinary(saveFile); break; // ielādē bināro failu
                case 0: cout << "Byeeeeeeee!\n"; break; // atvadu teksts ja uzspiež exit opciju
            }
        } catch (const char* errMsg) { // ja ir kļūda
            cerr << "Error: " << errMsg << endl;
        } catch (...) { // priekš jocīgākām kļūdām
            cerr << "Unexpected error!\n";
        }
    }
    return 0;
}