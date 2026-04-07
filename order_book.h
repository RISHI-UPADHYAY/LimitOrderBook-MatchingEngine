#ifndef ORDER_BOOK_H
#define ORDER_BOOK_H

#include<map>
#include<list> //replace deque for iterator statibility
#include<unordered_map>
#include<vector>
#include "order.h"

struct Trade{
    int price;
    int quantity;
};

class OrderBook {
private: 
    std::map<int, std::list<Order>, std::greater<int>> bids;
    std::map<int, std::list<Order>> asks;

    std::unordered_map<int, std::pair<bool, std::list<Order>::iterator>> orderIndex;

    std::vector<Trade> trades;

public:
    void addOrder(Order order);
    void matchBuy(Order &order);
    void matchSell(Order &order);
    
    void cancelOrder(int orderId);
    void modifyOrder(int orderId, int newPrice, int newQuantity);
    
    void printBook();
    void printTrades();
};

#endif