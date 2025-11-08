#include "../include/Point.h"
#include "../include/Figure.h"
#include "../include/Pentagon.h"
#include "../include/Rhombus.h"
#include "../include/Hexagon.h"
#include "../include/Array.h"
#include <memory>
#include <iostream>
#include <limits>

// Объявления функций
template <typename T>
double calculate_total_area(const Array<std::shared_ptr<Figure<T>>> &figures)
{
    double total = 0;
    for (size_t i = 0; i < figures.size(); ++i)
    {
        total += figures[i]->area();
    }
    return total;
}

template <typename T>
void print_all_figures(const Array<std::shared_ptr<Figure<T>>> &figures)
{
    std::cout << "\n=== Все фигуры в массиве ===" << std::endl;
    if (figures.size() == 0) {
        std::cout << "Массив пуст." << std::endl;
        return;
    }
    
    for (size_t i = 0; i < figures.size(); ++i)
    {
        std::cout << "Фигура " << i + 1 << ": ";
        figures[i]->print(std::cout);
        std::cout << std::endl;
        
        std::cout << "  Вершины: ";
        figures[i]->print_vertices();
        
        std::cout << "  Геометрический центр: " << figures[i]->geocenter() << std::endl;
        std::cout << "  Площадь: " << figures[i]->area() << std::endl;
        std::cout << std::endl;
    }
}

void clear_input_buffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void demonstrate_figures()
{
    std::cout << "=== Демонстрация геометрических фигур ===" << std::endl;

    Array<std::shared_ptr<Figure<double>>> figures;
    std::cout << "Введите фигуры:\n";
    std::cout << "p - пятиугольник\n";
    std::cout << "r - ромб\n";
    std::cout << "h - шестиугольник\n";
    std::cout << "q - завершить ввод\n\n";

    char choice;
    while (true)
    {
        std::cout << "Выберите тип фигуры (p/r/h/q): ";
        std::cin >> choice;
        clear_input_buffer(); // Очищаем буфер после чтения символа

        if (choice == 'q' || choice == 'Q')
            break;

        try
        {
            switch (choice)
            {
            case 'p':
            case 'P':
            {
                std::cout << "\n=== Создание пятиугольника ===" << std::endl;
                auto pentagon = std::make_shared<Pentagon<double>>();
                std::cin >> *pentagon;
                figures.push_back(pentagon);
                std::cout << "Пятиугольник добавлен!\n" << std::endl;
                break;
            }
            case 'r':
            case 'R':
            {
                std::cout << "\n=== Создание ромба ===" << std::endl;
                auto rhombus = std::make_shared<Rhombus<double>>();
                std::cin >> *rhombus;
                figures.push_back(rhombus);
                std::cout << "Ромб добавлен!\n" << std::endl;
                break;
            }
            case 'h':
            case 'H':
            {
                std::cout << "\n=== Создание шестиугольника ===" << std::endl;
                auto hexagon = std::make_shared<Hexagon<double>>();
                std::cin >> *hexagon;
                figures.push_back(hexagon);
                std::cout << "Шестиугольник добавлен!\n" << std::endl;
                break;
            }
            default:
                std::cout << "Неизвестный тип фигуры. Попробуйте снова.\n";
                continue;
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << "Ошибка при создании фигуры: " << e.what() << std::endl;
            clear_input_buffer();
        }
    }

    if (figures.size() > 0)
    {
        print_all_figures(figures);
        std::cout << "Общая площадь всех фигур: " << calculate_total_area(figures) << std::endl;

        // Демонстрация удаления фигуры
        if (figures.size() > 0) {
            std::cout << "\n=== После удаления первой фигуры ===" << std::endl;
            figures.erase(0);
            print_all_figures(figures);
            std::cout << "Общая площадь после удаления: " << calculate_total_area(figures) << std::endl;
        }
    }
    else
    {
        std::cout << "Массив фигур пуст." << std::endl;
    }
}

void demonstrate_array_with_base_type()
{
    std::cout << "\n=== Демонстрация Array<Figure<int>*> ===" << std::endl;
    Array<Figure<int> *> base_figures;

    try
    {
        // Создание пятиугольника
        auto *pent = new Pentagon<int>();
        std::cout << "Введите точки для пятиугольника (5 точек):" << std::endl;
        std::cin >> *pent;
        base_figures.push_back(pent);
        clear_input_buffer();

        // Создание ромба
        auto *rhomb = new Rhombus<int>();
        std::cout << "Введите точки для ромба (4 точки):" << std::endl;
        std::cin >> *rhomb;
        base_figures.push_back(rhomb);
        clear_input_buffer();

        std::cout << "\nВсе фигуры в базовом массиве:" << std::endl;
        for (size_t i = 0; i < base_figures.size(); ++i)
        {
            std::cout << "Фигура " << i + 1 << ": ";
            base_figures[i]->print(std::cout);
            std::cout << std::endl;
        }

        // Очистка памяти
        for (size_t i = 0; i < base_figures.size(); ++i)
        {
            delete base_figures[i];
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        
        // Очистка в случае ошибки
        for (size_t i = 0; i < base_figures.size(); ++i)
        {
            delete base_figures[i];
        }
    }
}

void demonstrate_array_with_derived_type()
{
    std::cout << "\n=== Демонстрация Array<Rhombus<double>> ===" << std::endl;
    Array<Rhombus<double>> rhombus_array;

    try
    {
        Rhombus<double> rhomb;
        std::cout << "Введите точки для ромба (4 точки):" << std::endl;
        std::cin >> rhomb;
        clear_input_buffer();

        rhombus_array.push_back(std::move(rhomb));

        std::cout << "\nСодержимое массива ромбов:" << std::endl;
        std::cout << rhombus_array;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
}

int main()
{
    try
    {
        demonstrate_figures();
        demonstrate_array_with_base_type();
        demonstrate_array_with_derived_type();
        
        std::cout << "\n=== Программа завершена успешно ===" << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Критическая ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}