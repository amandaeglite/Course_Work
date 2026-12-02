#ifndef HERO_H // pārbauda vai HERO_H jau nav šeit
#define HERO_H // definē sargu

#include <iostream>
#include <fstream>
#include <string>

namespace Ooo {
    constexpr int XP_PER_LEVEL = 100; //uzstāda cik liels var būt xp līdz nakamajam līmenim
    enum class Kingdom { Candy, Ice, Fire, LumpySpace }; // uzskaitījums karaļvalstīm
    std::string kingdomToString(Kingdom k); // funkcija karaļvalsts nosaukuma paņemšanai

    template <typename T> // template funkcija vērtības ierobežošanai
    T clampValue(T val, T minVal, T maxVal) { // šis domāts lai turētu hp starp 0 un max hp un līmeni starp 1 un 255 lai kad to saglabā tas ietilpst tajā 1 baitā
        if (val < minVal) return minVal; // ja mazāka par minimumu atgriež minimumu
        if (val > maxVal) return maxVal; // ja lielāka par maksimumu atgriež maksimumu
        return val;
    }

    class Hero {
    protected: //šai klasei un child klasēm
        std::string name; // varoņa vārds un viss pārējais apakšā
        int hp, maxHp, level, xp;
        Kingdom home;
    public:
        Hero(); //noklusētais konstruktors
        Hero(std::string n, int maxH, int lvl, Kingdom k); // konstruktors ar parametriem
        virtual ~Hero() {} //destructor dzēšanai

        virtual void introduceMyself() { std::cout << "[Hero] " << name; } // metode varoņa vārdam
        virtual int specialAttack() { return 10 + level * 2; } // metode īpašajam uzbrukummam (specialstat)
        virtual int getClassId() { return 0; } // metode klases numura iegūšanai
        virtual int getSpecialStat() { return 0; } // īpašā parametra iegūšanai

        std::string getName() { return name; } //par varoni
        int getHp() { return hp; }
        int getMaxHp() { return maxHp; }
        int getLevel() { return level; }
        Kingdom getHome() { return home; }

        Hero& heal(int amount); // ārstē varoni
        Hero& takeDamage(int dmg); // atņem hp
        Hero& operator+=(int gainedXp); // operators xp pievienošanai

        void writeToFile(std::fstream& f); // ieraksta varoni binārajā failā
        static Hero* createFromFile(std::fstream& f); // nolasa varoni no binārā faila
    };

    class FinnHero : public Hero { // Finn klase manto no Hero
        int swordPower;
    public:
        FinnHero(std::string n, int maxH= 100, int lvl= 1, Kingdom k = Kingdom::Candy, int sword = 14) // konstruktors ar noklusētām vērtībām
            : Hero(n, maxH, lvl, k) {swordPower = sword;} // izsauc konstruktoru un saglabā zobena spēku
        void introduceMyself() { std::cout<< "[Finn] " << name << " (Sword: " << swordPower << ")";} // Finn informācija parādīta
        int specialAttack() { return swordPower + level * 4; } // aprēķina Finn zobena uzbrukumu
        int getClassId() { return 1; } // atgriež klases numuru viens jo Jake ir 2
        int getSpecialStat() { return swordPower; } //atgriež zobena stiprumu
    };

    class JakeHero : public Hero { // Jake klase manto no Hero
        int stretchLevel; // stiepšanās spējas līmenis
    public:
        JakeHero(std::string n, int maxH = 120, int lvl = 1, Kingdom k = Kingdom::Candy, int stretch = 12) // konstruktors ar noklusētām vērtībām
            : Hero(n, maxH, lvl, k) { stretchLevel = stretch; } // izsauc konstruktoru un saglabā stiepšanos
        void introduceMyself() { std::cout << "[Jake] " << name << " (Stretch: " << stretchLevel << ")"; } //Jake informācija
        int specialAttack() { return stretchLevel + level * 3; } // aprēķina Jake uzbrukumu
        int getClassId() { return 2; } // klases numurs divi
        int getSpecialStat() { return stretchLevel; } // atgriež stiepšanās līmeni
    };

    std::ostream& operator<<(std::ostream& out, Hero* h); //izvades operators rādītājam
}
#endif