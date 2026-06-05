#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <clocale>
using namespace std;
struct Player
{
    int hp = 100;
    int maxHp = 100;
    int gold = 50;
    int attack = 15;
    int defense = 0;
    int mercyCount = 0;
    int killCount = 0;
    bool sword = false;
    bool armor = false;
};
struct Enemy
{
    string name;
    int hp;
    int maxHp;
    int attack;
    int goldReward;
    bool canMercy = true;
    bool canFlee = true;       
};
enum CombatResult { VICTORY, MERCY, FLED_TO_HUB, DEATH };
void gameOver()
{
    cout << "\n\n====================\n";
    cout << "   GAME OVER\n";
    cout << "Вы погибли... Мир остался сломанным.\n";
    cout << "====================\n";
    exit(0);
}
void saveGame(Player p)
{
    ofstream save("save.txt");
    if (save.is_open())
    {
        save << p.hp << endl << p.maxHp << endl << p.gold << endl
            << p.attack << endl << p.defense << endl
            << p.mercyCount << endl << p.killCount << endl
            << p.sword << endl << p.armor << endl;
        save.close();
        cout << "\nИгра сохранена!\n";
    }
}
void loadGame(Player& p)
{
    ifstream save("save.txt");
    if (save.is_open())
    {
        save >> p.hp >> p.maxHp >> p.gold >> p.attack >> p.defense
            >> p.mercyCount >> p.killCount >> p.sword >> p.armor;
        save.close();
        cout << "\nСохранение загружено!\n";
    }
    else cout << "\nСохранение не найдено!\n";
}
void stats(Player p)
{
    cout << "\n====== СТАТИСТИКА ======\n";
    cout << "HP: " << p.hp << "/" << p.maxHp << endl;
    cout << "Золото: " << p.gold << endl;
    cout << "Атака: " << p.attack << endl;
    cout << "Защита: " << p.defense << endl;
    cout << "Пощажено: " << p.mercyCount << endl;
    cout << "Убито: " << p.killCount << endl;
    cout << "========================\n";
}
void shop(Player& p)
{
    int choice;
    while (true)
    {
        cout << "\n===== МАГАЗИН =====\n";
        cout << "Золото: " << p.gold << endl;
        cout << "1. Зелье (+30 HP) - 20 золота\n";
        cout << "2. Железный меч (+10 атаки) - 50 золота\n";
        cout << "3. Броня (+20 макс. HP + 5 защиты) - 40 золота\n";
        cout << "4. Уйти\n";
        cin >> choice;
        if (choice == 1)
        {
            if (p.gold >= 20)
            {
                p.gold -= 20;
                p.hp += 30;
                if (p.hp > p.maxHp) p.hp = p.maxHp;
                cout << "Вы выпили зелье. +30 HP\n";
            }
            else cout << "Не хватает золота.\n";
        }
        else if (choice == 2 && !p.sword && p.gold >= 50)
        {
            p.gold -= 50; p.attack += 10; p.sword = true;
            cout << "Вы купили меч. Атака +10!\n";
        }
        else if (choice == 3 && !p.armor && p.gold >= 40)
        {
            p.gold -= 40;
            p.maxHp += 20; p.hp += 20; p.defense += 5; p.armor = true;
            cout << "Вы купили броню. +20 HP и +5 защиты!\n";
        }
        else if (choice == 4) return;
        else cout << "Нельзя купить.\n";
    }
}
CombatResult combat(Player& p, Enemy e, bool isFinalBoss = false)
{
    if (isFinalBoss)
    {
        cout << "\n=== ФИНАЛЬНАЯ БИТВА: " << e.name << " ===\n";
        p.hp = p.maxHp;                   
        cout << "Ваше здоровье полностью восстановлено перед решающей битвой.\n";
    }
    else
    {
        cout << "\n=== БИТВА С " << e.name << " ===\n";
    }
    int enemyHp = e.hp;
    while (p.hp > 0 && enemyHp > 0)
    {
        cout << "\nВаше HP: " << p.hp << "/" << p.maxHp
            << " | HP " << e.name << ": " << enemyHp << "/" << e.maxHp << endl;
        cout << "1. Атаковать\n";
        cout << "2. Пощадить\n";
        if (!isFinalBoss && e.canFlee)
            cout << "3. Убежать в Хаб\n";
        else if (isFinalBoss)
            cout << "   (Убежать невозможно)\n";
        int choice;
        cin >> choice;
        if (choice == 1) 
        {
            int dmg = p.attack + (rand() % 7 - 3);
            if (p.sword) dmg += 5;
            dmg = max(1, dmg);
            enemyHp -= dmg;
            cout << "Вы нанесли " << dmg << " урона!\n";
        }
        else if (choice == 2) 
        {
            if (e.canMercy && rand() % 2 == 0)
            {
                cout << "Вы успешно пощадили " << e.name << "!\n";
                p.mercyCount++;
                return MERCY;
            }
            else
            {
                cout << e.name << " отказался от пощады!\n";
            }
        }
        else if (choice == 3 && !isFinalBoss && e.canFlee) 
        {
            if (rand() % 100 < 70)
            {
                cout << "Вы успешно убежали обратно в Разрушенный Хаб!\n";
                return FLED_TO_HUB;
            }
            else
            {
                cout << "Не удалось убежать!\n";
            }
        }
        else if (isFinalBoss && choice == 3)
        {
            cout << "Убежать от Саймона невозможно...\n";
        }
        if (enemyHp <= 0) break;
        int enemyDmg = e.attack + (rand() % 6);
        int reduced = max(0, enemyDmg - p.defense);
        p.hp -= reduced;
        if (isFinalBoss)
        {
            cout << "Саймон: Ты стал настоящей мразью... Я должен был это остановить раньше.\n";
        }
        else
        {
            cout << e.name << " нанёс вам " << reduced << " урона!\n";
        }
        if (p.hp <= 0)
        {
            p.hp = 0;
            return DEATH;
        }
    }
    if (enemyHp <= 0)
    {
        cout << "\n" << e.name << " повержен!\n";
        p.killCount++;
        int reward = e.goldReward + (rand() % 20);
        p.gold += reward;
        cout << "+ " << reward << " золота!\n";
        return VICTORY;
    }
    return DEATH;
}
void glitcikFight(Player& p)
{
    Enemy e = { "Глитчик", 65, 65, 13, 35, true, true };
    combat(p, e);
}
void buguliaFight(Player& p)
{
    Enemy e = { "Багуля", 80, 80, 16, 50, true, true };
    combat(p, e);
}
void errorFight(Player& p)
{
    Enemy e = { "Ошибка-404", 95, 95, 20, 65, true, true };
    combat(p, e);
}
void kingFight(Player& p)
{
    Enemy e = { "Король Исключений", 130, 130, 24, 120, true, true };
    combat(p, e);
}
void simonFight(Player& p)
{
    Enemy e = { "Саймон", 200, 200, 28, 0, false, false }; 
    combat(p, e, true); // true = финальный босс
}
int main()
{
    srand(time(0));
    setlocale(LC_ALL, "Rus");
    Player player;
    int choice;
    while (true)
    {
        cout << "\n===== BROKEN GAME =====\n";
        cout << "1. Новая игра\n2. Загрузить\n3. Выход\n";
        cin >> choice;
        if (choice == 1)
        {
            break;
        }
        if (choice == 2) 
        {   loadGame(player); 
            break; 
        }
        if (choice == 3)
        {
            return 0;
        }
    }
    cout << "\nКогда-то это была обычная игра...\n";
    cout << "Но потом всё сломалось.\nИ пришёл Саймон.\n\n";
    cout << "Саймон: Нужно восстановить этот мир...\n";
    bool explored = false;
    int progress = 0;
    while (true)
    {
        cout << "\n===== ЗАБРОШЕННЫЙ ХАБ =====\n";
        cout << "1. Магазин\n";
        cout << "2. Продолжить путь\n";
        cout << "3. Статистика\n";
        cout << "4. Сохранить\n";
        cout << "5. Выход\n";
        cin >> choice;
        if (choice == 1) shop(player);
        else if (choice == 2)
        {
            if (progress >= 4)
            {
                cout << "Путь завершён...\n";
                continue;
            }
            CombatResult result = VICTORY;
            if (progress == 0)
            {
                glitcikFight(player);
                progress = 1;
                if (player.killCount == 1) cout << "\nСаймон выглядит обеспокоенным.\n";
            }
            else if (progress == 1)
            {
                cout << "\nПереход в Поляну Глюков...\n";
                if (player.killCount >= 2) cout << "===== ИСКАЖЁННАЯ ПОЛЯНА =====\n";
                else if (player.mercyCount >= 1) cout << "===== ЦВЕТУЩАЯ ПОЛЯНА =====\n";
                else cout << "===== ПОЛЯНА ГЛЮКОВ =====\n";
                buguliaFight(player);
                progress = 2;
                if (player.killCount >= 2) cout << "\nСаймон: Ты уверен в своих решениях?\n";
            }
            else if (progress == 2)
            {
                errorFight(player);
                progress = 3;
                if (player.killCount >= 3) cout << "\nСаймон выглядит очень мрачным.\n";
            }
            else if (progress == 3)
            {
                kingFight(player);
                progress = 4;

                if (player.killCount >= 4)
                {
                    cout << "\nСаймон больше не может смотреть на это...\n";
                    simonFight(player);
                }
            }
            if (player.hp <= 0) gameOver();
        }
        else if (choice == 3) stats(player);
        else if (choice == 4) saveGame(player);
        else if (choice == 5) return 0;
    }
    cout << "\n===== ИТОГ ПУТИ =====\n";
    if (player.killCount >= 4)
        cout << "Путь Геноцида. Мир полностью разрушен...\n";
    else if (player.mercyCount >= 4)
        cout << "Путь Милосердия. Мир восстановлен!\n";
    else
        cout << "Нейтральный путь.\n";
    saveGame(player);
    cout << "\nСпасибо за игру!\n";
    return 0;
}