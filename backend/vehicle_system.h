#ifndef VEHICLE_SYSTEM_H
#define VEHICLE_SYSTEM_H

#include <iostream>
#include <string>

using namespace std;

// ============================================================================
// 1. VEHICLE ENTITY DATA STRUCTURE
// ============================================================================
struct Vehicle {
    int id;
    string brand;
    double price;       // Stored in Lakhs
    string fuelType;    // Petrol, Diesel, Hybrid, EV
    double mileage;     // km/l

    Vehicle() : id(0), brand(""), price(0), fuelType(""), mileage(0) {}
    Vehicle(int i, string b, double p, string f, double m) 
        : id(i), brand(b), price(p), fuelType(f), mileage(m) {}

    void display() const;
};

// ============================================================================
// 2. LINKED LIST NODE 
// ============================================================================
struct Node {
    Vehicle data;
    Node* next;
    Node(Vehicle v) : data(v), next(nullptr) {}
};

// ============================================================================
// 3. CUSTOM HASH MAP
// ============================================================================
class CustomHashMap {
private:
    static const int BUCKET_SIZE = 10;
    Node* hashTable[BUCKET_SIZE];
    int hashFunction(int key) { return key % BUCKET_SIZE; }

public:
    CustomHashMap();
    void insert(Vehicle v);
    Vehicle* search(int id);
    void remove(int id);
};

// ============================================================================
// 4. MAX HEAP / PRIORITY QUEUE
// ============================================================================
class RecommendationPriorityQueue {
private:
    Vehicle heap[50];
    int size;
    void heapifyUp(int index);

public:
    RecommendationPriorityQueue() : size(0) {}
    void push(Vehicle v);
    int getSize() const { return size; }
    Vehicle getElement(int i) const { return heap[i]; }
    void displayTopRecommendations();
};

// ============================================================================
// 5. CENTRAL VEHICLE MANAGEMENT SYSTEM
// ============================================================================
class VehicleSystem {
private:
    Node* head;
    CustomHashMap idMap;
    int totalCount;
    void recursiveClear(Node* node);

public:
    VehicleSystem() : head(nullptr), totalCount(0) {}
    ~VehicleSystem();

    void addVehicle(int id, string brand, double price, string fuel, double mileage);
    bool deleteVehicle(int id);
    void viewInventory();
    Vehicle* fastSearchByID(int id);
    
    // Web Helper methods to extract elements cleanly for the API
    int getAllVehicles(Vehicle*& outArray);
    int getFilteredVehicles(double maxBudget, string preferredFuel, Vehicle*& outArray);
};

// Global Sort and Binary Search signatures
void mergeSort(Vehicle arr[], int left, int right);
int binarySearchByPrice(Vehicle arr[], int size, double targetPrice);

#endif // VEHICLE_SYSTEM_H