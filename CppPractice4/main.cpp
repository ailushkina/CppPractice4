#include <iostream>
#include <clocale>
#include <limits>
#include <string>
#include <cstdlib>

#define NOMINMAX
#include <windows.h>

#include "Farm.h"

using namespace std;

void clearScreen()
{
    system("cls");
}

void waitForEnter()
{
    cout << "\nНажмите Enter, чтобы продолжить...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

bool readInt(const string& message, int& value)
{
    while (true)
    {
        cout << message;

        if (cin >> value)
            return true;

        if (cin.eof())
            return false;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Ошибка ввода. Введите целое число.\n";
    }
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, "ru_RU.UTF-8");

    Farm farm;

    const int TARGET_GOLD = 10000;
    const int MAX_TURNS = 20;

    int turn = 0;
    bool gameRunning = true;

    cout << "============================\n";
    cout << "          ФЕРМА\n";
    cout << "============================\n";

    cout << "Начальное золото: 500\n";
    cout << "Цель: 10000 золота\n";
    cout << "Количество ходов: 20\n";


    while (gameRunning &&
        turn < MAX_TURNS &&
        farm.getGold() < TARGET_GOLD)
    {
        clearScreen();

        cout << "============================\n";
        cout << "          ФЕРМА\n";
        cout << "============================\n";

        cout << "\nХод " << turn + 1
            << " из " << MAX_TURNS << "\n";

        farm.showFarm();

        cout << "\n========== МЕНЮ ==========\n";
        cout << "1. Построить объект\n";
        cout << "2. Купить животное\n";
        cout << "3. Продать ресурсы\n";
        cout << "4. Посмотреть состояние фермы и рынка\n";
        cout << "5. Пропустить ход\n";
        cout << "6. Завершить игру\n";

        int choice;

        if (!readInt("Выберите действие: ", choice))
            break;

        bool turnCompleted = false;

        switch (choice)
        {
        case 1:
        {
            cout << "\nЧто построить?\n";
            cout << "1. Пшеничное поле (200 золота)\n";
            cout << "2. Коровник (400 золота)\n";
            cout << "3. Курятник (300 золота)\n";

            int type;

            if (!readInt("Ваш выбор: ", type))
            {
                gameRunning = false;
                break;
            }

            if (farm.build(type))
            {
                cout << "\nПостройка успешно создана!\n";
                turnCompleted = true;
            }
            else
            {
                cout << "\nНе удалось построить объект.\n";
                cout << "Недостаточно золота или неверный выбор.\n";
            }

            break;
        }

        case 2:
        {
            if (farm.getSize() == 0)
            {
                cout << "\nСначала постройте объект!\n";
                break;
            }

            int index;

            if (!readInt(
                "Введите номер постройки: ", index))
            {
                gameRunning = false;
                break;
            }

            cout << "\nКакое животное купить?\n";
            cout << "1. Корова (150 золота)\n";
            cout << "2. Курица (50 золота)\n";

            int animal;

            if (!readInt("Ваш выбор: ", animal))
            {
                gameRunning = false;
                break;
            }

            if (farm.buyAnimal(index - 1, animal))
            {
                cout << "\nЖивотное успешно куплено!\n";
                turnCompleted = true;
            }
            else
            {
                cout << "\nНевозможно купить животное.\n";
                cout << "Проверьте постройку и количество золота.\n";
            }

            break;
        }

        case 3:
        {
            cout << "\nКакой ресурс продать?\n";
            cout << "1. Зерно\n";
            cout << "2. Молоко\n";
            cout << "3. Яйца\n";

            int type;

            if (!readInt("Ваш выбор: ", type))
            {
                gameRunning = false;
                break;
            }

            if (type < 1 || type > 3)
            {
                cout << "\nНеверный тип ресурса!\n";
                break;
            }

            int amount;

            if (!readInt(
                "Количество для продажи: ", amount))
            {
                gameRunning = false;
                break;
            }

            if (amount <= 0)
            {
                cout << "\nКоличество должно быть положительным!\n";
                break;
            }

            if (farm.sellResource(
                static_cast<ResourceType>(type - 1),
                amount))
            {
                cout << "\nРесурсы успешно проданы!\n";
                turnCompleted = true;
            }
            else
            {
                cout << "\nНедостаточно ресурсов на складе!\n";
            }

            break;
        }

        case 4:
        {
            cout << "\n";
            farm.showFarm();
            break;
        }

        case 5:
        {
            cout << "\nВы пропустили ход.\n";
            turnCompleted = true;
            break;
        }

        case 6:
        {
            cout << "\nВы завершили игру досрочно.\n";
            gameRunning = false;
            break;
        }

        default:
            cout << "\nНеверный пункт меню!\n";
            break;
        }

        if (!gameRunning)
            break;

        if (turnCompleted)
        {
            waitForEnter();

            farm.nextTurn();
            turn++;
        }
        else
        {
            waitForEnter();
        }

        if (farm.getGold() >= TARGET_GOLD)
        {
            cout << "\n============================\n";
            cout << "           ПОБЕДА!\n";
            cout << "============================\n";

            cout << "Вы накопили "
                << farm.getGold()
                << " золота!\n";

            gameRunning = false;
        }
    }


    if (gameRunning &&
        turn >= MAX_TURNS &&
        farm.getGold() < TARGET_GOLD)
    {
        cout << "\n============================\n";
        cout << "         ПОРАЖЕНИЕ!\n";
        cout << "============================\n";

        cout << "Ходы закончились.\n";
        cout << "Ваше золото: "
            << farm.getGold() << "\n";

        cout << "Необходимая сумма: "
            << TARGET_GOLD << "\n";
    }

    cout << "\n========== ИТОГ ИГРЫ ==========\n";

    farm.showFarm();

    cout << "\nИгра завершена.\n";

    cout << "\nНажмите Enter, чтобы закрыть игру...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();

    return 0;
}