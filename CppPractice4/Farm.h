#pragma once
#include "Producer.h"
#include "Market.h"
#include <iostream>

class Farm
{
private:
    Producer** producers;
    int size;
    int capacity;

    Storage<Resource*> storage;
    Market market;

    double gold;

    void resize();
    void addProducer(Producer* producer);
    void clearProducers();

public:
    Farm();
    Farm(const Farm& other);
    Farm& operator=(const Farm& other);
    ~Farm();

    bool build(int type);
    bool buyAnimal(int index, int type);
    void nextTurn();
    bool sellResource(ResourceType type, int amount);

    void showStorage() const;
    void showFarm() const;

    int getSize() const;
    double getGold() const;

    friend std::ostream& operator<<(std::ostream& out, const Farm& farm);
};