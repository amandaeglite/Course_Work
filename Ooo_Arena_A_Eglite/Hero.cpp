#include "Hero.h"

namespace Ooo {
    std::string kingdomToString(Kingdom k) { // pārvērš kodu tekstā un apakšā pārbauda vai tie kingsoms eksistē
        if(k== Kingdom::Candy) return "Candy kingdom";
        if(k == Kingdom::Ice) return "Ice kingdom";
        if(k== Kingdom::Fire) return "Fire kingdom";
        if(k== Kingdom::LumpySpace) return "Lumpy space";
        return "Unknown"; // ja noiet greizi tad unknown
    }

    Hero::Hero() { // default konstruktors
        name = "Adventurer";
        hp = 100; //sākuma dzīvība
        maxHp = 100;
        level = 1;
        xp = 0;
        home = Kingdom::Candy; // sākuma karaļvalsts
    }

    Hero::Hero(std::string n, int maxH, int lvl, Kingdom k) { // konstruktors ar jau dotiem datiem lai saglabātu
        name = n;
        hp = maxH;
        maxHp = maxH;
        level = lvl;
        xp = 0;
        home = k;
    }

    Hero& Hero::heal(int amount) { // atjauno hp
        hp = clampValue(hp + amount, 0, maxHp); // neļauj pāriet pāri max hp
        return *this; // atgriež pašu objektu izsaukumam
    }

    Hero& Hero::takeDamage(int dmg) { // samazina dzīvību pēc sitiena
        hp= clampValue(hp - dmg,0, maxHp); // neļauj nokrist zem nulles
        return *this;
    }

    Hero& Hero::operator+=(int dabutsXp) { // pievieno xp
        if (dabutsXp < 0) return *this; //ignorē xp zem 0
        xp += dabutsXp; // pieskaita jauno xp
        while (xp >= XP_PER_LEVEL) { // kamēr xp >= par tā līmeņa vajadzīgo xp kurš tagad ir
            xp -= XP_PER_LEVEL; //atņem visus 100 xp
            level++; // level up
            maxHp += 15; // palielina max dzīvību
            hp= maxHp; // izārstē varoni
            std::cout << "  * " << name << " leveled up to level " << level << "! *\n"; 
        }
        return *this;
    }

    void Hero::writeToFile(std::fstream& f) { // saglabā varoni binārajā failā
        unsigned char type=(unsigned char)getClassId(); // klases numurs vienā baitā
        unsigned char len= (unsigned char)name.length(); // vārda garums vienā baitā
        unsigned char lvl= (unsigned char)clampValue(level, 1, 255); // līmenis vienā baitā
        unsigned char k= (unsigned char)home; // kingdom vienā baitā
        int bonus = getSpecialStat(); // iegūst zobena vai stiepšanās vērtību (finam ir zobens, džeikam stiepšanās)

        f.write((char*)&type, 1); // klases tips
        f.write((char*)&len, 1); // vārda garums
        f.write(name.c_str(), len); // vārda burti
        f.write((char*)&hp, sizeof(int));
        f.write((char*)&maxHp, sizeof(int));
        f.write((char*)&xp, sizeof(int));
        f.write((char*)&lvl, 1);
        f.write((char*)&k, 1); // kingdom
        f.write((char*)&bonus, sizeof(int)); // īpašais parametrs (specialstat)
    }

    Hero* Hero::createFromFile(std::fstream& f) { // nolasa vienu varoni no binārā faila
        unsigned char type =0, len =0, lvl =0, k =0; // mainīgie viena baita vērtībām
        int rHp = 0, rMaxHp = 0, rXp = 0, bonus = 0; //mainīgie skaitļiem
        char buf[31]; //masīvs vārda nolasīšanai

        f.read((char*)&type, 1); //nolasa klases tipu
        f.read((char*)&len, 1); //nolasa vārda garumu
        if (!f || len== 0 ||len> 30) return nullptr; //pārtrauc ja garums nederīgs
        f.read(buf, len); //nolasa vārda burtus
        buf[len] = '\0'; //pieliek teksta beigu simbolu

        f.read((char*)&rHp, sizeof(int));
        f.read((char*)&rMaxHp, sizeof(int));
        f.read((char*)&rXp, sizeof(int));
        f.read((char*)&lvl, 1);
        f.read((char*)&k, 1);
        f.read((char*)&bonus, sizeof(int));

        if (!f || rMaxHp <= 0|| rHp <0 || rHp>rMaxHp ||k > 3) return nullptr; // pārbauda vai skaitļi ir atļautie

        Kingdom homeK = (Kingdom)k; // pārvērš skaitli atpakaļ par kingdom
        Hero* h= nullptr; // pointeris jaunajam varonim
        if(type== 1){ // ja ir Finn
            h=new FinnHero(std::string(buf), rMaxHp, lvl, homeK, bonus); // izveido FinnHero objektu
        }else if (type ==2){ // ja tas ir Jake
            h = new JakeHero(std::string(buf), rMaxHp, lvl, homeK, bonus); //izveido JakeHero objektu
        } else{ // ja klases numura nav
            return nullptr; // tukšs pointeris
        }
        h->hp = rHp; // atjauno saglabāto hp
        h->xp = rXp; // atjauno saglabāto xp
        return h; // atgriež gatavo varoni
    }

    std::ostream& operator<<(std::ostream& out, Hero* h) { // pārslogots izvades operators
        if (h == nullptr) return out; // nedara neko ja pointeris ir tukšs
        h->introduceMyself(); // izsauc iepazīstināšnas metodi un parāda lvl, hp, max hp un kindgdom
        out << " | Lvl: " << h->getLevel() << " | HP: " << h->getHp()
            << "/" << h->getMaxHp() << " | Home: " << kingdomToString(h->getHome());
        return out;
    }
}