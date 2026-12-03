#include "Hero.h" // pieslēdz Hero.h failu ar klašu aprakstiem

namespace Ooo{
    std::string kingdomToString(Kingdom k){ // pārvērš karaļvalsts kodu uz tekstu
        if (k== Kingdom::Candy) return "Candy kingdom";
        if (k== Kingdom::Ice) return "Ice kingdom";
        if (k== Kingdom::Fire) return "Fire kingdom";
        if (k== Kingdom::LumpySpace) return "Lumpy space";
        return "Unknown"; //ja gadījumā kods ir dīvains atdod "Unknown"
    }

    Hero::Hero() { // noklusētais Hero konstruktors
        name= "Adventurer"; hp= 100; maxHp = 100; //iedod  vārdu un 100 hp
        level = 1; xp =0; home = Kingdom::Candy; // iedod 1. līmeni, 0 XP un Candy karaļvalsti
    }

    Hero::Hero(std::string n, int maxH, int lvl, Kingdom k) { // konstruktors ar parametriem
        name= n; hp = maxH; maxHp = maxH; // saglabā vārdu un uzliek pilnu hp
        level = lvl; xp = 0;home = k; //saglabā līmeni sāk ar 0 XP un ieliek karaļvalsti
    }

    Hero& Hero::heal(int amount) {hp = clampValue(hp + amount, 0, maxHp); return *this; } // pieliek dzīvību bet ne vairāk par maxHp
    Hero& Hero::takeDamage(int dmg) { hp = clampValue(hp - dmg, 0, maxHp); return *this; } // atņem dzīvību bet ne zem 0

    void Hero::restoreProgress(int savedHp, int savedXp) { // atjauno saglabāto dzīvību un XP
        hp = clampValue(savedHp, 0, maxHp); // drošības pēc notur hp pieļaujamās robežās
        xp= (savedXp>= 0) ? savedXp : 0; // ja XP nav negatīvs tad liek to, citādi 0
    }

    Hero& Hero::operator+=(int gainedXp) { // operators kas pieliek XP un paceļ līmeni
        if (gainedXp< 0) return *this; // mīnusa XP ignorē
        xp += gainedXp; // pieskaita dabūto XP
        while(xp >= XP_PER_LEVEL){ // kamēr XP pietiek jaunam līmenim (vismaz 100)
            xp -= XP_PER_LEVEL; level++; maxHp+= 15; hp = maxHp; // noņem 100 XP, paceļ līmeni, pieliek +15 maxHP un izārstē
            std::cout << "  * " << name << " leveled up to level " << level << "! *\n";
        }
        return *this; // atgriež pašu varoņa objektu
    }

    void Hero::writeToFile(std::fstream& f){ //ieraksta varoni binārajā failā
        unsigned char type= (unsigned char)getClassId(); // klases numuru ieliek 1 baitā
        unsigned char len = (unsigned char)name.length(); // vārda garumu ieliek 1 baitā
        unsigned char lvl = (unsigned char)clampValue(level, 1, 255); // līmeni ierobežo 1-255 lai ielien 1 baitā
        unsigned char k= (unsigned char)home; // karaļvalsts kodu ieliek 1 baitā
        int bonus = getSpecialStat(); // paņem zobena vai stiepšanās vērtību

        f.write((char*)&type, 1); f.write((char*)&len, 1); // ieraksta klases ID un vārda garumu
        f.write(name.c_str(), len); // ieraksta pašus vārda burtus
        f.write((char*)&hp, sizeof(int)); f.write((char*)&maxHp, sizeof(int)); // ieraksta hp un maxHp
        f.write((char*)&xp, sizeof(int)); f.write((char*)&lvl, 1); // ieraksta xp un 1 baita līmeni
        f.write((char*)&k, 1); f.write((char*)&bonus, sizeof(int)); // ieraksta karaļvalsti un īpašo parametru
    }

    Hero* createHeroFromFile(std::fstream& f) { // nolasa vienu varoni no binārā faila
        unsigned char type = 0, len = 0, lvl = 0, k = 0; // mainīgie 1 baita vērtībām
        int rHp = 0, rMaxHp = 0, rXp = 0, bonus = 0; // mainīgie parastiem skaitļiem
        char buf[31]; // vieta kur ielasīt vārdu līdz 30 burtiem + beigu '\0'
        f.read((char*)&type, 1); // nolasa klases numuru
        f.read((char*)&len, 1); // nolasa vārda garumu
        if (!f || len == 0 || len > 30) return nullptr; // ja fails beidzies vai garums pa lielu, pārtrauc
        f.read(buf, len); // nolasa tik burtus cik rādīja len
        buf[len] = '\0'; // pieliek teksta beigu simbolu

        f.read((char*)&rHp, sizeof(int)); f.read((char*)&rMaxHp, sizeof(int)); // nolasa hp un maxHp
        f.read((char*)&rXp, sizeof(int)); f.read((char*)&lvl, 1); // nolasa xp un līmeni
        f.read((char*)&k, 1); f.read((char*)&bonus, sizeof(int)); // nolasa karaļvalsti un īpašo parametru
        if (!f || rMaxHp <=0 || rHp < 0 || rHp > rMaxHp || k > 3) return nullptr; // pārbauda vai skaitļi ir loģiski

        Hero* h= nullptr; // tukšs pointeris jaunajam varonim
        if (type== 1) h = new FinnHero(std::string(buf), rMaxHp, lvl, (Kingdom)k, bonus); // ja 1 tad taisa Finnu
        else if (type == 2) h = new JakeHero(std::string(buf), rMaxHp, lvl, (Kingdom)k, bonus); // ja 2 tad taisa Džeiku
        else return nullptr; // ja nav ne 1, ne 2 tad kļūda
        h->restoreProgress(rHp, rXp); // uzliek atpakaļ īsto hp un xp
        return h; // atdod gatavo varoni
    }

    std::ostream& operator<<(std::ostream& out, Hero* h) { // pārslogots << operators Hero pointerim
        if (h == nullptr) return out; // ja pointeris tukšs, neko nedara
        h->introduceMyself(); // izsauc Finna vai Džeika iepazīstināšanas metodi
        out << " | Lvl: " << h->getLevel() << " | HP: " << h->getHp() // pieliek līmeni un dzīvību
            << "/" << h->getMaxHp() << " | Home: " << kingdomToString(h->getHome()); // pieliek maxHP un karaļvalsti
        return out; // atgriež out tālākai printēšanai
    }
}