#pragma once
#include "Storage.h"
#include <valarray>

class SalesQueue
{
private:
    struct Node
    {
        int value;
        Node* next;

        Node(int value);
    };

    Node* front;
    Node* rear;
    int size;

public:
    SalesQueue();
    SalesQueue(const SalesQueue& other);
    SalesQueue& operator=(const SalesQueue& other);
    ~SalesQueue();

    void push(int value);
    int pop();

    int getSize() const;
};

class Market
{
private:
    std::valarray<double> prices;
    std::valarray<double> priceHistory;

    int sold[3];

    SalesQueue salesHistory;

    int historyPosition;
    int historyCount;

public:
    Market();
    Market(const Market& other);
    Market& operator=(const Market& other);
    ~Market();

    double getPrice(ResourceType type) const;

    double sell(Storage<Resource*>& storage,
        ResourceType type,
        int amount);

    void updatePrices();
    void showInfo() const;
};