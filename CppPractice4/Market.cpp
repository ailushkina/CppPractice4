#include "Market.h"
#include <iostream>

SalesQueue::Node::Node(int value)
    : value(value), next(NULL)
{
}

SalesQueue::SalesQueue()
    : front(NULL), rear(NULL), size(0)
{
}

SalesQueue::SalesQueue(const SalesQueue& other)
    : front(NULL), rear(NULL), size(0)
{
    Node* current = other.front;

    while (current != NULL)
    {
        push(current->value);
        current = current->next;
    }
}

SalesQueue& SalesQueue::operator=(const SalesQueue& other)
{
    if (this != &other)
    {
        while (front != NULL)
            pop();

        Node* current = other.front;

        while (current != NULL)
        {
            push(current->value);
            current = current->next;
        }
    }

    return *this;
}

SalesQueue::~SalesQueue()
{
    while (front != NULL)
        pop();
}

void SalesQueue::push(int value)
{
    Node* node = new Node(value);

    if (rear == NULL)
    {
        front = node;
        rear = node;
    }
    else
    {
        rear->next = node;
        rear = node;
    }

    size++;
}

int SalesQueue::pop()
{
    if (front == NULL)
        return 0;

    Node* temp = front;
    int value = temp->value;

    front = front->next;

    if (front == NULL)
        rear = NULL;

    delete temp;
    size--;

    return value;
}

int SalesQueue::getSize() const
{
    return size;
}

Market::Market()
    : prices(3),
    priceHistory(0.0, 15),
    historyPosition(0),
    historyCount(0)
{
    prices[0] = 10;
    prices[1] = 40;
    prices[2] = 25;

    for (int i = 0; i < 3; i++)
        sold[i] = 0;
}

Market::Market(const Market& other)
    : prices(other.prices),
    priceHistory(other.priceHistory),
    salesHistory(other.salesHistory),
    historyPosition(other.historyPosition),
    historyCount(other.historyCount)
{
    for (int i = 0; i < 3; i++)
        sold[i] = other.sold[i];
}

Market& Market::operator=(const Market& other)
{
    if (this != &other)
    {
        prices = other.prices;
        priceHistory = other.priceHistory;
        salesHistory = other.salesHistory;

        historyPosition = other.historyPosition;
        historyCount = other.historyCount;

        for (int i = 0; i < 3; i++)
            sold[i] = other.sold[i];
    }

    return *this;
}

Market::~Market()
{
}

double Market::getPrice(ResourceType type) const
{
    return prices[static_cast<int>(type)];
}

double Market::sell(
    Storage<Resource*>& storage,
    ResourceType type,
    int amount)
{
    if (amount <= 0)
        return 0;

    if (storage.count(type) < amount)
        return 0;

    storage.take(type, amount);

    int index = static_cast<int>(type);

    double income = amount * prices[index];

    sold[index] += amount;

    return income;
}

void Market::updatePrices()
{
    int totalSold = 0;

    for (int i = 0; i < 3; i++)
    {
        totalSold += sold[i];

        if (sold[i] >= 20)
            prices[i] *= 0.8;
        else if (sold[i] >= 10)
            prices[i] *= 0.9;
        else if (sold[i] > 0)
            prices[i] *= 1.05;

        if (prices[i] < 1)
            prices[i] = 1;

        if (prices[i] > 100)
            prices[i] = 100;
    }

    salesHistory.push(totalSold);

    if (salesHistory.getSize() > 5)
        salesHistory.pop();

    for (int i = 0; i < 3; i++)
        priceHistory[historyPosition * 3 + i] = prices[i];

    historyPosition++;

    if (historyPosition >= 5)
        historyPosition = 0;

    if (historyCount < 5)
        historyCount++;

    for (int i = 0; i < 3; i++)
        sold[i] = 0;
}

void Market::showInfo() const
{
    std::cout << "\n========== РЫНОК ==========\n";

    std::cout << "Зерно: " << prices[0] << " золота за единицу\n";
    std::cout << "Молоко: " << prices[1] << " золота за единицу\n";
    std::cout << "Яйца: " << prices[2] << " золота за единицу\n";
    std::cout << "Записей в истории цен: " << historyCount << "\n";
    std::cout << "История объёмов продаж: " << salesHistory.getSize() << " ходов\n";
}