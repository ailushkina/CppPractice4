#include "Farm.h"

Farm::Farm() : size(0), capacity(5), gold(500)
{
    producers = new Producer * [capacity];
}

void Farm::resize()
{
    capacity *= 2;

    Producer** temp = new Producer * [capacity];

    for (int i = 0; i < size; i++)
        temp[i] = producers[i];

    delete[] producers;
    producers = temp;
}

void Farm::addProducer(Producer* producer)
{
    if (size == capacity)
        resize();

    producers[size++] = producer;
}

void Farm::clearProducers()
{
    for (int i = 0; i < size; i++)
        delete producers[i];

    delete[] producers;

    producers = NULL;
    size = 0;
}

Farm::Farm(const Farm& other)
    : size(other.size),
    capacity(other.capacity),
    storage(other.storage),
    market(other.market),
    gold(other.gold)
{
    producers = new Producer * [capacity];

    for (int i = 0; i < size; i++)
        producers[i] = other.producers[i]->clone();
}

Farm& Farm::operator=(const Farm& other)
{
    if (this != &other)
    {
        Producer** temp = new Producer * [other.capacity];

        for (int i = 0; i < other.size; i++)
            temp[i] = other.producers[i]->clone();

        for (int i = 0; i < size; i++)
            delete producers[i];

        delete[] producers;

        producers = temp;
        size = other.size;
        capacity = other.capacity;

        storage = other.storage;
        market = other.market;

        gold = other.gold;
    }

    return *this;
}

Farm::~Farm()
{
    clearProducers();
}

bool Farm::build(int type)
{
    if (type == 1)
    {
        if (gold < 200)
            return false;

        addProducer(new WheatField());
        gold -= 200;
    }
    else if (type == 2)
    {
        if (gold < 400)
            return false;

        addProducer(new CowShed());
        gold -= 400;
    }
    else if (type == 3)
    {
        if (gold < 300)
            return false;

        addProducer(new ChickenCoop());
        gold -= 300;
    }
    else
    {
        return false;
    }

    return true;
}

bool Farm::buyAnimal(int buildingIndex, int animalType)
{
    if (buildingIndex < 0 || buildingIndex >= size)
        return false;

    if (animalType == 1)
    {
        CowShed* shed =
            dynamic_cast<CowShed*>(producers[buildingIndex]);

        if (shed == NULL || gold < 150)
            return false;

        shed->buyAnimal();
        gold -= 150;

        return true;
    }

    if (animalType == 2)
    {
        ChickenCoop* coop =
            dynamic_cast<ChickenCoop*>(producers[buildingIndex]);

        if (coop == NULL || gold < 50)
            return false;

        coop->buyAnimal();
        gold -= 50;

        return true;
    }

    return false;
}

void Farm::nextTurn()
{
    for (Producer** it = producers;
        it != producers + size;
        ++it)
    {
        (*it)->consumeFeed(storage);
    }

    for (Producer** it = producers;
        it != producers + size;
        ++it)
    {
        (*it)->processTurn(storage);
    }

    market.updatePrices();
}

bool Farm::sellResource(ResourceType type, int amount)
{
    double income = market.sell(storage, type, amount);

    if (income <= 0)
        return false;

    gold += income;

    return true;
}

void Farm::showStorage() const
{
    std::cout << "\n========== СКЛАД ==========\n";

    std::cout << "Зерно: "
        << storage.count(GRAIN) << "\n";

    std::cout << "Молоко: "
        << storage.count(MILK) << "\n";

    std::cout << "Яйца: "
        << storage.count(EGG) << "\n";
}

void Farm::showFarm() const
{
    std::cout << "\n========== ФЕРМА ==========\n";

    std::cout << "Золото: " << gold << "\n";

    std::cout << "Количество построек: "
        << size << "\n";

    for (int i = 0; i < size; i++)
    {
        std::cout << i + 1 << ". ";
        producers[i]->showInfo();
    }

    if (size == 0)
        std::cout << "Построек пока нет.\n";

    showStorage();
    market.showInfo();
}

int Farm::getSize() const
{
    return size;
}

double Farm::getGold() const
{
    return gold;
}

std::ostream& operator<<(std::ostream& out,
    const Farm& farm)
{
    out << "Золото фермы: " << farm.gold
        << "\nКоличество построек: " << farm.size;

    return out;
}