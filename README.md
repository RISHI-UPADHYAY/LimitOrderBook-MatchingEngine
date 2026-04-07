# 📈 Limit Order Book & Matching Engine (C++)

## 🚀 Overview

This project implements a **price-time priority limit order book and matching engine** in C++, simulating core functionality of modern electronic exchanges.

The system supports **limit and market orders**, handles **partial fills**, and maintains **efficient order management** with optimized data structures. It also includes a **high-frequency simulation and performance benchmarking framework**.

---

## ⚙️ Features

* ✅ Price-time priority matching (FIFO within price levels)
* ✅ Limit and Market order support
* ✅ Partial order fills
* ✅ Order cancellation and modification
* ✅ Real-time order book updates
* ✅ Trade execution tracking
* ✅ High-frequency simulated order flow (100K+ events)
* ✅ Latency and throughput benchmarking

---

## 🧠 System Design

### Data Structures

* **Bid Side**: `std::map<int, std::list<Order>, std::greater<int>>`
* **Ask Side**: `std::map<int, std::list<Order>>`
* **Order Index**: `std::unordered_map<int, iterator>` for O(1) lookup
* **FIFO Queues**: `std::list` for stable iterators and queue ordering

---

## ⚡ Performance

* **Orders Simulated**: 100,000+
* **Average Latency**: ~55 µs per order
* **Insertion Complexity**: O(log N)
* **Cancellation/Modification**: O(1)
* **Matching Efficiency**: Optimized for sequential execution

---

## 🔄 Matching Logic

* Orders are matched based on **price priority**:

  * Buy orders match with lowest ask
  * Sell orders match with highest bid
* Within the same price level:

  * Orders are matched using **FIFO (time priority)**
* Supports:

  * Full and partial fills
  * Removal of completed orders
  * Dynamic order book updates

---

## 🧪 Simulation

The system simulates realistic exchange behavior by:

* Generating random order flow (buy/sell, price, quantity)
* Injecting **market and limit orders**
* Performing **periodic cancellations and modifications**
* Observing:

  * Bid-ask spread formation
  * Liquidity clustering
  * Queue dynamics

---

## 🖥️ How to Run

### 🔧 Compile

```bash
g++ -std=c++17 main.cpp order_book.cpp -O3 -march=native -o orderbook
```

### ▶️ Run

```bash
./orderbook
```

---

## 📊 Sample Output

```
------ ORDER BOOK ------
BIDS          PRICE       QUANTITY
BUY            102             10
BUY            101              6
...

=============================
Processed 100000 orders in X µs
Avg latency per order: ~55 µs
=============================
```

---

## 🎯 Key Learnings

* Efficient design of **low-latency systems**
* Trade-offs in data structure selection (`map` vs alternatives)
* Handling real-world exchange scenarios like **partial fills and queue priority**
* Performance benchmarking and system optimization

---
