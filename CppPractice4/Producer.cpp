#include "Producer.h"

int Producer::producerCount = 0;

FarmEntity::~FarmEntity() { }

Producer::Producer(int animals) : animals(animals), fedAnimals(0)
{
    producerCount++;
}

Producer::Producer(const Producer& other) : animals(other.animals), fedAnimals(other.fedAnimals)
{
    producerCount++;
}

Producer::~Producer()
{
    producerCount--;
}

bool Producer::buyAnimal()
{
    return false;
}

int Producer::getAnimals() const
{
    return animals;
}

int Producer::getProducerCount()
{
    return producerCount;
}

int FeedConsumer::consumeGrain(
    Storage<Resource*>& storage,
    int animals,
    int norm)
{
    int feed = storage.take(GRAIN, animals * norm);

    return feed / norm;
}

WheatField::WheatField() : Producer(0) { }

void WheatField::consumeFeed(Storage<Resource*>& storage) { }

void WheatField::processTurn(Storage<Resource*>& storage)
{
    storage.add(new Grain(FIELD_YIELD));
}

void WheatField::showInfo() const
{
    std::cout << "Пшеничное поле: производство "
        << FIELD_YIELD << " зерна за ход\n";
}

Producer* WheatField::clone() const
{
    return new WheatField(*this);
}

WheatField::~WheatField() { }

CowShed::CowShed(int animals) : Producer(animals) { }

void CowShed::consumeFeed(Storage<Resource*>& storage)
{
    fedAnimals = consumeGrain(
        storage, animals, FEED_NORM
    );
}

void CowShed::processTurn(Storage<Resource*>& storage)
{
    if (fedAnimals > 0)
        storage.add(new Milk(fedAnimals * 2));

    fedAnimals = 0;
}

void CowShed::showInfo() const
{
    std::cout << "Коровник: коров "
        << animals << "\n";
}

bool CowShed::buyAnimal()
{
    animals++;
    return true;
}

Producer* CowShed::clone() const
{
    return new CowShed(*this);
}

CowShed::~CowShed()
{
}

ChickenCoop::ChickenCoop(int animals)
    : Producer(animals)
{
}

void ChickenCoop::consumeFeed(Storage<Resource*>& storage)
{
    fedAnimals = consumeGrain(
        storage, animals, FEED_NORM
    );
}

void ChickenCoop::processTurn(Storage<Resource*>& storage)
{
    if (fedAnimals > 0)
        storage.add(new Egg(fedAnimals));

    fedAnimals = 0;
}

void ChickenCoop::showInfo() const
{
    std::cout << "Курятник: куриц "
        << animals << "\n";
}

bool ChickenCoop::buyAnimal()
{
    animals++;
    return true;
}

Producer* ChickenCoop::clone() const
{
    return new ChickenCoop(*this);
}

ChickenCoop::~ChickenCoop()
{
}