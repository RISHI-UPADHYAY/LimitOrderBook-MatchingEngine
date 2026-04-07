#include "order_book.h"
#include <iostream>
#include <chrono>
#include <random>

int main() {
    OrderBook ob;

    int N = 100000;

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> priceDist(95, 105);
    std::uniform_int_distribution<int> qtyDist(1, 10);
    std::uniform_int_distribution<int> sideDist(0, 1);
    std::uniform_int_distribution<int> typeDist(0, 9); // market vs limit

    auto start = std::chrono::high_resolution_clock::now();

    for(int i = 1; i <= N; i++) {
        bool isBuy = sideDist(rng);
        int price = priceDist(rng);
        int qty = qtyDist(rng);

        bool isMarket = (typeDist(rng) == 0); // ~10% market orders

        ob.addOrder(Order(i, isBuy, price, qty, isMarket));

        // occasional cancel
        if(i % 20 == 0) {
            ob.cancelOrder(i - 10);
        }

        // occasional modify
        if(i % 25 == 0) {
            ob.modifyOrder(i - 5, priceDist(rng), qtyDist(rng));
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    double time_us = std::chrono::duration<double, std::micro>(end - start).count();

    // Print only book (avoiding flooding)
    ob.printBook();

    // Final performance metrics
    std::cout << "\n=============================\n";
    std::cout << "Processed " << N << " orders in " << time_us << " microsecond\n";
    std::cout << "Avg latency per order: " << (time_us / N) << " microsecond\n";
    std::cout << "=============================\n";

    return 0;
}