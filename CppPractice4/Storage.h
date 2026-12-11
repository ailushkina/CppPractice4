#pragma once
#include "Resource.h"

template <typename T>
class Storage
{
private:
    T* items;
    int size;
    int capacity;

    void resize()
    {
        capacity *= 2;

        T* temp = new T[capacity];

        for (int i = 0; i < size; i++)
            temp[i] = items[i];

        delete[] items;
        items = temp;
    }

public:
    Storage()
        : size(0), capacity(5)
    {
        items = new T[capacity];
    }

    Storage(const Storage& other)
        : size(other.size), capacity(other.capacity)
    {
        items = new T[capacity];

        for (int i = 0; i < size; i++)
            items[i] = other.items[i];
    }

    Storage& operator=(const Storage& other)
    {
        if (this != &other)
        {
            T* temp = new T[other.capacity];

            for (int i = 0; i < other.size; i++)
                temp[i] = other.items[i];

            delete[] items;

            items = temp;
            size = other.size;
            capacity = other.capacity;
        }

        return *this;
    }

    ~Storage()
    {
        delete[] items;
    }

    void add(const T& value)
    {
        if (size == capacity)
            resize();

        items[size++] = value;
    }

    int getSize() const
    {
        return size;
    }

    T& operator[](int index)
    {
        return items[index];
    }

    const T& operator[](int index) const
    {
        return items[index];
    }
};

template <typename T>
class Storage<T*>
{
private:
    T** items;
    int size;
    int capacity;

    void resize()
    {
        capacity *= 2;

        T** temp = new T * [capacity];

        for (int i = 0; i < size; i++)
            temp[i] = items[i];

        delete[] items;
        items = temp;
    }

public:
    Storage()
        : size(0), capacity(5)
    {
        items = new T * [capacity];
    }

    Storage(const Storage& other)
        : size(other.size), capacity(other.capacity)
    {
        items = new T * [capacity];

        for (int i = 0; i < size; i++)
            items[i] = other.items[i];
    }

    Storage& operator=(const Storage& other)
    {
        if (this != &other)
        {
            T** temp = new T * [other.capacity];

            for (int i = 0; i < other.size; i++)
                temp[i] = other.items[i];

            delete[] items;

            items = temp;
            size = other.size;
            capacity = other.capacity;
        }

        return *this;
    }

    ~Storage()
    {
        delete[] items;
    }

    void add(T* value)
    {
        if (size == capacity)
            resize();

        items[size++] = value;
    }

    int getSize() const
    {
        return size;
    }

    T* operator[](int index) const
    {
        return items[index];
    }
};

template <>
class Storage<Resource*>
{
private:
    Resource** items;
    int size;
    int capacity;

    void resize()
    {
        capacity *= 2;

        Resource** temp = new Resource * [capacity];

        for (int i = 0; i < size; i++)
            temp[i] = items[i];

        delete[] items;
        items = temp;
    }

public:
    Storage()
        : size(0), capacity(5)
    {
        items = new Resource * [capacity];
    }

    Storage(const Storage& other)
        : size(0), capacity(other.capacity)
    {
        items = new Resource * [capacity];

        for (int i = 0; i < other.size; i++)
            add(other.items[i]->clone());
    }

    Storage& operator=(const Storage& other)
    {
        if (this != &other)
        {
            clear();

            if (capacity < other.capacity)
            {
                delete[] items;
                capacity = other.capacity;
                items = new Resource * [capacity];
            }

            for (int i = 0; i < other.size; i++)
                add(other.items[i]->clone());
        }

        return *this;
    }

    ~Storage()
    {
        clear();
        delete[] items;
    }

    void clear()
    {
        for (int i = 0; i < size; i++)
            delete items[i];

        size = 0;
    }

    void add(Resource* resource)
    {
        if (resource == NULL)
            return;

        for (int i = 0; i < size; i++)
        {
            if (items[i]->getType() == resource->getType())
            {
                items[i]->setQuantity(
                    items[i]->getQuantity() +
                    resource->getQuantity()
                );

                delete resource;
                return;
            }
        }

        if (size == capacity)
            resize();

        items[size++] = resource;
    }

    int count(ResourceType type) const
    {
        for (int i = 0; i < size; i++)
        {
            if (items[i]->getType() == type)
                return items[i]->getQuantity();
        }

        return 0;
    }

    int take(ResourceType type, int amount)
    {
        if (amount <= 0)
            return 0;

        for (int i = 0; i < size; i++)
        {
            if (items[i]->getType() == type)
            {
                int taken = items[i]->getQuantity();

                if (taken > amount)
                    taken = amount;

                items[i]->setQuantity(
                    items[i]->getQuantity() - taken
                );

                if (items[i]->getQuantity() == 0)
                {
                    delete items[i];

                    for (int j = i; j < size - 1; j++)
                        items[j] = items[j + 1];

                    size--;
                }

                return taken;
            }
        }

        return 0;
    }

    int getSize() const
    {
        return size;
    }

    Resource* operator[](int index) const
    {
        return items[index];
    }
};