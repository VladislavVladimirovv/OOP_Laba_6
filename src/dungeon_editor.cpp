#include "dungeon_editor.h"
#include <iostream>
#include <fstream>
#include <random>
#include <limits>
#include <algorithm>

DungeonEditor::DungeonEditor() {
    eventNotifier.attach(&logger);
    eventNotifier.attach(&screen);
    
    std::ofstream logFile("log.txt", std::ios::app);
    if (logFile.is_open()) {
        logFile << "=== Редактор подземелья запущен ===\n";
        logFile.close();
    }
}

void DungeonEditor::addNPC() {
    std::string type, name;
    float x, y;
    
    std::cout << "\nДобавление NPC:\n";
    std::cout << "Тип (Bear/Elf/Robber): ";
    std::cin >> type;
    
    std::cout << "Имя: ";
    std::cin >> name;
    
    std::cout << "Координата X (0-500): ";
    std::cin >> x;
    
    std::cout << "Координата Y (0-500): ";
    std::cin >> y;
    
    if (x < 0 || x > 500 || y < 0 || y > 500) {
        std::cout << "Ошибка: координаты должны быть в диапазоне 0-500!\n";
        return;
    }
    
    auto npc = NPCFactory::createNPC(type, name, x, y);
    if (npc) {
        npcs.push_back(npc);
        std::cout << "NPC добавлен успешно!\n";
    } else {
        std::cout << "Ошибка: неверный тип NPC!\n";
    }
}

void DungeonEditor::printAll() const {
    std::cout << "\n=== Список всех NPC ===\n";
    std::cout << "Всего NPC: " << npcs.size() << "\n\n";
    
    int index = 1;
    for (const auto& npc : npcs) {
        std::cout << index++ << ". Тип: " << npc->getType()
                  << ", Имя: " << npc->getName()
                  << ", X: " << npc->getX()
                  << ", Y: " << npc->getY()
                  << ", Состояние: " << (npc->isAlive() ? "Жив" : "Мертв")
                  << std::endl;
    }
    if (npcs.empty()) {
        std::cout << "(список пуст)\n";
    }
    std::cout << "=======================\n";
}

void DungeonEditor::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file) {
        std::cout << "Ошибка открытия файла для записи!\n";
        return;
    }
    
    file << npcs.size() << std::endl;
    for (const auto& npc : npcs) {
        npc->save(file);
    }
    
    file.close();
    std::cout << "Данные сохранены в файл: " << filename << std::endl;
    
    eventNotifier.notify("Сохранено " + std::to_string(npcs.size()) + " NPC в файл: " + filename);
}

void DungeonEditor::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cout << "Ошибка открытия файла для чтения!\n";
        eventNotifier.notify("Ошибка загрузки из файла: " + filename + " (файл не найден)");
        return;
    }
    
    npcs.clear();
    int count;
    file >> count;
    
    for (int i = 0; i < count; i++) {
        auto npc = NPCFactory::loadFromFile(file);
        if (npc) {
            npcs.push_back(npc);
        }
    }
    
    file.close();
    std::cout << "Загружено " << npcs.size() << " NPC из файла: " << filename << std::endl;
    
    eventNotifier.notify("Загружено " + std::to_string(npcs.size()) + " NPC из файла: " + filename);
}

void DungeonEditor::battleMode() {
    float range;
    std::cout << "\n=== БОЕВОЙ РЕЖИМ ===\n";
    std::cout << "Введите дальность атаки: ";
    std::cin >> range;
    
    std::cout << "\nНачинается битва...\n";
    std::cout << "NPC до битвы: " << npcs.size() << std::endl;
    
    BattleVisitor visitor(range, &eventNotifier);
    visitor.visit(npcs);
    
    std::cout << "\nБитва завершена!\n";
    std::cout << "Выживших NPC: " << npcs.size() << std::endl;
    std::cout << "Логи сохранены в log.txt\n";
    
    eventNotifier.notify("Битва завершена. Выжило: " + std::to_string(npcs.size()) + " NPC");
}

void DungeonEditor::addRandomNPCs() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> distCoord(0, 500);
    std::uniform_int_distribution<> distType(0, 2);
    
    std::string types[] = {"Bear", "Elf", "Robber"};
    std::string names[] = {"Grizzly", "Legolas", "Robin", "Boromir", 
                           "Beorn", "Arwen", "Aragorn", "Gimli"};
    
    for (int i = 0; i < 5; i++) {
        int typeIdx = distType(gen);
        int nameIdx = i % 8;
        float x = distCoord(gen);
        float y = distCoord(gen);
        
        auto npc = NPCFactory::createNPC(types[typeIdx], 
                                       names[nameIdx] + std::to_string(i),
                                       x, y);
        npcs.push_back(npc);
    }
    
    std::cout << "Добавлено 5 случайных NPC\n";
    
    eventNotifier.notify("Добавлено 5 случайных NPC");
}

void DungeonEditor::showRules() {
    std::cout << "\n=== ПРАВИЛА СОВМЕСТИМОСТИ ===\n";
    std::cout << "1. Эльфы убивают разбойников\n";
    std::cout << "2. Разбойники убивают разбойников\n";
    std::cout << "3. Медведи убивают эльфов\n";
    std::cout << "4. Остальные комбинации не атакуют друг друга\n";
    std::cout << "=============================\n";
}

void DungeonEditor::showMenu() {
    while (true) {
        std::cout << "\n=== РЕДАКТОР ПОДЗЕМЕЛЬЯ ===\n";
        std::cout << "1. Добавить NPC\n";
        std::cout << "2. Показать всех NPC\n";
        std::cout << "3. Сохранить в файл\n";
        std::cout << "4. Загрузить из файла\n";
        std::cout << "5. Боевой режим\n";
        std::cout << "6. Добавить случайных NPC (для теста)\n";
        std::cout << "7. Правила совместимости\n";
        std::cout << "8. Выход\n";
        std::cout << "Выбор: ";
        
        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: addNPC(); break;
            case 2: printAll(); break;
            case 3: saveToFile("dungeon.txt"); break;
            case 4: loadFromFile("dungeon.txt"); break;
            case 5: battleMode(); break;
            case 6: addRandomNPCs(); break;
            case 7: showRules(); break;
            case 8: 
                std::cout << "\nВыход из программы. До свидания!\n";
                eventNotifier.notify("Программа завершена");
                return;
            default: 
                std::cout << "Неверный выбор!\n";
                eventNotifier.notify("Неверный выбор в меню: " + std::to_string(choice));
        }
    }
}
