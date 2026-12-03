#ifndef HERO_H // pārbauda vai šis fails jau nav bijis iekļauts
#define HERO_H // atzīmē ka fails ir iekļauts (lai nebūtu vairāki)

#include <iostream> // bibliotēka darbam ar cout, cin
#include <fstream> // bibliotēka darbam ar failiem
#include <string> // bibliotēka darbam ar string

namespace Ooo { // spēles namespace lai nosaukumi nejauktos ar citiem
    constexpr int XP_PER_LEVEL = 100; // konstante cik XP vajag lai dabūtu nākamo līmeni
    enum class Kingdom { Candy, Ice, Fire, LumpySpace }; // saraksts ar karaļvalstīm
    std::string kingdomToString(Kingdom k); // funkcija kas pārvērš karaļvalsti par lasāmu tekstu

    template <typename T> // template kas strādā ar jebkuru skaitļu tipu
    T clampValue(T val, T minVal, T maxVal) { // notur skaitli robežās starp min un max
        if (val < minVal) return minVal; // ja skaitlis par mazu atdod minimumu
        if (val > maxVal) return maxVal; // ja skaitlis par lielu atdod maksimumu
        return val; // ja viss kārtībā atdod pašu skaitli
    }

    class Hero { // klase visiem varoņiem
    protected: // var redzēt pati Hero klase un tās child klases (Finn, Jake)
        std::string name; // varoņa vārds
        int hp, maxHp, level, xp;
        Kingdom home;
    public: // šīs lietas var izsaukt no jebkuras programmas vietas
        Hero(); // noklusētais konstruktors kad dati nav iedoti
        Hero(std::string n, int maxH, int lvl, Kingdom k); // konstruktors ar jau zināmiem datiem
        virtual ~Hero() {} // virtuālais destruktors lai pareizi izdzēstu Finn vai Jake no atmiņas
        virtual void introduceMyself() { std::cout << "[Hero] " << name; } // virtuālā metode varoņa parādīšanai
        virtual int specialAttack() { return 10 + level * 2; } // virtuālā metode sitiena spēkam
        virtual int getClassId() { return 0; } // atdod klases numuru priekš binārā faila
        virtual int getSpecialStat() { return 0; } // atdod īpašo parametru (zobens vai stiepšanās)
        std::string getName() { return name; } // paņem varoņa vārdu
        int getHp() { return hp; } // paņem pašreizējo dzīvību
        int getMaxHp() { return maxHp; } // paņem maksimālo hp
        int getLevel() { return level; } // paņem līmeni
        Kingdom getHome() { return home; } // paņem karaļvalsti
        Hero& heal(int amount); // ārstē varoni un atgriež *this (lai var izsaukt ķēdē)
        Hero& takeDamage(int dmg); // atņem dzīvību un atgriež *this
        void restoreProgress(int savedHp, int savedXp); // atjauno hp un xp pēc ielādes no faila
        Hero& operator+=(int gainedXp); // pārslogots += operators lai pieliktu XP
        void writeToFile(std::fstream& f); // saglabā vienu varoni binārajā failā
    };

    Hero* createHeroFromFile(std::fstream& f); // funkcija kas nolasa vienu varoni no binārā faila

    class FinnHero : public Hero { // Finna klase kas manto visu no Hero
        int swordPower; // Finna īpašais rādītājs zobena spēks
    public:
        FinnHero(std::string n, int maxH = 100, int lvl = 1, Kingdom k = Kingdom::Candy, int sword = 14) // konstruktors ar noklusētām vērtībām
            : Hero(n, maxH, lvl, k) { swordPower = sword; } // padod pamata datus Hero konstruktoram un saglabā zobenu
        void introduceMyself() { std::cout << "[Finn] " << name << " (Sword: " << swordPower << ")"; } // parāda Finna info
        int specialAttack() { return swordPower + level * 4; } // aprēķina Finna sitiena stiprumu
        int getClassId() { return 1; } // Finna ID numurs binārajam failam ir 1
        int getSpecialStat() { return swordPower; } // atdod zobena spēku
    };

    class JakeHero : public Hero { // Džeika klase kas arī manto visu no Hero
        int stretchLevel; // Džeika īpašais rādītājs stiepšanās līmenis
    public:
        JakeHero(std::string n, int maxH = 120, int lvl = 1, Kingdom k = Kingdom::Candy, int stretch = 12) // konstruktors ar noklusētām vērtībām
            : Hero(n, maxH, lvl, k) { stretchLevel = stretch; } // padod pamatdatus Hero konstruktoram un saglabā stiepšanos
        void introduceMyself() { std::cout << "[Jake] " << name << " (Stretch: " << stretchLevel << ")"; } // parāda Džeika info
        int specialAttack() { return stretchLevel + level * 3; } // aprēķina Džeika sitiena stiprumu
        int getClassId() { return 2; } // Džeika ID numurs binārajam failam ir 2
        int getSpecialStat() { return stretchLevel; } // atdod stiepšanās līmeni
    };

    std::ostream& operator<<(std::ostream& out, Hero* h); // pārslogots << operators lai varoni varētu vienkārši izprintēt ar cout
}
#endif // beidzas HERO_H pārbaude