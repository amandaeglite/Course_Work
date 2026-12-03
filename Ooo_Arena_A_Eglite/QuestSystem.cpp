#include "QuestSystem.h" // pieslēdz QuestSystem klases aprakstus
#include <iostream> // bibliotēka darbam ar cout
#include <fstream> // bibliotēka darbam ar failiem
#include <algorithm> // bibliotēka priekš std::sort
#include <cstdlib> // bibliotēka priekš rand() un srand()
#include <ctime> // bibliotēka priekš time(0) nejaušo skaitļu seed

namespace Ooo {
    QuestSystem::QuestSystem() { // konstruktors kurs sagatavo spēli sākumam
        srand((unsigned int)time(0)); // ieslēdz nejaušo skaitļu ģeneratoru pēc pulksteņa
        logHead = nullptr; logTail = nullptr; gold = 50; // žurnāls sākumā tukšs un iedod 50 zelta
        itemNames[0] = "Candy potion"; itemPrices[0] = 15; itemHeal[0] = 35; backpack[0] = 1; // 1 lieta + 1 gab somā uz starta
        itemNames[1] = "Apple pie"; itemPrices[1] = 25; itemHeal[1] = 60; backpack[1] = 0; // 2. lieta veikalā
        itemNames[2] = "Nightosphere elixir"; itemPrices[2] = 40; itemHeal[2] = 100; backpack[2] = 0; // 3. lieta veikalā
    }

    QuestSystem::~QuestSystem() { clearParty(); clearLog(); } // destruktors beigās iztīra varoņus un žurnālu

    void QuestSystem::clearParty() { // izdzēš visus varoņus no atmiņas
        for (int i = 0; i < (int)party.size(); i++) delete party[i]; // izdzēš katru varoņa objektu
        party.clear(); // iztukšo pašu vektoru
    }

    void QuestSystem::addLog(std::string msg) { // pievieno jaunu ziņu saistītā saraksta beigās
        LogNode* node = new LogNode; // izveido jaunu logu dinamiskajā atmiņā
        node->text = msg; node->next = nullptr; // ieraksta tekstu un aiz viņa nekas vēl nav
        if(logHead == nullptr){ logHead = node; logTail = node; } // ja saraksts tukšs, šis ir gan pirmais gan pēdējais
        else { logTail->next = node; logTail = node; } // citādi pieliek aiz pēdējā un pārbīda beigu pointeri
    }

    void QuestSystem::clearLog() { // izdzēš visu žurnāla saistīto sarakstu
        LogNode* p = logHead; // sāk dzēšanu no pirmā elementa
        while (p != nullptr) { logHead = logHead->next; delete p; p = logHead; } // pārbīda sākumu uz priekšu un izdzēš veco
        logTail = nullptr; // arī beigu pointeri noliek uz nullptr
    }

    void QuestSystem::recruitHero(int typeChoice, std::string name, Kingdom k) { // pievieno jaunu varoni komandai
        if ((int)party.size() >= MAX_PARTY_SIZE) throw "Party is full brah (max 5)!"; // met kļūdu ja jau ir 5 varoņi
        if (name.empty() || name.length() > 30) throw "Name must be 1 to 30 characters!"; // pārbauda vai vārds nav tukšs vai par garu
        Hero* h = nullptr; // pointeris jaunajam varonim
        if (typeChoice == 1) h = new FinnHero(name, 100, 1, k); // ja izvēlēts 1 taisa Finnu
        else if (typeChoice == 2) h = new JakeHero(name, 120, 1, k); // ja izvēlēts 2 taisa Džeiku
        else throw "Where da hero class?"; // ja ievadīts kaut kas cits met kļūdu
        party.push_back(h); // ieliek jauno varoni komandas vektorā
        addLog("Recruited " + name + " (" + kingdomToString(k) + ")"); // ieraksta notikumu žurnālā
        std::cout << "Recruited: " << h << std::endl; // izprintē info par jauno varoni
    }

    void QuestSystem::printParty() { // parāda visus komandas varoņus
        if (party.empty()) { std::cout << "Party is emptyyyyyyy!\n"; return; } // ja komandā neviena nav, pasaka to
        std::cout << "\n~~ Ooo party (Gold: " << gold << ") ~~\n"; // parāda zeltu
        for (int i = 0; i < (int)party.size(); i++) // iziet cauri visiem varoņiem
            std::cout << (i + 1) << ". " << party[i] << std::endl; // izprintē kārtas numuru un varoni
    }

    void QuestSystem::sortParty() { // sakārto komandu pēc līmeņa
        if (party.size() < 2) throw "Need at least 2 heroes to sort!"; // nav jēgas kārtot ja ir mazāk par 2 varoņiem
        std::sort(party.begin(), party.end(), CompareHeroesByLevel()); // sakārto ar STL sort un mūsu funktora klasi
        std::cout << "Party sorted by level!\n";
    }

    void QuestSystem::visitShop(int itemChoice) { // preces pirkšana veikalā
        int idx = itemChoice - 1; // pārvērš 1..3 par masīva indeksu 0..2
        if (idx < 0 || idx >= SHOP_ITEM_COUNT) throw "Cmon man... Pick an item number!"; // pārbauda vai tāda prece eksistē
        if (gold < itemPrices[idx]) throw "Gold needed!"; // ja nepietiek zelta met kļūdu
        gold -= itemPrices[idx]; // atskaita cenu no zelta
        backpack[idx]++; // pieliek +1 šai lietai somā
        addLog("Bought " + itemNames[idx]); // ieraksta pirkumu žurnālā
        std::cout << "Choose Goose says: 'Pleasure doing biz!' Bought " << itemNames[idx] << ".\n";
    }

    void QuestSystem::useBackpackItem(int itemChoice, int heroIndex) { // izlieto lietu no somas
        if (party.empty()) throw "Party is empty!"; // ja komanda tukša nav ko ārstēt
        if (heroIndex < 0 || heroIndex >= (int)party.size()) throw "Invalid hero!"; // pārbauda varoņa numuru
        int idx = itemChoice - 1; // pārvērš izvēli par indeksu 0..2
        if (idx < 0 || idx >= SHOP_ITEM_COUNT) throw "Invalid item!"; // pārbauda preces numuru
        if (backpack[idx] <= 0) throw "None left in backpack!"; // ja somā šīs lietas nav met kļūdu
        backpack[idx]--; // noņem 1 gabalu no somas
        party[heroIndex]->heal(itemHeal[idx]); // izārstē izvēlēto varoni
        addLog(party[heroIndex]->getName() + " used " + itemNames[idx]); // pieraksta žurnālā
        std::cout << party[heroIndex]->getName() << " healed +" << itemHeal[idx] << " HP!\n"; // pasaka cik HP pielika
    }

    void QuestSystem::runDungeonQuest() { // cīņa pret 3 pretiniekiem pēc kārtas
        if (party.empty()) throw "Where is your party? Don't need it?"; // bez varoņiem nevar iet cīnīties
        bool alive = false; // mainīgais lai pārbaudītu vai vismaz viens ir dzīvs
        for (int i = 0; i < (int)party.size(); i++) // pārbauda katru varoni
            if (party[i]->getHp() > 0) alive = true; // ja HP > 0 tad ir dzīvs
        if (!alive) throw "Your heroes are DEAD. Heal them maybe?"; // ja visi miruši sūta ārstēties

        Enemy wave[3] = { //masīvs ar 3 pretiniekiem
            {"Gunter", 35, 8, 40, 15}, // 1. pretinieks
            {"Earl of Lemongrab", 55, 12, 65, 25}, // 2. pretinieks
            {"Ice King", 80, 16, 110, 45} // 3. pretinieks boss
        };

        std::cout << "\n~~~ Entering Ice Kingdom Dungeon! ~~~\n";
        for (int w = 0; w < 3; w++) { // iet cauri visiem 3 pretiniekiem
            Enemy e = wave[w]; // paņem kārtējo pretinieku
            std::cout << "\nWild " << e.name << " appears! (HP: " << e.hp << ")\n"; // pasaka kas parādījās
            while (e.hp > 0) { // kamēr pretinieks vēl ir dzīvs
                for (int i = 0; i < (int)party.size(); i++) { // katrs dzīvais varonis iesit
                    if (party[i]->getHp() <= 0) continue; // ja varonis beigts viņu izlaiž ar continue
                    int dmg = party[i]->specialAttack(); // aprēķina parasto sitienu
                    if ((rand() % 5 + 1) == 5) { dmg *= 2; std::cout << " [CRIT!] "; } // 1 no 5 iespēja uz critical (dubukto) sitienu
                    e.hp -= dmg; // atņem pretiniekam dzīvību
                    std::cout << "  " << party[i]->getName() << " deals " << dmg << " dmg!\n"; // parāda cik iesita
                    if (e.hp <= 0) break; // ja pretinieks jau nokrita citiem vairs nav jāsit
                } // beidzas varoņu gājiens

                if (e.hp <= 0) { // ja pretinieks uzvarēts
                    std::cout << "  >> " << e.name << " defeated! (+" << e.goldReward << "g)\n"; // uzvaras ziņa
                    gold += e.goldReward; // pieskaita balvā dabūto zeltu
                    for (int i = 0; i < (int)party.size(); i++) // iziet cauri varoņiem
                        if (party[i]->getHp() > 0) *party[i] += e.xpReward; // visiem dzīvajiem iedod XP
                    addLog("Defeated " + e.name); // ieraksta uzvaru žurnālā
                    break; // iziet no cīņas un iet pie nākamā pretinieka
                } // beidzas uzvaras pārbaude

                int idx = rand() % (int)party.size(); // nejauši izvēlas kuram varonim pretinieks sitīs
                if (party[idx]->getHp() <= 0) // ja trāpījās jau beigts varonis
                    for (int t = 0; t < (int)party.size(); t++) // atrod pirmo dzīvo varoni
                        if (party[t]->getHp() > 0) { idx = t; break; } // pārliek mērķi uz dzīvo

                if (party[idx]->getHp() <= 0) { // ja nu tiešām visi ir beigti
                    std::cout << "  >> All of your guys got killed.. Not very mathematical!\n"; // zaudējuma ziņa
                    addLog("Retreated from " + e.name); // pieraksta atkāpšanos žurnālā
                    return; // izbeidz dungeon cīņu
                } // beidzas visu nāves pārbaude

                party[idx]->takeDamage(e.attack); // pretinieks iesit izvēlētajam varonim
                std::cout << "  " << e.name << " hits " << party[idx]->getName() // parāda kam trāpīja
                          << " for " << e.attack << " dmg (HP: " << party[idx]->getHp() << ")\n"; // parāda atlikušo HP

            } // beidzas cīņa pret vienu pretinieku
        } // beidzas visu pretinieku cikls

        std::cout << "\n~~~ Dungeon Cleared! Mathematical! ~~~\n"; // paziņo ka viss dungeon/cīņa izieta
    }

    void QuestSystem::printBattleLog() { // izprintē visu cīņu žurnālu
        std::cout << "\n~~~ Battle log ~~~\n";
        if (logHead == nullptr) { std::cout << "(Empty)\n"; return; } // ja tukšs tā arī pasaka
        for (LogNode* p = logHead; p != nullptr; p = p->next) // iet cauri katram saistītā saraksta logam
            std::cout << "  - " << p->text << std::endl; // izprintē notikuma tekstu
    }

    void QuestSystem::readQuestsFromJson(std::string filename) { // nolasa uzdevumus no JSON faila (nlohmann/json)
        std::ifstream inFile(filename); // mēģina atvērt quests.json lasīšanai
        if (!inFile) { // ja fails vēl neeksistē tad uztaisa sākuma failu
            json defaultQuests = json::array(); // izveido tukšu JSON masīvu
            json q1; q1["id"] = 1; q1["title"] = "Rescue Princess Bubblegum"; q1["rewardGold"] = 30; // 1 uzdevuma JSON objekts
            json q2; q2["id"] = 2; q2["title"] = "Calm Earl of Lemongrab"; q2["rewardGold"] = 45; // 2. uzdevuma JSON objekts
            json q3; q3["id"] = 3; q3["title"] = "Bake Apple Pie"; q3["rewardGold"] = 20; // 3. uzdevuma JSON objekts

            defaultQuests.push_back(q1); defaultQuests.push_back(q2); defaultQuests.push_back(q3); // saliek visus 3 masīvā

            std::ofstream sample(filename); // atver failu rakstīšanai
            if (!sample) throw "Cannot open/create quests.json!"; // ja neizdodas izveidot failu met kļūdu
            sample << defaultQuests.dump(4); // ieraksta smuki noformētu JSON ar 4 atstarpēm
            sample.close(); // aizver rakstīšanas failu
            inFile.open(filename); // atver tikko izveidoto failu lasīšanai
        } // beidzas sākuma faila izveide

        json data; // mainīgais, kur ielādēt JSON datus
        inFile >> data; // nolasa un saparsē JSON no faila
        if (!data.is_array()) throw "quests.json must contain a JSON array!"; // pārbauda vai failā tiešām ir JSON masīvs

        std::cout << "\n~~~ Quest board (" << filename << ") ~~~\n"; // uzdevumu dēlis
        for (int i = 0; i < (int)data.size(); i++) { // iziet cauri katram uzdevumam masīvā
            if (!data[i].contains("id") || !data[i].contains("title") || !data[i].contains("rewardGold")) // pārbauda vai visi lauki ir vietā
                throw "Invalid quest format in quests.json!"; // ja kāds lauks trūkst met kļūdu
            std::cout << (int)data[i]["id"] << ". " << (std::string)data[i]["title"] // izprintē numuru un nosaukumu
                      << " (Reward: " << (int)data[i]["rewardGold"] << "g)\n"; // izprintē zelta balvu
        } // beidzas uzdevumu printēšana
    } // beidzas readQuestsFromJson

    void QuestSystem::exportReportToJson(std::string filename) { // saglabā spēles atskaiti JSON failā
        json report; // izveido galveno JSON objektu
        report["gold"] = gold; // ieraksta zelta daudzumu
        report["party"] = json::array(); // izveido tukšu JSON masīvu komandai
        for (int i = 0; i < (int)party.size(); i++) { // iziet cauri katram varonim komandā
            json heroObj; // JSON objekts vienam varonim
            heroObj["name"] = party[i]->getName(); // ieliek vārdu
            heroObj["level"] = party[i]->getLevel(); // ieliek līmeni
            heroObj["hp"] = party[i]->getHp(); // ieliek pašreizējo dzīvību
            heroObj["maxHp"] = party[i]->getMaxHp(); // ieliek maksimālo dzīvību
            heroObj["kingdom"] = kingdomToString(party[i]->getHome()); // ieliek karaļvalsti kā tekstu
            report["party"].push_back(heroObj); // pievieno varoņa objektu party masīvam
        }

        report["battleLog"] = json::array(); // izveido JSON masīvu cīņu žurnālam
        for (LogNode* p = logHead; p != nullptr; p = p->next) // iziet cauri žurnāla saistītajam sarakstam
            report["battleLog"].push_back(p->text); // katru ierakstu ieliek JSON masīvā

        std::ofstream out(filename, std::ios::out); // atver atskaites failu rakstīšanai
        if (!out) throw "Failed to create report!"; // met kļūdu, ja failu nevar atvērt
        out << report.dump(4); // ieraksta JSON ar 4 atstarpju atkāpēm
        std::cout << "Report exported to " << filename << ".\n"; // paziņo ka atskaite saglabāta
    } // beidzas exportReportToJson

    void QuestSystem::savePartyBinary(std::string filename) { // saglabā komandu binārajā failā
        std::fstream f(filename, std::ios::out | std::ios::binary | std::ios::trunc); // atver failu binārā rakstīšanas režīmā (pārraksta veco)
        if (!f) throw "Cannot open save file for writing!"; // ja nevar atvērt met kļūdu
        unsigned char count = (unsigned char)party.size(); // varoņu skaitu ieliek 1 baitā
        f.write((char*)&count, 1); f.write((char*)&gold, sizeof(int)); // ieraksta varoņu skaitu un zeltu
        for (int i = 0; i < (int)party.size(); i++) party[i]->writeToFile(f); // saglabā katru varoni pēc kārtas
        std::cout << "Saved " << (int)count << " hero(es) to " << filename << ".\n"; // pasaka cik varoņi saglabāti
    }

    void QuestSystem::loadPartyBinary(std::string filename) { // ielādē komandu no binārā faila
        std::fstream f(filename, std::ios::in | std::ios::binary); // atver bināro failu lasīšanai
        if (!f) throw "Save file not found!"; // ja fails nav atrasts met kļūdu
        f.seekg(0, std::ios::end); // aizlec uz pašām faila beigām
        int fileSize = (int)f.tellg(); // noskaidro faila izmēru baitos
        if (fileSize < 5) throw "Save file is empty or invalid!"; // ja mazāks par 5 baitiem fails ir bojāts
        f.seekg(0, std::ios::beg); // atlec atpakaļ uz faila sākumu

        unsigned char count = 0; // mainīgais varoņu skaitam
        int loadedGold = 0; // mainīgais ielādētajam zeltam
        f.read((char*)&count, 1); f.read((char*)&loadedGold, sizeof(int)); // nolasa varoņu skaitu un zeltu
        if (!f || count > MAX_PARTY_SIZE || loadedGold < 0) throw "Invalid save header!"; // pārbauda vai galvene nav bojāta

        std::vector<Hero*> temp; // pagaidu vektors lai vecā komanda nepazustu ja ielādē ir kļūda
        for (int i = 0; i < count; i++) { // nolasa tik varoņus cik rādīja count
            Hero* h = createHeroFromFile(f); // izveido varoni no faila baitiem
            if (h == nullptr) { // ja nolasīšana neizdevās
                for (int j = 0; j < (int)temp.size(); j++) delete temp[j]; // iztīra jau ielādētos pagaidu varoņus
                throw "Corrupted hero data in save file!"; // met kļūdu par bojātiem datiem
            } // beidzas kļūdas pārbaude

            temp.push_back(h); // ieliek veiksmīgi nolasīto varoni pagaidu vektorā
        } // beidzas lasīšanas cikls

        clearParty(); party = temp; gold = loadedGold; // veco komandu izdzēš un nomaina pret jauno + atjauno zeltu
        addLog("Loaded " + filename); // pieraksta žurnālā ka fails ielādēts
        std::cout << "Loaded " << (int)count << " hero(es) (" << fileSize << " bytes).\n"; // parāda ielādes info
    }
}