#include <SFML/Graphics.hpp>  
#include <vector>             
#include <random>             
#include <string>             
#include <iostream>           
#include <algorithm>          
#include <sstream>            

using namespace std;         

//  Принцип ООП: ИНКАПСУЛЯЦИЯ
// Класс Cell инкапсулирует все данные и поведение одной клетки
class Cell {
private:
    // Приватные поля - внутреннее состояние скрыто от внешнего мира
    bool mine = false;      // True - если в клетке есть мина
    bool opened = false;    // True - если клетка открыта игроком
    bool flagged = false;   // True - если на клетке установлен флаг
    int adj = 0;            // Количество мин в соседних клетках

public:
    //  Принцип ООП: ИНТЕРФЕЙС 
    // Геттеры - контролируемый доступ к данным (только чтение)
    bool isMine() const { return mine; }                    // Проверить, есть ли мина
    bool isOpened() const { return opened; }                // Проверить, открыта ли клетка
    bool isFlagged() const { return flagged; }              // Проверить, есть ли флаг
    int getAdjacentMines() const { return adj; }            // Получить количество соседних мин
    
    // Сеттеры - контролируемое изменение состояния
    void setMine(bool value) { mine = value; }              // Установить/убрать мину
    void setOpened(bool value) { opened = value; }          // Открыть/закрыть клетку
    void setFlagged(bool value) { flagged = value; }        // Установить/убрать флаг
    void setAdjacentMines(int value) { adj = value; }       // Установить количество соседних мин
    
    // Методы для изменения состояния
    void toggleFlag() { flagged = !flagged; }               // Переключить состояние флага
    void open() { opened = true; }                          // Открыть клетку
};

// Перечисление состояний игры
enum GameState { RUNNING, WON, LOST };  // RUNNING - игра идет, WON - победа, LOST - поражение

// Принцип ООП: КОМПОЗИЦИЯ + ИНКАПСУЛЯЦИЯ // Класс Game композиционно содержит множество Cell объектов
class Game {
private:
    // ПРИНЦИП ООП: СКРЫТИЕ ДАННЫХ 
    // Все внутренние данные приватные - защищены от неправильного использования
    int cols = 9, rows = 9;        // Размеры игрового поля (колонки x строки)
    int totalMines;                // Общее количество мин на поле
    int foundMines;                // Количество правильно отмеченных флагами мин
    vector<Cell> grid;             // Вектор клеток - Game "имеет" Cell'ы (КОМПОЗИЦИЯ)
    GameState state = RUNNING;     // Текущее состояние игры
    bool generated = false;        // Флаг, указывающий было ли сгенерировано поле

public:
    //ПРИНЦИП ООП: ПУБЛИЧНЫЙ ИНТЕРФЕЙС 
    // Конструктор - вызывается при создании объекта Game
    Game() { reset(); }  // При создании игры сразу вызываем сброс
    
    // Геттеры для доступа к состоянию (без возможности изменения)
    int getCols() const { return cols; }                    // Получить количество колонок
    int getRows() const { return rows; }                    // Получить количество строк
    int getTotalMines() const { return totalMines; }        // Получить общее количество мин
    int getFoundMines() const { return foundMines; }        // Получить количество найденных мин
    GameState getState() const { return state; }            // Получить текущее состояние игры
    const Cell& getCell(int x, int y) const { return grid[idx(x,y)]; }  // Получить клетку по координатам

    // Основные публичные методы - интерфейс для взаимодействия с игрой
    void reset();                    // Сбросить игру в начальное состояние
    void openCell(int x, int y);     // Открыть клетку по координатам
    void toggleFlag(int x, int y);   // Переключить флаг на клетке

private:
    //  ПРИНЦИП ООП: СКРЫТИЕ РЕАЛИЗАЦИИ 
    // Внутренние методы скрыты - внешний код не знает о сложной логике
    
    // Вспомогательные методы
    inline int idx(int x, int y) const { return y * cols + x; }  // Преобразовать координаты в индекс
    inline bool inBounds(int x, int y) const { return x >= 0 && x < cols && y >= 0 && y < rows; }  // Проверить границы
    
    // Внутренняя логика игры
    void placeMinesAvoiding(int avoidX, int avoidY);  // Расставить мины, избегая области
    void floodFill(int sx, int sy);                   // Алгоритм заливки для открытия пустых областей
    void revealAllMines();                            // Показать все мины (при поражении)
    void computeFoundMines();                         // Пересчитать количество найденных мин
    void checkWinCondition();                         // Проверить условия победы
    void debugShowMines();                            // Отладочная информация о минах
};

// РЕАЛИЗАЦИЯ МЕТОДОВ КЛАССА Game 

// Метод для отладочного вывода информации о минах
void Game::debugShowMines() {
    cout << "Расположение мин:" << endl;  // Вывод заголовка
    for(int y = 0; y < rows; ++y) {       // Цикл по всем строкам
        for(int x = 0; x < cols; ++x) {   // Цикл по всем колонкам
            if(grid[idx(x,y)].isMine()) { // Если в клетке есть мина
                cout << "Mina в (" << x << "," << y << ") - флаг: " 
                     << (grid[idx(x,y)].isFlagged() ? "ДА" : "НЕТ") << endl;  // Вывод информации о мине
            }
        }
    }
    
    cout << "Флаги на не-минах:" << endl;  // Вывод заголовка для ложных флагов
    for(int y = 0; y < rows; ++y) {        // Цикл по всем строкам
        for(int x = 0; x < cols; ++x) {    // Цикл по всем колонкам
            if(grid[idx(x,y)].isFlagged() && !grid[idx(x,y)].isMine()) {  // Если флаг на не-мине
                cout << "Ложный флаг в (" << x << "," << y << ")" << endl;  // Вывод информации
            }
        }
    }
}

// Метод сброса игры в начальное состояние
void Game::reset() {
    //  ПРИНЦИП ООП: ИНКАПСУЛЯЦИЯ ЛОГИКИ ИНИЦИАЛИЗАЦИИ 
    random_device rd;        // Создание источника случайности
    mt19937 gen(rd());       // Создание генератора случайных чисел
    uniform_int_distribution<> minesDist(3, 10);  // Распределение для количества мин (3-10)

    totalMines = minesDist(gen);           // Генерация случайного количества мин
    grid.assign(cols * rows, Cell());      // Создание нового пустого поля
    state = RUNNING;                       // Установка состояния "игра идет"
    generated = false;                     // Поле еще не сгенерировано
    foundMines = 0;                        // Обнуление счетчика найденных мин
    
    cout << "Новая игра! Мин: " << totalMines << endl;  // Вывод информации о новой игре
}

// Метод для расстановки мин, избегая области вокруг первого клика
void Game::placeMinesAvoiding(int avoidX, int avoidY) {
    vector<int> positions;  // Вектор для хранения доступных позиций для мин

    // Собираем доступные позиции (избегая области вокруг первого клика)
    for (int y = 0; y < rows; ++y) {          // Цикл по всем строкам
        for(int x = 0; x < cols; ++x) {       // Цикл по всем колонкам
            bool avoid = false;               // Флаг для проверки избегания
            
            // Проверяем 3x3 область вокруг avoidX,avoidY
            for(int oy = -1; oy <= 1; ++oy) {           // Цикл по соседям по Y
                for(int ox = -1; ox <= 1; ++ox) {       // Цикл по соседям по X
                    if (x == avoidX + ox && y == avoidY + oy) avoid = true;  // Если в зоне избегания
                }
            }

            if (!avoid) positions.push_back(idx(x,y));  // Добавляем позицию если не в зоне избегания
        }
    }

    // ===== ГЕНЕРАЦИЯ СЛУЧАЙНЫХ ПОЗИЦИЙ =====
    random_device rd;        // Источник случайности
    mt19937 g(rd());         // Генератор случайных чисел
    shuffle(positions.begin(), positions.end(), g);  // Перемешиваем позиции
    int place = min(totalMines, (int)positions.size());  // Определяем сколько мин можно поставить

    // Расставляем мины
    for (int i = 0; i < place; ++i) {                   // Цикл по количеству мин
        grid[positions[i]].setMine(true);               // Устанавливаем мину в случайную позицию
    }

    // вычисление чисел вокруг мин 
    // Это ДЕТЕРМИНИРОВАННЫЙ алгоритм, а не случайная генерация
    for (int y = 0; y < rows; ++y) {                    // Цикл по всем строкам
        for(int x = 0; x < cols; ++x) {                 // Цикл по всем колонкам
            int adjacentMines = 0;                      // Счетчик мин вокруг
            
            // Проверяем всех 8 соседей
            for(int dy = -1; dy <= 1; ++dy) {           // Цикл по соседям по Y
                for(int dx = -1; dx <= 1; ++dx) {       // Цикл по соседям по X
                    if (dx == 0 && dy == 0) continue;   // Пропускаем саму клетку
                    
                    int nx = x + dx, ny = y + dy;       // Координаты соседа
                    if (inBounds(nx, ny) && grid[idx(nx, ny)].isMine()) {  // Если сосед в границах и с миной
                        ++adjacentMines;                // Увеличиваем счетчик
                    }
                }
            }
            grid[idx(x,y)].setAdjacentMines(adjacentMines);  // Устанавливаем количество соседних мин
        }
    }

    generated = true;  // Устанавливаем флаг что поле сгенерировано
    cout << "Поле сгенерировано с " << totalMines << " минами" << endl;  // Вывод информации
}

// Метод для открытия клетки
void Game::openCell(int x, int y) {
    //  ПРИНЦИП ООП: ВАЛИДАЦИЯ ВХОДНЫХ ДАННЫХ 
    if (!inBounds(x, y) || state != RUNNING) return;  // Проверка границ и состояния игры
    
    Cell& cell = grid[idx(x,y)];                      // Получаем ссылку на клетку
    if (cell.isOpened() || cell.isFlagged()) return;  // Если уже открыта или с флагом - выходим

    if (!generated) {                                 // Если поле еще не сгенерировано
        cout << "Первое нажатие! Генерация поля..." << endl;  // Сообщение о генерации
        placeMinesAvoiding(x, y);                     // Генерация поля с избеганием первого клика
    }

    cell.open();  // Открываем клетку

    if (cell.isMine()) {                  // Если в клетке мина
        cout << "ПОРАЖЕНИЕ! Нажата мина в (" << x << "," << y << ")" << endl;  // Сообщение о поражении
        state = LOST;                     // Устанавливаем состояние "поражение"
        revealAllMines();                 // Показываем все мины
        computeFoundMines();              // Пересчитываем найденные мины
        return;                           // Выходим из метода
    }

    if (cell.getAdjacentMines() == 0) {   // Если вокруг нет мин
        floodFill(x, y);                  // Запускаем алгоритм заливки
    }

    checkWinCondition();  // Проверяем условия победы
}

// Метод для алгоритма заливки (открытие пустых областей)
void Game::floodFill(int sx, int sy) {
    // АЛГОРИТМ ЗАЛИВКИ ДЛЯ РАСКРЫТИЯ ПУСТЫХ ОБЛАСТЕЙ 
    vector<sf::Vector2i> stack{{sx, sy}};  // Создаем стек с начальной позицией

    for(size_t i = 0; i < stack.size(); ++i) {  // Цикл пока стек не пуст
        auto p = stack[i];                      // Берем позицию из стека

        for(int dy = -1; dy <= 1; ++dy) {       // Цикл по соседям по Y
            for(int dx = -1; dx <= 1; ++dx) {   // Цикл по соседям по X
                int nx = p.x + dx, ny = p.y + dy;  // Координаты соседа
                if (!inBounds(nx, ny)) continue;   // Пропускаем если за границами
                
                Cell& neighbor = grid[idx(nx, ny)];  // Получаем ссылку на соседа
                if (!neighbor.isOpened() && !neighbor.isFlagged()) {  // Если не открыт и без флага
                    neighbor.open();              // Открываем соседа
                    if (neighbor.getAdjacentMines() == 0 && !neighbor.isMine()) {  // Если пустая и не мина
                        stack.push_back({nx, ny});  // Добавляем в стек для дальнейшей обработки
                    }
                }
            }
        }
    }
}

// Метод для переключения флага на клетке
void Game::toggleFlag(int x, int y) {
    if (!inBounds(x, y) || state != RUNNING) return;  // Проверка границ и состояния
    
    Cell& cell = grid[idx(x,y)];                      // Получаем ссылку на клетку
    if (cell.isOpened()) return;                      // Игнорируем открытые клетки

    cell.toggleFlag();         // Переключаем флаг
    computeFoundMines();       // Пересчитываем количество угаданных мин
    
    cout << "Флаг в (" << x << "," << y << "). Найдено мин: " << foundMines << "/" << totalMines << endl;  // Вывод информации
    
    if (foundMines == totalMines && state == RUNNING) {  // Если все флаги поставлены но победы нет
        cout << "Найдены все флаги, но победа не наступает. Отладочная информация:" << endl;
        debugShowMines();      // Показываем отладочную информацию
    }
    
    checkWinCondition();       // Проверяем условия победы
}

// Метод для показа всех мин (при поражении)
void Game::revealAllMines() {
    for(auto& cell : grid) {                    // Цикл по всем клеткам
        if(cell.isMine()) cell.setOpened(true); // Открываем все клетки с минами
    }
}

// Метод для подсчета правильно отмеченных мин
void Game::computeFoundMines() {
    int count = 0;                              // Счетчик правильных флагов
    for(auto& cell : grid) {                    // Цикл по всем клеткам
        if(cell.isFlagged() && cell.isMine()) ++count;  // Если флаг на мине - увеличиваем счетчик
    }
    foundMines = count;                         // Сохраняем результат
}

// Метод для проверки условий победы
void Game::checkWinCondition() {
    if (state != RUNNING) return;  // Если игра уже завершена - выходим
    
    // Вариант 1: Все не-мины открыты
    bool allNonMinesOpened = true;  // Флаг для проверки открытия всех не-мин
    int nonMineCells = 0;           // Счетчик не-мин клеток
    
    for(auto& cell : grid) {        // Цикл по всем клеткам
        if (!cell.isMine()) {       // Если клетка не мина
            nonMineCells++;         // Увеличиваем счетчик не-мин
            if (!cell.isOpened()) { // Если клетка не открыта
                allNonMinesOpened = false;  // Сбрасываем флаг
            }
        }
    }

    // Вариант 2: Все мины правильно отмечены флагами
    bool allMinesCorrectlyFlagged = true;  // Флаг для проверки правильной расстановки флагов
    int correctFlags = 0;                  // Счетчик правильных флагов
    
    for(auto& cell : grid) {               // Цикл по всем клеткам
        if (cell.isMine() && !cell.isFlagged()) {  // Если мина без флага
            allMinesCorrectlyFlagged = false;      // Сбрасываем флаг
        }
        if (cell.isFlagged() && !cell.isMine()) {  // Если флаг на не-мине
            allMinesCorrectlyFlagged = false;      // Сбрасываем флаг
        }
        if (cell.isFlagged() && cell.isMine()) {   // Если правильный флаг
            correctFlags++;                        // Увеличиваем счетчик
        }
    }

    // Вывод отладочной информации
    cout << "Проверка победы: не-мин клеток: " << nonMineCells
         << ", правильных флагов: " << correctFlags << "/" << totalMines
         << ", все не-мины открыты: " << allNonMinesOpened 
         << ", все мины отмечены: " << allMinesCorrectlyFlagged << endl;

    if(allNonMinesOpened || allMinesCorrectlyFlagged) {  // Если выполнено условие победы
        state = WON;              // Устанавливаем состояние "победа"
        revealAllMines();         // Показываем все мины
        computeFoundMines();      // Пересчитываем найденные мины
        cout << "=== ПОБЕДА! ===" << endl;  // Сообщение о победе
    }
}

// КЛАСС ДЛЯ ОТРИСОВКИ ЦИФР 
// Демонстрация разделения ответственности
class NumberRenderer {
public:
    // Статический метод для рисования цифр
    static void draw(sf::RenderWindow& window, int number, float x, float y, float size) {
        sf::Color color = getColorForNumber(number);  // Получаем цвет для цифры
        float cellCenter = size / 2;                  // Вычисляем центр клетки

        // Реализация рисования цифр
        if (number == 1) {
            // Рисуем цифру 1 (вертикальная линия)
            sf::RectangleShape line1(sf::Vector2f(3, size-10));  // Создаем линию
            line1.setFillColor(color);                           // Устанавливаем цвет
            line1.setPosition(sf::Vector2f(x + cellCenter - 1.5f, y + 5));  // Позиционируем
            window.draw(line1);                                  // Рисуем линию
        }
        else if (number == 2) {
            // Рисуем цифру 2 (несколько линий)
            sf::RectangleShape line2a(sf::Vector2f(size-10, 3));  // Верхняя горизонтальная
            line2a.setFillColor(color);
            line2a.setPosition(sf::Vector2f(x + 5, y + 5));
            window.draw(line2a);

            sf::RectangleShape line2b(sf::Vector2f(3, size/2-5));  // Правая верхняя вертикальная
            line2b.setFillColor(color);
            line2b.setPosition(sf::Vector2f(x + size - 8, y + 5));
            window.draw(line2b);

            sf::RectangleShape line2c(sf::Vector2f(size-10, 3));  // Средняя горизонтальная
            line2c.setFillColor(color);
            line2c.setPosition(sf::Vector2f(x + 5, y + cellCenter));
            window.draw(line2c);

            sf::RectangleShape line2d(sf::Vector2f(3, size/2-5));  // Левая нижняя вертикальная
            line2d.setFillColor(color);
            line2d.setPosition(sf::Vector2f(x + 5, y + cellCenter));
            window.draw(line2d);

            sf::RectangleShape line2e(sf::Vector2f(size-10, 3));  // Нижняя горизонтальная
            line2e.setFillColor(color);
            line2e.setPosition(sf::Vector2f(x + 5, y + size - 8));
            window.draw(line2e);
        }
        else {
            // Упрощенное рисование для других цифр
            sf::RectangleShape bg(sf::Vector2f(size-10, size-10));  // Фон цифры
            bg.setFillColor(sf::Color::White);                      // Белый фон
            bg.setPosition(sf::Vector2f(x + 5, y + 5));             // Позиционируем фон
            window.draw(bg);                                        // Рисуем фон

            sf::RectangleShape numRect(sf::Vector2f(size-15, 3));   // Горизонтальная линия
            numRect.setFillColor(color);                            // Устанавливаем цвет
            numRect.setPosition(sf::Vector2f(x + 7, y + cellCenter));  // Позиционируем
            window.draw(numRect);                                   // Рисуем линию

            if (number > 3) {
                sf::RectangleShape vertLine(sf::Vector2f(3, size-15));  // Вертикальная линия
                vertLine.setFillColor(color);                       // Устанавливаем цвет
                vertLine.setPosition(sf::Vector2f(x + cellCenter - 1.5f, y + 7));  // Позиционируем
                window.draw(vertLine);                              // Рисуем линию
            }
        }
    }

private:
    //  ПРИНЦИП ООП: ИНКАПСУЛЯЦИЯ ВСПОМОГАТЕЛЬНОЙ ЛОГИКИ 
    // Статический метод для получения цвета по номеру
    static sf::Color getColorForNumber(int number) {
        switch(number) {  // Выбор цвета в зависимости от цифры
            case 1: return sf::Color::Blue;        // 1 - синий
            case 2: return sf::Color(0,128,0);     // 2 - зеленый
            case 3: return sf::Color::Red;         // 3 - красный
            case 4: return sf::Color(0,0,128);     // 4 - темно-синий
            case 5: return sf::Color(128,0,0);     // 5 - темно-красный
            case 6: return sf::Color(0,128,128);   // 6 - бирюзовый
            case 7: return sf::Color::Black;       // 7 - черный
            case 8: return sf::Color(128,128,128); // 8 - серый
            default: return sf::Color::Black;      // По умолчанию - черный
        }
    }
};

//  GAME LOOP - ГЛАВНЫЙ ИГРОВОЙ ЦИКЛ 
int main() {
    // Константы для размера игры
    const int tileSize = 32;          // Размер одной клетки в пикселях
    const int cols = 9, rows = 9;     // Размер игрового поля в клетках
    const int width = cols * tileSize;        // Ширина окна игры
    const int height = rows * tileSize + 60;  // Высота окна (поле + статусбар)

    //  ФАЗА 1: ИНИЦИАЛИЗАЦИЯ 
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(width, height)), "Minesweeper OOP");  // Создание окна
    window.setFramerateLimit(60);     // Ограничение частоты кадров (60 FPS)

    Game game;  // Создаем объект игры - КОМПОЗИЦИЯ на уровне приложения
    
    sf::Font font;        // Объект для шрифта
    bool fontLoaded = false;  // Флаг загрузки шрифта
    
    // Список возможных путей к шрифтам
    vector<string> fontPaths = {
        "/System/Library/Fonts/Arial.ttf",    // Путь для macOS
        "/Library/Fonts/Arial.ttf",           // Альтернативный путь для macOS
        "/System/Library/Fonts/Tahoma.ttf",   // Резервный шрифт
        "/System/Library/Fonts/Helvetica.ttf" // Резервный шрифт
    };
    
    // Попытка загрузить шрифт из разных расположений
    for (const auto& path : fontPaths) {      // Перебор всех путей
        if (font.openFromFile(path)) {        // Попытка загрузить шрифт
            fontLoaded = true;                // Успешная загрузка
            cout << "Шрифт загружен: " << path << endl;  // Сообщение об успехе
            break;                            // Выход из цикла после успеха
        }
    }
    
    if (!fontLoaded) {  // Если шрифт не загружен
        cout << "ОШИБКА: Не удалось загрузить шрифт! Текст не будет отображаться." << endl;  // Сообщение об ошибке
    }

    //  ФАЗА 2: GAME LOOP 
    while(window.isOpen()) {  // Главный игровой цикл (пока окно открыто)
        // ===== ПОДФАЗА 2.1: INPUT HANDLING (ОБРАБОТКА ВВОДА) =====
        auto event = window.pollEvent();  // Получаем событие из очереди
        while (event.has_value()) {       // Обработка всех событий в очереди
            if (event->is<sf::Event::Closed>()) window.close();  // Закрытие окна при событии закрытия

            if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {  // Обработка нажатия клавиш
                if (keyEvent->scancode == sf::Keyboard::Scan::Escape) window.close();  // Escape → выход
                if (keyEvent->scancode == sf::Keyboard::Scan::R) {    // R → рестарт
                    game.reset();        // Сброс игры
                    cout << "--- НОВАЯ ИГРА ---" << endl;  // Сообщение о новой игре
                }
            }

            // Обработка кликов мыши
            if (const auto* mouseEvent = event->getIf<sf::Event::MouseButtonPressed>()) {
                int mx = mouseEvent->position.x / tileSize;  // Вычисляем координату X клетки
                int my = mouseEvent->position.y / tileSize;  // Вычисляем координату Y клетки

                if(my >= 0 && my < rows) {  // Игнорируем область статусбара
                    if (mouseEvent->button == sf::Mouse::Button::Left) {  // Левая кнопка мыши
                        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::LShift)) {  // Shift + ЛКМ
                            game.toggleFlag(mx, my);   // Shift + ЛКМ → флаг
                        } else {
                            game.openCell(mx, my);     // Обычный клик - открыть клетку
                        }
                    } else if (mouseEvent->button == sf::Mouse::Button::Right) {  // Правая кнопка мыши
                        game.toggleFlag(mx, my);       // ПКМ → флаг
                    }
                }
            }

            event = window.pollEvent();  // Получаем следующее событие
        }

        //  ПОДФАЗА 2.2: RENDERING (ОТРИСОВКА) 
        window.clear(sf::Color(192,192,192));  // Очистка окна (серый цвет)

        // Отрисовка игрового поля
        for(int y = 0; y < rows; ++y) {                    // Цикл по всем строкам
            for(int x = 0; x < cols; ++x) {                // Цикл по всем колонкам
                const Cell& cell = game.getCell(x, y);     // Получаем клетку по координатам
                sf::RectangleShape rect(sf::Vector2f(tileSize-2, tileSize-2));  // Создаем форму клетки
                rect.setPosition(sf::Vector2f(x*tileSize+1, y*tileSize+1));     // Позиционируем клетку

                if(!cell.isOpened()) {  // Если клетка не открыта
                    // Рисуем нераскрытую клетку
                    rect.setFillColor(sf::Color(192,192,192));  // Серый цвет клетки
                    rect.setOutlineThickness(2);                // Толщина контура
                    rect.setOutlineColor(sf::Color(255,255,255));  // Белый контур
                    window.draw(rect);                          // Рисуем клетку

                    // Рисуем тень для эффекта объема
                    sf::RectangleShape darkShadow(sf::Vector2f(tileSize-4, tileSize-4));
                    darkShadow.setFillColor(sf::Color(128,128,128));  // Темно-серый цвет
                    darkShadow.setPosition(sf::Vector2f(x*tileSize+3, y*tileSize+3));  // Позиция тени
                    window.draw(darkShadow);                   // Рисуем тень

                    // Флаг
                    if(cell.isFlagged()) {                    // Если клетка помечена флагом
                        sf::RectangleShape pole(sf::Vector2f(2, tileSize-10));  // Палочка флага
                        pole.setFillColor(sf::Color::Black);  // Черный цвет
                        pole.setPosition(sf::Vector2f(x*tileSize+tileSize/2-1, y*tileSize+5));  // Позиция
                        window.draw(pole);                    // Рисуем палку флага

                        sf::ConvexShape flag(3);             // Треугольный флаг (3 вершины)
                        flag.setPoint(0, sf::Vector2f(x*tileSize+tileSize/2, y*tileSize+7));   // Вершина 1
                        flag.setPoint(1, sf::Vector2f(x*tileSize+tileSize/2, y*tileSize+17));  // Вершина 2
                        flag.setPoint(2, sf::Vector2f(x*tileSize+tileSize-6, y*tileSize+12));  // Вершина 3
                        flag.setFillColor(sf::Color::Red);    // Красный цвет флага
                        window.draw(flag);                    // Рисуем флаг
                    }
                }
                else {  // Если клетка открыта
                    // Рисуем раскрытую клетку
                    rect.setFillColor(sf::Color(220,220,220));  // Светло-серый цвет
                    window.draw(rect);                          // Рисуем клетку

                    if(cell.isMine()) {  // Если в клетке мина
                        sf::CircleShape mineCircle(tileSize*0.3f);  // Мина (круг)
                        mineCircle.setFillColor(sf::Color::Black);  // Черный цвет
                        mineCircle.setPosition(sf::Vector2f(x*tileSize+tileSize*0.2f, y*tileSize+tileSize*0.2f));  // Позиция
                        window.draw(mineCircle);               // Рисуем мину
                    } else if(cell.getAdjacentMines() > 0) {  // Если вокруг есть мины
                        NumberRenderer::draw(window, cell.getAdjacentMines(), x*tileSize, y*tileSize, tileSize);  // Цифра
                    }
                }
            }
        }

        // Отрисовка UI (пользовательского интерфейса)
        sf::RectangleShape statusBar(sf::Vector2f(width, 60));  // Панель статуса
        statusBar.setFillColor(sf::Color(192,192,192));         // Серый цвет
        statusBar.setPosition(sf::Vector2f(0, rows*tileSize));  // Позиция внизу окна
        window.draw(statusBar);                                 // Рисуем панель

        if (fontLoaded) {  // Если шрифт загружен
            string mainStatus;  // Текст статуса
            GameState currentState = game.getState();  // Получаем текущее состояние игры

            // Формируем текст в зависимости от состояния игры
            if (currentState == RUNNING) {
                mainStatus = "Найдено мин: " + to_string(game.getFoundMines()) + " / Всего: " + to_string(game.getTotalMines());
            } else if (currentState == WON) {
                mainStatus = "ПОБЕДА! Найдено " + to_string(game.getFoundMines()) + " из " + to_string(game.getTotalMines()) + " мин";
            } else if (currentState == LOST) {
                mainStatus = "ПОРАЖЕНИЕ! Найдено " + to_string(game.getFoundMines()) + " из " + to_string(game.getTotalMines()) + " мин";
            }

            sf::Text statusText(font, mainStatus, 20);  // Создаем текст
            statusText.setFillColor(sf::Color::Black);  // Черный цвет текста
            statusText.setPosition(sf::Vector2f(10, rows * tileSize + 10));  // Позиция текста
            window.draw(statusText);                    // Рисуем текст

            string hint;  // Текст подсказки
            // Формируем подсказку в зависимости от состояния игры
            if (currentState == RUNNING) {
                hint = "ЛКМ - открыть, ПКМ - флаг, R - рестарт";
            } else {
                hint = "Нажми R, чтобы начать заново";
            }

            sf::Text hintText(font, hint, 16);  // Создаем текст подсказки
            hintText.setFillColor(sf::Color::Black);  // Черный цвет
            hintText.setPosition(sf::Vector2f(10, rows * tileSize + 35));  // Позиция подсказки
            window.draw(hintText);                  // Рисуем подсказку
        } else {  // Если шрифт не загружен
            // Графическая замена текста если шрифт не загружен
            for (int i = 0; i < game.getTotalMines(); i++) {  // Рисуем кружки для мин
                sf::CircleShape mineIndicator(8);  // Кружок для мины
                mineIndicator.setFillColor(sf::Color::Black);  // Черный цвет
                mineIndicator.setPosition(sf::Vector2f(10 + i * 20, rows * tileSize + 15));  // Позиция
                
                if (i < game.getFoundMines()) {  // Если мина найдена
                    mineIndicator.setOutlineThickness(2);        // Толщина контура
                    mineIndicator.setOutlineColor(sf::Color::Green);  // Зеленый контур
                }
                window.draw(mineIndicator);  // Рисуем индикатор мины
            }
        }

        // Индикатор состояния игры (цветной кружок)
        sf::Color statusColor;  // Цвет индикатора
        GameState currentState = game.getState();  // Получаем текущее состояние
        
        // Выбираем цвет в зависимости от состояния игры
        if(currentState == RUNNING) statusColor = sf::Color::Blue;     // Синий - игра идет
        else if(currentState == WON) statusColor = sf::Color::Green;   // Зеленый - победа
        else if(currentState == LOST) statusColor = sf::Color::Red;    // Красный - поражение

        sf::CircleShape statusIndicator(12);  // Создаем кружок-индикатор
        statusIndicator.setFillColor(statusColor);  // Устанавливаем цвет
        statusIndicator.setPosition(sf::Vector2f(width - 40, rows*tileSize + 18));  // Позиция в правом углу
        window.draw(statusIndicator);         // Рисуем индикатор

        //  ПОДФАЗА 2.3: DISPLAY (ОБНОВЛЕНИЕ ЭКРАНА) 
        window.display();  // Отображаем все нарисованное на экране
    }

    return 0;  // Завершение программы
}import tkinter as tk
from tkinter import messagebox
import random

class Game:
    def __init__(self, master, width=10, height=10, mines=10):
        self.master = master
        self.width = width
        self.height = height
        self.mines = mines
        self.buttons = {}
        self.revealed = set()
        self.flags = set()
        self.mine_positions = set()
        self.first_click = True
        self.create_widgets()

    def create_widgets(self):
        raise NotImplementedError

    def place_mines(self, first_click_x, first_click_y):
        while len(self.mine_positions) < self.mines:
            x, y = random.randint(0, self.width - 1), random.randint(0, self.height - 1)
            if (x, y) != (first_click_x, first_click_y) and (x, y) not in self.mine_positions:
                self.mine_positions.add((x, y))

    def reveal(self, x, y):
        raise NotImplementedError

    def game_over(self, won):
        for (x, y) in self.mine_positions:
            self.buttons[(x, y)]['text'] = '💣'
            self.buttons[(x, y)]['bg'] = 'red'

        if won:
            msg = "Вы выиграли!"
        else:
            msg = "Вы проиграли!"

        messagebox.showinfo("Конец игры", msg)

        for button in self.buttons.values():
            button.config(state=tk.DISABLED)

class Minesweeper(Game):
    def __init__(self, master, width=10, height=10, mines=10):
        super().__init__(master, width, height, mines)

    def create_widgets(self):
        self.grid_frame = tk.Frame(self.master)
        self.grid_frame.pack(padx=20, pady=20)

        control_frame = tk.Frame(self.master)
        control_frame.pack(pady=10)

        self.restart_button = tk.Button(
            control_frame,
            text="Перезапустить",
            command=self.restart_game,
            bg="#4CAF50",
            fg="white",
            font=("Arial", 12),
            width=15
        )
        self.restart_button.pack(side=tk.LEFT, padx=5)

        for y in range(self.height):
            for x in range(self.width):
                button = tk.Button(
                    self.grid_frame,
                    width=4,
                    height=2,
                    font=("Arial", 12),
                    command=lambda x=x, y=y: self.reveal(x, y),
                    bg="#f0f0f0"
                )
                button.bind('<Button-3>', lambda event, x=x, y=y: self.toggle_flag(x, y))
                button.grid(row=y, column=x, padx=2, pady=2)
                self.buttons[(x, y)] = button

    def reveal(self, x, y):
        if self.first_click:
            self.place_mines(x, y)
            self.first_click = False

        if (x, y) in self.flags or (x, y) in self.revealed:
            return

        if (x, y) in self.mine_positions:
            self.buttons[(x, y)]['text'] = '💣'
            self.buttons[(x, y)]['bg'] = 'orange'
            self.revealed.add((x, y))
            self.game_over(False)
            return

        self.expose(x, y)
        self.check_win()

    def expose(self, x, y):
        if (x, y) in self.revealed or not self.in_bounds(x, y):
            return

        self.revealed.add((x, y))
        adjacent_mines = self.count_adjacent_mines(x, y)

        self.buttons[(x, y)]['text'] = str(adjacent_mines) if adjacent_mines > 0 else ''
        self.buttons[(x, y)]['bg'] = '#D3D3D3'

        if adjacent_mines == 0:
            for dx in [-1, 0, 1]:
                for dy in [-1, 0, 1]:
                    if dx != 0 or dy != 0:
                        self.expose(x + dx, y + dy)

    def toggle_flag(self, x, y):
        if (x, y) in self.revealed:
            return

        if len(self.flags) >= self.mines:
            messagebox.showwarning("Ограничение", "Вы установили все возможные флаги!")
            return


        if (x, y) in self.flags:
            self.buttons[(x, y)]['text'] = ''
            self.buttons[(x, y)]['bg'] = "#f0f0f0"
            self.flags.remove((x, y))
        else:
            self.buttons[(x, y)]['text'] = '🚩'
            self.buttons[(x, y)]['bg'] = "#FFEB3B"
            self.flags.add((x, y))

        self.check_win()

    def check_win(self):
        if len(self.revealed) == self.width * self.height - len(self.mine_positions):
            self.game_over(True)
        elif len(self.flags) == self.mines and all((x, y) in self.flags for (x, y) in self.mine_positions):
            self.game_over(True)

    def restart_game(self):
        self.master.destroy()
        start_game(self.width, self.height, self.mines)

def start_game(width, height, mines):
    root = tk.Tk()
    root.title("Сапер")
    Minesweeper(root, width, height, mines)
    root.mainloop()

def main_menu():
    menu_root = tk.Tk()
    menu_root.title("Сапер - Меню")
    menu_root.geometry('400x400')
    menu_root.config(bg="#f0f0f0")

    tk.Label(menu_root, text="Сапер", bg="#f0f0f0", font=("Arial", 24, "bold")).pack(pady=20)

    width_entry = tk.Entry(menu_root, font=("Arial", 12))
    width_entry.insert(0, "10")
    width_entry.pack(pady=5)

    height_entry = tk.Entry(menu_root, font=("Arial", 12))
    height_entry.insert(0, "10")
    height_entry.pack(pady=5)

    mines_entry = tk.Entry(menu_root, font=("Arial", 12))
    mines_entry.insert(0, "10")
    mines_entry.pack(pady=5)

    def start_game_with_custom_settings():
        try:
            width = int(width_entry.get())
            height = int(height_entry.get())
            mines = int(mines_entry.get())

            if width <= 0 or height <= 0 or mines <= 0 or mines > width * height:
                raise ValueError

            start_game(width, height, mines)
            menu_root.destroy()
        except ValueError:
            messagebox.showerror("Ошибка", "Пожалуйста, введите правильные значения.")

    tk.Button(menu_root, text="Начать игру", command=start_game_with_custom_settings, bg="#4CAF50", fg="white",
              font=("Arial", 14), width=15).pack(pady=20)

    menu_root.mainloop()

main_menu()
