#ifndef QUEST_SYSTEM_H // pārbauda vai QUEST_SYSTEM_H jau ir
#define QUEST_SYSTEM_H // definē sargu

#include <vector> // STL vektora konteineris
#include <map> // STL kartes konteineris
#include <queue> // STL rindas konteineris
#include <random> // nejaušo skaitļu bibliotēka
#include <string> // teksta virkņu bibliotēka
#include "Hero.h"

#define MAX_PARTY_SIZE 5 //max varoņu skaits komandā

namespace Ooo {
    struct Enemy { // struktūra cīņas pretiniekam
        std::string name; // ienaidnieka vārds un pārejais
        int hp, attack, xpReward, goldReward;
    };

    struct LogNode { // saistītā saraksta elements žurnālam
        std::string text; // notikuma teksts
        LogNode* next; //pointeris uz nākamo elementu
    };

    class CompareHeroesByLevel {
    public: // publiskais operators
        bool operator()(Hero* a, Hero* b){ // salīdzina līmeņus
            if (a->getLevel()== b->getLevel()) { // ja līmeņi ir vienādi
                return a->getHp()> b->getHp(); //salīdzina pēc lielākās dzīvības
            }
            return a->getLevel() > b->getLevel(); //citādi priekšroka augstākam līmenim
        }};

    class QuestSystem{ // galvenā spēles sistēmas klase
        std::vector<Hero*> party; // vektors izvēlēts labākai kešatmiņas darbībai jo vektors draudzīgāks nekā list
        std::map<std::string, int> shopPrices; // veikala preču cenas
        std::map<std::string, int> backpack; //somas lietu skaits
        std::mt19937 rng; //nejaušo skaitļu ģenerators
        LogNode* logHead; // saistītā saraksta pirmais elements
        LogNode* logTail; //saistītā saraksta pēdējais elements
        int gold;

        void addLog(std::string msg); // pievieno ierakstu saistītajam sarakstam
        void clearLog(); //izdzēš saistīto sarakstu
        void clearParty(); //izdzēš visus varoņus no atmiņas
    public:
        QuestSystem(); //konstruktors sākuma datiem
        ~QuestSystem(); //destruktors attīrīšanai

        int getGold(){ return gold; } //atgriež zelta daudzumu
        int getPartySize(){ return (int)party.size(); } // atgriež komandas lielumu

        void recruitHero(int typeChoice, std::string name, Kingdom k); //pievieno jaunu varoni
        void printParty(); //izvada komandu ekrānā
        void sortParty(); // sakārto komandu pēc līmeņa
        void visitShop(int itemChoice); // nopērk lietu veikalā
        void useBackpackItem(int itemChoice, int heroIndex); // izmanto priekšmetu
        void runDungeonQuest(); // cīņa ar rindu
        void printBattleLog(); // parāda žurnāla sarakstu
        void readQuestsFromText(std::string filename); // nolasa uzdevumus no teksta faila
        void exportReportToText(std::string filename); // saglabā atskaiti teksta failā
        void savePartyBinary(std::string filename); // saglabā komandu binārajā failā
        void loadPartyBinary(std::string filename); // ielādē komandu no binārā faila
    };
}
#endif