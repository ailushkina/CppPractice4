#pragma once
#include <iostream>

enum ResourceType
{
    GRAIN = 0,
    MILK = 1,
    EGG = 2
};

class Resource
{
protected:
    int quantity;
    static int resourceCount;

public:
    Resource(int quantity);
    Resource(const Resource& other);
    virtual ~Resource();

    int getQuantity() const;
    void setQuantity(int value);

    virtual double getPrice() const = 0;
    virtual ResourceType getType() const = 0;
    virtual Resource* clone() const = 0;

    static int getResourceCount();
};

std::ostream& operator<<(std::ostream& out, const Resource& resource);

class Grain : public Resource
{
public:
    Grain(int quantity);

    double getPrice() const override;
    ResourceType getType() const override;
    Resource* clone() const override;
};

class Milk : public Resource
{
public:
    Milk(int quantity);

    double getPrice() const override;
    ResourceType getType() const override;
    Resource* clone() const override;
};

class Egg : public Resource
{
public:
    Egg(int quantity);

    double getPrice() const override;
    ResourceType getType() const override;
    Resource* clone() const override;
};