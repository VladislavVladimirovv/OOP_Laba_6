#include "dungeon_editor.h"
#include <iostream>

int main() {
    std::cout << "=== РЕДАКТОР ПОДЗЕМЕЛЬЯ для Balagur Fate 3 ===\n\n";
    
    std::cout << "ПРАВИЛА СОВМЕСТИМОСТИ:\n";
    std::cout << "1. Эльфы убивают разбойников\n";
    std::cout << "2. Разбойники убивают разбойников\n";
    std::cout << "3. Медведи убивают эльфов\n\n";
    
    DungeonEditor editor;
    
    std::cout << "=== АВТОМАТИЧЕСКАЯ ДЕМОНСТРАЦИЯ ===\n\n";
    
    std::cout << "1. Добавляем случайных NPC...\n";
    editor.addRandomNPCs();
    std::cout << "   Добавлено 5 случайных NPC\n\n";
    
    std::cout << "2. Список всех NPC:\n";
    editor.printAll();
    std::cout << "\n";
    
    std::cout << "3. Сохраняем NPC в файл 'dungeon.txt'...\n";
    editor.saveToFile("dungeon.txt");
    std::cout << "   Файл сохранен\n\n";
    
    std::cout << "4. Загружаем NPC из файла 'dungeon.txt'...\n";
    editor.loadFromFile("dungeon.txt");
    std::cout << "   Файл загружен\n\n";
    
    std::cout << "5. Запускаем боевой режим (дальность: 1000м)...\n";
    std::cout << "   Введите дальность атаки: 1000\n";
    
    std::ofstream inputFile("temp_input.txt");
    inputFile << "1000\n";
    inputFile.close();
    
    std::ifstream in("temp_input.txt");
    std::streambuf* cinbuf = std::cin.rdbuf();
    std::cin.rdbuf(in.rdbuf());
    
    editor.battleMode();
    
    std::cin.rdbuf(cinbuf);
    
    std::remove("temp_input.txt");
    
    std::cout << "\n=== ДЕМОНСТРАЦИЯ ЗАВЕРШЕНА ===\n";
    std::cout << "Созданы файлы:\n";
    std::cout << "- dungeon.txt - сохраненные NPC\n";
    std::cout << "- log.txt - логи битв\n\n";
    
    std::cout << "Переход в интерактивный режим...\n";
    std::cout << "Теперь вы можете управлять программой вручную.\n\n";
    
    editor.showMenu();
    
    return 0;
}