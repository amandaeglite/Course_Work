#include <iostream> // bibliotēka darbam ar ekrānu un tastatūru
#include <string> // bibliotēka darbam ar string tekstu
#include "QuestSystem.h" // pieslēdz galveno spēles sistēmu

using namespace std; // lai nav katru reizi jāraksta std::
using namespace Ooo; // lai nav katru reizi jāraksta Ooo::

int readInt(string prompt, int minVal, int maxVal) { //vesela skaitļa nolasīšana noteiktās robežās
    int x; // mainīgais ievadītajam skaitlim
    while (true) { // atkārto tik ilgi kamēr spēlētājs ievada derīgu skaitli
        cout << prompt; // izprintē jautājumu lietotājam
        cin >> x; // nolasa skaitli no tastatūras
        if (!cin.good()) {
            cout << "You need to enter a number to continue.\n";
            cin.clear(); cin.ignore(256, '\n'); // atbloķē cin un iztīra nepareizos burtus
        } else if (x < minVal || x > maxVal) { // ja skaitlis ir ārpus atļautā intervāla (0-10)
            cout << "That can't be right... (" << minVal << "-" << maxVal << ")!\n";
            cin.ignore(256, '\n'); // iztīra liekos simbolus līdz rindas beigām
        } else { // ja viss ir pareizi
            cin.ignore(256, '\n'); // notīra Enter simbolu
            return x; // atdod pareizo skaitli
        } // beidzas else
    } // beidzas if
} // beidzas readInt

void printMenu() {
    cout << "\n~~> Ooo Arena <~~\n"
         << "1. Recruit hero       6. Ice kingdom dungeon\n"
         << "2. Show party         7. Battle log\n"
         << "3. Sort party         8. Quest board (JSON)\n"
         << "4. Goose shop         9. Save & JSON Report\n"
         << "5. Backpack items     10. Load save\n"
         << "0. Exit\n";
}

int main(int argc, char** argv) { // galvenā funkcija kas saņem arī komandrindas argumentus
    QuestSystem game; // izveido spēles objektu
    string saveFile = "party.dat"; // noklusētais saglabāšanas faila nosaukums
    if (argc >= 2) { // ja programma palaista ar papildu argumentu (faila nosaukumu
        saveFile = argv[1]; // paņem šo nosaukumu kā saglabāšanas failu
        try { game.loadPartyBinary(saveFile); } // mēģina uzreiz ielādēt norādīto failu
        catch (const char* err) { cerr << "Auto-load: " << err << endl; } // ja fails vēl neeksistē parāda paziņojumu
    }

    int choice = -1; // sākuma izvēles mainīgais
    while (choice != 0) { // galvenais spēles cikls kamēr nospiež 0
        printMenu();
        choice = readInt("Choice: ", 0, 10); // nolasa spēlētāja izvēli (0-10)
        try { // try bloks lai noķertu spēles kļūdas bez programmas uzkāršanās
            switch (choice) { // izpilda izvēli
                case 1: { // jauna varoņa pievienošana
                    cout << "1-Finn, 2-Jake\n"; // piedāvā Finnu vai Džeiku
                    int cls = readInt("Class (1-2): ", 1, 2); // nolasa klases izvēli
                    cout << "Hero name (1-30 characters): "; // prasa varoņa vārdu
                    string name; getline(cin, name); // nolasa visu vārdu (arī ar atstarpēm)
                    cout << "Kingdom (0-Candy, 1-Ice, 2-Fire, 3-Lumpy): "; // parāda karaļvalstis
                    int k = readInt("", 0, 3); // nolasa karaļvalsts kodu
                    game.recruitHero(cls, name, (Kingdom)k); // izsauc varoņa pievienošanu
                    break;
                }
                case 2: game.printParty(); break; //izprinte komandu
                case 3: game.sortParty(); game.printParty(); break; // sakārto komandu un uzreiz parāda
                case 4: // veikals
                    cout << "Gold: " << game.getGold() << " | 1.Potion(15g) 2.Pie(25g) 3.Elixir(40g)\n"; // parāda zeltu un preces
                    game.visitShop(readInt("Buy (1-3): ", 1, 3)); // nopērk izvēlēto preci
                    break;
                case 5: { // lietu izmantošana no somas
                    game.printParty(); // parāda varoņus lai redzētu numurus
                    if (game.getPartySize() == 0) break; // ja komanda tukša iet atpakaļ uz menu
                    int hIdx = readInt("Hero #: ", 1, game.getPartySize()) - 1; // izvēlas varoni un pārvērš par indeksu
                    cout << "1.Potion(+35) 2.Pie(+60) 3.Elixir(+100)\n"; // parāda, cik katra lieta ārstē
                    game.useBackpackItem(readInt("Item (1-3): ", 1, 3), hIdx); // izārstē izvēlēto varoni
                    break;
                }
                case 6: game.runDungeonQuest(); break; // sāk cīņu dungeonā
                case 7: game.printBattleLog(); break; // cīņu žurnāls
                case 8: game.readQuestsFromJson("quests.json"); break; // nolasa uzdevumus no JSON faila
                case 9: // saglabāšana
                    game.savePartyBinary(saveFile); // saglabā komandu binārajā failā
                    game.exportReportToJson("adventure_report.json"); // saglabā atskaiti JSON failā
                    break;
                case 10: game.loadPartyBinary(saveFile); break; // ielādē komandu no binārā faila
                case 0: cout << "Byeeeeeeee!\n"; break; // iziet no spēles
            } // beidzas switch

        } catch (const char* errMsg) { // noķer mestās teksta kļūdas
            cerr << "Error: " << errMsg << endl;
        } catch (const json::exception& e) { // noķer kļūdas ja JSON fails ir slikts
            cerr << "JSON error: " << e.what() << endl; // parāda JSON kļūdas tekstu
        } catch (...) {
            cerr << "Unexpected error!\n"; // paziņo par neparedzētu kļūdu
        } // beidzas catch bloki
    } // beidzas while
    return 0;
}