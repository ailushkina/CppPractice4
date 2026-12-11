#pragma once
#include "Storage.h"
#include <iostream>

class FarmEntity
{
public:
    virtual ~FarmEntity();

    virtual void showInfo() const = 0;
};

class Producer : public virtual FarmEntity
{
protected:
    int animals;
    int fedAnimals;

    static int producerCount;

public:
    Producer(int animals = 0);
    Producer(const Producer& other);
    virtual ~Producer();

    virtual void consumeFeed(Storage<Resource*>& storage) = 0;
    virtual void processTurn(Storage<Resource*>& storage) = 0;
    virtual Producer* clone() const = 0;

    virtual bool buyAnimal();

    int getAnimals() const;

    static int getProducerCount();

    void showInfo() const override = 0;
};

class FeedConsumer : public virtual FarmEntity
{
protected:
    int consumeGrain(Storage<Resource*>& storage,
        int animals,
        int norm);
};

class FieldSettings
{
protected:
    enum { FIELD_YIELD = 5 };
};

class WheatField : public Producer, private FieldSettings
{
public:
    WheatField();
    ~WheatField() override;

    void consumeFeed(Storage<Resource*>& storage) override;
    void processTurn(Storage<Resource*>& storage) override;
    void showInfo() const override;

    Producer* clone() const override;
};

class CowShed : public Producer, protected FeedConsumer
{
private:
    enum { FEED_NORM = 2 };

public:
    CowShed(int animals = 0);
    ~CowShed() override;

    void consumeFeed(Storage<Resource*>& storage) override;
    void processTurn(Storage<Resource*>& storage) override;
    void showInfo() const override;

    bool buyAnimal() override;

    Producer* clone() const override;
};

class ChickenCoop : public Producer, protected FeedConsumer
{
private:
    enum { FEED_NORM = 1 };

public:
    ChickenCoop(int animals = 0);
    ~ChickenCoop() override;

    void consumeFeed(Storage<Resource*>& storage) override;
    void processTurn(Storage<Resource*>& storage) override;
    void showInfo() const override;

    bool buyAnimal() override;

    Producer* clone() const override;
};