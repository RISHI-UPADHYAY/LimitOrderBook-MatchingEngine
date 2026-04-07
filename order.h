#ifndef ORDER_H
#define ORDER_H

struct Order {
    int id;
    bool isBuy;
    bool isMarket;
    int price;
    int quantity;

    Order(int id, bool isBuy, int price, int quantity, bool isMarket = false) : id(id), isBuy(isBuy), isMarket(isMarket), price(price), quantity(quantity) {}
};

#endif