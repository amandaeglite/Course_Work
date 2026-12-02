#include "QuestSystem.h"
#include <iostream>
#include <fstream>
#include <algorithm> // ir sort algoritms
#include <ctime> // laika funkcija nejaušībai

namespace Ooo {
    QuestSystem::QuestSystem() { //konstruktors sākuma vērtībām
        rng.seed((unsigned int)time(0)); // iestata nejaušo skaitli pēc pulksteņa
        logHead=nullptr; // sākumā žurnāls ir tukšs
        logTail = nullptr; //beigu pointeris arī ir tukšs
        gold= 50; //sākuma zelts

        shopPrices["Candy potion"] =15;
        shopPrices["Apple pie"] = 25;
        shopPrices["Nightosphere elixir"] = 40;
        backpack["Candy potion"] = 1; //iedod vienu dziru sākumā
    }

    QuestSystem::~QuestSystem(){ //destruktors programmas beigās
        clearParty(); //izdzēš visus varoņus
        clearLog(); //izdzēš visus žurnāla logus
    }

    void QuestSystem::clearParty() { // atbrīvo varoņu atmiņu
        for(int i= 0; i <(int)party.size(); i++) { // iziet cauri visam vektoram ar i
            delete party[i]; //izdzēš katru varoni
        }
        party.clear(); //iztīra vektoru
    }

    void QuestSystem::addLog(std::string msg) { //pievieno jaunu logu saraksta beigās
        LogNode* node = new LogNode; // izveido jaunu logu dinamiskajā atmiņā
        node->text = msg; // ieraksta tekstu logā
        node->next = nullptr; // aiz šī loga vēl nekā nav
        if (logHead ==nullptr) { // ja saraksts vēl bija tukšs
            logHead= node; // pirmais elements ir šis logs
            logTail = node; // pēdējais elements arī ir šis logs
        }else{ // ja sarakstā jau bija elementi
            logTail->next = node; //pievieno aiz pēdējā elementa
            logTail = node; //atjauno pēdējā elementa pointeri
        }
    }

    void QuestSystem::clearLog(){ // izdzēš saistīto sarakstu no atmiņas
        LogNode* p= logHead; // pointeris saraksta dzēšanai
        while (p != nullptr) { // kamēr saraksts nav tukšs
            logHead= logHead->next; //pārbīda sākumu uz nākamo
            delete p; // izdzēš pašreizējo logu
            p = logHead; // paņem nākamo logu dzēšanai
        }
        logTail = nullptr; // notīra arī beigu pointeri
    }

    void QuestSystem::recruitHero(int typeChoice, std::string name, Kingdom k) { // pievieno varoni komandā
        if ((int)party.size() >= MAX_PARTY_SIZE) throw "Party is full brah (max 5)!";
        if (name.empty() || name.length() > 30) throw "Name must be 1 to 30 characters!";

        Hero* h = nullptr; // pointeris jaunajam varonim
        if (typeChoice== 1) h = new FinnHero(name, 100, 1, k); // izveido Finn varoni
        else if (typeChoice==2) h = new JakeHero(name, 120, 1, k); //izveido Jake varoni
        else throw "Where da hero class?"; // ja klase neeksistē

        party.push_back(h); //ieliek varoni komandas vektorā
        addLog("Recruited " + name + " (" + kingdomToString(k) + ")"); // pievieno ierakstu žurnālā
        std::cout << "Recruited: " << h << std::endl;
    }

    void QuestSystem::printParty() { // parāda visus komandas varoņus
        if (party.empty()) {
            std::cout << "Party is emptyyyyyyy!\n";
            return;
        }
        std::cout << "\n~~ Ooo party (Gold: " << gold << ") ~~\n";
        for (int i = 0; i < (int)party.size(); i++) { // i cauri visiem varoņiem
            std::cout << (i + 1) << ". " << party[i] << std::endl; // izprintē katru varoni
        }
    }

    void QuestSystem::sortParty(){ //sakārto komandu pēc līmeņiem
        if (party.size()< 2) throw "Need at least 2 heroes to sort!";
        std::sort(party.begin(), party.end(), CompareHeroesByLevel()); // izmanto STL sort ar funktora klasi
        std::cout << "Party sorted by level!\n";
    }

    void QuestSystem::visitShop(int itemChoice) { // nopērk no veikala
        std::string item; // izvēlētās preces vārds
        if (itemChoice== 1) item = "Candy potion";
        else if (itemChoice == 2) item = "Apple pie";
        else if (itemChoice == 3) item = "Nightosphere elixir";
        else throw "Cmon man... Pick an item number!";

        int price = shopPrices[item]; //nolasa cenu no map konteinera
        if (gold< price) throw "Gold needed!";
        gold -= price; // atskaita naudu
        backpack[item]++; // palielina skaitu somā
        addLog("Bought " + item); // ieraksta žurnālā
        std::cout << "Choose goose says: 'Pleasure doing biz!' Bought " << item << ".\n";
    }

    void QuestSystem::useBackpackItem(int itemChoice, int heroIndex) { // izmanto priekšmetu no somas
        if (party.empty()) throw "Party is empty!"; // kļūda ja nav neviena varoņa
        if (heroIndex<0 || heroIndex >= (int)party.size()) throw "Invalid hero!"; // kļūda ja varoņa numurs nederīgs

        std::string item; // lieta nosaukums
        int healAmt = 0; // ārstēšanas apjoms
        if (itemChoice== 1) { item = "Candy potion"; healAmt = 35; } // dzira ārstē 35 punktus
        else if (itemChoice ==2) {item = "Apple pie"; healAmt = 60; } // pīrāgs ārstē 60 punktus
        else if (itemChoice ==3) { item = "Nightosphere elixir"; healAmt = 100; } // eliksīrs ārstē 100 punktus
        else throw "Invalid item!";

        if (backpack[item] <= 0) throw "None left in backpack!";
        backpack[item]--; // atņem vienu priekšmetu
        party[heroIndex]->heal(healAmt); // izārstē izvēlēto varoni
        addLog(party[heroIndex]->getName() + " used " + item); // ieraksta žurnālā
        std::cout << party[heroIndex]->getName() << " healed +" << healAmt << " HP!\n";
    }

    void QuestSystem::runDungeonQuest() { // cīņa pret ienaidniekiem rindā
        if (party.empty()) throw "Where is your party? Don't need it?";
        bool alive = false; // vai kāds ir dzīvs
        for(int i = 0; i< (int)party.size(); i++) { // pārbauda visus varoņus
            if (party[i]->getHp() > 0) alive =true; // atrod vismaz vienu dzīvu varoni
        }
        if (!alive) throw "Your heroes are DEAD. Heal them maybe?";

        std::queue<Enemy> wave; // STL rindas konteiners ienaidniekiem
        wave.push({"Gunter", 35, 8, 40, 15}); // pirmais ienaidnieks
        wave.push({"Earl of Lemongrab", 55, 12, 65, 25}); //otrais
        wave.push({"Ice King", 80, 16, 110, 45}); // boss

        std::uniform_int_distribution<int> critRoll(1, 5); // nejaušs skaitlis critical sitienam
        std::uniform_int_distribution<int> targetRoll(0, (int)party.size() - 1); //nejaušs mērķis komandā
        std::cout << "\n~~~ Entering Ice Kingdom Dungeon! ~~~\n";

        while(!wave.empty()){ //kamēr rindā vēl ir pretinieki
            Enemy e = wave.front(); // paņem pirmo pretinieku no rindas
            wave.pop();//izņem pretinieku no rindas
            std::cout << "\nWild " << e.name << " appears! (HP: " << e.hp << ")\n";

            while(e.hp> 0){ // kamēr pretinieks vēl ir dzīvs
                for(int i= 0; i <(int)party.size(); i++) { //katrs dzīvais varonis uzbrūk
                    if (party[i]->getHp() <= 0) continue; // izlaiž beigtu varoni
                    int dmg= party[i]->specialAttack(); // aprēķina parasto sitienu
                    if (critRoll(rng)== 5) { //pārbauda vai izkrita kritiskais sitiens
                        dmg=dmg* 2; // dubulto bojājumus ja ir kritiskais
                        std::cout << "  [CRIT!] ";
                    }
                    e.hp -=dmg; // samazina pretinieka dzīvību
                    std::cout << "  " << party[i]->getName() << " deals " << dmg << " dmg!\n";
                    if (e.hp <= 0) break; // uzvara ja pretinieks nomirst
                }
                if(e.hp<= 0) { // ja pretinieks tika piekauts
                    std::cout << "  >> " << e.name << " defeated! (+" << e.goldReward << "g)\n";
                    gold+= e.goldReward; // pieskaita uzvaras zeltu
                    for(int i = 0; i < (int)party.size(); i++) { // piešķir xp dzīvajiem varoņiem
                        if (party[i]->getHp() >0) *party[i] += e.xpReward;
                    }
                    addLog("Defeated " + e.name); // saglabā uzvaru žurnālā
                    break;
                }
                int idx =targetRoll(rng); //nejauši izvēlas vienu varoni
                if (party[idx]->getHp()<= 0) { // ja izvēlētais jau ir bez hp
                    for(int t =0; t<(int)party.size(); t++) { // meklē pirmo dzīvo varoni
                        if (party[t]->getHp()> 0) {idx = t; break; } //nomaina mērķi uz dzīvu varoni
                    }
                }
                if (party[idx]->getHp()<= 0){
                    std::cout << "  >> All of your guys got killed.. Not very mathematical!\n";
                    addLog("Retreated from " + e.name);
                    return;
                }
                party[idx]->takeDamage(e.attack); // ienaidnieka sitiens
                std::cout << "  " << e.name << " hits " << party[idx]->getName()
                          << " for " << e.attack << " dmg (HP: " << party[idx]->getHp() << ")\n"; //bojājums un atlikušāis hp
            }
        }
        std::cout << "\n~~~ Dungeon Cleared! Mathematical! ~~~\n";
    }

    void QuestSystem::printBattleLog() { // izprint;e battle log
        std::cout << "\n~~~ Battle log ~~~\n";
        if (logHead== nullptr) { std::cout << "(Empty)\n"; return; } //ja saraksts tukšs
        for (LogNode*p = logHead;p != nullptr; p = p->next) { // iet cauri katram logam
            std::cout << " - " << p->text << std::endl; // izprintē loga tekstu
        }
    }

    void QuestSystem::readQuestsFromText(std::string filename) { // nolasa uzdevumus no teksta faila
        std::ifstream inFile(filename, std::ios::in); //atver failu lasīšanai
        if (!inFile) { // ja fails neeksistē
            std::ofstream sample(filename, std::ios::out); //izveido jaunu teksta failu
            if (!sample) throw "Cannot open/create quests file!";
            sample << "1. Rescue Princess Bubblegum\n2. Calm Earl of Lemongrab\n3. Bake Apple Pie\n";
            sample.close(); // aizver rakstīšanas failu
            inFile.open(filename, std::ios::in); // atver izveidoto failu lasīšanai
        }
        std::cout << "\n~~~ Quest board (" << filename << ") ~~~\n";
        std::string line; // mainīgais vienai teksta rindiņai
        while (std::getline(inFile, line)) std::cout << line << std::endl; // nolasa un izprintē katru rindiņu
    }

    void QuestSystem::exportReportToText(std::string filename) { // izveido teksta atskaiti failā
        std::ofstream out(filename, std::ios::out); // atver failu rakstīšanai
        if(!out) throw "Failed to create report!";
        out << "~~~ REPORT ~~~\nGold: " << gold << "\n\nParty:\n";
        for (int i= 0; i< (int)party.size(); i++) { // ieraksta katra varoņa datus
            out << " - " << party[i]->getName() << " | Lvl " << party[i]->getLevel()
                << " | HP " << party[i]->getHp() << "/" << party[i]->getMaxHp() << "\n";
        }
        out << "\nBattle log:\n";
        for(LogNode* p= logHead; p!= nullptr; p= p->next) out<< " * " << p->text << "\n"; // ieraksta žurnāla rindiņas
        std::cout<< "Report exported to " << filename << ".\n";
    }

    void QuestSystem::savePartyBinary(std::string filename){ //saglabā komandu binārajā failā
        std::fstream f(filename, std::ios::out | std::ios::binary | std::ios::trunc); // atver failu binārā write režīmā
        if (!f) throw "Cannot open save file for writing!";
        unsigned char count = (unsigned char)party.size(); // varoņu skaits vienā baitā
        f.write((char*)&count, 1); //ieraksta varoņu skaitu
        f.write((char*)&gold, sizeof(int)); //ieraksta zelta vērtību
        for(int i =0; i < (int)party.size(); i++) party[i]->writeToFile(f); //saglabā katru varoni pa vienam
        std::cout << "Saved " << (int)count << " hero(es) to " << filename << ".\n";
    }

    void QuestSystem::loadPartyBinary(std::string filename) { // ielādē komandu no binārā faila
        std::fstream f(filename, std::ios::in | std::ios::binary); // atver failu binārā read režīmā
        if (!f) throw "Save file not found!";
        f.seekg(0, std::ios::end); //aizlec uz faila beigām
        int fileSize= (int)f.tellg(); //nolasa faila garumu baitos
        if (fileSize <5) throw "Save file is empty or invalid!";
        f.seekg(0, std::ios::beg); // atgriežas faila sākumā

        unsigned char count = 0; //varoņu skaita mainīgais
        int loadedGold = 0; //ielādētā zelta mainīgais
        f.read((char*)&count, 1); // nolasa varoņu skaitu
        f.read((char*)&loadedGold, sizeof(int)); // nolasa zeltu
        if (!f|| count> MAX_PARTY_SIZE || loadedGold< 0) throw "Invalid save header!";

        std::vector<Hero*> temp; //pagaidu vektors drošai nolasīšanai
        for(int i =0; i < count; i++) { //nolasa visus saglabātos varoņus
            Hero* h= Hero::createFromFile(f); // mēģina izveidot varoni no faila
            if (h== nullptr) { // ja nolasīšana neizdevās
                for (int j = 0; j < (int)temp.size(); j++) delete temp[j]; //izdzēš jau ielādētos pagaidu varoņus
                throw "Corrupted hero data in save file!";
            }
            temp.push_back(h); // pievieno veiksmīgi nolasīto varoni
        }
        clearParty(); //izdzēš veco komandu
        party = temp; // pārkopē jauno komandu
        gold = loadedGold; // atjauno zeltu
        addLog("Loaded " + filename); // ieraksta žurnālā
        std::cout << "Loaded " << (int)count << " hero(es) (" << fileSize << " bytes).\n";
    }
}