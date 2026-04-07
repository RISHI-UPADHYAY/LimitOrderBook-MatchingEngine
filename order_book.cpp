#include "order_book.h"
#include<iomanip>
#include<iostream>
#include<algorithm>


void OrderBook::addOrder(Order order){
    if(order.isBuy) {
        matchBuy(order);
        
        //If limit order and still quantity left -> add to book
        if(order.quantity > 0 && !order.isMarket){
            auto &lst = bids[order.price];
            lst.push_back(order);
            orderIndex[order.id] = {true, std::prev(lst.end())};
        }
    }else{
        matchSell(order);
        
        if(order.quantity > 0 && !order.isMarket){
            auto &lst = asks[order.price];
            lst.push_back(order);
            orderIndex[order.id] = {false, std::prev(lst.end())};
        }
    }
}

void OrderBook::matchBuy(Order &order){
    while(order.quantity > 0 && !asks.empty()) {
        auto it = asks.begin(); //best ask

        //For limit order, enforce price condition
        if(!order.isMarket && order.price < it->first) break;

        auto &queue = it->second;

        while(!queue.empty() && order.quantity > 0){
            Order &sellOrder = queue.front();

            int traded = std::min(order.quantity, sellOrder.quantity);

            order.quantity -= traded;
            sellOrder.quantity -= traded;

            trades.push_back({sellOrder.price, traded});

            if(sellOrder.quantity == 0){
                orderIndex.erase(sellOrder.id);
                queue.pop_front();
            }
        }

        if(queue.empty()){
            asks.erase(it);
        }
    }
}

void OrderBook::matchSell(Order &order){
    while(order.quantity > 0 && !bids.empty()){
        auto it = bids.begin();

        if(!order.isMarket && order.price > it->first) break;

        auto &queue = it->second;

        while(!queue.empty() && order.quantity > 0){
            Order &buyOrder = queue.front();

            int traded = std::min(order.quantity, buyOrder.quantity);

            order.quantity -= traded;
            buyOrder.quantity -= traded;

            trades.push_back({buyOrder.price, traded});

            if(buyOrder.quantity == 0){
                orderIndex.erase(buyOrder.id);
                queue.pop_front();
            }
        }

        if(queue.empty()){
            bids.erase(it);
        }
    }
}

void OrderBook::cancelOrder(int orderId){
    auto it = orderIndex.find(orderId);

    if(it == orderIndex.end()){
        std::cout<<"Order ID not found\n";
        return;
    }

    bool isBuy = it->second.first;
    auto orderIt = it->second.second;

    int price = orderIt->price;

    if(isBuy){
        int price = orderIt->price;
        bids[price].erase(orderIt);
        if(bids[price].empty()) bids.erase(price);
    }else{
        asks[price].erase(orderIt);
        if(asks[price].empty()) asks.erase(price);
    }

    orderIndex.erase(it);
    std::cout<<"Order "<<orderId<<" cancelled\n";
}

void OrderBook::modifyOrder(int orderId, int newPrice, int newQuantity){
    auto it = orderIndex.find(orderId);
    if(it == orderIndex.end()){
        std::cout<<"Order ID not found\n";
        return;
    }

    bool isBuy = it->second.first;
    auto orderIt = it->second.second;

    //Case1: Only quantity changes, price remians same
    if(orderIt->price == newPrice){
        orderIt->quantity = newQuantity;
        std::cout<<"Order "<<orderId<<" quantity updated to "<<newQuantity<<"\n";
        return;
    }

    //Case2: Price changes->remove from current price level
    int oldPrice = orderIt->price;

    if(isBuy){
        bids[oldPrice].erase(orderIt);
        if(bids[oldPrice].empty()) bids.erase(oldPrice);
    }else{
        asks[oldPrice].erase(orderIt);
        if(asks[oldPrice].empty()) asks.erase(oldPrice);
    }

    //Create new order with new price and quantity
    Order newOrder(orderId, isBuy, newPrice, newQuantity);

    //Insert into new price level
    if(isBuy){
        auto &lst = bids[newPrice];
        lst.push_back(newOrder);
        orderIndex[orderId] = {true, std::prev(lst.end())};
    }else{
        auto &lst = asks[newPrice];
        lst.push_back(newOrder);
        orderIndex[orderId] = {false, std::prev(lst.end())};
    }

    std::cout<<"Order "<<orderId<<" modified: new price="<<newPrice<<", quantity="<<newQuantity<<"\n";
}

void OrderBook::printTrades(){
    std::cout<<"\n------TRADES------\n";
    for(auto &t: trades){
        std::cout<<"Trade: "<<t.quantity<<" @ "<<t.price<<"\n";
    }
}

void OrderBook::printBook() {
    std::cout << "------ ORDER BOOK ------\n";
    std::cout << std::setw(10) << "BIDS" 
              << std::setw(15) << "PRICE"
              << std::setw(15) << "QUANTITY" << "\n";

    // Print bids (descending)
    for (auto it = bids.begin(); it != bids.end(); ++it) {
        int price = it->first;
        int totalQty = 0;
        for (auto &order : it->second) {
            totalQty += order.quantity;
        }
        std::cout << std::setw(10) << "BUY"
                  << std::setw(15) << price
                  << std::setw(15) << totalQty << "\n";
    }

    std::cout << "------------------------\n";
    std::cout << std::setw(10) << "ASKS" 
              << std::setw(15) << "PRICE"
              << std::setw(15) << "QUANTITY" << "\n";

    // Print asks (ascending)
    for (auto it = asks.begin(); it != asks.end(); ++it) {
        int price = it->first;
        int totalQty = 0;
        for (auto &order : it->second) {
            totalQty += order.quantity;
        }
        std::cout << std::setw(10) << "SELL"
                  << std::setw(15) << price
                  << std::setw(15) << totalQty << "\n";
    }

    std::cout << "------------------------\n";
}