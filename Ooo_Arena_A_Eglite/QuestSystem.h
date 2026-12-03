#ifndef QUEST_SYSTEM_H // pārbauda vai QUEST_SYSTEM_H jau nav iekļauts
#define QUEST_SYSTEM_H // definē sargu pret dubultu iekļaušanu

#include <vector> // STL vektora konteiners komandai
#include <string> // string bibliotēka
#include "Hero.h" // iekļauj mūsu varoņu klases
#include "json.hpp" // iekļauj ārējo nlohmann/json bibliotēku

#define MAX_PARTY_SIZE 5 // maksimālais varoņu skaits komandā (5)
#define SHOP_ITEM_COUNT 3 // cik dažādas lietas ir veikalā (3)

namespace Ooo {
    using json = nlohmann::json; // saīsinājums lai rakstītu vienkārši json nevis nlohmann::json

    struct Enemy { std::string name; int hp, attack, xpReward, goldReward; }; // struktūra vienam pretiniekam
    struct LogNode { std::string text; LogNode* next; }; // linked saraksta elements cīņu žurnālam

    class CompareHeroesByLevel { // funktora klase komandas sakārtošanai pēc līmeņa
    public: // publiskais operators
        bool operator()(Hero* a, Hero* b) { // salīdzina divus varoņus
            if (a->getLevel() == b->getLevel()) return a->getHp() > b->getHp(); // ja līmeņi vienādi augstāk liek to kam vairāk HP
            return a->getLevel() > b->getLevel(); // citādi priekšroka augstākam līmenim
        }};

    class QuestSystem { // galvenā klase kas vada visu spēli
        std::vector<Hero*> party; // vektors ar pointeriem uz mūsu komandas varoņiem
        std::string itemNames[SHOP_ITEM_COUNT]; // masīvs ar veikala lietu nosaukumiem
        int itemPrices[SHOP_ITEM_COUNT]; // masīvs ar veikala lietu cenām
        int itemHeal[SHOP_ITEM_COUNT]; // masīvs cik HP katra lieta ārstē
        int backpack[SHOP_ITEM_COUNT]; // masīvs cik gabalu no katras lietas ir somā
        LogNode* logHead; // pointeris uz žurnāla saistītā saraksta sākumu
        LogNode* logTail; // pointeris uz žurnāla saistītā saraksta beigām
        int gold; // spēlētāja zelta daudzums
        void addLog(std::string msg); // pievieno jaunu ierakstu žurnāla beigās
        void clearLog(); // izdzēš visu žurnāla saistīto sarakstu no atmiņas
        void clearParty(); // izdzēš visus varoņus no dinamiskās atmiņas

    public: // publiskās spēles darbības

        QuestSystem(); // konstruktors sākuma vērtību iestatīšanai
        ~QuestSystem(); // destruktors atmiņas attīrīšanai beigās
        int getGold() { return gold; } // atgriež cik zelta ir spēlētājam
        int getPartySize() { return (int)party.size(); } // atgriež cik varoņu ir komandā
        void recruitHero(int typeChoice, std::string name, Kingdom k); // pievieno jaunu varoni komandai
        void printParty(); // izprintē visu komandu uz ekrāna
        void sortParty(); // sakārto komandu pēc līmeņa
        void visitShop(int itemChoice); // nopērk izvēlēto lietu veikalā
        void useBackpackItem(int itemChoice, int heroIndex); // izārstē varoni ar lietu no somas
        void runDungeonQuest(); // palaiž cīņu pret 3 pretiniekiem
        void printBattleLog(); // parāda visus ierakstus no žurnāla saraksta
        void readQuestsFromJson(std::string filename); // nolasa uzdevumus no JSON faila
        void exportReportToJson(std::string filename); // saglabā spēles atskaiti JSON failā
        void savePartyBinary(std::string filename); // saglabā komandu un zeltu binārajā failā
        void loadPartyBinary(std::string filename); // ielādē komandu un zeltu no binārā faila
    };
}
#endif // beidzas QUEST_SYSTEM_H sargs