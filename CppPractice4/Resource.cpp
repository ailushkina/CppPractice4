#include "Resource.h"

int Resource::resourceCount = 0;

Resource::Resource(int quantity) : quantity(quantity)
{
    resourceCount++;
}

Resource::Resource(const Resource& other) : quantity(other.quantity)
{
    resourceCount++;
}

Resource::~Resource()
{
    resourceCount--;
}

int Resource::getQuantity() const
{
    return quantity;
}

void Resource::setQuantity(int value)
{
    quantity = value;
}

int Resource::getResourceCount()
{
    return resourceCount;
}

std::ostream& operator<<(std::ostream& out, const Resource& resource)
{
    out << "Количество: " << resource.getQuantity()
        << ", цена: " << resource.getPrice();

    return out;
}

// Grain

Grain::Grain(int quantity) : Resource(quantity) { }

double Grain::getPrice() const
{
    return 10;
}

ResourceType Grain::getType() const
{
    return GRAIN;
}

Resource* Grain::clone() const
{
    return new Grain(*this);
}

// Milk

Milk::Milk(int quantity) : Resource(quantity) { }

double Milk::getPrice() const
{
    return 40;
}

ResourceType Milk::getType() const
{
    return MILK;
}

Resource* Milk::clone() const
{
    return new Milk(*this);
}

// Egg

Egg::Egg(int quantity) : Resource(quantity) { }

double Egg::getPrice() const
{
    return 25;
}

ResourceType Egg::getType() const
{
    return EGG;
}

Resource* Egg::clone() const
{
    return new Egg(*this);
}